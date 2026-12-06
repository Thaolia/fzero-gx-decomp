#!/usr/bin/env python3
"""Storage sized for retail that reaches a callback typed for the host record (the M-101 class, r600).

M-101 (6f79bd09): the avload loaders open a file through the callbacks the module registered (`fn_80070D60(callbacks)`):
`h = ((s32 (*)())lbl_801A6D24)();` calls the getter `u8 *fn_1_565E8(void) { return lbl_1_bss_6C7DC; }` (a `u8[100]`, sized for
the retail `LoadFile` of 0x5C bytes), then hands `h` to the other callbacks, which take a `LoadFile *`. On the host `LoadFile`
holds an `AvFile` with pointers and is 0x80 bytes: every texture or model load wrote 16 bytes over the head of the order
table that the linker put behind the array (`entries[0].drawFunc`, `entries[1].next`), and the draw walk jumped to a float.
It took four requests (M-098 .. M-101) and a watch thread to find it. overlay_audit.py, extsize_audit.py, libembed_audit.py and
lp64_audit.py X-retail follow an object to the views that name it in the same function or through a typed parameter; none
follows it through a callback table, where the getter and the consumers meet only at run time. The same shape: an object handed
to a registered function (`fn_1_3F8C(name, F, &obj, prio)`, a thread or alarm entry) whose parameter is a record that the host
widened (M-106's `LGFFData` in a slot sized for retail; M-127's `u8 sRelInfo[8]` is the library-record version, libembed's).

fnptr_audit.py's value flow resolves an indirect call site to the functions registered in its slot (a table filled by the
caller and copied by a registration function, a member, a cast integer). This audit adds, per file and per ABI (libclang,
aarch64 = host, powerpc = retail, the port's flags; one pass shared with cbview_audit.py's extractor):
  objects     a global or static object whose address (`&g`, an array that decays) is returned by a function, or is an argument
              of an indirect call or of a registration `G(.., F, .., &g, ..)`, with its size on both targets;
  results     a local that receives the result of a call and is passed as an argument of another call.
and checks, for every callee F that the resolver gives and every record V that F's parameter is typed (or cast) to:

  S-over   the object is smaller than V on the host and holds V on retail (`sizeof_r(V) <= size_r(obj) < sizeof_h(V)`): the
           object was sized for the retail record. link `getter` (the object is the value a getter callback returns, passed to
           another callback: M-101), `arg` (the object is the argument of a resolved indirect call) or `reg` (the argument of a
           registration of F). HIGH. A V that does not fit the object on retail either is `info`: a partial view.
  S-getter a getter callback returns the address of an object that is smaller than the record the consumers take, without the
           host size of the record being known to exceed it (no widening): not reported (it would be every getter).

`triaged` = a row of tools/portable/cbsize_triage.json ([{file, object, record?, callee?, why}], `why` mandatory). Keys are stable
(`S-over|file of the object|object|record|callee`, no line numbers).

  python3 tools/portable/cbsize_audit.py [FILE.c ...] [--only SUBSTR] [--scope SUBSTR] [--all] [--rev REV] [--jobs N]
        [--json OUT] [--md OUT] [--triage F | --no-triage] [--no-scan-cache] [--regional] [--raw OUT.pkl | --from-raw IN.pkl]

--raw / --from-raw save the per-file extraction and evaluate a saved one again (seconds instead of minutes).
--rev REV audits a git revision (scratch copy, private scan cache; a whole-tree scan takes 15 to 25 minutes cold). Validation, run
with explicit files: `--rev 6f79bd09~1 src/rel/main_rel/objput.c src/dol/av/avload.c src/rel/main_rel/load.c
src/dol/fn_80070AC0.c src/dol/fn_80070E1C.c` reports `lbl_1_bss_6C7DC` (100 bytes) against `LoadFile` (0x5C retail, 0x80 host)
through the getter `fn_1_565E8` and the callbacks `fn_1_45730`, `fn_1_45850`, `fn_1_458A0`, `fn_1_45B2C`. On HEAD, whole tree:
no proved row (that is the recall on M-101 and nothing else: it is not a precision measurement).

Not seen: an object reached through a pointer variable or a member (`return g.buf`, `p = &g; return p`), a record passed through a
`void *` table slot rather than a parameter, a callee the resolver does not find (a table read from disc, a pointer copied by
memcpy), a stack buffer returned by a callee (undefined anyway), sizes decided at run time (an allocation).
Exit status 0 (rows are a report).
"""
import collections
import fnmatch
import json
import multiprocessing
import os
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
    rev = opt("--rev")
    if not rev or os.environ.get("CBSIZE_REV_CHILD"):
        return
    live = Path.cwd().resolve()
    tmp = Path(tempfile.mkdtemp(prefix="cbsize_rev_")).resolve()
    subprocess.run("git archive %s include src config | tar -x -C %s" % (rev, tmp), shell=True, check=True, cwd=live)
    (tmp / "build/GFZE01").mkdir(parents=True)
    (tmp / "build/GFZE01/include").symlink_to(live / "build/GFZE01/include")
    args = []
    for i, a in enumerate(sys.argv[1:], 1):
        if a == "--rev" or sys.argv[i - 1] == "--rev":
            continue
        if sys.argv[i - 1] in ("--json", "--md", "--triage", "--port", "--raw", "--from-raw"):
            a = str((live / a).resolve())
        args.append(a)
    env = dict(os.environ, CBSIZE_REV_CHILD="1", FZGX_SCAN_CACHE_DIR=str(tmp / ".scan_cache"))
    if "--triage" not in args:
        args += ["--triage", str(HERE / "cbsize_triage.json")]
    if "--port" not in args:
        args += ["--port", str(Path(os.environ.get("FZGX_PORT") or live / ".fzgx/portable/port").resolve())]
    r = subprocess.run([sys.executable, str(Path(__file__).resolve())] + args, cwd=tmp, env=env)
    sys.exit(r.returncode)


if __name__ == "__main__":
    _rev_reexec()

import _clang as C  # noqa: E402
import cbview_audit as CB  # noqa: E402
import fnptr_audit as FP  # noqa: E402
import portflags  # noqa: E402
import viewshift_audit as V  # noqa: E402
from _clang import K, ci  # noqa: E402

TK = ci.TypeKind
ROOT = C.ROOT
sys.setrecursionlimit(20000)
SEVORDER = {"HIGH": 0, "MED": 1, "LOW": 2}
RANKORDER = {"proved": 0, "likely": 1, "triaged": 2, "info": 3}
SEVLOW = {"HIGH": "high", "MED": "med", "LOW": "low"}


class CsExtractor(CB.CbExtractor):
    """The callback extractor plus the objects whose address leaves a function and the locals that carry call results."""

    def __init__(self, tu, main):
        super().__init__(tu, main)
        self.fret = {}          # F -> (object name, size)   the object `return`ed by address
        self.cobj = {}          # (line, col, arg index) -> (object name, size, callee or None, erased parameter)
        self.cfun = {}          # (line, col) -> [(arg index, function)] function addresses among the arguments
        self.lres = {}          # (function, local) -> (line, col) of the call whose result it holds
        self.cflow = {}         # (line, col, arg index) -> [(line, col) of the calls whose results the argument holds]

    def obj_of(self, e):
        """(name, size) of the global or static object an expression points to: `&g`, an array `g` that decays, `(T)&g`."""
        e = CB.plain(e)
        amp = False
        if e is not None and e.kind == K.UNARY_OPERATOR and V.unop(e) == V.UO_ADDR:
            ks = V.kids(e)
            e = CB.plain(ks[0]) if ks else None
            amp = True
        if e is None or e.kind != K.DECL_REF_EXPR or e.referenced is None or e.referenced.kind != K.VAR_DECL:
            return None
        r = e.referenced
        t = r.type.get_canonical()
        if not (amp or t.kind in (TK.CONSTANTARRAY,)):
            return None
        par = r.semantic_parent
        if par is None or par.kind != K.TRANSLATION_UNIT:
            return None
        size = t.get_size()
        return (r.spelling, size) if size > 0 else None

    def note_res(self, var, rhs):
        e = CB.plain(rhs)
        if e is not None and e.kind == K.CALL_EXPR:
            self.lres[(self.cur, var)] = (e.location.line, e.location.column)

    def cbw(self, n, mode):
        k = n.kind
        if k == K.VAR_DECL:
            ks = V.kids(n)
            if ks and ks[-1].kind != K.INIT_LIST_EXPR:
                self.note_res(n.spelling, ks[-1])
        elif k == K.BINARY_OPERATOR and V.op_of(n) == "Assign":
            ks = V.kids(n)
            lhs = CB.plain(ks[0]) if len(ks) == 2 else None
            if lhs is not None and lhs.kind == K.DECL_REF_EXPR and lhs.referenced is not None:
                self.note_res(lhs.referenced.spelling, ks[1])
        elif k == K.RETURN_STMT:
            ks = V.kids(n)
            o = self.obj_of(ks[0]) if ks else None
            if o:
                self.fret.setdefault(self.cur, o)
        super().cbw(n, mode)

    def cb_call(self, n):
        super().cb_call(n)
        loc = n.location
        if loc.file is None or loc.file.name != self.main:
            return
        core = CB.plain(list(n.get_children())[0]) if list(n.get_children()) else None
        callee = None
        if core is not None and core.kind == K.DECL_REF_EXPR and core.referenced is not None \
                and core.referenced.kind == K.FUNCTION_DECL:
            callee = core.referenced.spelling
        args = list(n.get_arguments())
        fns = [(q, CB.func_of(a)) for q, a in enumerate(args) if CB.func_of(a)]
        pts = CB.param_types(core.referenced) if callee is not None else CB.param_types(list(n.get_children())[0])
        if callee is not None and fns:
            self.cfun[(loc.line, loc.column)] = fns
        for q, a in enumerate(args):
            o = self.obj_of(a)
            if o:
                self.cobj[(loc.line, loc.column, q)] = (o[0], o[1], callee, q < len(pts) and CB.erased(pts[q]))
            e = CB.plain(a)
            if e is not None and e.kind == K.DECL_REF_EXPR and e.referenced is not None:
                src = self.lres.get((self.cur, e.referenced.spelling))
                if src:
                    self.cflow.setdefault((loc.line, loc.column, q), []).append(src)


def per_file(job):
    path, name, argsa, argsp = job
    idx = ci.Index.create()
    res = {}
    fp = None
    for abi, args in (("h", argsa), ("r", argsp)):
        tu = idx.parse(path, args=args, options=0)
        ex = CsExtractor(tu, path)
        try:
            ex.run()
            if abi == "h":
                fp = FP.per_file(tu, path)
        except Exception as e:  # noqa: BLE001
            return {"path": name, "error": "%s: %r" % (abi, e)}
        res[abi] = ex
    h, r = res["h"], res["r"]
    out = dict(path=name, recs={}, flows={}, acc=[], raws={}, ptrt=[])
    for rid, hv in h.recs.items():
        rv = r.recs.get(rid)
        if rv is None:
            continue
        paths = list(dict.fromkeys(list(rv[4]) + list(hv[4])))
        lv = tuple((p, rv[4].get(p), hv[4].get(p)) for p in paths)
        out["recs"][rid] = (hv[0], hv[1], hv[2], rv[3], hv[3], lv, hv[5], hv[6])
    out["acc"] = [k + (v,) for k, v in h.acc.items()]
    out["ptrt"] = sorted(h.ptrt)
    out["cb"] = dict(
        fparams={f: {j: sorted(s) for j, s in d.items()} for f, d in h.fparams.items()},
        fptr=h.fptr, fraw=[], addr=sorted(h.addr), direct=sorted(h.direct), inv={}, reg={},
        sites=[s for s in (fp or {}).get("sites", [])], fnptr={k: (fp or {}).get(k) for k in ("facts", "edges")})
    out["cs"] = dict(
        fret={f: (v[0], v[1], r.fret[f][1]) for f, v in h.fret.items() if f in r.fret},
        cobj={k: (v[0], v[1], r.cobj[k][1], v[2], v[3]) for k, v in h.cobj.items() if k in r.cobj},
        cfun=dict(h.cfun), cflow={k: sorted(set(v)) for k, v in h.cflow.items()})
    return out


per_file = C.job_cached(per_file)


def lab(path):
    """the file of a unit (a PAL/JP fragment unit reads as its `*_regional.c`)"""
    return C.rel(str(ROOT / path)) or path


def evaluate(results):
    recs, _f, _a, _r, _p = V.load(results)
    fparams, fptr, _fraw, _addr, _direct, _inv, _reg, callees = CB.merge(results)
    fret = {}
    sites = []              # (file, line, col, q, object, size host, size retail, callee, kind)
    flows = []              # (file, line, col, q, [(line, col)])
    cfun = {}
    for r in results:
        cs = r.get("cs")
        if not cs:
            continue
        fret.update({f: (lab(r["path"]),) + v for f, v in cs["fret"].items()})
        for (line, col, q), (name, sh, sr, callee, er) in cs["cobj"].items():
            if er:      # the parameter hides the object's type (`void *`, a byte pointer, an integer wide enough for an address)
                sites.append((r["path"], line, col, q, name, sh, sr, callee))      # the unit's own path: keys the call sites
        for (line, col), fns in cs["cfun"].items():
            cfun[(r["path"], line, col)] = fns
        for (line, col, q), srcs in cs["cflow"].items():
            flows.append((r["path"], line, col, q, srcs))
    rows = {}

    def emit(kind, path, obj, sh, sr, f, j, why):
        path = lab(path)
        for vrid in sorted(fparams.get(f, {}).get(j, ())):
            v = recs.get(vrid)
            if v is None or not CB.named(v, True) or v.hsize <= sh or v.hsize == v.rsize:
                continue
            fits_ret = v.rsize <= sr
            key = "S-over|%s|%s|%s" % (path, obj, v.name)
            row = rows.get(key)
            if row is not None:         # the same object and record through another callee: one row, the callees listed
                if f not in row["callees"]:
                    row["callees"].append(f)
                continue
            rows[key] = dict(
                check="S-over", file=path, line=0, view=obj, member=f, record=v.name, record_file=v.file, fn=f, link=kind,
                rank="proved" if fits_ret else "info", sev="HIGH" if fits_ret else "LOW", key=key, callee=f, callees=[f],
                param=j, object=obj, size_host=sh, size_retail=sr, record_host=v.hsize, record_retail=v.rsize,
                msg="`%s` (%d bytes on the host, %d on retail) reaches `%s` parameter %d typed `%s` (%d bytes retail, %d host)%s "
                    "[%s: %s]" % (obj, sh, sr, f, j, v.name, v.rsize, v.hsize,
                                  "" if fits_ret else ", which does not fit on retail either", kind, why))
    for (path, line, col, q, name, sh, sr, callee) in sites:
        if callee is None:
            for f in sorted(callees.get((path, line, col), ())):
                emit("arg", path, name, sh, sr, f, q, "indirect call argument %d" % q)
        else:
            for p, f in cfun.get((path, line, col), ()):
                ps = fptr.get(f)
                if ps and q == p + 1:       # `G(name, F, &object, ..)`: the argument right after the function
                    emit("reg", path, name, sh, sr, f, ps[0], "registered with `%s` by `%s`" % (f, callee))
    for (path, line, col, q, srcs) in flows:
        for f2 in sorted(callees.get((path, line, col), ())):
            for (l1, c1) in srcs:
                for f1 in sorted(callees.get((path, l1, c1), ())):
                    if f1 in fret:
                        opath, name, sh, sr = fret[f1]
                        emit("getter", opath, name, sh, sr, f2, q, "`%s` returns it, passed on as argument %d" % (f1, q))
    for row in rows.values():
        if len(row["callees"]) > 1:
            row["msg"] += " (also %s)" % ", ".join("`%s`" % c for c in sorted(row["callees"])[1:6])
    return list(rows.values()), recs


def load_triage(path):
    p = Path(path)
    if not p.exists():
        return []
    out = json.loads(p.read_text())
    for r in out:
        if not r.get("why") or not r.get("file") or not r.get("object"):
            raise SystemExit("cbsize_triage: every entry needs file, object and `why`: %r" % (r,))
    return out


def main():
    port = Path(opt("--port") or os.environ.get("FZGX_PORT") or ROOT / ".fzgx/portable/port")
    valued = {"--only", "--scope", "--jobs", "--json", "--md", "--rev", "--triage", "--port", "--raw", "--from-raw"}
    explicit = [a for i, a in enumerate(sys.argv[1:], 1) if a.endswith(".c") and sys.argv[i - 1] not in valued]
    common = portflags.clang_front(port) + ["-I", str(ROOT / "include"), "-I", str(ROOT / "build/GFZE01/include"),
                                            "-I", str(port / "build/probe/include"), *portflags.version_defines("GFZE01"),
                                            "-ferror-limit=0", "-w"]
    files = explicit or C.source_files([], data=True)
    if opt("--scope") and not explicit:
        files = [f for f in files if opt("--scope") in f]
    jobs = []
    for f in files:
        p = ROOT / f
        if p.exists():
            inc = ["-I", str(p.parent)]
            jobs.append((str(p), f, ["--target=aarch64-none-elf"] + common + inc, ["--target=powerpc-none-eabi"] + common + inc))
    results = []
    njobs = int(opt("--jobs", os.cpu_count() or 1))
    if opt("--from-raw"):
        import pickle
        results = pickle.loads(Path(opt("--from-raw")).read_bytes())
        jobs = []
        it, pool = iter(()), None
    elif njobs <= 1 or len(jobs) <= 1:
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
    rows, recs = evaluate(results)
    only = opt("--only")
    if only:
        rows = [r for r in rows if only in r["file"] or only in r["object"] or only in r["record"] or only in r["callee"]]
    triage = [] if "--no-triage" in sys.argv else load_triage(opt("--triage", HERE / "cbsize_triage.json"))
    for r in rows:
        r["sev_name"] = r["sev"]
        if r["rank"] == "proved":
            for t in triage:
                if fnmatch.fnmatch(r["file"], t["file"]) and r["object"] == t["object"] \
                        and r["record"] in CB.as_list(t.get("record", r["record"])) \
                        and r["callee"] in CB.as_list(t.get("callee", r["callee"])):
                    r["rank"] = "triaged"
                    r["msg"] += " | triaged: " + t["why"]
                    break
        r["sev"] = SEVLOW[r["sev_name"]] if r["rank"] == "proved" else "info"
    rows.sort(key=lambda r: (RANKORDER[r["rank"]], SEVORDER[r["sev_name"]], r["file"], r["object"], r["record"]))
    for r in rows:
        if r["rank"] == "proved" or "--all" in sys.argv or only:
            print("%-4s %-8s %-6s %s %s: %s" % (r["sev_name"], r["rank"], r["check"], r["file"], r["object"], r["msg"]))
    counts = collections.Counter(r["rank"] for r in rows)
    print("proved %d, triaged %d, info %d" % (counts["proved"], counts["triaged"], counts["info"]))
    print("files %d, records %d" % (len(files), len(recs)))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps({"counts": dict(counts), "findings": rows}, indent=1, default=list) + "\n")
    if opt("--md"):
        md = ["# cbsize_audit (tools/portable/cbsize_audit.py)", ""]
        md += ["- %s: %d" % (k, counts.get(k, 0)) for k in ("proved", "triaged", "info")]
        md += ["", "| sev | file | object | record | what |", "|---|---|---|---|---|"]
        md += ["| %s | %s | %s | %s | %s |" % (r["sev_name"], r["file"], r["object"], r["record"], r["msg"].replace("|", "\\|"))
               for r in rows if r["rank"] in ("proved", "triaged")]
        Path(opt("--md")).write_text("\n".join(md) + "\n")


if __name__ == "__main__":
    main()
