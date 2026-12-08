#!/usr/bin/env python3
"""Literal GameCube addresses used as pointers (r700, request M-146).

Built from the port's M-146: `fn_1_D3474` (reset.c) wrote 32 bytes at `((u8 *)((u32)0x8070 << 16))`, the
retail reset-code area. On the console 0x80700000 is MEM1; on the Switch it is unmapped, so the first `memset`
faults. `fzgx lint` (A1/A2) cannot see it: it reads text, wants eight hex digits (`0x80700000`) or a literal
`(T *)0x...` cast, and `(u32)0x8070 << 16` has neither. This audit folds every constant expression with
libclang's own evaluator (casts, shifts, `|`, `+`, macros expanded: the host parse, `__MWERKS__` undefined), so
an address built from pieces is found as soon as its value is one, and classifies the use by the SINK:

  P-cast    a constant (or constant + variable, `|` ...) cast to a pointer: `(u8 *)K`, `(T *)(K + n)`
  P-arg     the same handed to a pointer parameter (no cast)
  P-init    initialises or is assigned to a pointer object
  P-ret     returned from a function that returns a pointer
  I-arg     a constant in an address range passed to an integer parameter (a callee may use it as an address)
  I-store   stored to an integer object, together with `chain` (`+`, `-`, `|` with a variable: an address being built)
  I-ret     returned as an integer
  (M-bits, C-cmp, D-init: bit masks, comparisons and table data, `other`: listed only with --all, rank LOW)

Value ranges for the integer sinks: cached RAM 0x80000000-0x817FFFFF (the bare 0x80000000 is the sign bit: skipped),
uncached 0xC0000000-0xC17FFFFF, EFB 0xC8000000-0xC8FFFFFF, hardware 0xCC000000-0xCCFFFFFF, locked cache
0xE0000000-0xE0003FFF. A pointer sink takes any constant of 0x10000 or more (the MMU window 0x23800000 too: it
is a finding unless it goes through FZGX_MMU_ADDR, which makes it an I-arg of fzgx_platform_mmu_address and
therefore `ok`). Ranks:
  HIGH  P-* with a constant in a GameCube range, not through FZGX_MMU_ADDR: the port faults when it is reached
  MED   P-* with another constant of 16 MiB or more (table data such as the packed ASCII words of car.c are the usual
        false positives); I-store / I-arg / I-ret of an address built with a variable
  INFO  P-* below 16 MiB (array bounds in cast types, offsets); the rest of I-* in a range (a literal stored in an
        integer: lint's A1 territory, mostly colour words, flag words and bit masks)
  ok    argument of fzgx_platform_mmu_address / fzgx_platform_mmu_handle (the port's own translation)
Not seen: a literal stored in an integer object that another function casts to a pointer (the I-store rows
are the leads), a constant built at run time, an address held in a table of data. Reachability on the port is not
decided here: a row in a file the port replaces (probe_build.py PORT_REPLACED, or an object defining a symbol the port
defines: game_archive.py leaves it out of the link) cannot fault.
Known limitation: libclang's evaluator segfaults on aggregate initialisers, so only scalar-typed expressions are
folded; a worker that crashes anyway hangs the multiprocessing pool (`--jobs 1` names the file).

Usage (from the repository root):
    python3 tools/portable/rawaddr_audit.py [--only SUBSTR] [--jobs N] [--all] [--json OUT] [--md OUT] [FILE.c ...]
Validated: on `git show d4d8ded7:src/rel/main_rel/reset.c` it reports fn_1_D3214 and fn_1_D3474 (HIGH P-cast,
0x80700000, three rows each).
"""
import ctypes
import json
import sys
from collections import defaultdict
from pathlib import Path

if "--help" in sys.argv or "-h" in sys.argv:
    print(__doc__)
    sys.exit(0)

sys.path.insert(0, str(Path(__file__).resolve().parent))
import _clang as C  # noqa: E402
from _clang import K, ci  # noqa: E402

_OPS = {"Assign": "=", "Add": "+", "Sub": "-", "Or": "|", "And": "&", "Xor": "^", "Shl": "<<", "Shr": ">>", "Mul": "*",
        "Div": "/", "Rem": "%", "Comma": ",", "EQ": "==", "NE": "!=", "LT": "<", "GT": ">", "LE": "<=", "GE": ">=",
        "LAnd": "&&", "LOr": "||"}


def binop(c):
    """Operator spelling of a BINARY_OPERATOR cursor."""
    try:
        return _OPS.get(c.binary_operator.name, c.binary_operator.name)
    except Exception:
        return None

TK = ci.TypeKind
sys.setrecursionlimit(20000)

RANGES = [(0x80000000, 0x817FFFFF), (0xC0000000, 0xC17FFFFF), (0xC8000000, 0xC8FFFFFF),
          (0xCC000000, 0xCCFFFFFF), (0xE0000000, 0xE0003FFF)]
PTR_MIN = 0x10000
MMU_FNS = {"fzgx_platform_mmu_address", "fzgx_platform_mmu_handle"}
ARITH = {"+", "-", "|"}
CMP = {"==", "!=", "<", ">", "<=", ">="}
# libclang's evaluator crashes on aggregate initialisers: only scalar-typed expressions are folded
EXPR = {K.BINARY_OPERATOR, K.CSTYLE_CAST_EXPR, K.INTEGER_LITERAL, K.PAREN_EXPR, K.UNARY_OPERATOR,
        K.CONDITIONAL_OPERATOR, K.UNEXPOSED_EXPR, K.DECL_REF_EXPR}
SCALAR = {TK.BOOL, TK.CHAR_U, TK.UCHAR, TK.CHAR16, TK.CHAR32, TK.USHORT, TK.UINT, TK.ULONG, TK.ULONGLONG, TK.CHAR_S,
          TK.SCHAR, TK.WCHAR, TK.SHORT, TK.INT, TK.LONG, TK.LONGLONG, TK.ENUM, TK.POINTER}
SKIP = {K.STRUCT_DECL, K.UNION_DECL, K.ENUM_DECL, K.TYPEDEF_DECL, K.FIELD_DECL, K.PARM_DECL}

_lib = ci.conf.lib
_lib.clang_Cursor_Evaluate.argtypes = [ci.Cursor]
_lib.clang_Cursor_Evaluate.restype = ctypes.c_void_p
_lib.clang_EvalResult_getKind.argtypes = [ctypes.c_void_p]
_lib.clang_EvalResult_getKind.restype = ctypes.c_int
_lib.clang_EvalResult_getAsLongLong.argtypes = [ctypes.c_void_p]
_lib.clang_EvalResult_getAsLongLong.restype = ctypes.c_longlong
_lib.clang_EvalResult_isUnsignedInt.argtypes = [ctypes.c_void_p]
_lib.clang_EvalResult_isUnsignedInt.restype = ctypes.c_uint
_lib.clang_EvalResult_getAsUnsigned.argtypes = [ctypes.c_void_p]
_lib.clang_EvalResult_getAsUnsigned.restype = ctypes.c_ulonglong
_lib.clang_EvalResult_dispose.argtypes = [ctypes.c_void_p]
CXEval_Int = 1


def fold(c):
    """The integer value of an expression cursor (clang's own constant evaluator), or None."""
    r = _lib.clang_Cursor_Evaluate(c)
    if not r:
        return None
    try:
        if _lib.clang_EvalResult_getKind(r) != CXEval_Int:
            return None
        if _lib.clang_EvalResult_isUnsignedInt(r):
            return int(_lib.clang_EvalResult_getAsUnsigned(r))
        return int(_lib.clang_EvalResult_getAsLongLong(r))
    finally:
        _lib.clang_EvalResult_dispose(r)


def in_range(v):
    return any(lo <= v <= hi for lo, hi in RANGES)


def is_ptr(t):
    return t is not None and t.get_canonical().kind in (TK.POINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY)


def callee_params(call):
    kids = list(call.get_children())
    if not kids:
        return None, []
    ft = kids[0].type.get_canonical()
    if ft.kind == TK.POINTER:
        ft = ft.get_pointee().get_canonical()
    name = None
    ref = kids[0].referenced
    if ref is not None:
        name = ref.spelling
    elif kids[0].spelling:
        name = kids[0].spelling
    if ft.kind == TK.FUNCTIONPROTO:
        return name, list(ft.argument_types())
    return name, []


def sink_of(node, stack):
    """(class, detail, chain): where the constant `node` ends up, climbing through parentheses, casts and
    address arithmetic. `stack` is the list of ancestors, outermost first."""
    chain = []
    cur = node
    for anc in reversed(stack):
        k = anc.kind
        if k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
            cur = anc
            continue
        if k == K.CSTYLE_CAST_EXPR:
            if is_ptr(anc.type):
                return "P-cast", "", chain
            cur = anc
            continue
        if k == K.BINARY_OPERATOR:
            op = binop(anc)
            kids = list(anc.get_children())
            if op == "=":
                if kids and kids[0] is not cur and kids[0].extent != cur.extent:
                    return ("P-init" if is_ptr(kids[0].type) else "I-store"), kids[0].type.spelling, chain
                return "other", "assign-lhs", chain
            if op == ",":
                cur = anc
                continue
            if op in ARITH:
                if any(is_ptr(x.type) for x in kids):
                    return "offset", "", chain      # pointer + constant: the constant is an offset, not an address
                if all(fold(x) is not None for x in kids):
                    cur = anc
                    continue
                chain.append(op)
                cur = anc
                continue
            if op in CMP:
                return "C-cmp", "", chain
            return "M-bits", op or "", chain
        if k == K.COMPOUND_ASSIGNMENT_OPERATOR:
            return "M-bits", "compound", chain
        if k == K.CONDITIONAL_OPERATOR:
            cur = anc
            continue
        if k == K.CALL_EXPR:
            name, params = callee_params(anc)
            args = [a for a in list(anc.get_children())[1:]]
            idx = next((i for i, a in enumerate(args) if a.extent == cur.extent), None)
            if idx is not None and idx < len(params):
                return ("P-arg" if is_ptr(params[idx]) else "I-arg"), name or "?", chain
            return "I-arg", (name or "?") + "(unprototyped)", chain
        if k == K.VAR_DECL:
            if anc.type.get_canonical().kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.VARIABLEARRAY, TK.RECORD):
                return "D-init", "", chain      # an array bound or an aggregate initialiser: data
            return ("P-init" if is_ptr(anc.type) else "I-store"), anc.type.spelling, chain
        if k == K.INIT_LIST_EXPR:
            return "D-init", "", chain
        if k == K.RETURN_STMT:
            return "RET", "", chain
        if k == K.ARRAY_SUBSCRIPT_EXPR:
            return "P-cast", "subscript", chain
        if k == K.UNARY_OPERATOR:
            cur = anc
            continue
        if k == K.MEMBER_REF_EXPR:
            return "P-cast", "member-base", chain
        return "other", k.name, chain
    return "other", "top", chain


def line_text(path, line, _c={}):
    if path not in _c:
        try:
            _c[path] = Path(path).read_text(errors="replace").splitlines()
        except OSError:
            _c[path] = []
    t = _c[path]
    return t[line - 1].strip() if 0 < line <= len(t) else ""


def file_scan(tu, path):
    rows, seen = [], set()

    def emit(c, fname, v, cls, detail, chain, rank):
        loc = c.location
        f = C.rel(loc.file.name) if loc.file else None
        if f is None or f.startswith("build/"):
            return
        key = (f, loc.line, cls, v, fname)
        if key in seen:
            return
        seen.add(key)
        rows.append({"file": f, "line": loc.line, "fn": fname, "class": cls, "rank": rank, "value": v & 0xFFFFFFFFFFFFFFFF,
                     "detail": detail, "chain": "".join(chain), "text": line_text(loc.file.name, loc.line)[:160]})

    def visit(c, stack, fname):
        loc = c.location
        if c.kind == K.TRANSLATION_UNIT:
            for k in c.get_children():
                visit(k, stack, fname)
            return
        if loc.file is None:
            return
        rel = C.rel(loc.file.name)
        if rel is None:
            return                      # a system or compiler header
        if c.kind in (K.FUNCTION_DECL,):
            fname = c.spelling or fname
        elif c.kind == K.VAR_DECL and not stack:
            fname = c.spelling or fname
        if c.kind in SKIP:
            return
        if c.kind in EXPR and c.type.get_canonical().kind in SCALAR:
            v = fold(c)
            if v is not None:
                vv = v & 0xFFFFFFFF if -0x10000 < v < 0 else v
                cls, detail, chain = sink_of(c, stack)
                if cls == "RET":
                    fd = next((a for a in reversed(stack) if a.kind == K.FUNCTION_DECL), None)
                    ptr = fd is not None and is_ptr(fd.result_type)
                    cls = "P-ret" if ptr else "I-ret"
                if cls.startswith("P-"):
                    # a pointer sink: a null, a negative offset or a small integer is not an address
                    if v < 0 or not (PTR_MIN <= vv <= 0xFFFFFFFF):
                        return
                    # below 16 MiB the constant is an array bound inside a cast type or an offset from a base, not an address
                    rank = "HIGH" if in_range(vv) else ("MED" if vv >= 0x01000000 else "INFO")
                    emit(c, fname, vv, cls, detail, chain, rank)
                    return
                if cls in ("I-arg", "I-store", "I-ret"):
                    if not in_range(vv) or (vv == 0x80000000 and not chain):
                        return              # the bare 0x80000000 is the sign bit unless an address is built on it
                    if cls == "I-arg" and detail in MMU_FNS:
                        emit(c, fname, vv, cls, detail, chain, "ok")
                        return
                    rank = "MED" if chain else "INFO"
                    emit(c, fname, vv, cls, detail, chain, rank)
                    return
                if cls in ("M-bits", "C-cmp", "D-init", "other") and in_range(vv) and vv != 0x80000000:
                    emit(c, fname, vv, cls, detail, chain, "LOW")
                return
        stack.append(c)
        try:
            for k in c.get_children():
                visit(k, stack, fname)
        finally:
            stack.pop()

    visit(tu.cursor, [], None)
    return rows


def main():
    argv = sys.argv[1:]

    def opts(name):
        return [argv[i + 1] for i, a in enumerate(argv) if a == name]

    pos = [a for a in argv if a.endswith(".c") and not a.startswith("--")
           and argv[argv.index(a) - 1] not in ("--file", "--only", "--json", "--md", "--jobs")]
    files = [str(C.ROOT / f) for f in C.source_files(argv, data=True)]
    if pos:
        known = [f for f in files if any(f.endswith(p) for p in pos)]
        files = known + [str((C.ROOT / p).resolve()) for p in pos if not any(f.endswith(p) for f in known)]
    rows = []
    for r in C.scan(files, file_scan, label="files", cache=True):     # a pure function of (tu, path): auditall re-runs it per change
        rows.extend(r)
    uniq = {}
    for r in rows:
        uniq[(r["file"], r["line"], r["class"], r["value"], r["fn"])] = r
    res = sorted(uniq.values(), key=lambda r: (r["rank"] != "HIGH", r["rank"] != "MED", r["file"], r["line"]))
    if "--all" not in argv:
        res = [r for r in res if r["rank"] in ("HIGH", "MED", "INFO")]
    cnt = defaultdict(int)
    for r in res:
        print(f"[{r['rank']}] {r['class']} {r['file']}:{r['line']} {r['fn']}: 0x{r['value']:08X}"
              f"{' ' + r['chain'] if r['chain'] else ''}{' -> ' + r['detail'] if r['detail'] else ''}  | {r['text']}")
        cnt[(r["class"], r["rank"])] += 1
    print(f"{len(res)} finding(s): " + ", ".join(f"{k[0]} {k[1]} {v}" for k, v in sorted(cnt.items())))
    if opts("--json"):
        Path(opts("--json")[0]).write_text(json.dumps(res, indent=1))
    if opts("--md"):
        md = ["# Literal GameCube addresses used as pointers", ""]
        for r in res:
            md.append(f"- **{r['rank']} {r['class']}** `{r['file']}:{r['line']}` {r['fn']} 0x{r['value']:08X} {r['detail']} `{r['text']}`")
        Path(opts("--md")[0]).write_text("\n".join(md) + "\n")


if __name__ == "__main__":
    main()
