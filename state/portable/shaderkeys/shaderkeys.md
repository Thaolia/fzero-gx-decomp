# shaderkeys

Candidate TEV/XF keys, found from the game's data and code, and their recall against the keys the port logged.

## Inputs

- api functions: 102
- code paths: 1472
- code paths with dropped calls: 380
- code paths with draw: 1095
- decomp sources not compiled on host: 4
- gma files: 1588
- gma unique: 1244
- gma failed: 0
- texture check gma with tpl: 379
- texture check key sets that differ without the tpl: 0
- gma unique with own tpl: 379
- data draws: 1620992
- draws issued by display lists: 31663168
- bp register writes inside display lists: 0
- state changes between draws of one display list call: 0
- data meshes: 25328
- code path crashes: 0
- closure: fog types [0, 2, 4, 5], alpha compare values ['0x0c', '0x1c', '0x24', '0x3f'], 64 scenarios (fog x multiply colour x add colour x no-material x light mask)

## TEV keys

- candidates: 10112; known: 1347; found: 684 (50.8%)
- exact classes (data-base + code-exact): 146 keys, 114 known found
- candidates absent from the known keys: 9428
- tiers (cumulative, keys / of them known): base 101/100, exact 146/114, closure 3708/618, all 10112/684
  - data-base: 101 keys, 100 of them known
  - data-closure: 3655 keys, 603 of them known
  - closure-fog: 6404 keys, 66 of them known
  - code-exact: 47 keys, 16 of them known
  - code-partial: 20 keys, 7 of them known
- known keys not found: 663 (438 with no candidate of the same shape)
  - by TEV stage count: {1: 10, 2: 63, 3: 80, 4: 38, 5: 34, 16: 438}
  - nearest candidate differs in konst/swap: 93
  - nearest candidate differs in combiners + orders + konst/swap: 32
  - nearest candidate differs in combiners + konst/swap: 32
  - nearest candidate differs in combiners + orders: 24
  - nearest candidate differs in combiners + orders + konst/swap + indirect: 13
  - nearest candidate differs in combiners + orders + indirect: 11
  - nearest candidate differs in combiners: 8
  - nearest candidate differs in indirect: 8
  - nearest candidate differs in konst/swap + indirect: 2
  - nearest candidate differs in genmode + combiners + orders + indirect: 1
  - nearest candidate differs in genmode + indirect: 1

## XF keys

- candidates: 240; known: 243; found: 135 (55.6%)
- exact classes (data-base + code-exact): 115 keys, 74 known found
- candidates absent from the known keys: 105
- tiers (cumulative, keys / of them known): base 102/69, exact 115/74, closure 240/135, all 240/135
  - data-base: 102 keys, 69 of them known
  - data-closure: 224 keys, 133 of them known
  - closure-fog: 0 keys, 0 of them known
  - code-exact: 15 keys, 6 of them known
  - code-partial: 14 keys, 4 of them known
- known keys not found: 108 (0 with no candidate of the same shape)
  - nearest candidate differs in texgens + dual texgens: 42
  - nearest candidate differs in colour channels: 41
  - nearest candidate differs in colour channels + texgens + dual texgens: 21
  - nearest candidate differs in colour channels + vertex colours/lights: 2
  - nearest candidate differs in texgens: 1
  - nearest candidate differs in dual texgens: 1

## Reading the numbers

- data-base is the high-confidence tier: the game's own avdisp code, drawn from the state the display library starts in (fog off, alpha compare always, no extra colour stage, one light). It is a lower bound of what the models ask for.
- data-closure multiplies those keys by what the game changes around a draw: the multiply and add colour stages, the no-material mode, the light mask (0 or 1), the alpha-compare values found as constants in src/, the projection (XF 0x1026, 0 or 1). closure-fog adds every fog function to every key. The fog functions (--fog) were read off the keys the port logged (4, 8, 10 in word 54), not off the course data, so the fog part of the recall is not independent of the known keys.
- code-exact: the calls of a function (and of its callees, over if/else/switch paths, loops once) whose arguments are all constants, replayed from the baseline state with one triangle drawn at each GXBegin. The real state at that point also holds what the callers set, so the tier is neither complete nor strictly exact; code-partial dropped calls whose arguments are variables.
- Textures are not part of the key (the TX_SETIMAGE0 words, 84-91, are masked out in gx_tev_spec_mask.inc); the texture check (--texture-check) runs the GMAs that have a TPL again with a placeholder table and compares the key sets.
- Not covered: the material hooks (fn_80074A7C: car, bg_aur, objput), calls with variable arguments, more than one light, blend-factor overrides, anything the code builds out of the course data (fog type) or of the frame (EFB copies), and states the game reaches only through a caller's earlier settings.
- Display lists: no BP register write happens inside any display list of the models, and the register serial does not move between two draws of one display-list call (so no XF or CP register write between draws either). The state comes from the material and mesh records through avdisp.

