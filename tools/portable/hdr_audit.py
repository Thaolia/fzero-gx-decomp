#!/usr/bin/env python3
"""Audit: an object declared by a generated header with a size or layout its definition does not have.

`fzgx headers` writes `extern <T> sym;` declarations sized from the dtk symbol table and the PowerPC
accesses. The port links every data definition alone and compiles for AArch64 LP64, so such a
declaration disagrees with the object the data unit or the owning .c file really defines:

  H-blob    the header declares the object smaller than the definition on LP64 while both have the
            same size on PowerPC (`u8 t[0x18]` over a table of six pointers, 0x30 bytes on LP64).
            Code reaches the table through casts, so the host reads and writes past the declared
            object. Fix: a `"type"` in `config/GFZE01/<module>/typedefs.json` sized with `sizeof`
            (`"u8[6 * sizeof(void *)]"`), then `fzgx headers --only SYM --write`.
  H-small   declared smaller than the definition on both targets (the dtk size is stale and the
            header under-declares the object): `info`, harmless unless a cast reaches past it.
  H-size    declared larger than the definition on LP64: a header struct sized by the furthest
            PowerPC access (`Obj_..` of 10 bytes over a one-byte `u8`), or a cluster of retail
            objects the port links one by one. Reads and writes past the definition hit neighbours.
            Reported `bad` when an accessed member lies past the definition, `info` otherwise.
  H-shape   same size, but a member the TUs access sits at another LP64 offset in the definition's
            type (pointer slot vs word, a pointer member changing the offsets after it).

Every extern declared in a header under include/rel/ or include/dol/ is compared with the single
definition found anywhere in the tree (data units included), once per header and symbol; the
verdict uses the member paths accessed by every TU that includes the header (`bad`), or only the
declaration itself (`info`). Declarations the TU redeclares itself (local `extern`) and
declarations of equal canonical type are skipped; so are `static`s.

False positives seen: a definition selected by `#if FZGX_RETAIL_LAYOUT` (the two parses see
different types: reported `info`); a header record laid out for a symbol whose definition is a
`u8[N]` blob of the same host size (not reported); `extern u8 x[]` (incomplete, never reported);
a one-element access of a cluster the definition really owns (`info`: members inside the object);
a string declared `u32` over a `char[7]` that is only passed on by address.

Validated on b954c88a^ (the tree before round r140): `spline.h` declared `lbl_1_bss_718E0` as a
23016-byte `Obj_1_bss_718E0` over the 23008-byte `u8` array `memcard.c` defines (H-size, `info`:
the accessed members lie inside the definition); b954c88a resized it and the row is gone. The
same run reports the 0x18-byte pointer tables of the title/main_rel headers as H-blob (declared 24
bytes over 48-byte `Data_*` definitions), fixed in round r145. A `static` definition (b954c88a's
`lbl_1_bss_6D83C`, a `static Car *` in car.c) is not a definition the port links: not reported.

Usage (decomp root): python3 tools/portable/hdr_audit.py [--only SUBSTR] [--jobs N] [--json OUT]
                      [--md OUT] [--cache PICKLE]
  --only SUBSTR  report only symbols or headers containing SUBSTR (the whole tree is still parsed
                 unless --cache points at a previous scan)
  --jobs N       parser processes (default every core)
  --json OUT     write the findings as JSON; --md OUT: a Markdown table
  --cache FILE   pickle of the per-file scan: reused when present, written otherwise
"""
import json
import os
import pickle
import sys

sys.path.insert(0, __file__.rsplit("/", 1)[0])
from _clang import ARGS, K, ROOT, rel, scan, source_files  # noqa: E402
import clang.cindex as ci  # noqa: E402
from decl_audit import PPC_ARGS, _flatten, _strip, per_file  # noqa: E402

HEADER_PREFIXES = ("include/rel/", "include/dol/")


def _leaves(tu_file, name, args, decl_file=None):
    """(leaves, size) of the variable: the declaration made in `decl_file` (a header, or None for the
    definition) as `tu_file` sees it."""
    tu = ci.Index.create().parse(str(ROOT / tu_file), args=args)
    for c in tu.cursor.get_children():
        if c.kind != K.VAR_DECL or c.spelling != name:
            continue
        if decl_file is None:
            if c.storage_class == ci.StorageClass.EXTERN and not c.is_definition():
                continue
        elif not c.location.file or rel(c.location.file.name) != decl_file:
            continue
        out = []
        _flatten(c.type, 0, "", out)
        return out, c.type.get_size()
    return None, 0


def judge(tu_file, name, decl_file, def_file, uses):
    """(kind, verdict, notes, sizes) for the header declaration against the definition."""
    dl, dsz = _leaves(tu_file, name, ARGS, decl_file)
    dp, dpz = _leaves(tu_file, name, PPC_ARGS, decl_file)
    fl, fsz = _leaves(def_file, name, ARGS)
    fp, fpz = _leaves(def_file, name, PPC_ARGS)
    sizes = (dsz, dpz, fsz, fpz)
    if not (dl and dp and fl and fp):
        return "H-shape", "info", ["leaves unavailable"], sizes
    if {p[0] for p in fp} != {q[0] for q in fl}:
        return "H-shape", "info", ["definition is #if FZGX_RETAIL_LAYOUT-selected: PowerPC and host types differ"], sizes
    if dsz < fsz:
        kind = "H-blob" if dpz == fpz else "H-small"
        # a stale PowerPC size only matters to code that reaches past the declared members
        return kind, "bad" if dpz == fpz else "info", [f"declared {dsz} bytes on LP64, defined {fsz} (PowerPC {dpz}/{fpz})"], sizes
    dpp = {p[0]: p for p in dp}
    fpp = {p[0]: (p, q) for p, q in zip(fp, fl) if p[0] == q[0]}
    want = {u[1] for u in uses if u[1]}
    notes = []
    for q in dl:
        pp = dpp.get(q[0])
        if pp is None:
            continue
        sp = _strip(q[0]).lstrip(".")
        if want and not any(sp == w or sp.startswith(w + ".") or w.startswith(sp + ".") or sp.startswith(w) for w in want):
            continue
        hit = None
        for fpl, fll in fpp.values():
            if fpl[1] <= pp[1] < fpl[1] + fpl[2] * fpl[3]:
                hit = (fpl, fll)
                break
        if hit is None:
            notes.append(f"{q[0] or '(whole)'}: ppc+{pp[1]:#x} past the definition")
            continue
        fpl, fll = hit
        idx, within = divmod(pp[1] - fpl[1], fpl[2])
        defoff = fll[1] + idx * fll[2] + within
        if defoff != q[1] or (q[4] != fll[4] and fll[3] == 1 and q[2] != fll[2]):
            notes.append(f"{q[0] or '(whole)'}: ppc+{pp[1]:#x} host+{q[1]:#x} here, host+{defoff:#x}"
                         f"{' (pointer slot vs word)' if q[4] != fll[4] else ''} in the definition")
    kind = "H-size" if dsz > fsz else "H-shape"
    if not notes:
        return kind, ("info" if dsz > fsz else "ok"), (["accessed members lie inside the definition"] if dsz > fsz else []), sizes
    if all(n.startswith("(whole)") for n in notes) and dsz == fsz:
        return kind, "info", notes, sizes
    return kind, "bad", notes, sizes


def _job(a):
    try:
        return judge(*a)
    except Exception as e:  # noqa: BLE001
        return "H-shape", "info", [f"error {e}"], (0, 0, 0, 0)


def main(argv):
    if "-h" in argv or "--help" in argv:
        print(__doc__)
        return
    arg = lambda f: argv[argv.index(f) + 1] if f in argv else None  # noqa: E731
    cache = arg("--cache")
    if cache and os.path.exists(cache):
        scanned = pickle.load(open(cache, "rb"))
    else:
        scanned = list(scan(source_files([], data=True), per_file, label="files"))
        if cache:
            pickle.dump(scanned, open(cache, "wb"))
    defs, statics, local = {}, set(), set()
    for path, decls, _ in scanned:
        for d in decls:
            if d.get("static"):
                statics.add((path, d["name"]))
            elif d["ext"]:
                if d["file"] == path:
                    local.add((path, d["name"]))
            elif d["file"]:
                defs.setdefault(d["name"], d)
    groups = {}  # (header, name) -> [first TU, decl, uses]
    for path, decls, paths in scanned:
        for d in decls:
            if not (d.get("ext") and d["file"] and d["file"].startswith(HEADER_PREFIXES) and not d.get("static")):
                continue
            name = d["name"]
            if name not in paths or (path, name) in local or (path, name) in statics:
                continue
            df = defs.get(name)
            if df is None or d["incomplete"] or df["incomplete"] or df["ty"] == d["ty"]:
                continue
            blob = ("char[", "u8[", "s8[", "u8 [", "const char[")
            if d["size"] == df["size"] and (df["tspell"].startswith(blob) or d["tspell"].startswith(blob)):
                continue
            g = groups.setdefault((d["file"], name), [path, d, set()])
            g[2].update(paths[name])
    only = arg("--only")
    todo = [(k, g) for k, g in sorted(groups.items()) if not only or only in k[0] or only in k[1]]
    import multiprocessing
    jobs = int(arg("--jobs") or os.cpu_count() or 1)
    print(f"{len(todo)} header declarations to judge", file=sys.stderr)
    work = [(g[0], k[1], k[0], defs[k[1]]["file"], sorted(g[2])) for k, g in todo]
    with multiprocessing.get_context("fork").Pool(jobs) as pool:
        verdicts = pool.map(_job, work, chunksize=1)
    res = []
    for ((hdr, name), g), (kind, verdict, notes, sizes) in zip(todo, verdicts):
        if verdict == "ok":
            continue
        df = defs[name]
        res.append(dict(kind=kind, verdict=verdict, header=hdr, line=g[1]["line"], sym=name, declared=g[1]["tspell"],
                        dsize=g[1]["size"], defined=df["tspell"], defsize=df["size"], deffile=df["file"], tu=g[0],
                        fns=sorted({u[0] for u in g[2]}), notes=notes))
    if arg("--json"):
        open(arg("--json"), "w").write(json.dumps(res, indent=1))
    if arg("--md"):
        with open(arg("--md"), "w") as f:
            f.write("| verdict | class | header | symbol | declared | defined | users |\n|---|---|---|---|---|---|---|\n")
            for o in res:
                f.write(f"| {o['verdict']} | {o['kind']} | {o['header']}:{o['line']} | {o['sym']} | {o['declared']} ({o['dsize']}) "
                        f"| {o['defined']} ({o['defsize']}) @ {o['deffile']} | {', '.join(o['fns'][:4])} |\n")
    for o in sorted(res, key=lambda r: (r["verdict"], r["kind"], r["header"], r["line"])):
        print(f"{o['verdict']:4} {o['kind']:7} {o['header']}:{o['line']} {o['sym']}: {o['declared']} ({o['dsize']}) "
              f"vs {o['defined']} ({o['defsize']}) @ {o['deffile']} fns={o['fns'][:5]}")
        for n in o["notes"][:4]:
            print("       " + n)
    print(f"{len(res)} finding(s)")


if __name__ == "__main__":
    main(sys.argv)
