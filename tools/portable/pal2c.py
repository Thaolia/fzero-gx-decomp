"""pal2c.py : PAL-only retail data run (a dtk split object of the PAL REL) -> a C fragment placed by `pal_split`.

  pal2c.py --new MODULE START END [UNIT]  fragment for the run START..END (PAL addresses, hex) of MODULE (main_rel | customize | title): writes src/rel/...
                                    /lbl_<n>_data_<START>_palonly.c and appends its regional_fragments.json entry (pal_split). UNIT: the start of the dtk
                                    unit (auto_04_<UNIT>_data) when the run is only a part of it (USA-named objects next to it that another source defines stay out)
  pal2c.py --extend MODULE START END  a run that starts 4 mod 8 (no unit can start there: MWCC aligns a unit's .data to 8 and pads) is appended
                                    to the data fragment that ends at START: its C gets the run between `pal2c:begin`/`pal2c:end` markers and its
                                    entry turns from regional_split into pal_split with the end moved to END (this drops the USA-delta proof)
  pal2c.py --new-ro MODULE START    a PAL-only .rodata unit (the dtk auto unit auto_03_<START>_rodata of the GFZP01 split) as typed C
                                    (f32 / f64 / u32 by the dtk word classes, byte data kept in retail order): writes src/rel/.../lbl_<n>_rodata_<START>_palonly.c
                                    and its pal_split entry. --regen / --check leave rodata fragments alone: --regen-ro / --check-ro
                                    rebuild them while the dtk unit of a GFZP01 split still exists
  pal2c.py --regen-ro / --check-ro  every rodata pal_split fragment again from its dtk unit (the same generator as --new-ro; --check-ro exits 1
                                    on a difference). The lfd / lfs reads of the module's PAL text decide which word pairs are doubles
  pal2c.py --extend-ro MODULE START END  the rodata analogue of --extend: the PAL-only .rodata unit START..END (it starts 4 mod 8, so no unit can) is
                                    appended to the .rodata fragment that ends at START, between `pal2c:begin`/`pal2c:end` markers; its entry turns from
                                    regional_split into pal_split with the end moved to END. --regen / --check / --regen-ro / --check-ro leave it alone
  pal2c.py --host-text              the PAL .data text objects of tools/portable/pal2c_host_text.json (names no PAL source defines for the host) as a
                                    host-only block (`#ifndef __MWERKS__`, between `pal2c:host-text begin/end` markers) at the end of the rodata
                                    fragment that points at them; --regen-ro / --check-ro keep and check it
  pal2c.py --regen                  every pal_split fragment again from its retail object (rewrites the sources, and the marked runs)
  pal2c.py --check                  the same without writing: exit 1 if a source differs from what the retail object gives

Needs the PAL split and build of the checkout (`configure.py --version GFZP01 && ninja build/GFZP01/ok`: the retail objects under
build/GFZP01/<module>/obj/ and the rebuilt REL). Objects follow the retail symbol table (GLOBAL OBJECT symbols), unnamed/padding bytes
become fzgx_gap_<m|c><ADDR> raw objects, every 4-byte word that carries a relocation becomes a pointer member naming the retail relocation
target (+ addend). Text the retail split cuts before its NUL (the terminator is the first byte of the next object) gets a host-only
`#else` definition holding the whole string. The MWCC branch is the retail bytes, verified by objdiff, the link and `dtk shasum`."""
import subprocess, re, sys, json, os, collections, tempfile
if __name__ == "__main__":      # r10: an audit that ignored --help ran in full (a __main__ block: not in the cache digest)
    if "-h" in sys.argv[1:] or "--help" in sys.argv[1:]:
        print(__doc__ or "usage: see the header of %s" % sys.argv[0])
        sys.exit(0)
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

# PAL .data objects the PAL host link already gets from a PAL source (linkcheck L-dup when a run defined them again): MWCC only in the run
DATA_HOST_DEFINED = {"lbl_1_data_41AF8": "sel_static_disp.c", "lbl_1_data_41B1C": "sel_static_disp.c", "lbl_1_data_41B3C": "sel_static_disp.c",
                     "lbl_1_data_41E1C": "sel_static_disp.c", "lbl_1_data_41E24": "sel_static_disp.c", "lbl_1_data_42118": "sel_static_disp.c"}
# pal_split data fragments written by hand as typed C (the generator writes name text as u32 words, which the little-endian host reads
# reversed): --regen / --check leave them alone, hostbytes.py is their check
HAND_TYPED = {"rel/main_rel/data/regional/lbl_1_data_820_palonly.c", "dol/data/regional/lbl_80128B00_palonly.c"}
# switch jump tables: code addresses of the PAL text, read by no host C (the host switches natively): MWCC only
DATA_MWCC_ONLY = {"jumptable_1_data_41AD0", "jumptable_1_data_4AD7C", "jumptable_1_data_41DF0", "jumptable_1_data_4BFD0", "jumptable_1_data_4BFF0",
                  "jumptable_1_data_4C010"}
# PAL functions no host source defines (no C yet, a USA name elsewhere): an object that points at one is MWCC only, the host keeps what it has
HOST_UNDEFINED_TARGETS = {"fn_1_14037C", "fn_1_14A870", "fn_1_14A874", "fn_1_14A878"}


def data_host_off(name, relocs):
    """True when the host must not get this object from a PAL .data run: another PAL source defines it, it is a jump table nothing reads on the
    host, or it points at a function the host does not define"""
    return (name in DATA_HOST_DEFINED or name in DATA_MWCC_ONLY or any(r[1] in HOST_UNDEFINED_TARGETS for r in relocs.values()))


def gen(path, base, rename, anchors_note="", sec=".data", cut=None, padnames={}, align8=True, usatypes={}, tag="", module="main_rel", note="", tail=None, scalars=None):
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
    cur_mark = None   # (index in body, MWCC only) of the object being written
    def close_object():
        if cur_mark is not None and cur_mark[1] and len(body) > cur_mark[0]:
            body[cur_mark[0]:] = ["#ifdef __MWERKS__"] + body[cur_mark[0]:] + ["#endif", ""]
    for off, size, name in items:
        close_object()
        addr = base + off
        al = min(8, lowbit(addr)) if align8 else 4
        chunk = data[off:off + size]
        relocs = {o - off: rel[o] for o in rel if off <= o < off + size}
        if name is not None and name.startswith("TAB"):
            name = padnames.get(addr, "fzgx_tab_%s%X" % (tag, addr))
        elif name is not None:
            name = nm(name); names.append(name)
        cur_mark = (len(body), name is not None and data_host_off(name, relocs))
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
            if scalars and name in scalars and size == 4:
                # the fragment this run is appended to already declares the object as a scalar (its code reads it as one): same type here
                typ = scalars[name]; raw = int.from_bytes(chunk, "big")
                if typ == "f32":
                    import struct
                    f = struct.unpack(">f", chunk)[0]; init = "%.9g" % f
                    if not any(c in init for c in ".en"): init += ".0"
                    init += "f"
                    if struct.pack(">f", float(init[:-1])) != chunk: raise SystemExit("%s: %s has no exact float literal" % (name, chunk.hex()))
                else:
                    init = "0x%08X" % raw if typ == "u32" else "(s32)0x%08X" % raw
                decl.append("extern %s %s;" % (typ, name)); defined[name] = (typ, size)
                body.append("#pragma explicit_zero_data on")
                body.append('%s %s %s __attribute__((aligned(%d))) = %s;' % (SD, typ, name, al, init))
                body.append("#pragma explicit_zero_data reset"); body.append("")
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
    close_object()
    extdecl = ["extern char %s[];" % t for t in ext if t not in defined]
    head = ['/* PAL fragment (M-160, pal_split): the PAL-only %s run 0x%X..0x%X of %s, PAL retail bytes written as C' % (sec, base + lo, base + hi, module),
            '   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.\n   Placed by `pal_split` (explicit PAL addresses): no USA counterpart.%s */' % note,
            '#include "types.h"', ""]
    global LAST_PARTS
    LAST_PARTS = dict(typedefs=typedefs, extdecl=extdecl, decl=decl, body=body)
    return "\n".join(head + typedefs + [""] + extdecl + decl + [""] + body) + "\n", names

RO_ASM = re.compile(r"# \.rodata:0x[0-9A-Fa-f]+ \| 0x([0-9A-Fa-f]+) \| size: 0x([0-9A-Fa-f]+)\n\.obj (\S+), (\w+)\n(.*?)\.endobj", re.S)
RO_SIZE = {"f": 4, "d": 8, "w": 4, "q": 8, "h": 2, "b": 1, "p": 4, "B": 4}
CTYPE = {"f": "f32", "d": "f64", "w": "u32", "q": "u64", "h": "u16", "b": "u8"}


def ro_layout(asm_text, data, base):
    """[(name, addr, size, [(kind, offset-in-object, count)])] of the dtk asm of a rodata unit: kind f f32, d f64, w u32, q u64, h u16,
    b u8, s string bytes (up to and including the NUL), p relocated word (the readelf relocation names its target). The asm only
    classifies the words; the values are read from the retail bytes."""
    out = []
    for m in RO_ASM.finditer(asm_text):
        addr, size, name = int(m[1], 16), int(m[2], 16), m[3]
        pos, runs = addr - base, []
        for l in m[5].splitlines():
            l = l.strip()
            if not l or l.startswith("#") or l.startswith(".hidden"): continue
            d = l.split()[0]
            if d == ".float": k = "f"
            elif d == ".double": k = "d"
            elif d == ".4byte": k = "w" if re.match(r"\.4byte 0x[0-9A-Fa-f]+", l) else "p"
            elif d == ".8byte": k = "q"
            elif d == ".2byte": k = "h"
            elif d == ".byte": k = "b"
            elif d == ".string":
                n = data.index(0, pos) + 1 - pos
                runs.append(["s", pos - (addr - base), n]); pos += n; continue
            else: raise SystemExit("unknown directive %r in %s" % (l, name))
            sz = RO_SIZE[k]
            cnt = len(l.split(None, 1)[1].split(",")) if k in ("b", "h", "w", "p") and "," in l else 1
            if cnt > 1:
                if runs and runs[-1][0] == k: runs[-1][2] += cnt
                else: runs.append([k, pos - (addr - base), cnt])
                pos += sz * cnt
                continue
            if k in ("d", "q") and (base + pos) % 8:
                # dtk calls a word pair a double / 8-byte word where MWCC could not have placed one: two 4-byte words
                for _ in range(2):
                    if runs and runs[-1][0] == "w": runs[-1][2] += 1
                    else: runs.append(["w", pos - (addr - base), 1])
                    pos += 4
                continue
            if runs and runs[-1][0] == k: runs[-1][2] += 1
            else: runs.append([k, pos - (addr - base), 1])
            pos += sz
        if pos - (addr - base) != size: raise SystemExit("%s: directives cover 0x%X bytes, the object has 0x%X" % (name, pos - (addr - base), size))
        out.append((name, addr, size, runs, m[4]))
    return out



def ro_sane(word):
    """a 4-byte word a game could read as a float: finite, zero or between 1e-10 and 1e15 in magnitude (a colour word whose low byte is the
    zero alpha reads as a float near 1e-19: it is bytes, and the host must see the retail byte order)"""
    import struct
    f = struct.unpack(">f", word)[0]
    return f == f and (f == 0.0 or 1e-10 <= abs(f) <= 1e15)


def ro_reads(module):
    """(doubles, floats): the rodata addresses (PAL section addresses) the PAL text of `module` reads with lfd / lfs. Straight-line tracking per
    function of the registers that hold a rodata symbol (lis/addi of sym@ha / sym@l, then a displacement), over every dtk asm file of the module:
    a word the text loads with lfd is a double, whatever dtk called it (it prints a word pair as two .4byte)."""
    syms = {}
    for l in open(ROOT / "config" / "GFZP01" / module / "symbols.txt"):
        m = re.match(r"(\S+) = \.rodata:0x([0-9A-Fa-f]+);", l)
        if m: syms[m[1]] = int(m[2], 16)
    dbl, flt = set(), set()
    insn = re.compile(r"\*/\s+(\w+)\s*(.*)$")
    nodest = ("st", "cmp", "mt", "tw", "ps_cmp", "fcmp", "dcb", "icb", "sync", "isync", "eieio")
    def num(t): return int(t, 0)
    for f in sorted((ROOT / "build" / "GFZP01" / module / "asm").glob("*.s")):
        regs = {}
        for l in f.read_text().splitlines():
            if l.startswith(".fn") or l.startswith(".endfn"): regs = {}; continue
            m = insn.search(l)
            if not m: continue
            op, args = m[1], [a.strip() for a in m[2].split(",")] if m[2] else []
            if op in ("bl", "bctrl", "blrl"):
                for r in ["r0"] + ["r%d" % i for i in range(3, 13)]: regs.pop(r, None)
                continue
            if op in ("lfd", "lfs") and len(args) == 2:
                mm = re.match(r"(\S+?)\((r\d+)\)$", args[1])
                if mm:
                    d, base = mm[1], mm[2]
                    a = None
                    if d.endswith("@l") and d[:-2] in syms: a = syms[d[:-2]]
                    elif re.match(r"-?(0x[0-9A-Fa-f]+|\d+)$", d) and base in regs: a = regs[base] + num(d)
                    if a is not None: (dbl if op == "lfd" else flt).add(a)
                continue
            if not args or not re.match(r"r\d+$", args[0]) or op.startswith(nodest): continue
            dest = args[0]
            if op in ("lis", "addis") and args[-1].endswith("@ha") and args[-1][:-3] in syms: regs[dest] = syms[args[-1][:-3]]
            elif op == "addi" and len(args) == 3 and args[2].endswith("@l") and args[2][:-2] in syms: regs[dest] = syms[args[2][:-2]]
            elif op == "addi" and len(args) == 3 and args[1] in regs and re.match(r"-?(0x[0-9A-Fa-f]+|\d+)$", args[2]): regs[dest] = regs[args[1]] + num(args[2])
            elif op == "mr" and len(args) == 2 and args[1] in regs: regs[dest] = regs[args[1]]
            else: regs.pop(dest, None)
    return dbl, flt


# byte-order sensitive words the consumers prove: the shadow table of fn_1_5233C reads `FontColor color` first in each 12-byte entry
RO_BYTES = {"lbl_1_rodata_2A98": set(range(0, 120, 12)),
            # colour words (RGB, zero alpha) whose bits are also a plausible float (-6.02, -1.86e-09): the port's memory-card text read them as bytes
            "lbl_1_rodata_5080": {0x44}, "lbl_1_rodata_93F0": {0x30}, "lbl_1_rodata_970C": {0x34},
            # winning: the RGBA colour 404088ff (64, 64, 136, 255) that the PAL text loads with lwz only
            "lbl_15_rodata_A4": {0xC}}


def ro_sane64(dword):
    """an 8-byte word a game could read as a double: finite, zero or between 1e-30 and 1e30 in magnitude"""
    import struct
    f = struct.unpack(">d", dword)[0]
    return f == f and (f == 0.0 or 1e-30 <= abs(f) <= 1e30)


def ro_refine(runs, chunk, forced=(), dbl=()):
    """dtk's word classes, corrected where a word cannot be what it says: a `.float` that is NaN / absurd, an integer word of 0x10000 or more
    that is not a plausible float, and a `.double` / `.8byte` that is not a plausible double are two 4-byte words, byte data (a colour, text)
    kept in retail byte order, because a host that reads them as bytes must see the retail order. Small integers stay u32."""
    out = []
    def add(k, o, n):
        if out and out[-1][0] == k and out[-1][1] + (RO_SIZE[k] * out[-1][2]) == o: out[-1][2] += n
        else: out.append([k, o, n])
    def word(kind, o):
        w = chunk[o:o + 4]
        v = int.from_bytes(w, "big")
        if o in forced: k = "B"
        elif kind == "f": k = "f" if ro_sane(w) else ("w" if v < 0x10000 else "B")
        else: k = "w" if (v < 0x10000 or ro_sane(w)) else "B"
        add(k, o, 1)
    wordk = {o + 4 * i: k for k, o, n in runs if k in ("f", "w") for i in range(n)}
    skip = -1
    for kind, o, n in runs:
        if kind == "s": out.append([kind, o, n]); continue
        if kind in ("d", "q"):
            for i in range(n):
                oo = o + 8 * i
                if (kind == "d" and ro_sane64(chunk[oo:oo + 8]) or oo in dbl) and oo not in forced and oo + 4 not in forced: add("d", oo, 1)
                else:
                    word("w", oo); word("w", oo + 4)
            continue
        if kind not in ("f", "w"): add(kind, o, n); continue
        for i in range(n):
            oo = o + 4 * i
            if oo < skip: continue
            if oo in dbl and oo + 4 in wordk and oo not in forced and oo + 4 not in forced: add("d", oo, 1); skip = oo + 8
            else: word(kind, oo)
    return out


def ro_f32(chunk):
    import struct
    f = struct.unpack(">f", chunk)[0]
    if f != f or f in (float("inf"), float("-inf")): return None
    if f == 0.0: return "-0.0f" if chunk[0] & 0x80 else "0.0f"
    for prec in (9, 17):
        t = "%.*g" % (prec, f)
        if struct.pack(">f", float(t)) == chunk:
            if not any(c in t for c in ".en"): t += ".0"
            return t + "f"
    return None


def ro_f64(chunk):
    import struct
    f = struct.unpack(">d", chunk)[0]
    if f != f or f in (float("inf"), float("-inf")): return None
    if f == 0.0: return "-0.0" if chunk[0] & 0x80 else "0.0"
    t = "%.17g" % f
    if struct.pack(">d", float(t)) != chunk: return None
    if not any(c in t for c in ".en"): t += ".0"
    return t


def ro_scalar(kind, chunk):
    """(C type, initialiser) of one word: a float or double whose bits a decimal literal reproduces, else the integer of the same width"""
    if kind == "f":
        v = ro_f32(chunk)
        if v is not None: return "f32", v
        return "u32", "0x%08XU" % int.from_bytes(chunk, "big")
    if kind == "d":
        v = ro_f64(chunk)
        if v is not None: return "f64", v
        return "u64", "0x%016XULL" % int.from_bytes(chunk, "big")
    if kind == "w": return "u32", "0x%08XU" % int.from_bytes(chunk, "big")
    if kind == "q": return "u64", "0x%016XULL" % int.from_bytes(chunk, "big")
    if kind == "h": return "u16", "0x%04X" % int.from_bytes(chunk, "big")
    return "u8", "0x%02X" % chunk[0]


def gen_ro(asm_path, obj_path, base, defined_elsewhere=lambda n: False, module="main_rel", tag="m", reads=((), ()), typed={}):
    """C text of one PAL-only rodata unit: typed objects whose host value is the retail value (f32/f64/u32 words by their dtk class), the MWCC
    branch being the same bytes. Names another source already defines for the host are `#ifdef __MWERKS__` only. `typed`: {name: (type, members)}
    objects the fragment's own headers already type (u32 words and function pointers), defined with that type, positional initialisers."""
    syms, rel, data = readobj(obj_path, ".rodata")
    layout = ro_layout(open(asm_path).read(), data, base)
    decl, body, typedefs, names, ext = [], [], [], [], collections.OrderedDict()
    for idx, (name, addr, size, runs, scope) in enumerate(layout):
        off = addr - base
        chunk = data[off:off + size]
        dbl_abs, flt_abs = reads
        # (a - addr) % 8: a word pair 8-aligned in the REL but at offset 4 mod 8 of its object stays two words. MWCC places every object that
        # holds an f64 member at 8, whatever pack / aligned(4) / `options align=packed` say (measured, GC/1.3.2: the object is placed 4 bytes later and
        # everything after it moves), so such an object cannot keep its retail address
        dbl = {a - addr for a in dbl_abs if addr <= a and a + 8 <= addr + size and (a - addr) % 8 == 0 and a % 8 == 0
               and a not in flt_abs and a + 4 not in flt_abs}
        runs = ro_refine(runs, chunk, RO_BYTES.get(name, ()), dbl)
        al = min(8, lowbit(addr)) if addr else 8
        gap = name.startswith(("gap_", "pad_"))
        if gap and size < 4 and not any(chunk) and idx + 1 < len(layout):
            # zero padding shorter than a word that the next object's own alignment already produces: MWCC aligns a small
            # array to a word, so an explicit object would push everything after it
            nxt = layout[idx + 1][1]
            if nxt == addr + size and size < min(8, lowbit(nxt)): continue
        if gap and rel_in(rel, off, size):
            # an unnamed run of retail words that carry relocations (a pointer table without a symbol): a pointer table object, not raw bytes
            name = "fzgx_tab_%s%X" % (tag, addr); gap = False
        elif gap: name = "fzgx_gap_%s%X" % (tag, addr)
        else: names.append(name)
        hostonly_off = (not gap) and defined_elsewhere(name)
        lines = []
        def emit(t, n, init, arr=""):
            lines.append("#pragma explicit_zero_data on")
            lines.append('__declspec(section ".rodata") const %s %s%s __attribute__((aligned(%d))) = %s;' % (t, n, arr, al, init))
            lines.append("#pragma explicit_zero_data reset")
        decls = []
        if name in typed:
            tn, mem = typed[name]
            if 4 * len(mem) != size: raise SystemExit("%s: the header type %s has %d bytes, the retail object 0x%X" % (name, tn, 4 * len(mem), size))
            ini = []
            for i, k in enumerate(mem):
                r = rel.get(off + 4 * i)
                if k == "p":
                    if r is None or r[2]: raise SystemExit("%s: member %d is a function pointer, the retail word is not a plain relocation" % (name, i))
                    ext.setdefault(r[1], 1); ini.append("(void (*)(void))&%s" % r[1])
                else:
                    if r is not None: raise SystemExit("%s: member %d is a word, the retail word carries a relocation" % (name, i))
                    ini.append("0x%08XU" % int.from_bytes(chunk[4 * i:4 * i + 4], "big"))
            emit(tn, name, "{\n    %s\n}" % ",\n    ".join(ini)); decls.append("extern const %s %s;" % (tn, name))
        elif gap or all(r[0] in ("b",) for r in runs) and not rel_in(rel, off, size):
            emit("u8", name, "{%s}" % ", ".join("0x%02X" % b for b in chunk), "[%d]" % size); decls.append("extern const u8 %s[%d];" % (name, size))
        elif len(runs) == 1 and runs[0][0] == "s":
            emit("char", name, cstr(chunk[:-1]) if chunk[-1] == 0 else "{%s}" % ", ".join("0x%02X" % b for b in chunk), "[%d]" % size)
            decls.append("extern const char %s[%d];" % (name, size))
        elif len(runs) == 1 and runs[0][0] == "B":
            emit("u8", name, "{%s}" % ", ".join("0x%02X" % b for b in chunk), "[%d]" % size); decls.append("extern const u8 %s[%d];" % (name, size))
        elif len(runs) == 1 and runs[0][0] != "p":
            k = runs[0][0]; n = runs[0][2]; sz = RO_SIZE[k]
            items = [ro_scalar(k, chunk[i * sz:(i + 1) * sz]) for i in range(n)]
            types = {t for t, _ in items}
            if len(types) == 1:
                t = items[0][0]
                if n == 1: emit(t, name, items[0][1]); decls.append("extern const %s %s;" % (t, name))
                else:
                    emit(t, name, "{\n    %s\n}" % ",\n    ".join(", ".join(v for _, v in items[i:i + 4]) for i in range(0, n, 4)), "[%d]" % n)
                    decls.append("extern const %s %s[%d];" % (t, name, n))
            else:
                # words a decimal literal cannot reproduce (NaN, infinities) next to floats: unsigned words keep every bit
                words = [ro_scalar("w" if k == "f" else "q", chunk[i * sz:(i + 1) * sz]) for i in range(n)]
                t = words[0][0]
                emit(t, name, "{\n    %s\n}" % ",\n    ".join(", ".join(v for _, v in words[i:i + 4]) for i in range(0, n, 4)), "[%d]" % n)
                decls.append("extern const %s %s[%d];" % (t, name, n))
        else:
            # mixed object (words of several kinds, relocated words): one struct, members in retail order
            members, inits = [], []
            pos = 0; k = 0
            tname = "PalRo_%s" % name
            def lay(t):
                return {"u8": 1, "u16": 2, "u32": 4, "f32": 4, "u64": 8, "f64": 8, "ptr": 4, "char": 1}[t]
            for kind, o, n in runs:
                if o != pos: raise SystemExit("%s: run at 0x%X, expected 0x%X" % (name, o, pos))
                if kind == "s":
                    members.append("char m%d[%d];" % (k, n)); inits.append(cstr(chunk[o:o + n - 1])); a = 1; pos += n
                elif kind == "p":
                    ws = []
                    for i in range(n):
                        r = rel.get(off + o + 4 * i)
                        if r is None: raise SystemExit("%s: relocated word at 0x%X has no relocation" % (name, o + 4 * i))
                        ext.setdefault(r[1], 1)
                        ws.append("(u8 *)&%s%s" % (r[1], (" + %d" % r[2]) if r[2] > 0 else (" - %d" % -r[2]) if r[2] < 0 else ""))
                    members.append("u8 *m%d[%d];" % (k, n) if n > 1 else "u8 *m%d;" % k); inits.append("{%s}" % ", ".join(ws) if n > 1 else ws[0]); a = 4; pos += 4 * n
                elif kind == "B":
                    members.append("u8 m%d[%d];" % (k, 4 * n)); inits.append("{%s}" % ", ".join("0x%02X" % b for b in chunk[o:o + 4 * n])); a = 1; pos += 4 * n
                else:
                    sz = RO_SIZE[kind]
                    items = [ro_scalar(kind, chunk[o + i * sz:o + (i + 1) * sz]) for i in range(n)]
                    ts = {t for t, _ in items}
                    if len(ts) > 1:
                        items = [ro_scalar("w" if kind == "f" else "q", chunk[o + i * sz:o + (i + 1) * sz]) for i in range(n)]
                    t = items[0][0]
                    members.append("%s m%d[%d];" % (t, k, n) if n > 1 else "%s m%d;" % (t, k))
                    inits.append("{%s}" % ", ".join(v for _, v in items) if n > 1 else items[0][1]); a = lay(t); pos += sz * n
                if (o % a) or (a > al): raise SystemExit("%s: member at 0x%X is not %d-aligned in a natural struct" % (name, o, a))
                k += 1
            # a struct holding a double is padded to a multiple of 8, the retail object may end on a word: pack(4) keeps its size, and the MWCC-only
            # size check turns any later layout drift into a compile error
            pack = size % 8 and any(m.startswith(("f64", "u64")) for m in members)
            td = "typedef struct { %s } %s;" % (" ".join(members), tname)
            typedefs.append("#pragma pack(push, 4)\n%s\n#pragma pack(pop)" % td if pack else td)
            typedefs.append("#ifdef __MWERKS__\ntypedef char %s_size[(sizeof(%s) == %d) ? 1 : -1];\n#endif" % (tname, tname, size))
            emit(tname, name, "{\n    %s\n}" % ",\n    ".join(inits)); decls.append("extern const %s %s;" % (tname, name))
        if hostonly_off:
            body.append("#ifdef __MWERKS__"); body.extend(lines); body.append("#endif")
        else: body.extend(lines)
        body.append("")
        decl.extend(decls)
    extdecl = ["extern char %s[];" % t for t in ext if t not in {n for n, _, _, _, _ in layout}]
    global LAST_PARTS
    LAST_PARTS = dict(typedefs=typedefs, extdecl=extdecl, decl=decl, body=body)
    head = ['/* PAL fragment (M-160, pal_split): the PAL-only .rodata run 0x%X..0x%X of %s, PAL retail bytes as typed C (f32 / f64 /' % (base, base + len(data), module),
            '   u32 words by their dtk class, strings, pointer tables with the retail relocation targets), so the host reads the retail values; data scaffold,',
            '   not game code. Placed by `pal_split` (explicit PAL addresses): no USA counterpart. Objects another source already defines for the host are',
            '   MWCC only. */', '#include "types.h"', ""]
    return "\n".join(head + typedefs + [""] + extdecl + decl + [""] + body) + "\n", names


# PAL objects the PAL host link already gets from a PAL source (linkcheck L-dup when the run defined them again): MWCC only in the run
RO_HOST_DEFINED = {"lbl_1_rodata_26F8": "sprite_pal56w_regional.c", "lbl_1_rodata_4AE0": "memcard_pal56w_regional.c",
                   "lbl_3_rodata_740": "toolkit_pal45_regional.c", "lbl_3_rodata_744": "toolkit_pal45_regional.c",
                   "lbl_10_rodata_158": "sel_b_pal43k_regional.c", "lbl_7_rodata_0": "story_mode_pal63w_regional.c",
                   "lbl_1_rodata_92B8": "lbl_1_rodata_83C0.c", "lbl_1_rodata_92C0": "sel_static_disp_b_regional.c",
                   "lbl_1_rodata_9318": "sel_static_disp_b_regional.c"}


def rel_in(rel, off, size):
    return any(off <= o < off + size for o in rel)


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


def lint_allow(s):
    """text words that look like RAM addresses (Shift-JIS kana): lint A1 wants a reason on the line"""
    sys.path.insert(0, str(ROOT / "tools"))
    from fzgx import lint
    out = []
    for ln in s.split("\n"):
        if (lint.HEX_RE.search(ln.split("//")[0]) and "fzgx-allow" not in ln and
                any(lo <= int(x.group(1), 16) <= hi for x in lint.HEX_RE.finditer(ln) for lo, hi in lint.RANGES)):
            ln += " // fzgx-allow: A1 Shift-JIS text words, not addresses"
        out.append(ln)
    return "\n".join(out)


def module_id(mod):
    """the REL module id of `mod` (config.json of the GFZP01 split), the n of its lbl_<n>_ names"""
    return str(next(m_["module_id"] for m_ in json.load(open(ROOT / "build" / "GFZP01" / "config.json"))["modules"] if m_["name"] == mod))


def data_tag(mod):
    """the infix of the generated raw-gap / table names of a .data run: c customize, m main_rel, <id>_ any other module"""
    return {"customize": "c", "main_rel": "m"}.get(mod) or module_id(mod) + "_"


def render(obj, mod, start, end, base=None, cut=None, existing=""):
    """C text of the retail object `obj` and its object names. Whole object: the PAL run start..end of module mod;
    with `cut` (offsets lo, hi) and `base` (the PAL address of the object's first byte): only that part."""
    syms, rel, data = readobj(obj, ".data")
    if cut is None and len(data) != end - start: raise SystemExit("%s holds 0x%X bytes, the run is 0x%X" % (obj, len(data), end - start))
    base = start if base is None else base
    text, names = gen(obj, base, {}, tag=data_tag(mod), module=mod, cut=cut, tail=rel_tail(mod, base, data),
                     scalars=dict((m[2], m[1]) for m in re.finditer(r"^extern (f32|u32|s32) (\w+);", existing, re.M)))
    return lint_allow(text), names


def appended(existing):
    """the body of the last gen() as a run appended to a fragment whose C is `existing`: no header, and no declaration of a name the
    fragment already mentions (its own type wins)"""
    P = LAST_PARTS
    seen = lambda n: re.search(r"\b%s\b" % re.escape(n), existing) is not None
    def decl_name(l):
        m = re.search(r"\b(\w+)(?:\[[^\]]*\])?;$", l)
        return m[1] if m else None
    keep = lambda l: not (l.startswith("extern") and decl_name(l) and seen(decl_name(l)))
    parts = list(P["typedefs"]) + [""] + [l for l in P["extdecl"] if keep(l)] + [l for l in P["decl"] if keep(l.split("\n")[0])] + [""] + P["body"]
    return lint_allow("\n".join(parts).strip("\n")) + "\n"


def rendered_lines(mod):
    """{source: split lines} of the PAL splits configure.py wrote for the module (build/GFZP01/splits)"""
    p = ROOT / "build" / "GFZP01" / "splits" / ("" if mod == "main" else mod) / "splits.txt"
    out = {}
    for b in p.read_text().split("\n\n")[1:]:
        L = b.strip().splitlines()
        if L and L[0].endswith(":"): out[L[0][:-1]] = L[1:]
    return out


def header_types(existing, names):
    """{name: (type, members)} of the objects in `names` that a header the source includes already types as a struct of u32 words and
    function pointers (`extern const T name;`): members 'u' (u32) or 'p' (void (*)(void))"""
    out = {}
    for h in re.findall(r'#include "([^"]+)"', existing):
        p = ROOT / "include" / h
        if not p.exists(): continue
        t = p.read_text()
        for n in names:
            m = re.search(r"typedef struct \{(.*?)\} (\w+);\s*extern const \2 %s;" % re.escape(n), t, re.S)
            if not m: continue
            mem = []
            for l in (x.strip() for x in m[1].splitlines()):
                if not l: continue
                if re.fullmatch(r"u32\s+\w+;", l): mem.append("u")
                elif re.fullmatch(r"void \(\*\w+\)\(void\);", l): mem.append("p")
                else: raise SystemExit("%s: member %r of %s is neither u32 nor a function pointer" % (n, l, m[2]))
            out[n] = (m[2], mem)
    return out


def widen_arrays(text, decls):
    """the source declares `extern const T n[j];` and the PAL object is `T n[k]` (another size): the earlier bound becomes `[]`"""
    for d in decls:
        m = re.fullmatch(r"extern (const )?([\w ]+?) (\w+)\[(\d+)\];", d)
        if not m: continue
        old = re.search(r"^extern %s%s %s\[(\d*)\];$" % (re.escape(m[1] or ""), re.escape(m[2]), m[3]), text, re.M)
        if old and old[1] != m[4]:
            text = text[:old.start()] + "extern %s%s %s[];" % (m[1] or "", m[2], m[3]) + text[old.end():]
    return text


HOST_TEXT_RE = re.compile(r"/\* pal2c:host-text begin \*/\n.*?/\* pal2c:host-text end \*/\n", re.S)
HOST_TEXT_FILE = ROOT / "tools" / "portable" / "pal2c_host_text.json"


def host_text_names():
    """{source: [PAL .data names]} of pal2c_host_text.json"""
    if not HOST_TEXT_FILE.exists(): return {}
    return {k: v for k, v in json.loads(HOST_TEXT_FILE.read_text()).items() if not k.startswith("_")}


def host_text_block(mod, names):
    """the host-only definitions of the PAL .data text objects `names` of `mod` (retail bytes, read from the dtk objects of the unit that holds each
    name; text the retail split cuts before its NUL is defined whole), between the host-text markers"""
    asm_dir = ROOT / "build" / "GFZP01" / mod / "asm"
    unit = {}
    for f in sorted(asm_dir.glob("auto_04_*_data.s")):
        for m in re.finditer(r"^\.obj (\S+), \w+$", f.read_text(), re.M):
            unit.setdefault(m[1], f.name[len("auto_04_"):-len("_data.s")])
    cache, rows = {}, []
    for n in names:
        if n not in unit: raise SystemExit("%s is in no auto .data unit of %s" % (n, mod))
        u = unit[n]
        if u not in cache:
            base = int(u, 16)
            syms, rel, data = readobj(str(ROOT / "build" / "GFZP01" / mod / "obj" / ("auto_04_%s_data.o" % u)), ".data")
            cache[u] = (base, {s[2]: s for s in syms}, rel, data, rel_tail(mod, base, data))
        base, bysym, rel, data, tail = cache[u]
        val, size, _, _ = bysym[n]
        chunk = data[val:val + size]
        if rel_in(rel, val, size): raise SystemExit("%s holds relocations: not text" % n)
        addr = base + val
        al = min(8, lowbit(addr))
        if not any(chunk): rows.append((addr, "char %s[%d] __attribute__((aligned(%d))) = {0};" % (n, size, al)))
        elif chunk[-1] == 0 and all(c == 0 or c >= 0x20 or c in (9, 10, 13) for c in chunk):
            rows.append((addr, "char %s[%d] __attribute__((aligned(%d))) = %s;" % (n, size, al, cstr(chunk))))
        elif 0 not in chunk and all(c >= 0x20 for c in chunk):
            nxt = tail(addr + size)
            if 0 not in nxt: raise SystemExit("%s: text with no NUL" % n)
            full = chunk + nxt[:nxt.index(0) + 1]
            rows.append((addr, "char %s[%d] __attribute__((aligned(%d))) = %s;" % (n, len(full), al, cstr(full))))
        else: raise SystemExit("%s (0x%X): not text" % (n, addr))
    out = ["/* pal2c:host-text begin */", "#ifndef __MWERKS__",
           "/* PAL text (retail bytes) that no PAL source defines for the host and the pointer tables above name: host only, MWCC links the retail object. */"]
    out += [r for _, r in sorted(rows)]
    out += ["#endif", "/* pal2c:host-text end */"]
    return lint_allow("\n".join(out)) + "\n"


RUN_RE = re.compile(r"/\* pal2c:begin (\w+)-(\w+) \*/\n(.*?)/\* pal2c:end \*/\n", re.S)


def split_run(u):
    m = re.search(r"start:0x(\w+) end:0x(\w+)", u["pal_split"][0])
    return int(m[1], 16), int(m[2], 16)


def main(argv):
    frag_path = ROOT / "config" / "GFZE01" / "regional_fragments.json"
    frags = json.loads(frag_path.read_text())
    if len(argv) == 4 and argv[0] == "--extend":
        mod, start, end = argv[1], int(argv[2], 16), int(argv[3], 16)
        idx = rendered_lines(mod)
        owner = [u for u in frags if u["module"] == mod and u.get("data") and not u.get("tu") and
                 any(re.match(r"\t\.data\s+start:0x\w+ end:0x%08X" % start, l) for l in idx.get(u["source"], []))]
        if len(owner) != 1: raise SystemExit("no single data fragment of %s ends at 0x%X in the PAL splits (run configure.py --version GFZP01 first)" % (mod, start))
        u = owner[0]
        src = ROOT / "src" / u["source"]
        text = src.read_text()
        if "pal2c:begin %X-%X " % (start, end) in text: raise SystemExit("already extended")
        _, names = render(str(ROOT / "build" / "GFZP01" / mod / "obj" / ("auto_04_%08X_data.o" % start)), mod, start, end, existing=text)
        body = appended(text)
        src.write_text(text.rstrip("\n") + "\n\n/* pal2c:begin %X-%X */\n" % (start, end) + body + "/* pal2c:end */\n")
        new = []
        for l in idx[u["source"]]:
            m = re.match(r"(\t\.data\s+start:0x\w+ end:0x)%08X(.*)" % start, l)
            new.append("%s%08X%s" % (m[1], end, m[2]) if m else l)
        u.pop("regional_split", None); u["pal_split"] = new
        u["symbols"] = u["symbols"] + [n for n in names if n not in u["symbols"]]
        frag_path.write_text(json.dumps(frags, indent=2) + "\n")
        print(u["source"], "+", len(names), "objects")
        return 0
    if len(argv) == 4 and argv[0] == "--extend-ro":
        mod, start, end = argv[1], int(argv[2], 16), int(argv[3], 16)
        idx = rendered_lines(mod)
        owner = [u for u in frags if u["module"] == mod and u.get("data") and not u.get("tu") and
                 any(re.match(r"\t\.rodata\s+start:0x\w+ end:0x%08X" % start, l) for l in idx.get(u["source"], []))]
        if len(owner) != 1: raise SystemExit("no single .rodata fragment of %s ends at 0x%X in the PAL splits (run configure.py --version GFZP01 first)" % (mod, start))
        u = owner[0]
        if not all(l.lstrip().startswith(".rodata") for l in idx[u["source"]]): raise SystemExit("%s holds sections other than .rodata" % u["source"])
        src = ROOT / "src" / u["source"]
        text = src.read_text()
        if "pal2c:begin %X-%X " % (start, end) in text: raise SystemExit("already extended")
        unit = "auto_03_%08X_rodata" % start
        asm = ROOT / "build" / "GFZP01" / mod / "asm" / (unit + ".s")
        m = re.search(r"# 0x([0-9A-Fa-f]+)\.\.0x([0-9A-Fa-f]+) \| size: 0x([0-9A-Fa-f]+)", asm.read_text())
        if int(m[1], 16) != start or int(m[2], 16) != end: raise SystemExit("%s is 0x%s..0x%s, not 0x%X..0x%X" % (unit, m[1], m[2], start, end))
        objs = str(ROOT / "build" / "GFZP01" / mod / "obj" / (unit + ".o"))
        own = [n for n, _, _, _, _ in ro_layout(asm.read_text(), readobj(objs, ".rodata")[2], start) if not n.startswith(("gap_", "pad_"))]
        other = {n for n in own if n in RO_HOST_DEFINED}
        typed = header_types(text, own)
        _, names = gen_ro(str(asm), objs, start, defined_elsewhere=lambda n: n in other, module=mod, tag=data_tag(mod), typed=typed, reads=ro_reads(mod))
        if other: print("host-defined elsewhere (MWCC only here):", ", ".join(sorted(other)))
        if typed: print("typed by the fragment's headers:", ", ".join(sorted(typed)))
        text = widen_arrays(text, LAST_PARTS["decl"])
        body = appended(text)
        src.write_text(text.rstrip("\n") + "\n\n/* pal2c:begin %X-%X */\n" % (start, end) + body + "/* pal2c:end */\n")
        new = []
        for l in idx[u["source"]]:
            m = re.match(r"(\t\.rodata\s+start:0x\w+ end:0x)%08X(.*)" % start, l)
            new.append("%s%08X%s" % (m[1], end, m[2]) if m else l)
        u.pop("regional_split", None); u["pal_split"] = new
        u["symbols"] = u["symbols"] + [n for n in names if n not in u["symbols"]]
        frag_path.write_text(json.dumps(frags, indent=2) + "\n")
        print(u["source"], "+", len(names), "objects")
        return 0
    if argv[:1] in (["--regen"], ["--check"]):
        # every pal_split fragment again from its retail object (build/GFZP01/<module>/obj/<source>.o after a GFZP01 split)
        bad = 0
        for u in frags:
            if not u.get("pal_split") or "GFZP01" not in u.get("matching_for", ["GFZP01"]): continue   # pal_split also places JP-only runs
            if any(l.lstrip().startswith(".rodata") for l in u["pal_split"]): continue
            if u["source"] in HAND_TYPED: continue
            start, end = split_run(u)
            obj = str(ROOT / "build" / "GFZP01" / u["module"] / "obj" / (u["source"][:-2] + ".o"))
            p = ROOT / "src" / u["source"]
            cur = p.read_text() if p.exists() else ""
            if RUN_RE.search(cur):
                # a data fragment that got runs appended (--extend): only the marked runs are generated
                new, pos = "", 0
                for m in RUN_RE.finditer(cur):
                    lo, hi = int(m[1], 16), int(m[2], 16)
                    render(obj, u["module"], lo, hi, base=start, cut=(lo - start, hi - start), existing=cur[:m.start()])
                    new += cur[pos:m.start(3)] + appended(cur[:m.start()]); pos = m.end(3)
                new += cur[pos:]
                text = new
            else:
                text, names = render(obj, u["module"], start, end)
                if names != u["symbols"]: print("symbols differ:", u["source"]); bad += 1
            if cur != text:
                bad += 1; print(("differs: " if argv[0] == "--check" else "written: ") + u["source"])
                if argv[0] == "--regen": p.write_text(text)
        print("pal2c: %d difference(s)" % bad)
        return 1 if bad and argv[0] == "--check" else 0
    if argv[:1] in (["--regen-ro"], ["--check-ro"]):
        # every rodata pal_split fragment again from its dtk unit (build/GFZP01/<module>/asm/auto_03_<START>_rodata.s and obj/, kept by a GFZP01
        # split made before the unit became a fragment): the same generator as --new-ro, the entry in regional_fragments.json untouched
        bad = 0
        for u in frags:
            ps = u.get("pal_split") or []
            if not ps or not ps[0].lstrip().startswith(".rodata") or "GFZP01" not in u.get("matching_for", ["GFZP01"]): continue
            mod = u["module"]
            cur = (ROOT / "src" / u["source"]).read_text()
            if RUN_RE.search(cur):
                # a rodata fragment that got runs appended (--extend-ro): only the marked runs are generated
                new, pos = "", 0
                for m in RUN_RE.finditer(cur):
                    lo, hi = int(m[1], 16), int(m[2], 16)
                    asm = ROOT / "build" / "GFZP01" / mod / "asm" / ("auto_03_%08X_rodata.s" % lo)
                    if not asm.exists(): print("no dtk unit for", u["source"], "run", m[1]); bad += 1; new = None; break
                    objs = str(ROOT / "build" / "GFZP01" / mod / "obj" / ("auto_03_%08X_rodata.o" % lo))
                    own = [n for n, _, _, _, _ in ro_layout(asm.read_text(), readobj(objs, ".rodata")[2], lo) if not n.startswith(("gap_", "pad_"))]
                    other = {n for n in own if n in RO_HOST_DEFINED}
                    gen_ro(str(asm), objs, lo, defined_elsewhere=lambda n: n in other, module=mod, tag=data_tag(mod), typed=header_types(cur[:m.start()], own),
                           reads=ro_reads(mod))
                    new += cur[pos:m.start(3)] + appended(cur[:m.start()]); pos = m.end(3)
                if new is None: continue
                text = new + cur[pos:]
                if cur != text:
                    bad += 1; print(("differs: " if argv[0] == "--check-ro" else "written: ") + u["source"])
                    if argv[0] == "--regen-ro": (ROOT / "src" / u["source"]).write_text(text)
                continue
            start = int(re.search(r"start:0x([0-9A-Fa-f]+)", ps[0])[1], 16)
            unit = "auto_03_%08X_rodata" % start
            asm = ROOT / "build" / "GFZP01" / mod / "asm" / (unit + ".s")
            if not asm.exists(): print("no dtk unit for", u["source"]); bad += 1; continue
            mid = re.search(r"\blbl_(\d+)_", asm.read_text())
            mid = mid[1] if mid else str(next(m_["module_id"] for m_ in json.load(open(ROOT / "build" / "GFZP01" / "config.json"))["modules"] if m_["name"] == mod))
            objs = str(ROOT / "build" / "GFZP01" / mod / "obj" / (unit + ".o"))
            own = [n for n, _, _, _, _ in ro_layout(asm.read_text(), readobj(objs, ".rodata")[2], start) if not n.startswith(("gap_", "pad_"))]
            other = {n for n in own if n in RO_HOST_DEFINED}
            text, names = gen_ro(str(asm), objs, start, defined_elsewhere=lambda n: n in other, module=mod, tag={"customize": "c", "main_rel": "m"}.get(mod, mid + "_"),
                                 reads=ro_reads(mod))
            text = lint_allow(text)
            if names != u["symbols"]: print("symbols differ:", u["source"]); bad += 1
            p = ROOT / "src" / u["source"]
            if u["source"] in host_text_names(): text += host_text_block(mod, host_text_names()[u["source"]])
            if p.read_text() != text:
                bad += 1; print(("differs: " if argv[0] == "--check-ro" else "written: ") + u["source"])
                if argv[0] == "--regen-ro": p.write_text(text)
        print("pal2c: %d difference(s)" % bad)
        return 1 if bad and argv[0] == "--check-ro" else 0
    if argv[:1] == ["--host-text"]:
        for source, names in host_text_names().items():
            u = next(x for x in frags if x["source"] == source)
            p = ROOT / "src" / source
            cur = HOST_TEXT_RE.sub("", p.read_text())
            p.write_text(cur + host_text_block(u["module"], names))
            print(source, len(names), "host-only text objects")
        return 0
    if len(argv) == 3 and argv[0] == "--new-ro":
        mod, start = argv[1], int(argv[2], 16)
        unit = "auto_03_%08X_rodata" % start
        asm = ROOT / "build" / "GFZP01" / mod / "asm" / (unit + ".s")
        mid = re.search(r"\blbl_(\d+)_", asm.read_text())
        mid = mid[1] if mid else module_id(mod)
        pre = "lbl_%s_rodata" % mid
        source = ("rel/%s/data/regional/" % mod if mod in ("main_rel", "title") else "rel/%s/regional/" % mod) + "%s_%X_palonly.c" % (pre, start)
        if any(u["source"] == source for u in frags): raise SystemExit("%s exists" % source)
        m = re.search(r"# 0x([0-9A-Fa-f]+)\.\.0x([0-9A-Fa-f]+) \| size: 0x([0-9A-Fa-f]+)", asm.read_text())
        lo, hi = int(m[1], 16), int(m[2], 16)
        if lo != start: raise SystemExit("%s starts at 0x%X" % (unit, lo))
        objs = str(ROOT / "build" / "GFZP01" / mod / "obj" / (unit + ".o"))
        own = [n for n, _, _, _, _ in ro_layout(asm.read_text(), readobj(objs, ".rodata")[2], start) if not n.startswith(("gap_", "pad_"))]
        other = {n for n in own if n in RO_HOST_DEFINED}
        text, names = gen_ro(str(asm), objs, start, defined_elsewhere=lambda n: n in other, module=mod, tag={"customize": "c", "main_rel": "m"}.get(mod, mid + "_"),
                             reads=ro_reads(mod))
        if other: print("host-defined elsewhere (MWCC only here):", ", ".join(sorted(other)))
        text = lint_allow(text)
        (ROOT / "src" / source).parent.mkdir(parents=True, exist_ok=True)
        (ROOT / "src" / source).write_text(text)
        frags.append({"module": mod, "source": source, "symbols": names, "status": "matching", "data": True, "mw_version": None,
                      "extra_cflags": [], "matching_for": ["GFZP01"],
                      "pal_split": ["\t.rodata     start:0x%08X end:0x%08X align:8" % (lo, hi)]})
        frag_path.write_text(json.dumps(frags, indent=2) + "\n")
        print(source, len(names), "objects")
        return 0
    if len(argv) in (4, 5) and argv[0] == "--new":
        # a new fragment from the dtk auto object of the run: pal2c.py --new MODULE START END (hex, PAL addresses)
        mod, start, end = argv[1], int(argv[2], 16), int(argv[3], 16)
        pre = "lbl_%s_data" % {"customize": "3", "main_rel": "1"}.get(mod, module_id(mod))
        source = ("rel/customize/regional/" if mod == "customize" else "rel/%s/data/regional/" % mod) + "%s_%X_palonly.c" % (pre, start)
        if any(u["source"] == source for u in frags): raise SystemExit("%s exists" % source)
        ubase = int(argv[4], 16) if len(argv) == 5 else start   # the dtk unit holding the run, when the run is only a part of it
        obj = str(ROOT / "build" / "GFZP01" / mod / "obj" / ("auto_04_%08X_data.o" % ubase))
        text, names = render(obj, mod, start, end, base=ubase, cut=(start - ubase, end - ubase) if len(argv) == 5 else None)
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
