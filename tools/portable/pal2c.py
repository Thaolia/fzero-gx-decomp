"""pal2c.py : PAL-only retail data run (a dtk split object of the PAL REL) -> a C fragment placed by `pal_split`.

  pal2c.py --new MODULE START END   fragment for the run START..END (PAL addresses, hex) of MODULE (main_rel | customize): writes src/rel/...
                                    /lbl_<n>_data_<START>_palonly.c and appends its regional_fragments.json entry (pal_split)
  pal2c.py --regen                  every pal_split fragment again from its retail object (rewrites the sources)
  pal2c.py --check                  the same without writing: exit 1 if a source differs from what the retail object gives

Needs the PAL split and build of the checkout (`configure.py --version GFZP01 && ninja build/GFZP01/ok`: the retail objects under
build/GFZP01/<module>/obj/ and the rebuilt REL). Objects follow the retail symbol table (GLOBAL OBJECT symbols), unnamed/padding bytes
become fzgx_gap_<m|c><ADDR> raw objects, every 4-byte word that carries a relocation becomes a pointer member naming the retail relocation
target (+ addend). Text the retail split cuts before its NUL (the terminator is the first byte of the next object) gets a host-only
`#else` definition holding the whole string. The MWCC branch is the retail bytes, verified by objdiff, the link and `dtk shasum`."""
import subprocess, re, sys, json, os, collections, tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
B = str(ROOT / "build" / "binutils") + "/"

def readobj(path, sec=".data"):
    out = subprocess.run([B + "powerpc-eabi-readelf", "-sW", path], capture_output=True, text=True, check=True).stdout
    syms = []
    for l in out.splitlines():
        m = re.match(r"\s*\d+:\s+([0-9a-f]+)\s+(\d+)\s+(\w+)\s+(\w+)\s+(\w+)\s+(\w+)\s+(\S+)", l)
        if m:
            val, size, typ, bind, vis, ndx, name = int(m[1], 16), int(m[2]), m[3], m[4], m[5], m[6], m[7]
            if typ == "OBJECT" and ndx == "1": syms.append((val, size, name, bind))
    rl = subprocess.run([B + "powerpc-eabi-readelf", "-rW", path], capture_output=True, text=True, check=True).stdout
    rel = {}
    for l in rl.splitlines():
        m = re.match(r"([0-9a-f]{8})\s+[0-9a-f]+\s+(R_PPC_\w+)\s+[0-9a-f]+\s+(\S+) ([+-]) (?:0x)?([0-9a-f]+)", l)
        if m: rel[int(m[1], 16)] = (m[2], m[3], int(m[5], 16) * (1 if m[4] == "+" else -1))
        elif re.match(r"[0-9a-f]{8}\s", l): raise SystemExit("unparsed reloc line %r" % l)
    with tempfile.TemporaryDirectory() as td:
        tmp = os.path.join(td, "sec.bin")
        subprocess.run([B + "powerpc-eabi-objcopy", "-O", "binary", "-j", sec, path, tmp], check=True)
        data = open(tmp, "rb").read()
    return sorted(syms), rel, data

LAST_PARTS = None
def lowbit(a): return a & -a

def cstr(b):
    o = []
    for c in b:
        if c in (0x22, 0x5c) or not (0x20 <= c < 0x7f) or c == 0x3f: o.append("\\%03o" % c)
        else: o.append(chr(c))
    return '"' + "".join(o) + '"'

def texty(b):
    """printable / Shift-JIS text with NULs, ending in NUL"""
    return b[-1:] == b"\0" and any(b) and all(c == 0 or c >= 0x20 for c in b)

def gen(path, base, rename, anchors_note="", sec=".data", cut=None, padnames={}, align8=True, usatypes={}, tag="", module="main_rel", note="", tail=None):
    syms, rel, data = readobj(path, sec)
    n = len(data)
    CT = 'const ' if sec == '.rodata' else ''
    SD = '__declspec(section "%s")' % sec
    lo, hi = (0, n) if cut is None else cut
    items = []   # (off, size, name or None)
    pos = lo
    for val, size, name, bind in syms:
        if val < lo or val >= hi: continue
        if size == 0: raise SystemExit("zero-size symbol %s" % name)
        if val > pos: items.append((pos, val - pos, None))
        if bind == "GLOBAL" and not name.startswith(("gap_", "pad_")): items.append((val, size, name))
        else: items.append((val, size, None))
        pos = val + size
    if pos < hi: items.append((pos, hi - pos, None))
    # merge consecutive anonymous items
    merged = []
    for it in items:
        if it[2] is None and merged and merged[-1][2] is None and merged[-1][0] + merged[-1][1] == it[0]:
            merged[-1] = (merged[-1][0], merged[-1][1] + it[1], None)
        else: merged.append(it)
    items = []
    for off, size, name in merged:
        if name is None:
            ro = sorted(o for o in rel if off <= o < off + size)
            if ro:
                s0, e0 = ro[0], ro[-1] + 4
                if s0 > off: items.append((off, s0 - off, None))
                items.append((s0, e0 - s0, "TAB%X" % (base + s0)))
                if e0 < off + size: items.append((e0, off + size - e0, None))
                continue
        items.append((off, size, name))
    # mwcc aligns every .data object to 4: an item that starts at 2 mod 4 cannot be an object, it is folded into the one before it
    fold = []
    for off, size, name in items:
        if (base + off) % 4:
            if name is not None and not name.startswith("TAB"): raise SystemExit("named object %s at %X is not 4-aligned" % (name, base + off))
            if not fold: raise SystemExit("misaligned first item")
            fold[-1] = (fold[-1][0], fold[-1][1] + size, fold[-1][2])
        else: fold.append((off, size, name))
    items = fold
    nm = lambda s: rename.get(s, s)
    ext = collections.OrderedDict(); defined = {}
    decl = []; body = []; typedefs = []
    names = []
    for off, size, name in items:
        addr = base + off
        al = min(8, lowbit(addr)) if align8 else 4
        chunk = data[off:off + size]
        relocs = {o - off: rel[o] for o in rel if off <= o < off + size}
        if name is not None and name.startswith("TAB"):
            name = padnames.get(addr, "fzgx_tab_%s%X" % (tag, addr))
        elif name is not None:
            name = nm(name); names.append(name)
        if name is None:
            body.append("#pragma explicit_zero_data on")
            body.append('%s %su8 fzgx_gap_%s%X[%d] __attribute__((aligned(%d))) = {%s};' %
                        (SD, CT, tag, addr, size, al, ", ".join("0x%02X" % b for b in chunk)))
            body.append("#pragma explicit_zero_data reset"); body.append("")
            continue
        if not relocs:
            cont = b""
            if tail is not None and size >= 2 and 0 not in chunk and all(c >= 0x20 for c in chunk):
                # text whose terminator is the first byte(s) of the next object: the retail split cuts it, the host (one
                # object per name, no neighbour in memory) would read past it
                nxt = tail(addr + size)
                if 0 in nxt: cont = nxt[:nxt.index(0) + 1]
            if cont:
                full = chunk + cont
                decl.append("#ifdef __MWERKS__\nextern u8 %s[%d];\n#else\nextern char %s[%d];\n#endif" % (name, size, name, len(full))); defined[name] = ("u8", size)
                body.append("#ifdef __MWERKS__")
                body.append("#pragma explicit_zero_data on")
                body.append('%s u8 %s[%d] __attribute__((aligned(%d))) = {%s};' % (SD, name, size, al, ", ".join("0x%02X" % b for b in chunk)))
                body.append("#pragma explicit_zero_data reset")
                body.append("#else")
                body.append("/* the string continues in the next object (%d byte(s) of it here, up to its NUL): the host reads it whole */" % len(cont))
                body.append('char %s[%d] __attribute__((aligned(%d))) = %s;' % (name, len(full), al, cstr(full)))
                body.append("#endif"); body.append("")
                continue
            if texty(chunk):
                typ = "char"; init = cstr(chunk)
            else:
                typ = "u8"; init = "{%s}" % ", ".join("0x%02X" % b for b in chunk)
            decl.append("extern %s%s %s[%d];" % (CT, typ, name, size)); defined[name] = (typ, size)
            body.append("#pragma explicit_zero_data on")
            body.append('%s %s%s %s[%d] __attribute__((aligned(%d))) = %s;' % (SD, CT, typ, name, size, al, init))
            body.append("#pragma explicit_zero_data reset"); body.append("")
            continue
        # relocated words
        for o in relocs:
            if o % 4 or relocs[o][0] != "R_PPC_ADDR32": raise SystemExit("odd reloc %s in %s" % (relocs[o], name))
        if size % 4: raise SystemExit("relocated object %s size %d not a multiple of 4" % (name, size))
        words = []   # (kind, ...) kind 'p' (target, addend) or 'v' value
        for w in range(0, size, 4):
            if w in relocs:
                r = relocs[w]; t = nm(r[1]); ext.setdefault(t, 1)
                words.append(("p", t, r[2]))
            else:
                words.append(("v", int.from_bytes(chunk[w:w + 4], "big")))
        # runs
        pinit0 = lambda wd: "(u8 *)&%s%s" % (wd[1], (" + %d" % wd[2]) if wd[2] else "")
        runs = []
        for wd in words:
            if runs and runs[-1][0] == wd[0] and (wd[0] == "v" or True): runs[-1][1].append(wd)
            else: runs.append([wd[0], [wd]])
        if name in usatypes:
            # the USA data-import header already types this object (u8 * members, optional s16/u16 head words): positional initialiser
            ini = []
            for wd in words:
                if wd[0] == "p": ini.append(pinit0(wd))
                elif usatypes[name].endswith("8EB4"): ini.append("{0x%04X, 0x%04X}" % (wd[1] >> 16, wd[1] & 0xFFFF))
                else: ini.append("0x%08XU" % wd[1])
            tn = usatypes[name]
            decl.append("extern %s%s %s;" % (CT, tn, name)); defined[name] = (tn, size)
            body.append("#pragma explicit_zero_data on")
            body.append('%s %s%s %s __attribute__((aligned(%d))) = {\n    %s\n};' % (SD, CT, tn, name, al, ",\n    ".join(ini)))
            body.append("#pragma explicit_zero_data reset"); body.append("")
            continue
        def pinit(wd):
            return "(u8 *)&%s%s" % (wd[1], (" + %d" % wd[2]) if wd[2] else "") if wd[2] >= 0 else "(u8 *)&%s - %d" % (wd[1], -wd[2])
        if len(runs) == 1 and runs[0][0] == "p":
            typ = "u8 *"; arr = "[%d]" % len(words)
            init = "{\n    " + ",\n    ".join(pinit(w) for w in words) + ",\n}"
            if len(words) > 1:
                lines = []; cur = []
                for w in words:
                    cur.append(pinit(w))
                    if len(cur) == 4: lines.append(", ".join(cur)); cur = []
                if cur: lines.append(", ".join(cur))
                init = "{\n    " + ",\n    ".join(lines) + ",\n}"
            decl.append("extern u8 *%s%s[%d];" % ("const " if CT else "", name, len(words))); defined[name] = ("ptrs", size)
            body.append("#pragma explicit_zero_data on")
            body.append('%s u8 *%s%s[%d] __attribute__((aligned(%d))) = %s;' % (SD, "const " if CT else "", name, len(words), al, init))
            body.append("#pragma explicit_zero_data reset"); body.append("")
            continue
        # struct of runs
        tname = "PalData_%s" % name
        mem = []; ini = []
        k = 0
        for kind, ws in runs:
            if kind == "p":
                if len(ws) == 1: mem.append("u8 *p%d;" % k); ini.append(pinit(ws[0]))
                else:
                    mem.append("u8 *p%d[%d];" % (k, len(ws))); ini.append("{" + ", ".join(pinit(w) for w in ws) + "}")
            else:
                if len(ws) == 1: mem.append("u32 v%d;" % k); ini.append("0x%08X" % ws[0][1])
                else:
                    mem.append("u32 v%d[%d];" % (k, len(ws))); ini.append("{" + ", ".join("0x%08X" % w[1] for w in ws) + "}")
            k += 1
        typedefs.append("typedef struct { %s } %s;" % (" ".join(mem), tname))
        decl.append("extern %s%s %s;" % (CT, tname, name)); defined[name] = (tname, size)
        body.append("#pragma explicit_zero_data on")
        body.append('%s %s%s %s __attribute__((aligned(%d))) = {\n    %s\n};' % (SD, CT, tname, name, al, ",\n    ".join(ini)))
        body.append("#pragma explicit_zero_data reset"); body.append("")
    extdecl = ["extern char %s[];" % t for t in ext if t not in defined]
    head = ['/* PAL fragment (M-160, pal_split): the PAL-only %s run 0x%X..0x%X of %s, PAL retail bytes written as C' % (sec, base + lo, base + hi, module),
            '   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.\n   Placed by `pal_split` (explicit PAL addresses): no USA counterpart.%s */' % note,
            '#include "types.h"', ""]
    global LAST_PARTS
    LAST_PARTS = dict(typedefs=typedefs, extdecl=extdecl, decl=decl, body=body)
    return "\n".join(head + typedefs + [""] + extdecl + decl + [""] + body) + "\n", names

def rel_tail(mod, start, data):
    """addr -> the module's .data bytes from addr on, read from the rebuilt REL (equal to the retail one: `dtk shasum`)"""
    import struct
    b = (ROOT / "build" / "GFZP01" / mod / (mod + ".rel")).read_bytes()
    n, off = struct.unpack(">II", b[0xC:0x14])
    for i in range(n):
        o, ln = struct.unpack(">II", b[off + 8 * i:off + 8 * i + 8])
        o &= ~1
        if o and ln >= start + len(data) and b[o + start:o + start + len(data)] == data:
            return lambda addr: b[o + addr:o + ln]
    raise SystemExit("the .data section of %s holding 0x%X..0x%X was not found" % (mod, start, start + len(data)))


def render(obj, mod, start, end):
    """C text of the retail object `obj` (the PAL run start..end of module mod) and its object names"""
    syms, rel, data = readobj(obj, ".data")
    if len(data) != end - start: raise SystemExit("%s holds 0x%X bytes, the run is 0x%X" % (obj, len(data), end - start))
    text, names = gen(obj, start, {}, tag="c" if mod == "customize" else "m", module=mod, tail=rel_tail(mod, start, data))
    sys.path.insert(0, str(ROOT / "tools"))
    from fzgx import lint
    out = []
    for ln in text.split("\n"):   # text words that look like RAM addresses (Shift-JIS kana): lint A1 wants a reason
        if (lint.HEX_RE.search(ln.split("//")[0]) and "fzgx-allow" not in ln and
                any(lo <= int(x.group(1), 16) <= hi for x in lint.HEX_RE.finditer(ln) for lo, hi in lint.RANGES)):
            ln += " // fzgx-allow: A1 Shift-JIS text words, not addresses"
        out.append(ln)
    return "\n".join(out), names


def split_run(u):
    m = re.search(r"start:0x(\w+) end:0x(\w+)", u["pal_split"][0])
    return int(m[1], 16), int(m[2], 16)


def main(argv):
    frag_path = ROOT / "config" / "GFZE01" / "regional_fragments.json"
    frags = json.loads(frag_path.read_text())
    if argv[:1] in (["--regen"], ["--check"]):
        # every pal_split fragment again from its retail object (build/GFZP01/<module>/obj/<source>.o after a GFZP01 split)
        bad = 0
        for u in frags:
            if not u.get("pal_split"): continue
            start, end = split_run(u)
            text, names = render(str(ROOT / "build" / "GFZP01" / u["module"] / "obj" / (u["source"][:-2] + ".o")), u["module"], start, end)
            p = ROOT / "src" / u["source"]
            if names != u["symbols"]: print("symbols differ:", u["source"]); bad += 1
            if not p.exists() or p.read_text() != text:
                bad += 1; print(("differs: " if argv[0] == "--check" else "written: ") + u["source"])
                if argv[0] == "--regen": p.write_text(text)
        print("pal2c: %d difference(s)" % bad)
        return 1 if bad and argv[0] == "--check" else 0
    if len(argv) == 4 and argv[0] == "--new":
        # a new fragment from the dtk auto object of the run: pal2c.py --new MODULE START END (hex, PAL addresses)
        mod, start, end = argv[1], int(argv[2], 16), int(argv[3], 16)
        pre = "lbl_3_data" if mod == "customize" else "lbl_1_data"
        source = ("rel/customize/regional/" if mod == "customize" else "rel/main_rel/data/regional/") + "%s_%X_palonly.c" % (pre, start)
        if any(u["source"] == source for u in frags): raise SystemExit("%s exists" % source)
        text, names = render(str(ROOT / "build" / "GFZP01" / mod / "obj" / ("auto_04_%08X_data.o" % start)), mod, start, end)
        (ROOT / "src" / source).parent.mkdir(parents=True, exist_ok=True)
        (ROOT / "src" / source).write_text(text)
        frags.append({"module": mod, "source": source, "symbols": names, "status": "matching", "data": True, "mw_version": None,
                      "extra_cflags": [], "matching_for": ["GFZP01"],
                      "pal_split": ["\t.data       start:0x%08X end:0x%08X align:8" % (start, end)]})
        frag_path.write_text(json.dumps(frags, indent=2) + "\n")
        print(source, len(names), "objects")
        return 0
    print(__doc__); return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
