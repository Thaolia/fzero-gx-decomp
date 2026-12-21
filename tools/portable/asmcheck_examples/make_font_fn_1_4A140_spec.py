#!/usr/bin/env python3
"""Writes the asmcheck spec of PAL main_rel fn_1_4A140 (the advance of one character, PAL's twin of USA fn_1_49F08; host C in
src/rel/main_rel/font.c) to argv[1]. About 17,000 explicit cases: every code the kern tables can hold (single bytes 0..0x1FF, the two-byte
runs of the PAL tables, their edges) x 24 values of the font id (the 16 fonts with a kern table, the ones without, out-of-range) with
flags bit 31 set, then width / scale / flags variants of a subset. `__cvt_fp2unsigned` (the float -> u32 helper retail calls for the space
advance) is a retail-only call: the stub returns the truncated product the host computes (variable cv) and normalize drops the call line.
usage: make_font_fn_1_4A140_spec.py OUT.json"""
import json
import struct
import sys

if len(sys.argv) != 2 or sys.argv[1] in ("-h", "--help"):
    print(__doc__)
    sys.exit(0 if len(sys.argv) == 2 else 2)


def f32(x):
    return struct.unpack(">f", struct.pack(">f", x))[0]


codes = set(range(0, 0x200))
for lo, hi in ((0x8000, 0x8000), (0x8140, 0x814D), (0x815B, 0x815B), (0x8164, 0x816B), (0x817B, 0x817D), (0x825F, 0x827A), (0x8280, 0x829B),
               (0x869E, 0x8701), (0x9FFF, 0xA000), (0xFFFF, 0xFFFF)):
    codes |= set(range(lo, hi + 1))
codes |= {0x10020, 0x10041, 0x100A1, 0x186A5, 0x1000020}     # the high half of c is ignored: (u16)c
fonts = [-32768, -1, 0, 4, 5, 6, 7, 8, 9, 10, 11, 18, 19, 21, 22, 25, 29, 30, 33, 36, 41, 42, 43, 32767]
cases = []


def add(c, font, flags, width, scale):
    cv = int(f32(f32(width) * f32(scale))) if (c & 0xFFFF) == 0x20 else 0
    cases.append({"c": c, "font": font, "flags": flags, "width": width, "scale": scale, "cv": cv})


for c in sorted(codes):
    for font in fonts:
        add(c, font, 0x80000000, 13, 1.5)
for c in (0x20, 0x10020, 0x41, 0x61, 0x7A, 0x80, 0x81, 0x9F, 0xA0, 0xA1, 0xB2, 0xFF, 0x86A0, 0x86A1, 0x86FF, 0x8140, 0x8141, 0x815B, 0x8260, 0x1A1, 0xFFFF):
    for font in (5, 6, 7, 8, 21, 42, 0):
        for width, scale in ((255, 2.5), (0, 1.0), (13, 0.0), (1, 100.25)):
            for flags in (0x80000000, 0x7FFFFFFF, 0, 0xFFFFFFFF, 0x80000001):
                add(c, font, flags, width, scale)
spec = {
    "notes": "PAL main_rel fn_1_4A140, host fn_1_4A140 of src/rel/main_rel/font.c",
    "function": {"host": "fn_1_4A140", "args": [{"kind": "u32", "value": "$c"}, {"kind": "ptr", "value": {"obj": "st"}},
                                                 {"kind": "ptr", "value": {"obj": "fnt"}}], "ret": "u32"},
    "cases": cases,
    "objects": {
        "st": {"scratch": True, "size": 0x5C, "c_decl": "FontState st;", "host": "st",
               "fields": {"font": {"off": 0xC, "kind": "s16", "host": "$.font"}, "flags": {"off": 0x2C, "kind": "u32", "host": "$.flags"},
                          "scale": {"off": 0x24, "kind": "f32", "host": "$.space_scale"}}},
        "fnt": {"scratch": True, "size": 0x38, "c_decl": "FontInfo fnt;", "host": "fnt", "fields": {"width": {"off": 4, "kind": "u8", "host": "$.width"}}}},
    "seeds": [{"object": "st", "field": "font", "value": "$font"}, {"object": "st", "field": "flags", "value": "$flags"},
              {"object": "st", "field": "scale", "value": "$scale"}, {"object": "fnt", "field": "width", "value": "$width"}],
    "compare": [],
    "callees": {"__cvt_fp2unsigned": {"module": "main", "args": ["f32"], "ret": "u32", "returns": "$cv"}},
    "normalize": [{"side": "retail", "pattern": "^__cvt_fp2unsigned\\(.*\\)$", "replace": ""}],
}
json.dump(spec, open(sys.argv[1], "w"))
print("%d cases -> %s" % (len(cases), sys.argv[1]))
