#!/usr/bin/env python3
"""Audit X-scaffold: per-function copies of retail data that are storage of their own outside MWCC.

Matching sources carry scaffolding objects (`<fn>__fzgx_obj_<object>`, `<fn>__<object>__fzgx_offset_<N>`,
`<fn>__fzgx_pool_gap_...`, `<fn>_fzgx_pool_...`) that make MWCC lay out the retail section.
Outside MWCC they must alias the real object. This tool parses every source the port compiles as
AArch64 (no `__MWERKS__`) and reports each such name that is a *definition* (not an extern, not a
`#define` alias: those vanish in the preprocessor) and is referenced by code (index, member,
call argument, address taken). Per finding: the owner object named by the copy, whether the
initializer text equals the owner's, whether it is const.

A finding whose copy is a 32-bit word object (`u32[]`, `s32`) read through a narrow cast (`(char *)`, `(u8 *)`,
`(s16 *)`, a struct of bytes), directly or through a local pointer that is itself read narrowly, also carries
`byte_view` (its lines): the words are in retail's big-endian order, so the bytes come out reversed on a
little-endian host unless the initialiser swaps them (`INTERVIEW_TEXT_WORD`...) -- the compare below decides.

  python3 tools/portable/scaffold_audit.py [--port PORT_ROOT] [--port-include DIR] [--only SUBSTR]
      [--jobs N] [--file COPY.c[=REL.c]] [--json OUT.json] [--md OUT.md] [--all] [--no-compare]
`--file COPY.c=REL.c` audits an old revision of REL.c (`git show <fix>~1:path > COPY.c`); `--all` also lists the
harmless rows in the markdown; `--no-compare` skips the AArch64 object compile and the retail byte compare (the
JSON always holds every finding with its `verdict`, `harmless` reason, `retail` compare and `old_verdict`).
Verdicts. Defect classes (what the report totals as "defects"):
  `bad`          writable copy of an object other code names (this file's other functions or another file):
                 the state is split in two, or its initial data are partial for an initialised retail object
  `placeholder`  the copy's initial bytes differ from the retail image of the object it stands for (read from
                 build/GFZE01/*.plf and main.elf at the copy's offset in the owner; the copy is compiled once as
                 AArch64 and its bytes compared as bytes and as byte-reversed words, M-079's `{{NULL, 1}}`)
  `byte-view`    a 32-bit-word copy read through a byte/halfword cast whose bytes are not retail's
  `const-shared` read-only copy of an object other code names, bytes not comparable (pointers, no image)
  `header-only`  only a header names the owner and does so through a macro/inline body: check its includers
  `unowned-written`  written copy whose name gives no retail object (cannot tell who else reads the data)
Everything else is `harmless`, with a `harmless` reason field: `layout-primer` (only referenced by `.fzgxpool`
sink code), `private` (nobody else names the owner), `identical` (read-only copy equal to the retail bytes),
`decl-only` (the header only declares the owner), `slice` (the owner is defined in this file and ends before the
copy: an adjacent retail object, views past the owner are lp64_audit's X-retail), `unowned-readonly`,
`swapped-init` / `retail-bytes` (byte view of data that holds retail's bytes), `triaged` (TRIAGED table: measured
false positives with their reason). The retail compare needs the built `build/GFZE01` tree; without it the
verdicts fall back to the structural rules and `retail` says `n/a`.
"""
import json
import multiprocessing
import os
import re
import struct
import subprocess
import sys
if __name__ == "__main__":      # r10: an audit that ignored --help ran in full (a __main__ block: not in the cache digest)
    if "-h" in sys.argv[1:] or "--help" in sys.argv[1:]:
        print(__doc__ or "usage: see the header of %s" % sys.argv[0])
        sys.exit(0)
import tempfile
from pathlib import Path

import _clang
import portflags  # noqa: E402
from _clang import ci, K
from pool_order_audit import host_text, strip_comments

ROOT = _clang.ROOT
COMPARE = "--no-compare" not in sys.argv
NAME_RE = re.compile(r"_fzgx_(?:obj|offset|pool)_|fzgx_pool_|^\w+__(?:lbl|gap)_\w+$")
SKIP_RE = re.compile(r"__fzgx_owner$")


def opt(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


OWNER_RE = re.compile(r"(lbl_(?:\d+_)?(?:data|bss|rodata|sdata2?|sbss2?|extab\w*|ctors|dtors)_[0-9A-F]+|lbl_[0-9A-F]{8}|gap_\d+_\w+?_[0-9A-F]+)")


def owner_of(name):
    ms = OWNER_RE.findall(name)
    if ms:
        kind = "offset" if "__fzgx_offset_" in name else ("obj" if "__fzgx_obj_" in name else "pool")
        return ms[-1], kind
    return owner_of_old(name)


def owner_of_old(name):
    m = re.search(r"__fzgx_obj_(\w+)$", name)
    if m:
        return m.group(1), "obj"
    m = re.search(r"__(\w+?)__fzgx_offset_([0-9A-Fa-f]+)$", name)
    if m:
        return m.group(1), "offset " + m.group(2)
    m = re.search(r"fzgx_pool_gap_(\w+)$", name)
    if m:
        return "", "pool_gap"
    m = re.search(r"_fzgx_pool_(\w+)$", name)
    if m:
        return "", "pool"
    m = re.match(r"\w+?__((?:lbl|gap)_\w+)$", name)
    if m:
        return m.group(1), "named"
    return "", "?"


def init_text(c, lines):
    """Source text of the initializer (after '='), '' when there is none."""
    ext = c.extent
    if ext.start.file is None:
        return ""
    txt = re.sub(r"/\*.*?\*/", "", " ".join(lines[ext.start.line - 1:ext.end.line]))
    i = txt.find("=")
    return re.sub(r"\s+", "", txt[i + 1:].split(";")[0]) if i >= 0 else ""


def partial_init(c, text):
    """'none' (no initializer: zero-filled), 'partial' (fewer initializers than elements/fields), 'full'."""
    if not text:
        return "none"
    init = next((x for x in c.get_children() if x.kind == K.INIT_LIST_EXPR), None)
    if init is None:
        return "full"
    n = len(list(init.get_children()))
    t = c.type.get_canonical()
    if t.get_declaration().kind == K.UNION_DECL:
        return "full"
    total = t.element_count if t.kind == ci.TypeKind.CONSTANTARRAY else len(list(t.get_fields()))
    return "partial" if 0 < total and n < total else "full"


WRITERS = {"memset", "memcpy", "memmove", "strcpy", "strncpy", "strcat", "sprintf", "snprintf", "bzero", "fzgx_memcpy"}


def same_node(a, b):
    return a.extent.start.offset == b.extent.start.offset and a.extent.end.offset == b.extent.end.offset \
        and a.kind == b.kind


def is_written(x, link):
    """True when the reference `x` is (a member/element of) the target of an assignment or `++`/`--`, or the
    destination of a mem*/str*/sprintf call."""
    node = x
    while link is not None:
        p, link = link
        kids = list(p.get_children())
        if p.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR, K.MEMBER_REF_EXPR):
            node = p
            continue
        if p.kind == K.ARRAY_SUBSCRIPT_EXPR and kids and same_node(kids[0], node):
            node = p
            continue
        if p.kind == K.UNARY_OPERATOR:
            toks = [t.spelling for t in p.get_tokens()]
            if "++" in toks or "--" in toks:
                return True
            node = p
            continue
        if p.kind == K.BINARY_OPERATOR:
            op = getattr(p, "binary_operator", None)
            nm = op.name.upper() if op is not None else ""
            if nm.endswith("ASSIGN") and kids and same_node(kids[0], node):
                return True
            if nm in ("ADD", "SUB"):
                node = p
                continue
            return False
        if p.kind == K.CALL_EXPR:
            return bool(kids) and p.spelling in WRITERS and len(kids) > 1 and same_node(kids[1], node)
        return False
    return False


def read_through(link):
    """(read, carrier): `read` is True when the narrow-pointer cast itself is read or written through (`*(u8 *)x`,
    `((u8 *)x)[i]`, handed on as an argument); False when it only provides a byte base that a wider or another
    narrow cast reinterprets (`(f32 *)((u8 *)x + off)`, `(s16 *)((u8 *)x)`: the outer cast is judged on its own).
    `carrier` is the variable the cast is stored in (`p = (u8 *)&x;`, `u8 *p = ...`): its own reads decide."""
    while link is not None:
        p, link = link
        if p.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
            continue
        if p.kind == K.BINARY_OPERATOR:
            op = getattr(p, "binary_operator", None)
            if op is not None and op.name.upper() in ("ADD", "SUB"):
                continue
            if op is not None and op.name.upper() == "ASSIGN":
                lhs = next(iter(p.get_children()), None)
                lhs = _clang.strip(lhs) if lhs is not None else None
                if lhs is not None and lhs.kind == K.DECL_REF_EXPR and lhs.referenced is not None:
                    return True, lhs.referenced.hash
            return True, None
        if p.kind == K.VAR_DECL:
            return True, p.hash
        if p.kind == K.CSTYLE_CAST_EXPR:
            return not p.type.get_canonical().kind == ci.TypeKind.POINTER, None
        return True, None
    return True, None


PRIMER_LINE = re.compile(r"^\s*(?:(?:s|sink)\s*=\s*(?:\*\s*\(|\(?\w+\)?\s*(?:\[0\])?\s*;)|\(void\)|(\w+)\s*=\s*\1\s*;)")
CONV_INIT = re.compile(r"=?\s*\{[\s{]*[A-Z_][A-Z0-9_]*\(|^[\s{]*[A-Z_][A-Z0-9_]*\(")
SWAP_INIT = re.compile(r"\b[A-Z][A-Z0-9_]*(?:WORDS?|BYTES|_BE32|_BE16)\s*\(")
# measured false positives (docs/PORTABLE_TYPES.md 47e0a09): the copy is a retail object next to the owner's
# widened slot, not a duplicate of the owner's bytes
TRIAGED = {
    ("src/dol/adx/adx_tlk.c", "lbl_8017E58C__fzgx_offset_4"): "the callback slot widens on LP64; the f32 after it is its own retail object",
    ("src/dol/adx/mfci.c", "lbl_8019017C__fzgx_offset_4"): "ax_rna*.c and fn_8005A5BC.c only declare the owner and never use it",
    ("src/dol/adx/mfci.c", "lbl_8019017C__fzgx_offset_130"): "ax_rna*.c and fn_8005A5BC.c only declare the owner and never use it",
    ("src/dol/av/avdisp_head.c", "lbl_8019E250__fzgx_offset_38"): "avdisp_state.c reads the head record only (members up to +0x34)",
    ("src/dol/av/avdisp_mtx.c", "lbl_8019F130__fzgx_offset_10"): "avdisp_mat.c/avdisp_tail.c touch floats [0..3] of the owner only",
    ("src/dol/adx/svm.c", "lbl_8018FF78__fzgx_offset_40"): "the TU defines the span as separate objects; the owner is indexed 0..7 (the first 0x40 bytes) only",
    ("src/rel/movie_module/mwsfdcre.c", "fn_12_3763C__fn_12_3763C_lbl_12_data_D38__fzgx_offset_110"): "written and read through its own address by this function; other files name lbl_12_data_D38 only as the interface table at +0",
    ("src/rel/movie_module/mwsfdcre.c", "fn_12_3763C__fn_12_3763C_lbl_12_data_D38__fzgx_offset_134"): "written and read through its own address by this function; other files name lbl_12_data_D38 only as the interface table at +0",
    ("src/rel/movie_module/mwsfdcre.c", "fn_12_3763C__fn_12_3763C_lbl_12_bss_1B9B0__fzgx_offset_20"): "pointer slot after the 0x20 bytes that are views of the owner; only this function names it",
    ("src/rel/movie_module/sfd_lib.c", "fn_12_24C48__lbl_12_bss_7C5C__fzgx_offset_4"): "retail's second word of the 8-byte slot (cri_verstr_ptr), widened on LP64; the owner is used at [0] only",
    ("src/rel/customize/_prolog.c", "_prolog__lbl_3_bss_C__fzgx_offset_4"): "heap buffer slot _prolog allocates (one object, wider than retail's)",
    ("src/rel/customize/_prolog.c", "_prolog__lbl_3_bss_140__fzgx_offset_20700"): "pointer slot after the 0x20700-byte table, widened on LP64",
    ("src/rel/customize/_prolog.c", "fn_3_5070__fn_3_5070_gap_lbl_3_bss_18__fzgx_offset_6"): "retail gap object of fn_3_5070 (other users name bss_18 bytes 0..5 only)",
}


def elf_read(path):
    """Minimal ELF32 BE / ELF64 LE reader: {sections: [dict], syms: {name: (shndx, value, size)}, relocs: {shndx: [offsets]}, raw}."""
    raw = Path(path).read_bytes()
    if raw[:4] != b"\x7fELF":
        return None
    e = ">" if raw[5] == 2 else "<"
    if raw[4] == 1:
        shoff, shentsize, shnum, shstrndx = struct.unpack(e + "I", raw[0x20:0x24])[0], *struct.unpack(e + "HHH", raw[0x2E:0x34])
        sh_fmt, sym_fmt, rel_fmt = e + "IIIIIIIIII", e + "IIIBBH", e + "III"
    else:
        shoff = struct.unpack(e + "Q", raw[0x28:0x30])[0]
        shentsize, shnum, shstrndx = struct.unpack(e + "HHH", raw[0x3A:0x40])
        sh_fmt, sym_fmt, rel_fmt = e + "IIQQQQIIQQ", e + "IBBHQQ", e + "QQq"
    secs = []
    for i in range(shnum):
        f = struct.unpack_from(sh_fmt, raw, shoff + i * shentsize)
        if raw[4] == 1:
            name, typ, flags, addr, off, size, link, info, align, ent = f
        else:
            name, typ, flags, addr, off, size, link, info, align, ent = f
            # 64-bit layout: name, type, flags, addr, offset, size, link, info, addralign, entsize
        secs.append(dict(nameoff=name, type=typ, addr=addr, off=off, size=size, link=link, info=info, ent=ent))
    stro = secs[shstrndx]["off"]
    for sc in secs:
        end = raw.index(b"\0", stro + sc["nameoff"])
        sc["name"] = raw[stro + sc["nameoff"]:end].decode()
    syms, relocs = {}, {}
    for sc in secs:
        if sc["type"] == 2:   # SYMTAB
            strs = secs[sc["link"]]["off"]
            n = sc["size"] // sc["ent"]
            for i in range(n):
                f = struct.unpack_from(sym_fmt, raw, sc["off"] + i * sc["ent"])
                if raw[4] == 1:
                    nm, val, size, info, other, shndx = f
                else:
                    nm, info, other, shndx, val, size = f
                if not nm or shndx in (0, 0xFFF1):
                    continue
                end = raw.index(b"\0", strs + nm)
                syms.setdefault(raw[strs + nm:end].decode(), (shndx, val, size))
        elif sc["type"] in (4, 9) and raw[4] == 2:   # RELA/REL of the 64-bit object
            n = sc["size"] // sc["ent"]
            for i in range(n):
                r_off = struct.unpack_from(e + "Q", raw, sc["off"] + i * sc["ent"])[0]
                relocs.setdefault(sc["info"], []).append(r_off)
    return dict(sections=secs, syms=syms, relocs=relocs, raw=raw)


def elf_bytes(img, name, size=None):
    """(bytes, section name) of symbol `name` (zero-filled for NOBITS), or None."""
    hit = img["syms"].get(name)
    if hit is None:
        return None
    shndx, val, sz = hit
    if shndx >= len(img["sections"]):
        return None
    sc = img["sections"][shndx]
    n = size if size is not None else sz
    rel_ = val - sc["addr"]
    if sc["type"] == 8:   # NOBITS
        return bytes(n), sc["name"]
    if rel_ < 0 or rel_ + n > sc["size"]:
        return None
    return img["raw"][sc["off"] + rel_:sc["off"] + rel_ + n], sc["name"]


def build_object(path, args):
    """Compile one source as AArch64 (-O0) and return its ELF image (None when clang fails)."""
    out = tempfile.NamedTemporaryFile(suffix=".o", delete=False)
    out.close()
    try:
        cmd = ["clang"] + [a for a in args if a != "-fsyntax-only"] + ["-O0", "-c", "-o", out.name, path]
        r = subprocess.run(cmd, capture_output=True, timeout=900)
        if r.returncode != 0 or not os.path.getsize(out.name):
            return None
        return elf_read(out.name)
    except (subprocess.TimeoutExpired, OSError):
        return None
    finally:
        if os.path.exists(out.name):
            os.unlink(out.name)


def leaf_info(t, depth=0):
    """(has pointer/long leaf, smallest scalar unit) of a type: pointers and `long` are not 32-bit on the host."""
    t = t.get_canonical()
    k = t.kind
    if k in (ci.TypeKind.CONSTANTARRAY, ci.TypeKind.INCOMPLETEARRAY):
        return leaf_info(t.element_type, depth)
    if k == ci.TypeKind.POINTER:
        return True, 8
    if k in (ci.TypeKind.LONG, ci.TypeKind.ULONG):
        return True, 8
    if k in (ci.TypeKind.RECORD,) and depth < 6:
        bad, unit = False, 8
        for f in t.get_fields():
            b, u = leaf_info(f.type, depth + 1)
            bad, unit = bad or b, min(unit, u)
        return bad, unit
    sz = t.get_size()
    return False, sz if sz > 0 else 1


def compare_bytes(copy, retail, unit):
    """`identical` (equal as bytes and as words of `unit` bytes), `retail-bytes` (equal as bytes: the host image is
    retail's byte string), `retail-words` (equal as byte-reversed words: the retail values), `differs`."""
    n = len(copy)
    rb = retail[:n]
    if len(rb) < n:
        return "n/a"
    beq = copy == rb

    def words(u):
        m = n - n % u
        return all(int.from_bytes(copy[i:i + u], "little") == int.from_bytes(rb[i:i + u], "big") for i in range(0, m, u)) \
            and copy[m:] == rb[m:]
    veq = any(words(u) for u in ((unit,) if unit in (1, 2, 4, 8) else (4, 2)))
    if beq and veq:
        return "identical"
    if beq:
        return "retail-bytes"
    return "retail-words" if veq else "differs"


_retail = {}


def retail_images():
    """Retail symbol tables: name -> (image, shndx, value, size) over build/GFZE01/main.elf and every module .plf."""
    if _retail:
        return _retail
    base = ROOT / "build/GFZE01"
    for p in [base / "main.elf"] + sorted(base.glob("*/*.plf")):
        if p.exists():
            img = elf_read(p)
            if img:
                for nm, v in img["syms"].items():
                    _retail.setdefault(nm, (img,) + v)
    return _retail


def retail_range(owner, off, n):
    """Retail bytes at owner+off (n bytes), or None when the image or the symbol is missing."""
    hit = retail_images().get(owner)
    if hit is None:
        return None
    img, shndx, val, size = hit
    sc = img["sections"][shndx]
    rel_ = val - sc["addr"] + off
    if sc["type"] == 8:
        return bytes(n) if 0 <= rel_ and rel_ + n <= sc["size"] else None
    if rel_ < 0 or rel_ + n > sc["size"]:
        return None
    return img["raw"][sc["off"] + rel_:sc["off"] + rel_ + n]


def locate(owner, data, unit):
    """Copies named by role (`..._points0`) have no offset: look for their bytes in the owner's retail section.
    -> 'identical' when found as bytes or as values of `unit` bytes (a unique hit), 'n/a' when absent or ambiguous."""
    hit = retail_images().get(owner)
    if hit is None or len(data) < 6 or not any(data):
        return "n/a"
    img, shndx, val, size = hit
    sc = img["sections"][shndx]
    if sc["type"] == 8:
        return "n/a"
    blob = img["raw"][sc["off"]:sc["off"] + sc["size"]]
    cands = {data}
    if unit in (2, 4, 8) and len(data) % unit == 0:
        cands.add(b"".join(data[i:i + unit][::-1] for i in range(0, len(data), unit)))
    return "identical" if any(blob.count(c) == 1 for c in cands) else "n/a"


def offset_of(name, owner):
    """Offset of a copy inside its owner: `<owner>__fzgx_offset_HEX`, `<owner>_HEX` (pool names), else 0."""
    m = re.search(re.escape(owner) + r"(?:__fzgx_offset_|_)([0-9A-F]+)(?:__fzgx_bytes)?$", name)
    return int(m.group(1), 16) if m else (0 if name.endswith(owner) or name.endswith(owner + "__fzgx_bytes") else None)


def pragma_ranges(lines):
    """Line ranges of code under `#pragma section code_type ".fzgxpool"` (layout primers, never executed)."""
    out, start = [], None
    for i, ln in enumerate(lines, 1):
        if "code_type" in ln and "fzgxpool" in ln:
            start = i
        elif "code_type" in ln and start is not None:
            out.append((start, i))
            start = None
    if start is not None:
        out.append((start, len(lines) + 1))
    return out


def per_file(job):
    path, rel, args = job
    idx = ci.Index.create()
    try:
        tu = idx.parse(path, args=args)
    except ci.TranslationUnitLoadError as e:
        return {"file": rel, "error": str(e), "defs": [], "finds": []}
    lines = Path(path).read_text(errors="replace").splitlines()
    cands, defs = {}, []
    for c in tu.cursor.get_children():
        if c.kind != K.VAR_DECL or c.location.file is None or c.location.file.name != path:
            continue
        if not (c.is_definition() or c.storage_class != ci.StorageClass.EXTERN):
            continue
        t = c.type.spelling
        const = (t.startswith("const ") and "*" not in t) or "* const" in t
        lab = next((x.spelling for x in c.get_children() if x.kind == K.ASM_LABEL_ATTR), None)
        d = {"name": lab or c.spelling, "line": c.location.line, "type": t, "const": const,
             "init": init_text(c, lines), "size": c.type.get_size()}
        d["partial"] = partial_init(c, d["init"])
        et = c.type.get_canonical()
        while et.kind in (ci.TypeKind.CONSTANTARRAY, ci.TypeKind.INCOMPLETEARRAY):
            et = et.element_type.get_canonical()
        # a copy kept as 32-bit words: on a little-endian host a byte/halfword view of it reads reversed bytes
        d["words32"] = et.kind in (ci.TypeKind.UINT, ci.TypeKind.INT) and et.get_size() == 4
        d["wide_leaf"], d["unit"] = leaf_info(c.type)
        d["swapped_init"] = bool(SWAP_INIT.search(d["init"]))
        defs.append(d)
        # `T fn__lbl_x __asm__("lbl_x") = ...` is the object lbl_x under its retail name (the host branch of a block that owns
        # it whole), not a per-function copy of it: it is a definition of the owner, never a candidate
        if NAME_RE.search(c.spelling) and not SKIP_RE.search(c.spelling) and lab is None:
            cands[c.hash] = d
    prim = pragma_ranges(lines)
    refs, wr, byteview, primer_refs, varreads = {}, set(), {}, {}, {}

    def primer_line(n):
        ln = lines[n - 1] if 0 < n <= len(lines) else ""
        return bool(PRIMER_LINE.match(ln)) or any(a < n < b for a, b in prim)

    # references from functions of the scaffolding itself (layout primers named `*fzgx_*`) and from
    # other scaffold initialisers are not game reads
    stack = [(x, None) for x in tu.cursor.get_children()
             if not (x.kind == K.FUNCTION_DECL and "fzgx_" in x.spelling)
             and not (x.kind == K.VAR_DECL and NAME_RE.search(x.spelling))]
    while stack:
        x, link = stack.pop()
        if x.kind == K.CSTYLE_CAST_EXPR:
            pt = x.type.get_canonical()
            cu = leaf_info(pt.get_pointee())[1] if pt.kind == ci.TypeKind.POINTER and \
                pt.get_pointee().kind not in (ci.TypeKind.VOID, ci.TypeKind.POINTER) else 8
            if 0 < cu < 4 and pt.get_pointee().get_size() > 0:
                rd, carrier = read_through(link)
                sub = list(x.get_children()) if rd else []
                while sub:
                    y = sub.pop()
                    if y.kind == K.DECL_REF_EXPR and y.referenced is not None and y.referenced.hash in cands \
                            and cands[y.referenced.hash]["words32"]:
                        if not primer_line(x.location.line):
                            byteview.setdefault(y.referenced.hash, []).append((x.location.line, cu, carrier))
                    sub.extend(y.get_children())
        if x.kind == K.DECL_REF_EXPR and x.referenced is not None and x.referenced.kind in (K.VAR_DECL, K.PARM_DECL) \
                and x.type.get_canonical().kind == ci.TypeKind.POINTER:
            par = link[0] if link else None
            is_lhs = par is not None and par.kind == K.BINARY_OPERATOR and getattr(par, "binary_operator", None) is not None \
                and par.binary_operator.name.upper() == "ASSIGN" and next(iter(par.get_children())).extent.start.offset == x.extent.start.offset
            if not is_lhs:
                varreads.setdefault(x.referenced.hash, []).append(read_through(link)[0])
        if x.kind == K.DECL_REF_EXPR:
            r = x.referenced
            if r is not None and r.hash in cands and primer_line(x.location.line):
                primer_refs.setdefault(r.hash, []).append(x.location.line)
            elif r is not None and r.hash in cands:
                refs.setdefault(r.hash, []).append(x.location.line)
                if is_written(x, link):
                    wr.add(r.hash)
        stack.extend((k, (x, link)) for k in x.get_children())
    # a view stored in a pointer variable counts only when the variable itself is read through a narrow type
    for h in list(byteview):
        byteview[h] = [(ln, cu) for ln, cu, car in byteview[h] if car is None or any(varreads.get(car, []))]
        if not byteview[h]:
            del byteview[h]
    byteunit = {h: min(cu for _, cu in v) for h, v in byteview.items()}
    byteview = {h: [ln for ln, _ in v] for h, v in byteview.items()}
    finds = []
    for h, d in cands.items():
        if h in refs or h in primer_refs:
            d = dict(d, refs=sorted(set(refs.get(h, primer_refs.get(h)))), nrefs=len(refs.get(h, [])), written=h in wr,
                     primer_only=h not in refs, byteview=sorted(set(byteview.get(h, []))),
                     byteunit=byteunit.get(h, 0))
            finds.append(d)
    img = build_object(path, args) if COMPARE and any(not f["primer_only"] for f in finds) else None
    for f in finds:
        f["obj"] = None
        if img is not None and not f["wide_leaf"]:
            got = elf_bytes(img, f["name"], f["size"] if f["size"] > 0 else None)
            if got is not None and len(got[0]) <= 1 << 20:
                shndx, val, _ = img["syms"][f["name"]]
                f["obj"] = got[0]
                f["reloc"] = any(val <= o < val + len(got[0]) for o in img["relocs"].get(shndx, []))
    return {"file": rel, "defs": defs, "finds": finds,
            "errors": len([x for x in tu.diagnostics if x.severity >= 3]), "compiled": img is not None}


def owner_sections():
    """retail object name -> (section, size) (`.data`, `.bss`, ...) over every module's symbols.txt; also fills
    SYM_AT[(module, section, address)] -> name, used to find the real object a base+offset name stands for."""
    rx = re.compile(r"^(\S+) = (\.[\w.]+):0x([0-9A-Fa-f]+);(?:.*size:(0x[0-9A-Fa-f]+))?")
    out = {}
    base = ROOT / "config/GFZE01"
    for p in [base / "symbols.txt"] + sorted(base.glob("*/symbols.txt")):
        for line in p.read_text(errors="replace").splitlines():
            m = rx.match(line)
            if m and "type:function" not in line:
                out.setdefault(m.group(1), (m.group(2), int(m.group(4), 16) if m.group(4) else 0))
                SYM_AT.setdefault((p.parent.name, m.group(2), int(m.group(3), 16)), m.group(1))
                SYM_OF.setdefault(m.group(1), (p.parent.name, m.group(2), int(m.group(3), 16)))
    return out


SYM_AT, SYM_OF = {}, {}


def retarget(own, off):
    """`<base>__fzgx_offset_N` names the object that starts at base+N when retail has one: the copy then stands for
    that object (M-085: `lbl_1_data_2A0C0 + 0x720` is `lbl_1_data_2A7E0`). -> (owner, offset)."""
    if not own or off is None or own not in SYM_OF:
        return own, off
    mod, sec, addr = SYM_OF[own]
    other = SYM_AT.get((mod, sec, addr + off))
    return (other, 0) if other and other != own and off else (own, off)


def other_users(owners):
    """owner -> {file: {"uses": [lines], "decls": [lines], "marks": n, "writes": [lines]}} over the text the host
    compiler sees. A line naming the owner is a use unless it mentions a scaffold name (`fzgx_`: a copy's own
    definition), is a plain declaration (`extern T owner[];`: `decls`) or `FZGX_OWNER(owner)`; a scaffold spelling
    that names the owner (`<fn>__fzgx_obj_<owner>`, `<owner>__fzgx_owner`, `FZGX_OWNER(<owner>)`) counts as a `mark`:
    that file holds its own copy or goes through the owner. `writes` are lines that assign to the owner."""
    found = {}
    word = re.compile(r"\w+")
    scaffold = re.compile(r"__fzgx_obj_|__fzgx_offset_|__fzgx_owner|fzgx_pool_init_")
    decl_rx, write_rx = {}, {}

    def rec(owner, f, key, ln=1):
        e = found.setdefault(owner, {}).setdefault(f, {"uses": [], "decls": [], "marks": 0, "writes": []})
        if key == "marks":
            e["marks"] += 1
        else:
            e[key].append(ln)

    files = subprocess.run(["git", "ls-files", "-c", "-o", "--exclude-standard", "src", "include"], capture_output=True, text=True, cwd=ROOT).stdout.split()
    for f in sorted(set(files)):
        if not f.endswith((".c", ".h")) or not (ROOT / f).is_file():  # a deletion not yet committed is still listed
            continue
        # text the host compiler sees: no comments, no `#ifdef __MWERKS__` branch
        for n, line in enumerate(host_text(strip_comments((ROOT / f).read_text(errors="replace"))).splitlines(), 1):
            if PRIMER_LINE.match(line):
                continue
            ids = word.findall(line)
            hit = owners.intersection(ids)
            if "fzgx_" in line or "FZGX_OWNER" in line or "FZGX_RUN" in line:
                for i in ids:
                    if scaffold.search(i):
                        own = owner_of(i)[0]
                        if own in owners:
                            rec(own, f, "marks")
                if "FZGX_OWNER" in line or "FZGX_RUN" in line:
                    for o in hit:
                        rec(o, f, "marks")
                if "fzgx_" in line or "FZGX_OWNER" in line:
                    continue
            for o in hit:
                w = write_rx.get(o) or write_rx.setdefault(o, re.compile(
                    r"\b" + re.escape(o) + r"\b(?:\s*\[[^\]]*\]|\s*\.\s*\w+|\s*->\s*\w+)*\s*(?:[-+*/|&^]?=(?!=)|\+\+|--)"
                    r"|(?:\+\+|--)\s*" + re.escape(o) + r"\b"))
                if w.search(line) and not re.match(
                        r"^\s*(?:static\s+|const\s+|extern\s+|volatile\s+|struct\s+|union\s+|unsigned\s+|signed\s+|__declspec\([^)]*\)\s*)*"
                        r"[\w\*]+[\s\*]+" + re.escape(o) + r"\s*(?:\[[^\]]*\]\s*)*=", line):
                    rec(o, f, "writes", n)
                rx = decl_rx.get(o) or decl_rx.setdefault(o, re.compile(
                    r"^\s*(?:extern\s+|__declspec\([^)]*\)\s*)?(?:const\s+|volatile\s+|struct\s+|union\s+|unsigned\s+|signed\s+)*"
                    r"[\w\*]+[\s\*]+" + re.escape(o) + r"\s*(?:\[[^\]]*\]\s*)*(?:=.*)?;\s*$"))
                rec(o, f, "decls" if rx.match(line) else "uses", n)
    return found


def main():
    port = Path(opt("--port", os.environ.get("FZGX_PORT") or str(ROOT / ".fzgx/portable/port")))
    port_inc = opt("--port-include", str(ROOT / ".fzgx/portable/port_include"))
    common = ["--target=aarch64-none-elf", *portflags.clang_front(port),
              "-I", str(ROOT / "include"), "-I", port_inc,
              *portflags.version_defines("GFZE01"), "-ferror-limit=0",
              "-w"]
    rels = _clang.source_files(["--only", opt("--only")] if "--only" in sys.argv else [])
    jobs = [(str(ROOT / r), r, common) for r in rels]
    for spec in [sys.argv[i + 1] for i, a in enumerate(sys.argv) if a == "--file"]:
        src, _, as_ = spec.partition("=")   # an old revision of a file, reported as AS
        jobs = [j for j in jobs if j[1] != as_] if as_ else []
        jobs.append((str(Path(src).resolve()), as_ or src, common))
    n = int(opt("--jobs", os.cpu_count() or 1))
    with multiprocessing.get_context("fork").Pool(n) as p:
        res = p.map(per_file, jobs, chunksize=2)
    owners = {}   # object name -> [(file, def)] over every scanned file (owners live in data units too)
    for r in res:
        for d in r["defs"]:
            owners.setdefault(d["name"], []).append((r["file"], d))
    secs = owner_sections()
    for r in res:
        for d in r["finds"]:
            own, kind = owner_of(d["name"])
            off = offset_of(d["name"], own) if own else None
            d["own0"], d["kind"] = own, kind
            d["own"], d["off"] = retarget(own, off)
    users = other_users({d["own"] for r in res for d in r["finds"]} - {""})
    out = []
    for r in res:
        for d in r["finds"]:
            own, kind, off = d["own"], d["kind"], d["off"]
            od = next((o for f, o in owners.get(own, []) if not NAME_RE.search(o["name"])), None) if own else None
            if kind == "obj" and od is not None:
                same = bool(d["init"]) == bool(od["init"]) and d["init"] == od["init"]
                cmp = "same initializer" if same else "initializer differs"
            elif kind == "obj":
                cmp = "owner definition not found"
            else:
                cmp = "owner sub-range (not comparable)" if own else "no owner named"
            ofiles = users.get(own, {})
            # other files: a data unit only defines the owner
            oc = [u for u in ofiles if u != r["file"] and "/data/" not in u and u.endswith(".c")
                  and not u.endswith("_regional.c") and (ofiles[u]["uses"] or ofiles[u]["marks"])]
            hdr = [u for u in ofiles if u.endswith(".h")]
            hdr_macro = any(ofiles[u]["uses"] for u in hdr)
            same_uses = ofiles.get(r["file"], {}).get("uses", [])
            # the owner is assigned somewhere outside the copy's own definition
            owner_written = any(ofiles[u]["writes"] for u in ofiles if "/data/" not in u)
            sec, osize = secs.get(own, ("", 0))
            if not own:
                verdict = "no-owner"
            elif d["partial"] != "full" and not d["const"] and sec and "bss" not in sec:
                verdict = "bad"              # zero/partial copy of an initialised retail object: the data is missing
            elif not oc and hdr:
                verdict = "header-only"      # only a header names the owner: check its includers
            elif not oc:
                verdict = "private"          # nothing else names the owner: its own storage is harmless
            elif d["const"] or (d["init"] and d["partial"] == "full" and not d["written"]):
                verdict = "const-shared"     # read-only copy (const, or initialised and never assigned) of a shared object
            else:
                verdict = "bad"
            old_verdict = verdict
            # retail image at the copy's offset in its owner
            retail = "n/a"
            if d.get("obj") is not None and off is not None and not d.get("reloc"):
                rb = retail_range(own, off, len(d["obj"]))
                if rb is not None:
                    retail = compare_bytes(d["obj"], rb, d["byteunit"] or d["unit"])
            elif d.get("reloc"):
                retail = "n/a (relocations)"
            elif d.get("obj") is not None and own and off is None:
                retail = locate(own, d["obj"], d["byteunit"] or d["unit"])
            own_defs = [o for f, o in owners.get(own, []) if f == r["file"] and not NAME_RE.search(o["name"])] if own else []
            # dtk under-sizes retail symbols, so a retail size alone proves nothing: the owner must be defined here
            sl = bool(off is not None and own_defs and (0 < own_defs[0]["size"] <= off or 0 < osize <= off))
            triage = TRIAGED.get((r["file"], d["name"]))
            written = d["written"] and not d["const"]
            harmless = ""
            if d["primer_only"]:
                harmless = "layout-primer"
            elif triage:
                harmless = "triaged: " + triage
            elif d["byteview"]:
                if retail in ("identical", "retail-words"):
                    harmless = "retail-bytes"   # equal as values of the cast's width: the view reads retail's data
                elif retail in ("n/a", "differs") and d["swapped_init"]:
                    harmless = "swapped-init"
                else:
                    verdict = "byte-view"
            elif not own:
                if written:
                    verdict = "unowned-written"
                else:
                    harmless = "unowned-readonly"
            elif not written and (retail == "differs" or (retail == "retail-bytes" and d["unit"] > 1)):
                # differs, or holds retail's byte string but is read as values (reversed)
                if CONV_INIT.match(d["init"]):
                    harmless = "converted-init"   # every element goes through a conversion macro: converted on purpose
                else:
                    verdict = "placeholder"
            elif sl:
                harmless = "slice"
            elif not written and not d["const"] and owner_written and (oc or same_uses) and sec and "rodata" not in sec \
                    and "sdata2" not in sec and retail in ("identical", "retail-words", "retail-bytes", "n/a"):
                verdict = "bad"              # initial image of an object other code assigns: the copy goes stale
            elif not written and retail in ("identical", "retail-words", "retail-bytes"):
                harmless = "identical"
            elif d["partial"] != "full" and not d["const"] and sec and "bss" not in sec and not written \
                    and retail not in ("identical", "retail-words", "retail-bytes"):
                verdict = "placeholder"      # zero/partial initialiser of an initialised retail object, not verified equal
            elif written and (oc or same_uses):
                verdict = "bad"              # writable copy, the owner is also named elsewhere: two states
            elif retail in ("identical", "retail-words", "retail-bytes") and d["partial"] != "full":
                harmless = "identical"       # zero/partial initialiser equal to the retail bytes
            elif not oc and hdr and not hdr_macro:
                harmless = "decl-only"
            elif not oc and not hdr:
                harmless = "private"
            elif not oc:
                verdict = "header-only"
            elif verdict not in ("bad", "const-shared"):
                verdict = "const-shared"
            if harmless:
                verdict = "harmless"
            out.append({"check": "X-scaffold", "file": r["file"], "line": d["line"], "name": d["name"],
                        "kind": kind, "owner": own, "owner_section": sec, "owner_found": od is not None, "type": d["type"],
                        "const": d["const"], "initializer": d["init"][:60], "compare": cmp,
                        "refs": d["refs"][:8], "init_kind": d["partial"], "owner_users": oc[:6], "written": written,
                        "nrefs": d["nrefs"], "verdict": verdict, "harmless": harmless, "old_verdict": old_verdict,
                        "retail": retail, "owner_offset": off, "owner_named": d["own0"], "owner_written": owner_written, "same_file_uses": same_uses[:4],
                        "byte_view": d["byteview"]})
    out.sort(key=lambda f: (f["file"], f["line"]))
    import collections
    cnt = collections.Counter(f["verdict"] for f in out)
    defects = [f for f in out if f["verdict"] != "harmless"]
    print(f"{len(res)} files, {len(out)} X-scaffold findings, {len(defects)} defects:", dict(cnt))
    print("harmless by reason:", dict(collections.Counter(f["harmless"].split(":")[0] for f in out if f["harmless"])))
    print("retail compare:", dict(collections.Counter(f["retail"] for f in out)))
    print("old verdicts:", dict(collections.Counter(f["old_verdict"] for f in out)))
    if opt("--json"):
        Path(opt("--json")).write_text(json.dumps(out, indent=1))
    md = [f"# X-scaffold: {len(out)} findings ({len(defects)} defects, {len(out) - len(defects)} harmless)", ""]
    for f in out:
        if f["verdict"] == "harmless" and "--all" not in sys.argv:
            continue
        md.append(f"- {f['verdict']}{' (' + f['harmless'] + ')' if f['harmless'] else ''}: `{f['file']}:{f['line']}` "
                  f"`{f['name']}` ({f['type']}, {'const' if f['const'] else 'writable'}"
                  f"{', written' if f['written'] else ''}, owner `{f['owner'] or '?'}`, retail {f['retail']}, "
                  f"init `{f['initializer']}`, {f['nrefs']} refs at {f['refs']})"
                  + (f" BYTE-VIEW at {f['byte_view']}" if f["byte_view"] else ""))
    if opt("--md"):
        Path(opt("--md")).write_text("\n".join(md) + "\n")
    else:
        print("\n".join(md[2:]))


if __name__ == "__main__":
    main()
