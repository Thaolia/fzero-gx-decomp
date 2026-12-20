"""Minimal ELF object reader for the portable tools (no readelf, no pyelftools): sections, symbols and RELA relocations of a
relocatable file, 32 or 64 bit, either byte order. Used by hostbytes.py (the retail PowerPC objects of the dtk split and the host
AArch64 objects of the port's GCC) and palsym.py."""
import struct
from pathlib import Path

STT_OBJECT, STT_SECTION = 1, 3
STB_LOCAL, STB_GLOBAL, STB_WEAK = 0, 1, 2
SHT_SYMTAB, SHT_RELA, SHT_NOBITS = 2, 4, 8


class Section:
    __slots__ = ("index", "name", "type", "flags", "offset", "size", "link", "info", "entsize", "align")


class Symbol:
    __slots__ = ("index", "name", "value", "size", "type", "bind", "shndx")


class Elf:
    def __init__(self, path):
        self.path = str(path)
        b = Path(path).read_bytes()
        if b[:4] != b"\x7fELF":
            raise ValueError(f"{path}: not an ELF file")
        self.b = b
        self.is64 = b[4] == 2
        e = ">" if b[5] == 2 else "<"
        self.endian = e
        if self.is64:
            shoff, = struct.unpack_from(e + "Q", b, 0x28)
            shentsize, shnum, shstrndx = struct.unpack_from(e + "HHH", b, 0x3A)
        else:
            shoff, = struct.unpack_from(e + "I", b, 0x20)
            shentsize, shnum, shstrndx = struct.unpack_from(e + "HHH", b, 0x2E)
        self.sections = []
        for i in range(shnum):
            o = shoff + i * shentsize
            s = Section()
            s.index = i
            if self.is64:
                (nm, s.type, s.flags, _addr, s.offset, s.size, s.link, s.info, s.align, s.entsize) = struct.unpack_from(e + "IIQQQQIIQQ", b, o)
            else:
                (nm, s.type, s.flags, _addr, s.offset, s.size, s.link, s.info, s.align, s.entsize) = struct.unpack_from(e + "IIIIIIIIII", b, o)
            s.name = nm
            self.sections.append(s)
        stro = self.sections[shstrndx].offset if self.sections else 0
        for s in self.sections:
            s.name = self._str(stro, s.name)
        self._symbols = None
        self._relocs = None

    def _str(self, base, off):
        end = self.b.index(b"\0", base + off)
        return self.b[base + off:end].decode("latin-1")

    def data(self, sec):
        s = self.sections[sec] if isinstance(sec, int) else sec
        return b"\0" * s.size if s.type == SHT_NOBITS else self.b[s.offset:s.offset + s.size]

    def find(self, name):
        return next((s for s in self.sections if s.name == name), None)

    @property
    def symbols(self):
        if self._symbols is None:
            self._symbols = []
            tab = next((s for s in self.sections if s.type == SHT_SYMTAB), None)
            if tab is not None:
                stro = self.sections[tab.link].offset
                n = tab.size // tab.entsize
                for i in range(n):
                    o = tab.offset + i * tab.entsize
                    y = Symbol()
                    y.index = i
                    if self.is64:
                        nm, info, _oth, y.shndx, y.value, y.size = struct.unpack_from(self.endian + "IBBHQQ", self.b, o)
                    else:
                        nm, y.value, y.size, info, _oth, y.shndx = struct.unpack_from(self.endian + "IIIBBH", self.b, o)
                    y.type, y.bind = info & 15, info >> 4
                    y.name = self._str(stro, nm) if nm else ""
                    if not y.name and y.type == STT_SECTION and y.shndx < len(self.sections):
                        y.name = self.sections[y.shndx].name
                    self._symbols.append(y)
        return self._symbols

    def relocs(self, sec_index):
        """[(offset, type, symbol index, addend)] of the RELA section that applies to section `sec_index`"""
        if self._relocs is None:
            self._relocs = {}
            for s in self.sections:
                if s.type != SHT_RELA:
                    continue
                out = self._relocs.setdefault(s.info, [])
                for i in range(s.size // s.entsize):
                    o = s.offset + i * s.entsize
                    if self.is64:
                        off, info, add = struct.unpack_from(self.endian + "QQq", self.b, o)
                        out.append((off, info & 0xFFFFFFFF, info >> 32, add))
                    else:
                        off, info, add = struct.unpack_from(self.endian + "IIi", self.b, o)
                        out.append((off, info & 0xFF, info >> 8, add))
        return self._relocs.get(sec_index, [])
