#!/usr/bin/env python3
"""paltable_check: compare the PAL host definitions of the story chapter table and of its trigger arrays with retail PAL.
Read-only, no network.

Why: palstrings.py judges a cell of a table that is not bound by name on its content alone, so an English sentence copied into the
French column is `found` (it exists in PAL). The story chapter table `lbl_7_rodata_0` repeated English in its five language columns
that way (r930). This check is positional: field i of the host definition against word i of the retail object. The trigger arrays
the table names are compared the same way, record by record, in the same file and with the declared extent: the USA array of
chapter 4 `triggers[3]` had three records retail PAL does not have, and the PAL host ran them.

  python3 tools/portable/paltable_check.py            exit 1 on any difference
  python3 tools/portable/paltable_check.py --emit     write include/story/chapters_pal.inc from retail

Retail side: the split objects of the PAL story module (bytes and relocations of orig/GFZP01, so a PAL `ninja` must have
run) and the text of the relocation targets from palstrings' catalogue. Host side: every file of src/rel/story that defines the
table, preprocessed with the port's PAL defines; the initializer is compiled and run by gcc, so the C rules apply to it, not a
parser's. A pointer field must hold the retail string (bytes up to the NUL), NULL where retail has no relocation, and in the
trigger slots the array the USA table names at that position (NULL where retail PAL is), which the file must declare.

Without a PAL build the retail object is absent: the check prints SKIP and exits 0, as portflags.py does without the port.

Not seen: versions other than GFZP01, which object a pointer field of a trigger record names (only that both sides hold a
pointer there), and which definition the port links.
"""
import argparse
import re
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path.insert(0, str(HERE))
import palstrings  # noqa: E402
import portflags  # noqa: E402
from _elfmini import Elf  # noqa: E402

VERSION = "GFZP01"
SYMBOL = "lbl_7_rodata_0"
RETAIL = f"build/{VERSION}/story/obj/rel/story/regional/{SYMBOL}_palonly.o"
INC = ROOT / "include/story/chapters_pal.inc"
HEAD = re.compile(rf"\bconst\s+StoryChapter\s+{SYMBOL}\s*\[\s*10\s*\]\s*=\s*\{{")
# One chapter: 4 header bytes, then these pointer fields in order.
FIELDS = ([f"title[{i}]" for i in range(5)] + [f"movie[{i}]" for i in range(2)] + [f"triggers[{i}]" for i in range(4)]
          + ["course_name"] + [f"mission[{i}][{j}]" for i in range(5) for j in range(3)] + [f"story[{i}]" for i in range(5)])
CHAPTERS, SIZE = 10, 4 + 4 * len(FIELDS)
TRIGGERS = range(7, 11)
RECORD = 0x18  # one StoryTrigger: u16 type, u16 opcode, then five words; words 1, 2 and 4 may hold a pointer


def retail():
    """([(header bytes, [None | ('ref', name) | ('str', bytes)])]) of the retail table."""
    elf = Elf(ROOT / RETAIL)
    sym = next(y for y in elf.symbols if y.name == SYMBOL and 0 < y.shndx < len(elf.sections))
    if sym.size != CHAPTERS * SIZE:
        raise SystemExit(f"{RETAIL}: {SYMBOL} is {sym.size} bytes, expected {CHAPTERS * SIZE}")
    data = elf.data(sym.shndx)[sym.value:sym.value + sym.size]
    relocs = {off - sym.value: (elf.symbols[si].name, add) for off, _t, si, add in elf.relocs(sym.shndx)}
    objects = palstrings.load_corpus(VERSION).mods["story"]["by_name"]
    rows = []
    for c in range(CHAPTERS):
        base = c * SIZE
        cells = []
        for i in range(len(FIELDS)):
            off = base + 4 + 4 * i
            if off not in relocs:
                if data[off:off + 4] != b"\0\0\0\0":
                    raise SystemExit(f"retail word {off:#x} is not a pointer and not zero")
                cells.append(None)
                continue
            name, add = relocs[off]
            if i in TRIGGERS:
                cells.append(("ref", name))
            else:
                cells.append(("str", objects[name]["data"][add:].split(b"\0")[0]))
        rows.append((data[base:base + 4], cells))
    return rows


def preprocessed(path, version):
    """`path` preprocessed with the host defines of `version`, without the line markers."""
    rc, text, err = palstrings.preprocess(path.relative_to(ROOT), version, False)
    if rc != 0:
        raise SystemExit(f"{path}: gcc -E failed: {err.strip().splitlines()[0]}")
    return "\n".join(line for line in text.split("\n") if not line.startswith("#"))


def braces(path, text, start):
    """The braced text that opens at text[start]."""
    depth, i, quoted = 0, start, False
    while i < len(text):
        ch = text[i]
        if quoted:
            i += ch == "\\"
            quoted = ch != '"'
        elif ch == '"':
            quoted = True
        elif ch in "{}":
            depth += 1 if ch == "{" else -1
            if depth == 0:
                return text[start:i + 1]
        i += 1
    raise SystemExit(f"{path}: unterminated initializer")


def initializer(path, version):
    """(initializer text, preprocessed text before it) of the table in `path` under the host defines of `version`."""
    text = preprocessed(path, version)
    found = list(HEAD.finditer(text))
    if len(found) != 1:
        raise SystemExit(f"{path}: {len(found)} definitions of {SYMBOL} for {version}")
    return braces(path, text, found[0].end() - 1), text[:found[0].start()]


def host(path, tmp, version=VERSION):
    """(rows, names the file does not declare before the table): the same rows, read from the host definition of `path`
    compiled and run. The program declares the names itself, so an undeclared one is looked for separately."""
    init, before = initializer(path, version)
    names = sorted(set(re.findall(r"\blbl_7_\w+\b", init)))
    undeclared = [n for n in names if not re.search(rf"\b{n}\s*\[", before)]
    prog = ["#include <stdio.h>"]
    prog += [f"static char {n}[1];" for n in names]
    prog += [
        "typedef struct { unsigned char head[4]; const char *title[5]; const char *movie[2]; const void *triggers[4];",
        "  const char *course_name; const char *mission[5][3]; const char *story[5]; } Chapter;",
        f"static const Chapter table[10] = {init};",
        "static const struct { const void *p; const char *n; } names[] = {",
        *[f'  {{{n}, "{n}"}},' for n in names],
        "  {0, 0}};",
        "int main(void) {",
        "  for (int c = 0; c < 10; c++) {",
        "    const Chapter *t = &table[c];",
        '    printf("H %02x%02x%02x%02x\\n", t->head[0], t->head[1], t->head[2], t->head[3]);',
        f"    const void *cell[{len(FIELDS)}];",
        "    int k = 0;",
        "    for (int i = 0; i < 5; i++) cell[k++] = t->title[i];",
        "    for (int i = 0; i < 2; i++) cell[k++] = t->movie[i];",
        "    for (int i = 0; i < 4; i++) cell[k++] = t->triggers[i];",
        "    cell[k++] = t->course_name;",
        "    for (int i = 0; i < 5; i++) for (int j = 0; j < 3; j++) cell[k++] = t->mission[i][j];",
        "    for (int i = 0; i < 5; i++) cell[k++] = t->story[i];",
        f"    for (int i = 0; i < {len(FIELDS)}; i++) {{",
        '      if (!cell[i]) { puts("N"); continue; }',
        "      int n = 0; while (names[n].p && names[n].p != cell[i]) n++;",
        '      if (names[n].p) { printf("R %s\\n", names[n].n); continue; }',
        '      printf("S ");',
        '      for (const unsigned char *s = cell[i]; *s; s++) printf("%02x", *s);',
        '      puts("");',
        "    }",
        "  }",
        "  return 0;",
        "}",
    ]
    src, exe = tmp / "table.c", tmp / "table"
    src.write_text("\n".join(prog), encoding="latin-1")
    p = subprocess.run(["gcc", *portflags.pick("-fsigned-char"), "-w", "-o", str(exe), str(src)], capture_output=True, text=True)
    if p.returncode:
        raise SystemExit(f"{path}: the initializer does not compile: {p.stderr.strip().splitlines()[0]}")
    rows = []
    for line in subprocess.run([str(exe)], capture_output=True, text=True, check=True).stdout.splitlines():
        tag, _, val = line.partition(" ")
        if tag == "H":
            rows.append((bytes.fromhex(val), []))
        else:
            rows[-1][1].append(None if tag == "N" else ("ref", val) if tag == "R" else ("str", bytes.fromhex(val)))
    return rows, undeclared


def retail_arrays(names):
    """{retail array name: records}; a record is its seven fields, None where retail holds a pointer."""
    found = {}
    for obj in sorted((ROOT / f"build/{VERSION}/story/obj").rglob("*.o")):
        elf = Elf(obj)
        for y in elf.symbols:
            if y.name not in names or y.name in found or not (0 < y.shndx < len(elf.sections) and y.size):
                continue
            data = elf.data(y.shndx)[y.value:y.value + y.size]
            pointers = {off - y.value for off, _t, _si, _add in elf.relocs(y.shndx)}
            if y.size % RECORD:
                raise SystemExit(f"{obj}: {y.name} is {y.size} bytes, not a whole number of records")
            records = []
            for base in range(0, y.size, RECORD):
                rec = [int.from_bytes(data[base:base + 2], "big"), int.from_bytes(data[base + 2:base + 4], "big")]
                rec += [None if base + o in pointers else int.from_bytes(data[base + o:base + o + 4], "big")
                        for o in range(4, RECORD, 4)]
                records.append(rec)
            found[y.name] = records
    missing = sorted(set(names) - set(found))
    if missing:
        raise SystemExit(f"retail trigger arrays not found: {', '.join(missing)}")
    return found


def host_arrays(path, names, tmp):
    """{array name: records} of the trigger arrays `path` defines for the PAL host, compiled with their declared extent and
    run; None for a pointer field. A name the file does not define is absent."""
    text = preprocessed(path, VERSION)
    defs = {}
    for name in names:
        found = list(re.finditer(rf"^\s*StoryTrigger\s+{name}\s*\[(\s*\d*\s*)\]\s*=\s*\{{", text, re.M))
        if len(found) > 1:
            raise SystemExit(f"{path}: {len(found)} definitions of {name}")
        if found:
            defs[name] = (found[0][1].strip(), braces(path, text, found[0].end() - 1))
    refs = sorted({r for _, init in defs.values() for r in re.findall(r"\blbl_\w+\b", init)})
    prog = ["#include <stdio.h>",
            "typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;",
            "typedef unsigned int u32; typedef int s32; typedef long sptr; typedef unsigned long uptr; typedef float f32;",
            "typedef struct { u16 type, opcode; sptr a, b; s32 c; sptr d; f32 e; } Rec;"]
    prog += [f"static char {r}[64];" for r in refs]
    prog += [f"static const Rec A_{n}[{extent}] = {init};" for n, (extent, init) in defs.items()]
    prog += ["static const char *const refs[] = {", *[f"  {r}," for r in refs], "  0};",
             "static void word(sptr v) {",
             "  for (int i = 0; refs[i]; i++) if ((uptr)v >= (uptr)refs[i] && (uptr)v < (uptr)refs[i] + 64) { printf(\" R\"); return; }",
             "  printf(\" %u\", (unsigned)v);",
             "}",
             "static void dump(const char *n, const Rec *r, int count) {",
             "  for (int i = 0; i < count; i++) {",
             "    union { f32 f; u32 u; } e = {r[i].e};",
             "    printf(\"%s %u %u\", n, r[i].type, r[i].opcode);",
             "    word(r[i].a); word(r[i].b); printf(\" %u\", (unsigned)r[i].c); word(r[i].d);",
             "    printf(\" %u\\n\", e.u);",
             "  }",
             "}",
             "int main(void) {",
             *[f'  dump("{n}", A_{n}, sizeof A_{n} / sizeof *A_{n});' for n in defs],
             "  return 0;",
             "}"]
    src, exe = tmp / "arrays.c", tmp / "arrays"
    src.write_text("\n".join(prog), encoding="latin-1")
    p = subprocess.run(["gcc", *portflags.pick("-fsigned-char"), "-w", "-o", str(exe), str(src)], capture_output=True, text=True)
    if p.returncode:
        raise SystemExit(f"{path}: the trigger arrays do not compile: {p.stderr.strip().splitlines()[0]}")
    out = {name: [] for name in defs}
    for line in subprocess.run([str(exe)], capture_output=True, text=True, check=True).stdout.splitlines():
        name, *cells = line.split(" ")
        out[name].append([None if c == "R" else int(c) for c in cells])
    return out


def compare_arrays(path, pairs, want, got):
    """(rows that differ, records compared): `pairs` is [(slot label, source name, retail name)]."""
    bad, compared = [], 0
    for slot, source, ret in pairs:
        w, g = want[ret], got.get(source)
        if g is None:
            bad.append(f"{slot} {source}: not defined in {path.name}")
            continue
        compared += len(w)
        first = next((i for i, (a, b) in enumerate(zip(w, g)) if a != b), None)
        if len(w) != len(g) or first is not None:
            at = "" if first is None else f", first difference at record {first}: host {g[first]} retail {w[first]}"
            bad.append(f"{slot} {source}: host {len(g)} records, retail {ret} {len(w)}{at}")
    return bad, compared


def with_source_triggers(rows):
    """Retail rows with each trigger slot named as the sources name that array (the USA table of story_mode.c): PAL keeps
    some arrays at other addresses, so the retail label is not a name the source defines."""
    with tempfile.TemporaryDirectory() as tmp:
        usa, _ = host(ROOT / "src/rel/story/story_mode.c", Path(tmp), "GFZE01")
    for c, ((_, cells), (_, ucells)) in enumerate(zip(rows, usa, strict=True)):
        for i in TRIGGERS:
            if (cells[i] is None) != (ucells[i] is None):
                raise SystemExit(f"chapter {c} {FIELDS[i]}: NULL in only one of the retail PAL and the USA source tables")
            cells[i] = ucells[i]
    return rows


def show(cell):
    if cell is None:
        return "NULL"
    return cell[1] if cell[0] == "ref" else repr(cell[1][:60].decode("latin-1"))


def emit(rows):
    out = ["/* The PAL chapter table (retail lbl_7_rodata_0 of fzp.story.rel): text of the five PAL languages. Host only.",
           "   Generated by tools/portable/paltable_check.py --emit; do not edit. */"]
    lit = lambda c: "NULL" if c is None else c[1] if c[0] == "ref" else f'"{palstrings.c_escape(c[1])}"'
    for head, cells in rows:
        v = [lit(c) for c in cells]
        out.append("    {")
        out.append(f"        {head[0]}, {head[1]}, {head[2]}, {head[3]},")
        out.append("        {" + ",\n         ".join(v[0:5]) + "},")
        out.append("        {" + ", ".join(v[5:7]) + "},")
        out.append("        {" + ", ".join(v[7:11]) + "},")
        out.append(f"        {v[11]},")
        out.append("        {")
        for lang in range(5):
            out.append("            {" + ",\n             ".join(v[12 + 3 * lang:15 + 3 * lang]) + "},")
        out.append("        },")
        out.append("        {" + ",\n         ".join(v[27:32]) + "},")
        out.append("    },")
    INC.parent.mkdir(parents=True, exist_ok=True)
    INC.write_text("\n".join(out) + "\n", encoding="ascii")
    print(f"wrote {INC.relative_to(ROOT)}")


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--emit", action="store_true", help="write the PAL initializer from retail")
    args = ap.parse_args()
    if not args.emit and not (ROOT / RETAIL).exists():
        print(f"SKIP: {RETAIL} is absent (no {VERSION} build)")
        return 0
    labels = [cells[:] for _, cells in retail()]
    want = with_source_triggers(retail())
    if args.emit:
        emit(want)
        return 0
    pairs, seen = [], set()
    for c, (_, cells) in enumerate(want):
        for i in TRIGGERS:
            if cells[i] is not None and cells[i][1] not in seen:
                seen.add(cells[i][1])
                pairs.append((f"chapter {c} {FIELDS[i]}", cells[i][1], labels[c][i][1]))
    records = retail_arrays({ret for _, _, ret in pairs})
    files = sorted(p for p in (ROOT / "src/rel/story").glob("*.c")
                   if re.search(rf"^const StoryChapter {SYMBOL}\[10\]", p.read_text(encoding="latin-1"), re.M))
    if not files:
        print("paltable_check: no definition found")
        return 2
    total = 0
    for path in files:
        with tempfile.TemporaryDirectory() as tmp:
            got, undeclared = host(path, Path(tmp))
        bad = [f"{n}: named by the table, not declared before it" for n in undeclared]
        for c, ((wh, wc), (gh, gc)) in enumerate(zip(want, got, strict=True)):
            if wh != gh:
                bad.append(f"chapter {c} header: host {gh.hex()} retail {wh.hex()}")
            bad += [f"chapter {c} {FIELDS[i]}: host {show(g)} retail {show(w)}"
                    for i, (w, g) in enumerate(zip(wc, gc, strict=True)) if w != g]
        total += len(bad)
        print(f"{path.relative_to(ROOT)}: {len(bad)} of {CHAPTERS * (len(FIELDS) + 1)} fields differ")
        for row in bad[:6]:
            print(f"    {row}")
        with tempfile.TemporaryDirectory() as tmp:
            arrays = host_arrays(path, [source for _, source, _ in pairs], Path(tmp))
        bad, compared = compare_arrays(path, pairs, records, arrays)
        total += len(bad)
        print(f"{path.relative_to(ROOT)}: {len(bad)} of {len(pairs)} trigger arrays differ ({compared} retail records)")
        for row in bad[:6]:
            print(f"    {row}")
    return 1 if total else 0


if __name__ == "__main__":
    sys.exit(main())
