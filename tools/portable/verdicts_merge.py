#!/usr/bin/env python3
"""Merge the verdict files of several agents into ONE override file for `auditall.py --write-baseline --override-file` (r840).

  python3 tools/portable/verdicts_merge.py --audit AUDIT.json [--baseline state/portable/audit_baseline.json] [--out OVERRIDE.json]
                                           [--min-proof 20] [--min-words 3] [--allow-downgrade | --allow-downgrade-file NAME]
                                           [--keep-unknown] [--strict-keys] [-v] F1.json F2.json ...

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
"""
import argparse
import json
import sys
from collections import Counter, OrderedDict
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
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


def main():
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
    ap.add_argument("-v", "--verbose", action="store_true", help="list every unknown key, duplicate and downgrade")
    a = ap.parse_args()

    try:
        audit = json.loads(Path(a.audit).read_text(encoding="utf-8"))
        findings = audit["findings"]
    except (OSError, ValueError, KeyError) as e:
        print(f"verdicts_merge: cannot read the audit {a.audit}: {e}", file=sys.stderr)
        return 2
    base = {}
    if a.baseline:
        try:
            base = json.loads(Path(a.baseline).read_text(encoding="utf-8"))["keys"]
        except (OSError, ValueError, KeyError) as e:
            print(f"verdicts_merge: cannot read the baseline {a.baseline}: {e}", file=sys.stderr)
            return 2
    canon = canon_func()
    by_canon = {}
    for k in findings:
        by_canon.setdefault(canon(k), k)

    problems = []                                            # refusals
    merged = OrderedDict()                                   # audit key -> (verdict, proof, file)
    per = OrderedDict()                                      # file -> Counter
    unknown = OrderedDict()                                  # file -> [keys]
    repeated, downgrades, same_verdict_diff_proof = [], [], []
    allow_files = set(a.allow_downgrade_file)

    for path in a.files:
        name = Path(path).name
        c = per.setdefault(name, Counter())
        try:
            pairs, dup = load_object(path)
        except (OSError, ValueError) as e:
            print(f"verdicts_merge: {path}: {e}", file=sys.stderr)
            return 2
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
    print(f"audit {a.audit}: {len(findings)} rows" + (f", baseline {len(base)} keys" if base else ", no baseline"))
    for name, c in per.items():
        extra = "  ".join(f"{k}={c[k]}" for k in VERDICTS if c[k])
        extra2 = "  ".join(f"{k}={c[k]}" for k in ("new in baseline", "changes baseline", "same as baseline", "unknown") if c[k])
        print(f"  {name}: {c['keys']} key(s)  {extra}" + (f"  [{extra2}]" if extra2 else ""))
    tot = Counter(v[0] for v in merged.values())
    print(f"merged: {len(merged)} key(s)  " + "  ".join(f"{v}={tot[v]}" for v in VERDICTS if tot[v]))
    nunk = sum(len(v) for v in unknown.values())
    if nunk:
        verb = "kept (--keep-unknown)" if a.keep_unknown else "dropped"
        print(f"{nunk} key(s) are not rows of the audit (the row is fixed or its key changed), {verb}:")
        for name, ks in unknown.items():
            print(f"  {name}: {len(ks)}")
            for k in (ks if a.verbose else ks[:3]):
                print(f"    {k[:200]}")
            if not a.verbose and len(ks) > 3:
                print("    ... (-v lists all)")
    if repeated:
        print(f"{len(repeated)} key(s) in several files with the same verdict ({len(same_verdict_diff_proof)} with another proof: the longer is kept)")
        if a.verbose:
            for k, f1, f2 in repeated:
                print(f"    {f1} + {f2}: {k[:200]}")
    if downgrades:
        print(f"{len(downgrades)} downgrade(s) to unproven:")
        for name, k, old in downgrades if a.verbose else downgrades[:10]:
            print(f"    {name}: {old} -> unproven: {k[:200]}")
    left = [r for r in audit.get("untriaged", []) if r["key"] not in merged]
    tr = len(audit.get("untriaged", []))
    if tr:
        print(f"audit rows listed untriaged: {tr}, covered by these files: {tr - len(left)}, still open: {len(left)}")
        cnt = Counter((r.get("tool"), r.get("cls")) for r in left)
        for (t, cl), n in cnt.most_common(8):
            print(f"    {t} {cl}: {n}")
    if problems:
        print(f"\nREFUSED: {len(problems)} problem(s), nothing written:")
        for p in problems[:60]:
            print(f"  {p}")
        if len(problems) > 60:
            print(f"  ... {len(problems) - 60} more")
        return 1
    if a.out:
        out = OrderedDict((k, [v[0], v[1]]) for k, v in sorted(merged.items()))
        Path(a.out).write_text(json.dumps(out, ensure_ascii=False, indent=0) + "\n", encoding="utf-8")
        print(f"written {a.out}: {len(out)} key(s)")
    else:
        print("dry run (no --out): nothing written")
    return 0


if __name__ == "__main__":
    sys.exit(main())
