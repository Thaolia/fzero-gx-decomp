#!/usr/bin/env python3
"""A constant that reaches the index of a table larger than the table (the M-149 class, r740).

M-149 (console, race load): `fn_1_34E08` (game.c) sets `count = 50` for a custom machine and stores it in `lbl_1_bss_26B5C[0]`; the
array element is passed to `fn_1_7F518(s16 car_type, ...)`, which reads `((uptr *)lbl_1_data_1F4FC)[car_type]`, a table of 41 names.
On retail entry 50 is the 10th word of the NEXT object in `.data` (a code address: `strcpy` copies garbage, the archive is not found,
the race goes on); the port links each object alone, entry 50 is the next object in memory (`"fats"`), and `strcpy` reads 8 ASCII bytes
as a pointer. The value 50 is written in one function, stored in a global array, read in a loop of another function and used as an
index in a third, behind a cast that erases the extent: GCC's -Warray-bounds sees none of it (no constant at the subscript),
`idxunder_audit` (class 27) looks for `E - K` below 0, `rawgaps` / `extsize` for constant offsets past a declared view.

What this audit does (libclang, host parse): a flow-insensitive, name-based VALUE SET of small integer literals (0 to 0xFFFF).
  nodes   a global (`G:name`; a static one carries its file), an automatic or a parameter (`L:file:function:name`), the n-th parameter of
          a function (`P:callee:n`), the result of a function (`R:callee`); a MEMBER is no node (r740: the nodes `Record.field` shared by every
          instance of a record, and every anonymous record, carried the literals of unrelated objects: 78 of 171 rows came from them);
  sources a literal assigned to a node (`x = 50`, `int x = 50`, `x = c ? 50 : y`, an enumerator), passed as the n-th argument of a call
          to a function defined in the tree, or returned;
  edges   `a = b` / `T a = b` / `a[k] = b` (the nodes the right-hand side reads through casts, `?:`, parentheses and
          array elements), call argument -> parameter, `return b` -> `R:callee`;
  sinks   `T[e]` where the base (casts and parentheses stripped) is an array object of known extent and `e` reads one node (a plain
          variable, array element, member or call result): the bytes reached are `(v + 1) * stride` with `stride` the size of the
          accessed element (the cast `((uptr *)tbl)[e]` changes it), the object holds `N * sizeof(element)` bytes;
  rows    a literal `v` of the value set of the index node with `(v + 1) * stride > bytes`.
Ranks: proved = the literal is assigned in the sink's own function and the function never compares the index node with anything
(no bound test); likely = the literal reaches the node through one or more edges and no function that reads the sink compares it;
sentinel = every offending value is a conventional none marker (0x7F, 0x80, 0xFF, 0x7FFF, 0x8000, 0xFFFF), listed with --all;
a trailing array member (`T entries[1];` last in its record) is the flexible-array idiom and no sink;
guarded = the sink's function compares the index node (`if (id > 40)`, a clamp, `!= 5`, `== 0`) somewhere: listed with --all, not an open row;
triaged = a row of tools/portable/idxext_triage.json ([{file, fn?, table?, why}], `fn` a name or a list of names, `why` mandatory), or (r820) a row of a
PAL/JP fragment whose USA twin (or a sibling fragment) was closed so and whose function text is identical with the same source of the literal (`twin_inherit`).
Flow-insensitive: `x = 50; if (x < 41) T[x]` is guarded, `x = 50; ...; x = 0; T[x]` is not told apart (a person reads the row).
Not seen: arithmetic on the way (`x + 1`), a value that comes from data (a file, a table initialiser: the M-149 table of car types
is data too, only the literal 50 is code), a value stored in or read from a member (`p->count = 50` ... `tbl[p->count]`), a callee that writes through a pointer argument, a table reached through a pointer variable (extent unknown), `switch` cases, negative
literals (`-1` sentinels: idxunder_audit's class).

  python3 tools/portable/idxext_audit.py [FILE.c ...] [--only SUBSTR (rows of the matching files; the scan is the whole tree)] [--jobs N] [--rev REV] [--all] [--check] [--json OUT]
        [--triage F | --no-triage] [--no-scan-cache]
  --all     also the guarded and triaged rows
  --check   exit status 1 when an untriaged proved/likely row is shown (default 0: the rows are a report)
Validated: `--rev 08f38303` (the tree before M-149's host guard) reports `fn_1_7F518` (car.c: the literal 50 of `fn_1_34E08` reaches
`lbl_1_data_1F4FC`, 41 entries, through `count`, `lbl_1_bss_26B5C[0]` and the first argument); on HEAD the same sink is `guarded`
(`fzgx_car_name` compares the index). The tree (HEAD, 483 sources, 2 workers): 5,948 sinks, no open row; 43 rows closed in the triage
file with their reason (30 in objects the port drops, flow-insensitive false paths, one view smaller than its object) and 14 `guarded`.
"""
import ctypes
import json
import os
import shutil
import subprocess
import sys
import tempfile
from collections import defaultdict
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
    if not rev or os.environ.get("IDXEXT_REV_CHILD"):
        return
    live = Path.cwd().resolve()
    tmp = Path(tempfile.mkdtemp(prefix="idxext_rev_")).resolve()
    subprocess.run("git archive %s include src config | tar -x -C %s" % (rev, tmp), shell=True, check=True, cwd=live)
    (tmp / "build/GFZE01").mkdir(parents=True)
    (tmp / "build/GFZE01/include").symlink_to(live / "build/GFZE01/include")
    args = []
    for i, a in enumerate(sys.argv[1:], 1):
        if a == "--rev" or sys.argv[i - 1] == "--rev":
            continue
        if sys.argv[i - 1] in ("--json", "--triage"):
            a = str((live / a).resolve())
        args.append(a)
    env = dict(os.environ, IDXEXT_REV_CHILD="1", FZGX_SCAN_CACHE_DIR=str(tmp / ".scan_cache"))
    if "--triage" not in args:
        args += ["--triage", str(HERE / "idxext_triage.json")]
    try:
        r = subprocess.run([sys.executable, str(Path(__file__).resolve())] + args, cwd=tmp, env=env)
    finally:
        shutil.rmtree(tmp, ignore_errors=True)      # the scratch copy of the revision (~50 MB) goes with the run
    sys.exit(r.returncode)


if __name__ == "__main__":
    _rev_reexec()

import _clang as C  # noqa: E402
import _only  # noqa: E402
from _clang import K, ci  # noqa: E402
from _twin import twin_inherit  # noqa: E402  (a PAL/JP fragment takes the closed row of its twin, r820)

TK = ci.TypeKind
sys.setrecursionlimit(20000)
TRIAGE = HERE / "idxext_triage.json"
MAXLIT = 0xFFFF
MAXSET = 48
# conventional "none" markers: a table is never meant to be indexed by them, the guard is a `!= 0xFF` somewhere else
SENTINELS = {0x7F, 0x80, 0xFF, 0x7FFF, 0x8000, 0xFFFF}
REL_OPS = {"LT", "GT", "LE", "GE", "EQ", "NE"}
INTK = {TK.CHAR_U, TK.UCHAR, TK.CHAR_S, TK.SCHAR, TK.USHORT, TK.SHORT, TK.UINT, TK.INT, TK.ULONG, TK.LONG, TK.ULONGLONG,
        TK.LONGLONG, TK.ENUM, TK.BOOL}


def canon(t):
    return t.get_canonical()


def strip(c):
    """Parentheses, implicit and explicit casts down to the meaningful operand."""
    while c is not None and c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
        kids = list(c.get_children())
        if not kids:
            break
        c = kids[-1]
        if c.kind == K.TYPE_REF:
            return None
    return c


def binop(c):
    try:
        return c.binary_operator.name
    except Exception:
        return None


_lib = ci.conf.lib
_lib.clang_Cursor_Evaluate.argtypes = [ci.Cursor]
_lib.clang_Cursor_Evaluate.restype = ctypes.c_void_p
_lib.clang_EvalResult_getKind.argtypes = [ctypes.c_void_p]
_lib.clang_EvalResult_getKind.restype = ctypes.c_int
_lib.clang_EvalResult_getAsLongLong.argtypes = [ctypes.c_void_p]
_lib.clang_EvalResult_getAsLongLong.restype = ctypes.c_longlong
_lib.clang_EvalResult_dispose.argtypes = [ctypes.c_void_p]
CXEval_Int = 1


def fold(c):
    """The integer value of an INTEGER_LITERAL cursor (clang's own evaluator: a literal that comes out of a macro has a huge token extent,
    `get_tokens()` of it took 8.7 million tokens on interview.c), or None."""
    r = _lib.clang_Cursor_Evaluate(c)
    if not r:
        return None
    try:
        return int(_lib.clang_EvalResult_getAsLongLong(r)) if _lib.clang_EvalResult_getKind(r) == CXEval_Int else None
    finally:
        _lib.clang_EvalResult_dispose(r)


def literal(c):
    """The integer value of a literal / enumerator expression (casts and parentheses stripped), else None."""
    c = strip(c)
    if c is None:
        return None
    if c.kind == K.INTEGER_LITERAL:
        return fold(c)
    if c.kind == K.DECL_REF_EXPR and c.referenced is not None and c.referenced.kind == K.ENUM_CONSTANT_DECL:
        return c.referenced.enum_value
    return None


class Ctx:
    def __init__(self, rel, fn):
        self.rel, self.fn = rel, fn


def node_of(c, ctx):
    """The node a (stripped) lvalue / value expression stands for, or None."""
    c = strip(c)
    if c is None:
        return None
    if c.kind == K.DECL_REF_EXPR:
        r = c.referenced
        if r is None or r.kind not in (K.VAR_DECL, K.PARM_DECL):
            return None
        if canon(r.type).kind not in INTK and canon(r.type).kind not in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
            return None
        if r.kind == K.PARM_DECL or (r.semantic_parent is not None and r.semantic_parent.kind in (K.FUNCTION_DECL, K.COMPOUND_STMT)
                                     and r.storage_class.name != "STATIC"):
            return "L:%s:%s:%s" % (ctx.rel, ctx.fn, c.spelling)
        if r.storage_class.name == "STATIC":
            return "G:%s:%s" % (ctx.rel, c.spelling)
        return "G:%s" % c.spelling
    if c.kind == K.ARRAY_SUBSCRIPT_EXPR:
        kids = list(c.get_children())
        return node_of(kids[0], ctx) if kids else None
    if c.kind == K.CALL_EXPR:
        kids = list(c.get_children())
        ce = strip(kids[0]) if kids else None
        if ce is not None and ce.kind == K.DECL_REF_EXPR and canon(c.type).kind in INTK:
            return "R:%s" % ce.spelling
    return None


def sources_of(c, ctx, out):
    """Collect into `out` the (kind, payload) a value expression can take: ("lit", v) or ("node", n); through ?: and parentheses."""
    c = strip(c)
    if c is None:
        return
    if c.kind == K.CONDITIONAL_OPERATOR:
        kids = list(c.get_children())
        for k in kids[1:]:
            sources_of(k, ctx, out)
        return
    if c.kind == K.BINARY_OPERATOR and binop(c) == "Comma":
        kids = list(c.get_children())
        if kids:
            sources_of(kids[-1], ctx, out)
        return
    v = literal(c)
    if v is not None:
        if 0 <= v <= MAXLIT:
            out.append(("lit", v))
        return
    n = node_of(c, ctx)
    if n is not None:
        out.append(("node", n))


def bytes_of_base(base):
    """(total bytes, element size of the object) for an array object `base` (casts stripped), else None."""
    b = strip(base)
    if b is None:
        return None
    t = canon(b.type)
    if t.kind != TK.CONSTANTARRAY:
        return None
    if b.kind == K.MEMBER_REF_EXPR and b.referenced is not None and b.referenced.kind == K.FIELD_DECL:
        # `T entries[1];` as the LAST member of a record is the trailing-array idiom: the object behind the pointer is longer than the record
        par = b.referenced.semantic_parent
        flds = [f for f in canon(par.type).get_fields()] if par is not None else []
        if flds and flds[-1].spelling == b.referenced.spelling and canon(par.type).kind == TK.RECORD:
            return None
    et = canon(t.element_type)
    if et.get_size() <= 0:
        return None
    nm = b.spelling
    walk = [b]
    while not nm and walk:
        x = walk.pop(0)      # breadth first, left to right: `tbl[i][j]` names `tbl`, not the index
        if x.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR) and x.spelling:
            nm = x.spelling
        else:
            walk[:0] = list(x.get_children())[:1]
    return t.get_size(), et.get_size(), nm or "?"


def analyse(fd, rel, facts):
    name = fd.spelling
    ctx = Ctx(rel, name)
    params = [a.spelling for a in fd.get_arguments()]
    body = next((k for k in fd.get_children() if k.kind == K.COMPOUND_STMT), None)
    for i, p in enumerate(params):
        facts["edges"].append(("P:%s:%d" % (name, i), "L:%s:%s:%s" % (rel, name, p)))
    if body is None:
        return
    cmp_nodes = set()
    rets = []
    nodes = []

    def collect(c):
        nodes.append(c)
        for k in c.get_children():
            collect(k)

    collect(body)

    def feed(dst, rhs, line):
        out = []
        sources_of(rhs, ctx, out)
        for kind, p in out:
            if kind == "lit":
                facts["lits"].append((dst, p, rel, name, line))
            elif p != dst:
                facts["edges"].append((p, dst))

    for c in nodes:
        k = c.kind
        if k == K.VAR_DECL:
            dst = node_of_decl(c, ctx)
            if dst is not None:
                inits = [x for x in c.get_children() if x.kind not in (K.TYPE_REF, K.INIT_LIST_EXPR, K.UNEXPOSED_ATTR)]
                if inits and canon(c.type).kind in INTK:
                    feed(dst, inits[-1], c.location.line)
        elif k == K.BINARY_OPERATOR:
            op = binop(c)
            kids = list(c.get_children())
            if op == "Assign" and len(kids) == 2:
                dst = node_of(kids[0], ctx)
                if dst is not None:
                    feed(dst, kids[1], c.location.line)
            elif op in REL_OPS and len(kids) == 2:
                for x in kids:
                    for n in nodes_read(x, ctx):
                        cmp_nodes.add(n)
        elif k == K.CALL_EXPR:
            kids = list(c.get_children())
            ce = strip(kids[0]) if kids else None
            if ce is not None and ce.kind == K.DECL_REF_EXPR and ce.referenced is not None \
                    and ce.referenced.kind == K.FUNCTION_DECL:
                for j, a in enumerate(kids[1:]):
                    feed("P:%s:%d" % (ce.spelling, j), a, c.location.line)
        elif k == K.RETURN_STMT:
            kids = list(c.get_children())
            if kids and canon(fd.result_type).kind in INTK:
                rets.append((kids[0], c.location.line))
        elif k == K.SWITCH_STMT:
            kids = list(c.get_children())
            if kids:
                for n in nodes_read(kids[0], ctx):
                    cmp_nodes.add(n)
        elif k == K.ARRAY_SUBSCRIPT_EXPR:
            kids = list(c.get_children())
            if len(kids) != 2:
                continue
            info = bytes_of_base(kids[0])
            if info is None:
                continue
            total, _esz, tname = info
            stride = canon(c.type).get_size()
            idx = nodes_read(kids[1], ctx)
            if stride <= 0 or len(idx) != 1:
                continue
            idx_expr = strip(kids[1])
            if node_of(idx_expr, ctx) is None:
                continue
            facts["sinks"].append(dict(node=idx[0], total=total, stride=stride, table=tname, file=rel, fn=name, line=c.location.line))
    for rhs, line in rets:
        # a returned value that the function compares (`if (x > max) x = max; return x`, a clamp helper) is no flow: its callers' literals
        # would all merge into the one result
        out = []
        sources_of(rhs, ctx, out)
        if any(kind == "node" and p in cmp_nodes for kind, p in out):
            continue
        feed("R:%s" % name, rhs, line)
    facts["cmps"].append((rel, name, sorted(cmp_nodes)))


def node_of_decl(c, ctx):
    t = canon(c.type)
    if t.kind not in INTK:
        return None
    local = c.semantic_parent is not None and c.semantic_parent.kind in (K.FUNCTION_DECL, K.COMPOUND_STMT)
    if local and c.storage_class.name != "STATIC":
        return "L:%s:%s:%s" % (ctx.rel, ctx.fn, c.spelling)
    return "G:%s:%s" % (ctx.rel, c.spelling) if c.storage_class.name == "STATIC" else "G:%s" % c.spelling


def nodes_read(c, ctx):
    """The nodes an expression reads as its value (through casts, ?:, comma and parentheses only)."""
    out = []
    sources_of(c, ctx, out)
    return [p for kind, p in out if kind == "node"]


def file_scan(tu, path):
    facts = {"lits": [], "edges": [], "sinks": [], "cmps": []}
    me = C.rel(path)
    if me is None:
        return facts
    for k in tu.cursor.get_children():
        loc = k.location
        if loc.file is None:
            continue
        r = C.rel(loc.file.name)
        if r is None or r.startswith("build/"):
            continue
        if k.kind == K.FUNCTION_DECL and k.is_definition():
            analyse(k, r, facts)
        elif k.kind == K.VAR_DECL and canon(k.type).kind in INTK:
            dst = node_of_decl(k, Ctx(r, ""))
            inits = [x for x in k.get_children() if x.kind not in (K.TYPE_REF, K.INIT_LIST_EXPR, K.UNEXPOSED_ATTR)]
            if dst and inits:
                out = []
                sources_of(inits[-1], Ctx(r, ""), out)
                for kind, p in out:
                    if kind == "lit":
                        facts["lits"].append((dst, p, r, "", loc.line))
    return facts


def load_triage(path):
    if not path or not Path(path).exists():
        return []
    out = json.loads(Path(path).read_text())
    for e in out:
        if not e.get("why"):
            sys.exit(f"{path}: an entry without `why`: {e}")
    return out


def main():
    argv = sys.argv[1:]
    pos = [a for a in argv if a.endswith(".c") and not a.startswith("--")
           and argv[argv.index(a) - 1] not in ("--only", "--json", "--jobs", "--triage")]
    only = _only.value(argv)      # the report only: a literal reaches an index through assignments and calls of other files (r790)
    files = [str(C.ROOT / f) for f in C.source_files(_only.read_all(argv))]
    if pos:
        known = [f for f in files if any(f.endswith(p) for p in pos)]
        files = known + [str((C.ROOT / p).resolve()) for p in pos if not any(f.endswith(p) for f in known)]
    lits = defaultdict(dict)          # node -> {value: (file, fn, line)}
    succ = defaultdict(set)
    sinks, cmps = [], set()
    for r in C.scan(files, file_scan, label="files", cache=True):
        for n, v, f, fn, ln in r["lits"]:
            lits[n].setdefault(v, (f, fn, ln))
        for a, b in r["edges"]:
            succ[a].add(b)
        sinks.extend(r["sinks"])
        for f, fn, ns in r["cmps"]:
            for n in ns:
                cmps.add((f, fn, n))
    # value sets: propagate every literal along the edges (a worklist per node, the first provenance kept)
    vals = {n: dict(d) for n, d in lits.items()}
    work = list(vals)
    while work:
        n = work.pop()
        for m in succ.get(n, ()):
            dm = vals.setdefault(m, {})
            changed = False
            for v, prov in vals[n].items():
                if v not in dm and len(dm) < MAXSET:
                    dm[v] = prov
                    changed = True
            if changed:
                work.append(m)
    triage = [] if "--no-triage" in argv else load_triage(opt("--triage", str(TRIAGE)))
    rows, seen = [], set()
    for s in sinks:
        d = vals.get(s["node"])
        if not d:
            continue
        bad = sorted(v for v in d if (v + 1) * s["stride"] > s["total"])
        if not bad:
            continue
        v = bad[0]
        src = d[v]
        guarded = (s["file"], s["fn"], s["node"]) in cmps
        direct = src[0] == s["file"] and src[1] == s["fn"]
        rank = "guarded" if guarded else ("sentinel" if set(bad) <= SENTINELS else ("proved" if direct else "likely"))
        key = (s["file"], s["fn"], s["table"], s["node"])
        if key in seen:
            continue
        seen.add(key)
        why = next((e["why"] for e in triage if e["file"] == s["file"] and s["fn"] in ([e["fn"]] if isinstance(e.get("fn"), str) else e.get("fn", [s["fn"]]))
                    and e.get("table", s["table"]) == s["table"]), None)
        rows.append(dict(rank="triaged" if why else rank, file=s["file"], line=s["line"], fn=s["fn"], table=s["table"], node=s["node"],
                         total=s["total"], stride=s["stride"], values=bad[:6], src="%s:%s:%d" % src, why=why, guarded=guarded))
    twin_inherit(rows, lambda r: r["why"], lambda r: r["node"].split(":", 2)[-1].split(":")[-1])
    rows.sort(key=lambda r: ({"proved": 0, "likely": 1, "guarded": 2, "sentinel": 3, "triaged": 4}[r["rank"]], r["file"], r["line"]))
    if only:
        rows = [r for r in rows if only in r["file"]]
    show = [r for r in rows if r["rank"] in ("proved", "likely") or "--all" in argv]
    for r in show:
        print("[%s] I-ext %s:%d %s: `%s` (%d bytes) indexed by %s at stride %d, value(s) %s, first set at %s%s" % (
            r["rank"].upper(), r["file"], r["line"], r["fn"], r["table"], r["total"], r["node"].split(":", 2)[-1], r["stride"],
            ",".join(str(v) for v in r["values"]), r["src"], "\n    why: " + r["why"] if r["why"] else ""))
    nopen = sum(1 for r in rows if r["rank"] in ("proved", "likely"))
    print("%d row(s): %d proved, %d likely, %d guarded or sentinel, %d triaged; %d sink(s), %d node(s) with a value" % (
        len(rows), sum(1 for r in rows if r["rank"] == "proved"), sum(1 for r in rows if r["rank"] == "likely"),
        sum(1 for r in rows if r["rank"] in ("guarded", "sentinel")), sum(1 for r in rows if r["rank"] == "triaged"), len(sinks), len(vals)))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(rows, indent=1))
    return 1 if "--check" in argv and nopen else 0


if __name__ == "__main__":
    sys.exit(main())
