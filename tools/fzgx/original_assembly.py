"""Reviewed original-assembly forms, independent of C/assembly file suffixes.

The registry pins individual assembly spans, not files. It is evidence metadata,
not authority to waive the compiler, relocation, ownership or retail-hash gates.
"""
from __future__ import annotations

import hashlib
import itertools
import json
import re
from pathlib import Path

from .project import ROOT

REGISTRY = ROOT / 'config/original_assembly.json'
LEXICAL = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'', re.S)
ASM = re.compile(r'\b(?:asm|__asm__)\b[^;{}]*\{')
FUNCTION = re.compile(r'\b([A-Za-z_]\w*)\s*\([^;{}]*\)\s*\{')


def masked(text: str) -> str:
    return LEXICAL.sub(lambda m: ''.join('\n' if c == '\n' else ' ' for c in m[0]), text)


class UnbalancedBody(ValueError):
    """A body whose braces do not close, even when each preprocessor arm is counted on its own."""

    def __init__(self, opening: int):
        super().__init__('unterminated assembly/function body')
        self.opening = opening


CONDITIONAL = re.compile(r'[ \t]*#[ \t]*(if|ifdef|ifndef|elif|else|endif)\b', re.M)


def _end_by_arm(code: str, opening: int) -> int:
    """End of the body that opens at `opening`, counting each `#if`..`#endif` as one arm: the first arm's braces count, the others are skipped.

    The plain count adds the braces of every arm, so `#ifdef X  if (a) {  #else  if (b) {  #endif` looks like two openings
    for one closing."""
    depth = 0
    frames: list[list] = []     # [depth at the #if, depth at the end of the first arm or None]
    i, size = opening, len(code)
    while i < size:
        if i == 0 or code[i - 1] == '\n':
            m = CONDITIONAL.match(code, i)
            if m:
                kind = m[1]
                if kind in ('if', 'ifdef', 'ifndef'):
                    frames.append([depth, None])
                elif kind in ('elif', 'else') and frames:
                    if frames[-1][1] is None:
                        frames[-1][1] = depth
                    depth = frames[-1][0]
                elif kind == 'endif' and frames:
                    frame = frames.pop()
                    if frame[1] is not None:
                        depth = frame[1]
                i = code.find('\n', i)
                if i < 0:
                    break
                continue
        depth += (code[i] == '{') - (code[i] == '}')
        if depth == 0:
            return i + 1
        i += 1
    raise UnbalancedBody(opening)


def _end(code: str, opening: int) -> int:
    depth = 0
    for i in range(opening, len(code)):
        depth += (code[i] == '{') - (code[i] == '}')
        if depth == 0:
            return i + 1
    return _end_by_arm(code, opening)


def spans(text: str) -> list[dict]:
    code = masked(text)
    functions = [(m[1], m.start(), _end(code, m.end() - 1))
                 for m in FUNCTION.finditer(code)
                 if m[1] not in {'if', 'for', 'while', 'switch'}]
    out = []
    for m in ASM.finditer(code):
        end = _end(code, m.end() - 1)
        signature = FUNCTION.search(code, m.start(), m.end())
        if signature:
            symbol, form = signature[1], 'asm-function'
        else:
            enclosing = [(name, start) for name, start, stop in functions
                         if start < m.start() and end <= stop]
            symbol = min(enclosing, key=lambda item: item[1])[0] if enclosing else None
            form = 'inline-block'
        # Token boundaries matter; whitespace and comments do not change approval.
        tokens = re.findall(r'\w+|[^\s]', code[m.start():end])
        digest = hashlib.sha256('\0'.join(tokens).encode()).hexdigest()
        out.append(dict(symbol=symbol, form=form, start=m.start(), end=end,
                        line=text.count('\n', 0, m.start()) + 1, sha256=digest))
    return out


def registry() -> dict:
    return json.loads(REGISTRY.read_text()) if REGISTRY.exists() else {}


def source_form(source: str, symbol: str, standalone: bool = False) -> str:
    if standalone:
        return 'standalone-assembly'
    entries = registry().get('src/' + source, [])
    forms = {entry['form'] for entry in entries if entry['symbol'] == symbol}
    return 'original-assembly' if 'asm-function' in forms else 'mixed' if forms else 'c'


def _unbalanced(text: str, opening: int, relative: str) -> tuple[int, str]:
    """(line, message) for the body whose brace at `opening` never closes: the line of the function (or asm block) that starts it."""
    code = masked(text)
    start = next((m for m in itertools.chain(FUNCTION.finditer(code), ASM.finditer(code)) if m.end() - 1 == opening), None)
    line = text.count('\n', 0, start.start() if start else opening) + 1
    name = start[1] if start is not None and start.re is FUNCTION else 'asm block'
    return line, (f"{relative}: the body of {name} (starts at line {line}) does not close even when each #if arm is counted on its own: "
                  "a brace inside only one arm of an #ifdef: use a macro")


def findings(path: Path, text: str) -> list[tuple[str, int, str]]:
    try:
        relative = path.resolve().relative_to(ROOT).as_posix()
    except ValueError:
        relative = path.as_posix()
    entries = registry().get(relative, [])
    try:
        actual = spans(text)
    except UnbalancedBody as e:
        return [('B1', *_unbalanced(text, e.opening, relative))]
    out = []
    used = set()
    for span in actual:
        key = (span['symbol'], span['form'], span['sha256'])
        matches = [i for i, entry in enumerate(entries)
                   if key == (entry['symbol'], entry['form'], entry['sha256'])]
        if len(matches) == 1 and matches[0] not in used:
            used.add(matches[0])
        else:
            out.append(('A3', span['line'], 'unreviewed or changed assembly body; see docs/ASM_POLICY.md'))
    for i, entry in enumerate(entries):
        if i not in used:
            out.append(('A3', 1, f"missing reviewed {entry['form']} for {entry['symbol']}"))
    return out
