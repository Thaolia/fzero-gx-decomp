# Source import policy

This permanent owner policy takes precedence over historical fork-harvesting notes.

## nkhoit: pull requests, not direct imports

The owner calls the contributor "nkoit"; the GitHub account and existing local remote names use `nkhoit`.

Agents must not directly harvest, cherry-pick or manually copy further work from this contributor. This includes code, tooling, data, partial reconstructions, repair recipes and cached harvest bodies. It applies to its forks/branches and to indirect copies through another fork. Do not fetch its refs for direct matching/import work.

The owner will still use this contributor's work through pull requests. That PR workflow, and maintaining code already accepted through it, remain allowed. Since 2026-11-27 any agent may pull and merge open PRs, this contributor's included, unless the owner says otherwise; the normal verification gates and the approved publisher still apply.

Already-landed source, attribution and provenance remain. No rollback or deletion of historical work was requested. Do not rewrite old attribution or count old imports again.

## deltawave784 and local reconstruction

Independent deltawave784 contributions remain permitted. Check provenance rather than using another fork to bypass the direct-import restriction. Local reconstruction and other otherwise-permitted SDK/source work remain available.

Every permitted import still requires source admission, the real MWCC object oracle, lint, complete dependency/provenance records, and the full 16-target retail hash gate before it counts as landed code. Existing claim/ownership and no-push rules remain unchanged.

## Dolphin `frsqrte` table: admitted with a warning (owner, 2026-12-05)

`include/fzgx_ppcfp.h` carries the 32-entry `frsqrte` estimate table (`frsqrte_expected`) of Dolphin
(`Source/Core/Common/FloatUtils.cpp`, GPL-2.0-or-later). The owner chose bit-exactness with the retail
`frsqrte` + Newton kernels over keeping the tree free of GPL-derived data, and asked for this warning.

- **Why it was admitted.** The values are hardware behaviour measured on silicon (32 base/decrement pairs, no
  formula derives them, the retail game does not contain them). No Dolphin code was copied; the Force25Bit
  rounding and the paired-single lane fill were re-implemented from their description. Without the table the
  port's rsqrt differs from retail in 14.5% of 20,000 sampled inputs (1.42% with the table but without Force25Bit),
  which a replay amplifies into a divergence.
- **The risk.** Whether a table of measured facts is protectable is a legal question nobody has settled here.
  The repository is CC0, the source is GPL. Treat the table as the one known exception to "CC0 sources only".
- **Rules.** The table stays in that one header, with its source and this warning. Do not import more Dolphin
  material (code, other tables, comments). Do not redistribute the table as CC0 data on its own. If the question is
  settled against us, delete the table and re-measure it on a console: nothing else depends on its origin.

## Persistence

This policy has no automatic expiry and may change only on explicit owner instruction. Project memory is in `PROJECT_MEMORY.md`; entry-point instructions are in `AGENTS.md` and `CLAUDE.md`, and `docs/CLOUD.md` points here.
