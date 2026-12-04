#!/usr/bin/env python3
"""Initialised tables whose bytes reach a typed reader through pointers (the r250 rob.c MotaMirror class, L-flow).

localinit_audit.py sees an initialised constant table (`u32 tab[34] = {0x18000000, ...}`) only where its address is
converted to another type in the same file: a cast, a call argument whose parameter is `T *`, `memcpy`. rob.c's
`u32 lbl_1_data_26CC8[34]` was missed: the object is passed as `void *` to `fn_1_426AC(MotaSkel *, void *)`, which
stores it in `MotaSkel.mirror` / `MotaBone.mirror` (`const MotaMirror *`, another file), and `fn_1_438AC` reads
`bone->mirror->flags` byte-wise. On the console (big-endian) the word 0x18000000 puts 0x18 into `flags`, on the port
(little-endian) 0. This audit follows the address through assignments, call arguments, returns and member stores and
compares the bytes of the initialiser, as each target lays them out, at every member the code reads by name.

Method (libclang, the same two targets as localinit_audit: the port's aarch64 text and the console's powerpc text
with -D__MWERKS__; this tool imports its helpers: Layout, init_layout, view_members):
  1. Per file (host parse, cached like localinit_audit's), every pointer-carrying expression is reduced to value
     sources: `O:<obj>` (the address of an object, with a byte delta), `V:<var>` / `W:<var>#k` (a variable; locals and
     parameters get one node per assignment, joined at `if`/loop/`switch` merges: `v1 = tab; v1 = *p; use(*v1)` does
     not flow `tab` into the use; a function with `goto` keeps one node per variable), `P:<fn>:<i>` (a parameter),
     `R:<fn>` (a return value), `M:<field>` (a record member, by declaration position), `C:<node>` (the elements of what
     a pointer points to: a pointer table). Edges `src +delta -> dst` come from assignments (`=`, `+=`, `++`),
     initialisers (a pointer table `T *tab[] = {a, b}` is `C:O:tab`), direct calls (argument i -> `P:callee:i`, whatever
     the parameter type: `void *`, `u8 *`, `uptr`) and `return`. A constant `+ n` / `p[n]` / `&x.m` adds to the
     delta, a variable index scaled by n gives it a multiple (k * n), a loop increment gives the node a stride, the
     address of a member of a record variable is bounded to the member. Reads are every scalar load through a pointer
     root `E->a.b[2]`, `E[i].f`, `*E`, `E[i]`: view = pointee type, path = member path, taken from the HOST text (so
     that the `#else` branch of an `#ifdef __MWERKS__` is the code the port runs). Not reads: writes, `&x->f`, `sizeof`,
     and a whole-word/byte copy to memory (`*(u32 *)d = *(u32 *)s`, `p.flag = a->value`, `*d++ = *s++`: the memory
     image moves unchanged). A node passed to a call named swap/bswap/endian/to_host... is a converted buffer: nothing
     downstream of it is reported.
  2. Merge (all files): from every initialised constant table (global of a data unit or the .c file, file static,
     function static/local), a breadth-first walk over the edges, at most `--hops N` (default 4) call/member/return
     crossings (local variables are free). A node is reached with a set of offset classes (base + k * stride inside
     the bound); a node read through a record or scalar view is a candidate.
  3. Candidates are resolved by parsing only the files that define the tables and the view records (both targets):
     the read member's bytes at every reached position are compared, retail big-endian against host little-endian,
     exactly as localinit_audit does for a direct view (a member that is exactly an initialised leaf is skipped;
     `char` views stop at the first NUL). A (table, view) pair whose two layouts differ in size (a record with pointers)
     is skipped: bytes cannot be paired by position.

Ranks (one row per table / reading function / view; the sink is the shortest route's last node):
  HIGH    a member read by name (or a scalar read) differs and the offsets are known (constant deltas, loop strides,
          indices scaled by the record size);
  MEDIUM  the same with a byte offset that is a guess (variable index in bytes, an offset finer than the view), or in a
          function that also converts with FZGX_BE*/bswap;
  LOW     only padding-named members differ;
  triaged a HIGH/MEDIUM row read by a person (tools/portable/initview_triage.json, [{file, var[, fn, view], why}],
          why mandatory; `file` is the table's file). Listed with --all.
Rows are class `L-flow`; the key message is `var via SINK view VIEW` (no line numbers); `path` lists the hops,
`file` is the table's file, `line` the reading line, `read_file` the file of the reader. `fzgx_*` scaffolding
(per-function copies, pools) is skipped unless --scaffold.

Not followed: calls through function pointers, `memcpy`-like copies and copies to memory (a word copied from a byte
table into a field that is later read natively is invisible), pointers kept in integers narrower than 8 bytes (the
LP64 audits own those), the contents of a pointer reached by two routes (`C:` nodes are by node, not by points-to;
only arrays of pointers named as variables/members are followed), `char` strings, objects filled by assignments.
Host offsets of `&tab.m` are applied to the retail layout too. The table's extent is the whole object: a count the
reader respects (three menu entries followed by other data) is not known.

Validation (decomp root; `--rev R` reads include/src from git revision R, the scan cache is off under --rev; the callee
and the reader may live in other files: pass them too):
  --rev a3d98353 src/rel/main_rel/rob.c src/rel/main_rel/motasglist_b.c
        -> HIGH lbl_1_data_26CC8 via MotaBone.mirror view MotaMirror (flags 0x18 vs 0, index 1 vs 0): the r250 miss
           (object -> `fn_1_426AC(MotaSkel *, void *)` -> `MotaBone.mirror` -> `->flags`); localinit_audit: 0 rows
  --rev 0cc840f9^ src/rel/sel/sel_b.c   HIGH loc_C4 view fn_10_13ECC_Entry (localinit_audit's own finding)
  --rev 53a593dd src/rel/main_rel/rob.c the 284 Part92554.unk_8 byte lists (localinit_audit: the same 284)
  --rev 47e0a094^ src/rel/interview/interview.c  the camera tables lbl_17_data_63BD0/63D20 and lbl_17_data_0 reached
        through `get_entry()` returns and local pointers; lbl_17_data_62A48 (read as `((T *)tab)[k].x`, no hop) stays
        localinit_audit's: a read on the object itself is the direct-view class, not a flow
  HEAD: whole tree, 3,899 files: see the report of round r260 (4 tables are real: bg_cas.c/bg_san.c `local`, the
        640x480 rectangle swapped; the car.c ColorEntry byte tables; lbl_1_data_4754 likely).

Usage:
  python3 tools/portable/initview_audit.py [FILE.c ...] [--only SUBSTR] [--rev REV] [--all] [--jobs N] [--hops N]
        [--json OUT] [--md OUT] [--port PORT_ROOT] [--triage FILE] [--no-triage] [--init-json LOCALINIT.json]
        [--scaffold] [--verbose] [--dump-flow F.pkl] [--from-flow F.pkl]
  --all          also print LOW and triaged rows
  --dump-flow F  keep the per-file results (phase 1) in F; --from-flow F reads them back (phase 2 only: seconds)
  --init-json F  drop rows already reported by localinit_audit (same file/var/view), from its --json output
Exit status: 0 (findings are a report, not a failure).
"""
import json
import linecache
import math
import multiprocessing
import os
import pickle
import re
import subprocess
import sys
import tempfile
from collections import defaultdict, deque
from pathlib import Path

if __name__ == "__main__" and ("-h" in sys.argv[1:] or "--help" in sys.argv[1:]):
    print(__doc__)
    sys.exit(0)

sys.path.insert(0, str(Path(__file__).resolve().parent))
import _clang  # noqa: E402
import localinit_audit as LI  # noqa: E402

ci, K, ROOT = _clang.ci, _clang.K, _clang.ROOT
TK = ci.TypeKind
BO = ci.BinaryOperator
INTS, FILLER, LIBC = LI.INTS, LI.FILLER, LI.LIBC
peel, unop, evaluate, scalar, aggregate = LI.peel, LI.unop, LI.evaluate, LI.scalar, LI.aggregate
UO_ADDR, UO_DEREF = LI.UO_ADDR, LI.UO_DEREF
UO_INC = (1, 2, 3, 4)       # post/pre increment/decrement
HERE = Path(__file__).resolve().parent
sys.setrecursionlimit(20000)
ARRAYS = (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY)
COMPOUND = {BO.AddAssign: 1, BO.SubAssign: -1}
ASSIGNS = {BO.Assign, BO.AddAssign, BO.SubAssign, BO.MulAssign, BO.DivAssign, BO.RemAssign, BO.ShlAssign,
           BO.ShrAssign, BO.AndAssign, BO.OrAssign, BO.XorAssign}
BARRIER = re.compile(r"Arena|(?::|^)(?:OS(?:Alloc|Free|Init|Create|Destroy)\w*|fn_1_45D0|fn_1_4630|fn_80070CF8)(?::|$)")
HUB_OUT = 40
GOTO = re.compile(r"\bgoto\b")


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


def carries(t):
    """True when a value of this type can hold an address on the port (pointer, array that decays, 8-byte integer)."""
    ct = t.get_canonical()
    return ct.kind == TK.POINTER or ct.kind in ARRAYS or (ct.kind in INTS and ct.get_size() >= 8)


def fkey(decl):
    loc = decl.location
    return "%s:%d:%d" % (LI.real(loc.file.name) if loc.file else "?", loc.line, loc.column)


ZERO = (0, 0, None, None)
SWAPCALL = re.compile(r"swap|bswap|byteswap|endian|to_host|tohost|fixbe|be_to", re.I)


def add(d, x):
    """Delta (constant, multiple, lo, hi): `constant + k * multiple` bytes for any integer k (multiple 0: exactly
    `constant`), within [lo, hi) of the object when bounded (the address of a member of a record variable).
    x: an int (constant bytes) or a (constant, multiple) pair; (0, n) is a variable index scaled by n."""
    if isinstance(x, tuple):
        return (d[0] + x[0], math.gcd(d[1], x[1]), None, None)
    return (d[0] + x, d[1], d[2], d[3])


def bound(d, lo, hi):
    if d[2] is not None:
        lo, hi = max(lo, d[2]), min(hi, d[3])
    return (d[0], d[1], lo, hi)


class FlowEx:
    """Phase 1 of one file: edges, reads and table definitions of the host parse."""

    def __init__(self, tu, main):
        self.tu, self.main = tu, main
        self.edges = set()
        self.reads = {}                 # (node, delta, wild, vkey, vname, path, fn) -> line
        self.tabdefs = {}               # object node -> (line, col, name, scope, size)
        self.names = {}                 # node -> display name
        self.converts = set()
        self.conv = set()               # nodes converted in place by a swap/to-host call: their bytes are the host's
        self.ver = {}                   # base node of a local/parameter -> its current version node (flow-sensitive)
        self.versioning = False
        self.vn = 0
        self.sw = []
        self.copy_src = set()           # loads whose value is stored unchanged to another memory word (a memory copy)
        self.fn = None
        self.fname_cur = None
        self.pidx = {}

    # ----- keys
    def fname(self, fdecl):
        if fdecl.linkage == ci.LinkageKind.INTERNAL:
            return "%s#%s" % (self.main, fdecl.spelling)
        return fdecl.spelling

    def var_node(self, ref):
        """Node holding the current value of the variable/parameter `ref`, or None."""
        n = self.base_node(ref)
        return self.ver.get(n, n) if n is not None and self.versioning else n

    def def_node(self, ref):
        """A new version of `ref` (locals and parameters), or its node when it is not versioned."""
        n = self.base_node(ref)
        if n is None or not self.versioning or not n.startswith(("V:L:", "P:")):
            return n
        return self.new_version(n)

    def new_version(self, base):
        self.vn += 1
        node = "W:%s#%d" % (base, self.vn)
        self.names[node] = self.names.get(base, base)
        self.ver[base] = node
        return node

    def join(self, maps):
        """Version map after control flow merges the `maps` (each: base -> version node)."""
        out = {}
        for b in set().union(*maps):
            nodes = []
            for m in maps:
                n = m.get(b, b)
                if n not in nodes:
                    nodes.append(n)
            if len(nodes) == 1:
                if nodes[0] != b:
                    out[b] = nodes[0]
                continue
            self.vn += 1
            j = "W:%s#%d" % (b, self.vn)
            self.names[j] = self.names.get(b, b)
            for n in nodes:
                self.edges.add((n, ZERO, j))
            out[b] = j
        return out

    def base_node(self, ref):
        """Interface node of the variable/parameter `ref` (no version), or None."""
        if ref.kind == K.PARM_DECL:
            par = ref.semantic_parent
            if par is None or par.kind != K.FUNCTION_DECL:
                return None
            kk = fkey(ref)
            i = self.pidx.get(kk)
            if i is None:
                i = -1
                for n, a in enumerate(par.get_arguments()):
                    if fkey(a) == kk:
                        i = n
                        break
                self.pidx[kk] = i
            if i < 0:
                return None
            node = "P:%s:%d" % (self.fname(par), i)
            self.names.setdefault(node, "%s arg%d" % (par.spelling, i))
            return node
        v = self.var_id(ref)
        if v is None:
            return None
        node = "V:" + v
        self.names.setdefault(node, ref.spelling)
        return node

    def var_id(self, ref):
        if ref.kind != K.VAR_DECL:
            return None
        par = ref.semantic_parent
        if par is not None and par.kind == K.FUNCTION_DECL:
            return "L:" + fkey(ref)
        if ref.linkage == ci.LinkageKind.INTERNAL:
            return "F:%s:%s" % (self.main, ref.spelling)
        return "G:" + ref.spelling

    def obj_node(self, ref):
        v = self.var_id(ref)
        if v is None:
            return None
        node = "O:" + v
        self.names.setdefault(node, ref.spelling)
        return node

    def field_node(self, fld, base_t=None):
        node = "M:" + fkey(fld)
        if node not in self.names:
            par = fld.semantic_parent
            pn = par.spelling if par is not None and par.spelling else ""
            if not pn and base_t is not None:
                pn = base_t.get_canonical().spelling.replace("struct ", "")
            self.names[node] = "%s.%s" % (pn or "?", fld.spelling)
        return node

    # ----- value sources
    def srcs(self, e, depth=0):
        """[(node, delta)] the pointer value of `e` can be: its sources, or []. delta: bytes added, None unknown."""
        e = peel(e)
        if e is None or depth > 14:
            return []
        k = e.kind
        if k == K.CSTYLE_CAST_EXPR:
            kids = [x for x in e.get_children() if x.kind != K.TYPE_REF]
            return self.srcs(kids[-1], depth + 1) if kids else []
        if k == K.DECL_REF_EXPR:
            ref = e.referenced
            if ref is None or ref.kind not in (K.VAR_DECL, K.PARM_DECL):
                return []
            ct = e.type.get_canonical()
            if ct.kind in ARRAYS and ref.kind == K.VAR_DECL:
                n = self.obj_node(ref)
                return [(n, ZERO)] if n else []
            if not carries(e.type):
                return []
            n = self.var_node(ref)
            return [(n, ZERO)] if n else []
        if k == K.UNARY_OPERATOR:
            op = unop(e)
            sub = list(e.get_children())
            if not sub:
                return []
            if op == UO_ADDR:
                return self.place(sub[0], depth + 1)
            if op == UO_DEREF:
                if not carries(e.type):
                    return []
                return [("C:" + n, ZERO) for n, _ in self.srcs(sub[0], depth + 1)]
            if op in UO_INC and carries(e.type):
                return self.srcs(sub[0], depth + 1)
            return []
        if k == K.MEMBER_REF_EXPR:
            fld = e.referenced
            if fld is None or fld.kind != K.FIELD_DECL:
                return []
            if e.type.get_canonical().kind in ARRAYS:
                return self.place(e, depth + 1)
            if not carries(e.type):
                return []
            kids = list(e.get_children())
            bt = kids[0].type.get_canonical() if kids else None
            if bt is not None and bt.kind == TK.POINTER:
                bt = bt.get_pointee()
            return [(self.field_node(fld, bt), ZERO)]
        if k == K.ARRAY_SUBSCRIPT_EXPR:
            if not carries(e.type):
                return []
            return self.contents(e)
        if k == K.CALL_EXPR:
            ref = e.referenced
            if ref is None or ref.kind != K.FUNCTION_DECL or not carries(e.type):
                return []
            node = "R:" + self.fname(ref)
            self.names.setdefault(node, "%s()" % ref.spelling)
            return [(node, ZERO)]
        if k == K.BINARY_OPERATOR:
            kids = list(e.get_children())
            op = e.binary_operator
            if op in (BO.Add, BO.Sub) and len(kids) == 2:
                for a, b in ((0, 1), (1, 0)):
                    if op == BO.Sub and a == 1:
                        continue
                    bt = kids[a].type.get_canonical()
                    if bt.kind == TK.POINTER or bt.kind in ARRAYS or (bt.kind in INTS and bt.get_size() >= 8):
                        base = self.srcs(kids[a], depth + 1)
                        if not base:
                            continue
                        if bt.kind == TK.POINTER:
                            sz = max(bt.get_pointee().get_canonical().get_size(), 1)
                        elif bt.kind in ARRAYS:
                            sz = max(bt.element_type.get_canonical().get_size(), 1)
                        else:
                            sz = 1
                        n = evaluate(kids[b])
                        x = (0, sz) if n is None or n[0] != "i" else n[1] * sz * (-1 if op == BO.Sub else 1)
                        return [(nd, add(d, x)) for nd, d in base]
                return []
            if op in (BO.And, BO.Or, BO.Xor) and len(kids) == 2 and carries(kids[0].type):
                return self.srcs(kids[0], depth + 1)       # (uptr)p & ~3: the same object
            if op == BO.Assign and len(kids) == 2:
                return self.srcs(kids[1], depth + 1)
            return []
        if k == K.CONDITIONAL_OPERATOR:
            kids = list(e.get_children())
            return (self.srcs(kids[1], depth + 1) + self.srcs(kids[2], depth + 1)) if len(kids) == 3 else []
        return []

    def place(self, e, depth=0):
        """Address of the lvalue `e`: [(node, delta)]."""
        e = peel(e)
        if e is None or depth > 14:
            return []
        k = e.kind
        if k == K.DECL_REF_EXPR:
            ref = e.referenced
            if ref is not None and ref.kind == K.VAR_DECL:
                n = self.obj_node(ref)
                return [(n, ZERO)] if n else []
            return []
        if k == K.MEMBER_REF_EXPR:
            fld = e.referenced
            kids = list(e.get_children())
            if fld is None or fld.kind != K.FIELD_DECL or not kids:
                return []
            off = fld.get_field_offsetof() // 8
            base = peel(kids[0])
            if base.type.get_canonical().kind == TK.POINTER:
                return [(n, add(d, off)) for n, d in self.srcs(base, depth + 1)]
            size = max(fld.type.get_canonical().get_size(), 1)
            out = []
            for n, d in self.place(base, depth + 1):
                nd = add(d, off)
                out.append((n, bound(nd, nd[0], nd[0] + size) if nd[1] == 0 else nd))
            return out
        if k == K.ARRAY_SUBSCRIPT_EXPR:
            kids = list(e.get_children())
            if len(kids) != 2:
                return []
            i = evaluate(kids[1])
            sz = max(e.type.get_canonical().get_size(), 1)
            x = i[1] * sz if i is not None and i[0] == "i" else (0, sz)
            base = peel(kids[0])
            bs = self.place(base, depth + 1) if base.type.get_canonical().kind in ARRAYS else self.srcs(base, depth + 1)
            return [(n, add(d, x)) for n, d in bs]
        if k == K.UNARY_OPERATOR and unop(e) == UO_DEREF:
            sub = list(e.get_children())
            return self.srcs(sub[0], depth + 1) if sub else []
        return []

    def array_node(self, base, depth=0):
        """Node holding the elements of the array-typed expression `base` (a pointer table), or None."""
        base = peel(base)
        if base is None or depth > 8:
            return None
        if base.kind == K.DECL_REF_EXPR and base.referenced is not None and base.referenced.kind == K.VAR_DECL:
            n = self.obj_node(base.referenced)
            return "C:" + n if n else None
        if base.kind == K.MEMBER_REF_EXPR and base.referenced is not None and base.referenced.kind == K.FIELD_DECL:
            kids = list(base.get_children())
            return self.field_node(base.referenced, kids[0].type.get_canonical().get_pointee()
                                   if kids and kids[0].type.get_canonical().kind == TK.POINTER else None)
        if base.kind == K.ARRAY_SUBSCRIPT_EXPR:         # a[i][j]: the same element bag
            kids = list(base.get_children())
            return self.array_node(kids[0], depth + 1) if kids else None
        return None

    def contents(self, e):
        """Sources of the value `base[i]` / `*base` read from a pointer table."""
        kids = list(e.get_children())
        if not kids:
            return []
        base = peel(kids[0])
        if base.type.get_canonical().kind in ARRAYS:
            n = self.array_node(base)
            return [(n, ZERO)] if n else []
        return [("C:" + n, ZERO) for n, _ in self.srcs(base)]

    def dsts(self, lhs):
        """Nodes written when a pointer value is assigned to the lvalue `lhs`."""
        e = peel(lhs)
        if e is None:
            return []
        k = e.kind
        if k == K.DECL_REF_EXPR:
            ref = e.referenced
            if ref is not None and ref.kind in (K.VAR_DECL, K.PARM_DECL) and e.type.get_canonical().kind not in ARRAYS:
                n = self.def_node(ref)
                return [n] if n else []
            return []
        if k == K.MEMBER_REF_EXPR:
            fld = e.referenced
            if fld is None or fld.kind != K.FIELD_DECL:
                return []
            kids = list(e.get_children())
            bt = kids[0].type.get_canonical() if kids else None
            if bt is not None and bt.kind == TK.POINTER:
                bt = bt.get_pointee()
            return [self.field_node(fld, bt)]
        if k == K.ARRAY_SUBSCRIPT_EXPR:
            return [n for n, _ in self.contents(e)]
        if k == K.UNARY_OPERATOR and unop(e) == UO_DEREF:
            sub = list(e.get_children())
            return ["C:" + n for n, _ in self.srcs(sub[0])] if sub else []
        return []

    def link(self, value_expr, dsts, bump=0):
        for n, d in self.srcs(value_expr):
            for t in dsts:
                self.edges.add((n, add(d, bump), t))

    # ----- initialiser lists
    def init_leaves(self, t, nodes, fpos, objc):
        ct = t.get_canonical()
        if ct.kind == TK.CONSTANTARRAY:
            for _ in range(ct.element_count):
                if nodes.peek() is None:
                    return
                self.init_leaf(ct.element_type, nodes, fpos, objc)
        elif ct.kind == TK.RECORD:
            for f in ct.get_fields():
                if f.is_bitfield() or nodes.peek() is None:
                    return
                self.init_leaf(f.type, nodes, self.field_node(f, ct), objc)

    def init_leaf(self, t, nodes, fpos, objc):
        n = nodes.peek()
        if aggregate(t):
            sub = LI.Nodes(list(nodes.pop().get_children())) if n.kind == K.INIT_LIST_EXPR else nodes
            self.init_leaves(t, sub, fpos, objc)
            return
        n = nodes.pop()
        if n.kind == K.INIT_LIST_EXPR:
            kids = list(n.get_children())
            if not kids:
                return
            n = kids[0]
        if carries(t):
            self.link(n, [fpos or objc])

    # ----- reads
    def chain(self, c):
        """(root expr, view type, path, extra delta, wild stride, index exprs) of a load through a pointer root."""
        parts, others = [], []
        cur = c
        while True:
            cur = peel(cur)
            if cur is None:
                return None
            k = cur.kind
            if k == K.MEMBER_REF_EXPR:
                kids = list(cur.get_children())
                fld = cur.referenced
                if not kids or fld is None:
                    return None
                parts.append(fld.spelling)
                base = peel(kids[0])
                bt = base.type.get_canonical()
                if bt.kind == TK.POINTER:
                    return base, bt.get_pointee(), parts, 0, 0, others
                cur = base
                continue
            if k == K.ARRAY_SUBSCRIPT_EXPR:
                kids = list(cur.get_children())
                if len(kids) != 2:
                    return None
                base, idx = peel(kids[0]), kids[1]
                bt = base.type.get_canonical()
                i = evaluate(idx)
                if bt.kind in ARRAYS:
                    parts.append("[%d]" % i[1] if i is not None and i[0] == "i" else "[*]")
                    others.append(idx)
                    cur = base
                    continue
                if bt.kind == TK.POINTER:
                    et = bt.get_pointee()
                    sz = max(et.get_canonical().get_size(), 1)
                    others.append(idx)
                    if i is not None and i[0] == "i":
                        return base, et, parts, i[1] * sz, 0, others
                    return base, et, parts, 0, sz, others
                return None
            if k == K.UNARY_OPERATOR and unop(cur) == UO_DEREF:
                sub = list(cur.get_children())
                if not sub:
                    return None
                bt = peel(sub[0]).type.get_canonical()
                if bt.kind == TK.POINTER:
                    return peel(sub[0]), bt.get_pointee(), parts, 0, 0, others
                if bt.kind in ARRAYS:
                    return peel(sub[0]), bt.element_type, parts, 0, 0, others
                return None
            return None

    def view_of(self, t):
        ct = t.get_canonical()
        if ct.kind == TK.RECORD:
            d = ct.get_declaration()
            if d is None or d.kind not in (K.STRUCT_DECL, K.UNION_DECL) or ct.get_size() <= 0:
                return None
            return "R:" + fkey(d), re.sub(r"\b(const|volatile|struct|union)\s+", "", t.spelling).strip()
        s = scalar(ct)
        if s and s[0] in "if":
            return "S:%s:%d" % (s[0], s[1]), re.sub(r"\b(const|volatile)\s+", "", t.spelling).strip()
        return None

    def access(self, c, ctx):
        ch = self.chain(c)
        if ch is None:
            return False
        root, vt, parts, extra, wild, others = ch
        if ctx == "rv" and (c.location.line, c.location.column) in self.copy_src:
            ctx = "copy"
        if ctx == "rv":
            fin = scalar(c.type)
            vw = self.view_of(vt)
            if fin and fin[0] in "if" and vw is not None:
                path = ""
                for tok in reversed(parts):
                    path += tok if tok.startswith("[") else ("." + tok if path else tok)
                if vw[0][0] == "S" and not path:
                    path = "*"
                loc = c.location
                for n, d in self.srcs(root):
                    self.reads.setdefault((n, add(d, (0, wild) if wild else extra), vw[0], vw[1], path, self.fn or ""),
                                          loc.line)
        self.walk(root, "rv")
        for x in others:
            self.walk(x, "rv")
        return True

    # ----- walk
    def has_goto(self, fdecl):
        """True when the function body contains a `goto` (the version map is then not trustworthy)."""
        ext = fdecl.extent
        if ext.start.file is None:
            return True
        lines = linecache.getlines(ext.start.file.name)
        return any(GOTO.search(l) for l in lines[ext.start.line - 1:ext.end.line])

    def walk(self, c, ctx="rv"):
        k = c.kind
        if k in (K.TYPE_REF, K.INTEGER_LITERAL, K.FLOATING_LITERAL, K.STRING_LITERAL):
            return
        if k == K.CXX_UNARY_EXPR:
            return          # sizeof / alignof: never evaluated
        if k == K.FUNCTION_DECL:
            if c.is_definition():
                saved = self.fn, self.fname_cur, self.ver, self.versioning
                self.fn, self.fname_cur = c.spelling, self.fname(c)
                self.ver, self.versioning = {}, not self.has_goto(c)
                for ch in c.get_children():
                    self.walk(ch)
                self.fn, self.fname_cur, self.ver, self.versioning = saved
            return
        if k == K.IF_STMT:
            kids = list(c.get_children())
            if not kids:
                return
            self.walk(kids[0])
            snap = dict(self.ver)
            outs = []
            for br in kids[1:]:
                self.ver = dict(snap)
                self.walk(br)
                outs.append(self.ver)
            if len(kids) == 2:
                outs.append(snap)
            self.ver = self.join(outs)
            return
        if k in (K.FOR_STMT, K.WHILE_STMT, K.DO_STMT):
            snap = dict(self.ver)
            for ch in c.get_children():
                self.walk(ch)
            for b, n in self.ver.items():
                e = snap.get(b, b)
                if n != e:
                    self.edges.add((n, ZERO, e))        # loop-carried value
            self.ver = self.join([snap, self.ver])
            return
        if k == K.SWITCH_STMT:
            kids = list(c.get_children())
            if not kids:
                return
            self.walk(kids[0])
            snap = dict(self.ver)
            self.sw.append(snap)
            for ch in kids[1:]:
                self.walk(ch)
            self.sw.pop()
            self.ver = self.join([snap, self.ver])
            return
        if k in (K.CASE_STMT, K.DEFAULT_STMT) and self.sw:
            self.ver = self.join([self.sw[-1], self.ver])
        if k == K.VAR_DECL:
            for ch in c.get_children():
                self.walk(ch)
            self.var_decl(c)
            return
        if k == K.CALL_EXPR:
            ref = c.referenced
            if ref is not None and ref.kind == K.FUNCTION_DECL:
                name = ref.spelling
                if name.startswith(("fzgx_be", "__builtin_bswap")):
                    self.converts.add(self.fn)
                kids = list(c.get_children())
                if SWAPCALL.search(name):
                    for a in kids[1:]:
                        for n, _ in self.srcs(a):
                            self.conv.add(n)
                if name not in LIBC:
                    fn = self.fname(ref)
                    for i, a in enumerate(kids[1:]):
                        if carries(a.type):
                            node = "P:%s:%d" % (fn, i)
                            self.names.setdefault(node, "%s arg%d" % (name, i))
                            self.link(a, [node])
        elif k == K.RETURN_STMT:
            kids = list(c.get_children())
            if kids and self.fname_cur and carries(kids[0].type):
                node = "R:" + self.fname_cur
                self.names.setdefault(node, "%s()" % self.fn)
                self.link(kids[0], [node])
        elif k in (K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR):
            kids = list(c.get_children())
            op = c.binary_operator
            if op in ASSIGNS and len(kids) == 2:
                lhs, rhs = kids
                if op == BO.Assign:
                    self.note_copy(lhs, rhs)
                self.walk(rhs)
                carry = carries(lhs.type)
                src = []
                if carry and op == BO.Assign:
                    src = self.srcs(rhs)
                elif carry and op in COMPOUND:
                    lt = peel(lhs).type.get_canonical()
                    sz = max(lt.get_pointee().get_canonical().get_size(), 1) if lt.kind == TK.POINTER else 1
                    n = evaluate(rhs)
                    x = (0, sz) if n is None or n[0] != "i" else n[1] * sz * COMPOUND[op]
                    src = [(s, add(d, x)) for s, d in self.srcs(lhs)]
                if not self.access(lhs, "lv" if op == BO.Assign else "rv"):
                    self.walk(lhs, "lv" if op == BO.Assign else "rv")
                if carry and (op == BO.Assign or op in COMPOUND):
                    for t in self.dsts(lhs):
                        for s, d in src:
                            self.edges.add((s, d, t))
                return
        elif k == K.UNARY_OPERATOR:
            op = unop(c)
            sub = list(c.get_children())
            if op == UO_ADDR and sub:
                if not self.access(sub[0], "addr"):
                    self.walk(sub[0], "addr")
                return
            if op in UO_INC and sub and carries(sub[0].type):
                lt = peel(sub[0]).type.get_canonical()
                sz = max(lt.get_pointee().get_canonical().get_size(), 1) if lt.kind == TK.POINTER else 1
                x = sz if op in (1, 3) else -sz
                src = [(s, add(d, x)) for s, d in self.srcs(sub[0])]
                if not self.access(sub[0], "rv"):
                    self.walk(sub[0])
                for t in self.dsts(sub[0]):
                    for s, d in src:
                        self.edges.add((s, d, t))
                return
            if op == UO_DEREF and self.access(c, ctx):
                return
        elif k in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR):
            if self.access(c, ctx):
                return
        elif k in (K.UNEXPOSED_EXPR, K.PAREN_EXPR):
            for ch in c.get_children():
                self.walk(ch, ctx)
            return
        for ch in c.get_children():
            self.walk(ch)

    def is_memory(self, e):
        """True when the lvalue `e` is object memory (a member, an element, a dereference, a global), not a local scalar
        that the function then uses as a number."""
        e = peel(e)
        if e is None:
            return False
        if e.kind == K.DECL_REF_EXPR:
            ref = e.referenced
            return ref is not None and ref.kind == K.VAR_DECL and self.var_id(ref) is not None and \
                not self.var_id(ref).startswith("L:")
        return e.kind in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR) or unop(e) == UO_DEREF

    def note_copy(self, lhs, rhs):
        """`*(u32 *)dst = *(u32 *)src` / `*dst++ = *src++`: whole words (or bytes) move unchanged, so the byte order of
        the source is not observable here."""
        r = peel(rhs)
        if r is None:
            return
        if r.kind == K.CSTYLE_CAST_EXPR:
            kids = [x for x in r.get_children() if x.kind != K.TYPE_REF]
            r = peel(kids[-1]) if kids else None
        lt, rt = lhs.type.get_canonical(), r.type.get_canonical() if r is not None else None
        if not self.is_memory(lhs):
            return
        if rt is None or lt.kind not in INTS or rt.kind not in INTS or lt.get_size() != rt.get_size():
            return
        if r.kind == K.ARRAY_SUBSCRIPT_EXPR or unop(r) == UO_DEREF:     # a named member read is a number, not a byte move
            self.copy_src.add((r.location.line, r.location.column))

    def var_decl(self, c):
        kids = [x for x in c.get_children() if x.kind not in (K.TYPE_REF, K.INTEGER_LITERAL) and not x.kind.is_attribute()]
        init = kids[-1] if kids else None
        if init is None or init.kind == K.PARM_DECL:
            return
        if init.kind == K.INIT_LIST_EXPR and aggregate(c.type):
            node = self.obj_node(c)
            if node is None:
                return
            if c.is_definition() and c.storage_class != ci.StorageClass.EXTERN:
                par = c.semantic_parent
                static = c.storage_class == ci.StorageClass.STATIC
                scope = ("local-static" if static else "local") if par is not None and par.kind == K.FUNCTION_DECL else (
                    "file-static" if static else "global")
                self.tabdefs[node] = (c.location.line, c.location.column, c.spelling, scope, c.type.get_canonical().get_size())
            self.init_leaves(c.type, LI.Nodes(list(init.get_children())), None, "C:" + node)
        elif carries(c.type) and c.type.get_canonical().kind not in ARRAYS:
            src = self.srcs(init)
            v = self.def_node(c)
            if v:
                for s, d in src:
                    self.edges.add((s, d, v))


def flow_extract(path, args, main):
    index = ci.Index.create()
    tu = index.parse(path, args=args)
    fatal = [d for d in tu.diagnostics if d.severity >= 4]
    if fatal:
        return {"error": fatal[0].spelling}
    ex = FlowEx(tu, main)
    for c in tu.cursor.get_children():
        if c.location.file is not None and LI.real(c.location.file.name) == main:
            ex.walk(c)
    return {"file": main,
            "edges": sorted(ex.edges, key=repr),
            "reads": [list(k) + [v] for k, v in ex.reads.items()],
            "tabdefs": ex.tabdefs, "names": ex.names, "converts": sorted(x for x in ex.converts if x),
            "conv": sorted(ex.conv)}


def per_file(job):
    path, main, host_args, _ppc = job
    return flow_extract(path, host_args, main)


per_file = _clang.job_cached(per_file)


# ----- phase 2: merge, walk the edges, resolve layouts, compare ---------------------------------------------------------

def hopnode(n):
    return n[0] in "PRMC" or n.startswith(("V:G:", "V:F:"))


MAX_CLASSES = 8


def shift(cls, d):
    """One offset class (base, stride, lo, hi) moved by the delta `d`."""
    base, stride, lo, hi = cls
    s = math.gcd(stride, d[1])
    b = base + d[0]
    if d[2] is not None:
        lo = d[2] if lo is None else max(lo, d[2])
        hi = d[3] if hi is None else min(hi, d[3])
    return ((b % s if s else b), s, lo, hi)


def coarse(a, b):
    (b1, s1, l1, h1), (b2, s2, l2, h2) = a, b
    lo = None if l1 is None or l2 is None else min(l1, l2)
    hi = None if h1 is None or h2 is None else max(h1, h2)
    s = math.gcd(math.gcd(s1, s2), abs(b1 - b2))
    return ((min(b1, b2) % s, s) if s else (b1, 0)) + (lo, hi)


def covered(c, h):
    """True when every position of the offset class `c` is a position of the class `h`."""
    (b1, s1, l1, h1), (b2, s2, l2, h2) = c, h
    if s2 == 0:
        return c == h
    if s1 % s2 or (b1 - b2) % s2 or b1 < b2:
        return False
    return (l2 is None or (l1 is not None and l1 >= l2)) and (h2 is None or (h1 is not None and h1 <= h2))


def merge(a, b):
    """Union of two sets of offset classes (a node reached at base 0 + 32k and at base 12 + 32k keeps both: their
    gcd-hull would claim every word); more than MAX_CLASSES classes collapse into one hull. A class covered by one
    already there is dropped, so that a loop that keeps adding `+ 16` converges."""
    out = list(a)
    for c in b:
        if not any(covered(c, h) for h in out):
            out = [h for h in out if not covered(h, c)] + [c]
    if len(out) > MAX_CLASSES:
        h = out[0]
        for c in out[1:]:
            h = coarse(h, c)
        out = [h]
    return tuple(sorted(out, key=repr))


def walk_edges(origin, adj, maxhops, conv):
    st = {origin: (((0, 0, None, None),), 0, None)}
    q = deque([origin])
    budget = 200000
    while q and budget > 0:
        budget -= 1
        n = q.popleft()
        classes, hops, _ = st[n]
        if n in conv or BARRIER.search(n) or (n != origin and len(adj.get(n, ())) > HUB_OUT):
            continue
        for dst, d in adj.get(n, ()):
            h = hops + (1 if hopnode(dst) else 0)
            if h > maxhops:
                continue
            new = tuple(sorted({shift(c, d) for c in classes}, key=repr))
            cur = st.get(dst)
            if cur is None:
                st[dst] = (new, h, n)
                q.append(dst)
            else:
                mg = merge(cur[0], new)
                nh = min(h, cur[1])
                if (mg, nh) != cur[:2]:
                    st[dst] = (mg, nh, cur[2])
                    q.append(dst)
    return st


def chain_of(st, node):
    out, seen = [], set()
    while node is not None and node not in seen:
        seen.add(node)
        out.append(node)
        node = st[node][2]
    return out[::-1]


def find_decls(tu, main, keys):
    """object node -> VAR_DECL of the tables `keys` defined in `main`."""
    ex = FlowEx(tu, main)
    found = {}
    todo = set(keys)

    def visit(c):
        for ch in c.get_children():
            if ch.location.file is None or LI.real(ch.location.file.name) != main:
                continue
            if ch.kind == K.VAR_DECL and ch.is_definition():
                n = ex.obj_node(ch)
                if n in todo:
                    found[n] = ch
            if ch.kind in (K.FUNCTION_DECL, K.COMPOUND_STMT, K.DECL_STMT, K.IF_STMT, K.FOR_STMT, K.WHILE_STMT,
                           K.SWITCH_STMT, K.CASE_STMT, K.DEFAULT_STMT, K.DO_STMT):
                visit(ch)
    visit(tu.cursor)
    return found


def find_record(tu, pos_key, name=None):
    """The record declared at `pos_key` (R:file:line:col); when that position holds no record in this parse (a record
    that `#if __MWERKS__` declares twice, at other lines), the record of that name."""
    want = pos_key.split(":", 1)[1]

    def visit(c, depth=0):
        for ch in c.get_children():
            if ch.kind in (K.STRUCT_DECL, K.UNION_DECL) and ch.is_definition() and ch.location.file is not None \
                    and fkey(ch) == want:
                return ch.type
            if ch.kind in (K.STRUCT_DECL, K.UNION_DECL) and depth < 3:
                r = visit(ch, depth + 1)
                if r is not None:
                    return r
        return None
    t = visit(tu.cursor)
    if t is not None:
        return t
    for ch in tu.cursor.walk_preorder():        # a record declared inside a function body, or declared elsewhere
        if ch.kind in (K.STRUCT_DECL, K.UNION_DECL) and ch.is_definition() and ch.location.file is not None \
                and (fkey(ch) == want or (name and ch.spelling == name)):
            return ch.type
        if name and ch.kind == K.TYPEDEF_DECL and ch.spelling == name:
            t = ch.underlying_typedef_type.get_canonical()
            if t.kind == TK.RECORD and t.get_size() > 0:
                return t
    return None


def scalar_view(key):
    _, kind, size = key.split(":")
    return {"size": int(size), "members": [("*", ("*", None), 0, int(size), kind)], "name": key, "scalar": True}


def resolve(job):
    """Layouts of the tables `tabs` (object nodes defined in `main`) and of the record views `views` (keys -> file
    to read them from) for both targets."""
    main, host_args, ppc_args, tabs, views, path = job
    out = {"tabs": {}, "views": {}}
    htu, mtu, ptu = (ci.Index.create().parse(path, args=variant)
                     for variant in (host_args, ppc_args + ["-D__MWERKS__"], ppc_args))
    if tabs:
        hdecl = find_decls(htu, main, tabs)
        rdecl = {}
        for tu in (mtu, ptu):
            for n, d in find_decls(tu, main, tabs).items():
                rdecl.setdefault(n, d)
        for n in tabs:
            if n in hdecl and n in rdecl:
                hl = LI.init_layout(hdecl[n], False)
                rl = LI.init_layout(rdecl[n], True)
                if hl is not None and rl is not None:
                    out["tabs"][n] = (hl, rl)
    for key, vname in views.items():
        h = find_record(htu, key)
        r = find_record(mtu, key, vname) or find_record(ptu, key, vname)
        if h is not None and r is not None:
            out["views"][key] = (LI.view_members(h), LI.view_members(r))
    return out


def member_re(path):
    return re.compile(re.escape(path).replace(r"\[\*\]", r"\[\d+\]") + "$")


def compare_read(hl, rl, hview, rview, base, stride, lo, hi, delta, path):
    """([(path, width, retail, host, position)], unknown) of the read member over the reached positions of the table.
    Positions are base + delta[0] + k * gcd(stride, delta[1]) inside [lo, hi); a step finer than the view's own size
    means that the offset is not known (unknown=True) and only view-aligned positions are tried."""
    g = math.gcd(stride, delta[1])
    p0 = base + delta[0]
    for b in (delta[2], ):
        if b is not None:
            lo = b if lo is None else max(lo, b)
    if delta[3] is not None:
        hi = delta[3] if hi is None else min(hi, delta[3])
    natural = hview["size"]
    unknown = False
    if g and g < natural:
        g, unknown = natural, True
    end = min(hl.size, rl.size) if hi is None else min(hl.size, rl.size, hi)
    if g:
        p0 %= g
        if lo is not None and p0 < lo:
            p0 += -(-(lo - p0) // g) * g
    if p0 < 0 or p0 >= end or (lo is not None and p0 < lo):
        return [], unknown
    if hview.get("scalar"):
        hm = list(hview["members"])
    else:
        rx = member_re(path)
        hm = [m for m in hview["members"] if rx.match(m[0])]
    rm = {m[0]: m for m in rview["members"]}
    if not hm:
        return [], unknown
    positions = list(range(p0, end, g))[:4096] if g else [p0]
    nul = None
    if hview.get("scalar") and hview["size"] == 1 and "char" in hview["name"] and "unsigned" not in hview["name"]:
        nul = rl.buf.find(b"\x00", max(p0, 0))
    diffs = []
    for p in positions:
        if nul is not None and nul >= 0 and p > nul:
            break
        for (mp, root, off, w, kind) in hm:
            r = rm.get(mp)
            if r is None or kind == "p" or r[4] == "p":
                continue
            ho, ro = p + off, p + r[2]
            if (ho, w) in hl.spans and (ro, r[3]) in rl.spans:
                continue
            if ho < 0 or ro < 0 or ho + w > hl.size or ro + r[3] > rl.size:
                continue
            if not (all(hl.known[ho:ho + w]) and all(rl.known[ro:ro + r[3]])):
                continue
            hv = int.from_bytes(hl.buf[ho:ho + w], "little")
            rv = int.from_bytes(rl.buf[ro:ro + r[3]], "big")
            if hv != rv:
                diffs.append((mp, w, rv, hv, p))
        if len(diffs) >= 8:
            break
    return diffs, unknown


def combine(results, maxhops, njobs, jobargs):
    adj = defaultdict(set)
    reads = defaultdict(list)
    tabdefs, names, converts, conv = {}, {}, set(), set()
    for r in results:
        if r.get("error"):
            continue
        for s, d, t in r["edges"]:
            adj[s].add((t, d))
        for rd in r["reads"]:
            reads[rd[0]].append((rd, r["file"]))
        for k, v in r["tabdefs"].items():
            tabdefs[k] = (r["file"],) + tuple(v)
        names.update(r["names"])
        converts.update(r["converts"])
        conv.update(r.get("conv", ()))
    cands = []
    for origin, td in sorted(tabdefs.items()):
        if origin not in adj:
            continue
        st = walk_edges(origin, adj, maxhops, conv)
        for node, (classes, hops, _) in st.items():
            if node in conv:
                continue
            for rd, rfile in reads.get(node, ()):
                cands.append((origin, node, classes, hops, rd, rfile, chain_of(st, node)))
    # layouts: tables by defining file, views by the first file that reads them
    tabs_by_file = defaultdict(set)
    views_by_file, view_names = {}, {}
    for origin, node, classes, hops, rd, rfile, chain in cands:
        view_names.setdefault(rd[2], rd[3])
        tabs_by_file[tabdefs[origin][0]].add(origin)
        views_by_file.setdefault(rd[2], rfile)
    jobs = {}
    for f, ts in tabs_by_file.items():
        jobs.setdefault(f, [set(), set()])[0] |= ts
    for vk, f in views_by_file.items():
        if vk[0] == "R":
            jobs.setdefault(f, [set(), set()])[1].add(vk)
    jl = []
    for f, (ts, vs) in sorted(jobs.items()):
        host_args, ppc_args = jobargs(f)
        jl.append((f, host_args, ppc_args, sorted(ts), {v: view_names[v] for v in sorted(vs)}, jobargs.path(f)))
    lay = {"tabs": {}, "views": {}}
    if njobs <= 1 or len(jl) <= 1:
        outs = map(resolve, jl)
        pool = None
    else:
        pool = multiprocessing.get_context("fork").Pool(min(njobs, len(jl)))
        outs = pool.imap(resolve, jl)
    try:
        for o in outs:
            lay["tabs"].update(o["tabs"])
            for k, v in o["views"].items():
                lay["views"].setdefault(k, v)
    finally:
        if pool is not None:
            pool.close()
            pool.join()
    return cands, lay, tabdefs, names, converts


def disp(names, n):
    """Readable name of a node: `*x` for the elements of a pointer table, `&x` for an object."""
    if n in names:
        return names[n]
    if n.startswith("C:"):
        return "*" + disp(names, n[2:])
    if n.startswith("O:"):
        return "&" + n[2:].split(":")[-1]
    return n


def squeeze(names):
    return [n for i, n in enumerate(names) if i == 0 or n != names[i - 1]]


def rows_from(cands, lay, tabdefs, names, converts):
    """One row per (table, reading function, view): the reads of every reached node, the shortest route as the sink."""
    out = {}
    skipped, unresolved = set(), set()
    for origin, node, classes, hops, rd, rfile, chain in cands:
        (_, delta, vkey, vname, path, fn), line = rd[:6], rd[6]
        tl = lay["tabs"].get(origin)
        if tl is None:
            continue
        if vkey[0] == "S":
            hv = rv = scalar_view(vkey)
        else:
            vv = lay["views"].get(vkey)
            if vv is None or vv[0] is None or vv[1] is None:
                unresolved.add((origin, fn, vkey, vname))
                continue
            hv, rv = vv
        if tl[0].size != tl[1].size or hv["size"] != rv["size"]:
            skipped.add((origin, vkey))     # pointer-bearing records: the two targets lay the table out differently
            continue
        diffs, unknown, seen = [], False, set()
        for base, stride, lo, hi in classes:
            dd, unk = compare_read(tl[0], tl[1], hv, rv, base, stride, lo, hi, delta, path)
            unknown = unknown or (unk and bool(dd))
            for x in dd:
                if (x[0], x[4]) not in seen:
                    seen.add((x[0], x[4]))
                    diffs.append(x)
        stride = max((c[1] for c in classes), default=0)
        if not diffs:
            continue
        real_d = [d for d in diffs if not any(t.split("[")[0].startswith(FILLER) for t in d[0].split("."))]
        rank, note = ("HIGH" if real_d else "LOW"), ""
        if unknown and rank == "HIGH":
            rank, note = "MEDIUM", "variable byte offset"
        if rank == "HIGH" and fn in converts:
            rank, note = "MEDIUM", "the reading function also converts with FZGX_BE*/bswap"
        td = tabdefs[origin]
        key = (origin, fn, vkey)
        shown = "; ".join("%s(%d): retail 0x%X host 0x%X @+0x%X" % (p, w * 8, r, h, pos) for p, w, r, h, pos in diffs[:3])
        item = dict(rank=rank, hops=hops, depth=len(chain), sink=disp(names, node), read=path, line=line,
                    chain=squeeze([disp(names, c) for c in chain]), stride=stride, shown=shown, note=note,
                    members=sorted({d[0] for d in diffs}), rfile=rfile, view=vname)
        out.setdefault(key, []).append((td, item))
    rows = []
    for origin, fn, vkey, vname in sorted(unresolved):
        if (origin, fn, vkey) in out or origin not in lay["tabs"]:
            continue
        td = tabdefs[origin]
        rows.append(dict(check="L-flow", file=td[0], line=td[1], fn=fn, var=td[3], scope=td[4], how="flow", view=vname,
                         sink=vname, rank="MEDIUM", reads=[], sinks=[], members=[], path=[], hops=0, read_file="",
                         table_line=td[1], msg="the view type %s could not be resolved: its members are not compared" % vname))
    if "--verbose" in sys.argv:
        print("%d (table, view) pair(s) skipped: the targets lay the table out differently" % len(skipped), file=sys.stderr)
    order = {"HIGH": 0, "MEDIUM": 1, "LOW": 2}
    for (origin, fn, vkey), items in out.items():
        td = items[0][0]
        items = [i for _, i in items]
        best = min(order[i["rank"]] for i in items)
        keep = [i for i in items if order[i["rank"]] == best]
        keep.sort(key=lambda i: (i["hops"], i["depth"], i["sink"], i["read"]))
        main_i = keep[0]
        reads = sorted({i["read"] for i in keep})
        sinks = sorted({i["sink"] for i in keep})
        rows.append(dict(
            check="L-flow", file=td[0], line=main_i["line"], fn=fn, var=td[3], scope=td[4], how="flow",
            view=main_i["view"], sink=main_i["sink"], rank=main_i["rank"], reads=reads, sinks=sinks,
            members=sorted({m for i in keep for m in i["members"]})[:8], path=main_i["chain"], hops=main_i["hops"],
            read_file=main_i["rfile"], table_line=td[1],
            msg="%s -> read %s%s: %s%s" % (" -> ".join(main_i["chain"]), ", ".join(reads),
                                           " [stride %d]" % main_i["stride"] if main_i["stride"] else "",
                                           main_i["shown"], " (%s)" % main_i["note"] if main_i["note"] else "")))
    return rows


def main():
    port = Path(opt("--port") or os.environ.get("FZGX_PORT") or ROOT / ".fzgx/portable/port")
    rev = opt("--rev")
    valued = {"--only", "--jobs", "--json", "--md", "--rev", "--port", "--hops", "--triage", "--init-json", "--dump-flow",
              "--from-flow"}
    explicit = [a for i, a in enumerate(sys.argv[1:], 1) if a.endswith(".c") and sys.argv[i - 1] not in valued]
    root = ROOT
    if rev:
        tmp = Path(tempfile.mkdtemp(prefix="initview_rev_")).resolve()
        LI.REV_TMP.append(tmp)
        subprocess.run("git archive %s include src | tar -x -C %s" % (rev, tmp), shell=True, check=True, cwd=ROOT)
        root = tmp
    common = ["-std=gnu11", "-ffreestanding", "-nostdinc", "-fno-builtin", "-fsigned-char", "-D__SWITCH__",
              "-include", str(port / "src/compat/mwcc_intrinsics.h"), "-I", str(port / "src/compat"),
              "-I", str(root / "include"), "-I", str(ROOT / "build/GFZE01/include"),
              "-I", str(port / "build/probe/include"), "-DBUILD_VERSION=0",
              "-DVERSION_GFZE01", "-DNDEBUG=1", "-D__declspec(x)=", "-ferror-limit=0", "-w"]
    files = explicit or _clang.source_files(sys.argv, data=True)

    def args_for(f):
        inc = ["-I", str((root / f).parent)]
        return ["--target=aarch64-none-elf"] + common + inc, ["--target=powerpc-none-eabi"] + common + inc

    class JobArgs:
        def __call__(self, f):
            return args_for(f)

        def path(self, f):
            return str(root / f)
    jobargs = JobArgs()
    jobs = []
    for f in files:
        if (root / f).exists():
            h, p = args_for(f)
            jobs.append((str(root / f), f, h, p))
    njobs = int(opt("--jobs", os.cpu_count() or 1))
    if opt("--from-flow"):
        it, pool = iter(pickle.loads(Path(opt("--from-flow")).read_bytes())), None
    elif njobs <= 1 or len(jobs) <= 1:
        it, pool = map(per_file, jobs), None
    else:
        pool = multiprocessing.get_context("fork").Pool(njobs)
        it = pool.imap(per_file, jobs, chunksize=2)
    results, errors = [], 0
    try:
        for n, r in enumerate(it, 1):
            if n % 250 == 0:
                print(f"{n}/{len(jobs)} files", file=sys.stderr)
            if r.get("error"):
                errors += 1
                print(f"parse error: {r['error']}", file=sys.stderr)
                continue
            results.append(r)
    finally:
        if pool is not None:
            pool.close()
            pool.join()
    if opt("--dump-flow"):
        Path(opt("--dump-flow")).write_bytes(pickle.dumps(results, protocol=pickle.HIGHEST_PROTOCOL))
    cands, lay, tabdefs, names, converts = combine(results, int(opt("--hops", 4)), njobs, jobargs)
    rows = rows_from(cands, lay, tabdefs, names, converts)
    if "--verbose" in sys.argv:
        want = {c[4][2] for c in cands if c[4][2][0] == "R"}
        print("%d table(s), %d candidate read(s), %d table layout(s), %d of %d record view(s) resolved, %d row(s)" % (
            len(tabdefs), len(cands), len(lay["tabs"]), len(want & set(lay["views"])), len(want), len(rows)),
            file=sys.stderr)
    if "--scaffold" not in sys.argv:    # per-function copies of an owner object (copy_audit / twin_audit own them)
        rows = [r for r in rows if "fzgx_" not in r["var"] and "fzgx_" not in r["fn"] and "fzgx_" not in r["sink"]]
    if opt("--init-json"):
        have = {(f["file"], f["var"], f["view"]) for f in json.loads(Path(opt("--init-json")).read_text())}
        rows = [r for r in rows if (r["file"], r["var"], r["view"]) not in have]
    triage = []
    tp = Path(opt("--triage") or HERE / "initview_triage.json")
    if "--no-triage" not in sys.argv and tp.exists():
        triage = json.loads(tp.read_text())
    for r in rows:
        if r["rank"] in ("HIGH", "MEDIUM"):
            for t in triage:
                if t["file"] == r["file"] and t["var"] == r["var"] and t.get("view", r["view"]) == r["view"] \
                        and t.get("fn", r["fn"]) == r["fn"] and t.get("why"):
                    r["rank"], r["why"] = "triaged", t["why"]
                    break
    order = {"HIGH": 0, "MEDIUM": 1, "LOW": 2, "triaged": 3}
    rows.sort(key=lambda r: (order[r["rank"]], r["file"], r["var"], r["fn"], r["view"]))
    cnt = defaultdict(int)
    for r in rows:
        cnt[r["rank"]] += 1
    shown = [r for r in rows if "--all" in sys.argv or r["rank"] in ("HIGH", "MEDIUM")]
    lines = ["# initview_audit\n\n%d finding(s): %s; %d file(s) failed to parse\n" % (
        len(rows), ", ".join("%s %d" % (k, n) for k, n in sorted(cnt.items(), key=lambda x: order[x[0]])), errors)]
    for r in shown:
        lines.append("- [L-flow %s] %s:%d %s %s via %s view %s: %s" % (
            r["rank"], r["file"], r["table_line"], r["fn"], r["var"], r["sink"], r["view"], r["msg"]))
    text = "\n".join(lines) + "\n"
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(rows, indent=1))
    if opt("--md"):
        Path(opt("--md")).write_text(text)
    print(text)


if __name__ == "__main__":
    main()
