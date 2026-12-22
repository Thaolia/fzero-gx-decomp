#!/usr/bin/env python3
"""A POINTER-WIDTH VALUE STORED INTO A 32-BIT (OR NARROWER) INTEGER (round 17; class: implicit narrowing; witness M-171, a980f850).

`fn_800678E4` read `u32 end; end = lbl_801A6C80->unk_104[i - 1] + *arg0;` with `unk_104` an `uptr[16]` and stored `end` back into the
`uptr` table: the address lost its upper half on LP64 (0x2002f0260 became 0x2f0260) and the PAL run faulted. `trunc_audit.py` needs a pointer
expression and a cast, `lp64_audit.py` lists conversions without ranking them: nothing said "this narrowing feeds a pointer-width store".
Under MWCC `long`, `uptr`, `sptr` and pointers are 32 bits, so the text is right there; on LP64 every such store cuts 32 bits.

The baseline is GCC's own `-Wconversion` with the port's flags (portflags.py, devkitA64 gcc, `-fsyntax-only`, the version's defines): a warning
"conversion from <64-bit integer type> to <narrower type> may change value" IS the finding; nothing else is a row. Float destinations are kept
(a pointer-width integer converted to `f32` is as lossy), sign-only warnings (-Wsign-conversion) and `long long` sources (64 bits under MWCC too)
are not rows. Each warning becomes a ROW with
  dest    where the narrow value lands: `variable NAME`, `member LHS`, `parameter CALLEE#N`, `return`
  expr    the source expression text: the assignment right-hand side / call argument / return operand found from the warning's column (the
          caret of -Wconversion is the START of the converted expression; a warning inside a macro is read at the outermost expansion site)
  fn      the function GCC names; file:line the place; key `DEST = EXPR` (whitespace collapsed), the triage key
  cls     offset  (info)  the expression is a CONSTANT by construction: only numbers, sizeof/offsetof/`&((T *)0)->m`/macros that expand to them,
                          integer casts and arithmetic; or the difference of two `&BASE->member` terms of one BASE. Anything not provable is not `offset`.
          index   (low)   a pointer difference: `(uptr)a - (uptr)b`, `(u8 *)a - (u8 *)b`: a distance, bounded by the objects, not an address.
          value   (high / med) anything else (an expression with a size constant next to ordinary leaves, `i * sizeof(T)`, `v7 + SND_OFS(x)`, carries
                          the note `size constant ...`: the 64-bit type is size_t's and the leaf types are not known to the tool, so it is `med`, never closed). Evidence is `strong` or `weak`: strong = the text takes an address that is not dereferenced (an `&x`,
                          a cast to a pointer type of a non-literal, `(uptr)` of an address / a call), a leaf that is a member / global DECLARED
                          `uptr`/`sptr` (the M-171 `unk_104`), or a leaf local one of whose assignments in the function takes an address; weak = GCC's
                          source type is the typedef `uptr`/`sptr` (the lifter types plain integer registers so), a local leaf declared so, `(uptr)`
                          of a plain value. high = strong evidence AND the narrow value is not a dead end (a member / parameter / return destination, or a
                          variable later read as the right-hand side of a store to memory, a call argument, a return operand or under a pointer cast: the
                          M-171 shape, `end` stored into the `uptr` table); a constant that GCC proves loses upper bits (`changes value from '2002f0260' to ...`: more than 32 bits) is high, one that only turns signed is med.
                          med = the rest. Arguments of calls, sizeof/offsetof arguments and dereferenced casts (`*(u32 *)&x`, `((T *)p)->m`) are not evidence.
  ptrwidth, defs, uses   the evidence, the assignments of the local leaves (`def LINE: v0 = rhs`) and the later reads of a `variable` destination (`later LINE
          kind: statement`), so that a triage entry can quote them.
Rows of class `offset` are `info`; every other row is open until `narrow_triage.json` clears it (file, fn, key, verdict harmless|fixed|held,
why): `harmless` needs the arithmetic (the value, its range, why 32 bits are enough on LP64). Limits: the tool reads TEXT, not types: it does not know
whether a leaf variable is 32 or 64 bits (GCC's message type is the only hint, and GCC drops a typedef name when the operands mix), it does not follow
a value through two narrow locals, and a macro that hides the store is read at its use site.

  python3 tools/portable/narrow_audit.py [--version GFZP01] [--jobs N] [--json OUT] [--all] [--no-triage] [FILE.c ...]
  python3 tools/portable/narrow_audit.py --rev REV --only FILE.c [--only ...]   audit the text `git show REV:src/FILE.c` (a pre-fix text)
  python3 tools/portable/narrow_audit.py --text FILE --as REL.c                 audit FILE's text as if it were src/REL.c
  python3 tools/portable/narrow_audit.py --check-triage [--version V] [FILE.c ...]   entries of narrow_triage.json that match no row (exit 1)
  python3 tools/portable/narrow_audit.py --selftest                              inline cases + the M-171 witness (exit 1 on a miss)

Default scan set: every C file `version_manifest.py` lists for the version (files + arm_files, asm units left out), each compiled as ONE translation
unit (a `*_regional.c` too, as `gccone.sh --whole` does); FILE.c narrows it (path under src/, or a bare name). --version GFZE01 / GFZJ01 work the same
way (JP is unverified: its rows are information). A header's rows are reported once, under the header. --all also lists the `offset` rows.
A `*_regional.c` file that does not compile as one unit (it is a collection of fragments the build compiles one object each: eight of them under JP flags) is compiled
as its fragment units for the version (`fragment_texts`); its rows are the fragments' (the file and the function name them, the line is the unit's). A file that does
not compile at all (or whose fragment units do not) is ONE ROW of class `uncompilable` (key `does not compile`, the compiler's first error in the listing and in --json
`error`), never an abort: its narrowing rows are missing, so the row is open (med) for GFZE01 / GFZP01 and information for GFZJ01 (JP is unverified). The two files the port replaces (dol/os/OSLink.c, dol/av/mmu.c) and the data units that include
a generated assets/*.inc are skipped, not rows.
Triage entries have no version: --check-triage judges only the entries of files the run scanned, and a row that exists in one version only (a PAL arm
of sasnd_core.c, a USA-only file under PAL) is STALE in the other: read the list for the version the entries were written for (GFZP01, the default).
Exit status: 1 when a row is open (not `offset` / information, not triaged) or, with --check-triage / --selftest, a stale entry / a failed case; 2 a bad
argument or a missing input; 0 otherwise.
"""
import json
import os
import re
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
if __name__ == "__main__":
    import _usage
    _usage.check_options(sys.argv, __doc__, [__file__])

ROOT = HERE.parents[1]
TRIAGE = HERE / "narrow_triage.json"
GCC = os.path.join(os.environ.get("DEVKITA64", "/opt/devkitpro/devkitA64"), "bin", "aarch64-none-elf-gcc")
VERDICTS = ("harmless", "fixed", "held")
# retail-only code the port replaces with host code (inline asm, the disc image as data): not compiled by the port either (trunc_audit.py lists the same two)
UNCOMPILABLE_KEY = "does not compile"
PORT_REPLACED = {"dol/os/OSLink.c", "dol/av/mmu.c"}
WARN_FLAGS = ["-Wconversion", "-Wno-sign-conversion", "-Wno-float-conversion", "-fsyntax-only", "-fdiagnostics-column-unit=byte",
              "-fno-diagnostics-show-caret", "-fmessage-length=0", "-fdiagnostics-color=never"]

WARNING = re.compile(r"^(?P<file>.+?):(?P<line>\d+):(?P<col>\d+): warning: conversion from (?P<frm>'[^']*'(?: \{aka '[^']*'\})?) "
                     r"to (?P<to>'[^']*'(?: \{aka '[^']*'\})?) may change value \[-Wconversion\]$")
OVERFLOW = re.compile(r"^(?P<file>.+?):(?P<line>\d+):(?P<col>\d+): warning: (?:unsigned )?conversion from (?P<frm>'[^']*'(?: \{aka '[^']*'\})?) "
                      r"to (?P<to>'[^']*'(?: \{aka '[^']*'\})?) changes value from '(?P<was>-?\d+)' to '(?P<now>-?\d+)' \[-W(?:overflow|conversion)\]$")
NOTE = re.compile(r"^(?P<file>.+?):(?P<line>\d+):(?P<col>\d+): note: in expansion of macro '(?P<macro>\w+)'$")
INFUNC = re.compile(r"^(?P<file>.+?): In function '(?P<fn>[^']+)':$")
TOPLEVEL = re.compile(r"^(?P<file>.+?): At top level:$")
TYPE = re.compile(r"'([^']*)'(?: \{aka '([^']*)'\})?")


def underlying(t):
    """('uptr', 'long unsigned int') of GCC's `'uptr' {aka 'long unsigned int'}`: (name as written, canonical type)."""
    m = TYPE.match(t)
    return m.group(1), (m.group(2) or m.group(1))


def is_wide_source(canon):
    """a `long` based integer: 64 bits on LP64 and 32 under MWCC (uptr, sptr, size_t, ptrdiff_t, a `long` field). `long long` is 64 bits in both."""
    return canon in ("long int", "long unsigned int")


def is_narrow_dest(canon):
    return not re.search(r"\blong\b|\*|\bdouble\b", canon)


# ---------------------------------------------------------------------------------------------------------------- compiling

def host_flags(tree, version):
    """The port's GCC flags (portflags.py) plus the include directories gccone.sh uses and the warning set of this audit."""
    import portflags
    inc = tree / ".fzgx" / "portable" / "port_include" / version
    sdk = tree / "build" / version / "include" / "sdk_addresses.h"
    if not (inc / "sdk_addresses.h").exists():
        if not sdk.exists():
            raise RuntimeError(f"{inc}/sdk_addresses.h and {sdk} are missing (run configure.py, or tools/portable/gccone.sh once)")
        inc.mkdir(parents=True, exist_ok=True)
        (inc / "sdk_addresses.h").write_bytes(sdk.read_bytes())
    port = tree / ".fzgx" / "portable" / "port"
    flags = portflags.gcc_flags(arch="aarch64", version=version, port=str(port) if port.is_dir() else None, exclude=("-w",))
    return flags + ["-I", str(tree / "include"), "-I", str(inc), *WARN_FLAGS]


def run_gcc(tree, flags, rel, text=None, extra=()):
    """gcc on src/REL (or on `text` read as that file); -> (returncode, stderr, stdout)."""
    cmd = [GCC, *flags, *extra]
    if text is None:
        cmd.append(str(Path("src") / rel))
        r = subprocess.run(cmd, capture_output=True, text=True, errors="replace", cwd=tree)
    else:
        cmd += ["-I", str(tree / "src" / Path(rel).parent), "-x", "c", "-"]
        r = subprocess.run(cmd, input=f'# 1 "src/{rel}"\n' + text, capture_output=True, text=True, errors="replace", cwd=tree)
    return r.returncode, r.stderr, r.stdout


def parse_warnings(stderr, tree):
    """The narrowing warnings of one compile: [{file, line, col, fn, frm, to, macros: [(file, line, col, macro)]}]; files outside `tree` are dropped."""
    out, fn, last = [], "", None
    for ln in stderr.splitlines():
        m = INFUNC.match(ln)
        if m:
            fn = m.group("fn")
            continue
        if TOPLEVEL.match(ln):
            fn = ""
            continue
        m = WARNING.match(ln) or OVERFLOW.match(ln)
        if m:
            fname, fcanon = underlying(m.group("frm"))
            tname, tcanon = underlying(m.group("to"))
            last = None
            if is_wide_source(fcanon) and is_narrow_dest(tcanon):
                last = {"file": m.group("file"), "line": int(m.group("line")), "col": int(m.group("col")), "fn": fn, "from": fname, "from_canon": fcanon,
                        "to": tname, "to_canon": tcanon, "macros": [],
                        "overflow": [m.group("was"), m.group("now")] if "was" in m.groupdict() else None}
                out.append(last)
            continue
        if ": warning:" in ln or ": error:" in ln:
            last = None         # another warning (-Woverflow, ...): its notes are not ours
            continue
        m = NOTE.match(ln)
        if m and last is not None:
            last["macros"].append((m.group("file"), int(m.group("line")), int(m.group("col")), m.group("macro")))
    def rel(path):
        pp = Path(path)
        if not pp.is_absolute():
            return str(pp)
        try:
            return str(pp.relative_to(tree))
        except ValueError:
            return None
    keep = []
    for w in out:
        w["file"] = rel(w["file"])
        if w["file"] is None:
            continue
        w["macros"] = [(rel(f), ln, c, mac) for f, ln, c, mac in w["macros"]]
        if any(m[0] is None for m in w["macros"]):
            w["macros"] = [m for m in w["macros"] if m[0] is not None]
        keep.append(w)
    return keep


# ---------------------------------------------------------------------------------------------------------------- reading the source

COMMENT_STRING = re.compile(r"//[^\n]*|/\*.*?\*/|\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*'", re.S)
DIRECTIVE = re.compile(r"^[ \t]*#(?:[^\n]*\\\n)*[^\n]*", re.M)


def blank(s):
    return re.sub(r"[^\n]", " ", s)


def mask_text(text):
    """(nocomment, skel): same length as `text`; comments are blanked in both, string/char literals only in `skel` (their contents become `_`),
    and `skel` also blanks the preprocessor lines (a statement is never read across a `#if`)."""
    def nc(m):
        s = m.group(0)
        return blank(s) if s.startswith(("//", "/*")) else s

    def sk(m):
        s = m.group(0)
        if s.startswith(("//", "/*")):
            return blank(s)
        return s[0] + "_" * (len(s) - 2) + s[-1] if len(s) >= 2 else s
    return COMMENT_STRING.sub(nc, text), DIRECTIVE.sub(lambda m: blank(m.group(0)), COMMENT_STRING.sub(sk, text))


class Source:
    """One source file: text read as latin-1 so that GCC's byte columns are string offsets."""

    def __init__(self, text):
        self.text = text
        self.nocomment, self.skel = mask_text(text)
        self.starts = [0]
        for m in re.finditer(r"\n", text):
            self.starts.append(m.end())
        self._funcs = None

    def offset(self, line, col):
        if not 1 <= line <= len(self.starts):
            return None
        return min(self.starts[line - 1] + col - 1, len(self.text))

    def line_of(self, off):
        import bisect
        return bisect.bisect_right(self.starts, off)

    def directive_span(self, off):
        """(start, end) of the preprocessor line (continuations included) that holds `off`, else None."""
        for m in DIRECTIVE.finditer(self.text, max(0, self.starts[self.line_of(off) - 1] - 1)):
            if m.start() <= off < m.end():
                return m.start(), m.end()
            if m.start() > off:
                break
        return None

    def functions(self):
        """[(start, end)] of the depth-0 `{...}` blocks that follow a `)` (function bodies)."""
        if self._funcs is None:
            self._funcs, depth, start, is_fn = [], 0, 0, False
            for m in re.finditer(r"[{}]", self.skel):
                if m.group(0) == "{":
                    if depth == 0:
                        j = m.start() - 1
                        while j >= 0 and self.skel[j].isspace():
                            j -= 1
                        is_fn = j >= 0 and self.skel[j] == ")"
                        start = m.start()
                    depth += 1
                else:
                    depth = max(0, depth - 1)
                    if depth == 0 and is_fn:
                        self._funcs.append((start, m.end()))
        return self._funcs

    def function_end(self, off):
        for a, b in self.functions():
            if a <= off < b:
                return b
        return None


# ---------------------------------------------------------------------------------------------------------------- statements and slots

TOKEN = re.compile(r"\s+|[A-Za-z_]\w*|0[xX][0-9A-Fa-f]+\w*|\d[\w.]*|<<=|>>=|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||[-+*/%&|^]=|=|.", re.S)
ASSIGN_OPS = {"=", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<=", ">>="}
KEYWORD_PAREN = {"if", "while", "for", "switch"}
NOT_CALLEE = KEYWORD_PAREN | {"return", "sizeof", "case", "else", "do", "goto", "typeof", "__typeof__", "_Alignof", "__alignof__", "defined"}
CAST_PREFIX = re.compile(r"(?:\s|\(|[-+~!*&]|\([\w\s*]+\))*\Z")


def statement_bounds(skel, p):
    """(S, E): the statement around offset p of the masked text. Backwards to the nearest `;{}` outside balanced parentheses, forwards to the
    first depth-0 `;` (a closing parenthesis that nothing here opened ends it too: the header of a `for`)."""
    b, i = 0, p - 1
    while i >= 0:
        c = skel[i]
        if c == ")":
            b += 1
        elif c == "(":
            if b > 0:
                b -= 1
        elif c in ";{}" and b == 0:
            break
        i -= 1
    s = i + 1
    depth, j, n = 0, s, len(skel)
    while j < n:
        c = skel[j]
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
            if depth < 0 and j >= p:
                break
        elif c == ";" and depth <= 0 and j >= p:
            break
        if c == "{" and depth == 1 and j >= p and re.search(r"(?:\)|\belse|\bdo)\s*\Z", skel[max(s, j - 8):j]):
            break               # `if (...) {`: the header ends where the block opens
        j += 1
    return s, j


def parse_slots(t):
    """The places of statement text `t` where a value is converted: [(start, end, dest)], dest = ('assign', lhs, op) | ('arg', callee, index) | ('return',).
    A slot ends at the next comma / closing bracket of its own level; assignments chain (`a = b = c`)."""
    slots = []
    stack = [{"open": "", "start": 0, "lhs0": 0, "slots": [], "callee": None, "arg": 0, "q": 0, "kw": None}]
    last_closed = None
    prev = None                 # previous significant token: (text, start, end)
    seg_first = True            # nothing yet in the current root segment
    for m in TOKEN.finditer(t):
        tok = m.group(0)
        if tok.isspace():
            continue
        s, e = m.start(), m.end()
        f = stack[-1]
        if re.match(r"[A-Za-z_]", tok):
            if tok == "return" and f["open"] == "" and seg_first:
                slots.append([e, None, ("return",)])
                f["slots"].append(len(slots) - 1)
            elif tok in ("else", "do") and f["open"] == "":
                f["lhs0"] = e
            seg_first = False
        elif tok in "([{" and len(tok) == 1:
            callee = kw = None
            if tok == "(" and prev is not None:
                if re.match(r"[A-Za-z_]", prev[0]) and prev[0] not in NOT_CALLEE:
                    callee = prev[0]
                elif prev[0] in KEYWORD_PAREN:
                    kw = prev[0]
                elif prev[0] == ")" and last_closed and re.match(r"\s*\*|.*(?:->|\.|\[)", last_closed):
                    callee = "(*)"
            fr = {"open": tok, "start": e, "lhs0": e, "slots": [], "callee": callee, "arg": 0, "q": 0, "kw": kw}
            stack.append(fr)
            if callee:
                slots.append([e, None, ("arg", callee, 0)])
                fr["slots"].append(len(slots) - 1)
            seg_first = False
            prev = (tok, s, e)
            continue
        elif tok in ")]}" and len(tok) == 1:
            if len(stack) > 1:
                for k in f["slots"]:
                    slots[k][1] = s
                stack.pop()
                last_closed = t[f["start"]:s]
                if f["kw"]:
                    stack[-1]["lhs0"] = e
                    stack[-1]["q"] = 0
            prev = (tok, s, e)
            continue
        elif tok in (",", ";"):
            for k in f["slots"]:
                slots[k][1] = s
            f["slots"] = []
            if tok == "," and f["callee"]:
                f["arg"] += 1
                slots.append([e, None, ("arg", f["callee"], f["arg"])])
                f["slots"].append(len(slots) - 1)
            else:
                f["lhs0"] = e
            if tok == ";":
                seg_first = True
        elif tok in ASSIGN_OPS:
            slots.append([e, None, ("assign", t[f["lhs0"]:s], tok)])
            f["slots"].append(len(slots) - 1)
            f["lhs0"] = e
        elif tok == "?":
            f["q"] += 1
        elif tok == ":":
            if f["q"] > 0:
                f["q"] -= 1
            elif f["open"] == "":
                f["lhs0"] = e
        prev = (tok, s, e)
    for fr in stack:
        for k in fr["slots"]:
            slots[k][1] = len(t)
    return [(a, b if b is not None else len(t), d) for a, b, d in slots]


def pick_slot(slots, k, t):
    """The slot whose expression the warning's column starts: among the slots that contain k, the innermost one whose text before k is only
    parentheses / unary operators / casts; else the innermost one."""
    cand = [sl for sl in slots if sl[0] <= k < sl[1]]
    if not cand:
        return None
    pre = [sl for sl in cand if CAST_PREFIX.match(t[sl[0]:k])]
    return max(pre or cand, key=lambda sl: sl[0])


def norm(s):
    return re.sub(r"\s+", " ", s).strip()


DECL = re.compile(r"(?:(?:const|volatile|register|static|unsigned|signed|struct|union|enum)\s+)*[A-Za-z_]\w*[\s*]+([A-Za-z_]\w*)(?:\s*\[[^\]]*\])*\Z")


def dest_of(d):
    """('variable', NAME) / ('member', LHS) / ('parameter', CALLEE#N) / ('return', 'return') of a slot's dest tuple."""
    if d[0] == "return":
        return "return", "return"
    if d[0] == "arg":
        return "parameter", f"{d[1]}#{d[2]}"
    lhs = norm(d[1])
    m = DECL.match(lhs)
    if m and not lhs.startswith(("*", ".")):
        return "variable", m.group(1)
    if re.fullmatch(r"[A-Za-z_]\w*", lhs):
        return "variable", lhs
    return "member", lhs


def analyse_site(src, off):
    """At source offset `off` (a warning's column): -> dict(expr, dest_kind, dest, end) or None when no slot is found.
    `end` is the source offset where the expression ends (the later reads of a variable start there)."""
    ds = src.directive_span(off)
    if ds:                      # the warning is inside a `#define` line: read the line, without the directive keyword
        a, b = ds
        seg = src.skel[a:b]
        body = re.sub(r"^\s*#\s*define\s+\w+(?:\([^)]*\))?", lambda mm: " " * len(mm.group(0)), seg)
        s, e = a, b
        t = body
    else:
        s, e = statement_bounds(src.skel, off)
        t = src.skel[s:e]
    k = off - s
    slots = parse_slots(t)
    sl = pick_slot(slots, k, t)
    if sl is None:
        whole = norm(src.nocomment[s:e])
        return {"expr": whole, "cexpr": whole, "op": "=", "dest_kind": "unknown", "dest": "", "end": e, "site": (s, e)}
    a, b, d = sl
    kind, name = dest_of(d)
    rhs = norm(src.nocomment[s + a:s + b])
    op = d[2] if d[0] == "assign" else "="
    # a compound assignment converts `lhs OP rhs`: the left operand is a leaf of the value too
    cexpr = rhs if op == "=" else f"({norm(d[1])}) {op[:-1]} ({rhs})"
    return {"expr": rhs, "cexpr": cexpr, "op": op, "dest_kind": kind, "dest": name, "end": s + b, "site": (s, e), "slot": (s + a, s + b)}


# ---------------------------------------------------------------------------------------------------------------- classification

INT_WORDS = {"u8", "u16", "u32", "u64", "s8", "s16", "s32", "s64", "int", "unsigned", "signed", "short", "long", "char", "uptr", "sptr", "size_t",
             "ptrdiff_t", "const", "volatile", "f32", "f64", "float", "double", "bool", "BOOL", "intptr_t", "uintptr_t"}
OFFSET_FAMILY = {"sizeof", "offsetof", "__builtin_offsetof", "LAYOUT_OFFSETOF", "_Alignof", "__alignof__"}
CONST_OPS = {"+", "-", "*", "/", "%", "<<", ">>", "&", "|", "^", "~", "(", ")"}
HAND_OFFSETOF = re.compile(r"&\s*\(\s*\(\s*[A-Za-z_][\w\s]*\*\s*\)\s*0\s*\)(?:\s*(?:->|\.)\s*\w+|\s*\[[^\]]*\])+")
MEMBER_TERM = re.compile(r"&\s*([A-Za-z_]\w*(?:\s*\[[^\]]*\])*)\s*(?:->|\.)\s*([\w.\[\]]+(?:\s*->\s*\w+)*)")
POINTER_CAST = re.compile(r"\(\s*(?:const\s+|volatile\s+|struct\s+|union\s+|enum\s+)*[A-Za-z_]\w*(?:\s+\w+)*\s*\*+\s*\)|\(\s*(?:uptr|sptr)\s*\)")


def toks(s):
    return [m.group(0) for m in TOKEN.finditer(s) if not m.group(0).isspace()]


def match_paren(ts, i):
    """index of the `)` that closes the `(` at ts[i] (len(ts) when unbalanced)."""
    d = 0
    for j in range(i, len(ts)):
        if ts[j] == "(":
            d += 1
        elif ts[j] == ")":
            d -= 1
            if d == 0:
                return j
    return len(ts)


class Macros:
    """The macro table of the translation unit (`gcc -E -dM` with the compile's flags), read once and only when an expression needs it."""

    def __init__(self, loader):
        self._loader, self._t = loader, None

    def get(self):
        if self._t is None:
            self._t = {}
            try:
                for ln in self._loader().splitlines():
                    m = re.match(r"#define (\w+)(\(([^)]*)\))? ?(.*)$", ln)
                    if m:
                        self._t[m.group(1)] = (None if m.group(2) is None else [p.strip() for p in m.group(3).split(",") if p.strip()], m.group(4))
            except (OSError, RuntimeError):
                pass
        return self._t


def const_tokens(ts, macros, depth=0):
    """True when the token list is a constant expression by construction (see the class `offset`); strict: an unknown identifier is not constant."""
    i, n = 0, len(ts)
    if n == 0 or depth > 8:
        return False
    while i < n:
        t = ts[i]
        if t in OFFSET_FAMILY:
            if i + 1 < n and ts[i + 1] == "(":
                i = match_paren(ts, i + 1) + 1
                continue
            return False
        if re.match(r"(?:0[xX][0-9A-Fa-f]+|\d+)[uUlL]*\Z", t):
            i += 1
        elif t in CONST_OPS:
            i += 1
        elif t in INT_WORDS:
            i += 1
        elif re.match(r"[A-Za-z_]\w*\Z", t):
            body = macros.get().get(t)
            if body is None:
                return False
            params, text = body
            text = HAND_OFFSETOF.sub("0", text)
            if params is None:
                if not const_tokens(toks(text), macros, depth + 1):
                    return False
                i += 1
            else:
                if i + 1 >= n or ts[i + 1] != "(":
                    return False
                if not const_tokens(toks(text), macros, depth + 1) and not _params_only_in_offsets(toks(text), params, macros, depth + 1):
                    return False
                i = match_paren(ts, i + 1) + 1
        else:
            return False
    return True


def _params_only_in_offsets(ts, params, macros, depth):
    """a function-like macro body that is constant once its parameters (which sit inside sizeof/offsetof arguments) are skipped: SND_OFS(m)."""
    out, i = [], 0
    while i < len(ts):
        if ts[i] in OFFSET_FAMILY and i + 1 < len(ts) and ts[i + 1] == "(":
            j = match_paren(ts, i + 1)
            out.append("0")
            i = j + 1
        elif ts[i] in params:
            return False
        else:
            out.append(ts[i])
            i += 1
    return const_tokens(out, macros, depth)


def has_size_const(ts, macros, depth=0):
    """True when the tokens hold sizeof/offsetof (directly or through a macro): the source of a `size_t` typed sum."""
    for t in ts:
        if t in OFFSET_FAMILY:
            return True
        if depth < 6 and re.match(r"[A-Za-z_]\w*\Z", t) and t not in INT_WORDS:
            body = macros.get().get(t)
            if body is not None and (HAND_OFFSETOF.search(body[1]) or has_size_const(toks(body[1]), macros, depth + 1)):
                return True
    return False


def top_level_minus(s):
    """[(left, right)] split at the depth-0 binary minus of `s` (outer parentheses stripped), else None."""
    s = s.strip()
    while s.startswith("(") and match_paren(toks(s), 0) == len(toks(s)) - 1:
        s = s[1:-1].strip()
    depth, last = 0, None
    for m in re.finditer(r"[()\[\]]|->|-", s):
        c = m.group(0)
        if c in "([":
            depth += 1
        elif c in ")]":
            depth -= 1
        elif c == "-" and depth == 0:
            before = s[:m.start()].rstrip()
            if before and (before[-1].isalnum() or before[-1] in "_)]"):
                last = m.start()
    return (s[:last], s[last + 1:]) if last is not None else None


PTR_CAST_NONLIT = re.compile(r"\(\s*(?:const\s+|volatile\s+|struct\s+|union\s+|enum\s+)*[A-Za-z_]\w*(?:\s+\w+)*\s*\*+\s*\)" + r"\s*(?!\(?\s*(?:0[xX][0-9A-Fa-f]+|\d+)\b)")
OPERAND = re.compile(r"\s*&?\s*(?:\(|[A-Za-z_]\w*(?:\s*(?:->|\.)\s*\w+|\s*\[[^\]]*\])*)")


def _balanced_end(e, i):
    """index just after the `)` that closes the `(` at e[i]."""
    d = 0
    for j in range(i, len(e)):
        if e[j] == "(":
            d += 1
        elif e[j] == ")":
            d -= 1
            if d == 0:
                return j + 1
    return len(e)


def strip_noise(e):
    """`e` without what does not make the VALUE an address: dereferenced casts (`*(u32 *)&x`, `((T *)p)->m`, `((T *)p)[i]`), sizeof/offsetof arguments and
    the arguments of calls (the narrow value is the call's result, not its operands)."""
    for _ in range(40):
        e2, hit = e, False
        for m in PTR_CAST_NONLIT.finditer(e):
            pre = e[:m.start()].rstrip()
            wrap = len(pre) - len(pre.rstrip("("))
            pre2 = pre.rstrip("(").rstrip()
            om = OPERAND.match(e, m.end())
            if not om:
                continue
            end = _balanced_end(e, om.end() - 1) if om.group(0).endswith("(") else om.end()
            closers, k = 0, end
            while closers < wrap and k < len(e) and e[k:].lstrip().startswith(")"):
                k = e.index(")", k) + 1
                closers += 1
            after = e[k:].lstrip()
            deref = pre2.endswith("*") or after.startswith(("->", "[")) or (after.startswith(".") and not after[1:2].isdigit())
            if deref:
                start = len(pre2) - 1 if pre2.endswith("*") else m.start() - wrap
                e2 = e[:max(0, start)] + "0" + e[max(end, k):]
                hit = True
                break
        e = e2
        if not hit:
            break
    e = re.sub(r"\b(?:sizeof|offsetof|__builtin_offsetof|_Alignof|__alignof__)\s*\(", "sizeof_(", e)
    for _ in range(40):
        m = re.search(r"\bsizeof_\(", e)
        if not m:
            break
        e = e[:m.start()] + "0" + e[_balanced_end(e, m.end() - 1):]
    return e


CALL = re.compile(r"\b(?!(?:if|while|for|switch|return|sizeof)\b)[A-Za-z_]\w*\s*\(")


def strip_calls(e):
    for _ in range(40):
        m = CALL.search(e)
        if not m:
            break
        e = e[:m.start()] + "CALL()" + e[_balanced_end(e, m.end() - 1):]
    return e


def pointerish(e):
    """Evidence strings (`strong: ...` / `weak: ...`) that the text of an expression handles an address: an address-of or a cast to a pointer type of
    something that is not a literal (a fixed hardware address is not one) that is NOT dereferenced and not an argument of a call; a cast to uptr/sptr of
    an address or of a call. A cast to uptr/sptr of a plain value is weak."""
    out = []
    e = strip_noise(e)
    for m in re.finditer(r"\(\s*(?:uptr|sptr)\s*\)\s*(.*)", e):
        rest = m.group(1)
        if re.search(r"&(?!&)", rest) or re.match(r"\(*\s*[A-Za-z_]\w*\s*\(", rest) or PTR_CAST_NONLIT.search(rest):
            out.append("strong: cast to uptr/sptr of an address or a call")
        elif not re.match(r"\(?\s*(?:0[xX][0-9A-Fa-f]+|\d+)", rest):
            out.append("weak: cast to uptr/sptr of a plain value")
    e = strip_calls(e)
    if re.search(r"(?:^|[(,=+\-*/%<>?:!~|^&\s])&(?!&)\s*[A-Za-z_(]", e):
        out.append("strong: address-of")
    if PTR_CAST_NONLIT.search(e):
        out.append("strong: pointer cast")
    return list(dict.fromkeys(out))


def classify(expr, frm, macros):
    """-> (cls, ptrwidth: [evidence strings]) of a source expression and GCC's name of its type."""
    ptr = []
    e = HAND_OFFSETOF.sub("0", expr)
    ts = toks(e)
    sized = bool(HAND_OFFSETOF.search(expr)) or has_size_const(ts, macros)
    if const_tokens(ts, macros):
        return "offset", ["constant: " + ("offsetof/sizeof" if sized else "number")]
    parts = top_level_minus(expr)
    if parts:
        a, b = (MEMBER_TERM.search(p) for p in parts)
        if a and b and norm(a.group(1)) == norm(b.group(1)) and not re.search(r"[A-Za-z_]\w*\s*\(", HAND_OFFSETOF.sub("0", expr)):
            rest = [norm(MEMBER_TERM.sub("", p)) for p in parts]
            if all(re.fullmatch(r"(?:\(\s*[\w\s*]+\s*\)|\s)*", r) for r in rest):
                return "offset", ["difference of two members of " + norm(a.group(1))]
        if all(POINTER_CAST.search(p) or "&" in p for p in parts):
            return "index", ["pointer difference"]
    if frm in ("uptr", "sptr", "intptr_t", "uintptr_t"):
        ptr.append(f"weak: GCC source type {frm}")
    ptr += pointerish(e)
    if not ptr and sized:
        ptr.append(SIZE_NOTE)
    return "value", ptr


FORWARD = {"store", "call", "return", "cast"}
SIZE_NOTE = "note: size constant in a sum / product (the 64-bit type is size_t's; the leaf types are not proven)"


_MEMBER_PTR = {}


def member_ptr_index(tree):
    """{name: 'path:line'} of every `uptr NAME` / `sptr NAME` declaration in include/ (struct members and globals of the shared headers)."""
    if not _MEMBER_PTR:
        pat = re.compile(r"\b(?:uptr|sptr|intptr_t|uintptr_t)\s+\**\s*([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*[;,=)]")
        for h in sorted((tree / "include").rglob("*.h")):
            try:
                text = h.read_bytes().decode("latin-1")
            except OSError:
                continue
            for m in pat.finditer(text):
                _MEMBER_PTR.setdefault(m.group(1), f"{h.relative_to(tree)}:{text.count(chr(10), 0, m.start()) + 1}")
        _MEMBER_PTR["\0"] = ""
    return _MEMBER_PTR


def declares_ptr(text, name):
    m = re.search(r"\b(uptr|sptr|intptr_t|uintptr_t)\s+\**\s*" + re.escape(name) + r"\b", text)
    return m.group(1) if m else None


def leaf_evidence(expr, src, off, tree, macros):
    """-> (evidence, defs). The declarations of the identifiers the expression reads: a local / parameter declared `uptr`/`sptr` in the enclosing
    function (weak: the lifter types plain integer registers so; strong when one of its assignments in the function takes an address), a member or
    global declared so in this file or in include/ (strong: a stored address, the M-171 `unk_104`). GCC drops the typedef name when operands mix.
    defs: ['LINE: name = rhs'] of the assignments of the local leaves, for the triage entry."""
    out, defs, ts = [], [], toks(expr)
    fs = None
    for a, b in src.functions():
        if a <= off < b:
            fs = (a, b)
            break
    if fs:      # the signature (parameters) and the whole body
        a0 = max(src.skel.rfind(";", 0, fs[0]), src.skel.rfind("}", 0, fs[0]), 0)
        body = src.skel[a0:fs[1]]
    else:
        a0, body = max(0, off - 4000), src.skel[max(0, off - 4000):off + 4000]
    for i, t in enumerate(ts):
        if not re.match(r"[A-Za-z_]\w*\Z", t) or t in INT_WORDS or t in OFFSET_FAMILY or t in macros.get():
            continue
        if i + 1 < len(ts) and ts[i + 1] == "(":
            continue
        member = i > 0 and ts[i - 1] in ("->", ".")
        if not member:
            kind = declares_ptr(body, t)
            if kind:
                out.append(f"weak: leaf {t} declared {kind}")
                found = [(a0 + m.start(), norm(src.nocomment[a0 + m.start(1):a0 + m.end(1)]))
                         for m in re.finditer(r"(?<![\w.>])" + re.escape(t) + r"\s*=(?!=)([^;]*);", body)]
                defs += [f"{src.line_of(at)}: {t} = {rhs[:90]}" for at, rhs in found]
                prior = [(at, rhs) for at, rhs in found if at < off]
                if prior:               # the assignment that reaches the row (the last one above it), not every assignment of the variable
                    at, rhs = prior[-1]
                    why = [e for e in pointerish(rhs) if e.startswith("strong")]
                    ts2 = toks(rhs)
                    why += [f"a member {u} declared uptr/sptr" for j, u in enumerate(ts2) if j and ts2[j - 1] in ("->", ".") and u not in macros.get()
                            and (declares_ptr(src.nocomment, u) or member_ptr_index(tree).get(u))]
                    if why:
                        out.append(f"strong: leaf {t} is assigned from an address ({src.line_of(at)}: {rhs[:60]}; {why[0]})")
                continue
            if re.search(r"\b(?!(?:return|else|case|goto|sizeof|do)\b)[A-Za-z_]\w*\s+\**\s*" + re.escape(t) + r"\s*(?:[;,=)]|\[)", body):
                continue            # declared here with another type: the local wins over a same-named member / object elsewhere
        kind = declares_ptr(src.nocomment, t)
        where = f"this file" if kind else member_ptr_index(tree).get(t)
        if where:
            out.append(f"strong: {'member' if member else 'name'} {t} is declared uptr/sptr ({where})")
    return list(dict.fromkeys(out))[:6], defs[:3]


def later_uses(src, name, after, end, most=8):
    """The reads of local/parameter `name` between `after` and `limit` (source offsets): [(line, kind, statement)], kind = store | call | return |
    cast | copy | expr. A write (`name = ...`) is not a use."""
    out = []
    pat = re.compile(r"(?<![\w.])(?<!->)" + re.escape(name) + r"\b")
    for m in pat.finditer(src.skel, after, end):
        q = m.start()
        nxt = src.skel[m.end():m.end() + 3].lstrip()
        if re.match(r"(?:[-+*/%&|^]|<<|>>)?=(?!=)", nxt) or nxt.startswith(("++", "--")):
            continue
        before = src.skel[max(0, q - 40):q]
        s, e_ = statement_bounds(src.skel, q)
        t = src.skel[s:e_]
        sl = pick_slot(parse_slots(t), q - s, t)
        kind = "expr"
        if re.search(r"\(\s*(?:[\w\s]*\*+|uptr|sptr)\s*\)\s*\(?\s*\Z", before):
            kind = "cast"
        elif sl is not None:
            d = sl[2]
            if d[0] == "return":
                kind = "return"
            elif d[0] == "arg":
                kind = "call"
            else:
                kind = "copy" if dest_of(d)[0] == "variable" else "store"
        out.append((src.line_of(q), kind, norm(src.nocomment[s:e_])[:100]))
        if len(out) >= most:
            break
    return out


# ---------------------------------------------------------------------------------------------------------------- rows

def make_rows(warns, load_source, macros_for, tree):
    """Rows of the warnings of one compile unit. load_source(path) -> Source; macros_for(path) -> Macros."""
    rows, seen = [], set()
    for w in warns:
        at = (w["file"], w["line"], w["col"])
        if w["macros"]:
            at = w["macros"][-1][:3]
        ident = (w["file"], w["line"], w["col"], w["from"], w["to"])
        if ident in seen:
            continue
        seen.add(ident)
        src = load_source(at[0])
        if src is None:
            continue
        off = src.offset(at[1], at[2])
        if off is None:
            continue
        site = analyse_site(src, off)
        macros = macros_for(w["file"])
        cls, ptr = classify(site["cexpr"], w["from"], macros)
        defs = []
        if cls == "value" and src is not None:
            more, defs = leaf_evidence(site["cexpr"], src, off, tree, macros)
            ptr += more
        if any(e.startswith(("strong", "weak")) for e in ptr):
            ptr = [e for e in ptr if e != SIZE_NOTE]
        cut = False
        if w.get("overflow"):
            # a constant GCC proves changes value: a cut of the upper bits is a truncation (high); a value that fits 32 bits and only turns signed
            # (`(sptr)0xA5100000` into an s32: same 32 bits) is a reinterpretation, kept as med
            was = int(w["overflow"][0])
            cut = was >= 2 ** 32 or was < -2 ** 31
            cls = "value"
            ptr = [f"constant changes value {w['overflow'][0]} -> {w['overflow'][1]}" + ("" if cut else " (fits 32 bits: sign only)")] \
                + [e for e in ptr if not e.startswith("constant:")]
        row = {"file": w["file"], "line": w["line"], "col": w["col"], "fn": w["fn"], "from": w["from"], "to": w["to"], "dest_kind": site["dest_kind"],
               "dest": site["dest"], "expr": site["expr"], "key": (f"{site['dest']} {site['op']} " if site["dest"] else "") + site["expr"], "cls": cls,
               "ptrwidth": ptr, "defs": defs, "uses": [], "via": [m[3] for m in w["macros"]]}
        if at[:2] != (w["file"], w["line"]):
            row["file"], row["line"], row["col"] = at
        if cls == "value":
            fwd = False
            if site["dest_kind"] == "variable":
                end = src.function_end(off) or min(len(src.skel), site["end"] + 20000)
                row["uses"] = later_uses(src, site["dest"], site["end"], end)
                fwd = any(k in FORWARD for _l, k, _s in row["uses"])
            else:
                fwd = True
            row["rank"] = "high" if (any(e.startswith("strong") for e in ptr) and fwd) or cut else "med"
        else:
            row["rank"] = "info" if cls == "offset" else "low"
        rows.append(row)
    return rows


# ---------------------------------------------------------------------------------------------------------------- triage

def load_triage(path):
    p = Path(path)
    if not p.exists():
        return []
    data = json.loads(p.read_text())
    if not isinstance(data, list):
        raise ValueError(f"{p}: a list of objects expected")
    for e in data:
        miss = [k for k in ("file", "fn", "key", "verdict", "why") if k not in e]
        if miss or e["verdict"] not in VERDICTS or not str(e["why"]).strip():
            raise ValueError(f"{p}: bad entry {e!r} (file, fn, key, verdict in {VERDICTS}, why)")
    return data


def apply_triage(rows, triage):
    index = {}
    for e in triage:
        index.setdefault((e["file"], e["fn"], norm(e["key"])), e)
    for r in rows:
        r["triage"] = index.get((r["file"], r["fn"], norm(r["key"])))
    return index


def stale_entries(rows, triage, scope, scanned=None):
    """The triage entries that match no row. scope: [src/FILE.c...] of a run that was narrowed to files (only their entries can be judged), [] for a full run.
    scanned: the set of src/ files this run compiled (a version's manifest): an entry of a file it did not scan (a USA-only file under PAL) is not judged."""
    have = {(r["file"], r["fn"], norm(r["key"])) for r in rows}
    return [e for e in triage if (not scope or any(e["file"].endswith(x) for x in scope)) and (scanned is None or e["file"] in scanned)
            and (e["file"], e["fn"], norm(e["key"])) not in have]


# ---------------------------------------------------------------------------------------------------------------- the audit

def manifest_files(version):
    import version_manifest as vm
    versions, units, frags = vm.load()
    man, _problems = vm.build(versions, units, frags)
    v = man["versions"][version]
    return [r["file"] for r in list(v["files"]) + list(v["arm_files"]) if r.get("kind") != "asm" and r["file"].endswith(".c") and (ROOT / "src" / r["file"]).exists()]


def fragment_texts(tree, version, rel, text=None):
    """[(fragment source, unit text)] of the PAL/JP fragments `version` compiles out of the `*_regional.c` file `rel`: what the build compiles, one object per fragment
    (regional_fragments.json, tufile.units_gen_text as regunits.py writes them). The file as a whole is a collection of blocks that each carry their own prologue and
    declare the same names again: it need not be one compilable unit. [] when the file has no fragment of that version."""
    sys.path.insert(0, str(HERE.parent))
    from fzgx import tufile
    frags = json.loads((tree / "config/GFZE01/regional_fragments.json").read_text())
    mine = [u for u in frags if u.get("tu") == rel and version in u["matching_for"] and not u.get("compile_source")]
    if not mine:
        return []
    tf = tufile.parse(text if text is not None else (tree / "src" / rel).read_text())
    return [(u["source"], tufile.units_gen_text(tf, u["symbols"])) for u in mine]


def audit_unit(tree, version, flags, rel, text=None, fragments=True):
    """Compile one unit and return (rows, error or None). A `*_regional.c` file that does not compile as one unit is compiled as the fragment units the build compiles:
    the rows of the fragments that compile, and one error naming the fragments that do not."""
    if rel in PORT_REPLACED and text is None:
        return [], None
    rc, err, _out = run_gcc(tree, flags, rel, text)
    if rc != 0 and re.search(r"fatal error: assets/[\w.]+: No such file", err):
        return [], None         # a data unit whose bytes are generated from orig/ (not in a checkout without the disc)
    if rc != 0 and fragments and rel.endswith("_regional.c"):
        units = fragment_texts(tree, version, rel, text)
        if units:
            rows, bad = [], []
            for source, ftext in units:
                got, e = audit_unit(tree, version, flags, rel, ftext, fragments=False)
                rows += got
                if e:
                    bad.append(f"{source}: " + e.split("gcc failed: ", 1)[-1])
            return rows, (f"{rel}: {len(bad)} of {len(units)} fragment unit(s) do not compile: " + " | ".join(bad))[:400] if bad else None
    if rc != 0:
        return [], f"{rel}: gcc failed: " + "; ".join(l for l in err.splitlines() if "error" in l)[:300]
    warns = parse_warnings(err, tree)
    if not warns:
        return [], None
    cache = {}

    def load_source(path):
        if path not in cache:
            if text is not None and path == f"src/{rel}":
                cache[path] = Source(text)
            else:
                p = tree / path
                cache[path] = Source(p.read_bytes().decode("latin-1")) if p.exists() else None
        return cache[path]

    def loader():
        return run_gcc(tree, flags, rel, text, extra=("-E", "-dM"))[2]
    mac = Macros(loader)
    return make_rows(warns, load_source, lambda _p: mac, tree), None


def uncompilable_row(version, rel, err):
    """The one row of a file that does not compile as a unit: its narrowing rows are missing, so it is open (med), except for JP (unverified: information)."""
    return {"file": f"src/{rel}", "line": 0, "col": 0, "fn": "", "from": "", "to": "", "dest_kind": "", "dest": "", "expr": "", "key": UNCOMPILABLE_KEY,
            "cls": "uncompilable", "ptrwidth": [], "defs": [], "uses": [], "via": [], "rank": "info" if version == "GFZJ01" else "med", "error": err}


def audit(tree, version, files, jobs, texts=None):
    """-> (rows, errors, seconds). `texts` {rel: text}: audited from that text instead of the file. A file that does not compile is one `uncompilable` row."""
    flags = host_flags(tree, version)
    t0 = time.time()
    work = [(f, texts.get(f) if texts else None) for f in files]
    rows, errors, seen = [], [], set()
    with ThreadPoolExecutor(max_workers=max(1, jobs)) as pool:
        for w, (got, err) in zip(work, pool.map(lambda w: audit_unit(tree, version, flags, w[0], w[1]), work)):
            if err:
                errors.append(err)
                got = got + [uncompilable_row(version, w[0], err)]
            for r in got:
                k = (r["file"], r["line"], r["col"], r["from"], r["to"], r["fn"])
                if k not in seen:
                    seen.add(k)
                    rows.append(r)
    rows.sort(key=lambda r: (r["file"], r["line"], r["col"]))
    return number_repeats(rows), errors, time.time() - t0


def number_repeats(rows):
    """Identical `file|fn|key` triples get ` #2`, ` #3` after their key (rows in file order): a triage entry judges ONE statement, not every future copy."""
    seen = {}
    for r in sorted(rows, key=lambda r: (r["file"], r["line"], r["col"])):
        k = (r["file"], r["fn"], r["key"])
        seen[k] = seen.get(k, 0) + 1
        if seen[k] > 1:
            r["key"] = f"{r['key']} #{seen[k]}"
    return rows


def counts(rows):
    c = {"offset": 0, "index": 0, "value": 0, "uncompilable": 0, "high": 0, "med": 0}
    for r in rows:
        c[r["cls"]] += 1
        if r["cls"] == "value":
            c[r["rank"]] += 1
    return c


def show(rows, everything, out=print):
    for r in rows:
        if r["cls"] == "offset" and not everything:
            continue
        t = r.get("triage")
        tag = f"info/{t['verdict']}" if t else r["rank"]
        out(f"{r['file']}:{r['line']}: [{r['cls']}/{tag}] {r['fn'] or '-'}: {r['key']}")
        if r["cls"] == "uncompilable":
            out(f"    {r['error']}")
            continue
        out(f"    {r['from']} -> {r['to']}; dest {r['dest_kind']} {r['dest']}" + (f"; via {','.join(r['via'])}" if r["via"] else "")
            + (f"; evidence: {', '.join(r['ptrwidth'])}" if r["ptrwidth"] else ""))
        for d in r.get("defs", [])[:2]:
            out(f"    def {d}")
        for ln, kind, st in r["uses"][:3]:
            out(f"    later {ln} {kind}: {st}")


def summary(rows, seconds, nfiles):
    c = counts(rows)
    open_rows = [r for r in rows if r["rank"] != "info" and not r.get("triage")]
    line = (f"=== {len(rows)} row(s) in {nfiles} file(s) ({seconds:.0f} s): offset {c['offset']}, index {c['index']}, value {c['value']} "
            f"(high {c['high']}, med {c['med']}), uncompilable {c['uncompilable']}; {len(open_rows)} open, {sum(1 for r in rows if r.get('triage'))} triaged")
    return line, open_rows


# ---------------------------------------------------------------------------------------------------------------- self-test

M171 = """
typedef unsigned long uptr; typedef unsigned int u32;
struct Pool { uptr unk_104[16]; };
extern struct Pool *lbl_801A6C80;
void fn_pre(u32 *arg0, int i) {
    u32 end;
    end = lbl_801A6C80->unk_104[i - 1] + *arg0;
    lbl_801A6C80->unk_104[i] = end;
}
"""
CASES = """
typedef unsigned long uptr; typedef unsigned int u32; typedef unsigned short u16; typedef long sptr; typedef int s32;
struct S { uptr a; u32 b; u32 arr[8]; };
struct Pool { uptr unk_104[16]; u32 narrow; };
extern struct Pool *pool;
extern void take(u32 v, u32 w);
extern void *getp(void);
#define SZ sizeof(struct S)
#define OFS(m) ((unsigned long)&((struct S *)0)->m)
#define BIG (SZ * 100000UL * 100000UL)
void c_dead(uptr x) { u32 d; d = x; }
u32 c_member(uptr x) { pool->narrow = pool->unk_104[0]; return 0; }
void c_param(uptr x) { take(pool->unk_104[1], 1); }
u32 c_return(uptr x) { return pool->unk_104[2]; }
void c_weak(uptr x) { take(x, 1); }
u32 c_const(void) { u32 v = BIG; return v; }
u16 c_overflow(void) { u16 v = (uptr)0x2002f0260UL; return v; }
u32 c_index(int *a, int *b) { u32 d = (uptr)a - (uptr)b; return d; }
u32 c_size(int i) { u32 n = i * SZ; return n; }
u32 c_ofsmacro(uptr base) { u32 v = OFS(b) + base; return v; }
u32 c_ofsnarrow(s32 base) { u32 v = base * SZ; return v; }
u32 c_ptrcast(void) { u32 w = (uptr)getp(); pool->unk_104[0] = w; return w; }
u32 c_diff(struct S *s) { u32 d = (uptr)&s->arr[3] - (uptr)&s->arr[1] + (uptr)&s->a * 0; return d; }
u32 c_sized(struct S *s) { u16 h = (uptr)&s->b - (uptr)&s->a; return h; }
void c_fixed(uptr x) { uptr end; end = x + 1; pool->unk_104[1] = end; }
void c_compound(uptr x, u32 *p) { *p += x; }
int c_cmpsz(int n) { n -= SZ; return n; }
void c_defs(int i) { uptr e; u32 s; e = pool->unk_104[i]; s = e; take(s, 1); e = pool->narrow + 1; s = e; take(s, 2); }
"""


def selftest(tree, version, root_for_git):
    results, ok_all = [], True

    def case(name, cond, detail=""):
        nonlocal ok_all
        results.append((name, bool(cond), detail))
        ok_all &= bool(cond)

    if not Path(GCC).exists():
        print(f"FAIL no compiler at {GCC}")
        return False
    flags = host_flags(tree, version)

    def rows_of(text, rel="rel/selftest/x.c"):
        got, err = audit_unit(tree, version, flags, rel, text)
        return got, err

    rows, err = rows_of(M171)
    hit = [r for r in rows if r["fn"] == "fn_pre"]
    case("M-171 shape compiles", err is None, err)
    case("M-171 shape: one value/high row, `end = lbl_801A6C80->unk_104[i - 1] + *arg0`",
         len(hit) == 1 and hit[0]["cls"] == "value" and hit[0]["rank"] == "high" and hit[0]["key"] == "end = lbl_801A6C80->unk_104[i - 1] + *arg0", hit)
    case("M-171 shape: the later store into the uptr table is quoted", hit and any(k == "store" for _l, k, _s in hit[0]["uses"]), hit and hit[0]["uses"])
    fixed = M171.replace("u32 end;", "uptr end;")
    rows, err = rows_of(fixed)
    case("M-171 fixed (uptr end): no row", err is None and not rows, rows)

    rows, err = rows_of(CASES)
    number_repeats(rows)
    by = {}
    for r in rows:
        by.setdefault(r["fn"], []).append(r)
    case("cases compile", err is None, err)

    def one(fn, cls, rank=None, dest_kind=None):
        r = by.get(fn, [])
        good = len(r) == 1 and r[0]["cls"] == cls and (rank is None or r[0]["rank"] == rank) and (dest_kind is None or r[0]["dest_kind"] == dest_kind)
        case(f"{fn}: {cls}" + (f"/{rank}" if rank else "") + (f" dest {dest_kind}" if dest_kind else ""), good, r)
    one("c_dead", "value", "med", "variable")
    one("c_member", "value", "high", "member")
    one("c_param", "value", "high", "parameter")
    one("c_weak", "value", "med", "parameter")
    one("c_return", "value", "high", "return")
    one("c_const", "value", "high")
    one("c_index", "index", "low")
    one("c_size", "value", "med")
    case("c_size: carries the size note", by.get("c_size") and SIZE_NOTE in by["c_size"][0]["ptrwidth"], by.get("c_size"))
    one("c_ptrcast", "value", "high", "variable")
    case("c_ofsmacro: read at the expansion site, not the #define line; `base` declared uptr makes it a value, not a size",
         by.get("c_ofsmacro") and by["c_ofsmacro"][0]["expr"] == "OFS(b) + base" and by["c_ofsmacro"][0]["cls"] == "value"
         and any("leaf base declared uptr" in e for e in by["c_ofsmacro"][0]["ptrwidth"]), by.get("c_ofsmacro"))
    one("c_ofsnarrow", "value", "med")
    cd = sorted(by.get("c_defs", []), key=lambda r: r["line"])
    case("c_defs: the assignment that reaches the row decides (member declared uptr: high; a later narrow one: med), repeats get ` #2`",
         len(cd) == 2 and [r["rank"] for r in cd] == ["high", "med"] and [r["key"] for r in cd] == ["s = e", "s = e #2"], cd)
    case("c_cmpsz: a compound assignment keeps the left operand as a leaf (`n -= SZ` is a value row, not an offset)",
         by.get("c_cmpsz") and by["c_cmpsz"][0]["cls"] == "value" and by["c_cmpsz"][0]["key"] == "n -= SZ", by.get("c_cmpsz"))
    one("c_overflow", "value", "high")
    case("c_sized: a difference of two members of one object is offset or index, never value",
         not by.get("c_sized") or by["c_sized"][0]["cls"] in ("offset", "index"), by.get("c_sized"))
    case("c_fixed (uptr end): no row", "c_fixed" not in by, by.get("c_fixed"))
    case("c_compound (`*p += x`): a row is reported (value, member dest)", by.get("c_compound") and by["c_compound"][0]["cls"] == "value", by.get("c_compound"))

    # the classifier alone: what is constant by construction, a distance, a size, a value
    mac = Macros(lambda: "#define SZ sizeof(struct S)\n#define OFS(m) ((unsigned long)&((struct S *)0)->m)\n#define K 8\n#define VAR x\n")
    for expr, want in (("sizeof(struct S) * 4", "offset"), ("OFS(b) + 4", "offset"), ("SZ - OFS(tail)", "offset"), ("K << 2", "offset"),
                       ("(uptr)&((struct S *)0)->tail", "offset"), ("&s->arr[3] - &s->arr[1]", "offset"), ("(uptr)&s->b - (uptr)&s->a", "offset"),
                       ("(uptr)a - (uptr)b", "index"), ("(u8 *)w - (u8 *)r", "index"), ("&p->x - &q->x", "index"),
                       ("i * SZ", "size"), ("v7 + OFS(m)", "size"), ("x + 4", "value"), ("VAR", "value"), ("(uptr)p", "value"), ("*q + SZ", "size"),
                       ("foo(3)", "value"), ("sizeof(x) + (uptr)&y", "value"), ("n * sizeof(T) + 4", "size")):
        got = classify(expr, "long unsigned int", mac)
        shape = "size" if got[0] == "value" and SIZE_NOTE in got[1] else got[0]      # `size` = a value row that carries the note
        case(f"classify `{expr}` -> {want}", shape == want, got)
    case("classify: a uptr-typed GCC source is evidence", classify("a + b", "uptr", mac) == ("value", ["weak: GCC source type uptr"]), classify("a + b", "uptr", mac))

    tri = [{"file": "src/rel/selftest/x.c", "fn": "c_member", "key": "pool->narrow  =  pool->unk_104[0]", "verdict": "held", "why": "selftest"},
           {"file": "src/rel/selftest/x.c", "fn": "c_member", "key": "pool->narrow = pool->unk_104[1]", "verdict": "held", "why": "selftest"},
           {"file": "src/rel/selftest/x.c", "fn": "gone", "key": "a = b", "verdict": "held", "why": "selftest"}]
    apply_triage(rows, tri)
    cm = by.get("c_member", [{}])[0]
    case("triage: an entry (whitespace-insensitive key) clears its row", (cm.get("triage") or {}).get("verdict") == "held", cm.get("triage"))
    case("triage: --check-triage lists the entries that match no row (the changed key and the gone function)",
         [e["key"] for e in stale_entries(rows, tri, [])] == ["pool->narrow = pool->unk_104[1]", "a = b"], stale_entries(rows, tri, []))
    case("triage: an entry of a file this run did not scan (a USA-only file under PAL) is not stale",
         [e["key"] for e in stale_entries(rows, tri, [], {"src/rel/selftest/x.c"})] == ["pool->narrow = pool->unk_104[1]", "a = b"]
         and stale_entries(rows, tri, [], {"src/other.c"}) == [], stale_entries(rows, tri, [], {"src/other.c"}))

    # the witness: the text before the fix has the row, the file as it is has none for that expression
    # a file that does not compile is one row, not an abort (JP: eight *_regional.c files do not compile as one unit)
    broken = "typedef unsigned int u32;\nvoid f(void) { u32 x = ; }\n"
    for ver, rank in (("GFZP01", "med"), ("GFZJ01", "info")):
        got, errs, _s = audit(tree, ver, ["rel/selftest/bad.c", "rel/selftest/ok.c"], 2,
                              {"rel/selftest/bad.c": broken, "rel/selftest/ok.c": M171})
        bad = [r for r in got if r["cls"] == "uncompilable"]
        case(f"{ver}: a file that does not compile is one `uncompilable` row ({rank}), the other file keeps its rows",
             len(bad) == 1 and bad[0]["file"] == "src/rel/selftest/bad.c" and bad[0]["rank"] == rank and bad[0]["key"] == UNCOMPILABLE_KEY
             and bad[0]["error"] and len(errs) == 1 and any(r["fn"] == "fn_pre" for r in got), got)
        line, open_rows = summary(got, 0, 2)
        case(f"{ver}: the uncompilable row is " + ("open" if rank == "med" else "information (not open)"),
             any(r["cls"] == "uncompilable" for r in open_rows) == (rank == "med"), line)
    # a JP `*_regional.c` file is a collection of fragments (one object each in the build): as one unit it does not compile, as its fragment units it does
    if (tree / "config/GFZE01/regional_fragments.json").exists() and (tree / "src/rel/main_rel/sound_regional.c").exists():
        got, errs, _s = audit(tree, "GFZJ01", ["rel/main_rel/sound_regional.c"], 1)
        case("GFZJ01: sound_regional.c (does not compile whole) is audited as its fragment units: no `uncompilable` row", not errs and not [r for r in got if r["cls"] == "uncompilable"], errs)
        frag = fragment_texts(tree, "GFZJ01", "rel/main_rel/sound_regional.c")
        case("fragment_texts: the JP fragments of the file, none for a version that has none", len(frag) > 1 and not fragment_texts(tree, "GFZE01", "rel/main_rel/sound_regional.c"), len(frag))
    try:
        old = subprocess.run(["git", "show", "a980f850~1:src/dol/sasnd/sasnd_core.c"], capture_output=True, text=True, errors="replace",
                             cwd=root_for_git, check=True).stdout
    except (subprocess.CalledProcessError, OSError) as e:
        results.append((f"witness skipped: git show a980f850~1 failed ({e})", True, ""))
    else:
        rel = "dol/sasnd/sasnd_core.c"
        rows, err = rows_of(old, rel)
        w = [r for r in rows if r["fn"] == "fn_800678E4" and "unk_104[i - 1] + *arg0" in r["expr"]]
        case("witness: a980f850~1 sasnd_core.c: a value row at `end = ...unk_104[i - 1] + *arg0` in fn_800678E4",
             err is None and len(w) == 1 and w[0]["cls"] == "value" and w[0]["rank"] == "high" and w[0]["dest"] == "end", err or w)
        rows, err = audit_unit(tree, version, flags, rel)
        w = [r for r in rows if "unk_104[i - 1] + *arg0" in r["expr"]]
        case("witness: sasnd_core.c as it is now: no row for that expression", err is None and not w, err or w)
    for name, ok, detail in results:
        print(("ok   " if ok else "FAIL ") + name + ("" if ok else f"  ({detail})"))
    print(f"=== {sum(ok for _, ok, _ in results)}/{len(results)} cases pass")
    return ok_all


# ---------------------------------------------------------------------------------------------------------------- main

def opt(args, name, default=None, many=False):
    vals = []
    while name in args:
        i = args.index(name)
        if i + 1 >= len(args):
            raise SystemExit(f"narrow_audit: {name} needs a value")
        vals.append(args[i + 1])
        del args[i:i + 2]
    return vals if many else (vals[-1] if vals else default)


def rel_of(f):
    """FILE.c as the user wrote it -> the path under src/."""
    f = f.replace("\\", "/")
    return f[4:] if f.startswith("src/") else f


def main(argv):
    args = list(argv)
    version = opt(args, "--version", "GFZP01")
    jobs = int(opt(args, "--jobs", str(min(8, os.cpu_count() or 4))))
    out = opt(args, "--json")
    rev = opt(args, "--rev")
    only = opt(args, "--only", many=True)
    text_file, text_as = opt(args, "--text"), opt(args, "--as")
    flag = {f: f in args for f in ("--selftest", "--all", "--no-triage", "--check-triage")}
    args = [a for a in args if a not in flag]
    bad = [a for a in args if a.startswith("-")]
    if bad:
        print(f"narrow_audit: unknown option {bad[0]}", file=sys.stderr)
        return 2
    if flag["--selftest"]:
        return 0 if selftest(ROOT, version, ROOT) else 1
    if version not in ("GFZE01", "GFZP01", "GFZJ01"):
        print(f"narrow_audit: unknown version {version}", file=sys.stderr)
        return 2
    texts = None
    try:
        if rev:
            if not only:
                print("narrow_audit: --rev needs --only FILE.c (the file(s) read at that revision)", file=sys.stderr)
                return 2
            texts = {}
            for f in only:
                r = subprocess.run(["git", "show", f"{rev}:src/{rel_of(f)}"], capture_output=True, text=True, errors="replace", cwd=ROOT)
                if r.returncode:
                    print(f"narrow_audit: git show {rev}:src/{rel_of(f)} failed: {r.stderr.strip()}", file=sys.stderr)
                    return 2
                texts[rel_of(f)] = r.stdout
            files = list(texts)
        elif text_file:
            if not text_as:
                print("narrow_audit: --text needs --as REL.c (the path under src/ the text stands for)", file=sys.stderr)
                return 2
            texts = {rel_of(text_as): Path(text_file).read_text(errors="replace")}
            files = list(texts)
        else:
            want = [rel_of(a) for a in args]
            files = manifest_files(version)
            if want:
                files = [f for f in files if any(f == w or f.endswith("/" + w) for w in want)]
                if not files:
                    print("narrow_audit: no file of the manifest matches " + " ".join(want), file=sys.stderr)
                    return 2
        rows, errors, secs = audit(ROOT, version, files, jobs, texts)
    except (RuntimeError, OSError, ValueError) as e:
        print(f"narrow_audit: {e}", file=sys.stderr)
        return 2
    triage = []
    if not flag["--no-triage"]:
        try:
            triage = load_triage(TRIAGE)
        except ValueError as e:
            print(f"narrow_audit: {e}", file=sys.stderr)
            return 2
    index = apply_triage(rows, triage)
    if flag["--check-triage"]:
        broken = {r["file"] for r in rows if r["cls"] == "uncompilable"}      # its entries cannot be judged: the file gave no rows
        stale = [e for e in stale_entries(rows, triage, [f"src/{rel_of(x)}" for x in args], {f"src/{f}" for f in files}) if e["file"] not in broken]
        for e in stale:
            print(f"STALE {e['file']}|{e['fn']}|{e['key']}  ({e['verdict']})")
        print(f"=== {len(triage)} triage entr(ies), {len(stale)} matching no row" + ("" if not errors else f"; {len(errors)} file(s) did not compile"))
        return 1 if stale else 0
    show(rows, flag["--all"])
    line, open_rows = summary(rows, secs, len(files))
    print(line)
    if out:
        Path(out).write_text(json.dumps(rows, indent=1, default=list))
    return 1 if open_rows else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
