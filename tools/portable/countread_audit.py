#!/usr/bin/env python3
"""Count audit: a callee reaches more elements than the local array its caller hands in, or a loop runs past a local array.

Built from the port's M-178 (avline.c fn_1_581AC copied `sizeof(verts)`, 16 vertices, out of the 12-entry stack array of effect.c's
fn_1_59EE4, so the caller's frame, host pointers among them, went into the line pool that the online session compares). stack_audit.py
does not see it: it takes only literal copy sizes (no `sizeof`), does not know the game's copy functions and counts a variable index
from element 0. Here what a callee touches behind each pointer parameter is an expression over its parameters:
  - sizes of memcpy / memmove / memset and the game's fn_80008BA8, fn_800791E8, fn_800794F0, fn_80008BEC, fn_800793D4;
  - loop bounds: for / while / do, count up or down, `p[i]`, `p[i * k + c]`, `p++` and `out += 2` walks, `p < end`;
  - `p[count - 1]`, `if (n > K) n = K;`, `count < 16 ? count * sizeof(T) : sizeof(a)`, single-definition locals;
and passed up through the calls that hand the pointer on. At a site that passes a local (or in a loop over one of the function's own
locals) the expression is evaluated with that site's arguments; a function that sizes its own local with one of its parameters
(`fn(int n) { T a[12]; copy(dst, a, n * sizeof(T)); }`, outside any if / switch) is evaluated with the arguments of its callers.
In all of these a row is printed only when the value is a constant larger than what is
left of the local. `guard`: a loop that runs 0 times touches nothing.

Classes: S-count-read (only read past: host stack bytes, saved registers and pointers, travel into the destination), S-count-write
(the stack is overwritten). A site that hands a local to a callee whose extent is not a constant there is not a row: they are counted,
and `--unresolved` lists them with the upper bound when there is one.

Triage: countread_triage.json, [{file, fn, callee, local, why}] (`callee` "" for a loop of the function itself, `why` mandatory). A
triaged row is still printed, marked (triaged).

Validated on the pre-fix texts of M-178 (avline.c at e918c15a: fn_1_59EE4 -> fn_1_581AC, 0x100 read from 0xC0; silent on HEAD) and of
the line it found in phys.c (fn_1_DCFA4 at 3846619f: fn_1_57810 reads two vertices from the one-vertex `screen1`).

Not covered (say so before reading "no row" as "no defect"): sources that are not locals (a global, a heap block, a file image: M-177 is
filecopy_audit's), a count held in a record field (`draw->count` beside `draw->verts`), a pointer that reaches the callee through a
record or a global, a count read from memory, calls through function pointers and functions without a C definition (asm units).
Values (r930): an integer assigned more than once stands for what the last assignment on the straight line to the use gave it
(dropped at a branch, a loop that writes it, a switch body; never used in a function with goto, nor for a variable whose address is
taken). A counter stepped in front of the access, or by the loop condition, is followed; a counter or pointer that another loop, or a
statement outside the loops around the use, also advances is unknown (textual order: a step in the other branch of an `if` counts). A bound alone (never a row, it only takes a
site off the unresolved list): `x & K`, `x % K`, a one-byte value, `K - i` with i a loop variable, an up-counting `i < K` of unknown
start. Lower bounds are not judged: a negative index (a signed byte, `p[n - 1]` with n = 0) is not seen. A site is unresolved, not
silently dropped, when any access behind it, through any number of wrappers, has no expression.

A pointer assigned more than once stands for what the nearest earlier assignment in the source gave it: in `if (c) p = a; else p = b;
use(p)` only `b` is seen, and an assignment later in a loop body is missed. A pointer that is also moved backwards has no position.
Loops with a `break`, a `return` or a second condition give an upper bound only, so they are in the unresolved list, not in the rows.

Usage (from the repository root):
    python3 tools/portable/countread_audit.py [--only SUBSTR] [--jobs N] [--regional] [--unresolved] [--json OUT] [--no-triage] [--check]
                                              [FILE.c ...] [TREE.c=OLDCOPY.c ...]
    python3 tools/portable/countread_audit.py --selftest
(TREE.c=OLDCOPY.c scans OLDCOPY.c in place of TREE.c: validation on a pre-fix text). `--only SUBSTR` and the FILE.c arguments narrow the
rows to those files; the scan is the whole tree (the extent a callee reaches is read from its definition, which is in another file).
--check: exit status 1 when an untriaged row is shown.
"""
import json
import sys
from bisect import bisect_left
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import _only  # noqa: E402
from _clang import K, ci, scan, source_files, strip  # noqa: E402
from stack_audit import ASSIGN_OPS, BINOPS, SUBST, UNSIZED, binop as _binop, fsize, key, lab, unop  # noqa: E402

TK = ci.TypeKind
HERE = Path(__file__).resolve().parent
TRIAGE = HERE / "countread_triage.json"

# --- count-dependent extents (S-count-read / S-count-write, M-178) -----------------------------------
# stack_audit.py's passes count a variable index from element 0, take only constant copy sizes (no `sizeof`, not the game's copy functions)
# and drop pointers walked with p++. This pass keeps what a callee touches as an expression over its own parameters (loop bounds,
# copy sizes, `p[count - 1]`, walked pointers), passes it up through calls and evaluates it with the arguments of the site that
# hands in a local. An expression is an int, None (not a constant), ('p', i) or (op, a, b) / ('?', cond, a, b).

COPY_R = {"memcpy", "memmove", "__memcpy", "fn_80008BA8", "fn_800791E8", "fn_800794F0", "fn_800035C0"}       # (dst, src, size)
# name -> size argument (fn_800035C0 / fn_80003590 are the TRK memcpy / memset: their pointer walks give no extent of their own)
COPY_W = {"memset": 2, "fn_80008BEC": 2, "fn_800793D4": 2, "fn_80003590": 2, "bzero": 1, "memclr": 1}
CAST_KINDS = (K.CSTYLE_CAST_EXPR,)
DEPTH_LIMIT = 24
# the largest value of the narrow integer types (a signed index that is negative is not judged: no lower bounds here)
NARROW = {TK.UCHAR: 255, TK.CHAR_U: 255, TK.SCHAR: 127, TK.CHAR_S: 127}
_eval = None
# stack_audit's BINOPS names only the operators it needs; the comparisons and the arithmetic are needed here
MORE_OPS = {"Mul": "*", "Div": "/", "Rem": "%", "Shl": "<<", "Shr": ">>", "LT": "<", "GT": ">", "LE": "<=", "GE": ">=", "EQ": "==",
            "NE": "!=", "And": "&", "Or": "|", "Xor": "^", "LAnd": "&&", "LOr": "||"}


def binop(c):
    op = _binop(c)
    return MORE_OPS.get(op, op)


def ceval(c):
    """The integer value clang's constant evaluator gives the expression (sizeof, enum, arithmetic), or None."""
    global _eval
    if _eval is None:
        import ctypes
        lib = ci.conf.lib
        fn = lib.clang_Cursor_Evaluate
        fn.argtypes, fn.restype = [ci.Cursor], ctypes.c_void_p
        kind = lib.clang_EvalResult_getKind
        kind.argtypes, kind.restype = [ctypes.c_void_p], ctypes.c_int
        get = lib.clang_EvalResult_getAsLongLong
        get.argtypes, get.restype = [ctypes.c_void_p], ctypes.c_longlong
        drop = lib.clang_EvalResult_dispose
        drop.argtypes, drop.restype = [ctypes.c_void_p], None
        _eval = (fn, kind, get, drop)
    fn, kind, get, drop = _eval
    r = fn(c)
    if not r:
        return None
    try:
        return get(r) if kind(r) == 1 else None
    finally:
        drop(r)


_OPS = {"+": lambda a, b: a + b, "-": lambda a, b: a - b, "*": lambda a, b: a * b,
        "/": lambda a, b: int(a / b) if b else None, "%": lambda a, b: a - b * int(a / b) if b else None, "<<": lambda a, b: a << b if 0 <= b < 32 else None,
        ">>": lambda a, b: a >> b if 0 <= b < 32 else None, "&": lambda a, b: a & b, "min": min, "max": max,
        "<": lambda a, b: int(a < b), "<=": lambda a, b: int(a <= b), ">": lambda a, b: int(a > b),
        ">=": lambda a, b: int(a >= b), "==": lambda a, b: int(a == b), "!=": lambda a, b: int(a != b)}


def mk(op, a, b):
    if op == "wrap":          # x % (b + 1) or x & b, x the LARGEST value of a range: exact only when the range stays below b
        if isinstance(a, int) and 0 <= a <= b:
            return a
        return upto(b) if isinstance(a, int) or unknown_in(a) else ("wrap", a, b)
    if isinstance(a, int) and isinstance(b, int):
        return _OPS[op](a, b)
    if op == "min":
        if a is None and b is None:
            return None
    elif a is None or b is None:
        return None
    if op in ("+", "-") and b == 0:
        return a
    if op == "+" and a == 0:
        return b
    if op == "*" and (a == 1 or b == 1):
        return b if a == 1 else a
    if op == "*" and (a == 0 or b == 0):
        return 0
    if op == "/" and b == 1:
        return a
    return (op, a, b)


def upto(k):
    """A value that is not known and is at most k (never a row: only a bound)."""
    return ("min", None, k)


def unknown_in(e):
    """A leaf of the expression is not a constant: no substitution of the parameters can make it exact."""
    return e is None or (isinstance(e, tuple) and e[0] != "p" and any(unknown_in(x) for x in e[1:]))


def depth(e):
    return 1 + max(depth(x) for x in e[1:]) if isinstance(e, tuple) and e[0] != "p" else 0


def subst(e, args):
    """`e` of a callee in the terms of the caller: parameter i becomes the expression of argument i."""
    if not isinstance(e, tuple):
        return e
    if e[0] == "p":
        return args[e[1]] if e[1] < len(args) else None
    if e[0] == "?":
        c, a, b = (subst(x, args) for x in e[1:])
        if isinstance(c, int):
            return a if c else b
        return ("?", c, a, b) if a is not None or b is not None else None
    r = mk(e[0], subst(e[1], args), subst(e[2], args))
    return None if depth(r) > DEPTH_LIMIT else r


def ev(e):
    """(exact, upper bound) of an expression with no parameter left (a parameter or None: unknown)."""
    if isinstance(e, int):
        return e, e
    if e is None or e[0] == "p":
        return None, None
    if e[0] == "?":
        c = ev(e[1])[0]
        if c is not None:
            return ev(e[2 if c else 3])
        (a, au), (b, bu) = ev(e[2]), ev(e[3])
        up = max(au, bu) if au is not None and bu is not None else None
        return (a if a == b else None), up
    if e[0] == "wrap":
        a = ev(e[1])[0]
        return (a, a) if a is not None and 0 <= a <= e[2] else (None, e[2])
    (a, au), (b, bu) = ev(e[1]), ev(e[2])
    if a is not None and b is not None:
        v = _OPS[e[0]](a, b)
        return v, v
    if e[0] == "min":
        ups = [x for x in (au, bu) if x is not None]
        return None, (min(ups) if ups else None)
    if e[0] == "*" and ((a is not None and a < 0) or (b is not None and b < 0)):
        return None, None       # the product with a negative constant turns an upper bound into a lower one
    if e[0] in ("+", "*", "max") and au is not None and bu is not None:
        return None, _OPS[e[0]](au, bu)
    if e[0] in ("/", ">>") and au is not None and b is not None and b > 0:
        return None, _OPS[e[0]](au, b)
    if e[0] == "-" and au is not None and b is not None:
        return None, au - b
    return None, None


class Loop:
    """One for/while/do: the values its variables reach and how many times its body runs (None: not derivable)."""

    serial = 0

    def __init__(self):
        Loop.serial += 1
        self.serial = Loop.serial     # part of the key of the values computed inside this loop
        self.max = {}        # variable key -> largest value it has in the body
        self.some = set()    # variables that some iterations advance and others do not
        self.walk = {}       # pointer key -> elements advanced per iteration
        self.trips = None
        self.moved = None    # (variable key, source offset) -> how far the body has advanced it on the way there (the
                             # step of a `for` header comes after the body and is not in it)


class CountScan:
    def __init__(self, fd, path):
        self.fd = fd
        self.params = {key(p): i for i, p in enumerate(fd.get_arguments())}
        self.defs = {}       # variable key -> [("init"|"=", cursor) | ("step", n) | ("clamp", cursor) | ("other", None)]
        self.loops = []
        self.busy = set()
        self.vals = {}       # (variable key, loops around) -> value: a long function asks for the same local thousands of times
        self.bases = {}      # (pointer key, loops around) -> the objects its assignments point into
        self.cond = 0        # depth of if / switch bodies around: what happens there depends on a test this audit does not read
        self.calls = []      # dict(ckey, args, line, trips, cond): every call that is handed a constant or parameter arithmetic
        self.acc = []        # (root, extent expr, 'r'|'w', line, trips, cond)
        self.reach = {}      # variable key -> the value its last assignment on the straight line to here gave it
        self.sites = []      # (source offset, variable key) of every definition, sorted after collect()
        self.escaped = set() # variables whose address is taken: a store through the pointer is not a definition seen here
        self.spans = []      # (start, end) offsets of every loop of the function
        self.moves = {}      # variable key -> offsets of the writes that advance or change it (not `v = e`)
        self.jumps = False   # goto / label: textual order is not execution order
        self.noreach = 0     # inside a switch body (case labels are jump targets)
        self.edges = []      # dict(ckey, callee, argi, root, off, args, line, trips)

    # --- definitions of every variable and parameter ---------------------------------------------------
    def var(self, e):
        e = strip_casts(e)
        if e is not None and e.kind == K.DECL_REF_EXPR and e.referenced is not None and \
                e.referenced.kind in (K.VAR_DECL, K.PARM_DECL):
            return e.referenced
        return None

    def step_of(self, e):
        """(variable, increment in its own units) of a ++/--/+=/-=/v = v + k expression, else None."""
        e = strip(e)
        if e is None:
            return None
        kids = list(e.get_children())
        if e.kind == K.UNARY_OPERATOR and unop(e) in ("++", "--", "post++", "post--"):
            d = self.var(kids[0])
            return (d, 1 if "++" in unop(e) else -1) if d is not None else None
        if e.kind in (K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR) and len(kids) == 2:
            op, d = binop(e), self.var(kids[0])
            if d is None:
                return None
            if op in ("+=", "-="):
                n = ceval(kids[1])
                return (d, n if op == "+=" else -n) if n is not None else None
            if op == "=":
                r = strip_casts(kids[1])
                rk = list(r.get_children()) if r is not None else []
                if r is not None and r.kind == K.BINARY_OPERATOR and binop(r) in ("+", "-") and len(rk) == 2:
                    l = self.var(rk[0])
                    n = ceval(rk[1])
                    if l is not None and key(l) == key(d) and n is not None:
                        return d, n if binop(r) == "+" else -n
        return None

    def define(self, k, kind, x, at):
        self.defs.setdefault(k, []).append((kind, x))
        self.sites.append((at.extent.start.offset, k))
        if kind in ("step", "other"):
            self.moves.setdefault(k, []).append(at.extent.start.offset)

    def collect(self, c, guard=None):
        kids = list(c.get_children())
        if c.kind in (K.GOTO_STMT, K.INDIRECT_GOTO_STMT, K.LABEL_STMT):
            self.jumps = True
        if c.kind in (K.FOR_STMT, K.WHILE_STMT, K.DO_STMT):
            self.spans.append((c.extent.start.offset, c.extent.end.offset))
        if c.kind == K.VAR_DECL:
            init = [x for x in kids if x.kind.is_expression()]
            if init:
                self.define(key(c), "init", init[-1], c)
        st = self.step_of(c) if c.kind in (K.UNARY_OPERATOR, K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR) else None
        if st:
            self.define(key(st[0]), "step", st[1], c)
        elif c.kind in (K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR) and len(kids) == 2 and binop(c) in ASSIGN_OPS:
            d = self.var(kids[0])
            if d is not None:
                k = key(d)
                if binop(c) == "=":
                    cap = guard is not None and guard[0] == k
                    self.define(k, "clamp" if cap else "=", (guard[1], kids[1]) if cap else kids[1], c)
                else:
                    self.define(k, "other", None, c)
        elif c.kind == K.UNARY_OPERATOR and unop(c) == "&" and kids:
            d = self.var(kids[0])
            if d is not None and d.type.get_canonical().kind != TK.CONSTANTARRAY:
                self.define(key(d), "other", None, c)
                self.escaped.add(key(d))
        if c.kind == K.IF_STMT and len(kids) == 2:
            cond = strip(kids[0])
            ck = list(cond.get_children()) if cond is not None else []
            if cond is not None and cond.kind == K.BINARY_OPERATOR and binop(cond) in (">", ">=") and len(ck) == 2:
                d = self.var(ck[0])
                if d is not None:
                    self.collect(kids[0])
                    self.collect(kids[1], (key(d), ck[1]))
                    return
        for x in kids:
            self.collect(x, guard)

    # --- reaching values -------------------------------------------------------------------------------
    def defined(self, c):
        """The variables some definition inside c writes."""
        a, b = c.extent.start.offset, c.extent.end.offset
        return {k for _, k in self.sites[bisect_left(self.sites, (a,)):bisect_left(self.sites, (b,))]}

    def trackable(self, d):
        return d is not None and not self.jumps and not self.noreach and key(d) not in self.escaped and \
            d.semantic_parent is not None and d.semantic_parent.kind == K.FUNCTION_DECL and \
            d.storage_class not in (ci.StorageClass.EXTERN, ci.StorageClass.STATIC)

    def forget(self, c):
        for k in self.defined(c):
            self.reach.pop(k, None)

    def assignments(self, c):
        """[(variable, rhs)] when the statement c is nothing but assignments (declarations, `v = e`, `v = e, w = f`)."""
        if c.kind == K.DECL_STMT:
            out = []
            for v in c.get_children():
                ex = [x for x in v.get_children() if x.kind.is_expression()]
                if v.kind == K.VAR_DECL and ex:
                    out.append((v, ex[-1]))
            return out
        e = strip(c)
        if e is None or e.kind != K.BINARY_OPERATOR:
            return None
        kids = list(e.get_children())
        if binop(e) == ",":
            a, b = self.assignments(kids[0]), self.assignments(kids[1])
            return a + b if a is not None and b is not None else None
        if binop(e) == "=" and self.var(kids[0]) is not None:
            return [(self.var(kids[0]), kids[1])]
        return None

    def assign(self, pairs):
        """Record the values the assignments give, each evaluated with what reaches it."""
        for d, rhs in pairs:
            v = self.sym(rhs) if self.trackable(d) and d.type.get_canonical().kind != TK.POINTER else None
            self.forget(rhs)
            if v is None:
                self.reach.pop(key(d), None)
            else:
                self.reach[key(d)] = v

    def statement(self, c):
        """One statement of a block: walk it and keep the values that hold after it."""
        if c.kind in (K.CASE_STMT, K.DEFAULT_STMT):
            self.reach = {}
        pairs = self.assignments(c)
        if pairs is None and c.kind not in (K.COMPOUND_STMT, K.IF_STMT, K.SWITCH_STMT, K.FOR_STMT, K.WHILE_STMT, K.DO_STMT):
            self.forget(c)
        self.walk(c)
        if pairs is None:
            self.forget(c)
        else:
            self.assign(pairs)


    def innermost(self, at):
        """The smallest loop around the source offset `at`, or None."""
        around = [s for s in self.spans if s[0] <= at < s[1]]
        return min(around, key=lambda s: s[1] - s[0]) if around else None

    def uncounted(self, kk, base, at):
        """kk was given its value at offset `base` and is used at `at`: a write that advances it on the way which no loop
        around the use counts (another loop's, a statement outside every loop, or a repetition by a loop outside the one
        that counts it) leaves its value here unknown."""
        current = [lp.span for lp in self.loops]
        for m in self.moves.get(kk, []):
            own = self.innermost(m)
            repeated = any(a <= m < b and (a, b) != own and not a <= base < b for a, b in current)
            if repeated or (own not in current and base <= m < at):
                return True
        return False

    # --- values ----------------------------------------------------------------------------------------
    def sym(self, e):
        """The value of the integer expression e here: constant, parameter arithmetic, or None."""
        e = strip(e)
        if e is None:
            return None
        v = ceval(e) if e.kind != K.DECL_REF_EXPR else None
        if v is not None:
            return v
        k = e.kind
        kids = list(e.get_children())
        if k == K.DECL_REF_EXPR:
            d = e.referenced
            if d is None:
                return None
            if d.kind == K.ENUM_CONSTANT_DECL:
                return d.enum_value
            if d.kind not in (K.VAR_DECL, K.PARM_DECL):
                return None
            kk = key(d)
            if kk in self.reach:
                return mk("+", self.reach[kk], 0)
            for lp in reversed(self.loops):
                if kk in lp.max:
                    return mk("+", lp.max[kk], lp.moved(kk, e.extent.start.offset))
            v = self.value_of(d)
            return v if v is not None else self.type_bound(e)
        if k == K.CSTYLE_CAST_EXPR:
            v = self.sym(kids[-1]) if kids else None
            lim = NARROW.get(e.type.get_canonical().kind)
            if lim is not None and (v is None or unknown_in(v) or (isinstance(v, int) and not 0 <= v <= lim)):
                return upto(lim)      # the cast wraps: (unsigned char) of a signed value is at most 255, not its bound
            return v if v is not None else self.type_bound(e)
        if k in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR, K.CALL_EXPR):
            return self.type_bound(e)
        if k == K.UNARY_OPERATOR and unop(e) == "*":
            return self.type_bound(e)
        if k == K.UNARY_OPERATOR and unop(e) in ("-", "+") and len(kids) == 1:
            v = self.sym(kids[0])
            return mk("-", 0, v) if unop(e) == "-" else v
        if k in (K.UNARY_OPERATOR,) and unop(e) in ("post++", "post--") and kids:
            return self.sym(kids[0])
        if k == K.BINARY_OPERATOR and len(kids) == 2:
            op = binop(e)
            if op in _OPS:
                a, b = self.sym(kids[0]), self.sym(kids[1])
                if op == "&":
                    for x, y in ((a, b), (b, a)):
                        if isinstance(x, int) and x >= 0 and (y is None or unknown_in(y)):
                            return upto(x)
                if op == "%" and isinstance(b, int) and b > 0:
                    if a is None or unknown_in(a):
                        return upto(b - 1)
                    if self.loops and self.varies(kids[0]):
                        return mk("wrap", a, b - 1)
                if op == "&" and self.loops:
                    for i, x, y in ((0, a, b), (1, b, a)):
                        if isinstance(y, int) and y >= 0 and self.varies(kids[i]):
                            return mk("wrap", x, y) if y & (y + 1) == 0 else upto(y)
                if op == "-" and self.loops and self.varies(kids[1]):
                    return mk("min", None, a)     # a loop variable's value is its largest: subtracting it gives the least
                return mk(op, a, b)
            return None
        if k == K.CONDITIONAL_OPERATOR and len(kids) == 3:
            c, a, b = (self.sym(x) for x in kids)
            if isinstance(c, int):
                return a if c else b
            return ("?", c, a, b) if a is not None or b is not None else None
        return None

    def varies(self, e):
        """The expression reads a variable that a loop around advances: its value here is the largest of several."""
        stack = [e]
        while stack:
            x = stack.pop()
            if x.kind == K.DECL_REF_EXPR and x.referenced is not None and x.referenced.kind in (K.VAR_DECL, K.PARM_DECL):
                kk = key(x.referenced)
                if any(kk in lp.max for lp in self.loops):
                    return True
            stack += list(x.get_children())
        return False

    def type_bound(self, e):
        """An unknown value of a one-byte type is at most its largest value."""
        lim = NARROW.get(e.type.get_canonical().kind)
        return upto(lim) if lim is not None else None

    def here(self, kk):
        return (kk,) + tuple(lp.serial for lp in self.loops)

    def value_of(self, d):
        kk = key(d)
        at = self.here(kk)
        if at not in self.vals:
            if kk in self.busy:
                return None
            self.vals[at] = self.compute_value(d)
        return self.vals[at]

    def compute_value(self, d):
        kk = key(d)
        defs = self.defs.get(kk, [])
        clamps = [x for kind, x in defs if kind == "clamp"]
        plain = [(kind, x) for kind, x in defs if kind != "clamp"]
        self.busy.add(kk)
        held, self.reach = self.reach, {}
        try:
            if d.kind == K.PARM_DECL and kk in self.params:
                v = ("p", self.params[kk]) if not plain else None
            elif len(plain) == 1 and plain[0][0] in ("init", "="):
                v = self.sym(plain[0][1])
            else:
                v = None
            for cond, rhs in clamps:
                lim, to = self.sym(cond), self.sym(rhs)
                v = mk("min", v, to) if lim is not None and to is not None else None
            return v
        finally:
            self.busy.discard(kk)
            self.reach = held

    # --- pointers --------------------------------------------------------------------------------------
    def walked(self, kk, es, at):
        """The bytes the pointer kk is advanced by in the last iteration of the loops around. A pointer that is also moved
        backwards (`*--p`) has no known position: at most its base."""
        if any(kind == "step" and n < 0 for kind, n in self.defs.get(kk, [])):
            return ("min", None, 0)
        total = 0
        for lp in self.loops:
            n = lp.walk.get(kk, 0)
            if n > 0:
                far = mk("*", mk("max", mk("-", lp.trips, 1), 0) if lp.trips is not None else None, n * es)
                total = mk("+", total, ("min", None, far) if kk in lp.some and far is not None else far)
            total = mk("+", total, lp.moved(kk, at) * es)
        return total

    def reaching(self, kk, at):
        """The assignments of the pointer kk a use at source offset `at` can see: the nearest one before it (`p = &local; ..;
        p = list->entries; use(p)` must not read `local`), all of them when none precedes."""
        found = [x for kind, x in self.defs.get(kk, []) if kind in ("init", "=")]
        before = [x for x in found if x.extent.end.offset <= at]
        return [max(before, key=lambda x: x.extent.end.offset)] if before else found

    def ptr(self, e):
        """[(root, byte offset expr)] of the pointer expression e."""
        e = strip(e)
        if e is None:
            return []
        k = e.kind
        kids = list(e.get_children())
        if k == K.DECL_REF_EXPR:
            d = e.referenced
            if d is None or d.kind not in (K.PARM_DECL, K.VAR_DECL):
                return []
            t = d.type.get_canonical()
            kk = key(d)
            local = d.kind == K.VAR_DECL and d.semantic_parent is not None and \
                d.semantic_parent.kind == K.FUNCTION_DECL and d.storage_class != ci.StorageClass.EXTERN
            if t.kind == TK.POINTER:
                es = max(fsize(t.get_pointee().get_canonical()), 1)
                since = 0
                if d.kind == K.PARM_DECL and kk in self.params:
                    base = [(("P", self.params[kk]), 0)]
                else:
                    seen = self.reaching(kk, e.extent.start.offset)
                    since = min((x.extent.end.offset for x in seen if x.extent.end.offset <= e.extent.start.offset), default=0)
                    at = self.here(kk) + tuple(x.extent.start.offset for x in seen[:4])
                    base = self.bases.get(at)
                    if base is None:
                        base = []
                        if ("a", kk) not in self.busy:
                            self.busy.add(("a", kk))
                            for x in seen:
                                base += [b for b in self.ptr(x) if b not in base]
                                if len(base) >= 4:
                                    break
                            self.busy.discard(("a", kk))
                            base = self.bases[at] = base[:4]
                w = self.walked(kk, es, e.extent.start.offset)
                if self.uncounted(kk, since, e.extent.start.offset):
                    w = None
                return [(r, mk("+", o, w)) for r, o in base]
            if t.kind == TK.CONSTANTARRAY and local and fsize(t):
                return [(("L", kk, fsize(t), d.spelling), 0)]
            return []
        if k == K.CSTYLE_CAST_EXPR:
            return self.ptr(kids[-1]) if kids else []
        if k == K.UNARY_OPERATOR and unop(e) == "&" and kids:
            return self.lval(kids[0])
        if k == K.UNARY_OPERATOR and unop(e) in ("++", "--", "post++", "post--") and kids:
            r = self.ptr(kids[0])
            if unop(e) == "++" and e.type.get_canonical().kind == TK.POINTER:       # `*++p` reads one element on
                es = max(fsize(e.type.get_canonical().get_pointee().get_canonical()), 1)
                r = [(ro, mk("+", o, es)) for ro, o in r]
            return r
        if k in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR) and e.type.get_canonical().kind in (
                TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
            return self.lval(e)
        if k == K.BINARY_OPERATOR and len(kids) == 2:
            op = binop(e)
            if op == "=":
                return self.ptr(kids[1])
            if op in ("+", "-"):
                for a, b in ((kids[0], kids[1]), (kids[1], kids[0])):
                    t = strip(a).type.get_canonical()
                    if t.kind not in (TK.POINTER, TK.CONSTANTARRAY):
                        continue
                    r = self.ptr(a)
                    if not r:
                        continue
                    es = max(fsize((t.get_pointee() if t.kind == TK.POINTER else t.get_array_element_type()).get_canonical()), 1)
                    n = mk("*", self.sym(b), es)
                    return [(ro, mk(op, o, n)) for ro, o in r]
            return []
        if k == K.CONDITIONAL_OPERATOR:
            return [x for kid in kids[1:] for x in self.ptr(kid)]
        return []

    def lval(self, e):
        e = strip(e)
        if e is None:
            return []
        k = e.kind
        kids = list(e.get_children())
        if k == K.DECL_REF_EXPR:
            d = e.referenced
            if d is None or d.kind != K.VAR_DECL or d.semantic_parent is None or \
                    d.semantic_parent.kind != K.FUNCTION_DECL or d.storage_class == ci.StorageClass.EXTERN:
                return []
            s = fsize(d.type.get_canonical())
            return [(("L", key(d), s, d.spelling), 0)] if s else []
        if k == K.MEMBER_REF_EXPR and kids and e.referenced is not None:
            bits = e.referenced.get_field_offsetof()
            if bits < 0:
                return []
            bt = strip(kids[0]).type.get_canonical()
            r = self.ptr(kids[0]) if bt.kind == TK.POINTER else self.lval(kids[0])
            return [(ro, mk("+", o, bits // 8)) for ro, o in r]
        if k == K.ARRAY_SUBSCRIPT_EXPR and len(kids) == 2:
            es = fsize(e.type.get_canonical())
            bt = strip(kids[0]).type.get_canonical()
            r = self.ptr(kids[0]) if bt.kind in (TK.POINTER, TK.CONSTANTARRAY, TK.INCOMPLETEARRAY) else self.lval(kids[0])
            n = mk("*", self.sym(kids[1]), es)
            return [(ro, mk("+", o, n)) for ro, o in r]
        if k == K.UNARY_OPERATOR and unop(e) == "*" and kids:
            return self.ptr(kids[0])
        return []

    # --- loops -----------------------------------------------------------------------------------------
    def bounds(self, cond):
        """[(variable | None, op, bound cursor | None)] of a loop condition; (None, None, None) is a term that may end it early."""
        cond = strip(cond)
        if cond is None:
            return []
        kids = list(cond.get_children())
        if cond.kind == K.BINARY_OPERATOR and len(kids) == 2:
            op = binop(cond)
            if op == "&&":
                return self.bounds(kids[0]) + self.bounds(kids[1])
            if op in ("<", "<=", ">", ">=", "!="):
                flip = {"<": ">", "<=": ">=", ">": "<", ">=": "<=", "!=": "!="}
                for a, b, o in ((kids[0], kids[1], op), (kids[1], kids[0], flip[op])):
                    x = strip_casts(a)
                    d = self.var(a)
                    step = self.step_of(x) if d is None else None
                    if d is not None:
                        return [(d, o, b, None)]
                    if step:
                        return [(step[0], o, b, (x, step[1]))]
            return [(None, None, None, None)]
        x = strip_casts(cond)
        step = self.step_of(x)
        if step and step[1] < 0:
            return [(step[0], "!=", None, (x, step[1]))]
        d = self.var(cond)
        if d is not None:
            return [(d, "!=", None, None)]
        return [(None, None, None, None)]

    def make_loop(self, c, kids):
        lp = Loop()
        lp.span = (c.extent.start.offset, c.extent.end.offset)
        init = cond = inc = None
        if c.kind == K.FOR_STMT:
            body = kids[-1]
            for x in kids[:-1]:
                y = strip(x)
                op = binop(y) if y.kind == K.BINARY_OPERATOR else None
                if x.kind == K.DECL_STMT or (op in ("=", ",", "Comma") and init is None and cond is None
                                             and self.assignments(x) is not None):
                    init = x
                elif y.kind == K.COMPOUND_ASSIGNMENT_OPERATOR or op == "=" or op == "Comma" or op == "," or \
                        (y.kind == K.UNARY_OPERATOR and unop(y) in ("++", "--", "post++", "post--")):
                    inc = x
                else:
                    cond = x
        elif c.kind == K.WHILE_STMT:
            cond, body = kids[0], kids[-1]
        else:
            body, cond = kids[0], kids[-1]
        decls = {}

        def add(a, b):
            out = dict(a)
            for k, (lo, hi) in b.items():
                l0, h0 = out.get(k, (0, 0))
                out[k] = (l0 + lo, h0 + hi)
            return out

        def gather(x):
            """key -> (least, most) a single pass through x adds to the variable (the loops inside are not counted)."""
            if x.kind in (K.FOR_STMT, K.WHILE_STMT, K.DO_STMT):
                return {}
            st = self.step_of(x) if x.kind in (K.UNARY_OPERATOR, K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR) else None
            if st:
                decls[key(st[0])] = st[0]
                return {key(st[0]): (st[1], st[1])}
            ks = list(x.get_children())
            if x.kind in (K.IF_STMT, K.CONDITIONAL_OPERATOR) and len(ks) > 1:
                a, b = gather(ks[1]), gather(ks[2]) if len(ks) > 2 else {}
                either = {}
                for k in set(a) | set(b):
                    (l1, h1), (l2, h2) = a.get(k, (0, 0)), b.get(k, (0, 0))
                    either[k] = (min(l1, l2), max(h1, h2)) if h1 > 0 or h2 > 0 else (min(l1, l2), min(h1, h2))
                return add(gather(ks[0]), either)
            out = {}
            for z in ks:
                got = gather(z)
                if x.kind == K.SWITCH_STMT:
                    got = {k: (min(lo, 0), max(hi, 0)) for k, (lo, hi) in got.items()}
                out = add(out, got)
            return out

        ranges = gather(body)

        def path(x, at):
            """gather() of what runs before the source offset `at` on the way there: a sibling branch does not."""
            if x.extent.start.offset >= at:
                return {}
            if x.extent.end.offset <= at:
                return gather(x)
            if x.kind in (K.FOR_STMT, K.WHILE_STMT, K.DO_STMT):
                return {}
            ks = list(x.get_children())
            if x.kind in (K.IF_STMT, K.CONDITIONAL_OPERATOR) and len(ks) > 1:
                for branch in ks[1:]:
                    if branch.extent.start.offset <= at < branch.extent.end.offset:
                        return add(path(ks[0], at), path(branch, at))
            out = {}
            for z in ks:
                out = add(out, path(z, at))
            return out

        passed = {}

        def moved(kk, at):
            if kk not in steps:
                return 0
            if at not in passed:
                passed[at] = path(body, at)
            return max(passed[at].get(kk, (0, 0))[1], 0)

        lp.moved = moved
        if inc is not None:
            ranges = add(ranges, gather(inc))
        steps, some = {}, set()
        for k, (lo, hi) in ranges.items():
            most = hi if abs(hi) >= abs(lo) else lo
            if most:
                steps[k] = (decls[k], most)
                if lo != hi:
                    some.add(k)
        lp.some = some
        early = contains_exit(body)
        starts = {}
        for d, rhs in (self.assignments(init) or []) if init is not None else []:
            starts[key(d)] = rhs
        # what reaches the loop gives the start values; what the loop writes is not known inside it
        before = dict(self.reach)
        for k in self.defined(c):
            self.reach.pop(k, None)

        def start_of(d):
            kk = key(d)
            if kk in starts:
                return self.sym(starts[kk])
            if kk in before:
                return before[kk]
            if d.kind == K.PARM_DECL and kk in self.params:
                return None if self.uncounted(kk, 0, c.extent.start.offset) else ("p", self.params[kk])
            every = self.defs.get(kk, [])
            first = [x for kind, x in every if kind in ("init", "=")]
            others = self.writes(c, kk)
            if len(first) != 1 or len(others) != len(every) - 1 or any(kind not in ("init", "=", "step") for kind, _ in every):
                return None
            if self.uncounted(kk, first[0].extent.end.offset, c.extent.start.offset):
                return None
            return self.sym(first[0])

        trips, known = None, False
        capped, cond_max = {}, {}
        early_term = early
        for d, op, bound, own in self.bounds(cond) if cond is not None else []:
            if d is None:
                early_term = True
                continue
            kk = key(d)
            step = own[1] if own else steps.get(kk, (None, 0))[1]
            if not step:
                continue
            t = None
            if d.type.get_canonical().kind == TK.POINTER:
                es = max(fsize(d.type.get_canonical().get_pointee().get_canonical()), 1)
                a = self.ptr(starts[kk]) if kk in starts else []
                b = self.ptr(bound) if bound is not None else []
                if len(a) == 1 and len(b) == 1 and a[0][0] == b[0][0] and step > 0:
                    t = mk("/", mk("-", b[0][1], a[0][1]), step * es)
            else:
                s0 = start_of(d)
                b = 0 if bound is None else self.sym(bound)
                k = abs(step)
                if step > 0 and op in ("<", "!="):
                    t = mk("/", mk("+", mk("-", b, s0), k - 1), k)
                elif step > 0 and op == "<=":
                    t = mk("+", mk("/", mk("-", b, s0), k), 1)
                elif step < 0 and op in (">", "!="):
                    t = mk("/", mk("+", mk("-", s0, b), k - 1), k)
                elif step < 0 and op == ">=":
                    t = mk("+", mk("/", mk("-", s0, b), k), 1)
                if own is not None and kk not in steps and s0 is not None:
                    # only the condition moves it: the largest value the body sees
                    if step < 0:
                        cond_max[kk] = s0 if c.kind == K.DO_STMT else mk("+", s0, step)
                    elif t is not None:
                        post = own[0].kind == K.UNARY_OPERATOR and unop(own[0]).startswith("post")
                        cond_max[kk] = mk("+", s0, mk("*", t if post else mk("max", mk("-", t, 1), 0), k))
                if t is not None and own is not None and c.kind == K.DO_STMT:
                    # do {} while (--n) runs n times, do {} while (n--) n + 1 times
                    t = t if own[0].kind == K.UNARY_OPERATOR and unop(own[0]) == "--" else mk("+", t, 1)
                elif t is not None and own is not None and unop(own[0]) == "--":
                    t = mk("-", t, 1)
                if isinstance(t, int) and t <= 0 and kk in starts and self.loops and self.varies(starts[kk]):
                    t = None
            if t is None:
                early_term = True
                # an up-counting `i < b` of unknown start: below b in every pass, when nothing else writes i
                if c.kind != K.DO_STMT and own is None and step > 0 and op in ("<", "<=") and kk not in some and \
                        d.type.get_canonical().kind != TK.POINTER and self.only_stepped(c, kk, up=True):
                    b = self.sym(bound)
                    if isinstance(b, int):
                        capped[kk] = b if op == "<=" else b - 1
                continue
            if kk in some:
                early_term = True      # the variable of the condition moves in some iterations only
            trips = t if not known else mk("min", trips, t)
            known = True
        if known and early_term:
            trips = mk("min", None, trips)      # an upper bound only: break, return or another term of the condition
        lp.trips = trips
        lp.max.update(cond_max)
        for kk, (d, step) in steps.items():
            if d.type.get_canonical().kind == TK.POINTER:
                lp.walk[kk] = step
            else:
                s0 = start_of(d)
                if not self.only_stepped(c, kk):
                    lp.max[kk] = upto(capped[kk]) if kk in capped else None     # rewritten in the loop: no range
                elif step > 0:
                    last = mk("+", s0, mk("*", mk("-", trips, 1), step))
                    lp.max[kk] = ("min", None, last) if kk in some and last is not None else last
                    if kk in capped and unknown_in(lp.max[kk]):
                        lp.max[kk] = upto(capped[kk])
                else:
                    lp.max[kk] = s0
        return lp

    def header(self, c):
        """The extent of the initialisation of a `for` header, or None."""
        kids = list(c.get_children())
        return kids[0].extent if c.kind == K.FOR_STMT and len(kids) > 1 and self.assignments(kids[0]) is not None else None

    def writes(self, c, kk):
        """The definitions of kk inside the loop c, its header's initialisation apart."""
        skip = self.header(c)
        a, b = c.extent.start.offset, c.extent.end.offset
        return [at for at, k in self.sites[bisect_left(self.sites, (a,)):bisect_left(self.sites, (b,))]
                if k == kk and not (skip is not None and skip.start.offset <= at < skip.end.offset)]

    def only_stepped(self, c, kk, up=False):
        """Inside the loop c (its header's initialisation apart) the variable kk is only advanced (`up`: forwards)."""
        skip = self.header(c)
        counted = 0
        stack = [x for x in c.get_children() if skip is None or x.extent.start.offset >= skip.end.offset]
        while stack:
            x = stack.pop()
            if x.kind in (K.UNARY_OPERATOR, K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR):
                st = self.step_of(x)
                if st and key(st[0]) == kk and (st[1] > 0 or not up):
                    counted += 1
            stack += list(x.get_children())
        here = (c.extent.start.offset, c.extent.end.offset)
        writes = self.writes(c, kk)
        return len(writes) == counted and all(self.innermost(at) == here for at in writes)

    def guard_trips(self):
        """The trip counts of the loops around: an access inside happens only when every one of them runs."""
        return [lp.trips for lp in self.loops]

    # --- walk ------------------------------------------------------------------------------------------
    def access(self, c, mode):
        t = c.type.get_canonical()
        if t.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
            return
        size = fsize(t)
        if not size:
            return
        for root, off in self.lval(c):
            if root[0] == "L" and not self.loops:
                continue                      # a constant access to a local: stack_audit's S-cast
            if not isinstance(off, int) or self.loops:
                self.acc.append((root, mk("+", off, size), mode, c.location.line, self.guard_trips(), self.cond))

    def walk(self, c, skip=False, wr=False, rw=False):
        k = c.kind
        kids = list(c.get_children())
        if k in (K.FOR_STMT, K.WHILE_STMT, K.DO_STMT) and kids:
            lp = self.make_loop(c, kids)      # drops from self.reach what the loop writes
            held = dict(self.reach)
            self.loops.append(lp)
            for x in kids:
                self.reach = dict(held)
                if x.kind == K.COMPOUND_STMT:
                    self.walk(x)
                else:
                    self.statement(x)
            self.loops.pop()
            self.reach = held
            return
        if k in (K.IF_STMT, K.SWITCH_STMT) and kids:
            self.walk(kids[0])
            self.forget(kids[0])
            held = dict(self.reach)
            self.cond += 1
            self.noreach += k == K.SWITCH_STMT
            for x in kids[1:]:
                self.reach = {} if k == K.SWITCH_STMT else dict(held)
                if x.kind == K.COMPOUND_STMT:
                    self.walk(x)
                else:
                    self.statement(x)
            self.noreach -= k == K.SWITCH_STMT
            self.cond -= 1
            self.reach = held
            self.forget(c)
            return
        if k == K.COMPOUND_STMT:
            for x in kids:
                self.statement(x)
            return
        if k in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR) or (k == K.UNARY_OPERATOR and unop(c) == "*"):
            if not skip:
                if wr:
                    self.access(c, "w")
                if not wr or rw:
                    self.access(c, "r")
            for i, x in enumerate(kids):
                self.walk(x, skip=(i == 0 and k != K.UNARY_OPERATOR))
            return
        if k in (K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR) and len(kids) == 2 and binop(c) in ASSIGN_OPS:
            self.walk(kids[0], wr=True, rw=binop(c) != "=")
            self.walk(kids[1])
            return
        if k == K.UNARY_OPERATOR and unop(c) in ("++", "--", "post++", "post--") and kids:
            self.walk(kids[0], wr=True, rw=True)
            return
        if k == K.UNARY_OPERATOR and unop(c) == "&" and kids:
            self.walk(kids[0], skip=True)
            return
        if k == K.CALL_EXPR:
            callee = c.referenced
            name = callee.spelling if callee is not None else ""
            args = list(c.get_arguments())
            if name and not name.startswith(UNSIZED):
                ptrs = [self.ptr(a) for a in args]
                syms = [None if p else self.sym(a) for a, p in zip(args, ptrs)]
                if any(ptrs) or any(x is not None for x in syms):
                    static = callee.storage_class == ci.StorageClass.STATIC and callee.location.file
                    ckey = (lab(callee.location.file.name) or callee.location.file.name) + "::" + name if static else name
                    if any(x is not None for x in syms):
                        self.calls.append({"ckey": ckey, "callee": name, "args": syms, "line": c.location.line,
                                           "trips": self.guard_trips(), "cond": self.cond})
                    for i, p in enumerate(ptrs):
                        for root, off in p[:4]:
                            self.edges.append({"ckey": ckey, "callee": name, "argi": i, "root": root, "off": off, "cond": self.cond,
                                               "args": syms, "line": c.location.line, "trips": self.guard_trips()})
            for x in kids:
                self.walk(x, skip=True) if x in args and self.ptr(x) else self.walk(x)
            return
        for x in kids:
            self.walk(x)


def strip_casts(c):
    c = strip(c)
    while c is not None and c.kind in CAST_KINDS:
        kids = list(c.get_children())
        if not kids:
            break
        c = strip(kids[-1])
    return c


def contains_exit(c, inner=False):
    """A break (of this loop) or a return in the body."""
    if c.kind == K.RETURN_STMT or (c.kind == K.BREAK_STMT and not inner):
        return True
    inner = inner or c.kind in (K.FOR_STMT, K.WHILE_STMT, K.DO_STMT, K.SWITCH_STMT)
    return any(contains_exit(x, inner) for x in c.get_children())


def guarded(extent, trips):
    """`extent` when every loop around runs at least once, 0 when one does not."""
    for t in trips:
        if t is not None:
            extent = ("?", mk(">", t, 0), extent, 0) if not isinstance(t, int) else (extent if t > 0 else 0)
    return extent


def count_file(fd, path):
    """One function: what it does to its parameters (as expressions), its pointer-passing calls and its accesses to locals."""
    cs = CountScan(fd, path)
    body = [x for x in fd.get_children() if x.kind == K.COMPOUND_STMT]
    for b in body:
        cs.collect(b)
    cs.sites.sort()
    for b in body:
        cs.walk(b)
    file = lab(fd.location.file.name)
    static = fd.storage_class == ci.StorageClass.STATIC
    info = {"file": file, "fn": fd.spelling, "key": (file + "::" if static else "") + fd.spelling,
            "acc": [], "edges": [], "own": [], "calls": cs.calls}
    for root, ext, mode, line, trips, cond in cs.acc:
        ext = guarded(ext, trips)
        if root[0] == "P":
            info["acc"].append((root[1], mode, ext))
        else:
            info["own"].append((root[2], root[3], mode, ext, line, cond))
    info["edges"] = cs.edges
    return info


def uses_param(e):
    return isinstance(e, tuple) and (e[0] == "p" or any(uses_param(x) for x in e[1:]))


def builtin(name):
    """(param, mode) -> extent of the copy and fill functions, whatever their definition says."""
    if name in COPY_R:
        return {0: [("w", ("p", 2))], 1: [("r", ("p", 2))]}
    if name in COPY_W:
        return {0: [("w", ("p", COPY_W[name]))]}
    return None


def count_report(results, unresolved=None):
    """S-count rows: the sites that hand a local to a callee whose count-dependent extent is larger than it."""
    fns = [d for r in results for d in r["counts"]]
    table = {}
    for d in fns:
        for i, mode, ext in d["acc"]:
            table.setdefault(d["key"], {}).setdefault(i, {})[(mode, repr(ext))] = (mode, ext, "")

    def summary(e):
        b = builtin(e["callee"])
        if b is not None:
            return [(m, x, "") for m, x in b.get(e["argi"], [])]
        ck = e["ckey"] if e["ckey"] in table else e["callee"]
        return list(table.get(ck, {}).get(e["argi"], {}).values())

    # (function key, parameter): some access behind it has no expression at all. It carries no row, only "unresolved".
    blind = {(d["key"], i) for d in fns for i, _, ext in d["acc"] if ext is None}

    def is_blind(e):
        return builtin(e["callee"]) is None and ((e["ckey"], e["argi"]) in blind or (e["callee"], e["argi"]) in blind)

    def lifted(e, ext):
        ext = subst(ext, e["args"])
        ext = mk("+", e["off"], ext) if ext != 0 else 0
        return guarded(ext, e["trips"])

    for _ in range(5):
        changed = False
        for d in fns:
            if builtin(d["fn"]) is not None:
                continue
            for e in d["edges"]:
                if e["root"][0] != "P":
                    continue
                have = table.setdefault(d["key"], {}).setdefault(e["root"][1], {})
                mine = (d["key"], e["root"][1])
                if mine not in blind and is_blind(e) and lifted(e, 1) != 0:
                    blind.add(mine)
                    changed = True
                for mode, ext, via in summary(e):
                    new = lifted(e, ext)
                    k = (mode, repr(new))
                    if new is None:
                        if mine not in blind:
                            blind.add(mine)
                            changed = True
                    elif new != 0 and k not in have:
                        # bounds and exact candidates are capped apart: a bound must not push a count out
                        loose = unknown_in(new)
                        if sum(1 for v in have.values() if unknown_in(v[1]) == loose) < 24:
                            have[k] = (mode, new, e["callee"])
                            changed = True
                        elif mine not in blind:
                            blind.add(mine)
                            changed = True
        if not changed:
            break

    rows = {}

    def judge(file, fn, line, callee, argi, local, avail, mode, ext, via):
        exact, upper = ev(ext)
        where = (file, line, callee, argi, local)
        if exact is not None and exact > avail:
            old = rows.get(where)
            cls = "S-count-write" if mode == "w" else "S-count-read"
            if old is None or (cls, exact) > (old["cls"], old["ext"]):
                rows[where] = {"cls": cls, "file": file, "fn": fn, "line": line, "callee": callee, "argi": argi,
                               "local": local, "avail": avail, "ext": exact, "via": via}
        elif exact is None and unresolved is not None and (upper is None or upper > avail):
            unresolved.setdefault(where, {"file": file, "fn": fn, "line": line, "callee": callee, "argi": argi,
                                          "local": local, "avail": avail, "upper": upper})

    # a function that sizes its own local with one of its parameters is judged with the arguments of its callers
    waiting = {}       # function key -> {(local, mode, repr): (function name, local, avail, mode, extent expr)}

    def park(d, local, total, mode, ext):
        if ev(ext)[0] is None and uses_param(ext):
            waiting.setdefault(d["key"], {})[(local, mode, repr(ext))] = (d["fn"], local, total, mode, ext)

    for d in fns:
        for total, local, mode, ext, line, cond in d["own"]:
            judge(d["file"], d["fn"], line, "", 0, local, total, mode, ext, "own loop")
            if not cond:
                park(d, local, total, mode, ext)
        for e in d["edges"]:
            if e["root"][0] != "L":
                continue
            _, _, total, local = e["root"]
            for mode, ext, via in summary(e):
                new = lifted(e, ext)
                judge(d["file"], d["fn"], e["line"], e["callee"], e["argi"], local, total, mode, new, via or "count")
                if not e["cond"]:
                    park(d, local, total, mode, new)
            if unresolved is not None and is_blind(e) and lifted(e, 1) != 0:
                judge(d["file"], d["fn"], e["line"], e["callee"], e["argi"], local, total, "r", None, "count")
    for _ in range(3):
        held, waiting = waiting, {}
        if not held:
            break
        for d in fns:
            for call in d["calls"]:
                ck = call["ckey"] if call["ckey"] in held else call["callee"]
                for name, local, total, mode, ext in held.get(ck, {}).values():
                    new = guarded(subst(ext, call["args"]), call["trips"])
                    exact = ev(new)[0]
                    if exact is not None and exact > total:
                        judge(d["file"], d["fn"], call["line"], call["callee"], -1, local, total, mode, new, "its own " + local)
                    elif not call["cond"]:
                        park(d, local, total, mode, new)
    if unresolved is not None:
        for where in list(unresolved):
            if where in rows:
                del unresolved[where]
    return [r for w, r in sorted(rows.items())]


def per_file(tu, path):
    counts = []

    def top(c):
        for x in c.get_children():
            if x.location.file is None:
                continue
            if x.kind == K.FUNCTION_DECL and x.is_definition() and lab(x.location.file.name):
                counts.append(count_file(x, path))
    top(tu.cursor)
    return {"counts": counts}


def load_triage(path):
    if not path.exists():
        return []
    rows = json.loads(path.read_text())
    for r in rows:
        if not all(isinstance(r.get(k), str) for k in ("file", "fn", "callee", "local", "why")) or not r["why"].strip():
            raise SystemExit(f"{path}: an entry needs file, fn, callee, local and a reason: {r}")
    return rows


def run(files, triage, unresolved=None):
    rows = count_report(list(scan(files, per_file, cache=True, salt=sorted(SUBST.items()))), unresolved)
    for r in rows:
        r["why"] = next((t["why"] for t in triage if (t["file"], t["fn"], t["callee"], t["local"]) ==
                         (r["file"], r["fn"], r["callee"], r["local"])), None)
    rows.sort(key=lambda x: (x["cls"], x["file"], x["line"], x["argi"]))
    return rows


def describe(r):
    if r["callee"] and r["argi"] < 0:
        what = f"{r['callee']} sizes its own {r['local']} with an argument"
    else:
        what = f"{r['callee']} arg{r['argi']} <- {r['local']}" if r["callee"] else f"loop over {r['local']}"
    return f"{r['file']}:{r['line']} {r['fn']}: {what}"


SELFTEST_C = r"""
typedef struct { float x, y, z; unsigned c; } V;                       /* 16 bytes */
typedef struct { unsigned short count; V verts[16]; } Line;            /* 260 bytes */
extern void fn_80008BA8(void *dst, const void *src, unsigned size);
extern void *memset(void *d, int c, unsigned long n);
extern int flag(int);
static Line pool;
static void copy_all(V *v) { fn_80008BA8(pool.verts, v, sizeof(pool.verts)); }
static void copy_count(V *v, unsigned short n) { fn_80008BA8(pool.verts, v, n * sizeof(V)); }
static void copy_clamped(V *v, unsigned short n) {
    unsigned size = n < 16 ? n * sizeof(V) : sizeof(pool.verts);
    fn_80008BA8(pool.verts, v, size);
}
static void pass_count(V *v, int n) { copy_count(v, n); }
static void loop_index(V *v, int n) { int i; for (i = 0; i < n; i++) pool.verts[i] = v[i]; }
static void loop_walk(V *v, int n) { int i; for (i = 0; i < n; i++) { pool.verts[i].x = v->x; v++; } }
static void loop_down(V *v, int n) { while (n--) { pool.verts[n & 15].x = v->x; v++; } }
static void loop_do(V *v, int n) { int i = 0; do { pool.verts[i & 15].x = v[i].x; i++; } while (i < n); }
static void loop_end(V *v, int n) { V *p; for (p = v; p < v + n; p++) pool.verts[0] = *p; }
static void loop_cap(V *v, int n) { int i; if (n > 8) n = 8; for (i = 0; i < n; i++) pool.verts[i] = v[i]; }
static void loop_break(V *v) { int i; for (i = 0; i < 16; i++) { if (v[i].c == 0) break; pool.verts[i] = v[i]; } }
static void last_key(V *v, int n) { pool.verts[0] = v[n - 1]; }
static void fill(V *v, int n) { int i; for (i = 0; i <= n; i++) v[i].x = 0.0f; }
static void fill_set(V *v, unsigned n) { memset(v, 0, n * sizeof(*v)); }

static void back(char *p, int n) { while (n > 0) { *--p = 0; n--; } }
static void append(V *out, int n) { int i, k = 0; for (i = 0; i < 16; i++) { if (flag(i)) out[k++] = pool.verts[i]; } }
static void both(V *v) { int i; int k = 0; for (i = 0; i < 6; i++) { if (flag(i)) { v[k].x = 0; k++; } else { v[k].y = 0; k++; } } }

void fill_own(int n) { V a[12]; fn_80008BA8(pool.verts, a, n * sizeof(V)); }
void loop_own(int n) { V a[12]; int i; for (i = 0; i < n; i++) a[i].x = 0; }
void hand_on(int n) { loop_own(n); }
void guarded_own(int n) { V a[12]; if (n == 12) fn_80008BA8(pool.verts, a, n * sizeof(V)); }

void bad_own_count(void) { fill_own(13); }
void bad_own_loop(void) { hand_on(13); }
void ok_own_count(void) { fill_own(12); hand_on(12); guarded_own(16); }
void bad_sizeof(void) { V a[12]; copy_all(a); }
void bad_count(void) { V a[12]; copy_count(a, 13); }
void bad_pass(void) { V a[12]; pass_count(a, 13); }
void bad_index(void) { V a[12]; loop_index(a, 13); }
void bad_walk(void) { V a[12]; loop_walk(a, 13); }
void bad_down(void) { V a[12]; loop_down(a, 13); }
void bad_do(void) { V a[12]; loop_do(a, 13); }
void bad_end(void) { V a[12]; loop_end(a, 13); }
void bad_last(void) { V a[12]; last_key(a, 13); }
void bad_fill(void) { V a[12]; fill(a, 12); }
void bad_set(void) { V a[12]; fill_set(a, 13); }
void bad_own(void) { V a[12]; int i; for (i = 0; i < 13; i++) a[i].x = 1.0f; }
void bad_copy_here(void) { V a[12]; fn_80008BA8(pool.verts, a, sizeof(pool.verts)); }

void ok_count(void) { V a[12]; copy_count(a, 12); }
void ok_clamped(void) { V a[12]; copy_clamped(a, 12); }
void ok_pass(void) { V a[12]; pass_count(a, 12); }
void ok_index(void) { V a[12]; loop_index(a, 12); loop_walk(a, 12); loop_down(a, 12); loop_do(a, 12); loop_end(a, 12); }
void ok_cap(void) { V a[8]; loop_cap(a, 40); }
void ok_zero(void) { V a[1]; loop_index(a, 0); loop_walk(a, 0); }
void ok_fill(void) { V a[12]; fill(a, 11); fill_set(a, 12); last_key(a, 12); }
void ok_own(void) { V a[12]; int i; for (i = 0; i < 12; i++) a[i].x = 1.0f; }
void loose_back(void) { char buf[64]; back(buf + 64, 64); }
void ok_both(void) { V a[6]; both(a); }
void ok_reassigned(void) { V a[1]; V *p = a; p = (V *)(void *)pool.verts; loop_index(p, 13); }
void loose_append(void) { V a[2]; append(a, 16); }
void loose_count(void) { V a[12]; copy_count(a, flag(1)); }
void loose_break(void) { V a[12]; loop_break(a); }
void loose_cond(void) { V a[12]; int i; for (i = 0; i < 16 && flag(i); i++) a[i].x = 1.0f; }
/* r930: reaching values, comma inits, a step before the access, bounds from masks and types, unknowns behind a wrapper */
extern void take(int *p);
void bad_comma(void) { V a[12]; int i, k; for (i = 0; i < 4; i++) a[i].x = 0; for (i = 0, k = 0; i < 13; i++, k++) a[i].x = 1.0f; }
void bad_again(void) { V a[12]; int i; i = 0; while (i < 4) { a[i].x = 0; i++; } i = 0; while (i < 13) { a[i].x = 0; i++; } }
void bad_resize(void) { V a[12]; int n = 4; copy_count(a, n); n = 13; copy_count(a, n); }
void bad_step_first(void) { V a[12]; int i = -1; while (i < 12) { i++; a[i].x = 0; } }
void bad_ptr_first(void) { V a[12]; V *p = a; int i; for (i = 0; i < 12; i++) { p++; p->x = 0; } }
void bad_ptr_pre(void) { V a[12]; V *p = a; int i; for (i = 0; i < 12; i++) (++p)->x = 0; }
void ok_step_first(void) { V a[12]; int i = -1; while (i < 11) { i++; a[i].x = 0; } }
void ok_ptr_post(void) { V a[12]; V *p = a; int i; for (i = 0; i < 12; i++) (p++)->x = 0; }
void ok_resize(void) { V a[12]; int n = 13; n = 12; copy_count(a, n); }
void ok_comma(void) { V a[12]; int i, k; for (i = 0; i < 4; i++) a[i].x = 0; for (i = 0, k = 0; i < 12; i++, k++) a[i].x = 1.0f; }
void ok_mask(void) { V a[8]; int i; for (i = 0; i < 4; i++) { a[flag(i) & 7].x = 0; a[(unsigned)flag(i) % 8].y = 0; a[(flag(i) & 31) / 4].z = 0; } }
void ok_byte(void) { V a[256]; unsigned char c = (unsigned char)flag(0); int i; for (i = 0; i < 4; i++) a[c].x = 0; c = 0; a[c].y = 0; }
void ok_late_start(void) { V a[12]; int i; for (i = flag(0); i < 12; i++) a[i].x = 0; }
void loose_mask(void) { V a[12]; int i; for (i = 0; i < 4; i++) a[flag(i) & 15].x = 0; }
void loose_late_do(void) { V a[12]; int i = flag(0); do { a[i].x = 0; i++; } while (i < 12); }
void loose_late_reset(void) { V a[12]; int i; for (i = flag(0); i < 12; i++) { if (flag(i)) i = flag(1); a[i].x = 0; } }
void loose_branch(void) { V a[12]; int n = 4; if (flag(1)) n = 13; copy_count(a, n); }
void loose_carried(void) { V a[12]; int i; int n = 4; for (i = 0; i < 4; i++) { copy_count(a, n); n = n * 2; } }
void loose_switch(void) { V a[12]; int n = 4; switch (flag(0)) { case 0: n = 13; break; case 1: copy_count(a, n); break; } }
void loose_escaped(void) { V a[12]; int n = 4; n = 4; take(&n); copy_count(a, n); }
void loose_goto(void) { V a[12]; int n; n = 4; goto out; n = 5; out: copy_count(a, n); }
void bad_post_cond(void) { V a[12]; int i = 0; while (i++ < 12) a[i].x = 0; }
void ok_pre_cond(void) { V a[12]; int i = -1; while (++i < 12) a[i].x = 0; }
void ok_countdown(void) { V a[12]; int n = 12; while (n--) a[n].x = 0; }
void ok_countdown_do(void) { V a[12]; int n = 12; int i = 11; do { a[i--].x = 0; } while (--n); }
void ok_sibling(void) { V a[12]; int i; int k = 0; for (i = 0; i < 12; i++) { if (flag(i)) { k++; } else { a[k].x = 0; k++; } } }
void loose_mod_loop(void) { V a[4]; int j; for (j = 0; j != 9; j++) a[j % 8].x = 0; }
void loose_and_loop(void) { V a[8]; int j; for (j = 0; j < 17; j++) a[j & 15].x = 0; }
void loose_rsub(void) { V a[4]; int i; for (i = 0; i < 12; i++) a[11 - i].x = 0; }
void loose_cast(void) { V a[128]; int i; for (i = 0; i < 4; i++) { char c = (char)flag(i); a[(unsigned char)c].x = 0; } }
void loose_rewritten(void) { V a[8]; int r = 2; int i, k; for (i = 0; i < 4; i++) { for (k = 0; k < 4; k++) { a[r++].x = 0; r &= 15; } } }
void loose_moved_before(void) { V a[8]; int r = 0; int i, k; for (i = 0; i < 40; i++) r++; for (k = 0; k < 4; k++) a[r++].x = 0; }
void ok_mod_low(void) { V a[8]; int j; for (j = 0; j < 4; j++) { a[j % 8].x = 0; a[j & 7].y = 0; } }
/* a pointer or counter that another loop, or a statement in front, has already advanced */
void loose_nest_ptr(void) { V a[8]; V *p = a; int i, k; for (i = 0; i < 4; i++) for (k = 0; k < 4; k++) (p++)->x = 0; }
void loose_nest_idx(void) { V a[8]; int r = 0; int i, k; for (i = 0; i < 4; i++) for (k = 0; k < 4; k++) a[r++].x = 0; }
void loose_seq_ptr(void) { V a[6]; V *p = a; int i; for (i = 0; i < 4; i++) (p++)->x = 0; for (i = 0; i < 4; i++) (p++)->x = 0; }
void loose_seq_idx(void) { V a[6]; int r = 0; int i; for (i = 0; i < 4; i++) a[r++].x = 0; for (i = 0; i < 4; i++) a[r++].x = 0; }
void loose_pre_ptr(void) { V a[4]; V *p = a; int i; p += 2; for (i = 0; i < 4; i++) (p++)->x = 0; }
static void nest_param(V *p) { int i, k; for (i = 0; i < 4; i++) for (k = 0; k < 4; k++) (p++)->x = 0; }
void loose_nest_param(void) { V a[8]; nest_param(a); }
void ok_rows(void) { V a[16]; V *p; int i, k; for (i = 0; i < 4; i++) { p = a + 4 * i; for (k = 0; k < 4; k++) (p++)->x = 0; } }
void ok_nest_reset(void) { V a[4]; int r; int i, k; for (i = 0; i < 4; i++) { r = 0; for (k = 0; k < 4; k++) a[r++].x = 0; } }
extern void *fn_800035C0(void *dst, const void *src, unsigned long size);
extern void *fn_80003590(void *dst, int value, unsigned long size);
void bad_trk_copy(void) { V a[12]; fn_800035C0(pool.verts, a, 13 * sizeof(V)); }
void bad_trk_fill(void) { V a[12]; fn_80003590(a, 0, 13 * sizeof(V)); }
void ok_taken(void) { V a[12]; int i; take(&i); for (i = 0; i < 12; i++) a[i].x = 0; }
static void unknown_fill(V *v) { int i; for (i = 0; i < flag(0); i++) v[i].x = 0; }
static void wrap_unknown(V *v) { unknown_fill(v); }
void loose_wrapped(void) { V a[12]; wrap_unknown(a); }
"""


def selftest():
    import tempfile
    with tempfile.TemporaryDirectory() as d:
        f = Path(d) / "countread_selftest.c"
        f.write_text(SELFTEST_C)
        name = str(f.resolve())
        SUBST[name] = "src/countread_selftest.c"
        unresolved = {}
        rows = run([name], [], unresolved)
    got = {r["fn"] for r in rows}
    bad = {"bad_sizeof", "bad_count", "bad_pass", "bad_index", "bad_walk", "bad_down", "bad_do", "bad_end", "bad_last", "bad_fill",
           "bad_set", "bad_own", "bad_copy_here", "bad_own_count", "bad_own_loop",
           "bad_comma", "bad_again", "bad_resize", "bad_step_first", "bad_ptr_first", "bad_ptr_pre", "bad_post_cond", "bad_trk_copy", "bad_trk_fill"}
    loose = {r["fn"] for r in unresolved.values()} - got - {"fill_own", "loop_own", "hand_on", "guarded_own"}
    ext = {r["fn"]: (r["cls"], r["ext"]) for r in rows}
    checks = [("every bad_ site is a row", bad - got == set(), sorted(bad - got)),
              ("no ok_ or loose_ site is a row", got - bad == set(), sorted(got - bad)),
              ("loose_ sites are counted as unresolved", {"loose_count", "loose_break", "loose_cond", "loose_append", "loose_back"} <= loose, sorted(loose)),
              ("r930 loose_ sites are unresolved", {"loose_mask", "loose_late_do", "loose_late_reset", "loose_branch", "loose_carried",
                                                    "loose_switch", "loose_escaped", "loose_goto"} <= loose, sorted(loose)),
              ("a loop variable's maximum is not the maximum of %, & or a subtraction of it",
               {"loose_mod_loop", "loose_and_loop", "loose_rsub"} <= loose, sorted(loose)),
              ("a step of another loop or statement is not lost",
               {"loose_nest_ptr", "loose_nest_idx", "loose_seq_ptr", "loose_seq_idx", "loose_pre_ptr", "loose_nest_param"} <= loose | got,
               sorted({"loose_nest_ptr", "loose_nest_idx", "loose_seq_ptr", "loose_seq_idx", "loose_pre_ptr", "loose_nest_param"} - loose - got)),
              ("a cast to unsigned char does not keep a signed bound", "loose_cast" in loose, sorted(loose)),
              ("a counter rewritten outside the loop has no known start", {"loose_rewritten", "loose_moved_before"} <= loose, sorted(loose)),
              ("an unknown extent behind a wrapper is unresolved", "loose_wrapped" in loose, sorted(loose)),
              ("no ok_ site is unresolved", not {x for x in loose if x.startswith("ok_")}, sorted(loose)),
              ("sizeof copy: 256 bytes read", ext.get("bad_sizeof") == ("S-count-read", 256), ext.get("bad_sizeof")),
              ("`<=` loop: one element more, written", ext.get("bad_fill") == ("S-count-write", 196), ext.get("bad_fill"))]
    failed = 0
    for label, ok, detail in checks:
        print(f"{'ok  ' if ok else 'FAIL'} {label}" + ("" if ok else f": {detail}"))
        failed += not ok
    print(f"selftest: {'PASS' if not failed else 'FAIL'}")
    return 1 if failed else 0


def main(argv):
    if "--selftest" in argv:
        return selftest()
    explicit, only = _only.positional(argv), _only.value(argv)
    files = _only.with_explicit(source_files(_only.read_all(argv), data=False), explicit)
    for a in argv[1:]:
        if "=" in a and a.split("=")[0].endswith(".c"):
            tree, new = a.split("=", 1)
            new = str(Path(new).resolve())
            SUBST[new] = tree
            files = [f for f in files if f != tree] + [new]
    unresolved = {}
    out = run(files, [] if "--no-triage" in argv else load_triage(TRIAGE), unresolved)
    loose = [unresolved[k] for k in sorted(unresolved)]
    if explicit:
        want = _only.rels(explicit)
        out = [r for r in out if _only.listed(r["file"], want)]
        loose = [r for r in loose if _only.listed(r["file"], want)]
    out = [r for r in out if _only.keep(only, r["file"])]
    loose = [r for r in loose if _only.keep(only, r["file"])]
    for r in out:
        mark = " (triaged)" if r["why"] else ""
        print(f"{r['cls']:13} {describe(r)} ({r['avail']} bytes left) reaches {r['ext']} [{r['via']}]{mark}")
    if "--unresolved" in argv:
        for r in loose:
            bound = "no bound" if r["upper"] is None else f"at most {r['upper']}"
            print(f"unresolved    {describe(r)} ({r['avail']} bytes left) {bound}")
    for cls in ("S-count-write", "S-count-read"):
        print(f"{sum(1 for r in out if r['cls'] == cls)} finding(s) {cls} ({sum(1 for r in out if r['cls'] == cls and r['why'])} triaged)")
    print(f"{len(loose)} site(s) pass a local to a callee whose extent is not a constant there (--unresolved)")
    if "--json" in argv:
        Path(argv[argv.index("--json") + 1]).write_text(json.dumps(out, indent=1))
    return 1 if "--check" in argv and any(not r["why"] for r in out) else 0


if __name__ == "__main__":
    if "-h" in sys.argv[1:] or "--help" in sys.argv[1:]:
        print(__doc__)
        sys.exit(0)
    sys.exit(main(sys.argv))
