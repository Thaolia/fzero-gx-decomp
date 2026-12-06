#!/usr/bin/env python3
"""Argument registers the retail code reads or sets without the C saying so (r350, M-136).

M-136: retail's `sprintf(buf, "%s_cv%d.tpl", buf)` read the `(u8)to` still sitting in r6 for the `%d`; the AArch64
host reads an indeterminate register there. `lp64_audit.py` P-count and `fmtargs_audit.py` MISSING see only the calls
whose callee declares the parameter or is a printf-family function written with the argument missing in the *host*
text; the value itself is visible only in the retail disassembly. This audit reads the asm of the dtk splits
(build/GFZE01/**/asm/**/*.s: every one of the 7351 retail functions of the USA build, including the matched ones) and
compares it with the C declarations (libclang, aarch64 host parse, the scan cache of `_clang.py`).

A control-flow graph and a forward data-flow (reaching definitions of r0-r31 / f0-f13 plus a small constant lattice:
`lis`/`addi sym@l`, `li`, `mr`) are built per function. A `bl` clobbers r0, r3-r12, f0-f13 (a definition at the call).

  R-undeclared    the function reads r3-r10 / f1-f8 before writing them (an *entry* register) and its C declares fewer
                  parameters of that class: the callee reads whatever the caller left (or an uninitialised local that
                  MWCC put in an argument register). Not reported: the `stw rN` / `stfd fN` of a varargs save area, the
                  `_savegpr`/`_restgpr`/`_savefpr`/`_restfpr` helpers (they preserve r3-r10: not calls), zeroing idioms
                  (`xor rX, rX, rX`, `ps_sub fX, fX, fX`), functions without any C declaration.
                  HIGH  every path reads the register (the whole function depends on the caller's leftover);
                  MED   some path reads it (the other paths write it first);
                  LOW   only a store to the stack reads it (a spill: nothing is computed from the value).
  R-varargs-short a call to a variadic function whose last named parameter is a `char *` (the printf family and every
                  one the tree defines or declares: the same set as `fmtargs_audit.py`) with a literal format found in
                  the asm data: the registers r3..rN the conversions need (long long: a pair; `*`: one; `%f`: f1..) are
                  not all set for this call. A register is "passed" when it is defined between the previous call (or the
                  start of the block) and this `bl`; `r3`/`f1` straight from the previous call's return also pass.
                  HIGH  a missing register still holds the caller's entry value (and is not a parameter of the function) or
                        a call's clobbered result;
                  MED   it holds the function's own parameter unchanged (`fn_800565FC(fmt)` with arg1 still in r4), or a
                        value defined in another block and read by something else (M-136: `clrlwi. r6, r28, 24` ahead of
                        the branches). A CSE'd real argument and a leftover look the same in the asm: every MED row
                        needs the host C read (does it pass the argument?);
                  LOW   a constant (`li` / `lis`+`addi`) or a merge of several definitions (a ternary or clamp argument).
                  A register defined before a branch and read by nothing else before the call is an argument set across
                  the branch and is not reported.
  R-passthrough   a call to a function whose C declares fewer parameters than the caller sets: r3..rN are all set
                  (at the call: defined in the block since the previous call) and a register beyond the declared ones is
                  set and read by nothing else before the `bl`, i.e. a value the C does not pass. Callees with a struct
                  by value, `...` or no prototype are skipped.
                  HIGH  the callee has a C definition (the register is certainly dropped by the C);
                  MED   the callee is only declared (or defined by `#ifdef __MWERKS__` asm).

Ranks as the other audits: proved (HIGH), likely (MED), coincidence (LOW), triaged (a row of tools/portable/regread_triage.json:
[{file, fn?, check, callee?, fmt?, reg?, why}], `why` mandatory, `file` a glob, `fmt`/`reg` substrings of the key). Keys have no
line or address: `file|fn|check|detail` (`#n` for the n-th identical key of one function).

  python3 tools/portable/regread_audit.py [--only SUBSTR] [--check R-undeclared,R-varargs-short,R-passthrough] [--all]
        [--jobs N] [--json OUT] [--md OUT] [--triage F | --no-triage] [--unresolved] [--no-scan-cache]
        [--decls-cache FILE]   (development aid: reuse the merged C declarations of an earlier run, stale after a C edit)

Not handled: a format built at run time or in a table, `bctrl` calls, tail calls (`b fn`) of varargs functions, the PAL/JP builds
(the asm is USA's), and anything the host-visible text of an `#ifdef __MWERKS__` branch hides (the C side is the host parse).
"""
import collections
import fnmatch
import json
import multiprocessing
import os
import re
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
if __name__ == "__main__" and ("-h" in sys.argv[1:] or "--help" in sys.argv[1:]):
    print(__doc__)
    sys.exit(0)
sys.path.insert(0, str(HERE))
from _clang import ARGS, K, ROOT, rel, scan, slotted, source_files  # noqa: E402
import clang.cindex as ci  # noqa: E402

TK = ci.TypeKind
ASM_ROOT = ROOT / "build/GFZE01"
RANKORDER = {"proved": 0, "likely": 1, "triaged": 2, "coincidence": 3}
RANK_OF = {"HIGH": "proved", "MED": "likely", "LOW": "coincidence"}
CHECKS = ("R-undeclared", "R-varargs-short", "R-passthrough")


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


# ------------------------------------------------------------------------------------------- C declarations

INT_KINDS = {TK.BOOL, TK.CHAR_U, TK.UCHAR, TK.CHAR16, TK.CHAR32, TK.USHORT, TK.UINT, TK.ULONG, TK.CHAR_S, TK.SCHAR,
             TK.WCHAR, TK.SHORT, TK.INT, TK.LONG, TK.ENUM}
PTR_KINDS = {TK.POINTER, TK.BLOCKPOINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.VARIABLEARRAY, TK.FUNCTIONPROTO,
             TK.FUNCTIONNOPROTO}
CHAR_KINDS = {TK.CHAR_S, TK.SCHAR, TK.UCHAR, TK.CHAR_U}


def pcls(t):
    """PowerPC EABI class of a parameter: 'g' one GPR (int, pointer, uptr = unsigned long), 'G' a GPR pair (long long),
    'f' one FPR, 'r' a record (by value: the count is not known), '?' otherwise."""
    c = t.get_canonical()
    k = c.kind
    if k in PTR_KINDS or k in INT_KINDS:
        return "g"
    if k in (TK.LONGLONG, TK.ULONGLONG):
        return "G"
    if k in (TK.FLOAT, TK.DOUBLE, TK.LONGDOUBLE):
        return "f"
    if k == TK.RECORD:
        return "r"
    return "?"


def per_file(tu, path):
    out = []
    for c in tu.cursor.walk_preorder():
        if c.kind != K.FUNCTION_DECL or c.location.file is None or c.spelling.startswith("__builtin"):
            continue
        where = rel(c.location.file.name)
        if where is None:
            continue
        isdef = c.is_definition()
        if isdef and (where != path or c.storage_class == ci.StorageClass.STATIC):
            if not (isdef and where == path):
                continue
        t = c.type.get_canonical()
        proto = t.kind == TK.FUNCTIONPROTO
        args = list(c.get_arguments())
        variadic = bool(proto and t.is_function_variadic())
        fmt = False
        if variadic and args:
            lt = args[-1].type.get_canonical()
            fmt = lt.kind == TK.POINTER and lt.get_pointee().get_canonical().kind in CHAR_KINDS
        out.append({"name": c.spelling, "file": where, "def": isdef, "proto": proto or (isdef and bool(args)),
                    "knr": (not proto), "variadic": variadic, "fmt": fmt,
                    "params": "".join(pcls(a.type) for a in args), "static": c.storage_class == ci.StorageClass.STATIC,
                    "line": c.location.line})
    return out


def merge_decls(results):
    """name -> one entry: the definition when there is one (the only one, or the first of identical signatures)."""
    by = collections.defaultdict(list)
    for rows in results:
        for d in rows:
            by[d["name"]].append(d)
    out = {}
    for n, ds in by.items():
        defs = [d for d in ds if d["def"]]
        pool = defs or ds
        sigs = {(d["params"], d["variadic"], d["proto"]) for d in pool}
        d = dict(pool[0])
        d["ambiguous"] = len(sigs) > 1
        d["has_def"] = bool(defs)
        out[n] = d
    return out


def reg_counts(params):
    """(GPRs used, FPRs used, uncertain) of a parameter string. A GPR pair starts at an odd register (r3, r5, ...)."""
    g = f = 0
    unsure = False
    for c in params:
        if c == "g":
            g += 1
        elif c == "G":
            if g % 2:
                g += 1
            g += 2
        elif c == "f":
            f += 1
        else:
            unsure = True
    return g, f, unsure


# ----------------------------------------------------------------------------------------------- asm parsing

INS = re.compile(r"/\* ([0-9A-F]{8}) [0-9A-F]{8}  (?:[0-9A-F]{2} ){4}\*/\t(\S+)\s*(.*)$")
FNLINE = re.compile(r"^\.fn (\S+),")
OBJLINE = re.compile(r"^\.obj (\"[^\"]+\"|\S+?),")
HDRLINE = re.compile(r"^# (\.\w+):0x[0-9A-F]+ \| 0x([0-9A-F]+) \| size: 0x([0-9A-F]+)")
LABEL = re.compile(r"^(\.L_[0-9A-Fa-f]+):")
RELLINE = re.compile(r"^\t\.rel (\S+), (\.L_\S+)")


def unescape(s):
    out = bytearray()
    i = 0
    while i < len(s):
        ch = s[i]
        if ch != "\\":
            out += ch.encode("latin-1", "replace")
            i += 1
            continue
        i += 1
        e = s[i]
        if e in "01234567":
            j = i
            while j < len(s) and j < i + 3 and s[j] in "01234567":
                j += 1
            out.append(int(s[i:j], 8) & 255)
            i = j
        elif e == "x":
            j = i + 1
            while j < len(s) and s[j] in "0123456789abcdefABCDEF":
                j += 1
            out.append(int(s[i + 1:j], 16) & 255)
            i = j
        else:
            out += {"n": b"\n", "t": b"\t", "r": b"\r", "\\": b"\\", '"': b'"', "'": b"'", "a": b"\a", "b": b"\b",
                    "f": b"\f", "v": b"\v"}.get(e, e.encode())
            i += 1
    return bytes(out)


def strip_name(n):
    return n[1:-1] if n.startswith('"') else n


def parse_asm(path):
    """One split file: functions {name: (instrs, labels, jumptargets)}, objects [(name, sec, addr, size, bytes|None)]."""
    funcs, objs = {}, []
    cur = None
    ins, labels = [], {}
    obj = None
    hdr = None
    content = None
    has_text = False
    rels = collections.defaultdict(list)
    tables = collections.defaultdict(list)
    for line in open(path, errors="replace"):
        if cur is not None:
            m = INS.match(line)
            if m:
                ops = m.group(3)
                h = ops.find("#")
                if h >= 0:
                    ops = ops[:h]
                ins.append((int(m.group(1), 16), m.group(2), ops.strip()))
                continue
            m = LABEL.match(line)
            if m:
                labels[m.group(1)] = len(ins)
                continue
            if line.startswith(".endfn"):
                funcs[cur] = (ins, labels)
                cur = None
            continue
        if obj is not None:
            if line.startswith(".endobj"):
                objs.append((obj, hdr[0], hdr[1], hdr[2], bytes(content) if has_text else None, ptrs))
                obj = None
                continue
            s = line.strip()
            if s.startswith(".string") or s.startswith(".ascii"):
                q = s.index('"')
                b = unescape(s[q + 1:s.rindex('"')])
                content += b + (b"\0" if s.startswith(".string") else b"")
                has_text = True
            elif s.startswith(".skip"):
                content += bytes(int(s.split()[1], 0))
            elif s.startswith((".byte", ".2byte", ".4byte")):
                w = {".byte": 1, ".2byte": 2, ".4byte": 4}[s.split()[0]]
                for x in s[len(s.split()[0]):].split(","):
                    try:
                        content += (int(x.strip(), 0) & ((1 << (8 * w)) - 1)).to_bytes(w, "big")
                    except ValueError:
                        if w == 4:
                            ptrs[len(content)] = x.strip()
                        content += bytes(w)
                has_text = True
            elif s.startswith(".float"):
                content += bytes(4 * len(s.split(None, 1)[1].split(",")))
            elif s.startswith(".8byte") or s.startswith(".double"):
                content += bytes(8 * len(s.split(None, 1)[1].split(",")))
            else:
                m = RELLINE.match(line)
                if m:
                    rels[m.group(1)].append(m.group(2))
                    tables[obj].append(m.group(2))
                    content += bytes(4)
            continue
        m = HDRLINE.match(line)
        if m:
            hdr = (m.group(1), int(m.group(2), 16), int(m.group(3), 16))
            continue
        m = FNLINE.match(line)
        if m:
            cur = m.group(1)
            ins, labels = [], {}
            continue
        m = OBJLINE.match(line)
        if m and hdr is not None:
            obj = strip_name(m.group(1))
            ptrs = {}
            content = bytearray()
            has_text = False
    out = {}
    for n, (i, l) in funcs.items():
        out[n] = (i, l, rels.get(n, []), tables)
    return out, objs


def asm_files():
    """(module, [files]) for the DOL and every REL module of the USA build."""
    roots = [("dol", ASM_ROOT / "asm/dol")]
    for d in sorted(ASM_ROOT.iterdir()):
        a = d / "asm"
        if d.is_dir() and a.is_dir() and d.name != "asm":
            roots.append((d.name, a))
    out = []
    for mod, r in roots:
        out.append((mod, sorted(str(p) for p in r.rglob("*.s"))))
    return out


# ------------------------------------------------------------------------------------- instruction semantics

REGRX = re.compile(r"(?<![\w.])([rf])(\d+)(?![\w])")
STORES = {"stb", "stbu", "stbx", "sth", "sthbrx", "sthu", "sthx", "stw", "stwbrx", "stwu", "stwux", "stwx", "stmw",
          "stfd", "stfdu", "stfdx", "stfiwx", "stfs", "stfsu", "stfsx", "psq_st", "psq_stu", "psq_stux", "psq_stx",
          "stwcx", "stbux", "sthux", "stfdux", "stfsux", "stswi", "stswx"}
UPDATE_STORE = {"stbu", "stwu", "stwux", "stfdu", "stfsu", "sthu", "psq_stu", "psq_stux", "stbux", "sthux", "stfdux",
                "stfsux"}
UPDATE_LOAD = {"lbzu", "lfdu", "lfdux", "lfsu", "lhau", "lhzu", "lwzu", "lwzux", "psq_lu", "lbzux", "lhzux", "lfsux",
               "lhaux"}
NODEF = {"isync", "sync", "nop", "rfi", "sc", "eieio", "tlbsync", "tlbie", "mcrf", "mcrfs", "mcrxr", "crand", "cror",
         "crclr", "crset", "crxor", "crmove", "creqv", "crnor", "crandc", "crorc", "crnand", "twui", "tw", "twi", "icbi",
         "mtfsf", "mtfsb1", "mtfsb0", "mtfsfi", "dcbf", "dcbi", "dcbst", "dcbt", "dcbtst", "dcbz", "dcbz_l"}
CALLS = {"bl", "bla", "bctrl", "blrl"}
BRANCHES = {"b", "blr", "bctr", "beq", "bne", "blt", "bgt", "ble", "bge", "bns", "bso", "bdnz", "bdz", "bnl", "bng", "bun", "bnu"}
CLOBBER_G = [0] + list(range(3, 13))
GIDX = 32     # state index of f0


def reg_index(kind, n):
    if kind == "r":
        return n if n < 32 else None
    return GIDX + n if n < 14 else None


_dec = {}


def decode(mn, ops):
    """(defs, uses, flags) with registers as state indices. flags: 'call', 'ret', 'branch'(target label or None), 'cond',
    'tail' (b to a function name), 'store', 'mem' (base reg index of the store address)."""
    key = (mn, ops)
    r = _dec.get(key)
    if r is not None:
        return r
    base = mn.rstrip(".")
    base = base[:-1] if base.endswith("+") or base.endswith("-") else base
    toks = [(m.group(1), int(m.group(2))) for m in REGRX.finditer(ops)]
    regs = [reg_index(k, n) for k, n in toks]
    flags = {}
    defs, uses = [], []
    if base == "bl" and ops.startswith(("_savegpr_", "_savefpr_", "_restgpr_", "_restfpr_")):
        # compiler helpers: the argument and return registers are preserved (a prologue/epilogue, not a call)
        if ops.startswith("_restgpr_"):
            defs = list(range(int(ops.split("_")[-1]), 32))
        res = (defs, [], flags)
    elif base in CALLS:
        flags["call"] = True
        if base == "bctrl":
            flags["indirect"] = True
        res = (defs, uses, flags)
    elif base in BRANCHES or base[:-2] in BRANCHES and base.endswith("lr"):
        if base.endswith("lr") and base not in BRANCHES:
            flags["ret"] = True
            flags["cond"] = True
        elif base == "blr":
            flags["ret"] = True
            flags["cond"] = False
        elif base == "bctr":
            flags["computed"] = True
        else:
            opl = ops.split(",")[-1].strip() if ops else ""
            flags["branch"] = opl
            flags["cond"] = base != "b"
            if not opl.startswith(".L_"):
                flags["tail"] = True
        res = (defs, uses, flags)
    elif base in STORES or base.startswith("st"):
        uses = [x for x in regs if x is not None]
        flags["store"] = True
        m = re.search(r"\((r\d+)\)", ops)
        if m:
            flags["mem"] = reg_index("r", int(m.group(1)[1:]))
        if base in UPDATE_STORE and regs:
            defs = [regs[-1] if "(" in ops else regs[1]] if len(regs) > 1 else []
            defs = [d for d in defs if d is not None]
        res = (defs, uses, flags)
    elif base.startswith("cmp") or base.startswith("fcmp") or base in NODEF or base.startswith("mt") \
            or base.startswith("dcb") or base.startswith("tw"):
        res = ([], [x for x in regs if x is not None], flags)
    elif base == "lmw":
        d0 = regs[0] if regs else None
        defs = list(range(d0, 32)) if d0 is not None else []
        res = (defs, [x for x in regs[1:] if x is not None], flags)
    else:
        d = regs[0] if regs else None
        rest = [x for x in regs[1:] if x is not None]
        # r0 as the base register of an address / addi is the literal 0, not a use
        if base == "rlwimi" and d is not None:
            rest.append(d)
        defs = [d] if d is not None else []
        if base in ("xor", "subf", "subfc", "andc", "ps_sub", "fsub", "fsubs") and len(regs) == 3 and regs[1] == regs[2] and not ops.count("("):
            rest = []       # a zeroing idiom: the result does not depend on the input
        if base in UPDATE_LOAD and len(regs) > 1 and regs[-1] is not None:
            defs.append(regs[-1])
        res = (defs, rest, flags)
    _dec[key] = res
    return res


def sym_operand(op):
    """(name, offset, kind) of a `sym[+off]@ha|@l|@sda21` operand, else None."""
    m = re.match(r'^("[^"]+"|[A-Za-z_.$][\w.$]*)(?:([+-]0x[0-9A-Fa-f]+|[+-]\d+))?@(ha|l|h|sda21|sda2)\b', op)
    if not m:
        return None
    return strip_name(m.group(1)), (int(m.group(2), 0) if m.group(2) else 0), m.group(3)


def to_int(s):
    try:
        return int(s, 0)
    except ValueError:
        return None


def split_ops(ops):
    out, depth, cur = [], 0, ""
    for ch in ops:
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
        if ch == "," and depth == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


def value_of(mn, ops, vals, ctx=None):
    """The constant lattice value an instruction gives its destination (None: unknown)."""
    base = mn.rstrip(".")
    o = split_ops(ops)
    if base == "li" and len(o) == 2:
        s = sym_operand(o[1])
        if s and s[2] in ("sda21", "sda2"):
            return ("sym", s[0], s[1])
        v = to_int(o[1])
        return ("int", v) if v is not None else None
    if base == "lis" and len(o) == 2:
        s = sym_operand(o[1])
        if s and s[2] in ("ha", "h"):
            return ("hi", s[0], s[1])
        v = to_int(o[1])
        return ("int", (v << 16) & 0xFFFFFFFF) if v is not None else None
    if base == "addi" and len(o) == 3:
        s = sym_operand(o[2])
        a = int(o[1][1:]) if re.fullmatch(r"r\d+", o[1]) else None
        if s:
            if s[2] == "l":
                return ("sym", s[0], s[1])
            if s[2] in ("sda21", "sda2"):
                return ("sym", s[0], s[1])
            return None
        v = to_int(o[2])
        if v is None or a is None:
            return None
        if a == 1:
            return ("stack", v)
        av = vals[a] if a < 32 else None
        if av and av[0] in ("sym", "idx"):
            return (av[0], av[1], av[2] + v) + av[3:]
        if av and av[0] == "int":
            return ("int", (av[1] + v) & 0xFFFFFFFF)
        return None
    if base in ("lwz", "lwzx") and ctx is not None and len(o) >= 2:
        asm, module, path = ctx
        if base == "lwz":
            m = re.match(r"^(.+)\((r\d+)\)$", o[1])
            if not m:
                return None
            sy = sym_operand(m.group(1))
            if sy and sy[2] in ("l", "sda21", "sda2"):
                tgt = (sy[0], sy[1], None)
            else:
                d = to_int(m.group(1))
                av = vals[int(m.group(2)[1:])] if m.group(2) != "r0" else None
                if d is not None and av and av[0] == "idx":
                    return ("tbl", av[1], av[2] + d, av[3] if len(av) > 3 else None)
                if d is None or not av or av[0] != "sym":
                    return None
                tgt = (av[1], av[2] + d, av[3] if len(av) > 3 else None)
            pth = tgt[2] or path
            p = asm.ptr_at(module, pth, tgt[0], tgt[1])
            return ("sym", p[0], p[1], p[2]) if p else None
        if len(o) == 3 and re.fullmatch(r"r\d+", o[1]) and re.fullmatch(r"r\d+", o[2]):
            for x in (o[1], o[2]):
                av = vals[int(x[1:])] if x != "r0" else None
                if av and av[0] in ("sym", "idx"):
                    return ("tbl", av[1], av[2], av[3] if len(av) > 3 else None)
        return None
    if base == "addis" and len(o) == 3 and re.fullmatch(r"r\d+", o[1]):
        av = vals[int(o[1][1:])] if o[1] != "r0" else None
        v = to_int(o[2])
        if av and av[0] == "sym" and v is not None:
            return ("sym", av[1], av[2] + (v << 16)) + av[3:]
        return None
    if base == "add" and len(o) == 3 and all(re.fullmatch(r"r\d+", x) for x in o):
        for x, y in ((o[1], o[2]), (o[2], o[1])):
            av = vals[int(x[1:])] if x != "r0" else None
            bv = vals[int(y[1:])] if y != "r0" else None
            if av and av[0] == "sym" and not (bv and bv[0] in ("sym", "int")):
                return ("idx", av[1], av[2]) + av[3:]
        return None
    if base == "mr" and len(o) == 2 and re.fullmatch(r"r\d+", o[1]):
        a = int(o[1][1:])
        return vals[a]
    if base == "ori" and len(o) == 3 and re.fullmatch(r"r\d+", o[1]):
        a = vals[int(o[1][1:])]
        v = to_int(o[2])
        if a and a[0] == "int" and v is not None:
            return ("int", a[1] | v)
    return None


# ------------------------------------------------------------------------------------------- flow analysis

def _alts(v):
    if v is None:
        return None
    if v[0] == "sym":
        return {v}
    if v[0] == "syms":
        return set(v[1])
    return None


def merge_vals(a, b):
    """Meet of two lattice values: equal -> itself; two string/pointer addresses -> the set of both (a ternary of two
    texts); anything else -> unknown."""
    x, y = _alts(a), _alts(b)
    if x is None or y is None:
        return None
    u = x | y
    if len(u) > 8:
        return None
    return ("syms", tuple(sorted(u, key=repr)))


class Func:
    """A decoded function: instrs with decode info, basic blocks, and the data-flow result."""

    def __init__(self, name, ins, labels, jt, tables):
        self.name = name
        self.ctx = None
        self.addr = [i[0] for i in ins]
        self.mn = [i[1] for i in ins]
        self.ops = [i[2] for i in ins]
        self.dec = [decode(i[1], i[2]) for i in ins]
        self.labels = labels
        self.jt = [labels[l] for l in jt if l in labels]
        n = len(ins)
        starts = {0} | set(labels.values())
        for i in range(n):
            f = self.dec[i][2]
            if f.get("branch") is not None or f.get("ret") or f.get("computed"):
                starts.add(i + 1)
        starts = sorted(s for s in starts if s < n)
        self.blocks = [(s, (starts[k + 1] if k + 1 < len(starts) else n)) for k, s in enumerate(starts)]
        self.block_of = {}
        for bi, (s, e) in enumerate(self.blocks):
            for i in range(s, e):
                self.block_of[i] = bi
        self.succ = []
        for bi, (s, e) in enumerate(self.blocks):
            last = self.dec[e - 1][2] if e > s else {}
            nx = []
            if last.get("ret") and not last.get("cond"):
                pass
            elif last.get("computed"):
                targets = self.jt
                for k in range(e - 1, max(s, e - 14) - 1, -1):
                    m = re.search(r"(jumptable_\w+)@", self.ops[k])
                    if m and m.group(1) in tables:
                        targets = [labels[l] for l in tables[m.group(1)] if l in labels]
                        break
                nx = [self.block_of[t] for t in targets if t in self.block_of]
            elif last.get("branch") is not None:
                t = labels.get(last["branch"])
                if t is not None and t in self.block_of:
                    nx.append(self.block_of[t])
                if last.get("cond") and e < n:
                    nx.append(self.block_of[e])
                if last.get("tail") and not last.get("cond"):
                    nx = []
            elif e < n:
                nx.append(self.block_of[e])
            self.succ.append(nx)

    def entry_state(self):
        vals = [None] * 46
        defs = [frozenset((-1,)) for _ in range(46)]
        return vals, defs

    def step(self, i, vals, defs):
        d, u, f = self.dec[i]
        mn = self.mn[i]
        if f.get("call"):
            for r in CLOBBER_G:
                vals[r] = None
                defs[r] = frozenset((i,))
            for r in range(GIDX, GIDX + 14):
                vals[r] = None
                defs[r] = frozenset((i,))
            if mn == "bl" and not self.ops[i].startswith("."):
                vals[3] = ("ret", self.ops[i])
            return
        if mn.startswith("b") and mn not in ("blr",) and f.get("tail") and f.get("branch"):
            return
        if not d:
            return
        v = None
        if d and len(d) == 1 and d[0] < 32:
            v = value_of(mn, self.ops[i], vals, self.ctx)
        for x in d:
            vals[x] = None
            defs[x] = frozenset((i,))
        if v is not None:
            vals[d[0]] = v

    def solve(self):
        nb = len(self.blocks)
        self.inst = [None] * nb
        if nb == 0:
            return
        self.inst[0] = self.entry_state()
        work = [0]
        inwork = {0}
        seen_out = {}
        it = 0
        while work and it < 200000:
            it += 1
            b = work.pop(0)
            inwork.discard(b)
            vals = list(self.inst[b][0])
            defs = list(self.inst[b][1])
            s, e = self.blocks[b]
            for i in range(s, e):
                self.step(i, vals, defs)
            for t in self.succ[b]:
                cur = self.inst[t]
                if cur is None:
                    self.inst[t] = (list(vals), list(defs))
                    ch = True
                else:
                    ch = False
                    cv, cd = cur
                    for r in range(46):
                        if cv[r] != vals[r] and cv[r] is not None:
                            m = merge_vals(cv[r], vals[r])
                            if m != cv[r]:
                                cv[r] = m
                                ch = True
                        nd = cd[r] | defs[r]
                        if nd != cd[r]:
                            cd[r] = nd
                            ch = True
                if ch and t not in inwork:
                    work.append(t)
                    inwork.add(t)

    def walk(self, visit):
        """visit(i, vals, defs) on the state before every instruction of the reachable blocks."""
        for b, (s, e) in enumerate(self.blocks):
            if self.inst[b] is None:
                continue
            vals = list(self.inst[b][0])
            defs = list(self.inst[b][1])
            for i in range(s, e):
                visit(i, vals, defs)
                self.step(i, vals, defs)


# -------------------------------------------------------------------------------------------- format strings

CONV = re.compile(r"%(?:[-+ #0]*)(\*|\d+)?(?:\.(\*|\d+))?(hh|h|ll|l|j|z|t|L)?([diouxXeEfFgGaAcspn%])")


def format_args(fmt):
    """(gpr args list of 'g'/'G', fpr count) the conversions of a printf format consume; None if it is not parsable."""
    g = []
    f = 0
    for m in CONV.finditer(fmt):
        w, p, ln, cv = m.groups()
        if cv == "%":
            continue
        if w == "*":
            g.append("g")
        if p == "*":
            g.append("g")
        if cv in "eEfFgGaA":
            f += 1
        elif ln == "ll" or ln == "j" and False:
            g.append("G")
        else:
            g.append("g")
    return g, f


SCAN_CONV = re.compile(r"%(\*)?(\d+)?(hh|h|ll|l|L|j|z|t)?([diouxXeEfFgGaAcspn%]|\[\^?\]?[^\]]*\])")


def scan_args(fmt):
    """scanf family: every conversion not suppressed by `*` takes one pointer in a GPR, floats included."""
    return ["g" for m in SCAN_CONV.finditer(fmt) if not m.group(1) and m.group(4) != "%"], 0


def gpr_needed(fixed, convs):
    """Indices (0 = r3) of the GPRs the call must set after `fixed` single-GPR parameters and the conversions: a long long
    takes a pair starting at an even index (r3, r5, r7, r9) and leaves the odd register before it as padding; what
    does not fit in r3-r10 goes to the stack and is not checked."""
    n = fixed
    need = list(range(fixed))
    for c in convs:
        if c == "G":
            if n % 2:
                n += 1
            need += [n, n + 1]
            n += 2
        else:
            need.append(n)
            n += 1
    return [x for x in need if x < 8]


# ------------------------------------------------------------------------------------------------- the audit

class Asm:
    def __init__(self):
        self.funcs = {}          # name -> (module, file, ins, labels, jt)
        self.objs = {}           # (module, sec, addr) -> (name, size, bytes|None)
        self.objsorted = {}      # (module, sec) -> sorted [(addr, size, bytes, name)]
        self.names = {}          # global name -> (module, sec, addr)
        self.local = {}          # file -> {name: (sec, addr)}

    def add(self, module, path, funcs, objs):
        loc = self.local.setdefault(path, {})
        for n, (i, l, jt, tb) in funcs.items():
            self.funcs[n] = (module, path, i, l, jt, tb)
        for name, sec, addr, size, content, ptrs in objs:
            self.objs[(module, sec, addr)] = (name, size, content)
            loc[name] = (sec, addr)
            self.names.setdefault(name, (module, sec, addr))
            self.objsorted.setdefault((module, sec), []).append((addr, size, content, name, ptrs, path))

    def finish(self):
        for k, v in self.objsorted.items():
            v.sort(key=lambda x: x[0])
        self._starts = {k: [x[0] for x in v] for k, v in self.objsorted.items()}

    def locate(self, module, path, name, off):
        """(module, section, address, object entry) of `name+off`, the file-local object first; None when unknown."""
        import bisect
        loc = self.local.get(path, {}).get(name)
        if loc is not None:
            sec, addr = loc
            mod = module
        else:
            g = self.names.get(name)
            if g is None:
                return None
            mod, sec, addr = g
        lst = self.objsorted.get((mod, sec))
        if not lst:
            return None
        a = addr + off
        k = bisect.bisect_right(self._starts[(mod, sec)], a) - 1
        if k < 0:
            return None
        e = lst[k]
        if not (e[0] <= a < e[0] + max(e[1], 1)):
            return None
        return mod, sec, a, e

    def string_at(self, module, path, name, off):
        r = self.locate(module, path, name, off)
        if r is None:
            return None
        _, _, a, (base, size, content, _n, _p, _f) = r
        if content is None:
            return None
        end = content.find(b"\0", a - base)
        if end < 0:
            return None
        return content[a - base:end].decode("latin-1")

    PTRTOK = re.compile(r'^("[^"]+"|[\w$.@]+)(?:([+-]0x[0-9A-Fa-f]+))?$')

    def ptr_at(self, module, path, name, off):
        """The relocated pointer stored at `name+off` as (target name, addend, file of the object), else None."""
        r = self.locate(module, path, name, off)
        if r is None:
            return None
        _, _, a, (base, size, content, _n, ptrs, fpath) = r
        tok = ptrs.get(a - base)
        if tok is None:
            return None
        m = self.PTRTOK.match(tok)
        if not m:
            return None
        return strip_name(m.group(1)), int(m.group(2), 0) if m.group(2) else 0, fpath

    def table_strings(self, module, path, name, off, cap=96):
        """The strings of the consecutive pointer entries from `name+off` (a text table), None when the first is not one."""
        out = []
        for k in range(cap):
            p = self.ptr_at(module, path, name, off + 4 * k)
            if p is None:
                break
            sv = self.string_at(module, p[2], p[0], p[1])
            if sv is None:
                break
            out.append(sv)
        return out or None


@slotted
def _parse_job(job):
    mod, path = job
    return mod, path, parse_asm(path)


def load_asm(jobs):
    asm = Asm()
    work = [(mod, p) for mod, files in asm_files() for p in files]
    if jobs <= 1:
        res = map(_parse_job, work)
    else:
        pool = multiprocessing.get_context("fork").Pool(jobs)
        res = pool.imap(_parse_job, work, chunksize=16)
    for mod, path, (funcs, objs) in res:
        asm.add(mod, path, funcs, objs)
    if jobs > 1:
        pool.close()
        pool.join()
    asm.finish()
    return asm


def reg_name(r):
    return "r%d" % r if r < 32 else "f%d" % (r - GIDX)


def window_defs(F, call_i):
    """Registers defined between the previous call (or the block start) and call_i, as {reg: last def index}."""
    b = F.block_of[call_i]
    s, _ = F.blocks[b]
    d = {}
    k = call_i - 1
    while k >= s and not F.dec[k][2].get("call"):
        k -= 1
    start = k + 1 if k >= s else s
    prev_call = k if k >= s else None
    for k in range(start, call_i):
        for r in F.dec[k][0]:
            d[r] = k
    return d, start, prev_call


def analyze(F, decls, asm, module, path, want, stats):
    """The rows of one function."""
    rows = []
    decl = decls.get(F.name)
    n = len(F.mn)
    variadic_prologue = any(F.mn[i].startswith(("bne", "beq")) and "cr1" in F.ops[i] for i in range(min(n, 24)))

    # entry reads of every function (also read by the R-passthrough post-pass)
    ereads = set()

    def visit_reads(i, vals, defs):
        for r in F.dec[i][1]:
            if (3 <= r <= 10 or GIDX + 1 <= r <= GIDX + 8) and -1 in defs[r]:
                ereads.add(r)
    F.walk(visit_reads)
    stats["_reads"][F.name] = ereads

    # ---- R-undeclared
    if "R-undeclared" in want and decl is not None and not decl["ambiguous"] and not F.name.startswith(("_save", "_rest")):
        if decl["proto"] or decl["has_def"]:
            ng, nf, unsure = reg_counts(decl["params"])
            if not unsure:
                reads = {}      # reg -> [all_paths, only_store, first addr]

                def visit(i, vals, defs):
                    d, u, f = F.dec[i]
                    for r in u:
                        if not (3 <= r <= 10 or GIDX + 1 <= r <= GIDX + 8):
                            continue
                        if -1 not in defs[r]:
                            continue
                        store = f.get("store", False)
                        if store and f.get("mem") == 1 and ((decl["variadic"] and i < 400) or (variadic_prologue and i < 40)):
                            continue
                        e = reads.setdefault(r, [True, True, F.addr[i]])
                        if defs[r] != frozenset((-1,)):
                            e[0] = False
                        if not store:
                            e[1] = False
                F.walk(visit)
                for r, (allp, onlystore, a) in sorted(reads.items()):
                    gi = r - 2 if r < 32 else r - GIDX
                    declared = ng if r < 32 else nf
                    if gi <= declared:
                        continue
                    cls = "LOW" if onlystore else "HIGH" if allp else "MED"
                    if not decl["has_def"] and cls == "HIGH":
                        cls = "MED"
                    cn = decl["params"]
                    rows.append({"check": "R-undeclared", "cls": cls, "detail": "%s read from the caller (declared %d %s param%s)"
                                 % (reg_name(r), declared, "GPR" if r < 32 else "FPR", "" if declared == 1 else "s"),
                                 "addr": a, "callee": "", "fmt": "", "reg": reg_name(r), "only_store": onlystore,
                                 "all_paths": allp, "def_in_c": decl["has_def"]})

    # ---- calls
    own = reg_counts(decl["params"])[:2] if decl is not None and (decl["proto"] or decl["has_def"]) else (0, 0)
    if "R-varargs-short" in want or "R-passthrough" in want:
        def visit_call(i, vals, defs):
            d, u, f = F.dec[i]
            if not f.get("call") or f.get("indirect"):
                return
            m = re.match(r'^("[^"]+"|\S+)$', F.ops[i])
            if not m or F.mn[i] not in ("bl",):
                return
            callee = strip_name(m.group(1))
            cd = decls.get(callee)
            if cd is None or cd["ambiguous"]:
                return
            wd, start, prev_call = window_defs(F, i)
            if cd["variadic"] and cd["fmt"] and "R-varargs-short" in want:
                call_varargs(F, i, callee, cd, vals, defs, wd, prev_call, asm, module, path, rows, stats, own)
            elif cd["proto"] and not cd["variadic"] and "R-passthrough" in want:
                call_passthrough(F, i, callee, cd, wd, start, prev_call, rows, stats)
        F.walk(visit_call)
    return rows


def passed(F, r, call_i, vals, defs, wd, prev_call, own=(0, 0)):
    """('ok'|'entry'|'clobber'|'resid'|'const', note)."""
    if r in wd:
        return "ok", ""
    ds = defs[r]
    if ds == frozenset((prev_call,)) and prev_call is not None and r in (3, GIDX + 1):
        return "ok", "return value of the previous call"
    if -1 in ds:
        if (r < 32 and r - 3 < own[0]) or (r >= 32 and r - GIDX - 1 < own[1]):
            return "param", "the function's own parameter %s, unchanged (passed through, or a leftover: read the C)" % reg_name(r)
        return "entry", "still the entry value (not a parameter of this function)"
    nonc = [j for j in ds if j >= 0 and not F.dec[j][2].get("call")]
    if not nonc:
        return "clobber", "result of a call (not a return register)"
    if all(j < call_i and not any(r in F.dec[k][1] for k in range(j + 1, call_i)) for j in nonc):
        return "ok", "set for this call across a branch (nothing else reads the value)"
    if all(re.match(r"^(li|lis) ", F.mn[j] + " ") or (F.mn[j] == "addi" and "@l" in F.ops[j]) for j in nonc):
        return "const", "a constant set at %s" % ", ".join("%08X" % F.addr[j] for j in sorted(nonc))
    if len(nonc) > 1 and all(F.block_of[j] != F.block_of[call_i] for j in nonc):
        return "phi", "merged from %d definitions (%s)" % (len(nonc), ", ".join("%08X %s %s" % (F.addr[j], F.mn[j], F.ops[j])
                                                                           for j in sorted(nonc)[:3]))
    return "resid", "defined at %s in %s" % (", ".join("%08X %s %s" % (F.addr[j], F.mn[j], F.ops[j]) for j in sorted(nonc)[:2]),
                                             "another block" if all(F.block_of[j] != F.block_of[call_i] for j in nonc) else "the block")


_RET = {}


def returned_strings(asm, name):
    """The strings a function can return in r3 when every return path gives a string pointer or a table of them
    (a text getter such as `fn_3_2B750(row, lang)` = table[row * 6 + lang]); None when one path is not resolved."""
    if name in _RET:
        return _RET[name]
    _RET[name] = None
    ent = asm.funcs.get(name)
    if ent is None:
        return None
    module, path, ins, labels, jt, tables = ent
    if len(ins) > 300:
        return None
    G = Func(name, ins, labels, jt, tables)
    G.ctx = (asm, module, path)
    G.solve()
    out = []
    bad = []

    def visit(i, vals, defs):
        f = G.dec[i][2]
        if not f.get("ret") or f.get("cond"):
            return
        v = vals[3]
        sv = None
        if v and v[0] == "sym":
            x = asm.string_at(module, v[3] if len(v) > 3 and v[3] else path, v[1], v[2])
            sv = [x] if x is not None else None
        elif v and v[0] == "tbl":
            sv = asm.table_strings(module, v[3] if len(v) > 3 and v[3] else path, v[1], v[2])
        elif v and v[0] == "syms":
            got = [asm.string_at(module, (e[3] if len(e) > 3 and e[3] else path), e[1], e[2]) for e in v[1]]
            sv = got if all(g is not None for g in got) else None
        if sv is None:
            bad.append(i)
        else:
            out.extend(sv)
    G.walk(visit)
    _RET[name] = out if out and not bad else None
    return _RET[name]


def call_varargs(F, i, callee, cd, vals, defs, wd, prev_call, asm, module, path, rows, stats, own):
    fixed = len(cd["params"])
    fr = 3 + fixed - 1
    if fixed < 1 or cd["params"][-1] != "g" or any(c != "g" for c in cd["params"]):
        return
    fv = vals[fr]
    fmts = None
    if fv and fv[0] == "sym":
        sv = asm.string_at(module, fv[3] if len(fv) > 3 and fv[3] else path, fv[1], fv[2])
        fmts = [sv] if sv is not None else None
    elif fv and fv[0] == "tbl":
        fmts = asm.table_strings(module, fv[3] if len(fv) > 3 and fv[3] else path, fv[1], fv[2])
    elif fv and fv[0] == "syms":
        got = [asm.string_at(module, (e[3] if len(e) > 3 and e[3] else path), e[1], e[2]) for e in fv[1]]
        fmts = got if all(g is not None for g in got) else None
    elif fv and fv[0] == "ret":
        fmts = returned_strings(asm, fv[1])
        if fmts is not None:
            stats["fmt_returned"] += 1
    if fmts is None and not fv:
        ds = sorted(defs[fr])
        if len(ds) == 1 and ds[0] >= 0 and F.dec[ds[0]][2].get("call") and F.mn[ds[0]] == "bl":
            fmts = returned_strings(asm, F.ops[ds[0]])
            if fmts is not None:
                stats["fmt_returned"] += 1
    if fmts is None:
        stats["fmt_unresolved"] += 1
        stats["unres:" + callee] += 1
        stats["unres_rows"].append((F.name, F.addr[i], callee, fv[0] if fv else "?", ",".join(
            "%s %s" % (F.mn[j], F.ops[j]) if j >= 0 else "entry" for j in sorted(defs[fr])[:3])))
        return
    stats["fmt_calls"] += 1
    stats["res:" + callee] += 1
    if len(fmts) > 1:
        stats["fmt_tables"] += 1
    def missing_for(fs):
        convs, nfloat = scan_args(fs) if "scanf" in callee else format_args(fs)
        need = gpr_needed(fixed, convs)
        miss = []
        for k in (3 + x for x in need):
            st, note = passed(F, k, i, vals, defs, wd, prev_call, own)
            if st != "ok":
                miss.append((k, st, note))
        for k in range(1, 1 + min(nfloat, 8)):
            st, note = passed(F, GIDX + k, i, vals, defs, wd, prev_call, own)
            if st != "ok":
                miss.append((GIDX + k, st, note))
        return miss, len(need), nfloat

    def weight(fs):
        c, f = scan_args(fs) if "scanf" in callee else format_args(fs)
        return len(c) + f
    table = len(fmts) > 1
    fmin = min(fmts, key=weight)
    fmax = max(fmts, key=weight)
    missing, ng, nfloat = missing_for(fmin)
    cap = None
    s = fmin
    if table and not missing:
        missing, ng, nfloat = missing_for(fmax)
        s = fmax
        cap = "LOW"       # some entries need more than is set, others do not: the table may be fine
    if not missing:
        return
    order = {"entry": 0, "clobber": 0, "param": 1, "resid": 1, "const": 2, "phi": 2}
    worst = min(order[m[1]] for m in missing)
    cls = {0: "HIGH", 1: "MED", 2: "LOW"}[worst]
    if table and cap is None and cls == "HIGH":
        cls = "MED"       # a table: the index is unknown, the leftover may be the point of an entry that is never selected
    if cap:
        cls = cap
    miss = ", ".join("%s (%s)" % (reg_name(r), note) for r, st, note in missing)
    rows.append({"check": "R-varargs-short", "cls": cls,
                 "detail": "%s(%s%s) needs %d GPR%s%s: not set for this call: %s" % (
                     callee, "table of %d, " % len(fmts) if table else "", repr(s), ng, "" if ng == 1 else "s",
                     " + %d FPR" % nfloat if nfloat else "", miss),
                 "addr": F.addr[i], "callee": callee, "fmt": ("[table %d] " % len(fmts) if table else "") + s,
                 "reg": ",".join(reg_name(m[0]) for m in missing)})


def call_passthrough(F, i, callee, cd, wd, start, prev_call, rows, stats):
    ng, nf, unsure = reg_counts(cd["params"])
    if unsure or cd["knr"] and not cd["has_def"]:
        return
    stats["pass_calls"] += 1
    extras = []
    # GPRs: r3..rN all defined in the window (or r3 = previous return)
    top = 2
    for k in range(3, 11):
        if k in wd:
            top = k
        else:
            break
    for k in range(3 + ng, top + 1):
        j = wd[k]
        if any(k in F.dec[x][1] for x in range(j + 1, i)):
            continue
        # a def whose own operands are all constants/stack addresses is an argument; whatever else is a temp read nowhere
        extras.append(("r%d" % k, j, k))
    topf = 0
    for k in range(1, 9):
        if GIDX + k in wd:
            topf = k
        else:
            break
    for k in range(1 + nf, topf + 1):
        j = wd[GIDX + k]
        if any(GIDX + k in F.dec[x][1] for x in range(j + 1, i)):
            continue
        extras.append(("f%d" % k, j, GIDX + k))
    if not extras:
        return
    cls = "MED"
    rows.append({"check": "R-passthrough", "cls": cls,
                 "detail": "%s declares %d GPR + %d FPR parameter(s), the caller also sets %s" % (
                     callee, ng, nf, ", ".join("%s (%s %s)" % (r, F.mn[j], F.ops[j]) for r, j, _ in extras)),
                 "addr": F.addr[i], "callee": callee, "fmt": "", "reg": ",".join(r for r, j, _ in extras),
                 "extra_idx": [x for _, _, x in extras]})


def run_asm_analysis(asm, decls, want, only, stats):
    out = []
    for name, (module, path, ins, labels, jt, tables) in sorted(asm.funcs.items()):
        stats["functions"] += 1
        if len(ins) > 6000:
            stats["too_big"] += 1
            continue
        F = Func(name, ins, labels, jt, tables)
        F.ctx = (asm, module, path)
        F.solve()
        rows = analyze(F, decls, asm, module, path, want, stats)
        for r in rows:
            r["fn"] = name
            r["asm"] = path
            r["module"] = module
        out.extend(rows)
    return out


def finish_rows(rows, decls, reads):
    occ = collections.Counter()
    out = []
    for r in rows:
        if r["check"] == "R-passthrough":
            if r["callee"] in reads:
                used = [x for x in r["extra_idx"] if x in reads[r["callee"]]]
                if used:
                    r["cls"] = "HIGH"
                    r["detail"] += " | the callee reads %s from the caller (retail asm)" % ", ".join(reg_name(x) for x in used)
                else:
                    r["cls"] = "LOW"
                    r["detail"] += " | the callee never reads it (dead argument)"
        d = decls.get(r["fn"])
        r["file"] = d["file"] if d else rel(r["asm"]) or r["asm"]
        key = "%s|%s|%s|%s" % (r["file"], r["fn"], r["check"], (r["callee"] + " " + r["fmt"][:60].encode("unicode_escape").decode("ascii")
                                                                + " " + r["reg"]).strip()
                               if r["check"] != "R-undeclared" else r["reg"])
        occ[key] += 1
        n = occ[key]
        r["key"] = key + ("" if n == 1 else " #%d" % n)
        r["rank"] = RANK_OF[r["cls"]]
        r["line"] = d["line"] if d else 0
        r["msg"] = "%08X %s" % (r["addr"], r["detail"])
        out.append(r)
    return out


def load_triage(path):
    p = Path(path)
    if not p.exists():
        return []
    out = json.loads(p.read_text())
    for r in out:
        if not r.get("why"):
            raise SystemExit("regread_triage: every entry needs a `why`: %r" % (r,))
    return out


def main():
    jobs = int(opt("--jobs", os.cpu_count() or 1))
    want = set((opt("--check") or ",".join(CHECKS)).split(","))
    dc = opt("--decls-cache")       # development aid: the merged declarations of an earlier run (stale after a source edit)
    if dc and Path(dc).exists():
        import pickle
        decls = pickle.loads(Path(dc).read_bytes())
    else:
        files = source_files([], data=True)
        decls = merge_decls(list(scan(files, per_file, label="files", cache=True)))
        if dc:
            import pickle
            Path(dc).write_bytes(pickle.dumps(decls))
    stats = collections.Counter()
    stats["_reads"] = {}
    stats["unres_rows"] = []
    t0 = time.time()
    asm = load_asm(jobs)
    print('asm parsed: %d functions, %.0fs' % (len(asm.funcs), time.time() - t0), file=sys.stderr)
    only = opt("--only")
    rows = finish_rows(run_asm_analysis(asm, decls, want, only, stats), decls, stats["_reads"])
    if only:
        rows = [r for r in rows if only in r["file"] or only in r["fn"]]
    triage = [] if "--no-triage" in sys.argv else load_triage(opt("--triage", HERE / "regread_triage.json"))
    for r in rows:
        for t in triage:
            if fnmatch.fnmatch(r["file"], t["file"]) and t.get("fn", r["fn"]) == r["fn"] \
                    and t.get("callee", r["callee"]) == r["callee"] and t.get("check", r["check"]) == r["check"] \
                    and (not t.get("fmt") or t["fmt"] in r["fmt"]) and (not t.get("reg") or t["reg"] in r["reg"]) \
                    and r["rank"] in ("proved", "likely"):
                r["rank"] = "triaged"
                r["msg"] += " | triaged: " + t["why"]
                break
    rows.sort(key=lambda r: (RANKORDER[r["rank"]], r["check"], r["file"], r["fn"], r["addr"]))
    counts = collections.Counter(r["rank"] for r in rows)
    shown = ("proved", "likely", "triaged", "coincidence") if "--all" in sys.argv else ("proved", "likely")
    for r in rows:
        if r["rank"] in shown:
            print("%-11s %-15s %s %s: %s" % (r["rank"], r["check"], r["file"], r["fn"], r["msg"]))
    print(", ".join("%s %d" % (k, counts.get(k, 0)) for k in ("proved", "likely", "triaged", "coincidence")))
    bycheck = collections.Counter((r["check"], r["rank"]) for r in rows)
    print("; ".join("%s: %s" % (c, " ".join("%s %d" % (k, bycheck.get((c, k), 0)) for k in RANKORDER)) for c in CHECKS))
    if True:
        print("%d functions, %d too big, %d format calls resolved, %d unresolved, %d passthrough-checked calls" % (
            stats["functions"], stats["too_big"], stats["fmt_calls"], stats["fmt_unresolved"], stats["pass_calls"]))
    callees = {k[4:] for k in stats if k.startswith("res:")} | {k[6:] for k in stats if k.startswith("unres:")}
    print("format calls per callee, resolved/unresolved: " + ", ".join(
        "%s %d/%d" % (c, stats["res:" + c], stats["unres:" + c])
        for c in sorted(callees, key=lambda c: -(stats["res:" + c] + stats["unres:" + c]))[:10])
        + "; %d resolved through a table of strings" % stats["fmt_tables"])
    if "--unresolved" in sys.argv:
        for u in stats["unres_rows"]:
            print("unresolved %s %08X %s: %s (%s)" % u)
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps({"counts": dict(counts), "findings": rows}, indent=1, default=list) + "\n")
    if opt("--md"):
        md = ["# regread_audit (tools/portable/regread_audit.py)", ""]
        md += ["- %s: %d" % (k, counts.get(k, 0)) for k in ("proved", "likely", "triaged", "coincidence")]
        for rk in ("proved", "likely", "triaged"):
            md += ["", "## " + rk, "", "| file | function | check | what |", "|---|---|---|---|"]
            md += ["| %s | %s | %s | %s |" % (r["file"], r["fn"], r["check"], r["msg"].replace("|", "\\|"))
                   for r in rows if r["rank"] == rk]
        Path(opt("--md")).write_text("\n".join(md) + "\n")


if __name__ == "__main__":
    main()
