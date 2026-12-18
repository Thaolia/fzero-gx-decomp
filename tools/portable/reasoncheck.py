#!/usr/bin/env python3
"""Static check of the PROOFS in state/portable/audit_baseline.json: a verdict reason that cites `file.c:LINE`, a function, a
file or a guard the tree no longer shows (r850; the r840 re-reading found 3 of 60 proofs wrong, and the stcoli.c citations of one
lot shifted by 14-18 lines after another edit).

  python3 tools/portable/reasoncheck.py [--baseline FILE] [--tool T[,T]] [--kind a,b,c,d,e,g,h] [--only-new-since REV]
                                        [--json OUT] [--top N] [--refresh OUT [--refresh-level a1|a1g|a1c]]

Run from the repository root; it reads the baseline and the working tree, never writes either (`--json`/`--refresh` write only the
file you name). No audit run, no compiler, stdlib only. Exit 0 always (a report), 2 on a usage error.

KINDS (ranked inside a kind by confidence, then by the number of keys the reason covers). In every kind a line number is a
  hint; the check reads the text the proof names.
  a  STALE CITATION   `file.c:N`, `file.c:N-M`, `file.c:N, :M`, `file.c ~N` (approximate: wide window, never refreshed), `name:N`
     (a function and a line of the file cited before), a bare `:N` and `lines N-M` (the last file the reason names). Three sources
     of evidence, strongest first:
       a1  an ANCHOR: the backticked code (or the function) right next to the citation is found at ONE place within +-60 lines of
           it (a lone word is never an anchor): every number of the citation moves by that delta
       a1c the proof is placed in time: `git log` of the baseline gives the commit that introduced the reason text (the last 14
           commits); the citation is mapped from that commit's file to the working tree with `git diff -U0` (a number in a changed
           hunk, a range whose end no longer follows its start, a blank/brace line at that commit: no proposal)
       a1g the same with the revision that explains the anchored citations of this reason (a proof written mid-round, before the
           commit that introduced it)
       a1h / a1i  inferred: the revision that explains most anchored citations of the whole file, or the delta of the anchored
           citations around it (a1i). Several writers cite one file at different times, so a1h also moves numbers that were right
           (stcoli.c:939-945 of r840): read each one; never in the default refresh
       a1f / a2 / a3  stale by the function range, or the anchor is elsewhere: reported, never refreshed
       a4  a single-line citation that lands on a blank line or an `fzgx:begin/end` marker
     a1c/a1g/a1h hits are `weak` when the new line shares no identifier (5+ characters) with the proof and no anchor: `boost = 1;`
     for `hands &obj->prev_pos to lbl_8006D5A4 (phys.c:2877-2878)` proves only that the line moved; weak hits are never refreshed
  b  NAME NOT IN THE TREE   `fn_*`/`lbl_*`/call-like identifiers or `file.c/.h` names that no file of src/, include/, the symbols.txt
     of config/ or tools/portable carries (a rename or a deletion since the proof was written); globs, port files, generated unit
     names and a file the proof itself calls merged/removed are skipped
  c  PASTED PROOF   a reason shared by 3+ keys that names a function or a file but none of this key's: not the key's function, not
     a name of its own message, not its file, not the USA twin's file. `reasoncheck_allow.json` lists the intentional generic reasons
     (case-insensitive prefix). Low precision as a defect (family reasons are legitimate), exact as a statement: the proof does not
     name the key's function
  d  GUARD NOT IN THE CODE  `guarded by `X``, `host-only guard `X``, `` `X` guard ``: X (comments, spaces, braces and semicolons
     ignored) is looked up in the function named just before it (else the key's function); absent = hit; a guard said to sit at the
     call site or in the caller is skipped
  e  TWIN CITATION  the key is a PAL/JP fragment and the proof cites only the USA twin's lines (`Pad.c:113` for `Pad_r2.c`)
  g  `ONLY CALLER` RE-GREPPED  `fn_X's only caller`, `only callers of fn_X`: the tree also calls fn_X from a function, file or line the
     proof does not name (regional fragments left out)
  h  ABSENCE CLAIM  `the copy lacks `X``, `not carried`, `never defines `X``: X is in the key's file

`--refresh OUT` writes {key: [verdict, new reason]} (same verdict, only digits change: asserted; `seen-before` keys skipped; every key
that shares the reason gets an entry) up to `--refresh-level` (default a1c; weak hits and a1h/a1i are never in it) WITHOUT touching the
baseline: pass it to `auditall.py --write-baseline --override-file`. The numbers are the working tree's: files that other agents are
editing move again, so run it again after the merge, and read what you apply (a refresh keeps a citation on the line it pointed at;
it cannot repair a citation that was already off).
"""
from __future__ import annotations

import argparse
import bisect
import json
import re
import subprocess
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
BASELINE = ROOT / "state/portable/audit_baseline.json"
ALLOW = Path(__file__).with_name("reasoncheck_allow.json")
SRC_DIRS = ("src", "include")
MAX_DELTA = 60          # a1: the anchor is found within this many lines of the citation
RARE = 12               # a fragment found on more lines than this is not an anchor unless it holds
APPROX_TOL = 25         # `~N`: the window (lines) in which an anchor must still be found

# a file or function the proof itself says is gone (`bg_for.c merged into phys.c`) or that lives in the port checkout (platform/, launcher/)
HISTORY_RE = re.compile(r"\b(?:merged|removed|dropped|deleted|renamed|replaced|retired|collapsed|hoisted)\b")
FILE_RE = re.compile(r"(?<![\w/.\-])((?:[\w+\-]+/)*[\w+\-]+\.(?:c|h))(?![\w])")
NUM = r"(\d+)(?:\s*[-–]\s*(\d+))?"
HEAD_RE = re.compile(r"(?::|\s+~|\s+lines?\s+|\s+line\s+|\s+at\s+line\s+)\s*" + NUM)
NAMELINE_RE = re.compile(r"(?<![\w./\-])([A-Za-z_][A-Za-z0-9_]*_[A-Za-z0-9_]+):(\d{3,5})(?![\w:])")
BARE_RE = re.compile(r"(?<![\w.:/])~?:(\d{3,6})(?:\s*[-\u2013]\s*(\d{3,6}))?(?![\w:])")
LINES_RE = re.compile(r"\blines?\s+(\d{3,6}(?:\s*[-\u2013/,]\s*\d{3,6})*)")
CONT_RE = re.compile(r"\s*(?:,|/|\band\b)\s*(?:~|:)?\s*(?:lines?\s+)?(\d{3,})(?:\s*[-–]\s*(\d+))?")
TICK_RE = re.compile(r"`([^`\n]+)`")
FN_RE = re.compile(r"\b(?:fn_\d+_[0-9A-Fa-f]+(?:_\w+)?|fn_8[0-9A-Fa-f]{7}(?:_\w+)?)\b")
IDENT_RE = re.compile(r"\b[A-Za-z_]\w*\b")
CALL_RE = re.compile(r"\b([A-Za-z]\w*_\w+)\(")
GUARD_RE = re.compile(r"(?:\b(?:guarded by|guarded with|guard(?:s|ed)?(?: on| with| of)?)\s*(?:the\s+)?`([^`\n]+)`"
                      r"|`([^`\n]+)`\s*(?:\(host-only\)\s*)?guard\b)")
CALLER_RE = re.compile(r"\b(?:at the call|call site|in the caller|before the call|callers?\b|at its call)")
COMMENT_RE = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)


def squeeze(t: str) -> str:
    """Comparable form of a code text: no comments, spaces, braces or semicolons (`if (p == NULL) { return; }` = `if (p == NULL) return;`)."""
    return re.sub(r"[\s{};]+", "", COMMENT_RE.sub(" ", t))


def norm(s: str) -> str:
    return re.sub(r"\s+", " ", s).strip()


def ranges_of(ls: list[str]) -> dict[str, tuple[int, int]]:
    out: dict[str, tuple[int, int]] = {}
    i = 0
    n = len(ls)
    while i < n:
        ln = ls[i]
        if ln and (ln[0].isalpha() or ln[0] == "_") and "(" in ln and not ln.startswith(("typedef", "extern", "static const", "return", "if ", "else", "while", "for ")):
            head = ln.split("(")[0]
            m = re.search(r"([A-Za-z_]\w*)\s*$", head)
            if m and not ln.rstrip().endswith(";"):
                # the body opens on this line or within three lines, at column 0 or at the end of a line
                j = i
                opened = "{" in ln
                while not opened and j < min(i + 4, n - 1):
                    j += 1
                    opened = "{" in ls[j] or ls[j].startswith("{")
                    if ls[j].rstrip().endswith(";"):
                        break
                if opened:
                    k = j + 1
                    while k < n and not ls[k].startswith("}"):
                        k += 1
                    out.setdefault(m.group(1), (i + 1, k + 1))
                    i = k
        i += 1
    return out


class Tree:
    """Lazy index of the sources the proofs cite."""

    def __init__(self):
        self.by_base: dict[str, list[Path]] = defaultdict(list)
        for d in SRC_DIRS:
            for p in (ROOT / d).rglob("*"):
                if p.suffix in (".c", ".h") and p.is_file():
                    self.by_base[p.name].append(p)
        self._lines: dict[Path, list[str]] = {}
        self._nlines: dict[Path, list[str]] = {}
        self._ranges: dict[Path, dict[str, tuple[int, int]]] = {}
        self._idents: set[str] | None = None

    def lines(self, p: Path) -> list[str]:
        if p not in self._lines:
            self._lines[p] = p.read_text(errors="replace").split("\n")
        return self._lines[p]

    def nlines(self, p: Path) -> list[str]:
        if p not in self._nlines:
            self._nlines[p] = [norm(x) for x in self.lines(p)]
        return self._nlines[p]

    def ranges(self, p: Path) -> dict[str, tuple[int, int]]:
        """name -> (first, last) 1-based line of every column-0 function definition."""
        if p not in self._ranges:
            self._ranges[p] = ranges_of(self.lines(p))
        return self._ranges[p]

    def idents(self) -> set[str]:
        if self._idents is None:
            ids: set[str] = set()
            tok = re.compile(r"[A-Za-z_]\w{4,}")
            files = [p for ps in self.by_base.values() for p in ps]
            files += list((ROOT / "config").rglob("symbols.txt"))
            files += list((ROOT / "tools/portable").glob("*.py"))
            for p in files:
                try:
                    ids.update(tok.findall(p.read_text(errors="replace")))
                except OSError:
                    pass
            self._idents = ids
        return self._idents

    def resolve(self, ref: str, key_file: str) -> Path | None:
        """A path or a basename -> one file (the key's directory first), else None (ambiguous or absent)."""
        if "/" in ref:
            p = ROOT / ref
            return p if p.is_file() else None
        cands = self.by_base.get(ref, [])
        if len(cands) == 1:
            return cands[0]
        if not cands:
            return None
        kd = (ROOT / key_file).parent if key_file else None
        near = [c for c in cands if kd is not None and c.parent == kd]
        if len(near) == 1:
            return near[0]
        src = [c for c in cands if c.parts[len(ROOT.parts)] == "src"]
        return src[0] if len(src) == 1 else None


def key_parts(key: str) -> tuple[str, str, str, str]:
    """tool, class, file, fn of an auditall key (tool|class|file|function|message)."""
    f = key.split("|")
    f += [""] * (5 - len(f))
    return f[0], f[1], f[2], f[3]


def fragments(txt: str) -> list[str]:
    """Usable code fragments of a backticked text: the longest piece between `..`/`...` elisions."""
    out = []
    for m in TICK_RE.finditer(txt):
        piece = max(re.split(r"\.{2,}|…", m.group(1)), key=len)
        piece = norm(piece).strip(" ,;")
        if len(piece) >= 5 and re.search(r"[A-Za-z_]", piece):
            out.append(piece)
    return out


class Cite:
    __slots__ = ("file_ref", "path", "nums", "spans", "approx", "before", "after", "pos", "hint_fn", "bare")

    def __init__(self, file_ref, path, nums, spans, approx, before, after, pos, hint_fn=None, bare=False):
        self.file_ref, self.path, self.nums, self.spans, self.approx = file_ref, path, nums, spans, approx
        self.before, self.after, self.pos, self.hint_fn, self.bare = before, after, pos, hint_fn, bare


def parse_cites(reason: str, key_file: str, tree: Tree) -> list[Cite]:
    cites: list[Cite] = []
    raw = []
    for m in FILE_RE.finditer(reason):
        h = HEAD_RE.match(reason, m.end())
        if not h:
            continue
        spans = [(h.start(1), h.end(1))]
        nums = [int(h.group(1))]
        if h.group(2):
            spans.append((h.start(2), h.end(2)))
            nums.append(int(h.group(2)))
        approx = "~" in reason[m.end():h.start(1)]
        end = h.end()
        while True:
            c = CONT_RE.match(reason, end)
            if not c:
                break
            spans.append((c.start(1), c.end(1)))
            nums.append(int(c.group(1)))
            if c.group(2):
                spans.append((c.start(2), c.end(2)))
                nums.append(int(c.group(2)))
            end = c.end()
        if min(nums) < 3:                       # audit edge indices (`:0`, `:1`), not lines
            continue
        raw.append((m.start(), m.group(1), nums, spans, approx, end, None))
    # `host coli_host_free:1395`: a function name and a line, the file being the one of the citation before it (else the key's)
    for m in NAMELINE_RE.finditer(reason):
        if FILE_RE.fullmatch(m.group(1)) or int(m.group(2)) < 3:
            continue
        earlier = [r for r in raw if r[0] < m.start() and r[6] is None]
        ref = earlier[-1][1] if earlier else key_file.rsplit("/", 1)[-1]
        pth = tree.resolve(ref, key_file)
        if pth is None or m.group(1) not in tree.ranges(pth):
            continue
        raw.append((m.start(), ref, [int(m.group(2))], [(m.start(2), m.end(2))], False, m.end(), m.group(1)))
    # `(typedef ending ~:1397)` and `lines 8458-8459, 8541-8543`: no file of their own, the last file the reason mentions (within 250
    # characters before) or, for `lines`, the key's file when it is not a PAL/JP fragment
    covered = [(sp[0][0], sp[-1][1]) for r in raw for sp in (r[3],)]
    mentions = [(m.start(), m.group(1)) for m in FILE_RE.finditer(reason)]
    def last_file(pos: int):
        near = [f for st, f in mentions if st < pos and pos - st < 250]
        return near[-1] if near else None
    def inside(a0: int, b0: int) -> bool:
        return any(x <= a0 and b0 <= y for x, y in covered)
    for m in BARE_RE.finditer(reason):
        ref = last_file(m.start())
        if ref is None or inside(m.start(1), m.end(m.lastindex)):
            continue
        fpos = max(st for st, f in mentions if st < m.start())
        if re.search(r"twin|PAL|regional|USA|\bJP\b", reason[fpos:m.start()]):
            continue                            # `data unit a.c:105, PAL twin :107`: another file than the last one named
        sp = [(m.start(1), m.end(1))] + ([(m.start(2), m.end(2))] if m.group(2) else [])
        raw.append((m.start(), ref, [int(reason[a0:b0]) for a0, b0 in sp], sp, "~" in reason[max(0, m.start() - 2):m.start() + 1], m.end(), "bare"))
    for m in LINES_RE.finditer(reason):
        nums_sp = [(x.start() + m.start(1), x.end() + m.start(1)) for x in re.finditer(r"\d+", m.group(1))]
        if not nums_sp or any(b0 - a0 < 3 for a0, b0 in nums_sp) or inside(nums_sp[0][0], nums_sp[-1][1]):
            continue
        ref = last_file(m.start())
        if ref is None and not re.search(r"regional|/regional/|_pal\d|_r\d\.c", key_file):
            ref = key_file.rsplit("/", 1)[-1]
        if ref is None:
            continue
        raw.append((m.start(), ref, [int(reason[a0:b0]) for a0, b0 in nums_sp], nums_sp, False, m.end(), "bare"))
    raw.sort(key=lambda r: r[0])
    for idx, (start, ref, nums, spans, approx, end, hint) in enumerate(raw):
        path = tree.resolve(ref, key_file)
        if path is None:
            continue
        prev_end = raw[idx - 1][5] if idx else 0
        b0 = max(prev_end, start - 110)
        before = reason[b0:start]
        cut = max(before.rfind("; "), before.rfind(". "))
        if cut >= 0:
            before = before[cut + 2:]
        nxt = raw[idx + 1][0] if idx + 1 < len(raw) else len(reason)
        after = reason[end:min(end + 70, nxt)]
        cut = min([x for x in (after.find("; "), after.find(". ")) if x >= 0] or [len(after)])
        after = after[:cut]
        cites.append(Cite(ref, path, nums, spans, approx, before, after, start, None if hint == "bare" else hint, hint == "bare"))
    return cites


TAIL_RE = re.compile(r"^[\s(,:\[]*(?:[A-Za-z]{1,9}[\s(,:\[]+){0,3}$")
HEADTXT_RE = re.compile(r"^[\s(,:\[]*(?:[a-z]{1,9}[\s(,:\[]+){0,1}$")


def anchors_of(c: Cite, tree: Tree):
    """(fragments, function) naming what the citation points at, ADJACENT to it: a backticked code fragment ending just before
    the citation (``frag` (file.c:N)`, ``frag` at file.c:N`) or starting just after it, and a function name standing just before
    it that the cited file defines (`fn_1_9A508 (coli.c:1755)`)."""
    nl = tree.nlines(c.path)
    frs = []
    ticks = list(TICK_RE.finditer(c.before))
    if ticks and TAIL_RE.match(c.before[ticks[-1].end():]) and len(c.before) - ticks[-1].end() <= 30:
        frs = fragments(ticks[-1].group(0))
    else:
        a = TICK_RE.match(c.after.lstrip(" ,)(:"))
        pre = c.after[:len(c.after) - len(c.after.lstrip(" ,)(:"))]
        if a and len(pre) <= 3:
            frs = fragments(a.group(0))
    usable = []
    fn = None
    rng = tree.ranges(c.path)
    for f in frs:
        if f in rng:                            # a bare function name: the citation points INTO it, not at its first line
            fn = f
            continue
        hits = [i + 1 for i, x in enumerate(nl) if f in x]
        # a single word (`start`, `unk_FD64`) names a member, not a statement: it anchors only when it is rare in the file
        if hits and (len(hits) <= 3 or re.search(r"[^\w]", f)):
            usable.append((f, hits))
    if c.hint_fn:
        fn = c.hint_fn
    for m in re.finditer(r"([A-Za-z_]\w*_\w+)(?=[^`]*$)", c.before):
        nme = m.group(1)
        tail = c.before[m.end():]
        if nme in rng and len(tail) <= 25 and TAIL_RE.match(tail) and "`" not in tail:
            fn = nme
    return usable, fn


STOP = {"NULL", "return", "else", "case", "break", "const", "unsigned", "sizeof", "void", "while"}


def loosely_held(frag: str, nl: list[str], lo: int, hi: int) -> bool:
    """The statement of the citation is still there in another spelling: >= 60% of the fragment's identifiers (at least two) are on
    one line within 2 lines of the cited ones (`part->unk_8 != NULL && ..` against `car->unk_148[0].unk_8 != NULL && ..`)."""
    toks = {t for t in IDENT_RE.findall(frag) if len(t) >= 3 and t not in STOP}
    if len(toks) < 2:
        return False
    need = max(2, -(-len(toks) * 6 // 10))
    for i in range(max(1, lo - 2), min(len(nl), hi + 2) + 1):
        if sum(1 for t in toks if t in nl[i - 1]) >= need:
            return True
    return False


def judge(c: Cite, tree: Tree):
    """-> ('none'|'ok'|'stale', info). info: dict with delta/anchor for refreshable stale citations."""
    usable, fn = anchors_of(c, tree)
    lo, hi = min(c.nums), max(c.nums)
    tol = APPROX_TOL if c.approx else 2
    held = False
    for f, hits in usable:
        if any(lo - tol <= h <= hi + tol for h in hits):
            held = True
        elif not c.approx and loosely_held(f, tree.nlines(c.path), lo, hi):
            held = True
    rng = tree.ranges(c.path)
    fn_ok = None
    if fn:
        a, b = rng[fn]
        slack = 0 if c.hint_fn else 6               # `name:N` says the line is inside the function; `name (file:N)` may point at its marker
        fn_ok = (a - slack <= lo <= b + 1) or (a - slack <= hi <= b + 1)
        held = held or fn_ok
    if held:
        return "ok", {"anchor_held": True, "delta": 0, "usable": usable, "fn": fn}
    rare = [(f, h) for f, h in usable if len(h) <= RARE]
    if not rare and fn is None:
        return "none", {}
    info = {"usable": [f for f, _ in rare], "fn": fn, "fn_range": rng.get(fn) if fn else None}
    # refresh candidate: every rare fragment must give the same unique delta within MAX_DELTA
    deltas = set()
    for f, hits in rare:
        near = [h - lo for h in hits if abs(h - lo) <= MAX_DELTA or (hi != lo and abs(h - hi) <= MAX_DELTA)]
        near = [d for d in near]
        if len(near) == 1:
            deltas.add(near[0])
        else:
            deltas.add(None)
    # a lone word (`SoundSystem`, `unk_FD64`) is not a statement: it can say the citation moved, never by how much
    rare_stmt = [(f, h) for f, h in rare if re.search(r"[^\w]", f)]
    if rare_stmt and len(deltas) == 1 and None not in deltas and not c.approx:
        d = next(iter(deltas))
        if d != 0:
            # the anchor must land inside the shifted range (+-2)
            info["delta"] = d
            info["anchor"] = rare_stmt[0][0]
            return "stale", info
    info["delta"] = None
    return "stale", info


def apply_delta(reason: str, spans: list[tuple[int, int]], d: int) -> str:
    out = reason
    for a, b in sorted(spans, reverse=True):
        out = out[:a] + str(int(reason[a:b]) + d) + out[b:]
    return out


# ----------------------------------------------------------------------------------------------------------------------------
HUNK_RE = re.compile(r"^@@ -(\d+)(?:,(\d+))? \+(\d+)(?:,(\d+))? @@", re.M)


def git(*a: str) -> str | None:
    r = subprocess.run(["git", *a], cwd=ROOT, capture_output=True, text=True, errors="replace")
    return r.stdout if r.returncode == 0 else None


class Hist:
    """Line maps from an older revision of a file to the working tree (git diff -U0)."""

    def __init__(self):
        self.revs: dict[str, list[str]] = {}
        self.old: dict[tuple[str, str], list[str]] = {}
        self.hunks: dict[tuple[str, str], list[tuple[int, int, int, int]]] = {}
        self.rr: dict = {}

    def revisions(self, rel: str) -> list[str]:
        if rel not in self.revs:
            out = git("log", "--format=%h", "-n", "30", "--", rel) or ""
            self.revs[rel] = out.split()
        return self.revs[rel]

    def text(self, rev: str, rel: str) -> list[str]:
        k = (rev, rel)
        if k not in self.old:
            out = git("show", f"{rev}:{rel}")
            self.old[k] = [norm(x) for x in out.split("\n")] if out is not None else []
        return self.old[k]

    def diff(self, rev: str, rel: str):
        k = (rev, rel)
        if k not in self.hunks:
            out = git("diff", "-U0", rev, "--", rel) or ""
            self.hunks[k] = [(int(m.group(1)), int(m.group(2) if m.group(2) is not None else 1), int(m.group(3)),
                              int(m.group(4) if m.group(4) is not None else 1)) for m in HUNK_RE.finditer(out)]
        return self.hunks[k]

    def raw_ranges(self, rev: str, rel: str):
        k = (rev, rel)
        if k not in self.rr:
            out = git("show", f"{rev}:{rel}")
            self.rr[k] = ranges_of(out.split("\n")) if out is not None else {}
        return self.rr[k]

    def by_function(self, rel: str, fn: str, line: int, now: tuple[int, int]):
        """Revisions (newest first) at which `line` lay inside `fn`, and where git puts `line` now: [(rev, mapped)]."""
        out = []
        for rev in self.revisions(rel)[:12]:
            r = self.raw_ranges(rev, rel).get(fn)
            if r and r[0] - 2 <= line <= r[1]:
                m = self.map_line(rev, rel, line)
                out.append((rev, m))
        return out

    def map_line(self, rev: str, rel: str, line: int) -> int | None:
        off = 0
        for a, b, c, d in self.diff(rev, rel):
            if b == 0:
                if line <= a:
                    break
            else:
                if line < a:
                    break
                if line <= a + b - 1:
                    return None
            off += d - b
        return line + off

    def explained(self, rev: str, rel: str, witnesses) -> int:
        """How many witnesses (old line, fragment, line now) the revision explains: the fragment is on the old line and git maps
        the old line to the line now, exactly."""
        t = self.text(rev, rel)
        if not t:
            return 0
        return sum(1 for n, f, nn in witnesses if 1 <= n <= len(t) and f in t[n - 1] and self.map_line(rev, rel, n) == nn)

    def find_rev(self, rel: str, witnesses: list[tuple[int, str, int]], need: int | None = None):
        """Newest revision of the file that explains every witness (`need` of them when given: the best revision of a whole file's
        witnesses): the revision the proof was written against."""
        best, best_n = None, 0
        for rev in self.revisions(rel):
            n = self.explained(rev, rel, witnesses)
            if n > best_n:
                best, best_n = rev, n
        want = len(witnesses) if need is None else need
        return best if best_n >= want and best_n > 0 else None

    def line_at(self, rev: str, rel: str, n: int) -> str:
        t = self.text(rev, rel)
        return t[n - 1] if 1 <= n <= len(t) else ""


TRIVIAL_RE = re.compile(r"^(?:|/\*\s*fzgx:(?:begin|end)[^*]*\*/)$")
BRACE_RE = re.compile(r"^[{}\s;]*(?:else\s*\{)?$")


def trivial(t: str) -> bool:
    return bool(TRIVIAL_RE.match(norm(t)))


def witnesses_of(cites, verdicts):
    """(path -> [(old line, anchor fragment, line now)]) of the citations an anchor placed exactly."""
    out: dict[Path, list[tuple[int, str, int]]] = defaultdict(list)
    for c, (st, info) in zip(cites, verdicts):
        if st == "stale" and info.get("delta") and info.get("anchor"):
            out[c.path].append((min(c.nums), info["anchor"], min(c.nums) + info["delta"]))
    return out


def content_agrees(reason: str, c: Cite, line: str) -> bool:
    """The line a citation lands on shares an identifier (5+ characters) with the proof: `boost = 1;` shares none with `hands
    &obj->prev_pos to lbl_8006D5A4 (phys.c:2877-2878)`, so a number moved onto it proves only that the line moved."""
    a = {t for t in IDENT_RE.findall(FILE_RE.sub(" ", reason)) if len(t) >= 5}
    b = {t for t in IDENT_RE.findall(line) if len(t) >= 5}
    return bool(a & b)


def check_citations(reason: str, key_file: str, tree: Tree, hist: Hist | None = None, gR: dict | None = None, pre=None,
                    intro: str | None = None):
    """-> list of hits (dict) for the stale citations of ONE reason text, plus the proposed new reason (or None).
    `gR`: path -> (rel, rev), the revision that explains most of the anchored citations of a whole file (`a1h`)."""
    cites, verdicts = pre if pre is not None else (lambda cs: (cs, [judge(c, tree) for c in cs]))(parse_cites(reason, key_file, tree))
    # per-file delta map of this reason: (old first line, delta) of every anchor-verified citation
    pts: dict[Path, list[tuple[int, int]]] = defaultdict(list)
    held: dict[Path, list[list[int]]] = defaultdict(list)
    for c, (st, info) in zip(cites, verdicts):
        if st == "ok" and info.get("anchor_held") and info.get("usable"):
            pts[c.path].append((min(c.nums), 0))
            held[c.path].append(c.nums)
        elif st == "stale" and info.get("delta"):
            pts[c.path].append((min(c.nums), info["delta"]))
    wit = witnesses_of(cites, verdicts)
    revs: dict[Path, tuple[str, str, str]] = {}  # path -> (rel, rev, "g" local | "h" global)
    if hist is not None:
        for path in {c.path for c in cites}:
            rel = path.relative_to(ROOT).as_posix()
            r = hist.find_rev(rel, wit[path]) if wit.get(path) else None
            cand = []
            if intro and hist.text(intro, rel):
                cand.append((rel, intro, "c"))
            if r:
                cand.append((rel, r, "g"))
            if gR and path in gR:
                cand.append((gR[path][0], gR[path][1], "h"))
            if cand:
                revs[path] = cand
        # a held anchor that the revision would move: the reason is written in current coordinates, do not remap that file
        for path, cand in list(revs.items()):
            keep = [x for x in cand if not any(hist.map_line(x[1], x[0], n) != n for nums in held.get(path, []) for n in nums)]
            if keep:
                revs[path] = keep
            else:
                del revs[path]
    hits = []
    edits: dict[int, tuple[list[int], str]] = {}  # cite index -> (new number per span, kind)
    for idx, (c, (st, info)) in enumerate(zip(cites, verdicts)):
        rel = c.path.relative_to(ROOT).as_posix()
        cite_txt = f"{c.file_ref}:{'-'.join(map(str, c.nums[:2])) if len(c.nums) > 1 else c.nums[0]}"
        if st == "ok" or c.approx:
            continue
        if st == "stale":
            others = [d for o, d in pts.get(c.path, []) if o != min(c.nums)]
            if info.get("delta") and others and max(abs(info["delta"] - d) for d in others) > 25:
                # the reason's other citations of this file moved by something else: the anchor is a different statement
                info = {**info, "usable": [info["anchor"]], "delta": None}
            if info.get("delta"):
                hits.append({"kind": "a1", "conf": 5, "cite": cite_txt, "file": rel, "delta": info["delta"],
                             "old": c.nums, "new": [n + info["delta"] for n in c.nums], "anchor": info["anchor"], "fn": info["fn"],
                             "evidence": f"`{info['anchor']}` is at line {min(c.nums) + info['delta']} (cited {min(c.nums)})"})
                edits[idx] = ([n + info["delta"] for n in c.nums], "a1")
                continue
        if c.path in revs and hist is not None:
            done = False
            for r_rel, rev, how in revs[c.path]:
                mapped = [hist.map_line(rev, r_rel, n) for n in c.nums]
                old_txt = [hist.line_at(rev, r_rel, n) for n in c.nums]
                if how == "c":
                    # the proof was written against the tree of that commit: its anchor must still be on the old line there
                    frs = anchors_of(c, tree)[0]
                    if any(not any(f in hist.line_at(rev, r_rel, c.nums[0] + d) for d in (-1, 0, 1)) for f, _ in frs):
                        continue
                    if BRACE_RE.match(norm(old_txt[0])):
                        continue                # a lone brace: the writer's tree was not this commit's
                    old_txt = old_txt[:1]
                if any(m is None for m in mapped) or any(trivial(t) for t in old_txt):
                    continue
                if len(c.nums) >= 2 and "-" in reason[c.spans[0][1]:c.spans[1][0]] and mapped[1] - mapped[0] != c.nums[1] - c.nums[0]:
                    continue                    # a change inside the range: its end no longer follows its start
                if mapped == c.nums and how == "c":
                    continue                    # unmoved since the commit that introduced the proof: written in this round, anchors decide
                if how != "c":
                    now = norm(tree.lines(c.path)[c.nums[0] - 1]) if 1 <= c.nums[0] <= len(tree.lines(c.path)) else ""
                    if mapped == c.nums or now == norm(old_txt[0]):
                        done = True             # the line is what the proof saw: nothing moved
                        break
                if mapped != c.nums:
                    new_line = tree.lines(c.path)[mapped[0] - 1] if 1 <= mapped[0] <= len(tree.lines(c.path)) else ""
                    weak = not (content_agrees(reason, c, new_line)
                                or any(f in norm(new_line) for f, _ in anchors_of(c, tree)[0]))
                    hits.append({"kind": {"c": "a1c", "g": "a1g", "h": "a1h"}[how], "conf": {"c": 5, "g": 4, "h": 3}[how], "cite": cite_txt, "weak": weak,
                                 "file": rel, "delta": mapped[0] - c.nums[0], "rev": rev, "old": c.nums, "new": mapped,
                                 "evidence": f"cited against {rev}{' (best revision of the file anchored citations)' if how == 'h' else ' (the commit that introduced this proof)' if how == 'c' else ''}; "
                                             f"git maps it to {', '.join(map(str, mapped))} in the working tree; line then: `{norm(old_txt[0])[:60]}`"
                                             + (" [weak: the new line shares no identifier with the sentence]" if weak else "")})
                    edits[idx] = (mapped, {"c": "a1c", "g": "a1g", "h": "a1h"}[how] + ("!" if weak else ""))
                done = True
                break
            if done:
                continue
        if st == "stale":
            ev = []
            if info["usable"]:
                ev.append("anchor " + ", ".join(f"`{x}`" for x in info["usable"]) + " is elsewhere (not unique within +-%d)" % MAX_DELTA)
            if info["fn"]:
                ev.append("%s spans %d-%d" % (info["fn"], *info["fn_range"]))
            kind = "a2" if info["usable"] else "a3"
            if kind == "a3" and hist is not None and info["fn"] and len(c.nums) == 1:
                cand = [(r, m) for r, m in hist.by_function(rel, info["fn"], c.nums[0], info["fn_range"]) if m is not None]
                inside = {m for _, m in cand if info["fn_range"][0] <= m <= info["fn_range"][1]}
                if len(inside) == 1:
                    ev.append(f"git: it lay inside {info['fn']} at {cand[0][0]} and maps to {next(iter(inside))} now")
                    kind = "a1f"
            hits.append({"kind": kind, "conf": 1 if info["usable"] else 0, "cite": cite_txt, "file": rel, "delta": None,
                         "evidence": "; ".join(ev)})
        elif st == "none":
            lines = tree.lines(c.path)
            if not c.bare and len(c.nums) == 1 and 1 <= c.nums[0] <= len(lines) and trivial(lines[c.nums[0] - 1]):
                hits.append({"kind": "a4", "conf": 1, "cite": cite_txt, "file": rel, "delta": None,
                             "evidence": f"line {c.nums[0]} is blank or a marker/brace line: the citation points at nothing"})
                continue
            ps = sorted(pts.get(c.path, []))
            if len(ps) >= 2 and min(c.nums) >= 3:
                olds = [p[0] for p in ps]
                i = bisect.bisect_right(olds, min(c.nums))
                below = ps[i - 1][1] if i > 0 else None
                above = ps[i][1] if i < len(ps) else None
                if below is not None and above is not None and below == above and below != 0:
                    hits.append({"kind": "a1i", "conf": 2, "cite": cite_txt, "file": rel, "delta": below,
                                 "old": c.nums, "new": [n + below for n in c.nums],
                                 "evidence": f"no anchor of its own; the anchored citations of {c.file_ref} around it moved by {below:+d}"})
                    edits[idx] = ([n + below for n in c.nums], "a1i")
    # the proposed text per trust level: a1 (an anchor placed it) < a1g < a1c (git map from the commit that introduced the proof)
    # < a1i, a1h (inferred from other citations)
    # a `!` (weak: the new line shares no identifier with the words around the citation) is never proposed
    levels = {"a1": ("a1",), "a1g": ("a1", "a1g"), "a1c": ("a1", "a1g", "a1c"), "a1h": ("a1", "a1g", "a1c", "a1i", "a1h")}
    new = {}
    for lvl, kinds_ok in levels.items():
        flat = []
        for idx, (nn, kd) in edits.items():
            if kd in kinds_ok:
                flat += [(a, b, v) for (a, b), v in zip(cites[idx].spans, nn)]
        if flat:
            txt = reason
            for a, b, v in sorted(flat, reverse=True):
                txt = txt[:a] + str(v) + txt[b:]
            if re.sub(r"\d+", "#", txt) != re.sub(r"\d+", "#", reason):
                raise AssertionError("refresh changed more than numbers")
            new[lvl] = txt
    return hits, new


FRAG_RE = re.compile(r"(?:_pal\w*?|_jp\w*?)?(?:_r\d+|_regional)(?:\.c)$|_pal\d+\w*\.c$")


def usa_twin(key_file: str, tree: Tree) -> str | None:
    """Basename of the USA file a PAL/JP fragment key stands for (`Pad_r2.c` -> `Pad.c`, `memcard_pal56w_regional.c` -> `memcard.c`)."""
    base = key_file.rsplit("/", 1)[-1]
    if not FRAG_RE.search(base):
        return None
    stem = re.sub(r"(?:_pal\w*?|_jp\w*?)?(?:_r\d+|_regional)\.c$|_pal\d+\w*\.c$", "", base)
    t = stem + ".c"
    return t if t in tree.by_base and t != base else None


def check_twin_cites(reason: str, key_file: str, tree: Tree):
    """e: a proof for a PAL/JP fragment key that cites only the USA twin's lines (`Pad.c:113` for `Pad_r2.c`), never the fragment's own."""
    twin = usa_twin(key_file, tree)
    if not twin:
        return []
    own = key_file.rsplit("/", 1)[-1]
    cites = parse_cites(reason, key_file, tree)
    twin_c = [c for c in cites if c.path.name == twin]
    own_c = [c for c in cites if c.path.name == own]
    if twin_c and not own_c and not re.search(r"\b(?:USA twin|twin)\b", reason[max(0, twin_c[0].pos - 80):twin_c[0].pos]):
        c = twin_c[0]
        return [{"kind": "e", "conf": 1, "cite": f"{c.file_ref}:{c.nums[0]}",
                 "evidence": f"the key is the fragment {own}; the proof cites {twin} only (the fragment's own lines differ) and never {own}"}]
    return []


ONLY_RE = re.compile(r"\b(fn_\d+_[0-9A-Fa-f]+(?:_\w+)?|fn_8[0-9A-Fa-f]{7})(?:'s)?\s+(?:is |are )?(?:has )?(?:only (?:one )?callers?|(?:is |are )?(?:called )?only (?:called )?(?:from|by))"
                     r"|\bonly (?:callers?|calls?) (?:of|to) `?(fn_\d+_[0-9A-Fa-f]+(?:_\w+)?|fn_8[0-9A-Fa-f]{7})")


def callers_of(tree: Tree, name: str) -> dict[str, list[str]]:
    """enclosing function -> ['file:line', ..] of every call `name(` in src/ and include/ (not the definition, not a prototype)."""
    out: dict[str, list[str]] = defaultdict(list)
    rx = re.compile(r"(?<![\w.>])" + re.escape(name) + r"\s*\(")
    for ps in tree.by_base.values():
        for pth in ps:
            lines = tree.lines(pth)
            hit = [i for i, ln in enumerate(lines) if name in ln and rx.search(ln)]
            if not hit:
                continue
            rng = sorted((a, b, n) for n, (a, b) in tree.ranges(pth).items())
            for i in hit:
                ln = lines[i]
                if ln.startswith(("extern", "void ", "s32 ", "u32 ", "s16 ", "BOOL ", "f32 ")) and ln.rstrip().endswith(";"):
                    continue            # a prototype
                enc = next((n for a, b, n in rng if a <= i + 1 <= b), "?")
                if enc == name:
                    continue            # its own definition line / recursion
                out[enc].append(f"{pth.name}:{i + 1}")
    return out


def check_only_callers(reason: str, tree: Tree):
    """g: `the only caller is X` / `nothing else calls` re-grepped: callers of the function the sentence is about that the proof does not name."""
    hits = []
    nums = {(c.path.name, n) for c in parse_cites(reason, "", tree) for n in c.nums}
    for m in ONLY_RE.finditer(reason):
        callee = m.group(1) or m.group(2)
        if callee not in tree.idents():
            continue
        callers = callers_of(tree, callee)
        callers = {k: v for k, v in callers.items() if not re.search(r"regional", v[0])}
        def named(k, v):
            if re.search(r"(?<![\w])" + re.escape(k) + r"(?![\w])", reason):
                return True
            # `game.c 3415` / `game.c:3415`: a call site the proof gives by file and line (within 20 lines)
            for site in v:
                f, n = site.rsplit(":", 1)
                if any(f == pf and abs(int(n) - pn) <= 20 for pf, pn in nums) or re.search(re.escape(f) + r"[: ]+~?\d+", reason):
                    return True
            return False
        extra = {k: v for k, v in callers.items() if k != "?" and not named(k, v)}
        if callers and extra:
            hits.append({"kind": "g", "conf": 2, "callee": callee,
                         "evidence": f"`{m.group(0)[:60]}`: the tree also calls {callee} from "
                                     + ", ".join(f"{k} ({v[0]})" for k, v in list(extra.items())[:4])})
    return hits


ABSENT_RE = re.compile(r"\b(?:lacks?|does not (?:have|carry|contain|define)|do not (?:have|carry|contain)|not carried|never defines?)\b[^`.;]{0,40}`([^`\n]+)`")


def check_absent(reason: str, key_file: str, tree: Tree):
    """h: `the copy lacks X` / `not carried` where X is in the key's file (or the file the claim names)."""
    hits = []
    kp = tree.resolve(key_file.rsplit("/", 1)[-1], key_file) if key_file else None
    if kp is None:
        return hits
    text = "\n".join(tree.lines(kp))
    for m in ABSENT_RE.finditer(reason):
        ids = [t for t in IDENT_RE.findall(m.group(1)) if len(t) >= 8 and ("_" in t or t.startswith("fzgx")) and not t.startswith("__")]
        if not ids:
            continue
        ident = ids[0]
        if re.search(r"\bfix(?:ed|es)\b|\bnow\b", reason[m.start():m.end() + 90]):
            continue                            # the claim describes the state before a fix the sentence then names
        n = len(re.findall(r"(?<![\w])" + re.escape(ident) + r"(?![\w])", text))
        if n:
            hits.append({"kind": "h", "conf": 1, "evidence": f"`{m.group(0)[:70]}`: {ident} occurs {n} time(s) in {kp.relative_to(ROOT).as_posix()}"})
    return hits


def check_names(reason: str, key: str, tree: Tree):
    ids = tree.idents()
    miss = []
    seen = set()
    for m in list(FN_RE.finditer(reason)) + [x for x in CALL_RE.finditer(reason)]:
        t = m.group(1) if m.re is CALL_RE else m.group(0)
        if t in seen or len(t) < 5 or t.endswith("_"):
            continue
        seen.add(t)
        if m.re is CALL_RE and not (t.startswith(("fn_", "lbl_")) or "_" in t and len(t) >= 8):
            continue
        if t in ids or t in key:
            continue
        # a prefix of a longer name (`fn_1_17098` of `fn_1_17098_x`) or a family wildcard (`fn_1_1DCD8_*`)
        if reason[m.end():m.end() + 1] == "*" or any(i.startswith(t) for i in ()):
            continue
        miss.append(t)
    for m in FILE_RE.finditer(reason):
        base = m.group(1).rsplit("/", 1)[-1]
        # a suffix or a glob (`*_regional.c`, `{_r1,_r2}.c`, `54k_regional.c`, `GXAttr_pal36_rN.c`), not a file name
        if not re.match(r"[A-Za-z][A-Za-z0-9_]*[A-Za-z0-9]\.[ch]$", base) or re.match(r"pal\d|pal_", base) or "rN" in base \
                or reason[max(0, m.start() - 1):m.start()] in ("*", "{", "<", "[", ",") or "__fn_" in base \
                or re.match(r"(?:src/)?(?:platform|launcher)/", m.group(1)) or re.search(r"platform/\S*$", reason[max(0, m.start() - 40):m.start()]) \
                or HISTORY_RE.search(reason[m.end():m.end() + 70]) \
                or re.search(r"\bport\b", reason[max(0, m.start() - 150):m.end() + 80]):
            continue
        if base not in tree.by_base and not (ROOT / m.group(1)).exists() and not list(ROOT.glob("tools/**/" + base)) \
                and not list(ROOT.glob("docs/**/" + base)):
            # `file.c` may be a generated/tool name; only src-like names matter
            if base not in seen:
                seen.add(base)
                miss.append(base)
    return miss


def names_in(reason: str):
    fns = set(FN_RE.findall(reason))
    files = {m.group(1).rsplit("/", 1)[-1] for m in FILE_RE.finditer(reason)}
    return fns, files


def twin_base(base: str) -> str:
    return re.sub(r"_(?:pal\w*?|jp\w*?)?_?regional(?=\.c)", "", base).replace("_regional", "")


def check_pasted(reason: str, keys: list[str], allow: list[dict]):
    if len(keys) < 3:
        return []
    for a in allow:
        if reason.lower().startswith(a["prefix"].lower()):
            return []
    fns, files = names_in(reason)
    if not fns and not files:
        return []
    out = []
    for k in keys:
        _, _, kf, kfn = key_parts(k)
        kb = kf.rsplit("/", 1)[-1]
        tb = twin_base(kb)
        stem = tb[:-2] if tb.endswith((".c", ".h")) else tb
        if kfn and re.search(r"(?<![\w])" + re.escape(kfn) + r"(?![\w])", reason):
            continue
        # an identifier of the key's own message (the variable, the object, the record the row names) is named too
        msg = k.split("|", 4)[4] if k.count("|") >= 4 else ""
        if any(len(t) >= 6 and ("_" in t or t[0].isupper()) and re.search(r"(?<![\w])" + re.escape(t) + r"(?![\w])", reason)
               for t in set(IDENT_RE.findall(msg))):
            continue
        if kfn and fns and any(kfn.startswith(f) or f.startswith(kfn) for f in fns):
            continue
        if kb in files or tb in files or any(x == kb or x == tb for x in files):
            continue
        if stem and re.search(r"(?<![\w])" + re.escape(stem) + r"(?![\w])", reason):
            continue
        out.append(k)
    return out


def body_text(tree: Tree, path: Path, fn: str) -> str | None:
    r = tree.ranges(path).get(fn)
    if not r:
        return None
    return "\n".join(tree.lines(path)[r[0] - 1:r[1]])


def check_guards(reason: str, key: str, tree: Tree):
    _, _, kf, kfn = key_parts(key)
    hits = []
    for m in GUARD_RE.finditer(reason):
        frag = m.group(1) or m.group(2)
        pieces = [norm(p).strip(" ,;") for p in re.split(r"\.{2,}|…", frag)]
        pieces = [p for p in pieces if len(p) >= 5 and re.search(r"[=!<>()&|]|NULL|return|\bif\b", p)]
        if not pieces or re.search(r"\bX\b", frag):
            continue
        # which function and which file: the nearest function name before the phrase that some candidate file defines; the cited
        # file after the phrase (`(file.c:N)` within 60 chars) else the key's file
        near = reason[max(0, m.start() - 160):m.start()]
        cand_files = []
        mm = FILE_RE.search(reason, m.end(), m.end() + 70)
        if mm:
            p = tree.resolve(mm.group(1), kf)
            if p:
                cand_files.append(p)
        kp = tree.resolve(kf.rsplit("/", 1)[-1], kf) if kf else None
        if kp and kp not in cand_files:
            cand_files.append(kp)
        if CALLER_RE.search(reason[m.end():m.end() + 60]):
            continue                            # the guard is at a call site, not inside the function
        named = [x.group(0) for x in FN_RE.finditer(near[-100:])][::-1]
        names = named or ([kfn] if kfn else [])
        found_body = None
        for nme in names[:1]:
            for p in cand_files:
                bt = body_text(tree, p, nme)
                if bt is not None:
                    found_body = (p, nme, bt)
                    break
        if not found_body:
            continue
        p, nme, b = found_body
        nb = squeeze(b)
        if not any(squeeze(x) in nb for x in pieces):
            hits.append({"kind": "d", "conf": 2, "evidence": f"`{frag}` is not in {nme} ({p.relative_to(ROOT).as_posix()})", "guard": frag, "fn": nme})
    return hits


def introduced(baseline_path: Path, keys: dict, depth: int = 14) -> dict[str, str]:
    """reason text -> the OLDEST commit of the baseline's last `depth` that already carries it (continuously up to HEAD); a reason
    present in all of them (older than the window) or absent from HEAD's baseline gets none."""
    rel = baseline_path.resolve().relative_to(ROOT).as_posix() if baseline_path.resolve().is_relative_to(ROOT) else None
    if rel is None:
        return {}
    revs = (git("log", "--format=%h", "-n", str(depth), "--", rel) or "").split()
    cur = {v["reason"] for v in keys.values()}
    intro: dict[str, str] = {}
    alive = set(cur)
    for i, rev in enumerate(revs):
        txt = git("show", f"{rev}:{rel}")
        if txt is None:
            break
        try:
            had = {v.get("reason") for v in json.loads(txt)["keys"].values()}
        except (ValueError, KeyError):
            break
        if i == len(revs) - 1:
            # the oldest commit of the window: whatever it still carries is older than the window
            alive &= had
            for r in alive:
                intro.pop(r, None)
            break
        for r in alive & had:
            intro[r] = rev                      # still there at this commit: the introduction is this one or older
        alive &= had
        if not alive:
            break
    return intro


def load_old(rev: str) -> dict:
    out = subprocess.run(["git", "show", f"{rev}:state/portable/audit_baseline.json"], cwd=ROOT, capture_output=True, text=True)
    if out.returncode != 0:
        sys.exit(f"reasoncheck: git show {rev}: {out.stderr.strip()}")
    return json.loads(out.stdout)["keys"]


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[1], formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--baseline", default=str(BASELINE))
    ap.add_argument("--tool", help="only keys whose first field is one of these (comma list)")
    ap.add_argument("--kind", default="a,b,c,d,e,g,h", help="kinds to run: a (stale citation), b (name not in tree), c (pasted), d (guard), e (twin citation), g (only caller), h (absence claim)")
    ap.add_argument("--only-new-since", metavar="REV", help="only keys whose reason is new or changed against REV's baseline")
    ap.add_argument("--json", metavar="OUT")
    ap.add_argument("--top", type=int, default=40, help="rows printed per kind (0: all)")
    ap.add_argument("--refresh", metavar="OUT", help="write {key: [verdict, reason]}: the reasons whose citations the chosen trust level places")
    ap.add_argument("--refresh-level", default="a1c", choices=["a1", "a1g", "a1c", "a1h"],
                    help="a1: anchor-placed numbers only; a1g: + git map from the revision the anchors fix; a1c (default): + git map from the commit "
                         "that introduced the proof; a1h: + numbers inferred from other citations of the file")
    args = ap.parse_args(argv)
    kinds = set(args.kind.split(","))
    keys = json.loads(Path(args.baseline).read_text())["keys"]
    if args.only_new_since:
        old = load_old(args.only_new_since)
        keys = {k: v for k, v in keys.items() if k not in old or old[k].get("reason") != v.get("reason")}
    if args.tool:
        want = set(args.tool.split(","))
        keys = {k: v for k, v in keys.items() if k.split("|")[0] in want}
    allow = json.loads(ALLOW.read_text())["generic"] if ALLOW.exists() else []
    tree = Tree()
    hist = Hist()

    by_reason: dict[str, list[str]] = defaultdict(list)
    for k, v in keys.items():
        by_reason[v["reason"]].append(k)

    hits: list[dict] = []
    refresh: dict[str, list] = {}
    pre: dict[str, tuple] = {}
    gR: dict = {}
    intro = introduced(Path(args.baseline), keys) if "a" in kinds else {}
    if "a" in kinds:
        # pass 1: every citation judged once; the anchored ones place a revision per file (a1h: citations with no anchor of their own)
        gw: dict[Path, list] = defaultdict(list)
        for reason, ks in by_reason.items():
            if len(reason) < 20:
                continue
            cs = parse_cites(reason, key_parts(ks[0])[2], tree)
            vs = [judge(c, tree) for c in cs]
            pre[reason] = (cs, vs)
            for path, w in witnesses_of(cs, vs).items():
                gw[path] += w
        for path, w in gw.items():
            rel = path.relative_to(ROOT).as_posix()
            w = sorted(set(w))
            best, best_n = None, 0
            for rev in hist.revisions(rel):
                n = hist.explained(rev, rel, w)
                if n > best_n:
                    best, best_n = rev, n
            if best and best_n >= 2 and best_n * 2 >= len(w):
                gR[path] = (rel, best)
    for reason, ks in by_reason.items():
        if len(reason) < 20 or reason.startswith("informational row of the tool itself"):
            continue
        k0 = ks[0]
        kf = key_parts(k0)[2]
        if "a" in kinds:
            # the cited file depends on the key's directory only for basenames, so one evaluation serves the keys of the
            # same directory; keys of different directories are rare for one reason text and use the first key's
            ch, new = check_citations(reason, kf, tree, hist, gR, pre.get(reason), intro.get(reason))
            for h in ch:
                hits.append({**h, "keys": ks, "reason": reason, "new_reason": new.get("a1h")})
            txt = new.get(args.refresh_level)
            if txt and txt != reason:
                for k in ks:
                    verdict = keys[k]["verdict"]
                    if verdict in ("harmless", "known", "info", "unproven"):
                        refresh[k] = [verdict, txt]
        if "b" in kinds:
            miss = check_names(reason, k0, tree)
            if miss:
                hits.append({"kind": "b", "conf": 1, "keys": ks, "reason": reason,
                             "evidence": "not in the tree: " + ", ".join(miss[:6]), "names": miss})
        if "c" in kinds:
            bad = check_pasted(reason, ks, allow)
            if bad:
                fns, files = names_in(reason)
                hits.append({"kind": "c", "conf": 1, "keys": bad, "reason": reason, "n_shared": len(ks),
                             "evidence": "names " + ", ".join(sorted(fns | files)[:5]) + f" but not its own ({len(bad)} of {len(ks)} keys)"})
        if "e" in kinds:
            for h in check_twin_cites(reason, kf, tree):
                hits.append({**h, "keys": ks, "reason": reason})
        if "h" in kinds:
            for h in check_absent(reason, kf, tree):
                hits.append({**h, "keys": ks, "reason": reason})
        if "g" in kinds:
            for h in check_only_callers(reason, tree):
                hits.append({**h, "keys": ks, "reason": reason})
        if "d" in kinds:
            for h in check_guards(reason, k0, tree):
                hits.append({**h, "keys": ks, "reason": reason})

    order = {"a1": 0, "a1c": 0, "a1g": 1, "a1h": 2, "a1i": 3, "a1f": 4, "a4": 5, "a2": 6, "a3": 7, "b": 8, "c": 9, "d": 10, "e": 11, "g": 12, "h": 13}
    hits.sort(key=lambda h: (order.get(h["kind"], 9), -h.get("conf", 0), -len(h["keys"])))
    summary = Counter()
    for h in hits:
        summary[h["kind"]] += 1
    nkeys = Counter()
    for h in hits:
        nkeys[h["kind"]] += len(h["keys"])
    print(f"reasoncheck: {len(keys)} keys, {len(by_reason)} distinct reasons")
    for kd in sorted(summary, key=lambda x: order.get(x, 9)):
        print(f"  {kd:4} {summary[kd]:5} hit(s) over {nkeys[kd]} key(s)")
    shown = Counter()
    for h in hits:
        shown[h["kind"]] += 1
        if args.top and shown[h["kind"]] > args.top:
            continue
        k = h["keys"][0]
        cite = h.get("cite", "")
        print(f"[{h['kind']}] {len(h['keys'])} key(s) e.g. {k[:120]}\n      {cite} {h['evidence']}")
    if args.json:
        Path(args.json).write_text(json.dumps({"summary": dict(summary), "hits": hits}, indent=1))
    if args.refresh:
        Path(args.refresh).write_text(json.dumps(refresh, indent=1, ensure_ascii=False))
        print(f"reasoncheck: {len(refresh)} refresh proposal(s) written to {args.refresh}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
