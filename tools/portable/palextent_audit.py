#!/usr/bin/env python3
"""palextent_audit.py: a PAL host data object smaller than the retail PAL object it stands for, and PAL files that view data past its end (M-168, round 17).

  python3 tools/portable/palextent_audit.py [--module M] [--json OUT] [--version GFZP01] [--pal-build DIR] [--ownership FILE] [--jobs N] [--all]
                                                [--no-aliases] [--no-fallback] [--no-ppc]
  python3 tools/portable/palextent_audit.py --selftest

M-168: `gxData` (a USA file, no PAL symbol) was linked from the USA fallback member at USA's size (0x500) under PAL GX code that stores at the PAL extent
(0x5B8); the stores ran onto the next objects and overwrote the work block pointer `lbl_801A66CC`. `extsize_audit.py` is the declaration side for USA,
`versionsize_audit.py` compares the USA and PAL HOST sizes of `dol/data`. Nothing compared, for the PAL link, the HOST size of a name with the RETAIL
extent PAL gives it. This does, for the two kinds of host definition the PAL link has:

  pal        a name that a PAL compile file defines for the host (docs/pal_ownership_GFZP01.json `files`, and the manifest's `arm_files`: USA units with PAL arms
             that the port compiles with PAL's defines in place of their USA object, GXInit.c holds gxData; the `pick` of `defs` when several define it)
  fallback   a name that only a USA member defines (the compile files of the USA manifest that PAL does not compile; built with the USA defines)

Host sizes come from `nm -P -g` of each file compiled with the port's flags (linkcheck.py's compile cache; the PAL files with the PAL defines, the
fallback members with the USA ones). The retail extent is, in this order: the size of the dtk object of PAL's split (`build/GFZP01/<module>/obj`,
`--pal-build`: default this tree's build/GFZP01, else, in a work copy, the checkout its `orig` link points into, read only) at the address symbols.txt gives the name (`dtk`); the `size:` of the PAL symbols.txt
line (`symbols`); the distance to the next symbol of that section (`next`: PAL lines carry no size, a missing symbol makes it too large, never too small).
PAL reuses USA names at PAL addresses, so the name is the key; a host name with no PAL line may be given one in `palextent_known.json` `aliases`
(`gxData` is PAL's `lbl_8017ACA0`: the dtk label of an object PAL's symbols.txt does not name). A name with no extent at all (no PAL line and no alias, the
last symbol of a section) is `unknown`: counted, never a row.

Rows (host size H against retail extent R):
  host-smaller   H < R. The users are read: `rank` high when a PAL compile file reaches the name past H (a constant offset through `__fzgx_offset_HEX`,
                 `__fzgx_owner + k`, `(u8 *)x + k`), medium when it is used through an alias or a cast with no offset past H, low otherwise; basis `next`
                 is never rank high alone.
  host-larger    H > R (info: LP64 pointers, a view that covers a gap), counted, shown with --all.
  equal          counted.
  retail-smaller (default, `--no-ppc` skips it) a `pal` host-larger row (the wider host record hides it) whose definition, laid out as PowerPC 32-bit code (clang
                 with the port's probe32 flags and PAL's defines: the file's own text plus one `sizeof(name)` probe), is SHORTER than PAL's extent: the file declares
                 the USA record count or size (M-167: `lbl_8_data_318` of title_pal46_regional.c had 12 scene records of 16 bytes, 0x11C with the trailer, where PAL's
                 object has 13, 0x12C; the host size 0x1E0 against 0x12C passed as host-larger and the 13th record was read from the trailer). `high` when the
                 extent is PAL's own object size (`dtk`, `symbols`, `alias`) and USA gives the same name another extent, measured the same way (distance to the next symbol:
                 the layout is USA's, PAL's object is another size); medium for `next` / `shift`, a name USA's symbols.txt lacks, or an object just as short against USA's
                 own extent (alignment padding or a trailing word that both versions have), or one whose extra bytes are USA objects that PAL's symbols.txt does not name and that the
                 host defines separately (`merged`: dtk's object runs over them). Names cut into pieces are skipped; a file that does not
                 compile for PowerPC is listed as `ppc32:<file>` under "does not compile".
  alias-past     (default, `--no-aliases` skips it) a PAL compile file that carries `FZGX_OWNER(X)` views of an object X reaches past the host size of X: the
                 end of its furthest view (`(*(T *)(X__fzgx_owner + off))`: off + sizeof(T), measured by appending a probe to the file and compiling it)
                 against H, the size of the host definition the PAL link keeps. `alias-retail` is the same against R (the view is wider than PAL's object).
A row is OPEN until `palextent_known.json` `triage` holds an entry with its `file`, `fn` (the name) and `key` (the row kind): `verdict` harmless / fixed /
held and `why` (the arithmetic: what is read, up to which offset, against which size). Exit 1 when a `high` host-smaller row, a `high` retail-smaller row or an `alias-past` row is open,
0 otherwise (the alias-retail rows print with --all). The medium and low host-smaller rows are judged too (round 19): the last line counts "open of any
severity" and every open one prints; they never change the exit status. A medium / low row is closed by a `triage` entry, or by one of the `rules` of
palextent_known.json that the tool computes per row (`judge`; the row says which rule and the arithmetic):
  padding       retail is the host size rounded up to 2, 4 or 8 (the tail is alignment padding of the retail object)
  split-extent  the tail is covered by other host definitions of the same USA name space (`lbl_<N>_<sec>_<HEX>` / `lbl_8XXXXXXX`) and holes below 8 bytes or the
                next object's alignment: PAL's dtk object spans objects its symbols.txt does not list, the host defines them under their own names
  same-as-usa   USA's symbols.txt gives the same name the same extent (size: or distance to the next symbol) and the host covers USA's own size
  usa-merge     the host covers USA's own size and USA has a symbol exactly at name + retail extent (the PAL object is a run of whole USA objects)
A rule applies only when the users scan finds no PAL file reaching the name past the host size (a constant offset, a wider `extern T x[N]`, or a view type
`(*(T (*)[N])&x)`), no owner view names it and no cast `(T *)name` of a PAL compile file has a sizeof(T) above the host size (each such file is compiled once with
a probe table, `cast_sizes`; casts written in a header are not seen); those rows, and a host below USA's own size, need a hand entry. A whole-tree run took
4 min 20 s on an idle machine (host compiles cached) and 36 min at load average 37 with another palextent run alongside.

--json OUT writes every row, the counts and the alias table. The tool writes nothing else and compiles through the linkcheck cache of the tree it runs in.
`--selftest`: gxData with the pre-M-168 definition (USA size 0x500) is `host-smaller` against PAL's 0x5B0, the fixed one (0x5B8) is not; the extent
order, the classification, the user scan and the alias reach are checked on tables and on synthetic text (the host-smaller and alias-past cases are
the regression: they fail on a tool that compares nothing).
"""
import argparse
import bisect
import collections
import json
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
if __name__ == "__main__":
    import _usage
    _usage.check_options(sys.argv, __doc__, [__file__])

ROOT = HERE.parents[1]
KNOWN = HERE / "palextent_known.json"
TOOL_VERSION = 1
LINE = re.compile(r"^(?P<name>\S+)\s*=\s*(?P<sec>\.\w+):0x(?P<addr>[0-9A-Fa-f]+);\s*//(?P<attrs>.*)$")
DATA_TYPES = set("BCDGRSV")   # nm letters of a data definition (strong or weak object); T / W are code
DEVKIT = os.environ.get("DEVKITPRO", "/opt/devkitpro") + "/devkitA64/bin/aarch64-none-elf-"


# --- the retail side: PAL symbols.txt and the dtk objects of the PAL split ---------------------------------------------------------------------------------

class PalTable:
    """PAL's symbols.txt files: {name: [(module, sec, addr, size|None)]} and the sorted addresses of every (module, section) for the `next` extent.
    The DOL is module `main` (the manifest's name for it)."""

    def __init__(self, version, root=None):
        self.by_name = collections.defaultdict(list)
        self.addrs = collections.defaultdict(list)
        base = Path(root or ROOT) / "config" / version
        for f in [base / "symbols.txt"] + sorted(base.glob("*/symbols.txt")):
            module = "main" if f.parent == base else f.parent.name
            if not f.exists():
                continue
            for line in f.read_text().splitlines():
                m = LINE.match(line)
                if not m:
                    continue
                s = re.search(r"\bsize:0x([0-9A-Fa-f]+)", m["attrs"])
                self.by_name[m["name"]].append((module, m["sec"], int(m["addr"], 16), int(s[1], 16) if s else None))
                self.addrs[(module, m["sec"])].append(int(m["addr"], 16))
        for v in self.addrs.values():
            v.sort()

    def next_after(self, module, sec, addr):
        v = self.addrs.get((module, sec), [])
        i = bisect.bisect_right(v, addr)
        return v[i] if i < len(v) else None


class DtkObjects:
    """usabytes_audit.Objects of PAL's split, per module; sizes by (name, address) and by address alone."""

    def __init__(self, pal_build):
        import usabytes_audit as ua
        self.ua, self.build = ua, Path(pal_build)
        self.cache = {}

    def objects(self, module):
        if module not in self.cache:
            if module == "main":
                d, sp = self.build / "obj", self.build / "splits" / "splits.txt"
            else:
                d, sp = self.build / module / "obj", self.build / "splits" / module / "splits.txt"
            self.cache[module] = self.ua.Objects(d, sp) if d.is_dir() and sp.exists() else None
        return self.cache[module]

    def size(self, module, name, addr):
        o = self.objects(module)
        if o is None:
            return None
        hit = [d for d in o.index.get(name, ()) if d[4] == addr and d[3]]
        return hit[0][3] if hit else None

    def size_at(self, module, addr, sec=None):
        """the size of the object that STARTS at addr (in section `sec` when given) whatever its name: the dtk label of an object symbols.txt does not name"""
        o = self.objects(module)
        if o is None:
            return None
        for ds in o.index.values():
            for path, shndx, _off, size, absaddr in ds:
                if absaddr == addr and size and (sec is None or o.elf(path).sections[shndx].name == sec):
                    return size
        return None


class Shift:
    """USA address -> PAL address for a USA name PAL's symbols.txt lacks: the delta both neighbours listed by the two builds agree on
    (usabytes_audit.region_delta); None where they disagree (an inserted or grown object: where gxData is)"""

    def __init__(self):
        import usabytes_audit as ua
        self.ua = ua
        self.usa, self.pal = ua.all_symbols("GFZE01"), ua.all_symbols("GFZP01")
        self.table = ua.shift_table(self.usa, self.pal)

    def pal_address(self, name):
        u = self.usa.get(name)
        if not u:
            return None
        d = self.ua.region_delta(self.table, u[0], u[1], u[2])
        return (u[0], u[1], u[2] + d) if d is not None else None


def retail_extent(name, module, table, dtk, known, shift=None):
    """{size, basis, pal_name, sec, addr, module} of PAL's object for host `name`, or None (unknown). `module` is the module of the defining file.
    Order: an alias of the known file; the PAL line of that name (dtk object, `size:`, distance to the next symbol); for a name PAL lacks, the PAL object that
    starts at the shifted USA address (`shift`)."""
    al = (known.get("aliases") or {}).get(name)
    if al:
        mod, addr = al.get("module", module), int(al["addr"], 16)
        z = dtk.size_at(mod, addr, al.get("sec")) if dtk else None
        if z:
            return {"size": z, "basis": "dtk", "pal_name": al.get("pal"), "sec": al.get("sec"), "addr": addr, "module": mod, "alias": True}
        if al.get("size"):
            return {"size": int(al["size"], 16), "basis": "alias", "pal_name": al.get("pal"), "sec": al.get("sec"), "addr": addr, "module": mod, "alias": True}
        return None
    cands = table.by_name.get(name, [])
    c = next((x for x in cands if x[0] == module), None) or (cands[0] if len(cands) == 1 else None)
    if c is None:
        sh = shift.pal_address(name) if shift else None
        z = dtk.size_at(sh[0], sh[2], sh[1]) if sh and dtk else None
        return {"size": z, "basis": "shift", "pal_name": None, "sec": sh[1], "addr": sh[2], "module": sh[0]} if z else None
    mod, sec, addr, sz = c
    z = dtk.size(mod, name, addr) if dtk else None
    if z:
        return {"size": z, "basis": "dtk", "pal_name": name, "sec": sec, "addr": addr, "module": mod}
    if sz:
        return {"size": sz, "basis": "symbols", "pal_name": name, "sec": sec, "addr": addr, "module": mod}
    nxt = table.next_after(mod, sec, addr)
    if nxt is not None:
        return {"size": nxt - addr, "basis": "next", "pal_name": name, "sec": sec, "addr": addr, "module": mod}
    return None


def piece_index(names):
    """{owner: {offset: size-getter name}}: the host objects named `[fn__]OWNER__fzgx_offset_HEX` (an object of a retail symbol cut into separate definitions)"""
    out = collections.defaultdict(dict)
    for n in names:
        left, sep, hexs = n.rpartition("__fzgx_offset_")
        if sep and re.fullmatch(r"[0-9A-Fa-f]+", hexs) and left:
            out[left.split("__")[-1]][int(hexs, 16)] = n
    return out


def classify(host, retail):
    """row kind of a host size against the retail extent (retail None = unknown)"""
    if retail is None:
        return "unknown"
    if host < retail:
        return "host-smaller"
    return "host-larger" if host > retail else "equal"


# --- the host side: nm sizes of the compile files ----------------------------------------------------------------------------------------------------------

def host_definitions(version, own, jobs, fallback=True, module=None):
    """{name: [{"file", "module", "role" pal|fallback, "size", "idx"}]} of every data name a PAL compile file or a USA fallback member defines, through
    linkcheck.py's compile cache (rows [name, nm type, size])."""
    import linkcheck as lc
    port = lc.port_dir(None)
    if port is None:
        raise SystemExit("palextent_audit: the port checkout (.fzgx/portable/port, FZGX_PORT) is needed for the compile flags")
    gcc_id = lc.gcc_identity()
    out = collections.defaultdict(list)
    files = [f for f in own["files"] if f["kind"] != "asm" and (ROOT / "src" / f["file"]).exists() and (not module or f["module"] == module)]
    fl = lc.game_flags(port, version, lc.ROOT)
    jb = [dict(cwd=str(lc.ROOT), src="src/" + f["file"], flags=fl, key_path=f["file"], tag=version, gcc_id=gcc_id) for f in files]
    res, _hits = lc.run_jobs(jb, jobs, "%s compile files" % version)
    index = {f["file"]: i for i, f in enumerate(own["files"])}
    failed = []
    for f in files:
        r = res[f["file"]]
        if not r["ok"]:
            failed.append(f["file"])
            continue
        for n, t, z in r["defs"]:
            if t in DATA_TYPES:
                out[n].append({"file": f["file"], "module": f["module"], "role": "pal", "size": z, "idx": index[f["file"]]})
    import usabytes_audit as ua
    import version_manifest as vm
    versions, units, frags = vm.load()
    # the arm files: USA translation units with PAL arms that the port compiles with PAL's defines INSTEAD of their USA fallback object (GXInit.c holds gxData's)
    manifest, _problems = vm.build(versions, units, frags)
    listed = {f["file"] for f in own["files"]}
    arm = [f for f in manifest["versions"][version]["arm_files"] if f["file"] not in listed and (ROOT / "src" / f["file"]).exists()
           and (not module or f["module"] == module)]
    jb = [dict(cwd=str(lc.ROOT), src="src/" + f["file"], flags=fl, key_path=f["file"], tag=version, gcc_id=gcc_id) for f in arm]
    res, _hits = lc.run_jobs(jb, jobs, "%s arm files" % version)
    for f in arm:
        r = res[f["file"]]
        if not r["ok"]:
            failed.append(f["file"])
            continue
        for n, t, z in r["defs"]:
            if t in DATA_TYPES:
                out[n].append({"file": f["file"], "module": f["module"], "role": "pal", "arm": True, "size": z, "idx": None})
    if fallback:
        armset = {f["file"] for f in arm}
        members = [(m, f) for m, f, _s in ua.member_files(units, frags, version) if (ROOT / "src" / f).exists() and (not module or m == module) and f not in armset]
        fl = lc.game_flags(port, "GFZE01", lc.ROOT)
        jb = [dict(cwd=str(lc.ROOT), src="src/" + f, flags=fl, key_path="usa:" + f, tag="GFZE01", gcc_id=gcc_id) for m, f in members]
        res, _hits = lc.run_jobs(jb, jobs, "USA fallback members")
        for m, f in members:
            r = res["usa:" + f]
            if not r["ok"]:
                failed.append("usa:" + f)
                continue
            for n, t, z in r["defs"]:
                if t in DATA_TYPES:
                    out[n].append({"file": f, "module": m, "role": "fallback", "size": z, "idx": None})
    return out, failed, arm


def pick_definition(name, defs, own):
    """(definition the PAL link keeps, note): the `pick` of the ownership table's `defs` row, else the file that table's `owners` list for the name (a unit or
    fragment that lists it), else the single PAL definer (the smallest of several: it is the one that can be too small), else the USA member when no PAL file
    defines the name. `own` is the whole ownership table."""
    pal = [d for d in defs if d["role"] == "pal"]
    arms = [d for d in pal if d.get("arm")]
    row = own["defs"].get(name)
    if row and row.get("pick") is not None:
        hit = [d for d in pal if d["idx"] == row["pick"]]
        if hit:
            return hit[0], None
    for d in pal:
        o = own["owners"].get(d["module"], {}).get(name)
        if o and o[0] == d["idx"]:
            return d, None
    if arms and len(arms) == len(pal):
        return min(arms, key=lambda d: d["size"]), "arm file"
    if pal:
        return min(pal, key=lambda d: d["size"]), ("several" if len(pal) > 1 else None)
    return (defs[0], None) if defs else (None, None)


# --- users of a name ----------------------------------------------------------------------------------------------------------------------------------------

NUM = r"(0x[0-9A-Fa-f]+|\d+)"


def users_of(name, files_text, size, pieces=(), definers=()):
    """where PAL-compiled text reaches name+offset >= size or views it through an alias / cast: {"files", "past": [(file, offset, how)], "alias", "cast"}.
    `definers` = the files that define the name (their own `extern` before the definition is not a user); `pieces` = offsets at which the host defines a separate `[fn__]name__fzgx_offset_HEX` object: a use of that name is not a view past the end"""
    esc = re.escape(name)
    pat = re.compile(r"(?<![\w.])%s(?![\w])" % esc)
    off_pats = [
        (re.compile(r"(?<![\w])%s__fzgx_offset_([0-9A-Fa-f]+)\b" % esc), lambda m: int(m[1], 16), "__fzgx_offset"),
        (re.compile(r"(?<![\w])%s__fzgx_owner\s*\+\s*%s" % (esc, NUM)), lambda m: int(m[1], 0), "__fzgx_owner +"),
        (re.compile(r"\(\s*(?:u8|char|s8|void)\s*\*\s*\)\s*&?\s*%s\s*\+\s*%s" % (esc, NUM)), lambda m: int(m[1], 0), "(u8 *)x + off"),
        (re.compile(r"\(\s*\(\s*(?:u8|char|s8)\s*\*\s*\)\s*&?\s*%s\s*\)\s*\+\s*%s" % (esc, NUM)), lambda m: int(m[1], 0), "((u8 *)x) + off"),
        # `(*(T (*)[N])&x)`: a view type of N elements of a scalar type T, N * sizeof(T) bytes (often only an address cast: a promise, rank medium like a wider
        # `extern`); the last byte it can reach is N * sizeof(T) - 1
        (re.compile(r"\(\s*\*\s*\(\s*(%s)\s*\(\s*\*\s*\)\s*\[\s*%s\s*\]\s*\)\s*&?\s*%s(?![\w])" % ("|".join(SCALAR), NUM, esc)),
         lambda m: SCALAR[m[1]] * int(m[2], 0) - 1, "declared extent"),
    ]
    res = {"files": [], "past": [], "alias": False, "cast": False}
    # a name declared as a pointer (`extern u8 *x;`, `void *x;`) is read through its VALUE by `(u8 *)x + k`: the pointed-to table is not this object
    ptr_decl = re.compile(r"\*\s*%s\s*(?:=|;|\[)" % esc)
    is_ptr = any(name in t and ptr_decl.search(t) for _f, t in files_text)
    for f, text in files_text:
        if name not in text:
            continue
        if not pat.search(text) and (name + "__fzgx_") not in text:
            continue
        res["files"].append(f)
        if ("%s__fzgx_owner" % name) in text or ("FZGX_OWNER(%s)" % name) in text:
            res["alias"] = True
        if re.search(r"\(\s*[A-Za-z_][\w ]*\s*\*\s*\)\s*&?\s*%s(?![\w])" % esc, text):
            res["cast"] = True
        ht = host_text(text)
        used = any(re.search(r"(?<![\w.])%s(?![\w])" % esc, ln) and not ln.lstrip().startswith("extern") for ln in ht.splitlines())
        d = 0 if (f in definers or not used) else declared_extent(name, ht)
        if d > size:
            res["past"].append((f, d, "declared extent"))
        for rx, val, how in off_pats:
            if is_ptr and how.startswith(("(u8 *)", "((u8 *)")):
                continue
            for m in rx.finditer(text):
                o = val(m)
                if o >= size and not (how == "__fzgx_offset" and o in pieces):
                    res["past"].append((f, o, how))
    return res


SCALAR = {"u8": 1, "s8": 1, "char": 1, "u16": 2, "s16": 2, "u32": 4, "s32": 4, "f32": 4, "u64": 8, "s64": 8, "f64": 8}


def declared_extent(name, text):
    """the bytes an `extern T name[N];` declaration of a scalar type promises (host arms only), 0 when none: a declaration wider than the host definition
    lets every indexed access run past it"""
    best = 0
    for m in re.finditer(r"^\s*extern\s+(?:const\s+)?(%s)\s+%s\s*\[\s*(0x[0-9A-Fa-f]+|\d+)\s*\]\s*;" % ("|".join(SCALAR), re.escape(name)), text, re.M):
        best = max(best, SCALAR[m[1]] * int(m[2], 0))
    return best


def rank_of(basis, users, role="pal"):
    """high: a USA fallback member smaller than PAL's measured object (the M-168 shape by definition: USA-sized data under PAL code; the text scan cannot see
    typed member stores such as `gx->vpFarz`), or a PAL file's own object that a use reaches past by a constant offset (not a declaration: a wider `extern`
    is decl_audit's D-size and only makes a row medium); medium: a declaration / alias / cast view that could reach it; low: none. basis `next` and `shift`
    (an extent that may merge unnamed neighbours, or a mapping by neighbours) are never high alone."""
    if role == "fallback" and basis in ("dtk", "symbols", "alias"):
        return "high"
    real = [p for p in users["past"] if p[2] != "declared extent"]
    if real and basis not in ("next", "shift"):
        return "high"
    if users["past"] or users["alias"] or users["cast"]:
        return "medium"
    return "low"


# --- the alias half: `FZGX_OWNER(X)` views in PAL compile files -----------------------------------------------------------------------------------------------

ALIAS_DEF = re.compile(r"^[ \t]*#[ \t]*define[ \t]+(\w+)[ \t]+(\(.*__fzgx_owner.*\))[ \t]*$", re.M)
# `(*(CAST)(OWNER__fzgx_owner + OFF))`, `((CAST)(OWNER__fzgx_owner + OFF))`, `(*(CAST)OWNER__fzgx_owner)`: the cast is the longest prefix after which the owner follows
ALIAS_OFF = re.compile(r"^\(\s*(\*?)\s*\((?P<cast>.+?)\)\s*\(\s*(?P<o>\w+)__fzgx_owner\s*\+\s*(?P<off>.+?)\)\s*\)$", re.S)
ALIAS_ZERO = re.compile(r"^\(\s*(\*?)\s*\((?P<cast>.+?)\)\s*(?P<o>\w+)__fzgx_owner\s*\)$", re.S)
REBASED = re.compile(r"^[ \t]*#[ \t]*define[ \t]+(\w+)__fzgx_owner\b", re.M)


def alias_views(text):
    """([(macro, owner, offset expression, cast type, deref)], [unparsed macro names]) of the owner-view macros of a text:
    `#define M (*(T)(X__fzgx_owner + OFF))`, the pointer form `((T)(X__fzgx_owner + OFF))` and the zero-offset form `(*(T)X__fzgx_owner)`"""
    out, bad = [], []
    for m in ALIAS_DEF.finditer(text):
        b = ALIAS_OFF.match(m[2]) or ALIAS_ZERO.match(m[2])
        if not b:
            bad.append(m[1])
            continue
        out.append((m[1], b["o"], (b.groupdict().get("off") or "0").strip(), b["cast"].strip(), bool(b[1])))
    return out, bad


def probe_sizes(views, text, flags, cwd, tmp):
    """{index: (offset, sizeof *(T)0)} of each view by appending `const unsigned long fzgx_pe[] = {OFF, sizeof(...), ...}` (one pair per line) to the file's text
    and reading the assembly GCC writes; a view whose type or offset is not valid at file scope is dropped by its error line and the compile repeated (None)."""
    live = list(range(len(views)))
    res = {i: None for i in range(len(views))}
    p = Path(tmp) / "probe.c"
    for _ in range(6):
        if not live:
            break
        head = text.rstrip("\n") + "\n/* palextent probe */\nconst unsigned long fzgx_pe[] = {\n"
        first = len(head.splitlines()) + 1
        p.write_text(head + "".join("(unsigned long)(%s), sizeof(*(%s)0),\n" % (views[i][2], views[i][3]) for i in live) + "};\n")
        r = subprocess.run("%sgcc %s -S -o %s/probe.s %s" % (DEVKIT, flags, tmp, p), shell=True, cwd=cwd, capture_output=True, text=True)
        if r.returncode == 0:
            asm = (Path(tmp) / "probe.s").read_text()
            xs = [int(x, 0) for x in re.findall(r"\.xword\s+(\S+)", asm.split("fzgx_pe:", 1)[1].split(".size", 1)[0])]
            if len(xs) == 2 * len(live):
                res.update({i: (xs[2 * k], xs[2 * k + 1]) for k, i in enumerate(live)})
            return res
        bad = {int(m[1]) - first for m in re.finditer(r"probe\.c:(\d+):\d+: error", r.stderr)}
        keep = [i for k, i in enumerate(live) if k not in bad]
        if keep == live:
            break
        live = keep
    return res


# --- the retail-layout half: the definition the PAL link keeps, measured as PowerPC 32-bit code lays it out ----------------------------------------------------

PPC_EVIDENCE = ("dtk", "symbols", "alias")   # extents that are PAL's own object size (`next` / `shift` may merge neighbours: never high alone)


def ppc_flags(version, port):
    """clang flags of the 32-bit retail layout (the port's probe32 without -fsyntax-only), the version's defines and the decomp's include directories"""
    import portflags
    f = [a for a in portflags.probe32() if a != "-fsyntax-only"] + portflags.version_defines(version, declspec=False)
    f += ["-I", "include", "-I", "build/%s/include" % version]
    if port and (Path(port) / "build/probe/include").is_dir():
        f += ["-I", str(Path(port) / "build/probe/include")]
    return f


def ppc_sizes(names, text, flags, src_dir, tmp):
    """{name: sizeof(name) in the PowerPC 32-bit parse of `text`, or None}: one probe array appended to the file's text (`src_dir` = the directory of the file, for its
    quoted includes) and read back from the assembly clang writes; a name that is not an object of the file at that point is dropped by its error line and the
    compile repeated, a file that does not compile gives None for every name."""
    live = list(range(len(names)))
    res = {n: None for n in names}
    p = Path(tmp) / "probe.c"
    for _ in range(6):
        if not live:
            break
        head = text.rstrip("\n") + "\n/* palextent ppc probe */\nconst unsigned int fzgx_pp[] = {\n"
        first = len(head.splitlines()) + 1
        p.write_text(head + "".join("sizeof(%s),\n" % names[i] for i in live) + "};\n")
        r = subprocess.run(["clang", "-S", "-o", "%s/probe.s" % tmp, *flags, "-I", str(src_dir), str(p)], cwd=ROOT, capture_output=True, text=True)
        if r.returncode == 0:
            asm = (Path(tmp) / "probe.s").read_text()
            xs = [int(x, 0) for x in re.findall(r"\.long\s+(\S+)", asm.split("fzgx_pp:", 1)[1].split(".size", 1)[0])]
            if len(xs) == len(live):
                res.update({names[i]: xs[k] for k, i in enumerate(live)})
            return res
        bad = {int(m[1]) - first for m in re.finditer(r"probe\.c:(\d+):\d+: error", r.stderr)}
        keep = [i for k, i in enumerate(live) if k not in bad]
        if keep == live:
            break
        live = keep
    return res


def usa_extent(usa_table, name, module):
    """USA's extent of `name` in `module`, measured the way PAL's is (the distance to the next symbol of that section: PAL's symbols.txt has no sizes, and USA's
    `size:` leaves out the alignment padding that PAL's distance includes); None when the name is not in USA's symbols.txt"""
    for m, sec, addr, size in usa_table.by_name.get(name, ()):
        if m == module:
            nxt = usa_table.next_after(m, sec, addr)
            return nxt - addr if nxt else size
    return None


def object_ident(text, name):
    """the C identifier the symbol `name` is defined under: `T ident __asm__("name")` names it (a retail name that is a macro over a member of that object would
    measure the member, not the object); `name` itself otherwise"""
    m = re.search(r'\b(\w+)\s*(?:\[[^\]]*\]\s*)*(?:__attribute__\s*\(\(.*?\)\)\s*)?__asm__\s*\(\s*"%s"\s*\)' % re.escape(name), text)
    return m[1] if m else name


def usa_tail(usa_table, name, module, lo, hi):
    """(names, tiles): the USA symbols of `name`'s section that start in [name + lo, name + hi), and whether they tile that window, i.e. the first starts within the
    alignment of `lo` and the USA symbol after the last starts exactly at name + hi. These are the small objects a PAL object longer than the definition has
    swallowed when PAL's symbols.txt leaves them out (the dtk object of the previous symbol runs over them); one USA object that goes past the window (M-167: the
    next table of the title module) does not tile it."""
    for m, sec, addr, _size in usa_table.by_name.get(name, ()):
        if m == module:
            hit = sorted((a, n) for n, v in usa_table.by_name.items() for mm, s, a, _z in v if mm == module and s == sec and addr + lo <= a < addr + hi and n != name)
            if not hit:
                return [], False
            return [n for _a, n in hit], hit[0][0] - addr - lo < 4 and usa_table.next_after(module, sec, hit[-1][0]) == addr + hi
    return [], False


def retail_layout_rows(rows, pieces, version, port, jobs, usa_table=None, pal_table=None, defs=None):
    """({row of kind retail-smaller}, [files that do not compile for PowerPC]): a PAL definition that is wider on the host only because of LP64 pointers (a host-larger
    row) can still be too SHORT in retail's own layout: the file declares the USA record count (M-167: 12 scene records of 16 bytes where PAL's object has 13, host
    0x1E0 against retail 0x12C, so the host-larger test passed). The retail-layout size is compared with PAL's extent. `high` only when USA's symbols.txt gives the
    same name another extent than PAL's, measured the same way (the layout is USA's and PAL's object is another size: M-167), and the extra bytes are not small USA objects
    that PAL's symbols.txt leaves out and the host defines on their own (`merged`); a definition that is just as short against
    USA's own extent is alignment padding or a trailing word that both versions have (medium: not a PAL difference)."""
    import concurrent.futures
    flags = ppc_flags(version, port)
    cand = collections.defaultdict(list)
    for r in rows:
        if r["kind"] == "host-larger" and r["role"] == "pal" and not pieces.get(r["name"]):
            cand[r["file"]].append(r)

    def one(item):
        f, rs = item
        text = (ROOT / "src" / f).read_text(errors="replace")
        idents = {r["name"]: object_ident(text, r["name"]) for r in rs}
        with tempfile.TemporaryDirectory() as tmp:
            got = ppc_sizes(sorted(set(idents.values())), text, flags, (ROOT / "src" / f).parent, tmp)
        return f, {n: got.get(i) for n, i in idents.items()}
    out, failed = [], []
    with concurrent.futures.ThreadPoolExecutor(max(1, jobs)) as ex:
        for f, sizes in ex.map(one, sorted(cand.items())):
            if all(v is None for v in sizes.values()):
                failed.append(f)
            for r in cand[f]:
                r["ppc"] = sizes.get(r["name"])
                if r["ppc"] is not None and r["ppc"] < r["retail"]:
                    usa = usa_extent(usa_table, r["name"], r["module"]) if usa_table else None
                    tail, tiles = usa_tail(usa_table, r["name"], r["module"], r["ppc"], r["retail"]) if usa_table else ([], False)
                    # merged: the USA objects that start in the extra bytes tile them exactly, PAL's symbols.txt names none of them and the host defines each as an object of its own
                    merged = tiles and r["pal_name"] == r["name"] and all(n not in pal_table.by_name and defs and n in defs for n in tail)
                    out.append(dict(r, kind="retail-smaller", usa=usa, tail=tail, merged=merged, triage=None, users=[], users_n=0, past=[], alias=False, cast=False,
                                    rank="high" if r["basis"] in PPC_EVIDENCE and usa is not None and usa != r["retail"] and not merged else "medium"))
    return out, failed


COND = re.compile(r"^\s*#\s*(ifdef|ifndef|if|elif|else|endif)\b\s*(.*)$")
DEFINED = re.compile(r"defined\s*\(\s*(\w+)\s*\)|defined\s+(\w+)")


def eval_cond(arg, defined):
    """True / False for a condition made only of `defined(X)`, `!`, `&&`, `||` and parentheses (X in `defined` is true), None for anything else"""
    expr = DEFINED.sub(lambda m: " True " if (m[1] or m[2]) in defined else " False ", arg)
    if re.search(r"[A-Za-z_]\w*", re.sub(r"\b(True|False)\b", "", expr)):
        return None
    expr = expr.replace("&&", " and ").replace("||", " or ")
    expr = re.sub(r"!\s*(?!=)", " not ", expr)
    try:
        return bool(eval(expr, {"__builtins__": {}}, {}))
    except Exception:
        return None


def host_text(text, version="GFZP01"):
    """the text the host (GCC, the port's defines of `version`, no __MWERKS__) compiles, by the conditions that name only `defined(...)` of __MWERKS__ /
    VERSION_* / __SWITCH__: the arms it does not take are blanked (their lines stay, so line numbers are unchanged); a condition that tests anything else keeps
    both arms"""
    defined = {"VERSION_" + version, "__SWITCH__"}
    out, stack = [], []   # stack of [state, taking]: state 'known' (taking is the current arm's truth) or 'x' (kept whole)
    for ln in text.splitlines():
        m = COND.match(ln)
        if m:
            d, arg = m[1], m[2].split("//")[0].split("/*")[0].strip()
            if d in ("ifdef", "ifndef", "if"):
                v = {"ifdef": lambda: arg in defined, "ifndef": lambda: arg not in defined, "if": lambda: eval_cond(arg, defined)}[d]()
                stack.append(["x", True] if v is None else ["known", v, v])
            elif d == "else" and stack:
                if stack[-1][0] == "known":
                    stack[-1][1] = not stack[-1][2]
            elif d == "elif" and stack:
                stack[-1] = ["x", True]
            elif d == "endif" and stack:
                stack.pop()
            out.append("")
            continue
        out.append(ln if all(a[1] for a in stack) else "")
    return "\n".join(out)


SINK = re.compile(r"\*\s*\(\s*(?:u8|unsigned char)\s*\*\s*\)\s*&\s*(\w+)\s*;")
PRIMER_ADDR = re.compile(r"^\s*\w+\s*=\s*&\s*(\w+)\s*;\s*(?:/\*.*\*/)?\s*$")
FUNC_HEAD = re.compile(r"^(?:static\s+)?(?:inline\s+)?\w[\w\s\*]*\b(\w+)\s*\([^;{]*\)\s*\{?\s*$")


def use_extent(macro, off, size, text):
    """the end (offset + bytes) that the USES of an owner-view macro reach: 0 when the macro is only used by an unused layout primer (`p = &M;` in a
    function named *primer* or in the `.fzgxpool` section: an address, never dereferenced), off + 1 for the keep-alive sink (`s = *(u8 *)&M;`: one byte), off + size otherwise; None if unused"""
    token = re.compile(r"(?<![\w])%s(?![\w])" % re.escape(macro))
    lines = text.splitlines()
    end, used, func, in_pool = None, False, "", False
    for ln in lines:
        pm = re.match(r'\s*#\s*pragma\s+section\s+code_type\s+"([^"]*)"', ln)
        if pm:
            in_pool = pm[1] == ".fzgxpool"
        h = FUNC_HEAD.match(ln)
        if h and not ln.startswith(("#", " ", "\t")):
            func = h[1]
        if not token.search(ln) or re.match(r"\s*#\s*define\s+%s\b" % re.escape(macro), ln):
            continue
        used = True
        m = PRIMER_ADDR.match(ln)
        if m and m[1] == macro and ("primer" in func or in_pool):
            contrib = 0
        elif SINK.search(ln) and SINK.search(ln)[1] == macro:
            contrib = off + 1
        else:
            contrib = off + size
        end = contrib if end is None else max(end, contrib)
    return end if used else None


INCLUDE = re.compile(r'^\s*#\s*include\s+"([^"]+)"', re.M)


def alias_rows(files, defs_by_name, own, table, dtk, known, shift, flags, version, jobs, usa_table=None):
    """one row per (file, owner): the furthest view end against the host size the PAL link keeps and the retail extent"""
    import concurrent.futures

    def one(f):
        text = (ROOT / "src" / f["file"]).read_text(errors="replace")
        # a view macro of a directly included project header counts for the file (the file's own macros are the rest)
        hdr = ""
        for inc in INCLUDE.findall(text):
            h = ROOT / "include" / inc
            if h.exists() and "__fzgx_owner" in h.read_text(errors="replace"):
                hdr += h.read_text(errors="replace") + "\n"
        parsed = host_text(text)   # the views are parsed from the host arms, the probe compiles the file as it is
        views, bad = alias_views(hdr + parsed) if ("__fzgx_owner" in parsed or hdr) else ([], [])
        rebased = {m[1] for m in REBASED.finditer(hdr + parsed)}
        if not views:
            return f, views, bad, rebased, {}
        with tempfile.TemporaryDirectory() as tmp:
            fl = "%s -I include -I src -I build/%s/include -I %s" % (flags, version, (ROOT / "src" / f["file"]).parent)
            return f, views, bad, rebased, probe_sizes(views, text, fl, ROOT, tmp)
    rows, unparsed = [], collections.Counter()
    with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
        for f, views, bad, rebased, sizes in ex.map(one, files):
            unparsed[f["file"]] += len(bad)
            per = {}
            fulltext = host_text((ROOT / "src" / f["file"]).read_text(errors="replace"))
            for i, (macro, owner, offexpr, ty, deref) in enumerate(views):
                z = sizes.get(i)
                off, size = z if z else (0, 0)
                end = use_extent(macro, off, size, fulltext) if owner not in rebased else None
                if end is None:
                    # a view macro nobody uses (or a rebased owner) reaches nothing; the define line is not a use
                    if owner not in rebased and not re.search(r"#\s*define\s+%s\b" % re.escape(macro), fulltext):
                        end = off + size   # defined by an included header: its use is in the file or a header
                    else:
                        continue
                e = per.setdefault(owner, {"end": 0, "off": 0, "n": 0, "unsized": 0, "macro": macro, "type": ty})
                e["n"] += 1
                e["unsized"] += z is None
                if end > e["end"] or (end == e["end"] and off > e["off"]):
                    e["end"], e["off"], e["macro"], e["type"] = end, off, macro, ty
            for owner, e in per.items():
                d, _note = pick_definition(owner, defs_by_name.get(owner, []), own)
                host = d["size"] if d else None
                ret = retail_extent(owner, f["module"], table, dtk, known, shift)
                usa = next((x[3] for x in (usa_table.by_name.get(owner) or []) if x[0] == f["module"] and x[3]), None) if usa_table else None
                rows.append({"file": f["file"], "module": f["module"], "fragment": bool(f.get("fragment")), "owner": owner, "usa_size": usa, "views": e["n"], "unsized": e["unsized"], "end": e["end"], "last_off": e["off"],
                             "last_view": e["macro"], "last_type": e["type"], "host": host, "host_file": d["file"] if d else None,
                             "host_role": d["role"] if d else None, "retail": ret["size"] if ret else None, "retail_basis": ret["basis"] if ret else None})
    return rows, sum(unparsed.values())


def alias_kind(r):
    """alias-past when the furthest view ends beyond the host object, alias-retail when only beyond PAL's, None otherwise"""
    if r["host"] is not None and r["end"] > r["host"]:
        return "alias-past"
    if r["retail"] is not None and r["end"] > r["retail"]:
        return "alias-retail"
    return None

# --- casts: the width of the views a PAL file puts over a name ---------------------------------------------------------------------------------------------------

def cast_types(name, text):
    """the types T of `(T *)name` / `(T *)&name` / `(*(T *)&name)` in the host arms of `text` (a view of sizeof(T) bytes at the start of the object)"""
    rx = re.compile(r"\(\s*((?:struct\s+|union\s+)?[A-Za-z_][\w ]*?)\s*\*\s*\)\s*&?\s*%s(?![\w])" % re.escape(name))
    return {m[1].strip() for m in rx.finditer(host_text(text))}


def cast_sizes(wanted, flags, version, jobs):
    """{(file, type): sizeof(type) | None} for `wanted` = {file: {type}}: each file is compiled once with a probe table appended (`probe_sizes`), so a type that
    the file itself defines (a struct, a typedef) is measured as the file sees it"""
    import concurrent.futures

    def one(f):
        text = (ROOT / "src" / f).read_text(errors="replace")
        types = sorted(wanted[f])
        views = [("m", "o", "0", t + " *", True) for t in types]
        with tempfile.TemporaryDirectory() as tmp:
            fl = "%s -I include -I src -I build/%s/include -I %s" % (flags, version, (ROOT / "src" / f).parent)
            sz = probe_sizes(views, text, fl, ROOT, tmp)
        return f, {t: (sz[i][1] if sz.get(i) else None) for i, t in enumerate(types)}
    out = {}
    with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
        for f, r in ex.map(one, sorted(wanted)):
            out.update({(f, t): z for t, z in r.items()})
    return out


# --- rules: the verdict of a medium / low host-smaller row, computed ------------------------------------------------------------------------------------------

RULE_KINDS = ("padding", "split-extent", "same-as-usa", "usa-merge")
NAME_SPACE = re.compile(r"^lbl_(\d+)_([a-z0-9]+)_([0-9A-F]+)$")   # a REL object named by its USA module offset
DOL_NAME = re.compile(r"^lbl_(8[0-9A-F]{7})$")                     # a DOL object named by its USA address


def name_space(name):
    """((module number, section token), offset in USA's name space) of `lbl_<N>_<sec>_<HEX>` / `lbl_8XXXXXXX`, else None"""
    m = NAME_SPACE.match(name)
    if m:
        return (m[1], m[2]), int(m[3], 16)
    m = DOL_NAME.match(name)
    return (("dol", ""), int(m[1], 16)) if m else None


class Neighbours:
    """the host-defined names of one name space ordered by offset: the objects that can continue another object's retail extent"""

    def __init__(self, sizes):
        self.by_key = collections.defaultdict(list)
        for n, z in sizes.items():
            p = name_space(n)
            if p:
                self.by_key[p[0]].append((p[1], n, z))
        for v in self.by_key.values():
            v.sort()

    def inside(self, key, lo, hi):
        v = self.by_key.get(key, [])
        i = bisect.bisect_left(v, (lo, "", 0))
        out = []
        while i < len(v) and v[i][0] < hi:
            out.append(v[i])
            i += 1
        return out


def gap_ok(addr, size):
    """a hole of `size` bytes that ends at `addr` (PAL address of the next object): alignment padding when it is below 8 or below the alignment (32 at most)
    of the object after it"""
    low = (addr & -addr) if addr else 32
    return size < max(8, min(32, low))


def usa_entry(usa, name, module):
    """(address, own size or None, distance to the next USA symbol or None, section) of the USA symbol of that name in `module`, else None"""
    c = [x for x in usa.by_name.get(name, []) if x[0] == module]
    if len(c) != 1:
        return None
    _m, sec, addr, sz = c[0]
    nxt = usa.next_after(module, sec, addr)
    return addr, sz, (nxt - addr if nxt is not None else None), sec


def judge(row, nbrs, usa, enabled):
    """{"rule", "why"} when one of the enabled rule kinds proves the tail [host, retail) of a medium / low host-smaller row unreachable, else None.
    Needs: no PAL file reaches the name past its host size by a constant offset or a wider declaration (`past` empty), no owner view (`alias`) and no cast
    view `(T *)name` whose sizeof(T) exceeds the host size or cannot be measured (`cast_wide` empty).
    padding       retail is the host size rounded up to 2, 4 or 8 and the difference is below that alignment: the tail is alignment padding.
    split-extent  every byte of the tail is another host-defined name of the same USA name space (the retail object spans several host objects) or a hole
                  of alignment padding (`gap_ok`): code reaches those bytes by their own names.
    same-as-usa   USA's object of that name has the same extent (its `size:` or its distance to the next symbol) and the host covers USA's own size: PAL did not
                  grow or merge it, the rest of the extent is padding or other USA objects. A host below USA's own size stays open (a hand verdict).
    usa-merge     the host covers USA's own `size:` of the name and USA has a symbol at name + retail: the PAL object spans whole USA objects that
                  PAL's symbols.txt does not name."""
    if row["past"] or row["alias"] or row.get("cast_wide"):
        return None
    H, R = max(row["host"], row.get("host_pieces_end") or 0), row["retail"]
    if "padding" in enabled:
        for a in (2, 4, 8):
            if R == -(-H // a) * a and R - H < a:
                return {"rule": "padding", "why": "retail 0x%X is the host size 0x%X rounded up to %d: the 0x%X tail byte(s) are alignment padding of the retail object" % (R, H, a, R - H)}
    p = name_space(row["name"])
    if "split-extent" in enabled and p and row["pal_addr"] is not None:
        key, off = p
        delta, cur, names, ok = row["pal_addr"] - off, off + H, [], True
        for o, n, z in nbrs.inside(key, off + H, off + R):
            if o > cur and not gap_ok(o + delta, o - cur):
                ok = False
                break
            names.append("%s+0x%X" % (n, o - off))
            cur = max(cur, o + z)
        if ok and cur < off + R and not gap_ok(off + R + delta, off + R - cur):
            ok = False
        if ok and names:
            return {"rule": "split-extent", "why": "the tail 0x%X..0x%X of the retail object is covered by %d other host definitions of the same name space (%s%s) and alignment holes below 8 bytes or the next object's alignment: PAL code reaches those bytes by their own names" % (
                H, R, len(names), ", ".join(names[:6]), ", ..." if len(names) > 6 else "")}
    u = usa_entry(usa, row["name"], row["module"]) if usa else None
    if u:
        addr, size, nxt, sec = u
        if "same-as-usa" in enabled and R in (size, nxt) and (not size or H >= size):
            return {"rule": "same-as-usa", "why": "USA's object of the same name has the same extent 0x%X (size %s, distance to the next symbol %s) and the host covers USA's own size: PAL's object is not larger than USA's, the rest of the extent is padding or other USA objects" % (
                R, "0x%X" % size if size else "?", "0x%X" % nxt if nxt else "?")}
        if "usa-merge" in enabled and size and size <= H and (addr + R) in {a for a in usa.addrs[(row["module"], sec)] if addr < a <= addr + R}:
            return {"rule": "usa-merge", "why": "PAL's object spans 0x%X bytes = USA's object of that name (0x%X, covered by the host's 0x%X) plus the USA symbols up to %s: whole USA objects that PAL's symbols.txt does not name" % (
                R, size, H, "0x%X" % (addr + R))}
    return None




# --- triage and report ------------------------------------------------------------------------------------------------------------------------------------------

def load_known():
    k = json.loads(KNOWN.read_text()) if KNOWN.exists() else {}
    k.setdefault("aliases", {})
    k.setdefault("triage", [])
    k.setdefault("rules", [])
    return k


def triage_of(known, row):
    for t in known["triage"]:
        if t["file"] == row["file"] and t["fn"] == row["name"] and t["key"] == row["kind"]:
            return t
    return None


def find_pal_build(root, version):
    """build/<version> holding the dtk objects (`obj/`): the tree's own, else the checkout a work copy was made from (its `orig` link points into it; read only). None if neither."""
    own = Path(root) / "build" / version
    if (own / "obj").is_dir():
        return own
    try:
        main = (Path(root) / "orig").resolve().parent
    except OSError:
        return None
    if main != Path(root).resolve() and (main / "build" / version / "obj").is_dir():
        return main / "build" / version
    return None


def row_key(r):
    return "%s|%s|%s" % (r["file"], r["name"], r["kind"])


def run(a):
    own = json.loads((ROOT / a.ownership).read_text())
    known = load_known()
    table = PalTable(a.version)
    dtk = DtkObjects(a.pal_build) if a.pal_build else None
    if dtk is None or dtk.objects("main") is None:
        print("palextent_audit: no dtk objects under --pal-build %s: the retail extent falls back to symbols.txt (`next` basis only)" % a.pal_build, file=sys.stderr)
    defs, failed, arm = host_definitions(a.version, own, a.jobs, fallback=not a.no_fallback, module=a.module)
    pal_files = [f for f in own["files"] if f["kind"] != "asm" and (ROOT / "src" / f["file"]).exists() and (not a.module or f["module"] == a.module)] + arm
    counts = collections.Counter()
    rows = []
    shift = Shift()
    pieces = piece_index(defs)
    host_sizes = {}
    for name in sorted(defs):
        d, note = pick_definition(name, defs[name], own)
        host_sizes[name] = d["size"]
        ret = retail_extent(name, d["module"], table, dtk, known, shift)
        host = d["size"]
        cut = pieces.get(name, {})
        # the retail object cut into separate host objects: the pieces cover it up to the end of the last one
        end = max([off + pick_definition(pn, defs[pn], own)[0]["size"] for off, pn in cut.items()] + [0])
        eff = max(host, end)
        kind = classify(eff, ret["size"] if ret else None)
        counts[(d["role"], kind)] += 1
        if kind == "unknown":
            counts[("unknown", "%s/%s" % (d["role"], "usa-symbol" if name in shift.usa else "no-symbol"))] += 1
        if kind in ("host-smaller", "host-larger"):
            rows.append({"file": d["file"], "name": name, "kind": kind, "role": d["role"], "module": d["module"], "host": host, "host_pieces_end": end or None,
                         "retail": ret["size"], "basis": ret["basis"], "pal_name": ret["pal_name"], "pal_addr": ret["addr"], "note": note})
    smaller = [r for r in rows if r["kind"] == "host-smaller"]
    texts = [(f["file"], (ROOT / "src" / f["file"]).read_text(errors="replace")) for f in pal_files]
    text_of = dict(texts)
    texts += [(str(p.relative_to(ROOT)), p.read_text(errors="replace")) for p in sorted((ROOT / "include").rglob("*.h"))]
    for r in smaller:
        u = users_of(r["name"], texts, max(r["host"], r["host_pieces_end"] or 0), pieces.get(r["name"], {}), {d["file"] for d in defs[r["name"]]})
        r["rank"] = rank_of(r["basis"], u, r["role"])
        r["users"] = u["files"][:8]
        r["_files"] = u["files"]
        r["users_n"] = len(u["files"])
        r["past"] = [list(x) for x in u["past"][:4]]
        r["alias"], r["cast"] = u["alias"], u["cast"]
    flags = subprocess.run([sys.executable, str(HERE / "portflags.py"), "--shell", "--version", a.version], capture_output=True, text=True, check=True).stdout.strip()
    pal_set = {f["file"] for f in pal_files}
    wanted, per_row = collections.defaultdict(set), {}
    for r in smaller:
        if r["cast"] and r["rank"] != "high":
            per_row[id(r)] = []
            for f in r["_files"]:
                if f in pal_set:
                    ts = cast_types(r["name"], text_of[f])
                    wanted[f] |= ts
                    per_row[id(r)] += [(f, t) for t in ts]
    sizes = cast_sizes(wanted, flags, a.version, a.jobs) if wanted else {}
    for r in smaller:
        host_eff = max(r["host"], r["host_pieces_end"] or 0)
        wide = [(f, t, sizes.get((f, t))) for f, t in per_row.get(id(r), []) if sizes.get((f, t)) is None or sizes[(f, t)] > host_eff]
        r["cast_wide"] = wide
        del r["_files"]
    nbrs, usa_table = Neighbours(host_sizes), PalTable("GFZE01")
    enabled = {x["kind"] for x in known["rules"]}
    if not a.no_ppc:
        import linkcheck as lc
        short, ppc_failed = retail_layout_rows(rows, pieces, a.version, lc.port_dir(None), a.jobs, PalTable("GFZE01"), table, defs)
        rows += short
        failed += ["ppc32:" + f for f in ppc_failed]
        counts[("pal", "retail-smaller")] += len(short)
    for r in rows:
        r["triage"] = triage_of(known, r)
        if r["triage"] is None and r["kind"] == "host-smaller" and r["rank"] != "high":
            j = judge(r, nbrs, usa_table, enabled)
            if j:
                r["triage"] = {"verdict": "harmless", "rule": j["rule"], "why": j["why"]}
    alias = []
    if not a.no_aliases:
        files = [f for f in pal_files if f["kind"] != "data"]
        alias, unparsed = alias_rows(files, defs, own, table, dtk, known, shift, flags, a.version, a.jobs, PalTable("GFZE01"))
        counts[("alias", "unparsed macros")] = unparsed
        for r in alias:
            r["kind"] = alias_kind(r)
            r["name"] = r["owner"]
            r["triage"] = triage_of(known, r) if r["kind"] else None
    return rows, alias, counts, failed


def fragment_table(alias):
    """per compile file that carries owner views: [(file, fragment, owners, past host, past USA size, past PAL retail extent)]"""
    per = collections.OrderedDict()
    for r in sorted(alias, key=lambda r: r["file"]):
        e = per.setdefault(r["file"], {"fragment": r["fragment"], "owners": 0, "past_host": 0, "past_usa": 0, "past_retail": 0})
        e["owners"] += 1
        e["past_host"] += r["host"] is not None and r["end"] > r["host"]
        e["past_usa"] += r["usa_size"] is not None and r["end"] > r["usa_size"]
        e["past_retail"] += r["retail"] is not None and r["end"] > r["retail"]
    return per


def report(a, rows, alias, counts, failed):
    show = lambda r: a.all or r["kind"] == "host-smaller" and r.get("rank") in ("high",) or r["kind"] in ("alias-past",)
    open_rows, open_low = [], []
    print("palextent_audit %s: %s" % (a.version, ", ".join("%s/%s %d" % (k[0], k[1], v) for k, v in sorted(counts.items()) if k[0] != "unknown")))
    print("  unknown retail extent (no PAL line of that name and no shifted PAL object): %s" % ", ".join("%s %d" % (k[1], v) for k, v in sorted(counts.items()) if k[0] == "unknown"))
    for r in sorted((x for x in rows if x["kind"] == "host-smaller"), key=lambda r: ({"high": 0, "medium": 1, "low": 2}[r["rank"]], r["file"], r["name"])):
        isopen = r["rank"] == "high" and not r["triage"]
        if isopen:
            open_rows.append(r)
        elif not r["triage"]:
            open_low.append(r)   # medium / low: never an exit status, always counted and printed
        if a.all or r["rank"] == "high" or not r["triage"]:   # an open medium / low row is tagged `open` (lower case): `^OPEN ` stays the exit-1 rows
            print("%s %-6s %-8s %-30s host 0x%X%s < retail 0x%X (%s %s)  %s  users %d%s" % (
                "ok  " if r["triage"] else ("OPEN" if isopen else "open"), r["rank"], r["role"], r["name"], r["host"],
                (" (+pieces to 0x%X)" % r["host_pieces_end"]) if r["host_pieces_end"] else "", r["retail"], r["basis"], r["pal_name"] or "@%X" % r["pal_addr"], r["file"],
                r["users_n"], ("  past: " + ", ".join("%s+0x%X (%s)" % (f.split("/")[-1], o, h) for f, o, h in r["past"][:2])) if r["past"] else "")
              + ("  cast wider than the host: " + ", ".join("%s in %s = %s" % (t, f.split("/")[-1], "0x%X" % z if z else "unmeasured") for f, t, z in r["cast_wide"][:2]) if r.get("cast_wide") else ""))
    for r in sorted((x for x in rows if x["kind"] == "retail-smaller"), key=lambda r: ({"high": 0, "medium": 1}[r["rank"]], r["file"], r["name"])):
        isopen = r["rank"] == "high" and not r["triage"]
        if isopen:
            open_rows.append(r)
        if a.all or r["rank"] == "high":
            print("%s %-6s %-8s %-30s retail layout 0x%X < retail 0x%X (host 0x%X, %s %s, USA %s%s)  %s" % (
                "OPEN" if isopen else ("ok  " if r["triage"] else "    "), r["rank"], "retail-smaller", r["name"], r["ppc"], r["retail"], r["host"], r["basis"],
                r["pal_name"] or "@%X" % r["pal_addr"], "0x%X" % r["usa"] if r.get("usa") is not None else "?", ", merged " + ",".join(r["tail"][:3]) if r.get("merged") else "", r["file"]))
    for r in sorted((x for x in alias if x["kind"]), key=lambda r: (r["kind"], r["file"], r["owner"])):
        isopen = r["kind"] == "alias-past" and not r["triage"]
        if isopen:
            open_rows.append(r)
        if a.all or r["kind"] == "alias-past":
            print("%s %-12s %-34s view end 0x%X (%s+0x%X, %s) against host %s (%s) retail %s  %s" % (
                "OPEN" if isopen else ("ok  " if r["triage"] else "    "), r["kind"], r["owner"], r["end"], r["last_view"], r["last_off"], r["last_type"],
                "0x%X" % r["host"] if r["host"] is not None else "?", r["host_role"], "0x%X" % r["retail"] if r["retail"] is not None else "?", r["file"]))
    if alias:
        frag = fragment_table(alias)
        fr = {k: v for k, v in frag.items() if v["fragment"]}
        print("  owner views: %d compile files, %d of them PAL fragments (%d owner rows; past the host object %d, past USA's size %d, past PAL's extent %d)" % (
            len(frag), len(fr), sum(v["owners"] for v in fr.values()), sum(v["past_host"] for v in fr.values()), sum(v["past_usa"] for v in fr.values()),
            sum(v["past_retail"] for v in fr.values())))
        if a.all:
            for k, v in fr.items():
                print("    %-58s owners %3d  past host %2d  past USA %2d  past PAL %2d" % (k, v["owners"], v["past_host"], v["past_usa"], v["past_retail"]))
    for f in failed:
        print("does not compile: " + f)
    print("palextent_audit: %d host-smaller (%d high, %d medium, %d low), %d host-larger (%d retail-smaller); %d alias file-owner pairs, %d alias-past, %d alias-retail; %d open; %d not compiled" % (
        sum(1 for r in rows if r["kind"] == "host-smaller"), *(sum(1 for r in rows if r.get("rank") == k and r["kind"] == "host-smaller") for k in ("high", "medium", "low")),
        sum(1 for r in rows if r["kind"] == "host-larger"), sum(1 for r in rows if r["kind"] == "retail-smaller"), len(alias), sum(1 for r in alias if r["kind"] == "alias-past"),
        sum(1 for r in alias if r["kind"] == "alias-retail"), len(open_rows), len(failed)))
    by_rule = collections.Counter(r["triage"].get("rule") for r in rows if r["kind"] == "host-smaller" and r["triage"] and r["triage"].get("rule"))
    print("palextent_audit: %d open of any severity (%d high / alias-past, %d medium / low); triaged by rule: %s" % (
        len(open_rows) + len(open_low), len(open_rows), len(open_low), ", ".join("%s %d" % kv for kv in sorted(by_rule.items())) or "none"))
    return open_rows


# --- selftest -----------------------------------------------------------------------------------------------------------------------------------------------------

def selftest():
    bad = []

    def check(label, got, want):
        if got != want:
            bad.append("%s: got %r, want %r" % (label, got, want))

    # classification and the extent order, on synthetic tables
    check("smaller", classify(0x500, 0x5B0), "host-smaller")
    check("equal", classify(0x5B0, 0x5B0), "equal")
    check("larger", classify(0x5B8, 0x5B0), "host-larger")
    check("unknown", classify(0x500, None), "unknown")
    with tempfile.TemporaryDirectory() as tmp:
        root = Path(tmp)
        (root / "config/GFZP01").mkdir(parents=True)
        (root / "config/GFZP01/symbols.txt").write_text(
            "lbl_a = .bss:0x80001000; // type:object size:0x40\n"
            "lbl_b = .bss:0x80001040; // type:object\n"
            "lbl_c = .bss:0x80001100; // type:object\n")
        t = PalTable("GFZP01", root)
        check("symbols size", retail_extent("lbl_a", "main", t, None, {})["size"], 0x40)
        check("next size", retail_extent("lbl_b", "main", t, None, {})["size"], 0xC0)
        check("next basis", retail_extent("lbl_b", "main", t, None, {})["basis"], "next")
        check("last is unknown", retail_extent("lbl_c", "main", t, None, {}), None)
        check("alias size", retail_extent("gxData", "main", t, None, {"aliases": {"gxData": {"pal": "lbl_x", "addr": "0x80001000", "size": "0x5B0"}}})["size"], 0x5B0)
    # a work copy has no dtk objects: its `orig` link names the checkout that has them (read only)
    with tempfile.TemporaryDirectory() as tmp:
        main_t, copy_t, lone = Path(tmp) / "main", Path(tmp) / "copy", Path(tmp) / "lone"
        (main_t / "build/GFZP01/obj").mkdir(parents=True)
        (main_t / "orig").mkdir()
        copy_t.mkdir()
        (copy_t / "orig").symlink_to(main_t / "orig")
        (copy_t / "build/GFZP01").mkdir(parents=True)
        (lone / "build/GFZP01").mkdir(parents=True)
        check("pal-build: a copy without dtk objects reads its origin's", find_pal_build(copy_t, "GFZP01"), (main_t / "orig").resolve().parent / "build/GFZP01")
        check("pal-build: the origin's own tree", find_pal_build(main_t, "GFZP01"), main_t / "build/GFZP01")
        (copy_t / "build/GFZP01/obj").mkdir()
        check("pal-build: a copy's own objects come first", find_pal_build(copy_t, "GFZP01"), copy_t / "build/GFZP01")
        check("pal-build: none anywhere", find_pal_build(lone, "GFZP01"), None)
    # users: the reach past the host size
    text = [("a.c", "FZGX_OWNER(obj);\n#define F__obj (*(T *)(obj__fzgx_owner + 0x540))\n"), ("b.c", "x = obj__fzgx_offset_20;\n")]
    u = users_of("obj", text, 0x500)
    check("past offset", [(f, o) for f, o, _h in u["past"]], [("a.c", 0x540)])
    check("alias flag", u["alias"], True)
    check("rank high", rank_of("dtk", u), "high")
    check("rank next", rank_of("next", u), "medium")
    check("rank low", rank_of("dtk", users_of("zzz", text, 8)), "low")
    # alias views and the probe (the compile is the real one): offsets and sizes come from the compiler, the cast and offset text from the parser
    atext = ("typedef unsigned char u8;\nextern u8 obj__fzgx_owner[] __asm__(\"obj\");\ntypedef struct { char b[0x24]; } V;\n"
             "#define F__a (*(V *)(obj__fzgx_owner + 0x500))\n#define F__b (*(u8 (*)[8])(obj__fzgx_owner + 0x10))\n#define F__c ((V *)(obj__fzgx_owner + 0x8))\n"
             "#define F__d (*(Nope *)(obj__fzgx_owner + 0x0))\n#define F__e (*(V *)obj__fzgx_owner)\n"
             "#define F__f (*(V (*)[2])(obj__fzgx_owner + 4 * sizeof(V)))\n")
    views, _unparsed = alias_views(atext)      # not `bad`: rebinding it dropped every failure recorded above this line
    check("alias parse", [(v[0], v[1], v[2], v[4]) for v in views],
          [("F__a", "obj", "0x500", True), ("F__b", "obj", "0x10", True), ("F__c", "obj", "0x8", False), ("F__d", "obj", "0x0", True), ("F__e", "obj", "0", True),
           ("F__f", "obj", "4 * sizeof(V)", True)])
    with tempfile.TemporaryDirectory() as tmp:
        sizes = probe_sizes(views, atext, "-O0", ROOT, tmp)
    check("probe (offset, size)", [sizes[i] for i in range(6)], [(0x500, 0x24), (0x10, 8), (0x8, 0x24), None, (0, 0x24), (0x90, 0x48)])
    # the host arm only, the pointer variable, the pieces, the declared extent, the primer / sink uses and the owner pick (each is a false positive or a miss of
    # an earlier version of this tool: the adx_tlk.c rows, the screen_effect_b pointer, the `lbl_800900A0__fzgx_offset_30` pieces, the layout primers)
    ht = host_text("#ifdef __MWERKS__\nu8 mw_only;\n#else\nu8 host_only;\n#endif\n#if defined(VERSION_GFZP01) && !defined(__MWERKS__)\nu8 pal_host;\n#endif\n")
    check("host_text drops the MWCC arm", ("mw_only" in ht, "host_only" in ht, "pal_host" in ht), (False, True, True))
    check("host_text keeps the line count", ht.count("\n"), 7)
    nest = host_text("#if defined(VERSION_GFZP01) && !defined(__MWERKS__)\nPALARM\n#else\n#ifdef __MWERKS__\nMWARM\n#else\nOLDHOST\n#endif\n#endif\n")
    check("the PAL host arm replaces the old host arm", [w for w in ("PALARM", "MWARM", "OLDHOST") if w in nest], ["PALARM"])
    check("host_text for USA takes the old host arm", [w for w in ("PALARM", "MWARM", "OLDHOST") if w in host_text("#if defined(VERSION_GFZP01) && !defined(__MWERKS__)\nPALARM\n#else\n#ifdef __MWERKS__\nMWARM\n#else\nOLDHOST\n#endif\n#endif\n", "GFZE01")], ["OLDHOST"])
    check("a definer's own extern is no user", users_of("tbl", [("d.c", "extern u16 tbl[27];\n")], 2, definers={"d.c"})["past"], [])
    ptr = [("a.c", "extern u8 *tbl;\nx = *(u32 *)((u8 *)tbl + 0x24);\n")]
    check("pointer variable is no address use", users_of("tbl", ptr, 8)["past"], [])
    adr = [("a.c", "extern u8 tbl[4];\nx = *(u32 *)((u8 *)tbl + 0x24);\n")]
    check("array name is an address use", [o for _f, o, _h in users_of("tbl", adr, 4)["past"]], [0x24])
    pcs = piece_index(["lbl_800900A0__fzgx_offset_30", "fn_3_225F8__lbl_3_rodata_990__fzgx_offset_158", "lbl_x", "foo__fzgx_offset_zz"])
    check("pieces", {k: sorted(v) for k, v in pcs.items()}, {"lbl_800900A0": [0x30], "lbl_3_rodata_990": [0x158]})
    own_obj = "obj__fzgx_offset_8"
    piece = [("a.c", "x = %s;\n" % own_obj)]
    check("a defined piece is not a view past the end", users_of("obj", piece, 4, {8: own_obj})["past"], [])
    check("an undefined offset name is", [o for _f, o, _h in users_of("obj", piece, 4, {})["past"]], [8])
    check("declared extent", declared_extent("tbl", "extern u16 tbl[27];\n"), 54)
    check("declared extent past the host", [h for _f, _o, h in users_of("tbl", [("a.c", "extern u16 tbl[27];\nint f(void) { return tbl[0]; }\n")], 2)["past"]], ["declared extent"])
    check("a declaration nobody uses is no user", users_of("tbl", [("a.c", "extern u16 tbl[27];\n")], 2)["past"], [])
    check("a declared extent alone is rank medium", rank_of("dtk", users_of("tbl", [("a.c", "extern u16 tbl[27];\nint f(void) { return tbl[0]; }\n")], 2)), "medium")
    prim = "#define V (*(T *)(o__fzgx_owner + 0x6))\nstatic void fn_bss_primer(void) {\n    void *volatile p;\n    p = &V;\n}\n"
    check("primer-only use reaches nothing", use_extent("V", 6, 0xD0, prim), 0)
    check("an address taken inside .fzgxpool reaches nothing", use_extent("V", 6, 0xD0, '#define V (*(T *)(o__fzgx_owner + 0x6))\n#pragma section code_type ".fzgxpool"\nstatic void keep(void) {\n    sink = &V;\n}\n#pragma section code_type ".text"\nvoid g(void) {\n}\n'), 0)
    check("sink use is one byte", use_extent("V", 6, 0xD0, "#define V (*(T *)(o__fzgx_owner + 0x6))\nvoid f(void) {\n    s = *(u8 *)&V;\n}\n"), 7)
    check("a real use reaches the whole view", use_extent("V", 6, 0xD0, "#define V (*(T *)(o__fzgx_owner + 0x6))\nvoid f(void) {\n    g(&V);\n}\n"), 0xD6)
    check("an unused macro is None", use_extent("V", 6, 0xD0, "#define V (*(T *)(o__fzgx_owner + 0x6))\n"), None)
    ow = {"defs": {}, "owners": {"main": {"obj": [7, "u", 0]}}}
    d2 = [{"file": "a.c", "module": "main", "role": "pal", "size": 4, "idx": 3}, {"file": "b.c", "module": "main", "role": "pal", "size": 32, "idx": 7}]
    arm_d = [{"file": "GXInit.c", "module": "main", "role": "pal", "arm": True, "size": 0x5B8, "idx": None}, {"file": "gxData.c", "module": "main", "role": "fallback", "size": 0x500, "idx": None}]
    check("an arm file's definition replaces the USA member's", pick_definition("gxData", arm_d, {"defs": {}, "owners": {}})[0]["file"], "GXInit.c")
    check("the USA member stands when no PAL file defines the name", pick_definition("gxData", arm_d[1:], {"defs": {}, "owners": {}})[0]["file"], "gxData.c")
    check("the owner's definition wins over the smaller one", pick_definition("obj", d2, ow)[0]["file"], "b.c")
    r = {"host": 0x500, "retail": 0x5B0, "end": 0x500 + 0x24}
    check("alias-past", alias_kind(r), "alias-past")
    check("alias ok", alias_kind({"host": 0x5B8, "retail": 0x5B0, "end": 0x5B0}), None)
    check("alias-retail", alias_kind({"host": 0x5B8, "retail": 0x5B0, "end": 0x5B4}), "alias-retail")
    # the array view `(*(T (*)[N])&x)` is a promise of N * sizeof(T) bytes (a medium row like a wider extern), not a reach past by itself
    view = [("a.c", "q = (u8 *)&(*(u32 (*)[5])&obj);\n")]
    check("an array view past the host size is a declared extent", [(o, h) for _f, o, h in users_of("obj", view, 8)["past"]], [(19, "declared extent")])
    check("an array view that fits is no user past", users_of("obj", view, 20)["past"], [])
    check("an array view alone is rank medium", rank_of("dtk", users_of("obj", view, 8)), "medium")
    check("cast types of a name", sorted(cast_types("obj", "a = (struct S *)&obj; b = *(u32 *)obj; c = (obj);\n#ifdef __MWERKS__\nd = (u16 *)obj;\n#endif\n")), ["struct S", "u32"])
    check("a cast of another name is no cast of this one", cast_types("obj", "a = (u32 *)obj2; b = (u32 *)xobj;"), set())
    with tempfile.TemporaryDirectory() as tmp:
        views = [("m", "o", "0", t + " *", True) for t in ("struct S", "u32")]
        csz = probe_sizes(views, "typedef unsigned int u32;\nstruct S { char c[0x14]; };\n", "-O0", ROOT, tmp)
    check("sizeof of the cast types", [csz[i][1] for i in range(2)], [0x14, 4])
    # the rules of a medium / low row (round 19): each must prove its row, and the same row stays open without the rule or when a user reaches the tail
    with tempfile.TemporaryDirectory() as tmp:
        root = Path(tmp)
        (root / "config/GFZE01/main_rel").mkdir(parents=True)
        (root / "config/GFZE01/main_rel/symbols.txt").write_text(
            "lbl_1_bss_100 = .bss:0x00000100; // type:object size:0x4\n"
            "lbl_1_bss_108 = .bss:0x00000108; // type:object size:0x4\n"
            "lbl_1_bss_110 = .bss:0x00000110; // type:object size:0x10\n"
            "lbl_1_bss_200 = .bss:0x00000200; // type:object size:0x8\n"
            "lbl_1_bss_240 = .bss:0x00000240; // type:object size:0x8\n")
        usa = PalTable("GFZE01", root)
    sizes = {"lbl_1_bss_300": 4, "lbl_1_bss_304": 4, "lbl_1_bss_308": 8, "lbl_1_bss_500": 4}
    nb = Neighbours(sizes)
    allk = set(RULE_KINDS)

    def row(name, host, retail, **kw):
        return dict({"name": name, "host": host, "retail": retail, "module": "main_rel", "pal_addr": 0x400, "past": [], "alias": False, "host_pieces_end": None}, **kw)

    def kind(r, enabled=allk):
        j = judge(r, nb, usa, enabled)
        return j["rule"] if j else None
    check("padding: a string 5 bytes in an 8 byte object", kind(row("lbl_1_data_3DCB8", 5, 8)), "padding")
    check("padding is a rule: open without it", kind(row("lbl_1_data_3DCB8", 5, 8), allk - {"padding"}), None)
    check("padding is only below the alignment", kind(row("lbl_1_data_3DCB8", 5, 16)), None)
    check("split-extent: the tail is two other host objects", kind(row("lbl_1_bss_300", 4, 0x10, pal_addr=0x300)), "split-extent")
    check("split-extent is a rule: open without it", kind(row("lbl_1_bss_300", 4, 0x10, pal_addr=0x300), allk - {"split-extent"}), None)
    check("split-extent: a hole of 40 bytes is not alignment", kind(row("lbl_1_bss_300", 4, 0x30, pal_addr=0x300)), None)
    check("split-extent: a name that nothing defines continues nothing", kind(row("lbl_1_bss_500", 4, 0x10, pal_addr=0x500)), None)
    check("same-as-usa: USA gives the same extent (its size, no later symbol)", kind(row("lbl_1_bss_110", 0x10, 0x10), allk - {"padding", "split-extent"}), "same-as-usa")
    check("same-as-usa is a rule: open without it", kind(row("lbl_1_bss_110", 0x10, 0x10), allk - {"padding", "split-extent", "same-as-usa"}), None)
    check("same-as-usa: a host below USA's own size stays open", kind(row("lbl_1_bss_110", 4, 0x10), allk - {"padding", "split-extent"}), None)
    check("usa-merge: USA has a symbol exactly at name + extent", kind(row("lbl_1_bss_200", 8, 0x40), allk - {"padding", "split-extent", "same-as-usa"}), "usa-merge")
    check("usa-merge is a rule: open without it", kind(row("lbl_1_bss_200", 8, 0x40), allk - {"padding", "split-extent", "same-as-usa", "usa-merge"}), None)
    check("usa-merge: no USA symbol at the end of the extent", kind(row("lbl_1_bss_200", 8, 0x44), allk - {"padding", "split-extent", "same-as-usa"}), None)
    check("no rule applies when a PAL file reaches past the host size", kind(row("lbl_1_data_3DCB8", 5, 8, past=[["a.c", 7, "declared extent"]])), None)
    check("no rule applies to a name with an owner view", kind(row("lbl_1_data_3DCB8", 5, 8, alias=True)), None)
    check("no rule applies when a cast view is wider than the host", kind(row("lbl_1_data_3DCB8", 5, 8, cast_wide=[("a.c", "struct S", 0x14)])), None)
    check("a cast that fits leaves the rule", kind(row("lbl_1_data_3DCB8", 5, 8, cast_wide=[])), "padding")
    # the real M-168 pair, through the functions the audit runs: the pre-fix GXInit.c (git show 2a82aac1~1) defines no gxData, so the USA member's 0x500 bytes are
    # the host object (a fallback row, basis alias, rank high: OPEN); the fixed GXInit.c is an arm file whose 0x5B8 replaces it
    alias = {"aliases": {"gxData": {"pal": "lbl_8017ACA0", "module": "main", "sec": ".bss", "addr": "0x8017ACA0", "size": "0x5B0"}}}
    empty_own = {"defs": {}, "owners": {}}
    ptab = PalTable("GFZP01", Path(tempfile.gettempdir()) / "palextent-no-such-root")   # no symbols: gxData has none in PAL either
    fl_pal = subprocess.run([sys.executable, str(HERE / "portflags.py"), "--shell", "--version", "GFZP01"], capture_output=True, text=True, check=True).stdout.strip()
    fl_usa = subprocess.run([sys.executable, str(HERE / "portflags.py"), "--shell", "--version", "GFZE01"], capture_output=True, text=True, check=True).stdout.strip()

    def nm_sizes(text, flags, version, cwd_dir):
        with tempfile.TemporaryDirectory() as tmp:
            src = Path(tmp) / "t.c"
            src.write_text(text)
            r = subprocess.run("%sgcc %s -I include -I src -I build/%s/include -I %s -c -o %s/t.o %s" % (DEVKIT, flags, version, cwd_dir, tmp, src), shell=True,
                               cwd=ROOT, capture_output=True)
            if r.returncode != 0:
                bad.append("a selftest source does not compile: " + r.stderr.decode()[:200])
                return {}
            nm = subprocess.run([DEVKIT + "nm", "-S", "%s/t.o" % tmp], capture_output=True, text=True).stdout
            return {l.split()[3]: int(l.split()[1], 16) for l in nm.splitlines() if len(l.split()) == 4 and l.split()[2] in "BbCcDdRr"}

    member = nm_sizes((ROOT / "src/dol/data/gxData.c").read_text(), fl_usa, "GFZE01", ROOT / "src/dol/data")
    row = {}
    for label, rev in (("old", "2a82aac1~1"), ("new", "2a82aac1")):
        text = subprocess.run(["git", "show", "%s:src/dol/gx/GXInit.c" % rev], cwd=ROOT, capture_output=True, text=True).stdout
        arm = nm_sizes(text, fl_pal, "GFZP01", ROOT / "src/dol/gx")
        defs = [{"file": "dol/data/gxData.c", "module": "main", "role": "fallback", "size": member.get("gxData", 0), "idx": None}]
        if "gxData" in arm:
            defs.append({"file": "dol/gx/GXInit.c", "module": "main", "role": "pal", "arm": True, "size": arm["gxData"], "idx": None})
        d, _note = pick_definition("gxData", defs, empty_own)
        ret = retail_extent("gxData", "main", ptab, None, alias)
        kind = classify(d["size"], ret["size"] if ret else None)
        row[label] = (d["role"], d["size"], kind, rank_of(ret["basis"], {"past": [], "alias": False, "cast": False}, d["role"]) if kind == "host-smaller" else None)
    check("pre-M-168: the USA member's 0x500 is the host object, host-smaller, rank high", row["old"], ("fallback", 0x500, "host-smaller", "high"))
    check("M-168: the arm file's 0x5B8 is not smaller than PAL's 0x5B0", row["new"][:3], ("pal", 0x5B8, "host-larger"))
    # M-167, the retail-layout half: a host-larger row (pointers widen the records) whose definition is too short in retail's own layout. The synthetic table has 12 records
    # of {pointer, pointer} (8 bytes each on PowerPC, 16 on the host) where PAL's object has 13; the real pair is title_pal46_regional.c before and after 22d7b12f
    # (PAL's lbl_8_data_318 is 0x12C bytes: 13 scene records of 16 bytes and 23 trailer words)
    fl32 = ppc_flags("GFZP01", None)
    rec = "R tbl%d[%d];\n"
    with tempfile.TemporaryDirectory() as tmp:
        sz = ppc_sizes(["tbl12", "tbl13", "nothere"], "typedef struct { char *n; void (*f)(void); } R;\n" + (rec % (12, 12)) + (rec % (13, 13)), fl32, ROOT, tmp)
    check("ppc sizes of synthetic records", sz, {"tbl12": 96, "tbl13": 104, "nothere": None})
    check("12 records of 8 bytes are shorter than PAL's 104", [sz["tbl12"] < 104, sz["tbl13"] < 104], [True, False])
    ut = PalTable("GFZE01", Path(tempfile.gettempdir()) / "palextent-no-such-root")
    for n, a_, z in (("big", 0x100, 0x30), ("s1", 0x130, 2), ("s2", 0x132, 2), ("nxt", 0x134, 8), ("long", 0x200, 0x80), ("after", 0x280, 4)):
        ut.by_name[n].append(("m", ".bss", a_, z))
        ut.addrs[("m", ".bss")].append(a_)
    ut.addrs[("m", ".bss")].sort()
    check("a tail of small objects tiles the extra bytes", usa_tail(ut, "big", "m", 0x30, 0x34), (["s1", "s2"], True))
    check("one object that goes past the window does not tile it (M-167: the next table)", usa_tail(ut, "big", "m", 0x30, 0x10 + 0x30), (["s1", "s2", "nxt"], False))
    check("no USA symbol in the window", usa_tail(ut, "long", "m", 0x10, 0x20), ([], False))
    check("object_ident: an asm-labelled object", object_ident('LoadTable load_table __asm__("lbl_1_bss_384D8");\n#define lbl_1_bss_384D8 (load_table.entries)\n', "lbl_1_bss_384D8"), "load_table")
    check("object_ident: an array with an attribute", object_ident('u8 tbl[4] __attribute__((aligned(8))) __asm__("lbl_x");', "lbl_x"), "tbl")
    check("object_ident: a plain definition", object_ident("u8 lbl_y[4];", "lbl_y"), "lbl_y")
    for label, rev, want in (("old", "22d7b12f~1", 284), ("new", "22d7b12f", 300)):
        text = subprocess.run(["git", "show", "%s:src/rel/title/title_pal46_regional.c" % rev], cwd=ROOT, capture_output=True, text=True).stdout
        with tempfile.TemporaryDirectory() as tmp:
            got = ppc_sizes(["lbl_8_data_318"], text, fl32, ROOT / "src/rel/title", tmp)["lbl_8_data_318"]
        check("M-167 %s: retail layout of lbl_8_data_318 in title_pal46_regional.c (PAL extent 300)" % label, (got, got < 300 if got else None), (want, want < 300))
    for b in bad:
        print("FAIL " + b)
    print("palextent_audit selftest: %s" % ("FAILED (%d)" % len(bad) if bad else "ok"))
    return 1 if bad else 0


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--version", default="GFZP01")
    ap.add_argument("--module")
    ap.add_argument("--json")
    ap.add_argument("--pal-build", help="build/GFZP01 of a tree that has the dtk objects (default: this tree's, else the checkout this work copy was made from, read only)")
    ap.add_argument("--ownership", default="docs/pal_ownership_GFZP01.json")
    ap.add_argument("--jobs", type=int, default=min(8, os.cpu_count() or 4))
    ap.add_argument("--all", action="store_true", help="print the medium and low rows, alias-retail rows and the triaged ones")
    ap.add_argument("--no-aliases", action="store_true")
    ap.add_argument("--no-fallback", action="store_true", help="only the names a PAL compile file defines")
    ap.add_argument("--no-ppc", action="store_true", help="skip the retail-layout (PowerPC 32-bit) size of the host-larger PAL definitions")
    ap.add_argument("--selftest", action="store_true")
    a = ap.parse_args()
    if a.selftest:
        return selftest()
    if a.pal_build is None:
        found = find_pal_build(ROOT, a.version)
        if found:
            a.pal_build = str(found)
            if found != ROOT / "build" / a.version:
                print("palextent_audit: no dtk objects in this tree: reading %s (read only)" % found, file=sys.stderr)
    rows, alias, counts, failed = run(a)
    open_rows = report(a, rows, alias, counts, failed)
    if a.json:
        Path(a.json).write_text(json.dumps({"tool_version": TOOL_VERSION, "version": a.version, "counts": {"%s/%s" % k: v for k, v in counts.items()},
                                            "rows": rows, "aliases": alias, "fragments": fragment_table(alias), "failed": failed}, indent=1, default=str))
    return 1 if open_rows else 0


if __name__ == "__main__":
    sys.exit(main())
