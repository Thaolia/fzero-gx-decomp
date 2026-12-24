#!/usr/bin/env python3
"""Register-coloring capture of GC/1.3.2 on an x86-64 Linux host (wibo runs mwcceppc.exe natively).

capture132.sh needs the macOS VM and the allocator reader of another project; this one needs only
gdb-multiarch. It answers the question of a register-only near miss: which virtual register each
named local got, in which order the webs were coloured, and with which degree.

  python3 tools/capture/native132.py --want LOCAL --out DIR [--all] -- \\
      build/tools/wibo build/compilers/GC/1.3.2/mwcceppc.exe <cflags> -c FILE.c -o DIR/

LOCAL is a local name of the function to look at (`ninja -t commands <object>` gives the cflags).
Every GPR coloring whose webs carry that name is written to DIR/color-N.json (nodes and simplify
stack, head = coloured first) and printed: named webs and callee-saved ones, in colouring order.
Compiler temporaries have no name. Addresses are those of tools/capture/mwcc132_snapshot.py.
"""
import json
import os
import struct
import subprocess
import sys

try:
    import gdb
except ImportError:  # the launcher side
    gdb = None

GRAPH, COUNTS, CLASS_BYTE = 0x5E87D0, 0x5E8A7C, 0x5E931F
SELECT_COLORS, SELECT_RETURN = 0x507A30, 0x507896
CLASS_GPR = 4


def show(path: str, everything: bool) -> None:
    data = json.load(open(path))
    order = {v: i for i, v in enumerate(data["order"])}
    print(f"{path}: {len(data['nodes'])} webs, {len(data['order'])} in the simplify stack")
    for n in sorted(data["nodes"], key=lambda n: order.get(n["vreg"], 1 << 30)):
        if n["vreg"] >= 32 and (everything or n["name"] and not n["name"].startswith("@") or n["phys"] >= 14):
            print(f"  colour {order.get(n['vreg'], '-')!s:>4} v{n['vreg']:<4} r{n['phys']:<2} "
                  f"degree {n['degree']:3} neighbours {len(n['nb']):3}  {n['name']}")


def launch(argv: list) -> int:
    if "--" not in argv or "--want" not in argv or "--out" not in argv:
        print(__doc__)
        return 2
    split = argv.index("--")
    options, command = argv[:split], argv[split + 1:]
    want = options[options.index("--want") + 1]
    out = os.path.abspath(options[options.index("--out") + 1])
    os.makedirs(out, exist_ok=True)
    for name in os.listdir(out):
        if name.startswith("color-") and name.endswith(".json"):
            os.remove(os.path.join(out, name))
    env = dict(os.environ, CAP_OUT=out, CAP_WANT=want)
    run = subprocess.run(["gdb-multiarch", "-batch", "-nx", "-ex", "set pagination off", "-ex", "set confirm off",
                          "-ex", "starti", "-x", os.path.abspath(__file__), "-ex", "continue", "--args", *command],
                         env=env, capture_output=True, text=True, timeout=600)
    found = sorted((f for f in os.listdir(out) if f.startswith("color-")), key=lambda f: int(f[6:-5]))
    if not found:
        print(run.stdout[-3000:] + run.stderr[-3000:])
        print(f"no GPR coloring holds a web named {want!r}")
        return 1
    for name in found:
        show(os.path.join(out, name), "--all" in options)
    return 0


def inside_gdb() -> None:
    out, want = os.environ["CAP_OUT"], os.environ["CAP_WANT"]

    def read(address, size):
        return bytes(gdb.selected_inferior().read_memory(address, size))

    def u32(address):
        return struct.unpack("<I", read(address, 4))[0]

    def register(name):
        return int(gdb.parse_and_eval("$" + name)) & 0xFFFFFFFF

    def object_name(address):
        try:
            text = u32(address + 0x0A) if address else 0
            raw = read(text, 64)[10:].split(b"\0")[0] if text else b""
        except gdb.MemoryError:
            return ""
        return raw.decode("latin1") if raw and all(32 <= c < 127 for c in raw) else ""

    def node(address):
        head = read(address, 0x1A)
        count = struct.unpack_from("<h", head, 0x18)[0]
        return {"next": struct.unpack_from("<I", head, 0)[0], "name": object_name(struct.unpack_from("<I", head, 4)[0]),
                "vreg": struct.unpack_from("<h", head, 0x10)[0], "degree": struct.unpack_from("<h", head, 0x12)[0],
                "phys": struct.unpack_from("<h", head, 0x14)[0],
                "nb": list(struct.unpack(f"<{count}h", read(address + 0x1A, count * 2))) if count > 0 else []}

    def graph():
        base = u32(GRAPH)
        pointers = (u32(base + 4 * i) for i in range(u32(COUNTS + 4 * CLASS_GPR)))
        return [node(p) for p in pointers if p]

    pending = []

    class Select(gdb.Breakpoint):
        def stop(self):
            if read(CLASS_BYTE, 1)[0] != CLASS_GPR:
                return False
            if want not in (n["name"] for n in graph()):
                return False
            order, seen, p = [], set(), u32(register("rsp") + 4)
            while p and p not in seen:
                seen.add(p)
                try:
                    current = node(p)
                except (gdb.MemoryError, struct.error):
                    break
                order.append(current["vreg"])
                p = current["next"]
            pending.append(order)
            return False

    class Selected(gdb.Breakpoint):
        count = 0

        def stop(self):
            if pending:
                Selected.count += 1
                with open(f"{out}/color-{Selected.count}.json", "w") as f:
                    json.dump({"nodes": graph(), "order": pending.pop()}, f)
            return False

    # hardware breakpoints: the image is not mapped yet when they are set
    Select(f"*0x{SELECT_COLORS:x}", type=gdb.BP_HARDWARE_BREAKPOINT)
    Selected(f"*0x{SELECT_RETURN:x}", type=gdb.BP_HARDWARE_BREAKPOINT)


if gdb is not None:
    inside_gdb()
elif __name__ == "__main__":
    sys.exit(launch(sys.argv[1:]))
