#!/usr/bin/env python3
"""Library types placed in storage sized for PowerPC (the M-126 class).

M-126 (9739a3b3): `SndVoice` embedded the AXART articulators of the sound library in byte slots
(`u8 unk_70[8]; s32 unk_78; u8 unk_7C[8]; ... u8 unk_C8[0x20]`), each sized for the 32-bit layout and
passed to the library (`AXARTInitArtPitch(voice.unk_70)`, an implicit `u8 *` -> `AXART_PITCH *`
conversion). On LP64 `AXART_ART` is 16 bytes (next pointer + type) and `AXART_LFO` 40: every
AXARTInit* call wrote over the neighbouring articulator, the last one over the next voice, and the
console crashed in AXARTRemoveSound. No other audit saw it: padview_audit looks at private padded views,
overlay_audit O-size at explicit casts over a byte member (and lets the slot run to the end of the
record), stack_audit at stack sizes, hdr_audit at generated headers.

Every file is parsed twice with libclang (powerpc-none-eabi = retail layout, aarch64-none-elf = host; the
port's flags, `#if FZGX_RETAIL_LAYOUT` follows pointer width) and the two parses are paired by source
position. The extraction (the two parses of a file, the sites, sizes, embeds and strides of it) is libembed_scan.py (r800), whose
scan cache entries (`job_cached(shared=True)`) are keyed by that module and not by this one: a change of a judgement, a rank
or the command line below does not parse the tree again. Only types whose size differs between the ABIs matter (a type of equal size cannot overrun a
slot that holds it on the console).

  (a) E-slot   An address of a member (`s->unk_70`, `&s->unk_70`, `&s->u[2]`, `(u8 *)s + ...` chains,
               a global or local array) reaches a record type T by an explicit cast `(T *)x`, by a call
               argument whose parameter is `T *` (implicit conversion, `void *` is skipped), or by an
               initialiser / assignment of a `T *` variable. Retail layout: T covers
               [off_r + rel, + sizeof_r(T)); the members that start inside that range are ABSORBED
               (the library writes them: `unk_78` is `AXART_PITCH::cents`), the first member at or past
               its end is the GUARD (the record end when none). Host layout: the write ends at
               off_h + rel + sizeof_h(T); it must not pass the host offset of the same guard.
                 HIGH    the write reaches the guard and overlaps a real member or the end of the record
                 MEDIUM  it overlaps only filler (`pad_*`, `unused`, ...), or the retail extent itself ends
                         inside a member (the console overlaps too: a wrong type)
  (a-tail) E-tail  Same, but the members of T end before the guard: only T's trailing alignment padding
               reaches the neighbour (a whole-object memset/copy/assignment does the damage); MEDIUM.
               Past-the-record-end overruns with no named member hit are MEDIUM (the record may be a partial
               view of a bigger object: AXOut.c `State`).
  (a') E-field An absorbed member whose offset inside T differs from the host offset of the library field
               at that retail offset (`unk_78` is read at 0x78 but the library writes cents elsewhere):
               HIGH when the sizes agree, else MEDIUM. This is what the `SND_ART_AT` checks of
               sasnd_core.c assert by hand.
  (a'') E-var  The slot is a global/static/local array whose host size is smaller than sizeof_h(T) while
               the retail array holds sizeof_r(T): HIGH.
  (b) E-embed  A record of game code (src/, include/ outside the library directories) embeds a library
               record by value (member or array) whose host size differs and the following members move
               on the host: INFO by default; MEDIUM when a following member is a filler or is named with
               its retail offset (`unk_78`, `pad_90`: a reader that goes by the number is wrong on the
               host) and the record has no CHECK_OFFSET / LAYOUT_OFFSETOF / CHECK_SIZE anywhere.
               Whether a reader really uses the retail offset is rawoff_audit / padview_audit's job.
  (c) E-stride `x * C`, `x / C`, `x % C` where C == sizeof_r(L) of a library record L named in the same
               function and sizeof_h(L) differs (stride_audit keys every record by its PowerPC size
               across the tree; this one is tied to a library type in the function). LOW: the whole tree
               measured 13 rows, all coincidences with 16/32/48-byte alignments (`/ 32` DMA granularity,
               MPEG macroblock rows); stride_audit is the tool for this class.

Library records are derived: declared under include/dolphin, include/sofdec, include/adx, include/msl,
include/runtime or include/sasnd (+ include/platform), with sizeof_r != sizeof_h; game types that widen
are reported too, tagged `game` (their layout is the project's own: typically a view or a pad that M-0xx
rows already handle).

What this adds over overlay_audit O-size: implicit conversions (call arguments, initialisers), the
absorbed/guard span (rather than the end of the record), the field-for-field check and the library-type
focus. Known false positives: a slot that is only handed to a library routine that never touches the
widened part (an AXART header slot never linked), a record viewed from a pointer that is checked elsewhere
(CHECK_OFFSET present: E-slot rows are still shown), `T *` parameters that receive a byte buffer that is
reallocated at run time by an allocation sized with sizeof(T) (E-var), code under `#ifdef __MWERKS__`.
Not seen: slot addresses reached through a local pointer variable, non-constant `+ k`, macros that
spell a raw byte offset (rawoff_audit / lp64_audit A).

Validation: `--rev 9739a3b3^ --only sasnd` reports unk_70, unk_7C, unk_88, unk_94, unk_A0, unk_AC, unk_C0,
unk_C8, unk_EC, unk_F4 of SndVoice (HIGH); the working tree reports none of them.

Usage (decomp root, system python3 with python3-clang):
  python3 tools/portable/libembed_audit.py [FILE.c ...] [--only SUBSTR] [--rev REV] [--all] [--jobs N]
        [--json OUT] [--md OUT] [--port PORT_ROOT]
  --only SUBSTR  report the rows whose file, symbol or type contains SUBSTR (the whole tree is still read, r790); FILE.c arguments report their file's rows
  --rev REV      read include/ and the listed (or selected) files from git revision REV
  --all          also print INFO and LOW rows
Exit status: 0 (findings are a report, not a failure).
"""
import hashlib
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
import _only  # noqa: E402
import portflags  # noqa: E402
from libembed_scan import LIBDIRS, REV_TMP, per_file  # noqa: E402  (the extraction: libembed_scan.py)

ROOT = _clang.ROOT
FILLER = re.compile(r"^(pad|_pad|unused|fill|gap|reserved|dummy|_)", re.I)
HEXNAME = re.compile(r"^(?:unk|pad|_pad|field|data)_([0-9A-Fa-f]+)$")


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


# --------------------------------------------------------------------------- evaluation


def offset_of(members_, name):
    for n, o, s in members_:
        if n == name:
            return o, s
    return None


def judge_field(h, r, ho, ro, th, tr):
    """Findings of one member-slot site: list of (class, rank, message). `ho`/`ro`: (size, members) of the
    owner record on the host / on PowerPC, `th`/`tr`: (size, leaves) of the converted-to type."""
    out = []
    tsize_h, tsize_r = th[0], tr[0]
    if tsize_h == tsize_r:
        return out
    f_name = h["fname"]
    owner = h["owner"].split(":", 1)[1]
    tname = h.get("tname") or "?"
    start_r, end_r = r["foff"] + r["rel"], r["foff"] + r["rel"] + tsize_r
    start_h, end_h = h["foff"] + h["rel"], h["foff"] + h["rel"] + tsize_h
    r_mem = [m for m in ro[1] if m[0] != f_name]
    absorbed = [m for m in r_mem if r["foff"] < m[1] < end_r and m[0]]
    guard = None
    for m in sorted(r_mem, key=lambda m: m[1]):
        if m[1] >= end_r and m[1] >= r["foff"] + r["fsize"]:
            guard = m
            break
    # slot too small on the console too: the type is wrong, or the slot's tail belongs to the neighbour
    mid = [m for m in r_mem if r["foff"] < m[1] < end_r < m[1] + m[2] and not FILLER.match(m[0] or "_")]
    if mid:
        out.append(("E-slot", "MEDIUM", "%s over %s.%s: retail extent ends inside %s (0x%X..0x%X) already on PowerPC" % (
            tname, owner, f_name, mid[0][0] or "?", mid[0][1], mid[0][1] + mid[0][2])))
        return out
    absorbed_names = {m[0] for m in absorbed}
    if guard is not None:
        gh = offset_of(ho[1], guard[0])
        g_h = gh[0] if gh else ho[0]
        gname = guard[0]
    else:
        g_h, gname = ho[0], "<end of %s>" % owner
    if end_h > g_h:
        hit = [m for m in ho[1] if m[0] != f_name and m[0] not in absorbed_names
               and m[1] < end_h and m[1] + m[2] > start_h and m[1] >= h["foff"]]
        beyond = guard is None and end_h > ho[0]
        names = [m[0] for m in hit]
        real_hit = [n for n in names if not FILLER.match(n or "_")]
        content_h = max((o + z for o, z, _ in th[1]), default=tsize_h)
        cls, rank = "E-slot", "HIGH" if real_hit else "MEDIUM"
        if real_hit and h["foff"] + h["rel"] + content_h <= g_h:
            cls, rank = "E-tail", "MEDIUM"      # only T's trailing alignment padding reaches the neighbour
        out.append((cls, rank, "%s (host 0x%X, PPC 0x%X) written over %s.%s at 0x%X%s..0x%X; guard %s at 0x%X "
                    "(PPC 0x%X); overwrites %s%s" % (
                        tname, tsize_h, tsize_r, owner, f_name, h["foff"], "+%d" % h["rel"] if h["rel"] else "", end_h,
                        gname, g_h, guard[1] if guard else ro[0],
                        ", ".join(names) or "nothing named", " and past the record end" if beyond else "")))
    # absorbed members vs the library field at the same retail offset
    ht = {n: (o, s) for o, s, n in th[1]}
    for m in absorbed:
        rl = m[1] - start_r
        leaf = [(o, s, n) for o, s, n in tr[1] if o == rl]
        if not leaf:
            continue
        lo, ls, ln = leaf[0]
        if ln not in ht:
            continue
        want = start_h + ht[ln][0]
        got = offset_of(ho[1], m[0])
        if got is None or got[0] == want:
            continue
        out.append(("E-field", "HIGH" if m[2] == ls else "MEDIUM",
                    "%s.%s is read at host 0x%X but %s::%s lives at 0x%X (PPC: both at 0x%X)" % (
                        owner, m[0], got[0], tname, ln, want, m[1])))
    return out


def judge_var(h, r, th, tr, defs):
    if th[0] == tr[0]:
        return []
    vh, vr, note = h["vsize"], r["vsize"], ""
    if h["ext"] and not h["isdef"]:
        d = defs.get(h["vname"])
        if d is not None and d[1] is not None:
            vh, vr, note = d[0], d[1], " (definition)"
        else:
            note = " (declared size; definition not scanned)"
    ah = vh - h["rel"]
    ar = vr - r["rel"]
    if ar >= tr[0] and 0 < ah < th[0]:
        return [("E-var", "HIGH", "%s %s[%d bytes%s] holds %s on PowerPC (0x%X) but %s is 0x%X on the host" % (
            "local" if h["local"] else "global", h["vname"], vh, note, h.get("tname"), tr[0], h.get("tname"), th[0]))]
    return []


def evaluate(results, sizes_all):
    findings = []
    seen = set()
    types, owners, protos, defs = {}, {}, {}, {}
    for res in results:
        defs.update(res["defs"])
        types.update(res["types"])
        owners.update(res["owners"])
        for fn, ids in res["protos"].items():
            old = protos.get(fn)
            protos[fn] = ids if old is None or old == ids else [a if a == b else None for a, b in zip(old, ids)]
    for res in results:
        for key, (h, r) in res["sites"].items():
            if key in seen:
                continue
            seen.add(key)
            hh, rr = dict(h), dict(r)
            if h.get("pending"):
                fn, i = h["pending"]
                ids = protos.get(fn)
                trid = ids[i] if ids and i < len(ids) else None
                if trid is None or trid not in types:
                    continue
                hh["trid"] = rr["trid"] = trid
                hh["tname"] = trid.split(":", 1)[1]
            tr_id = hh.get("trid")
            if tr_id is None or tr_id not in types:
                continue
            th, tr = types[tr_id]
            if hh["kind"] == "field":
                ho, ro = owners.get((hh["owner"], "h")), owners.get((hh["owner"], "r"))
                if not ho or not ro:
                    continue
                rows = judge_field(hh, rr, ho, ro, th, tr)
            else:
                rows = judge_var(hh, rr, th, tr, defs)
            lib_t = sizes_all.get(tr_id, (0, 0, False, None))[2]
            for cls, rank, msg in rows:
                findings.append(dict(cls=cls, rank=rank, file=key[0], line=key[1], fn=hh["fn"] or "", sym=(
                    hh.get("fname") and hh["owner"].split(":", 1)[1] + "." + hh["fname"]) or hh.get("vname", ""),
                    type=hh["tname"], lib=bool(lib_t), msg=msg))
    # (b) embeds
    emb = {}
    for res in results:
        for rid, (v, rv) in res["embeds"].items():
            emb[rid] = (v, rv)
    for rid, (v, rv) in sorted(emb.items()):
        if rv is None:
            continue
        for i, kd in enumerate(v["kinds"]):
            if not kd:
                continue
            sz = sizes_all.get(kd["erid"])
            if not sz or sz[1] is None or sz[0] == sz[1] or not sz[2]:
                continue
            name = v["members"][i][0] if i < len(v["members"]) else "?"
            mh, mr = v["members"], rv["members"]
            if len(mh) != len(mr) or i >= len(mr):
                continue
            moved = []
            for j in range(i + 1, len(mh)):
                dh, dr = mh[j][1] - mh[i][1], mr[j][1] - mr[i][1]
                if mh[j][0] == mr[j][0] and dh != dr:
                    moved.append(mh[j])
            if not moved:
                continue
            tagged = [m for m in moved if FILLER.match(m[0] or "_") or (
                HEXNAME.match(m[0] or "") and int(HEXNAME.match(m[0]).group(1), 16) == mr[mh.index(m)][1])]
            sname = v["name"]
            checked = layout_checked(sname)
            rank = "MEDIUM" if tagged and not checked else "INFO"
            findings.append(dict(cls="E-embed", rank=rank, file=v["file"], line=v["line"], fn="", sym=sname + "." + name,
                                 type=kd["erid"].split(":", 1)[1], lib=True,
                                 msg="%s embeds %s%s (host 0x%X, PPC 0x%X); %d later member(s) move on the host (%s)%s%s" % (
                                     sname, kd["erid"].split(":", 1)[1], "[%d]" % kd["n"] if kd["n"] > 1 else "", sz[0],
                                     sz[1], len(moved), ", ".join(m[0] for m in moved[:4]),
                                     "; retail-offset named: " + ", ".join(m[0] for m in tagged[:3]) if tagged else "",
                                     "; layout checked" if checked else "")))
    # (c) strides
    for res in results:
        for key, st in res["strides"].items():
            if key in seen or key[0] is None:
                continue
            seen.add(key)
            for rid in st["types"]:
                sz = sizes_all.get(rid)
                if sz and sz[2] and sz[1] is not None and sz[0] != sz[1] and sz[1] == st["c"]:
                    findings.append(dict(cls="E-stride", rank="LOW", file=key[0], line=key[1], fn=st["fn"] or "",
                                         sym=rid.split(":", 1)[1], type=rid.split(":", 1)[1], lib=True,
                                         msg="literal 0x%X is sizeof(%s) on PowerPC; the host size is 0x%X" % (
                                             st["c"], rid.split(":", 1)[1], sz[0])))
                    break
    return findings


_TREE = {}
LAYOUT_MACRO = r"(?:CHECK_OFFSET|CHECK_SIZE|LAYOUT_OFFSETOF|LAYOUT_SIZEOF|CHECK_OFFSET_FIXED)\(\s*"


def layout_checked(name):
    """Is the record `name` the argument of a layout check somewhere in the tree? The checked names are collected once: a search of the
    whole tree per record was half of a run."""
    if not re.fullmatch(r"\w+", name):
        return re.search(LAYOUT_MACRO + re.escape(name) + r"\b", tree_text()) is not None
    if "checked" not in _TREE:
        _TREE["checked"] = set(re.findall(LAYOUT_MACRO + r"(\w+)", tree_text()))
    return name in _TREE["checked"]


def tree_text():
    if "t" not in _TREE:
        parts = []
        for base in ("src", "include"):
            for p in (ROOT_TREE / base).rglob("*"):
                if p.suffix in (".c", ".h"):
                    try:
                        parts.append(p.read_text("utf-8", "replace"))
                    except OSError:
                        pass
        _TREE["t"] = "\n".join(parts)
    return _TREE["t"]


ROOT_TREE = ROOT


def main():
    global ROOT_TREE
    port = Path(opt("--port") or os.environ.get("FZGX_PORT") or ROOT / ".fzgx/portable/port")
    rev = opt("--rev")
    valued = {"--only", "--jobs", "--json", "--md", "--rev", "--port"}
    explicit = [a for i, a in enumerate(sys.argv[1:], 1) if a.endswith(".c") and sys.argv[i - 1] not in valued]
    root = ROOT
    if rev:
        tmp = Path(tempfile.mkdtemp(prefix="libembed_rev_")).resolve()
        REV_TMP.append(tmp)
        subprocess.run("git archive %s include src | tar -x -C %s" % (rev, tmp), shell=True, check=True, cwd=ROOT)
        root = ROOT_TREE = tmp
    common = portflags.clang_front(port) + ["-I", str(root / "include"), "-I", str(port / "build/probe/include"), *portflags.version_defines("GFZE01"), "-ferror-limit=0", "-w"]
    # --only narrows the rows, not the parse: the sizes of the game's own records come from the files that define them (r790);
    # explicit files are reported on, the rest of the tree is still read
    files = _clang.source_files(_only.read_all(sys.argv), data=True)
    files += [f for f in explicit if f not in files]
    jobs = []
    for f in files:
        p = root / f
        if p.exists():
            inc = ["-I", str(p.parent)]
            jobs.append((str(p), f, ["--target=aarch64-none-elf"] + common + inc,
                         ["--target=powerpc-none-eabi"] + common + inc))
    # a directory of its own per tree, the same one every run: a fresh mkdtemp path made the job (the cache key) new each time and left one
    # entry per run in the scan cache; the file is rewritten only when the headers it includes changed
    all_inc = Path(tempfile.gettempdir()).resolve() / ("libembed_all_%d_%s" % (os.getuid(), hashlib.sha1(str(root).encode()).hexdigest()[:12])) \
        / "libembed_all.c"
    heads = sorted(str(p.relative_to(root / "include")) for d in LIBDIRS if d.endswith("/")
                   for p in (root / d[:-1]).rglob("*.h"))
    text = "".join('#include "%s"\n' % h for h in heads)
    all_inc.parent.mkdir(parents=True, exist_ok=True)
    if not all_inc.exists() or all_inc.read_text() != text:
        tmp = all_inc.with_name("libembed_all.%d.tmp" % os.getpid())
        tmp.write_text(text)
        os.replace(tmp, all_inc)
    lib_job = (str(all_inc), "libembed_all.c", jobs[0][2] if jobs else [], jobs[0][3] if jobs else [])
    njobs = int(opt("--jobs", os.cpu_count() or 1))
    if njobs <= 1 or len(jobs) <= 1:
        it, pool = map(per_file, jobs), None
    else:
        pool = multiprocessing.get_context("fork").Pool(njobs)
        it = pool.imap(per_file, jobs, chunksize=2)
    results, sizes_all = [], {}
    try:
        first = per_file(lib_job)
        results.append(first)
        sizes_all.update(first["sizes"])
        for n, r in enumerate(it, 1):
            if n % 250 == 0:
                print(f"{n}/{len(jobs)} files", file=sys.stderr)
            if r.get("error"):
                print(f"extract error {r['path']}: {r['error']}", file=sys.stderr)
                continue
            results.append(r)
            for rid, v in r["sizes"].items():
                sizes_all[rid] = v
    finally:
        if pool is not None:
            pool.close()
            pool.join()
    findings = evaluate(results, sizes_all)
    only = opt("--only")
    show_all = "--all" in sys.argv
    order = {"HIGH": 0, "MEDIUM": 1, "LOW": 2, "INFO": 3}
    findings = sorted(findings, key=lambda f: (order[f["rank"]], f["cls"], f["file"], f["line"], f["sym"]))
    if explicit:
        findings = [f for f in findings if f["file"] in explicit]
    if only:
        findings = [f for f in findings if only in f["file"] or only in f["sym"] or only in f["fn"] or only in f["type"]]
    shown = [f for f in findings if show_all or f["rank"] in ("HIGH", "MEDIUM")]
    cnt = defaultdict(int)
    for f in findings:
        cnt[(f["cls"], f["rank"])] += 1
    head = "# libembed_audit\n\n%d finding(s): %s\n" % (
        len(findings), ", ".join("%s %s %d" % (c, r, n) for (c, r), n in sorted(cnt.items())))
    lines = [head]
    for f in shown:
        lines.append("- [%s %s%s] %s:%d %s%s: %s" % (f["cls"], f["rank"], "" if f["lib"] else " game", f["file"], f["line"],
                                                  (f["fn"] + " ") if f["fn"] else "", f["sym"], f["msg"]))
    text = "\n".join(lines) + "\n"
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(findings, indent=1))
    if opt("--md"):
        Path(opt("--md")).write_text(text)
    print(text)


if __name__ == "__main__":
    main()
