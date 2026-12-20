#!/usr/bin/env python3
"""Writes the asmcheck spec of PAL title fn_8_5C14 (host: fn_8_5840 of src/rel/title/title.c, the A3 lot: per-language code tables).

  python3 tools/portable/asmcheck_examples/make_title_fn_8_5C14_spec.py OUT.json [--random N] [--build-root DIR]
  python3 tools/portable/asmcheck.py fn_8_5C14 --module title --version GFZP01 --host-source src/rel/title/title.c --spec OUT.json

A larger example than fn_8_2494: 209 instructions with loops, the language global of the DOL, a 3-byte key buffer owned by the harness,
and twelve read-only tables that the returned pointer is labelled against (res_a_en+0x1f ...). The cases: every code pair of the
retail tables and its neighbours, N random pairs and the lead bytes of the multi-byte range, for 8 language values (-1 .. 9).
The table offsets (.data+0x10000+X) are the "retail +0x..." comments of the A3 lot in title.c, written here as constants.
"""
import argparse
import json
import os
import random
import sys

sys.dont_write_bytecode = True
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
import asmcheck_rel as R  # noqa: E402

B = 0x10000
SETS = [("en", 0x100c, 0x1048, 0x1084, 0x10a4, 0x10c4), ("de", 0x10c4, 0x1104, 0x1148, 0x1168, 0x118c), ("fr", 0x118c, 0x11e8, 0x1244, 0x1274, 0x12a4),
        ("es", 0x12a4, 0x12ec, 0x1334, 0x1358, 0x137c), ("it", 0x137c, 0x13c4, 0x140c, 0x1430, 0x1454)]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("out")
    ap.add_argument("--random", type=int, default=400)
    ap.add_argument("--build-root")
    a = ap.parse_args()
    root = os.getcwd()
    data = R.Retail(root, "GFZP01", a.build_root).module("title").sections[5][0]
    objs = {"key": {"scratch": True, "size": 3, "c_decl": "unsigned char ac_key[3];", "host": "ac_key",
                    "fields": {"k%d" % i: {"off": i, "kind": "u8", "host": "$[%d]" % i} for i in range(3)}},
            "lbl_801A66B4": {"module": "main", "size": 4, "define": True, "fields": {"v": {"off": 0, "kind": "s32", "host": "$"}}}}
    for L, ca, cb, ra, rb, nx in SETS:
        objs["res_a_" + L] = {"module": "title", "at": "title:.data:%#x" % (B + ra), "size": rb - ra, "host": "title_pal_res_a_" + L, "const": True}
        objs["res_b_" + L] = {"module": "title", "at": "title:.data:%#x" % (B + rb), "size": nx - rb, "host": "title_pal_res_b_" + L, "const": True}
    objs["res_e"] = {"module": "title", "at": "title:.data:%#x" % (B + 0x14ac), "size": 0x24, "host": "title_pal_res_e", "const": True}
    objs["res_f"] = {"module": "title", "at": "title:.data:%#x" % (B + 0x14d0), "size": 0xc, "host": "title_pal_res_f", "const": True}
    pairs = set()
    for off, n in [(0x100c, 0x40), (0x10c4, 0x40), (0x118c, 0x5c), (0x12a4, 0x48), (0x137c, 0x48), (0x1048, 0x40), (0x1104, 0x44), (0x11e8, 0x5c),
                   (0x12ec, 0x48), (0x13c4, 0x48), (0x1454, 0x40), (0x1494, 0x18), (0x1000, 0x20)]:
        for i in range(0, n, 2):
            k0, k1 = data[B + off + i], data[B + off + i + 1]
            pairs |= {(k0, k1), (k0, (k1 + 1) & 255), ((k0 + 1) & 255, k1), (k0, (k1 - 1) & 255)}
    r = random.Random(1)
    for _ in range(a.random):
        pairs.add((r.randrange(256), r.randrange(256)))
    for k0 in (0x81, 0x82, 0x83, 0x86, 0x87, 0x88):
        for k1 in range(0, 256, 5):
            pairs.add((k0, k1))
    cases = [{"lang": L, "k0": k[0], "k1": k[1]} for L in (-1, 0, 1, 2, 3, 4, 5, 9) for k in sorted(pairs)]
    spec = {"notes": "PAL title fn_8_5C14 = host fn_8_5840 (A3 lot)", "function": {"host": "fn_8_5840", "args": [{"kind": "ptr", "value": {"obj": "key"}}], "ret": "ptr"},
            "cases": cases, "objects": objs, "compare": [],
            "seeds": [{"object": "lbl_801A66B4", "field": "v", "value": "$lang"}, {"object": "key", "field": "k0", "value": "$k0"},
                      {"object": "key", "field": "k1", "value": "$k1"}, {"object": "key", "field": "k2", "value": 0}],
            "ignore_writes": ["lbl_8_bss_238"]}
    json.dump(spec, open(a.out, "w"))
    print("%s: %d cases" % (a.out, len(cases)))


if __name__ == "__main__":
    main()
