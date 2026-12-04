#!/usr/bin/env python3
"""Generate a diagnostic trace patch for the Switch port from a JSON list of capture points.

  python3 tools/portable/mktrace.py SPEC.json --out PATCH [--base REV] [--no-header] [--no-compile]
                                    [--no-tree-check] [--allow-tree-fail] [--ppc] [--tmp DIR]

Run from the repository root. The sources are read at revision REV (default HEAD) with `git show`: the
working tree and the index are never touched, and nothing is written outside the scratch directory and
PATCH (plus PATCH.sites.txt, the site summary). Every inserted line sits inside `#ifndef __MWERKS__`,
so MWCC output cannot change; the traces call OSReport through include/fzgx_trace.h (macros FZGX_TR,
FZGX_TR_EVERY, FZGX_TR_EP with static counters per site, re-armed by an epoch counter).

What it checks (exit 1 unless all pass):
  base   `git apply --check` of the patch on an export of REV (only the touched files)
  tree   `git apply --check` on copies of the touched files of the current working tree
         (--no-tree-check skips it, --allow-tree-fail reports it without failing)
  gcc    tools/portable/gccone.sh (the port's aarch64 flags) on the patched files in a mirror tree
         (the patch applied on the working-tree copies when it applies there, else on REV's text);
         a pointer/integer warning on an inserted line fails. --no-compile skips it
  ppc    --ppc: the 32-bit PowerPC clang probe on the same files (syntax only, informational)
  fmt    each point's printf conversions are counted against its args (always)
The patch adds include/fzgx_trace.h as a new file when REV does not have it (--no-header: never).

SPEC (JSON)
  {
    "name": "speed",                      optional label (comment of the sites file)
    "defaults": {"file": "src/rel/main_rel/coli_b.c", "cap": 10},      any point key
    "points": [ POINT, ... ]
  }
POINT (all keys optional unless stated)
  file       "src/rel/main_rel/car.c" (required here or in defaults; a .c file of src/, not *_regional.c)
  function   name of the function the anchor is searched in (a definition at column 0: `type name(...) {`);
             "occurrence": N (1-based) when the file defines it more than once (e.g. under #if)
  anchor     where to insert (default "entry"):
               "entry"          before the first statement that is not a leading declaration
               "top"            right after the opening brace line
               "end"            before the closing brace of the function (reachable end only)
               "before-return"  before every `return` that starts its line and follows `;` `{` `}` `:`
                                (a return that is the body of an unbraced if/else is skipped with a warning;
                                the returned value is not available to the trace: log its inputs)
               "function-before"/"function-after"   file scope, before the signature / after the closing
                                brace (for `code` points: helper functions, extern declarations, globals)
               "file-top" / "file-end"   after the last #include / at the end of the file
               "some text"      after the statement that contains this text (unique inside the function;
                                `"nth": K` picks the Kth when it occurs several times). A statement ending in
                                `{` gets the trace inside the block; a split `if/else` is refused
               {"after": "text"} same;  {"before": "text"} before the line holding the text (the text must
                                start its line and the previous token must be `;` `{` `}` `:`);
               {"line": N}      after line N of the file at REV (the statement rule above applies)
  fmt        plain printf text WITHOUT C escapes (quotes and backslashes are escaped for you; the line
             "[tr SITE] FMT" and a newline are produced). With `fmt` the point is a trace.
  args       list of C expressions, one per conversion. Prefix casts: "bits:E" = fzgx_trace_f32bits(E) for a
             "%08x" (an f32 with NaN/Inf intact), "f:E" = (double)(E) for %f, "u:E" (unsigned), "i:E" (int),
             "p:E" (void *). Other text is passed as is.
  cap        lines per site (and per epoch); 0 = unlimited. Default `defaults.cap` or 10
  epoch      re-arm trigger. Absent: the global fzgx_trace_epoch of fzgx_trace.h (bumped by a "bump" point).
             A C expression (a game global such as "lbl_1_bss_6D84A"): the site's counters restart whenever
             its value changes. "every:N" is the same as "every": N
  every      report one call in N (the first, then every Nth); counts restart with the epoch
  cond       C condition: the trace runs only when it holds (evaluated before the counters move)
  pre        C statements run inside the same block before the trace (temporaries; the block is braced)
  site       name shown in the line (default FUNCTION:K); letters, digits, _ . : # -
  code       instead of `fmt`: raw C inserted as is (re-indented) in the #ifndef block, e.g. a file-scope
             helper (`anchor: function-before`) or a statement
  bump       true: the point is `FZGX_TRACE_EPOCH_BUMP();` (re-arms every site that uses the default epoch)

Example (HUD speed readout: a physics sample of fn_1_289B4, the readout of fn_1_CADC4):
  {"name": "speed", "defaults": {"cap": 10},
   "points": [
     {"file": "src/rel/main_rel/coli_b.c", "function": "fn_1_289B4", "anchor": "p->f17C = 216.0",
      "cond": "*(s8 *)((u8 *)p + 0x474) != -1", "every": 500, "site": "phys",
      "fmt": "index=%d port=%d speed_bits=%08x mass_bits=%08x",
      "args": ["i:*(s16 *)((u8 *)p + 4)", "i:*(s8 *)((u8 *)p + 0x474)", "bits:p->f17C", "bits:p->mass"]},
     {"file": "src/rel/main_rel/enemy_ctrl_b.c", "function": "fn_1_CADC4", "anchor": "temp_r31 = fn_1_8652C(arg0);",
      "epoch": "every:500", "site": "cadc4", "fmt": "arg0=%d speed_int=%d speed_bits=%08x",
      "args": ["arg0", "temp_r31", "bits:fn_1_8652C(arg0)"]}
   ]}
Limits: *_regional.c fragments and headers are not traced; a text anchor must be unique in the function; the
trace cannot see a variable declared after the insertion point (anchor after the assignment, or use `pre`).
"""
import json
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path.cwd()
HEADER = "include/fzgx_trace.h"
KEYWORDS = {"return", "goto", "break", "continue", "else", "if", "while", "for", "do", "switch", "case",
            "default", "sizeof", "typedef"}
QUALS = r"(?:static|const|volatile|register|extern|struct|union|enum|unsigned|signed|long|short|auto)"
DECL_RE = re.compile(r"^(?:" + QUALS + r"\b\s*)+|^([A-Za-z_]\w*)(?:\s*\*+\s*|\s+\**\s*)([A-Za-z_]\w*)")
CONV_RE = re.compile(r"%(?:%|[-+ #0]*(\d+|\*)?(?:\.(\d+|\*))?(?:hh|h|ll|l|z|j|t|L)?[diouxXeEfFgGaAcspn])")
CAST = {"bits": "fzgx_trace_f32bits({})", "f": "(double)({})", "u": "(unsigned)({})", "i": "(int)({})",
        "p": "(void *)({})"}
SPECIAL = {"entry", "top", "end", "before-return", "function-before", "function-after", "file-top", "file-end"}


class SpecError(Exception):
    pass


def sh(cmd, **kw):
    return subprocess.run(cmd, capture_output=True, text=True, errors="replace", **kw)


# ---------------------------------------------------------------------------------------- C scanning
def mask(text):
    """same length as text; comments, literal contents and preprocessor lines blanked (newlines kept)"""
    out = list(text)
    n = len(text)

    def blank(a, b):
        for k in range(a, min(b, n)):
            if out[k] != "\n":
                out[k] = " "

    i = 0
    while i < n:
        c = text[i]
        if text.startswith("/*", i):
            j = text.find("*/", i + 2)
            j = n if j < 0 else j + 2
            blank(i, j)
            i = j
        elif text.startswith("//", i):
            j = text.find("\n", i)
            j = n if j < 0 else j
            blank(i, j)
            i = j
        elif c in "\"'":
            j = i + 1
            while j < n and text[j] != c and text[j] != "\n":
                j += 2 if text[j] == "\\" else 1
            blank(i + 1, j)
            i = j + 1
        elif c == "#" and text[text.rfind("\n", 0, i) + 1:i].strip() == "":
            j = i
            while j < n:
                e = text.find("\n", j)
                if e < 0:
                    j = n
                    break
                if text[e - 1] == "\\":
                    j = e + 1
                    continue
                j = e
                break
            blank(i, j)
            i = j
        else:
            i += 1
    return "".join(out)


def match_close(m, i, open_ch, close_ch):
    depth = 0
    for k in range(i, len(m)):
        if m[k] == open_ch:
            depth += 1
        elif m[k] == close_ch:
            depth -= 1
            if depth == 0:
                return k
    raise SpecError("unbalanced " + open_ch)


def line_start(t, p):
    return t.rfind("\n", 0, p) + 1


def line_end(t, p):
    e = t.find("\n", p)
    return len(t) if e < 0 else e


def line_of(t, p):
    return t.count("\n", 0, p) + 1


def indent_at(t, p):
    ls = line_start(t, p)
    k = ls
    while k < len(t) and t[k] in " \t":
        k += 1
    return t[ls:k]


def prev_sig(m, p):
    k = p - 1
    while k >= 0 and m[k].isspace():
        k -= 1
    return m[k] if k >= 0 else ""


def next_sig(m, p):
    k = p
    while k < len(m) and m[k].isspace():
        k += 1
    return k


def find_function(m, name, occurrence):
    defs = []
    for mt in re.finditer(r"\b" + re.escape(name) + r"\s*\(", m):
        ls = line_start(m, mt.start())
        if m[ls] in " \t\n" or any(ch in m[ls:mt.start()] for ch in "=;(){}"):
            continue
        try:
            close = match_close(m, mt.end() - 1, "(", ")")
        except SpecError:
            continue
        k = next_sig(m, close + 1)
        if k < len(m) and m[k] == "{":
            defs.append((ls, k, match_close(m, k, "{", "}")))
    if not defs:
        raise SpecError(f"function {name}: no definition at column 0")
    if occurrence is None and len(defs) > 1:
        raise SpecError(f"function {name}: {len(defs)} definitions (lines "
                        + ", ".join(str(line_of(m, d[0])) for d in defs) + "); set \"occurrence\"")
    return defs[(occurrence or 1) - 1]


def is_decl(stmt):
    s = " ".join(stmt.split())
    m = DECL_RE.match(s)
    if not m:
        return False
    if m.group(1) is not None:
        return m.group(1) not in KEYWORDS and m.group(2) not in KEYWORDS
    return True


def leading_decls_end(m, body_open, body_close):
    """offset of the first statement that is not a declaration (or of the closing brace)"""
    p = body_open + 1
    while True:
        p = next_sig(m, p)
        if p >= body_close:
            return body_close
        depth, k = 0, p
        while k < body_close:
            ch = m[k]
            if ch in "([{":
                depth += 1
            elif ch in ")]}":
                depth -= 1
                if depth < 0:
                    return p
            elif ch == ";" and depth == 0:
                break
            elif ch == "{" and depth == 0:
                return p
            k += 1
        if k >= body_close or not is_decl(m[p:k]):
            return p
        p = k + 1


def statement_end(m, p, limit):
    """offset just after the statement/opener that starts or contains offset p (`;` or `{` at depth 0)"""
    depth = 0
    k = p
    while k < limit:
        ch = m[k]
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth -= 1
        elif depth == 0 and ch == ";":
            return k + 1
        elif depth == 0 and ch == "{":
            if prev_sig(m, k) in "=,({":
                k = match_close(m, k, "{", "}")
            else:
                return k + 1
        elif depth == 0 and ch == "}":
            raise SpecError("statement not terminated before a closing brace")
        k += 1
    raise SpecError("statement not terminated")


# ------------------------------------------------------------------------------------------ points
class Ins:
    def __init__(self, offset, text, point, seq, mid=False, kind=""):
        self.offset, self.text, self.point, self.seq, self.mid, self.kind = offset, text, point, seq, mid, kind
        self.new_line = 0


def check_fmt(fmt, args, where):
    need = 0
    for mt in CONV_RE.finditer(fmt):
        if mt.group(0) == "%%":
            continue
        need += 1 + (mt.group(1) == "*") + (mt.group(2) == "*")
    if need != len(args):
        raise SpecError(f"{where}: fmt has {need} conversion(s), args has {len(args)}")
    for k, a in enumerate(args):
        if a.startswith("bits:") and not re.search(r"%[-+ #0]*\d*[xXu]", fmt):
            raise SpecError(f"{where}: arg {k} uses bits: but fmt has no %x/%u")


def cast_arg(a):
    mt = re.match(r"^(bits|f|u|i|p):(?!:)\s*(.*)$", a, re.S)
    return CAST[mt.group(1)].format(mt.group(2)) if mt else a


def c_escape(s):
    if "\n" in s:
        raise SpecError("fmt must not contain a newline (the macro adds it)")
    return s.replace("\\", "\\\\").replace('"', '\\"')


def wrap_call(prefix, head, args, ind):
    """`prefix(head, args...);` on one line when short, else args wrapped under the first argument"""
    one = f"{ind}{prefix}({', '.join([head] + args)});"
    if len(one) <= 118:
        return [one]
    lines, cur = [], f"{ind}{prefix}({head},"
    pad = ind + "    "
    for k, a in enumerate(args):
        piece = a + ("," if k < len(args) - 1 else ");")
        if len(cur) + 1 + len(piece) > 118 and cur.strip():
            lines.append(cur)
            cur = pad + piece
        else:
            cur += " " + piece
    lines.append(cur)
    return lines


def build_block(pt, ind):
    """C text (lines) of one point, wrapped in #ifndef __MWERKS__"""
    L = ["#ifndef __MWERKS__", f"{ind}/* mktrace {pt['site']} (diagnostic, not original code) */"]
    if pt.get("code") is not None:
        raw = pt["code"].strip("\n").split("\n")
        pad = min((len(x) - len(x.lstrip()) for x in raw if x.strip()), default=0)
        L += [(ind + x[pad:]).rstrip() for x in raw]
    elif pt.get("bump"):
        L += [f"{ind}FZGX_TRACE_EPOCH_BUMP();"]
    else:
        args = [cast_arg(a) for a in pt["args"]]
        ep, every = pt.get("epoch"), pt.get("every")
        if isinstance(ep, str) and ep.startswith("every:"):
            every, ep = int(ep[6:]), None
        site, cap = f'"{pt["site"]}"', pt["cap"]
        fmt = f'"{c_escape(pt["fmt"])}"'
        pre = pt.get("pre")
        cond = pt.get("cond")
        inner = ind + ("    " if (pre or cond) else "")
        if ep:
            call = wrap_call("FZGX_TR_EP", f"{site}, {ep}, {every or 1}, {cap}, {fmt}", args, inner)
        elif every:
            call = wrap_call("FZGX_TR_EVERY", f"{site}, {every}, {cap}, {fmt}", args, inner)
        else:
            call = wrap_call("FZGX_TR", f"{site}, {cap}, {fmt}", args, inner)
        if cond:
            L.append(f"{ind}if ({cond}) {{")
        elif pre:
            L.append(f"{ind}{{")
        for x in (pre or "").strip("\n").split("\n") if pre else []:
            L.append((inner + x.strip()).rstrip())
        L += call
        if cond or pre:
            L.append(f"{ind}}}")
    L.append("#endif")
    return "\n".join(L) + "\n"


def locate(pt, text, m, warnings):
    """-> list of (offset, indent, mid) insertion places of the point"""
    anchor = pt.get("anchor", "entry")
    fn = pt.get("function")
    where = f"{pt['file']}:{fn or ''}"
    if anchor in ("file-top", "file-end"):
        if anchor == "file-end":
            return [(len(text), "", False)]
        inc = [mt for mt in re.finditer(r"^[ \t]*#[ \t]*include\b.*\n", text, re.M)]
        return [(inc[-1].end() if inc else 0, "", False)]
    if not fn:
        raise SpecError(f"{where}: anchor {anchor!r} needs a function")
    sig, bo, bc = find_function(m, fn, pt.get("occurrence"))
    if anchor == "function-before":
        return [(sig, "", False)]
    if anchor == "function-after":
        e = line_end(text, bc)
        return [(min(e + 1, len(text)), "", False)]
    if anchor == "top":
        if m[bo + 1:line_end(m, bo)].strip():
            raise SpecError(f"{where}: code follows the opening brace on its line")
        return [(line_end(text, bo) + 1, "    ", False)]
    if anchor == "entry":
        p = leading_decls_end(m, bo, bc)
        if p == bc:
            return [(line_start(text, bc), "    ", False)]
        if m[line_start(m, p):p].strip():
            raise SpecError(f"{where}: first statement does not start its line")
        return [(line_start(text, p), indent_at(text, p), False)]
    if anchor == "end":
        if m[line_start(m, bc):bc].strip():
            raise SpecError(f"{where}: closing brace shares its line")
        return [(line_start(text, bc), indent_at(text, bc) + "    ", False)]
    if anchor == "before-return":
        res = []
        for mt in re.finditer(r"\breturn\b", m[bo:bc]):
            p = bo + mt.start()
            ln = line_of(text, p)
            if m[line_start(m, p):p].strip() or prev_sig(m, p) not in ";{}:":
                warnings.append(f"{where}: return at line {ln} skipped (unbraced or not at line start)")
                continue
            res.append((line_start(text, p), indent_at(text, p), False))
        if not res:
            raise SpecError(f"{where}: no usable return")
        return res
    # text / line anchors
    if isinstance(anchor, dict):
        kind = next(iter(k for k in ("after", "before", "line") if k in anchor), None)
        if kind is None:
            raise SpecError(f"{where}: anchor object needs after/before/line")
        val = anchor[kind]
    else:
        kind, val = "after", anchor
    if kind == "line":
        lines = text.split("\n")
        if not 1 <= val <= len(lines):
            raise SpecError(f"{where}: line {val} out of range")
        p = sum(len(x) + 1 for x in lines[:val - 1])
        p = next_sig(m, p)
        if not bo < p < bc:
            raise SpecError(f"{where}: line {val} is outside {fn}")
        pos = p
    else:
        hits = [mt.start() for mt in re.finditer(re.escape(val), text[bo:bc])]
        nth = pt.get("nth")
        if not hits:
            raise SpecError(f"{where}: anchor text not found in {fn}: {val!r}")
        if len(hits) > 1 and nth is None:
            raise SpecError(f"{where}: anchor text found {len(hits)} times in {fn}: {val!r} (set \"nth\")")
        pos = bo + hits[(nth or 1) - 1]
    if kind == "before":
        ls = line_start(m, pos)
        if m[ls:pos].strip():
            raise SpecError(f"{where}: `before` text must start its line: {val!r}")
        k = ls - 1
        while k >= 0 and m[k].isspace():
            k -= 1
        if k >= 0 and m[k] not in ";{}:":
            raise SpecError(f"{where}: `before` {val!r} sits in an unbraced if/else/do body")
        return [(ls, indent_at(text, pos), False)]
    end = statement_end(m, pos, bc)
    nk = next_sig(m, end)
    if m.startswith("else", nk) and m[end - 1] == ";":
        raise SpecError(f"{where}: inserting after {val!r} would split an if/else")
    ind = indent_at(text, pos) + ("    " if m[end - 1] == "{" else "")
    eol = line_end(m, end)
    if m[end:eol].strip():
        return [(end, ind, True)]
    return [(min(eol + 1, len(text)), ind, False)]


def instrument(text, points):
    """-> (new_text, inserts, warnings)"""
    m = mask(text)
    warnings, ins, seq, first_scope = [], [], 0, None
    for pt in points:
        fn, anchor = pt.get("function"), pt.get("anchor", "entry")
        for off, ind, mid in locate(pt, text, m, warnings):
            block = build_block(pt, ind)
            ins.append(Ins(off, ("\n" + block) if mid else block, pt, seq, mid))
            seq += 1
            scope = off if (not fn or anchor in ("file-top", "file-end")) else find_function(m, fn, pt.get("occurrence"))[0]
            first_scope = scope if first_scope is None else min(first_scope, scope)
    ins.append(Ins(first_scope, '#ifndef __MWERKS__\n#include "fzgx_trace.h"\n#endif\n', None, -1, kind="include"))
    ins.sort(key=lambda i: (i.offset, i.seq))
    out, last, nl = [], 0, 0
    for i in ins:
        out.append(text[last:i.offset])
        nl += out[-1].count("\n")
        i.new_line = nl + 1 + (1 if i.mid else 0)
        out.append(i.text)
        nl += i.text.count("\n")
        last = i.offset
    out.append(text[last:])
    return "".join(out), ins, warnings


# --------------------------------------------------------------------------------------- spec / git
def load_spec(path):
    spec = json.loads(Path(path).read_text())
    defaults = spec.get("defaults", {})
    pts, per_fn = [], {}
    for n, raw in enumerate(spec.get("points", [])):
        pt = {**defaults, **raw}
        w = f"point {n}"
        f = pt.get("file")
        if not f or not f.endswith(".c") or not f.startswith("src/") or f.endswith("_regional.c"):
            raise SpecError(f"{w}: file must be a src/**.c file and not *_regional.c ({f!r})")
        if pt.get("code") is None and not pt.get("bump") and "fmt" not in pt:
            raise SpecError(f"{w}: needs fmt, code or bump")
        if "fmt" in pt:
            pt.setdefault("args", [])
            check_fmt(pt["fmt"], pt["args"], w)
        key = (f, pt.get("function") or "")
        per_fn[key] = per_fn.get(key, 0) + 1
        site = pt.get("site") or f"{pt.get('function') or Path(f).stem}:{per_fn[key]}"
        pt["site"] = re.sub(r"[^A-Za-z0-9_.:#-]", "_", site)
        pt["cap"] = int(pt.get("cap", 10))
        pt["_n"] = n
        pts.append(pt)
    if not pts:
        raise SpecError("no points")
    return spec, pts


def git_show(rev, path):
    p = subprocess.run(["git", "show", f"{rev}:{path}"], capture_output=True)
    if p.returncode:
        return None
    return p.stdout.decode("utf-8", "replace")


def write_tree(root, files):
    for rel, text in files.items():
        p = Path(root) / rel
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_text(text)


def git_diff(a_root, b_root, rel, a_exists=True):
    if not a_exists:
        body = (Path(b_root) / rel).read_text()
        lines = body.split("\n")
        if lines and lines[-1] == "":
            lines.pop()
        out = [f"diff --git a/{rel} b/{rel}", "new file mode 100644", "--- /dev/null", f"+++ b/{rel}",
               f"@@ -0,0 +1,{len(lines)} @@"] + ["+" + x for x in lines]
        return "\n".join(out) + "\n"
    p = sh(["git", "diff", "--no-index", "--no-color", "-U3", "--", f"a/{rel}", f"b/{rel}"], cwd=os.path.dirname(a_root))
    if p.returncode not in (0, 1):
        raise SpecError("git diff failed: " + p.stderr)
    head, sep, rest = p.stdout.partition("\n@@")
    head = head.replace(f"a/a/{rel}", f"a/{rel}").replace(f"b/b/{rel}", f"b/{rel}")
    return head + sep + rest


def apply_check(root, patch, label, exclude=()):
    p = sh(["git", "apply", "--check", "--whitespace=nowarn", *[f"--exclude={e}" for e in exclude], patch], cwd=root)
    return (p.returncode == 0, (p.stderr or p.stdout).strip(), label)


def mirror(real, tmp, repl, prefix=()):
    """tmp mirrors real: every entry symlinked except the paths of `repl` ({relative path: text})"""
    tmp.mkdir(parents=True, exist_ok=True)
    here = {r[len(prefix)] for r in repl if len(r) > len(prefix) and r[:len(prefix)] == prefix}
    for e in real.iterdir():
        if e.name in here:
            continue
        (tmp / e.name).symlink_to(e.resolve())
    for name in here:
        full = prefix + (name,)
        if full in repl:
            (tmp / name).write_text(repl[full])
        else:
            mirror(real / name, tmp / name, repl, full)


WARN_RE = re.compile(r":(\d+):\d+: warning: (.*)$")


def compile_check(files, header_text, port, tmp, ppc):
    """files {rel: text}: gccone.sh in a mirror tree; -> list of (file, status, detail)"""
    root = Path(tmp) / "cc"
    repl = {tuple(Path(rel).relative_to("src").parts): t for rel, t in files.items()}
    mirror(ROOT / "src", root / "src", repl)
    mirror(ROOT / "include", root / "include", {("fzgx_trace.h",): header_text})
    (root / "build/GFZE01").mkdir(parents=True)
    (root / "build/GFZE01/include").symlink_to((ROOT / "build/GFZE01/include").resolve())
    env = dict(os.environ, FZGX_PORT=port)
    res = []
    for rel in sorted(files):
        p = sh([str(ROOT / "tools/portable/gccone.sh"), "--warn", rel], cwd=root, env=env)
        ok = p.stdout.startswith("OK")
        res.append((f"gcc {rel}", "OK" if ok else "FAIL", "" if ok else p.stdout.strip()[:1500], p.stdout))
        if ppc:
            cmd = ["clang", "--target=powerpc-none-eabi", "-fsyntax-only", "-std=gnu11", "-ffreestanding",
                   "-nostdinc", "-fno-builtin", "-fdeclspec", "-Wno-everything", "-I", str(root / "include"),
                   "-I", port + "/build/probe/include", "-DBUILD_VERSION=0", "-DVERSION_GFZE01", "-DNDEBUG=1",
                   str(root / rel)]
            q = sh(cmd, cwd=root)
            res.append((f"ppc32 {rel}", "OK" if q.returncode == 0 else "FAIL(info)", (q.stderr or q.stdout)[:800], ""))
    return res


def neutral_check(files, base, header_text, port, tmp):
    """cpp -D__MWERKS__ of the patched and of the base text must be identical (the trace is invisible to MWCC)"""
    gcc = (os.environ.get("DEVKITA64") or "/opt/devkitpro/devkitA64") + "/bin/aarch64-none-elf-gcc"
    res = []
    for k, (tag, texts) in enumerate((("new", files), ("old", base))):
        root = Path(tmp) / ("cpp_" + tag)
        mirror(ROOT / "src", root / "src", {tuple(Path(r).relative_to("src").parts): t for r, t in texts.items()})
        mirror(ROOT / "include", root / "include", {("fzgx_trace.h",): header_text})
        res.append(root)
    for rel in sorted(files):
        outs = []
        for root in res:
            cmd = [gcc, "-E", "-P", "-D__MWERKS__", "-std=gnu11", "-nostdinc", "-ffreestanding", "-I", str(root / "include"),
                   "-I", str(Path(tmp) / "cc/.fzgx/portable/port_include/GFZE01"), "-I", port + "/src/compat",
                   "-DBUILD_VERSION=0", "-DVERSION_GFZE01", "-DNDEBUG=1", "-D__declspec(x)=", str(root / rel)]
            p = sh(cmd)
            if p.returncode:
                outs = None
                break
            outs.append(p.stdout)
        if outs is None:
            yield rel, "info", "cpp failed (check skipped)"
        else:
            yield rel, outs[0] == outs[1], "" if outs[0] == outs[1] else "preprocessed text differs under -D__MWERKS__"


def main():
    args = sys.argv[1:]
    if not args or "-h" in args or "--help" in args:
        sys.exit(__doc__)

    def opt(name, default=None):
        return args[args.index(name) + 1] if name in args else default

    spec_path, out_path = args[0], opt("--out")
    if not out_path:
        sys.exit("--out PATCH is required")
    rev = opt("--base", "HEAD")
    port = os.path.realpath(os.environ.get("FZGX_PORT") or ".fzgx/portable/port")
    try:
        spec, points = load_spec(spec_path)
        files = sorted({p["file"] for p in points})
        base = {}
        for f in files:
            t = git_show(rev, f)
            if t is None:
                raise SpecError(f"{f}: not in {rev}")
            base[f] = t
        header_in_base = git_show(rev, HEADER) is not None
        want_header = "--no-header" not in args and not header_in_base
        header_text = git_show(rev, HEADER) if header_in_base else (Path(HEADER).read_text() if (ROOT / HEADER).exists() else None)
        if header_text is None:
            raise SpecError(f"{HEADER} exists neither in the working tree nor in {rev}")
        new, allins, warnings = {}, {}, []
        for f in files:
            new[f], allins[f], w = instrument(base[f], [p for p in points if p["file"] == f])
            warnings += w
    except SpecError as e:
        sys.exit(f"mktrace: {e}")

    tmp = tempfile.TemporaryDirectory(prefix="mktrace_", dir=opt("--tmp"))
    t = Path(tmp.name)
    write_tree(t / "a", base)
    write_tree(t / "b", new)
    if want_header:
        write_tree(t / "b", {HEADER: header_text})
    diffs = []
    for rel in sorted(new):
        diffs.append((rel, git_diff(str(t / "a"), str(t / "b"), rel)))
    if want_header:
        diffs.append((HEADER, git_diff(str(t / "a"), str(t / "b"), HEADER, a_exists=False)))
    patch = "".join(d for _, d in sorted(diffs))
    Path(out_path).write_text(patch)
    pfile = str(Path(out_path).resolve())

    rows, bad = [], 0

    def add(name, ok, detail=""):
        nonlocal bad
        rows.append((name, "OK" if ok is True else ok if isinstance(ok, str) else "FAIL", detail))
        if ok is False:
            bad += 1

    chk = t / "chk_base"
    write_tree(chk, base)
    ok, msg, _ = apply_check(chk, pfile, "base")
    add(f"git apply --check @{rev} ({len(base)} file(s))", ok, msg)
    tree_ok = False
    if "--no-tree-check" not in args:
        wt = {}
        for f in files:
            wt[f] = (ROOT / f).read_text() if (ROOT / f).exists() else None
        missing = [f for f, v in wt.items() if v is None]
        if missing:
            add("git apply --check working tree", False, "missing in the working tree: " + ", ".join(missing))
        else:
            tchk = t / "chk_tree"
            write_tree(tchk, wt)
            # the header the patch adds may already be in the tree (untracked, not yet committed): copy it so the
            # check meets the same "already exists" refusal as the real apply
            if want_header and (ROOT / HEADER).exists():
                write_tree(tchk, {HEADER: (ROOT / HEADER).read_text()})
                if (ROOT / HEADER).read_text() == header_text:
                    excl = (HEADER,)
                    hint = f"{HEADER} is already in the tree (identical): apply with --exclude={HEADER}"
                else:
                    excl = ()
                    hint = f"{HEADER} exists in the working tree and differs from the one the patch adds"
            else:
                excl, hint = (), ""
            tree_ok, msg, _ = apply_check(tchk, pfile, "tree", excl)
            add("git apply --check working tree" + (f" (--exclude={HEADER})" if excl else ""),
                True if tree_ok else ("FAIL(allowed)" if "--allow-tree-fail" in args else False), msg or hint)
    if "--no-compile" not in args and ok:
        src_root = t / "chk_tree" if tree_ok else chk
        sh(["git", "apply", "--whitespace=nowarn", *([f"--exclude={HEADER}"] if (src_root / HEADER).exists() and want_header else []), pfile], cwd=src_root)
        patched = {f: (src_root / f).read_text() for f in files}
        hdr = (src_root / HEADER).read_text() if (src_root / HEADER).exists() else header_text
        # inserted line ranges (of the REV text patched; offsets differ in the tree copy, so match by content)
        for name, st, det, full in compile_check(patched, hdr, port, str(t), "--ppc" in args):
            if name.startswith("gcc") and st == "OK":
                mine, inside = set(), False
                for k, ln in enumerate(patched[name[4:]].split("\n"), 1):
                    if ln.strip() == "#ifndef __MWERKS__":
                        inside = None
                    elif inside is None:
                        inside = "mktrace " in ln or 'include "fzgx_trace.h"' in ln
                    elif ln.strip() == "#endif":
                        inside = False
                    if inside or inside is None:
                        mine.add(k)
                ws = [ln.strip() for ln in full.splitlines()
                      if (mt := WARN_RE.search(ln)) and int(mt.group(1)) in mine]
                add(name, not ws, "\n".join(ws[:10]))
            elif name.startswith("ppc32"):
                add(name, True if st == "OK" else "info", det)
            else:
                add(name, False, det)

    if "--no-compile" not in args and ok:
        orig = wt if tree_ok else base
        for rel, st, det in neutral_check(patched, orig, hdr, port, str(t)):
            add(f"mwcc-neutral {rel}", st, det)

    # ------------------------------------------------------------------------------------ summary
    sites = [f"# mktrace {spec.get('name', '')} base={rev} patch={pfile}"]
    for f in files:
        for i in allins[f]:
            if i.point is None:
                sites.append(f"{f}:{i.new_line}  include fzgx_trace.h")
                continue
            p = i.point
            kind = "code" if p.get("code") is not None else "bump" if p.get("bump") else "trace"
            ep = p.get("epoch") or ""
            extra = f"cap={p['cap']}" + (f" epoch={ep}" if ep else "") + (f" every={p['every']}" if p.get("every") else "")
            if kind == "trace":
                extra += f" fmt={p['fmt'][:60]!r}"
            sites.append(f"{f}:{i.new_line}  {p.get('function') or '-'}  {p.get('anchor', 'entry') if isinstance(p.get('anchor', 'entry'), str) else json.dumps(p['anchor'])}  [{p['site']}] {kind} {extra}")
    sites += [f"warning: {w}" for w in warnings]
    Path(out_path + ".sites.txt").write_text("\n".join(sites) + "\n")
    print("\n".join(sites))
    print()
    w = max(len(r[0]) for r in rows)
    for n, s, d in rows:
        print(f"{n:<{w}}  {s:<14} {d.splitlines()[0] if d else ''}")
    for n, s, d in rows:
        if s not in ("OK", "info") and len(d.splitlines()) > 1:
            print(f"\n--- {n}\n{d}")
    print(f"\nmktrace: {'FAIL' if bad else 'OK'} ({bad} failing check(s)); {len(points)} point(s) -> {out_path}")
    tmp.cleanup()
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
