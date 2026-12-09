#!/usr/bin/env python3
"""Static check of every tools/portable/*_triage.json: an entry that can no longer match, a typo in a pattern, an entry that
silences too much.

  python3 tools/portable/triagecheck.py [--only NAME[,NAME]] [--json OUT] [--strict]

Run from the repository root. Each triage file lists the rows a person read and cleared; every audit applies its own file
with its own matching rules, so a misspelt entry (a function name with a doubled digit, a regular expression whose alternative
names nothing) matches no row and the row it was meant to clear stays untriaged, silently. This checker needs no audit run
and no libclang: it reads the entries and the sources they name.

DEAD (exit 1)
  - tumatch_triage.json only: the entry names a TU that is not a TU of tumatch's census (hoisted or collapsed, renamed, gone) or a
    function that is no symbol of the TU's units (`tumatch.py --check-triage`, r720); the same run reports `LEFT-CENSUS` (r730): rows of
    state/portable/tumatch_baseline.json for a TU that left the census without being hoisted (renamed or cut without `--rename`,
    or its units lost their `tu`): nothing measures it any more
  - the entry has no `why`, or is not an object; a regular expression (`*_re` field) that does not compile
  - `file` names no file (a glob: no file at all)
  - `fn` / `function` (a name or a list of names) is not a word of the file's text (several files of a glob: of none)
  - an alternative of `function_re` / `fn_re` (`fn_1_A7(77DC|854)`: `fn_1_A777DC`) is a literal that is no identifier of the
    file: the other alternatives keep the entry alive, so only this check sees the typo
WARN (exit 1 with --strict)
  - `callee` is not a word of the file's text
  - the same selector twice (two entries that differ only by `why`)
  - BROAD: no field other than file/why/rank/kind/cls/class/check narrows the entry, or the file is a glob, or `fn` is `*`: it
    clears every future row of that file and class
The audit-side check, which also knows the rows (an entry that matches none of the current rows, an alternative that no row
needs), is `twin_audit.py --check-triage`; the other audits report a stale entry as they apply it (libmcheck, tumatch).
`file` and the names are matched against the text of the working tree, regional files included.
"""
import fnmatch
import glob
import json
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = Path.cwd().resolve()
# fields that name the row's class or kind (they do not narrow it to a place)
CLASS_FIELDS = {"file", "why", "rank", "kind", "cls", "class", "check"}
NAME_FIELDS = ("fn", "function")
_text = {}


def text_of(path):
    t = _text.get(path)
    if t is None:
        try:
            t = _text[path] = Path(path).read_text(errors="replace")
        except OSError:
            t = _text[path] = ""
    return t


def words_of(path):
    key = ("w", path)
    if key not in _text:
        _text[key] = set(re.findall(r"[A-Za-z_]\w*", text_of(path)))
    return _text[key]


def files_of(entry):
    """The files an entry's `file` names (a glob: every match), or None when it has no file."""
    f = entry.get("file")
    if not isinstance(f, str):
        return None
    if re.search(r"[*?\[]", f):
        return sorted(glob.glob(str(ROOT / f), recursive=True))
    p = ROOT / f
    return [str(p)] if p.is_file() else []


def name_found(n, files):
    """The name `n` of a `fn` field is a word of one of `files`. `*`/`?` make a glob over the words (`*rob_track_to_host`), a
    row name that joins several (`*:fn_80078F0C_bind`) is looked up by its identifiers, `(module)` / `<declaration>` are the
    audits' own pseudo-names (no function): never dead."""
    if re.fullmatch(r"[(<].*[)>]", n) or n == "*":
        return True
    pool = set().union(*(words_of(f) for f in files))
    if re.fullmatch(r"\w+", n):
        return n in pool
    toks = [t for t in re.split(r"[^\w*?]+", n) if t.strip("*?")]
    return all(fnmatch.filter(pool, t) if re.search(r"[*?]", t) else t in pool for t in toks)


def now_in(name):
    """Where `name` is a word of the tree now (the file the entry should name after a recut): up to 3 paths."""
    try:
        out = subprocess.run(["grep", "-rlw", "--include=*.c", "--include=*.h", name, "src", "include"], cwd=ROOT,
                             capture_output=True, text=True, timeout=60).stdout.split()
    except (OSError, subprocess.SubprocessError):
        return ""
    return (" (now in " + ", ".join(sorted(out)[:3]) + ")") if out else " (nowhere in src/ include/)"


def alternatives(rx, limit=256):
    """The literal strings a regex of alternations spells (`A7(B5C|E60)` -> A7B5C, A7E60), or [] when it is not that simple.
    Only `|`, one level or more of `( )` / `(?: )` groups, optional `^`/`$` and word characters are understood."""
    rx = rx[1:] if rx.startswith("^") else rx
    rx = rx[:-1] if rx.endswith("$") and not rx.endswith("\\$") else rx

    def split_top(s):
        parts, depth, cur = [], 0, ""
        for i, c in enumerate(s):
            if c == "(":
                depth += 1
            elif c == ")":
                depth -= 1
            if c == "|" and depth == 0:
                parts.append(cur)
                cur = ""
            else:
                cur += c
        parts.append(cur)
        return parts

    def expand(s):
        out = []
        for part in split_top(s):
            acc = [""]
            i = 0
            while i < len(part):
                c = part[i]
                if c == "(":
                    depth, j = 1, i + 1
                    while j < len(part) and depth:
                        depth += (part[j] == "(") - (part[j] == ")")
                        j += 1
                    inner = part[i + 1:j - 1]
                    if inner.startswith("?:"):
                        inner = inner[2:]
                    sub = expand(inner)
                    if sub is None:
                        return None
                    acc = [a + b for a in acc for b in sub]
                    i = j
                    if i < len(part) and part[i] in "?*+{":
                        return None
                elif re.match(r"\w", c):
                    if i + 1 < len(part) and part[i + 1] in "?*+{":
                        return None
                    acc = [a + c for a in acc]
                    i += 1
                else:
                    return None
                if len(acc) > limit:
                    return None
            out += acc
        return out
    return expand(rx) or []


def check_entry(i, e, name):
    dead, warn = [], []
    where = f"{name}[{i}]"
    if not isinstance(e, dict):
        return [f"{where}: not an object"], warn
    if not isinstance(e.get("why"), str) or not e["why"].strip():
        dead.append(f"{where}: no `why`")
    for k, v in e.items():
        if k.endswith("_re"):
            try:
                re.compile(v)
            except (re.error, TypeError) as ex:
                dead.append(f"{where}: `{k}` does not compile: {ex}")
    files = files_of(e)
    if files is not None and not files:
        dead.append(f"{where}: file {e['file']!r} matches no file")
        return dead, warn
    if files is not None and re.search(r"[*?\[]", e["file"]) and not any(k in e for k in NAME_FIELDS):
        warn.append(f"{where}: BROAD: file glob {e['file']!r} without a function")
    for fld in NAME_FIELDS:
        v = e.get(fld)
        names = v if isinstance(v, list) else ([v] if isinstance(v, str) else [])
        for n in names:
            if n == "*":
                warn.append(f"{where}: BROAD: {fld} is '*' ({e.get('file')})")
            elif files and not name_found(n, files):
                hint = now_in(n) if re.fullmatch(r"[A-Za-z_]\w*", n) else ""
                dead.append(f"{where}: {fld} {n!r} is not a word of {e['file']}{hint}")
    cal = e.get("callee")
    if files and isinstance(cal, str) and cal != "*" and not any(cal in words_of(f) for f in files):
        warn.append(f"{where}: callee {cal!r} is not a word of {e['file']}")
    if files:
        pool = set().union(*(words_of(f) for f in files))
        # only the function fields: `item_re` of twin_triage names an item of the USA twin's text, not of the file
        for fld in (k for k in e if k.endswith("_re") and k[:-3] in NAME_FIELDS):
            alts = alternatives(e[fld])
            # a plain literal (no group) is the whole pattern, a pattern that only matches part of a name is not understood
            for a in alts:
                if len(alts) > 1 or "(" in e[fld]:
                    if a not in pool and re.fullmatch(r"[A-Za-z_]\w*", a):
                        dead.append(f"{where}: {fld} alternative {a!r} is no identifier of {e['file']} (typo in {e[fld]!r})")
    if not (set(e) - CLASS_FIELDS):
        warn.append(f"{where}: BROAD: nothing but file/class narrows it ({e.get('file')} {e.get('kind') or e.get('cls') or e.get('class') or ''})")
    return dead, warn


def check_file(path):
    name = path.name
    try:
        entries = json.loads(path.read_text())
    except ValueError as ex:
        return [f"{name}: not JSON: {ex}"], []
    if not isinstance(entries, list):
        return [f"{name}: not a list"], []
    dead, warn, seen = [], [], {}
    for i, e in enumerate(entries):
        d, w = check_entry(i, e, name)
        dead += d
        warn += w
        if isinstance(e, dict):
            sel = json.dumps({k: v for k, v in e.items() if k != "why"}, sort_keys=True)
            if sel in seen:
                warn.append(f"{name}[{i}]: same selector as [{seen[sel]}] ({e.get('file')})")
            seen.setdefault(sel, i)
    return dead, warn


def census_check():
    """tumatch_triage.json against the census of tumatch.py (r720): an entry of a TU that is hoisted or collapsed (no longer measured: no
    function of it is ever triaged) or of a function that is no symbol of the TU's units. The word check above cannot see it: the file
    exists and holds the name. Runs `tumatch.py --check-triage` (no compile, a second); (dead, warn)."""
    try:
        p = subprocess.run([sys.executable, str(HERE / "tumatch.py"), "--check-triage"], capture_output=True, text=True, cwd=ROOT)
    except OSError as ex:
        return [], [f"tumatch_triage.json: census check skipped ({ex})"]
    if p.returncode not in (0, 1):
        tail = (p.stderr.strip().splitlines() or ["no message"])[-1][:200]
        return [], [f"tumatch_triage.json: census check skipped (tumatch.py --check-triage exit {p.returncode}: {tail})"]
    dead = [f"tumatch_triage.json: {x[len('DEAD triage '):]}" for x in p.stdout.splitlines() if x.startswith("DEAD triage ")]
    dead += [f"tumatch_baseline.json: {x[len('LEFT-CENSUS '):]}" for x in p.stdout.splitlines() if x.startswith("LEFT-CENSUS ")]
    return dead, []


def main(argv):
    if "-h" in argv or "--help" in argv:
        print(__doc__)
        return 0
    only = []
    if "--only" in argv:
        only = argv[argv.index("--only") + 1].split(",")
    out = {}
    nd = nw = n = 0
    for p in sorted(HERE.glob("*_triage.json")):
        if only and p.name.removesuffix("_triage.json") not in only:
            continue
        d, w = check_file(p)
        n += 1
        nd += len(d)
        nw += len(w)
        out[p.name] = {"dead": d, "warn": w}
        for x in d:
            print("DEAD " + x)
        for x in w:
            print("WARN " + x)
    if not only or "tumatch" in only:
        d, w = census_check()
        nd += len(d)
        nw += len(w)
        out.setdefault("tumatch_triage.json", {"dead": [], "warn": []})
        out["tumatch_triage.json"]["dead"] += d
        out["tumatch_triage.json"]["warn"] += w
        for x in d:
            print("DEAD " + x)
        for x in w:
            print("WARN " + x)
    if "--json" in argv:
        Path(argv[argv.index("--json") + 1]).write_text(json.dumps(out, indent=1))
    print(f"triagecheck: {n} triage file(s), {nd} dead, {nw} warning(s)")
    return 1 if nd or (nw and "--strict" in argv) else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
