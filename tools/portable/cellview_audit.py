#!/usr/bin/env python3
"""Private views of one object reached through the same pointer cell that disagree on the host layout (the M-179 class).

M-179 (572c1dec, port crash in the VS victory scene): `bg_win.c` `fn_1_15B70C` stores a course placement (`ColiSub54`, whose pointer at
0x8 is 8 bytes on a host, so `pos` moves from 0xC to 0x10) into `StageObject.held[k]`, a `u32 *` at retail 0x4C of
`lbl_1_data_2A7E0.unk_3C`. `winning.c` read the same cell as `StageInfo.unk_4C[k]`, typed `StageDst { u8 pad_0[0xC]; Vec3 pos; }`, and
wrote the winner's position over the high half of the pointer. No cast and no name connects the two views, so viewshift_audit (which
needs one of them) did not pair them; the link is the CELL.

A cell is a place reached from a global: the symbol, then the retail offset of each member followed through a pointer
(`lbl_1_data_2A7E0` +0x3C -> +0x4C -> the pointee). Every record type that a pointer to that place is declared, cast or stored as is
one of its views. Each member ACCESSED through a view V is compared with the member every other view W declares at the same retail
offset with the same size: on the host the two must be at the same offset too. A view that moved the member by its own widening is taken
as the right one; the view that left it at the retail offset is the one reported, when it is used.

  high  the member is written; med read; low only its address is taken. A row of cellview_triage.json
        ([{file, view, member, other, why}], `why` mandatory) is `info`.

A cell with more than 6 records is a work area that holds a different one at different times (the per-stage work): there only the views
one file uses are compared, plus the groups a triage entry declares to be one object ({"same": [view, view, ...], "why": ...}).

Not seen: a pointer that arrives as a parameter, a function result or through a local array; indexes are collapsed (every element of an
array is one cell); a view W that declares nothing at the retail offset (a pad) says nothing. Cells are merged by symbol and offsets.

    python3 tools/portable/cellview_audit.py [FILE.c ...] [--only SUBSTR] [--scope SUBSTR] [--rev REV] [--regional] [--jobs N]
        [--triage F] [--port DIR] [--json OUT] [--all]
    python3 tools/portable/cellview_audit.py --selftest

--rev REV audits `git archive REV include src config` in a scratch copy (no scan cache). --scope narrows the SCAN (a view in an
unscanned file is not seen); --only and FILE.c narrow the rows. --all prints the low and triaged rows too. Exit 0 (rows are a report).
"""
import collections
import json
import multiprocessing
import os
import pickle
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


VALUED = {"--only", "--scope", "--jobs", "--json", "--rev", "--triage", "--port"}


def _rev_reexec():
    """--rev REV: extract the revision and run this script again with the copy as the current directory."""
    rev = opt("--rev")
    if not rev or os.environ.get("CELLVIEW_REV_CHILD"):
        return
    live = Path.cwd().resolve()
    with tempfile.TemporaryDirectory(prefix="cellview_rev_") as td:
        tmp = Path(td).resolve()
        subprocess.run("git archive %s include src config | tar -x -C %s" % (rev, tmp), shell=True, check=True, cwd=live)
        (tmp / "build/GFZE01").mkdir(parents=True)
        (tmp / "build/GFZE01/include").symlink_to(live / "build/GFZE01/include")
        args = []
        for i, a in enumerate(sys.argv[1:], 1):
            if a == "--rev" or sys.argv[i - 1] == "--rev":
                continue
            if sys.argv[i - 1] in ("--json", "--triage", "--port"):
                a = str((live / a).resolve())
            args.append(a)
        if "--triage" not in args:
            args += ["--triage", str(HERE / "cellview_triage.json")]
        if "--port" not in args:
            args += ["--port", str(Path(os.environ.get("FZGX_PORT") or live / ".fzgx/portable/port").resolve())]
        env = dict(os.environ, CELLVIEW_REV_CHILD="1", FZGX_SCAN_CACHE="0")
        sys.exit(subprocess.run([sys.executable, str(Path(__file__).resolve())] + args, cwd=tmp, env=env).returncode)


if __name__ == "__main__":
    _rev_reexec()

import _clang as C  # noqa: E402
import _only  # noqa: E402
import portflags  # noqa: E402
import viewshift_audit as V  # noqa: E402
from _clang import K, ci  # noqa: E402

TK = ci.TypeKind
MAXDEPTH = 5                                    # pointer hops from the global
SHARED = 6                                      # more records than this at one cell: a work area, not one object
PAD = V.PAD
SEV = {"w": "high", "r": "med", "a": "low"}
ORDER = {"high": 0, "med": 1, "low": 2, "info": 3}
WRAP = (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR)


def pointee_record(t):
    """The record a pointer type (or an array) points to (holds), None otherwise."""
    t = t.get_canonical()
    if t.kind == TK.POINTER:
        return V.rec_decl(t.get_pointee())
    if t.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
        return V.rec_decl(t.element_type)
    return None


class Walk:
    """One parse of one file. An ADDRESS is (root, seg, seg, ...): the global, then one segment per pointer followed, each a tuple of
    (record id, field) walked inside that object."""

    def __init__(self, path, unit):
        self.main, self.unit = path, unit
        self.recs = {}          # rid -> (name, file, line, {path: (offset, size, kind)})
        self.decls = {}
        self.types = set()      # (address, rid, unit): a view of the object at this address, and the file that uses it
        self.acc = {}           # (address, rid, member path, mode, file, fn) -> line
        self.locals = {}
        self.fn = ""

    def note(self, d):
        rid = V.rid_of(d)
        self.decls.setdefault(rid, d)
        return rid

    def finish(self):
        for rid, d in self.decls.items():
            t = d.type
            if t.get_size() <= 0:
                continue
            lv = {}
            V.leaves(t.get_canonical(), lv)
            name = re.sub(r"^(struct|union) ", "", t.spelling or d.spelling)
            self.recs[rid] = (name, V.rel_of(d.location.file.name) if d.location.file else None, d.location.line, lv)

    # ---- addresses -------------------------------------------------------------------------------------------------------------
    def address(self, n):
        """addresses an lvalue can have"""
        while n.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR) and len(V.kids(n)) == 1:
            n = V.kids(n)[0]
        k = n.kind
        if k == K.DECL_REF_EXPR:
            d = n.referenced
            if d is None or d.kind != K.VAR_DECL or d.linkage == ci.LinkageKind.NO_LINKAGE:
                return set()
            root = d.spelling
            if d.linkage == ci.LinkageKind.INTERNAL and d.location.file:
                root = "%s:%s" % (V.rel_of(d.location.file.name), root)
            return {(root, ())}
        if k == K.MEMBER_REF_EXPR:
            fld, ks = n.referenced, V.kids(n)
            if fld is None or not ks or fld.semantic_parent is None:
                return set()
            step = (self.note(fld.semantic_parent.get_definition() or fld.semantic_parent), fld.spelling)
            base = ks[0]
            src = self.targets(base) if base.type.get_canonical().kind == TK.POINTER else self.address(base)
            return {a[:-1] + (a[-1] + (step,),) for a in src}
        if k == K.ARRAY_SUBSCRIPT_EXPR:
            ks = V.kids(n)
            if len(ks) != 2:
                return set()
            core = ks[0]
            while core.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR) and len(V.kids(core)) == 1:
                core = V.kids(core)[0]
            return self.address(core) if core.type.get_canonical().kind == TK.CONSTANTARRAY else self.targets(ks[0])
        if k == K.UNARY_OPERATOR and V.unop(n) == V.UO_DEREF:
            ks = V.kids(n)
            return self.targets(ks[0]) if ks else set()
        return set()

    def targets(self, n):
        """addresses a pointer value can point to; records the record types its casts give them"""
        layers = [n]
        while n.kind in WRAP and V.kids(n):
            n = V.kids(n)[-1]
            layers.append(n)
        k, out = n.kind, set()
        t = n.type.get_canonical()
        if k == K.UNARY_OPERATOR and V.unop(n) == V.UO_ADDR:
            out = self.address(V.kids(n)[0])
        elif k == K.DECL_REF_EXPR and n.referenced is not None and n.referenced.hash in self.locals:
            out = set(self.locals[n.referenced.hash])
        elif t.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY):
            out = self.address(n)
        elif t.kind == TK.POINTER and k in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR, K.UNARY_OPERATOR):
            out = {a + ((),) for a in self.address(n) if len(a) < MAXDEPTH}
        elif k == K.BINARY_OPERATOR and V.op_of(n) in ("Add", "Sub") and t.kind == TK.POINTER:
            for c in V.kids(n):
                if c.type.get_canonical().kind in (TK.POINTER, TK.CONSTANTARRAY):
                    out = self.targets(c)
        for layer in layers:
            d = pointee_record(layer.type)
            if d is not None and out:
                rid = self.note(d)
                self.types.update((a, rid, self.unit) for a in out)
        return out

    # ---- the walk --------------------------------------------------------------------------------------------------------------
    def access(self, n, mode):
        """`p->a.b` / `p[i].a` / `G.a`: the member path and the view it goes through"""
        path, cur = "", n
        while True:
            while cur.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR) and len(V.kids(cur)) == 1:
                cur = V.kids(cur)[0]
            if cur.kind == K.MEMBER_REF_EXPR:
                fld, ks = cur.referenced, V.kids(cur)
                if fld is None or not ks or fld.semantic_parent is None:
                    return
                path = fld.spelling + ("." + path if path else "")
                base = ks[0]
                if base.type.get_canonical().kind == TK.POINTER:
                    view, where = pointee_record(base.type), self.targets(base)
                    break
                where = self.address(base)
                if where:
                    view = V.rec_decl(base.type)
                    if all(not a[-1] for a in where):           # the object itself: `G.a`, `(*p).a`, `p[i].a`
                        break
                cur = base
                continue
            return
        if view is None or not where:
            return
        rid = self.note(view)
        loc = n.location
        for a in where:
            self.types.add((a, rid, self.unit))
            key = (a, rid, path, mode, V.rel_of(loc.file.name) if loc.file else "", self.fn, self.unit)
            self.acc.setdefault(key, loc.line)

    def walk(self, n, mode="r"):
        k = n.kind
        if k == K.MEMBER_REF_EXPR:
            self.access(n, mode)
            ks = V.kids(n)
            if ks:                                              # the base: index expressions and pointer loads inside it
                self.sub(ks[0])
            return
        if k in (K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR) and (k == K.COMPOUND_ASSIGNMENT_OPERATOR or V.op_of(n) == "Assign"):
            ks = V.kids(n)
            if len(ks) == 2:
                if ks[0].type.get_canonical().kind == TK.POINTER and k == K.BINARY_OPERATOR:
                    self.store(ks[0], ks[1])
                self.walk(ks[0], "w")
                self.walk(ks[1], "r")
                return
        if k == K.UNARY_OPERATOR:
            u = V.unop(n)
            m = {V.UO_ADDR: "a", V.UO_POSTINC: "w", V.UO_POSTDEC: "w", V.UO_PREINC: "w", V.UO_PREDEC: "w"}.get(u, "r")
            for c in V.kids(n):
                self.walk(c, m)
            return
        if k in WRAP or k == K.ARRAY_SUBSCRIPT_EXPR:
            if k == K.CSTYLE_CAST_EXPR:
                self.targets(n)
            cs = V.kids(n)
            for i, c in enumerate(cs):
                self.walk(c, mode if i == 0 or k in WRAP else "r")
            return
        if k == K.VAR_DECL and n.type.get_canonical().kind == TK.POINTER:
            init = [c for c in V.kids(n) if c.kind.is_expression()]
            if init:
                self.bind(n.hash, init[-1], n.type)
        for c in n.get_children():
            self.walk(c, "r")

    def sub(self, n):
        """walk a member's base without counting its member chain a second time"""
        while n.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR) and len(V.kids(n)) == 1:
            n = V.kids(n)[0]
        if n.kind == K.MEMBER_REF_EXPR:
            if n.type.get_canonical().kind == TK.POINTER:       # `p->m->x`: the load of `m` is an access of its own
                self.access(n, "r")
            ks = V.kids(n)
            if ks:
                self.sub(ks[0])
            return
        self.walk(n, "r")

    def bind(self, var, value, declared):
        out = self.targets(value)
        d = pointee_record(declared)
        if out:
            self.locals.setdefault(var, set()).update(out)
            if d is not None:
                rid = self.note(d)
                self.types.update((a, rid, self.unit) for a in out)

    def store(self, lhs, rhs):
        """`cell = value`: the views the value is seen as are views of what the cell points to; a local takes its targets"""
        core = lhs
        while core.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR) and len(V.kids(core)) == 1:
            core = V.kids(core)[0]
        if core.kind == K.DECL_REF_EXPR and core.referenced is not None and core.referenced.linkage == ci.LinkageKind.NO_LINKAGE:
            self.bind(core.referenced.hash, rhs, core.type)
            return
        cells = {a + ((),) for a in self.address(lhs) if len(a) < MAXDEPTH}
        if not cells:
            return
        n, layers = rhs, [lhs, rhs]
        while n.kind in WRAP and V.kids(n):
            n = V.kids(n)[-1]
            layers.append(n)
        for layer in layers:
            d = pointee_record(layer.type)
            if d is not None:
                rid = self.note(d)
                self.types.update((a, rid, self.unit) for a in cells)

    def run(self, tu):
        for c in tu.cursor.get_children():
            if c.kind == K.FUNCTION_DECL and c.is_definition() and c.location.file \
                    and (c.location.file.name == self.main or V.rel_of(c.location.file.name)):
                self.fn, self.locals = c.spelling, {}
                for _ in range(2):                      # flow-insensitive: a local bound below its first use (a loop)
                    self.walk(c)
        self.finish()


def extract(path, args, unit):
    w = Walk(path, unit)
    w.run(ci.Index.create().parse(path, args=args))
    return w


def merge_file(h, r):
    """the picklable result of one file: the host walk, and both layouts of every record it names"""
    recs = {}
    for rid, (name, f, line, lv) in h.recs.items():
        rv = r.recs.get(rid)
        if rv is not None:
            recs[rid] = (name, f, line, {p: (rv[3][p][0], lv[p][0], rv[3][p][1], lv[p][2]) for p in lv if p in rv[3]})
    return dict(recs=recs, types=h.types, acc=h.acc)


def per_file(job):
    path, name, hargs, rargs = job
    try:
        return merge_file(extract(path, hargs, name), extract(path, rargs, name))
    except Exception as e:      # noqa: BLE001
        return {"error": "%s: %s" % (name, e)}


per_file = C.job_cached(per_file)       # rebound under its own name: the pool pickles it by that name


def worker():
    """the function the pool runs"""
    return per_file


def leaf_set(lv, path):
    """the leaves a member path covers (`pos` covers pos.x, pos.y, pos.z; `held` covers held[0]...)"""
    if path in lv:
        return [path]
    return [p for p in lv if p.startswith(path + ".") or p.startswith(path + "[")]


def evaluate(results, groups=()):
    recs, types, accs = {}, [], []
    for res in results:
        recs.update(res["recs"])
        types += res["types"]
        accs += list(res["acc"].items())

    def offset(rid, field):
        lv = recs.get(rid, (None, None, 0, {}))[3]
        offs = [lv[p][0] for p in leaf_set(lv, field)]
        return min(offs) if offs else None

    def key(address):
        out = [address[0]]
        for seg in address[1:]:
            total = 0
            for rid, field in seg:
                o = offset(rid, field)
                if o is None:
                    return None
                total += o
            out.append(total)
        return tuple(out)

    views = collections.defaultdict(lambda: collections.defaultdict(set))     # cell -> record -> the files that use it so
    for address, rid, unit in types:
        k = key(address)
        if k is not None and rid in recs:
            views[k][rid].add(unit)

    rows = {}
    for (address, rid, path, mode, f, fn, unit), line in accs:
        k = key(address)
        if k is None or rid not in recs or len(k) < 2:
            continue
        name, lv = recs[rid][0], recs[rid][3]
        for leaf in leaf_set(lv, path):
            ro, ho, size, kind = lv[leaf]
            if PAD.match(leaf):
                continue
            seen = views[k]
            for other in sorted(set(seen) - {rid}):
                oname, ofile, oline, olv = recs[other]
                if len(seen) > SHARED and unit not in seen[other] and not any({name, oname} <= g for g in groups):
                    continue
                at = [(p, v) for p, v in olv.items() if v[0] == ro and v[2] == size and not PAD.match(p)]
                if not at or any(v[1] == ho for _p, v in at):
                    continue
                if ho != ro and at[0][1][1] == ro:
                    continue        # V moved it by its own widening: the host-true view; the stale one is W, reported if it is used
                p, v = at[0]
                rk = (f, fn, name, leaf, oname)
                row = dict(file=f, fn=fn, line=line, view=name, member=leaf, other=oname, other_file=ofile, sev=SEV[mode],
                           cell="%s%s" % (k[0], "".join(" +0x%X" % x for x in k[1:])),
                           msg="%s.%s is at host 0x%X (retail 0x%X); %s.%s of the same cell is at host 0x%X" % (name, leaf, ho, ro, oname, p, v[1]))
                if rk not in rows or ORDER[row["sev"]] < ORDER[rows[rk]["sev"]]:
                    rows[rk] = row
    return sorted(rows.values(), key=lambda r: (ORDER[r["sev"]], r["file"], r["fn"], r["view"], r["member"], r["other"]))


def load_triage(path):
    p = Path(path)
    if not p.exists():
        return []
    out = json.loads(p.read_text())
    for i, t in enumerate(out):
        need = ("same", "why") if "same" in t else ("file", "view", "member", "other", "why")
        missing = [k for k in need if not t.get(k)]
        if missing:
            raise SystemExit("%s[%d]: missing %s" % (p.name, i, ", ".join(missing)))
    return out


def apply_triage(rows, triage):
    import fnmatch
    as_list = V.as_list
    for r in rows:
        for t in (t for t in triage if "same" not in t):
            if fnmatch.fnmatch(r["file"], t["file"]) and r["view"] in as_list(t["view"]) and r["member"] in as_list(t["member"]) \
                    and r["other"] in as_list(t["other"]):
                r["sev"] = "info"
                r["msg"] += " | triaged: " + t["why"]
                break
    return rows


def front(port):
    return portflags.clang_front(port) + ["-I", str(C.ROOT / "include"), "-I", str(C.ROOT / "build/GFZE01/include"),
                                          "-I", str(port / "build/probe/include"), *portflags.version_defines("GFZE01"),
                                          "-ferror-limit=0", "-w"]


SELF_TYPES = """typedef unsigned char u8; typedef unsigned int u32; typedef float f32;
typedef struct { f32 x, y, z; } Vec3;
typedef struct { u32 flags; u32 mask; void *model; Vec3 pos; } Placement;
typedef struct { void *a; void *b; } Owner;
"""
SELF_WRITER = """typedef struct { u8 pad_0[0x10]; u32 *held[4]; } Holder;
typedef struct { u8 pad_0[%(at)s]; Holder *work; } Root;
extern Root lbl_root;
void keep(Placement *entry) { Holder *h = lbl_root.work; h->held[0] = (u32 *)entry; entry->pos.x = 1.0f; }
"""
SELF_READER = """typedef struct { u8 pad_0[%(pos)s]; Vec3 pos; } View;
typedef struct { u8 pad_0[0x10]; View *slot[4]; } Info;
typedef struct { u8 pad_0[%(at)s]; Info *info; } Data;
extern Data lbl_root;
void place(int i) { Info *info = lbl_root.info; Vec3 v = { 0.0f, 0.0f, 0.0f }; info->slot[i]->pos = v; }
"""


def selftest():
    """The M-179 shape on two synthetic files: the old view is a high row, the fixed view and a lone view are none."""
    port = Path(opt("--port") or os.environ.get("FZGX_PORT") or C.ROOT / ".fzgx/portable/port")
    common = portflags.clang_front(port) + ["-w"]
    os.environ["FZGX_SCAN_CACHE"] = "0"     # scratch files: nothing to keep
    bad = []

    def rows_of(files, groups=()):
        with tempfile.TemporaryDirectory(prefix="cellview_self_") as td:
            results = []
            for n, text in files.items():
                p = Path(td) / n
                p.write_text(SELF_TYPES + text)
                results.append(per_file((str(p), n, ["--target=aarch64-none-elf"] + common, ["--target=powerpc-none-eabi"] + common)))
        errors = [r["error"] for r in results if "error" in r]
        if errors:
            raise SystemExit("selftest: " + "; ".join(errors))
        return evaluate(results, groups)

    def check(label, ok, seen):
        print("%s %s" % ("ok  " if ok else "FAIL", label))
        if not ok:
            bad.append(label)
            print("     rows: %s" % [r["msg"] for r in seen])

    try:
        pickle.dumps(worker())
        check("the cached worker function reaches the process pool", True, [])
    except (pickle.PicklingError, AttributeError) as e:
        check("the cached worker function reaches the process pool: %s" % e, False, [])

    writer = SELF_WRITER % {"at": "0x3C"}
    old = rows_of({"writer.c": writer, "reader.c": SELF_READER % {"pos": "0xC", "at": "0x3C"}})
    check("a padded view of a cell another file fills with a wider record is high on each member it writes",
          sorted((r["view"], r["member"], r["sev"]) for r in old) == [("View", "pos.%s" % a, "high") for a in "xyz"], old)
    new = rows_of({"writer.c": writer, "reader.c": SELF_READER % {"pos": "__builtin_offsetof(Placement, pos)", "at": "0x3C"}})
    check("the view that takes the offset from the record is no row", new == [], new)
    other = rows_of({"writer.c": writer, "reader.c": SELF_READER % {"pos": "0xC", "at": "0x40"}})
    check("the same view behind another offset of the global is another cell: no row", other == [], other)
    alone = rows_of({"reader.c": SELF_READER % {"pos": "0xC", "at": "0x3C"}})
    check("a view nothing else names is no row", alone == [], alone)
    # a work area that holds a different record per stage: seven unrelated records at one cell
    others = {"s%d.c" % i: "typedef struct { u8 pad_0[0x3C]; void *w; } R; extern R lbl_root;\n"
              "typedef struct { u32 n%d; u32 pad_4; u32 *p; f32 x; } S%d;\n"
              "void f%d(void) { S%d *s = lbl_root.w; s->n%d = 1; }\n" % (i, i, i, i, i) for i in range(6)}
    wide = "typedef struct { u32 *p; f32 x; } Wide;\ntypedef struct { u8 pad_0[4]; f32 x; } Narrow;\n"
    use = "typedef struct { u8 pad_0[0x3C]; void *w; } R; extern R lbl_root;\n"
    one = wide + use + "void g(Wide *a) { Wide *w = lbl_root.w; w->x = 1.0f; }\nvoid h(void) { Narrow *n = lbl_root.w; n->x = 2.0f; }\n"
    two = {"w.c": wide + use + "void g(void) { Wide *w = lbl_root.w; w->x = 1.0f; }\n",
           "n.c": wide + use + "void h(void) { Narrow *n = lbl_root.w; n->x = 2.0f; }\n"}
    seen = rows_of(dict(others, **two))
    check("a cell with many records compares no views of unrelated files", seen == [], seen)
    seen = rows_of(dict(others, **{"one.c": one}))
    check("but two views used in one file are compared", ("Narrow", "x", "high") in [(r["view"], r["member"], r["sev"]) for r in seen], seen)
    seen = rows_of(dict(others, **two), groups=[{"Wide", "Narrow"}])
    check("and two views declared to be one object are compared", ("Narrow", "x", "high") in [(r["view"], r["member"], r["sev"]) for r in seen], seen)
    # a view that types the member as the pointer it is moves it by its own alignment: that is the host-true view
    head = use + "typedef struct { u32 a; u32 *cb; } True; typedef struct { u32 a; u32 cb; } Stale;\n"
    true = head + "void g(void) { True *t = lbl_root.w; t->cb = 0; }\n"
    seen = rows_of({"t.c": true, "o.c": head + "void h(void) { Stale *s = lbl_root.w; s->a = 1; }\n"})
    check("a member its own view widens is no row when the other view never touches it", seen == [], seen)
    seen = rows_of({"t.c": true, "o.c": head + "void h(void) { Stale *s = lbl_root.w; s->cb = 1; }\n"})
    check("and the view that does touch it as a word is the one reported", [(r["view"], r["member"]) for r in seen] == [("Stale", "cb")], seen)
    # the member BEHIND a pointer the view widens moved with it: that view is the right one too
    head = use + "typedef struct { u32 a; u32 *cb; u32 n; } True2; typedef struct { u32 a; u32 cb; u32 n; } Stale2;\n"
    seen = rows_of({"t.c": head + "void g(void) { True2 *t = lbl_root.w; t->n = 0; }\n",
                    "o.c": head + "void h(void) { Stale2 *s = lbl_root.w; s->a = 1; }\n"})
    check("a member a view's own widening moved is no row", seen == [], seen)
    print("cellview_audit --selftest: %d failed" % len(bad))
    return 1 if bad else 0


def main():
    if "--selftest" in sys.argv:
        sys.exit(selftest())
    port = Path(opt("--port") or os.environ.get("FZGX_PORT") or C.ROOT / ".fzgx/portable/port")
    explicit = [a for i, a in enumerate(sys.argv[1:], 1) if a.endswith(".c") and sys.argv[i - 1] not in VALUED]
    files = C.source_files([], data=False)
    if opt("--scope"):
        files = [f for f in files if opt("--scope") in f]
    files = _only.with_explicit(files, explicit)
    jobs = []
    for f in files:
        p = C.ROOT / f
        if p.exists():
            inc = ["-I", str(p.parent)]
            jobs.append((str(p), f, ["--target=aarch64-none-elf"] + front(port) + inc, ["--target=powerpc-none-eabi"] + front(port) + inc))
    cached = worker()
    njobs = int(opt("--jobs", os.cpu_count() or 1))
    pool = multiprocessing.get_context("fork").Pool(njobs) if njobs > 1 and len(jobs) > 1 else None
    results = []
    try:
        it = pool.imap(cached, jobs, chunksize=2) if pool else map(cached, jobs)
        for n, r in enumerate(it, 1):
            if n % 250 == 0:
                print("%d/%d files" % (n, len(jobs)), file=sys.stderr)
            if r.get("error"):
                print("extract error %s" % r["error"], file=sys.stderr)
                continue
            results.append(r)
    finally:
        if pool is not None:
            pool.close()
            pool.join()
    for r in results:
        r["types"] = set(r["types"])
    triage = load_triage(opt("--triage", HERE / "cellview_triage.json"))
    rows = evaluate(results, [set(t["same"]) for t in triage if "same" in t])
    for r in rows:
        r["file"] = C.rel(str(C.ROOT / r["file"]))
    if explicit:
        want = _only.rels(explicit)
        rows = [r for r in rows if _only.listed(r["file"], want)]
    if opt("--only"):
        o = opt("--only")
        rows = [r for r in rows if o in r["file"] or o in r["view"] or o in r["other"]]
    apply_triage(rows, triage)
    rows.sort(key=lambda r: (ORDER[r["sev"]], r["file"], r["fn"], r["view"], r["member"], r["other"]))
    for r in rows:
        if r["sev"] in ("high", "med") or "--all" in sys.argv:
            print("%-4s %s:%d %s: %s [%s]" % (r["sev"].upper(), r["file"], r["line"], r["fn"], r["msg"], r["cell"]))
    c = collections.Counter(r["sev"] for r in rows)
    print("cellview: %d row(s): %d high, %d med, %d low, %d info; files %d" % (len(rows), c["high"], c["med"], c["low"], c["info"], len(results)))
    if not results:
        sys.exit(2)
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(rows, indent=1) + "\n")


if __name__ == "__main__":
    main()
