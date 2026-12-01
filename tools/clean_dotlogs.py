"""Remove every placeholder ``Wh_Log(L".");`` statement from a generated C++ file.

Why: the reference artifact was produced by a generator that injected
``Wh_Log(L".");`` markers into the code.  Comparing generated output against a
reference that still carries those markers can never converge, because the
injection point depends on surrounding code.  So the reference is cleaned once
into ``assembled-mod-used-clean.cpp`` and that cleaned file becomes the
byte-for-byte target of ``assemble-mod.py``.

Layout rules (the cleaned file keeps the reference's original line layout):
  * a line that only holds the statement -> the whole line is deleted;
  * an inline statement -> the statement plus one following space is removed and
    the rest of the line (including its indent) is kept.

The removal itself is delegated to ``clang-apply-replacements`` so that the
edits are applied by clang tooling with correct offset bookkeeping; the result
is then verified against an independently computed splice.  If the clang run
disagrees (or the binary is missing) the verified splice result is written and
a warning is printed, so the tool never silently produces a wrong file.

Nothing here hard-codes the reference file name: paths come from argv, because
``assembled-mod-used.cpp`` is going to be removed from the repository later and
must not be a build dependency.

Usage:
    python tools/clean_dotlogs.py <input.cpp> <output.cpp>
    python tools/clean_dotlogs.py <input.cpp> <output.cpp> --no-clang
"""

import os
import re
import shutil
import subprocess
import sys
import tempfile

LOG_RE = re.compile(r'Wh_Log\s*\(\s*L"\."\s*\)\s*;')


def read_normalized(path):
    with open(path, 'rb') as handle:
        data = handle.read()
    text = data.decode('utf-8-sig')
    return text.replace('\r\n', '\n').replace('\r', '\n')


def write_normalized(path, text):
    with open(path, 'w', encoding='utf-8', newline='') as handle:
        handle.write(text)


def plan_edits(text):
    """Return [(start, end, replacement, kind)] for every marker, plus stats."""
    edits = []
    whole_line = 0
    inline = 0
    for match in LOG_RE.finditer(text):
        line_start = text.rfind('\n', 0, match.start()) + 1
        line_end = text.find('\n', match.end())
        if line_end == -1:
            line_end = len(text)
        before = text[line_start:match.start()]
        after = text[match.end():line_end]
        if before.strip() == '' and after.strip() == '':
            end = line_end + 1 if line_end < len(text) else line_end
            edits.append((line_start, end, '', 'line'))
            whole_line += 1
        else:
            end = match.end()
            if end < len(text) and text[end] == ' ':
                end += 1
            edits.append((match.start(), end, '', 'inline'))
            inline += 1
    edits.sort()
    return edits, whole_line, inline


def splice(text, edits):
    out = []
    cursor = 0
    for start, end, replacement, _kind in edits:
        if start < cursor:
            raise AssertionError(f'overlapping edit at offset {start}')
        out.append(text[cursor:start])
        out.append(replacement)
        cursor = end
    out.append(text[cursor:])
    return ''.join(out)


def apply_with_clang(path, text, edits):
    """Apply the edits with clang-apply-replacements. Returns True on success."""
    tool = shutil.which('clang-apply-replacements')
    if not tool:
        print('warning: clang-apply-replacements not found; using verified splice')
        return False

    target = os.path.abspath(path).replace('\\', '/')
    yaml_lines = ['---', f'MainSourceFile: "{target}"', 'Replacements:']
    # clang expects UTF-8 *byte* offsets, while the edit list is in characters.
    char_cursor = 0
    byte_cursor = 0
    for start, end, _replacement, _kind in edits:
        byte_cursor += len(text[char_cursor:start].encode('utf-8'))
        byte_start = byte_cursor
        byte_cursor += len(text[start:end].encode('utf-8'))
        char_cursor = end
        yaml_lines.append(f'  - FilePath: "{target}"')
        yaml_lines.append(f'    Offset: {byte_start}')
        yaml_lines.append(f'    Length: {byte_cursor - byte_start}')
        yaml_lines.append("    ReplacementText: ''")
    yaml_text = '\n'.join(yaml_lines) + '\n'

    workdir = tempfile.mkdtemp(prefix='dotlogs-')
    try:
        yaml_path = os.path.join(workdir, 'replacements.yaml')
        with open(yaml_path, 'w', encoding='utf-8', newline='') as handle:
            handle.write(yaml_text)
        completed = subprocess.run(
            [tool, workdir],
            capture_output=True, text=True, encoding='utf-8', errors='replace')
        if completed.returncode != 0:
            print('warning: clang-apply-replacements failed:')
            print((completed.stderr or completed.stdout).strip()[:2000])
            return False
        return True
    finally:
        shutil.rmtree(workdir, ignore_errors=True)


def main(argv):
    args = [a for a in argv[1:] if not a.startswith('--')]
    use_clang = '--no-clang' not in argv
    if len(args) != 2:
        print(__doc__)
        return 2
    src, dst = args

    original = read_normalized(src)
    edits, whole_line, inline = plan_edits(original)
    if not edits:
        print(f'error: no Wh_Log(L"."); statement found in {src}', file=sys.stderr)
        return 1

    expected = splice(original, edits)

    write_normalized(dst, original)
    clang_ok = apply_with_clang(dst, original, edits) if use_clang else False
    actual = read_normalized(dst)

    if clang_ok and actual != expected:
        print('warning: clang-apply-replacements output differs from verified '
              'splice; keeping the splice result')
        clang_ok = False
    if not clang_ok:
        write_normalized(dst, expected)
        actual = read_normalized(dst)

    if actual != expected:
        print('error: cleaned output does not match the verified splice result',
              file=sys.stderr)
        return 1
    remaining = len(LOG_RE.findall(actual))
    if remaining:
        print(f'error: {remaining} marker(s) survived in {dst}', file=sys.stderr)
        return 1

    blank_before = sum(1 for line in original.split('\n') if line.strip() == '')
    blank_after = sum(1 for line in actual.split('\n') if line.strip() == '')
    print(f'cleaned {src} -> {dst}')
    print(f'  removed statements : {len(edits)} '
          f'(whole line {whole_line}, inline {inline})')
    print(f'  applied with       : '
          f'{"clang-apply-replacements" if clang_ok else "verified splice"}')
    print(f'  lines              : '
          f'{len(original.split(chr(10)))} -> {len(actual.split(chr(10)))}')
    print(f'  blank-ish lines     : {blank_before} -> {blank_after}')
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
