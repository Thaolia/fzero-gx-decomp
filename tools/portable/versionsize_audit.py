#!/usr/bin/env python3
"""versionsize_audit.py: data objects whose HOST size is not PAL's, for the USA fallback members and the PAL files of the PAL link (M-168, round 18).

  python3 tools/portable/versionsize_audit.py [--scope dol|rel|all] [--retail] [--contents] [--usa-build DIR] [--jobs N] [--json OUT] [--module M] [--pal-build DIR] [--ownership FILE]
  python3 tools/portable/versionsize_audit.py --selftest

The Switch port links PAL from the PAL compile files plus the USA objects the PAL build does not compile (the "USA fallback" members), and it builds
those members with the USA defines. A data object whose size depends on the version (a type of a header with a VERSION_GFZP01 arm: GXData is 0xB8 bytes
longer in PAL) is then the USA size under PAL code that stores to the PAL size: the stores run past the object onto the next one (M-168: gxData, 0x500
instead of 0x5B8, put the viewport far value over lbl_801A66CC). Two passes look for that:

  same-file (--scope)  the file is compiled for GFZE01 and for GFZP01 with the port's flags (portflags.py, devkitA64) and each global whose size differs is a row.
        dol   every src/dol/data/*.c (the original scope, ~12 s, no cache)
        rel   every USA fallback member of a REL module (the compile files of the USA manifest that PAL does not compile: usabytes_audit.member_files, without
              the arm files, which the port builds with PAL's defines, and the files PAL's manifest lists),
              data and `.bss` / `.sbss` objects alike (any global object nm reports, whatever section MWCC gave it); two plain gcc compiles per member, no cache
              (715 members, about 1m45s on a machine with load 30)
        all   both
  A row is covered when `versionsize_known.json` names a PAL compile file that defines the symbol under PAL (`#if defined(VERSION_GFZP01) && !defined(__MWERKS__)`);
  that file is compiled for PAL and must define it with PAL's size. Any other row is OPEN.

  retail (--retail)  the name only PAL's RETAIL object gives a different size to. For every name a PAL compile file or a USA member defines, the definition the PAL
        link keeps (palextent_audit.pick_definition: the `pick` of docs/pal_ownership_GFZP01.json `defs`, the file its `owners` list, an arm file, else the member;
        `X__fzgx_offset_HEX` pieces count to the end of the last one) is compared with the extent PAL's retail object has (palextent_audit.retail_extent: the dtk object of the PAL split, a `size:` of symbols.txt, the distance
        to the next PAL symbol). PAL's symbols.txt keeps only the names the PAL code references and lists no sizes, so most of those extents are the MERGE of the
        object and the unnamed neighbours USA names one by one (`lbl_1_bss_25B88` is 4 bytes in USA, 16 in PAL's gap, and 25B8C, 25B90, 25B94 are USA's other three
        objects). The pass tells that from a real growth: the USA address that ends the PAL extent (USA address + extent) is a USA symbol boundary when the same objects
        fill both (`merge`: PAL's object is USA's object, its true size is USA's `size:`), otherwise PAL's layout changed there (`differs`: the extent is the real size).
        Rows (host size H of the kept definition, u = USA object size, R = PAL extent):
          smaller-than-usa   merge and H < u        the host object is smaller than the object it stands for
          smaller-than-retail   differs and H < R   PAL's object is larger than USA's and than the host object (stores past the host object)
          retail-only        the name has no USA object (PAL-only) and H < R (the extent may be a gap: read it)
          ok                 H >= u (merge) / H >= R; counted, never printed
        `u` is the size of the USA C definition when a USA compile file defines the name (it was matched against the retail object, while symbols.txt's `size:` may
        be a merge too: lbl_10_data_2B4 is 0x70 in sel.c and 0x1A0 in symbols.txt), else USA's `size:`. The merge test also accepts the end of a USA object (the last
        object of a section ends the extent without a following symbol).
        A row is OPEN unless one of these clears it, in this order:
          same-as-usa      (smaller-than-usa only, and only when PAL's retail asm reaches the label below the host size: `asm +0xN` of the row, from `name+0xN` in
                           <pal-build>/<module>/asm, 0 for a plain `name@l`) the USA text of the name has the same host size: the same file compiled for GFZE01, or, for a *_regional.c file, a
                           non-regional compile file that defines the name. USA has the same host object and runs on the console; PAL's object is USA's (merge).
                           Printed as `[same-as-usa]`: read the list, it is a rule and not a per-row proof (smaller-than-retail rows never get it)
          an entry of `versionsize_known.json` `retail` {file, fn: name, key: row kind, verdict harmless|fixed|held, why: the arithmetic, with the retail asm offsets}
          an entry of palextent_known.json `triage` for the same file and name with key host-smaller
        Needs the dtk objects and asm of the PAL split (--pal-build: a work copy has none, pass the main tree's build/GFZP01 read-only) and the port checkout, for the flags.
        Each row also prints `asm +0xN`: the highest offset PAL's retail asm reaches from the label (`none`: no line names it); `PAST` when it is at or beyond the host size.

        --contents  (with --retail) the same-as-usa rule rests on the NAME and the SIZE only; this compares the BYTES. For every row that has a USA object, USA's dtk
        object (--usa-build, default this tree's build/GFZE01) against PAL's (--pal-build): the first `true size` bytes (a merged PAL object is longer than USA's; only the
        first part is USA's object), relocation words by target name (usabytes_audit.compare), `.bss` objects equal when both are `.bss`. The row prints `contents:
        equal (N bytes)`, `unreadable` (no dtk object), or `DIFFERS` with the first differing offset, the number of words, their kinds (`value`, `target`,
        `target_unresolved` = a relocation whose USA target name has no PAL line: PAL's code moved) and the files compiled for GFZP01 that name the object. A same-as-usa row
        is OPEN again when its bytes contradict the rule: a `value` or `target` word differs, or the object is `fallback` (the PAL link takes USA's bytes) and anything
        differs. A `smaller-than-retail` row is never cleared by this: PAL's object grew, a difference there is expected. Every same-as-usa row also prints `proof:` (the
        name, the host size on both sides, the merge arithmetic).

Time (load average 25 to 40): --scope dol alone ~12 s (round 17), --scope rel ~1m45s, --retail ~1 min with a warm linkcheck cache (the PAL compile files and the USA
members are compiled once and cached by content, the same cache palextent_audit and linkcheck use). The same compile set cold took about 25 minutes (palextent_audit's
first run in an empty cache, 3,653 PAL files + 834 members); --retail on a cold cache costs that once.

Exit 1 when a row is open, 0 otherwise. Reads only this tree; scratch files under $TMPDIR. `--selftest` runs synthetic cases: a rel `.bss` pair that differs by
version (found by the rel scope, not by the original dol glob), the merge / differs decision on tables (a real growth is OPEN, a merge is not) and the
original M-168 case.
"""
import argparse
import bisect
import collections
import concurrent.futures
import glob
import json
import os
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import _usage  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(HERE))
KNOWN = os.path.join(HERE, "versionsize_known.json")
DEVKIT = os.environ.get("DEVKITA64", "/opt/devkitpro/devkitA64") + "/bin/aarch64-none-elf-"
SCOPES = ("dol", "rel", "all")


def flags(version):
    r = subprocess.run([sys.executable, os.path.join(HERE, "portflags.py"), "--shell", "--version", version], capture_output=True, text=True, check=True)
    return r.stdout.strip()


def symbol_sizes(version, fl, src, root=None):
    """{symbol: size} of the global data/bss/common symbols of one compile; None when it does not compile."""
    with tempfile.TemporaryDirectory() as tmp:
        obj = os.path.join(tmp, "o.o")
        cmd = "%sgcc %s -I include -I src -I build/%s/include -c -o %s %s" % (DEVKIT, fl, version, obj, src)
        if subprocess.run(cmd, shell=True, cwd=root or ROOT, capture_output=True).returncode != 0:
            return None
        out = subprocess.run([DEVKIT + "nm", "-S", obj], capture_output=True, text=True).stdout
    res = {}
    for line in out.splitlines():
        p = line.split()
        if len(p) == 4 and p[2] in "BbCcDdRr":
            res[p[3]] = int(p[1], 16)
    return res


def both(args):
    src, fls = args
    return src, symbol_sizes("GFZE01", fls["GFZE01"], src), symbol_sizes("GFZP01", fls["GFZP01"], src)


def dol_files(root=ROOT):
    return sorted(os.path.relpath(f, root) for f in glob.glob(os.path.join(root, "src/dol/data/*.c")))


def rel_members():
    """[(module, src-relative file)] of the REL USA fallback members: the compile files PAL does not build, without the arm files (USA units with PAL arms: the
    port compiles them with PAL's defines in place of their USA object, so their size is meant to differ) and the files PAL's own table lists"""
    import usabytes_audit as ua
    import version_manifest as vm
    versions, units, frags = vm.load()
    manifest, _problems = vm.build(versions, units, frags)
    built = {f["file"] for f in manifest["versions"]["GFZP01"]["arm_files"]} | {f["file"] for f in manifest["versions"]["GFZP01"]["files"]}
    return [(m, "src/" + f) for m, f, _s in ua.member_files(units, frags) if m != "main" and f not in built and os.path.exists(os.path.join(ROOT, "src", f))]


def scope_files(scope, root=ROOT, members=None):
    """src-relative files of one scope: `dol` is the original glob, `rel` the REL fallback members"""
    out = []
    if scope in ("dol", "all"):
        out += dol_files(root)
    if scope in ("rel", "all"):
        out += [f for _m, f in (rel_members() if members is None else members)]
    return out


def same_file_rows(files, fls, jobs, root=None):
    """([{file, symbol, usa, pal}], [files that do not compile for a version]) of the files compiled for USA and for PAL"""
    rows, failed = [], []
    with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
        for src, usa, pal in ex.map(both_in(root), [(f, fls) for f in files]):
            if usa is None or pal is None:
                failed.append(src)
                continue
            for sym in sorted(set(usa) & set(pal)):
                if usa[sym] != pal[sym]:
                    rows.append({"file": src, "symbol": sym, "usa": usa[sym], "pal": pal[sym]})
    return rows, failed


def both_in(root):
    def go(args):
        src, fls = args
        return src, symbol_sizes("GFZE01", fls["GFZE01"], src, root), symbol_sizes("GFZP01", fls["GFZP01"], src, root)
    return go


def cover(rows, known, fls):
    """sets r["covered_by"] on each row: the PAL file `known` names when it defines the symbol with PAL's size; returns the number of open rows"""
    bad = 0
    for r in rows:
        definer = known.get(r["symbol"])
        got = symbol_sizes("GFZP01", fls["GFZP01"], definer) if isinstance(definer, str) else None
        r["covered_by"] = definer if got and got.get(r["symbol"]) == r["pal"] else None
        bad += not r["covered_by"]
    return bad


# --- the retail pass ----------------------------------------------------------------------------------------------------------------------------------

def true_extent(ret, usa_entry, usa_addrs, usa_ends=()):
    """('merge' | 'differs' | 'unknown', size): what PAL's extent `ret` ({size, addr}) is, given the USA object of the same name (usa_entry = (module, sec, addr, size|None))
    and the sorted USA symbol addresses of that section. The USA address where the PAL extent ends is `usa addr + extent` (the shift cancels): a USA symbol starts
    there (or a USA object ends there: `usa_ends`, the last object of a section) when the same objects fill both layouts, and then PAL's object is USA's (`size`,
    or the distance to the next USA symbol when the line has none)."""
    if ret is None:
        return "unknown", None
    if usa_entry is None:
        return "unknown", ret["size"]
    _mod, _sec, ua, usz = usa_entry
    end = ua + ret["size"]
    i = bisect.bisect_left(usa_addrs, end)
    if (i < len(usa_addrs) and usa_addrs[i] == end) or end in usa_ends:
        if usz is None:
            j = bisect.bisect_right(usa_addrs, ua)
            usz = (usa_addrs[j] - ua) if j < len(usa_addrs) else ret["size"]
        return "merge", usz
    return "differs", ret["size"]


def retail_kind(host, ret, usa_entry, usa_addrs, usa_host=None, usa_ends=()):
    """(row kind or None, true size) of a kept host definition of `host` bytes. `usa_host`: the size the USA C definition of the name has on the host, when a USA
    compile file defines it: it was matched against the retail object, so it is the object's size where symbols.txt's `size:` is a merge of neighbours too"""
    how, size = true_extent(ret, usa_entry, usa_addrs, usa_ends)
    if how == "merge":
        size = usa_host if usa_host is not None else size
        return ("smaller-than-usa", size) if host < size else (None, size)
    if how == "differs":
        return ("smaller-than-retail", size) if host < size else (None, size)
    if size is not None and host < size:
        return "retail-only", size
    return None, size


def retail_rows(a):
    import palextent_audit as pe
    own = json.loads((Path(ROOT) / a.ownership).read_text())
    known = pe.load_known()
    table = pe.PalTable("GFZP01")
    usa = pe.PalTable("GFZE01")
    ends = collections.defaultdict(set)
    for n, v in usa.by_name.items():
        for mod, sec, addr, size in v:
            if size:
                ends[(mod, sec)].add(addr + size)
    dtk = pe.DtkObjects(a.pal_build) if a.pal_build else None
    if dtk is None or dtk.objects("main") is None:
        print("versionsize_audit: no dtk objects under --pal-build %s: the extents fall back to symbols.txt (`next` basis only)" % a.pal_build, file=sys.stderr)
    defs, failed, _arm = pe.host_definitions("GFZP01", own, a.jobs, fallback=True, module=a.module)
    shift = pe.Shift()
    pieces = pe.piece_index(defs)
    counts = collections.Counter()
    rows = []
    for name in sorted(defs):
        d, _note = pe.pick_definition(name, defs[name], own)
        ret = pe.retail_extent(name, d["module"], table, dtk, known, shift)
        # the retail object cut into separate host objects (`X__fzgx_offset_HEX`): the pieces cover it up to the end of the last one
        end = max([off + pe.pick_definition(pn, defs[pn], own)[0]["size"] for off, pn in pieces.get(name, {}).items()] + [0])
        host = max(d["size"], end)
        cands = usa.by_name.get(name, [])
        ue = next((c for c in cands if ret and c[0] == ret["module"] and c[1] == ret["sec"]), None)
        usa_host = min((x["size"] for x in defs[name] if x["role"] == "fallback"), default=None)
        kind, size = retail_kind(host, ret, ue, usa.addrs.get((ue[0], ue[1]), []) if ue else [], usa_host,
                               ends.get((ue[0], ue[1]), ()) if ue else ())
        counts[kind or "ok"] += 1
        if kind:
            rows.append({"file": d["file"], "symbol": name, "kind": kind, "role": d["role"], "module": d["module"], "host": host, "host_raw": d["size"], "retail_extent": ret["size"],
                         "true_size": size, "usa_size": ue[3] if ue else None, "usa_addr": ue[2] if ue else None, "usa_sec": ue[1] if ue else None,
                         "basis": ret["basis"], "pal_addr": ret["addr"], "pal_sec": ret["sec"], "pal_module": ret["module"]})
    # a `smaller-than-usa` row whose USA text has the same host size is no version difference: USA (run on the console) has the same object, and PAL's object is
    # USA's (the merge). A `smaller-than-retail` row needs its own entry: PAL's object may have grown whatever USA's text says. A file that compiles for GFZE01 is
    # compiled for it; a *_regional.c file is PAL/JP only, and is compared with the USA-named definition of another PAL-built file
    fl_usa = flags("GFZE01")
    usa_sizes = {}
    for r in rows:
        r["usa_host_same_file"] = None
        if "regional" in r["file"] or r["file"].startswith("rel/main_rel/regional/"):
            # a PAL fragment: the USA text of the same name is another PAL-built file's definition of it (movie.c holds lbl_5_data_40 as the same 0xE0-byte table)
            other = [x["size"] for x in defs[r["symbol"]] if "regional" not in x["file"] and x["file"] != r["file"]]
            r["usa_host_same_file"] = other[0] if other and other[0] == r["host_raw"] else None
            continue
        if r["file"] not in usa_sizes:
            usa_sizes[r["file"]] = symbol_sizes("GFZE01", fl_usa, "src/" + r["file"])
        r["usa_host_same_file"] = (usa_sizes[r["file"]] or {}).get(r["symbol"])
    # what PAL's retail code reaches from each label: an offset at or past the host size is never cleared automatically
    per_module = collections.defaultdict(set)
    for r in rows:
        per_module[r["module"]].add(r["symbol"])
    reach = asm_reach(per_module, a.pal_build) if a.pal_build else {}
    for r in rows:
        r["asm_max"] = reach.get(r["symbol"])
        r["asm_past"] = r["asm_max"] is not None and r["asm_max"] >= r["host"]
    mine = known_retail()
    for r in rows:
        # an entry of this tool's own list, or palextent_audit's triage of the same host-smaller row (same file, same name)
        r["triage_known"] = next((t for t in mine if t["file"] == r["file"] and t["fn"] == r["symbol"] and t["key"] == r["kind"]), None) or next(
            (t for t in known["triage"] if t["file"] == r["file"] and t["fn"] == r["symbol"] and t["key"] == "host-smaller"), None)
        r["triage"] = same_as_usa(r) or r["triage_known"]
    return rows, counts, failed


def asm_reach(names_by_module, pal_build):
    """{name: highest `name+0xN` offset PAL's retail asm (dtk split text under <pal_build>/[<module>/]asm) uses, 0 for a plain `name@l`, None when no line names it}.
    An interior access is spelled `name+0xN` by dtk, so this is what PAL code really reaches from the label"""
    import re
    out = {}
    for module, names in names_by_module.items():
        base = os.path.join(pal_build, "asm") if module == "main" else os.path.join(pal_build, module, "asm")
        if not names or not os.path.isdir(base):
            continue
        pat = re.compile(r"\b(%s)(?:\+0x([0-9A-Fa-f]+))?" % "|".join(re.escape(n) for n in sorted(names)))
        for root, _dirs, files in os.walk(base):
            for f in files:
                if f.endswith(".s"):
                    for line in open(os.path.join(root, f), errors="replace"):
                        if line.startswith((".obj", ".endobj", ".global", ".fn", ".endfn", "#")) or ".skip" in line:
                            continue
                        for m in pat.finditer(line):
                            off = int(m.group(2), 16) if m.group(2) else 0
                            out[m.group(1)] = max(out.get(m.group(1), 0), off)
    return out


def same_as_usa(row):
    """the automatic verdict of a `smaller-than-usa` row whose USA text defines the name with the same host size: USA (run on the console) has the same host object, and
    the merge says PAL's object is USA's, so nothing is version dependent. Never for `smaller-than-retail`: PAL's object may have grown whatever USA's text says"""
    if row["kind"] == "smaller-than-usa" and row.get("usa_host_same_file") == row["host_raw"] and not row.get("asm_past"):
        return {"verdict": "same-as-usa", "why": "the USA text of the same name (the same file compiled for USA, or the non-regional file that defines it) has the same host size (0x%X)" % row["host_raw"],
                "proof": same_as_usa_proof(row)}
    return None


def same_as_usa_proof(row):
    """what the rule rests on, as printed with the row: the same name, the same host size, and the merge (PAL's extent ends where a USA symbol starts, so PAL's
    object is USA's). It is NOT a comparison of bytes: --contents does that"""
    g = row.get
    return "same name %s; USA text host size 0x%X == host 0x%X; PAL extent 0x%X ends on a USA symbol boundary (USA 0x%s + 0x%X), so PAL's object is USA's 0x%X" % (
        g("symbol", "?"), g("usa_host_same_file") or 0, g("host_raw") or 0, g("retail_extent") or 0, "%X" % g("usa_addr") if g("usa_addr") is not None else "?",
        g("retail_extent") or 0, g("true_size") or 0)


def usa_objects(module, usa_build):
    """usabytes_audit.Objects of USA's split of `module` (objects under <usa_build>/[<module>/]obj, splits from config/GFZE01), None when it is not there"""
    import usabytes_audit as ua
    base = Path(usa_build) / ("obj" if module == "main" else module + "/obj")
    sp = Path(ROOT) / "config/GFZE01" / ("splits.txt" if module == "main" else module + "/splits.txt")
    return ua.Objects(base, sp) if base.is_dir() and sp.exists() else None


def cut(obj, n):
    """the first `n` bytes of an Objects.get() entry (its relocations below n): the part of a merged PAL object that is the USA object"""
    return dict(obj, size=min(n, obj["size"]), data=obj["data"][:n], relocs=[r for r in obj["relocs"] if r[0] < n])


def object_at(objs, addr, sec):
    """the Objects.get() entry of the object that starts at REL address `addr` in section `sec`, whatever its name (addresses of two sections overlap)"""
    for name, ds in objs.index.items():
        if any(d[4] == addr and objs.elf(d[0]).sections[d[1]].name == sec for d in ds):
            return objs.get(name, addr)
    return None


def contents_verdict(usa_obj, pal_obj, n, same_target=None):
    """('equal' | 'differs' | 'unreadable', detail): USA's retail bytes of the object against the first `n` bytes of PAL's retail object, relocation words by target name
    (usabytes_audit.compare). `.bss` objects hold no bytes: equal when both are `.bss`. A PAL object shorter than USA's is `differs` (size)."""
    import usabytes_audit as ua
    if usa_obj is None or pal_obj is None:
        return "unreadable", "no dtk object for %s" % ("USA" if usa_obj is None else "PAL")
    if pal_obj["size"] < n or usa_obj["size"] < n:
        return "differs", {"size": {"usa": usa_obj["size"], "pal": pal_obj["size"], "compared": n}}
    got = ua.compare(cut(usa_obj, n), cut(pal_obj, n), same_target=same_target)
    if got["verdict"] == "equal":
        return "equal", got.get("note", "%d bytes" % n)
    if got["verdict"] == "bytes_differ":
        return "differs", got["diff"]
    return "differs", got


def contents_rows(rows, pal_build, usa_build):
    """sets r["contents"] = {verdict, compared, detail, first} on every row that has a USA object (the caller adds `pal_readers` to a `differs` one). Needs the dtk
    objects of both builds (read-only: --pal-build / --usa-build)"""
    import usabytes_audit as ua
    same = ua.pal_resolver()
    usa_cache, pal_cache = {}, {}
    pal_dtk = None
    for r in rows:
        r["contents"] = None
        if r.get("usa_addr") is None:
            continue
        um, pm = r["module"], r["pal_module"]
        if um not in usa_cache:
            usa_cache[um] = usa_objects(um, usa_build)
        if pm not in pal_cache:
            import palextent_audit as pe
            pal_dtk = pal_dtk or pe.DtkObjects(pal_build)
            pal_cache[pm] = pal_dtk.objects(pm)
        uo = usa_cache[um].get(r["symbol"], r["usa_addr"]) if usa_cache[um] else None
        # the PAL name may differ from the host name (an alias): the dtk object that starts at the PAL address, whatever its name
        po = object_at(pal_cache[pm], r["pal_addr"], r["pal_sec"]) if pal_cache[pm] else None
        n = r["true_size"] if r["kind"] == "smaller-than-usa" and r["true_size"] else (uo["size"] if uo else 0)
        verdict, detail = contents_verdict(uo, po, n, same)
        r["contents"] = {"verdict": verdict, "compared": n, "detail": detail}
        r["contents"]["first"] = detail.get("first") if isinstance(detail, dict) else None
    return rows


def contradicts_same_as_usa(c):
    """True when `contents` shows ANY difference between USA's object and PAL's: the rule says PAL's object is USA's, so a differing word (a value, or a relocation to
    another target; `target_unresolved` too: the USA name has no PAL line, so that pointer is the same function only if a PAL file defines that name with PAL's body, which
    is evidence a `versionsize_known.json` entry gives) takes the row out of the rule."""
    return bool(c) and c["verdict"] == "differs"


def demote_same_as_usa(rows):
    """a same-as-usa row whose bytes contradict the rule loses it (`contents_demoted`) and falls back to what else clears it: an entry of `versionsize_known.json` / palextent's
    triage (`triage_known`, None when there is none: the row is then OPEN)"""
    for r in rows:
        if r.get("triage") and r["triage"]["verdict"] == "same-as-usa" and contradicts_same_as_usa(r.get("contents")):
            r["triage"], r["contents_demoted"] = r.get("triage_known"), True
    return rows


def contents_line(c):
    """one line for a row's `contents` ({verdict, compared, detail, first, pal_readers})"""
    if c["verdict"] == "equal":
        return "equal (%d bytes compared; %s)" % (c["compared"], c["detail"])
    if c["verdict"] == "unreadable":
        return "unreadable (%s)" % c["detail"]
    d = c["detail"]
    where = "first differing offset 0x%X (%s of %s words; %s)" % (d["first"], d.get("words"), d.get("of"), ", ".join("%s %d" % kv for kv in sorted(d["kinds"].items()))) if "first" in d \
        else json.dumps(d, sort_keys=True)
    if "first" in d and d.get("examples"):
        where += " e.g. " + "; ".join("0x%X %s -> %s" % (e["off"], e["usa"], e["pal"]) for e in d["examples"])
    return "DIFFERS over %d bytes: %s; read by %s" % (c["compared"], where, ", ".join(c.get("pal_readers") or []) or "no file compiled for GFZP01")


def readers_of(names):
    """{name: [file]} of the files compiled for GFZP01 that name each of `names` (usabytes_audit's word search)"""
    import usabytes_audit as ua
    return ua.pal_reader_index(set(names), ua.pal_compile_texts())


def known_retail():
    k = json.load(open(KNOWN)) if os.path.exists(KNOWN) else {}
    return k.get("retail", [])


# --- selftest -----------------------------------------------------------------------------------------------------------------------------------------

def selftest():
    bad = []

    def check(label, got, want):
        if got != want:
            bad.append("%s: got %r, want %r" % (label, got, want))

    # the merge / differs decision. USA: four objects of 4 bytes at 0x100 (+ one at 0x110); PAL lists the first only, its gap is 16
    usa_addrs = [0x100, 0x104, 0x108, 0x10C, 0x110, 0x200]
    ue = ("m", ".bss", 0x100, 4)
    check("merge: the gap ends on a USA symbol", true_extent({"size": 16, "addr": 0x120}, ue, usa_addrs), ("merge", 4))
    check("merge: host 8 >= USA's 4 is no row", retail_kind(8, {"size": 16, "addr": 0x120}, ue, usa_addrs), (None, 4))
    check("merge: host 2 < USA's 4 is a row", retail_kind(2, {"size": 16, "addr": 0x120}, ue, usa_addrs), ("smaller-than-usa", 4))
    check("merge: the USA C definition's size replaces a merged symbols.txt size", retail_kind(0x70, {"size": 0x1A0, "addr": 0x120}, ("m", ".data", 0x100, 0x1A0), [0x100, 0x2A0], 0x70),
          (None, 0x70))
    check("real growth: the gap ends inside a USA object", true_extent({"size": 18, "addr": 0x120}, ue, usa_addrs), ("differs", 18))
    check("real growth: host 4 < PAL's 18 is OPEN", retail_kind(4, {"size": 18, "addr": 0x120}, ue, usa_addrs), ("smaller-than-retail", 18))
    check("real growth: host 18 is fine", retail_kind(18, {"size": 18, "addr": 0x120}, ue, usa_addrs), (None, 18))
    check("merge: the last USA object of a section ends the extent", true_extent({"size": 14, "addr": 0x50}, ("m", ".bss", 0x50, 4), [0x50, 0x54], {0x54, 0x5E}), ("merge", 4))
    row = {"kind": "smaller-than-usa", "host_raw": 0xE0, "usa_host_same_file": 0xE0}
    check("same-as-usa: a smaller-than-usa row with USA's own host size", (same_as_usa(row) or {}).get("verdict"), "same-as-usa")
    check("same-as-usa: not when the USA host size differs", same_as_usa(dict(row, usa_host_same_file=0x100)), None)
    check("same-as-usa: never for smaller-than-retail (PAL may have grown)", same_as_usa(dict(row, kind="smaller-than-retail")), None)
    with tempfile.TemporaryDirectory() as tmp:
        d = Path(tmp) / "m" / "asm"
        d.mkdir(parents=True)
        (d / "a.s").write_text(".obj lbl_a, global\n\t.skip 0x20\n.endobj lbl_a\nlis r3, lbl_a@ha\nlbz r0, lbl_a+0x1C@l(r3)\nlwz r4, lbl_b@l(r3)\n")
        check("asm_reach: the highest +0xN, 0 for a plain label, none for an unnamed one", asm_reach({"m": {"lbl_a", "lbl_b", "lbl_c"}}, tmp), {"lbl_a": 0x1C, "lbl_b": 0})
    check("same-as-usa: not when the retail asm reaches past the host object", same_as_usa(dict(row, asm_past=True)), None)
    # --contents: the rule rests on the name and the size; the bytes decide whether USA's object IS PAL's
    prow = dict(row, symbol="lbl_x", usa_addr=0x40, retail_extent=0x40, true_size=0x40, role="pal")
    check("same-as-usa: the row carries what the rule rests on (name, size, merge)", ("lbl_x" in (same_as_usa(prow) or {}).get("proof", ""), "0xE0" in (same_as_usa(prow) or {}).get("proof", "")), (True, True))
    mk = lambda data, relocs=(), bss=False, sec=".data": {"sec": sec, "size": len(data), "bss": bss, "data": bytes(data), "relocs": sorted(relocs)}
    a, b = mk(range(16)), mk(range(16))
    check("contents: equal bytes", contents_verdict(a, b, 16)[0], "equal")
    check("contents: PAL's object longer than USA's (a merge): only the first n bytes are compared", contents_verdict(a, mk(list(range(16)) + [9] * 8), 16)[0], "equal")
    check("contents: a changed byte differs, first offset reported", (lambda g: (g[0], g[1]["first"]))(contents_verdict(a, mk(list(range(8)) + [99] + list(range(9, 16))), 16)), ("differs", 8))
    check("contents: a PAL object shorter than the compared range differs", contents_verdict(a, mk(range(8)), 16)[0], "differs")
    check("contents: no PAL object is unreadable, not a difference", contents_verdict(a, None, 16)[0], "unreadable")
    check("contents: .bss against .bss is equal", contents_verdict(dict(a, bss=True, data=b"", sec=".bss"), dict(b, bss=True, data=b"", sec=".bss"), 16)[0], "equal")
    ra, rb = mk(range(8), [(4, 1, "fn_a", 0)]), mk(range(8), [(4, 1, "fn_b", 0)])
    check("contents: a relocation to another name differs (kind target_unresolved without a resolver)", contents_verdict(ra, rb, 8, lambda x, y: None)[1]["kinds"], {"target_unresolved": 1})
    check("contents: the same pointer under two names (resolver says same) is equal", contents_verdict(ra, rb, 8, lambda x, y: True)[0], "equal")
    sa = {"verdict": "same-as-usa"}
    kn = {"verdict": "harmless", "why": "evidence"}
    ok_row = {"triage": sa, "contents": {"verdict": "equal"}}
    diff_val = {"triage": sa, "contents": {"verdict": "differs", "detail": {"first": 8, "kinds": {"value": 1}}}, "triage_known": None}
    diff_tgt = {"triage": sa, "contents": {"verdict": "differs", "detail": {"first": 8, "kinds": {"target_unresolved": 3}}}, "triage_known": None}
    diff_known = dict(diff_tgt, triage_known=kn)
    got = demote_same_as_usa([dict(ok_row), dict(diff_val), dict(diff_tgt), dict(diff_known), {"triage": kn, "contents": diff_val["contents"]}, {"triage": sa, "contents": {"verdict": "unreadable"}}])
    check("--contents: a same-as-usa row whose bytes differ (value or target_unresolved) is OPEN, unless an evidence entry clears it; equal / unreadable keep the rule",
          [(r["triage"] or {}).get("verdict") for r in got], ["same-as-usa", None, None, "harmless", "harmless", "same-as-usa"])
    for b in bad:
        print("FAIL " + b)
    print("versionsize_audit selftest: %s" % ("FAILED (%d)" % len(bad) if bad else "ok"))
    return 1 if bad else 0


def main():
    _usage.check_options(sys.argv, __doc__, [__file__])
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0], formatter_class=argparse.RawDescriptionHelpFormatter, epilog=__doc__)
    ap.add_argument("--jobs", type=int, default=os.cpu_count() or 4)
    ap.add_argument("--json")
    ap.add_argument("--scope", choices=SCOPES, default="dol")
    ap.add_argument("--retail", action="store_true", help="also compare the kept host definition with PAL's retail extent")
    ap.add_argument("--module", help="--retail: only this module's compile files")
    ap.add_argument("--pal-build", help="--retail: build/GFZP01 of a tree that has the dtk objects (the main tree, read-only, for a work copy)")
    ap.add_argument("--contents", action="store_true", help="--retail: also compare USA's retail bytes of each row's object with PAL's (dtk objects of both builds)")
    ap.add_argument("--usa-build", help="--contents: build/GFZE01 that holds the dtk objects (default: this tree's)")
    ap.add_argument("--ownership", default="docs/pal_ownership_GFZP01.json")
    ap.add_argument("--selftest", action="store_true")
    a = ap.parse_args()
    if a.selftest:
        return selftest()
    if (a.contents or a.usa_build) and not a.retail:
        print("versionsize_audit: --contents / --usa-build belong to --retail", file=sys.stderr)
        return 2
    fls = {v: flags(v) for v in ("GFZE01", "GFZP01")}
    known = json.load(open(KNOWN)) if os.path.exists(KNOWN) else {}
    known = {k: v for k, v in known.items() if isinstance(v, str)}
    files = scope_files(a.scope)
    rows, failed = same_file_rows(files, fls, a.jobs)
    bad = cover(rows, known, fls)
    for r in rows:
        print("%s  %-24s USA 0x%x  PAL 0x%x  %s" % ("ok  " if r["covered_by"] else "OPEN", r["symbol"], r["usa"], r["pal"],
                                                    ("defined for PAL in " + r["covered_by"]) if r["covered_by"] else "no PAL definition of that size (%s)" % r["file"]))
    if a.scope != "rel":
        for f in failed:
            print("does not compile: " + f)
    print("versionsize_audit: %d file(s), %d object(s) differ, %d open, %d not compiled for both versions" % (len(files), len(rows), bad, len(failed)))
    out = {"rows": rows, "failed": failed}
    if a.retail:
        if a.pal_build is None and os.path.isdir(os.path.join(ROOT, "build/GFZP01/obj")):
            a.pal_build = os.path.join(ROOT, "build/GFZP01")
        if a.contents and not (a.pal_build and os.path.isdir(a.pal_build)):
            print("versionsize_audit: --contents needs the dtk objects of PAL's split: --pal-build <tree>/build/GFZP01 (not found: %s)" % a.pal_build, file=sys.stderr)
            return 2
        rrows, counts, rfailed = retail_rows(a)
        if a.contents:
            contents_rows(rrows, a.pal_build, a.usa_build or os.path.join(ROOT, "build/GFZE01"))
            # the same-as-usa rule rests on the name and the size; a row whose bytes differ is not cleared by it
            demote_same_as_usa(rrows)
            readers = readers_of([r["symbol"] for r in rrows if r["contents"] and r["contents"]["verdict"] == "differs"]) if any(
                r["contents"] and r["contents"]["verdict"] == "differs" for r in rrows) else {}
            for r in rrows:
                if r["contents"] and r["contents"]["verdict"] == "differs":
                    r["contents"]["pal_readers"] = readers.get(r["symbol"], [])
        for r in sorted(rrows, key=lambda r: (r["kind"], r["file"], r["symbol"])):
            ok = bool(r["triage"])
            bad += not ok
            print("%s  %-20s %-18s host 0x%X  usa 0x%s  PAL extent 0x%X (%s) true 0x%X  %s%s" % (
                "ok  " if ok else "OPEN", r["symbol"], r["kind"], r["host"], "%X" % r["usa_size"] if r["usa_size"] is not None else "-", r["retail_extent"], r["basis"],
                r["true_size"] or 0, r["file"], ("  [%s]" % r["triage"]["verdict"]) if ok else "") + "  asm %s%s" % (
                "none" if r["asm_max"] is None else "+0x%X" % r["asm_max"], " PAST" if r["asm_past"] else ""))
            if ok and r["triage"].get("proof"):
                print("      proof: " + r["triage"]["proof"])
            if r.get("contents"):
                print("      contents: " + contents_line(r["contents"]))
        print("versionsize_audit --retail: %s; %d row(s), %d open, %d not compiled" % (", ".join("%s %d" % kv for kv in sorted(counts.items())), len(rrows),
                                                                                    sum(1 for r in rrows if not r["triage"]), len(rfailed)))
        out.update({"retail": rrows, "retail_counts": dict(counts), "retail_failed": rfailed})
    if a.json:
        json.dump(out, open(a.json, "w"), indent=1, default=str)
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
