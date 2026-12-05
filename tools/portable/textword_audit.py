#!/usr/bin/env python3
"""Text bytes stored or accessed as 32-bit words (the 4-bytes-reversed text class, M-133).

A string on the console is a byte sequence. Written as big-endian u32 literals (`0x53656C65`) or read
through a u32 view, it reads reversed inside every group of four bytes on a little-endian host
(`leSe`), and an `uptr`/`u64` element array spreads it over 8-byte cells. Three checks:

  W  (source)   an initialiser of a u32/s32/uptr/word-struct object holding text words that are not
                wrapped in FZGX_BE32_WORD(): bytes come out reversed. Branches `#ifdef __MWERKS__`
                are skipped (the console compiler keeps the big-endian literal).
  A  (source)   a text-named byte array member (`char name[..]`, `u8 text[..]`) read or written through
                a u32/u16 view or FZGX_BE*_ (a permuted string), or a text-named u32 member used as a
                string (`%s`, str*(), `(char *)&x`).
  O  (objects)  `--objects`: compiles the given sources with the port's GCC flags and, per data section,
                looks for a string of the MWCC baseline (`.fzgx/portable/mwcc_base`, retail bytes) that
                appears in the host object only reversed per 4 bytes or as the low words of 8-byte
                elements. `live` = a relocation reaches the section (text or pointer table), `dead` =
                no reference: harmless today, but one table rewire away from showing up.
                `--regional` (r340) adds the PAL/JP fragment units of the `*_regional.c` files (and the
                `compile_source` ones), compiled for GFZP01 and GFZJ01 with that region's defines, against the
                strings of the same retail module of the region (`build/<version>/<module>/obj/*.o`, the split
                objects) as well as the USA baseline; a row names the regional TU (`src/rel/.../x_regional.c`),
                as the source checks do, and a block both regions compile is reported once.

  python3 tools/portable/textword_audit.py [--only SUBSTR] [--json OUT] [--no-source]
  python3 tools/portable/textword_audit.py --objects [--regional] [--only SUBSTR] [--jobs N] [--module M] [--from-source]

Keys are stable (no line numbers): KIND|file|symbol|first characters of the text. Exit status 1 when a
finding remains (objects: a `live` one). Run from the repository root. Host compile needs the port
checkout (FZGX_PORT, default .fzgx/portable/port) and DEVKITA64.
"""
import argparse
import collections
import concurrent.futures
import glob
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path.cwd()
TEXTISH = re.compile(r"(name|text|str|msg|message|title|comment|label|path|file|date|word|caption)", re.I)
HEX8 = re.compile(r"(?<![\w(])0x([0-9A-Fa-f]{8})(?:[UuLl]{1,2})?\b")
DECL = re.compile(r"([A-Za-z_]\w*)\s*(?:\[[^=;]*\])*\s*=\s*\{")


ASCII_RUN = re.compile(rb"[\x20-\x7e\n]{6,}")
SJIS_RUN = re.compile(rb"(?:[\x81-\x9f\xe0-\xef][\x40-\x7e\x80-\xfc]){3,}")


def text_of_words(words):
    """The big-endian bytes of the words as text: (printable run or '', has SJIS run)."""
    data = b"".join(w.to_bytes(4, "big") for w in words)
    best = ""
    for m in ASCII_RUN.finditer(data):
        r = m.group()
        if sum(chr(c).isalpha() for c in r) >= 5 and len(set(r)) >= 4 and len(r) > len(best):
            best = r.decode("ascii")
    return best, bool(SJIS_RUN.search(data))


def strip_literals(line):
    return re.sub(r'"(\\.|[^"\\])*"|/\*.*?\*/|\'(\\.|[^\'\\])*\'', "", line)


def source_files(only):
    for base in ("src", "include"):
        for p in sorted((ROOT / base).rglob("*")):
            if p.suffix not in (".c", ".h"):
                continue
            rel = str(p.relative_to(ROOT))
            if only and only not in rel:
                continue
            yield p, rel


def check_words(p, rel, out):
    lines = p.read_text(errors="replace").split("\n")
    stack = []
    i = 0
    while i < len(lines):
        s = lines[i].strip()
        if s.startswith("#"):
            if re.match(r"#ifdef\s+__MWERKS__", s):
                stack.append("M")
            elif re.match(r"#ifndef\s+__MWERKS__", s):
                stack.append("H")
            elif s.startswith("#if"):
                stack.append("?")
            elif s.startswith("#else") and stack:
                stack[-1] = {"M": "H", "H": "M"}.get(stack[-1], "?")
            elif s.startswith("#endif") and stack:
                stack.pop()
            i += 1
            continue
        m = DECL.search(lines[i])
        if not m or "M" in stack:
            i += 1
            continue
        name, j, depth, block = m.group(1), i, 0, []
        while j < len(lines):
            block.append(lines[j])
            cl = strip_literals(lines[j])
            depth += cl.count("{") - cl.count("}")
            if depth <= 0:
                break
            j += 1
        words = [int(w, 16) for w in HEX8.findall(re.sub(r"/\*.*?\*/", "", "\n".join(block)))]
        text, sjis = text_of_words(words)
        if text or sjis:
            kind = "uptr-cells" if re.search(r"\b(uptr|sptr|u64|s64)\b", lines[i]) else "u32-words"
            shown = text[:24].replace("\n", " ") or "(SJIS)"
            out.append(dict(kind="W", file=rel, symbol=name, text=shown, detail=kind,
                            live=None, key="W|%s|%s|%s" % (rel, name, shown)))
        i = j + 1


def check_access(p, rel, fields_char, fields_word, out):
    if not fields_char and not fields_word:
        return
    cre = re.compile(r"\b(%s)\b" % "|".join(map(re.escape, sorted(fields_char)))) if fields_char else None
    wre = re.compile(r"\b(%s)\b" % "|".join(map(re.escape, sorted(fields_word)))) if fields_word else None
    seen = set()
    for ln in p.read_text(errors="replace").split("\n"):
        if cre and ("(u32 *)" in ln or "(s32 *)" in ln or "(u16 *)" in ln or "(uptr *)" in ln or "FZGX_BE" in ln):
            code = strip_literals(ln)
            for m in cre.finditer(code):
                f = m.group(1)
                if re.search(r"\*\s*\((?:u32|s32|u16|uptr)\s*\*\)[^;]*\b%s\b|FZGX_BE(?:32|16)_\w+\([^;]*\b%s\b|\((?:u32|s32|uptr)\s*\*\)\s*&?[^;]*\b%s\b" % (f, f, f), code) and ("c", f) not in seen:
                    seen.add(("c", f))
                    out.append(dict(kind="A", file=rel, symbol=f, text="byte array as word", detail=code.strip()[:60],
                                    live=None, key="A|%s|%s|byte-array-as-word" % (rel, f)))
        if wre and ("str" in ln or "(char *)" in ln or "(u8 *)" in ln):
            code = strip_literals(ln)
            for m in wre.finditer(code):
                f = m.group(1)
                if re.search(r"str(?:cpy|ncpy|len|cmp)\([^;]*\b%s\b|\((?:char|u8)\s*\*\)\s*&?[^;]*\b%s\b" % (f, f), code) and ("w", f) not in seen:
                    seen.add(("w", f))
                    out.append(dict(kind="A", file=rel, symbol=f, text="word array as text", detail=code.strip()[:60],
                                    live=None, key="A|%s|%s|word-array-as-text" % (rel, f)))


def source_audit(only):
    out = []
    files = list(source_files(None))
    decl_char, decl_word = collections.defaultdict(set), collections.defaultdict(set)
    texts = {}
    for p, rel in files:
        texts[rel] = p.read_text(errors="replace")
        for ln in texts[rel].split("\n"):
            m = re.match(r"\s*(?:const\s+)?(char|u8|s8)\s+(\w+)\[[^\]]+\]\s*;", ln)
            if m and TEXTISH.search(m.group(2)) and not m.group(2).startswith(("pad", "unk_")):
                decl_char[m.group(2)].add(rel)
            m = re.match(r"\s*(u32|s32)\s+(\w+)\[[^\]]+\]\s*;", ln)
            if m and TEXTISH.search(m.group(2)) and not m.group(2).startswith(("pad", "unk_")):
                decl_word[m.group(2)].add(rel)
    # a member is visible in its own file and in the files that include its header
    inc = {rel: set(re.findall(r'#include\s+"([^"]+)"', t)) for rel, t in texts.items()}
    for p, rel in files:
        if only and only not in rel:
            continue
        check_words(p, rel, out)
        vis = lambda decl: {f for f, hs in decl.items() if rel in hs or any(("include/" + h) in hs for h in inc[rel])}
        check_access(p, rel, vis(decl_char), vis(decl_word), out)
    return out


# ---------------------------------------------------------------- objects

def elf64(path):
    d = open(path, "rb").read()
    shoff = struct.unpack_from("<Q", d, 0x28)[0]
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", d, 0x3A)
    S = []
    for i in range(shnum):
        n, t, f, a, off, sz, link, info, al, es = struct.unpack_from("<IIQQQQIIQQ", d, shoff + i * shentsize)
        S.append(dict(n=n, t=t, off=off, sz=sz, link=link, info=info))
    so = S[shstrndx]["off"]
    for s in S:
        s["name"] = d[so + s["n"]:d.index(b"\0", so + s["n"])].decode()
    syms, rel = [], []
    for s in S:
        if s["t"] == 2:
            strt = S[s["link"]]["off"]
            for k in range(s["sz"] // 24):
                nm, info, oth, shndx, val, sz = struct.unpack_from("<IBBHQQ", d, s["off"] + k * 24)
                syms.append((d[strt + nm:d.index(b"\0", strt + nm)].decode(), info >> 4, shndx, val))
        elif s["t"] == 4:
            for k in range(s["sz"] // 24):
                off, info, add = struct.unpack_from("<QQq", d, s["off"] + k * 24)
                rel.append((s["info"], off, info >> 32, add))
    return d, S, syms, rel


def elf32be_data(path):
    d = open(path, "rb").read()
    shoff = struct.unpack_from(">I", d, 0x20)[0]
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", d, 0x2E)
    S = [struct.unpack_from(">IIIIIIIIII", d, shoff + i * shentsize) for i in range(shnum)]
    so = S[shstrndx][4]
    for n, t, f, a, off, sz, *_ in S:
        nm = d[so + n:d.index(b"\0", so + n)].decode()
        if t == 1 and sz and nm.startswith((".data", ".rodata", ".sdata")):
            yield d[off:off + sz]


ASCII = re.compile(rb"[\x20-\x7e\n]{8,}")
SJIS = re.compile(rb"(?:[\x81-\x9f\xe0-\xef][\x40-\x7e\x80-\xfc]){3,}")


def text_runs(d):
    out = set()
    for m in ASCII.finditer(d):
        r = m.group()
        # a word of five letters: printable bytes of a float/int table rarely hold one (r290)
        if sum(chr(c).isalpha() for c in r) >= 6 and len(set(r)) >= 5 and re.search(rb"[A-Za-z]{5}", r):
            out.add(r)
    for m in SJIS.finditer(d):
        r = m.group()
        if len({r[k:k + 2] for k in range(0, len(r), 2)}) >= 3 and len(r) >= 8:  # not a repeated double
            out.add(r)
    return out


def module_of(src):
    parts = Path(src).parts
    if parts[:2] == ("src", "dol"):
        return "main"
    if parts[:2] == ("src", "rel"):
        return parts[2]
    return None


VERSIONS = {"GFZE01": 0, "GFZP01": 1, "GFZJ01": 2}


def host_compile(src, outdir, ver="GFZE01"):
    port = os.environ.get("FZGX_PORT", str(ROOT / ".fzgx/portable/port"))
    gcc = os.environ.get("DEVKITA64", "/opt/devkitpro/devkitA64") + "/bin/aarch64-none-elf-gcc"
    inc = ROOT / ".fzgx/portable/port_include" / ver
    inc.mkdir(parents=True, exist_ok=True)
    gen = ROOT / "build" / ver / "include" / "sdk_addresses.h"       # what tools/portable/gccone.sh copies for the region
    if gen.exists() and (not (inc / gen.name).exists() or gen.stat().st_mtime > (inc / gen.name).stat().st_mtime):
        shutil.copy2(gen, inc / gen.name)
    o = os.path.join(outdir, ver + "_" + src.replace("/", "_") + ".o")
    cmd = [gcc, "-std=gnu11", "-O2", "-g0", "-fsigned-char", "-ffunction-sections", "-fdata-sections",
           "-march=armv8-a+crc+crypto", "-mtune=cortex-a57", "-mtp=soft", "-fPIE", "-fcommon", "-D__SWITCH__", "-nostdinc",
           "-ffreestanding", "-fno-builtin", "-w", "-include", port + "/src/compat/mwcc_intrinsics.h", "-I", port + "/src/compat",
           "-I", str(ROOT / "include"), "-I", str(inc), "-DBUILD_VERSION=%d" % VERSIONS[ver], "-DVERSION_" + ver, "-DNDEBUG=1",
           "-D__declspec(x)=", "-c", src, "-o", o]
    r = subprocess.run(cmd, capture_output=True, text=True)
    return o if r.returncode == 0 else None


# Objects of f32 / f64 words (struct members or integer-typed halves of a double) whose bytes happen to
# read as a Shift-JIS run; triaged by hand (r290), each by its definition.
NUMERIC_TRIAGE = {
    "interview_rodata",                          # InterviewRodata: f32 members and u32 halves of f64 constants
    "fn_17_3160__fzgx_pool_lbl_17_rodata_68",    # its unk_68 words: 0x43300000, 0x80000000, f64 pairs
    "lbl_17_data_5B4D0",                         # InterviewCameraMove[8]: f32 poses
}


def numeric_object(src, sym):
    """True when the object is an f32/f64/float/double table (its bytes only look like text)."""
    if sym in NUMERIC_TRIAGE:
        return True
    decl = re.compile(r"\b(?:f32|f64|float|double)\s+%s\s*\[" % re.escape(sym))
    for p in (ROOT / src, ROOT / Path(src).parent / "data" / (sym + ".c")):
        if p.is_file() and decl.search(p.read_text(errors="replace")):
            return True
    return False


def object_findings(obj, src, baseline_runs):
    d, S, syms, rel = elf64(obj)
    bad = {}
    for i, s in enumerate(S):
        if s["t"] != 1 or not s["name"].startswith((".data", ".rodata", ".sdata")):
            continue
        b = d[s["off"]:s["off"] + s["sz"]]
        n = len(b) // 4 * 4
        rv = b"".join(b[k:k + 4][::-1] for k in range(0, n, 4))
        lo = b"".join(b[k:k + 4][::-1] for k in range(0, len(b) - 3, 8))
        hits = [r for r in text_runs(rv) | text_runs(lo) if r in baseline_runs and r not in b]
        if hits:
            bad[i] = hits
    if not bad:
        return []
    reach, work = {}, []
    for sec, off, symi, add in rel:
        if S[sec]["name"].startswith(".text"):
            t = syms[symi][2]
            if 0 < t < len(S) and t not in reach:
                reach[t] = "live"
                work.append(t)
    for name, bind, shndx, val in syms:
        if bind == 1 and 0 < shndx < len(S) and shndx not in reach and S[shndx]["name"].startswith((".data", ".rodata", ".sdata")):
            reach[shndx] = "global"
            work.append(shndx)
    byrel = collections.defaultdict(list)
    for sec, off, symi, add in rel:
        byrel[sec].append(syms[symi][2])
    while work:
        x = work.pop()
        for t in byrel.get(x, []):
            if 0 < t < len(S) and t not in reach:
                reach[t] = "live"
                work.append(t)
    out = []
    for i, hits in bad.items():
        sym = re.sub(r"^\.(data|rodata|sdata)(\.rel(\.ro)?(\.local)?)?\.", "", S[i]["name"])
        best = sorted(hits, key=len)[-1].decode("latin1")
        txt = re.sub(r"[^\x20-\x7e]", ".", best)[:24]
        state = reach.get(i, "dead")
        if numeric_object(src, sym):
            continue
        out.append(dict(kind="O", file=src, symbol=sym, text=txt, detail="%d string(s) reversed/cell-split" % len(hits),
                        live=state, key="O|%s|%s|%s" % (src, sym, txt)))
    return out


def retail_runs(mod, ver):
    """Text runs of the retail split objects of the region (build/<version>/<module>/obj/*.o; the DOL's are in build/<version>/obj)."""
    d = ROOT / "build" / ver / ("obj" if mod == "main" else mod + "/obj")
    r = set()
    for o in glob.glob(str(d / "*.o")):
        for dd in elf32be_data(o):
            r |= text_runs(dd)
    return r


def regional_sources(only, module):
    """[(version, unit path as the build compiles it, file name of its rows, module)] of the PAL/JP fragment units and the
    `compile_source` files of both regions. The row file is the `*_regional.c` a unit was cut from."""
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    import regunits
    out = []
    for ver in ("GFZP01", "GFZJ01"):
        for u in regunits.all_units(ver):
            tu = regunits.unit_tu(u) or u
            m = module_of(tu)
            if m and (not module or m == module) and (not only or only in tu or only in u):
                out.append((ver, u, tu, m))
    return out


def object_audit(only, jobs, module, files=None, regional=False):
    base = ROOT / ".fzgx/portable/mwcc_base"
    cache = {}

    def runs_of(mod, ver="GFZE01"):
        if (mod, ver) not in cache:
            r = set()
            for o in glob.glob(str(base / mod / "**/*.o"), recursive=True):
                for dd in elf32be_data(o):
                    r |= text_runs(dd)
            cache[(mod, ver)] = r | (retail_runs(mod, ver) if ver != "GFZE01" else set())
        return cache[(mod, ver)]

    srcs = []                       # (compile path, version, file of the rows, module)
    for p in sorted((ROOT / "src").rglob("*.c")):
        rel = str(p.relative_to(ROOT))
        if rel.endswith("_regional.c") or (only and only not in rel) or (files is not None and rel not in files):
            continue
        m = module_of(rel)
        if m and (not module or m == module) and (base / m).is_dir():
            srcs.append((rel, "GFZE01", rel, m))
    if regional:
        srcs += [(u, ver, tu, m) for ver, u, tu, m in regional_sources(only, module) if files is None or tu in files]
    out = {}
    with tempfile.TemporaryDirectory() as td, concurrent.futures.ThreadPoolExecutor(jobs) as ex:
        futs = {ex.submit(host_compile, s, td, ver): (s, ver, tu, m) for s, ver, tu, m in srcs}
        for fut in concurrent.futures.as_completed(futs):
            s, ver, tu, m = futs[fut]
            o = fut.result()
            if o:
                for f in object_findings(o, tu, runs_of(m, ver)):
                    old = out.get(f["key"])      # a block both regions compile (or a symbol of two units) once, the worse state kept
                    if old is None or ("live", "global", "dead").index(f["live"]) < ("live", "global", "dead").index(old["live"]):
                        out[f["key"]] = f
            else:
                print("compile failed: " + s, file=sys.stderr)
    return list(out.values())


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--only")
    ap.add_argument("--json")
    ap.add_argument("--no-source", action="store_true")
    ap.add_argument("--objects", action="store_true")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--module")
    ap.add_argument("--from-source", action="store_true", help="--objects: compile only the files the source check flags")
    ap.add_argument("--regional", action="store_true",
                    help="--objects: also the PAL/JP fragment units of the *_regional.c files, per region (see the module docstring)")
    a = ap.parse_args()
    if a.objects:
        files = {f["file"] for f in source_audit(a.only) if f["kind"] == "W"} if a.from_source else None
        found = object_audit(a.only, a.jobs, a.module, files, a.regional)
    else:
        found = [] if a.no_source else source_audit(a.only)
    found.sort(key=lambda f: f["key"])
    for f in found:
        print("%-5s %s%s" % (f["live"] or "", f["key"], "  [" + f["detail"] + "]" if f["kind"] != "A" else ""))
    print("%d finding(s)" % len(found))
    if a.json:
        Path(a.json).write_text(json.dumps(found, indent=1))
    bad = [f for f in found if f["live"] in (None, "live", "global")]
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
