#!/usr/bin/env python3
"""Codemod: layout-scaffolding copies of retail objects -> views of the owning object outside MWCC.

To match, blocks define private copies of retail objects (`fn_X__fn_X_fzgx_obj_lbl_M_SEC_ADDR`,
`fn_X__lbl_M_SEC_ADDR__fzgx_offset_N`, `lbl_M_SEC_ADDR__fzgx_offset_N`, ...: a name containing
`fzgx` that ends in `lbl_M_SEC_ADDR[__fzgx_offset_HEX]`, never a `fzgx_pool_*` primer; or a name
without the marker of the form `<function>__lbl_M_SEC_ADDR`, e.g. `fn_1_ECC__lbl_1_bss_968`). The
matching build binds each copy to its retail address; any other compiler links them as separate
storage.
For each SAFE copy definition `T name[DIMS];` (or `T name;`) this rewrites

    #ifdef __MWERKS__
    T name[DIMS];                       <- the original text, unchanged
    #else
    FZGX_OWNER(OWNER);
    #define name (*(T (*)[DIMS])(OWNER__fzgx_owner + 0xOFF))
    #endif

where OWNER is the retail symbol (config/GFZE01/<module>/symbols.txt) containing ADDR + N and OFF
the copy's offset in it (include/fzgx_interior.h). A copy is safe when OWNER has exactly one
non-static C definition outside MWCC that is not itself a copy, both types are free of pointers,
`long` and `long double` (checked on the types, recursively), sizeof(OWNER) is its retail size and
sizeof(copy) its PowerPC size on devkitA64 GCC (measured by compiling a probe per source file),
the copy fits inside OWNER, is at file scope, is declared alone, every
definition of the name in the file is rewritten the same way, the file does not otherwise
declare or use the name before its definition, and no other file refers to it.
PowerPC sizes come from libclang with a powerpc-eabi target. A copy with an initializer passes the
same checks and its initial bytes are then compared with the owner's at the copy's offset (both read
from the devkitA64 probe objects): equal and writable, it is aliased; equal and read-only (`const`),
it is left as it is and reported as a kept read-only duplicate; different, it is aliased only when
its unit's `pool` mapping in units.json rebinds the name to that owner and offset (the matching build
then never uses its bytes: a layout primer such as `= {1}`), and refused otherwise.
A copy that nothing reaches outside MWCC needs no owner, type or size check (r810):
  - dropped: no reference at all (a later `#define copy OTHER` redirects its uses, or nothing uses it): the definition
    is wrapped in `#ifdef __MWERKS__ ... #endif` and is no storage elsewhere;
  - sink: every reference is inside a static function that nothing calls (a layout primer, `s = *(u8 *)&copy`): the
    owner must still have one C definition, and the view is the same `#define`; the byte offset is the PowerPC one, which
    on LP64 may not be a member of the owner (nothing ever executes it), so the replacement carries a comment saying so.
Everything else is reported.

Run from the decomp root with the system python3:
  python3 tools/portable/scaffold_alias.py [--apply] [--only SUBSTRING] [--jobs N]
      [--exclude-file src/PATH.c]... [--exclude-range MODULE_NO:SECTION:START-END]...
      [--json OUT.json] [--md OUT.md] [--port PORT_ROOT] [--probe-dir DIR] [--preview DIR]
Dry run by default (--preview DIR writes the rewritten files under DIR); --apply writes them in place. A file that libclang or GCC cannot parse cleanly
is skipped and reported. Then verify with tools/portable/mwcc_objs.py (docs/PORTABLE_TYPES.md).
"""
import collections
import concurrent.futures
import json
import os
import re
import subprocess
import sys
if __name__ == "__main__":      # r10: an audit that ignored --help ran in full (a __main__ block: not in the cache digest)
    if "-h" in sys.argv[1:] or "--help" in sys.argv[1:]:
        print(__doc__ or "usage: see the header of %s" % sys.argv[0])
        sys.exit(0)
import tempfile
from pathlib import Path

import clang.cindex as ci

import _clang
import portflags
from _clang import K, ROOT, scan, source_files

SCAFFOLD = re.compile(r"(?:^|_)(?:fzgx_obj_)?lbl_(\d+)_(bss|data|rodata|sdata|sbss|sdata2|sbss2)_([0-9A-F]+)"
                      r"(?:__fzgx_offset_([0-9A-Fa-f]+))?$")
SYMBOL_LINE = re.compile(r"^(\S+) = (\.\w+):0x([0-9A-Fa-f]+); //(.*)$")
UNSAFE = {ci.TypeKind.POINTER: "pointer", ci.TypeKind.BLOCKPOINTER: "pointer",
          ci.TypeKind.MEMBERPOINTER: "pointer", ci.TypeKind.LONG: "long", ci.TypeKind.ULONG: "long",
          ci.TypeKind.LONGDOUBLE: "long double", ci.TypeKind.INCOMPLETEARRAY: "incomplete array",
          ci.TypeKind.VARIABLEARRAY: "variable array", ci.TypeKind.FUNCTIONPROTO: "function",
          ci.TypeKind.FUNCTIONNOPROTO: "function"}
# `<function>__lbl_M_SEC_ADDR`: a per-block copy named without an fzgx marker (fn_1_ECC__lbl_1_bss_968).
OWNED_COPY = re.compile(r"^\w+?__lbl_\d+_[a-z0-9]+_[0-9A-F]+$")
INTERIOR = '#include "fzgx_interior.h"'
DEVKIT = Path(os.environ.get("DEVKITA64", "/opt/devkitpro/devkitA64")) / "bin"


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


def opts(name):
    return [sys.argv[i + 1] for i, a in enumerate(sys.argv) if a == name and i + 1 < len(sys.argv)]


def is_copy(name):
    return ("fzgx" in name or OWNED_COPY.match(name) is not None) and "fzgx_pool" not in name \
        and SCAFFOLD.search(name) is not None


def copy_address(name):
    m = SCAFFOLD.search(name)
    return int(m[1]), "." + m[2], int(m[3], 16) + (int(m[4], 16) if m[4] else 0)


def unsafe_reason(t, depth=0):
    """Why a type's bytes do not mean the same on PowerPC and LP64, or None."""
    t = t.get_canonical()
    if t.kind in UNSAFE:
        return UNSAFE[t.kind]
    if t.kind == ci.TypeKind.CONSTANTARRAY:
        return unsafe_reason(t.element_type, depth)
    if t.kind == ci.TypeKind.RECORD:
        if depth > 32:
            return "recursive type"
        fields = list(t.get_fields())
        if not fields and t.get_size() < 0:
            return "incomplete type"
        for f in fields:
            r = unsafe_reason(f.type, depth + 1)
            if r:
                return f"{r} (field {f.spelling})"
    return None


def read_only(t):
    # The canonical type of `const T x[N]` may carry the const on the array or on its element.
    t = t.get_canonical()
    while t.kind == ci.TypeKind.CONSTANTARRAY and not t.is_const_qualified():
        t = t.element_type.get_canonical()
    return t.is_const_qualified()


def scalar_layout(t, depth=0):
    """Byte-order layout of a pointer-free type on the target: ("s", size) for a scalar,
    ("a", count, element size, element layout), ("r", [(offset, layout)...]) for a struct;
    None when it cannot be described (union, bit-field, incomplete)."""
    t = t.get_canonical()
    if t.kind == ci.TypeKind.CONSTANTARRAY:
        e = scalar_layout(t.element_type, depth)
        return e and ("a", t.element_count, t.element_type.get_size(), e)
    if t.kind == ci.TypeKind.RECORD:
        decl = t.get_declaration()
        if depth > 32 or decl.kind != K.STRUCT_DECL:
            return None
        out = []
        for f in t.get_fields():
            if f.is_bitfield():
                return None
            sub = scalar_layout(f.type, depth + 1)
            if sub is None:
                return None
            out.append((f.get_field_offsetof() // 8, sub))
        return ("r", out)
    size = t.get_size()
    return ("s", size) if size > 0 else None


def swap_order(data, layout, base=0, out=None):
    """`data` with every scalar of `layout` (placed at `base`) byte-reversed."""
    out = bytearray(data) if out is None else out
    kind = layout[0]
    if kind == "s":
        if base + layout[1] <= len(out):
            out[base:base + layout[1]] = out[base:base + layout[1]][::-1]
    elif kind == "a":
        if layout[3] != ("s", 1):
            for i in range(layout[1]):
                swap_order(data, layout[3], base + i * layout[2], out)
    else:
        for off, sub in layout[1]:
            swap_order(data, sub, base + off, out)
    return bytes(out)


def view_type(t):
    """(element type spelling, [dims]) of a declared type; dims empty for a scalar."""
    dims = []
    while t.kind == ci.TypeKind.CONSTANTARRAY:
        dims.append(t.element_count)
        t = t.element_type
    return t.spelling, dims


def access_mode(r, name):
    """How the copy `name` is reached outside MWCC in file result `r`: "drop" (no reference at all: the matching
    build's `#define`s redirect its uses, or nothing uses it), "sink" (every reference is inside a static function
    that nothing calls: a layout primer, dead code outside MWCC), or None (the copy is really used)."""
    refs = [o for n, o, _, _ in r["refs"] if n == name]
    if not refs:
        return "drop"
    dead = [(a, b) for fn, st, a, b in r["funcs"] if st and not any(
        n == fn and not a <= o <= b for n, o in r["fnrefs"])]
    return "sink" if all(any(a <= o <= b for a, b in dead) for o in refs) else None


def has_initializer(cur):
    depth = 0
    for tok in cur.get_tokens():
        s = tok.spelling
        if s in "([{":
            depth += 1
        elif s in ")]}":
            depth -= 1
        elif s == "=" and depth == 0:
            return True
    return False


def has_asm_label(cur):
    """`T name __asm__("symbol") = ...`: the definition IS the retail symbol, whatever its C name says."""
    return any(tok.spelling in ("__asm__", "__asm", "asm") for tok in cur.get_tokens())


def host_only(text, offset):
    """True when `offset` lies in text only a compiler other than MWCC reads (`#ifndef __MWERKS__`, or the `#else` of
    `#ifdef __MWERKS__`): wrapping a definition there in `#ifdef __MWERKS__` would delete it."""
    stack = []
    for line in text[:offset].splitlines():
        m = re.match(r"\s*#\s*(ifdef|ifndef|if|elif|else|endif)\b\s*(.*)", line)
        if not m:
            continue
        d, arg = m.groups()
        if d in ("ifdef", "ifndef", "if"):
            kind = "other"
            if "__MWERKS__" in arg:
                kind = "nomw" if d == "ifndef" or "!defined" in arg or arg.startswith("!") else "mw"
            stack.append(kind)
        elif d == "else" and stack and stack[-1] in ("mw", "nomw"):
            stack[-1] = "nomw" if stack[-1] == "mw" else "mw"
        elif d == "endif" and stack:
            stack.pop()
    return "nomw" in stack


def per_file(tu, path):
    """Every variable definition and every use of a copy name in `path` itself (pickled)."""
    errors = [f"{d.location.line}: {d.spelling}" for d in tu.diagnostics
              if d.severity >= ci.Diagnostic.Error and d.location.file is not None
              and d.location.file.name == path]
    errors += [d.spelling for d in tu.diagnostics if d.severity >= ci.Diagnostic.Error
               and (d.location.file is None or d.location.file.name != path)][:3]
    defs, decls, refs, funcs, fnrefs = [], [], [], [], []
    for c in tu.cursor.walk_preorder():
        loc = c.location
        if loc.file is None or loc.file.name != path:
            continue
        if c.kind == K.FUNCTION_DECL and c.is_definition():
            funcs.append((c.spelling, c.storage_class == ci.StorageClass.STATIC, c.extent.start.offset,
                          c.extent.end.offset))
        elif c.kind == K.DECL_REF_EXPR and c.referenced is not None and c.referenced.kind == K.FUNCTION_DECL:
            fnrefs.append((c.spelling, loc.offset))
        if c.kind == K.VAR_DECL:
            name = c.spelling
            file_scope = c.semantic_parent is not None and c.semantic_parent.kind == K.TRANSLATION_UNIT
            # libclang calls a tentative definition (`T x;` at file scope) a declaration.
            if c.storage_class == ci.StorageClass.EXTERN and not c.is_definition():
                if is_copy(name):
                    decls.append((name, c.extent.start.offset, c.extent.start.line))
                continue
            if not file_scope and not is_copy(name):
                continue
            spelled, dims = view_type(c.type)
            defs.append({
                "name": name, "line": loc.line, "start": c.extent.start.offset, "end": c.extent.end.offset,
                "file_scope": file_scope, "static": c.storage_class == ci.StorageClass.STATIC,
                "init": has_initializer(c), "asm": has_asm_label(c), "ro": read_only(c.type), "type": c.type.spelling,
                "layout": scalar_layout(c.type) if file_scope else None, "elem": spelled, "dims": dims,
                "unsafe": unsafe_reason(c.type), "size": c.type.get_size(),
                "copy": is_copy(name), "macro": c.extent.start.file is None
                or c.extent.start.file.name != path})
        elif c.kind == K.DECL_REF_EXPR and is_copy(c.spelling):
            ref = c.referenced
            local = ref is not None and ref.location.file is not None and ref.location.file.name == path
            refs.append((c.spelling, loc.offset, loc.line, local))
    return {"path": path, "errors": errors[:5], "defs": defs, "decls": decls, "refs": refs, "funcs": funcs,
            "fnrefs": fnrefs}


def ppc_sizes(tu, path):
    out = {}
    for c in tu.cursor.walk_preorder():
        if (c.kind == K.VAR_DECL and c.location.file is not None and c.location.file.name == path
                and (c.is_definition() or c.storage_class != ci.StorageClass.EXTERN)):
            out.setdefault(c.spelling, c.type.get_size())
    return path, out


def retail_symbols():
    """(module number, section) -> sorted [(start, size, name)] of objects; module number from the
    `lbl_M_` names each module's symbols.txt carries."""
    table = collections.defaultdict(list)
    for p in sorted((ROOT / "config/GFZE01").glob("*/symbols.txt")):
        text = p.read_text(errors="replace")
        nums = collections.Counter(re.findall(r"^lbl_(\d+)_", text, re.M))
        if not nums:
            continue
        mod = int(nums.most_common(1)[0][0])
        for line in text.splitlines():
            m = SYMBOL_LINE.match(line)
            if not m:
                continue
            attrs = dict(a.split(":", 1) for a in m[4].split() if ":" in a)
            size = int(attrs.get("size", "0"), 16)
            if attrs.get("type") == "object" and size:
                table[(mod, m[2])].append((int(m[3], 16), size, m[1], p.parent.name))
    for v in table.values():
        v.sort()
    return table


POOL_SECTION = re.compile(r"^\.\.\.(\w+)\.\d+$")


def pool_bindings():
    """From every unit's `pool` mapping in units.json, whose relocations the matching build rebinds
    to retail objects (tools/fzgx/poolfix.py), so that the bound objects' own bytes never reach the
    retail executables: {(source file, symbol): (retail symbol, offset)} for named symbols, and
    {(source file, function): (unit, {section: (retail symbol, offset)})} for a unit's anonymous
    sections (`...data.0`), which carry every object the unit defines in that section."""
    names, sections = {}, {}
    for u in json.loads((ROOT / "config/GFZE01/units.json").read_text()):
        f = "src/" + (u.get("tu") or u.get("source", ""))
        secs = collections.defaultdict(list)
        for name, target in (u.get("pool") or {}).items():
            sym, _, off = target.partition("+")
            m = POOL_SECTION.match(name)
            if m:
                secs["." + m[1]].append((sym, int(off, 16) if off else 0))
            else:
                names[(f, name)] = (sym, int(off, 16) if off else 0)
        bound = {s: v[0] for s, v in secs.items() if len(v) == 1}
        for fn in u.get("symbols") or ():
            sections[(f, fn)] = (u, bound)
    return names, sections


def block_function(name):
    """The function whose block defines a per-block copy (`fn_X__...`, `fn_X_fzgx_obj_...`)."""
    m = re.match(r"(.+?)(?:__|_fzgx_obj_)", name)
    return m[1] if m else None


def elf32be_symbols(path):
    """name -> (section name, value) of the defined symbols of a big-endian ELF32 object."""
    import struct
    data = Path(path).read_bytes()
    if data[:4] != b"\x7fELF" or data[4] != 1 or data[5] != 2:
        return {}
    shoff, = struct.unpack_from(">I", data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", data, 0x2E)
    secs = [struct.unpack_from(">IIIIIIIIII", data, shoff + i * shentsize) for i in range(shnum)]
    def cstr(base, off):
        return data[base + off:data.index(b"\0", base + off)].decode(errors="replace")
    names = [cstr(secs[shstrndx][4], s[0]) for s in secs]
    out = {}
    for s in secs:
        if s[1] != 2:
            continue
        for k in range(s[5] // s[9]):
            st_name, st_value, _, _, _, st_shndx = struct.unpack_from(">IIIBBH", data, s[4] + k * s[9])
            if 0 < st_shndx < len(secs):
                out[cstr(secs[s[6]][4], st_name)] = (names[st_shndx], st_value)
    return out


def mwcc_section_offsets(job):
    """Compile one unit as the matching build does, before its pool mapping is applied, and return
    (unit source, name -> (section, offset)) for `names`; an empty map when it does not compile."""
    u, tu_text, names, probe_dir = job
    sys.path.insert(0, str(ROOT / "tools"))
    from fzgx import tufile
    import mwcc_objs
    d = Path(tempfile.mkdtemp(prefix="mwcc_", dir=probe_dir)) / Path(u["source"]).parent
    d.mkdir(parents=True, exist_ok=True)
    src = d / Path(u["source"]).name
    src.write_text(tufile.units_gen_text(tufile.parse(tu_text), u["symbols"]) if u.get("tu") else tu_text)
    mw = u.get("mw_version") or ("GC/1.2.5n" if u["module"] == "main" else "GC/1.3.2")
    r = subprocess.run([str(ROOT / "build/tools/wibo"), str(ROOT / f"build/compilers/{mw}/mwcceppc.exe"),
                        *mwcc_objs.flags_for(u), "-c", str(src), "-o", str(d)],
                       capture_output=True, text=True, errors="replace", cwd=ROOT)
    obj = d / (src.stem + ".o")
    syms = elf32be_symbols(obj) if r.returncode == 0 and obj.exists() else {}
    return u["source"], {n: syms[n] for n in names if n in syms}


def owner_of(table, mod, sec, addr):
    hits = [s for s in table.get((mod, sec), ()) if s[0] <= addr < s[0] + s[1]]
    return hits


def gcc_cmd(port, out):
    return [str(DEVKIT / "aarch64-none-elf-gcc")] + portflags.gcc_flags("aarch64", "GFZE01", port=port) + [
        "-I", str(ROOT / "include"), "-I", str(ROOT / "build/GFZE01/include"), "-c", "-o", str(out)]


def elf_object_bytes(path, names):
    """name -> initial bytes of each defined data symbol in a little-endian ELF64 relocatable object
    (zeros for .bss and common symbols); None when the symbol is absent or has relocations."""
    import struct
    data = Path(path).read_bytes()
    if data[:4] != b"\x7fELF" or data[4] != 2 or data[5] != 1:
        return {n: None for n in names}
    shoff, = struct.unpack_from("<Q", data, 0x28)
    shentsize, shnum = struct.unpack_from("<HH", data, 0x3A)
    secs = [struct.unpack_from("<IIQQQQIIQQ", data, shoff + i * shentsize) for i in range(shnum)]
    relocated = set()
    for s in secs:
        if s[1] in (4, 9) and s[5]:  # SHT_RELA / SHT_REL: target section in sh_info
            for k in range(s[5] // s[9]):
                off, = struct.unpack_from("<Q", data, s[4] + k * s[9])
                relocated.add((s[7], off))
    out = {n: None for n in names}
    for s in secs:
        if s[1] != 2:  # SHT_SYMTAB
            continue
        strtab = secs[s[6]]
        for k in range(s[5] // s[9]):
            st_name, st_info, _, st_shndx, st_value, st_size = struct.unpack_from("<IBBHQQ", data, s[4] + k * s[9])
            end = data.index(b"\0", strtab[4] + st_name)
            name = data[strtab[4] + st_name:end].decode(errors="replace")
            if name not in out or (st_info & 0xF) != 1 or st_shndx == 0:
                continue
            if st_shndx == 0xFFF2 or (st_shndx < len(secs) and secs[st_shndx][1] == 8):  # common / NOBITS
                out[name] = bytes(st_size)
            elif st_shndx < len(secs):
                if any((st_shndx, o) in relocated for o in range(st_value, st_value + st_size)):
                    continue
                base = secs[st_shndx][4] + st_value
                out[name] = data[base:base + st_size]
    return out


def gcc_probe(job):
    """sizeof(name) on devkitA64 for each name, from one probe compile of the source file, and the
    initial bytes of the names in `keep` (referenced so that GCC emits them)."""
    path, names, port, probe_dir, keep = job
    names = sorted(names)
    keep = sorted(keep)
    fd, src = tempfile.mkstemp(suffix=".c", dir=probe_dir)
    obj = src[:-2] + ".o"
    with os.fdopen(fd, "w") as f:
        f.write(f'#include "{path}"\n')
        for i, n in enumerate(names):
            f.write(f"char fzgx_probe_{i}[sizeof({n})] = {{1}};\n")
        for i, n in enumerate(keep):
            f.write(f"const void *fzgx_keep_{i} = (const void *)&{n};\n")
    r = subprocess.run(gcc_cmd(port, obj) + [src], capture_output=True, text=True, errors="replace")
    sizes, err, init = {}, None, {}
    if r.returncode:
        err = (r.stderr.strip().splitlines() or ["gcc failed"])[0][:300]
    else:
        nm = subprocess.run([str(DEVKIT / "aarch64-none-elf-nm"), "-P", "-S", obj],
                            capture_output=True, text=True).stdout
        for line in nm.splitlines():
            p = line.split()
            if len(p) >= 4 and p[0].startswith("fzgx_probe_"):
                sizes[names[int(p[0][11:])]] = int(p[3], 16)
        init = elf_object_bytes(obj, keep) if keep else {}
    for f in (src, obj):
        if os.path.exists(f):
            os.unlink(f)
    return path, sizes, err, init


def rel(path):
    return str(Path(path).resolve().relative_to(ROOT))


def statement_region(text, d):
    """(region start, region end, problem) of the full lines holding one definition."""
    start, end = d["start"], d["end"]
    ls = text.rfind("\n", 0, start) + 1
    head = text[ls:start]
    if re.search(r"[;{}]|\*/|fzgx:", head):
        return None, None, "shares its line with other code"
    prev = text[:ls].rstrip()
    if prev and not (prev.endswith((";", "}", "{", "*/")) or prev.rsplit("\n", 1)[-1].lstrip().startswith("#")
                     or prev.rsplit("\n", 1)[-1].lstrip().startswith("//")):
        return None, None, "continues a previous line"
    depth, i = 0, end
    while i < len(text):
        ch = text[i]
        if ch in "([{":
            depth += 1
        elif ch in ")]}":
            depth -= 1
        elif ch == ";" and depth <= 0:
            break
        elif ch == "," and depth <= 0:
            return None, None, "several declarators"
        i += 1
    else:
        return None, None, "no terminating ';'"
    stmt = text[ls:i]
    body = re.sub(r"/\*.*?\*/", " ", stmt, flags=re.S)
    depth = 0
    for ch in body:
        if ch in "([{":
            depth += 1
        elif ch in ")]}":
            depth -= 1
        elif ch == "," and depth == 0:
            return None, None, "several declarators"
    le = text.find("\n", i)
    le = len(text) if le < 0 else le
    tail = text[i + 1:le].strip()
    if tail and not (re.fullmatch(r"(/\*.*?\*/\s*)+|//.*", tail) and "fzgx:" not in tail):
        return None, None, "shares its line with other code"
    return ls, le, None


def replacement(d, owner, off):
    if d["dims"]:
        dims = "".join(f"[{n}]" for n in d["dims"])
        expr = f"(*({d['elem']} (*){dims})({owner}__fzgx_owner + 0x{off:X}))"
    else:
        expr = f"(*({d['elem']} *)({owner}__fzgx_owner + 0x{off:X}))"
    # fzgx lint S2 wants a reason next to every volatile.
    note = " /* volatile as in the MWCC definition */" if re.search(r"\bvolatile\b", expr) else ""
    return f"#define {d['name']} {expr}{note}"


def include_point(text):
    """Offset after the last top-level #include of the prologue (before the first block)."""
    stop = text.find("/* fzgx:begin ")
    stop = len(text) if stop < 0 else stop
    depth, pos, off = 0, 0, 0
    for line in text[:stop].splitlines(keepends=True):
        s = line.strip()
        if re.match(r"#\s*if", s):
            depth += 1
        elif re.match(r"#\s*endif", s):
            depth -= 1
        elif depth == 0 and re.match(r'#\s*include\s*[<"]', s):
            pos = off + len(line)
        off += len(line)
    return pos


def in_noprologue_block(text, offset):
    """True when offset lies inside a block flagged `noprologue` (compiled without the prologue)."""
    b = text.rfind("/* fzgx:begin ", 0, offset)
    if b < 0 or text.rfind("/* fzgx:end ", 0, offset) > b:
        return False
    return " noprologue " in text[b:text.find("*/", b) + 2]


def main():
    apply_ = "--apply" in sys.argv
    port = opt("--port", str(Path.home() / "dev/claude/fzero-gx-port"))
    excl_files = {str(Path(f)) for f in opts("--exclude-file")}
    excl_ranges = []
    for r in opts("--exclude-range"):
        mod, sec, span = r.split(":")
        a, b = span.split("-")
        excl_ranges.append((int(mod), "." + sec.lstrip("."), int(a, 16), int(b, 16)))
    probe_dir = Path(opt("--probe-dir", tempfile.mkdtemp(prefix="scaffold_alias_")))
    probe_dir.mkdir(parents=True, exist_ok=True)
    _clang.ARGS += portflags.intrinsics(port)

    files = source_files(sys.argv, data=True)
    allfiles = source_files([], data=True) if "--only" in sys.argv else files
    absfiles = [str(ROOT / f) for f in allfiles]
    scanned = {rel(r["path"]): r for r in scan(absfiles, per_file, label="files", cache=True)}
    table = retail_symbols()
    pool, pool_sections = pool_bindings()
    retail_at = {(mod, sec, name): start for (mod, sec), v in table.items() for start, _, name, _ in v}

    # Every file-scope definition, copies or not, and every cross-file use of a copy name.
    defs_by_name = collections.defaultdict(list)
    users = collections.defaultdict(set)
    for f, r in scanned.items():
        for d in r["defs"]:
            if d["file_scope"]:
                defs_by_name[d["name"]].append((f, d))
        own = {d["name"] for d in r["defs"]}
        for name, _, _, local in r["refs"]:
            if not local and name not in own:
                users[name].add(f)
        for name, _, _ in r["decls"]:
            if name not in own:
                users[name].add(f)

    rows = []
    for f in files:
        r = scanned[f]
        for d in r["defs"]:
            if not d["copy"]:
                continue
            mod, sec, addr = copy_address(d["name"])
            row = {"file": f, "line": d["line"], "name": d["name"], "module": mod, "section": sec,
                   "address": f"0x{addr:X}", "owner": None, "offset": None, "verdict": "refused",
                   "reason": None, "detail": None, "_d": d, "_addr": addr, "_init": False, "_ro": False,
                   "_rebound": False, "_block": None}
            rows.append(row)
            if f in excl_files or any(m == mod and s == sec and a <= addr < b for m, s, a, b in excl_ranges):
                row["verdict"], row["reason"] = "excluded", "excluded"
                continue
            if r["errors"]:
                row["reason"], row["detail"] = "other", "libclang errors: " + r["errors"][0]
                continue
            if not d["file_scope"]:
                row["reason"] = "function_scope"
                continue
            if d["macro"]:
                row["reason"], row["detail"] = "other", "defined by a macro"
                continue
            if d["asm"]:
                row["reason"], row["detail"] = "other", "has an asm label: it is the retail symbol itself"
                continue
            # An initialized copy is compared with the owner's bytes after the probes.
            row["_init"], row["_ro"] = d["init"], d["init"] and d["ro"]
            mode = access_mode(r, d["name"])
            if mode and users.get(d["name"]):
                row["reason"], row["detail"] = "other", "used by other files: " + \
                    ", ".join(sorted(users[d["name"]])[:3])
                continue
            if mode == "drop":
                # Nothing reads or writes the copy outside MWCC (a later `#define copy OTHER` redirects its uses, or
                # it is never used): no storage is needed, whatever its owner's type.
                row["verdict"], row["_mode"], row["_owner"], row["_odefs"] = "candidate", "drop", None, []
                row["_init"] = row["_ro"] = False
                continue
            row["_mode"] = mode
            if mode == "sink":
                row["_init"] = row["_ro"] = False
            hits = owner_of(table, mod, sec, addr)
            if len(hits) != 1:
                row["reason"] = "no_owner_definition"
                row["detail"] = "no retail object contains the address" if not hits else \
                    "overlapping retail objects: " + ", ".join(h[2] for h in hits)
                continue
            ostart, osize, oname, _ = hits[0]
            row["owner"], row["offset"] = oname, f"0x{addr - ostart:X}"
            row["_owner"] = (oname, osize, addr - ostart)
            odefs = [(of, od) for of, od in defs_by_name.get(oname, []) if not od["copy"]]
            if not odefs:
                others = [n for n, v in defs_by_name.items() if n != d["name"] and v and v[0][1]["copy"]
                          and copy_address(n)[:2] == (mod, sec) and ostart <= copy_address(n)[2] < ostart + osize]
                row["reason"] = "owner_only_copies" if others else "no_owner_definition"
                continue
            # Several tentative definitions (`T x;` without initializer) are one -fcommon object.
            if len(odefs) > 1 and any(od["init"] for _, od in odefs):
                row["reason"], row["detail"] = "other", "owner defined more than once: " + \
                    ", ".join(sorted({of for of, _ in odefs}))
                continue
            row["_odefs"] = odefs
            if any(od["static"] for _, od in odefs):
                row["reason"], row["detail"] = "other", "owner is static in " + \
                    ", ".join(sorted({of for of, od in odefs if od["static"]}))
                continue
            if any(of in excl_files for of, _ in odefs):
                row["reason"], row["detail"] = "other", "owner defined in an excluded file"
                continue
            bad = next((od for _, od in odefs if od["unsafe"]), None)
            if (bad or d["unsafe"]) and mode != "sink":
                row["reason"] = "pointer_or_size"
                row["detail"] = (f"owner {oname} ({bad['type']}): {bad['unsafe']}" if bad
                                 else f"copy ({d['type']}): {d['unsafe']}")
                continue
            if "(unnamed" in d["elem"] or "(anonymous" in d["elem"]:
                row["reason"], row["detail"] = "other", "unnamed type cannot be spelled in a cast"
                continue
            if users.get(d["name"]) and mode != "sink":
                row["reason"], row["detail"] = "other", "used by other files: " + \
                    ", ".join(sorted(users[d["name"]])[:3])
                continue
            row["verdict"] = "candidate"
            row["_rebound"] = pool.get((f, d["name"])) == (oname, addr - ostart)
            unit, secs = pool_sections.get((f, block_function(d["name"])), (None, {}))
            if row["_init"] and not row["_rebound"] and sec in secs and (mod, sec, secs[sec][0]) in retail_at:
                # Provisional: confirmed below from the unit's MWCC object (the copy's section offset).
                row["_rebound"], row["_secbind"] = True, (unit, sec, retail_at[(mod, sec, secs[sec][0])]
                                                          + secs[sec][1])

    # Same-file checks: earlier uses, later declarations, every definition of the name rewritten alike.
    texts = {}
    for f in {row["file"] for row in rows if row["verdict"] == "candidate"}:
        texts[f] = (ROOT / f).read_text()
    by_file_name = collections.defaultdict(list)
    for row in rows:
        by_file_name[(row["file"], row["name"])].append(row)
    for (f, name), group in by_file_name.items():
        # A read-only initialized copy is rewritten only when the matching build rebinds it to its
        # owner and its bytes differ; with equal bytes it is kept, so a failed check only blocks it.
        if not any(row["verdict"] == "candidate" and (not row["_ro"] or row["_rebound"]) for row in group):
            continue
        bad = next((row for row in group if row["verdict"] != "candidate"
                    or (row["_ro"] and not row["_rebound"])), None)
        why = None
        if bad:
            why = f"another definition of the name in the file is refused (line {bad['line']})"
        first = min(row["_d"]["start"] for row in group)
        r = scanned[f]
        if not why:
            early = [ln for n, o, ln, _ in r["refs"] if n == name and o < first]
            decl = [ln for n, o, ln in r["decls"] if n == name]
            macro = re.search(rf"^[ \t]*#[ \t]*define[ \t]+{re.escape(name)}\b", texts[f], re.M)
            if all(row.get("_mode") == "drop" for row in group):
                macro = None        # the macro is what redirects the copy's uses: it is why nothing references it
            if early:
                why = f"used before its definition (line {early[0]})"
            elif decl:
                why = f"also declared at line {decl[0]}"
            elif macro:
                why = f"also a macro name in the file: line {texts[f].count(chr(10), 0, macro.start()) + 1}"
        if not why and any(host_only(texts[f], row["_d"]["start"]) for row in group):
            why = "defined in text only a compiler other than MWCC reads"
        if not why:
            for row in group:
                s, e, prob = statement_region(texts[f], row["_d"])
                if prob:
                    why = prob
                    break
                row["_region"] = (s, e)
        if not why and len({replacement(row["_d"], *row["_owner"][::2]) if row["_owner"] else None
                            for row in group}) != 1:
            why = "definitions of the name in the file disagree"
        if why:
            for row in group:
                if row["verdict"] == "candidate" and row["_ro"]:
                    row["_block"] = why
                elif row["verdict"] == "candidate":
                    row["verdict"], row["reason"], row["detail"] = "refused", "other", why

    # Section-bound copies: the copy's offset in the unit's MWCC section must be its retail offset.
    secjobs = collections.defaultdict(set)
    for row in rows:
        if row["verdict"] == "candidate" and row.get("_secbind"):
            secjobs[(row["file"], row["_secbind"][0]["source"])].add(row["name"])
    units = {row["_secbind"][0]["source"]: row["_secbind"][0] for row in rows if row.get("_secbind")}
    mwjobs = [(units[s], (ROOT / f).read_text(), names, str(probe_dir)) for (f, s), names in secjobs.items()]
    with concurrent.futures.ThreadPoolExecutor(int(opt("--jobs", os.cpu_count() or 4))) as ex:
        placed = dict(ex.map(mwcc_section_offsets, mwjobs))
    for row in rows:
        if row.get("_secbind"):
            unit, sec, base = row["_secbind"]
            got = placed.get(unit["source"], {}).get(row["name"])
            if got != (sec, row["_addr"] - base):
                row["_rebound"] = False
                row["_secbind_fail"] = f"{unit['source']}: MWCC places it at {got}, retail wants " \
                    f"({sec}, 0x{row['_addr'] - base:X})"

    # Measured sizes: devkitA64 GCC probes (one compile per source file) and libclang powerpc-eabi.
    need, keep = collections.defaultdict(set), collections.defaultdict(set)
    for row in rows:
        if row["verdict"] == "candidate" and not row.get("_mode"):
            need[row["file"]].add(row["name"])
            for of, od in row["_odefs"]:
                need[of].add(od["name"])
            if row["_init"]:
                keep[row["file"]].add(row["name"])
                for of, od in row["_odefs"]:
                    keep[of].add(od["name"])
    jobs = [(str(ROOT / f), names, port, str(probe_dir), keep[f]) for f, names in sorted(need.items())]
    gcc, init = {}, {}
    with concurrent.futures.ThreadPoolExecutor(int(opt("--jobs", os.cpu_count() or 4))) as ex:
        for path, sizes, err, data in ex.map(gcc_probe, jobs):
            gcc[rel(path)] = (sizes, err)
            init[rel(path)] = data
    _clang.ARGS = _clang.ppc_args(_clang.ARGS)
    ppc = {rel(p): s for p, s in scan([str(ROOT / f) for f in sorted(need)], ppc_sizes, label="ppc files")}
    for row in rows:
        if row["verdict"] != "candidate" or row.get("_mode"):
            continue
        d, (oname, osize, off) = row["_d"], row["_owner"]
        csz, cerr = gcc[row["file"]]
        oerr = next((gcc[of][1] for of, _ in row["_odefs"] if gcc[of][1]), None)
        why = None
        if cerr or oerr:
            why = ("other", f"GCC probe failed: {cerr or oerr}")
        else:
            a64, cppc = csz.get(d["name"]), ppc[row["file"]].get(d["name"])
            osizes = [(gcc[of][0].get(oname), ppc[of].get(oname)) for of, _ in row["_odefs"]]
            oa64 = max((a or 0) for a, _ in osizes)
            row["sizes"] = {"copy_a64": a64, "copy_ppc": cppc, "owner_a64_ppc": osizes, "owner_retail": osize}
            if a64 is None or a64 != cppc:
                why = ("pointer_or_size", f"copy is 0x{a64 or 0:X} bytes on AArch64, 0x{cppc or 0:X} on PowerPC")
            elif any(a != p for a, p in osizes) or oa64 != osize:
                why = ("pointer_or_size", f"owner {oname} is {osizes} bytes on (AArch64, PowerPC), "
                       f"retail 0x{osize:X}")
            elif off + a64 > osize:
                why = ("pointer_or_size", f"copy 0x{off:X}+0x{a64:X} overruns {oname} (0x{osize:X})")
            elif row["_init"]:
                # Both pointer-free and laid out alike: equal AArch64 bytes mean equal values.
                mine = init[row["file"]].get(d["name"])
                theirs = next((init[of].get(oname) for of, _ in row["_odefs"]
                               if init[of].get(oname) is not None), None)
                kind = "read-only" if row["_ro"] else "writable"
                olayout = next((od["layout"] for _, od in row["_odefs"] if od["layout"]), None)
                same_be = None
                if mine is not None and theirs is not None and d["layout"] and olayout:
                    # Big-endian (PowerPC) images: equal ones mean the same retail values typed differently.
                    same_be = swap_order(mine, d["layout"]) == swap_order(theirs, olayout)[off:off + len(mine)]
                if mine is not None and theirs is not None and mine == theirs[off:off + len(mine)]:
                    if row["_ro"]:
                        row["verdict"], row["reason"] = "kept", "read-only duplicate, kept"
                elif same_be:
                    why = ("initializer", f"{kind} copy: same values as {oname} at +0x{off:X} on PowerPC, but "
                           "copy and owner are typed with different scalar widths (byte order differs on AArch64)")
                elif row["_rebound"] and not row["_block"] and same_be is not None:
                    # Under MWCC its relocations are rebound to the owner: the initializer is a layout
                    # primer, and the owner holds the values the code reads.
                    row["reason"] = "rebound by the unit's pool mapping" + \
                        (" (anonymous section)" if row.get("_secbind") else "")
                elif mine is None or theirs is None:
                    why = ("initializer", f"{kind} copy: initial bytes not readable "
                           f"({'copy' if mine is None else 'owner ' + oname})")
                else:
                    why = ("initializer", f"{kind} copy: initializer differs from {oname} at +0x{off:X}"
                           + ("" if row["_rebound"] else ", not rebound by its unit's pool mapping")
                           + (f" ({row['_secbind_fail']})" if row.get("_secbind_fail") else "")
                           + ("; byte order of copy or owner not describable" if same_be is None and mine
                              and theirs else "")
                           + (f"; {row['_block']}" if row["_block"] else ""))
        if why:
            row["verdict"], (row["reason"], row["detail"]) = "refused", why
    for (f, name), group in by_file_name.items():
        if any(row["verdict"] == "candidate" for row in group) and \
                any(row["verdict"] != "candidate" for row in group):
            for row in group:
                if row["verdict"] == "candidate":
                    row["verdict"], row["reason"], row["detail"] = "refused", "other", \
                        "another definition of the name in the file is refused"

    # Rewrite.
    edits = collections.defaultdict(list)
    for row in rows:
        if row["verdict"] == "candidate":
            row["verdict"] = "dropped" if row.get("_mode") == "drop" else "aliased"
            if row.get("_mode") == "drop":
                row["reason"] = "no reference outside MWCC"
            elif row.get("_mode") == "sink":
                row["reason"] = "referenced only by unused static functions (layout primers)"
            edits[row["file"]].append(row)
    changed = []
    for f, group in sorted(edits.items()):
        text = (ROOT / f).read_text()
        if text != texts[f]:
            for row in group:
                row["verdict"], row["reason"], row["detail"] = "refused", "other", "file changed during the run"
            continue
        # Adjacent definitions (only whitespace between them) share one #ifdef.
        runs = []
        for row in sorted(group, key=lambda x: x["_region"][0]):
            if runs and not text[runs[-1][-1]["_region"][1]:row["_region"][0]].strip():
                runs[-1].append(row)
            else:
                runs.append([row])
        out = text
        for run in reversed(runs):
            s, e = run[0]["_region"][0], run[-1]["_region"][1]
            # fzgx lint S2 reads a volatile's reason on the line above: keep that comment above it.
            first = text[s:text.find("\n", s)]
            ps = text.rfind("\n", 0, s - 1) + 1
            if (s and re.search(r"\bvolatile\b", first) and not re.search(r"/\*|//", first)
                    and re.fullmatch(r"\s*(/\*.*\*/|//.*)\s*", text[ps:s - 1]) and "fzgx:" not in text[ps:s]):
                s = ps
            alt = []
            for row in run:
                if row["_owner"] is None:
                    continue
                oname, _, off = row["_owner"]
                if f"FZGX_OWNER({oname});" not in alt:
                    alt.append(f"FZGX_OWNER({oname});")
                alt.append(replacement(row["_d"], oname, off))
            if any(row.get("_mode") == "sink" for row in run):
                alt.insert(0, "/* only an unused layout primer takes its address: the offset is the PowerPC one, not a host member */")
            if alt and in_noprologue_block(text, s):
                alt.insert(0, INTERIOR)
            new = "#ifdef __MWERKS__\n" + text[s:e] + "\n" + ("#else\n" + "\n".join(alt) + "\n" if alt else "") + "#endif"
            out = out[:s] + new + out[e:]
        if any(row["_owner"] is not None for row in group) and not re.search(
                r'^\s*#\s*include\s+"fzgx_interior\.h"', out[:include_point(out)], re.M):
            p = include_point(out)
            out = out[:p] + INTERIOR + "\n" + out[p:]
        changed.append(f)
        if apply_:
            (ROOT / f).write_text(out)
        elif opt("--preview"):
            dest = Path(opt("--preview")) / f
            dest.parent.mkdir(parents=True, exist_ok=True)
            dest.write_text(out)

    counts = collections.Counter(row["verdict"] for row in rows)
    reasons = collections.Counter(row["reason"] for row in rows if row["verdict"] == "refused")
    details = collections.Counter(row["detail"].split(":")[0] for row in rows
                                  if row["verdict"] == "refused" and row["reason"] == "other" and row["detail"])
    hand = collections.defaultdict(set)
    for row in rows:
        if row["reason"] == "pointer_or_size" and row["owner"]:
            hand[row["owner"]].add(row["detail"])
    public = [{k: v for k, v in row.items() if not k.startswith("_")} for row in rows]
    report = {"applied": apply_, "files_scanned": len(files), "copies": len(rows),
              "verdicts": dict(counts), "refusals": dict(reasons), "other_details": dict(details),
              "files_changed": changed, "owners_to_type_by_hand": sorted(hand),
              "parse_errors": {f: scanned[f]["errors"][0] for f in files if scanned[f]["errors"]}, "rows": public}
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(report, indent=1) + "\n")
    if opt("--md"):
        md = [f"# scaffold_alias {'(applied)' if apply_ else '(dry run)'}", "",
              f"{len(rows)} copy definitions; verdicts {dict(counts)}; refusals {dict(reasons)}", "",
              "| file | line | copy | owner | offset | verdict | reason | detail |", "|---|---|---|---|---|---|---|---|"]
        for row in public:
            md.append(f"| {row['file']} | {row['line']} | `{row['name']}` | {row['owner'] or ''} | "
                      f"{row['offset'] or ''} | {row['verdict']} | {row['reason'] or ''} | "
                      f"{(row['detail'] or '').replace('|', '/')} |")
        Path(opt("--md")).write_text("\n".join(md) + "\n")
    print(f"{len(files)} files; {len(rows)} copies; {dict(counts)}; refusals {dict(reasons)}; "
          f"other {dict(details)}; {'changed' if apply_ else 'would change'} {len(changed)} files; "
          f"{len(hand)} owners need hand typing")


if __name__ == "__main__":
    main()
