"""Whole-object build checks for declaration reconciliation."""
from __future__ import annotations

import shlex
import subprocess
from pathlib import Path
import re
from collections import defaultdict

from consolidate import objsig

from . import poolfix
from .project import ROOT, VERSIONS, load_json_retry, unit_matches

_AT = re.compile(r'@\d+')


def link_signature(path: Path, preserve=()) -> tuple:
    """Compare emitted sections, bindings, alignment and relocations, not debug paths."""
    raw = objsig.sig(path)
    # Canonicalize all STB_LOCAL (bind == 0) symbol names not in `preserve` by their
    # defining (section, offset) location so renaming colliding `static` helpers/primers
    # does not register as a link difference while preserving exact section/reloc identity.
    locations = {n: f'<{sec}+{v:#x}>' for n, sec, v, _sz, bind in raw['defs']
                 if bind == 0 and n not in preserve}
    raw['defs'] = {(locations.get(n, n), *rest) for n, *rest in raw['defs']}
    raw['relocs'] = {s: sorted((o, t, locations.get(n, n), a) for o, t, n, a in rels)
                     for s, rels in raw['relocs'].items()}
    elf = poolfix.Elf(path.read_bytes())
    return raw, {s['name']: s['addralign'] for s in elf.sections
                 if s['name'] in raw['sections'] and s['size']}


def renumber(pool, before, after):
    """Identify a numbered private name by its unchanged relocation use sites."""
    sites = defaultdict(set)
    uses = defaultdict(set)
    for sec, relocs in before['relocs'].items():
        for off, kind, name, addend in relocs:
            uses[name].add((sec, off, kind, addend))
    for sec, relocs in after['relocs'].items():
        for off, kind, name, addend in relocs:
            sites[(sec, off, kind, addend)].add(name)
    _, old_local = objsig.canon(before)
    _, new_local = objsig.canon(after)
    result = {}
    unanchored = []
    shifts = set()
    for old, target in pool.items():
        new = old
        if old in old_local and uses[old]:
            choices = set.intersection(*(sites[site] for site in uses[old])) & new_local.keys()
            if len(choices) != 1:
                return None
            new = next(iter(choices))
            if _AT.fullmatch(old) and _AT.fullmatch(new):
                shifts.add(int(new[1:]) - int(old[1:]))
        elif _AT.fullmatch(old) and old in old_local:
            unanchored.append((old, target))
            continue
        if new in result:
            return None
        result[new] = target
    # A literal no relocation reaches moves with the anchored ones: an include that defines
    # literals (psvec.h: 18) renumbers every later @N by the same amount.
    shift = next(iter(shifts)) if len(shifts) == 1 else 0
    for old, target in unanchored:
        new = f'@{int(old[1:]) + shift}'
        if new in result or new not in new_local:
            return None
        result[new] = target
    return result


def numbering_includes(units: dict, scratch: Path, base_lines: list, include_lines: list) -> list:
    """The headers among `include_lines` that renumber the `@N` literals of a unit that does not
    use them (psvec.h defines 18 in inline code that is dropped): a probe with one literal
    is compiled under the unit flags with and without each header. A probe that does not
    compile counts as no shift (the verification of the real units decides)."""
    version = 'GFZE01'
    unit = next((u for u in units.values() if unit_matches(u, version)), None)
    if unit is None:
        return []
    meta_path = ROOT / 'build' / version / 'objdiff.json'
    config = (load_json_retry(meta_path) if meta_path.is_file() else None) or {}
    metadata = {row['name']: row for row in config.get('units', [])}
    flags = metadata.get(f"{unit['module']}/{Path(unit['source']).with_suffix('')}", {}).get('scratch', {}).get('c_flags')
    if not flags:
        return []
    mw = unit.get('mw_version') or ('GC/1.2.5n' if unit['module'] == 'main' else 'GC/1.3.2')
    scratch.mkdir(parents=True, exist_ok=True)
    path, obj = scratch / 'literal_probe.c', scratch / 'literal_probe.o'

    def first_literal(lines: list) -> int | None:
        path.write_text('\n'.join(lines) + '\nfloat fzgx_literal_probe(void) { return 0.7390851f; }\n')
        obj.unlink(missing_ok=True)
        cmd = [str(ROOT / 'build/tools/wibo'), str(ROOT / 'build/compilers' / mw / 'mwcceppc.exe')]
        cmd += shlex.split(flags) + ['-i', 'include', '-i', f'build/{version}/include', '-c', str(path), '-o', str(obj)]
        cp = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, timeout=120)
        if cp.returncode or not obj.is_file():
            return None
        numbers = [int(n[1:]) for n, *_ in objsig.sig(obj)['defs'] if _AT.fullmatch(n)]
        return min(numbers) if numbers else None

    base = first_literal(base_lines)
    if base is None:
        return []
    return [ln for ln in include_lines if first_literal(base_lines + [ln]) not in (None, base)]


class RegionalVerifier:
    """Check every matching region against the unit built by the hash gate."""

    def __init__(self, units: dict, scratch: Path, original: dict, skip: frozenset = frozenset()):
        """`skip` names regions to leave unverified (no build of them here); the caller reports it."""
        self.scratch = scratch
        self.profiles = {}
        self.errors = {}
        self.memo = {}
        self.baselines = {}
        self.original = original
        self.raw_baselines = {}
        self.maps = {}
        for version in VERSIONS:
            if version in skip:
                continue
            selected = {n: u for n, u in units.items() if unit_matches(u, version)}
            if not selected:
                continue
            build = ROOT / 'build' / version
            meta_path = build / 'objdiff.json'
            config = (load_json_retry(meta_path) if meta_path.is_file() else None) or {}
            metadata = {row['name']: row for row in config.get('units', [])}
            for n, u in selected.items():
                key = version, n
                name = f"{u['module']}/{Path(u['source']).with_suffix('')}"
                meta = metadata.get(name, {})
                flags = meta.get('scratch', {}).get('c_flags')
                base = ROOT / meta.get('base_path', '')
                if (not flags or not meta.get('metadata', {}).get('complete') or not base.is_file()
                        or not (build / 'ok').is_file()):
                    self.errors[key] = f'{version}: build {u["source"]} with gate.sh before reconciliation'
                    continue
                mw = u.get('mw_version') or ('GC/1.2.5n' if u['module'] == 'main' else 'GC/1.3.2')
                pool = u.get('pool_for', {}).get(version, u.get('pool', {})) or {}
                self.profiles[key] = (base, mw, flags, pool, set(u.get('own') or []), set(u.get('export') or []))

    def check(self, name: str, text: str) -> str | None:
        checked = False
        for version in VERSIONS:
            key = version, name
            if key in self.errors:
                return self.errors[key]
            if key not in self.profiles:
                continue
            checked = True
            memo_key = key, text
            if memo_key not in self.memo:
                self.memo[memo_key] = self._check(key, text)
            if self.memo[memo_key] is not None:
                return self.memo[memo_key]
        return None if checked else 'no matching regional production object'

    def _check(self, key: tuple, text: str) -> str | None:
        version, name = key
        base, mw, flags, pool, own, exported = self.profiles[key]
        path = self.scratch / version / Path(base.name).with_suffix('.c')
        path.parent.mkdir(parents=True, exist_ok=True)
        obj = path.with_suffix('.o')
        cmd = [str(ROOT / 'build/tools/wibo'), str(ROOT / 'build/compilers' / mw / 'mwcceppc.exe')]
        cmd += shlex.split(flags) + ['-i', 'include', '-i', f'build/{version}/include',
                                      '-c', str(path), '-o', str(obj)]

        def compile_text(source):
            path.write_text(source)
            obj.unlink(missing_ok=True)
            cp = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, timeout=120)
            if cp.returncode or not obj.is_file():
                return f'{version}: {(cp.stdout + cp.stderr).strip()[-700:]}'
            return None

        def matches(mapping):
            if mapping:
                applied = {k: ('=' + ('+' if v in exported else '') + v if v in own else v)
                           for k, v in mapping.items()}
                result = poolfix.apply(obj, applied)
                if result['skipped'] or not result['rodata_emptied']:
                    return False
            return link_signature(obj, own) == self.baselines[key]

        err = compile_text(text)
        if err:
            return err
        if key not in self.baselines:
            self.baselines[key] = link_signature(base, own)
        raw = obj.read_bytes() if pool else b''
        if matches(pool):
            self.maps[key, text] = pool
            return None
        if pool and text != self.original[name]:
            obj.write_bytes(raw)
            candidate = objsig.sig(obj)
            if key not in self.raw_baselines:
                err = compile_text(self.original[name])
                if err:
                    return err
                self.raw_baselines[key] = objsig.sig(obj)
            mapping = renumber(pool, self.raw_baselines[key], candidate)
            if mapping is not None and mapping != pool:
                obj.write_bytes(raw)
                if matches(mapping):
                    self.maps[key, text] = mapping
                    return None
        return f'{version}: {name} differs from the production object (sections, symbols or relocations)'
