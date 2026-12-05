#!/usr/bin/env python3
"""Heap budgets: the heaps keep retail's sizes while the host records are bigger (r350; M-105, M-124, M-127).

The game carves its own heaps out of the DOL's arena (`fn_80008F88(start, start + size)` = OSCreateHeap on a block that
`fn_1_45D0`/`fn_1_4630` took from the parent heap) and fills them with allocations whose sizes are PowerPC constants,
`sizeof(T)` of records that hold pointers, or counts of them. On the host a pointer is 8 bytes, so every record that
holds one is bigger, and the port adds copies of its own that retail never had. M-105: the race heap (`fn_1_36330`,
0x630000 bytes) also held stcoli.c's host copy of the collision records (0xFD380 bytes in 1331 blocks on one course)
behind 0x40-byte cell headers: 2 MiB outside the retail layout, found by the port at run time. M-124: the face heap
(0x40000) filled up because one model block per face swap was never freed. M-127: a task free list ran empty. The
size audits (`stride_audit.py` R-alloc) read one literal size; none of them adds a heap up.

Every file is parsed twice with libclang (aarch64 = host, powerpc-none-eabi = retail layout, the port's flags,
`#if FZGX_RETAIL_LAYOUT` follows pointer width) and the two parses are paired by call position. Per parse:

  heaps        `fn_80008F60/F88/FB0(start, end)`: the size is `end - start` as a linear expression; a variable in it is
               resolved to the constants assigned to it (in the function, else anywhere in the tree), `+=` adjustments
               included. Retail size and host size come from the two parses: a heap whose host size is bigger carries a
               host budget on purpose (game.c's `lbl_1_bss_26C3C += 0x200000` under `#if !FZGX_RETAIL_LAYOUT`).
  allocations  `fn_1_45D0`, `fn_1_4630`, `fn_80009830`, `fn_80008E34` and the short wrappers around them found in the
               text (`fn_80025D00`: `return fn_80008E34(lbl_801A6410, size)`). Retail and host byte size (constant
               folding with `sizeof`), the heap argument and the pointer the result is stored in.
  heap of a call   the heap argument when it is one of the created heaps; the current heap `lbl_801A6410` is resolved
               through `fn_80008E84(heap)` regions (source order up to the restoring `fn_80008E84(saved)`) and
               propagated along the call graph to the functions called inside a region (calls through a function pointer
               and the loader's callbacks are not followed: the heap stays `current`).

Rows (HIGH / MED / LOW, `triaged` = listed in tools/portable/heapbudget_triage.json with a `why` and the `rank` it was written for
(a row that comes back at a higher rank stays visible), `INFO` = shown with --all):
  R-budget  a fixed-size heap (the smallest size it is created with, the tightest course/mode): the constant allocations of one
            function and of the functions it calls (counted once, a loop counts once, each rounded up with heap.c's cell header:
            32 bytes on retail, 64 on the host) sum, on the host, to more than the host heap (HIGH) or to more than 80 % of it and
            more than they do on retail (MED). An allocation that exists only in the host parse (the port's own copies:
            `coli_host_alloc`; an `#if FZGX_RETAIL_LAYOUT ... #else ...` pair of one allocation is one allocation with two sizes)
            draws on its heap with no retail counterpart: HIGH when its constant bytes exceed the heap, MED when the heap has no
            host budget (host size equal to retail size) or is not resolved and no heap of the module has one, LOW otherwise (a
            budget exists, game.c's `+= 0x200000`: the row names the heap, a person checks the figure). `--all`/`--list` also print
            the heap table (retail/host size, largest constant sum) and the allocations whose host size exceeds the retail size.
  R-pool    `fn_1_3CF0(pool, n)` lays out a manager and 32 + n nodes; the block stored in the same pool pointer is smaller than that on
            the host (HIGH: the free list walks past the block: M-066, a literal PowerPC size such as 0x173C).
  R-nofree  an allocation whose result is stored into a global or a member that no free call names (one level of locals, one level of
            callee that frees its parameter, `canon()` names per-function copies and owner aliases as their retail object): LOW, a
            block that is never released is a per-race or per-menu-entry leak on retail too and only its size is the port's;
            INFO when the heap is one the game destroys (`fn_80009064`).
Keys are stable (`class|file|fn|detail`; no line numbers).

  python3 tools/portable/heapbudget_audit.py [FILE.c ...] [--only SUBSTR] [--all] [--list] [--rev REV] [--jobs N]
        [--json OUT] [--md OUT] [--triage F | --no-triage] [--port DIR] [--no-scan-cache] [--raw OUT.pkl | --from-raw IN.pkl]

--rev REV audits the tree of a git revision (`git archive` into a scratch directory): `--rev 666ade49~1 --no-triage` reports the
race heap's host-only collision records (M-105 on its pre-fix text, MED), `--rev 88e28cf4~1 --no-triage` the task pools sized
with a literal 0x173C (M-066, R-pool HIGH). `--from-raw` re-runs the evaluation on the extraction a previous `--raw` saved.
Found by it: M-105 (a fixed-size heap given host-only copies) and M-066. Not found, and not findable by a budget: M-124 (a flag
cleared at a retail offset, so the free was skipped: rawoff_audit's class) and M-127 (a library record overflowing its slot:
libembed_audit's class; the task free list of that report was not an allocation budget).
Not handled: a budget that depends on run-time counts (course size, number of cars), the largest-free-block heaps of sel.c and
story_mode.c (`size = OSCheckHeap(...) - 0x10000`), a heap whose block comes from `OSGetArena*` only, a call through a function
pointer or a loader callback that runs under a heap region (the heap stays `current?`), a free reached through a table of blocks
(`entries[i]`) or a queued callback (`fn_1_46B44(fn, &handle)`), member keys that conflate records of one field name, more than 24
keys passed to one callee in one function (the rest are lost: a false LOW is possible), the root function in an R-budget sum key
(the key moves when the largest group changes).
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
    if not rev or os.environ.get("HEAPBUDGET_REV_CHILD"):
        return
    live = Path.cwd().resolve()
    tmp = Path(tempfile.mkdtemp(prefix="heapbudget_rev_")).resolve()
    subprocess.run("git archive %s include src config | tar -x -C %s" % (rev, tmp), shell=True, check=True, cwd=live)
    (tmp / "build/GFZE01").mkdir(parents=True)
    (tmp / "build/GFZE01/include").symlink_to(live / "build/GFZE01/include")
    args = []
    for i, a in enumerate(sys.argv[1:], 1):
        if a == "--rev" or sys.argv[i - 1] == "--rev":
            continue
        if sys.argv[i - 1] in ("--json", "--md", "--triage", "--port"):
            a = str((live / a).resolve())
        args.append(a)
    env = dict(os.environ, HEAPBUDGET_REV_CHILD="1", FZGX_SCAN_CACHE_DIR=str(tmp / ".scan_cache"))
    if "--triage" not in args:
        args += ["--triage", str(HERE / "heapbudget_triage.json")]
    if "--port" not in args:
        args += ["--port", str(Path(os.environ.get("FZGX_PORT") or live / ".fzgx/portable/port").resolve())]
    r = subprocess.run([sys.executable, str(Path(__file__).resolve())] + args, cwd=tmp, env=env)
    sys.exit(r.returncode)


if __name__ == "__main__":
    _rev_reexec()

import ctypes  # noqa: E402
import math  # noqa: E402
import multiprocessing  # noqa: E402

import _clang as C  # noqa: E402
from _clang import K, ci, strip  # noqa: E402

ROOT = C.ROOT
ROOT_S = str(ROOT) + "/"
sys.setrecursionlimit(20000)
lib = ci.conf.lib
lib.clang_Cursor_Evaluate.argtypes = [ci.Cursor]
lib.clang_Cursor_Evaluate.restype = ctypes.c_void_p
lib.clang_EvalResult_getKind.argtypes = [ctypes.c_void_p]
lib.clang_EvalResult_getAsLongLong.argtypes = [ctypes.c_void_p]
lib.clang_EvalResult_getAsLongLong.restype = ctypes.c_longlong
lib.clang_EvalResult_dispose.argtypes = [ctypes.c_void_p]

CURRENT = "lbl_801A6410"                    # the DOL's current heap handle (OSAlloc's __OSCurrHeap)
SET_CURRENT = "fn_80008E84"                 # OSSetCurrentHeap
CREATE = {"fn_80008F60", "fn_80008F88", "fn_80008FB0"}          # OSCreateHeap variants (start, end)
DESTROY = "fn_80009064"                   # OSDestroyHeap
POOL_INIT = "fn_1_3CF0"                     # task pool initialiser (pool, count)
# allocator -> (heap argument index or None for the current heap, indices of the arguments that make the size)
ALLOC_SEED = {"fn_1_45D0": (0, (1,)), "fn_1_4630": (0, (1,)), "fn_80009830": (0, (1,)), "fn_80008E34": (0, (1,))}
# free function -> index of the pointer argument
FREE_SEED = {"fn_80009AA8": 1, "fn_80008E5C": 1, "fn_1_46B4": 1, "fn_1_4730": 1}
OPS = {"Add": 1, "Sub": -1}
RANK = {"HIGH": 0, "MED": 1, "LOW": 2, "triaged": 3, "INFO": 4}
SEV = {"HIGH": "high", "MED": "med", "LOW": "low", "triaged": "info", "INFO": "info"}
WRAPPER_MAX_LINES = 25


def const_of(c):
    """integer value of a constant expression, or None"""
    try:
        r = lib.clang_Cursor_Evaluate(c)
    except Exception:   # noqa: BLE001
        return None
    if not r:
        return None
    try:
        if lib.clang_EvalResult_getKind(r) == 1:
            return int(lib.clang_EvalResult_getAsLongLong(r))
    finally:
        lib.clang_EvalResult_dispose(r)
    return None


def kids(c):
    return [k for k in c.get_children() if k.kind not in (K.TYPE_REF, K.UNEXPOSED_ATTR)]


def op_of(c):
    try:
        return c.binary_operator.name
    except Exception:   # noqa: BLE001
        return None


_SRC = {}


def text(c, limit=90):
    """the source text of an expression (macro invocations stay unexpanded: `TASK_POOL_SIZE(200)`)"""
    ex = c.extent
    f = ex.start.file
    if f is None:
        return ""
    if f.name not in _SRC:
        _SRC[f.name] = Path(f.name).read_bytes()
    s = _SRC[f.name][ex.start.offset:ex.end.offset].decode("utf-8", "replace")
    s = re.sub(r"\s+", " ", s)
    return s if len(s) <= limit else s[:limit - 3] + "..."


def unwrap(e):
    """skip parentheses, implicit and explicit casts"""
    while e is not None and e.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
        ks = kids(e)
        if not ks:
            break
        e = ks[-1]
    return e


def canon(name):
    """the retail object of a per-function copy or a host alias: `fn__lbl_3_bss_A2454`, `lbl_3_bss_A2454__fzgx_owner`"""
    if name.endswith("__fzgx_owner"):
        name = name[:-len("__fzgx_owner")]
    m = re.match(r"^.+?__(?:fzgx_obj_)?(lbl_\w+)$", name)
    return m.group(1) if m and "__fzgx_offset_" not in name else name


def lvkey(e):
    """the object an expression names: 'g:name' global, 'l:name' local/parameter, 'm:field' member (the base is not told:
    a view of the same storage by another record stays one key), arrays and `*p` by their base; else None"""
    e = unwrap(e)
    if e is None:
        return None
    k = e.kind
    if k == K.DECL_REF_EXPR:
        d = e.referenced
        if d is None:
            return None
        if d.kind == K.PARM_DECL:
            return "l:" + e.spelling
        if d.kind == K.VAR_DECL:
            if d.semantic_parent is not None and d.semantic_parent.kind == K.FUNCTION_DECL:
                return "l:" + e.spelling
            return "g:" + canon(e.spelling)
        return None
    if k == K.MEMBER_REF_EXPR:
        return "m:" + e.spelling
    if k == K.ARRAY_SUBSCRIPT_EXPR:
        ks = kids(e)
        return lvkey(ks[0]) if ks else None
    if k == K.UNARY_OPERATOR:
        ks = kids(e)
        return lvkey(ks[0]) if ks else None
    if k == K.BINARY_OPERATOR:      # `base + i`: the block `base` points to
        ks = kids(e)
        if ks and op_of(e) in ("Add", "Sub"):
            return lvkey(ks[0]) or lvkey(ks[-1])
    return None


def keys_in(e):
    out = set()
    for n in e.walk_preorder():
        if n.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR):
            k = lvkey(n)
            if k:
                out.add(k)
    return out


def lin(e):
    """(terms {key: coef}, const) of a sum of objects and constants, or None"""
    e = unwrap(e)
    if e is None:
        return None
    c = const_of(e)
    if c is not None:
        return {}, c
    if e.kind == K.BINARY_OPERATOR and op_of(e) in OPS:
        ks = kids(e)
        if len(ks) != 2:
            return None
        a, b = lin(ks[0]), lin(ks[1])
        if a is None or b is None:
            return None
        sg = OPS[op_of(e)]
        t = dict(a[0])
        for k2, v in b[0].items():
            t[k2] = t.get(k2, 0) + sg * v
        return {k2: v for k2, v in t.items() if v}, a[1] + sg * b[1]
    k = lvkey(e)
    if k and e.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR):
        return {k: 1}, 0
    return None


# --------------------------------------------------------------------------- wrappers found in the text

FUNC_RE = re.compile(r"^(?:static |inline |extern )*[A-Za-z_][\w \*]*?\b([A-Za-z_]\w*)\s*\(([^;{}()\n]*)\)\s*\{[ \t]*\n"
                     r"([^{}]*?)\n\}", re.M)
KEYWORDS = {"if", "while", "for", "switch", "return", "sizeof"}


def split_args(s):
    out, depth, cur = [], 0, ""
    for ch in s:
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth -= 1
        if ch == "," and depth == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


def bare(a):
    """an argument that is one identifier, casts aside"""
    a = re.sub(r"\(\s*[A-Za-z_][\w ]*\*?\s*\)", "", a).strip().strip("()")
    return a if re.fullmatch(r"[A-Za-z_]\w*", a) else None


def discover(root):
    """Functions whose whole body is one call to an allocator / a free function: (alloc spec, free spec).
    An allocator wrapper's size is made of its parameters; its heap is the current one or a parameter."""
    texts = []
    for base in ("src", "include"):
        for p in sorted((root / base).rglob("*")):
            if p.suffix not in (".c", ".h") or "/data/" in str(p):
                continue
            try:
                texts.append(p.read_text("utf-8", "replace"))
            except OSError:
                pass
    alloc, free = dict(ALLOC_SEED), dict(FREE_SEED)
    done = set()
    for _ in range(3):
        names = set(alloc) | set(free)
        found = {}
        for t in texts:
            if not any(n in t for n in names):
                continue
            for m in FUNC_RE.finditer(t):
                name = m.group(1)
                if name in KEYWORDS or name in alloc or name in free or name in done:
                    continue
                body = [x for x in re.split(r";", m.group(3)) if x.strip()]
                if len(body) != 1:
                    continue
                call = re.fullmatch(r"\s*(?:return\s+)?(?:\([^)]*\)\s*)?([A-Za-z_]\w*)\s*\((.*)\)\s*", body[0], re.S)
                if not call or call.group(1) not in names:
                    continue
                params = [re.findall(r"[A-Za-z_]\w*", x)[-1] for x in split_args(m.group(2)) if re.findall(r"[A-Za-z_]\w*", x)]
                args = split_args(call.group(2))
                callee = call.group(1)
                if callee in alloc:
                    hi, sidx = alloc[callee]
                    if len(args) <= max((hi or 0,) + sidx):
                        continue
                    if hi is None or CURRENT in args[hi]:
                        heap = None
                    elif bare(args[hi]) in params:
                        heap = params.index(bare(args[hi]))
                    else:
                        continue
                    sp = tuple(params.index(bare(args[i])) for i in sidx if bare(args[i]) in params)
                    if len(sp) == len(sidx):
                        found[name] = ("a", (heap, sp))
                elif callee in free:
                    pi = free[callee]
                    if len(args) > pi and bare(args[pi]) in params:
                        found[name] = ("f", params.index(bare(args[pi])))
        if not found:
            break
        for name, (kind, spec) in found.items():
            done.add(name)
            (alloc if kind == "a" else free)[name] = spec
    return alloc, free


# --------------------------------------------------------------------------- extraction


class Extractor:
    def __init__(self, tu, path, alloc, free):
        self.tu, self.path, self.alloc, self.free = tu, path, alloc, free
        self.calls = {}         # (file, line, col, callee, ordinal) -> record of an allocator / free / create / ... call
        self.edges = []         # (fn, callee, line, col)
        self.fnrange = {}       # fn -> (file, first line, last line)
        self.gconst = collections.defaultdict(list)     # global key -> [(op, value, fn, line)]
        self.vassign = collections.defaultdict(list)    # (fn, key) -> [(op, value or None)] (functions that create a heap)
        self.fn = ""
        self.ord = collections.Counter()
        self.creator = False
        self.fnargs = collections.defaultdict(set)      # (fn, callee) -> keys named by the arguments
        self.fnparams = {}                              # fn -> parameter names
        self.localsrc = collections.defaultdict(set)    # (fn, local key) -> globals and members it was assigned from
        self.recs = {}                                  # task pool / heap cell record sizes

    def inroot(self, c):
        f = c.location.file
        return f is not None and f.name.startswith(ROOT_S)

    def records(self):
        """sizes of the records the budget needs: the task pool's manager and node (fn_1_3CF0), heap.c's cell header"""
        for c in self.tu.cursor.get_children():
            if c.kind != K.STRUCT_DECL or not c.is_definition():
                continue
            try:
                if c.spelling == "fn_1_3CF0_Mgr":
                    self.recs["mgr_nodes"] = c.type.get_offset("nodes") // 8
                elif c.spelling == "fn_1_3CF0_Node":
                    self.recs["node"] = c.type.get_size()
                elif c.spelling == "Cell" and c.location.file is not None and c.location.file.name.endswith("os/heap.c"):
                    self.recs["cell"] = c.type.get_size()
            except Exception:   # noqa: BLE001
                pass

    def run(self):
        self.records()
        for c in self.tu.cursor.get_children():
            if c.kind == K.FUNCTION_DECL and c.is_definition() and self.inroot(c):
                self.fn = c.spelling
                self.fnparams[self.fn] = [a.spelling for a in c.get_arguments()]
                s, e = c.extent.start, c.extent.end
                self.fnrange[self.fn] = (c.location.file.name[len(ROOT_S):], s.line, e.line)
                self.creator = any(n.kind == K.CALL_EXPR and n.spelling in CREATE for n in c.walk_preorder())
                self.walk(c, False, ())

    def loc(self, n, callee):
        f = n.location.file
        base = (f.name[len(ROOT_S):] if f is not None and f.name.startswith(ROOT_S) else (f.name if f else ""),
                n.location.line, n.location.column, callee)
        self.ord[base] += 1
        return base + (self.ord[base],)

    def walk(self, n, loop, lhs):
        k = n.kind
        if k == K.CALL_EXPR:
            self.call(n, loop, lhs)
            for c in n.get_children():
                self.walk(c, loop, ())
            return
        if k in (K.WHILE_STMT, K.FOR_STMT, K.DO_STMT):
            loop = True
        if k == K.BINARY_OPERATOR and op_of(n) == "Assign":
            ks = kids(n)
            if len(ks) == 2:
                key = lvkey(ks[0])
                self.assign(key, "=", ks[1])
                self.walk(ks[0], loop, ())
                self.walk(ks[1], loop, lhs + ((key,) if key else ()))
                return
        elif k == K.COMPOUND_ASSIGNMENT_OPERATOR:
            ks = kids(n)
            toks = [t.spelling for t in n.get_tokens()]
            if len(ks) == 2:
                key = lvkey(ks[0])
                op = "+=" if "+=" in toks else "-=" if "-=" in toks else "?="
                self.assign(key, op, ks[1])
        elif k == K.VAR_DECL:
            for c in n.get_children():
                if c.kind != K.TYPE_REF and c.kind not in (K.PARM_DECL,):
                    self.assign("l:" + n.spelling, "=", c)
                self.walk(c, loop, ("l:" + n.spelling,))
            return
        keep = lhs if k in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR) else ()
        for c in n.get_children():
            self.walk(c, loop, keep)

    def assign(self, key, op, rhs):
        if not key:
            return
        if key.startswith("l:") and op == "=" and len(self.localsrc[(self.fn, key)]) < 16:
            self.localsrc[(self.fn, key)] |= {x for x in keys_in(rhs) if x[0] in "gm"}
        v = const_of(unwrap(rhs))
        if key.startswith("g:") and v is not None:
            if len(self.gconst[key]) < 16:
                self.gconst[key].append((op, v, self.fn, rhs.location.line))
        if self.creator:
            self.vassign[(self.fn, key)].append((op, v))

    def call(self, n, loop, lhs):
        callee = n.spelling
        if not callee:
            return
        self.edges.append((self.fn, callee, n.location.line, n.location.column))
        args = list(n.get_arguments())
        if len(self.fnargs[(self.fn, callee)]) < 24:
            for a in args:
                self.fnargs[(self.fn, callee)] |= keys_in(a)
        if callee in self.alloc:
            hi, sidx = self.alloc[callee]
            if len(args) <= max((hi or 0,) + sidx):
                return
            vals = [const_of(unwrap(args[i])) for i in sidx]
            size = None if any(v is None for v in vals) else (vals[0] if len(vals) == 1 else math.prod(vals))
            heap = args[hi] if hi is not None else None
            htext = text(heap, 60) if heap is not None else CURRENT
            self.calls[self.loc(n, callee)] = dict(
                kind="alloc", fn=self.fn, size=size, stext=text(args[sidx[0]], 70), loop=loop,
                heapkeys=sorted(keys_in(heap)) if heap is not None else [], cur=heap is None or CURRENT in htext,
                htext=htext, lhs=[x for x in lhs if x.startswith(("g:", "m:"))], lhs_all=list(lhs),
                wrapper=callee not in ALLOC_SEED, callee=callee)
        elif callee in self.free:
            pi = self.free[callee]
            if len(args) > pi:
                self.calls[self.loc(n, callee)] = dict(kind="free", fn=self.fn, keys=sorted(keys_in(args[pi])), callee=callee)
        elif callee in CREATE and len(args) == 2:
            a, b = lin(args[0]), lin(args[1])
            diff = None
            if a is not None and b is not None:
                t = dict(b[0])
                for k2, v in a[0].items():
                    t[k2] = t.get(k2, 0) - v
                diff = ({k2: v for k2, v in t.items() if v}, b[1] - a[1])
            self.calls[self.loc(n, callee)] = dict(
                kind="create", fn=self.fn, diff=diff, stext="%s .. %s" % (text(args[0], 50), text(args[1], 70)),
                lhs=[x for x in lhs if x.startswith(("g:", "m:"))], callee=callee)
        elif callee == SET_CURRENT and args:
            self.calls[self.loc(n, callee)] = dict(kind="setcur", fn=self.fn, keys=sorted(keys_in(args[0])), callee=callee,
                                                   lhs=list(lhs))
        elif callee == DESTROY and args:
            self.calls[self.loc(n, callee)] = dict(kind="destroy", fn=self.fn, keys=sorted(keys_in(args[0])), callee=callee)
        elif callee == POOL_INIT and len(args) >= 2:
            self.calls[self.loc(n, callee)] = dict(kind="pool", fn=self.fn, keys=sorted(keys_in(args[0])),
                                                   count=const_of(unwrap(args[1])), callee=callee)


def per_file(job):
    path, name, argsa, argsp, alloc, free = job
    idx = ci.Index.create()
    res = {}
    for abi, args in (("h", argsa), ("r", argsp)):
        tu = idx.parse(path, args=args, options=0)
        ex = Extractor(tu, path, alloc, free)
        try:
            ex.run()
        except Exception as e:  # noqa: BLE001 - one odd construct must not drop the file
            return {"path": name, "error": "%s: %r" % (abi, e)}
        res[abi] = ex
    h, r = res["h"], res["r"]
    out = dict(path=name, calls={}, edges={"h": h.edges, "r": r.edges}, fnrange=dict(h.fnrange, **{k: v for k, v in r.fnrange.items()
                                                                                                   if k not in h.fnrange}),
               gconst={"h": dict(h.gconst), "r": dict(r.gconst)},
               vassign={"h": dict(h.vassign), "r": dict(r.vassign)},
               fnargs={k: sorted(v) for k, v in h.fnargs.items() if v}, fnparams=h.fnparams,
               localsrc={k: sorted(v) for k, v in h.localsrc.items() if v},
               recs={"h": h.recs, "r": r.recs})
    for k in set(h.calls) | set(r.calls):
        out["calls"][k] = (h.calls.get(k), r.calls.get(k))
    return out


per_file = C.job_cached(per_file)


# --------------------------------------------------------------------------- evaluation


def fmt(n):
    return "-" if n is None else "0x%X" % n


def size_cands(rec_diff, fn, gconst, vassign, abi):
    """candidate byte sizes of a heap from its linear `end - start` expression (list of ints) or None"""
    if rec_diff is None:
        return None
    terms, const = rec_diff
    if not terms:
        return [const]
    if len(terms) != 1 or list(terms.values())[0] != 1:
        return None
    key = list(terms)[0]
    vals, adds = [], 0
    for op, v in vassign[abi].get((fn, key), ()):
        if op == "=" and v is not None:
            vals.append(v)
        elif op == "+=" and v is not None:
            adds += v
        elif op == "-=" and v is not None:
            adds -= v
    if not vals and key.startswith("g:"):
        for op, v, _fn, _line in gconst[abi].get(key, ()):
            if op == "=":
                vals.append(v)
            elif op == "+=":
                adds += v
    if not vals:
        return None
    return sorted({v + adds + const for v in vals})


def load_triage(path):
    p = Path(path)
    if not p.exists():
        return []
    out = json.loads(p.read_text())
    for r in out:
        if not r.get("why") or r.get("rank") not in ("HIGH", "MED", "LOW"):
            raise SystemExit("heapbudget_triage: every entry needs a `why` and the `rank` it was written for (a row that "
                             "comes back at a higher rank is a regression the entry must not hide): %r" % (r,))
    return out


def evaluate(results, free):
    calls, edges, fnrange = {}, collections.defaultdict(list), {}
    gconst = {"h": collections.defaultdict(list), "r": collections.defaultdict(list)}
    vassign = {"h": {}, "r": {}}
    fnargs, fnparams, recs, localsrc = {}, {}, {"h": {}, "r": {}}, {}
    for r in results:
        for k, v in r["localsrc"].items():
            localsrc.setdefault(k, set()).update(v)
        for k, v in r["fnargs"].items():            # `_prolog`/`_epilog` exist in every module: union, never overwrite
            fnargs.setdefault(k, set()).update(v)
        fnparams.update(r["fnparams"])
        for abi in ("h", "r"):
            recs[abi].update(r["recs"][abi])
        for k, v in r["calls"].items():
            calls[k] = v
        for abi in ("h", "r"):
            for e in r["edges"][abi]:
                if abi == "h":
                    edges[e[0]].append(e[1:])
            for key, v in r["gconst"][abi].items():
                gconst[abi][key].extend(v)
            for k, v in r["vassign"][abi].items():
                vassign[abi].setdefault(k, []).extend(v)
        fnrange.update(r["fnrange"])
    gconst = {a: dict(v) for a, v in gconst.items()}

    # ---- heaps
    heaps = {}      # key -> dict
    for k, (h, r) in sorted(calls.items()):
        rec = h or r
        if rec["kind"] != "create":
            continue
        hc = size_cands(h["diff"], h["fn"], gconst, vassign, "h") if h else None
        rc = size_cands(r["diff"], r["fn"], gconst, vassign, "r") if r else None
        key = (rec["lhs"] or [None])[0]
        info = dict(key=key or "?%s:%s" % (k[0], k[1]), file=k[0], line=k[1], fn=rec["fn"], expr=rec["stext"], host=hc, retail=rc,
                    callee=rec["callee"])
        info["rsize"] = min(rc) if rc else None        # the smallest size the heap is created with (the tightest course/mode)
        info["hsize"] = min(hc) if hc else None
        info["rmax"] = max(rc) if rc else None
        info["hmax"] = max(hc) if hc else None
        info["adjusted"] = bool(info["rsize"] and info["hsize"] and info["hsize"] > info["rsize"])
        heaps.setdefault(info["key"], info)
    heapkeys = set(heaps)

    # ---- heap regions: fn -> [(start, end, heapkey)]
    regions = collections.defaultdict(list)
    sets = collections.defaultdict(list)
    for k, (h, r) in calls.items():
        rec = h or r
        if rec["kind"] == "setcur":
            sets[rec["fn"]].append((k[1], k[2], rec))
    for fn, lst in sets.items():
        lst.sort(key=lambda x: (x[0], x[1]))
        last = fnrange.get(fn, ("", 0, 10 ** 9))[2]
        for i, (line, col, rec) in enumerate(lst):
            gk = [x for x in rec["keys"] if x.startswith(("g:", "m:"))]
            if not gk:
                continue
            end = tuple(lst[i + 1][:2]) if i + 1 < len(lst) else (last + 1, 0)
            regions[fn].append(((line, col), end, gk[0]))
    ctx = collections.defaultdict(set)
    work = []
    for fn, regs in regions.items():
        for callee, line, col in edges.get(fn, ()):
            for s, e, hk in regs:
                if s <= (line, col) < e:
                    if hk not in ctx[callee]:
                        ctx[callee].add(hk)
                        work.append((callee, hk))
    while work:
        fn, hk = work.pop()
        for callee, line, col in edges.get(fn, ()):
            if hk not in ctx[callee]:
                ctx[callee].add(hk)
                work.append((callee, hk))

    def heap_of(rec, k):
        """(heap key or 'current?' or 'other', how)"""
        hk = [x for x in rec["heapkeys"] if x in heapkeys]
        if hk:
            return hk[0], "arg"
        if rec["cur"]:
            for s, e, rk in regions.get(rec["fn"], ()):
                if s <= (k[1], k[2]) < e:
                    return rk, "region"
            c = sorted(ctx.get(rec["fn"], ()))
            if len(c) == 1:
                return c[0], "caller"
            if c:
                return "|".join(c), "caller"
            return "current?", "none"
        return "other", "none"

    # ---- cell headers: heap.c rounds `size + HEADERSIZE` up to 32 (sizeof(Cell) is 16 bytes on retail, 40 on the host)
    def header(abi):
        c = recs[abi].get("cell")
        return ((c + 31) & ~31) if c else 32

    hdr = {"h": header("h"), "r": header("r")}

    def foot(size, abi):
        return None if size is None else (size + hdr[abi] + 31) & ~31

    # ---- allocations
    allocs = []
    for k, (h, r) in sorted(calls.items()):
        rec = h or r
        if rec["kind"] != "alloc":
            continue
        hk, how = heap_of(rec, k)
        a = dict(file=k[0], line=k[1], fn=rec["fn"], callee=rec["callee"], heap=hk, how=how, hsize=h["size"] if h else None,
                 rsize=r["size"] if r else None, host_only=h is not None and r is None,
                 retail_only=r is not None and h is None, loop=rec["loop"], lhs=rec["lhs"], stext=rec["stext"],
                 wrapper=rec["wrapper"])
        a["widened"] = a["hsize"] is not None and a["rsize"] is not None and a["hsize"] > a["rsize"]
        a["lhs_all"] = rec["lhs_all"]
        allocs.append(a)
    # an allocation spelled twice (`#if FZGX_RETAIL_LAYOUT ... #else ...`) is one allocation with two sizes
    alt = collections.defaultdict(lambda: ([], []))
    for a in allocs:
        if a["host_only"]:
            alt[(a["file"], a["fn"], a["callee"])][0].append(a)
        elif a["retail_only"]:
            alt[(a["file"], a["fn"], a["callee"])][1].append(a)
    for hl, rl in alt.values():
        for ha, ra in zip(hl, rl):
            ha["host_only"], ha["rsize"], ha["alt"] = False, ra["rsize"], True
            ra["dropped"] = True
            ha["widened"] = ha["hsize"] is not None and ra["rsize"] is not None and ha["hsize"] > ra["rsize"]
    allocs = [a for a in allocs if not a.get("dropped")]
    byfn = collections.defaultdict(list)
    for a in allocs:
        byfn[a["fn"]].append(a)

    rows = []

    def add(cls, rank, a, detail, msg, **kw):
        rows.append(dict(cls=cls, rank=rank, sev=SEV[rank], file=a["file"], line=a["line"], fn=a["fn"], detail=detail,
                         key="%s|%s|%s|%s" % (cls, a["file"], a["fn"], detail), msg=msg, **kw))

    # ---- R-budget: sums of the constant allocations on a fixed-size heap
    sums = {}
    for hk, hp in heaps.items():
        if not hp["rsize"] or not hp["hsize"]:
            continue
        roots = sorted({a["fn"] for a in allocs if a["heap"] == hk and a["rsize"] is not None})
        best = None
        for root in roots:
            seen, stack, rs, hs = set(), [root], 0, 0
            while stack:
                f = stack.pop()
                if f in seen:
                    continue
                seen.add(f)
                for a in byfn.get(f, ()):
                    if a["heap"] == hk or (f != root and a["heap"] in ("current?",) and hk in ctx.get(f, ())):
                        rs += foot(a["rsize"], "r") or 0
                        hs += foot(a["hsize"], "h") if a["hsize"] is not None else (foot(a["rsize"], "r") or 0)
                for callee, line, col in edges.get(f, ()):
                    if callee in byfn:
                        stack.append(callee)
            if best is None or hs > best[1]:
                best = (rs, hs, root, len(seen))
        sums[hk] = best
        if not best:
            continue
        rs, hs, root, n = best
        a0 = dict(file=hp["file"], line=hp["line"], fn=hp["fn"])
        base = "heap `%s` (%s: retail %s, host %s)" % (hk, hp["expr"], fmt(hp["rsize"]), fmt(hp["hsize"]))
        if hs > hp["hsize"]:
            add("R-budget", "HIGH", a0, "%s sum %s" % (hk, root),
                "%s: the constant allocations of `%s` and its callees (%d functions) sum to %s on the host (retail %s), more than the heap"
                % (base, root, n, fmt(hs), fmt(rs)), heap=hk)
        elif hs > 0.8 * hp["hsize"] and hs > rs:
            add("R-budget", "MED", a0, "%s sum %s" % (hk, root),
                "%s: the constant allocations of `%s` and its callees (%d functions) sum to %s on the host (retail %s), over 80 %% of the heap"
                % (base, root, n, fmt(hs), fmt(rs)), heap=hk)
        elif hs > 0.8 * hp["hsize"]:
            add("R-budget", "LOW", a0, "%s sum %s" % (hk, root),
                "%s: `%s` and its callees sum to %s on both targets (over 80 %% of the heap on retail too)" % (base, root, fmt(hs)),
                heap=hk)

    adjusted = [hk for hk, hp in heaps.items() if hp["adjusted"]]
    byhost = collections.defaultdict(list)
    for a in allocs:
        if a["host_only"]:
            byhost[(a["file"], a["fn"], a["callee"], a["heap"])].append(a)
    for (f, fn, callee, hk), lst in sorted(byhost.items()):
        a = lst[0]
        hp = heaps.get(hk)
        const = sum(foot(x["hsize"], "h") or 0 for x in lst)
        dyn = sum(1 for x in lst if x["hsize"] is None)
        what = "%d host-only allocation(s) in `%s` through `%s` (%s%s)" % (
            len(lst), fn, callee, "%s constant bytes" % fmt(const) if const else "size not constant",
            ", %d of unknown size" % dyn if dyn and const else "")
        if hp and hp["rsize"] and hp["hsize"]:
            if hp["adjusted"]:
                add("R-budget", "LOW", a, "host-only %s" % callee,
                    "%s draw on heap `%s`, which carries a host budget (retail %s, host %s)" % (what, hk, fmt(hp["rsize"]), fmt(hp["hsize"])),
                    heap=hk)
            elif const > hp["hsize"]:
                add("R-budget", "HIGH", a, "host-only %s" % callee,
                    "%s draw on heap `%s` (%s bytes, no host budget): more than the heap" % (what, hk, fmt(hp["hsize"])), heap=hk)
            else:
                add("R-budget", "MED", a, "host-only %s" % callee,
                    "%s draw on heap `%s` (%s bytes, no host budget: its host size equals its retail size): the heap has no room "
                    "for them beyond retail's own contents (M-105)" % (what, hk, fmt(hp["hsize"])), heap=hk)
        else:
            mod = str(Path(f).parent)
            budget = [x for x in adjusted if str(Path(heaps[x]["file"]).parent) == mod]
            if budget:
                add("R-budget", "LOW", a, "host-only %s" % callee,
                    "%s draw on the current heap (not resolved: %s); heap `%s` of the module has a host budget (host %s, retail %s)"
                    % (what, "a loader callback or a function pointer runs it", budget[0], fmt(heaps[budget[0]]["hsize"]),
                       fmt(heaps[budget[0]]["rsize"])), heap=budget[0])
            else:
                add("R-budget", "MED", a, "host-only %s" % callee,
                    "%s draw on the current heap (%s, not resolved to a created heap) and no heap of the module has a host size above "
                    "its retail size: a fixed-size heap that holds them has no room for them (M-105)" % (what, hk))

    # ---- R-pool: a task pool initialised for more nodes than its block holds (the M-066 shape: a literal PowerPC size)
    mn_h, mn_r = recs["h"].get("mgr_nodes"), recs["r"].get("mgr_nodes")
    nd_h, nd_r = recs["h"].get("node"), recs["r"].get("node")
    if None not in (mn_h, mn_r, nd_h, nd_r):
        for k, (h, r) in sorted(calls.items()):
            rec = h or r
            if rec["kind"] != "pool" or rec["count"] is None:
                continue
            need_h, need_r = mn_h + (32 + rec["count"]) * nd_h, mn_r + (32 + rec["count"]) * nd_r
            for a in allocs:
                if a["file"] != k[0] or a["hsize"] is None or not (set(a["lhs_all"]) & set(rec["keys"])):
                    continue
                if any(x[0] in "lm" for x in set(a["lhs_all"]) & set(rec["keys"])) and a["fn"] != rec["fn"]:
                    continue        # a local or a member name (not told by record) only means the same object inside one function
                if a["hsize"] < need_h:
                    p0 = dict(file=k[0], line=k[1], fn=rec["fn"])
                    add("R-pool", "HIGH", p0, "%s %d" % ("/".join(sorted(set(a["lhs_all"]) & set(rec["keys"]))), rec["count"]),
                        "`%s` is initialised for %d nodes (needs %s bytes on the host, %s on retail) but the block allocated at line %d "
                        "(%s) is %s bytes there: the free list walks past it" % (
                            "/".join(sorted(set(a["lhs_all"]) & set(rec["keys"]))), rec["count"], fmt(need_h), fmt(need_r), a["line"],
                            a["stext"], fmt(a["hsize"])))

    # ---- R-nofree: blocks nobody frees (the call graph is followed one level: a function that frees its parameter)
    freers = set(free)
    for _ in range(3):
        for fn, params in fnparams.items():
            if fn in freers:
                continue
            for callee in list(freers):
                ks = fnargs.get((fn, callee))
                if ks and any("l:" + pn in ks for pn in params):
                    freers.add(fn)
                    break
    freed, destroyed = set(), set()
    for (fn, callee), ks in fnargs.items():
        if callee in freers:
            freed.update(x for x in ks if x[0] in "gm")
            for x in ks:        # one hop through a local (`v = p->unk_18; ... free(v)`)
                freed.update(localsrc.get((fn, x), ()))
    for k, (h, r) in calls.items():
        rec = h or r
        if rec["kind"] == "destroy":
            destroyed.update(rec["keys"])
    seen = set()
    for a in allocs:
        if a["wrapper"] or not a["lhs"] or any(x in freed for x in a["lhs"]):
            continue
        lk = a["lhs"][0]
        key = (a["file"], a["fn"], lk)
        if key in seen:
            continue
        seen.add(key)
        hk = a["heap"]
        if all(x in heaps and x in destroyed for x in hk.split("|")):
            add("R-nofree", "INFO", a, lk, "block stored in `%s` (%s) has no free call, but heap `%s` is destroyed at the end of its use"
                % (lk[2:], a["stext"], hk))
        else:
            add("R-nofree", "LOW", a, lk, "block stored in `%s` (%s, heap %s) is not named by any free call in the tree (nor passed to a "
                "function that frees its parameter)%s" % (lk[2:], a["stext"], hk,
                                                          "" if hk in heaps else ": left to the heap's reset (fn_1_451C re-creates heap 1)"))
    return rows, heaps, sums, allocs


def main():
    port = Path(opt("--port") or os.environ.get("FZGX_PORT") or ROOT / ".fzgx/portable/port")
    valued = {"--only", "--jobs", "--json", "--md", "--rev", "--triage", "--port", "--raw", "--from-raw"}
    explicit = [a for i, a in enumerate(sys.argv[1:], 1) if a.endswith(".c") and sys.argv[i - 1] not in valued]
    common = ["-std=gnu11", "-ffreestanding", "-nostdinc", "-fno-builtin", "-fsigned-char", "-D__SWITCH__",
              "-include", str(port / "src/compat/mwcc_intrinsics.h"), "-I", str(port / "src/compat"),
              "-I", str(ROOT / "include"), "-I", str(ROOT / "build/GFZE01/include"), "-I", str(port / "build/probe/include"),
              "-DBUILD_VERSION=0", "-DVERSION_GFZE01", "-DNDEBUG=1", "-D__declspec(x)=", "-ferror-limit=0", "-w"]
    files = explicit or C.source_files([], data=False)
    alloc, free = discover(ROOT)
    jobs = []
    for f in files:
        p = ROOT / f
        if p.exists():
            inc = ["-I", str(p.parent)]
            jobs.append((str(p), f, ["--target=aarch64-none-elf"] + common + inc, ["--target=powerpc-none-eabi"] + common + inc,
                         alloc, free))
    results = []
    if opt("--from-raw"):
        import pickle
        results = pickle.loads(Path(opt("--from-raw")).read_bytes())
    else:
        njobs = int(opt("--jobs", os.cpu_count() or 1))
        if njobs <= 1 or len(jobs) <= 1:
            it, pool = map(per_file, jobs), None
        else:
            pool = multiprocessing.get_context("fork").Pool(njobs)
            it = pool.imap(per_file, jobs, chunksize=2)
        try:
            for n, r in enumerate(it, 1):
                if n % 250 == 0:
                    print(f"{n}/{len(jobs)} files", file=sys.stderr)
                if r.get("error"):
                    print(f"extract error {r['path']}: {r['error']}", file=sys.stderr)
                    continue
                results.append(r)
        finally:
            if pool is not None:
                pool.close()
                pool.join()
        if opt("--raw"):
            import pickle
            Path(opt("--raw")).write_bytes(pickle.dumps(results))
    rows, heaps, sums, allocs = evaluate(results, free)
    only = opt("--only")
    if only and not explicit:
        rows = [r for r in rows if only in r["file"] or only in r["fn"] or only in r.get("heap", "")]
    triage = [] if "--no-triage" in sys.argv else load_triage(opt("--triage", HERE / "heapbudget_triage.json"))
    for r in rows:
        for t in triage:
            if r["rank"] == "INFO":
                break
            fns = t.get("fn", r["fn"])
            if fnmatch.fnmatch(r["file"], t["file"]) and r["fn"] in (fns if isinstance(fns, list) else [fns]) \
                    and t.get("cls", r["cls"]) == r["cls"] and r["rank"] == t["rank"] \
                    and (not t.get("detail") or t["detail"] in r["detail"]):
                r["rank"], r["sev"] = "triaged", SEV["triaged"]
                r["msg"] += " | triaged: " + t["why"]
                break
    rows.sort(key=lambda r: (RANK[r["rank"]], r["cls"], r["file"], r["fn"], r["detail"]))
    counts = collections.Counter(r["rank"] for r in rows)
    show_all = "--all" in sys.argv
    shown = tuple(RANK) if show_all else ("HIGH", "MED")
    for r in rows:
        if r["rank"] in shown:
            print("%-8s %-8s %s:%d %s: %s" % (r["rank"], r["cls"], r["file"], r["line"], r["fn"], r["msg"]))
    print(", ".join("%s %d" % (k, counts.get(k, 0)) for k in RANK))
    bycls = collections.Counter((r["cls"], r["rank"]) for r in rows)
    print("; ".join("%s: %s" % (c, " ".join("%s %d" % (k, bycls.get((c, k), 0)) for k in RANK))
                    for c in ("R-budget", "R-pool", "R-nofree")))
    widened = [a for a in allocs if a["widened"]]
    print("files %d, heaps %d (%d with a host budget), allocation sites %d (%d host-only, %d widened), allocator wrappers %d"
          % (len(files), len(heaps), sum(1 for h in heaps.values() if h["adjusted"]), len(allocs),
             sum(1 for a in allocs if a["host_only"]), len(widened), len(alloc) - len(ALLOC_SEED)))
    if "--list" in sys.argv or show_all:
        print("\nheaps (retail size / host size, the largest constant sum of one function and its callees):")
        for hk, hp in sorted(heaps.items(), key=lambda x: (x[1]["file"], x[1]["line"])):
            s = sums.get(hk)
            print("  %-22s %s:%d %s retail %s host %s%s%s" % (
                hk if not hk.startswith("?") else "(unnamed)", hp["file"], hp["line"], hp["fn"], fmt(hp["rsize"]), fmt(hp["hsize"]), "  [host budget]" if hp["adjusted"] else "",
                "  sum retail %s host %s in %s" % (fmt(s[0]), fmt(s[1]), s[2]) if s else ""))
        print("\nallocations whose host size exceeds the retail size:")
        for a in sorted(widened, key=lambda x: (x["file"], x["line"])):
            print("  %s:%d %s heap %s: retail %s -> host %s (%s)" % (a["file"], a["line"], a["fn"], a["heap"], fmt(a["rsize"]),
                                                                    fmt(a["hsize"]), a["stext"]))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(
            {"counts": dict(counts), "heaps": heaps, "findings": rows}, indent=1, default=list) + "\n")
    if opt("--md"):
        md = ["# heapbudget_audit (tools/portable/heapbudget_audit.py)", ""]
        md += ["- %s: %d" % (k, counts.get(k, 0)) for k in RANK]
        for rk in ("HIGH", "MED", "LOW", "triaged"):
            md += ["", "## " + rk, "", "| file:line | function | class | what |", "|---|---|---|---|"]
            md += ["| %s:%d | %s | %s | %s |" % (r["file"], r["line"], r["fn"], r["cls"], r["msg"].replace("|", "\\|"))
                   for r in rows if r["rank"] == rk]
        Path(opt("--md")).write_text("\n".join(md) + "\n")


if __name__ == "__main__":
    main()
