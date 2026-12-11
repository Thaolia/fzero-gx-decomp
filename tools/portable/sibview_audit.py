#!/usr/bin/env python3
"""Sibling views of one object that overlap on the host and not on retail (the M-144 class, r700).

M-144 (console, race on st38): `fn_1_DE9C4` passed `arg0->unk_16C` to `lbl_8006D7DC` and the slot held `0x7_44226994` (the float 649.6
in the low half of an 8-byte pointer). The physics elements (0x1A8 bytes, `fn_1_E54A8`) have, on retail, four 4-byte pointer slots at
+0x160..+0x16F (type 2, `fn_1_E2DCC_PhysObj` / `fn_1_DE9C4_Arg0`) and, right after them, the Vec3 `hit_vel` at +0x170 that
`fn_1_DFBBC` fills with the car's velocity when a car hits the object (`DFBBCObj`, bg_for.c). On the host the slots are 8 bytes and
end at +0x180: `unk_168` sits on +0x170..+0x177 and `unk_16C` on +0x178..+0x17F, and `hit_vel` (pinned at 0x170 by a
`CHECK_OFFSET_FIXED`) wrote over both. Every view was internally right and every check of it passed:
  viewshift  compares a view with the RECORD it is laid over, and only inside that record's retail extent: `fn_1_E2DCC_PhysObj` ends at
             retail 0x170, `hit_vel` starts there, so the pair is never compared; no cast links the two views (the object arrives
             through `void *` from `fn_1_E54A8`, and `DFBBCObj` through a parameter that phys.c declares as another struct);
  namedoff   sees `unk_168` shifted (class b, expected: a pointer widened) and looks for an access at the retail offset: `hit_vel` is a
             member name that encodes no offset, the access is a memcpy through `&obj->hit_vel`;
  overlay    needs a shared work block with one allocation; unionview/stride/ptrwalk/rawgaps read one view or raw offsets.
Nothing compared two sibling views of the same object member by member.

What this audit does. Every file is parsed twice with libclang (aarch64 host, powerpc32 retail: viewshift's extractor, so the layouts,
the accesses and the cast flows are the same ones) and, besides, the function-interface links are collected (viewshift's walk is
extended in this file, nothing else is changed):
  * the record a function declares for a parameter or for its result (every declaration, in every file: `fn_1_DFBBC(.., E3C38Obj *)` in
    phys.c and `(.., DFBBCObj *)` in bg_for.c are the same slot `@fn_1_DFBBC:1`);
  * the record of each argument of a call (casts stripped) joins the slot, and the result of a call (casts stripped) that is cast or
    assigned to a record pointer joins `@f:ret` (`(fn_1_E2DCC_PhysObj *)fn_1_E54A8(..)`, `(Obj69BCC *)fn_1_E54A8(..)`);
  * viewshift's own cast flows (`(V *)t` with `t` a `T *`).
Records joined by a slot or a flow are views of one object, except that a cast of a call that sizes the record itself
(`(T *)coli_host_alloc(n * sizeof(T))`) joins nothing (a fresh object, not a second view), a slot that more than --fan records join is a
generic accessor and joins nothing, and a flow that starts inside the record (`(ColiProbe *)((u8 *)area + K)`) is a nested view, not a
sibling. Two records of a group are SIBLINGS when their retail layouts agree: at least `--agree` top-level members (the smaller side's
count: an array of (count, pointer) pairs is one member) with a typed leaf (f32/pointer/integer, no padding) on the same retail
offset, size and kind, at least two kinds among them, and at most a third as many typed leaves that overlap on retail without being
the same member (a pointer and a 4-byte integer neither agree nor conflict).
For each sibling pair, every typed member `a` of one and `b` of the other whose RETAIL ranges are disjoint and whose HOST ranges overlap
is a row (`S-clobber`): the host bytes of the two members are the same, the retail bytes are not. A pointer on one side (`p/v`: a
value written over a pointer, the M-144 and M-138 shape) outranks two values (`v/v`) and two pointers (`p/p`).
  severity  from the accesses of the tree to the member that is NOT the pointer (both when there is no pointer): HIGH written or its
            address taken (a callee may write), MED read, LOW no access in the tree; LOW too when either member is never accessed
            (a slot nobody reads through this view corrupts nothing: enemy_ctrl_b.c `Fn1Cd51cObject.unk_78` is written under
            `#ifdef __MWERKS__` only).
  rank      proved: the two records are joined by one slot or one flow (`a ~ @fn:1 ~ b`) and agree on >= 4 members; likely: a chain of
            at most two slots (`a ~ @f:1 ~ c ~ @g:ret ~ b`: DFBBCObj ~ E3C38Obj ~ fn_1_E2DCC_PhysObj, the whole 0x1A8 element in the middle)
            and >= 4 agreeing members; weak: a longer chain, fewer agreeing members, or a chain through a record smaller than both ends
            (`SJ`, the header that two implementations share: two kinds of one base, not two views of one object; also two records
            cast from one base). weak rows are shown with --all. triaged: tools/portable/sibview_triage.json, [{file, a?, b?, member?,
            why}] with `why` mandatory (`a`/`b`/`member` match the record names and members of either side, lists allowed).
Keys are stable: `S-clobber|file(a)|a.member|b.member` with the pair in sorted order, no line numbers.

  python3 tools/portable/sibview_audit.py [FILE.c ...] [--only SUBSTR] [--scope SUBSTR] [--all] [--groups SUBSTR] [--rev REV]
        [--jobs N] [--json OUT] [--md OUT] [--triage F | --no-triage] [--no-scan-cache] [--fan N] [--agree N]

--only SUBSTR   report rows whose file, record or member contains SUBSTR (the whole tree is still scanned: the views are in different
                files; the per-file results are cached in .fzgx/portable/scan_cache)
--scope SUBSTR  scan only the sources whose path contains SUBSTR: a view of a record that no scanned file names is unknown to the scan
                (the rows are not the whole tree's; FILE.c arguments since r790 narrow the rows to those files, the scan is the whole tree)
--groups SUBSTR print the group (records joined by links) of every record whose name contains SUBSTR and the pairs that qualify as
                siblings (agreeing members), with the numbers of the test: how to find out why a pair is or is not a row
--rev REV       audit a git revision (`git archive` into a scratch copy, scanned cold, about 10 minutes; the mechanism of viewshift_audit
                --rev, not exercised for this tool). Measured (r700) on a `git archive` copy of d4d8ded7 and on the same copy with the
                M-144 patch: before, four HIGH rows and no other proved/likely row: DFBBCObj.hit_vel (+0x170, 12 bytes) x
                fn_1_E2DCC_PhysObj.unk_168 / .unk_16C (phys.c) and x fn_1_DE9C4_Arg0.unk_168 / .unk_16C (bg_for.c); after, none
--raw OUT.pkl   keep the per-file results; --from-raw IN.pkl runs the analysis on them (about 20 s instead of a scan)
--all           also print triaged and likely rows with LOW severity
Not seen: views whose link is only a `void *` variable passed on (`void *p = f(); g((V *)p)`), a link that no function interface or
cast shows (a view reached through a stored pointer or a table), members of a union or of an array that is not expanded, bitfields,
two views joined by an object that is read through raw offsets only (rawoff_audit / rawgaps_audit). Exit status 0 (rows are a report).
"""
import collections
import fnmatch
import json
import multiprocessing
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
    if not rev or os.environ.get("SIBVIEW_REV_CHILD"):
        return
    live = Path.cwd().resolve()
    tmp = Path(tempfile.mkdtemp(prefix="sibview_rev_")).resolve()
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
    env = dict(os.environ, SIBVIEW_REV_CHILD="1", FZGX_SCAN_CACHE_DIR=str(tmp / ".scan_cache"))
    if "--triage" not in args:
        args += ["--triage", str(HERE / "sibview_triage.json")]
    if "--port" not in args:
        args += ["--port", str(Path(os.environ.get("FZGX_PORT") or live / ".fzgx/portable/port").resolve())]
    r = subprocess.run([sys.executable, str(Path(__file__).resolve())] + args, cwd=tmp, env=env)
    sys.exit(r.returncode)


if __name__ == "__main__":
    _rev_reexec()

import _clang as C  # noqa: E402
import portflags  # noqa: E402
import _only  # noqa: E402
import sibview_scan  # noqa: E402
import viewshift_audit as V  # noqa: E402
from _clang import ci  # noqa: E402

TK = ci.TypeKind
ROOT = C.ROOT
sys.setrecursionlimit(20000)

SEVORDER = {"HIGH": 0, "MED": 1, "LOW": 2}
RANKORDER = {"proved": 0, "likely": 1, "triaged": 2, "weak": 3}
FAN = 25            # a slot that more records join than this is a generic accessor
AGREE = 3           # top-level members two sibling views must agree on
PROVED = 4          # ... and this many top-level members for `proved` or `likely`
MAXGROUP = 1000


PAD = V.PAD
TYPED = V.TYPED
top = V.top


def nm(v):
    """a record's name for a row: an anonymous record is named by its line"""
    return re.sub(r"^\(?(?:unnamed|anonymous)[^)]*?:(\d+):\d+\)?$", r"anon@\1", v.name)


def typed(v):
    """typed members of a record with both layouts: (path, retail (off, size, kind), host (off, size, kind))"""
    return [(p, r, h) for p, r, h in v.leaves if r and h and r[2] in TYPED and not PAD.match(top(p))]


class Graph:
    def __init__(self, recs, flows, links, fan):
        self.adj = collections.defaultdict(set)
        self.derived = collections.defaultdict(set)      # source record -> the records cast from it at offset 0
        for a, b in links:
            self.adj[a].add(b)
            self.adj[b].add(a)
        for (vrid, trid), sites in flows.items():
            # a view that starts inside the record (`(ColiProbe *)((u8 *)area + K)`) is nested in it, not a sibling
            if vrid in recs and trid in recs and any(s[0] == 0 and s[1] == 0 for s in sites):
                self.adj[vrid].add(trid)
                self.adj[trid].add(vrid)
                self.derived[trid].add(vrid)
        self.generic = {n for n, s in self.adj.items() if n.startswith("@") and sum(1 for x in s if x in recs) > fan}
        for n in self.generic:
            for x in self.adj.pop(n):
                self.adj[x].discard(n)

    def components(self, recs):
        seen, out = set(), []
        for r in sorted(recs):
            if r in seen or r not in self.adj:
                continue
            comp, todo = [], [r]
            seen.add(r)
            while todo:
                x = todo.pop()
                if x in recs:
                    comp.append(x)
                for y in self.adj[x]:
                    if y not in seen:
                        seen.add(y)
                        todo.append(y)
            if len(comp) > 1:
                out.append(sorted(comp))
        return out

    def common_base(self, a, b):
        """a record both are cast from (`(SJMemory *)sj`, `(SJRingBuffer *)sj`): two kinds of one base, not two views of one object"""
        return any(a in d and b in d for d in self.derived.values())

    def path(self, a, b, limit=8):
        """the shortest chain of nodes from record a to record b (a record, a slot, a record: 3 nodes), None beyond `limit` links"""
        prev, frontier, d = {a: None}, [a], 0
        while frontier and d < limit:
            d += 1
            nxt = []
            for x in frontier:
                for y in self.adj[x]:
                    if y in prev:
                        continue
                    prev[y] = x
                    if y == b:
                        out = [y]
                        while prev[out[-1]] is not None:
                            out.append(prev[out[-1]])
                        return out[::-1]
                    nxt.append(y)
            frontier = nxt
        return None


def agreement(a, b):
    """(agreeing members, conflicting leaves, kinds of the agreeing ones) of two records at the retail layout. A leaf agrees when the
    other record has one of the same offset, size and kind (a pointer and a 4-byte integer neither agree nor conflict: a `u32` that
    holds an address is how the decomp spells half of its pointers). The agreeing members are counted as top-level members, the
    smaller of the two sides': the elements of an array of (count, pointer) pairs are one member, not eight that coincide with
    the fields of a header that has the same pairs."""
    ta = sorted((r[0], r[1], r[2], top(p)) for p, r, _ in typed(a))
    tb = sorted((r[0], r[1], r[2], top(p)) for p, r, _ in typed(b))
    conflict = 0
    kinds, atops, btops = set(), set(), set()
    j = 0
    for off, sz, kd, tp in ta:
        while j < len(tb) and tb[j][0] + tb[j][1] <= off:
            j += 1
        k = j
        while k < len(tb) and tb[k][0] < off + sz:
            if tb[k][0] == off and tb[k][1] == sz and tb[k][2] == kd:
                kinds.add(kd)
                atops.add(tp)
                btops.add(tb[k][3])
            elif not (tb[k][0] == off and tb[k][1] == sz and sz == 4 and {tb[k][2], kd} == {"p", "i"}):
                conflict += 1
            k += 1
    return min(len(atops), len(btops)), conflict, kinds


def overlaps(a, b):
    """typed members of a and b with disjoint retail ranges and overlapping host ranges: (pa, ra, ha, pb, rb, hb)"""
    la = typed(a)
    lb = sorted(typed(b), key=lambda x: x[2][0])
    starts = [x[2][0] for x in lb]
    import bisect
    out = []
    for pa, ra, ha in la:
        i = max(bisect.bisect_right(starts, ha[0]) - 1, 0)
        while i < len(lb) and lb[i][2][0] < ha[0] + ha[1]:
            pb, rb, hb = lb[i]
            i += 1
            if hb[0] + hb[1] <= ha[0]:
                continue
            if ra[0] + ra[1] <= rb[0] or rb[0] + rb[1] <= ra[0]:
                out.append((pa, ra, ha, pb, rb, hb))
    return out


def evaluate(results, fan, agree_min, proved_min, only_groups=None):
    recs, flows, acc, _raws, _ptrt = V.load(results)
    links = set()
    for r in results:
        links.update(tuple(x) for x in r.get("links", ()))
    g = Graph(recs, flows, links, fan)
    rows, groups, pairs = [], g.components(recs), []
    for comp in groups:
        if len(comp) > MAXGROUP:
            continue
        for i, ra in enumerate(comp):
            a = recs[ra]
            if not typed(a):
                continue
            for rb in comp[i + 1:]:
                b = recs[rb]
                if a.file == b.file and a.name == b.name:
                    continue
                agree, conflict, kinds = agreement(a, b)
                sib = agree >= agree_min and conflict * 3 <= agree and len(kinds) >= 2
                if only_groups and any(x in a.name or x in b.name for x in only_groups):
                    pairs.append((a, b, agree, conflict, sib, g.path(ra, rb)))
                if not sib:
                    continue
                chain = g.path(ra, rb)
                dist = len(chain) - 1 if chain else None
                # a record on the chain that is smaller than both (`SJ`, the header two implementations share) is a base, and the two
                # are two kinds of it: different objects
                base = g.common_base(ra, rb) or any(n in recs and recs[n].rsize < min(a.rsize, b.rsize) for n in (chain or ())[1:-1])
                for pa, ra_l, ha, pb, rb_l, hb in overlaps(a, b):
                    rows.append(row(a, b, pa, ra_l, ha, pb, rb_l, hb, agree, conflict, dist, base, acc, proved_min))
    return merge(rows), groups, pairs, recs


def accesses(acc, rec, path):
    """modes a member of a record is accessed with in the tree: a set of 'w' (assigned), 'a' (address taken or decayed), 'r'"""
    key = (rec.rid, top(path))
    return sorted({m for m, _f, _fn, _l in acc.get(key, ())}), [(f, l, fn, m) for m, f, fn, l in acc.get(key, ())][:3]


def row(a, b, pa, ra, ha, pb, rb, hb, agree, conflict, dist, base, acc, proved_min):
    ka, kb = ra[2], rb[2]
    dist = 99 if dist is None else dist
    cls = "p/p" if ka == "p" and kb == "p" else ("p/v" if "p" in (ka, kb) else "v/v")
    ma, sa = accesses(acc, a, pa)
    mb, sb = accesses(acc, b, pb)
    # the writer is the member that is not the pointer; a slot nobody reads through this view corrupts nothing
    wm, ws = (mb, sb) if ka == "p" and kb != "p" else ((ma, sa) if kb == "p" and ka != "p" else (sorted(set(ma) | set(mb)), sa + sb))
    sev = "HIGH" if ("w" in wm or "a" in wm) else ("MED" if wm else "LOW")
    if not ma or not mb:
        sev = "LOW"
    rank = ("proved" if dist <= 2 else "likely" if dist <= 4 else "weak") if agree >= proved_min and not base else "weak"
    x, y = sorted([(a.file, nm(a), top(pa), ra, ha), (b.file, nm(b), top(pb), rb, hb)], key=lambda t: (t[1], t[2], t[0]))
    return dict(check="S-clobber", cls=cls, sev=sev, rank=rank, file=x[0], a=x[1], a_member=x[2], a_retail=list(x[3][:2]),
                a_host=list(x[4][:2]), b_file=y[0], b=y[1], b_member=y[2], b_retail=list(y[3][:2]), b_host=list(y[4][:2]),
                agree=agree, conflict=conflict, links=dist, modes=wm, sites=ws,
                key="S-clobber|%s|%s.%s|%s.%s" % (x[0], x[1], x[2], y[1], y[2]))


def merge(rows):
    out = {}
    for r in rows:
        k = r["key"]
        o = out.get(k)
        if o is None:
            out[k] = r
        else:
            o["agree"] = max(o["agree"], r["agree"])
            if RANKORDER[r["rank"]] < RANKORDER[o["rank"]]:
                o["rank"] = r["rank"]
    return sorted(out.values(), key=lambda r: (RANKORDER[r["rank"]], SEVORDER[r["sev"]], r["file"], r["a"], r["a_member"]))


def as_list(x):
    return x if isinstance(x, list) else [x]


def load_triage(path):
    p = Path(path)
    if not p.exists():
        return []
    out = json.loads(p.read_text())
    for t in out:
        if not t.get("why") or not t.get("file"):
            raise SystemExit("sibview_triage: every entry needs `file` and `why`: %r" % (t,))
    return out


def triaged(r, triage):
    for t in triage:
        names = {r["a"], r["b"]}
        members = {r["a_member"], r["b_member"]}
        if fnmatch.fnmatch(r["file"], t["file"]) and (not t.get("a") or names & set(as_list(t["a"]))) \
                and (not t.get("b") or names & set(as_list(t["b"]))) and (not t.get("member") or members & set(as_list(t["member"]))):
            return t["why"]
    return None


def main():
    port = Path(opt("--port") or os.environ.get("FZGX_PORT") or ROOT / ".fzgx/portable/port")
    valued = {"--only", "--scope", "--jobs", "--json", "--md", "--rev", "--triage", "--port", "--fan", "--agree", "--groups", "--raw",
              "--from-raw"}
    explicit = [a for i, a in enumerate(sys.argv[1:], 1) if a.endswith(".c") and sys.argv[i - 1] not in valued]
    common = portflags.clang_front(port) + ["-I", str(ROOT / "include"), "-I", str(ROOT / "build/GFZE01/include"),
                                            "-I", str(port / "build/probe/include"), *portflags.version_defines("GFZE01"),
                                            "-ferror-limit=0", "-w"]
    # FILE.c arguments narrow the rows, not the scan (r790: a one-file scan knows 75 records and lost two of the three rows of enemy_ctrl_b.c);
    # --scope is the form that narrows the scan
    files = C.source_files([], data=True)
    if opt("--scope"):
        files = [f for f in files if opt("--scope") in f]
        print("sibview_audit: --scope narrows the scan: a view of a record that no scanned file names is not seen, the rows are not the whole tree's", file=sys.stderr)
    files = _only.with_explicit(files, explicit)
    jobs = []
    for f in files:
        p = ROOT / f
        if p.exists():
            inc = ["-I", str(p.parent)]
            jobs.append((str(p), f, ["--target=aarch64-none-elf"] + common + inc, ["--target=powerpc-none-eabi"] + common + inc))
    njobs = int(opt("--jobs", os.cpu_count() or 1))
    results = []
    if opt("--from-raw"):
        import pickle
        results = pickle.loads(Path(opt("--from-raw")).read_bytes())
        jobs = []
    if jobs and (njobs <= 1 or len(jobs) <= 1):
        it, pool = map(sibview_scan.per_file, jobs), None
    elif jobs:
        pool = multiprocessing.get_context("fork").Pool(njobs)
        it = pool.imap(sibview_scan.per_file, jobs, chunksize=2)
    else:
        it, pool = iter(()), None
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
    gq = [opt("--groups")] if opt("--groups") else None
    rows, groups, pairs, recs = evaluate(results, int(opt("--fan", FAN)), int(opt("--agree", AGREE)), PROVED, gq)
    if explicit:
        want = _only.rels(explicit)
        rows = [r for r in rows if _only.listed(r["file"], want)]
    only = opt("--only")
    if only:
        rows = [r for r in rows if only in r["file"] or only in r["a"] or only in r["b"] or only in r["a_member"] or only in r["b_member"]]
    triage = [] if "--no-triage" in sys.argv else load_triage(opt("--triage", HERE / "sibview_triage.json"))
    for r in rows:
        why = triaged(r, triage)
        if why:
            r["was"] = r["rank"]
            r["rank"] = "triaged"
            r["why"] = why
    rows.sort(key=lambda r: (RANKORDER[r["rank"]], SEVORDER[r["sev"]], r["file"], r["a"], r["a_member"]))
    allrows = "--all" in sys.argv
    for r in rows:
        if allrows or only or (r["rank"] in ("proved", "likely") and r["sev"] in ("HIGH", "MED")):
            print("%-4s %-8s %-3s %s: %s.%s [retail +0x%X host +0x%X] x %s.%s [retail +0x%X host +0x%X] (%s, agree %d, links %s, modes %s)%s"
                  % (r["sev"], r["rank"], r["cls"], r["file"], r["a"], r["a_member"], r["a_retail"][0], r["a_host"][0], r["b"],
                     r["b_member"], r["b_retail"][0], r["b_host"][0], r["b_file"], r["agree"], r["links"], "".join(r["modes"]) or "-",
                     " | triaged: " + r["why"] if r.get("why") else ""))
            if allrows or only:
                for f, ln, fn, md in r["sites"][:3]:
                    print("        %s %s:%d %s" % ({"w": "write", "r": "read", "a": "address"}[md], f, ln, fn))
    counts = collections.Counter(r["rank"] for r in rows)
    cs = collections.Counter(r["sev"] for r in rows if r["rank"] in ("proved", "likely"))
    print("HIGH %d, MED %d, LOW %d (proved %d, likely %d); triaged %d, weak %d"
          % (cs["HIGH"], cs["MED"], cs["LOW"], counts["proved"], counts["likely"], counts["triaged"], counts["weak"]))
    print("files %d, records %d, groups %d (largest %d)" % (len(files), len(recs), len(groups), max((len(g) for g in groups), default=0)))
    for a, b, agree, conflict, sib, chain in sorted(pairs, key=lambda p: (p[0].name, p[1].name)):
        print("  %s %s ~ %s %s: agree %d, conflict %d, links %s -> %s" % (
            a.file, a.name, b.file, b.name, agree, conflict, " > ".join(n.split(":")[-1] for n in chain) if chain else None,
            "siblings" if sib else "not siblings"))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps({"counts": dict(counts), "findings": rows}, indent=1, default=list) + "\n")
    if opt("--md"):
        md = ["# sibview_audit (tools/portable/sibview_audit.py)", ""]
        md += ["- %s: %d" % (k, counts.get(k, 0)) for k in ("proved", "likely", "triaged")]
        for rk in ("proved", "likely", "triaged"):
            md += ["", "## " + rk, "", "| sev | cls | view a | view b | agree |", "|---|---|---|---|---|"]
            md += ["| %s | %s | %s.%s (host +0x%X) | %s.%s (host +0x%X) | %d |"
                   % (r["sev"], r["cls"], r["a"], r["a_member"], r["a_host"][0], r["b"], r["b_member"], r["b_host"][0], r["agree"])
                   for r in rows if r["rank"] == rk]
        Path(opt("--md")).write_text("\n".join(md) + "\n")


if __name__ == "__main__":
    main()
