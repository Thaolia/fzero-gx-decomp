#!/usr/bin/env python3
"""Move blocks of a TU file into a new TU file, or to either end of an existing one.

  tu_split_file.py rel/story/story_mode.c fn_7_4108 story_mode_b.c [--apply]

moves the blocks from FIRST to the end into a new TU file, for a draft-map TU that retail evidence shows is two TUs (a literal
the compiler pools once per TU repeated in each half, sections starting on their own alignment). The moved blocks must be whole
units. If every moved block is `noprologue`, the first block's declarations (the text before its function definition) become the
new file's prologue and the flags go, if they are one unit (each unit compiled only its own blocks). Otherwise the old prologue
is copied and every block keeps its flags. Updates units.json (tu, source path), splits.txt keys, tus.json and state/ledger.json
unit paths. The link hash is the proof: configure, ninja, `dtk shasum -c`.

  tu_split_file.py rel/sel/sel.c --reprologue [--apply]

  tu_split_file.py rel/main_rel/memcard.c fn_1_C39FC --prepend-to enemy_ctrl.c [--apply]
  tu_split_file.py rel/main_rel/sel_static_disp_c.c fn_1_14A028 --last fn_1_150464 --append-to bg_aur.c [--apply]

move the blocks FIRST..LAST (LAST defaults to the last block of the file) to the FRONT (`--prepend-to`: the moved blocks are the
tail of a TU that precedes the destination) or to the END (`--append-to`: the destination precedes them) of an existing TU
file, which keeps its prologue. When the blocks are all of the file, the file is gone (`--apply` deletes it and its tus.json
entry): this is the merge of two TUs. A moved unit whose blocks took the old prologue gets the part of it its blocks use (the
declarations they name, transitively, and every preprocessor line and definition: tools/consolidate/decl_prune.py's closure)
in its first block, and its blocks are flagged noprologue (the same compiled text), for later reconciliation; `--full-prologue`
pastes the whole prologue as the tool used to (~870 lines per unit). With `build.ninja` present the pasted text is compiled
against the original in every region of the unit and the move is refused if an object differs (`--no-verify` skips it).

In place, for a file that is one unit whose blocks are all `noprologue`: its prologue is never compiled, so the first block's
declarations replace it and the flags go (same compiled text).

The file that LOSES blocks keeps a prologue only if one of its blocks takes it: when every block left is `noprologue` (and none of
its units is a collapsed one, compiled from the file), the old prologue (hundreds of lines, devices included) is dead text and is
reduced to `#include "types.h"` (`--keep-head-prologue` leaves it).
"""
import json, pathlib, re, sys, tempfile
sys.path.insert(0, 'tools')
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
from fzgx import tufile
from fzgx.project import dump_units

MIN_PROLOGUE = '#include "types.h"\n'
ARGV = sys.argv[1:]
FLAGS_WITH_VALUE = ('--prepend-to', '--append-to', '--last')


def opt(name):
    return ARGV[ARGV.index(name) + 1] if name in ARGV else None


PREPEND, APPEND, LAST = opt('--prepend-to'), opt('--append-to'), opt('--last')
args = [a for i, a in enumerate(ARGV) if not a.startswith('--') and (i == 0 or ARGV[i - 1] not in FLAGS_WITH_VALUE)]
apply = '--apply' in ARGV
DEST = PREPEND or APPEND


def first_block_prologue(b0):
    """Split a self-contained block into (its declarations, its function definition onward)."""
    m = re.search(rf'^[A-Za-z_][^;{{}}\n]*\b{re.escape(b0.name)}\s*\([^;]*?\)\s*\{{', b0.body, re.M | re.S)
    if not m:
        raise SystemExit(f'no definition of {b0.name} in its block')
    return b0.body[:m.start()], b0.body[m.start():]


def prune_prologue(prologue, bodies):
    """The part of `prologue` the blocks `bodies` need: every preprocessor line, definition and non-static function (they emit
    code or data), and the declarations (extern, prototype, typedef, struct, static function) named, transitively, by those
    or by the blocks. The compiled object is the same (decl_prune.py's argument); `verify` checks it."""
    import decl_prune as dp
    its = dp.items(prologue)
    info = [(a, b) + dp.classify(k, prologue[a:b]) for a, b, k in its]
    keep = [not rem for _, _, rem, _ in info]
    idents = lambda s: set(dp.IDENT.findall(dp.strip_strings(dp.strip_comments(s))))
    refs = [idents(prologue[a:b]) - names for a, b, _, names in info]
    mine = set().union(*(idents(b) for b in bodies))
    changed = True
    while changed:
        changed = False
        need = mine.union(*(refs[k] for k in range(len(info)) if keep[k]))
        for k, (_, _, _, names) in enumerate(info):
            if not keep[k] and names & need:
                keep[k] = changed = True
    out = ''.join(prologue[a:b] for k, (a, b, _, _) in enumerate(info) if keep[k])
    out += prologue[its[-1][1]:] if its else prologue
    return re.sub(r'\n{3,}', '\n\n', out).strip('\n') + '\n'


def verify(before, after, unit):
    """Compile the texts of one unit (a dict name -> text of the whole unit before / after) in every region it builds for:
    None when they agree, else why not. Needs build.ninja (a configured tree)."""
    if not pathlib.Path('build.ninja').exists():
        return 'no build.ninja: not compiled'
    import devprobe as d, objsig
    nu = d.ninja_units()
    key = f"build/GFZE01/gen/{unit['source']}"
    if key not in nu:
        return f'{key} is not in build.ninja: not compiled'
    mv, cf = nu[key]
    with tempfile.TemporaryDirectory() as td:
        a, b = d.compile_all(before, mv, cf, td, unit), d.compile_all(after, mv, cf, td, unit)
        if None in a or None in b:
            return 'does not compile' + (' before' if None in a else ' after')
        sigs = []
        for objs in (a, b):
            s_ = []
            for k, o in enumerate(objs):
                p_ = pathlib.Path(td, f'{k}.o')
                p_.write_bytes(o)
                g = objsig.sig(p_)
                s_.append((g['sections'], g['relocs'], sorted(g['defs'])))
            sigs.append(s_)
    return None if sigs[0] == sigs[1] else 'the object changes'


if '--reprologue' in ARGV:
    (tu,) = args
    src = pathlib.Path('src', tu)
    tf = tufile.parse(src.read_text())
    units = json.loads(pathlib.Path('config/GFZE01/units.json').read_text())
    if len([u for u in units if u.get('tu') == tu and not u.get('data')]) != 1:
        raise SystemExit('not a single-unit file')
    if not all('noprologue' in b.flags for b in tf.blocks):
        raise SystemExit('a block takes the prologue')
    pro, tf.blocks[0].body = first_block_prologue(tf.blocks[0])
    tf.prologue = pro.strip('\n') + '\n'
    for b in tf.blocks:
        b.flags = [f for f in b.flags if f != 'noprologue']
    print(f'{tu}: {len(tf.blocks)} blocks take the prologue')
    if apply:
        src.write_text(tf.render())
    sys.exit()

tu, first = args[:2]
newname = DEST or args[2]
module = tu.split('/')[1]
old_stem, new_stem = pathlib.Path(tu).stem, pathlib.Path(newname).stem
new_tu = str(pathlib.Path(tu).with_name(newname))
src = pathlib.Path('src', tu)
tf = tufile.parse(src.read_text())
names = [b.name for b in tf.blocks]
k = names.index(first)
if LAST and not APPEND:
    raise SystemExit('--last goes with --append-to (the moved blocks are the head of the file); --prepend-to and a split move the tail')
if APPEND and k != 0:
    raise SystemExit('--append-to moves the head of the file: FIRST must be its first block')
k2 = names.index(LAST) + 1 if LAST else len(names)
if k2 <= k:
    raise SystemExit(f'--last {LAST} is before {first}')
moved = tf.blocks[k:k2]
rest = tf.blocks[:k] + tf.blocks[k2:]
mset = {b.name for b in moved}

units = json.loads(pathlib.Path('config/GFZE01/units.json').read_text())
tu_units = [u for u in units if u.get('tu') == tu and not u.get('data')]
mu = [u for u in tu_units if set(u['symbols']) & mset]
for u in mu:
    if not set(u['symbols']) <= mset:
        raise SystemExit(f"unit {u['source']} straddles {first}")
whole = len(mu) == len(tu_units)
if not mu or (whole and not DEST):
    raise SystemExit('nothing to split')
if whole and rest:
    raise SystemExit('every unit moves but blocks stay (a block without a unit?)')

before = {u['source']: tufile.units_gen_text(tf, u['symbols']) for u in mu}
paste = '--full-prologue' in ARGV
if DEST:
    for u in mu:
        ub = [b for b in moved if b.name in u['symbols']]
        if any('noprologue' not in b.flags for b in ub):
            lead = tf.prologue.rstrip('\n') if paste else prune_prologue(tf.prologue, [b.body for b in ub]).rstrip('\n')
            ub[0].body = lead + '\n\n' + ub[0].body
            for b in ub:
                if 'noprologue' not in b.flags:
                    b.flags = b.flags + ['noprologue']
    dest_tf = tufile.parse(pathlib.Path('src', new_tu).read_text())
    prologue = dest_tf.prologue
    new_blocks = moved + dest_tf.blocks if PREPEND else dest_tf.blocks + moved
else:
    flags = {'noprologue' in b.flags for b in moved}
    if flags == {True} and len(mu) == 1:  # one self-contained unit: its first block's declarations lead it
        prologue, moved[0].body = first_block_prologue(moved[0])
        for b in moved:
            b.flags = [f for f in b.flags if f != 'noprologue']
    else:  # some block takes the prologue: copy it; noprologue blocks stay self-contained
        prologue = tf.prologue
    new_blocks = moved
new_tf = tufile.TuFile(prologue.strip('\n') + '\n', new_blocks)
tf.blocks = rest
trimmed = False
if rest and all('noprologue' in b.flags for b in rest) and '--keep-head-prologue' not in ARGV \
        and not any(u.get('collapsed') for u in tu_units if u not in mu) and tf.prologue.strip() != MIN_PROLOGUE.strip():
    n_dev = tf.prologue.count('compiler-diff device')
    print(f'{tu}: every block left is noprologue: its prologue ({len(tf.prologue.splitlines())} lines, {n_dev} device marker(s)) '
          f'is dead text, reduced to {MIN_PROLOGUE.strip()}')
    tf.prologue, trimmed = MIN_PROLOGUE, True

if DEST and not paste and '--no-verify' not in ARGV:
    for u in mu:
        bad = verify(before[u['source']], tufile.units_gen_text(new_tf, u['symbols']), u)
        if bad and bad.endswith('not compiled'):
            print(f"warning: {u['source']}: {bad}")
        elif bad:
            raise SystemExit(f"{u['source']}: {bad}: use --full-prologue or fix the pruned prologue by hand")
        else:
            print(f"verified {u['source']}: same object in every region (pruned prologue)")


def resrc(s):
    return s.replace(f'rel/{module}/{old_stem}/', f'rel/{module}/{new_stem}/', 1)


ren = {u['source']: resrc(u['source']) for u in mu}
print('moves', len(moved), 'blocks,', len(mu), 'units:', ren)
if not apply:
    sys.exit()

pathlib.Path('src', new_tu).write_text(new_tf.render())
if whole:
    src.unlink()
else:
    src.write_text(tf.render())
for u in mu:
    u['source'], u['tu'] = ren[u['source']], new_tu
pathlib.Path('config/GFZE01/units.json').write_text(dump_units(units))  # the order of the records is kept

sp = pathlib.Path(f'config/GFZE01/{module}/splits.txt')
st = sp.read_text()
data_lo = data_hi = None
for a, b in ren.items():
    m = re.search(rf'^{re.escape(a)}:\n((?:\t.*\n)*)', st, re.M)
    if not m:
        raise SystemExit(f'no split for {a}')
    r = re.search(r'\t\.data\s+start:0x(\w+) end:0x(\w+)', m[1])
    if r:
        lo, hi = int(r[1], 16), int(r[2], 16)
        data_lo = lo if data_lo is None else min(data_lo, lo)
        data_hi = hi if data_hi is None else max(data_hi, hi)
    st = st.replace(f'{a}:\n', f'{b}:\n', 1)
sp.write_text(st)

lp = pathlib.Path('state/ledger.json')
lt = lp.read_text()
for a, b in ren.items():
    lt = lt.replace(f'"{a}"', f'"{b}"')
lp.write_text(lt)

tp = pathlib.Path(f'config/GFZE01/{module}/tus.json')
d = json.loads(tp.read_text())
i = next((i for i, t in enumerate(d['tus']) if t['file'] == pathlib.Path(tu).name), None)
if i is None:
    print(f'{tu} has no tus.json entry (unmapped region): map left as it is')
    sys.exit()
e = d['tus'][i]
syms = {}
for ln in pathlib.Path(f'config/GFZE01/{module}/symbols.txt').read_text().splitlines():
    r = re.match(r'(\S+) = \.text:0x(\w+);', ln)
    if r:
        syms[r[1]] = int(r[2], 16)
j, j2 = e['functions'].index(first), e['functions'].index(LAST) + 1 if LAST else len(e['functions'])
mfns = e['functions'][j:j2]
if data_lo is not None and k2 == len(names) and not e['data'][0] <= data_lo <= e['data'][1]:
    print(f"warning: moved .data starts at 0x{data_lo:X}, outside {tu}'s map range; check tus.json data")
tail_cut = syms[first]
head_cut = e['text'][1] if j2 == len(e['functions']) else syms[e['functions'][j2]]  # where the next function of the file starts
if DEST:
    nb = next((t for t in d['tus'] if t['file'] == newname), None)
    if nb is None:
        raise SystemExit(f'{newname} has no tus.json entry')
    if PREPEND:
        nb['functions'] = mfns + nb['functions']
        nb['text'][0] = tail_cut
        if data_lo is not None:
            nb['data'][0] = data_lo
    else:
        nb['functions'] = nb['functions'] + mfns
        nb['text'][1] = head_cut
        if data_hi is not None:
            nb['data'][1] = max(nb['data'][1], data_hi)
    if whole:
        nb['data'] = [min(nb['data'][0], e['data'][0]), max(nb['data'][1], e['data'][1])]
        del d['tus'][i]
    elif PREPEND:
        e['functions'], e['text'] = e['functions'][:j], [e['text'][0], tail_cut]
        if data_lo is not None:
            e['data'] = [e['data'][0], data_lo]
    else:
        e['functions'], e['text'] = e['functions'][j2:], [head_cut, e['text'][1]]
        if data_hi is not None:
            e['data'] = [data_hi, e['data'][1]]
    tp.write_text(json.dumps(d, indent=1) + '\n')
    print(('prepended' if PREPEND else 'appended') + ' to', new_tu, '(file removed)' if whole else '')
    sys.exit()
nb = {'file': newname, 'text': [tail_cut, e['text'][1]], 'data_sec': e.get('data_sec', 5),
      'data': [data_lo if data_lo is not None else e['data'][1], e['data'][1]], 'anchor_refs': [],
      'functions': e['functions'][j:],
      'confidence': {'text+data': len(e['functions'][j:]), 'text-range': 0, 'data-vote': 0}}
e['functions'], e['text'] = e['functions'][:j], [e['text'][0], tail_cut]
if data_lo is not None:
    e['data'] = [e['data'][0], data_lo]
e['anchor_refs'] = [a for a in e.get('anchor_refs', []) if a < tail_cut]
d['tus'].insert(i + 1, nb)
tp.write_text(json.dumps(d, indent=1) + '\n')
print('wrote', new_tu)
