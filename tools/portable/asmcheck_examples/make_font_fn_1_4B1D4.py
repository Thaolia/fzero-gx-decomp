#!/usr/bin/env python3
"""Writes the host C and the asmcheck spec of PAL main_rel fn_1_4B1D4 (the text measuring function of the PAL build, host-only C in
src/rel/main_rel/font.c, 348 retail instructions) to OUTDIR/host.c and OUTDIR/spec.json.

  make_font_fn_1_4B1D4.py OUTDIR [--rot N] [--cases N] [--font-c PATH]

host.c is font.c cut to what the harness needs: its head, the `TU A .bss` block, the one function (the PAL helpers fn_1_4A140 / fn_1_4E3D0 /
fn_1_4E440 / fn_1_499BC ... stay prototypes: they are stubbed callees, and asmcheck cannot stub a function the host TU also defines). The
spec is `--cases` random cases (default 1500; --rot N rotates the callee return lists, a different draw per N): bytes of the text, mode,
flags, font, spacing, scale; the callees return case variables (`at` places the three that PAL symbols.txt lacks). Retail uses psq_st / psq_l
frame saves of f26..f31 and `bl _savegpr_22` / `_restgpr_22` with live arguments, the reason this example exists (gaps 1, 2, 3).
"""
import argparse
import json
import os
import random
import sys

ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
ap.add_argument("outdir")
ap.add_argument("--rot", type=int, default=0)
ap.add_argument("--cases", type=int, default=1500)
ap.add_argument("--font-c", default="src/rel/main_rel/font.c")
a = ap.parse_args()
rot, ncase = a.rot, a.cases
R = random.Random(5000 + rot)
os.makedirs(a.outdir, exist_ok=True)

t = open(a.font_c).read()
head = t[:t.index("/* TU A .bss")]
bss = t[t.index("/* TU A .bss"):t.index("/* TU A .data")]
fn = t[t.index("/* fzgx:begin fn_1_4B1D4 */"):t.index("/* fzgx:end fn_1_4B1D4 */")]
open(os.path.join(a.outdir, "host.c"), "w").write(
    head + "extern FontInfo lbl_1_data_1AEA8[44];\nextern s32 lbl_1_data_1BCC4;\n#define fn_1_49F08 fn_1_4A140\n" + bss + fn)

fields_state = [
    ("home_x", 0, "f32"), ("x", 4, "f32"), ("y", 8, "f32"), ("font", 0xC, "s16"), ("rotation", 0xE, "s16"),
    ("z", 0x18, "f32"), ("scale_x", 0x1C, "f32"), ("scale_y", 0x20, "f32"), ("space_scale", 0x24, "f32"), ("alpha", 0x28, "f32"),
    ("flags", 0x2C, "u32"), ("width", 0x30, "s16"), ("shadow_x", 0x32, "s16"), ("shadow_y", 0x34, "s16"), ("align", 0x36, "u8"),
    ("page", 0x37, "s8"), ("shadow_alpha", 0x38, "f32"), ("spacing", 0x3C, "f32"), ("line_spacing", 0x40, "f32"),
    ("unk_50", 0x50, "f32"), ("unk_54", 0x54, "ptr"), ("unk_58", 0x58, "u32"),
]
state = {"at": "main_rel:.bss:0x41EC4", "size": 0x5C, "host": "lbl_1_bss_4B9CC", "fields": {}}
for n, o, k in fields_state:
    f = {"off": o, "kind": k}
    state["fields"][n] = f
for i, (n, o) in enumerate([("color_r", 0x10), ("color_g", 0x11), ("color_b", 0x12), ("color_a", 0x13), ("cadd_r", 0x14), ("cadd_g", 0x15), ("cadd_b", 0x16), ("cadd_a", 0x17)]):
    state["fields"][n] = {"off": o, "kind": "u8", "host": "$.color.%s" % "rgba"[i % 4] if i < 4 else "$.color_add.%s" % "rgba"[i % 4]}
# unk_54 on the host is a function pointer: compare by label
fonts = {"at": "main_rel:.data:0x1B2CC", "size": 0x9A0, "host": "lbl_1_data_1AEA8", "const": True, "init_from_retail": True,
         "stride": {"retail": 0x38, "host": "sizeof(FontInfo)"}, "fields": {}}
for i in range(44):
    for n, o, k in [("image", 0, "s32"), ("width", 4, "u8"), ("height", 5, "u8"), ("first", 8, "s32"), ("last", 0xC, "s32"), ("columns", 0x10, "s8"),
                    ("cell_w", 0x14, "f32"), ("cell_h", 0x18, "f32"), ("unk_1C", 0x1C, "f32"), ("unk_20", 0x20, "f32"), ("scale", 0x34, "f32")]:
        fonts["fields"]["f%d_%s" % (i, n)] = {"off": 0x38 * i + o, "kind": k, "host": "$[%d].%s" % (i, n)}
OBJECTS = {
    "text": {"scratch": True, "size": 256, "c_decl": "unsigned char text[256];", "host": "text",
             "fields": {"b%d" % i: {"off": i, "kind": "u8", "host": "$[%d]" % i} for i in range(7)}},
    "rec": {"scratch": True, "size": 0x20, "c_decl": "FzgxPalAccent rec;", "host": "rec",
            "fields": {"unk_0": {"off": 0, "kind": "s16"}, "unk_2": {"off": 2, "kind": "s16"}, "unk_4": {"off": 4, "kind": "s16"}, "unk_6": {"off": 6, "kind": "s16"},
                       "unk_8": {"off": 8, "kind": "f32"}, "unk_C": {"off": 12, "kind": "f32"}, "unk_10": {"off": 16, "kind": "f32"},
                       "unk_14": {"off": 20, "kind": "f32"}, "unk_18": {"off": 24, "kind": "f32"}, "unk_1C": {"off": 28, "kind": "s32"}}},
    "kword": {"scratch": True, "size": 4, "c_decl": "unsigned short kword;", "host": "kword", "fields": {"v": {"off": 0, "kind": "u16", "host": "$"}}},
    "flag": {"at": "main_rel:.bss:0x3E078", "size": 4, "host": "lbl_1_bss_3E058", "fields": {"v": {"off": 0, "kind": "s32", "host": "$"}}},
    "rubyy": {"at": "main_rel:.bss:0x3E07C", "size": 4, "host": "lbl_1_bss_3E05C", "fields": {"v": {"off": 0, "kind": "f32", "host": "$"}}},
    "state": state,
    "once": {"at": "main_rel:.bss:0x41F20", "size": 8, "host": "lbl_1_bss_4BA28", "fields": {"a": {"off": 0, "kind": "s32", "host": "$[0]"}}},
    "tog30": {"at": "main_rel:.bss:0x41F28", "size": 0x14, "host": "lbl_1_bss_4BA30", "fields": {"enabled": {"off": 0, "kind": "s32"}}},
    "tog44": {"at": "main_rel:.bss:0x41F3C", "size": 0x14, "host": "lbl_1_bss_4BA44", "fields": {"enabled": {"off": 0, "kind": "s32"}}},
    "bc4": {"at": "main_rel:.data:0x1C0E8", "size": 4, "host": "lbl_1_data_1BCC4", "fields": {"v": {"off": 0, "kind": "s32", "host": "$"}}},
    "fonts": fonts,
    "rodata": {"retail": "lbl_1_rodata_FD0", "module": "main_rel", "size": 0x1A00, "const": True, "c_decl": "unsigned char lbl_1_rodata_FD0[0x1A00];", "host": "lbl_1_rodata_FD0"},
}
SEEDS = []
def seed(o, f, v): SEEDS.append({"object": o, "field": f, "value": v})
for i in range(6): seed("text", "b%d" % i, "$b%d" % i)
seed("text", "b6", 93)
for n in ("spacing", "scale_x", "flags", "font"): seed("state", n, "$" + n)
seed("flag", "v", "$flag3")
seed("once", "a", "$once")

callees = {
    "fn_1_499BC": {"args": ["ptr"], "ret": "s32", "returns": {"values": (lambda L: L[rot % len(L):] + L[:rot % len(L)])([0x41, 0x5D, 0x2F, 0x8140, 0x5B, 0x20, 0x0A, 0x61, 0x5D, 0x8145])}, "proto": "s32 fn_1_499BC(const u8 *value)"},
    "fn_1_49B70": {"args": ["ptr", "ptr"], "ret": "s32", "returns": {"values": (lambda L: L[rot % 3:] + L[:rot % 3])([0, 2, 0, 0, 3, 0])}, "proto": "s32 fn_1_49B70(u8 *arg0, FontState *arg1)"},
    "fn_1_49794": {"args": ["u32"], "ret": "u32", "returns": "$map", "proto": "u32 fn_1_49794(u32 c)"},
    "fn_1_4A140": {"args": ["u32", "ptr", "ptr"], "ret": "u32", "returns": "$adv", "proto": "u32 fn_1_4A140(u32 c, const FontState *state, const FontInfo *font)"},
    "fn_1_4E3D0": {"args": ["u32"], "ret": "u32", "returns": "$up", "proto": "u32 fn_1_4E3D0(u32 c)"},
    "fn_1_4E440": {"args": ["ptr", "s32"], "ret": "u32", "returns": "$lat", "proto": "u32 fn_1_4E440(const u8 *text, s32 font)"},
}
for k, c in callees.items():
    c["module"] = "main_rel"
    if k in ("fn_1_4A140", "fn_1_4E3D0", "fn_1_4E440"):
        c["at"] = "main_rel:.text:0x" + k[-5:]
BYTES = [0x41, 0x61, 0x7A, 0x20, 0x0A, 0x0A, 0x2F, 0x5B, 0x5D, 0x30, 0x7E, 0x80, 0x81, 0x40, 0x9F, 0xA0, 0xE9, 0xFF, 0xC0, 0xE0, 0xFE, 0x82]
FLAGS = [0, 0x20000000, 0x20010000, 0x40000000, 0x400000, 0x30000000]
FONTS = [0, 1, 2, 3, 5, 5, 6, 8, 9, 42, 43, 10, 20]
def pick(l): return R.choice(l)
def case():
    c = {}
    n = R.choice([1, 2, 3, 4, 5])
    bs = [pick(BYTES) for _ in range(n)]
    if 0x5B in bs and 0x5D not in bs: bs.append(0x5D)
    bs = bs[:5]
    if 0x5B in bs and 0x5D not in bs: bs[-1] = 0x5D
    for i in range(6): c["b%d" % i] = bs[i] if i < len(bs) else 0
    c["mode"] = pick([0, 1, 2, 3, 4, 5, 0, 1, 3, -1])
    c["flags"] = pick(FLAGS); c["font"] = pick(FONTS)
    c["spacing"] = pick([0.0, 1.0, -0.5, 2.25]); c["scale_x"] = pick([1.0, 0.75, 1.5])
    c["flag3"] = pick([0, 1, 1]); c["once"] = pick([0, 1])
    c["map"] = pick([0x41, 0x20, 0x8145, 0x30, 0x5B, 0x0A, 0x7F, 0x80, 0xA9])
    c["adv"] = pick([0x0008, 0x000B, 0x00010009, 0xFFFF0007, 0x00020000, 0x00000000, 0x0003FFFF, 0x00800010])
    c["up"] = pick([0x41, 0x20, 0xC0, 0xDE, 0x141, 0x5A, 0x8140, 0x7F, 0xE9, 0x5B, 0x0A])
    c["lat"] = pick([0x20, 0x41, 0x61, 0x3F, 0x10, 0x80, 0xFF, 0x1F, 0x8641, 0x8140, 0x7A, 0x5A, 0, 0x100, 0x5B, 0x0A])
    return c
cases = [case() for _ in range(ncase)]
objects = {k: v for k, v in OBJECTS.items() if k in ("text", "flag", "state", "once", "fonts", "rodata")}
seeds = [s for s in SEEDS if s["object"] in ("text", "flag", "state", "once")]
spec = {"function": {"host": "fn_1_4B1D4", "args": [{"kind": "s32", "value": "$mode"}, {"kind": "ptr", "value": {"obj": "text", "off": 0}}], "ret": "f32"},
        "cases": cases, "objects": objects, "seeds": seeds, "compare": ["flag", "state", "once"], "callees": callees, "includes": [], "host_prelude": "", "max_steps": 400000}
json.dump(spec, open(os.path.join(a.outdir, "spec.json"), "w"))
print("%d cases -> %s/host.c, spec.json" % (len(cases), a.outdir))
