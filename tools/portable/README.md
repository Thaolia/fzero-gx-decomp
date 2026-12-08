# tools/portable: audits and checks of the portable-types branch

Every script has a docstring with its options (`python3 tools/portable/<tool>.py --help`); run them from the repository root, at
`nice -n 15`. `docs/PORTABLE_BUG_CLASSES.md` says which audit catches which class of bug and which bugs nothing catches.

| Tool | What it is for |
|---|---|
| `mkworkcopy.sh DIR` | the private work copy the measuring tools run in (git clone of HEAD, links to the compilers and `orig`, a copy of `build/GFZE01`, its `objdiff.json` and the MWCC baseline; about 450 MB, 20 s); `rel_hoist_check.py` refuses a tree without its `.fzgx/workcopy` marker |
| `unitcheck.py`, `regcheck.py`, `mwcc_objs.py`, `gate.py` | the MWCC bytes (must never change), the PAL/JP fragments, the pre-commit gate |
| `gccone.sh`, `gccall.sh`, `gccsweep.py`, `linkcheck.py`, `portcheck.py` | the port's GCC, its warnings, the host link, one command for a change |
| `*_audit.py` | one audit per bug class (see the catalogue); each prints its rows and takes `--json OUT` |
| `auditall.py` | runs every audit, keys the rows (`tool\|class\|file\|function\|message`) and compares them with `state/portable/audit_baseline.json` |
| `triagecheck.py` | static check of every `*_triage.json`: an entry whose file or function is gone, a regex alternative that names no identifier |
| `twin_audit.py --check-triage` | the twin triage file against the rows of the run (dead entry, dead alternative, broad entry) |
| `cbslot_audit.py` | a callback that writes a slot narrower than the one its reader reads (M-131, class 43): `S-direct`, `S-indirect`, `S-wide`, `W-narrow`; `cbslot_scan.py` is its libclang pass, `cbslot_triage.json` its verdicts (`[{file, fn?, check?, callee?, why}]`) |
| `lp64_audit.py`, `ppcoffset_fix.py`, `ptr*.py`, `scaffold_alias.py` | the LP64 audit and the codemods that apply what it finds |

## Triage workflow

1. `python3 tools/portable/auditall.py --check` : a NEW row of severity med or higher is a finding to fix or to triage.
2. `auditall.py --list-untriaged [--only TOOL] [--match RE] [--json OUT]` : every current row that no verdict covers (all severities;
   the key, then tool, class, file:line, function and the full message). Read each one (code, retail assembly, what callers pass).
3. A false positive or an accepted row gets a verdict with its proof: `auditall.py --triage-untriaged "reason" --verdict harmless
   [--match RE] [--dry-run]` writes exactly the rows listed in step 2 into the baseline (one key per line, nothing else touched);
   `--write-baseline` re-seeds and drops fixed keys, so it stays for the integrator.
4. The audits that keep their own triage file (`*_triage.json`, selected by `--triage FILE`) also need `triagecheck.py` to stay at 0
   dead entries after a TU is cut or hoisted: an entry names a file and a function, and the function moved.
