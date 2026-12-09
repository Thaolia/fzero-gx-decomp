# tools/portable: audits and checks of the portable-types branch

Every script has a docstring with its options (`python3 tools/portable/<tool>.py --help`); run them from the repository root, at
`nice -n 15`. `docs/PORTABLE_BUG_CLASSES.md` says which audit catches which class of bug and which bugs nothing catches.

| Tool | What it is for |
|---|---|
| `mkworkcopy.sh DIR` | the private work copy the measuring tools run in (git clone of HEAD, links to the compilers and `orig`, a copy of `build/GFZE01`, its `objdiff.json` and the MWCC baseline; about 450 MB, 20 s); `rel_hoist_check.py` refuses a tree without its `.fzgx/workcopy` marker |
| `unitcheck.py`, `regcheck.py`, `mwcc_objs.py`, `gate.py` | the MWCC bytes (must never change), the PAL/JP fragments, the pre-commit gate |
| `gccone.sh`, `gccall.sh`, `gccsweep.py`, `linkcheck.py`, `portcheck.py` | the port's GCC, its warnings, the host link, one command for a change |
| `*_audit.py` | one audit per bug class (see the catalogue); each prints its rows and takes `--json OUT` |
| `auditall.py` | runs every audit, keys the rows (`tool\|class\|file\|function\|message`) and compares them with `state/portable/audit_baseline.json`; each audit has a time limit (`--timeout SECS`, exit status 3 when one is stopped); `--wiring` checks that every `*_audit.py` is wired or excluded with a reason (r720) |
| `triagecheck.py` | static check of every `*_triage.json`: an entry whose file or function is gone, a regex alternative that names no identifier; for `tumatch_triage.json` also a TU that left tumatch's census (`tumatch.py --check-triage`, r720) |
| `twin_audit.py --check-triage` | the twin triage file against the rows of the run (dead entry, dead alternative, broad entry) |
| `cbslot_audit.py` | a callback that writes a slot narrower than the one its reader reads (M-131, class 43): `S-direct`, `S-indirect`, `S-wide`, `W-narrow`; `cbslot_scan.py` is its libclang pass, `cbslot_triage.json` its verdicts (`[{file, fn?, check?, callee?, why}]`) |
| `sibview_audit.py` | two sibling views of one object that are disjoint on retail and overlap on the host (M-144, class 44): `S-clobber`, ranks proved/likely/weak/triaged; `sibview_scan.py` is its libclang pass (the viewshift extractor plus the function-interface links), `sibview_triage.json` its verdicts (`[{file, a?, b?, member?, why}]`). In `auditall` since r710 (proved/likely rows only; about 8 min cold, the scan is cached) |
| `rawaddr_audit.py` | a GameCube address folded from a constant expression (`(u32)0x8070 << 16`) and used as a pointer (M-146, class 46): `P-cast/P-arg/P-init/P-ret` HIGH, `I-store/I-arg/I-ret` MED/INFO, libclang's evaluator, so only scalar expressions. In `auditall` since r710 (HIGH and MED rows; the 11 HIGH rows of r700 are `src/dol` objects the port drops, see `SEEDS`); `fzgx lint` A5 is its text twin for the plain `(T *)(<constant expression>)` spelling |
| `rawbase_audit.py` | a raw read at a constant offset >= 0x20 over a member or expression base with no resolved record, on a struct that holds pointers (M-148, class 47): the type is lost through `void *` hops and read back through a `u8 *` member, which `rawoff`, `rawgaps`, `lp64_audit`, `viewshift`, `sibview`, `namedoff` and `stride` do not see. 31 rows on HEAD before the M-148 fix: this site and 30 closed one by one in `rawbase_triage.json` (`{file, fn, base?, why}`, `why` required); 0 open after. In `auditall` since r720 (about 45 s on the tree): an open row is `R-base` (med), a row closed in the triage is `R-base-closed` (info) |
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
