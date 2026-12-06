#!/usr/bin/env python3
"""Pool capacity: a pool sized in retail bytes while its callers allocate records that are bigger on the host (class 39, r620).

r610: `_prolog` gives the order table's node pool 0x18000 bytes (`fn_1_54868(buffer, 0x18000)`) and sprite/objput/effect/avline...
carve nodes out of it with `fn_1_548AC(sizeof(ObjPutNode))`, `sizeof(OrdTblCtxNode)`. A node that holds pointers is bigger on the host
(ObjPutNode 0x78 -> 0xA0, OrdTblCtxNode 12 -> 24), so the same bytes hold a half to three quarters of the nodes, and every caller
that tests the result for NULL drops its draw with no message: the road of the story mode came out scrambled. stride_audit.py
(R-alloc) reads the size handed to the allocator, heapbudget_audit.py the constant allocations of one function against a heap; neither
compares a capacity written in another file (here `_prolog.c`) with the host `sizeof` of the callers of the allocator.

What it does, in order (a tree-wide text scan, then libclang on the few files that matter, each parsed twice: aarch64 = host and
powerpc-none-eabi = retail's layout, with the port's flags; `#if FZGX_RETAIL_LAYOUT` follows the pointer width):

  1. allocators   a function with an integer parameter `s` and a test `X < s` / `X + s > Y` whose failure branch returns 0/NULL,
                  and a member/global updated by `s` (`cur -= s`, `ptr += s`, `used += s`): a bump allocator. The members on the
                  side of the test that does not hold `s` are its capacity keys (`OrdTblWork.currSize`, `MwsPlayer.arena_size`),
                  named by record and member. Found by a text scan of the whole tree (a candidate must have that shape), then
                  confirmed on the AST of its file.
  2. capacity     where the capacity keys get their value, followed through `K = K2` copies (`currSize = initSize`), stores of a
                  parameter (`initSize = size`) up to the call sites of that function (`fn_1_54868(buf, 0x18000)`), a parameter
                  passed on to another function, and plain constant stores. Per target: the retail parse and the host parse can
                  disagree (the host parse sees `size = sizeof(pool)` after the parameter), which is how a host fix shows.
  3. callers      every call of the allocator: the constant size (retail and host, `clang_Cursor_Evaluate`), the `sizeof` types in
                  it, and what the caller does when the result is NULL (a test of the variable it was stored in, then the failure
                  branch: any call to a reporting function = reported, else silent; no test = unchecked).
  scale           host capacity / retail capacity (the smallest literal of each target); ratio = host bytes / retail bytes of a
                  caller's allocation, each rounded as the allocator rounds it in that parse (`size = (size + 7) & ~7u` on the host,
                  read from the allocator's text). A pool is short when the largest ratio exceeds the scale.

Rows (HIGH / MED / LOW, `triaged` = listed in tools/portable/poolcap_triage.json with a `why` and the `rank` it was written for,
INFO = shown with --all):
  P-cap     a capacity literal (the call site or store that gives it, `file|function`) of the pool of an allocator whose callers
            allocate records of a larger host size than the capacity was scaled by. HIGH: the capacity is the retail literal on
            the host (scale 1) and a caller whose ratio exceeds it drops the work silently; MED: the capacity is scaled, but less
            than the largest ratio, or the failures are reported or never tested (a NULL dereference instead of a lost draw);
            LOW: only the allocator's rounding makes the ratio exceed the scale. INFO: the host capacity covers the largest ratio
            (the fix: ord_tbl.c's host pool), or the host capacity is not a literal.
  P-silent  a caller of such a pool whose ratio exceeds the scale and whose NULL branch has no report (LOW: a consequence of the
            P-cap row, which carries the fix; listed so that the lost draws can be found).
The key (`class|file|function|detail`) names the site, the init function and the allocator (`fn_1_54868 -> fn_1_548AC in
ord_tbl.c`), never a size, a ratio or a count: those are in the message.

  python3 tools/portable/poolcap_audit.py [FILE.c ...] [--only SUBSTR] [--all] [--list] [--rev REV] [--regional]
        [--json OUT] [--md OUT] [--triage F | --no-triage] [--port DIR] [--jobs N]

--rev REV audits the tree of a git revision (`git archive` into a scratch directory). Validation: `--rev 73231ba3 --no-triage` is the
tree of r610 before the host fix of ord_tbl.c: P-cap HIGH for `_prolog` -> `fn_1_54868 -> fn_1_548AC` and one P-silent row per caller
that skips its draw. On the tree after the fix the same pool is INFO (host capacity 0x30000 against the largest ratio 2.0). With
--regional the PAL/JP copy of the allocator in font_c_regional.c is its own pool (its units never see ord_tbl.c's host pool).
mwsfcre_Alloc (movie_module arena: `used + size > arena_size`, `arena_size = params->work_size`) is found as an allocator and has no
literal capacity (the work size is a field of the caller's own record, set from disc data): no row, `--list` shows it.
A PAL/JP unit that redefines the allocator is its own pool (its capacity site is the GFZE01 `_prolog`: the PAL/JP one has no source
in the tree, the message says so). A keyed INFO row is the sentinel of a pool whose host capacity covers its callers.
Not seen: a capacity that is a count of elements (`fn_1_3CF0(pool, n)`: heapbudget_audit.py R-pool), a heap created with OSCreateHeap
(heapbudget_audit.py R-budget), an allocator reached through a function pointer or a wrapper that computes the size from its own
parameters (the caller's `sizeof` is then unseen: the row is missing, not wrong), a size held in a variable (`avline.c`
`fn_1_548AC(size)`: unknown ratio, counted, no row), a free list that is not a bump pointer, the retail pool being full on retail too.
Known false positives: a pool whose callers never fill it (a worst case, not a measurement; the port should count refusals as ord_tbl.c
now does); a store of the same record member in a function that serves another object of that record type.
Exit status 0 (rows are a report).
"""
import collections
import ctypes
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
    if not rev or os.environ.get("POOLCAP_REV_CHILD"):
        return
    live = Path.cwd().resolve()
    tmp = Path(tempfile.mkdtemp(prefix="poolcap_rev_")).resolve()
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
    env = dict(os.environ, POOLCAP_REV_CHILD="1", FZGX_SCAN_CACHE_DIR=str(tmp / ".scan_cache"))
    if "--triage" not in args:
        args += ["--triage", str(HERE / "poolcap_triage.json")]
    if "--port" not in args:
        args += ["--port", str(Path(os.environ.get("FZGX_PORT") or live / ".fzgx/portable/port").resolve())]
    r = subprocess.run([sys.executable, str(Path(__file__).resolve())] + args, cwd=tmp, env=env)
    sys.exit(r.returncode)


if __name__ == "__main__":
    _rev_reexec()

import _clang as C  # noqa: E402
import portflags  # noqa: E402
from _clang import K, ci  # noqa: E402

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

RANK = {"HIGH": 0, "MED": 1, "LOW": 2, "triaged": 3, "INFO": 4}
SEV = {"HIGH": "high", "MED": "med", "LOW": "low", "triaged": "info", "INFO": "info"}
REL_OPS = {"LT", "GT", "LE", "GE"}
WRAP = (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR)
INTEGRAL = {ci.TypeKind.CHAR_U, ci.TypeKind.UCHAR, ci.TypeKind.CHAR_S, ci.TypeKind.SCHAR, ci.TypeKind.USHORT, ci.TypeKind.SHORT,
            ci.TypeKind.UINT, ci.TypeKind.INT, ci.TypeKind.ULONG, ci.TypeKind.LONG, ci.TypeKind.ULONGLONG, ci.TypeKind.LONGLONG}
# a call that tells somebody the pool is full (the failure branch of a caller, the refusal path of the allocator)
REPORT_RE = re.compile(r"^(?:OSReport|OSPanic|OSFatal|printf|fprintf|puts|abort|__assert\w*|assert\w*|\w*(?:Report|Panic|Fatal|Error|Assert)\w*"
                       r"|fzgx_\w*(?:report|log|warn|full|panic)\w*)$", re.I)
MAX_ROUNDS = 5
MAX_PARAM_DEPTH = 3


# --------------------------------------------------------------------------- small AST helpers


def kids(c):
    return [k for k in c.get_children() if k.kind not in (K.TYPE_REF, K.UNEXPOSED_ATTR)]


def unwrap(e):
    while e is not None and e.kind in WRAP:
        ks = kids(e)
        if len(ks) != 1:
            break
        e = ks[0]
    return e


BINOPS = (K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR)


def op_of(c):
    try:
        return c.binary_operator.name
    except Exception:   # noqa: BLE001
        return None


def const_of(c):
    """integer value of a constant expression (sizeof included, in the parse's own layout), or None"""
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


def is_null(e):
    """the constant 0 / NULL (a literal or a null pointer constant that clang does not fold to an integer)"""
    return const_of(e) == 0 or re.sub(r"[\s()]", "", src_text(e, 40)) in ("0", "NULL", "0L", "void*0")


_SRC = {}


def src_text(c, limit=120):
    ex = c.extent
    f = ex.start.file
    if f is None:
        return ""
    if f.name not in _SRC:
        _SRC[f.name] = Path(f.name).read_bytes()
    s = _SRC[f.name][ex.start.offset:ex.end.offset].decode("utf-8", "replace")
    s = re.sub(r"\s+", " ", s)
    return s if len(s) <= limit else s[:limit - 3] + "..."


def canon(name):
    """the retail object of a per-function copy or a host alias (`fn__lbl_3_bss_A2454`, `lbl__fzgx_owner`)"""
    if name.endswith("__fzgx_owner"):
        name = name[:-len("__fzgx_owner")]
    m = re.match(r"^.+?__(?:fzgx_obj_)?(lbl_\w+)$", name)
    return m.group(1) if m and "__fzgx_offset_" not in name else name


def record_of(field):
    """the record a member belongs to: its tag, else its typedef name (`OrdTblWork`), else ''"""
    try:
        p = field.semantic_parent
        if p is None:
            return ""
        n = p.spelling
        if n and "unnamed" not in n and "anonymous" not in n:
            return n
        t = p.type.spelling
        t = re.sub(r"^(?:struct|union) ", "", t)
        return "" if ("unnamed" in t or "anonymous" in t) else t
    except Exception:   # noqa: BLE001
        return ""


def key_of(e):
    """`m:Record.member` or `g:global` for a member/global access, else None (locals and parameters have no key)"""
    e = unwrap(e)
    if e is None:
        return None
    if e.kind == K.MEMBER_REF_EXPR:
        d = e.referenced
        return "m:%s.%s" % (record_of(d) if d is not None else "", e.spelling)
    if e.kind == K.DECL_REF_EXPR:
        d = e.referenced
        if d is not None and d.kind == K.VAR_DECL and d.semantic_parent is not None and d.semantic_parent.kind != K.FUNCTION_DECL:
            return "g:" + canon(e.spelling)
    if e.kind == K.ARRAY_SUBSCRIPT_EXPR:
        ks = kids(e)
        return key_of(ks[0]) if ks else None
    return None


def keys_in(e):
    """the member/global keys an expression reads, leaf accesses only (`lbl->cur`: `cur`, not the pointer `lbl` it goes through)"""
    out = []

    def walk(n):
        if n.kind == K.MEMBER_REF_EXPR or (n.kind == K.DECL_REF_EXPR and key_of(n)):
            k = key_of(n)
            if k and k not in out:
                out.append(k)
            return
        for ch in n.get_children():
            walk(ch)
    walk(e)
    return out


def params_in(e):
    return [n.spelling for n in e.walk_preorder() if n.kind == K.DECL_REF_EXPR and n.referenced is not None
            and n.referenced.kind == K.PARM_DECL]


def is_int_param(p):
    return p.type.get_canonical().kind in INTEGRAL


def inroot(c):
    f = c.location.file
    return f is not None and f.name.startswith(ROOT_S)


# --------------------------------------------------------------------------- text discovery (cheap, tree-wide)

HEAD = re.compile(r"^((?:static\s+|inline\s+|extern\s+)*[A-Za-z_][\w \t\*]*?)\b([A-Za-z_]\w*)\s*\(([^;{}()]*)\)\s*\{[ \t]*$", re.M)
RET0 = re.compile(r"return\s*\(?\s*(?:NULL|0|\(\s*void\s*\*\s*\)\s*0|0L)\s*\)?\s*;")


def body_of(t, i):
    d, j, n = 1, i, len(t)
    while j < n and d:
        ch = t[j]
        if ch == "{":
            d += 1
        elif ch == "}":
            d -= 1
        j += 1
    return t[i:j - 1]


def split_params(s):
    out = []
    for a in s.split(","):
        a = a.strip()
        if a and a != "void":
            names = re.findall(r"[A-Za-z_]\w*", a)
            if names:
                out.append((names[-1], "*" in a, a))
    return out


def discover_candidates(texts):
    """{(path, function): [integer parameter names]} for the functions shaped like a bump allocator in their text: a pointer or
    address result, `return 0/NULL`, a relational test with an integer parameter, and an update of something by that parameter"""
    out = {}
    for path, t in texts.items():
        if "return" not in t:
            continue
        for m in HEAD.finditer(t):
            ret, name = m.group(1), m.group(2)
            if name in ("if", "while", "for", "switch") or not ("*" in ret or re.search(r"\b(?:uptr|u32|s32|int)\b", ret)):
                continue
            body = body_of(t, m.end())
            if body.count("\n") > 90 or not RET0.search(body):
                continue
            found = []
            for p, isptr, decl in split_params(m.group(3)):
                if isptr or not re.search(r"\b(?:u8|u16|u32|s8|s16|s32|int|unsigned|size_t|long|uptr|sptr)\b", decl):
                    continue
                rel = re.search(r"if\s*\([^{};]*(?:[<>]=?)[^{};]*\b%s\b[^{};]*\)|if\s*\([^{};]*\b%s\b[^{};]*(?:[<>]=?)[^{};]*\)" % (p, p), body)
                upd = re.search(r"(?:\+=|-=)\s*\(?\s*(?:\([\w ]+\)\s*)?%s\b|=\s*[^;=]*[+-]\s*%s\b" % (p, p), body)
                if rel and upd:
                    found.append(p)
            if found:
                out.setdefault((path, name), []).extend(found)
    return out


# --------------------------------------------------------------------------- extraction (one parse)


class FnState:
    """per function: the state of each parameter while the body is walked in source order: ('p', index, derived) while it still holds
    the caller's value, ('c', value) after an assignment of a constant, ('o',) after anything else"""

    def __init__(self, c):
        self.name = c.spelling
        self.params = [a.spelling for a in c.get_arguments()]
        self.state = {n: ("p", i, False) for i, n in enumerate(self.params) if n}
        self.ints = {a.spelling: is_int_param(a) for a in c.get_arguments() if a.spelling}


class Extractor:
    def __init__(self, tu, path, watch, callees, allocs):
        self.tu, self.path = tu, path
        self.watch, self.callees, self.allocs = watch, callees, allocs
        self.stores, self.calls, self.defs = [], [], {}
        self.ord = collections.Counter()
        self.fs = None

    # classification of a value expression: ('c', value, has_sizeof) | ('p', index, derived) | ('k', key) | ('o',)
    def classify(self, e):
        v = const_of(e)
        if v is not None:
            return ("c", v, "sizeof" in src_text(e, 400))
        u = unwrap(e)
        ps = [p for p in params_in(e) if p in self.fs.state]
        if ps:
            st = self.fs.state[ps[0]]
            direct = u is not None and u.kind == K.DECL_REF_EXPR
            if st[0] == "p":
                return ("p", st[1], st[2] or not direct)
            if st[0] == "c" and direct:
                return ("c", st[1], True)
            return ("o",)
        k = key_of(u) if u is not None else None
        if k:
            return ("k", k)
        ks = keys_in(e)
        return ("k", ks[0]) if ks else ("o",)

    def run(self):
        for c in self.tu.cursor.get_children():
            if c.kind == K.FUNCTION_DECL and c.is_definition() and inroot(c):
                self.fs = FnState(c)
                self.defs[c.spelling] = (c.location.file.name[len(ROOT_S):], c.location.line, len(self.fs.params))
                self.visit(c, [])

    def site(self, n, tag):
        f = n.location.file
        fname = f.name[len(ROOT_S):] if f is not None and f.name.startswith(ROOT_S) else (f.name if f else "")
        base = (self.fs.name, tag)
        self.ord[base] += 1
        return fname, n.location.line, self.ord[base]

    def visit(self, n, anc):
        k = n.kind
        after = None
        if k in BINOPS:
            op = op_of(n)
            ks = kids(n)
            if op in ("Assign", "AddAssign", "SubAssign", "OrAssign", "AndAssign") and len(ks) == 2:
                lhs = unwrap(ks[0])
                lk = key_of(lhs)
                if lk and op == "Assign" and lk in self.watch:
                    f, line, o = self.site(n, "s:" + lk)
                    self.stores.append(dict(fn=self.fs.name, file=f, line=line, ord=o, key=lk, cls=self.classify(ks[1]),
                                            text=src_text(ks[1], 80)))
                if lhs is not None and lhs.kind == K.DECL_REF_EXPR and lhs.referenced is not None \
                        and lhs.referenced.kind == K.PARM_DECL and lhs.spelling in self.fs.state:
                    name = lhs.spelling
                    if op == "Assign":
                        cls = self.classify(ks[1])
                        mine = name in params_in(ks[1])
                        if cls[0] == "c":
                            after = (name, ("c", cls[1]))
                        elif mine and cls[0] == "p":
                            after = (name, ("p", cls[1], True))
                        else:
                            after = (name, ("o",))
        elif k == K.CALL_EXPR and n.spelling in (self.callees | self.allocs):
            ks = [a for a in n.get_arguments()]
            f, line, o = self.site(n, "c:" + n.spelling)
            rec = dict(fn=self.fs.name, file=f, line=line, ord=o, callee=n.spelling, args=[self.classify(a) for a in ks],
                       argtext=[src_text(a, 80) for a in ks])
            if n.spelling in self.allocs:
                rec["sizeof"] = [[t[0], t[1]] for a in ks[:1] for t in sizeof_types(a)]
                rec["fate"] = fate_of(n, anc)
            self.calls.append(rec)
        for ch in n.get_children():
            self.visit(ch, anc + [n])
        if after:
            self.fs.state[after[0]] = after[1]


def sizeof_types(e):
    """[(type name, size)] of every sizeof in an expression, in this parse's layout"""
    out = []
    for n in e.walk_preorder():
        if n.kind == K.CXX_UNARY_EXPR:
            ks = list(n.get_children())
            if ks:
                t = ks[0].type
                try:
                    out.append((re.sub(r"^(?:struct|union) ", "", t.spelling), t.get_size()))
                except Exception:   # noqa: BLE001
                    pass
    return out


def _null_test(cond, target):
    """'then' when `cond` is true exactly when `target` is NULL, 'else' when it is true when it is not, None when it does not test it"""
    t = re.escape(target)
    z = r"(?:NULL|0)(?![\w.])"
    if re.search(r"(?<![\w.>\]])%s\s*==\s*%s|%s\s*==\s*%s(?![\w\[(.>-])|!\s*%s(?![\w\[(.>-])" % (t, z, z, t, t), cond):
        return "then"
    if re.search(r"(?<![\w.>\]])%s\s*!=\s*%s|%s\s*!=\s*%s(?![\w\[(.>-])|(?<![\w.>\]])%s(?![\w\[(.>-])" % (t, z, z, t, t), cond):
        return "else"
    return None


def fate_of(call, anc):
    """What the caller does when the allocator returns NULL: (`silent` | `reported` | `unchecked` | `passed`, the test).
    The result is followed to the variable or member it is stored in (`v = f(); node->slot[i] = f();`), the first `if` from the call on
    whose condition tests it decides, and the branch taken when it is NULL is searched for a reporting call."""
    i = len(anc) - 1
    while i >= 0 and anc[i].kind in WRAP:
        i -= 1
    p = anc[i] if i >= 0 else None
    fn = next((a for a in anc if a.kind == K.FUNCTION_DECL), None)
    if p is None or fn is None or p.kind in (K.RETURN_STMT, K.CALL_EXPR):
        return ("passed", "")
    h = call.hash
    target = None
    if p.kind == K.VAR_DECL:
        target = p.spelling
    elif p.kind in BINOPS and op_of(p) == "Assign":
        ks = kids(p)
        if len(ks) == 2 and any(x.hash == h for x in ks[1].walk_preorder()):
            target = src_text(ks[0], 80)
    start = call.extent.start.offset
    for x in sorted((x for x in fn.walk_preorder() if x.kind == K.IF_STMT), key=lambda x: x.extent.start.offset):
        ch = list(x.get_children())
        if len(ch) < 2 or ch[0].extent.end.offset < start:
            continue
        cond = src_text(ch[0], 300)
        in_cond = any(y.hash == h for y in ch[0].walk_preorder())
        t = _null_test(cond, target) if target else None
        if t is None and in_cond:
            t = _null_test(cond, src_text(call, 120))
        if t is None:
            continue
        branch = ch[1] if t == "then" else (ch[2] if len(ch) > 2 else None)
        if branch is not None and any(b.kind == K.CALL_EXPR and REPORT_RE.match(b.spelling or "") for b in branch.walk_preorder()):
            return ("reported", cond)
        return ("silent", cond)
    return ("unchecked", "")


class AllocFinder:
    """Confirms the candidate allocators of one file on the AST: their parameter, capacity keys, update keys and refusal path"""

    def __init__(self, tu, path, names):
        self.tu, self.path, self.names = tu, path, names
        self.out = {}

    def run(self):
        for c in self.tu.cursor.get_children():
            if c.kind == K.FUNCTION_DECL and c.is_definition() and inroot(c) and c.spelling in self.names:
                r = self.one(c)
                if r:
                    self.out[c.spelling] = r

    @staticmethod
    def align(body, pname):
        """the rounding the allocator applies to its size parameter (`size = (size + 7) & ~7u`: 8), 1 when it has none"""
        for n in body:
            if n.kind in BINOPS and op_of(n) == "Assign":
                ks = kids(n)
                lhs = unwrap(ks[0]) if len(ks) == 2 else None
                if lhs is not None and lhs.kind == K.DECL_REF_EXPR and lhs.spelling == pname:
                    m = re.search(r"\(\s*\(?\s*\w+\s*\+\s*(0x[0-9A-Fa-f]+|\d+)\s*\)\s*&\s*~\s*\(?\s*(0x[0-9A-Fa-f]+|\d+)", src_text(ks[1], 160)) \
                        or re.search(r"\(\s*\w+\s*\+\s*(0x[0-9A-Fa-f]+|\d+)\s*\)\s*&\s*~\s*\(?\s*(0x[0-9A-Fa-f]+|\d+)", src_text(ks[1], 160))
                    if m and int(m.group(1), 0) == int(m.group(2), 0) and (int(m.group(1), 0) + 1) & int(m.group(1), 0) == 0:
                        return int(m.group(1), 0) + 1
        return 1

    def one(self, fn):
        rt = fn.result_type
        if rt.get_canonical().kind != ci.TypeKind.POINTER and rt.spelling not in ("uptr", "sptr"):
            return None             # an allocator hands out a pointer (or an address); a seek or a clamp returns a status
        args = list(fn.get_arguments())
        pnames = {a.spelling: i for i, a in enumerate(args) if a.spelling and is_int_param(a)}
        if not pnames:
            return None
        body = list(fn.walk_preorder())
        upd = {}                        # key -> parameter index that updates it
        for n in body:
            if n.kind in BINOPS and op_of(n) in ("AddAssign", "SubAssign", "Assign"):
                ks = kids(n)
                if len(ks) == 2:
                    lk = key_of(ks[0])
                    ps = [p for p in params_in(ks[1]) if p in pnames]
                    if lk and ps and (op_of(n) != "Assign" or lk in keys_in(ks[1]) or lk.startswith("m:") or lk.startswith("g:")):
                        upd[lk] = pnames[ps[0]]
        for n in body:
            if n.kind != K.IF_STMT:
                continue
            ch = list(n.get_children())
            if len(ch) < 2:
                continue
            for b in ch[0].walk_preorder():
                if b.kind != K.BINARY_OPERATOR or op_of(b) not in REL_OPS:
                    continue
                sides = kids(b)
                if len(sides) != 2:
                    continue
                for ps_side, cap_side in ((sides[0], sides[1]), (sides[1], sides[0])):
                    pp = [p for p in params_in(ps_side) if p in pnames]
                    if not pp or [p for p in params_in(cap_side) if p in pnames]:
                        continue
                    capk, pk = keys_in(cap_side), keys_in(ps_side)
                    if not capk:
                        continue
                    updk = [k for k in upd if upd[k] == pnames[pp[0]]]
                    if not [k for k in updk if k in capk or k in pk]:
                        continue
                    refuse = any((r.kind == K.RETURN_STMT and (not kids(r) or is_null(kids(r)[0])))
                                 or (r.kind in BINOPS and op_of(r) == "Assign" and len(kids(r)) == 2 and is_null(kids(r)[1]))
                                 for r in ch[1].walk_preorder())
                    if not refuse:
                        continue
                    reports = any(r.kind == K.CALL_EXPR for r in ch[1].walk_preorder())
                    return dict(align=self.align(body, pp[0]), name=fn.spelling, file=fn.location.file.name[len(ROOT_S):], line=fn.location.line, pidx=pnames[pp[0]],
                                cap=capk, used=pk, upd=sorted(updk), reports=reports)
        return None


# --------------------------------------------------------------------------- driver


class Tree:
    def __init__(self, files, port):
        self.files = files
        self.texts = {}
        for f in files:
            try:
                self.texts[f] = (ROOT / f).read_text("utf-8", "replace")
            except OSError:
                pass
        common = portflags.clang_front(port) + ["-I", str(ROOT / "include"), "-I", str(ROOT / "build/GFZE01/include"),
                                                "-I", str(port / "build/probe/include"), *portflags.version_defines("GFZE01"),
                                                "-ferror-limit=0", "-w"]
        self.args = {"h": ["--target=aarch64-none-elf"] + common, "r": ["--target=powerpc-none-eabi"] + common}
        self.idx = ci.Index.create()
        self.cache = {}

    def parse(self, f, tgt):
        return self.idx.parse(str(ROOT / f), args=self.args[tgt] + ["-I", str((ROOT / f).parent)], options=0)

    def mentions(self, names, modules=None):
        """files whose text names one of `names` as a whole word (of the given module directories only: a pool and its users live
        in one module, and a member name like `offset` is in every file of the others)"""
        if not names:
            return []
        rx = re.compile(r"\b(?:%s)\b" % "|".join(re.escape(n) for n in sorted(names)))
        return [f for f, t in self.texts.items() if (modules is None or module_of(f) in modules) and rx.search(t)]

    def extract(self, f, watch, callees, allocs):
        """{'h': Extractor, 'r': Extractor} of a file (None when a parse fails)"""
        out = {}
        for tgt in ("h", "r"):
            try:
                tu = self.parse(f, tgt)
                ex = Extractor(tu, f, watch, callees, allocs)
                ex.run()
                out[tgt] = ex
            except Exception as e:  # noqa: BLE001 - one odd construct must not drop the tree
                print("extract error %s %s: %r" % (f, tgt, e), file=sys.stderr)
                return None
        return out


def module_of(f):
    p = rel_name(f).split("/")
    return "/".join(p[:3]) if p[:2] == ["src", "rel"] else "/".join(p[:2])


def is_regional(f):
    return f.endswith("_regional.c") or "/regfrag/" in f


def rel_name(f):
    return C.rel(str(ROOT / f)) or f


def discover_allocators(tree):
    cands = discover_candidates(tree.texts)
    byfile = collections.defaultdict(set)
    for (f, name), _ in cands.items():
        byfile[f].add(name)
    allocs = {}
    for f, names in sorted(byfile.items()):
        try:
            tu = tree.parse(f, "h")
        except Exception as e:  # noqa: BLE001
            print("parse error %s: %r" % (f, e), file=sys.stderr)
            continue
        af = AllocFinder(tu, f, names)
        af.run()
        try:
            afr = AllocFinder(tree.parse(f, "r"), f, names)
            afr.run()
        except Exception:   # noqa: BLE001
            afr = None
        for name, r in af.out.items():
            r["align_h"] = r.pop("align")
            r["align_r"] = afr.out[name]["align"] if afr and name in afr.out else 1
            r["unit"] = f
            r["regional"] = is_regional(rel_name(f))
            allocs[(f, name)] = r
    return allocs


def gather(tree, allocs):
    """Facts by rounds: the capacity keys of every allocator, the stores into them, the functions whose parameters feed them and
    the call sites of those functions, and the call sites of the allocators. Returns (stores, calls, defs) per target."""
    watch = set()
    modules = {module_of(a["unit"]) for a in allocs.values()}
    for a in allocs.values():
        watch.update(a["cap"])
    callees, allocnames = set(), {a["name"] for a in allocs.values()}
    done = {}
    stores = {"h": {}, "r": {}}
    calls = {"h": {}, "r": {}}
    defs = {}
    for rnd in range(MAX_ROUNDS):
        names = {k.split(".", 1)[-1] if k.startswith("m:") else k[2:] for k in watch} | callees | allocnames
        files = sorted(tree.mentions(names, modules))
        grew = False
        for f in files:
            prev = done.get(f)
            if prev is not None:
                fresh = names - prev
                if not fresh or not re.search(r"\b(?:%s)\b" % "|".join(re.escape(n) for n in sorted(fresh)), tree.texts[f]):
                    done[f] = names
                    continue
            ex = tree.extract(f, watch, callees, allocnames)
            if ex is None:
                continue
            done[f] = names
            for tgt, e in ex.items():
                for s in e.stores:
                    stores[tgt][(s["file"], s["fn"], s["key"], s["ord"], f)] = dict(s, unit=f)
                for c in e.calls:
                    calls[tgt][(c["file"], c["fn"], c["callee"], c["ord"], f)] = dict(c, unit=f)
                for n, d in e.defs.items():
                    defs.setdefault((f, n), d)
        # follow what the stores and the calls found: copies add capacity keys, parameters add functions to look for
        for tgt in ("h", "r"):
            for s in stores[tgt].values():
                if s["cls"][0] == "k" and s["cls"][1] not in watch:
                    watch.add(s["cls"][1])
                    grew = True
                elif s["cls"][0] == "p" and s["fn"] not in callees:
                    callees.add(s["fn"])
                    grew = True
            for c in calls[tgt].values():
                if c["callee"] in callees:
                    for a in c["args"]:
                        if a[0] == "p" and c["fn"] not in callees:
                            callees.add(c["fn"])
                            grew = True
                        elif a[0] == "k" and a[1] not in watch:
                            watch.add(a[1])
                            grew = True
        if not grew:
            break
    return stores, calls, defs


def compat(alloc, f):
    """a store or a definition of a PAL/JP unit only belongs to a pool defined in that same unit (the E build never sees it), and the
    E units only to E pools"""
    return (rel_name(f) == rel_name(alloc["unit"])) if alloc["regional"] else not is_regional(rel_name(f))


def resolve(tgt, alloc, stores, calls):
    """The capacity sources of an allocator in one target: [dict(kind, file, fn, line, value, via, init)]"""
    seen_k, seen_p = set(), set()
    queue = list(alloc["cap"])
    pq = []
    out = []
    while queue or pq:
        while queue:
            key = queue.pop()
            if key in seen_k:
                continue
            seen_k.add(key)
            for s in stores[tgt].values():
                if s["key"] != key or s["fn"] == alloc["name"] or not compat(alloc, s["unit"]):
                    continue
                cls = s["cls"]
                if cls[0] == "c" and cls[1] != 0:
                    out.append(dict(kind="store", file=s["file"], fn=s["fn"], line=s["line"], value=cls[1], text=s["text"],
                                    key=key, init=s["fn"], sizeof=cls[2], unit=s["unit"]))
                elif cls[0] == "k":
                    queue.append(cls[1])
                elif cls[0] == "p":
                    pq.append((s["fn"], cls[1], 0, s["fn"], s["unit"]))
        while pq:
            fn, idx, depth, init, iunit = pq.pop()
            if (fn, idx) in seen_p or depth > MAX_PARAM_DEPTH:
                continue
            seen_p.add((fn, idx))
            for c in calls[tgt].values():
                if c["callee"] != fn or len(c["args"]) <= idx:
                    continue
                if is_regional(rel_name(c["unit"])) and not compat(alloc, c["unit"]):
                    continue
                a = c["args"][idx]
                if a[0] == "c" and a[1] != 0:
                    out.append(dict(kind="call", file=c["file"], fn=c["fn"], line=c["line"], value=a[1], text=c["argtext"][idx],
                                    key="", init=init, sizeof=a[2], unit=c["unit"]))
                elif a[0] == "p":
                    pq.append((c["fn"], a[1], depth + 1, init, iunit))
                elif a[0] == "k":
                    queue.append(a[1])
    return out


def fmt(n):
    return "-" if n is None else "0x%X" % n


def evaluate(tree, allocs, stores, calls):
    rows, pools = [], []
    for (f, name), al in sorted(allocs.items()):
        src = {t: resolve(t, al, stores, calls) for t in ("h", "r")}
        # callers: both parses of the same site
        cl = []
        # a PAL/JP unit redefines some functions of the E units: for a pool of the PAL/JP units, the E version of such a caller is not
        # part of that build
        redefined = {c["fn"] for c in calls["h"].values() if c["callee"] == name and is_regional(rel_name(c["unit"]))}
        for key, c in sorted(calls["h"].items()):
            if c["callee"] != name:
                continue
            if is_regional(rel_name(c["unit"])) and not al["regional"] and rel_name(c["unit"]) != rel_name(al["unit"]):
                continue
            if al["regional"] and not is_regional(rel_name(c["unit"])) and c["fn"] in redefined:
                continue
            r = calls["r"].get(key)
            if len(c["args"]) <= al["pidx"]:
                continue
            ha = c["args"][al["pidx"]]
            ra = r["args"][al["pidx"]] if r and len(r["args"]) > al["pidx"] else None
            hv = ha[1] if ha[0] == "c" else None
            rv = ra[1] if ra and ra[0] == "c" else None
            # the bytes the allocator takes from the pool: its own rounding is part of the cost (host rounds to 8, retail does not)
            hv = -(-hv // al["align_h"]) * al["align_h"] if hv else hv
            rv = -(-rv // al["align_r"]) * al["align_r"] if rv else rv
            types = []
            for i, (tn, hs) in enumerate(c.get("sizeof", [])):
                rs = r["sizeof"][i][1] if r and i < len(r.get("sizeof", [])) and r["sizeof"][i][0] == tn else None
                types.append((tn, hs, rs))
            cl.append(dict(file=c["file"], fn=c["fn"], line=c["line"], hv=hv, rv=rv, types=types, fate=c["fate"],
                           arg=c["argtext"][al["pidx"]], unit=c["unit"]))
        ratios = [x["hv"] / x["rv"] for x in cl if x["hv"] and x["rv"]]
        known = [x for x in cl if x["hv"] and x["rv"]]
        pool = dict(alloc=name, file=al["file"], unit=f, keys=al["cap"], reports=al["reports"], callers=len(cl), known=len(known),
                    align=[al["align_h"], al["align_r"]],
                    callers_detail=[dict(file=x["file"], fn=x["fn"], host=x["hv"], retail=x["rv"], fate=x["fate"][0],
                                         types=[list(y) for y in x["types"]]) for x in cl],
                    unknown=len(cl) - len(known), max_ratio=max(ratios) if ratios else None,
                    sources_r=sorted((s["file"], s["fn"], s["value"]) for s in src["r"]),
                    sources_h=sorted((s["file"], s["fn"], s["value"]) for s in src["h"]))
        pools.append(pool)
        if not src["r"] or not ratios:
            continue
        rmin = min(s["value"] for s in src["r"])
        hmin = min((s["value"] for s in src["h"]), default=None)
        site = sorted(src["r"], key=lambda s: (s["file"], s["fn"], s["line"]))[0]
        init = site["init"]
        base = os.path.basename(rel_name(al["file"]))
        detail = "%s -> %s in %s" % (init if site["kind"] == "call" else "store in " + init, name, base)
        mx = max(ratios)
        pool["scale"] = (hmin / rmin) if hmin else None
        worst = sorted({(tn, hs, rs) for x in known for (tn, hs, rs) in x["types"] if rs and hs > rs}, key=lambda t: (-t[1] / t[2], t[0]))
        types_txt = ", ".join("%s %s -> %s" % (tn, fmt(rs), fmt(hs)) for tn, hs, rs in worst[:4]) or "sizes of the arguments"
        lit = "%s = %s (retail %s)" % (site["text"], fmt(site["value"]), "no sizeof" if not site["sizeof"] else "sizeof expression")
        where = "%s at %s:%d" % (("call" if site["kind"] == "call" else "store") + " of `%s`" % init, site["file"], site["line"])
        if al["regional"] and not is_regional(rel_name(site["unit"])):
            where += ", inferred for PAL/JP from the GFZE01 site: their `_prolog` has no source in the tree"
        initdef = [rel_name(s["unit"]) for s in src["h"] + src["r"] if s["kind"] == "store"] + [rel_name(al["unit"])]
        a0 = dict(file=site["file"], line=site["line"], fn=site["fn"], alloc_file=rel_name(al["file"]), init_files=sorted(set(initdef)))
        if hmin is None:
            rows.append(dict(a0, cls="P-cap", detail=detail, rank="INFO",
                             msg="the host capacity of `%s` (retail literal %s, %s) is not a literal on the host: host-sized by "
                                 "computation, not checked" % (name, fmt(rmin), where)))
            continue
        scale = hmin / rmin
        if mx <= scale * 1.0001:
            rows.append(dict(a0, cls="P-cap", detail=detail, rank="INFO",
                             msg="pool of `%s` (%s): host capacity %s against retail %s (x%.2f), largest allocation ratio x%.2f (%s): "
                                 "covered" % (name, where, fmt(hmin), fmt(rmin), scale, mx, types_txt)))
            continue
        late = [x for x in known if x["hv"] / x["rv"] > scale * 1.0001]
        fates = collections.Counter(x["fate"][0] for x in late)
        silent = fates.get("silent", 0)
        # the allocator's own rounding (the host rounds every request up to 8) is not a record growing
        grown = [x for x in late if any(hs > rs for _, hs, rs in x["types"] if rs)]
        if scale <= 1.0001 and silent and grown and not al["reports"]:
            rank = "HIGH"
        elif not grown:
            rank = "LOW"
        else:
            rank = "MED"
        note = ("; only the allocator's 8-byte rounding exceeds the capacity" if rank == "LOW" else "") + \
               ("; the allocator reports its refusals on the host" if al["reports"] else "")
        rows.append(dict(a0, cls="P-cap", detail=detail, rank=rank,
                         msg="capacity literal %s of the pool of `%s` (%s): host capacity %s (x%.2f of retail's), but its callers allocate "
                             "records of up to x%.2f their retail size (%s); %d of %d callers over the capacity (%s)%s"
                             % (lit, name, where, fmt(hmin), scale, mx, types_txt, len(late), len(known),
                                ", ".join("%d %s" % (v, k) for k, v in sorted(fates.items())), note)))
        seen = set()
        for x in sorted(late, key=lambda x: (x["file"], x["fn"], x["line"])):
            if x["fate"][0] != "silent" or al["reports"]:
                continue
            tn = "/".join(sorted({t[0] for t in x["types"] if t[2] and t[1] > t[2]})) or "bytes"
            kk = (x["file"], x["fn"], tn)
            if kk in seen:
                continue
            seen.add(kk)
            rows.append(dict(file=x["file"], line=x["line"], fn=x["fn"], alloc_file=rel_name(al["file"]), init_files=[], cls="P-silent", detail="%s in %s %s" % (name, base, tn), rank="LOW",
                             msg="`%s` takes `%s` from the pool of `%s` (capacity x%.2f of retail's, record x%.2f) and drops the work "
                                 "without a report when it is NULL (`%s`)" % (x["fn"], x["arg"], name, scale, x["hv"] / x["rv"], x["fate"][1])))
    return rows, pools


def load_triage(path):
    p = Path(path)
    if not p.exists():
        return []
    out = json.loads(p.read_text())
    for r in out:
        if not r.get("why") or r.get("rank") not in ("HIGH", "MED", "LOW"):
            raise SystemExit("poolcap_triage: every entry needs a `why` and the `rank` it was written for (a row that comes back at "
                             "a higher rank is a regression the entry must not hide): %r" % (r,))
    return out


def main():
    port = Path(opt("--port") or os.environ.get("FZGX_PORT") or ROOT / ".fzgx/portable/port").resolve()
    valued = {"--only", "--jobs", "--json", "--md", "--rev", "--triage", "--port"}
    explicit = [a for i, a in enumerate(sys.argv[1:], 1) if a.endswith(".c") and sys.argv[i - 1] not in valued]
    files = C.source_files([], data=False)
    tree = Tree(files, port)
    allocs = discover_allocators(tree)
    stores, calls, _defs = gather(tree, allocs)
    rows, pools = evaluate(tree, allocs, stores, calls)
    for r in rows:
        r["file"] = rel_name(r["file"]) if r["file"] else r["file"]
        r["sev"] = SEV[r["rank"]]
    only = opt("--only")
    if only:
        rows = [r for r in rows if only in r["file"] or only in r["fn"] or only in r["detail"]]
    if explicit:
        rows = [r for r in rows if r["file"] in explicit]
    triage = [] if "--no-triage" in sys.argv else load_triage(opt("--triage", HERE / "poolcap_triage.json"))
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
    for r in rows:
        r["key"] = "%s|%s|%s|%s" % (r["cls"], r["file"], r["fn"], r["detail"])
    rows.sort(key=lambda r: (RANK[r["rank"]], r["cls"], r["file"], r["fn"], r["detail"]))
    counts = collections.Counter(r["rank"] for r in rows)
    show_all = "--all" in sys.argv
    shown = tuple(RANK) if show_all else ("HIGH", "MED")
    for r in rows:
        if r["rank"] in shown:
            print("%-8s %-9s %s:%d %s: %s" % (r["rank"], r["cls"], r["file"], r["line"], r["fn"], r["msg"]))
    print(", ".join("%s %d" % (k, counts.get(k, 0)) for k in RANK))
    print("files %d, allocators %d (%d with a literal capacity), caller sites %d" % (
        len(files), len(allocs), sum(1 for p in pools if p["sources_r"]), sum(p["callers"] for p in pools)))
    if "--list" in sys.argv or show_all:
        print("\nallocators (capacity keys; retail / host literals; callers with a constant size / without):")
        for p in pools:
            print("  %s (%s): %s; retail %s; host %s; callers %d/%d%s%s" % (
                p["alloc"], p["file"], ", ".join(k[2:] for k in p["keys"]),
                ", ".join("%s %s %s" % (a, b, fmt(c)) for a, b, c in p["sources_r"]) or "no literal",
                ", ".join("%s %s %s" % (a, b, fmt(c)) for a, b, c in p["sources_h"]) or "none",
                p["known"], p["unknown"], "; max ratio x%.2f" % p["max_ratio"] if p["max_ratio"] else "",
                "; reports its refusals on the host" if p["reports"] else ""))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps({"counts": dict(counts), "pools": pools, "findings": rows}, indent=1, default=list) + "\n")
    if opt("--md"):
        md = ["# poolcap_audit (tools/portable/poolcap_audit.py)", ""]
        md += ["- %s: %d" % (k, counts.get(k, 0)) for k in RANK]
        for rk in ("HIGH", "MED", "LOW", "triaged"):
            md += ["", "## " + rk, "", "| file:line | function | class | what |", "|---|---|---|---|"]
            md += ["| %s:%d | %s | %s | %s |" % (r["file"], r["line"], r["fn"], r["cls"], r["msg"].replace("|", "\\|"))
                   for r in rows if r["rank"] == rk]
        Path(opt("--md")).write_text("\n".join(md) + "\n")


if __name__ == "__main__":
    main()
