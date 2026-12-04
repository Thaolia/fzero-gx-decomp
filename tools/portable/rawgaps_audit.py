#!/usr/bin/env python3
"""Raw accesses, retail-sized windows and 32-bit callback slots over records that widen on LP64 (r285).

Three shapes the other audits leave open, found with one libclang pass (aarch64 host; the retail ILP32 layout of every
record is emulated with copy_audit.layout(), as copy_audit/extsize do). A record "widens" when it holds a pointer,
a `long` or an `uptr`/`sptr`: its host size differs from its PowerPC size and every member behind the first such
member sits at another offset.

  G-raw   A raw access `p[k]`, `((T *)p)[k]`, `*(T *)((u8 *)p + K)`, `*(T *)(base + K)` (K a constant byte offset, `base`
          an integer address) whose base is proved to be a widening record R, and K is the retail offset of a member of
          R that lives elsewhere on the host (the M-124 class: `entry2[4] &= ~1`). rawoff_audit does this textually for
          the base typings it knows; this pass differs in evidence: libclang types (a cast of an R-typed expression, a
          local bound only to such expressions, a parameter whose every caller passes an R: the whole call graph, not one
          level, `argflow` fixpoint). `also` names the audits that already report the same function.
  G-win   A constant-size window over a widening record:
            loop   a `for`/`while` over a constant bound that indexes a raw pointer with the loop variable
                   (`for (i = 0; i < 22; i++) w[i] = pkt[i]`): the extent N * sizeof(elt) is a retail size;
            blob   a struct copy through a cast to a pointer-free record `*(Blob *)p = *(Blob *)q` (copy_audit skips
                   struct assignments as "host-consistent": false when one side is a blob sized for the retail record);
            call   any call that passes a pointer to R and a numeric constant equal to k * retail sizeof(R)
                   (`memset(p, 0, 0x58)`, `DCFlushRange(p, 0xA20)`, `DVDRead(.., p, 0x58, ..)`: copy_audit looks only at the
                   copiers, stride_audit at allocators).
          The window [off, off + N) is compared leaf by leaf on the host and on the console with copy_audit.window_diff
          (a pointer cut or shifted: proved; a data member: likely; pad only: coincidence); a whole-record window of the
          retail size that stops short of the host record's tail counts as a cut.
  G-call  An integer read from a 32-bit slot (struct member, array element, global, or a local/parameter fed from one)
          converted to a function pointer: `((void (*)(void))obj->cb)()`, `fn = (void (*)())tab[i]`. Whatever was stored there,
          the cast reads a value cut to 32 bits on LP64 unless the slot goes through FZGX_MMU_ADDR. trunc_audit /
          fnptr_audit / imgaddr_audit follow what is stored at the store site (`slot = (u32)fn`) and miss a slot filled
          through a raw offset, a table copy, an `uptr` view or another module; this check starts from the reader.
            proved  slot is a member/global and the tree stores a pointer, a function or a FZGX_MMU_HANDLE into it
            likely  member/global slot with no pointer store seen (written by a raw offset, a copy, disc data)
            coincidence  local or parameter origin only.

Ranks (as imgaddr_audit / ctxview_audit): proved, likely, triaged (tools/portable/rawgaps_triage.json:
[{file, fn, check, why}], `why` mandatory; `check` and `fn` optional), coincidence (`--all`). Keys are stable
(`check|file|fn|detail`, no line numbers).

  python3 tools/portable/rawgaps_audit.py [FILE.c ...] [--only SUBSTR] [--check G-raw,G-win,G-call] [--all]
        [--rev REV] [--scope SUBSTR] [--jobs N] [--json OUT] [--md OUT] [--triage F | --no-triage] [--no-known] [--no-scan-cache]

--rev REV audits the tree of a git revision: `git archive` into a scratch directory (include, src, config), the audit
runs there (cwd = that tree; the scan cache of the copy is private; build/GFZE01/include is linked from the live tree).
Evidence handled: a local that is moved (`v += n`, `v++`, `&v`) keeps its record but loses its constant offsets.
Not handled: flow-sensitive proofs (a local reused for another object is the union of its bindings), accesses through
a record's own byte-array member (padptr_audit / padview_audit), non-constant windows (`n * 4`), loops that count down.

Coverage against the existing audits (r285): G-raw over a constant offset repeats what rawoff_audit finds for the typings
it knows (it re-finds M-124's fn_1_D123C, DVDGetDriveStatus and interview.c fn_17_3A28 on `--rev a74aac41~1`) and adds
the callers' record (`argflow`) and the local bindings as evidence, which raised emb_memcard.c fn_3_E6F8 (a LOW row of
rawoff: `named in the function`) to proved and found bg_san_c.c fn_1_DB9B0 (`*(f32 *)((u8 *)v1 + 32)`, scale at host
0x24). G-win loop/call/blob and G-call are new: copy_audit looks at copiers only and skips struct assignments, stride_audit
at k * size operands of allocators, fnptr/trunc/imgaddr at the store site.

Validation (r285):
  --rev c6699e67~1 --scope src/rel/movie_module   G-call: mpv_dec.c fn_12_975C reads the decoder's and the stream's callbacks
        as `((fn_12_975C_Fn0)*(u32 *)(arg1->unk_0 + 24))(...)` (19 rows: words at +0x18, +0x1C, +0x20, +0x298..+0x2B0 read
        as functions); HEAD: none.
  --rev a74aac41~1                                G-raw: fn_1_D123C (callee evidence), DVDGetDriveStatus, fn_17_3A28.
  a scratch file with one instance of every shape (loop clear, memset, sizeit(p, 0x10), blob copy, callbacks in a u32
        array / member / raw word, raw +0xC over a pointer record): every shape is reported.
  Not found by this audit and covered elsewhere: mps_lib.c before 69e8ccef (ctxview_audit: pointers in 32-bit view words),
  M-127 sRelInfo (libembed_audit), the f32[22] packet declarations before r250 (extsize_audit E-widen), 0x1248 strides (stride_audit).
HEAD (r285, 3,899 sources): proved 1 (emb_memcard.c fn_3_E6F8), likely 0, triaged 2 (ghost.c fn_1_EB8F4, lg.c fn_8006BCF8),
coincidence 8 (a constant that is a DMA length, a coordinate or an id next to a record pointer); G-call: 0 conversions of a
32-bit slot to a function pointer, 0 function addresses stored into a narrow slot.
"""
import collections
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
    if not rev or os.environ.get("RAWGAPS_REV_CHILD"):
        return
    live = Path.cwd().resolve()
    tmp = Path(tempfile.mkdtemp(prefix="rawgaps_rev_")).resolve()
    subprocess.run("git archive %s include src config | tar -x -C %s" % (rev, tmp), shell=True, check=True, cwd=live)
    (tmp / "build/GFZE01").mkdir(parents=True)
    (tmp / "build/GFZE01/include").symlink_to(live / "build/GFZE01/include")
    args = []
    for i, a in enumerate(sys.argv[1:], 1):
        if a == "--rev" or sys.argv[i - 1] == "--rev":
            continue
        if sys.argv[i - 1] in ("--json", "--md", "--triage", "--known-dir"):
            a = str((live / a).resolve())           # outputs and inputs named relative to the live tree
        args.append(a)
    env = dict(os.environ, RAWGAPS_REV_CHILD="1", FZGX_SCAN_CACHE_DIR=str(tmp / ".scan_cache"))
    if "--triage" not in args:
        args += ["--triage", str(HERE / "rawgaps_triage.json")]
    if "--known-dir" not in args and "--no-known" not in args:
        args += ["--no-known"]
    r = subprocess.run([sys.executable, str(Path(__file__).resolve())] + args, cwd=tmp, env=env)
    sys.exit(r.returncode)


if __name__ == "__main__":
    _rev_reexec()

import _clang as C  # noqa: E402
from _clang import scan, source_files  # noqa: E402
from copy_audit import severity, window_diff  # noqa: E402
from rawgaps_scan import per_file  # noqa: E402

ROOT = C.ROOT
RANKORDER = {"proved": 0, "likely": 1, "triaged": 2, "coincidence": 3}
SEV = {"proved": "high", "likely": "med", "triaged": "info", "coincidence": "low"}
SIZE_PARAM = re.compile(r"size|len|count|bytes|num|^n$|cnt|length", re.I)
BLOCK_CALLEE = re.compile(r"memset|memcpy|memmove|bzero|Clear|Zero|DCFlush|DCStore|DCInval|DCZero|Fill|Copy|Move|Block", re.I)
SIZE_CALLEE = re.compile(r"memset|memcpy|memmove|bzero|clear|zero|copy|alloc|DCFlush|DCStore|DCInval|DCZero|DVDRead|"
                         r"Read|Write|Load|Fill|Set|OSBlock|ARQ|Move", re.I)


# --- evaluation ----------------------------------------------------------------------------------------------------

def host_of(info, ro):
    """Host offset of the leaf that starts at retail offset `ro`, or None."""
    for (nm, lh, hsz, lr, rsz, kind) in info["leaves"]:
        if lr == ro:
            return lh, nm, kind
    return None


def first_leaf_at(info, ro):
    for (nm, lh, hsz, lr, rsz, kind) in info["leaves"]:
        if lr == ro and kind != "pad":
            return nm, lh, hsz, rsz, kind
    for (nm, lh, hsz, lr, rsz, kind) in info["leaves"]:
        if lr == ro:
            return nm, lh, hsz, rsz, kind
    return None


def merge(results):
    types = {}
    allr = collections.defaultdict(list)
    for r in results:
        types.update(r["types"])
        for k in ("raw", "win", "argflow", "conv", "stores", "blob", "uses", "pcast"):
            allr[k] += r[k]
    return types, allr


def solve_params(argflow):
    """Records every parameter (callee, index) receives from every caller, through pass-through parameters."""
    direct = collections.defaultdict(dict)
    edges = collections.defaultdict(set)
    for a in argflow:
        key = (a["callee"], a["i"])
        for t, ev in a["recs"].items():
            direct[key].setdefault(t, "param")
        for p in a["params"]:
            edges[key].add(tuple(p))
    changed = True
    rounds = 0
    while changed and rounds < 12:
        changed = False
        rounds += 1
        for key, srcs in edges.items():
            for s in srcs:
                for t in list(direct.get(s, ())):
                    if t not in direct[key]:
                        direct[key][t] = "param"
                        changed = True
    return direct


def solve_pcast(pcast, argflow):
    """{(fn, param index): {record key}}: the records a function's own body (or declaration) views a parameter as, and
    those of the callees it passes the parameter on to."""
    pc = collections.defaultdict(set)
    for p in pcast:
        pc[(p["fn"], p["i"])].add(p["rec"])
    edges = [((a["callee"], a["i"]), tuple(q)) for a in argflow for q in a["params"]]    # callee param <- caller param
    for _ in range(4):
        grown = False
        for dst, src in edges:
            for t in list(pc.get(dst, ())):
                if t not in pc[src]:
                    pc[src].add(t)
                    grown = True
        if not grown:
            break
    return pc


def attach_uses(sites, uses, pc):
    """Add the callee-typed evidence: a local passed to a parameter its callee views as a record."""
    by = collections.defaultdict(list)
    for u in uses:
        by[(u["file"], u["fn"], tuple(u["var"]))].append(u)
    for s in sites:
        if not s.get("base"):
            continue
        for u in by.get((s["file"], s["fn"], tuple(s["base"])), ()):
            for t in pc.get((u["callee"], u["i"]), ()):
                s["recs"].setdefault(t, "callee")


def host_off_matches(types, tk, kc):
    """(host offset, leaf name, leaf kind, leaf host size) of the member that starts at retail offset kc, or None."""
    info = types[tk]
    l = first_leaf_at(info, kc)
    if l is None:
        return None
    nm, lh, hsz, rsz, kind = l
    return lh, nm, kind, hsz


def short(types, tk):
    return types[tk]["name"]


def eval_raw(types, raw, params):
    rows = []
    seen = set()
    for s in raw:
        if s.get("moved") and s["form"] != "loop":
            continue
        Kc = s["K"]
        recs = dict(s["recs"])
        for p in s["params"]:
            for t, ev in params.get(tuple(p), {}).items():
                if t not in recs:
                    recs[t] = "param"
        if not recs:
            continue
        outs = {}
        for tk, ev in recs.items():
            info = types[tk]
            if info["hs"] == info["rs"] or Kc >= info["rs"]:
                continue
            m = host_off_matches(types, tk, Kc)
            if m is None:
                continue
            outs[tk] = (ev,) + m
        if not outs:
            continue
        bad = {tk: v for tk, v in outs.items() if v[1] != Kc}
        if not bad:
            continue
        hosts = {v[1] for v in outs.values()}
        agree = len(hosts) == 1 and len(outs) == len(bad)
        kinds = {v[0] for v in bad.values()}
        leafk = {v[3] for v in bad.values()}
        if kinds <= {"type", "local"} and agree and len(outs) == 1:
            rank = "proved"
        elif agree and kinds <= {"type", "local", "param", "callee"}:
            rank = "likely"
        else:
            rank = "coincidence"
        if leafk <= {"pad"}:
            rank = "coincidence"
        tk0 = sorted(bad)[0]
        v0 = bad[tk0]
        key = ("G-raw", s["file"], s["fn"], short(types, tk0), hex(Kc))
        if key in seen:
            continue
        seen.add(key)
        rows.append(dict(check="G-raw", rank=rank, file=s["file"], line=s["line"], fn=s["fn"],
                         record=short(types, tk0), form=s["form"],
                         key="G-raw|%s|%s|%s|%s %s" % (s["file"], s["fn"], short(types, tk0), hex(Kc), s["form"]),
                         msg="raw %s at retail +0x%X over %s: member %s (%s) lives at host +0x%X, not +0x%X%s%s" % (
                             s["form"], Kc, short(types, tk0), v0[2] or "<elt>", v0[3], v0[1], Kc,
                             " [records: %s]" % ", ".join(sorted(short(types, t) for t in outs)) if len(outs) > 1 else "",
                             " [evidence: %s]" % "+".join(sorted(kinds)))))
    return rows


def window_rows(types, win, blob, params):
    rows = []
    seen = set()

    def tail_cut(info, N):
        return N == info["rs"] < info["hs"]

    def diffs_for(info, ro, N):
        if info["hs"] and N % info["hs"] == 0 and N // info["hs"] <= 16:
            return None         # a whole number of host records: sized with the host layout (or ambiguous)
        h = host_of(info, ro)
        if h is None:
            return None
        ho = h[0]
        d = window_diff(info, ho, ro, N > info["rs"], N)
        if ro == 0 and tail_cut(info, N):
            tail = [l for l in info["leaves"] if l[1] + l[2] > N and l[5] != "pad"]
            d.append(("<tail>", "ptr" if any(l[5] == "ptr" for l in tail) else "data" if tail else "pad",
                      N, info["hs"], N, info["rs"]))
        return d

    def recs_of(s, extra=None):
        r = dict(s["recs"])
        for p in s["params"]:
            for t, ev in params.get(tuple(p), {}).items():
                r.setdefault(t, "param")
        return r

    def emit(check_form, s, tk, ev, d, N, ro, extra=""):
        info = types[tk]
        sev = severity(d)
        if ev in ("type", "local"):
            rank = {"high": "proved", "med": "likely", "low": "coincidence"}[sev]
        elif ev == "unsized":
            rank = "coincidence"
        else:
            rank = {"high": "likely", "med": "likely", "low": "coincidence"}[sev]
        det = "; ".join("%s[%s] host %d/%d retail %d/%d" % (x[0] or "<elt>", x[1], x[2], x[3], x[4], x[5]) for x in d[:3])
        key = ("G-win", s["file"], s["fn"], check_form, info["name"], N, ro)
        if key in seen:
            return
        seen.add(key)
        rows.append(dict(check="G-win", rank=rank, file=s["file"], line=s["line"], fn=s["fn"], record=info["name"],
                         form=check_form,
                         key="G-win|%s|%s|%s %s +0x%X N=0x%X%s" % (s["file"], s["fn"], check_form, info["name"], ro, N,
                                                                  extra and "|" + extra),
                         msg="%s window of 0x%X bytes at retail +0x%X over %s (host 0x%X, retail 0x%X): %s%s" % (
                             check_form, N, ro, info["name"], info["hs"], info["rs"], det, (" " + extra) if extra else "")))

    for s in win:
        if s.get("moved"):
            continue
        if s["form"] == "loop":
            rec = recs_of(s)
            e = s["esz"]
            N = (s["N"] - s["start"]) * e
            if N <= 0:
                continue
            ro = s["off"] + (s["start"] + s["add"]) * e
            if ro < 0:
                continue
            for tk, ev in rec.items():
                info = types[tk]
                if info["hs"] == info["rs"]:
                    continue
                if ro >= info["rs"]:
                    continue
                d = diffs_for(info, ro, N)
                if d:
                    emit("loop", s, tk, ev, d, N, ro)
        elif s["form"] == "call":
            for (ci_, v) in s["consts"]:
                for a in s["args"]:
                    if a["i"] == ci_:
                        continue
                    rec = dict(a["recs"])
                    for p in a["params"]:
                        for t, ev in params.get(tuple(p), {}).items():
                            rec.setdefault(t, "param")
                    for tk, ev in rec.items():
                        info = types[tk]
                        if info["hs"] == info["rs"] or not info["rs"]:
                            continue
                        if v % info["rs"] != 0 or v // info["rs"] > 16:
                            continue
                        d = diffs_for(info, 0, v)
                        if not d:
                            continue
                        pn = s["pnames"][ci_] if ci_ < len(s["pnames"]) else ""
                        # the constant sizes the record when it is the next/previous argument (`DVDRead(&f, buf, 0x58)`) or
                        # the callee is a block operation (`memset(p, 0, 0x58)`); `ARQPostRequest(&req, .., 0x20, ..)` sizes
                        # another argument
                        near = abs(a["i"] - ci_) == 1 or bool(BLOCK_CALLEE.search(s["callee"] or ""))
                        sized = near and (bool(SIZE_PARAM.search(pn)) or bool(SIZE_CALLEE.search(s["callee"] or "")))
                        ev2 = ev if sized else "unsized"      # a constant that is not obviously this record's size
                        emit("call:" + s["callee"], s, tk, ev2, d, v, 0, "arg%d" % ci_)
    for s in blob:
        if s.get("moved"):
            continue
        rec = recs_of(s)
        bi = types[s["blob"]]
        if any(l[5] == "ptr" for l in bi["leaves"]) or bi["hs"] != bi["rs"]:
            continue
        N = bi["rs"]
        for tk, ev in rec.items():
            if tk == s["blob"]:
                continue
            info = types[tk]
            if info["hs"] == info["rs"]:
                continue
            ro = s["K"]
            if ro >= info["rs"]:
                continue
            d = diffs_for(info, ro, N)
            if d:
                emit("blob", s, tk, ev, d, N, ro, "as " + bi["name"])
    return rows


def eval_conv(conv, stores):
    by_slot = collections.defaultdict(list)
    for st in stores:
        by_slot[tuple(st["slot"])].append(st)
    rows = []
    seen = set()
    for c in conv:
        slots = [tuple(s) for s in c["slots"]]
        solid = [s for s in slots if s[0] in ("M", "G")]
        raw = [s for s in slots if s[0] == "R"]
        if not solid and raw:
            rank = "likely"
            sk = "R:%s" % raw[0][2]
            why = "a %d-bit word read through a computed address (+%s) and called: whatever table it is, the slot is 32 bits wide" % (
                c["sz"] * 8, raw[0][2])
        elif not solid:
            rank = "coincidence"
            sl = slots[0]
            why = "read from %s" % (sl[0] + ":" + ":".join(str(x) for x in sl[1:3]))
            sk = "L:" + ":".join(str(x) for x in sl[1:3])
        else:
            sl = solid[0]
            wr = []
            for s in solid:
                wr += by_slot.get(s, [])
            ptr_w = [w for w in wr if w["kind"] in ("fn", "ptr", "handle")]
            if ptr_w:
                rank = "proved"
                w = ptr_w[0]
                why = "the tree stores a %s into it (%s:%s %s)" % ({"fn": "function", "ptr": "data pointer",
                                                                  "handle": "FZGX_MMU_HANDLE value"}[w["kind"]], w["file"],
                                                                 w["line"], w["fn"])
            else:
                rank = "likely"
                why = "no pointer store seen in the tree (%d other store(s)): filled by a raw offset, a copy or disc data" % len(wr)
            sk = "%s:%s" % (sl[0], ":".join(str(x) for x in sl[1:3]))
        key = (c["file"], c["fn"], sk)
        if key in seen:
            continue
        seen.add(key)
        rows.append(dict(check="G-call", rank=rank, file=c["file"], line=c["line"], fn=c["fn"], record=sk, form="conv",
                         key="G-call|%s|%s|%s" % (c["file"], c["fn"], sk),
                         msg="%d-bit slot %s read as a function pointer: %s" % (c["sz"] * 8, sk, why)))
    for st in stores:
        if st["kind"] != "fn":
            continue
        sk = "%s:%s" % (st["slot"][0], ":".join(str(x) for x in st["slot"][1:3]))
        key = (st["file"], st["fn"], sk, "store")
        if key in seen:
            continue
        seen.add(key)
        rows.append(dict(check="G-call", rank="likely", file=st["file"], line=st["line"], fn=st["fn"], record=sk, form="store",
                         key="G-call|%s|%s|%s store" % (st["file"], st["fn"], sk),
                         msg="a function address is stored into the 32-bit slot %s (cut to 32 bits on LP64; trunc_audit "
                             "T-narrow / imgaddr_audit report the same site)" % sk))
    return rows


# --- known coverage ------------------------------------------------------------------------------------------------

def known_index(cache_dir):
    """(file, fn) -> audits that already report something there (auditall's cached raw outputs)."""
    idx = collections.defaultdict(set)
    if not cache_dir.exists():
        return idx
    for tool in ("rawoff", "copy", "stride", "fnptr", "trunc", "padptr", "extsize", "view", "padview", "ptralloc",
                 "blobstruct", "libembed", "decl", "hdr"):
        p = cache_dir / (tool + ".out.json")
        if not p.exists():
            p = cache_dir / (tool + ".json")
        try:
            data = json.loads(p.read_text())
        except (OSError, ValueError):
            continue
        rows = data if isinstance(data, list) else data.get("findings", [])
        for r in rows if isinstance(rows, list) else []:
            if isinstance(r, dict) and r.get("file"):
                idx[(r["file"], r.get("fn") or r.get("func") or r.get("function") or "")].add(tool)
    return idx


def load_triage(path):
    p = Path(path)
    if not p.exists():
        return []
    out = json.loads(p.read_text())
    for r in out:
        if not r.get("why"):
            raise SystemExit("rawgaps_triage: every entry needs a `why`: %r" % (r,))
    return out


def main():
    checks = set((opt("--check") or "G-raw,G-win,G-call").split(","))
    valued = {"--only", "--jobs", "--json", "--md", "--rev", "--triage", "--check", "--known-dir", "--scope"}
    explicit = [a for i, a in enumerate(sys.argv[1:], 1) if a.endswith(".c") and sys.argv[i - 1] not in valued]
    files = source_files([], data=True)         # the evidence is tree-wide: --only narrows the report, not the scan
    if opt("--scope"):
        files = [f for f in files if opt("--scope") in f]
    files += [f for f in explicit if f not in files and Path(f).exists()]    # a scratch file outside the unit list
    results = list(scan(files, per_file, label="files", cache=True))
    types, allr = merge(results)
    params = solve_params(allr["argflow"])
    attach_uses(allr["raw"] + allr["win"] + allr["blob"], allr["uses"], solve_pcast(allr["pcast"], allr["argflow"]))
    rows = []
    if "G-raw" in checks:
        rows += eval_raw(types, allr["raw"], params)
    if "G-win" in checks:
        rows += window_rows(types, allr["win"], allr["blob"], params)
    if "G-call" in checks:
        rows += eval_conv(allr["conv"], allr["stores"])
    only = opt("--only")
    if explicit:
        rows = [r for r in rows if r["file"] in explicit]
    elif only:
        rows = [r for r in rows if only in r["file"] or only in r["fn"]]
    triage = [] if "--no-triage" in sys.argv else load_triage(opt("--triage", HERE / "rawgaps_triage.json"))
    known = {} if "--no-known" in sys.argv else known_index(Path(opt("--known-dir") or ROOT / ".fzgx/portable/auditall_cache"))
    for r in rows:
        for t in triage:
            if t["file"] == r["file"] and t.get("fn", r["fn"]) == r["fn"] and t.get("check", r["check"]) == r["check"] \
                    and (not t.get("record") or t["record"] == r["record"]) and r["rank"] in ("proved", "likely"):
                r["rank"] = "triaged"
                r["msg"] += " | triaged: " + t["why"]
                break
        r["sev"] = SEV[r["rank"]]
        a = sorted(known.get((r["file"], r["fn"]), ()))
        r["also"] = a
    rows.sort(key=lambda r: (RANKORDER[r["rank"]], r["check"], r["file"], r["line"]))
    counts = collections.Counter(r["rank"] for r in rows)
    bycheck = collections.Counter((r["check"], r["rank"]) for r in rows)
    shown = ("proved", "likely", "triaged", "coincidence") if "--all" in sys.argv else ("proved", "likely")
    for r in rows:
        if r["rank"] in shown:
            print("%-11s %-6s %s:%d %s: %s%s" % (r["rank"], r["check"], r["file"], r["line"], r["fn"], r["msg"],
                                                 " | also: " + ",".join(r["also"]) if r["also"] else ""))
    print(", ".join("%s %d" % (k, counts.get(k, 0)) for k in ("proved", "likely", "triaged", "coincidence")))
    sk = collections.Counter(st["kind"] for st in allr["stores"])
    print("narrow-slot stores seen: %s; conversions integer slot -> function pointer: %d; raw sites %d, windows %d, "
          "blob views %d, calls with a record %d" % (dict(sk), len(allr["conv"]), len(allr["raw"]), len(allr["win"]),
                                                      len(allr["blob"]), sum(1 for w in allr["win"] if w["form"] == "call")))
    print("; ".join("%s: %s" % (c, " ".join("%s %d" % (k, bycheck.get((c, k), 0)) for k in
                                            ("proved", "likely", "triaged", "coincidence")))
                    for c in ("G-raw", "G-win", "G-call")))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps({"counts": dict(counts), "findings": rows}, indent=1, default=list) + "\n")
    if opt("--md"):
        md = ["# rawgaps_audit (tools/portable/rawgaps_audit.py)", ""]
        md += ["- %s: %d" % (k, counts.get(k, 0)) for k in ("proved", "likely", "triaged", "coincidence")]
        for rk in ("proved", "likely", "triaged"):
            md += ["", "## " + rk, "", "| file:line | function | check | what |", "|---|---|---|---|"]
            md += ["| %s:%d | %s | %s | %s |" % (r["file"], r["line"], r["fn"], r["check"], r["msg"])
                   for r in rows if r["rank"] == rk]
        Path(opt("--md")).write_text("\n".join(md) + "\n")


if __name__ == "__main__":
    main()
