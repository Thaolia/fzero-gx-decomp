#!/usr/bin/env python3
"""Measure the `.bss` order of a hoisted REL TU against retail's and, when a layout placeholder lowers the device total, write it.

  rel_bss_order.py rel/MODULE/TU.c [--file TEXT] [--pre REV|FILE] [--out FILE | --apply] [--write] [--name NAME]

MWCC lays a TU's `.bss` out in the order the code FIRST USES each uninitialised object (scalars initialised to 0 come first, in
definition order; docs/TU_COLLAPSE.md "Hoist"). When retail's order is not the order of the functions that touch the objects, one
way to reproduce it is a never-called `static` function that touches the objects in retail order, placed before the first user:
a compiler-diff device (docs/ASM_POLICY.md section 3), accepted for a TU only when the hoist lowers the repository total of
`compiler-diff device` markers (owner, 2026-12-07). This tool decides that per TU and writes the function:

  1. compiles the text as ONE unit under the TU's profile WITHOUT a placeholder and lists the `.bss` objects of the object in the
     order MWCC gave them, each with the retail address of its name (symbols.txt, or `lbl_<m>_bss_<ADDR>`);
  2. the INVERSIONS: the objects that are not on the longest increasing run of retail addresses (the minimal set that MWCC put out
     of place), with the first function that touches each (the reason: it is used earlier or later than retail's order wants);
  3. the DEVICE TOTAL before and after: markers in src/ and include/ , with the TU's pre-hoist text (`--pre`,
     default: the file as it stands) replaced by the hoisted text plus the placeholder (its own marker counts). Accepted only when
     the total goes DOWN; with no inversion there is nothing to add;
  4. when accepted (or with --write): the function `static void NAME(void)` (default `<tu stem>_bss_order`; never `fzgx_`-prefixed:
     tools/consolidate/rel_hoist.py takes it out of the size as a link-stripped helper once it is listed in
     config/GFZE01/<module>/strip_allow.txt, the line is printed), with one sequential store per uninitialised object in retail
     order, inserted before the first `/* fzgx:begin`; the result is compiled again and the order is measured once more.

Before any placeholder it tries the spelling that costs no device: MWCC puts a zero initialised scalar (`u8 x = 0;`) before every
uninitialised object, in definition order, so when retail's first objects are scalars the original may have initialised exactly those. The
tool keeps `= 0` on the first K scalars of retail order, drops it from the rest, and takes the smallest K whose object has retail's order
(on by default, `--no-zero-prefix` skips it). A probe with `camera_c.c`'s first-use order (text order, stand-in types) is retail's with K = 3
(`lbl_1_bss_1010`, `1014` and the byte at `1015`); the hoisted text decides.

Every verdict is measured on a compiled object, never on the text: the order AND the offset of each named object against retail's
(`offsets in the compiled object: N of M equal retail's`). Exit status 0 when the final order is retail's and every offset is (or no placeholder is
needed), 1 otherwise (refused, still inverted, an object at another offset: size or alignment), 2 on a tool error.
"""
import argparse
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools/consolidate"))

import rel_pool_literals as P  # noqa: E402  (libclang front end and whole-TU compile of the pool tool)

MARK = "compiler-diff device"
RETAIL = re.compile(r"^lbl_\d+_bss_([0-9A-Fa-f]+)$")


def device_total(extra_text=None):
    """Markers of src/ and include/ (every file as it stands, except the files in `extra_text`: {path: replacement text})."""
    n = 0
    skip = {str(k) for k in (extra_text or {})}
    for d in ("src", "include"):
        for f in (ROOT / d).rglob("*"):
            if f.suffix in (".c", ".h") and str(f) not in skip:
                try:
                    n += f.read_text(errors="replace").count(MARK)
                except OSError:
                    pass
    for k, v in (extra_text or {}).items():
        n += v.count(MARK)
    return n


def bss_objects(elf):
    """[(offset, size, name)] of the named `.bss` objects of an object file, in layout order."""
    sec = elf.section(".bss")
    if not sec:
        return []
    out = []
    for sy in elf.symbols():
        if sy["shndx"] == sec["index"] and sy["name"] and not sy["name"].startswith((".", "@")) and sy["size"]:
            out.append((sy["value"], sy["size"], sy["name"]))
    return sorted(out)


def retail_addr(p, module, name):
    s = p.symbols(module).get(name)
    if s is not None and s.section == ".bss":
        return s.addr
    m = RETAIL.match(name)
    return int(m.group(1), 16) if m else None


def longest_increasing(seq):
    """Indices of a longest strictly increasing subsequence of `seq` (patience sorting)."""
    tails, idx, prev = [], [], [-1] * len(seq)
    for i, v in enumerate(seq):
        lo, hi = 0, len(tails)
        while lo < hi:
            mid = (lo + hi) // 2
            if tails[mid] < v:
                lo = mid + 1
            else:
                hi = mid
        if lo == len(tails):
            tails.append(v)
            idx.append(i)
        else:
            tails[lo] = v
            idx[lo] = i
        prev[i] = idx[lo - 1] if lo else -1
    out, i = [], idx[-1] if idx else -1
    while i >= 0:
        out.append(i)
        i = prev[i]
    return out[::-1]


def measure(p, tu, module, text):
    """(objects in MWCC's order [(offset, size, name, retail address|None)], displaced names, ok)"""
    elf = P.compile_text(p, tu, text)
    objs = [(o, z, n, retail_addr(p, module, n)) for o, z, n in bss_objects(elf)]
    known = [(i, o[3]) for i, o in enumerate(objs) if o[3] is not None]
    keep = {known[j][0] for j in longest_increasing([a for _, a in known])}
    displaced = [objs[i][2] for i, _ in known if i not in keep]
    return objs, displaced, not displaced


ZERO_INIT = re.compile(r"^(?P<head>(?:static\s+)?[A-Za-z_][\w ]*?[ \*]+(?P<name>\w+))\s*=\s*(?:0|0\.0f?|0x0+)\s*;(?P<rest>[ \t]*(?:/\*.*\*/)?)$", re.M)


def offsets_line(objs):
    """One line: how many of the named objects of the compiled text sit at retail's offset (address - the lowest retail address of the
    objects), the proof the generated text is checked on a compiled object, not only by order."""
    known = [o for o in objs if o[3] is not None]
    if not known:
        return "offsets: no object with a retail address"
    base = min(o[3] for o in known)
    bad = [f"{o[2]} +{o[0]:#x} (retail +{o[3] - base:#x})" for o in known if o[0] != o[3] - base]
    return f"offsets in the compiled object: {len(known) - len(bad)} of {len(known)} equal retail's" + (f"; first off: {', '.join(bad[:3])}" if bad else "")


def zero_prefix(p, tu, module, text):
    """(K, new text) for the smallest K such that keeping `= 0` on the first K zero initialised scalars of retail order (and removing it
    from the others) gives retail's `.bss` order, or None. The scalars are the file-scope `T name = 0;` lines whose name has a `.bss` address."""
    cands = []
    for m in ZERO_INIT.finditer(text):
        a = retail_addr(p, module, m.group("name"))
        if a is not None:
            cands.append((a, m))
    cands.sort(key=lambda c: c[0])
    for k in range(len(cands) + 1):
        drop = sorted((m for _, m in cands[k:]), key=lambda m: -m.start())
        new = text
        for m in drop:
            new = new[:m.start()] + m.group("head") + ";" + m.group("rest") + new[m.end():]
        if k == len(cands) and new == text:
            continue
        try:
            _, _, ok = measure(p, tu, module, new)
        except Exception:
            continue
        if ok:
            return k, new
    return None


def first_users(text, names):
    """name -> the first function block (`fzgx:begin NAME`, else the first function definition) whose body mentions it."""
    blocks = [(m.start(), m.group(1)) for m in re.finditer(r"/\* fzgx:begin (\w+)", text)]
    out = {}
    for n in names:
        for m in re.finditer(rf"\b{re.escape(n)}\b", text):
            before = [b for b in blocks if b[0] <= m.start()]
            if before:
                out[n] = before[-1][1]
                break
    return out


def uninitialised(t):
    """Names of the file-scope objects defined WITHOUT an initialiser (the ones MWCC orders by first use)."""
    names = []
    for c in t.tuc.cursor.get_children():
        # a tentative definition (`u8 x;`) is not `is_definition()` for libclang: any non-extern file-scope declaration counts
        if c.kind == P.CK.VAR_DECL and c.location.file is not None and c.location.file.name == t.path \
                and c.storage_class != P.ci.StorageClass.EXTERN:
            # an `=` token, not an expression child: the size of `u32 x[7];` or `ScreenFx y[4];` is an expression child too (r690: the
            # placeholder then left every aggregate of the object displaced)
            # (only the tokens after the declarator's name: the extent of `b` in `u8 a = 0, b;` starts at the shared type specifier)
            toks = list(c.get_tokens())
            at = next((k for k, tk in enumerate(toks) if tk.location.offset == c.location.offset), 0)
            has_init = any(tk.spelling == "=" for tk in toks[at + 1:])
            if not has_init:
                names.append(c.spelling)
    return names


def placeholder(order, name, why):
    body = "\n".join(f"    *(u8 *)&{n} = 0;" for n in order)
    return (f"/* WARNING: compiler-diff device, not original code: {why}\n"
            f" * Never called: the link strips it (strip_allow.txt). Only the order of the accesses is known, not a body. */\n"
            f"static void {name}(void) {{\n{body}\n}}\n\n")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("tu")
    ap.add_argument("--file", help="read this text instead of src/<tu>")
    ap.add_argument("--pre", help="the pre-hoist text (git revision or file) whose devices the hoist removes; default: src/<tu> as it stands")
    ap.add_argument("--name", help="default: <tu stem>_bss_order (one strip_allow.txt name per TU)")
    ap.add_argument("--write", action="store_true", help="write the placeholder even when the device total does not go down (to measure)")
    ap.add_argument("--no-zero-prefix", action="store_true", help="skip the `= 0` prefix search (a placeholder is then the only remedy)")
    ap.add_argument("--out")
    ap.add_argument("--apply", action="store_true")
    a = ap.parse_args()
    path = Path(a.file) if a.file else ROOT / "src" / a.tu
    text = path.read_text()
    module = a.tu.split("/")[1]
    a.name = a.name or Path(a.tu).stem + "_bss_order"
    target = ROOT / "src" / a.tu
    pre = target.read_text()
    if a.pre:
        pre = (Path(a.pre).read_text() if Path(a.pre).exists() else
               subprocess.run(["git", "show", f"{a.pre}:src/{a.tu}"], cwd=ROOT, capture_output=True, text=True, check=True).stdout)
    t = P.Tool(a.tu, text)
    objs, displaced, ok = measure(t.p, a.tu, module, text)
    unk = [o[2] for o in objs if o[3] is None]
    print(f"{a.tu}: {len(objs)} .bss objects in MWCC's order, {len(displaced)} out of retail order"
          + (f", {len(unk)} with no retail address ({', '.join(unk[:4])})" if unk else ""))
    users = first_users(text, displaced)
    retail_order = [o for o in sorted((o for o in objs if o[3] is not None), key=lambda o: o[3])]
    pos = {o[2]: i for i, o in enumerate(retail_order)}
    for o, z, n, r in objs:
        mark = "  <- displaced" if n in displaced else ""
        print(f"  mwcc +{o:#06x} {z:#x}  retail {r:#07x}  {n}{mark}" if r is not None else f"  mwcc +{o:#06x} {z:#x}  retail ?  {n}", file=sys.stderr)
    for n in displaced:
        print(f"  {n}: first touched by {users.get(n, '?')}, retail rank {pos[n] + 1} of {len(retail_order)}")
    if ok:
        print("the order is retail's: no placeholder needed")
        line1 = offsets_line(objs)
        print(line1)
        return 1 if "; first off:" in line1 else 0
    if not a.no_zero_prefix:
        zp = zero_prefix(t.p, a.tu, module, text)
        if zp:
            k, new = zp
            print(f"the order is retail's with `= 0` kept on the first {k} scalar(s) of retail order and removed from the other zero initialised "
                  f"scalars: no placeholder, no device")
            if a.apply:
                target.write_text(new)
            elif a.out:
                Path(a.out).write_text(new)
            return 0
    untouched = [n for n in displaced if n not in users]
    if untouched and len(untouched) == len(displaced):
        # MWCC (GC/1.3.2 -O4,p, measured r660 on 3 objects and on load.c's 3DFF8/3DFFC) lays out the objects no function names after all the used
        # ones, in REVERSE definition order: no placeholder is needed, only the definitions in the opposite order (load.c)
        every = first_users(text, [o[2] for o in objs])
        want = [o[2] for o in sorted((o for o in objs if o[2] not in every and o[3] is not None), key=lambda o: o[3])]
        print(f"every displaced object is untouched by the code: MWCC emits such objects in reverse definition order; define the untouched ones "
              f"in descending retail order ({', '.join(reversed(want))}) instead of writing a placeholder")
        return 1
    unin = set(uninitialised(t))
    order = [o[2] for o in retail_order if o[2] in unin]
    skipped = [o[2] for o in retail_order if o[2] not in unin]
    if skipped:
        print(f"  {len(skipped)} object(s) with an initialiser (`= 0`: definition order, a placeholder cannot move them): {', '.join(skipped[:6])}")
    if not any(n in unin for n in displaced):
        print("every displaced object is initialised: reorder their DEFINITIONS (zero initialised scalars follow definition order)")
        return 1
    why = f".bss order: retail has {', '.join(order[:3])}{'...' if len(order) > 3 else ''} in this order, MWCC puts uninitialised objects in first-use order."
    ph = placeholder(order, a.name, why)
    k = text.find("/* fzgx:begin")
    new = text[:k] + ph + text[k:] if k >= 0 else text + "\n" + ph
    extra = {target: new}
    before = device_total({target: pre})
    after = device_total({target: new})
    accepted = after < before
    print(f"device total: {before} (pre-hoist) -> {after} with the placeholder ({'+' if after >= before else ''}{after - before}); "
          f"the TU's own markers: {pre.count(MARK)} -> {new.count(MARK)}")
    if not accepted and not a.write:
        print("REFUSED: the placeholder does not lower the device total (owner rule 2026-12-07); a TU that cannot give up devices elsewhere keeps its scaffolding")
        return 1
    objs2, displaced2, ok2 = measure(t.p, a.tu, module, new)
    print(f"with the placeholder: {len(displaced2)} object(s) out of retail order" + (f" ({', '.join(displaced2[:4])})" if displaced2 else ""))
    line2 = offsets_line(objs2)
    print(line2)
    if line2.startswith("offsets") and "; first off:" in line2:
        ok2 = False  # the order is retail's but an object sits at another offset (size or alignment): the placeholder cannot fix that
    print(f"add to config/GFZE01/{module}/strip_allow.txt:  {a.name}  # {Path(a.tu).name}, bss-order placeholder (owner rule 2026-12-07), no retail body")
    if a.apply:
        target.write_text(new)
    elif a.out:
        Path(a.out).write_text(new)
    else:
        sys.stdout.write(ph)
    return 0 if ok2 else 1


if __name__ == "__main__":
    sys.exit(main())
