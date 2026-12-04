#!/usr/bin/env python3
"""Audit: an `extern` declaration smaller than the object it names, or smaller than what the TU reads through it.

The port links each data definition alone, so the host object has exactly the size of its definition. A declaration
that is smaller than that, or smaller than the furthest constant offset the TU reaches through it, reads past what the
declaration promises: GCC then warns (`-Warray-bounds`, `-Wstringop-overflow`, `-Waggressive-loop-optimizations`) and is
free to drop the access or the last loop iteration (r230: `extern char lbl_1_rodata_26F8;` read as a `FontDrawPacket`,
`extern u32 lbl_1_bss_9F8;` over a 20-word table). `decl_audit.py` D-size covers the opposite direction (declared larger
than defined); `hdr_audit.py --extent` D-extent a definition shorter than an access. This audit covers the declaration
side. Every `.c` file of the build, data units included, is parsed for AArch64 LP64 (host) and for PowerPC (retail); a
declaration is compared with the definition found anywhere in the tree and with the furthest access the same TU makes
through the object (`hdr_audit.extent_scan`: members, constant subscripts, `*(T *)((u8 *)&x + k)`, local pointers bound
once to such a value).

  E-access  the TU accesses the object up to a byte past the declared host size (`bad`: a constant offset; `medium`: through
            a local pointer or a variable index, a lower bound), whatever the definition's size: a view too small for its
            own use is undefined and GCC acts on it. `notes` say whether the definition is large enough for the access.
  E-ptr     no access past the declared size, but the TU forms a pointer to a byte past it (`(u8 *)&x + 21794`, later
            dereferenced by a callee or an inlined helper: GCC reports it as `-Warray-bounds` on the declared object).
            `medium`.
  E-widen   declared host size < defined host size while the two have the same PowerPC size: the declaration is
            retail's, the definition grew with the pointers (`u8 x[N * 4]` over a table of N pointers, `u32 x` over a
            table of structs holding pointers). `medium` when the TU reads the object (the access may still fit the
            declared size: then it is a hint for the stride/offset audits, not a bounds defect), `info` when only its
            address is used.
  E-small   declared host size < defined host size and retail's sizes differ too: a narrower view than the definition in
            retail as well (dtk's undersized symbols, a view of the first fields). Harmless unless an access reaches past
            it (that is E-access); listed as `info` with `--all`.

Incomplete arrays (`extern u8 x[]`) are never reported (GCC assumes nothing about their size). An `extern` of a name the TU
defines `static`, a name without a definition in the tree (retail asm, linker symbols) and a declaration the TU never
uses are skipped. Verdicts are `bad` / `medium` / `info`; `info` rows (E-small, E-widen on an address-only use) are
printed and written to --json/--md only with `--all`.

False-positive classes: an access the evaluator resolves to the wrong object after a macro redirects the name (`#define x
CLUSTER.member`: the declaration is then the macro's); a definition selected by `#if FZGX_RETAIL_LAYOUT` seen as the host
version only; a flexible view `extern T x[1]` of an object the file never reads past the first element through a pointer the
evaluator cannot see (the access is simply not found: the audit under-reports).

Validated on `da5c2835` (the tree before round r230; `--rev da5c2835`): E-access `bad` x9 / `medium` x3 -- `lbl_1_rodata_26F8`
`f32[22]` (enemy_ctrl_b.c, sel_static_disp.c) and `char` (sel_b.c) against the 26-word `FontDrawPacket`, `lbl_1_rodata_9018`/`90F0`
`u8[216]`/`u8[96]` over the pointer tables, `lbl_1_rodata_A18C`/`B794`, name_entry.c `lbl_1_bss_9F8` `u32` over the 20-word table,
operation_c.c `lbl_1_data_418D4`; E-ptr `medium` on sel_b.c `lbl_1_bss_718E0` (`(u8 *)&x + 21794` over a `u32`). The same files on
HEAD (488a4872) give E-access x2 (sel_b.c `lbl_10_bss_51788`, `lbl_1_rodata_26F8`), both fixed by r240. A whole-tree pass takes
about 100 s on 5 cores cold (the second PowerPC parse of every file doubles the cost of `decl_audit`), seconds from the scan cache.

Usage (decomp root): python3 tools/portable/extsize_audit.py [--only SUBSTR] [--rev REV] [--all] [--jobs N] [--json OUT]
                      [--md OUT] [--no-scan-cache]
  --rev REV   audit the `src/ include/ config/` of a git revision (exported to a scratch directory; `build/` is the
              working tree's); the cache is not used.
"""
import json
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)


def _rev_main(argv):
    """Re-run this script on a scratch export of REV (the parse flags and ROOT follow the working directory)."""
    import shutil
    import tempfile
    rev = argv[argv.index("--rev") + 1]
    here = os.getcwd()
    tmp = tempfile.mkdtemp(prefix="extsize_rev_")
    try:
        subprocess.run(f"git archive {rev} include src config | tar -x -C {tmp}", shell=True, check=True)
        os.symlink(os.path.join(here, "build"), os.path.join(tmp, "build"))
        rest, skip = [], False
        for a in argv[1:]:
            if skip:
                skip = False
            elif a == "--rev":
                skip = True
            else:
                rest.append(a)
        rest += ["--no-scan-cache"]
        return subprocess.run([sys.executable, os.path.join(HERE, "extsize_audit.py")] + rest, cwd=tmp).returncode
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


if __name__ == "__main__" and "--rev" in sys.argv:
    sys.exit(_rev_main(sys.argv))

from _clang import ARGS, K, parse_memo, rel, scan, source_files  # noqa: E402
import clang.cindex as ci  # noqa: E402
import hdr_audit  # noqa: E402

PPC_ARGS = ["--target=powerpc-none-eabi" if a.startswith("--target=") else a for a in ARGS]


def _size(t):
    t = t.get_canonical()
    if t.kind == ci.TypeKind.INCOMPLETEARRAY:
        return -1
    try:
        s = t.get_size()
    except Exception:  # noqa: BLE001
        return -1
    return s if s > 0 else -1


def _globals(tu, path):
    """(externs, defs, statics) of the file-scope variables of one parse. externs: (name, file, line, type, size);
    defs: (name, file, line, type, size)."""
    ext, defs, statics = [], [], set()
    for c in tu.cursor.get_children():
        if c.kind != K.VAR_DECL or not c.location.file:
            continue
        if c.storage_class == ci.StorageClass.STATIC:
            if rel(c.location.file.name) == path:
                statics.add(c.spelling)
            continue
        f = rel(c.location.file.name)
        if f is None:
            continue
        row = (c.spelling, f, c.location.line, c.type.spelling, _size(c.type))
        if c.storage_class == ci.StorageClass.EXTERN and not c.is_definition():
            ext.append(row)
        else:
            defs.append(row)
    return ext, defs, statics


def per_file(tu, path):
    ext, defs, statics = _globals(tu, path)
    ppc = {}
    if ext or defs:
        pt = parse_memo(str(hdr_audit.ROOT / path), PPC_ARGS)
        pe, pd, _ = _globals(pt, path)
        ppc = {("e", n, f, ln): s for n, f, ln, _t, s in pe}
        ppc.update({("d", n): s for n, f, ln, _t, s in pd})
    names = {r[0] for r in ext}
    acc = {}
    if names:
        _p, _d, (a, _w) = hdr_audit.extent_scan(tu, path)
        acc = {k: v for k, v in a.items() if k in names}
    return dict(path=path, ext=[r + (ppc.get(("e", r[0], r[1], r[2]), -1),) for r in ext],
                defs=[r + (ppc.get(("d", r[0]), -1),) for r in defs], statics=sorted(statics), acc=acc)


def analyse(scanned):
    rank = {"bad": 0, "medium": 1, "info": 2}
    defs = {}
    for r in scanned:
        for name, f, line, ty, size, psize in r["defs"]:
            if size > 0 and (name not in defs or (f.startswith("src/") and not defs[name]["file"].startswith("src/"))):
                defs[name] = dict(file=f, line=line, ty=ty, size=size, psize=psize)
    merged = {}
    for r in scanned:
        path = r["path"]
        st = set(r["statics"])
        mine = {d[0] for d in r["defs"]}
        for name, f, line, ty, size, psize in r["ext"]:
            if name in st or name in mine or size <= 0 or name not in defs:
                continue
            df = defs[name]
            a = r["acc"].get(name)
            access = a and a[3] in ("access", "lbaccess")
            row = dict(kind=None, verdict="info", sym=name, file=f, line=line, declared=ty, dsize=size, dppc=psize,
                       defined=df["ty"], defsize=df["size"], defppc=df["psize"], deffile=df["file"], tus=[path],
                       access=None, notes=[])
            if access and a[0] > size:
                row.update(kind="E-access", verdict="bad" if a[3] == "access" else "medium", access=list(a[:3]))
                row["notes"].append(f"{'an access' if a[3] == 'access' else 'an access through a pointer/variable index'}"
                                    f" ends at +{a[0]} of {size} declared bytes ({a[1]}:{a[2]}); the definition "
                                    + ("is large enough" if a[0] <= df["size"] else f"has only {df['size']}"))
            elif a and a[3] == "ptr" and a[0] > size:
                row.update(kind="E-ptr", verdict="medium", access=list(a[:3]))
                row["notes"].append(f"a pointer to +{a[0]} of {size} declared bytes is formed ({a[1]}:{a[2]}); the definition "
                                    + ("is large enough" if a[0] <= df["size"] else f"has only {df['size']}"))
            elif size < df["size"]:
                if psize > 0 and psize == df["psize"]:
                    row.update(kind="E-widen", verdict="medium" if access else "info")
                    row["notes"].append(f"declared {size} bytes, defined {df['size']}; both {psize} on PowerPC"
                                        + ("" if access else " (address use only)"))
                else:
                    row.update(kind="E-small", verdict="info")
                    row["notes"].append(f"declared {size} bytes (PowerPC {psize}), defined {df['size']} (PowerPC {df['psize']})")
            else:
                continue
            key = (row["kind"], name, f, line)
            if key in merged:
                m = merged[key]
                m["tus"].append(path)
                if rank[row["verdict"]] < rank[m["verdict"]]:
                    m["verdict"] = row["verdict"]
                    m["notes"] = row["notes"]
            else:
                merged[key] = row
    res = list(merged.values())
    rank = {"bad": 0, "medium": 1, "info": 2}
    res.sort(key=lambda r: (rank[r["verdict"]], r["kind"], r["file"], r["line"], r["sym"]))
    return res


def main(argv):
    if "-h" in argv or "--help" in argv:
        print(__doc__)
        return 0

    def opt(name):
        return argv[argv.index(name) + 1] if name in argv else None

    # every file is scanned (a definition lives in a data unit): --only narrows the rows, not the scan
    scanned = list(scan(source_files([], data=True), per_file, label="files", cache=True))
    res = analyse(scanned)
    if opt("--only"):
        res = [r for r in res if opt("--only") in r["file"] or opt("--only") in r["sym"]
               or any(opt("--only") in t for t in r["tus"])]
    shown = [r for r in res if "--all" in argv or r["verdict"] != "info"]
    for r in shown:
        print(f"{r['verdict']:6} {r['kind']:8} {r['file']}:{r['line']} {r['sym']}: {r['declared']} ({r['dsize']}) "
              f"vs {r['defined']} ({r['defsize']}) @ {r['deffile']}; {'; '.join(r['notes'])}"
              + (f" [{len(r['tus'])} TUs]" if len(r["tus"]) > 1 else ""))
    cnt = {}
    for r in res:
        cnt[(r["kind"], r["verdict"])] = cnt.get((r["kind"], r["verdict"]), 0) + 1
    print(f"{len(res)} finding(s): " + ", ".join(f"{k[0]} {k[1]} {v}" for k, v in sorted(cnt.items())))
    if opt("--json"):
        with open(opt("--json"), "w") as fh:
            fh.write(json.dumps(shown, indent=1))
    if opt("--md"):
        md = ["| verdict | kind | declared at | symbol | declared | defined | notes |", "|---|---|---|---|---|---|---|"]
        for r in shown:
            md.append(f"| {r['verdict']} | {r['kind']} | {r['file']}:{r['line']} | {r['sym']} | `{r['declared']}` ({r['dsize']}) | "
                      f"`{r['defined']}` ({r['defsize']}) | {'; '.join(r['notes'])} |")
        with open(opt("--md"), "w") as fh:
            fh.write("\n".join(md) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
