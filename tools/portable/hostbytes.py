#!/usr/bin/env python3
"""hostbytes.py: do the host bytes of a typed `pal_split` data fragment equal the retail bytes, in the host's representation?

  python3 tools/portable/hostbytes.py --version GFZP01 [--source SRC ...] [--check] [--all-data] [--info] [--json OUT] [--jobs N]
                                      [--build build/GFZP01] [--no-cache] [--known FILE] [--write-known FILE]

The PAL-only data of the port is typed C (tools/portable/pal2c.py): `.rodata` / `.data` objects whose MWCC branch is the retail
bytes and whose host branch is written as f32 / f64 / u32 / pointer members. Three defects of that typing cost a gate round each:
colour words typed f32 came out byte-reversed on the little-endian host, a double written as two words had its halves swapped,
and a struct that holds a double was padded by MWCC and shifted every later object (found by a failed `dtk shasum`). This
compiles every such fragment for the host with the port's GCC flags (as gccone.sh does) and compares, object by object and
member by member, the host object file with the retail data. The expected representation is derived from the C's own
declarations (libclang: the members of each object as the host lays them out, and as MWCC lays them out: the MWCC branch,
`-D__MWERKS__`, powerpc-none-eabi) and from the retail bytes, never from the generator:

  retail    the PAL REL (orig/<version>/files/..., else the rebuilt build/<version>/<module>/<module>.rel: the bytes and the ADDR32
            relocation records), the PAL symbol names and addresses (config/<version>/<module>/symbols.txt; dtk auto names
            lbl_<id>_<sec>_<ADDR> whose suffix IS the PAL address; a listed name's suffix is not: `palsym.py`), the dtk split
            objects (build/<version>/<module>/obj) only for the object sizes. A fragment's objects are located by their PAL symbol,
            the generated gap / table objects by the layout.
  bytes     char / u8 / s8 members are identical to retail; u16 / u32 / u64 / f32 / f64 members are the byte-reversed retail value
            (the host-native little-endian value of the big-endian retail word: a double is the reversed 8 bytes, never two words
            swapped by halves); a pointer member carries a relocation whose target (module, section, address + addend, by the PAL
            symbol table) is the target of the retail relocation, whatever the name (a USA name reused at a PAL address resolves
            by its PAL address); a pointer without a retail relocation holds the retail word.
            A u32 initialiser written with FZGX_BE32_WORD keeps the retail byte order on purpose (the object is read as bytes): an
            INFO `idiom` row, not a problem.
  reloc     a retail relocation inside a member that is not a pointer, or in padding (a pointer table typed as words); a host
            relocation outside every pointer member; a pointer aimed at another object (the name-suffix trap).
  layout    the member list of the host branch and of the MWCC branch must be the same list of leaves; the objects laid out one
            after the other with their MWCC alignment from the start of the fragment's pal_split range are at their PAL addresses
            and end at the end of the range (a struct that holds a double is padded to a multiple of 8 by MWCC unless it is
            `pack(4)`: the first object after it is off: what a failed `dtk shasum` would show a gate round later); the host object
            has the size of its type.
  typing    evidence of the retail bytes and the PAL text: an f32 member whose word is not a plausible float (a colour with a zero
            alpha reads as 1e-19), an f64 member that is not a plausible double, word / byte members that the PAL text reads with
            `lfd` at an 8-aligned address that no `lfs` reads (the two halves reach the host swapped when it reads them as a double),
            an f32 member that the PAL text loads only with lbz / lhz / lwz and never with lfs, and whose value needs 8-9 digits to
            round-trip (a colour or byte word typed as a float even though its bits read as a float, c0c0c000 = -6.02:
            the PAL text of the module is scanned with the same register tracking as pal2c.ro_reads, but by this tool, not by the
            generator). Limit: a colour word whose bits are a plausible float and that no instruction of the PAL text loads through a
            tracked register (it reaches its consumer as a pointer) is invisible to every check here; lbl_1_rodata_970C +0x34 (PAL
            0x9AF8) is one, and the one remaining test of such a word is the port's own output.
  INFO      (listed with --info, counted in the summary) a host object longer than the retail one because of the 8-byte pointers or
            a string that continues in the next retail object, an object only MWCC defines (another source defines it for the
            host), an `idiom` row, a KNOWN row.

One row per problem: `file object member +offset expected host [kind] note` (tab separated; offset = the retail offset inside the
object; expected / host = the host's bytes in memory order, hex, or the target), then a summary line. `--check` exits 1 when a
row is neither INFO nor KNOWN; a tool failure (GCC error, libclang error, a missing REL) is a `[tool]` row. 0 problem rows is the
state to keep. `--source SRC` (repeatable; a path or a suffix) limits the run to those fragment files; `--all-data` adds the
other `.data` / `.rodata` fragments of the version (regional_split ones: objects located by their PAL symbol, no layout simulation).
`--strict` also fails `--check` on the KNOWN rows whose verdict is `open`. `--known FILE` (none by default: every row fails `--check`; the committed baseline is tools/portable/hostbytes_known.json): rows judged and
accepted, or open, by (file, object, member, kind);
`--write-known FILE` writes the current rows in that form (verdicts kept). Cache: .fzgx/portable/hostbytes_cache/, one JSON per
fragment, valid while the tool, the fragment, the headers GCC read (-MD), the symbol tables and the REL files are byte-identical.
`--version GFZJ01` reads the regional_split data fragments too (--all-data is implied). A host branch that is another view of the
retail bytes (another list of members, or an object only the host defines) and holds no pointer is compared member by member
with the retail bytes over its own extent. An object only the host defines is compared with the retail bytes too when its name gives a retail
address (PAL symbol or dtk auto name), its members laid out with 4-byte pointers as retail holds them (r940). A known row without `version` is a GFZP01 row. For GFZJ01 every object whose retail bytes are those of the USA object of the same
name is also compared with that USA object's host image (`[twin]` rows: the USA code of the port reads it as USA's). DOL data fragments are not covered.
Needs `configure.py --version V` and `ninja` (build/<version>/config.yml and the rebuilt RELs / dtk objects), the port's GCC
(DEVKITA64), libclang (python3-clang) and the link `.fzgx/portable/port`. Measured on the 105 fragments of GFZP01, 8 jobs, on a machine at
load 27: about 30 s cold, 3 s with a warm cache."""
import argparse
import concurrent.futures
import hashlib
import json
import os
import re
import struct
import subprocess
import sys
import tempfile
import types
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import _elfmini  # noqa: E402
import portflags  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
DATA_SECS = (".data", ".rodata")
SPLIT = re.compile(r"^\s*(?P<sec>\.\w+)\s+start:0x(?P<lo>[0-9A-Fa-f]+)\s+end:0x(?P<hi>[0-9A-Fa-f]+)")
HOST_SEC = re.compile(r"^\.(?:data\.rel\.ro|data\.rel|data|rodata|bss)\.")


# ---- the fragments -----------------------------------------------------------------------------------------------------------

class Frag:
    def __init__(self, entry, key):
        self.source = "src/" + entry["source"]
        self.module = entry["module"]
        self.key = key              # pal_split | regional_split
        self.ranges = {}            # section -> (lo, hi, align) in the addresses of the key (PAL for pal_split)
        for line in entry.get(key, []):
            m = SPLIT.match(line)
            if m and m["sec"] in DATA_SECS:
                lo, hi = int(m["lo"], 16), int(m["hi"], 16)
                al = re.search(r"align:(\d+)", line)
                a, b, _al = self.ranges.get(m["sec"], (lo, hi, 1))
                self.ranges[m["sec"]] = (min(a, lo), max(b, hi), int(al[1]) if al else 1)


def load_fragments(version, all_data, sources, root):
    frags = json.loads((root / "config/GFZE01/regional_fragments.json").read_text())
    out = []
    for e in frags:
        if version not in e.get("matching_for", []) or e.get("compile_source") or not e.get("data"):
            continue
        if e.get("pal_split"):
            key = "pal_split"
        elif all_data and e.get("regional_split"):
            key = "regional_split"
        else:
            continue
        f = Frag(e, key)
        if f.module == "main" or not f.ranges or not (root / f.source).exists():   # the DOL has no REL: not covered
            continue
        if sources and not any(f.source == s or f.source.endswith(s) or s.endswith(f.source) for s in sources):
            continue
        out.append(f)
    return out


# ---- the retail side: the PAL REL files and the PAL symbol tables ------------------------------------------------------------

REL_SEC = {".text": 1, ".ctors": 2, ".dtors": 3, ".rodata": 4, ".data": 5, ".bss": 6}   # REL section index of a section name
R_PPC_ADDR32, R_DOLPHIN_SECTION, R_DOLPHIN_END = 1, 202, 203


class Rel:
    """One retail REL file: section bytes and the ADDR32 relocation records {(section, offset): (module id, target section, addend)}.
    The data at a relocated word is not the pointer (the loader writes it): the record is the retail pointer, target by module,
    section and offset, with no symbol name in it."""

    def __init__(self, path):
        b = Path(path).read_bytes()
        self.b = b
        self.id, _n, _p, nsec, secoff, _no, _ns, _ver, _bss, _reloff, impoff, impsz = struct.unpack(">12I", b[:48])
        self.sections = [struct.unpack(">II", b[secoff + 8 * i:secoff + 8 * i + 8]) for i in range(nsec)]
        self.relocs = {}
        for i in range(impsz // 8):
            mod, off = struct.unpack(">II", b[impoff + 8 * i:impoff + 8 * i + 8])
            sec, pos = 0, 0
            while True:
                d, typ, s, add = struct.unpack(">HBBI", b[off:off + 8])
                off += 8
                if typ == R_DOLPHIN_END:
                    break
                if typ == R_DOLPHIN_SECTION:
                    sec, pos = s, 0
                    continue
                pos += d
                if typ == R_PPC_ADDR32:
                    self.relocs[(sec, pos)] = (mod, s, add)

    def read(self, sec, addr, n):
        off, ln = self.sections[sec]
        off &= ~1
        if not off or addr + n > ln:
            return None
        return self.b[off + addr:off + addr + n]


class World:
    """The retail side of one version: the REL of each module (orig/<version>/<object of config.yml>, else the rebuilt build REL),
    the PAL symbols.txt tables (name -> section and address) and, when the dtk split objects exist, their object sizes."""

    def __init__(self, version, root, build):
        self.version, self.root, self.build = version, root, build
        sys.path.insert(0, str(HERE))
        import palsym
        self.palsym = palsym
        self.tables = {m: palsym.Table(p) for m, p in palsym.modules(version).items()}
        self._rel, self._by_id, self.used = {}, {}, set()
        self.objects = {}
        txt = (build / "config.yml").read_text() if (build / "config.yml").exists() else ""
        for m in re.finditer(r"name: (\S+)\s+object: (\S+)", txt):
            self.objects[m[1]] = m[2]
        self._sizes = {}
        self.usa = {m: palsym.Table(root / "config" / "GFZE01" / ("symbols.txt" if m == "dol" else m + "/symbols.txt")) for m in self.tables}

    def rel(self, module):
        if module not in self._rel:
            cands = []
            if module in self.objects:
                cands.append(self.root / "orig" / self.version / self.objects[module])
            cands.append(self.build / module / (module + ".rel"))
            p = next((c for c in cands if c.exists()), None)
            if p is None:
                raise FileNotFoundError(f"no REL of {module}: tried {', '.join(map(str, cands))}")
            self.used.add(p)
            self._rel[module] = Rel(p)
            self._by_id[self._rel[module].id] = module
        return self._rel[module]

    def module_of_id(self, mid):
        """the module name of a REL module id (0 = the DOL)"""
        if mid == 0:
            return "dol"
        if not self._by_id:
            for m in self.tables:
                if m != "dol":
                    try:
                        self.rel(m)
                    except FileNotFoundError:
                        pass
        return self._by_id.get(mid)

    def lookup(self, name, module):
        """(module, section, address) of the PAL symbol `name`: the module's own table first, then the DOL, then any other"""
        for m in [module, "dol"] + [x for x in self.tables if x not in (module, "dol")]:
            for s in self.tables[m].by_name.get(name, []):
                return m, s.sec, s.addr
        return self.auto_name(name)

    AUTO = re.compile(r"^(?:lbl|fn|jumptable)_(?:(\d+)_(?:(rodata|data|bss|ctors|dtors)_)?|)([0-9A-F]{1,8})$")

    def auto_name(self, name):
        """a name dtk generated from the PAL address (a symbol the PAL symbols.txt does not list): lbl_<module id>_<section>_<ADDR>,
        fn_<module id>_<ADDR>, lbl_<DOL address>; unlike a listed name, the suffix IS the PAL address"""
        m = self.AUTO.match(name)
        if not m:
            return None
        addr = int(m[3], 16)
        if m[1] is None:
            return ("dol", ".text", addr) if addr >= 0x80000000 else None
        mod = self.module_of_id(int(m[1]))
        if mod is None:
            return None
        return mod, "." + m[2] if m[2] else ".text", addr

    def names_at(self, module, sec, addr):
        return [s.name for s in self.tables[module].by_sec.get(sec, []) if s.addr == addr][:2]

    def dtk_sizes(self, module):
        """{name: size} of the OBJECT symbols of the dtk split objects of build/<version>/<module>/obj (the PAL symbols.txt lines have
        no size); {} when the directory is absent"""
        if module not in self._sizes:
            out = {}
            d = self.build / module / "obj"
            for sw in ("data", "rodata"):
                for p in sorted(d.glob("auto_*_%s.o" % sw)) if d.is_dir() else []:
                    e = _elfmini.Elf(p)
                    for y in e.symbols:
                        if y.type == _elfmini.STT_OBJECT and y.name and y.size:
                            out.setdefault(y.name, y.size)
            self._sizes[module] = out
        return self._sizes[module]


# ---- the declarations: libclang, as the retail layout (MWCC branch, ppc32) and as the host layout (aarch64) ------------------

_CI = None
INCLUDES = set()   # every file the libclang parses read (the MWCC branch reads headers GCC does not): part of the cache dependencies


def clang():
    global _CI
    if _CI is None:
        import clang.cindex as ci
        lib = os.environ.get("FZGX_LIBCLANG") or next((p for p in ("/usr/lib/llvm-21/lib/libclang-21.so.1", "/usr/lib/llvm-22/lib/libclang-22.so.1",
                                                                   "/usr/lib/llvm-19/lib/libclang-19.so.1") if Path(p).exists()), None)
        if lib:
            ci.Config.set_library_file(lib)
        _CI = ci
    return _CI


class Leaf:
    """one run of equal members of an object: kind b (1-byte integer), i (2/4/8-byte integer), f (float / double), p (pointer)"""
    __slots__ = ("path", "off", "kind", "esize", "count")

    def __init__(self, path, off, kind, esize, count):
        self.path, self.off, self.kind, self.esize, self.count = path, off, kind, esize, count

    def sig(self):
        return (self.path, self.kind, 0 if self.kind == "p" else self.esize, 0 if self.kind == "b" else self.count)


class Obj:
    def __init__(self, name, line, size, align, section, leaves, text=""):
        self.name, self.line, self.size, self.align, self.section, self.leaves, self.text = name, line, size, align, section, leaves, text


def leaf_kind(t):
    ci = clang()
    TK = ci.TypeKind
    k = t.kind
    if k == TK.POINTER:
        return "p"
    if k in (TK.FLOAT, TK.DOUBLE, TK.LONGDOUBLE):
        return "f"
    if k in (TK.CHAR_S, TK.CHAR_U, TK.SCHAR, TK.UCHAR, TK.BOOL):
        return "b"
    if k in (TK.SHORT, TK.USHORT, TK.INT, TK.UINT, TK.LONG, TK.ULONG, TK.LONGLONG, TK.ULONGLONG, TK.ENUM):
        return "b" if t.get_size() == 1 else "i"
    return None


def flatten(t, off, path, out):
    ci = clang()
    TK = ci.TypeKind
    t = t.get_canonical()
    if t.kind == TK.RECORD:
        for f in t.get_fields():
            flatten(f.type, off + f.get_field_offsetof() // 8, path + "." + f.spelling if f.spelling else path, out)
    elif t.kind == TK.CONSTANTARRAY:
        et = t.element_type.get_canonical()
        n = t.element_count
        k = leaf_kind(et)
        if k is not None:
            out.append(Leaf(path, off, k, et.get_size(), n))
        else:
            for i in range(n):
                flatten(et, off + i * et.get_size(), f"{path}[{i}]", out)
    else:
        k = leaf_kind(t)
        if k is None:
            raise ValueError(f"cannot read the type {t.spelling} ({t.kind})")
        out.append(Leaf(path, off, k, t.get_size(), 1))


def parse_objects(src, target, version, root, mwcc):
    """[Obj] of the objects the fragment defines (in source order), laid out for `target`. mwcc: the MWCC branch (-D__MWERKS__)."""
    ci = clang()
    inc = ["-I", str(root / "include"), "-I", str(root / "build" / version / "include")]
    if mwcc:
        front = portflags.probe32(target=False) + ["-D__MWERKS__"]
    else:
        front = portflags.clang_front() + ["-fsyntax-only", "-fdeclspec", "-Wno-everything"]
    args = ["--target=" + target] + front + inc + portflags.version_defines(version, declspec=False)
    tu = ci.Index.create().parse(str(root / src), args=args)
    INCLUDES.update(str(Path(i.include.name).resolve()) for i in tu.get_includes() if i.include)
    bad = [d for d in tu.diagnostics if d.severity >= ci.Diagnostic.Error]
    if bad:
        raise ValueError("; ".join(f"{d.location.line}: {d.spelling}" for d in bad[:3]))
    text = (root / src).read_text().splitlines()
    out = []
    for c in tu.cursor.get_children():
        if c.kind != ci.CursorKind.VAR_DECL or not c.is_definition() or not c.location.file or Path(c.location.file.name).resolve() != (root / src).resolve():
            continue
        t = c.type.get_canonical()
        if t.kind == ci.TypeKind.INCOMPLETEARRAY:
            continue
        i = c.location.line - 1
        decl = text[i]
        j = i
        while "=" not in decl and j + 1 < len(text) and j - i < 3:   # the declaration up to its initialiser
            j += 1
            decl += " " + text[j]
        decl = decl.split("=")[0]
        m = re.search(r"aligned\((\d+)\)", decl)
        al = max(t.get_align(), int(m[1]) if m else 1)
        s = re.search(r'section\s+"(\.\w+)"', decl)
        leaves = []
        flatten(t, 0, "", leaves)
        out.append(Obj(c.spelling, c.location.line, t.get_size(), al, s[1] if s else None, leaves,
                       "\n".join(text[c.extent.start.line - 1:c.extent.end.line])))
    return out


# ---- the host side: the object file GCC writes ----------------------------------------------------------------------------

def gcc_paths():
    g = Path(os.environ.get("DEVKITA64", "/opt/devkitpro/devkitA64")) / "bin"
    return g / "aarch64-none-elf-gcc"


def gcc_flags(version, port):
    return portflags.gcc_flags("aarch64", version, port=port if port and Path(port).exists() else None, exclude=("-w",)) + ["-w"]


def gcc_compile(src, version, root, port, outdir):
    """(object path, [header paths read]) of the port's GCC compile of the fragment; raises ValueError with the first errors"""
    o = Path(outdir) / (Path(src).stem + ".o")
    d = Path(outdir) / (Path(src).stem + ".d")
    cmd = [str(gcc_paths())] + gcc_flags(version, port) + ["-I", str(root / "include"), "-I", str(root / "build" / version / "include"),
                                                           "-MD", "-MF", str(d), "-c", str(root / src), "-o", str(o)]
    r = subprocess.run(cmd, cwd=root, capture_output=True, text=True)
    if r.returncode:
        raise ValueError("GCC: " + "\n".join(r.stderr.splitlines()[:6]))
    deps = [x for x in re.sub(r"\\\n", " ", d.read_text()).split(":", 1)[1].split() if x]
    return o, deps


class Host:
    """{object name: (data, {offset: (target name, addend)})} of the global objects of a host object file; a relocation against a
    section symbol (`.data.rel.ro.NAME`, one section per object: -fdata-sections) is named after the object of that section"""

    def __init__(self, path):
        e = _elfmini.Elf(path)
        self.objs = {}
        secname = {}
        for y in e.symbols:
            if y.type == _elfmini.STT_OBJECT and y.shndx and y.shndx < 0xFF00:
                secname[y.shndx] = secname.get(y.shndx, y.name)
        for y in e.symbols:
            if y.type != _elfmini.STT_OBJECT or not y.shndx or y.shndx >= 0xFF00 or y.bind == _elfmini.STB_LOCAL:
                continue
            s = e.sections[y.shndx]
            rel = {}
            for off, _typ, si, add in e.relocs(y.shndx):
                if y.value <= off < y.value + y.size:
                    t = e.symbols[si]
                    name = t.name
                    if t.type == _elfmini.STT_SECTION:
                        name = secname.get(t.shndx, HOST_SEC.sub("", t.name))
                    rel[off - y.value] = (name, add)
            self.objs[y.name] = (e.data(s)[y.value:y.value + y.size], rel)


# ---- the comparison --------------------------------------------------------------------------------------------------------

def hx(b, n=16):
    s = bytes(b[:n]).hex()
    return s + ("..." if len(b) > n else "")


def decode(kind, esize, b):
    """a readable value of the host bytes (little endian) for a note"""
    if kind == "f" and esize == 4 and len(b) == 4:
        return "%.9g" % struct.unpack("<f", b)[0]
    if kind == "f" and esize == 8 and len(b) == 8:
        return "%.17g" % struct.unpack("<d", b)[0]
    return ""


def digits32(word_be):
    """significant decimal digits that round-trip the float: 1..6 for a constant someone wrote (0.5, 0.01, 320), 8-9 for a bit pattern"""
    f = struct.unpack(">f", word_be)[0]
    if f == 0.0 or f != f:
        return 1
    for p in range(1, 10):
        try:
            if struct.pack(">f", float("%.*g" % (p, f))) == word_be:
                return p
        except OverflowError:
            pass
    return 9


def sane32(word_be):
    f = struct.unpack(">f", word_be)[0]
    return f == f and (f == 0.0 or 1e-10 <= abs(f) <= 1e15)


def sane64(dw_be):
    f = struct.unpack(">d", dw_be)[0]
    return f == f and (f == 0.0 or 1e-30 <= abs(f) <= 1e30)


class Rows:
    def __init__(self, file):
        self.file = file
        self.rows = []

    def add(self, sev, obj, member, off, expected, host, kind, note=""):
        self.rows.append(dict(sev=sev, file=self.file, object=obj, member=member or "-", offset=off, expected=expected, host=host,
                              kind=kind, note=note))


class Ctx:
    """what the comparison of the objects of one fragment needs about the retail side"""

    def __init__(self, world, module, sim):
        self.world, self.module, self.sim = world, module, sim

    def host_target(self, name, add):
        """(key, text) of the target of a host pointer: key (module, section, address) or ("dol", address); None when `name` is neither a
        symbol of the PAL tables nor an object of the fragment"""
        if name in self.sim:
            sec, addr, _ = self.sim[name]
            return (self.module, sec, addr + add), f"{self.module}:{sec}:0x{addr + add:X}"
        hit = self.world.lookup(name, self.module)
        if hit is None:
            return None
        m, sec, addr = hit
        return (("dol", addr + add) if m == "dol" else (m, sec, addr + add)), f"{m}:{sec}:0x{addr + add:X}"

    def unresolved(self, name):
        return "the host target is neither a PAL symbol, a dtk auto name nor an object of the fragment"

    def usa_hint(self, name):
        """the name is a USA symbol that the PAL symbols.txt does not list: it was read as a dtk auto name (the suffix is the PAL address), the
        usual way a USA name ends up pointing at the wrong PAL object"""
        if any(name in t.by_name for t in self.world.usa.values()) and not any(name in t.by_name for t in self.world.tables.values()):
            return " (a USA symbol that PAL symbols.txt does not list, read as a dtk auto name: suffix = PAL address)"
        return ""

    def retail_target(self, rec):
        mid, tsec, add = rec
        if mid == 0:
            return ("dol", add), f"dol:0x{add:X}"
        m = self.world.module_of_id(mid)
        sec = next((k for k, v in REL_SEC.items() if v == tsec), "?%d" % tsec)
        return (m, sec, add), f"{m}:{sec}:0x{add:X}"

    def names_at(self, key):
        if key[0] == "dol":
            return []
        return self.world.names_at(key[0], key[1], key[2])


def same_leaves(mw, hs):
    """the host branch and the MWCC branch have the same list of members"""
    mwl = {l.path: l for l in mw}
    hsl = {l.path: l for l in hs}
    return list(mwl) == list(hsl) and all(mwl[p].kind == hsl[p].kind and (mwl[p].kind == "p" or mwl[p].esize == hsl[p].esize)
                                           and (mwl[p].kind == "b" or mwl[p].count == hsl[p].count) for p in mwl)


def compare_object(rows, ctx, name, host_obj, mw, hs, rbytes, rrel, loads, idiom=False, same_members=True):
    """one object: mw / hs = its leaves in the MWCC (retail) and the host layout, rbytes the retail bytes, rrel {offset in the object:
    (module id, section, addend)} the retail relocations, host_obj = (bytes, {offset: (target name, addend)}), loads {"lfd", "lfs", "int"}: the
    offsets in the object that the PAL text loads with lfd / lfs / lbz lhz lha lwz; idiom: the initialiser of the object uses an FZGX_ byte-order macro (include/fzgx_endian.h)"""
    hdata, hrel = host_obj
    covered_r, covered_h = set(), set()
    mwl = {l.path: l for l in mw}
    hsl = {l.path: l for l in hs}
    if not same_leaves(mw, hs):
        desc = lambda ls: "%d leaves: %s" % (len(ls), " ".join(f"{l.path or '.'}:{l.kind}{l.esize}x{l.count}" for l in ls[:6]))
        if same_members:
            rows.add("ERROR", name, "-", 0, desc(mw), desc(hs), "layout", "the host branch and the MWCC branch do not have the same members")
        else:
            rows.add("INFO", name, "-", 0, desc(mw), desc(hs), "info", "the host branch is another view of the object than the MWCC branch (a regional fragment): not compared")
        return
    for p, a in mwl.items():
        h = hsl[p]
        mem = p.lstrip(".") or "-"
        n = a.count if a.kind != "b" else min(a.count, h.count)
        if a.kind == "p":
            for i in range(n):
                ro, ho = a.off + 4 * i, h.off + 8 * i
                covered_r.update(range(ro, ro + 4))
                covered_h.update(range(ho, ho + 8))
                rr, hr = rrel.get(ro), hrel.get(ho)
                m_i = f"{mem}[{i}]" if a.count > 1 else mem
                if rr is not None:
                    want_key, want_txt = ctx.retail_target(rr)
                    nm = ctx.names_at(want_key)
                    want = want_txt + (" (%s)" % "/".join(nm) if nm else "")
                    if hr is None:
                        rows.add("ERROR", name, m_i, ro, want, "no relocation, value 0x%x" % int.from_bytes(hdata[ho:ho + 8], "little"), "reloc",
                                 "pointer member: the retail word is a relocation, the host word is not")
                        continue
                    got = ctx.host_target(*hr)
                    got_txt = f"{hr[0]}{'%+d' % hr[1] if hr[1] else ''}"
                    if got is None:
                        rows.add("ERROR", name, m_i, ro, want, got_txt, "reloc", ctx.unresolved(hr[0]))
                    elif got[0] != want_key:
                        rows.add("ERROR", name, m_i, ro, want, f"{got_txt} = {got[1]}", "reloc",
                                 "the pointer member does not point at the retail target" + ctx.usa_hint(hr[0]))
                else:
                    w = int.from_bytes(rbytes[ro:ro + 4], "big")
                    hv = int.from_bytes(hdata[ho:ho + 8], "little")
                    if hr is not None or hv != w:
                        rows.add("ERROR", name, m_i, ro, "0x%x (no relocation)" % w, f"{hr[0]}{'%+d' % hr[1] if hr[1] else ''}" if hr else "0x%x" % hv, "reloc",
                                 "pointer member without a retail relocation holds the retail word")
            continue
        es = a.esize
        covered_r.update(range(a.off, a.off + es * n))
        covered_h.update(range(h.off, h.off + es * n))
        bad = []
        for i in range(n):
            r = rbytes[a.off + i * es:a.off + (i + 1) * es]
            hb = hdata[h.off + i * es:h.off + (i + 1) * es]
            if (r if es == 1 else r[::-1]) != hb:
                bad.append((i, r if es == 1 else r[::-1], hb))
        site = next((o for o in range(a.off, a.off + es * n) if o in rrel), None)
        if site is not None:
            key, txt = ctx.retail_target(rrel[site])
            rows.add("ERROR", name, mem, site, "pointer to " + txt, f"{a.kind}{es} member", "reloc",
                     "the retail word carries a relocation: the member must be a pointer")
        if bad and idiom and a.kind == "i" and es == 4 and all(hb == want[::-1] for _i, want, hb in bad):
            # FZGX_BE32_WORD(x): a u32 initialiser that keeps the bytes in retail order, for a table the code also reads as bytes
            rows.add("INFO", name, mem, bad[0][0] * es + a.off, hx(bad[0][1]), hx(bad[0][2]), "idiom",
                     f"{len(bad)} word(s) of {n} hold the retail byte order (FZGX_BE32_WORD idiom): the host must read them as bytes")
        elif bad:
            i, want, hb = bad[0]
            note = f"{len(bad)} of {n} element(s) differ" if len(bad) > 1 else ""
            v = decode(a.kind, es, hb)
            if v:
                note = (note + "; " if note else "") + f"host value {v}"
            if es > 1 and all(hb == r for _i, r, hb in [(i, rbytes[a.off + i * es:a.off + (i + 1) * es], b) for i, _w, b in bad]):
                note = (note + "; " if note else "") + "the host holds the retail BYTE ORDER, not the host-native value (right only when the code reads the object as bytes: FZGX_BE32_WORD)"
            rows.add("ERROR", name, f"{mem}[{i}]" if a.count > 1 else mem, a.off + i * es, hx(want), hx(hb), "bytes", note)
        # typing evidence of the retail bytes
        if a.kind == "f":
            for i in range(n):
                r = rbytes[a.off + i * es:a.off + (i + 1) * es]
                if (es == 4 and not sane32(r)) or (es == 8 and not sane64(r)):
                    rows.add("ERROR", name, f"{mem}[{i}]" if n > 1 else mem, a.off + i * es, "bytes %s (retail order)" % r.hex(),
                             f"{'f32' if es == 4 else 'f64'} member", "typing",
                             "not a plausible %s: a colour / text / integer word typed as a float reaches the host byte-reversed" % ("float" if es == 4 else "double"))
        if a.kind == "f" and es == 4:
            for i in range(n):
                o = a.off + 4 * i
                if (any(o <= x < o + 4 for x in loads["int"]) and o not in loads["lfs"] and not any(o - 4 <= x <= o for x in loads["lfd"])
                        and digits32(rbytes[o:o + 4]) >= 8):
                    rows.add("ERROR", name, f"{mem}[{i}]" if n > 1 else mem, o, "bytes %s (retail order)" % rbytes[o:o + 4].hex(), "f32 member", "typing",
                             "the PAL text loads this word with lbz / lhz / lwz and never with lfs, and the value needs 8-9 digits to round-trip "
                             "(a bit pattern, not a constant): a colour or byte word typed as a float, plausible as one (c0c0c000 = -6.02)")
        if a.kind in ("i", "f", "b") and es in (1, 4):
            for o in range(a.off, a.off + es * n, es):
                if o in loads["lfd"]:
                    rows.add("ERROR", name, f"{mem}[{(o - a.off) // es}]" if n > 1 else mem, o, "one f64 member", f"{a.kind}{es} member(s)", "typing",
                             "the PAL text reads this word pair with lfd: typed as words or bytes, the host sees the halves swapped")
    for o in sorted(rrel):
        if o not in covered_r:
            rows.add("ERROR", name, "-", o, ctx.retail_target(rrel[o])[1], "padding", "reloc", "a retail relocation outside every member")
    for o in sorted(hrel):
        if o not in covered_h:
            rows.add("ERROR", name, "-", o, "no relocation", "%s%s" % (hrel[o][0], "%+d" % hrel[o][1] if hrel[o][1] else ""), "reloc",
                     "a host relocation outside every pointer member")


_WORLDS = {}


def world_for(version, root, build):
    """one World per worker process: the symbol tables and the REL files are read once"""
    k = (version, str(root), str(build))
    if k not in _WORLDS:
        _WORLDS[k] = World(version, root, build)
    return _WORLDS[k]


INSN = re.compile(r"\*/\s+(\w+)\s*(.*)$")
INT_LOADS = ("lbz", "lhz", "lha", "lwz")
NODEST = ("st", "cmp", "mt", "tw", "ps_cmp", "fcmp", "dcb", "icb", "sync", "isync", "eieio")


def ro_loads(module, version, root, build, cache_dir=None):
    """{"lfd": set, "lfs": set, "int": set} of the PAL .rodata addresses the module's PAL text loads with lfd / lfs / lbz lhz lha lwz.
    Straight-line tracking, per function, of the registers that hold a rodata address (lis / addi of sym@ha / sym@l, then displacements,
    mr, copies); a call drops the volatile registers. Read from the dtk asm of the module (build/<version>/<module>/asm), so it is
    evidence the generator's typing can be held against. Cached on the names, sizes and times of the asm files and symbols.txt."""
    asm = build / module / "asm"
    symf = root / "config" / version / module / "symbols.txt"
    sig = hashlib.sha1(("\n".join(f"{f.name} {f.stat().st_size} {f.stat().st_mtime_ns}" for f in sorted(asm.glob("*.s")))).encode() + symf.read_bytes()
                       + Path(__file__).read_bytes()).hexdigest()
    cf = cache_dir / f"loads_{module}_{sig[:20]}.json" if cache_dir else None
    if cf and cf.exists():
        return {k: frozenset(v) for k, v in json.loads(cf.read_text()).items()}
    syms = {}
    for line in symf.read_text().splitlines():
        m = re.match(r"(\S+) = \.rodata:0x([0-9A-Fa-f]+);", line)
        if m:
            syms[m[1]] = int(m[2], 16)
    num = re.compile(r"-?(0x[0-9A-Fa-f]+|\d+)$")
    out = {"lfd": set(), "lfs": set(), "int": set()}
    for f in sorted(asm.glob("*.s")):
        regs = {}
        for line in f.read_text().splitlines():
            if line.startswith(".fn") or line.startswith(".endfn"):
                regs = {}
                continue
            m = INSN.search(line)
            if not m:
                continue
            op, args = m[1], [x.strip() for x in m[2].split(",")] if m[2] else []
            if op in ("bl", "bctrl", "blrl"):
                for r in ["r0"] + ["r%d" % i for i in range(3, 13)]:
                    regs.pop(r, None)
                continue
            if (op in ("lfd", "lfs") or op in INT_LOADS) and len(args) == 2:
                mm = re.match(r"(\S+?)\((r\d+)\)$", args[1])
                if mm:
                    d, base = mm[1], mm[2]
                    a = None
                    if d.endswith("@l") and d[:-2] in syms:
                        a = syms[d[:-2]]
                    elif num.match(d) and base in regs:
                        a = regs[base] + int(d, 0)
                    if a is not None:
                        out["int" if op in INT_LOADS else op].add(a)
                if op in INT_LOADS:
                    regs.pop(args[0], None)
                continue
            if not args or not re.match(r"r\d+$", args[0]) or op.startswith(NODEST):
                continue
            dest = args[0]
            if op in ("lis", "addis") and args[-1].endswith("@ha") and args[-1][:-3] in syms:
                regs[dest] = syms[args[-1][:-3]]
            elif op == "addi" and len(args) == 3 and args[2].endswith("@l") and args[2][:-2] in syms:
                regs[dest] = syms[args[2][:-2]]
            elif op == "addi" and len(args) == 3 and args[1] in regs and num.match(args[2]):
                regs[dest] = regs[args[1]] + int(args[2], 0)
            elif op == "mr" and len(args) == 2 and args[1] in regs:
                regs[dest] = regs[args[1]]
            else:
                regs.pop(dest, None)
    if cf:
        cache_dir.mkdir(parents=True, exist_ok=True)
        cf.write_text(json.dumps({k: sorted(v) for k, v in out.items()}))
    return {k: frozenset(v) for k, v in out.items()}


def check_fragment(task):
    """worker: the rows of one fragment (never raises: a failure is a row)"""
    frag, version, root, build, port, loads, cache_dir, use_cache, tool_sha, gcc_id = task
    rows = Rows(frag["source"])
    src, module = frag["source"], frag["module"]
    INCLUDES.clear()
    try:
        flags = gcc_flags(version, port)
        head = "\n".join([tool_sha, gcc_id, version, " ".join(flags), json.dumps(frag["ranges"]), frag["key"], module,
                          hashlib.sha1(json.dumps({k: sorted(v) for k, v in loads.items()}, sort_keys=True).encode()).hexdigest()]) + "\n"
        key0 = hashlib.sha1(head.encode() + (root / src).read_bytes()).hexdigest()
        ent_path = cache_dir / (key0 + ".json")
        if use_cache and ent_path.exists():
            ent = json.loads(ent_path.read_text())
            files = {**ent["deps"], **ent["retail"]}
            if all(Path(p).exists() and hashlib.sha1(Path(p).read_bytes()).hexdigest() == s for p, s in files.items()):
                return dict(rows=ent["rows"], objects=ent["objects"], cached=True)
        world = world_for(version, root, build)
        rel = world.rel(module)
        with tempfile.TemporaryDirectory() as td:
            o, deps = gcc_compile(src, version, root, port, td)
            host = Host(o)
        hs = {x.name: x for x in parse_objects(src, "aarch64-none-elf", version, root, False)}
        mws = parse_objects(src, "powerpc-none-eabi", version, root, True)
        table = world.tables[module]
        dtk = world.dtk_sizes(module)
        # --- the MWCC layout: the objects one after the other from the start of each section's range, resynchronised on the PAL address of
        # every object that has a symbol (so that one drifted object is one row, not one per later object)
        sim, pos = {}, {}
        explicit = frag["key"] == "pal_split"
        prev = None
        for mw in mws:
            sec = mw.section or (next(iter(frag["ranges"])) if len(frag["ranges"]) == 1 else None)
            sym = next((s for s in table.by_name.get(mw.name, []) if sec is None or s.sec == sec), None)
            if sym is not None and sec is None:
                sec = sym.sec
            if explicit and sec in frag["ranges"]:
                p = pos.get(sec, frag["ranges"][sec][0])
                addr = -(-p // mw.align) * mw.align
                if sym is not None:
                    if sym.addr != addr:
                        rows.add("ERROR", mw.name, "-", 0, "PAL symbol 0x%X" % sym.addr, "MWCC layout 0x%X" % addr, "layout",
                                 "the object is not at its PAL address: an earlier object's size or alignment drifted and every later object moves"
                                 + (f" (the object before it is {prev[0]}, MWCC sizeof 0x{prev[1]:X}, alignment {prev[2]})" if prev else ""))
                        addr = sym.addr
                    z = dtk.get(mw.name)
                    # the dtk object may be longer than the fragment's (a text cut before its NUL) or shorter (padding to the next
                    # object): only bytes past its end that are not zero are another object's, i.e. an overlap
                    if z is not None and mw.size > z and any(rel.read(REL_SEC[sec], addr + z, mw.size - z) or b"\1"):
                        rows.add("ERROR", mw.name, "-", 0, "dtk object size 0x%X" % z, "MWCC sizeof 0x%X" % mw.size, "layout",
                                 "sizeof of the MWCC branch is longer than the retail object and runs over non-zero bytes (a struct that holds a double is padded to a multiple of 8 unless pack(4))")
                sim[mw.name] = (sec, addr, mw.size)
                pos[sec] = addr + mw.size
                prev = (mw.name, mw.size, mw.align)
            elif sym is not None:
                sim[mw.name] = (sym.sec, sym.addr, mw.size)
        if explicit:
            for sec, p in pos.items():
                _lo, hi, al = frag["ranges"][sec]
                if p != hi and -(-p // al) * al != hi:   # the object file pads a section to its alignment (a unit's .rodata ends 4 mod 8 as 0x904C -> 0x9050)
                    rows.add("ERROR", "-", "-", 0, "range ends 0x%X" % hi, "objects end 0x%X" % p, "layout",
                             f"the objects of the fragment end {'short of' if p < hi else 'past'} the end of its pal_split range ({sec})")
        # --- bytes and relocations of every host object
        ctx = Ctx(world, module, sim)
        by_mw = {x.name: x for x in mws}
        views, retail_layout = [], None
        for name, (hdata, hrel) in host.objs.items():
            hso = hs.get(name)
            # a host branch that is another view of the retail bytes (a regional fragment's table put back together, a longer
            # array, an object only the host defines) with no pointer in it has the retail layout: its own members are compared
            # with the retail bytes over its whole extent (r900: such a host copy of USA values would pass unseen)
            plain = hso is not None and not any(l.kind == "p" for l in hso.leaves)
            view = plain and not explicit and name in by_mw and not same_leaves(by_mw[name].leaves, hso.leaves)
            # an object the MWCC branch does not define (r940: never compared in a pal_split fragment) is compared as a view too when
            # its name gives a retail address; retail_layout = the host branch laid out with 4-byte pointers, as retail holds it
            alone = None
            if hso is not None and name not in by_mw:
                if name not in sim:
                    hit = world.lookup(name, module)
                    if hit and hit[0] == module and hit[1] in DATA_SECS:
                        if retail_layout is None:
                            retail_layout = {x.name: x for x in parse_objects(src, "powerpc-none-eabi", version, root, False)}
                        if name in retail_layout:
                            sim[name] = (hit[1], hit[2], retail_layout[name].size)
                if name in sim:
                    if retail_layout is None:
                        retail_layout = {x.name: x for x in parse_objects(src, "powerpc-none-eabi", version, root, False)}
                    alone = retail_layout.get(name)
                view = alone is not None
            elif view and name not in sim:
                sym = next((x for x in table.by_name.get(name, []) if x.sec in DATA_SECS), None)
                if sym is not None:
                    sim[name] = (sym.sec, sym.addr, hso.size)
            view = view and name in sim and sim[name][0] in DATA_SECS
            if name not in by_mw and not view:
                rows.add("INFO", name, "-", 0, "-", "%d bytes" % len(hdata), "info", "host object with no object in the MWCC branch")
                continue
            if name not in sim:
                rows.add("INFO", name, "-", 0, "-", "%d bytes" % len(hdata), "info", "no PAL symbol and no layout position: not located in the retail data")
                continue
            sec, addr, size = sim[name]
            retail_side = alone if alone is not None else by_mw.get(name)
            if view:
                size = alone.size if alone is not None else hso.size
                views.append(name)
            rbytes = rel.read(REL_SEC[sec], addr, size)
            if hso is None or rbytes is None:
                rows.add("ERROR", name, "-", 0, "retail bytes %s:0x%X+%d" % (sec, addr, size), "unreadable", "layout",
                         "the retail address is outside the section of the REL" if hso is not None else "no host layout")
                continue
            rrel = {a - addr: v for (s, a), v in rel.relocs.items() if s == REL_SEC[sec] and addr <= a < addr + size}
            ol = {"lfd": set(), "lfs": set(), "int": set()}
            if sec == ".rodata":
                # an lfd read of two words that no lfs touches is a double (the generator's own rule); the word pair stays words in a
                # struct when the object base or the offset is 4 mod 8
                ol = {k: {a - addr for a in loads[k] if addr - (7 if k == "lfd" else 0) <= a < addr + size} for k in ol}
                ol["lfd"] = {o for o in ol["lfd"] if o not in ol["lfs"] and o + 4 not in ol["lfs"] and 0 <= o and (addr + o) % 8 == 0}
            n0 = len(rows.rows)
            if len(hdata) != hso.size:
                rows.add("ERROR", name, "-", 0, "size %d" % hso.size, "%d bytes in the object" % len(hdata), "layout", "the host object is not the size of its type")
            mw_leaves = retail_side.leaves if alone is not None or not view else hso.leaves
            compare_object(rows, ctx, name, (hdata, hrel), mw_leaves, hso.leaves, rbytes, rrel, ol,
                           "FZGX_" in hso.text, explicit and alone is None)
            if len(hdata) != size and len(rows.rows) == n0:
                ptrs = sum(l.count for l in retail_side.leaves if l.kind == "p")
                if ptrs:
                    rows.add("INFO", name, "-", 0, "size %d" % size, "size %d" % len(hdata), "info", "%d pointer member(s): 8 bytes on the host" % ptrs)
                elif len(hdata) > size and all(l.kind == "b" for l in retail_side.leaves):
                    rows.add("INFO", name, "-", 0, "size %d" % size, "size %d" % len(hdata), "info", "the string continues in the next retail object")
                else:
                    rows.add("ERROR", name, "-", 0, "size %d" % size, "size %d" % len(hdata), "layout",
                             "the host object has another size than the MWCC branch and no pointer member explains it")
        if views:
            rows.add("INFO", ",".join(views), "-", 0, "-", "%d object(s)" % len(views), "view",
                     "compared as a view: the host members against the retail bytes")
        for name in by_mw:
            if name not in host.objs and name in sim:
                rows.add("INFO", name, "-", 0, "-", "not defined for the host", "info", "MWCC only (another source defines it for the host)")
        depsha = {str(Path(d).resolve()): hashlib.sha1(Path(d).read_bytes()).hexdigest() for d in set(deps) | INCLUDES if Path(d).exists()}
        retsha = {str(p): hashlib.sha1(Path(p).read_bytes()).hexdigest() for p in world.used}
        for p in [root / "config" / version / module / "symbols.txt", root / "config" / version / "symbols.txt"]:
            depsha[str(p)] = hashlib.sha1(p.read_bytes()).hexdigest()
        if use_cache:
            cache_dir.mkdir(parents=True, exist_ok=True)
            tmp = ent_path.with_suffix(".tmp%d" % os.getpid())
            tmp.write_text(json.dumps(dict(rows=rows.rows, objects=len(host.objs), deps=depsha, retail=retsha)))
            tmp.replace(ent_path)
        return dict(rows=rows.rows, objects=len(host.objs), cached=False)
    except Exception as e:  # a failure of the tool is a row, never a pass
        rows.add("ERROR", "-", "-", 0, "-", "-", "tool", f"{type(e).__name__}: {e}")
        return dict(rows=rows.rows, objects=0, cached=False)


# ---- a region against the USA build: the same retail bytes must give the same host image ------------------------------------

def usa_twins(world, frags, version, root, port, outdir):
    """rows: an object of a fragment of `version` whose retail bytes are those of the USA object of the same name, but whose host
    image is not: the USA code compiled for the region reads it through the USA declaration (a table the region's copy types `u32[]`
    where USA has `u8[]` reaches the host byte-reversed; a retail comparison alone cannot see it, both images being a consistent
    host form of the same bytes). Objects whose retail bytes differ are the region's own data: the retail comparison judges them."""
    usa = World("GFZE01", root, root / "build" / "GFZE01")
    owner = {}
    for u in json.loads((root / "config/GFZE01/units.json").read_text()):
        if u.get("data") and not u.get("asm"):
            for sym in u.get("symbols", []):
                owner.setdefault((u["module"], sym), "src/" + (u.get("tu") or u["source"]))
    hosts, rows, n = {}, [], 0

    def host(src, ver):
        if (src, ver) not in hosts:
            d = Path(outdir) / f"{len(hosts)}"
            d.mkdir()
            hosts[src, ver] = Host(gcc_compile(src, ver, root, port, d)[0]).objs
        return hosts[src, ver]

    def target(w, rec):
        """a relocation target by name, comparable between two versions (the addresses differ)"""
        mid, tsec, add = rec
        mod = w.module_of_id(mid)
        tb = w.tables["dol" if mod is None else mod]
        sec = next((k for k, v in REL_SEC.items() if v == tsec), None)
        syms = tb.by_sec.get(sec, []) if mid else [x for v in tb.by_sec.values() for x in v]
        below = max((x for x in syms if x.addr <= add), key=lambda x: x.addr, default=None)
        return (mod, below.name, add - below.addr) if below else (mod, sec, add)

    def retail(w, module, name, size):
        """(bytes, {offset: relocation target}) of the object in the retail REL of `w`, or None"""
        for sym in w.tables[module].by_name.get(name, []):
            if sym.sec in DATA_SECS:
                r, n_ = w.rel(module), REL_SEC[sym.sec]
                relocs = {a - sym.addr: target(w, v) for (s_, a), v in r.relocs.items() if s_ == n_ and sym.addr <= a < sym.addr + size}
                return r.read(n_, sym.addr, size), relocs
        return None

    for f in frags:
        out = Rows(f.source)
        try:
            mine = host(f.source, version)
            for name, (data, rel) in mine.items():
                src = owner.get((f.module, name))
                if src is None or src == f.source:
                    continue
                theirs = host(src, "GFZE01").get(name)
                if theirs is None:
                    continue
                udata, urel = theirs
                size = min(len(data), len(udata))
                if rel or urel:
                    size = min(size, world.dtk_sizes(f.module).get(name, size))
                a, b = retail(world, f.module, name, size), retail(usa, f.module, name, size)
                if a is None or a != b:
                    continue
                n += 1
                skip = {o + i for r in (rel, urel) for o in r for i in range(8)}
                bad = [o for o in range(min(len(data), len(udata))) if o < size and o not in skip and data[o] != udata[o]]
                targets = {o: t for o, t in rel.items() if o < size} != {o: t for o, t in urel.items() if o < size}
                if bad or targets:
                    at = bad[0] & ~3 if bad else 0
                    out.add("ERROR", name, "-", at, "USA " + hx(udata[at:at + 8]), hx(data[at:at + 8]), "twin",
                            f"{len(bad)} byte(s) differ" + (", other relocations" if targets else "")
                            + f" from the host object of {src}, whose retail bytes are the same: the USA code reads another value here")
        except Exception as e:
            out.add("ERROR", "-", "-", 0, "-", "-", "tool", f"{type(e).__name__}: {e}")
        rows += out.rows
    return rows, n


# ---- selftest ---------------------------------------------------------------------------------------------------------------

SELFTEST_SOURCE = """unsigned int lbl_1_data_100[2] = {1, 2};
#ifndef __MWERKS__
/* host-only objects of a pal_split fragment: located by their PAL name, they must hold the retail values too (r940) */
unsigned int lbl_1_data_200[2] = {3, 999};
unsigned int lbl_1_data_210[2] = {5, 6};
void *lbl_1_data_300[2] = {lbl_1_data_100, 0};
void *lbl_1_data_310[2] = {lbl_1_data_200, 0};
unsigned int hostOnlyScratch[2] = {7, 7};
#endif
"""


def selftest(port):
    """check_fragment on a small fragment (the port's GCC and libclang), the retail side given in memory."""
    words = lambda *v: struct.pack(">%dI" % len(v), *v)  # noqa: E731
    data = {0x100: words(1, 2), 0x200: words(3, 4), 0x210: words(5, 6), 0x300: words(0, 0), 0x310: words(0, 0)}
    at = lambda name: types.SimpleNamespace(sec=".data", addr=int(name.rsplit("_", 1)[1], 16), name=name)  # noqa: E731

    class Retail(World):
        def __init__(self):
            names = ["lbl_1_data_%X" % a for a in (0x100, 0x200, 0x210, 0x300)]      # 0x310 is a dtk auto name: not listed
            table = types.SimpleNamespace(by_name={n: [at(n)] for n in names}, by_sec={".data": [at(n) for n in names]})
            self.tables, self.used, self.usa = {"m": table, "dol": types.SimpleNamespace(by_name={}, by_sec={})}, set(), {}
            relocs = {(5, 0x300): (1, 5, 0x200), (5, 0x310): (1, 5, 0x200)}        # both retail pointers go to lbl_1_data_200
            self.retail = types.SimpleNamespace(relocs=relocs, read=lambda sec, a, n: data.get(a, b"")[:n] if a in data else None)

        def rel(self, module):
            return self.retail

        def module_of_id(self, mid):
            return "m" if mid == 1 else None

        def dtk_sizes(self, module):
            return {}

    with tempfile.TemporaryDirectory(prefix="hostbytes_selftest_") as tmp:
        root = Path(tmp)
        for d in ("src", "include", "config/GFZP01/m"):
            (root / d).mkdir(parents=True)
        (root / "src/frag.c").write_text(SELFTEST_SOURCE)
        for p in ("config/GFZP01/symbols.txt", "config/GFZP01/m/symbols.txt"):
            (root / p).write_text("")
        build = root / "build/GFZP01"
        _WORLDS["GFZP01", str(root), str(build)] = Retail()
        frag = dict(source="src/frag.c", module="m", key="pal_split", ranges={".data": (0x100, 0x108, 4)})
        loads = {"lfd": frozenset(), "lfs": frozenset(), "int": frozenset()}
        res = check_fragment((frag, "GFZP01", root, build, port, loads, root / "cache", False, "selftest", "gcc"))
    errors = sorted((r["object"], r["kind"]) for r in res["rows"] if r["sev"] == "ERROR")
    want = [("lbl_1_data_200", "bytes"), ("lbl_1_data_300", "reloc")]
    bad = []
    if errors != want:
        bad.append(f"ERROR rows {errors}, expected {want}")
    if not any(r["sev"] == "INFO" and r["object"] == "hostOnlyScratch" for r in res["rows"]):
        bad.append("hostOnlyScratch (no retail address) is not reported as not compared")
    for b in bad:
        print("FAIL " + b)
    for r in res["rows"] if bad else []:
        print("  ", r["sev"], r["object"], r["member"], r["kind"], r["note"])
    print(f"hostbytes: --selftest: 2 checks, {len(bad)} failed")
    return 1 if bad else 0


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--selftest", action="store_true", help="the host-only objects of a fragment, on a synthetic retail side")
    ap.add_argument("--version", default="GFZP01")
    ap.add_argument("--source", action="append", nargs="+", default=[], help="fragment source file(s) (path or suffix), repeatable")
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--all-data", action="store_true")
    ap.add_argument("--info", action="store_true")
    ap.add_argument("--json")
    ap.add_argument("--jobs", type=int, default=min(8, os.cpu_count() or 1))
    ap.add_argument("--build", help="build/<version> directory (default: build/<version> of this checkout): config.yml, <module>/<module>.rel, <module>/obj")
    ap.add_argument("--port", default=os.environ.get("FZGX_PORT") or str(ROOT / ".fzgx/portable/port"))
    ap.add_argument("--no-cache", action="store_true")
    ap.add_argument("--known", help="a known file (tools/portable/hostbytes_known.json): its rows are listed with --info and do not fail --check; "
                                    "without the option every row fails --check")
    ap.add_argument("--strict", action="store_true", help="with --check, a KNOWN row whose verdict is `open` fails too (the state to reach: no open row)")
    ap.add_argument("--write-known", metavar="FILE", help="write the current problem rows as a known file (verdicts of the rows already known are kept)")
    a = ap.parse_args()
    if a.selftest:
        return selftest(a.port)
    root = ROOT
    build = Path(a.build).resolve() if a.build else root / "build" / a.version
    a.source = [x for g in a.source for x in g]
    # GFZJ01 has hardly any pal_split data: its data fragments are the regional_split ones
    frags = load_fragments(a.version, a.all_data or a.version == "GFZJ01", a.source, root)
    if not frags:
        print("hostbytes: no fragment selected (version %s%s)" % (a.version, ", " + " ".join(a.source) if a.source else ""))
        return 0
    if not (build / "config.yml").exists():
        print(f"hostbytes: {build}/config.yml is missing: run configure.py --version {a.version} && ninja first", file=sys.stderr)
        return 2
    # without the split's asm and objects the typing and size checks would silently find nothing
    for m in sorted({f.module for f in frags}):
        if not (build / m / "asm").is_dir() or not (build / m / "obj").is_dir():
            print(f"hostbytes: {build}/{m}/asm or obj is missing: run configure.py --version {a.version} && ninja first", file=sys.stderr)
            return 2
    dol = [e["source"] for e in json.loads((root / "config/GFZE01/regional_fragments.json").read_text())
           if a.version in e.get("matching_for", []) and e.get("data") and e["module"] == "main"]
    if dol and not a.source:
        print(f"hostbytes: not covered: {len(dol)} DOL data fragment(s) (no REL: main.dol has no relocations to compare pointers with)")
    tool_sha = hashlib.sha1(b"".join(Path(p).read_bytes() for p in (__file__, HERE / "_elfmini.py", HERE / "portflags.py", HERE / "portflags.json",
                                                                       HERE / "palsym.py"))).hexdigest()
    cache = root / ".fzgx/portable/hostbytes_cache"
    loads = {}
    for m in sorted({f.module for f in frags if ".rodata" in f.ranges}):
        try:
            loads[m] = ro_loads(m, a.version, root, build, cache if not a.no_cache else None)
        except Exception as e:
            print(f"hostbytes: the loads of the PAL text of {m} are unavailable ({type(e).__name__}: {e}); the lfd / lbz typing checks are skipped for it", file=sys.stderr)
            loads[m] = {"lfd": frozenset(), "lfs": frozenset(), "int": frozenset()}
    gcc_id = subprocess.run([str(gcc_paths()), "--version"], capture_output=True, text=True).stdout.splitlines()[0]
    tasks = [(dict(source=f.source, module=f.module, key=f.key, ranges=f.ranges), a.version, root, build, a.port, loads.get(f.module, {"lfd": frozenset(), "lfs": frozenset(), "int": frozenset()}),
              cache, not a.no_cache, tool_sha, gcc_id) for f in frags]
    if a.jobs > 1 and len(tasks) > 1:
        with concurrent.futures.ProcessPoolExecutor(max_workers=a.jobs) as ex:
            results = list(ex.map(check_fragment, tasks))
    else:
        results = [check_fragment(t) for t in tasks]
    allrows = [r for res in results for r in res["rows"]]
    ntwin = None
    if a.version != "GFZP01":       # GFZP01 data are its own typed C (pal_split); GFZJ01 copies of USA tables must read as USA's
        with tempfile.TemporaryDirectory() as td:
            trows, ntwin = usa_twins(world_for(a.version, root, build), frags, a.version, root, a.port, td)
        allrows += trows
    nobj = sum(res["objects"] for res in results)
    ncached = sum(res["cached"] for res in results)
    known = {}
    if a.known:
        if not Path(a.known).exists():
            print(f"hostbytes: --known {a.known}: no such file", file=sys.stderr)
            return 2
        for k in json.loads(Path(a.known).read_text())["rows"]:
            if k.get("version", "GFZP01") == a.version:     # a verdict on one version's bytes says nothing about another's
                known[(k["file"], k["object"], k["member"], k["kind"])] = k
    seen = set()
    for r in allrows:
        k = (r["file"], r["object"], r["member"], r["kind"])
        if r["sev"] == "ERROR" and k in known:
            r["sev"] = "KNOWN"
            r["note"] = (r["note"] + " " if r["note"] else "") + "[%s: %s]" % (known[k].get("verdict", "known"), known[k].get("why", ""))
            seen.add(k)
    ran = {f.source for f in frags}
    stale = sorted(k for k in set(known) - seen if k[0] in ran)
    if a.write_known:
        out = []
        if Path(a.write_known).exists():
            out += [k for k in json.loads(Path(a.write_known).read_text())["rows"] if k.get("version", "GFZP01") != a.version]
        for r in allrows:
            if r["sev"] in ("ERROR", "KNOWN"):
                k = (r["file"], r["object"], r["member"], r["kind"])
                old = known.get(k, {})
                row = dict(file=k[0], object=k[1], member=k[2], kind=k[3], verdict=old.get("verdict", "untriaged"), why=old.get("why", ""))
                if a.version != "GFZP01":
                    row["version"] = a.version
                out.append(row)
        out.sort(key=lambda d: (d["file"], d["object"], d["member"], d["kind"]))
        Path(a.write_known).write_text(json.dumps({"_doc": "hostbytes.py known rows: (file, object, member, kind) accepted with a verdict; "
                                                           "`untriaged` = reported by the tool, not yet judged", "rows": out}, indent=1) + "\n")
    errs = [r for r in allrows if r["sev"] == "ERROR"]
    infos = [r for r in allrows if r["sev"] in ("INFO", "KNOWN")]
    nknown = sum(r["sev"] == "KNOWN" for r in allrows)
    if errs or (a.info and infos):
        print("file\tobject\tmember\toffset\texpected\thost\tkind\tnote")
    for r in errs + (infos if a.info else []):
        print("\t".join([r["file"], r["object"], r["member"], "+0x%X" % r["offset"], str(r["expected"]), str(r["host"]),
                         "[%s%s]" % ("" if r["sev"] == "ERROR" else r["sev"] + " ", r["kind"]), r["note"]]))
    if a.json:
        Path(a.json).write_text(json.dumps(allrows, indent=1) + "\n")
    kinds = {}
    for r in errs:
        kinds[r["kind"]] = kinds.get(r["kind"], 0) + 1
    print(f"hostbytes: {a.version}: {len(frags)} fragment(s), {nobj} host object(s) ({ncached} fragment(s) from the cache): "
          f"{len(errs)} problem row(s)" + (" (" + ", ".join(f"{k} {v}" for k, v in sorted(kinds.items())) + ")" if kinds else "")
          + f", {nknown} known, {len(infos) - nknown} INFO row(s)" + ("" if a.info or not infos else " (--info lists them)")
          + (f"; {ntwin} object(s) compared with the USA object of the same retail bytes" if ntwin is not None else "")
          + (f"; {len(stale)} known row(s) no longer occur (stale: remove them from {Path(a.known).name})" if stale else ""))
    if stale and a.info:
        for k in stale:
            print("stale known row: " + " ".join(k))
    nopen = sum(r["sev"] == "KNOWN" and "[open:" in r["note"] for r in allrows)
    if a.check and a.strict and nopen:
        print(f"hostbytes: --strict: {nopen} known row(s) are still open")
    return 1 if (a.check and (errs or (a.strict and nopen))) else 0


if __name__ == "__main__":
    sys.exit(main())
