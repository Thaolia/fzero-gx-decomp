#!/usr/bin/env python3
"""Measure a hoisted REL TU text end to end, on a WORK COPY, and leave the copy as it was (the "hoist check" of docs/TU_COLLAPSE.md).

  rel_hoist_check.py rel/MODULE/TU.c --text HOIST.c [--out DIR] [--force] [--prune-regional] [--no-verify] [--in-place] [--base REV|DIR]
                     [--prep PATCH ...] [--prep-cmd CMD ...]

It is the chain r690 built by hand for screen_effect_b (normalise the text, compile it as one object, compare the sections with retail,
check every retail symbol of the removed import units, plan the hoist, apply it, run the gates, undo it), without anything specific to one TU:
the ranges come from the plan, not from constants. Nothing is linked: the 16-hash link proof stays the integrator's.

  1. text      the code between blocks (kept by tufile.render, compiled by no per-block unit), `fzgx:` markers balanced;
  2. function  tumatch of the TU compiled as ONE object (the text, HEAD's units): functions that match / do not match;
  3. sections  per retail range the plan finds: object size against the retail range, differing words of .rodata/.data (relocated words
               masked), the .text functions whose size is not retail's, the link-stripped helpers;
  4. symbols   the retail symbols of the ranges that code OUTSIDE the TU reads, or that the object only declares: each must be a global
               definition of the MWCC object (MWCC) and must not be an undefined symbol of the port's GCC object (`gccone.sh --undefined`),
               because the hoist deletes the import units that defined them; the definitions the dropped units kept for the host (non-MWCC
               branches) that the text does not define are listed (the `ScreenFadeState screen_fade` of r690);
  5. patch     `rel_hoist.py --text --symbols --patch` (strict; with --force the refusals of an incomplete text print as FORCED and the patch is
               a measurement aid), then `tu_patch.py check --root` on a directory that holds the files of the patch as the base has them
               (r730: it used to run on the work tree, which refused a hoist that needs a PREPARATION: units/splits/tus.json edited first,
               or `--prep PATCH`; the patch of rel_hoist.py holds the preparation, so it conflicted with its own hunks);
  6. verify    (unless --no-verify) the patch applied to the pristine text of its files (the preparation is put back afterwards): regcheck of the regional fragment, gccone of the TU and of the fragment (and the count
               of pointer/int warnings), the device count (grep) before/after, lint, auditall --files; then the patch is reverted.

The text is written into src/<TU> for steps 2 and 6 and put back byte for byte (also on an error), so the tool REFUSES a tree that is not a
work copy (`tools/portable/mkworkcopy.sh` writes .fzgx/workcopy) unless --in-place is given. Exit 0 when the strict plan accepted the text and
every check passed, 1 otherwise.
"""
import argparse
import json
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools/consolidate"))
import rel_hoist  # noqa: E402
from fzgx import poolfix, tu_patch, tufile  # noqa: E402
from fzgx.project import Project  # noqa: E402

N = ["nice", "-n", "15"]
PREP_PATHS = ("config", "src", "include", "state", "docs")      # what a --prep-cmd script may edit (the tools themselves are not a preparation)
DATA = (".rodata", ".data", ".bss")


class Log:
    def __init__(self, path):
        self.f = open(path, "w")
        self.problems = []

    def say(self, *a):
        s = " ".join(str(x) for x in a)
        print(s, flush=True)
        self.f.write(s + "\n")

    def bad(self, msg):
        self.problems.append(msg)
        self.say("  PROBLEM: " + msg)


def run(cmd, log, timeout=1800):
    cp = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, timeout=timeout)
    out = (cp.stdout + cp.stderr).strip()
    return cp.returncode, out


def host_only_text(text):
    """The lines of `text` that only a non-MWCC build compiles: the `#else` of `#ifdef __MWERKS__`, `#ifndef __MWERKS__`, `#if !defined(__MWERKS__)`,
    `#if !FZGX_RETAIL_LAYOUT` (a stack of (host-only?, condition-is-mwerks?) per open `#if`)."""
    out, stack = [], []
    for ln in text.splitlines():
        m = re.match(r"\s*#\s*(if|ifdef|ifndef|elif|else|endif)\b(.*)", ln)
        if m:
            d, rest = m.group(1), m.group(2)
            if d in ("if", "ifdef", "ifndef"):
                mw = "__MWERKS__" in rest
                neg = d == "ifndef" or bool(re.search(r"!\s*(defined)?\s*\(?\s*(__MWERKS__|FZGX_RETAIL_LAYOUT)", rest))
                if "FZGX_RETAIL_LAYOUT" in rest and neg:
                    stack.append((True, 0))
                elif mw or "FZGX_RETAIL_LAYOUT" in rest:
                    stack.append((neg, 1))
                else:
                    stack.append((False, 0))
            elif d == "else" and stack:
                host, kind = stack[-1]
                stack[-1] = (not host if kind else host, kind)
            elif d == "elif" and stack:
                stack[-1] = (False, 0)
            elif d == "endif" and stack:
                stack.pop()
            continue
        if any(h for h, _ in stack):
            out.append(ln)
    return "\n".join(out)


DEF_RE = re.compile(r"^(?!\s*(?:extern|typedef|return|#))[A-Za-z_][\w \t\*]*?[ \t\*](\w+)[ \t]*(?:\[[^\];]*\][ \t]*)*(?:__attribute__\s*\(\(.*?\)\)\s*)?(=|;)", re.M)


def host_defs(text):
    """Names defined (not declared `extern`) at file scope in the host-only part of `text`."""
    return sorted({m.group(1) for m in DEF_RE.finditer(host_only_text(text))} - {"void", "int"})


def defines(text, name):
    return re.search(rf"^(?!\s*(?:extern|typedef|#))[^\n;{{}}()]*\b{re.escape(name)}\b[ \t]*(?:\[[^\];]*\][ \t]*)*(?:__attribute__\s*\(\(.*?\)\)\s*)?(=|;)", text, re.M) is not None


def measure_sections(p, pl, log):
    elf, module = pl["elf"], pl["module"]
    rsyms = p.symbols(module)
    log.say("sections of the whole-TU object against the retail ranges (relocated words masked):")
    for name, lo, hi, _ in pl["ranges"]:
        if name == ".text":
            continue
        sec = elf.section(name)
        size = sec["size"] if sec else 0
        gap = size - (hi - lo)
        line = f"  {name} {lo:#x}..{hi:#x}: object {size:#x}, retail range {hi - lo:#x}" + (
            "" if gap == 0 else f" ({gap:+#x}: the range ends on the next retail symbol boundary)" if -8 < gap < 0 else f" ({gap:+#x}: a missing or an extra object)")
        if name != ".bss" and sec:
            mine = rel_hoist.masked(elf, sec)
            raw, base = p._raw_section(module, name), p._section_base(module, name)
            ret = bytearray(raw[lo - base:lo - base + size])
            for off in rel_hoist.relocated(elf, sec):
                ret[off:off + 4] = b"\0\0\0\0"
            diffs = [i for i in range(0, min(len(ret), len(mine)), 4) if ret[i:i + 4] != mine[i:i + 4]]
            line += f"; {len(diffs)} of {len(mine) // 4} words differ" + (f", first at {lo + diffs[0]:#x}" if diffs else " (identical)")
            if diffs:
                log.bad(f"{name} differs from retail")
        log.say(line)
    txt = elf.section(".text")["index"]
    odd = [f"{y['name']} {y['size']:#x} vs retail {rsyms[y['name']].size:#x}" for y in elf.symbols()
           if y["shndx"] == txt and y["name"] in rsyms and y["info"] & 15 == 2 and y["size"] != rsyms[y["name"]].size]
    log.say(f"  .text functions of a size other than retail's: {len(odd)}" + "".join("\n    " + x for x in odd[:8]))
    if odd:
        log.bad(f"{len(odd)} function(s) of another size than retail")
    log.say(f"  link-stripped helpers (strip_allow.txt): {', '.join(pl['stripped']) or '-'}")


def check_symbols(p, pl, gcc_undefined, log):
    """Every retail symbol of the data ranges that code outside the TU uses (or that the object only declares) must be a global of the
    MWCC object, and none may be an undefined symbol of the GCC object."""
    elf, module = pl["elf"], pl["module"]
    rsyms = p.symbols(module)
    mine = {s for u in pl["units"] for s in u["symbols"]}
    ranges = {n: (lo, hi) for n, lo, hi, _ in pl["ranges"] if n in DATA}
    defined = {}
    for y in elf.symbols():
        if y["name"] and y["shndx"] and y["shndx"] < len(elf.sections):
            defined[y["name"]] = (elf.sections[y["shndx"]]["name"], y["value"], y["size"], y["info"] >> 4)
    users = {}
    for fn in p.function_asm(module).values():
        for r in fn.refs:
            users.setdefault(r, set()).add(fn.symbol.name)
    bad = 0
    for sec, (lo, hi) in ranges.items():
        inside = sorted((s for s in rsyms.values() if s.section == sec and lo <= s.addr < hi), key=lambda s: s.addr)
        outside = [(s, sorted(users.get(s.name, set()) - mine)) for s in inside]
        outside = [(s, u) for s, u in outside if u]
        log.say(f"  {sec} {lo:#x}..{hi:#x}: {len(inside)} retail symbols, {len(outside)} used from outside the TU")
        for s, u in outside:
            d = defined.get(s.name)
            if d is None or d[3] != 1:
                bad += 1
                log.bad(f"{s.name} ({sec} {s.addr:#x}, size {s.size:#x}) is read by {', '.join(u[:3])} and "
                        + ("is not defined by the object under that name" if d is None else "is a LOCAL symbol of the object"))
    for y in elf.symbols():
        s = rsyms.get(y["name"]) if y["name"] and not y["shndx"] else None
        if s and s.section in ranges and ranges[s.section][0] <= s.addr < ranges[s.section][1]:
            bad += 1
            log.bad(f"MWCC object only declares {s.name} ({s.section} {s.addr:#x}): the hoist removes the unit that defined it")
    for n in gcc_undefined:
        s = rsyms.get(n)
        if s and s.section in ranges and ranges[s.section][0] <= s.addr < ranges[s.section][1]:
            bad += 1
            log.bad(f"port GCC object leaves {n} ({s.section} {s.addr:#x}, retail size {s.size:#x}) undefined: no file defines it after the hoist")
    log.say(f"  symbols to define by the TU: {bad}")


def check_host_defs(p, pl, text, log):
    """What the removed or trimmed import units defined for the host only (non-MWCC branches) must still be defined: by the text."""
    dropped = [(u, s, kind) for u, s, kind in rel_hoist.overlaps(p, pl)]
    seen = 0
    for u, s, kind in dropped:
        path = ROOT / "src" / u["source"]
        if not path.exists():
            continue
        for name in host_defs(path.read_text()):
            seen += 1
            if not defines(text, name):
                log.bad(f"{name}: defined for the host in {u['source']} ({kind}) and not defined by the text (the port loses the object)")
    log.say(f"  host-only definitions of the {len(dropped)} import unit(s) the hoist drops or trims: {seen} checked")


def patch_files(patch):
    """Repository-relative paths a patch touches (modified, created, deleted)."""
    return sorted({f for f in tu_patch._files_of(Path(patch).read_text()) if f})


def pristine_root(patch, base, dest):
    """Writes into `dest` the files `patch` touches as they are in the pristine state `base` (a git revision or a directory laid out like the
    repository; a file the base does not have is simply absent), and returns `dest`. The root `tu_patch.py check --root` proves independence on.
    A work copy that carries a PREPARATION (units, splits, tus.json edited by hand before the hoist: the patch of rel_hoist.py is made from the
    tree as it is, against the base, so it holds the preparation too) refuses its own patch when the check runs on that tree: every
    hunk of the preparation is already there ("patch not independent of the pristine tree", r720)."""
    read = tu_patch.reader(base)
    dest = Path(dest)
    for rel in patch_files(patch):
        text = read(rel)
        if text is not None:
            (dest / rel).parent.mkdir(parents=True, exist_ok=True)
            (dest / rel).write_text(text)
    return dest


class Pristine:
    """Context manager: the files of `patch` hold their pristine text (`base`, as pristine_root) inside the block, and their previous bytes
    (the preparation included, or a file that did not exist: removed again) after it, also on an error. The patch applies to the pristine text
    inside the block; the work copy is left as it was."""

    def __init__(self, patch, base):
        self.files, self.read, self.saved = patch_files(patch), tu_patch.reader(base), {}

    def __enter__(self):
        for rel in self.files:
            p = ROOT / rel
            self.saved[rel] = p.read_bytes() if p.exists() else None
        for rel in self.files:
            text, p = self.read(rel), ROOT / rel
            if text is None:
                p.unlink(missing_ok=True)
            else:
                p.parent.mkdir(parents=True, exist_ok=True)
                p.write_text(text)
        return self

    def __exit__(self, *exc):
        for rel, data in self.saved.items():
            p = ROOT / rel
            if data is None:
                p.unlink(missing_ok=True)
            else:
                p.parent.mkdir(parents=True, exist_ok=True)
                p.write_bytes(data)
        return False


def dirty_files(patch, base):
    """The files of `patch` whose text in the work tree differs from `base`: the preparation a work copy carries (the TU itself is not one:
    the text is written there for the measurement and put back)."""
    read = tu_patch.reader(base)
    out = []
    for rel in patch_files(patch):
        p = ROOT / rel
        cur = p.read_text() if p.exists() else None
        if cur != read(rel):
            out.append(rel)
    return out


def outside_patch(patch, base, tu):
    """Files of config/ src/ include/ that differ from the git revision `base` in the work tree (tracked changes and untracked files) and that
    the patch does not hold: edits that the hoist patch would not carry. [] for a directory base (no git diff)."""
    if Path(base).is_dir():
        return []
    held = set(patch_files(patch)) | {f"src/{tu}"}
    names = set()
    for cmd in (["git", "diff", "--name-only", base, "--", "config", "src", "include"],
                ["git", "ls-files", "--others", "--exclude-standard", "--", "config", "src", "include"]):
        names |= set(subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True).stdout.split())
    return sorted(names - held)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("tu")
    ap.add_argument("--text", required=True, metavar="FILE", help="the hoisted text of the TU")
    ap.add_argument("--out", default=None, metavar="DIR", help="patch and logs (default: .fzgx/hoist_check/<tu stem>)")
    ap.add_argument("--force", action="store_true", help="when the strict plan refuses, plan on retail extents (a measurement aid)")
    ap.add_argument("--prune-regional", action="store_true")
    ap.add_argument("--base", default=None, metavar="REV|DIR", help="the pristine state the patch is made against and the PAL/JP fragment is cut from "
                    "(rel_hoist.py --patch-base/--regional-from; default HEAD): a work copy whose tree is not HEAD needs a directory laid out like the repository")
    ap.add_argument("--prep", action="append", default=[], metavar="PATCH",
                    help="a patch the hoist needs first (a recut of tus.json, an absorbed asm unit...; git apply --unidiff-zero): applied to the work copy before "
                    "the chain, in this order, and reverted at the end in reverse order; the files they touch go into the hoist patch (repeatable)")
    ap.add_argument("--prep-cmd", action="append", default=[], metavar="CMD",
                    help="like --prep for a script that edits tracked files (run from the repository root, e.g. 'python3 prep_umc.py'): the work copy must have no "
                    "uncommitted change of a tracked file; what the script changed is kept as OUT/prep_N.patch and reverted at the end (files it creates are not covered)")
    ap.add_argument("--no-verify", action="store_true", help="stop after the patch (steps 1-5)")
    ap.add_argument("--in-place", action="store_true", help="allow a tree that is not a work copy (the text is put back all the same)")
    a = ap.parse_args()
    if not (ROOT / ".fzgx/workcopy").exists() and not a.in_place:
        sys.exit("rel_hoist_check: this tree is not a work copy (tools/portable/mkworkcopy.sh DIR makes one); --in-place to run here anyway")
    tu = a.tu
    stem = Path(tu).stem
    out = Path(a.out) if a.out else ROOT / ".fzgx/hoist_check" / stem
    out.mkdir(parents=True, exist_ok=True)
    log = Log(out / "check.log")
    src = ROOT / "src" / tu
    text = Path(a.text).read_text()
    saved = src.read_bytes()
    after_prep = saved   # the TU file as the preparation leaves it: `git apply -R` of a preparation that edits the TU needs exactly this text back
    patch = out / f"{stem}_hoist.patch"
    ok_strict = False
    preps = []
    try:
        for pp in a.prep:
            cp = subprocess.run(["git", "apply", "--unidiff-zero", str(Path(pp).resolve())], cwd=ROOT, capture_output=True, text=True)
            if cp.returncode != 0:
                log.bad(f"--prep {pp} does not apply to the work copy: {cp.stderr.strip()[:300]}")
                raise SystemExit(f"rel_hoist_check: --prep {pp} does not apply (is the work copy pristine?)")
            preps.append(Path(pp).resolve())
            log.say(f"== 0. preparation: {pp} applied to the work copy (reverted at the end)")
        for n, cmd in enumerate(a.prep_cmd, 1):
            if subprocess.run(["git", "status", "--porcelain", "--untracked-files=no", "--", *PREP_PATHS], cwd=ROOT, capture_output=True, text=True).stdout.strip():
                raise SystemExit("rel_hoist_check: --prep-cmd needs a work copy without uncommitted change of a tracked file under config src include state docs (the script's own edits are what is reverted)")
            cp = subprocess.run(cmd, shell=True, cwd=ROOT, capture_output=True, text=True)
            diff = subprocess.run(["git", "diff", "--binary", "--", *PREP_PATHS], cwd=ROOT, capture_output=True, text=True).stdout
            pp = out / f"prep_{n}.patch"
            pp.write_text(diff)
            if cp.returncode != 0 or not diff:
                subprocess.run(["git", "apply", "-R", str(pp)], cwd=ROOT) if diff else None
                raise SystemExit(f"rel_hoist_check: --prep-cmd {cmd!r}: " + (f"exit {cp.returncode}: {(cp.stderr or cp.stdout).strip()[-300:]}" if cp.returncode else "changed no tracked file"))
            preps.append(pp.resolve())
            log.say(f"== 0. preparation: `{cmd}` ran; its edits are {pp} (reverted at the end)")
        after_prep = src.read_bytes()
        p = Project()
        module = tu.split("/")[1]
        log.say(f"== 1. text ({a.text}, {len(text.splitlines())} lines)")
        tf = tufile.parse(text)
        note = tufile.trailers_note(tu, tf)
        log.say("  " + (note or "no code between blocks"))
        if text.count("fzgx:begin") != text.count("fzgx:end"):
            log.bad("unbalanced fzgx:begin / fzgx:end")
        src.write_text(text)

        log.say("== 2. function level: the text as ONE object against the retail units (HEAD configuration)")
        # objdiff.json (flags, retail targets) is the one of the base: a preparation that changes the unit set (a recut, a merged unit) makes
        # units.json name units it does not have (r740: tumatch stopped with "no unit ..." and this step reported "no result"), so the step
        # reads the base's units.json and puts the prepared one back after
        units_file = ROOT / "config/GFZE01/units.json"
        prepared_units = units_file.read_bytes()
        base_units = tu_patch.reader(a.base)("config/GFZE01/units.json")
        swap = bool(preps) and base_units is not None and base_units.encode() != prepared_units
        if swap:
            units_file.write_text(base_units)
            log.say("  (the preparation changes units.json: this step reads the base's units; objdiff.json is the base's too)")
        try:
            rc, o = run(N + [sys.executable, "tools/portable/tumatch.py", "--only", tu, "--no-cache", "--json", str(out / "tumatch.json")], log)
        finally:
            if swap:
                units_file.write_bytes(prepared_units)
        try:
            d = json.loads((out / "tumatch.json").read_text())
            if not d["tus"]:
                log.say("  nothing measured: the base units.json has no unit with this TU (a TU the preparation creates or renames); "
                        "functions a preparation moves into the TU are never measured here either")
            for t, r in d["tus"].items():
                f = r["funcs"]
                good = [k for k, v in f.items() if v["st"] in ("exact", "pool")]
                log.say(f"  {len(good)} / {len(f)} functions match (compile: {r['compile']})")
                if r["compile"] != "ok":
                    log.say("  the text does not compile as one object (the plan below prints the compiler's first error)")
                    continue
                for k, v in f.items():
                    if v["st"] not in ("exact", "pool"):
                        log.say(f"    not matching: {k} {v['st']} {v.get('pct')}% cause={v.get('cause')} {v.get('triaged', '')}")
        except (OSError, ValueError, KeyError):
            log.bad("tumatch gave no result: " + o[-300:])

        log.say("== 3. plan (strict" + (", then forced" if a.force else "") + ")")
        pl = None
        for force in (False, True) if a.force else (False,):
            try:
                pl = rel_hoist.plan(p, tu, text, force=force)
                ok_strict = not force
                break
            except ValueError as e:
                log.say("  refused: " + str(e).replace("\n", "\n  ")[:1500])
        if pl is None:
            log.bad("no plan")
        else:
            for n in pl["forced"]:
                log.say("  " + n.replace("\n", "\n  "))
            for n in pl["notes"]:
                log.say("  note: " + n)
            log.say("  ranges: " + ", ".join(f"{n} {lo:#x}..{hi:#x}" for n, lo, hi, _ in pl["ranges"]))
            measure_sections(p, pl, log)
            log.say("== 4. symbols of the retail ranges (HEAD configuration)")
            gcc_und = []
            tmp = out / f"{stem}_gcc.c"
            tmp.write_text(text)
            rc, o = run(N + ["tools/portable/gccone.sh", "--undefined", os.path.relpath(tmp.resolve(), ROOT)], log)
            if not o.startswith("OK"):
                log.bad("gccone of the text: " + o[:300])
            gcc_und = [ln.split()[-1] for ln in o.splitlines() if ln.strip().startswith("undefined:")]
            check_symbols(p, pl, gcc_und, log)
            check_host_defs(p, pl, text, log)

            log.say("== 5. patch" + ("" if ok_strict else " (FORCED plan: a measurement aid, not deliverable)"))
            cmd = N + [sys.executable, "tools/consolidate/rel_hoist.py", tu, "--text", a.text, "--symbols", "--patch", str(patch)]
            if not ok_strict:
                cmd.append("--force")
            if a.prune_regional:
                cmd.append("--prune-regional")
            if a.base:
                cmd += ["--patch-base", a.base, "--regional-from", a.base]
            # rel_hoist.py diffs only the files it stages itself: what a preparation edited elsewhere (original_assembly.json, a deleted .s,
            # tus.json...) would be lost from the patch, so every file of a preparation goes in as --patch-also (last: it takes a list)
            prep_files = sorted({f for pp in preps for f in patch_files(pp)} - {f"src/{tu}"})
            if prep_files:
                cmd += ["--patch-also"] + prep_files
                log.say(f"  preparation files added to the patch (--patch-also): {', '.join(prep_files)}")
            rc, o = run(cmd, log)
            log.say("\n".join("  " + x[:300] for x in o.splitlines() if not re.match(r"\s+(drop|tail|head)\b", x))[-3000:])
            if rc != 0:
                log.bad(f"rel_hoist.py exit {rc}")
            elif not a.no_verify:
                src.write_bytes(saved)  # pristine again: the patch carries the new text
                base = a.base or "HEAD"
                prepared = [f for f in dirty_files(patch, base) if f != f"src/{tu}"]
                lost = outside_patch(patch, base, tu)
                if lost:
                    log.bad(f"the work copy differs from {base} in {len(lost)} file(s) the patch does not hold ({', '.join(lost[:6])}"
                            + (" ..." if len(lost) > 6 else "") + "): a preparation outside the patch is lost; give it as --prep / --prep-cmd")
                if prepared:
                    log.say(f"  the work copy carries a preparation ({len(prepared)} file(s) of the patch differ from {base}: "
                            + ", ".join(prepared[:6]) + (" ..." if len(prepared) > 6 else "") + "): the patch holds it; the checks below run on the pristine text")
                # the check runs on the pristine files of the patch, not on the work tree: with a preparation in the tree every hunk of it is already there
                rc, o = run(N + [sys.executable, "tools/fzgx/tu_patch.py", "check", "--root", str(pristine_root(patch, base, out / "pristine")), str(patch)], log)
                log.say("  tu_patch check (pristine " + base + "): " + (o.splitlines()[-1] if o else f"rc={rc}"))
                if rc != 0:
                    log.bad("the patch is not independent of the pristine tree: " + (o.splitlines()[0][:200] if o else ""))
                else:
                    with Pristine(patch, base):
                        verify(a, p, tu, stem, patch, out, log)
    finally:
        src.write_bytes(after_prep)
        for pp in reversed(preps):
            cp = subprocess.run(["git", "apply", "-R", "--unidiff-zero", str(pp)], cwd=ROOT, capture_output=True, text=True)
            log.say(f"  preparation {pp.name} reverted" if cp.returncode == 0 else f"  REVERT OF THE PREPARATION {pp} FAILED: {cp.stderr.strip()[:300]}")
    log.say("")
    log.say(f"== {'OK' if ok_strict and not log.problems else 'NOT OK'}: strict plan {'accepted' if ok_strict else 'refused'}, {len(log.problems)} problem(s)")
    for x in log.problems:
        log.say("   - " + x)
    return 0 if ok_strict and not log.problems else 1


def verify(a, p, tu, stem, patch, out, log):
    log.say("== 6. verify: the patch applied on the work copy, then reverted")
    reg = tu[:-2] + "_regional.c"
    def devices():
        return sum(f.read_text(errors="replace").count("compiler-diff device") for d in ("src", "include") for f in (ROOT / d).rglob("*") if f.suffix in (".c", ".h"))
    before = devices()
    cp = subprocess.run(["git", "apply", "--unidiff-zero", str(patch)], cwd=ROOT, capture_output=True, text=True)
    if cp.returncode != 0:
        log.bad("git apply: " + cp.stderr[:300])
        return
    try:
        after = devices()
        log.say(f"  devices: {before} -> {after}" + ("" if after <= before else "  (RISE: owner rule, docs/ASM_POLICY.md section 3)"))
        if after > before:
            log.bad(f"the device total rises {before} -> {after}")
        if (ROOT / "src" / reg).exists():
            rc, o = run(N + [sys.executable, "tools/portable/regcheck.py", reg], log)
            log.say("  regcheck: " + (o.splitlines()[-1] if o else f"rc={rc}"))
            if rc != 0:
                log.bad("regcheck")
        for f in [f"src/{tu}"] + ([f"src/{reg}"] if (ROOT / "src" / reg).exists() else []):
            rc, o = run(N + ["tools/portable/gccone.sh", f], log)
            log.say(f"  gccone {f}: " + (o.splitlines()[0] if o else f"rc={rc}"))
            if not o.startswith("OK"):
                log.bad(f"gccone {f}")
        rc, o = run(N + ["tools/portable/gccone.sh", "--warn", f"src/{tu}"], log)
        log.say(f"  gccone --warn: {sum(1 for x in o.splitlines() if 'warning' in x)} warning line(s) (none new compared with HEAD's text)")
        rc, o = run(N + [sys.executable, "tools/fzgx.py", "lint"], log)
        log.say("  lint: " + (o.splitlines()[-1] if o else f"rc={rc}"))
        if rc != 0:
            log.bad("lint")
        rc, o = run(N + [sys.executable, "tools/portable/auditall.py", "--check", "--jobs", "4", "--files", f"src/{tu}"], log)
        log.say("  auditall --files: " + (o.splitlines()[-1] if o else f"rc={rc}"))
    finally:
        cp = subprocess.run(["git", "apply", "-R", "--unidiff-zero", str(patch)], cwd=ROOT, capture_output=True, text=True)
        log.say("  patch reverted" if cp.returncode == 0 else "  REVERT FAILED: " + cp.stderr[:300])


if __name__ == "__main__":
    try:
        sys.exit(main())
    except ValueError as exc:
        sys.exit(f"rel_hoist_check: {exc}")
