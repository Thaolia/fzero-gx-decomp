#!/usr/bin/env python3
"""A 32-bit address mask or constant applied to a pointer-width value, and the register or field it is stored in (M-165, M-171, __count_trailing_zerol).

M-165 (GXFifo.c, fixed in 919588c0): `__piReg[3] = (uptr)fifo->base & 0x3FFFFFFF;` stores a FIFO pointer in a PI register with retail's 30-bit mask, and the
readers (`FZGX_GX_CPU_POINTER(__piReg[3])`) map the register back to a pointer through the port's GX address map. On the console the mask keeps the whole
address (a pointer is 32 bits); on LP64 it cuts the upper half off, so the round trip gives a different pointer (NULL on the console, shifted by 0x1be40 per
save on Ryujinx). Each half alone is plausible: the store is retail's text, the reader uses the sanctioned conversion. The PAIR is the bug. The same family:
`ptr | 0x80000000`, `ptr + 0x80000000`, `ptr & 0xFFFFFFFF`, `(u32)ptr & mask`, and an all-ones constant of the wrong width (`~0UL >> n` of
__count_trailing_zerol: 64 bits on LP64).

What this audit does (libclang, the port's aarch64 host parse; `__MWERKS__` arms are not parsed, so a host-only arm makes the row disappear, and the sanctioned
FZGX_GX_ADDRESS / FZGX_MMU_ADDR / FZGX_MMU_HANDLE / FZGX_GX_CPU_POINTER are function calls on the host: they carry no mask):
  a. A MASK SITE is a binary operator (also the compound form) with an integer constant of the address set and an operand that is pointer-width BEFORE its
     implicit conversion: a pointer, or an integer of canonical type `long` / `unsigned long` (`uptr`, `sptr`, `size_t`, `intptr_t`; `u64` / `long long`
     are 64-bit arithmetic on both targets and are not looked at). A constant that evaluates to a compile-time value, an operand that was a 32-bit integer
     widened by a cast, and a `sizeof` are not pointer-width.
       `&`            constant in 0x01FFFFFF .. 0xFFFFFFFF (0x3FFFFE0 of EXIDma and the 26-bit masks of the GameCube bus are in), zero-extended (a mask that clears the upper half of a 64-bit value; `& ~0x4000000` and `& 0xFF` do not)
       `| + - ^`      constant 0x80000000 .. 0xFFFFFFFF with the low 24 bits clear (0x80000000, 0xA0000000, 0xC0000000 ...), or one of
                      0x0FFFFFFF 0x1FFFFFFF 0x3FFFFFFF 0x7FFFFFFF 0xFFFFFFFF
     cat `mask`    pointer-width operand;  cat `cast32`  the operand is `(u32)ptr` (the pointer was cut by an explicit cast, then masked);
     cat `ulmask`  an all-ones / 0x7FFFFFFF / 0xFFFFFFFF constant spelled with a 64-bit host type (`~0UL`, `0xFFFFFFFFUL`) that no `(u32)` cast narrows;
     cat `sentinel` `(uptr)p != 0xffffffff`: a pointer-width value compared with the 32-bit all-ones constant (never true for a host pointer);
     cat `regaddr` `__DSPRegs[16] = (u16)((__DSPRegs[16] & ~0x3ff) | (u16)(addr >> 16))`: a pointer-width variable split into a register's halves; med even
                   without a reader in the tree (the register is the platform boundary, the reader is the port);
     cat `regcast` `__cpReg[26] = (u16)(uptr)p`: a pointer-width value narrowed by a cast into a hardware register (a name `__xxReg(s)` or a volatile object).
  b. A STORE is a mask site (or `regcast`) in the right-hand side of an assignment to a 32-bit slot: a hardware register `R[const]`, a field, a global
     (the slot is its clang USR plus the constant index). A READER is a read of the same slot whose value (one level of local def-use) becomes a pointer: a cast
     to a pointer type, an implicit integer-to-pointer conversion, or the argument of fzgx_platform_gx_pointer / fzgx_platform_mmu_address. The tree is searched
     for readers in every file (the readers are in another function, often another file).
  Rank: high = a store of a mask site into a slot that has a reader anywhere in the tree (the pair; the reader list is in the row);
        med  = the value lands in a pointer-width destination (a pointer, an `uptr`, a pointer argument or return) without being narrowed on the way,
               or a hardware register (`__xxReg(s)` / volatile) is written with it and no code of the tree reads that register back (the reader is the port);
        low  = the others (narrowed into a 32-bit slot that nobody reads as a pointer, compared, used as a flag or a count). `low` is shown with --all.
  A row is keyed `file|function|expression` (the text of the mask site, tokens joined); a triage entry is {file, fn, key, verdict, why} with verdict
  `harmless` (the arithmetic in `why`: what the value is, its range, why 32 bits are enough on LP64), `fixed` or `held`; `why` is mandatory. A triaged row is
  not open whatever its rank, but a `high` row stays visible in the summary.

  python3 tools/portable/ptrmask_audit.py [FILE.c ...] [--only SUBSTR] [--regional] [--jobs N] [--all] [--json OUT] [--triage F | --no-triage]
        [--rev REV] [--text FILE --as REL.c] [--no-scan-cache] [--no-pair] [--selftest]
  --all       also the `low` and the triaged rows
  --no-pair   do not pair stores with readers (every store is `low`): the debugging switch the self-test uses to show that the pairing is what makes M-165 `high`
  --rev REV   audits the tree of a git revision (a scratch copy and a private scan cache); `--rev 919588c0~1 --only src/dol/gx/GXFifo.c` shows the M-165 rows
  --text FILE --as REL.c   scans FILE's text as if it were src/REL.c (a pre-fix text from `git show REV:path`); the rest of the tree is the live one
  --selftest  inline cases plus the pre-fix GXFifo.c (git show 919588c0~1:src/dol/gx/GXFifo.c); exit 1 when a case fails
  exit status 1 when an untriaged high or med row is shown, 0 otherwise (the SUMMARY line is printed in every case)
Not seen: a mask applied through a function (`static inline u32 mask(uptr)`: the operand is its parameter, judged where the call is), a value that reaches
the slot or the pointer through memory other than the slot (a struct copied whole, memcpy), a reader that goes through two locals or a call, a mask written
as a non-constant (`x & MASK_VAR`), a pointer cut by `(u16)` without a register (narrow_audit.py / trunc_audit.py), a 32-bit constant that is a count and not an
address (judged by hand: those are the triaged rows).
"""
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
from collections import defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
if __name__ == "__main__":
    sys.path.insert(0, str(HERE))
    import _usage
    _usage.check_options(sys.argv, __doc__, [__file__, "_clang.py"])


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv and sys.argv.index(name) + 1 < len(sys.argv) else default


def _rev_reexec():
    """--rev REV: extract the revision and run this script again with the copy as the current directory."""
    rev = opt("--rev")
    if not rev or os.environ.get("PTRMASK_REV_CHILD"):
        return
    live = Path.cwd().resolve()
    tmp = Path(tempfile.mkdtemp(prefix="ptrmask_rev_")).resolve()
    subprocess.run("git archive %s include src config | tar -x -C %s" % (rev, tmp), shell=True, check=True, cwd=live)
    (tmp / "build/GFZE01").mkdir(parents=True)
    (tmp / "build/GFZE01/include").symlink_to(live / "build/GFZE01/include")
    args = []
    for i, a in enumerate(sys.argv[1:], 1):
        if a == "--rev" or sys.argv[i - 1] == "--rev":
            continue
        if sys.argv[i - 1] in ("--json", "--triage", "--text"):
            a = str((live / a).resolve())
        args.append(a)
    env = dict(os.environ, PTRMASK_REV_CHILD="1", FZGX_SCAN_CACHE_DIR=str(tmp / ".scan_cache"))
    if "--triage" not in args and "--no-triage" not in args:
        args += ["--triage", str(HERE / "ptrmask_triage.json")]
    try:
        r = subprocess.run([sys.executable, str(Path(__file__).resolve())] + args, cwd=tmp, env=env)
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    sys.exit(r.returncode)


if __name__ == "__main__":
    _rev_reexec()

import ctypes  # noqa: E402

import _clang as C  # noqa: E402
import _only  # noqa: E402
from _clang import K, ci  # noqa: E402

TK = ci.TypeKind
sys.setrecursionlimit(20000)
TRIAGE = HERE / "ptrmask_triage.json"
PRE_FIX_REV = "919588c0~1"
PRE_FIX_FILE = "src/dol/gx/GXFifo.c"

lib = ci.conf.lib
lib.clang_Cursor_Evaluate.argtypes = [ci.Cursor]
lib.clang_Cursor_Evaluate.restype = ctypes.c_void_p
lib.clang_EvalResult_getKind.argtypes = [ctypes.c_void_p]
lib.clang_EvalResult_getAsLongLong.argtypes = [ctypes.c_void_p]
lib.clang_EvalResult_getAsLongLong.restype = ctypes.c_longlong
lib.clang_EvalResult_dispose.argtypes = [ctypes.c_void_p]

INT_KINDS = {TK.CHAR_U, TK.UCHAR, TK.CHAR_S, TK.SCHAR, TK.USHORT, TK.SHORT, TK.UINT, TK.INT, TK.ULONG, TK.LONG, TK.ULONGLONG, TK.LONGLONG, TK.BOOL, TK.ENUM}
LONGS = {TK.LONG, TK.ULONG}
ARRAYS = (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.VARIABLEARRAY)
BIT_OPS = {"And": "&", "Or": "|", "Xor": "^", "Add": "+", "Sub": "-",
           "AndAssign": "&=", "OrAssign": "|=", "XorAssign": "^=", "AddAssign": "+=", "SubAssign": "-="}
FLOW_OPS = {"Add", "Sub", "And", "Or", "Xor", "Shl", "Shr", "Mul", "Div", "Rem", "Comma"}      # the value passes through into the result
CMP_OPS = {"EQ", "NE", "LT", "GT", "LE", "GE", "LAnd", "LOr"}
ASSIGN_OPS = {"Assign": "=", "AndAssign": "&=", "OrAssign": "|=", "XorAssign": "^=", "AddAssign": "+=", "SubAssign": "-="}
EXACT = {0x0FFFFFFF, 0x1FFFFFFF, 0x3FFFFFFF, 0x7FFFFFFF, 0xFFFFFFFF}
HW_NAME = re.compile(r"^__\w*regs?$", re.I)
PTR_SINKS = {"fzgx_platform_gx_pointer", "fzgx_platform_mmu_address"}


# ----------------------------------------------------------------------------------------------------------- helpers

def canon(t):
    return t.get_canonical()


def binop(c):
    try:
        return c.binary_operator.name
    except Exception:    # noqa: BLE001 - an older binding without binary_operator
        return None


def text_of(c):
    """The tokens of an expression, joined so that two words never touch: the stable spelling of a row key."""
    out = []
    for t in c.get_tokens():
        s = t.spelling
        if out and re.match(r"\w", s) and re.match(r"\w", out[-1][-1]):
            out.append(" ")
        out.append(s)
    res = "".join(out) or "<macro expression>"
    return res if len(res) <= 160 else res[:157] + "..."


def kids(c):
    return [k for k in c.get_children() if k.kind not in (K.TYPE_REF, K.UNEXPOSED_ATTR)]


def strip(c):
    """Skip parentheses and implicit casts down to the operand."""
    while c is not None and c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
        ks = kids(c)
        if len(ks) != 1:
            break
        c = ks[0]
    return c


def evaluate(c):
    """The integer value of a compile-time constant expression, as the unsigned value of its own type; None otherwise."""
    try:
        r = lib.clang_Cursor_Evaluate(c)
    except Exception:    # noqa: BLE001
        return None
    if not r:
        return None
    try:
        if lib.clang_EvalResult_getKind(r) != 1:
            return None
        v = int(lib.clang_EvalResult_getAsLongLong(r))
    finally:
        lib.clang_EvalResult_dispose(r)
    size = canon(c.type).get_size()
    if size in (1, 2, 4, 8):
        v &= (1 << (8 * size)) - 1
        t = canon(c.type)
        if t.kind in (TK.INT, TK.LONG, TK.LONGLONG, TK.SHORT, TK.SCHAR, TK.CHAR_S) and v >= 1 << (8 * size - 1):
            return v - (1 << (8 * size))        # a negative signed constant: not an address mask
    return v


def is_int(t):
    return canon(t).kind in INT_KINDS


def is_ptr(t):
    return canon(t).kind in (TK.POINTER,) + ARRAYS


def ptrwidth(e):
    """True when the (stripped) expression is pointer-width before its implicit conversions: a pointer, or a `long` / `unsigned long` that is not
    a 32-bit integer widened by an explicit cast."""
    if e is None:
        return False
    t = canon(e.type)
    if t.kind in (TK.POINTER,) + ARRAYS:
        return True
    if t.kind in LONGS:
        if evaluate(e) is not None:
            return False
        if e.kind == K.CSTYLE_CAST_EXPR:
            sub = strip((kids(e) or [None])[-1])
            if sub is not None and is_int(sub.type) and canon(sub.type).get_size() <= 4:
                return False
        if e.kind in (K.CXX_UNARY_EXPR,) or (e.kind == K.UNEXPOSED_EXPR and "sizeof" in text_of(e)):
            return False
        return True
    return False


def hw_slot_name(name, vol):
    return bool(HW_NAME.match(name or "")) or vol


# ---------------------------------------------------------------------------------------------------------------- slots

def global_var(ref):
    """The VAR_DECL a DECL_REF names when it is a file-scope object, else None."""
    d = ref.referenced if ref is not None else None
    if d is None or d.kind != K.VAR_DECL:
        return None
    sp = d.semantic_parent
    return d if sp is not None and sp.kind == K.TRANSLATION_UNIT else None


def slot_of(e):
    """(usr, index or None, name, element size, volatile) of the 32-bit slot an lvalue / read expression designates, or None.
    A slot is a file-scope object, a field, or an element `R[const]` of an array or pointer object; locals are tracked separately."""
    e = strip(e)
    if e is None:
        return None
    idx = None
    base = e
    if e.kind == K.ARRAY_SUBSCRIPT_EXPR:
        ks = kids(e)
        if len(ks) != 2:
            return None
        base, idx = strip(ks[0]), evaluate(ks[1])
        if idx is None:
            idx = "?"
    if base.kind == K.DECL_REF_EXPR:
        d = global_var(base)
        if d is None:
            return None
        name, usr = d.spelling, d.get_usr()
    elif base.kind == K.MEMBER_REF_EXPR:
        d = base.referenced
        if d is None or d.kind != K.FIELD_DECL:
            return None
        name, usr = d.spelling, d.get_usr()
    else:
        return None
    t = canon(e.type)
    if t.kind not in INT_KINDS:
        return None
    return (usr, idx, name, t.get_size(), bool(t.is_volatile_qualified()) or bool(canon(base.type).is_volatile_qualified()
            or (canon(base.type).kind == TK.POINTER and canon(base.type).get_pointee().is_volatile_qualified())
            or (canon(base.type).kind in ARRAYS and canon(canon(base.type).element_type).is_volatile_qualified())))


def local_of(e):
    e = strip(e)
    if e is not None and e.kind == K.DECL_REF_EXPR:
        d = e.referenced
        if d is not None and d.kind in (K.VAR_DECL, K.PARM_DECL) and global_var(e) is None:
            return d.get_usr() or d.spelling
    return None


def reads_in(e, out_slots, out_locals):
    """Every slot and every local read in the subtree of `e` (an over-approximation of the value's origins)."""
    s = slot_of(e) if e.kind in (K.ARRAY_SUBSCRIPT_EXPR, K.MEMBER_REF_EXPR, K.DECL_REF_EXPR, K.UNEXPOSED_EXPR, K.PAREN_EXPR) else None
    if s is not None:
        out_slots.add(s[:3])
    elif e.kind == K.DECL_REF_EXPR:
        loc = local_of(e)
        if loc:
            out_locals.add(loc)
    for k in kids(e):
        reads_in(k, out_slots, out_locals)


# -------------------------------------------------------------------------------------------------------- extraction

class Fn:
    """Per-function collector: mask sites, stores, local definitions and pointer sinks."""

    def __init__(self, name, rel, ret):
        self.name, self.rel, self.ret = name, rel, ret
        self.sites, self.defs, self.sinks = [], [], []


def site_kind(c):
    """(cat, op, constant, operand cursor, constant cursor) when the node is a mask site, else None."""
    if c.kind in (K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR):
        op = binop(c)
        if op in ("EQ", "NE"):      # a pointer-width value compared with the 32-bit all-ones sentinel (`(uptr)p != 0xffffffff`)
            ks = kids(c)
            if len(ks) == 2:
                for ci_, oi in ((1, 0), (0, 1)):
                    o = strip(ks[oi])
                    if evaluate(ks[ci_]) == 0xFFFFFFFF and o is not None and evaluate(o) is None and ptrwidth(o):
                        return "sentinel", "==" if op == "EQ" else "!=", 0xFFFFFFFF, o, ks[ci_]
            return None
        if op not in BIT_OPS:
            return None
        ks = kids(c)
        if len(ks) != 2:
            return None
        for ci_, oi in ((1, 0), (0, 1)):
            if op.endswith("Assign") and ci_ == 0:
                continue
            v = evaluate(ks[ci_])
            if v is None or v < 0:
                continue
            if not (op in ("And", "AndAssign") and 0x01FFFFFF <= v <= 0xFFFFFFFF
                    or op not in ("And", "AndAssign") and (v in EXACT or (0x80000000 <= v <= 0xFFFFFFFF and v & 0x00FFFFFF == 0))):
                continue
            o = strip(ks[oi])
            if o is None or evaluate(o) is not None:
                continue
            if ptrwidth(o):
                return "mask", BIT_OPS[op], v, o, ks[ci_]
            if o.kind == K.CSTYLE_CAST_EXPR and is_int(o.type) and canon(o.type).get_size() <= 4:
                sub = strip((kids(o) or [None])[-1])
                if ptrwidth(sub):
                    return "cast32", BIT_OPS[op], v, o, ks[ci_]
        return None
    if c.kind == K.UNARY_OPERATOR:
        if canon(c.type).kind not in LONGS:      # the cheap tests first: a token walk per unary operator costs minutes on a large file
            return None
        ks = kids(c)
        if len(ks) == 1 and evaluate(ks[0]) == 0 and evaluate(c) is not None and next(iter(c.get_tokens()), None) is not None \
                and next(iter(c.get_tokens())).spelling == "~":
            return "ulmask", "~", 0, c, ks[0]
        return None
    if c.kind == K.INTEGER_LITERAL and canon(c.type).kind in LONGS:
        v = evaluate(c)
        if v in (0x7FFFFFFF, 0xFFFFFFFF):
            return "ulmask", "lit", v, c, c
    return None


def destination(c, anc, fn):
    """Where the value of the site `c` lands: (kind, detail, slot or None, narrow) climbing through the operators that pass the value on.
    kind: `ptr` pointer-width destination, `narrow` 32-bit or smaller destination, `cmp` compared / branch condition, `other`."""
    size = canon(c.type).get_size()
    narrow = size <= 4
    prev = c
    for p in reversed(anc):
        k = p.kind
        if k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
            t = canon(p.type)
            if t.kind in (TK.POINTER,) + ARRAYS:
                return "ptr", t.spelling, None, narrow
            if t.kind in INT_KINDS or t.kind == TK.POINTER:
                narrow = narrow or t.get_size() <= 4
            prev = p
            continue
        if k == K.CSTYLE_CAST_EXPR:
            t = canon(p.type)
            if t.kind == TK.POINTER:
                return "ptr", t.spelling, None, narrow
            if t.kind in INT_KINDS:
                narrow = narrow or t.get_size() <= 4
            prev = p
            continue
        if k in (K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR):
            op = binop(p)
            ks = kids(p)
            if op in ASSIGN_OPS and len(ks) == 2 and ks[1] is not None and prev == ks[1]:
                lhs = ks[0]
                return _dest_of_type(lhs.type, slot_of(lhs), text_of(lhs), narrow, local_of(lhs))
            if op in CMP_OPS:
                return "cmp", "", None, narrow
            if op in FLOW_OPS:
                t = canon(p.type)
                narrow = narrow or (t.kind in INT_KINDS and t.get_size() <= 4)
                prev = p
                continue
            return "other", "", None, narrow
        if k == K.UNARY_OPERATOR:
            prev = p
            continue
        if k == K.CONDITIONAL_OPERATOR:
            prev = p
            continue
        if k == K.VAR_DECL:
            return _dest_of_type(p.type, None, p.spelling, narrow, p.get_usr() or p.spelling, init=True)
        if k == K.RETURN_STMT:
            return _dest_of_type(fn.ret, None, "return", narrow, None)
        if k == K.CALL_EXPR:
            return "arg", text_of(p), None, narrow
        if k in (K.IF_STMT, K.WHILE_STMT, K.DO_STMT, K.FOR_STMT, K.SWITCH_STMT):
            return "cmp", "", None, narrow
        return "other", "", None, narrow
    return "other", "", None, narrow


def _dest_of_type(t, slot, text, narrow, loc, init=False):
    t = canon(t)
    if slot is not None and slot[3] <= 4:
        return "narrow", text, slot, True
    if t.kind == TK.POINTER or (t.kind in LONGS and not narrow):
        return "ptr", text, slot, narrow
    if t.kind in INT_KINDS:
        return ("narrow" if (t.get_size() <= 4 or narrow) else "ptr"), text, slot, narrow or t.get_size() <= 4
    return "other", text, slot, narrow


def pointer_operand(e):
    """The pointer-width value a hardware register's address halves are built from: a variable, parameter, member or call result of pointer-width
    type reached from `e` only through casts, parentheses and the arithmetic of the split (`>> 16`, `& 0xffff`, `|`, `+`). Not the base of a member
    access or a subscript, not an argument of a call (a platform conversion), not a read of another hardware slot, not a constant."""
    e = strip(e)
    if e is None:
        return None
    k = e.kind
    if k in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR, K.CALL_EXPR, K.ARRAY_SUBSCRIPT_EXPR):
        sl = slot_of(e) if k != K.CALL_EXPR else None
        if sl is not None and sl[3] <= 4:
            return None
        return e if ptrwidth(e) and evaluate(e) is None else None
    if k == K.CSTYLE_CAST_EXPR:
        sub = strip((kids(e) or [None])[-1])
        if canon(e.type).kind in LONGS and sub is not None and is_int(sub.type) and canon(sub.type).get_size() <= 4:
            return None                     # a 32-bit value widened by a cast: not a pointer
        return pointer_operand(sub)
    if k in (K.BINARY_OPERATOR, K.UNARY_OPERATOR, K.CONDITIONAL_OPERATOR):
        if k == K.BINARY_OPERATOR and binop(e) not in ("And", "Or", "Xor", "Shr", "Shl", "Add", "Sub"):
            return None
        for x in kids(e):
            r = pointer_operand(x)
            if r is not None:
                return r
    return None


def walk(c, anc, fn, in_site=False):
    """Collect the mask sites, local definitions and pointer sinks of one function body."""
    k = c.kind
    sk = site_kind(c)
    if sk is not None and not in_site:
        cat, op, v, operand, constant = sk
        # a `~0UL` that a (u32) cast narrows, or a literal inside a larger mask expression, is not a row
        ok = True
        if cat == "ulmask":
            for p in reversed(anc):
                if p.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
                    continue
                if p.kind == K.CSTYLE_CAST_EXPR and canon(p.type).kind in INT_KINDS and canon(p.type).get_size() <= 4:
                    ok = False
                break
        if ok and c.location.file is not None and C.rel(c.location.file.name) is not None:
            kind, detail, slot, narrow = destination(c, anc, fn)
            fn.sites.append(dict(cat=cat, op=op, const=v, line=c.location.line, expr=text_of(c), operand=canon(operand.type).spelling,
                                 dkind=kind, ddetail=detail, slot=list(slot) if slot else None, narrow=bool(narrow),
                                 file=C.rel(c.location.file.name)))
    # a hardware register written with a pointer-width value narrowed by a cast: no mask, the pair is the same
    if k in (K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR) and binop(c) in ASSIGN_OPS:
        ks = kids(c)
        if len(ks) == 2:
            s = slot_of(ks[0]) if binop(c) == "Assign" else None
            rhs = strip(ks[1])
            if s is not None and s[3] <= 4 and hw_slot_name(s[2], s[4]) and rhs is not None and c.location.file is not None \
                    and C.rel(c.location.file.name) is not None:
                sub = strip((kids(rhs) or [None])[-1]) if rhs.kind == K.CSTYLE_CAST_EXPR and is_int(rhs.type) and canon(rhs.type).get_size() <= 4 else None
                if sub is not None and ptrwidth(sub):
                    fn.sites.append(dict(cat="regcast", op="cast", const=0, line=c.location.line, expr=text_of(rhs), operand=canon(sub.type).spelling,
                                         dkind="narrow", ddetail=text_of(ks[0]), slot=list(s), narrow=True, file=C.rel(c.location.file.name)))
                else:
                    src = pointer_operand(rhs)
                    if src is not None:
                        fn.sites.append(dict(cat="regaddr", op="split", const=0, line=c.location.line, expr=text_of(rhs), operand=canon(src.type).spelling,
                                             dkind="narrow", ddetail=text_of(ks[0]), slot=list(s), narrow=True, file=C.rel(c.location.file.name)))
            loc = local_of(ks[0])
            if loc:
                sl, lc = set(), set()
                reads_in(ks[1], sl, lc)
                fn.defs.append((loc, sorted(sl, key=repr), sorted(lc, key=repr)))
    elif k == K.VAR_DECL:
        sl, lc = set(), set()
        for x in kids(c):
            reads_in(x, sl, lc)
        fn.defs.append((c.get_usr() or c.spelling, sorted(sl, key=repr), sorted(lc, key=repr)))
    # sinks: an integer value that becomes a pointer, and the platform mappings
    if k in (K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR) and canon(c.type).kind == TK.POINTER:
        ks = kids(c)
        if len(ks) == 1 and is_int(ks[0].type):
            sl, lc = set(), set()
            reads_in(ks[0], sl, lc)
            if sl or lc:
                fn.sinks.append((sorted(sl, key=repr), sorted(lc, key=repr), c.location.line))
    elif k == K.CALL_EXPR:
        ks = kids(c)
        callee = strip(ks[0]) if ks else None
        if callee is not None and callee.kind == K.DECL_REF_EXPR and callee.spelling in PTR_SINKS:
            sl, lc = set(), set()
            for a in ks[1:]:
                reads_in(a, sl, lc)
            if sl or lc:
                fn.sinks.append((sorted(sl, key=repr), sorted(lc, key=repr), c.location.line))
    anc.append(c)
    try:
        for ch in kids(c):
            walk(ch, anc, fn, sk is not None and site_kind(strip(ch)) is not None)
    finally:
        anc.pop()


def extract_function(fd, rel_file):
    fn = Fn(fd.spelling, rel_file, fd.result_type)
    for ch in kids(fd):
        if ch.kind == K.COMPOUND_STMT:
            walk(ch, [], fn)
    return fn


def resolve_readers(fn):
    """The slots that become a pointer in `fn`: a sink reads them directly or through locals assigned from them (the closure over the local defs)."""
    loc_slots = defaultdict(set)
    for loc, sl, lc in fn.defs:
        loc_slots[loc].update(tuple(s) for s in sl)
    for _ in range(4):
        for loc, sl, lc in fn.defs:
            for l2 in lc:
                loc_slots[loc].update(loc_slots.get(l2, ()))
    out = {}
    for sl, lc, line in fn.sinks:
        slots = {tuple(s) for s in sl}
        for loc in lc:
            slots |= loc_slots.get(loc, set())
        for s in slots:
            out.setdefault(s, line)
    return out


def extract(tu, path, text=None):
    """Plain data of one file (cacheable): the mask sites of every function (with their destination) and the slots each function turns into a pointer."""
    facts = {"sites": [], "readers": []}
    if C.rel(path) is None:
        return facts
    for k in tu.cursor.get_children():
        loc = k.location
        if loc.file is None or C.rel(loc.file.name) is None:
            continue
        r = C.rel(loc.file.name)
        if k.kind == K.FUNCTION_DECL and k.is_definition() and not r.startswith("build/"):
            fn = extract_function(k, r)
            for s in fn.sites:
                s["fn"] = fn.name
                facts["sites"].append(s)
            for slot, line in resolve_readers(fn).items():
                facts["readers"].append(dict(slot=list(slot), file=r, fn=fn.name, line=line))
    return facts


def file_scan(tu, path):
    return extract(tu, path)


def scan_text(path, text):
    """The facts of `text` standing for the file `path` (an absolute path under the tree): libclang reads the text, the includes are the tree's."""
    tu = ci.Index.create().parse(path, args=C.ARGS, unsaved_files=[(path, text)])
    return extract(tu, path, text)


# ------------------------------------------------------------------------------------------------------------ the join

def join(results, pair=True):
    """Rows from the facts of every file: pair the stores with the readers of the same slot, rank, dedupe by file|function|expression."""
    readers = defaultdict(list)           # (usr, idx) -> [(file, fn, line)]
    sites = []
    for r in results:
        for rd in r["readers"]:
            usr, idx, _ = rd["slot"]
            readers[(usr, idx)].append((rd["file"], rd["fn"], rd["line"]))
        sites.extend(r["sites"])
    other = {(s["file"], s["fn"], s["line"], tuple(s["slot"])) for s in sites if s["slot"] and s["cat"] != "regaddr"}
    sites = [s for s in sites if not (s["cat"] == "regaddr" and (s["file"], s["fn"], s["line"], tuple(s["slot"])) in other)]
    rows, dedup = [], {}
    for s in sites:
        slot = s["slot"]
        rd = []
        if pair and slot is not None and s["dkind"] == "narrow":
            usr, idx = slot[0], slot[1]
            rd = sorted(set(readers.get((usr, idx), []) + (readers.get((usr, "?"), []) if idx != "?" else [])
                            + ([x for (u, i), v in readers.items() if u == usr and i != idx for x in v] if idx == "?" else [])))
        if rd:
            rank = "high"
        elif s["dkind"] == "ptr" and not s["narrow"] or s["cat"] == "regaddr" or (slot and s["dkind"] == "narrow" and hw_slot_name(slot[2], slot[4])):
            # a hardware register is the platform boundary: when no code of the tree reads it back, the reader is the port
            rank = "med"
        else:
            rank = "low"
        row = dict(rank=rank, file=s["file"], line=s["line"], fn=s["fn"], cat=s["cat"], op=s["op"], const=s["const"], key=s["expr"], operand=s["operand"],
                   dest=s["dkind"], dest_text=s["ddetail"], slot=slot[2] + ("[%s]" % slot[1] if slot[1] is not None else "") if slot else None,
                   readers=["%s:%s:%d" % (f, fn, ln) for f, fn, ln in rd], why=None, verdict=None)
        row["msg"] = _msg(row)
        full = "%s|%s|%s" % (row["file"], row["fn"], row["key"])
        if full in dedup:
            dedup[full]["lines"].append(row["line"])
            if order(row["rank"]) < order(dedup[full]["rank"]):
                dedup[full].update(rank=row["rank"], readers=row["readers"], msg=row["msg"])
            continue
        row["lines"] = [row["line"]]
        dedup[full] = row
        rows.append(row)
    return rows, dict(sites=len(sites), slots_read=len(readers))


def order(rank):
    return {"high": 0, "med": 1, "low": 2, "triaged": 3}[rank]


def _msg(r):
    what = {"mask": "pointer-width operand `%s` masked/offset by %#x (%s)" % (r["operand"], r["const"], r["op"]),
            "cast32": "operand cut to 32 bits by a cast (%s), then %s %#x" % (r["operand"], r["op"], r["const"]),
            "ulmask": "all-ones constant of a 64-bit host type (%s %#x)" % (r["op"], r["const"]),
            "regcast": "pointer-width `%s` narrowed by a cast into a hardware register" % r["operand"],
            "regaddr": "pointer-width `%s` split into the halves of a hardware register (`>> 16`, `& 0xffff`, a 16-bit cast)" % r["operand"],
            "sentinel": "pointer-width `%s` compared with the 32-bit sentinel %#x (%s)" % (r["operand"], r["const"], r["op"])}[r["cat"]]
    dest = {"ptr": "lands in a pointer-width destination (%s)" % r["dest_text"], "narrow": "stored into a 32-bit destination (%s)" % r["dest_text"],
            "cmp": "compared / used as a condition", "arg": "passed to %s" % r["dest_text"], "other": "other use"}[r["dest"]]
    pair = ("; the slot %s is read back as a pointer at %s" % (r["slot"], ", ".join(r["readers"][:3]))) if r["readers"] else (
        ("; slot %s: no reader turns it into a pointer" % r["slot"]) if r["slot"] else "")
    return "%s; %s%s" % (what, dest, pair)


def apply_triage(rows, entries):
    used = set()
    for r in rows:
        for i, e in enumerate(entries):
            if e["file"] == r["file"] and e["fn"] == r["fn"] and e["key"] in (r["key"], "%s|%s|%s" % (r["file"], r["fn"], r["key"])):
                r["verdict"], r["why"], r["rank_open"] = e["verdict"], e["why"], r["rank"]
                r["rank"] = "triaged"
                used.add(i)
    return [e for i, e in enumerate(entries) if i not in used]


def load_triage(path):
    if not path or not Path(path).exists():
        return []
    out = json.loads(Path(path).read_text())
    for e in out:
        for f in ("file", "fn", "key", "verdict", "why"):
            if not e.get(f):
                sys.exit("%s: an entry without `%s`: %s" % (path, f, e))
        if e["verdict"] not in ("harmless", "fixed", "held"):
            sys.exit("%s: verdict must be harmless / fixed / held: %s" % (path, e))
    return out


def show(rows, stale, stats, all_=False):
    for r in sorted(rows, key=lambda r: (order(r["rank"]), r["file"], r["line"])):
        if r["rank"] in ("triaged", "low") and not all_:
            continue
        print("%s:%d: [%s] %s: %s" % (r["file"], r["line"], r["rank"], r["fn"], r["key"]))      # the line shape witness.json keys match
        print("    %s%s" % (r["msg"], ("\n    %s: %s" % (r["verdict"], r["why"])) if r["why"] else ""))
    for e in stale:
        print("stale triage entry (no row): %s %s %s" % (e["file"], e["fn"], e["key"]))
    n = lambda k: sum(1 for r in rows if r["rank"] == k)
    hi_tri = sum(1 for r in rows if r["rank"] == "triaged" and r.get("rank_open") == "high")
    print("SUMMARY %d row(s): %d high, %d med, %d low, %d triaged (%d of them high before the verdict); %d mask site(s), %d slot(s) read back as a pointer" % (
        len(rows), n("high"), n("med"), n("low"), n("triaged"), hi_tri, stats["sites"], stats["slots_read"]))


# -------------------------------------------------------------------------------------------------------------- selftest

PRE = """
typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef unsigned long uptr; typedef signed long sptr; typedef unsigned long long u64;
typedef volatile u32 vu32; typedef volatile u16 vu16;
extern vu32 *__piReg; extern vu16 *__cpReg; extern vu32 __DIRegs[16];
void *fzgx_platform_gx_pointer(u32 phys); u32 fzgx_platform_gx_address(const void *p);
typedef struct F { void *base; void *end; } F;
typedef struct R { u32 handle; u32 plain; uptr wide; } R;
static R g; static uptr gp; static u32 gw;
void set_raw(F *f) { __piReg[3] = (uptr)f->base & 0x3FFFFFFF; }
void get_cast(F *f) { f->base = (void *)(0x80000000 + __piReg[3]); }
void set_other(F *f) { __piReg[4] = (uptr)f->end & 0x3FFFFFFF; }
void get_plat(F *f) { f->end = fzgx_platform_gx_pointer(__piReg[5]); }
void set_plat(F *f) { __piReg[5] = fzgx_platform_gx_address(f->base); }
void set_cp(F *f) { __cpReg[28] = (u16)(uptr)f->base; __cpReg[29] = ((uptr)f->base & 0x3FFFFFFF) >> 16; }
void get_cp(F *f) { uptr temp = __cpReg[29] << 16; temp |= __cpReg[28]; f->base = fzgx_platform_gx_pointer(temp); }
void alone_di(F *f) { __DIRegs[1] = (uptr)f->base & 0x3FFFFFFF; }
void m_ptr(void *p) { gp = (uptr)p & 0x1FFFFFFF; }
void m_ptr2(void *p, void **o) { *o = (void *)((uptr)p | 0x80000000); }
void m_ret_ok(void *p) { gw = (u32)p & 0x3FFFFFFF; }
void m_field(void *p) { g.handle = (uptr)p & 0x7FFFFFFF; }
void m_field_read(void **o) { *o = (void *)(uptr)g.handle; }
void l_flag(void *p) { if ((uptr)p & 0xFFFFFFE0) gw = 1; }
void n_u32(u32 x, u32 *o) { *o = x & 0x3FFFFFFF; *o |= 0x80000000; }
void n_u64(u64 x, u64 *o) { *o = x & 0xFFFFFFFFULL; }
void n_small(void *p, uptr *o) { *o = (uptr)p & 0xFF; }
void n_ind(void *p, uptr *o) { *o = (uptr)p & ~0x1F; }
void n_wide(u32 x, uptr *o) { *o = (uptr)x & 0x3FFFFFFF; }
void ul_bad(u32 *o, u32 n) { u32 mask = (~0UL) >> (32 - n); *o = mask; }
void ul_ok(u32 *o, u32 n) { u32 mask = (u32)(~0UL) >> (32 - n); *o = mask; }
extern vu16 __DSPRegs[32];
void dma_split(uptr addr) { __DSPRegs[16] = (u16)((__DSPRegs[16] & ~0x03ff) | (u16)(addr >> 16)); __DSPRegs[17] = (u16)(addr & 0xffff); }
void dma_u32(u32 addr) { __DSPRegs[24] = (u16)((__DSPRegs[24] & ~0x3FF) | (addr >> 16)); }
void walk_sentinel(u32 *p, u32 *o) { while (p && (uptr)p != 0xffffffff) { *o = p[0]; p = (u32 *)(uptr)*p; } }
void exi_dma(int chan, void *buf) { __DIRegs[chan * 5 + 1] = (uptr)buf & 0x3ffffe0; }
void nested(void *p, uptr *o) { *o = (sptr)p & 0x3FFFFFE0 & 0xFBFFFFFF; }
"""


def selftest():
    ok_all, results = True, []

    def case(name, cond, detail=""):
        nonlocal ok_all
        results.append((name, bool(cond), detail))
        ok_all &= bool(cond)

    fake = str(C.ROOT / "src" / "_ptrmask_selftest.c")
    facts = scan_text(fake, PRE)
    rows, _ = join([facts])
    by = defaultdict(list)
    for r in rows:
        by[r["fn"]].append(r)
    rank = lambda fn: sorted({r["rank"] for r in by.get(fn, [])})
    case("a masked pointer stored in __piReg[3], read back through a pointer cast: high (the pair)", rank("set_raw") == ["high"], by.get("set_raw"))
    case("the same store with another register index nobody reads in the tree: med (the reader is the port)", rank("set_other") == ["med"], by.get("set_other"))
    case("the reader through fzgx_platform_gx_pointer pairs a store of the register", rank("set_cp") == ["high"], by.get("set_cp"))
    case("regcast `(u16)(uptr)p` into __cpReg[28] is a row of its own", any(r["cat"] == "regcast" for r in by.get("set_cp", [])), by.get("set_cp"))
    case("a raw mask store into a hardware register that nobody reads back as a pointer: med", rank("alone_di") == ["med"], by.get("alone_di"))
    case("the sanctioned store (a call) has no mask site", "set_plat" not in by, by.get("set_plat"))
    case("a mask stored into a pointer-width `uptr`: med", rank("m_ptr") == ["med"], by.get("m_ptr"))
    case("`ptr | 0x80000000` cast back to a pointer: med", rank("m_ptr2") == ["med"], by.get("m_ptr2"))
    case("`(u32)p & mask` stored in a 32-bit global nobody reads as a pointer: low, cat cast32", rank("m_ret_ok") == ["low"] and by["m_ret_ok"][0]["cat"] == "cast32", by.get("m_ret_ok"))
    case("a field store is paired with a reader of the same field: high", rank("m_field") == ["high"], by.get("m_field"))
    case("a flag test `(uptr)p & 0xFFFFFFE0` in a condition: low", rank("l_flag") == ["low"], by.get("l_flag"))
    case("a u32 operand, a u64 operand, a small mask, `& ~0x1F` and a widened u32: no row",
         not ({"n_u32", "n_u64", "n_small", "n_ind", "n_wide"} & set(by)), sorted(by))
    case("`(~0UL) >> n` stored in a u32: a row; `(u32)(~0UL) >> n`: none", "ul_bad" in by and "ul_ok" not in by, (by.get("ul_bad"), by.get("ul_ok")))
    case("`(sptr)p & 0x3FFFFFE0 & 0xFBFFFFFF` is one row, not two", len(by.get("nested", [])) == 1, by.get("nested"))
    case("a 16-bit-split store of a pointer-width parameter into a hardware register: a `regaddr` row, med", "med" in rank("dma_split") and any(r["cat"] == "regaddr" and r["rank"] == "med" for r in by["dma_split"]), by.get("dma_split"))
    case("the same store of a u32 parameter: no row", "dma_u32" not in by, by.get("dma_u32"))
    case("`(uptr)p != 0xffffffff`: a low `sentinel` row", rank("walk_sentinel") == ["low"] and by["walk_sentinel"][0]["cat"] == "sentinel", by.get("walk_sentinel"))
    case("`(uptr)buf & 0x3ffffe0` into a hardware register (EXIDma's 26-bit mask): med", rank("exi_dma") == ["med"], by.get("exi_dma"))
    case("--no-pair: the same text gives no high row (pairing is what ranks the M-165 shape)",
         not [r for r in join([facts], pair=False)[0] if r["rank"] == "high"], None)
    # a triage entry binds a row by file|fn|key and survives a line move
    r0 = [dict(by["m_ptr"][0])]
    stale = apply_triage(r0, [dict(file=r0[0]["file"], fn="m_ptr", key=r0[0]["key"], verdict="harmless", why="selftest")])
    case("a triage entry closes its row and is not stale", r0[0]["rank"] == "triaged" and not stale, r0)
    # the pre-fix text of M-165 and the live file
    path = C.ROOT / PRE_FIX_FILE
    try:
        pre = subprocess.run(["git", "show", "%s:%s" % (PRE_FIX_REV, PRE_FIX_FILE)], capture_output=True, text=True, cwd=C.ROOT, check=True).stdout
    except (subprocess.CalledProcessError, OSError) as e:
        results.append(("pre-fix GXFifo.c cases skipped: git show failed (%s)" % e, True, ""))
    else:
        fp = scan_text(str(path), pre)
        rp, _ = join([fp])
        hi = {(r["fn"], r["key"]) for r in rp if r["rank"] == "high"}
        case("pre-fix GXFifo.c: GXSetCPUFifo stores of piReg[3] and [4] are high", ("GXSetCPUFifo", "(uptr)fifo->base&0x3FFFFFFF") in hi and
             ("GXSetCPUFifo", "(uptr)fifo->end&0x3FFFFFFF") in hi, sorted(hi))
        case("pre-fix GXFifo.c: the write pointer store of piReg[5] is high", any(f == "GXSetCPUFifo" and "write_ptr" in k for f, k in hi), sorted(hi))
        case("pre-fix GXFifo.c: a tool without the pairing has no high row",
             not [r for r in join([fp], pair=False)[0] if r["rank"] == "high"], None)
        now = extract(ci.Index.create().parse(str(path), args=C.ARGS), str(path))
        rn, _ = join([now])
        case("current GXFifo.c (host arm through FZGX_GX_ADDRESS): no row", not rn, [r["key"] for r in rn])
    for name, ok, detail in results:
        print(("ok   " if ok else "FAIL ") + name + ("" if ok else "  (%s)" % (detail,)))
    print("=== %d/%d cases pass" % (sum(ok for _, ok, _ in results), len(results)))
    return ok_all


# ------------------------------------------------------------------------------------------------------------------ main

def main():
    argv = sys.argv[1:]
    if "--selftest" in argv:
        return 0 if selftest() else 1
    pos = [a for a in argv if a.endswith(".c") and not a.startswith("--")
           and argv[argv.index(a) - 1] not in ("--only", "--json", "--jobs", "--triage", "--text", "--as")]
    only = _only.value(argv)
    files = [str(C.ROOT / f) for f in C.source_files(_only.read_all(argv))]
    if pos:
        known = [f for f in files if any(f.endswith(p) for p in pos)]
        files = known + [str((C.ROOT / p).resolve()) for p in pos if not any(f.endswith(p) for f in known)]
    text_file, text_as = opt("--text"), opt("--as")
    results = []
    if text_file:
        if not text_as:
            print("ptrmask_audit: --text needs --as REL.c (the path under src/ the text stands for)", file=sys.stderr)
            return 2
        target = str(C.ROOT / "src" / text_as)
        files = [f for f in files if f != target]
        results.append(scan_text(target, Path(text_file).read_text(errors="replace")))
    results += list(C.scan(files, file_scan, label="files", cache=True))
    rows, stats = join(results, pair="--no-pair" not in argv)
    stale = [] if "--no-triage" in argv else apply_triage(rows, load_triage(opt("--triage", str(TRIAGE))))
    if only:
        rows = [r for r in rows if only in r["file"]]
    show(rows, stale if not only else [], stats, "--all" in argv)
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(rows, indent=1))
    nopen = sum(1 for r in rows if r["rank"] in ("high", "med"))
    return 1 if nopen else 0


if __name__ == "__main__":
    sys.exit(main())
