#!/usr/bin/env python3
"""Turn data-import units into plain definitions that a hoisted TU can own (the "import" half of the hoist).

  rel_import_defs.py rel/MODULE/TU.c --range .data:0x3D138-0x3D288 [--range .rodata:LO-HI ...] [--out FILE] [--check]
  rel_import_defs.py rel/MODULE/TU.c --symbols NAME[,NAME...] [--out FILE] [--check]
  rel_import_defs.py rel/MODULE/TU.c --range ... --splice [--apply]      (put the block into the TU source)

`rel_hoist.py` can only drop or trim a data-import unit when the TU's own source defines what the unit defined, under the
retail name, in the plain form MWCC lays out like the original: no `__declspec(section)`, no `__attribute__((aligned))`,
`static const` in .rodata, `explicit_zero_data` only around objects that are all zero. The importer's text is the other
shape (one `__declspec(section ".data") ... __attribute__((aligned(8))) = ...;` per object, wrapped in pragmas, with the
typed headers and extern lists of its own unit), so the TU kept per-function copies (`fzgx_pool_init_*`, `fzgx_pool_native_*`
unions of retail words) of the same bytes and `rel_hoist_src.py` reported the aggregates as "no definition-order spelling".

What it does, per object whose retail address lies in a requested range (or per named symbol):

  1. finds the importer definition (state/dataimports/GFZE01.json -> unit source; hand-owned units with `#if` between the
     definitions are parsed too, the MWCC branch of an `#ifdef __MWERKS__ ... #else ... #endif` group is the one read);
  2. rewrites it to the plain form, keeps the initializer text (typed struct initialisers, `(u8 *)&sym` pointers and string
     literals included) and the type exactly, and orders the objects by retail address;
  3. collects the `#include` lines and the extern declarations the initialisers need (a typed `data/X.h` header, the
     `extern` of a symbol that is pointed at and not defined in the block);
  4. --check compiles the block alone (the TU's compiler profile) and compares it with retail: every object at its retail
     offset with its retail size, `.data`/`.rodata` bytes equal outside relocated words, `.bss` size equal. A block that fails
     this is reported and must not be spliced (that is the fidelity proof of the conversion, independent of the TU).

--splice inserts the block into the TU source right before its first `/* fzgx:begin` marker (after the prologue types the
objects need) and deletes what it replaces: the TU's own scaffolding copies of the same object (a `fzgx_pool_init_*`/
`_native_*` definition that stands for a converted object, found by name when it carries the retail name) are listed, not
guessed. The MWCC bytes decide: run `rel_hoist.py` next; it compares the compiled sections with retail.
"""
import argparse
import json
import re
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools/consolidate"))

IMPORTS = ROOT / "state/dataimports/GFZE01.json"
SECTIONS = (".rodata", ".data", ".bss")
DECLSPEC = re.compile(r'__declspec\(section "(?P<sec>\.\w+)"\)')
ALIGNED = re.compile(r"\s*__attribute__\(\(aligned\(\d+\)\)\)")
IDENT = r"[A-Za-z_]\w*"


class Def:
    """One importer definition, parsed."""
    def __init__(self, name, section, quals, ctype, dims, init, zero_pragma, unit):
        self.name, self.section, self.quals, self.ctype, self.dims = name, section, quals, ctype, dims
        self.init, self.zero_pragma, self.unit = init, zero_pragma, unit
        self.addr = None
        self.size = None

    @property
    def is_bss(self):
        return self.init is None

    def likely_literal(self):
        """A scalar float/double constant in .rodata, or a string pool struct in .data/.rodata: MWCC regenerates those from
        the code that uses them, so defining them as well would duplicate the bytes (get_line.c dropped 7A48..7A58 and the
        string tail of 3F428 this way). Only a hint: the byte comparison of rel_hoist.py decides."""
        return self.section == ".rodata" and not self.dims and self.ctype in ("f32", "f64")

    def all_zero(self):
        if self.init is None:
            return False
        body = re.sub(r'"(?:\\.|[^"\\])*"', '"x"', self.init)
        if '"x"' in body:
            return False
        toks = re.findall(r"[^\s{},]+", body)
        return bool(toks) and all(re.fullmatch(r"\(?[\w ]*\)?\s*(0[xX]0+[uU]?|0[uU]?|0\.0f?|-?0\.0f?)", t) is not None
                                  for t in toks)

    def render(self):
        const = "const " if "const" in self.quals else ""
        static = "static " if self.section == ".rodata" else ""
        sep = "" if self.ctype.endswith("*") else " "
        head = f"{static}{const}{self.ctype}{sep}{self.name}{self.dims}"
        if self.init is None:
            if not self.dims and re.fullmatch(r"(?:u|s)(?:8|16|32|64)|f32|f64|uptr|sptr|[\w ]+\*+", self.ctype):
                return f"{head} = {'0.0f' if self.ctype == 'f32' else ('0.0' if self.ctype == 'f64' else '0')};\n"  # scalar: definition order
            return f"{head};\n"
        text = f"{head} = {self.init};\n"
        if self.all_zero():
            text = "#pragma explicit_zero_data on\n" + text + "#pragma explicit_zero_data reset\n"
        return text


def strip_branches(text):
    """The MWCC branch of `#ifdef __MWERKS__ A #else B #endif` groups (hand-owned units); plain `#if` groups are left."""
    pat = re.compile(r"^#ifdef __MWERKS__\n(?P<a>.*?)(?:^#else\n(?P<b>.*?))?^#endif\n", re.M | re.S)
    return pat.sub(lambda m: m["a"], text)


def split_statements(text):
    """[(start, end)] of every `__declspec(section ...)` statement (up to the `;` at depth 0, quotes respected)."""
    out = []
    for m in DECLSPEC.finditer(text):
        i, depth, quote = m.end(), 0, None
        while i < len(text):
            c = text[i]
            if quote:
                if c == "\\":
                    i += 1
                elif c == quote:
                    quote = None
            elif c in "\"'":
                quote = c
            elif c in "{(":
                depth += 1
            elif c in "})":
                depth -= 1
            elif c == ";" and depth == 0:
                break
            i += 1
        out.append((m.start(), i + 1))
    return out


def parse_unit(path):
    """(preamble lines, [Def]) of an importer unit source."""
    text = strip_branches(path.read_text())
    stmts = split_statements(text)
    defs = []
    for a, b in stmts:
        raw = text[a:b]
        sec = DECLSPEC.match(raw)["sec"]
        body = ALIGNED.sub("", raw[DECLSPEC.match(raw).end():]).strip().rstrip(";").strip()
        init = None
        m = re.search(r"(?<![=!<>])=(?!=)", body)
        # the first `=` outside brackets/quotes separates declarator and initializer
        depth, k = 0, None
        for i, c in enumerate(body):
            if c in "[(":
                depth += 1
            elif c in "])":
                depth -= 1
            elif c == "=" and depth == 0 and body[i + 1:i + 2] != "=":
                k = i
                break
        decl = body if k is None else body[:k].strip()
        if k is not None:
            init = body[k + 1:].strip()
        dm = re.fullmatch(rf"(?P<pre>.*?)(?P<name>{IDENT})(?P<dims>(?:\s*\[[^\]]*\])*)", decl, re.S)
        if not dm:
            raise ValueError(f"{path}: cannot parse declarator `{decl[:80]}`")
        pre = dm["pre"].strip()
        quals = [q for q in ("const", "volatile") if re.search(rf"\b{q}\b", pre)]
        ctype = re.sub(r"\b(?:const|volatile|static)\b\s*", "", pre).strip()
        defs.append(Def(dm["name"], sec, quals, ctype, dm["dims"].strip(), init, False, str(path)))
    # preamble = everything outside the statements and their pragma wrappers
    pre, pos = [], 0
    for a, b in stmts:
        pre.append(text[pos:a])
        pos = b
    pre.append(text[pos:])
    pre = "".join(pre)
    pre = re.sub(r"^#pragma explicit_zero_data (?:on|reset)\n", "", pre, flags=re.M)
    return pre, defs


def f32_text(bits):
    """Shortest decimal that MWCC reads back as the same f32, or None (NaN/inf)."""
    import math
    import struct
    v = struct.unpack(">f", struct.pack(">I", bits))[0]
    if math.isnan(v) or math.isinf(v):
        return None
    for prec in range(1, 10):
        s = f"{v:.{prec}g}"
        if struct.pack(">f", float(s)) == struct.pack(">I", bits):
            break
    r = repr(float(s))
    s = r if "e" not in r and len(r) <= 14 else s
    if "e" not in s and "." not in s:
        s += ".0"
    return s + "f"


def retail_def(project, module, name):
    """A Def made from the retail bytes of a symbol that has no importer unit (a table the TU's per-function copies
    stood for): the type follows symbols.txt's `data:` attribute (float/double/byte/2byte/4byte/string), words
    that are not finite floats make the table u32. Returns None when the symbol or its bytes are unknown."""
    import struct
    sym = project.symbols(module).get(name)
    if sym is None or sym.section not in SECTIONS or sym.size == 0 or sym.section == ".bss":
        return None
    raw = project._raw_section(module, sym.section)
    if raw is None:
        return None
    b = bytes(raw[sym.addr:sym.addr + sym.size])
    if len(b) != sym.size:  # the symbol runs past the section image: the fixed-width unpacks below would raise struct.error
        return None
    kind = sym.attrs.get("data", "")
    if kind == "string" and b.endswith(b"\0") and all(32 <= c < 127 or c in (9, 10) for c in b[:-1]):
        init = '"' + b[:-1].decode().replace("\\", "\\\\").replace('"', '\\"').replace("\n", "\\n").replace("\t", "\\t") + '"'
        d = Def(name, sym.section, ["const"] if sym.section == ".rodata" else [], "char", f"[{sym.size}]", init, False, "retail")
    else:
        if kind == "double" and sym.size % 8 == 0:
            words = struct.unpack(">%dd" % (sym.size // 8), b)
            import math
            if all(math.isfinite(w) for w in words):
                ctype, items = "f64", [repr(w) for w in words]
            else:
                ctype, items = "u32", ["0x%08XU" % w for w in struct.unpack(">%dI" % (sym.size // 4), b)]
        elif kind == "float" and sym.size % 4 == 0:
            ws = struct.unpack(">%dI" % (sym.size // 4), b)
            txt = [f32_text(w) for w in ws]
            if all(x is not None for x in txt):
                ctype, items = "f32", txt
            else:
                ctype, items = "u32", ["0x%08XU" % w for w in ws]
        elif kind == "2byte" or (sym.size % 4 and sym.size % 2 == 0 and kind != "byte"):
            ctype, items = "u16", ["0x%04XU" % w for w in struct.unpack(">%dH" % (sym.size // 2), b)]
        elif sym.size % 4 == 0 and kind != "byte":
            ctype, items = "u32", ["0x%08XU" % w for w in struct.unpack(">%dI" % (sym.size // 4), b)]
        else:
            ctype, items = "u8", ["0x%02XU" % c for c in b]
        dims = "" if len(items) == 1 else f"[{len(items)}]"
        init = items[0] if len(items) == 1 else "{\n    " + ",\n    ".join(", ".join(items[i:i + 8]) for i in range(0, len(items), 8)) + "\n}"
        d = Def(name, sym.section, ["const"] if sym.section == ".rodata" else [], ctype, dims, init, False, "retail")
    d.addr, d.size = sym.addr, sym.size
    return d


def imports_of(project, module):
    data = json.loads(IMPORTS.read_text())
    return {k.split(":", 1)[1]: v for k, v in data.items() if k.startswith(module + ":")}


def collect(project, module, ranges, names, skip=()):
    """[(Def, preamble)] for the requested ranges/names, by retail address."""
    recs = imports_of(project, module)
    syms = project.symbols(module)
    want = []
    for name, rec in recs.items():
        sec, addr = rec["section"], rec["address"]
        if name in skip:
            continue
        if name in names or any(sec == s and lo <= addr < hi for s, lo, hi in ranges):
            want.append(name)
    by_src = {}
    for name in want:
        by_src.setdefault(recs[name]["source"], []).append(name)
    out, missing = [], []
    for n in sorted(names - set(recs)):
        d = retail_def(project, module, n)
        if d is None:
            missing.append(f"{n}: no importer unit and no sized .data/.rodata symbol")
        else:
            out.append((d, ""))
    for src, ns in by_src.items():
        pre, defs = parse_unit(ROOT / "src" / src)
        have = {d.name: d for d in defs}
        for n in ns:
            if n not in have:
                missing.append(f"{n} (listed for {src}, no definition found)")
                continue
            d = have[n]
            d.addr, d.size = recs[n]["address"], recs[n]["size"]
            d.section = recs[n]["section"]
            out.append((d, pre))
    order = section_order(out)
    out.sort(key=lambda x: (order.index(x[0].section), x[0].addr))
    return out, missing


def section_order(items):
    """The section order of the block (objects stay in address order inside a section) that has the fewest uses of an object
    before its definition: a `.rodata` table of `(u8 *)&lbl_1_data_X` pointers wants the `.data` strings above it (spline_d.c),
    a `.data` pointer table into `.rodata` the other way round. The retail order (rodata, data, bss) wins ties."""
    names = {d.name: d for d, _ in items}
    use = re.compile(r"\b(%s)\b" % "|".join(map(re.escape, names))) if names else None

    def forward(order):
        pos = {n: (order.index(d.section), d.addr) for n, d in names.items()}
        return sum(1 for d, _ in items if d.init and use
                   for n in set(use.findall(d.init)) if n != d.name and pos[n] > pos[d.name])
    cands = [SECTIONS, (".data", ".rodata", ".bss")]
    return min(cands, key=forward)


def header_used(include_line, body):
    """True when the header the line includes declares a type name that `body` uses (the importer's preamble lists the
    typed headers of every object of its unit, a block of a few objects needs fewer)."""
    m = re.search(r'"([^"]+)"', include_line)
    path = ROOT / "include" / m[1] if m else None
    if path is None or not path.exists():
        return True
    text = path.read_text()
    names = set(re.findall(r"}\s*(\w+)\s*;", text)) | set(re.findall(r"typedef\s+[^;{}]*?\b(\w+)\s*;", text)) \
        | set(re.findall(r"\bstruct\s+(\w+)", text)) | set(re.findall(r"^extern\s+[^;(]*?\b(\w+)\s*(?:\[[^\]]*\])*;", text, re.M))
    # a header that only defines macros (fzgx_endian.h: FZGX_BE32_WORD) is needed as soon as the body names one of them (r670: spline_d)
    names |= set(re.findall(r"^[ \t]*#[ \t]*define[ \t]+(\w+)", text, re.M))
    return any(re.search(rf"\b{re.escape(n)}\b", body) for n in names)


def needed_externs(defs, preambles):
    """include lines and extern declarations of the preambles that the definitions' initialisers/types use."""
    defined = {d.name for d, _ in defs}
    includes, externs = [], []
    seen_inc, seen_ext = set(), set()
    body = "\n".join((d.ctype + " " + d.dims + " " + (d.init or "")) for d, _ in defs)
    for pre in {id(p): p for _, p in defs}.values():
        for line in pre.splitlines():
            s = line.strip()
            if re.match(r"typedef\b[^{]*;$", s) and s not in seen_ext:
                seen_ext.add(s)
                externs.append(s)
            elif s.startswith("#include"):
                if s not in seen_inc and (s == '#include "types.h"' or header_used(s, body)):
                    seen_inc.add(s)
                    includes.append(s)
            elif re.match(r"extern\b", s):
                m = re.search(rf"\b({IDENT})\s*(?:\[[^\]]*\]|\([^)]*\))*\s*;\s*$", s)
                if m and m[1] not in defined and re.search(rf"\b{re.escape(m[1])}\b", body) and s not in seen_ext:
                    seen_ext.add(s)
                    externs.append(s)
    return includes, externs


def render_block(defs, preambles):
    includes, externs = needed_externs(defs, preambles)
    lines = []
    for d, _ in defs:
        lines.append(f"/* {d.section} {d.addr:#x} size {d.size:#x}" + (" (a literal the code regenerates? --skip it if rel_hoist.py reports a surplus)" if d.likely_literal() else "") + " */")
        lines.append(d.render().rstrip("\n"))
    return includes, externs, "\n".join(lines) + "\n"


def check(project, module, tu, defs, includes, externs, block):
    """Compile the block alone and compare it with retail. Returns (ok, [messages]).
    MWCC drops an unreferenced `static const`, so a trailing array in .data points at every .rodata object (it is
    compared only up to the retail extent of the .data objects). .bss objects with an initialiser come out in
    definition order; plain aggregates follow their first use, so only their size is checked."""
    from fzgx import oracle, poolfix, tutrial
    import rel_hoist
    units = [u for u in project.load_units() if u.get("tu") == tu]
    lead = tutrial.lead_unit(units)  # `tu_base`: the compiler of the one TU compile
    flags = " ".join(lead.get("extra_cflags") or []) if lead else None
    mw = (lead.get("mw_version") if lead else None) or "GC/1.3.2"
    keep = [dd.name for dd, _ in defs if dd.section == ".rodata"]
    tail = ""
    if keep:
        tail = "\nvoid *fzgx_check_keep[] = {" + ", ".join(f"(void *)&{n}" for n in keep) + "};\n"
    text = '#include "types.h"\n' + "\n".join(includes) + "\n" + "\n".join(externs) + "\n\n" + block + tail
    with tempfile.TemporaryDirectory(prefix="importdefs_", dir=str(project.build_dir / "gen")) as td:
        src = Path(td) / "block.c"
        src.write_text(text)
        out = Path(td) / "block.o"
        cp = oracle.compile_source(project, module, src, out, mw_version=mw, extra_cflags=flags)
        msgs = []
        if cp.returncode != 0 or not out.exists():
            return False, ["compile failed: " + (cp.stdout + cp.stderr).strip()[-500:]]
        elf = poolfix.Elf(out.read_bytes())
    ok = True
    firsts = {}
    for dd, _ in defs:
        firsts.setdefault(dd.section, dd.addr)
    sym_by = {s["name"]: s for s in elf.symbols() if 0 < s["shndx"] < len(elf.sections)}
    bss_plain = any(dd.section == ".bss" and dd.init is None and re.search(r"=", dd.render()) is None for dd, _ in defs)
    for dd, _ in defs:
        s = sym_by.get(dd.name)
        if s is None:
            ok = False
            msgs.append(f"{dd.name}: not defined by the block")
            continue
        sec = elf.sections[s["shndx"]]["name"]
        want = dd.addr - firsts[dd.section]
        if sec != dd.section or s["size"] != dd.size or (s["value"] != want and not (sec == ".bss" and bss_plain)):
            ok = False
            msgs.append(f"{dd.name}: {sec}+{s['value']:#x} size {s['size']:#x}, retail {dd.section}+{want:#x} size {dd.size:#x}")
    for name in (".rodata", ".data"):
        if name not in firsts:
            continue
        sec = elf.section(name)
        if not sec:
            ok = False
            msgs.append(f"{name}: no section in the block")
            continue
        last = max((dd for dd, _ in defs if dd.section == name), key=lambda x: x.addr)
        extent = last.addr + last.size - firsts[name]
        have = rel_hoist.masked(elf, sec)[:extent]
        raw = project._raw_section(module, name)
        want = bytearray(raw[firsts[name]:firsts[name] + extent])
        for off in rel_hoist.relocated(elf, sec):
            if off < extent:
                want[off:off + 4] = b"\0\0\0\0"
        if bytes(want) != have:
            ok = False
            bad = next((i for i in range(min(len(have), len(want))) if have[i] != want[i]), -1)
            msgs.append(f"{name}: bytes differ from retail ({len(have):#x} vs {len(want):#x}, first at +{bad:#x})")
    if bss_plain:
        msgs.append(".bss: aggregate objects without initialiser, order not checked (first-use order in the TU)")
    return ok, msgs


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("tu")
    ap.add_argument("--range", action="append", default=[], metavar="SEC:LO-HI")
    ap.add_argument("--symbols", default="")
    ap.add_argument("--skip", default="", help="comma list of objects left out of a --range (TU-generated literals, string pools)")
    ap.add_argument("--out")
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--splice", action="store_true")
    ap.add_argument("--apply", action="store_true")
    a = ap.parse_args()
    from fzgx.project import Project
    p = Project()
    module = a.tu.split("/")[1]
    ranges = []
    for r in a.range:
        m = re.fullmatch(r"(\.\w+):(0x[0-9A-Fa-f]+)-(0x[0-9A-Fa-f]+)", r)
        if not m:
            sys.exit(f"bad --range {r}")
        ranges.append((m[1], int(m[2], 16), int(m[3], 16)))
    names = {n for n in a.symbols.split(",") if n}
    defs, missing = collect(p, module, ranges, names, set(n for n in a.skip.split(',') if n))
    for m in missing:
        print("MISSING:", m, file=sys.stderr)
    includes, externs, block = render_block(defs, None)
    head = "\n".join(includes + externs)
    text = (head + "\n\n" if head else "") + block
    if a.out:
        Path(a.out).write_text(text)
    elif not a.splice:
        sys.stdout.write(text)
    print(f"{len(defs)} objects, {len(includes)} includes, {len(externs)} externs", file=sys.stderr)
    rc = 0
    if a.check:
        ok, msgs = check(p, module, a.tu, defs, includes, externs, block)
        for m in msgs:
            print("CHECK:", m, file=sys.stderr)
        print("check:", "block reproduces retail" if ok else "FAILED", file=sys.stderr)
        rc = 0 if ok else 1
    if a.splice:
        path = ROOT / "src" / a.tu
        src = path.read_text()
        k = src.find("/* fzgx:begin")
        if k < 0:
            sys.exit("no fzgx:begin marker: not a block-format TU")
        have_inc = set(re.findall(r"^#include[^\n]*", src[:k], re.M))
        new_inc = [i for i in includes if i not in have_inc]
        ins = "".join(i + "\n" for i in new_inc) + "".join(e + "\n" for e in externs if e not in src[:k]) + "\n" + block + "\n"
        new = src[:k] + ins + src[k:]
        if a.apply:
            path.write_text(new)
        else:
            sys.stdout.write(ins)
    sys.exit(rc)


if __name__ == "__main__":
    try:
        main()
    except ValueError as exc:
        sys.exit(f"rel_import_defs: {exc}")
