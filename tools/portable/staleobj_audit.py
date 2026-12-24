#!/usr/bin/env python3
"""Stale or uninitialised objects: a value the game finds in a global that retail had set to something else (r560; M-134, M-135, M-127, M-124).

M-134: retail reused the texture object of the part drawn last (`lbl_1_data_3EFA8` = the current part, written inside the draw loop of
fn_1_FCFA4, read by fn_1_FD3A8 with no test): when nothing had been drawn it was a stale pointer, on the host another object. M-135/M-127/
M-124: pools and task free lists handed back by index, a flag cleared at a retail offset, a block never freed. localinit/initview follow
LOCALS, leakpair/heapbudget count blocks per module. Nothing followed the life of a GLOBAL: when it is written, when it is read, when
what it designates is given back. Retail has three rules the host does not repeat by itself:

  1. every REL module except main_rel is read from the disc and linked again on each entry (`fn_1_A96FC`: `fn_1_451C()` re-creates
     the heaps, then `fze.<name>.rel` is loaded): its `.bss` is zeroed and its `.data` is pristine. The port links every module into
     the executable: `OSLink` clears the bss BUFFER the game gave it, "the module's own variables are already in the executable"
     (os_module.c): a module global keeps what the previous entry left unless a function of the module writes it first.
  2. the heaps are re-created at every mode switch: a pointer into a heap that main_rel or the DOL keeps is stale afterwards.
  3. a global that a loop or a branch sets and nothing resets is the last value it had, or 0 at boot: "current/last" objects.

What the audit does. Every C unit of GFZE01 (the data units are not parsed: a global is joined by name, its module is the file that
defines it, else the `lbl_<module id>_` prefix of the name) is parsed once with libclang (aarch64 = host) and every function body walked
in source order. Locations are file-scope or function-static variables, `g.member` chains and `g[]` elements by value (per-function
copies `fn__lbl_x`, `__fzgx_owner` normalised with heapbudget_audit.canon). Per function: reads (use = `ptr` deref/cast to pointer/
`ptr + offset`, `arg` passed to a call, `cond` only tested, `val`), writes (`=`: the right side is `null`, `alloc` = a call of the heap
allocators/wrappers heapbudget_audit.discover finds, `addr` = an address, `self`, `other`; compound assignment and `++` are `rmw`),
address-taken (`&g`), the conditional depth (if/else/loop/switch/&&/?:), the tests that guard the access (the condition of the
enclosing `if`/`while`/`?:`/`&&`, and `if (!g) return;` before it), the frees (`fn_1_46B4`... heapbudget_audit.FREE_SEED), the direct
calls and the functions whose address is taken (callbacks). The joins are made tree-wide in `main`.

Classes (rows keyed `class|file|fn|detail`, no line numbers; file/fn = the reader, the freeing function or the writer, detail = the object):
  S-cur    a global that holds an address (pointer type, or an integer one of whose writes is an address/allocation), whose every write
           is conditional (inside an if/loop/switch, no function sets it on every path, none writes 0 or creates it on demand with
           `if (!g) g = ...`), read through (deref, cast to a pointer, passed) in ANOTHER function with no test of it in the condition
           around: stale at the first use (0 at boot, the previous value afterwards). The M-134 witness. HIGH = written inside a loop
           and no writer reaches the reader through direct calls (the reader can run first), MED = other shapes (written only in
           branches, a writer calls the reader, the address is handed to a callee, an `arg`-only use), LOW = a name with no
           cur/last/prev hint and the weakest shape. Fixed-order contracts (an SDK `Init` that sets it, a table's init half) are
           triaged: the audit cannot see the order.
  S-uaf    use after the object was given back.
           same function: `free(G)` and later in the function (not on an exclusive branch, not after a `return`) G read as an address
             with no `G = ...` in between: HIGH. A read of G in a function the freeing function calls after the free: MED.
           free without reset: `free(G)` with no write of G after it in the function while another function reads G through: MED when
             another function TESTS G (the author expected 0 after the release: a stale non-zero value passes the test) and the free
             is not in the module's exit closure, LOW otherwise.
           cross-lifetime: a module function stores an allocation into a global that main_rel or the DOL defines (retail re-creates
             the heaps at the next switch: `fn_1_451C`) and nothing in the module writes 0 into it: HIGH when a main_rel/DOL function
             reads it as an address with no test, MED otherwise.
  S-first  a module global that retail starts fresh and the host does not (rule 1). Defined in a module other than main_rel/DOL,
           written by the module at run time, read, and NO function of the module sets it on every path before it reads it (an
           initialiser: a definite write first, `memset(&G, ...)`; the module's `_prolog` closure, the callbacks it hands out and the
           functions of the module's dispatch tables all count). HIGH = read in the init closure before any write, a lazy singleton
           `if (!G) G = make();` whose address is never reset, or a pointer set only under a condition and read through; MED = an
           address/handle set only under a condition and passed on, a counter that only moves one way and is never loaded (`pp_frame++`,
           `timer--`), a once-flag `if (!G) { ...; G = k; }` nothing clears, a latch only ever set to one non-zero constant; LOW
           (--all) = state that is also written back/reloaded/computed, whose address escapes, or whose object another view of
           the module writes or clears, and the globals whose initialiser exists but is not reached from `_prolog`/tables. Also
           S-first for a pointer defined without an initialiser that nothing in the tree writes and that is read through
           (`(never written)`, MED).

Ranks HIGH / MED / LOW; `triaged` = a HIGH/MED row listed in tools/portable/staleobj_triage.json ([{file (glob), fn? (name/list/glob),
cls?, detail? (substring), rank?, why}], `why` mandatory; a row whose rank is higher than the entry's `rank` stays visible).

  python3 tools/portable/staleobj_audit.py [FILE.c ...] [--only SUBSTR] [--all] [--list] [--regional] [--rev REV] [--jobs N]
        [--json OUT] [--md OUT] [--triage F | --no-triage] [--no-scan-cache] [--raw OUT.pkl | --from-raw IN.pkl] [--parse-only SUBSTR]

FILE/--only restrict the REPORT, never the parse (the writers and readers of a global are in other files). `--list` prints the S-first
module table (globals per module, how many have a reset in the init closure). --rev REV audits the tree of a git revision:
`--rev 6c850dd13~1 --parse-only rel/main_rel/bg_cas --only bg_cas_c.c --no-triage` reports `S-cur|src/rel/main_rel/bg_cas_c.c|fn_1_FD3A8|lbl_1_data_3EFA8` (M-134; the revision differs from HEAD only in bg_cas_c.c and a data unit, the global's other users are in that TU: `--parse-only` is enough for this witness, the full tree gives the same row plus the HEAD ones).

Not seen (the limits): calls through function pointers and tables are not edges of the call graph (only the functions a table of the
module lists are taken as callbacks of its init closure, without telling the init half from the update half); a test through a
companion flag (`if (g_valid)`); a write that is unconditional inside a function that is itself called conditionally; a loop that may
run zero times counts as a conditional write; a pointer copied into a local and freed or reset through the local; members reached
through a pointer (`p->field`: only globals by value are locations); an allocation stored through a temporary (`p = alloc(); G = p`);
heap resets (`fn_1_451C`, `OSDestroyHeap`) as an implicit free-all other than the cross-lifetime rule; views of one object under two
keys (`G.unk_4` against `G+4`: the member and the byte-offset spellings are not joined, only an enclosing key and a same-root write
are); the initial value of a REL `.data` object (the data units are not parsed, so an initialised module global that is modified is
S-first like a bss one; S-cur reads a text scan of the data units only to skip globals defined with a non-zero initialiser); a counter or
flag reloaded to a value other than its declared start (`pp_frame = 10`, `pp_timer = 119`, `pp_title_fade = 1.0f` of pilotpoint: any plain
reload counts as a reset, so they rank LOW although they start stale too); whether the port restores a module's sections on re-entry by other means than `OSLink`. r820: it does (os_module.c `reset_module_data`:
bss zeroed, .data restored from the copy of the first link, for the modules game_run.c lists as RELINKED): PORT_RELINKED below triages the HIGH/MED
S-first rows of those modules (`--no-port-reset` or `--no-triage` lists them again); the S-cur / S-uaf rows are untouched.
Cost: a cold parse of the 470 units is 8-11 minutes with 6 jobs on a loaded 8-core machine (the scan cache keeps one entry per file for
a given command line and script text); a warm run, or `--from-raw`, is a few seconds. `--parse-only SUBSTR` parses only the files whose
path holds SUBSTR (witnesses: `--rev 6c850dd13~1 --parse-only rel/main_rel/bg_cas --only bg_cas_c.c --no-triage`: 3 s).
"""
import collections
import fnmatch
import json
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
if __name__ == "__main__" and ("-h" in sys.argv[1:] or "--help" in sys.argv[1:]):
    print(__doc__)
    sys.exit(0)

sys.path.insert(0, str(HERE))


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


def _rev_reexec():
    """--rev REV: extract the revision and run this script again with the copy as the current directory."""
    rev = opt("--rev")
    if not rev or os.environ.get("STALEOBJ_REV_CHILD"):
        return
    live = Path.cwd().resolve()
    tmp = Path(tempfile.mkdtemp(prefix="staleobj_rev_")).resolve()
    subprocess.run("git archive %s include src config | tar -x -C %s" % (rev, tmp), shell=True, check=True, cwd=live)
    (tmp / "build/GFZE01").mkdir(parents=True)
    (tmp / "build/GFZE01/include").symlink_to(live / "build/GFZE01/include")
    args = []
    for i, a in enumerate(sys.argv[1:], 1):
        if a == "--rev" or sys.argv[i - 1] == "--rev":
            continue
        if sys.argv[i - 1] in ("--json", "--md", "--triage"):
            a = str((live / a).resolve())
        args.append(a)
    env = dict(os.environ, STALEOBJ_REV_CHILD="1", FZGX_SCAN_CACHE_DIR=str(tmp / ".scan_cache"))
    if "--triage" not in args and "--no-triage" not in args:
        args += ["--triage", str(HERE / "staleobj_triage.json")]
    r = subprocess.run([sys.executable, str(Path(__file__).resolve())] + args, cwd=tmp, env=env)
    sys.exit(r.returncode)


if __name__ == "__main__":
    _rev_reexec()

import _clang as C  # noqa: E402
from _clang import K, ci, scan, source_files, strip  # noqa: E402
import heapbudget_audit as HB  # noqa: E402

TK = ci.TypeKind
ROOT = C.ROOT
# r820: the modules the port's OSLink gives their start state back at every entry (launcher/game_run.c `RELINKED(...)`, platform/os/os_module.c
# `reset_module_data`: the bss range is zeroed and the `.data` range restored from the copy taken at the first link; tools/game_archive.py puts every
# `.data*`, `.bss*` and COMMON input of the objects `rel__<module>__*.o` inside the two ranges). main_rel and the boot stub `sample` (18) are linked once in
# retail too. S-first (rule 1 of the docstring) is therefore met by the platform for these modules; `--no-port-reset` lists the rows again.
PORT_RELINKED = {"customize", "option", "movie", "story", "title", "car_colchg", "sel", "movie_module", "replay", "pilotpoint", "winning",
                 "profile", "interview"}
PORT_RESET_WHY = ("the port's OSLink restores the module's .data and zeroes its .bss at every link (os_module.c reset_module_data, ranges "
                  "of game_archive.py / game_run.c RELINKED), as the REL relink does on retail; not run on the console")
RANKS = ("HIGH", "MED", "triaged", "LOW")
RANKORDER = {r: i for i, r in enumerate(RANKS)}
SEV = {"HIGH": "high", "MED": "med", "triaged": "info", "LOW": "low"}
CLASSES = ("S-cur", "S-uaf", "S-first")
sys.setrecursionlimit(20000)

PASS = {K.PAREN_EXPR, K.UNEXPOSED_EXPR}
JUMPS = {K.RETURN_STMT, K.GOTO_STMT, K.BREAK_STMT, K.CONTINUE_STMT}
LOOPS = {K.WHILE_STMT, K.FOR_STMT, K.DO_STMT}
CMP_OPS = {"EQ", "NE", "LT", "GT", "LE", "GE", "LAnd", "LOr"}
ARITH_OPS = {"Add", "Sub"}
ARRAYS = {TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.VARIABLEARRAY}
CURNAME = re.compile(r"(?i)cur|last|prev|active|now|selected|latest")
MAXACC = 4000                      # accesses kept per function (a generated table initialiser cannot flood a row)

# the allocators/free functions and their wrappers: set by main() before the pool forks (module level so that workers inherit them)
ALLOC, FREE = set(HB.ALLOC_SEED), set(HB.FREE_SEED)


def kids(c):
    return [k for k in c.get_children() if k.kind not in (K.TYPE_REF, K.UNEXPOSED_ATTR)]


def op_of(c):
    try:
        return c.binary_operator.name
    except Exception:   # noqa: BLE001
        return None


def unop(c):
    """the operator of a UNARY_OPERATOR cursor: ('*'|'&'|'!'|'-'|'~'|'+'|'++'|'--', is_postfix)"""
    toks = [t.spelling for t in c.get_tokens()]
    if not toks:
        return "?", False
    if toks[0] in ("++", "--", "*", "&", "!", "-", "~", "+"):
        return toks[0], False
    if toks[-1] in ("++", "--"):
        return toks[-1], True
    return "?", False


def is_null(e):
    e = strip(e)
    while e is not None and e.kind == K.CSTYLE_CAST_EXPR:
        ks = kids(e)
        e = strip(ks[-1]) if ks else None
    if e is None:
        return False
    if e.kind == K.INTEGER_LITERAL:
        return all(t.spelling in ("0", "0x0", "0L", "0U", "0UL") for t in e.get_tokens() if t.spelling not in ("(", ")"))
    return False


def int_const(e):
    e = strip(e)
    while e is not None and e.kind == K.CSTYLE_CAST_EXPR:
        ks = kids(e)
        e = strip(ks[-1]) if ks else None
    if e is not None and e.kind == K.INTEGER_LITERAL:
        for t in e.get_tokens():
            try:
                return int(t.spelling.rstrip("uUlL"), 0)
            except ValueError:
                continue
    return None


def ptrish_t(t):
    t = t.get_canonical()
    return t.kind == TK.POINTER or t.kind in ARRAYS


def in_src(f):
    return f is not None and (f.startswith("src/") or f.startswith("include/"))


def canon(name):
    """HB.canon plus the interior aliases: `fn__lbl_x__fzgx_offset_0` is `lbl_x`, `..._offset_4` is `lbl_x+4` (a view of the same object)"""
    m = re.match(r"^(?:.+?__)?(lbl_\w+?)__fzgx_offset_([0-9A-Fa-f]+)$", name)
    if m:
        return m.group(1) if int(m.group(2), 16) == 0 else "%s+%s" % (m.group(1), m.group(2).upper())
    return HB.canon(name)


def module_of(path):
    m = re.match(r"src/rel/([^/]+)/", path or "")
    if m:
        return m.group(1)
    if (path or "").startswith("src/dol/"):
        return "dol"
    return None


class Walker:
    """one function body, in source order"""

    def __init__(self, path, fn):
        self.path, self.fn = path, fn
        self.acc, self.frees, self.calls, self.fnaddr = [], [], [], []
        self.order = 0
        self.depth = 0
        self.loop = 0
        self.guards = [set()]
        self.nullg = [set()]
        self.branches = []           # [(if id, 'then'|'else')]
        self.blks = []               # ids of the enclosing compound statements
        self.nblk = 0
        self.nif = 0
        self.jump_idx = {}           # compound id -> index of its first direct jump statement
        self.stmt_idx = 0
        self.keyinfo = {}

    # --- locations -----------------------------------------------------------------------------------------------------------
    def gvar(self, d):
        if d is None or d.kind != K.VAR_DECL:
            return None
        sp = d.semantic_parent
        fs = sp is not None and sp.kind == K.TRANSLATION_UNIT
        if not fs and d.storage_class != ci.StorageClass.STATIC:
            return None
        if d.type.is_const_qualified():
            return None
        name = canon(d.spelling)
        loc = d.location
        df = C.rel(loc.file.name) if loc.file else self.path
        if not fs:
            return "%s.%s@%s" % (self.fn, name, re.sub(r"\W", "_", self.path))
        if d.linkage == ci.LinkageKind.INTERNAL:
            return "%s@%s" % (name, re.sub(r"\W", "_", self.path))
        return name

    def lkey(self, e):
        """the location an lvalue names, else None: a global/static, `g.m`, `g[]` (arrays by value, never through a pointer)"""
        e = strip(e)
        if e is None:
            return None
        k = e.kind
        if k == K.DECL_REF_EXPR:
            return self.gvar(e.referenced)
        if k == K.MEMBER_REF_EXPR:
            ks = kids(e)
            if not ks or ptrish_t(ks[0].type) and ks[0].type.get_canonical().kind == TK.POINTER:
                return None
            b = self.lkey(ks[0])
            return b + "." + e.spelling if b else None
        if k == K.ARRAY_SUBSCRIPT_EXPR:
            ks = kids(e)
            obj = self.run_object(ks)       # before the array test: the base has decayed to a pointer
            if obj is not None:
                return self.lkey(obj)
            if not ks or ks[0].type.get_canonical().kind not in ARRAYS:
                return None
            b = self.lkey(ks[0])
            return b + "[]" if b else None
        if k == K.UNARY_OPERATOR and unop(e)[0] == "*":
            return self.viewkey(e)
        return None

    def run_object(self, ks):
        """`object` of the host FZGX_RUN lvalue `(*(T (*)[1])&(object))[0]` (include/fzgx_run.h), else None:
        without it a store through the macro was recorded as a read and the object reported `never written`"""
        if len(ks) != 2:
            return None
        o = strip(ks[0])        # macro expansions have no tokens (unop gives "?"): the types tell `*` from `&`
        if o is None or o.kind != K.UNARY_OPERATOR or len(kids(o)) != 1:
            return None
        c = strip(kids(o)[0])
        if c is None or c.kind != K.CSTYLE_CAST_EXPR or not kids(c):
            return None
        t = c.type.get_canonical().get_pointee().get_canonical()
        if t.kind != TK.CONSTANTARRAY or t.element_count != 1:     # one element: the index can only be 0
            return None
        a = strip(kids(c)[-1])
        if a is None or a.kind != K.UNARY_OPERATOR or len(kids(a)) != 1:
            return None
        obj = kids(a)[0]
        at = a.type.get_canonical()
        if at.kind != TK.POINTER or at.get_pointee().get_canonical() != obj.type.get_canonical():
            return None
        return obj

    def viewkey(self, e):
        """`*(T *)(arr + 0x20)` over a file-scope array (the `OWNER__fzgx_owner` byte views of the objects the port links one by one):
        the location `arr+20`; `*(T *)arr` is `arr`"""
        ks = kids(e)
        o, off = ks[0] if ks else None, 0
        for _ in range(8):
            o = strip(o)
            if o is None:
                return None
            if o.kind == K.CSTYLE_CAST_EXPR:
                cs = kids(o)
                o = cs[-1] if cs else None
                continue
            if o.kind == K.BINARY_OPERATOR and op_of(o) == "Add":
                cs = kids(o)
                c = int_const(cs[1]) if len(cs) == 2 else None
                if c is None:
                    return None
                off += c
                o = cs[0]
                continue
            break
        if o is not None and o.kind == K.DECL_REF_EXPR and o.type.get_canonical().kind in ARRAYS:
            b = self.gvar(o.referenced)
            if b:
                return b if off == 0 else "%s+%X" % (b, off)
        return None

    def nulltests(self, n):
        """locations an `if` condition tests against zero: `!g`, `g == 0`, `g == NULL` (the guard of a create-on-demand write)"""
        out = set()
        if n is None:
            return out
        for x in [n] + list(n.walk_preorder()):
            if x.kind == K.UNARY_OPERATOR and unop(x)[0] == "!":
                ks = kids(x)
                k = self.lkey(ks[0]) if ks else None
                if k:
                    out.add(k)
            elif x.kind == K.BINARY_OPERATOR and op_of(x) == "EQ":
                ks = kids(x)
                if len(ks) == 2:
                    for a, b in ((ks[0], ks[1]), (ks[1], ks[0])):
                        k = self.lkey(a)
                        if k and is_null(b):
                            out.add(k)
        if n.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR):
            pass
        return out

    def mentioned(self, n):
        out = set()
        if n is None:
            return out
        for x in [n] + list(n.walk_preorder()):
            if x.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR):
                k = self.lkey(x)
                if k:
                    out.add(k)
        return out

    def root(self, e):
        """(location, offset text) of an address expression `g`, `(T *)(g + off)`, `&g.m`: the global a pointer is taken from"""
        for _ in range(12):
            e = strip(e)
            if e is None:
                return None
            k = e.kind
            if k == K.CSTYLE_CAST_EXPR:
                ks = kids(e)
                e = ks[-1] if ks else None
                continue
            if k == K.BINARY_OPERATOR and op_of(e) in ARITH_OPS:
                ks = kids(e)
                e = ks[0] if ks else None
                continue
            if k == K.UNARY_OPERATOR and unop(e)[0] == "&":
                ks = kids(e)
                e = ks[0] if ks else None
                continue
            return self.lkey(e)
        return None

    # --- events --------------------------------------------------------------------------------------------------------------
    def note(self, key, e):
        if key not in self.keyinfo:
            t = e.type.get_canonical()
            self.keyinfo[key] = (t.kind.name, t.get_size() if t.kind != TK.INVALID else 0, ptrish_t(t))

    def guarded(self, key):
        return any(key in g for g in self.guards)

    def event(self, key, kind, e, use="", rhs="", lazy=False):
        if len(self.acc) >= MAXACC:
            return
        self.order += 1
        self.note(key, e)
        loc = e.location
        self.acc.append((key, kind, use, self.depth, 1 if self.loop else 0, 1 if self.guarded(key) else 0, self.order,
                         loc.line if loc else 0, rhs, 1 if lazy else 0, tuple(self.branches), tuple(self.blks)))

    def rhs_kind(self, e, key):
        if is_null(e):
            return "null"
        u = strip(e)
        for _ in range(8):
            if u is None:
                break
            if u.kind == K.CSTYLE_CAST_EXPR:
                ks = kids(u)
                u = strip(ks[-1]) if ks else None
                continue
            break
        if u is not None and u.kind == K.CALL_EXPR and (u.spelling in ALLOC):
            return "alloc"
        if u is not None and (u.kind in (K.INTEGER_LITERAL, K.CHARACTER_LITERAL)
                              or u.kind == K.DECL_REF_EXPR and u.referenced is not None and u.referenced.kind == K.ENUM_CONSTANT_DECL
                              or u.kind == K.UNARY_OPERATOR and unop(u)[0] == "-" and kids(u) and strip(kids(u)[0]).kind == K.INTEGER_LITERAL):
            return "const=" + "".join(t.spelling for t in u.get_tokens())[:12]   # a non-zero constant (zero is `null`)
        for x in [e] + list(e.walk_preorder()):
            if x.kind == K.DECL_REF_EXPR and x.referenced is not None and x.referenced.kind == K.VAR_DECL and self.lkey(x) == key:
                return "self"
        # an address: the value itself is one (`&x`, `p + k`, a call returning a pointer, a cast of a pointer), not a value computed from
        # something that merely contains an `&`
        u = strip(e)
        for _ in range(8):
            if u is None:
                break
            if u.kind == K.CSTYLE_CAST_EXPR:
                ks = kids(u)
                if ks and (ptrish_t(ks[-1].type) or ks[-1].type.get_canonical().kind in (TK.FUNCTIONPROTO, TK.FUNCTIONNOPROTO)):
                    return "addr"
                u = strip(ks[-1]) if ks else None
                continue
            if u.kind == K.BINARY_OPERATOR and op_of(u) in ARITH_OPS:
                ks = kids(u)
                if ks and ptrish_t(ks[0].type):
                    return "addr"
                u = strip(ks[0]) if ks else None
                continue
            break
        if u is not None and u.kind == K.UNARY_OPERATOR and unop(u)[0] == "&":
            return "addr"
        if u is not None and u.kind == K.CALL_EXPR and ptrish_t(u.type):
            return "addr"
        if ptrish_t(e.type):
            return "addr"
        return "other"

    # --- expressions ---------------------------------------------------------------------------------------------------------
    def expr(self, n, use="val"):
        if n is None:
            return
        k = n.kind
        if k in PASS:
            ks = kids(n)
            if len(ks) == 1:
                self.expr(ks[0], use)
                return
        if k == K.CSTYLE_CAST_EXPR:
            ks = kids(n)
            if ks:
                self.expr(ks[-1], "ptr" if ptrish_t(n.type) else use)
            return
        key = self.lkey(n)
        if key:
            if use == "arg" and n.type.get_canonical().kind in ARRAYS:
                self.event(key, "a", n)           # an array handed to a call: its address escapes
            else:
                self.event(key, "r", n, use=use)
            if k == K.ARRAY_SUBSCRIPT_EXPR:
                ks = kids(n)
                if len(ks) > 1:
                    self.expr(ks[1], "val")
            return
        if k == K.UNARY_OPERATOR:
            op, _post = unop(n)
            ks = kids(n)
            if not ks:
                return
            c = ks[0]
            if op == "*":
                self.expr(c, "ptr")
            elif op == "&":
                ck = self.lkey(c)
                if ck:
                    self.event(ck, "a", c)
                else:
                    self.expr(c, "val" if c.kind != K.UNARY_OPERATOR else "ptr")
            elif op == "!":
                self.expr(c, "cond")
            elif op in ("++", "--"):
                ck = self.lkey(c)
                if ck:
                    self.event(ck, "rmw", c, rhs="self+" if op == "++" else "self-")
                else:
                    self.expr(c, "val")
            else:
                self.expr(c, "val")
            return
        if k == K.MEMBER_REF_EXPR:
            ks = kids(n)
            if ks:
                self.expr(ks[0], "ptr" if ks[0].type.get_canonical().kind == TK.POINTER else "val")
            return
        if k == K.ARRAY_SUBSCRIPT_EXPR:
            ks = kids(n)
            if ks:
                self.expr(ks[0], "ptr" if ks[0].type.get_canonical().kind == TK.POINTER else "val")
                if len(ks) > 1:
                    self.expr(ks[1], "val")
            return
        if k == K.BINARY_OPERATOR:
            op = op_of(n)
            ks = kids(n)
            if len(ks) != 2:
                for c in ks:
                    self.expr(c, "val")
                return
            if op == "Assign":
                lk = self.lkey(ks[0])
                self.expr(ks[1], "val")
                if lk:
                    rk = self.rhs_kind(ks[1], lk)
                    lazy = any(lk in g for g in self.nullg)
                    self.event(lk, "w", ks[0], rhs=rk, lazy=lazy)
                else:
                    self.expr(ks[0], "val")
                return
            if op in ("LAnd", "LOr"):
                self.expr(ks[0], "cond")
                self.guards.append(self.mentioned(ks[0]))
                self.depth += 1
                self.expr(ks[1], "cond")
                self.depth -= 1
                self.guards.pop()
                return
            if op in CMP_OPS:
                self.expr(ks[0], "cond")
                self.expr(ks[1], "cond")
                return
            if op in ARITH_OPS:
                self.expr(ks[0], use)
                self.expr(ks[1], "val")
                return
            if op == "Comma":
                self.expr(ks[0], "val")
                self.expr(ks[1], use)
                return
            for c in ks:
                self.expr(c, "val")
            return
        if k == K.COMPOUND_ASSIGNMENT_OPERATOR:
            ks = kids(n)
            if len(ks) == 2:
                self.expr(ks[1], "val")
                lk = self.lkey(ks[0])
                if lk:
                    toks = [t.spelling for t in n.get_tokens()]
                    d = "+" if "+=" in toks else "-" if "-=" in toks else ""
                    self.event(lk, "rmw", ks[0], rhs="self" + d)
                else:
                    self.expr(ks[0], "val")
            return
        if k == K.CONDITIONAL_OPERATOR:
            ks = kids(n)
            if len(ks) == 3:
                self.expr(ks[0], "cond")
                self.guards.append(self.mentioned(ks[0]))
                self.depth += 1
                self.expr(ks[1], use)
                self.expr(ks[2], use)
                self.depth -= 1
                self.guards.pop()
            return
        if k == K.CALL_EXPR:
            ks = kids(n)
            name = n.spelling
            args = ks[1:] if ks and ks[0].kind in (K.DECL_REF_EXPR, K.UNEXPOSED_EXPR, K.MEMBER_REF_EXPR, K.PAREN_EXPR) else ks
            if ks:
                callee = strip(ks[0])
                if callee is not None and callee.kind == K.DECL_REF_EXPR and callee.referenced is not None \
                        and callee.referenced.kind == K.FUNCTION_DECL:
                    name = callee.referenced.spelling
                    self.calls.append((name, self.order + 1))
                else:
                    self.expr(ks[0], "ptr")
                    args = ks[1:]
            for a in args:
                self.expr(a, "arg")
            if name in FREE:
                pi = HB.FREE_SEED.get(name, 1)
                if name not in HB.FREE_SEED:
                    pi = FREE_IDX.get(name, 1)
                if len(args) > pi:
                    rk = self.root(args[pi])
                    if rk:
                        self.order += 1
                        self.frees.append((name, rk, self.order, n.location.line, tuple(self.branches), tuple(self.blks),
                                           self.stmt_idx, self.blks[-1] if self.blks else -1))
            return
        if k == K.DECL_REF_EXPR:
            d = n.referenced
            if d is not None and d.kind == K.FUNCTION_DECL:
                self.fnaddr.append(d.spelling)
            return
        if k == K.VAR_DECL:
            for c in kids(n):
                self.expr(c, "val")
            return
        for c in kids(n):
            self.expr(c, "val")

    # --- statements ----------------------------------------------------------------------------------------------------------
    def stmt(self, n):
        k = n.kind
        if k == K.COMPOUND_STMT:
            self.blk(n)
        elif k == K.IF_STMT:
            ks = kids(n)
            if not ks:
                return
            self.expr(ks[0], "cond")
            g = self.mentioned(ks[0])
            self.nif += 1
            iid = self.nif
            self.guards.append(g)
            self.nullg.append(self.nulltests(ks[0]))
            for side, c in zip(("then", "else"), ks[1:3]):
                self.branches.append((iid, side))
                self.stmt(c)
                self.branches.pop()
            self.nullg.pop()
            self.guards.pop()
        elif k in LOOPS:
            self.loop += 1
            ks = kids(n)
            if k == K.FOR_STMT and ks:
                init, rest = self.for_init(n, ks)
                for c in init:
                    self.expr(c, "val") if c.kind not in (K.DECL_STMT,) else self.stmt(c)
                g = set()
                for c in rest[:-1]:
                    g |= self.mentioned(c)
                self.depth += 1
                self.guards.append(g)
                for c in rest[:-1]:
                    self.expr(c, "cond")
                self.stmt(rest[-1]) if rest else None
                self.guards.pop()
                self.depth -= 1
            else:
                g = set()
                for c in ks[:-1] if k == K.WHILE_STMT else ks[1:]:
                    g |= self.mentioned(c)
                self.depth += 1
                self.guards.append(g)
                for c in ks:
                    if c.kind in (K.COMPOUND_STMT, K.IF_STMT) or "STMT" in c.kind.name:
                        self.stmt(c)
                    else:
                        self.expr(c, "cond")
                self.guards.pop()
                self.depth -= 1
            self.loop -= 1
        elif k == K.SWITCH_STMT:
            ks = kids(n)
            if ks:
                self.expr(ks[0], "cond")
                self.depth += 1
                for c in ks[1:]:
                    self.stmt(c)
                self.depth -= 1
        elif k in (K.CASE_STMT, K.DEFAULT_STMT):
            ks = kids(n)
            for c in ks:
                self.stmt(c)
        elif k in (K.LABEL_STMT,):
            for c in kids(n):
                self.stmt(c)
        elif k == K.DECL_STMT:
            for c in kids(n):
                if c.kind == K.VAR_DECL:
                    for x in kids(c):
                        self.expr(x, "val")
        elif k == K.RETURN_STMT:
            for c in kids(n):
                self.expr(c, "val")
        elif k in JUMPS:
            pass
        elif "STMT" in k.name and k not in (K.NULL_STMT,):
            for c in kids(n):
                self.stmt(c)
        elif k != K.NULL_STMT:
            self.expr(n, "val")

    def for_init(self, n, ks):
        """(init children, the rest: cond, inc, body) of a for statement, by the first `;` of its header"""
        semi = None
        depth = 0
        for t in n.get_tokens():
            if t.spelling == "(":
                depth += 1
            elif t.spelling == ")":
                depth -= 1
            elif t.spelling == ";" and depth == 1:
                semi = t.extent.start.offset
                break
        if semi is None:
            return [], ks
        init = [c for c in ks[:-1] if c.extent.end.offset <= semi]
        return init, ks[len(init):]

    def blk(self, n):
        self.nblk += 1
        bid = self.nblk
        self.blks.append(bid)
        pushed = 0
        for i, c in enumerate(kids(n)):
            self.stmt_idx = i
            if c.kind in JUMPS and bid not in self.jump_idx:
                self.jump_idx[bid] = i
            self.stmt(c)
            self.stmt_idx = i
            if c.kind == K.IF_STMT:
                ks = kids(c)
                if len(ks) >= 2 and (len(ks) == 2 and self.exits(ks[1])) or len(ks) >= 2 and self.writes_in(ks[1], self.mentioned(ks[0])):
                    # `if (!g) return;` / `if (!g) g = make();`: g is established for what follows in this block
                    self.guards.append(self.mentioned(ks[0]))
                    pushed += 1
        for _ in range(pushed):
            self.guards.pop()
        self.blks.pop()

    def exits(self, n):
        return any(x.kind in JUMPS for x in [n] + list(n.walk_preorder()))

    def writes_in(self, n, keys):
        if not keys:
            return False
        for x in [n] + list(n.walk_preorder()):
            if x.kind == K.BINARY_OPERATOR and op_of(x) == "Assign":
                ks = kids(x)
                if ks and self.lkey(ks[0]) in keys:
                    return True
        return False


FREE_IDX = {}


def per_file(tu, path):
    errors = sum(1 for d in tu.diagnostics if d.severity >= ci.Diagnostic.Error)
    res = dict(errors=errors, funcs=[], defs={}, tabfn=[])
    rp = C.rel(path) or path
    for top in tu.cursor.get_children():
        loc = top.location
        f = C.rel(loc.file.name) if loc.file else None
        if not in_src(f):
            continue
        if top.kind == K.VAR_DECL and (top.is_definition() or top.storage_class != ci.StorageClass.EXTERN) and f.startswith("src/"):
            for x in top.walk_preorder():           # function tables: `{"name", init, update, exit}` (what a module's dispatcher calls)
                if x.kind == K.DECL_REF_EXPR and x.referenced is not None and x.referenced.kind == K.FUNCTION_DECL:
                    res["tabfn"].append((f, x.referenced.spelling))
            if not top.type.is_const_qualified():
                res["defs"][canon(top.spelling)] = (f, any(t.spelling == "=" for t in top.get_tokens()))
        if top.kind != K.FUNCTION_DECL or not top.is_definition():
            continue
        if f.startswith("include/") and C.generated_header(f):
            continue
        if "fzgx_" in top.spelling:
            continue                    # layout scaffolding of the build (never run), not game code
        w = Walker(f, top.spelling)
        try:
            body = [c for c in kids(top) if c.kind == K.COMPOUND_STMT]
            for b in body:
                w.stmt(b)
        except Exception as e:  # noqa: BLE001 - one odd construct must not drop the file
            res["errors"] += 1
            res.setdefault("exc", []).append("%s: %r" % (top.spelling, e))
        jmp = dict(w.jump_idx)
        res["funcs"].append(dict(name=top.spelling, file=f, line=loc.line, acc=w.acc, frees=w.frees, calls=w.calls,
                                 fnaddr=sorted(set(w.fnaddr)), jump=jmp, keyinfo=w.keyinfo, tu=rp))
    return res


def load_triage(path):
    p = Path(path)
    if not p.exists():
        return []
    out = json.loads(p.read_text())
    for r in out:
        if not r.get("why"):
            raise SystemExit("staleobj_triage: every entry needs a `why`: %r" % (r,))
    return out


A_KEY, A_KIND, A_USE, A_DEPTH, A_LOOP, A_GUARD, A_ORDER, A_LINE, A_RHS, A_LAZY, A_BR, A_BLK = range(12)


class Tree:
    """the joined facts of every parsed file"""

    def __init__(self, results):
        self.funcs, self.defs, self.tabfn = [], {}, set()
        for r in results:
            self.funcs += r["funcs"]
            self.tabfn |= set(r["tabfn"])
            for k, v in r["defs"].items():
                self.defs.setdefault(k, v)
        self.by_name = collections.defaultdict(list)
        for f in self.funcs:
            f["mod"] = module_of(f["file"])
            f["id"] = (f["file"], f["name"])
            self.by_name[f["name"]].append(f)
        ids = collections.defaultdict(collections.Counter)
        for f in self.funcs:
            m = re.match(r"fn_(\d+)_", f["name"])
            if m and f["mod"]:
                ids[f["mod"]][m.group(1)] += 1
        self.modid = {}
        for mod, c in ids.items():
            self.modid.setdefault(c.most_common(1)[0][0], mod)
        self.modid.setdefault("1", "main_rel")
        self.acc = collections.defaultdict(list)       # key -> [(func, acc)]
        self.info = {}
        for f in self.funcs:
            for a in f["acc"]:
                self.acc[a[0]].append((f, a))
            for k, v in f["keyinfo"].items():
                self.info.setdefault(k, v)
        self.byroot = collections.defaultdict(set)      # root object -> its location keys (views, members, elements)
        for k in self.acc:
            self.byroot[re.split(r"[.\[+]", k)[0]].add(k)
        self._reach = {}
        self._callees = {}

    def fkeys(self, f):
        """{key: [accesses in source order]} of one function"""
        d = f.get("_fk")
        if d is None:
            d = collections.defaultdict(list)
            for a in f["acc"]:
                d[a[A_KEY]].append(a)
            f["_fk"] = d
        return d

    def definite(self, f, key):
        """True when f writes `key` on every path (not under a loop/switch/&&/?:, both arms of an if/else count)"""
        t = {a[A_BR] for a in self.fkeys(f).get(key, []) if a[A_KIND] in ("w", "rmw") and a[A_DEPTH] == 0 and not a[A_RHS].startswith("self")}
        changed = True
        while changed and () not in t:
            changed = False
            for br in list(t):
                if br and br[-1][1] == "then" and br[:-1] + ((br[-1][0], "else"),) in t and br[:-1] not in t:
                    t.add(br[:-1])
                    changed = True
        return () in t

    def initialiser(self, f, key):
        """f writes `key` on every path before it reads it, or clears the whole object it belongs to (`memset(&obj, ...)`,
        a call that takes `&obj` unconditionally)"""
        al = self.fkeys(f)
        for k in [key] + parents(key):
            accs = al.get(k)
            if not accs:
                continue
            if any(a[A_KIND] == "a" and a[A_DEPTH] == 0 and not a[A_BR] and not any(
                    b[A_KIND] == "r" and b[A_ORDER] < a[A_ORDER] for b in accs if k == key) for a in accs):
                return True
            if self.definite(f, k):
                first_w = min(a[A_ORDER] for a in accs if a[A_KIND] in ("w", "rmw") and a[A_DEPTH] == 0 and not a[A_RHS].startswith("self"))
                if k != key or not any(a[A_KIND] == "r" and a[A_ORDER] < first_w for a in accs):
                    return True
        return False

    def callees(self, f):
        c = self._callees.get(f["id"])
        if c is None:
            c = []
            for name, order in f["calls"]:
                cand = self.by_name.get(name, [])
                same = [g for g in cand if g["mod"] == f["mod"]]
                c += [g["id"] for g in (same or cand)]
            self._callees[f["id"]] = c = sorted(set(c))
        return c

    def reach(self, f):
        """ids of the functions reachable through direct calls (not f itself unless it recurses)"""
        r = self._reach.get(f["id"])
        if r is None:
            seen, todo = set(), list(self.callees(f))
            idx = self.idx()
            while todo and len(seen) < 6000:
                i = todo.pop()
                if i in seen:
                    continue
                seen.add(i)
                g = idx.get(i)
                if g is not None:
                    todo += self.callees(g)
            self._reach[f["id"]] = r = seen
        return r

    def idx(self):
        if not hasattr(self, "_idx"):
            self._idx = {f["id"]: f for f in self.funcs}
        return self._idx

    def module_of_key(self, key):
        if "@" in key:
            return self.acc[key][0][0]["mod"] if self.acc.get(key) else None
        root = re.split(r"[.\[+]", key)[0]
        d = self.defs.get(root)
        if d:
            return module_of(d[0])
        m = re.match(r"lbl_(\d+)_", root)
        if m:
            return self.modid.get(m.group(1))
        return None

    def closure(self, mod):
        """(init closure, callbacks) of a module: `_prolog` and the module's direct calls; the functions whose address those take, and theirs"""
        roots = [f for f in self.funcs if f["mod"] == mod and f["name"] == "_prolog"]
        direct, todo = {}, list(roots)
        idx = self.idx()
        while todo:
            f = todo.pop()
            if f["id"] in direct:
                continue
            direct[f["id"]] = f
            todo += [idx[i] for i in self.callees(f) if i in idx and idx[i]["mod"] == mod]
        cb, todo = {}, []
        for f in list(direct.values()):
            for n in f["fnaddr"]:
                todo += [g for g in self.by_name.get(n, []) if g["mod"] == mod]
        for tf, n in self.tabfn:                      # the functions of a module's dispatch tables
            if module_of(tf) == mod:
                todo += [g for g in self.by_name.get(n, []) if g["mod"] == mod]
        while todo:
            f = todo.pop()
            if f["id"] in cb or f["id"] in direct:
                continue
            cb[f["id"]] = f
            todo += [idx[i] for i in self.callees(f) if i in idx and idx[i]["mod"] == mod]
            for n in f["fnaddr"]:
                todo += [g for g in self.by_name.get(n, []) if g["mod"] == mod]
        return direct, cb


TYPE_WORDS = {"void", "u8", "u16", "u32", "u64", "s8", "s16", "s32", "s64", "f32", "f64", "uptr", "sptr", "char", "int", "short", "long", "unsigned",
              "signed", "const", "volatile", "struct", "float", "double", "union", "enum", "size_t"}
_texts = {}


def init_nonzero(name):
    """True when a file-scope definition of `name` (any src .c, the data units included) carries an initialiser with a non-zero value or a
    symbol: the object is not 0 at boot, so a reader that runs before its writers does not see NULL (the data units are not parsed)"""
    if not _texts:
        for p in sorted((ROOT / "src").rglob("*.c")):
            try:
                _texts[str(p.relative_to(ROOT))] = p.read_text(errors="replace")
            except OSError:
                pass
    rx = re.compile(r"(?m)^(?![ \t])[^\n#;{}]*?\b%s\b(?:\s*\[[^\]]*\])*\s*(?:__attribute__\s*\(\([^;{}=]*?\)\)\s*)?=\s*([^;]*);" % re.escape(name))
    for t in _texts.values():
        if name not in t:
            continue
        for m in rx.finditer(t):
            body = re.sub(r"/\*.*?\*/|//[^\n]*", " ", m.group(1), flags=re.S)
            for tok in re.findall(r"(?<![\w.])(?:0[xX][0-9a-fA-F]+|\d+\.?\d*(?:[eE][-+]?\d+)?)[uUlLfF]*|[A-Za-z_]\w*", body):
                if re.match(r"[A-Za-z_]", tok):
                    if tok not in TYPE_WORDS:
                        return True
                else:
                    num = tok.rstrip("uUlL") if tok[:2] in ("0x", "0X") else tok.rstrip("uUlLfF")
                    try:
                        if float(int(num, 16) if num[:2] in ("0x", "0X") else num) != 0:
                            return True
                    except ValueError:
                        return True
    return False


def exclusive(br1, br2):
    """two sets of enclosing branches that cannot both run: the same `if` taken on different sides"""
    d1 = dict(br1)
    return any(i in d1 and d1[i] != s for i, s in br2)


def short(key):
    return re.sub(r"@[A-Za-z0-9_]+", "", key)


def parents(key):
    """the enclosing locations of a member/element key: `g.a.b` -> `g.a`, `g`"""
    out = []
    while True:
        m = re.search(r"(\.[A-Za-z_]\w*|\[\]|\+[0-9A-F]+)$", key)
        if not m:
            return out
        key = key[:m.start()]
        out.append(key)


def evaluate(tree, args):
    rows = {}

    def row(cls, rank, f, line, detail, msg):
        key = "%s|%s|%s|%s" % (cls, f["file"], f["name"], detail)
        r = rows.get(key)
        if r is None:
            rows[key] = dict(cls=cls, rank=rank, file=f["file"], line=line, fn=f["name"], detail=detail, msg=msg, key=key, count=1)
        else:
            r["count"] += 1
            if RANKORDER[rank] < RANKORDER[r["rank"]]:
                r.update(rank=rank, msg=msg, line=line)

    persistent = {"main_rel", "dol", None}
    idx = tree.idx()
    # ---- S-cur -----------------------------------------------------------------------------------------------------------
    for key, accs in tree.acc.items():
        writes = [(f, a) for f, a in accs if a[A_KIND] in ("w", "rmw")]
        if not writes:
            continue
        kind, size, ptr = tree.info.get(key, ("", 0, False))
        addrish = kind == "POINTER" or any(a[A_RHS] in ("addr", "alloc") for f, a in writes)
        if not addrish or any(a[A_RHS] == "null" for f, a in writes):
            continue
        wfuncs = {f["id"]: f for f, a in writes}
        if any(tree.definite(f, key) for f in wfuncs.values()) or all(a[A_LAZY] for f, a in writes):
            continue                       # set on every path of a function, or created on demand (`if (!g) g = make();`)
        if init_nonzero(re.split(r"[.\[+@]", key)[0]):
            continue                       # defined with a non-zero initialiser (a default callback, a table): not 0 at boot
        taken = any(a[A_KIND] == "a" for f, a in accs)
        inloop = any(a[A_LOOP] for f, a in writes)
        wreach = set()
        for f in wfuncs.values():
            wreach |= tree.reach(f)
        seen = {}
        for f, a in accs:
            if a[A_KIND] != "r" or a[A_USE] not in ("ptr", "arg") or a[A_GUARD] or f["id"] in wfuncs:
                continue
            cur = seen.get(f["id"])
            if cur is None or (a[A_USE] == "ptr" and cur[1][A_USE] != "ptr"):
                seen[f["id"]] = (f, a)
        for fid, (f, a) in seen.items():
            via = fid in wreach
            rank = "HIGH" if inloop and a[A_USE] == "ptr" and not via else "MED"
            if via or taken or kind != "POINTER" and a[A_USE] == "arg":
                rank = "MED" if rank == "HIGH" else "LOW"
            if CURNAME.search(short(key)) and rank == "LOW":
                rank = "MED"
            wn = ", ".join(sorted({w["name"] for w in wfuncs.values()})[:3])
            row("S-cur", rank, f, a[A_LINE], short(key),
                "`%s` is set only under a condition (%s: %s%s) and never reset to 0; `%s` uses it as an address with no test of it%s%s"
                % (short(key), wn, ", ".join(sorted({a2[A_RHS] for _f, a2 in writes})), ", in a loop" if inloop else "",
                   f["name"], " (a writer calls it: the write can be skipped)" if via else " (nothing it runs after sets it)",
                   " [its address is taken elsewhere]" if taken else ""))
    # ---- S-uaf -----------------------------------------------------------------------------------------------------------
    exits = {}

    def exit_closure(mod):
        if mod not in exits:
            roots = [f for f in tree.funcs if f["mod"] == mod and f["name"] == "_epilog"]
            seen, todo = {}, list(roots)
            while todo:
                f = todo.pop()
                if f["id"] in seen:
                    continue
                seen[f["id"]] = f
                todo += [idx[i] for i in tree.callees(f) if i in idx and idx[i]["mod"] == mod]
            exits[mod] = seen
        return exits[mod]

    for f in tree.funcs:
        for callee, key, order, line, br, blks, sidx, blk in f["frees"]:
            kacc = [a for a in f["acc"] if a[A_KEY] == key]
            w_after = [a[A_ORDER] for a in kacc if a[A_KIND] in ("w", "rmw") and a[A_ORDER] > order]
            reset = min(w_after) if w_after else None
            term = blk in f["jump"] and f["jump"][blk] > sidx
            same = []
            for a in kacc:
                if a[A_KIND] != "r" or a[A_USE] == "cond" or a[A_ORDER] <= order or (reset is not None and a[A_ORDER] > reset):
                    continue
                if exclusive(br, a[A_BR]) or (term and blk not in a[A_BLK]):
                    continue
                same.append(a)
            if same:
                row("S-uaf", "HIGH", f, same[0][A_LINE], short(key),
                    "`%s(%s)` at line %d, then `%s` is read again in this function with no `%s = ...` in between"
                    % (callee, short(key), line, short(key), short(key)))
                continue
            if reset is not None:
                continue
            later = [n for n, o in f["calls"] if o > order]
            lr = set()
            for n in later:
                for g in tree.by_name.get(n, []):
                    lr.add(g["id"])
                    lr |= tree.reach(g)
            hit = None
            for g2, a in tree.acc.get(key, []):
                if g2["id"] in lr and g2["id"] != f["id"] and a[A_KIND] == "r" and a[A_USE] in ("ptr", "arg") and not a[A_GUARD]:
                    hit = (g2, a)
                    break
            if hit:
                row("S-uaf", "MED", f, line, short(key), "`%s(%s)` and no reset; `%s`, called after the free, reads it as an address (line %d)"
                    % (callee, short(key), hit[0]["name"], hit[1][A_LINE]))
                continue
            readers = [(g2, a) for g2, a in tree.acc.get(key, []) if g2["id"] != f["id"] and a[A_KIND] == "r" and a[A_USE] in ("ptr", "arg")]
            if readers:
                inexit = f["id"] in exit_closure(f["mod"])
                bare = [x for x in readers if not x[1][A_GUARD]]
                tested = any(a[A_KIND] == "r" and a[A_USE] == "cond" and g2["id"] != f["id"] for g2, a in tree.acc.get(key, []))
                # a test of the pointer elsewhere means the author expects 0 after the release: a stale non-zero value passes it
                rank = "MED" if tested and not inexit else "LOW"
                row("S-uaf", rank, f, line, short(key),
                    "`%s(%s)` is never followed by `%s = 0` here%s; read as an address by %s (%s)"
                    % (callee, short(key), short(key), " (in the exit closure of the module: nothing of it runs afterwards, the host keeps the pointer for the next entry)"
                       if inexit else " (tested elsewhere: a 0 was expected)" if tested else "", ", ".join(sorted({g2["name"] for g2, a in readers})[:3]),
                       "%d without a test of it" % len(bare) if bare else "all behind a test that a stale non-zero value passes"))
    for key, accs in tree.acc.items():
        dm = tree.module_of_key(key)
        if dm not in persistent or dm is None:
            continue
        for f, a in accs:
            if a[A_KIND] != "w" or a[A_RHS] != "alloc" or f["mod"] in persistent:
                continue
            nulls = [1 for f2, a2 in accs if a2[A_KIND] == "w" and a2[A_RHS] == "null" and f2["mod"] == f["mod"]]
            if nulls:
                continue
            bare = [(g2, a2) for g2, a2 in accs if g2["mod"] in persistent and a2[A_KIND] == "r" and a2[A_USE] in ("ptr", "arg") and not a2[A_GUARD]]
            row("S-uaf", "HIGH" if bare else "MED", f, a[A_LINE], short(key),
                "module `%s` stores an allocation into `%s` (defined in %s, which survives the module: the heaps are re-created at the next "
                "switch) and nothing resets it; %s" % (f["mod"], short(key), dm or "?", "%d unguarded address use(s) in %s"
                % (len(bare), ", ".join(sorted({g2["name"] for g2, a2 in bare})[:3])) if bare else "every use tests it"))
    # ---- S-first ---------------------------------------------------------------------------------------------------------
    table = collections.defaultdict(lambda: collections.Counter())
    mods = sorted({f["mod"] for f in tree.funcs if f["mod"] and f["mod"] not in ("main_rel", "dol")})
    closures = {m: tree.closure(m) for m in mods}
    for key, accs in tree.acc.items():
        mod = tree.module_of_key(key)
        if mod in persistent or mod not in closures:
            continue
        kind, size, ptr = tree.info.get(key, ("", 0, False))
        writes = [(f, a) for f, a in accs if a[A_KIND] in ("w", "rmw") and f["mod"] == mod]
        reads = [(f, a) for f, a in accs if a[A_KIND] == "r"]
        if not writes or not reads:
            continue
        direct, cb = closures[mod]
        table[mod]["written+read"] += 1
        inits = {}
        for f in {f["id"]: f for f, a in accs if f["mod"] == mod}.values():
            if tree.initialiser(f, key):
                inits[f["id"]] = f
        readfirst = None
        for fid in direct:
            al = tree.fkeys(idx[fid]).get(key)
            if al and al[0][A_KIND] == "r" and not tree.initialiser(idx[fid], key):
                readfirst = (idx[fid], al[0])
                break
        addr = kind == "POINTER" or any(a[A_RHS] in ("addr", "alloc") for f, a in writes)
        lazy = [(f, a) for f, a in writes if a[A_LAZY]]
        rmw = [(f, a) for f, a in writes if a[A_KIND] == "rmw" or a[A_RHS].startswith("self")]
        used = [(f, a) for f, a in reads if a[A_USE] in ("ptr", "arg")]
        f0, a0 = writes[0]
        if inits and not readfirst:
            table[mod]["initialised"] += 1
            if all(fid not in direct and fid not in cb for fid in inits):
                # an initialiser exists but `_prolog` does not reach it through calls or handed-out callbacks (a table, a library callback)
                table[mod]["LOW"] += 1
                row("S-first", "LOW", list(inits.values())[0], list(tree.fkeys(list(inits.values())[0])[key])[0][A_LINE], short(key),
                    "`%s` (module %s) has a writer that sets it on every path (%s) but `_prolog` does not reach it (table, library callback): "
                    "check it runs on each entry" % (short(key), mod, ", ".join(sorted(f["name"] for f in inits.values())[:3])))
            else:
                table[mod]["reset"] += 1
            continue
        taken = any(a[A_KIND] == "a" for f, a in accs)            # `&G` handed to a callee: it may reset it
        parent_w = any(a2[A_KIND] in ("w", "a") and f2["mod"] == mod for p in parents(key) for f2, a2 in tree.acc.get(p, []))
        root = re.split(r"[.\[+]", key)[0]
        view_w = any(k2 != key and re.split(r"[.\[+]", k2)[0] == root and a2[A_KIND] in ("w", "rmw", "a") and f2["mod"] == mod
                     for k2 in tree.byroot.get(root, ()) for f2, a2 in tree.acc[k2])
        nulled = any(a[A_RHS] == "null" for f, a in writes)
        assigned = [(f, a) for f, a in writes if a[A_KIND] == "w" and not a[A_RHS].startswith("self")]
        dirs = {a[A_RHS] for f, a in rmw}
        consts = {a[A_RHS] for f, a in writes}
        deref = [(f, a) for f, a in used if a[A_USE] == "ptr"]
        sentinel = any(a[A_RHS].startswith("const") or a[A_RHS] == "null" for f, a in writes)    # `G = -1;` / `G = 0;` on release
        if readfirst:
            rank, f0, a0, why = "HIGH", readfirst[0], readfirst[1], "read in the init closure before any write"
        elif parent_w or taken or view_w:
            rank, why = "LOW", "another view of the same object writes/clears it, or its address is handed to a callee that may write it"
        elif lazy and addr and not sentinel:
            rank, (f0, a0), why = "HIGH", lazy[0], "lazy singleton `if (!G) G = ...`: the host keeps the dead object of the previous entry"
        elif addr and deref and not sentinel:
            rank, why = "HIGH", "a pointer set only under a condition and read through; no function sets it on every path, nothing writes it back to 0"
        elif addr and used and not sentinel:
            rank, why = "MED", "an address/handle set only under a condition and passed on; nothing writes it back to 0"
        elif rmw and not assigned and len(dirs) == 1:
            rank, (f0, a0), why = "MED", rmw[0], "counter that only ever moves one way (`%s`) and is never loaded: it starts from the REL's value" % (
                "++/+=" if "self+" in dirs else "--/-=" if "self-" in dirs else "|=, x = f(x)")
        elif lazy and not nulled and len(consts) <= 1:
            rank, (f0, a0), why = "MED", lazy[0], "once-flag `if (!G) { ... G = k; }` that nothing clears: after the first entry the host skips it"
        elif not nulled and not rmw and len(consts) == 1 and next(iter(consts)).startswith("const"):
            rank, why = "MED", "latch: only ever set to one non-zero constant (%s), nothing writes it back" % next(iter(consts))[6:]
        else:
            rank, why = "LOW", "state set under conditions (it is also written back, reloaded or computed): per-entry state the module sets again"
        table[mod][rank] += 1
        row("S-first", rank, f0, a0[A_LINE], short(key),
            "`%s` (module %s) relies on the REL link for its start value (bss zero / data pristine: the host keeps the last entry's): %s"
            % (short(key), mod, why))
    for key, accs in tree.acc.items():           # a bss pointer nothing writes, read through
        if any(a[A_KIND] in ("w", "rmw", "a") for f, a in accs) or any(a[A_KIND] in ("w", "rmw", "a") for p in parents(key) for f, a in tree.acc.get(p, [])):
            continue
        d = tree.defs.get(re.split(r"[.\[@+]", key)[0])
        kind, size, ptr = tree.info.get(key, ("", 0, False))
        if kind != "POINTER" or not d or d[1]:
            continue
        for f, a in accs:
            if a[A_USE] in ("ptr", "arg") and not a[A_GUARD]:
                row("S-first", "MED", f, a[A_LINE], short(key) + "(never written)",
                    "pointer `%s` is defined here without an initialiser and nothing in the tree writes it: always 0 on the host unless the "
                    "retail value came from outside the C" % short(key))
                break
    return rows, table


def main():
    valued = {"--only", "--jobs", "--json", "--md", "--rev", "--triage", "--raw", "--from-raw", "--parse-only"}
    explicit = [a for i, a in enumerate(sys.argv[1:], 1) if a.endswith(".c") and sys.argv[i - 1] not in valued]
    alloc, free = HB.discover(ROOT)
    ALLOC.update(alloc)
    FREE.update(free)
    FREE_IDX.update(free)
    files = source_files([], data=False)           # the whole parse: a global's writers and readers are in other files
    if opt("--parse-only"):                        # a witness on one module: the rows of a global written elsewhere are lost
        files = [f for f in files if opt("--parse-only") in f]
    salt = repr((sorted(ALLOC), sorted(FREE)))
    if opt("--from-raw"):
        import pickle
        results = pickle.loads(Path(opt("--from-raw")).read_bytes())
    else:
        results = list(scan(files, per_file, label="files", cache=True, salt=salt))
    if opt("--raw"):
        import pickle
        Path(opt("--raw")).write_bytes(pickle.dumps(results, protocol=pickle.HIGHEST_PROTOCOL))
    errors = sum(r["errors"] for r in results)
    tree = Tree(results)
    rows, table = evaluate(tree, sys.argv)
    rows = list(rows.values())
    only = opt("--only")
    if explicit:
        rows = [r for r in rows if r["file"] in explicit or any(r["file"].endswith(e) for e in explicit)]
    if only:
        rows = [r for r in rows if only in r["file"] or only in r["fn"] or only in r["detail"]]
    triage = [] if "--no-triage" in sys.argv else load_triage(opt("--triage", HERE / "staleobj_triage.json"))
    for r in rows:
        m = re.match(r"src/rel/([^/]+)/", r["file"])
        if r["cls"] == "S-first" and r["rank"] in ("HIGH", "MED") and m and m.group(1) in PORT_RELINKED \
                and "--no-triage" not in sys.argv and "--no-port-reset" not in sys.argv:
            r["msg"] += " | triaged: " + PORT_RESET_WHY
            r["rank"] = "triaged"
        for t in triage:
            if r["rank"] in ("HIGH", "MED") and fnmatch.fnmatch(r["file"], t["file"]) \
                    and r["fn"] in (lambda f: f if isinstance(f, list) else [f])(t.get("fn", r["fn"])) \
                    and t.get("cls", r["cls"]) == r["cls"] and (not t.get("detail") or t["detail"] in r["detail"]) \
                    and RANKORDER[r["rank"]] >= RANKORDER[t.get("rank", "HIGH")]:
                r["msg"] += " | triaged: " + t["why"]
                r["rank"] = "triaged"
                break
        r["sev"] = SEV[r["rank"]]
    rows.sort(key=lambda r: (RANKORDER[r["rank"]], r["cls"], r["file"], r["fn"], r["detail"]))
    counts = collections.Counter(r["rank"] for r in rows)
    shown = RANKS if "--all" in sys.argv else ("HIGH", "MED")
    for r in rows:
        if r["rank"] in shown:
            print("%-8s %-8s %s:%d %s [%s]: %s%s" % (r["rank"], r["cls"], r["file"], r["line"], r["fn"], r["detail"], r["msg"],
                                                      " (x%d)" % r["count"] if r["count"] > 1 else ""))
    print(", ".join("%s %d" % (k, counts.get(k, 0)) for k in RANKS))
    bycls = collections.Counter((r["cls"], r["rank"]) for r in rows)
    print("; ".join("%s: %s" % (c, " ".join("%s %d" % (k, bycls.get((c, k), 0)) for k in RANKS)) for c in CLASSES))
    print("files %d, libclang error diagnostics %d, functions %d, locations %d" % (len(files), errors, len(tree.funcs), len(tree.acc)))
    if "--list" in sys.argv:
        print("\nS-first per module (globals written and read by the module; reset = the init closure writes them first):")
        for m in sorted(table):
            t = table[m]
            print("  %-12s written+read %4d  reset %4d  HIGH %3d  MED %3d  LOW %3d" % (m, t["written+read"], t["reset"], t["HIGH"], t["MED"], t["LOW"]))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps({"counts": dict(counts), "errors": errors, "findings": rows}, indent=1, default=list) + "\n")
    if opt("--md"):
        md = ["# staleobj_audit (tools/portable/staleobj_audit.py)", ""]
        md += ["- %s: %d" % (k, counts.get(k, 0)) for k in RANKS]
        for rk in ("HIGH", "MED", "triaged"):
            md += ["", "## " + rk, "", "| file:line | function | class | object | what |", "|---|---|---|---|---|"]
            md += ["| %s:%d | %s | %s | %s | %s |" % (r["file"], r["line"], r["fn"], r["cls"], r["detail"], r["msg"].replace("|", "\\|"))
                   for r in rows if r["rank"] == rk]
        Path(opt("--md")).write_text("\n".join(md) + "\n")


if __name__ == "__main__":
    main()
