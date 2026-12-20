#!/usr/bin/env python3
"""Retail side of asmcheck.py: where a function, a symbol or a byte of a retail PAL/USA/JP executable is.

Read-only on the repository. Everything here is a function of
  config/<V>/config.yml            module names -> REL files (relative to orig/<V>/)
  config/<V>/<module>/symbols.txt  name -> section:offset (the DOL's is config/<V>/symbols.txt, absolute addresses)
  config/<V>/<module>/splits.txt   section order of a REL
  build/<V>/config.json            module ids and the live units (their objects name the asm files)
  build/<V>/<module>/asm/**.s      dtk's disassembly: the bounds of a function and its listing (names in it can be stale)
  orig/<V>/files/*.rel, sys/main.dol   the bytes

Names are never read from a suffix: `fn_8_2124` of PAL is at .text+0x24E0, `lbl_801A66B4` at 0x801A9B58. A name is looked up in
symbols.txt; only a name that symbols.txt does not have and that has the auto-name shape `fn_<module>_<section>_<HEX>` /
`lbl_<module>_<section>_<HEX>` (dtk's name of an unnamed symbol, which does carry the real offset) is decoded, and the tool says so.

Fake address space (the interpreter's, 32 bits): module M section S of a REL lives at 0x10000000 + ((M * 8 + S) << 22); the DOL at
its real addresses (0x80000000..); the stack at 0x70000000..0x70100000, the heap at 0x60000000.
"""
import bisect
import glob
import json
import os
import re
import struct

MASK = 0xFFFFFFFF
SEC_NAMES = {".text": 1, ".ctors": 2, ".dtors": 3, ".rodata": 4, ".data": 5, ".bss": 6}
SEC_BY_SHORT = {"text": 1, "ctors": 2, "dtors": 3, "rodata": 4, "data": 5, "bss": 6}
SEC_SHORT = {v: k for k, v in SEC_BY_SHORT.items()}
WINDOW_BITS = 22
STACK_TOP = 0x70100000
STACK_BASE = 0x70000000
HEAP_BASE = 0x60000000
HEAP_SIZE = 0x00100000
DOL_BASE = 0x80000000
DOL_SIZE = 0x01800000


class RetailError(Exception):
    pass


def base_of(mod, sec):
    """Fake address of byte 0 of section `sec` of REL `mod` (DOL: its real addresses, no section)."""
    return 0x10000000 + (((mod * 8) + sec) << WINDOW_BITS)


def window_of(addr):
    """(module, section) of a fake REL address, or None."""
    if not 0x10000000 <= addr < 0x10000000 + (64 << (WINDOW_BITS + 3)):
        return None
    w = (addr - 0x10000000) >> WINDOW_BITS
    return w >> 3, w & 7


class Region:
    __slots__ = ("start", "size", "data", "name", "module", "section")

    def __init__(self, start, size, data, name, module=None, section=None):
        self.start, self.size, self.name, self.module, self.section = start, size, name, module, section
        self.data = data if data is not None else bytearray(size)

    @property
    def end(self):
        return self.start + self.size


class Reloc:
    __slots__ = ("sec", "off", "type", "tmod", "tsec", "addend")

    def __init__(self, sec, off, typ, tmod, tsec, addend):
        self.sec, self.off, self.type, self.tmod, self.tsec, self.addend = sec, off, typ, tmod, tsec, addend


class Symbols:
    """symbols.txt of one module: name -> (section name, offset or absolute address, size or None, type or None)."""
    LINE = re.compile(r"^(\S+)\s*=\s*\.(\w+):0x([0-9A-Fa-f]+);\s*//(.*)$")

    def __init__(self, path):
        self.by_name = {}
        self.by_sec = {}
        if os.path.exists(path):
            for line in open(path, encoding="utf-8", errors="replace"):
                m = self.LINE.match(line.rstrip("\n"))
                if not m:
                    continue
                attrs = m.group(4)
                sz = re.search(r"size:0x([0-9A-Fa-f]+)", attrs)
                ty = re.search(r"type:(\w+)", attrs)
                ent = (m.group(2), int(m.group(3), 16), int(sz.group(1), 16) if sz else None, ty.group(1) if ty else None)
                self.by_name.setdefault(m.group(1), ent)
        for n, (sec, off, sz, ty) in self.by_name.items():
            self.by_sec.setdefault(sec, []).append((off, n, sz))
        for v in self.by_sec.values():
            v.sort()

    def at(self, sec, off):
        """(name, delta) of the symbol that starts at or before off in section sec, or None."""
        lst = self.by_sec.get(sec)
        if not lst:
            return None
        i = bisect.bisect_right([x[0] for x in lst], off) - 1
        if i < 0:
            return None
        return lst[i][1], off - lst[i][0]


class Module:
    """One REL (or the DOL): its sections as bytes with the data relocations applied, and all its relocation records."""

    def __init__(self, retail, name, mid, path):
        self.retail, self.name, self.id, self.path = retail, name, mid, path
        self.sections = {}      # index -> (bytearray, exec flag)
        self.relocs = []        # Reloc
        self.text_relocs = {}   # text offset -> Reloc (record offsets: branch at off, halfword at off+2)
        if path is None:
            return
        d = open(path, "rb").read()
        self.raw = d
        hid, nsec, secoff = struct.unpack(">I", d[0:4])[0], struct.unpack(">I", d[0xC:0x10])[0], struct.unpack(">I", d[0x10:0x14])[0]
        self.header_id = hid
        bss_size = struct.unpack(">I", d[0x20:0x24])[0]
        impoff, impsize = struct.unpack(">II", d[0x28:0x30])
        self.bss_section = d[0x33]
        self.bss_size = bss_size
        for i in range(1, nsec):
            o, ln = struct.unpack(">II", d[secoff + 8 * i:secoff + 8 * i + 8])
            if ln == 0:
                continue
            if (o & ~1) == 0:
                self.sections[i] = (bytearray(ln), False)
            else:
                self.sections[i] = (bytearray(d[o & ~1:(o & ~1) + ln]), bool(o & 1))
        if self.bss_section and self.bss_section not in self.sections and bss_size:
            self.sections[self.bss_section] = (bytearray(bss_size), False)
        self._parse_relocs(d, impoff, impsize)

    def _parse_relocs(self, d, impoff, impsize):
        for i in range(impsize // 8):
            tmod, ro = struct.unpack(">II", d[impoff + 8 * i:impoff + 8 * i + 8])
            p, sec, off = ro, None, 0
            while True:
                o2, t, s, a = struct.unpack(">HBBI", d[p:p + 8])
                p += 8
                if t == 203:
                    break
                if t == 202:
                    sec, off = s, 0
                    continue
                off += o2
                if t in (0, 201, 204):
                    continue
                self.relocs.append(Reloc(sec, off, t, tmod, s, a))
        for r in self.relocs:
            if r.sec == 1:
                self.text_relocs[r.off] = r

    def target(self, r):
        return r.addend & MASK if r.tmod == 0 else base_of(r.tmod, r.tsec) + r.addend

    def patch_data(self):
        """Pointer words of the data sections, as the loader writes them (R_PPC_ADDR32 only; others are code)."""
        for r in self.relocs:
            if r.type == 1 and r.sec in self.sections and r.sec != 1:
                buf = self.sections[r.sec][0]
                if r.off + 4 <= len(buf):
                    struct.pack_into(">I", buf, r.off, self.target(r) & MASK)


class Retail:
    def __init__(self, root, version, build_root=None):
        self.root = os.path.abspath(root)
        self.version = version
        self.build = os.path.join(build_root or os.path.join(self.root, "build"), version)
        self.config = os.path.join(self.root, "config", version)
        if not os.path.isdir(self.config):
            raise RetailError("no config/%s under %s" % (version, self.root))
        self.orig = os.path.join(self.root, "orig", version)
        self._mods = None
        self._syms = {}
        self._loaded = {}
        self._regions = {}
        self._cfg_modules()

    # ---- configuration ------------------------------------------------------------------------------------------------
    def _cfg_modules(self):
        txt = open(os.path.join(self.config, "config.yml"), encoding="utf-8").read()
        objs = re.findall(r"^- hash: \S+\n  name: (\S+)\n  object: (\S+)\n", txt, re.M)
        self.objects = dict(objs)
        self.ids = {}
        cj = os.path.join(self.build, "config.json")
        self.units = {}
        if os.path.exists(cj):
            j = json.load(open(cj))
            for m in j.get("modules", []):
                self.ids[m["name"]] = m["module_id"]
                self.units[m["name"]] = {u["object"]: u for u in m.get("units", [])}
            self.units["main"] = {u["object"]: u for u in j.get("units", [])}
        self.names_by_id = {v: k for k, v in self.ids.items()}
        self.names_by_id[0] = "main"
        self.ids["main"] = 0

    def module(self, name_or_id):
        name = self.names_by_id.get(name_or_id, name_or_id) if isinstance(name_or_id, int) else name_or_id
        if name in self._loaded:
            return self._loaded[name]
        if name == "main":
            m = Module(self, "main", 0, None)
        else:
            if name not in self.objects:
                raise RetailError("unknown module %r (config/%s/config.yml has %s)" % (name, self.version, ", ".join(sorted(self.objects))))
            p = os.path.join(self.orig, self.objects[name])
            if not os.path.exists(p):
                raise RetailError("%s is missing (orig/%s is read-only input)" % (p, self.version))
            m = Module(self, name, self.ids.get(name, None), p)
            if m.id is None:
                m.id = m.header_id
            m.patch_data()
        self._loaded[name] = m
        return m

    def symbols(self, name):
        if name not in self._syms:
            p = os.path.join(self.config, "symbols.txt") if name == "main" else os.path.join(self.config, name, "symbols.txt")
            self._syms[name] = Symbols(p)
        return self._syms[name]

    # ---- symbols -> addresses ---------------------------------------------------------------------------------------------
    def resolve(self, module, name):
        """(fake address, size or None) of symbol `name` of `module` ('main' = DOL), from symbols.txt only; None if it is not there.
        A name that symbols.txt does not have is NOT decoded from its suffix (`lbl_1_bss_96A` is at .bss+0x972 in PAL)."""
        s = self.symbols(module)
        if name not in s.by_name:
            return None
        sec, off, sz, _ = s.by_name[name]
        if module == "main":
            return off, sz
        return base_of(self.ids_of(module), SEC_NAMES["." + sec]) + off, sz

    def ids_of(self, module):
        if module == "main":
            return 0
        if module not in self.ids:
            raise RetailError("module %r has no id in build/%s/config.json" % (module, self.version))
        return self.ids[module]

    def sym_of(self, addr):
        """(symbol, delta, where) of a fake address: the symbols.txt symbol that starts at or before it, or None."""
        if addr >= DOL_BASE:
            s = self.symbols("main")
            best = None
            for sec in ("init", "text", "ctors", "dtors", "rodata", "data", "bss", "sdata", "sbss", "sdata2", "sbss2"):
                r = s.at(sec, addr)
                if r and (best is None or r[1] < best[1]):
                    best = r
            return (best[0], best[1], "main") if best else None
        w = window_of(addr)
        if w and w[0] in self.names_by_id:
            mod = self.names_by_id[w[0]]
            sec = SEC_SHORT.get(w[1])
            r = self.symbols(mod).at(sec, addr - base_of(*w)) if sec else None
            if r:
                return r[0], r[1], "%s .%s" % (mod, sec)
        return None

    def name_at(self, addr):
        """Readable name of a fake address: 'symbol+0xN (module section)' or the raw address."""
        r = self.sym_of(addr)
        if r:
            return "%s+%#x (%s)" % r if r[1] else "%s (%s)" % (r[0], r[2])
        w = window_of(addr)
        if w and w[0] in self.names_by_id and w[1] in SEC_SHORT:
            return "%s .%s+%#x" % (self.names_by_id[w[0]], SEC_SHORT[w[1]], addr - base_of(*w))
        return "%#x" % addr

    # ---- address space ------------------------------------------------------------------------------------------------------
    def region_for(self, addr):
        """Region that holds addr, loaded on first use, or None."""
        if addr >= DOL_BASE:
            if addr >= DOL_BASE + DOL_SIZE:
                return None
            return self._dol_region()
        if HEAP_BASE <= addr < HEAP_BASE + HEAP_SIZE:
            return self._plain("heap", HEAP_BASE, HEAP_SIZE)
        if STACK_BASE <= addr < STACK_TOP:
            return self._plain("stack", STACK_BASE, STACK_TOP - STACK_BASE)
        w = window_of(addr)
        if not w:
            return None
        mid, sec = w
        if mid not in self.names_by_id or sec == 0 or sec > 7:
            return None
        key = ("sec", mid, sec)
        if key in self._regions:
            return self._regions[key]
        mod = self.module(mid)
        if sec not in mod.sections:
            return None
        buf = mod.sections[sec][0]
        reg = Region(base_of(mid, sec), len(buf), buf, "%s .%s" % (mod.name, SEC_SHORT.get(sec, sec)), mid, sec)
        self._regions[key] = reg
        return reg

    def _plain(self, name, start, size):
        key = ("plain", name)
        if key not in self._regions:
            self._regions[key] = Region(start, size, None, name)
        return self._regions[key]

    def _dol_region(self):
        key = ("dol",)
        if key in self._regions:
            return self._regions[key]
        p = os.path.join(self.orig, "sys", "main.dol")
        reg = Region(DOL_BASE, DOL_SIZE, None, "main.dol")
        if os.path.exists(p):
            d = open(p, "rb").read()
            offs = struct.unpack(">18I", d[0x00:0x48])
            addrs = struct.unpack(">18I", d[0x48:0x90])
            sizes = struct.unpack(">18I", d[0x90:0xD8])
            for o, a, s in zip(offs, addrs, sizes):
                if s and DOL_BASE <= a and a + s <= DOL_BASE + DOL_SIZE:
                    reg.data[a - DOL_BASE:a - DOL_BASE + s] = d[o:o + s]
        else:
            reg.name = "main.dol (missing: zeros)"
        self._regions[key] = reg
        return reg

    def reset_regions(self):
        self._regions = {}

    # ---- function location --------------------------------------------------------------------------------------------------
    ASM_FN = re.compile(r"^# \.text:0x[0-9A-Fa-f]+ \| 0x([0-9A-Fa-f]+) \| size: 0x([0-9A-Fa-f]+)\n\.fn (\S+), \w+\n", re.M)
    ASM_LINE = re.compile(r"^/\* ([0-9A-F]{8}) [0-9A-F]{8}\s+((?:[0-9A-F]{2} ?){4}) \*/\t(.*)$")

    def locate(self, module, name):
        """Function `name` of REL `module`: dict(start (text offset), size, words, asm {offset: text}, source, unit, how)."""
        info = {"name": name, "module": module}
        asm_dir = os.path.join(self.build, module, "asm")
        found = None
        live = []
        marker = "build/%s/" % self.version
        for obj, u in self.units.get(module, {}).items():
            if marker not in obj:
                continue
            f = os.path.join(self.build, re.sub(r"/obj/", "/asm/", obj.split(marker, 1)[1], count=1)[:-2] + ".s")
            if os.path.exists(f):
                live.append((f, u))
        if not live:
            raise RetailError("build/%s/config.json lists no unit of module %s with an asm file under %s" % (self.version, module, asm_dir))
        for f, u in live:
            t = open(f, encoding="utf-8", errors="replace").read()
            if "\n.fn %s," % name not in t:
                continue
            for m in self.ASM_FN.finditer(t):
                if m.group(3) == name:
                    found = (f, t, m, u)
                    break
            if found:
                break
        syms = self.symbols(module)
        start = size = None
        if name in syms.by_name:
            sec, off, sz, ty = syms.by_name[name]
            if sec != "text":
                raise RetailError("%s is in .%s, not .text" % (name, sec))
            start, size = off, sz
            info["how"] = "symbols.txt"
        if found:
            f, t, m, unit = found
            a_start, a_size = int(m.group(1), 16), int(m.group(2), 16)
            if start is not None and start != a_start:
                raise RetailError("%s: symbols.txt says .text+%#x, the asm says .text+%#x (%s)" % (name, start, a_start, f))
            if start is None:
                info["how"] = "asm (not in symbols.txt)"
            start, size = a_start, a_size
            end = t.index("\n.endfn %s" % name, m.end())
            info["asm"] = {}
            for line in t[m.end():end].split("\n"):
                lm = self.ASM_LINE.match(line)
                if lm:
                    info["asm"][int(lm.group(1), 16)] = (lm.group(3).strip(), bytes.fromhex(lm.group(2).replace(" ", "")))
            info["source"] = os.path.relpath(f, self.build)
            info["unit"] = unit["name"]
        elif start is None:
            raise RetailError("function %r is in neither config/%s/%s/symbols.txt nor an asm file of build/%s/%s/asm (the asm tree is "
                              "build/<V>/<module>/asm; --build-root names another one)" % (name, self.version, module, self.version, module))
        if size is None:
            raise RetailError("%s: no size (symbols.txt has none and there is no asm listing under build/%s/%s/asm)" % (name, self.version, module))
        mod = self.module(module)
        buf = mod.sections[1][0]
        if start + size > len(buf):
            raise RetailError("%s: .text+%#x..%#x is outside the section" % (name, start, start + size))
        info["start"], info["size"] = start, size
        info["words"] = struct.unpack(">%dI" % (size // 4), bytes(buf[start:start + size]))
        if "asm" in info:
            for off, (txt, b) in info["asm"].items():
                i = (off - start) // 4
                if not 0 <= i < size // 4 or struct.pack(">I", info["words"][i]) != b:
                    raise RetailError("%s: the asm listing and %s disagree at .text+%#x (%s)" % (name, mod.path, off, txt))
        return info
