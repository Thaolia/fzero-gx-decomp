#!/usr/bin/env python3
"""Measure the `.rodata` literal-pool CREATION ORDER of a REL TU against retail, say why a literal is out of order, and try the
spellings that move it (r660, measured on main_rel/spline_b.c).

  rel_pool_order.py rel/MODULE/TU.c [--file TEXT] [--rodata LO-HI] [--score] [--try] [--out FILE | --apply]

A TU that is one unit pools its float literals in the order MWCC CREATES them, not in the order they are written. Where
`rel_pool_literals.py` has nothing to convert (the code already carries its literals: a `.fzgxpool` primer only fixed their
order), this tool compiles the text as one unit, aligns the compiled `.rodata` entries with retail's window (`--rodata LO-HI`,
else found from the first entries) and lists every entry that is out of retail's order with the source lines that write its value.

Creation-order rules (GC/1.3.2 `-inline auto`, mini-probes of r660; tools/consolidate/README.md):

  R1  helper placement. A plain `static` helper pools its literals where it is DEFINED (before the function that calls it); a
      `static inline` one where it is EXPANDED (the call site). Retail's order tells which one the original had. Flip it.
  R2  clamp spelling. Inside an inline-expanded call the operand's own literals are created BEFORE the body's (arguments first), and
      a variable that holds the operand does the same. A ternary clamp whose first test assigns the operand creates the bounds
      first: `a = E; b = a < LO ? LO : a > HI ? HI : a;` becomes `b = (a = E) < LO ? LO : a > HI ? HI : a;` (same code, measured).
  R4  a clamp HELPER called on a variable that was just assigned (`a = E; b = H(a, lo, hi);` with H the if-return chain) becomes the
      same ternary: the helper's call creates E's literals first, the ternary the bounds first.
  R3  the same clamp when the operand is an inline call (`F(...)`, creates its literals first): move the ternary into a plain
      `static` helper defined above the function (its bounds are created at the definition, before the call's literals).

`--try` applies the rewrites greedily: each candidate is compiled alone, kept only when more entries sit in retail order and (with
`--score`) no function of the TU loses more than 0.2 points of match; the text is written with `--out`/`--apply`. A residual that
no rule moves is reported with its lines: it needs a hand spelling. The compile of one candidate is ~2 s.
"""
import argparse
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools/consolidate"))

from fzgx import poolfix, tutrial  # noqa: E402
from fzgx.project import Project  # noqa: E402
import rel_pool_literals as rpl  # noqa: E402

FLOAT = re.compile(r"(?<![\w.])(\d+\.\d*(?:[eE][-+]?\d+)?|\.\d+(?:[eE][-+]?\d+)?|\d+[eE][-+]?\d+)([fF]?)(?![\w.])")
CLAMP = re.compile(
    r"(?P<ind>[ \t]*)(?P<a>[A-Za-z_]\w*) = (?P<expr>[^;]+);\n"
    r"(?P=ind)(?P<b>[A-Za-z_]\w*) = (?P=a) < (?P<lo>[^?:;]+?) \? (?P=lo) : (?P=a) > (?P<hi>[^?:;]+?) \? (?P=hi) : (?P=a);")


CALL = re.compile(
    r"(?P<ind>[ \t]*)(?P<a>[A-Za-z_]\w*) = (?P<expr>[^;]+);\n"
    r"(?P=ind)(?P<b>[A-Za-z_]\w*) = (?P<fn>[A-Za-z_]\w*)\((?P<args>[^;()]*)\);")
IFCLAMP = re.compile(r"\{\s*if \((\w+) < (\w+)\) return \2;\s*if \(\1 > (\w+)\) return \3;\s*return \1;\s*\}", re.S)


def blank_noncode(text):
    """`text` with comments and string/char literals replaced by spaces (same offsets)."""
    out = list(text)
    for m in re.finditer(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', text, re.S):
        for i in range(m.start(), m.end()):
            if out[i] != "\n":
                out[i] = " "
    return "".join(out)


def top_functions(text):
    """[(name, header start, body start, end)] of the top-level function definitions of `text` (offsets of `text`)."""
    code = blank_noncode(text)
    out, depth, last, i = [], 0, 0, 0
    pp = {m.start(): m.end() for m in re.finditer(r"^[ \t]*#[^\n]*(?:\\\n[^\n]*)*", code, re.M)}
    cur = None
    while i < len(code):
        if i in pp:
            i = pp[i]
            last = i
            continue
        c = code[i]
        if c == "{":
            if depth == 0:
                head = code[last:i]
                m = re.search(r"([A-Za-z_]\w*)\s*\([^;{}]*\)\s*$", head, re.S)
                cur = None
                if m:
                    cur = [m[1], last + len(head) - len(head.lstrip()), i, None]
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                if cur:
                    cur[3] = i + 1
                    out.append(tuple(cur))
                    cur = None
                last = i + 1
        elif c == ";" and depth == 0:
            last = i + 1
        i += 1
    return out


def literals(text):
    """{bytes: [offset, ...]} of the float/double literals written in `text`, outside comments and strings."""
    code = blank_noncode(text)
    out = {}
    for m in FLOAT.finditer(code):
        try:
            raw = struct.pack(">f" if m[2] else ">d", float(m[1]))
        except (OverflowError, ValueError):
            continue
        out.setdefault(raw, []).append(m.start())
    return out


def line_of(text, off):
    return text.count("\n", 0, off) + 1


class Measure:
    def __init__(self, tu, lo=None, hi=None, score=False):
        self.p = Project()
        self.tu, self.module = tu, tu.split("/")[1]
        self.raw = self.p._raw_section(self.module, ".rodata") or b""
        self.base = self.p._section_base(self.module, ".rodata")
        self.units = [u for u in self.p.load_units() if u.get("tu") == tu or u.get("source") == tu]
        self.lo, self.hi, self.score = lo, hi, score

    def compile(self, text):
        obj, msg = tutrial.compile_tu(self.p, self.tu, text=text, base_unit=tutrial.lead_unit(self.units))
        if obj is None:
            raise ValueError("whole-TU compile failed:\n" + msg[-600:])
        return obj, rpl.compiled_entries(poolfix.Elf(obj.read_bytes()))

    def window(self, ent):
        """Retail window of the compiled entries: --rodata, else the start (a retail word equal to the first entry) that aligns most."""
        if self.lo is not None:
            return self.lo, self.hi
        size = ent[-1][0] + len(ent[-1][1])
        first = ent[0][1]
        best = None
        for a in range(self.base, self.base + len(self.raw) - len(first) + 1, 4):
            if self.raw[a - self.base:a - self.base + len(first)] != first or (len(first) == 8 and a % 8):
                continue
            hi = min(a + size + 0x40, self.base + len(self.raw))
            n = len(rpl.align_pool(ent, self.raw[a - self.base:hi - self.base], a))
            if best is None or n > best[0]:
                best = (n, a, hi)
        if best is None:
            raise ValueError("no retail word equals the first compiled literal: pass --rodata LO-HI")
        self.lo, self.hi = best[1], best[2]
        return self.lo, self.hi

    def run(self, text):
        obj, ent = self.compile(text)
        if not ent:
            raise ValueError("the TU compiles without .rodata literals")
        lo, hi = self.window(ent)
        retail = bytes(self.raw[lo - self.base:hi - self.base])
        got = rpl.align_pool(ent, retail, lo)
        placed = {i for i, _ in got}
        sc = tutrial.score(self.p, self.tu, obj) if self.score else {}
        size = ent[-1][0] + len(ent[-1][1])
        return dict(ent=ent, placed=placed, scores=sc, size=size, lo=lo, hi=hi, retail=retail)


def better(new, old, tol=0.2):
    if len(new["placed"]) != len(old["placed"]):
        return len(new["placed"]) > len(old["placed"])
    return False


def regression(new, old, tol=0.2):
    for fn, s in old["scores"].items():
        n = new["scores"].get(fn)
        if s is not None and (n is None or n < s - tol):
            return fn
    return None


def diagnose(text, res):
    """One line per out-of-order entry: the source lines that write the value and the rule that may move it."""
    funcs = top_functions(text)
    lits = literals(text)
    out = []
    for i, (o, raw, name) in enumerate(res["ent"]):
        if i in res["placed"]:
            continue
        offs = lits.get(raw, [])
        where = []
        for off in offs[:3]:
            f = next((x for x in funcs if x[2] <= off < x[3]), None)
            kind = ""
            if f:
                h = text[f[1]:f[2]]
                kind = " (plain static helper: pooled at its definition)" if re.match(r"static\s+(?!inline)", h) \
                    else " (static inline helper: pooled at its expansion)" if re.match(r"static\s+inline", h) else ""
            where.append(f"line {line_of(text, off)} in {f[0] if f else '?'}{kind}")
        val = f"{struct.unpack('>f' if len(raw) == 4 else '>d', raw)[0]:g}" if len(raw) in (4, 8) else f"{len(raw)}-byte aggregate image"
        out.append(f"  out of order: {name} {raw.hex()} = {val}: " + ("; ".join(where) if where else "no literal of that value in the source (a compiler constant)"))
    return out


def candidates(text, res):
    """[(label, new text)]: the R1/R2/R3 rewrites that touch an out-of-order literal."""
    funcs = top_functions(text)
    lits = literals(text)
    bad = {raw for i, (o, raw, n) in enumerate(res["ent"]) if i not in res["placed"]}
    offs = sorted(off for raw in bad for off in lits.get(raw, []))
    out = []
    for name, hs, bs, e in funcs:
        if not any(bs <= o < e for o in offs):
            continue
        head = text[hs:bs]
        m = re.match(r"(?P<pre>(?:(?:const|unsigned|signed)\s+)*)static\s+(?P<inl>inline\s+)?", head)
        if not m:
            continue
        if m["inl"]:
            new = head.replace("static inline", "static", 1)
            out.append((f"R1 {name}: static inline -> static", text[:hs] + new + text[bs:]))
        else:
            new = head.replace("static", "static inline", 1)
            out.append((f"R1 {name}: static -> static inline", text[:hs] + new + text[bs:]))
    code = blank_noncode(text)
    for m in CLAMP.finditer(code):
        if not any(m.start() <= o < m.end() for o in offs):
            continue
        s = text[m.start():m.end()]
        mm = CLAMP.match(s)
        a, b, expr, lo, hi, ind = (mm[k] for k in ("a", "b", "expr", "lo", "hi", "ind"))
        out.append((f"R2 line {line_of(text, m.start())}: {b} = ({a} = ...) < {lo} ? ...",
                    text[:m.start()] + f"{ind}{b} = ({a} = {expr}) < {lo} ? {lo} : {a} > {hi} ? {hi} : {a};" + text[m.end():]))
        f = next((x for x in funcs if x[2] <= m.start() < x[3]), None)
        if f:
            ty = "f32" if re.search(r"[fF]\b", lo + hi) else "f64"
            hn = f"{f[0]}_clamp_{line_of(text, m.start())}"
            helper = f"static {ty} {hn}({ty} value) {{\n    return value < {lo} ? {lo} : value > {hi} ? {hi} : value;\n}}\n\n"
            body = text[:m.start()] + f"{ind}{b} = {hn}({expr});" + text[m.end():]
            ins = body.rfind("\n", 0, f[1]) + 1
            out.append((f"R3 line {line_of(text, m.start())}: helper {hn}", body[:ins] + helper + body[ins:]))
    helpers = {}
    for name, hs, bs, e in funcs:
        mb = IFCLAMP.search(text[bs:e])
        mp = re.search(r"\(([^)]*)\)", text[hs:bs])
        if mb and mp:
            helpers[name] = ([x.split()[-1].lstrip("*") for x in mp[1].split(",")], mb.groups())
    for m in CALL.finditer(code):
        if m["fn"] not in helpers or not any(m.start() - 400 <= o < m.end() for o in offs):  # the bounds are often set a few lines above
            continue
        params, (v, lo_n, hi_n) = helpers[m["fn"]]
        args = [x.strip() for x in m["args"].split(",")]
        if len(args) != len(params) or args[params.index(v)] != m["a"]:
            continue
        lo, hi = args[params.index(lo_n)], args[params.index(hi_n)]
        a, b, expr, ind = m["a"], m["b"], m["expr"], m["ind"]
        out.append((f"R4 line {line_of(text, m.start())}: {b} = {m['fn']}({a}, ...) -> ({a} = ...) < {lo} ? ...",
                    text[:m.start()] + f"{ind}{b} = ({a} = {expr}) < {lo} ? {lo} : {a} > {hi} ? {hi} : {a};" + text[m.end():]))
    return out


def drop_dead_helpers(text):
    """Delete the plain `static` functions nothing calls any more (an R4 rewrite empties the clamp helper); [(name)] removed."""
    gone = []
    for name, hs, bs, e in reversed(top_functions(text)):
        if re.match(r"static\b", text[hs:bs]) and len(re.findall(rf"\b{re.escape(name)}\b", blank_noncode(text))) == 1:
            end = e
            while text[end:end + 1] == "\n":
                end += 1
            text = text[:hs] + text[end:]
            gone.append(name)
    return text, gone


def show(res, text=None):
    n = len(res["ent"])
    print(f"compiled .rodata: {n} entries, {res['size']:#x} B; {len(res['placed'])} in retail order inside {res['lo']:#x}..{res['hi']:#x}")
    if res["scores"]:
        print("functions: " + " ".join(f"{k}={v:.1f}" if v is not None else f"{k}=-" for k, v in res["scores"].items()))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("tu")
    ap.add_argument("--file", help="read this text instead of src/<tu>")
    ap.add_argument("--rodata", help="retail window LO-HI (hex) of the TU's pool")
    ap.add_argument("--score", action="store_true", help="per-function match (tutrial) next to the order")
    ap.add_argument("--try", dest="try_", action="store_true", help="apply the measured rewrites greedily")
    ap.add_argument("--out")
    ap.add_argument("--apply", action="store_true")
    a = ap.parse_args()
    path = Path(a.file) if a.file else ROOT / "src" / a.tu
    text = path.read_text()
    lo = hi = None
    if a.rodata:
        lo, hi = (int(x, 16) for x in a.rodata.split("-"))
    m = Measure(a.tu, lo, hi, a.score)
    if a.try_ and not a.score:
        print("warning: --try without --score keeps a rewrite on placement alone (no guard against a code change: a repeated-operand "
              "macro would be kept); add --score, and --rodata LO-HI when the TU's pool window is known", file=sys.stderr)
    res = m.run(text)
    show(res)
    for line in diagnose(text, res):
        print(line)
    if a.try_:
        for _ in range(8):
            if len(res["placed"]) == len(res["ent"]):
                break
            best = None
            for label, cand in candidates(text, res):
                try:
                    r = m.run(cand)
                except ValueError as e:
                    print(f"  {label}: does not compile ({str(e)[:60]})")
                    continue
                bad = regression(r, res)
                print(f"  {label}: {len(r['placed'])}/{len(r['ent'])} in order" + (f", {bad} loses points" if bad else ""))
                if not bad and better(r, res) and (best is None or len(r["placed"]) > len(best[2]["placed"])):
                    best = (label, cand, r)
            if best is None:
                break
            print(f"keep {best[0]}")
            text, res = best[1], best[2]
            if best[0].startswith("R4"):
                text, gone = drop_dead_helpers(text)
                if gone:
                    print(f"  no call left: {', '.join(gone)} deleted")
        show(res)
        for line in diagnose(text, res):
            print(line)
        if len(res["placed"]) < len(res["ent"]):
            print("residual: no rule moves it; spell it by hand (tools/consolidate/README.md, rel_pool_order.py)")
    if a.apply:
        path.write_text(text)
    elif a.out:
        Path(a.out).write_text(text)
    return 0 if len(res["placed"]) == len(res["ent"]) else 1


if __name__ == "__main__":
    sys.exit(main())
