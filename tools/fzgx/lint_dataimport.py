"""Guard against regenerating data units that were edited by hand.

`fzgx data-import --regenerate` rewrites every saved unit from the retail bytes. A unit
edited by hand (portable types, host views, retyped tables) must be listed in
`state/dataimports/hand_owned.json`; this module catches the ones that were not, without
compiling: every data-import write records the SHA-256 of the unit's `.c` and of its
generated header in `state/dataimports/<version>.hashes.json`, and a source whose file no
longer matches its recorded hash and is not hand-owned is drift.
"""

from __future__ import annotations

import hashlib
import json
from pathlib import Path
from typing import Dict, Iterable, List, Tuple

from .project import ROOT

DIR = ROOT / 'state/dataimports'


def hand_owned_sources() -> set:
    path = DIR / 'hand_owned.json'
    return set(json.loads(path.read_text())['sources']) if path.exists() else set()


def _digest(path: Path):
    try:
        return hashlib.sha256(path.read_bytes()).hexdigest()
    except OSError:
        return None


def _hash_path(version: str) -> Path:
    return DIR / f'{version}.hashes.json'


def saved_files(version: str) -> Dict[str, List[str]]:
    """source -> repo-relative files that the saved records would regenerate."""
    saved = json.loads((DIR / f'{version}.json').read_text())
    out: Dict[str, List[str]] = {}
    for r in saved.values():
        files = out.setdefault(r['source'], [f"src/{r['source']}"])
        if header := r.get('header'):
            name = f"include/{header['path']}"
            if name not in files:
                files.append(name)
    return out


def record(version: str, sources: Dict[str, Iterable[str]] | None = None) -> int:
    """Record the current hashes of `sources` (default: every non-hand-owned saved source)."""
    files = saved_files(version)
    owned = hand_owned_sources()
    wanted = files if sources is None else {s: files[s] for s in sources if s in files}
    path = _hash_path(version)
    hashes = json.loads(path.read_text()) if path.exists() else {}
    for source, names in wanted.items():
        for name in names:
            if source in owned and sources is None:
                hashes.pop(name, None)
                continue
            if (digest := _digest(ROOT / name)) is not None:
                hashes[name] = digest
    path.write_text(json.dumps(hashes, indent=0, sort_keys=True) + '\n')
    return len(hashes)


def drift(version: str) -> List[Tuple[str, str, str]]:
    """(source, file, reason) for every non-hand-owned saved source whose text changed."""
    path = _hash_path(version)
    hashes = json.loads(path.read_text()) if path.exists() else {}
    owned = hand_owned_sources()
    rows = []
    for source, names in saved_files(version).items():
        if source in owned:
            continue
        for name in names:
            want = hashes.get(name)
            have = _digest(ROOT / name)
            if want is None:
                rows.append((source, name, 'no recorded hash'))
            elif have is None:
                rows.append((source, name, 'file missing'))
            elif have != want:
                rows.append((source, name, 'changed since the last data-import write'))
    return rows
