"""Small helpers for comparing C++ text without caring about its formatting.

Binary equivalence is insensitive to whitespace, line breaks, comments and to
the placeholder ``Wh_Log(L".");`` statements that were deliberately dropped from
the generated mod.  Hunk classification and the semantic checker share the rules
here so they cannot disagree with each other.
"""

import re

PLACEHOLDER_LOG = re.compile(r'Wh_Log\s*\(\s*L"\."\s*\)\s*;')


def strip_placeholder_logs(text):
    """Remove the debug-log statements the generated mod intentionally drops."""
    return PLACEHOLDER_LOG.sub('', text)


def strip_comments(text):
    """Remove // and /* */ comments, respecting string and char literals."""
    out = []
    index = 0
    length = len(text)
    state = None  # None, 'line', 'block', 'string', 'raw', 'char'
    while index < length:
        char = text[index]
        pair = text[index:index + 2]
        if state is None:
            if pair == '//':
                state = 'line'
                index += 2
                continue
            if pair == '/*':
                state = 'block'
                index += 2
                continue
            if char == '"':
                state = 'string'
                out.append(char)
                index += 1
                continue
            if char == "'":
                state = 'char'
                out.append(char)
                index += 1
                continue
            out.append(char)
            index += 1
            continue
        if state == 'line':
            if char == '\n':
                state = None
                out.append(char)
            index += 1
            continue
        if state == 'block':
            if pair == '*/':
                state = None
                index += 2
                continue
            if char == '\n':
                out.append(char)
            index += 1
            continue
        # string / char literal
        if char == '\\':
            out.append(text[index:index + 2])
            index += 2
            continue
        if (state == 'string' and char == '"') or (state == 'char' and char == "'"):
            state = None
        out.append(char)
        index += 1
    return ''.join(out)


def token_squash(text):
    """Formatting-insensitive form used to decide whether two hunks differ."""
    text = strip_placeholder_logs(text)
    text = strip_comments(text)
    return re.sub(r'\s+', '', text)
