#!/usr/bin/env python3
"""Views of one shared context that disagree on the host layout (the M-130 / mps_lib.c class), ranked by proof.

A retail context (the film context of the MPV decoder, the MPS registry, a task object...) is reached by many
translation units, each through its own struct that lists only the members it touches and covers the rest with
`u8 unk_xxx[N]`. Under retail every view agrees because every offset is an ILP32 offset. On the host one member
widens (a callback, a pointer, a `long`) and every member behind it moves: two views of one object then read the
same console bytes at different host bytes.

  M-130  mpv_vlc.c `fn_12_11254` declared its own `MovieModule { u8 unk_000[0x2a8]; void (*callback)(..); ...;
         s32 current_frame /*0x308*/; }`; the canonical `MPVContext_u1` (include/sofdec/mpv_context.h) has
         `motion_skipped` at 0x2a8 too, but its pointers before 0x2a8 widen, so `macroblock_index` is at 0x498 on
         the host: the film context crashed at PC=0x100000000.
  r240   mps_lib.c kept the MPS registry's callbacks as pointers in 32-bit words ({callback 0, argument 4, error 8}
         over `MovieModule { u8 unk00[0xc]; s32 count; MovieEntry entries[]; }`): the host `error` lands on `entries`.

What it reports (r250: the r245 version reported 2,588 rows, about 5 plausible in 12 sampled; a row now needs an
accessed member and a link, and carries a rank). Every struct/union of the sources (headers included) is parsed
twice with libclang (aarch64 host, powerpc32 console; pairing by source position, as libembed_audit.py does) into
a table of leaves `path -> (retail offset, size, host offset, size, field location)` (nested records flattened,
arrays kept, padding arrays told apart by name). The host parse is also walked (function bodies and initialisers)
to collect, tree-wide:
  accessed members  every `MEMBER_REF_EXPR` (by field declaration), and every `(cast)p + K` byte offset from a
                    record pointer (matched to the leaf at retail offset K): a member nobody reads or writes
                    cannot misbehave, so a pair whose diverging members are never accessed is not reported;
  links             evidence that two records describe one object:
      cast     an explicit cast between pointers to the two records (through void * / u8 *);
      conv     an implicit pointer conversion between them (assignment, initialisation, return; the tree has
               none left: it compiles clean of incompatible-pointer conversions);
      call     an argument of one record type where the callee (an external function, its prototype in any
               translation unit) declares the other as that parameter; `proto` two declarations of one function
               name with different records at one parameter; (`_prolog` etc. are ignored: one per module);
      root     two casts of one global to the two records, e.g. `(MovieError *)lbl_12_bss_4DB8[0]` and
               `(MovieModule *)lbl_12_bss_4DB8[0]` (at most 8 records per root; call results do not count:
               `(T *)malloc()` links nothing); `rootl` the same for one local variable (weak: a function that
               dispatches on a type casts one pointer to several records);
      global   one external object declared with the two types in different files;
      table    two functions of one function-pointer table (same table initialiser) with the same parameter
               shape take the two records at one parameter index (`fn_12_78C0(MPVContext_u1 *, s32)` next to
               `fn_12_11254(MovieModule *, s32)`: the table's callers pass one context): weak, no object proof;
      name     the same struct name (not a generic one: Obj, Node, Ent, Src...) defined twice in one module or
               against a header: weak.
A pair of records is judged when it has a link, the same name, or (no link) one of the old shapes (same file with
a callback in a shared slot; 2+ shared slots from 0x100 on behind a pad; one far slot against a header the
module includes). Nested records are skipped, as are interface tables (every member a pointer) and the
generated data-unit layouts (Data_*/Obj_* under include/**/data/).
The conflicts between the two records:
  shift  one retail slot (offset, size) named in both, at two host offsets; kept when either member is accessed;
  alias  retail ranges that do not meet, host ranges that do (a widened member lands on a member of the other
         record: mps_lib.c `error` against `entries`); kept only when both members are accessed.
Ranks (the class in the key is V-slot, V-alias or V-name; the rank is only the severity):
  proved       a strong link (cast conv call proto root global) and a conflict whose view-side member is
               accessed (a conflict against a generated retail-layout declaration, an `Obj_*`/`Struct_*`
               record that nobody reads by name, is only `likely` unless that side is accessed too);
  likely       a strong link where only the other record's member is accessed, or a weak link (table, name, rootl);
  coincidence  no link: the old shapes only; shown with --all, never in the JSON by default.
`triaged` (--all) is a row cleared by hand in tools/portable/ctxview_triage.json.

  python3 tools/portable/ctxview_audit.py [FILE.c ...] [--only SUBSTR] [--rev REV] [--scope SUBSTR] [--all] [--jobs N]
                                          [--json OUT] [--md OUT] [--port DIR] [--triage FILE | --no-triage]
                                          [--raw FILE | --from-raw FILE]
  --only SUBSTR  report the pairs whose view file, function, record name or member contains SUBSTR (the whole
                 tree is still read, so the canonical record and the links are found)
  --scope SUBSTR parse only the files whose path contains SUBSTR (a module): faster, links and accesses outside
                 the scope are not seen (a canonical record read only elsewhere shows no access)
  --rev REV      audit the tree of a git revision (extracted to a scratch directory; the scan cache is off)
  --all          show the coincidence and triaged rows too (text and --json)
  --json OUT     the rows, one object each: rank, cls (V-slot/V-alias/V-name), file, fn (a function of the view's
                 file that accesses the member; empty for a view defined in a header), fns (every accessor seen,
                 `file:function`, for whoever has to fix the row), view, other, other_file, members
                 ("viewmember~othermember", no offsets), links, slots (offsets, kinds, who accesses). auditall
                 reads it through ad_ctxview (key = cls|file|fn|"view vs other (other_file): members")
  --raw / --from-raw  dump / reload the merged scan (records and evidence) to iterate on the judgement
  --triage FILE  rows a person read and cleared: tools/portable/ctxview_triage.json by default, a list of
                 {file, view, [other], [fn], [line], why}; they become `triaged` (r820: an entry of the USA file also closes the
                 row of its PAL/JP twin, see usa_twin)
`--selftest` scans throw-away fragment units (two records at one position, no port checkout needed).
A record of a generated PAL/JP unit is keyed by position and source text (ctxview_scan.rloc): the units of one TU have
line numbers of their own, and two different records must not be merged.
`--help` does not scan anything. The port checkout (.fzgx/portable/port or $FZGX_PORT) provides the compat headers
the host parse needs, as for libembed_audit.py. The per-file scan lives in ctxview_scan.py and is cached in
.fzgx/portable/scan_cache (valid while the file, its includes, ctxview_scan.py and _clang.py are unchanged; the
command line does not matter); the judgement (about 2 minutes on the whole tree) is not cached.

Validation (r250; `git show` revisions of this repository):
  488a4872 mps_lib.c      proved: the MovieError views of fn_12_6A90 and fn_12_6CA8 and fn_12_6DE8 (two), the MovieObject views of
                          fn_12_6D5C and fn_12_6DE8
                          against `MovieModule` (root link: all cast from lbl_12_bss_4DB8[0]); gone at 69e8ccef.
  69e8ccef mpv_vlc.c      likely: `MovieModule` (fn_12_11254) vs `MPVContext_u1`, callback 0x2A8 / motion_skipped
                          0x428, current_frame 0x30C / macroblock_index 0x498 (table link: the MPV dispatch
                          table holds fn_12_78C0 next to it); gone from the r250 work tree. Its sibling fn_12_11188
                          (`MovieContext`) stays `coincidence`: its table mates take other views.
  M-126 (SndVoice over AXART types) and M-127 (`sRelInfo`, a u8[8] buffer for two pointers) are not views of one
  context, so this audit finds nothing there (0 rows at 9739a3b3^ --scope sasnd and at 0cc840f9^ movie.c).
  libembed_audit.py's class: `--rev 9739a3b3^ --only sasnd` finds M-126; M-127 was not reproduced by libembed in
  one-file runs (driver.c + movie.c at 0cc840f9^).
Whole tree (work tree of r250 on 2026-12-04, HEAD a3d98353 plus the other lots' edits of src/): 3,899 files, no
parse error; proved 14, likely 87, coincidence 1,905, triaged 4. A cold scan costs about 40 CPU-minutes (0.6 s per
file); the next runs read the cache.
"""
import json
import multiprocessing
import os
import pickle
import re
import subprocess
import sys
import tempfile
from collections import defaultdict
from pathlib import Path

if __name__ == "__main__" and ("-h" in sys.argv[1:] or "--help" in sys.argv[1:]):
    print(__doc__)
    sys.exit(0)

sys.path.insert(0, str(Path(__file__).resolve().parent))
import _clang  # noqa: E402
import portflags  # noqa: E402
import ctxview_scan as scan  # noqa: E402
from ctxview_scan import OFFSET_NAME, OPAQUE, per_file  # noqa: E402

ROOT = _clang.ROOT
FAR = 0x100     # slots below this offset coincide between unrelated records
STRONG = {"cast", "conv", "root", "call", "proto", "global"}     # one object reaches both records
WEAK = {"table", "name", "rootl"}                                          # same family of functions / same symbol name
RANKS = ("proved", "likely", "coincidence")
RETAIL_DECL = re.compile(r"^(Obj|Struct|Data)_")
GENERIC_RECORDS = {"Obj", "Node", "Ent", "Src", "Dst", "Entry", "Item", "Data", "Work", "State", "Info", "Elem", "Link", "Object",
                   "Resource", "TblEntry", "Table", "List", "Record", "Slot", "Header", "Params", "Args", "Context"}   # chance twins
AMBIGUOUS = {"_prolog", "_epilog", "_unresolved"}      # one definition per REL module: same name, different functions


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


# ---- evidence merged over the tree ----------------------------------------------------------------------------

class Evidence:
    """Accessed members and the links between records, merged from every translation unit."""

    def __init__(self):
        self.acc = defaultdict(set)         # field location -> {(file, function)}
        self.raw = defaultdict(set)         # (record key, retail offset) -> {(file, function)}
        self.links = defaultdict(set)       # (record key, record key) -> {kind}
        self._roots = defaultdict(set)
        self._callargs = defaultdict(set)
        self._fsigs = defaultdict(set)
        self._gvars = defaultdict(set)
        self._tables = set()

    def add_link(self, a, b, kind):
        if a != b:
            self.links[(a, b) if a < b else (b, a)].add(kind)

    def feed(self, w):
        for k, v in w["acc"].items():
            self.acc[k].update(v)
        for k, v in w["raw"].items():
            self.raw[k].update(v)
        for a, b in w["cast"]:
            self.add_link(a, b, "cast")
        for a, b in w["conv"]:
            self.add_link(a, b, "conv")
        for rt, dst in w["root"]:
            self._roots[rt].add(dst)
        for name, i, k in w["callargs"]:
            self._callargs[(name, i)].add(k)
        for name, shape, keys in w["fsigs"]:
            self._fsigs[name].add((shape, keys))
        for name, k in w["gvars"]:
            self._gvars[name].add(k)
        self._tables.update(w["tables"])

    def finish(self):
        def pairs(keys, kind, cap=12):
            keys = sorted(keys)
            if 1 < len(keys) <= cap:
                for i, a in enumerate(keys):
                    for b in keys[i + 1:]:
                        self.add_link(a, b, kind)
        for rt, keys in self._roots.items():
            if rt[0] in ("g", "s"):     # a global: one object. A call result (an allocator, a getter) says nothing.
                pairs(keys, "root", cap=8)
            elif rt[0] == "l":          # a local variable cast to two records: often a function dispatching on a type
                pairs(keys, "rootl")
        for keys in self._gvars.values():
            pairs(keys, "global")
        declared = defaultdict(set)
        for name, sigs in self._fsigs.items():
            if name in AMBIGUOUS:
                continue
            for shape, keys in sigs:
                for i, k in enumerate(keys):
                    if k is not None:
                        declared[(name, i)].add(k)
        for key, ks in declared.items():
            pairs(ks, "proto")
            # an argument of one record type where the callee declares another: the same object seen twice
            for a in self._callargs.get(key, ()):
                for d in ks:
                    self.add_link(a, d, "call")
        for names in self._tables:
            groups = defaultdict(lambda: defaultdict(set))      # shape -> parameter index -> record keys
            for nm in names:
                for shape, keys in self._fsigs.get(nm, ()):
                    for i, k in enumerate(keys):
                        if k is not None:
                            groups[shape][i].add(k)
            for per_index in groups.values():
                for ks in per_index.values():
                    pairs(ks, "table")

    def leaf_accessed(self, key, v):
        """Is the leaf (retail offset, ..., field location) read or written by name or by a constant offset?"""
        fl = v[5]
        return fl in self.acc or (key, v[0]) in self.raw

    def leaf_functions(self, key, v):
        out = set(self.acc.get(v[5], ()))
        out |= self.raw.get((key, v[0]), set())
        return out


# ---- the judgement of one pair of records ---------------------------------------------------------------------

def module_of(f):
    return "/".join(f.split("/")[:3]) if f.startswith("src/") else f.rsplit("/", 1)[0]


def is_header(f):
    return f.endswith(".h")


def is_pad(path):
    last = path.lstrip("[]").rsplit(".", 1)[-1]
    return bool(OFFSET_NAME.match(last) or OPAQUE.match(last))


def slots(rec):
    """(retail offset, retail size) -> [(path, host offset, widening)] of the named scalar leaves."""
    out = defaultdict(list)
    for lp, (ro, rs, ho, hs, ptr, fl) in rec["leaves"].items():
        if lp.startswith("[]"):
            continue
        out[(ro, rs)].append((lp, ho, hs != rs))
    return out


def conflicts(ka, ra, kb, rb, ev):
    """Members of two records that name the same console bytes at different host bytes.
    shift: one retail slot (offset, size) at two host offsets. alias: retail ranges that do not meet, host ranges
    that do (a widened member of one record lands on a member of the other); both sides must be accessed."""
    out = []
    byslot = defaultdict(list)
    for lq, vb in rb["leaves"].items():
        if not lq.startswith("[]"):
            byslot[(vb[0], vb[1])].append((lq, vb))
    for lp, va in ra["leaves"].items():
        if lp.startswith("[]"):
            continue
        for lq, vb in byslot.get((va[0], va[1]), ()):
            if va[2] != vb[2]:
                out.append(dict(kind="shift", a=lp, b=lq, ro=va[0], ha=va[2], hb=vb[2],
                                acc_a=ev.leaf_accessed(ka, va), acc_b=ev.leaf_accessed(kb, vb), fa=va, fb=vb))
    live_a = [(p, v) for p, v in ra["leaves"].items() if not is_pad(p) and ev.leaf_accessed(ka, v)]
    live_b = [(p, v) for p, v in rb["leaves"].items() if not is_pad(p) and ev.leaf_accessed(kb, v)]
    for lp, va in live_a:
        for lq, vb in live_b:
            if va[0] + va[1] <= vb[0] or vb[0] + vb[1] <= va[0]:      # retail ranges disjoint
                if va[2] < vb[2] + vb[3] and vb[2] < va[2] + va[3]:   # host ranges overlap
                    out.append(dict(kind="alias", a=lp, b=lq, ro=va[0], ha=va[2], hb=vb[2], acc_a=True, acc_b=True,
                                    fa=va, fb=vb))
    return out


def evaluate(allrecs, incs_by_module, ev):
    """Returns the findings (one per record pair that has an accessed diverging member)."""
    allrecs = {k: r for k, r in allrecs.items()
               if not (r["name"].startswith(("Data_", "Obj_")) and "/data/" in r["file"])}
    shifted = {k for k, r in allrecs.items()
               if any(ro != ho or rs != hs for lp, (ro, rs, ho, hs, p, fl) in r["leaves"].items() if lp[:2] != "[]")}
    bymod = defaultdict(list)
    for k, r in allrecs.items():
        bymod[module_of(r["file"])].append(k)
    inc = [k for k, r in allrecs.items() if is_header(r["file"])]
    byname = defaultdict(list)
    for k, r in allrecs.items():
        if r["name"] and not r["name"].startswith("anon"):
            byname[r["name"]].append(k)
    sl = {k: slots(r) for k, r in allrecs.items()}
    nested = {k: set(map(tuple, r["contains"])) for k, r in allrecs.items()}
    seen, out = set(), []

    def judge(ka, kb):
        if ka == kb or (ka, kb) in seen or (kb, ka) in seen:
            return
        seen.add((ka, kb))
        if kb in nested[ka] or ka in nested[kb]:
            return
        linked = (ka, kb) in ev.links or (kb, ka) in ev.links
        if not linked and not any(s_ in sl[kb] for s_ in sl[ka]):
            return      # nothing to compare: no link and no retail slot in common
        ra, rb = allrecs[ka], allrecs[kb]
        a_c, b_c = not is_header(ra["file"]), not is_header(rb["file"])
        if a_c != b_c:
            view, canon = (ka, kb) if a_c else (kb, ka)
        else:
            view, canon = (ka, kb) if ra["rsize"] <= rb["rsize"] else (kb, ka)
        rv, rc = allrecs[view], allrecs[canon]
        named = [v for lp, v in rv["leaves"].items() if lp[:2] != "[]"]
        same_name = bool(ra["name"]) and ra["name"] == rb["name"]
        if named and all(v[4] for v in named) and not same_name:
            return      # an interface table (SJInterface, a vtable): every member is a pointer, not a context view
        links = set(ev.links.get((ka, kb) if ka < kb else (kb, ka), ()))
        if same_name and ra["name"] not in GENERIC_RECORDS and (
                module_of(ra["file"]) == module_of(rb["file"]) or is_header(ra["file"]) or is_header(rb["file"])):
            links.add("name")
        sa, sb = sl[view], sl[canon]
        shared = len(sa.keys() & sb.keys())
        why = ""
        if not links:
            # no link between the two records: keep only the shapes the old heuristics tied to one context. Every shape wants the view
            # in a .c file; the others are weighed only when a cheaper test leaves them possible (millions of pairs end here)
            if is_header(rv["file"]):
                return
            if rv["file"] == rc["file"] and shared >= 3 and any(
                    v[4] == 2 for lp, v in rv["leaves"].items() if (v[0], v[1]) in sb and lp[:2] != "[]"):
                why = "same file, %d slots, a callback in a shared slot" % shared
            else:
                far = [s for s in sa if s in sb and s[0] >= FAR]
                if not far:
                    return
                padded = any(lp[:2] == "[]" and v[1] >= 0x20 for lp, v in rv["leaves"].items())

                def agree():            # a shared slot widened on both sides
                    return any(w1 and w2 for s_ in sa if s_ in sb for (_, _, w1) in sa[s_] for (_, _, w2) in sb[s_])

                def same_leaf():        # a shared slot under the same member name on both sides
                    return any(p1.rsplit(".", 1)[-1] == p2.rsplit(".", 1)[-1] and not OFFSET_NAME.match(p1.rsplit(".", 1)[-1])
                               for s_ in sa if s_ in sb for (p1, _, _) in sa[s_] for (p2, _, _) in sb[s_])
                if len(far) >= 2 and (padded or len(far) >= 3) and (agree() or same_leaf()):
                    why = "%d slots from 0x%X on" % (len(far), min(s[0] for s in far))
                elif padded and is_header(rc["file"]) and rc["file"] in incs_by_module[module_of(rv["file"])]:
                    why = "a slot at 0x%X behind a pad, canonical record in a header" % far[0][0]
                else:
                    return
        cf = conflicts(view, rv, canon, rc, ev)
        live = [c for c in cf if (c["kind"] == "shift" and (c["acc_a"] or c["acc_b"])) or
                (c["kind"] == "alias" and c["acc_a"] and c["acc_b"])]
        if not live:
            return
        # the side that is the view: a conflict is "view-side" when the view's own member is accessed
        for c in live:
            c["acc_v"], c["acc_c"] = c["acc_a"], c["acc_b"]
        vlive = [c for c in live if c["acc_v"]]
        # a generated retail-layout declaration (Obj_*, Struct_*: members named by offset) is never read by name:
        # the proof needs the declaration side to be touched too (a data unit initialised at retail offsets)
        decl = "v" if RETAIL_DECL.match(rv["name"]) else "c" if RETAIL_DECL.match(rc["name"]) else None
        declonly = decl is not None and not any(c["acc_" + decl] for c in live)
        if links & STRONG and vlive and not declonly:
            rank = "proved"
        elif links & STRONG or links & WEAK:
            rank = "likely"
        else:
            rank = "coincidence"
        fns = set()
        for c in (vlive or live):
            fns |= ev.leaf_functions(view, c["fa"]) if c["acc_v"] else ev.leaf_functions(canon, c["fb"])
        # the function that reaches the view's member, from the view's own file; a header view has no function
        # of its own (the first accessor anywhere would re-key the row whenever another one appears)
        mine = sorted(x for x in fns if x[0] == rv["file"])
        fn = mine[0][1] if mine else ""
        members = sorted({"%s~%s" % (c["a"], c["b"]) for c in live})
        out.append(dict(
            rank=rank,
            cls="V-name" if "name" in links else ("V-alias" if all(c["kind"] == "alias" for c in live) else "V-slot"),
            file=rv["file"], line=rv["line"], fn=fn, fns=["%s:%s" % x for x in sorted(fns)[:4]],
            view=rv["name"] or "anon", other=rc["name"] or "anon", other_file=rc["file"], other_line=rc["line"],
            shared=shared, diverge=len(live), links=sorted(links), why=why, members=members,
            slots=[dict(ro=c["ro"], view=c["a"], view_host=c["ha"], other=c["b"], other_host=c["hb"], kind=c["kind"],
                        acc="%s%s" % ("v" if c["acc_v"] else "", "c" if c["acc_c"] else "")) for c in
                   sorted(live, key=lambda c: (c["ro"], c["a"]))[:6]]))

    for pair in sorted(ev.links):
        if pair[0] in allrecs and pair[1] in allrecs:
            judge(pair[0], pair[1])
    for name, ks in byname.items():
        if len(ks) > 1:
            for i, ka in enumerate(ks):
                for kb in ks[i + 1:]:
                    if ka in shifted or kb in shifted:
                        judge(ka, kb)
    far_index = defaultdict(list)       # (retail offset, size) -> the .c records with a named leaf there
    for k, r in allrecs.items():
        if not is_header(r["file"]):
            for s_ in sl[k]:
                if s_[0] >= FAR:
                    far_index[s_].append(k)
    # judge() drops a pair with no link and no retail slot in common at once, and millions of pairs are such: test it here, on sets
    slotsets = {k: frozenset(v) for k, v in sl.items()}
    linked = defaultdict(set)
    for a, b in ev.links:
        linked[a].add(b)
        linked[b].add(a)
    for k in sorted(shifted):
        mine, partners = slotsets[k], linked.get(k, ())
        for group in (bymod[module_of(allrecs[k]["file"])], inc):
            for kb in group:
                if kb in partners or not mine.isdisjoint(slotsets[kb]):
                    judge(k, kb)
        if is_header(allrecs[k]["file"]):
            for s_ in sl[k]:
                if s_[0] >= FAR:
                    for kb in far_index.get(s_, ()):
                        judge(k, kb)
    # one row per (view record, canonical name): the pair with the best rank and the most live members stands for the twins
    best = {}
    order = {r: i for i, r in enumerate(RANKS)}
    for f in out:
        k = (f["file"], f["line"], f["view"], f["other"], f["cls"])     # the view: two fragment units share line numbers
        rk = lambda g: (order[g["rank"]], -g["diverge"], g["other_file"], g["other_line"])  # noqa: E731 - a total order
        if k not in best or rk(f) < rk(best[k]):
            best[k] = f
    return list(best.values())


def scan_files(jobs):
    """Parse every job (one per file) and merge their records and evidence."""
    njobs = int(opt("--jobs", os.cpu_count() or 1))
    if njobs <= 1 or len(jobs) <= 1:
        it, pool = map(per_file, jobs), None
    else:
        pool = multiprocessing.get_context("fork").Pool(njobs)
        it = pool.imap(per_file, jobs, chunksize=2)
    try:
        return merge(it, len(jobs))
    finally:
        if pool is not None:
            pool.close()
            pool.join()


def merge(results, total=0):
    """The records and the evidence of every file's scan."""
    allrecs, incs_by_module, ev = {}, defaultdict(set), Evidence()
    for n, r in enumerate(results, 1):
        if n % 250 == 0:
            print(f"{n}/{total} files", file=sys.stderr)
        if r.get("error"):
            print(f"extract error {r['path']}: {r['error']}", file=sys.stderr)
            continue
        allrecs.update(r["recs"])
        incs_by_module[module_of(r["path"])].update(r["includes"])
        ev.feed(r["walk"])
    return allrecs, dict(incs_by_module), ev


SELFTEST_UNITS = {
    # two fragment units of one regional TU: View and Other sit at the same line and column and are different records
    "x__a.c": """struct View { int unk_0; int count; };
struct Canon { void *cb; int count; };
int fa(struct Canon *c) { return ((struct View *)c)->count; }
""",
    # the same record at the same position in a second unit is the same record
    "x__c.c": """struct View { int unk_0; int count; };
int fc(struct View *v) { return v->count; }
""",
    # read last: keyed by position alone it replaces View
    "x__b.c": """struct Other { int unk_0; int total; };
int fb(struct Other *o) { return o->total; }
""",
}


def selftest():
    bad = 0

    def check(what, got, want):
        nonlocal bad
        ok = got == want
        bad += not ok
        print(("ok   " if ok else "FAIL ") + what + ("" if ok else f": got {got!r}, want {want!r}"))

    with tempfile.TemporaryDirectory(prefix="ctxview_self_") as tmp:
        d = Path(tmp).resolve() / ".fzgx/portable/regfrag/GFZP01"
        d.mkdir(parents=True)
        results = []
        for name, text in SELFTEST_UNITS.items():
            p = d / name
            p.write_text(text)
            scan._REAL[str(p)] = "src/rel/x/x_regional.c"      # what _clang.rel answers for a unit of this TU
            args = portflags.clang_front(None) + ["-w"]
            results.append(per_file.__wrapped__((str(p), name, ["--target=aarch64-none-elf"] + args,
                                                 ["--target=powerpc-none-eabi"] + args)))
        check("the units parse", [r.get("error") for r in results], [None] * len(SELFTEST_UNITS))
        allrecs, incs, ev = merge(results)
        check("different records at one position stay apart, equal ones are one",
              sorted(r["name"] for r in allrecs.values()), ["Canon", "Other", "View"])
        check("a fragment record is reported in its TU", sorted({r["file"] for r in allrecs.values()}),
              ["src/rel/x/x_regional.c"])
        ev.finish()
        rows = evaluate(allrecs, defaultdict(set, incs), ev)
        check("the row names the record that was cast, and the functions that reach it",
              [(f["rank"], f["view"], f["other"], f["fns"]) for f in rows],
              [("proved", "View", "Canon", ["src/rel/x/x_regional.c:fa", "src/rel/x/x_regional.c:fc"])])
    print(f"ctxview_audit --selftest: {'PASS' if not bad else 'FAIL'} ({bad} failure(s))")
    return 1 if bad else 0



def usa_twin(path):
    """r820: the USA file a PAL/JP copy (`x_palNN_regional.c`, `x_regional.c`, `regional/x_palNN_rN.c`, `regional/x.c`) is the
    regional twin of. A triage entry of the USA file (same view, other record and function) closes the row of its twin: the
    copy holds the same function over the same records, and the entries' reasons are about the records."""
    if "_regional.c" not in path and "/regional/" not in path:
        return path
    return re.sub(r"(?:_pal\w*?)?(?:_r\d+)?(?:_regional)?\.c$", ".c", path.replace("/regional/", "/"))


def main():
    if "--selftest" in sys.argv:
        return selftest()
    port = Path(opt("--port") or os.environ.get("FZGX_PORT") or ROOT / ".fzgx/portable/port")
    rev = opt("--rev")
    valued = {"--only", "--jobs", "--json", "--md", "--rev", "--port", "--scope", "--triage", "--raw", "--from-raw"}
    explicit = [a for i, a in enumerate(sys.argv[1:], 1) if a.endswith(".c") and sys.argv[i - 1] not in valued]
    root = ROOT
    if rev:
        tmp = Path(tempfile.mkdtemp(prefix="ctxview_rev_")).resolve()
        scan.REV_TMP.append(tmp)
        subprocess.run("git archive %s include src | tar -x -C %s" % (rev, tmp), shell=True, check=True, cwd=ROOT)
        root = tmp
    common = portflags.clang_front(port) + ["-I", str(root / "include"), "-I", str(port / "build/probe/include"), *portflags.version_defines("GFZE01"), "-ferror-limit=0", "-w"]
    files = explicit or _clang.source_files([], data=True)
    if opt("--scope") and not explicit:
        files = [f for f in files if opt("--scope") in f]
    jobs = []
    for f in files:
        p = root / f
        if p.exists():
            inc = ["-I", str(p.parent)]
            jobs.append((str(p), f, ["--target=aarch64-none-elf"] + common + inc,
                         ["--target=powerpc-none-eabi"] + common + inc))
    raw_in = opt("--from-raw")
    if raw_in:
        with open(raw_in, "rb") as fh:
            allrecs, incs_by_module, ev = pickle.load(fh)
    else:
        allrecs, incs_by_module, ev = scan_files(jobs)
        if opt("--raw"):
            with open(opt("--raw"), "wb") as fh:
                pickle.dump((allrecs, incs_by_module, ev), fh)
    ev.finish()
    findings = evaluate(allrecs, defaultdict(set, incs_by_module), ev)
    only = opt("--only")
    if only:
        findings = [f for f in findings if only in f["file"] or only in f["view"] or only in f["other"]
                    or only in f["other_file"] or only in f["fn"] or any(only in s["view"] or only in s["other"] for s in f["slots"])]
    triage_file = Path(opt("--triage") or Path(__file__).with_name("ctxview_triage.json"))
    triage = json.loads(triage_file.read_text()) if triage_file.exists() and "--no-triage" not in sys.argv else []
    for f in findings:
        twin = usa_twin(f["file"])
        for t in triage:
            if (t["file"] in (f["file"], twin) and t.get("view", f["view"]) == f["view"]
                    and t.get("other", f["other"]) == f["other"] and t.get("line", f["line"]) == f["line"]
                    and t.get("fn", f["fn"]) == f["fn"]):
                f["rank"], f["triaged"] = "triaged", t["why"]
    order = {"proved": 0, "likely": 1, "coincidence": 2, "triaged": 3}
    findings.sort(key=lambda f: (order[f["rank"]], f["file"], f["fn"], f["view"], f["other"]))
    allrows = "--all" in sys.argv
    shown = [f for f in findings if allrows or f["rank"] in ("proved", "likely")]
    cnt = defaultdict(int)
    for f in findings:
        cnt[f["rank"]] += 1
    lines = ["# ctxview_audit", "", "%d finding(s): %s" % (len(findings), ", ".join(
        "%s %d" % (r, cnt[r]) for r in ("proved", "likely", "coincidence", "triaged") if cnt[r])), ""]
    for f in shown:
        sl = "; ".join("0x%X %s host 0x%X / %s host 0x%X [%s %s]" % (s["ro"], s["view"], s["view_host"], s["other"],
                                                                      s["other_host"], s["kind"], s["acc"]) for s in f["slots"][:3])
        lines.append("- [%s %s] %s:%s `%s` vs `%s` (%s:%d) links=%s: %d live member(s): %s%s" % (
            f["rank"], f["cls"], f["file"], f["fn"] or "?", f["view"], f["other"], f["other_file"], f["other_line"],
            ",".join(f["links"]) or "none", f["diverge"], sl, ("  -- " + f["triaged"]) if f.get("triaged") else ""))
    text = "\n".join(lines) + "\n"
    if opt("--json"):
        rows = [f for f in findings if allrows or f["rank"] in ("proved", "likely")]
        Path(opt("--json")).write_text(json.dumps(rows, indent=1))
    if opt("--md"):
        Path(opt("--md")).write_text(text)
    print(text)


if __name__ == "__main__":
    sys.exit(main())

