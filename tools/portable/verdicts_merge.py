#!/usr/bin/env python3
"""Merge the verdict files of several agents into ONE override file for `auditall.py --write-baseline --override-file` (r840).

  python3 tools/portable/verdicts_merge.py --audit AUDIT.json [--baseline state/portable/audit_baseline.json] [--out OVERRIDE.json]
                                           [--min-proof 20] [--min-words 3] [--allow-downgrade | --allow-downgrade-file NAME]
                                           [--keep-unknown] [--strict-keys] [-v] [--mirror-twins [--mirror-out MIRROR.json]] F1.json F2.json ...

AUDIT.json is an `auditall.py --json` output (its `findings` dict: the rows of this run, keyed as the baseline is). Each verdict file is
`{key: [verdict, proof]}`, the format the agents write. Nothing is written when a check fails (exit 1, every problem is printed first):

  * a file that is not valid JSON, not an object, a key twice in one file, a value that is not `[verdict, proof]` of two strings;
  * a verdict outside {harmless, known, info, unproven};
  * a proof shorter than `--min-proof` characters (default 20) or of fewer than `--min-words` words (default 3): "ok", "not a defect",
    the verdict word again are what the baseline exists to prevent;
  * two files giving a different verdict to one key (the same verdict with two proofs is allowed: the longer proof wins, and it is listed);
  * a downgrade: a key whose baseline verdict is harmless, known or info and that a file sets to `unproven`. It needs `--allow-downgrade`
    (any file) or `--allow-downgrade-file NAME` (that file, by base name; repeatable): an agent that finds a doubt in an old verdict says so
    on purpose, an accident must not do it silently. A downgrade is listed whether or not it is allowed.
  * `--strict-keys`: a key that is not a row of the audit (default: reported and dropped from the output; `--keep-unknown` keeps it, which
    is what the ad-hoc merges of r810..r830 did, `auditall.py --write-baseline` ignores such keys).

A key is looked up as written, then in the canonical spelling of auditall (`canon_key`: a key written with an older rule set still applies);
the output holds the key as the audit spells it. The report lists per file the keys, the verdicts, the unknown keys, the keys that are new in
the baseline / change its verdict / repeat it; the rows of the audit's `untriaged` list that no file covers (what is still to do); and the
total per verdict. Exit status: 0 merged, 1 refused (conflict, invalid verdict or proof, forbidden downgrade, strict unknown key), 2 usage or
an unreadable file.

`merge()` is the function `integrate.py` calls; it returns a `Merge` (the merged keys, the problems, the rows of the audit that no file covers).

--mirror-twins (r850). A PAL/JP fragment row (`*_regional.c`, `regional/*.c`) that the audit lists as untriaged, that no verdict file covers, and whose
USA twin row (same tool, class, function and message, the file of the USA block) has a verdict, is PROPOSED that verdict with the reason
`mirror of <USA key>: <USA reason>`, when ALL of these hold; every other such row is listed as `to read` with the reason it is not proposed:
  * the function definition of the regional block and the one of the USA block are textually equal: comments stripped, `#if` resolved for the
    host (twin_audit.host_view), whitespace collapsed, and the LINE-NUMBER ARGUMENT masked: an integer literal that directly follows the file-name
    argument of a call (a string literal ending `.c`/`.h`/`.cpp`, or a `(const char *)X` cast) and ends the call (`fn_1_45D0(h, n, (const char *)obj,
    0x108F)`, `OSPanic("x.c", 120, ...)`). Every other number, name and token must be equal (twincarry's token skeleton and `--loose` are looser);
  * the USA key has a verdict in the baseline, overlaid by the files of this run (never `untriaged`); with several USA files holding the block the
    ones that have the row agree and at least one has an equal body;
  * the value's seed (`<- ...`, which the key strips) is the same in both messages.
The proposals go to `--mirror-out` (a verdict file `{key: [verdict, reason]}`; without it only the report is printed) and are NEVER merged by this run:
the integrator reads them and passes the file to the next merge or to integrate.py as one more verdict file. A USA proof that names other code (a caller,
an init path) is marked `cites` in the report: the text of the copy is equal, the other code may not be.
"""
import argparse
import json
import re
import sys
from collections import Counter, OrderedDict
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path.insert(0, str(HERE))
VERDICTS = ("harmless", "known", "info", "unproven")
SOFT = ("harmless", "known", "info", "seen-before")      # baseline verdicts that `unproven` would downgrade


def canon_func():
    try:
        sys.path.insert(0, str(HERE))
        import auditall
        return auditall.canon_key
    except Exception as e:                                   # the merge still works on exact keys
        print(f"verdicts_merge: warning: auditall.canon_key unavailable ({e}); exact key match only", file=sys.stderr)
        return lambda k: k


def load_object(path):
    """The file as an ordered list of (key, value), a key twice in the file is an error."""
    pairs = []

    def hook(items):
        pairs.append(items)
        return dict(items)
    data = json.loads(Path(path).read_text(encoding="utf-8"), object_pairs_hook=hook)
    if not isinstance(data, dict):
        raise ValueError("not a JSON object {key: [verdict, proof]}")
    top = pairs[-1]                                          # the outermost object is closed last
    seen, dup = set(), []
    for k, _ in top:
        if k in seen:
            dup.append(k)
        seen.add(k)
    return top, dup


def _print(msg, err=False):
    print(msg, file=sys.stderr if err else sys.stdout)


def build_parser():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("files", nargs="+", help="verdict files {key: [verdict, proof]}")
    ap.add_argument("--audit", required=True, help="auditall.py --json output (findings)")
    ap.add_argument("--baseline", help="state/portable/audit_baseline.json (downgrade check, new/changed counts)")
    ap.add_argument("--out", help="override file to write (without it: a dry run, report only)")
    ap.add_argument("--min-proof", type=int, default=20, help="shortest accepted proof, in characters (default 20)")
    ap.add_argument("--min-words", type=int, default=3, help="fewest words of a proof (default 3: a one-word reason is refused)")
    ap.add_argument("--allow-downgrade", action="store_true", help="allow any file to set `unproven` over a harmless/known/info baseline verdict")
    ap.add_argument("--allow-downgrade-file", action="append", default=[], metavar="NAME", help="same, for the file of that base name")
    ap.add_argument("--keep-unknown", action="store_true", help="keep in the output the keys that are not rows of the audit")
    ap.add_argument("--strict-keys", action="store_true", help="refuse when a key is not a row of the audit")
    ap.add_argument("--mirror-twins", action="store_true",
                    help="propose the verdict of the USA twin row for the untriaged regional rows whose function text is equal (see above)")
    ap.add_argument("--mirror-out", metavar="FILE", help="with --mirror-twins: write the proposals here (a verdict file; never merged by this run)")
    ap.add_argument("-v", "--verbose", action="store_true", help="list every unknown key, duplicate and downgrade")
    return ap


class Merge:
    """What `merge()` found: `code` (0 merged, 1 refused, 2 unreadable), `merged` {audit key: (verdict, proof, file)}, `problems`,
    the rows of the audit that no file covers (`open_rows`), the audit's `findings` and the baseline's `base` keys."""
    code = 0
    audit = None
    findings = None
    base = None
    canon = None

    def __init__(self):
        self.merged = OrderedDict()
        self.problems = []
        self.open_rows = []
        self.unknown = OrderedDict()
        self.downgrades = []
        self.per = OrderedDict()
        self.lines = []
        self.proposals = {}
        self.to_read = []


def merge(a, say=None):
    """The merge of `main`: `a` is the parsed namespace of `build_parser()`; `say(text, err=False)` receives every report line. Returns a Merge;
    writes `a.out` only when nothing is refused."""
    R = Merge()

    def out(msg="", err=False):
        R.lines.append(msg)
        (say or _print)(msg, err)

    try:
        audit = json.loads(Path(a.audit).read_text(encoding="utf-8"))
        findings = audit["findings"]
    except (OSError, ValueError, KeyError) as e:
        out(f"verdicts_merge: cannot read the audit {a.audit}: {e}", True)
        R.code = 2
        return R
    base = {}
    if a.baseline:
        try:
            base = json.loads(Path(a.baseline).read_text(encoding="utf-8"))["keys"]
        except (OSError, ValueError, KeyError) as e:
            out(f"verdicts_merge: cannot read the baseline {a.baseline}: {e}", True)
            R.code = 2
            return R
    canon = canon_func()
    R.audit, R.findings, R.base, R.canon = audit, findings, base, canon
    by_canon = {}
    for k in findings:
        by_canon.setdefault(canon(k), k)

    problems = R.problems                                    # refusals
    merged = R.merged                                        # audit key -> (verdict, proof, file)
    per = R.per                                              # file -> Counter
    unknown = R.unknown                                      # file -> [keys]
    repeated, downgrades, same_verdict_diff_proof = [], R.downgrades, []
    allow_files = set(a.allow_downgrade_file)

    for path in a.files:
        name = Path(path).name
        c = per.setdefault(name, Counter())
        try:
            pairs, dup = load_object(path)
        except (OSError, ValueError) as e:
            out(f"verdicts_merge: {path}: {e}", True)
            R.code = 2
            return R
        for k in dup:
            problems.append(f"{name}: key written twice in the file: {k}")
        for key, val in pairs:
            if not (isinstance(val, list) and len(val) == 2 and all(isinstance(x, str) for x in val)):
                problems.append(f"{name}: value is not [verdict, proof] (two strings): {key}")
                continue
            verdict, proof = val                              # stored as written: only the checks look at the stripped proof
            bad = False
            if verdict not in VERDICTS:
                problems.append(f"{name}: verdict {verdict!r} is not one of {'/'.join(VERDICTS)}: {key}")
                bad = True
            if len(proof.strip()) < a.min_proof or len(proof.split()) < a.min_words:
                problems.append(f"{name}: proof too short ({len(proof.strip())} chars, {len(proof.split())} words; minimum "
                                f"{a.min_proof}/{a.min_words}): {proof[:60]!r} for {key}")
                bad = True
            if bad:
                continue
            real = key if key in findings else by_canon.get(canon(key))
            if real is None:
                unknown.setdefault(name, []).append(key)
                if not a.keep_unknown:
                    c["unknown"] += 1
                    continue
                real = key
            c["keys"] += 1
            c[verdict] += 1
            old = base.get(real, {}).get("verdict") if base else None
            if old is None:
                c["new in baseline"] += 1
            elif old == verdict:
                c["same as baseline"] += 1
            else:
                c["changes baseline"] += 1
            if verdict == "unproven" and old in SOFT:
                downgrades.append((name, real, old))
                if not (a.allow_downgrade or name in allow_files):
                    problems.append(f"{name}: downgrade {old} -> unproven needs --allow-downgrade (or --allow-downgrade-file {name}): {real}")
            prev = merged.get(real)
            if prev is not None:
                if prev[0] != verdict:
                    problems.append(f"CONFLICT {prev[2]} says {prev[0]}, {name} says {verdict}: {real}")
                    continue
                repeated.append((real, prev[2], name))
                if prev[1] != proof:
                    same_verdict_diff_proof.append((real, prev[2], name))
                    if len(proof) > len(prev[1]):
                        merged[real] = (verdict, proof, name)
                continue
            merged[real] = (verdict, proof, name)

    if a.strict_keys and unknown:
        for name, ks in unknown.items():
            for k in ks:
                problems.append(f"{name}: not a row of the audit: {k}")

    # report
    out(f"audit {a.audit}: {len(findings)} rows" + (f", baseline {len(base)} keys" if base else ", no baseline"))
    for name, c in per.items():
        extra = "  ".join(f"{k}={c[k]}" for k in VERDICTS if c[k])
        extra2 = "  ".join(f"{k}={c[k]}" for k in ("new in baseline", "changes baseline", "same as baseline", "unknown") if c[k])
        out(f"  {name}: {c['keys']} key(s)  {extra}" + (f"  [{extra2}]" if extra2 else ""))
    tot = Counter(v[0] for v in merged.values())
    out(f"merged: {len(merged)} key(s)  " + "  ".join(f"{v}={tot[v]}" for v in VERDICTS if tot[v]))
    nunk = sum(len(v) for v in unknown.values())
    if nunk:
        verb = "kept (--keep-unknown)" if a.keep_unknown else "dropped"
        out(f"{nunk} key(s) are not rows of the audit (the row is fixed or its key changed), {verb}:")
        for name, ks in unknown.items():
            out(f"  {name}: {len(ks)}")
            for k in (ks if a.verbose else ks[:3]):
                out(f"    {k[:200]}")
            if not a.verbose and len(ks) > 3:
                out("    ... (-v lists all)")
    if repeated:
        out(f"{len(repeated)} key(s) in several files with the same verdict ({len(same_verdict_diff_proof)} with another proof: the longer is kept)")
        if a.verbose:
            for k, f1, f2 in repeated:
                out(f"    {f1} + {f2}: {k[:200]}")
    if downgrades:
        out(f"{len(downgrades)} downgrade(s) to unproven:")
        for name, k, old in downgrades if a.verbose else downgrades[:10]:
            out(f"    {name}: {old} -> unproven: {k[:200]}")
    covered = {canon(k) for k in merged}
    left = R.open_rows = [r for r in audit.get("untriaged", []) if r["key"] not in merged and canon(r["key"]) not in covered]
    tr = len(audit.get("untriaged", []))
    if tr:
        out(f"audit rows listed untriaged: {tr}, covered by these files: {tr - len(left)}, still open: {len(left)}")
        cnt = Counter((r.get("tool"), r.get("cls")) for r in left)
        for (t, cl), n in cnt.most_common(8):
            out(f"    {t} {cl}: {n}")
    if a.mirror_twins:
        proposals, to_read, cited = mirror_twins(R, left)
        out(f"mirror-twins: {len(proposals)} proposal(s) (equal function text, USA twin row has a verdict), {len(to_read)} to read "
            f"({sum(1 for r in left if is_regional_file(r['file']))} open regional row(s))")
        for k, (v, why) in sorted(proposals.items()):
            out(f"    MIRROR {v:9} {k[:170]}" + ("   [cites other code: " + ", ".join(cited[k][:3]) + "]" if cited.get(k) else ""))
        for k, why in to_read:
            out(f"    TO READ {k[:170]}\n        {why}")
        R.proposals, R.to_read = proposals, to_read
        if a.mirror_out:
            Path(a.mirror_out).write_text(json.dumps(proposals, ensure_ascii=False, indent=0, sort_keys=True) + "\n", encoding="utf-8")
            out(f"mirror-twins: wrote {a.mirror_out} ({len(proposals)} key(s)): review it, then pass it as a verdict file (not merged by this run)")
    if problems:
        out(f"\nREFUSED: {len(problems)} problem(s), nothing written:")
        for p in problems[:60]:
            out(f"  {p}")
        if len(problems) > 60:
            out(f"  ... {len(problems) - 60} more")
        R.code = 1
        return R
    if a.out:
        res = OrderedDict((k, [v[0], v[1]]) for k, v in sorted(merged.items()))
        Path(a.out).write_text(json.dumps(res, ensure_ascii=False, indent=0) + "\n", encoding="utf-8")
        out(f"written {a.out}: {len(res)} key(s)")
    else:
        out("dry run (no --out): nothing written")
    return R


# ---------------------------------------------------------------- --mirror-twins

# a call's file-name argument followed by an integer literal that ends the call: the line number (`"x.c", 120)`, `(const char *)obj, 0x108F)`)
FILE_ARG = r'(?:"(?:[^"\\]|\\.)*\.(?:c|h|cpp)"|\(\s*const\s+char\s*\*\s*\)\s*\w+(?:\s*(?:->|\.)\s*\w+)*)'
LINE_ARG_RE = re.compile(r"(" + FILE_ARG + r")\s*,\s*(?:0[xX][0-9A-Fa-f]+|\d+)[uUlL]*(?=\s*\))")


def is_regional_file(f):
    return f.endswith("_regional.c") or "/regional/" in f


def body_text(text):
    """A function definition as the host sees it, whitespace collapsed and the line-number argument masked (see the module docstring)."""
    import twin_audit as T
    t = re.sub(r"\s+", " ", T.host_view(T.strip_comments(text))).strip()
    return LINE_ARG_RE.sub(r"\1, LINE", t)


def defs_of(tf, fn):
    """[normalised text of every definition of `fn`] in TuFile `tf`: the fzgx block of that name, else the prologue's definition."""
    import twin_audit as T
    if fn in tf.raw:
        units = [u for u in tf.block(fn).body if T.unit_name(u) == fn]
    else:
        units = list(tf.pro_defs(fn))
    return [body_text(u) for u in units]


def first_diff(x, y, ctx=50):
    n = next((i for i, (p, q) in enumerate(zip(x, y)) if p != q), min(len(x), len(y)))
    return f"...{x[max(0, n - 20):n + ctx]}  <>  ...{y[max(0, n - 20):n + ctx]}"


def mirror_twins(R, rows):
    """({regional key: [verdict, reason]}, [(key, why it is not proposed)], {key: cited code}) for the open rows of regional files."""
    import twin_audit as T
    import twincarry as TC
    canon, findings = R.canon, R.findings
    verdicts = {canon(k): {"verdict": v["verdict"], "reason": v.get("reason", "")} for k, v in R.base.items()}
    for k, (v, why, _f) in R.merged.items():
        verdicts[canon(k)] = {"verdict": v, "reason": why}
    tree = T.Tree(None)
    usa = T.usa_index(tree)                       # block name -> [TuFile of the USA files that hold it]
    plain = {}                                    # function -> [USA files without blocks that define it]
    wanted = {r["fn"] for r in rows if is_regional_file(r["file"]) and r["fn"] and r["fn"] not in usa}
    if wanted:
        for p in tree.files("src", ".c"):
            rel = tree.rel(p)
            if is_regional_file(rel):
                continue
            text = p.read_text(errors="replace")
            for fn in wanted & set(re.findall(r"[A-Za-z_]\w*", text)):
                if re.search(r"^[^\n;#]*\b%s\s*\([^;{}]*\)\s*\{" % re.escape(fn), text, re.M):
                    plain.setdefault(fn, []).append(rel)
    tfs = {}

    def tfile(path):
        if path not in tfs:
            tfs[path] = T.TuFile(path, (tree.root / path).read_text(errors="replace"))
        return tfs[path]

    proposals, to_read, cited = {}, [], {}
    for r in rows:
        f, fn, key = r["file"], r["fn"], r["key"]
        if not is_regional_file(f):
            continue
        why = None
        parts = canon(key).split("|", 4)
        if not fn:
            why = "no function in the key (data or file-level row)"
        else:
            reg = tfile(f)
            mine = defs_of(reg, fn)
            twins = list(usa.get(fn, [])) or [tfile(p) for p in plain.get(fn, [])]
            if not mine:
                why = "no definition of the function in the regional file (extern, macro or helper of another file)"
            elif len(mine) > 1:
                why = f"{len(mine)} definitions of the function in the regional file"
            elif not twins:
                why = "no USA block or function of that name"
        found = []
        if not why:
            for tf in twins:
                tk = "|".join([parts[0], parts[1], tf.path, *parts[3:]])
                e = verdicts.get(canon(tk))
                if e is not None:
                    found.append((tf, tk, e))
            if not found:
                why = "the USA twin has no row with the same key (message differs, or the row is absent there)"
        good = None
        if not why:
            kinds = {e["verdict"] for _, _, e in found}
            if "untriaged" in kinds:
                why = "the USA twin row is untriaged"
            elif len(kinds) > 1:
                why = "USA twins disagree: " + "/".join(sorted(kinds))
        if not why:
            same = [(tf, tk, e) for tf, tk, e in found if defs_of(tf, fn) == mine]
            if not same:
                why = "function text differs from the USA twin: " + first_diff(mine[0], (defs_of(found[0][0], fn) or [""])[0])
            else:
                good = same[0]
        if not why:
            tk, e = good[1], good[2]
            sd = TC.seed(r.get("msg") or "")
            if sd is not None and any(TC.seed((findings.get(canon(t)) or findings.get(t) or {}).get("msg", "")) != sd for _, t, _ in same):
                why = "the value's seed (`<- ...`) differs from the USA row's, or the USA row is not in this audit run"
        if why:
            to_read.append((key, why))
            continue
        proposals[key] = [e["verdict"], f"mirror of {tk}: {e['reason']}"]
        c = sorted(set(TC.CITE_RE.findall(e["reason"])) - set(TC.CITE_RE.findall(key)) - {fn})
        if c and not e["reason"].startswith(TC.POLICY_PREFIXES):
            cited[key] = c
    return proposals, to_read, cited


def main(argv=None):
    a = build_parser().parse_args(argv)
    return merge(a).code


if __name__ == "__main__":
    sys.exit(main())
