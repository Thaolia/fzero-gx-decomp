#!/usr/bin/env python3
"""Views of one shared context that disagree on the host layout (the M-130 / M-127 / M-126 / r240 class).

A retail context (the film context of the MPV decoder, the MPS work, `sRelInfo`, `SndVoice`) is reached by
many translation units, each through its own local struct that lists only the members it touches and covers
the rest with `u8 unk_xxx[N]`. Under retail every view agrees because every offset is an ILP32 offset. On the
host one member widens (a callback, a pointer, a `long`) and every member behind it moves by 4: a view that
keeps a pointer where the real object holds a 32-bit word, or whose pad arrays assume 4-byte pointers, reads
its later members at another byte than the canonical record does.

  M-130  mpv_vlc.c `fn_12_11254` declared its own `MovieModule { u8 unk_000[0x2a8]; void (*callback)(..);
         u8 unk_2ac[0x5c]; s32 current_frame /*0x308*/; ...; s32 field_314; }`; the canonical
         `MPVContext_u1` (include/sofdec/mpv_context.h) has `motion_skipped` at 0x2a8 too, but its pointers
         before 0x2a8 widen, so `macroblock_index` is at 0x310 on the host and the view's `current_frame`
         at 0x30c: the callback word was read as 8 bytes, the film context crashed at PC=0x100000000.
  r240   mps_lib.c kept the MPS work's callbacks as pointers in 32-bit words ({callback 0, argument 4,
         error 8, count 0xC} next to the 0xC0-byte entries {state 0, unk04 4, ...}).

How it works. Every struct/union definition of the files (and of the headers they include) is parsed twice
with libclang, for the host (aarch64) and for the console (powerpc32), as libembed_audit.py does, and the two
parses are paired by source position. Each record becomes a table of leaves `path -> (retail offset, retail
size, host offset, host size)`: named scalars and pointers (nested records are flattened, arrays and padding
are skipped). A member whose size differs between the ABIs WIDENS; a leaf whose host offset differs from its
retail offset is SHIFTED.

  V-slot   Two records A and B (not one nested in the other) have named leaves at the same retail offset and
           size (3 or more slots, or 1 when the records share their name) and the host offsets of one slot
           differ (A.cur@0x30c vs B.macroblock_index@0x310): the same console bytes are read at two host
           bytes. A is the view (defined in a .c file or the smaller record), B the canonical one.
  V-name   One struct name defined twice with a shared member at a different host offset (or a different
           retail offset: the twin is not the same record any more).
Ranks: HIGH, a view defined in a .c file against a record of the same module directory or of include/, and
the diverging member comes after a widening member of the view or of the other record; MEDIUM, the same with
2 shared slots, or a header against a header; LOW (--all), the rest. One line per pair.

  python3 tools/portable/ctxview_audit.py [FILE.c ...] [--only SUBSTR] [--rev REV] [--scope SUBSTR] [--all] [--jobs N]
                                          [--json OUT] [--md OUT] [--port DIR] [--triage FILE]
  --only SUBSTR  report the pairs whose view file, record name or member contains SUBSTR (the whole tree is
                 still read, so the canonical record is found)
  --scope SUBSTR parse only the files whose path contains SUBSTR (a module): faster, the pairs are
                 module-local anyway; the headers they include still provide the canonical records
  --rev REV      audit the tree of a git revision (extracted to a scratch directory) instead of the work tree
  --all          show LOW rows too (and the triaged ones with their reason)
  --triage FILE  rows a person read and cleared: tools/portable/ctxview_triage.json by default, a list of
                 {file, view, [other], [line], why}; they become LOW. --no-triage ignores the file
`--help` does not scan anything. The port checkout (.fzgx/portable/port or $FZGX_PORT) provides the compat
headers the host parse needs, as for libembed_audit.py.

Rules (a pair is reported only when the host offsets of one shared slot differ):
  same name        the same struct name defined twice in one module (or against a header): any shared slot;
  same file        a view of a .c file against another record of that file with 3 or more shared slots, one of
                   the view's shared members being a function pointer (mps_lib.c before r240);
  far slots        2 or more shared slots from 0x100 on, the view padded by a 0x20+ byte array and a pointer
                   against a pointer (or one member name) in a shared slot, or 3 or more slots (M-130);
  one far slot     one shared slot from 0x100 on behind a pad, the canonical record being a header the module
                   includes (MEDIUM: fn_12_11188 / fn_12_77F4 read `macroblocks_per_row` at 0x1D8).
Skipped: records nested in one another, interface tables (every member a pointer), the generated data-unit
layouts (Data_*/Obj_* in include/**/data/). A row a person read and cleared goes into
tools/portable/ctxview_triage.json (reason mandatory); it becomes LOW.

Validation (r245), `--scope movie_module` (a module is a few seconds; the whole tree 3 minutes):
  --rev 488a4872   mps_lib.c before r240: HIGH rows for the six MPS views (fn_12_6D5C_MovieObject,
                   fn_12_6DE8_MovieObject, fn_12_6A90_MovieError, fn_12_6CA8_MovieModule_u1/MovieError,
                   fn_12_6DE8_MovieError) against MovieEntry, and mpv_vlc.c's MovieModule against MPVContext_u1;
  --rev HEAD       (after r240, 69e8ccef) only the mpv_vlc.c row among the HIGH ones: `MovieModule` (fn_12_11254) callback
                   0x2A8 / current_frame 0x308 / field_314 0x314 against MPVContext_u1 motion_skipped / macroblock_index /
                   cbp_mask, which sit at host 0x428 / 0x498 / 0x4A4 (the view said 0x2A8 / 0x30C / 0x318);
  work tree        the row is gone, `MovieContext` (fn_12_11188) and `MovieObject` (fn_12_77F4) too.
The MEDIUM rows are leads (flat integer or float records that share slots by chance are the usual noise).
"""
import json
import multiprocessing
import os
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

ci, K, ROOT = _clang.ci, _clang.K, _clang.ROOT
TK = ci.TypeKind
REV_TMP = []
FAR = 0x100     # slots below this offset coincide between unrelated records (two records share 3 words at 0x2A8..0x314 by design only)
OFFSET_NAME = re.compile(r"^(unk|field|pad|value|arg|at|lab|v)_?[0-9A-Fa-f]{1,4}$", re.I)   # named after its offset: no evidence
OPAQUE = re.compile(r"^(pad|_pad|unused|fill|gap|reserved|dummy|padding|_)", re.I)


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


def real(f):
    if f is None:
        return None
    r = _clang.rel(f)
    if r:
        return r
    for tmp in REV_TMP:
        try:
            return str(Path(f).resolve().relative_to(tmp))
        except ValueError:
            pass
    return None


def rec_name(decl, t):
    name = decl.spelling
    if name and not name.startswith(("struct (", "union (", "(unnamed", "(anonymous")):
        return name
    sp = t.spelling
    if sp and not sp.startswith(("struct (", "union (", "(", "struct ", "union ")):
        return sp.replace("const ", "").replace("volatile ", "").strip()
    if sp.startswith(("struct ", "union ")) and "(" not in sp:
        return sp.split(" ", 1)[1].strip()
    return ""


def ptr_code(ft):
    """0 not a pointer, 1 data pointer, 2 function pointer."""
    if ft.kind != TK.POINTER:
        return 0
    return 2 if ft.get_pointee().get_canonical().kind in (TK.FUNCTIONPROTO, TK.FUNCTIONNOPROTO) else 1


def _loc(decl):
    loc = decl.location
    return (real(loc.file.name) if loc.file else None, loc.line, loc.column)


def flatten(t, base=0, path="", out=None, contains=None, depth=0):
    """Leaves of a record type: path -> (offset, size, is_pointer_like). Nested records are flattened;
    arrays, bit-fields and padding names are skipped (opaque)."""
    out = {} if out is None else out
    if depth > 6:
        return out
    for f in t.get_fields():
        if f.is_bitfield():
            continue
        ft = f.type.get_canonical()
        off = base + f.get_field_offsetof() // 8
        name = (path + "." + f.spelling if path else f.spelling) if f.spelling else path
        if ft.kind == TK.RECORD:
            if contains is not None:
                contains.add(_loc(ft.get_declaration()))
            flatten(ft, off, name, out, contains, depth + 1)
            continue
        if ft.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.VARIABLEARRAY):
            et = ft.element_type.get_canonical()
            if et.kind == TK.RECORD and contains is not None:
                contains.add(_loc(et.get_declaration()))
            out["[]" + name] = (off, max(ft.get_size(), 0), et.kind == TK.POINTER)
            continue
        if ft.get_size() <= 0 or not f.spelling or OPAQUE.match(f.spelling):
            continue
        out[name] = (off, ft.get_size(), ptr_code(ft))
    return out


def records(tu, main):
    """{(file, line, col): {name, file, line, leaves, size, contains}} of the struct/union definitions of the
    translation unit: every top-level one (headers included) and every one nested in the main file."""
    out = {}

    def take(c):
        if c.kind not in (K.STRUCT_DECL, K.UNION_DECL) or not c.is_definition():
            return
        loc = c.location
        f = real(loc.file.name) if loc.file else None
        if f is None:
            return
        t = c.type.get_canonical()
        if t.get_size() <= 0:
            return
        key = (f, loc.line, loc.column)
        if key in out:
            return
        cont = set()
        leaves = flatten(t, 0, "", None, cont)
        out[key] = dict(name=rec_name(c, c.type), file=f, line=loc.line, size=t.get_size(), leaves=leaves,
                        contains=sorted(cont, key=str))

    for c in tu.cursor.get_children():
        take(c)
        loc = c.location
        if loc.file is not None and os.path.realpath(loc.file.name) == os.path.realpath(main):
            # a struct defined inside a function body is a block-scope view: found by the one-level walk below
            if c.kind == K.FUNCTION_DECL and c.is_definition():
                for d in c.get_children():
                    if d.kind == K.COMPOUND_STMT:
                        for st in d.get_children():
                            if st.kind == K.DECL_STMT:
                                for dd in st.get_children():
                                    take(dd)
    return out


def per_file(job):
    path, name, argsa, argsp = job
    idx = ci.Index.create()
    res = {}
    for abi, args in (("h", argsa), ("r", argsp)):
        try:
            tu = idx.parse(path, args=args, options=0)
            res[abi] = records(tu, path)
            if abi == "h":
                incs = sorted({x for x in (real(i.include.name) for i in tu.get_includes()) if x})
        except Exception as e:  # noqa: BLE001 - one odd construct must not drop the file
            return {"path": name, "error": "%s: %r" % (abi, e), "recs": {}}
    out = {}
    for key, h in res["h"].items():
        r = res["r"].get(key)
        if r is None:
            continue
        leaves = {}
        for lp, (ho, hs, hp) in h["leaves"].items():
            rv = r["leaves"].get(lp)
            if rv is not None:
                leaves[lp] = (rv[0], rv[1], ho, hs, max(hp, rv[2]))
        out[key] = dict(name=h["name"], file=h["file"], line=h["line"], hsize=h["size"], rsize=r["size"],
                        leaves=leaves, contains=h["contains"])
    return {"path": name, "recs": out, "includes": incs}


per_file = _clang.job_cached(per_file)


def module_of(f):
    return "/".join(f.split("/")[:3]) if f.startswith("src/") else f.rsplit("/", 1)[0]


def is_header(f):
    return f.endswith(".h")


def slots(rec):
    """(retail offset, retail size) -> [(path, host offset, widening)] of the named scalar leaves."""
    out = defaultdict(list)
    for lp, (ro, rs, ho, hs, ptr) in rec["leaves"].items():
        if lp.startswith("[]"):
            continue
        out[(ro, rs)].append((lp, ho, hs != rs))
    return out


def widening_before(rec, ro):
    return any(rs != hs and r0 < ro for lp, (r0, rs, ho, hs, p) in rec["leaves"].items())


def evaluate(allrecs, incs_by_module):
    """allrecs: {key: record}. Returns the list of findings (one per unordered pair)."""
    # generated data-unit layouts (Data_lbl_*, Obj_*: one named member per retail offset) meet every record
    allrecs = {k: r for k, r in allrecs.items()
               if not (r["name"].startswith(("Data_", "Obj_")) and "/data/" in r["file"])}
    # records that matter on one side: a widening or shifted leaf
    shifted = {k for k, r in allrecs.items()
               if any(ro != ho or rs != hs for lp, (ro, rs, ho, hs, p) in r["leaves"].items() if lp[:2] != "[]")}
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
        ra, rb = allrecs[ka], allrecs[kb]
        sa, sb = sl[ka], sl[kb]
        shared = [s for s in sa if s in sb]
        if not shared:
            return
        same_name = bool(ra["name"]) and ra["name"] == rb["name"]
        diverge, n = [], 0
        for s in shared:
            n += 1
            for (pa, ha, wa) in sa[s]:
                for (pb, hb, wb) in sb[s]:
                    if ha != hb:
                        diverge.append((s[0], pa, ha, pb, hb))
        if same_name:
            # a shared member (same path) at another retail offset is the twin diverging from its twin
            for lp, (ro, rs, ho, hs, p) in ra["leaves"].items():
                v = rb["leaves"].get(lp)
                if v is not None and lp[:2] != "[]" and (v[0], v[1]) != (ro, rs):
                    diverge.append((ro, lp, ho, lp, v[2]))
        if not diverge:
            return
        single = False
        # who is the view: the record defined in a .c file, else the smaller
        a_c, b_c = not is_header(ra["file"]), not is_header(rb["file"])
        if a_c != b_c:
            view, canon = (ka, kb) if a_c else (kb, ka)
        else:
            view, canon = (ka, kb) if ra["rsize"] <= rb["rsize"] else (kb, ka)
        rv, rc = allrecs[view], allrecs[canon]
        named = [v for lp, v in rv["leaves"].items() if lp[:2] != "[]"]
        if named and all(v[4] for v in named) and not same_name:
            return      # an interface table (SJInterface, a vtable): every member is a pointer, not a context view
        local = not is_header(rv["file"])
        far = [s for s in shared if s[0] >= FAR]
        padded = any(lp[:2] == "[]" and v[1] >= 0x20 for lp, v in rv["leaves"].items())
        same_file = rv["file"] == rc["file"]
        # a pointer against a pointer in one slot (a callback against a callback), or the same member name:
        # flat integer records share slots by chance, a context and its view share the pointers
        agree = any(w1 and w2 for s_ in shared for (_, _, w1) in sa[s_] for (_, _, w2) in sb[s_])
        same_leaf_name = any(p1.rsplit(".", 1)[-1] == p2.rsplit(".", 1)[-1] and not OFFSET_NAME.match(p1.rsplit(".", 1)[-1])
                             for s_ in shared for (p1, _, _) in sa[s_] for (p2, _, _) in sb[s_])
        # Unrelated records meet by chance at small offsets: the pair must show it is one object seen twice.
        if same_name:
            if module_of(ra["file"]) != module_of(rb["file"]) and not (is_header(ra["file"]) or is_header(rb["file"])):
                return
            why = "same name"
        elif same_file and n >= 3 and local and any(
                p == 2 for lp, (ro, rs, ho, hs, p) in rv["leaves"].items() if (ro, rs) in sb and lp[:2] != "[]"):
            why = "same file, %d slots, a callback in a shared slot" % n
        elif len(far) >= 2 and (padded or len(far) >= 3) and local and (agree or same_leaf_name):
            why = "%d slots from 0x%X on" % (len(far), min(s[0] for s in far))
        elif far and padded and local and is_header(rc["file"]) and rc["file"] in incs_by_module[module_of(rv["file"])]:
            why = "a slot at 0x%X behind a pad, canonical record in a header" % far[0][0]
            single = True
        else:
            return
        first = min(d[0] for d in diverge)
        wid = widening_before(rv, first + 1) or widening_before(rc, first + 1)
        close = module_of(rv["file"]) == module_of(rc["file"]) or is_header(rc["file"])
        if local and close and wid and not single:
            rank = "HIGH"
        elif local and close and wid:
            rank = "MEDIUM"
        elif close and wid:
            rank = "MEDIUM"
        else:
            rank = "LOW"
        out.append(dict(rank=rank, kind="V-name" if same_name else "V-slot", file=rv["file"], line=rv["line"],
                        view=rv["name"] or "anon", other=rc["name"] or "anon", other_file=rc["file"],
                        other_line=rc["line"], shared=n, diverge=len(diverge),
                        why=why, slots=[dict(ro=d[0], view=d[1], view_host=d[2], other=d[3], other_host=d[4])
                               for d in sorted(set(diverge))[:6]]))

    far_index = defaultdict(list)       # (retail offset, size) -> the .c records with a named leaf there
    for k, r in allrecs.items():
        if not is_header(r["file"]):
            for s_ in sl[k]:
                if s_[0] >= FAR:
                    far_index[s_].append(k)
    for k in shifted:
        for kb in bymod[module_of(allrecs[k]["file"])]:
            judge(k, kb)
        for kb in inc:
            judge(k, kb)
        if is_header(allrecs[k]["file"]):
            # a header record is canonical for every module: its far slots find the views, shifted or not
            for s_ in sl[k]:
                if s_[0] >= FAR:
                    for kb in far_index.get(s_, ()):
                        judge(k, kb)
    for name, ks in byname.items():
        if len(ks) > 1:
            for i, ka in enumerate(ks):
                for kb in ks[i + 1:]:
                    if ka in shifted or kb in shifted:
                        judge(ka, kb)
    # one row per (view record, canonical name): the pair with the most shared slots stands for the twins
    best = {}
    for f in out:
        k = (f["file"], f["line"], f["other"], f["kind"])
        if k not in best or f["shared"] > best[k]["shared"]:
            best[k] = f
    return list(best.values())


def main():
    port = Path(opt("--port") or os.environ.get("FZGX_PORT") or ROOT / ".fzgx/portable/port")
    rev = opt("--rev")
    valued = {"--only", "--jobs", "--json", "--md", "--rev", "--port", "--scope", "--triage"}
    explicit = [a for i, a in enumerate(sys.argv[1:], 1) if a.endswith(".c") and sys.argv[i - 1] not in valued]
    root = ROOT
    if rev:
        tmp = Path(tempfile.mkdtemp(prefix="ctxview_rev_")).resolve()
        REV_TMP.append(tmp)
        subprocess.run("git archive %s include src | tar -x -C %s" % (rev, tmp), shell=True, check=True, cwd=ROOT)
        root = tmp
    common = ["-std=gnu11", "-ffreestanding", "-nostdinc", "-fno-builtin", "-fsigned-char", "-D__SWITCH__",
              "-include", str(port / "src/compat/mwcc_intrinsics.h"), "-I", str(port / "src/compat"),
              "-I", str(root / "include"), "-I", str(port / "build/probe/include"), "-DBUILD_VERSION=0",
              "-DVERSION_GFZE01", "-DNDEBUG=1", "-D__declspec(x)=", "-ferror-limit=0", "-w"]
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
    njobs = int(opt("--jobs", os.cpu_count() or 1))
    if njobs <= 1 or len(jobs) <= 1:
        it, pool = map(per_file, jobs), None
    else:
        pool = multiprocessing.get_context("fork").Pool(njobs)
        it = pool.imap(per_file, jobs, chunksize=2)
    allrecs, incs_by_module = {}, defaultdict(set)
    try:
        for n, r in enumerate(it, 1):
            if n % 250 == 0:
                print(f"{n}/{len(jobs)} files", file=sys.stderr)
            if r.get("error"):
                print(f"extract error {r['path']}: {r['error']}", file=sys.stderr)
                continue
            allrecs.update(r["recs"])
            incs_by_module[module_of(r["path"])].update(r["includes"])
    finally:
        if pool is not None:
            pool.close()
            pool.join()
    findings = evaluate(allrecs, incs_by_module)
    only = opt("--only")
    if only:
        findings = [f for f in findings if only in f["file"] or only in f["view"] or only in f["other"]
                    or only in f["other_file"] or any(only in s["view"] or only in s["other"] for s in f["slots"])]
    triage_file = Path(opt("--triage") or Path(__file__).with_name("ctxview_triage.json"))
    triage = json.loads(triage_file.read_text()) if triage_file.exists() and "--no-triage" not in sys.argv else []
    for f in findings:
        for t in triage:
            if (t["file"] == f["file"] and t.get("view", f["view"]) == f["view"]
                    and t.get("other", f["other"]) == f["other"] and t.get("line", f["line"]) == f["line"]):
                f["rank"], f["triaged"] = "LOW", t["why"]
    order = {"HIGH": 0, "MEDIUM": 1, "LOW": 2}
    findings.sort(key=lambda f: (order[f["rank"]], f["file"], f["line"], f["other"]))
    shown = [f for f in findings if "--all" in sys.argv or f["rank"] != "LOW"]
    cnt = defaultdict(int)
    for f in findings:
        cnt[f["rank"]] += 1
    lines = ["# ctxview_audit", "", "%d finding(s): %s" % (len(findings), ", ".join(
        "%s %d" % (r, cnt[r]) for r in ("HIGH", "MEDIUM", "LOW") if cnt[r])), ""]
    for f in shown:
        sl = "; ".join("0x%X %s host 0x%X / %s host 0x%X" % (s["ro"], s["view"], s["view_host"], s["other"],
                                                            s["other_host"]) for s in f["slots"][:4])
        lines.append("- [%s %s] %s:%d `%s` vs `%s` (%s:%d): %d shared slot(s), %d diverge: %s" % (
            f["rank"], f["kind"], f["file"], f["line"], f["view"], f["other"], f["other_file"], f["other_line"],
            f["shared"], f["diverge"], sl))
    text = "\n".join(lines) + "\n"
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(findings, indent=1))
    if opt("--md"):
        Path(opt("--md")).write_text(text)
    print(text)


if __name__ == "__main__":
    main()
