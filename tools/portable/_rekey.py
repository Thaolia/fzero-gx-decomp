#!/usr/bin/env python3
"""Re-key the baselines and triage files of tools/portable when a TU file is split or renamed.

  --rename OLD:NEW[,NEW2...]      (repeatable; `rel/m/a.c` and `src/rel/m/a.c` are the same path)

OLD is a TU file whose rows now live in NEW (a rename, or a function moved out of OLD into NEW) or in several files
(a split). The rows of OLD are routed one by one, from the files as they are NOW on disk:

  fn      the row names a function (`fzgx:begin NAME` block) that exactly one of NEW... / OLD still holds: it goes there
  word    the row names an object that exactly one of those files mentions (whole word): it goes there
  moved   the row names nothing, OLD is gone and there is one NEW: it goes there
  kept    the row is not found in a NEW file and OLD still exists: it stays
  both    the function is a block of OLD and of NEW (a regional copy of it): it stays in OLD
  AMBIG   no unique answer (a row without a name and several files, an object several files mention): it stays and is listed;
          the tool prints them, rename them by hand or with --migrate-keys

Used by tumatch.py, tucensus.py (`--rename`, applied to the baseline and the triage as they are read, and written back with
--write-baseline) and auditall.py (`--rename` fills the --migrate-keys table; `--auto-rename` pairs the keys that differ only by
their file). The round that cuts a TU used to write the LOST/NEW rows by hand (r640: bg_aur, toolkit_regional, mwsfdcre).

Offline, no audit and no compile (reads the files as they are on disk):

  python3 tools/portable/_rekey.py --rename OLD:NEW[,NEW2] [--rename ...] [--write] [--root DIR] [--state DIR] [FILE_triage.json ...]

lists (or, with --write, rewrites) state/portable/tumatch_baseline.json, state/portable/tucensus_baseline.json, the triage files
named (default: every tools/portable/*_triage.json) and runs `auditall.py --migrate-baseline` for the audit baseline.
"""
import collections
import json
import re
import subprocess
import sys
from pathlib import Path

BEGIN = re.compile(r"^/\* fzgx:begin (\w+)", re.M)


def norm(p):
    p = p.strip().lstrip("./")
    return p if p.startswith(("src/", "include/")) else "src/" + p


def parse_specs(specs):
    """{old: [new, ...]} from ["OLD:NEW,NEW2", ...]."""
    out = {}
    for s in specs or []:
        old, sep, new = s.partition(":")
        if not sep or not new:
            raise SystemExit(f"--rename {s!r}: expected OLD:NEW[,NEW2...]")
        out.setdefault(norm(old), []).extend(n for n in (norm(x) for x in new.split(",") if x) if n != norm(old))
    return out


class Rekey:
    def __init__(self, specs, root=None):
        self.specs = parse_specs(specs)
        self.root = Path(root) if root else Path.cwd()
        self._text = {}
        self.stats = collections.Counter()
        self.ambiguous = []

    def __bool__(self):
        return bool(self.specs)

    def exists(self, f):
        return (self.root / f).is_file()

    def text(self, f):
        if f not in self._text:
            p = self.root / f
            self._text[f] = p.read_text(errors="replace") if p.is_file() else ""
        return self._text[f]

    def blocks(self, f):
        return set(BEGIN.findall(self.text(f)))

    def mentions(self, f, word):
        return bool(re.search(r"(?<![\w$])%s(?![\w$])" % re.escape(word), self.text(f)))

    def route(self, file, name=""):
        """(file the row belongs to now, how). `name`: the function or object the row is about, "" when it has none."""
        if file not in self.specs:
            return file, "same"
        cands = list(dict.fromkeys(self.specs[file] + ([file] if self.exists(file) else [])))
        if name:
            hit = [c for c in cands if name in self.blocks(c)]
            if len(hit) == 1:
                return hit[0], "fn"
            if not hit:
                hit = [c for c in cands if self.mentions(c, name)]
                if len(hit) == 1:
                    return hit[0], "word"
            if len(hit) > 1 and file in hit:   # a regional copy of the function (toolkit.c / toolkit_regional.c): the row stays
                return file, "both"
            if len(hit) > 1:
                self.ambiguous.append((file, name, hit))
                return file, "AMBIG"
        if not self.exists(file):
            live = [c for c in cands if self.exists(c)]
            if len(live) == 1:
                return live[0], "moved"
            self.ambiguous.append((file, name, live))
            return file, "AMBIG"
        return file, "kept"

    def count(self, file, how):
        if file in self.specs:
            self.stats[how] += 1

    # ---- formats --------------------------------------------------------------------------------------------------
    def key(self, key, file_at, name_at):
        """`a|b|file|name|...` with the file (and the name that routes it) at the given fields."""
        p = key.split("|")
        if len(p) <= max(file_at, name_at or 0) or p[file_at] not in self.specs:
            return key
        new, how = self.route(p[file_at], p[name_at] if name_at is not None else "")
        self.count(p[file_at], how)
        p[file_at] = new
        return "|".join(p)

    def dict_keys(self, d, file_at, name_at):
        """{key: value} with every key re-keyed; a collision keeps the first value."""
        out = {}
        for k, v in d.items():
            out.setdefault(self.key(k, file_at, name_at), v)
        return out

    def tumatch_baseline(self, base):
        if not self.specs or not base:
            return base
        out = dict(base)
        out["matched"] = self.dict_keys(base.get("matched", {}), 0, 1)
        summ = {}
        for f, v in base.get("summary", {}).items():
            if f in self.specs and not self.exists(f):
                continue          # a renamed-away file: write_baseline recomputes the files it measures
            summ[f] = v
        out["summary"] = summ
        return out

    def tucensus_baseline(self, base):
        if not self.specs or not base:
            return base
        out = dict(base)
        out["status"] = {f: v for f, v in base.get("status", {}).items() if not (f in self.specs and not self.exists(f))}
        fails = {}
        for k, v in base.get("failures", {}).items():
            nk = self.key(k, 0, 1)
            fails.setdefault(nk, dict(v, tu=nk.split("|")[0]) if isinstance(v, dict) and "tu" in v else v)
        prev = {}
        for k, v in base.get("prevent", {}).items():
            nk = self.key(k, 1, 2)
            prev.setdefault(nk, dict(v, tu=nk.split("|")[1]) if isinstance(v, dict) and "tu" in v else v)
        out["failures"], out["prevent"] = fails, prev
        return out

    def triage(self, entries):
        """Entries `{file, fn (name or list), ...}` of a *_triage.json re-filed; an entry whose functions go to several files
        is split in place (same cls/why)."""
        if not self.specs:
            return entries
        out = []
        for e in entries:
            if not isinstance(e, dict) or e.get("file") not in self.specs:
                out.append(e)
                continue
            fns = e.get("fn")
            names = ([""] if fns is None else (fns if isinstance(fns, list) else [fns]))
            groups = collections.OrderedDict()
            for n in names:
                new, how = self.route(e["file"], n if isinstance(n, str) else "")
                self.count(e["file"], how)
                groups.setdefault(new, []).append(n)
            for new, ns in groups.items():
                ne = dict(e, file=new)
                if fns is not None:
                    ne["fn"] = ns if isinstance(fns, list) else ns[0]
                out.append(ne)
        # one entry per (file, cls, why) when the split pieces land next to an entry that already exists
        merged, seen = [], {}
        for e in out:
            sig = (e.get("file"), e.get("cls"), e.get("why")) if isinstance(e.get("fn"), list) else None
            if sig and sig in seen:
                have = seen[sig]["fn"]
                have += [x for x in e["fn"] if x not in have]
                continue
            if sig:
                seen[sig] = e
            merged.append(e)
        return merged

    def migration_table(self, keys):
        """auditall's {old key: new key} for the baseline `keys` (key = tool|class|file|function|message)."""
        tab = {}
        for k in keys:
            nk = self.key(k, 2, 3)
            if nk != k:
                tab[k] = nk
        return tab

    def report(self, label="rekey"):
        if not self.specs:
            return
        n = ", ".join(f"{v} {k}" for k, v in sorted(self.stats.items())) or "nothing to re-file"
        print(f"{label}: {n}")
        for f, name, c in self.ambiguous[:20]:
            print(f"  AMBIG {f} {name or '(no name)'}: {', '.join(c) or 'no candidate'}")
        if len(self.ambiguous) > 20:
            print(f"  ... {len(self.ambiguous) - 20} more")


def write_triage(entries, old_text):
    """The triage file text for `entries`, with the ending (newline or not) of the file it replaces."""
    return json.dumps(entries, indent=1) + ("\n" if old_text.endswith("\n") else "")


def add_args(ap):
    ap.add_argument("--rename", action="append", default=[], metavar="OLD:NEW[,NEW2]",
                    help="a TU was renamed or cut: re-file the rows of OLD in the baseline and triage (see tools/portable/_rekey.py)")


def pair_auto(fixed, new, rk):
    """[(old key, new key)]: a baseline key that is gone and a new key that differ only in their file field, whose pairing is
    unique, and whose function moved (it is a block of the new file and not of the old one) or whose old file is gone."""
    def tail(k, file_at=2):
        p = k.split("|")
        return "|".join(p[:file_at] + p[file_at + 1:]), p[file_at]
    gone = collections.defaultdict(list)
    for k in fixed:
        t, f = tail(k)
        gone[t].append((k, f))
    fresh = collections.defaultdict(list)
    for k in new:
        t, f = tail(k)
        fresh[t].append((k, f))
    out = []
    for t, olds in gone.items():
        news = fresh.get(t, [])
        if len(olds) != 1 or len(news) != 1:
            continue
        (ok, of), (nk, nf) = olds[0], news[0]
        if of == nf:
            continue
        fn = ok.split("|")[3] if len(ok.split("|")) > 3 else ""
        if not rk.exists(of) or (fn and fn in rk.blocks(nf) and fn not in rk.blocks(of)):
            out.append((ok, nk))
    return out


def main(argv):
    import argparse
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    add_args(ap)
    ap.add_argument("--write", action="store_true", help="rewrite the files (default: list what would change)")
    ap.add_argument("--root", default=".", help="the tree the TU files are read from (default: the current directory)")
    ap.add_argument("--state", default=None, help="directory holding tumatch_baseline.json etc. (default ROOT/state/portable)")
    ap.add_argument("triage", nargs="*", help="triage files (default: tools/portable/*_triage.json)")
    a = ap.parse_args(argv)
    root = Path(a.root).resolve()
    rk = Rekey(a.rename, root)
    if not rk:
        ap.error("--rename is required")
    state = Path(a.state) if a.state else root / "state/portable"
    changed = 0
    for name, fn in (("tumatch_baseline.json", rk.tumatch_baseline), ("tucensus_baseline.json", rk.tucensus_baseline)):
        p = state / name
        if not p.exists():
            continue
        old = json.loads(p.read_text())
        new = fn(old)
        if new != old:
            changed += 1
            print(f"{name}: re-keyed")
            if a.write:
                # the same layouts as tumatch.write_baseline / tucensus.write_baseline
                if name.startswith("tumatch"):
                    lines = ["{", ' "about": ' + json.dumps(new["about"]) + ",", ' "summary": {',
                             ",\n".join(f"  {json.dumps(k)}: {json.dumps(v)}" for k, v in sorted(new["summary"].items())), " },",
                             ' "matched": {', ",\n".join(f"  {json.dumps(k)}: {json.dumps(v)}" for k, v in sorted(new["matched"].items())),
                             " }", "}"]
                    p.write_text("\n".join(lines) + "\n")
                else:
                    new = dict(new, status=dict(sorted(new["status"].items())), failures=dict(sorted(new["failures"].items())),
                               prevent=dict(sorted(new["prevent"].items())))
                    p.write_text(json.dumps(new, indent=1, sort_keys=False) + "\n")
    files = [Path(f) for f in a.triage] or sorted((root / "tools/portable").glob("*_triage.json"))
    for p in files:
        old = json.loads(p.read_text())
        if not isinstance(old, list):
            continue
        new = rk.triage(old)
        if new != old:
            changed += 1
            print(f"{p.name}: {len(old)} -> {len(new)} entries")
            if a.write:
                p.write_text(write_triage(new, p.read_text()))
    rk.report()
    cmd = [sys.executable, str(root / "tools/portable/auditall.py"), "--migrate-baseline"]
    for s in a.rename:
        cmd += ["--rename", s]
    if a.write:
        cp = subprocess.run(cmd, cwd=root, capture_output=True, text=True)
        print((cp.stdout + cp.stderr).strip())
    else:
        print("audit baseline: `" + " ".join(cmd[1:]).replace(str(root) + "/", "") + "` (run with --write)")
    return 0 if changed or not a.write else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
