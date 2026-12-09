# tools/portable: audits and checks of the portable-types branch

Every script has a docstring with its options (`python3 tools/portable/<tool>.py --help`); run them from the repository root, at
`nice -n 15`. `docs/PORTABLE_BUG_CLASSES.md` says which audit catches which class of bug and which bugs nothing catches.

| Tool | What it is for |
|---|---|
| `mkworkcopy.sh DIR` | the private work copy the measuring tools run in (git clone of HEAD, links to the compilers and `orig`, a copy of `build/GFZE01`, its `objdiff.json` and the MWCC baseline; about 450 MB, 20 s); `rel_hoist_check.py` refuses a tree without its `.fzgx/workcopy` marker |
| `unitcheck.py`, `regcheck.py`, `mwcc_objs.py`, `gate.py` | the MWCC bytes (must never change), the PAL/JP fragments, the pre-commit gate. When `mwcc compare` fails only because the SET of units changed (a hoist or a cut: 0 objects differ, units only before or only after) the gate row names them and prints the exact command (the same plus `--accept`); the step stays FAIL until that run (r730) |
| `devicecheck.py` | the "compiler-diff device" markers of `src/` and `include/` (r730): the total the gate compares (794 on r730 HEAD) without a grep by hand; ERROR = a marker outside a comment, or next to `__rlwnm` / `spline_flag_set` (original code, unmarked since r720: none must come back); WARN = a marker with no code within `--max-gap` (3) lines. `--expect N`, `--max N`, `--rev HEAD`, `--list`; the gate runs it after its `devices` count |
| `gccone.sh`, `gccall.sh`, `gccsweep.py`, `linkcheck.py`, `portcheck.py` | the port's GCC, its warnings, the host link, one command for a change |
| `*_audit.py` | one audit per bug class (see the catalogue); each prints its rows and takes `--json OUT` |
| `auditall.py` | runs every audit, keys the rows (`tool\|class\|file\|function\|message`) and compares them with `state/portable/audit_baseline.json`; each audit has a time limit (`--timeout SECS`, exit status 3 when one is stopped); `--wiring` checks that every `*_audit.py` is wired or excluded with a reason (r720) |
| `triagecheck.py` | static check of every `*_triage.json`: an entry whose file or function is gone, a regex alternative that names no identifier; for `tumatch_triage.json` also a TU that left tumatch's census (`tumatch.py --check-triage`, r720) |
| `bgrun.sh` | a chain of commands that outlives its caller, with a log, a pid, a witness `NAME.exit` and `--wait` / `--status` (r730): the rule for background work below |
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

## Background chains (r730)

A background task of an agent tool is over when its command returns. `( a; b; c ) &` returns at once: the task is reported finished while the
chain runs, its output is lost and nobody waits for it; `pgrep -f NAME` in a wait loop matches the shell that runs the loop. Use `bgrun.sh`:

- `tools/portable/bgrun.sh NAME -- 'a && b; c'` AS the background command: it returns when the chain does; the status is in
  `.fzgx/portable/bgrun/NAME.exit` (written once, at the end), the output in `NAME.log`;
- `tools/portable/bgrun.sh --detach NAME -- '...'` runs the chain in a session of its own and prints its pid; then
  `bgrun.sh --wait NAME [--timeout S]` (prints and returns the chain's status) or `until [ -e .fzgx/portable/bgrun/NAME.done ]; do sleep 5; done` in a Monitor.

## Hoist measurement (r730)

`tools/consolidate/rel_hoist_check.py` checks the patch it writes against the PRISTINE text of the files the patch touches (`--base REV|DIR`, default
HEAD), not against the work tree, and verifies the patch applied to that text. A work copy that carries a preparation (units.json, splits.txt,
tus.json edited first) no longer refuses its own patch ("patch not independent of the pristine tree", r720: the patch of `rel_hoist.py` is the tree
against the base, so it holds the preparation, and every hunk of it was already in the tree). `--prep PATCH` (repeatable) and `--prep-cmd CMD` replay a
preparation on the copy and revert it at the end; the files they touch go into the hoist patch (`--patch-also`); an edit made by hand outside the patch is reported as a PROBLEM. Step 2 (tumatch) still reads `build/GFZE01/objdiff.json`, made for
HEAD's units: a preparation that changes the units makes it print "generated for another units.json" (the plan, the symbols, the patch and the
verification do not depend on it).
