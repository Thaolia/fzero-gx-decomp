#!/usr/bin/env python3
"""Stage the file edits of a TU hoist/collapse and write them as ONE minimal patch that applies independently of other TUs' patches.

Several TUs of a module are hoisted or collapsed at the same time (separate copies of the tree) and each touches the same
configuration files (units.json, splits.txt, symbols.txt, state/dataimports, regional_fragments.json, strip_allow.txt). A
whole-file diff with the default 3 lines of context conflicts as soon as a neighbour record changed, so:

  * `Staged` collects the new text of every file the tool would write (nothing is written until `apply`), the `patch` method
    diffs each of them against the PRISTINE text (`--patch-base REV|DIR`: a git revision or a directory laid out like the
    repository, default HEAD) with ONE line of leading and NO trailing context (`git apply --unidiff-zero`);
  * `units_splice` replaces the records of a TU inside units.json by span (the file is never re-sorted or re-dumped: a
    collapse that went through `save_units` would re-order every record of a file that is not sorted);
  * `insert_line` / `insert_record` put an addition next to a stable neighbour, never at the end of the file (two appends
    to one list conflict by construction).

  python3 tools/fzgx/tu_patch.py check A.patch B.patch ... [--root DIR]    each patch alone, every pair in both orders (same bytes in every file), the whole set forward and reverse
"""
import json
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


def reader(rev):
    """`read(relpath) -> text | None` of the pristine state: a git revision (default HEAD) or a directory laid out like the repository."""
    root = Path(rev) if rev else None
    if root is not None and root.is_dir():
        return lambda rel: (root / rel).read_text() if (root / rel).exists() else None

    def git(rel):
        cp = subprocess.run(["git", "show", f"{rev or 'HEAD'}:{rel}"], cwd=ROOT, capture_output=True, text=True)
        if cp.returncode:
            if "exists on disk, but not in" in cp.stderr or "does not exist" in cp.stderr or "path" in cp.stderr and "not in" in cp.stderr:
                return None
            raise SystemExit(f"--patch-base {rev or 'HEAD'}: git show failed ({cp.stderr.strip()[:160]}); a tree without .git needs "
                             "--patch-base DIR (a pristine copy of the repository)")
        return cp.stdout
    return git


def changed_files(rev, subdir, root=ROOT):
    """[Path] of the files under `subdir` (repository-relative) whose current text differs from the pristine state `rev` (git revision or
    directory), new ones included: one `git diff --name-only` instead of a `git show` per file."""
    base = Path(rev) if rev else None
    here = Path(root) / subdir
    if base is not None and base.is_dir():
        out = []
        for q in sorted(here.rglob("*")):
            if q.is_file():
                other = base / q.relative_to(root)
                if not other.exists() or other.read_bytes() != q.read_bytes():
                    out.append(q)
        return out
    names = set()
    for cmd in (["git", "diff", "--name-only", rev or "HEAD", "--", subdir], ["git", "ls-files", "--others", "--exclude-standard", "--", subdir]):
        cp = subprocess.run(cmd, cwd=root, capture_output=True, text=True)
        names |= set(cp.stdout.split())
    return sorted(Path(root) / n for n in names if (Path(root) / n).is_file())


def unified(rel, old, new, context=(1, 0)):
    """Unified diff text of one file (`old`/`new` None = absent: /dev/null). `context` = (lines before, lines after) a hunk keeps:
    the default asks for NO trailing context, so a neighbour that another patch removed or rewrote is never a context line of
    this one (apply with `git apply --unidiff-zero`; the one leading line, usually a blank, still anchors a pure insertion).
    An int is the symmetric context of `diff -u` (git apply without flags). The hunks come from `git diff -U0` (Myers: fast on the
    100k-line units.json where difflib is not) and get their leading lines from the old text."""
    if old == new:
        return ""
    before, after = (context, context) if isinstance(context, int) else context
    lab_a = "/dev/null" if old is None else f"a/{rel}"
    lab_b = "/dev/null" if new is None else f"b/{rel}"
    with tempfile.TemporaryDirectory() as t:
        fa, fb = Path(t) / "a", Path(t) / "b"
        fa.write_text(old or "")
        fb.write_text(new or "")
        cp = subprocess.run(["git", "diff", "--no-index", "--no-color", "-U0", "--minimal", "--no-ext-diff", str(fa), str(fb)], capture_output=True, text=True)
    lines = cp.stdout.splitlines(True)
    a = (old or "").splitlines(True)
    b = (new or "").splitlines(True)
    hunks, cur = [], None
    for ln in lines:
        m = re.match(r"@@ -(\d+)(?:,(\d+))? \+(\d+)(?:,(\d+))? @@", ln)
        if m:
            cur = [int(m[1]), 1 if m[2] is None else int(m[2]), int(m[3]), 1 if m[4] is None else int(m[4]), []]
            hunks.append(cur)
        elif cur is not None:
            cur[4].append(ln)
    # merge hunks whose gap is covered by the context, then add the context lines
    out = [f"--- {lab_a}\n", f"+++ {lab_b}\n"]
    merged = []

    def join(m, h_old, h_new, lines, n_old, n_new, end_old):
        gap = a[m["end_old"]:h_old]
        m["lines"] += [" " + x for x in gap] + lines
        m["n_old"] += len(gap) + n_old
        m["n_new"] += len(gap) + n_new
        m["end_old"] = end_old

    for h in hunks:
        s_old = h[0] - 1 if h[1] else h[0]  # 0-based index of the first old line touched (or the insertion point)
        s_new = h[2] - 1 if h[3] else h[2]
        if merged and s_old - merged[-1]["end_old"] <= before + after:
            join(merged[-1], s_old, s_new, h[4], h[1], h[3], s_old + h[1])
        else:
            merged.append({"s_old": s_old, "s_new": s_new, "lines": list(h[4]), "n_old": h[1], "n_new": h[3], "end_old": s_old + h[1]})
    where = {}
    for n, ln in enumerate(a):
        where.setdefault(ln, []).append(n)

    def hits(seq):
        return sum(1 for n in where.get(seq[0], ()) if a[n:n + len(seq)] == seq) if seq else 2

    def context(m, lo, hi):
        """(leading, trailing) context counts of block m: `before`/`after`, extended until the pre-image occurs once in the old text
        (git apply puts a hunk at the nearest match: a repeated block lands in the wrong record). The context stays between `lo`
        (the end of the previous hunk's lines) and `hi` (the start of the next block); None when it cannot be anchored there."""
        k, tn = min(before, m["s_old"] - lo), min(after, hi - m["end_old"])
        while hits(a[m["s_old"] - k:m["end_old"] + tn]) > 1:
            if m["s_old"] - k > lo and k < before + 8:
                k += 1
            elif m["end_old"] + tn < hi - 1 and tn < after + 8:
                tn += 1
            else:
                return None
        return k, tn
    n, used, ctxs = 0, 0, []
    while n < len(merged):
        m = merged[n]
        nxt = merged[n + 1]["s_old"] if n + 1 < len(merged) else len(a)
        c = context(m, used, nxt)
        if c is None and n + 1 < len(merged):  # cannot be anchored alone: take the next block with it
            nx = merged.pop(n + 1)
            join(m, nx["s_old"], nx["s_new"], nx["lines"], nx["n_old"], nx["n_new"], nx["end_old"])
            continue
        c = c or (min(before, m["s_old"] - used), min(after, nxt - m["end_old"]))
        ctxs.append(c)
        used = m["end_old"] + c[1]
        n += 1
    for m, (k, tn) in zip(merged, ctxs):
        ctx = [" " + x for x in a[m["s_old"] - k:m["s_old"]]]
        tail = [" " + x for x in a[m["end_old"]:min(m["end_old"] + tn, len(a))]]
        n_old, n_new = m["n_old"] + k + len(tail), m["n_new"] + k + len(tail)
        so, sn = m["s_old"] - k, m["s_new"] - k
        so1 = so + 1 if n_old else so
        sn1 = sn + 1 if n_new else sn
        out.append(f"@@ -{so1}{'' if n_old == 1 else f',{n_old}'} +{sn1}{'' if n_new == 1 else f',{n_new}'} @@\n")
        for x in ctx + m["lines"] + tail:
            out.append(x if x.endswith("\n") else x + "\n\\ No newline at end of file\n")
    del b
    return "".join(out) if len(out) > 2 else ""


class Staged:
    """New texts of the files an edit pass writes; `None` stands for a deleted file. Nothing touches the disk before `apply`."""

    def __init__(self, root=ROOT):
        self.root = Path(root)
        self.new = {}

    def rel(self, path):
        return str(Path(path).resolve().relative_to(self.root))

    def read(self, path):
        path = Path(path)
        if path in self.new:
            return self.new[path]
        return path.read_text() if path.exists() else None

    def put(self, path, text):
        self.new[Path(path)] = text

    def delete(self, path):
        self.new[Path(path)] = None

    def apply(self):
        for path, text in self.new.items():
            if text is None:
                path.unlink(missing_ok=True)
            else:
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_text(text)

    def snapshot(self):
        """{path: bytes | None} of the files `apply` will touch, to put back on a failed link."""
        return {p: (p.read_bytes() if p.exists() else None) for p in self.new}

    def patch(self, base, also=(), context=(1, 0)):
        """The patch of every staged file (and of `also`, paths whose current text is the new one) against the pristine `base`."""
        out = ["# apply with: git apply --unidiff-zero THIS.patch (no trailing context: a neighbour another patch changed does not matter)\n"]
        paths = dict.fromkeys(list(self.new) + [Path(x) for x in also])
        for path in sorted(paths, key=str):
            rel = self.rel(path)
            new = self.new[path] if path in self.new else (path.read_text() if path.exists() else None)
            out.append(unified(rel, base(rel), new, context))
        return "".join(out)


def _records(text):
    """[(start, end, object)] of the records of a JSON array of objects (character offsets of each `{...}`)."""
    dec = json.JSONDecoder()
    i = text.index("[") + 1
    out = []
    while True:
        i = re.compile(r"\s*").match(text, i).end()
        if text[i] == "]":
            return out
        obj, j = dec.raw_decode(text, i)
        out.append((i, j, obj))
        i = re.compile(r"\s*,?").match(text, j).end()


def _record_text(rec, dump):
    body = dump([rec]).rstrip("\n").split("\n")
    return "\n".join(body[1:-1])[2:]  # the records of the array are indented by two spaces


def units_splice(text, is_old, new_rec, dump):
    """units.json text with the records `is_old(rec)` replaced by `new_rec` (a dict), in place of the first of them; every other
    record keeps its exact text. `dump` is project.dump_units (the record is written the way the file is)."""
    recs = _records(text)
    old = [n for n, (_, _, r) in enumerate(recs) if is_old(r)]
    if not old:
        raise ValueError("no record to replace in units.json")
    pieces = []
    for n, (a, b, r) in enumerate(recs):
        if n == old[0]:
            pieces.append(_record_text(new_rec, dump))
        elif n not in old:
            pieces.append(text[a:b])
    head = text[:text.index("[") + 1]
    return head + "\n  " + ",\n  ".join(pieces) + "\n]\n"


def insert_record(text, rec, key, indent=2):
    """JSON array text with `rec` inserted before the first record whose key(record) sorts after key(rec) (at the end when none):
    a stable neighbour instead of the end of the list, so two such insertions do not share a context line."""
    recs = _records(text)
    k = key(rec)
    at = next((n for n, (_, _, r) in enumerate(recs) if key(r) > k), len(recs))
    body = json.dumps(rec, indent=indent)
    body = "\n".join(" " * indent + x for x in body.split("\n"))
    start = recs[at][0] if at < len(recs) else recs[-1][1]
    if at < len(recs):
        return text[:start] + body.lstrip() + ",\n" + " " * indent + text[start:]
    return text[:start] + ",\n" + body + text[start:]


def insert_line(text, line, after_pred=None, key=None):
    """Text with `line` (no newline) inserted after the last line satisfying `after_pred`, else before the first line that
    sorts after it by `key`, else at the end."""
    lines = text.splitlines(True)
    if text and not text.endswith("\n"):
        lines[-1] += "\n"
    at = None
    if after_pred:
        hits = [n for n, ln in enumerate(lines) if after_pred(ln)]
        if hits:
            at = hits[-1] + 1
    if at is None and key:
        at = next((n for n, ln in enumerate(lines) if ln.strip() and key(ln) > key(line)), None)
    if at is None:
        at = len(lines)
    lines.insert(at, line + "\n")
    return "".join(lines)


# --- independence check -----------------------------------------------------------------------------------------------

def _files_of(patch):
    return re.findall(r"^--- (?:a/|/dev/null)(\S*)", patch, re.M) + re.findall(r"^\+\+\+ b/(\S+)", patch, re.M)


def check(patches, root=ROOT):
    """Prove the patches independent on a scratch copy of the files they touch: each applies alone; for every pair A then B and B then A
    both apply AND leave the same bytes in every file (a hunk that applies but lands in the wrong place is a conflict too); the whole
    set applied forward equals the whole set applied in reverse. Returns [(a, b, why)] (b None: a does not apply alone)."""
    texts = {p: Path(p).read_text() for p in patches}
    touched = sorted({f for t in texts.values() for f in _files_of(t) if f})
    bad = []

    def fresh(d):
        for rel in touched:
            src = Path(root) / rel
            if src.exists():
                (d / rel).parent.mkdir(parents=True, exist_ok=True)
                (d / rel).write_bytes(src.read_bytes())

    def apply(d, p, check_only=False):
        cp = subprocess.run(["git", "apply", "--unidiff-zero"] + (["--check"] if check_only else []) + [str(Path(p).resolve())], cwd=d, capture_output=True, text=True)
        return cp.returncode == 0, cp.stderr.strip()[:200]

    def state(d):
        return {rel: ((d / rel).read_bytes() if (d / rel).exists() else None) for rel in touched}

    def run(order):
        """(state, error) after applying `order` in a fresh copy."""
        with tempfile.TemporaryDirectory() as t:
            d = Path(t)
            fresh(d)
            for p in order:
                ok, err = apply(d, p)
                if not ok:
                    return None, f"{Path(p).name}: {err}"
            return state(d), None
    alone = []
    for a in patches:
        s, err = run([a])
        if s is None:
            bad.append((a, None, err))
        else:
            alone.append(a)
    for i, a in enumerate(alone):
        for b in alone[i + 1:]:
            sab, e1 = run([a, b])
            sba, e2 = run([b, a])
            if sab is None or sba is None:
                bad.append((a, b, e1 or e2))
            elif sab != sba:
                bad.append((a, b, "applied in both orders but the files differ: " + ", ".join(r for r in touched if sab[r] != sba[r])[:160]))
    if len(alone) > 2:
        fwd, e1 = run(alone)
        rev, e2 = run(alone[::-1])
        if fwd is None or rev is None:
            bad.append((alone[0], alone[-1], "the whole set does not apply in one of the two orders: " + (e1 or e2)))
        elif fwd != rev:
            bad.append((alone[0], alone[-1], "whole set forward and reverse differ: " + ", ".join(r for r in touched if fwd[r] != rev[r])[:160]))
    return bad


def main():
    args = sys.argv[1:]
    if not args or args[0] != "check":
        raise SystemExit(__doc__)
    root = ROOT
    rest = args[1:]
    if "--root" in rest:
        i = rest.index("--root")
        root = Path(rest[i + 1])
        rest = rest[:i] + rest[i + 2:]
    bad = check(rest, root)
    for a, b, err in bad:
        print(f"CONFLICT {Path(a).name}" + (f" then {Path(b).name}" if b else " (alone)") + f": {err}")
    print(f"{len(rest)} patches, {len(bad)} conflicts")
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
