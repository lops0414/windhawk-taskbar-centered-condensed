"""Regenerate dependencies/patches/*.wh.cpp.patch as small as possible.

What is compared here is not text but code: hunks whose token stream is already
identical on both sides are formatting, comments or placeholder debug logs and
are therefore *not* put into the patch.  The generated mod is then allowed to
keep the upstream formatting in unchanged regions, which is what keeps the patch
limited to the real changes.

The "before" state is rendered with exactly the code path the generator uses
(download -> generic renames -> injected mod-parts -> assembler substitutions),
so a patch is always expressed against the bytes the generator actually writes.

Two ways to say what the "after" state should be:

* default - the current ``dependencies/modified-dependencies/*.wh.cpp`` files.
  Use this after editing a generated mod by hand: the edit becomes the patch
  instead of being silently thrown away by the next generator run.
* ``--reference <clean-target.cpp>`` - the mod that is actually in use, sliced
  out of the assembled reference.  Use this after changing the upstream pin or
  when re-deriving everything from scratch.

Every run self-checks: the hunks it wants to write must be applicable to the
"before" file with ``git apply --check`` and must reproduce a token-identical
file.

Usage:
    python tools/make_patch.py [--write]
    python tools/make_patch.py [--write] --reference <clean-reference.cpp>
"""

import difflib
import os
import re
import shutil
import subprocess
import sys
import tempfile

REPO_ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PATCH_DIR = os.path.join(REPO_ROOT, 'dependencies', 'patches')
MODIFIED_DIR = os.path.join('dependencies', 'modified-dependencies')
CONTEXT = 3

sys.path.insert(0, REPO_ROOT)
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from dependencies import main as dep_main  # noqa: E402
from cxx_tokens import token_squash  # noqa: E402


def read_text(path):
    with open(path, 'rb') as handle:
        data = handle.read()
    return data.decode('utf-8-sig').replace('\r\n', '\n').replace('\r', '\n')


def before_content(mod):
    """The file content the generator produces before the patch is applied."""
    return mod.render_before_patch()


def current_relative(mod):
    """Repository-relative path of the generated file for this mod."""
    relative = os.path.join(
        MODIFIED_DIR, f'{mod.injection_order}_{mod.url.split("/")[-1]}')
    return relative.replace('\\', '/')


def current_path(mod):
    return os.path.join(REPO_ROOT, current_relative(mod).replace('/', os.sep))


def locate(lines, probes, cursor):
    """Index of the first line of a probe sequence, matching on stripped text."""
    for index in range(cursor, len(lines)):
        if lines[index].strip() != probes[0]:
            continue
        found = []
        scan = index
        while scan < min(len(lines), index + 40):
            if lines[scan].strip():
                found.append(lines[scan].strip())
                if len(found) == len(probes):
                    break
            scan += 1
        if found == probes:
            return index
    return None


def reference_sections(mods, reference_path):
    """Slice each dependency mod's section out of the assembled reference."""
    lines = read_text(reference_path).split('\n')
    art_starts = []
    cursor = 0
    for mod in mods:
        banner = dep_main.generate_slash_block(mod.name).split('\n')[0].strip()
        index = locate(lines, [banner], cursor)
        if index is None:
            raise SystemExit(f'could not find the {mod.name} banner in {reference_path}')
        art_starts.append(index)
        cursor = index + 1

    ascii_part = os.path.join(REPO_ROOT, 'mod-parts', 'ascii-art-and-imports.cpp')
    probes = [line.strip() for line in read_text(ascii_part).split('\n') if line.strip()][:2]
    tail = locate(lines, probes, art_starts[-1] + 1)
    if tail is None:
        raise SystemExit('could not find the mod-parts section in the reference')

    sections = []
    for position, _mod in enumerate(mods):
        start = art_starts[position]
        end = art_starts[position + 1] if position + 1 < len(art_starts) else tail
        sections.append('\n'.join(lines[start:end]))
    return sections


def semantic_hunks(before_lines, after_lines):
    """Non-equal opcodes whose token stream really differs."""
    matcher = difflib.SequenceMatcher(None, before_lines, after_lines, autojunk=False)
    ops = matcher.get_opcodes()
    kept = []
    skipped = 0
    for op in ops:
        tag, i1, i2, j1, j2 = op
        if tag == 'equal':
            continue
        if token_squash('\n'.join(before_lines[i1:i2])) == \
                token_squash('\n'.join(after_lines[j1:j2])):
            skipped += 1
            continue
        kept.append(op)
    return ops, kept, skipped


def group_hunks(ops, kept):
    """Merge kept opcodes that are close enough to share one hunk."""
    groups = []
    previous = None
    for op in kept:
        if previous is not None:
            gap = op[1] - previous[2]
            if 0 <= gap <= CONTEXT * 2:
                groups[-1].append(op)
                previous = op
                continue
        groups.append([op])
        previous = op
    return groups


def render_hunks(ops, groups, before_lines, after_lines, relative):
    body = []
    for group in groups:
        first = group[0]
        last = group[-1]
        start = max(0, first[1] - CONTEXT)
        end = min(len(before_lines), last[2] + CONTEXT)
        old_start = start + 1
        old_count = end - start
        new_start = first[3] - (first[1] - start) + 1
        new_count = old_count
        for op in group:
            tag, i1, i2, j1, j2 = op
            new_count += (j2 - j1) - (i2 - i1)
        body.append(f'@@ -{old_start},{old_count} +{new_start},{new_count} @@')
        cursor = start
        for op in group:
            tag, i1, i2, j1, j2 = op
            while cursor < i1:
                body.append(' ' + before_lines[cursor])
                cursor += 1
            if tag in ('delete', 'replace'):
                for line in before_lines[i1:i2]:
                    body.append('-' + line)
            if tag in ('insert', 'replace'):
                for line in after_lines[j1:j2]:
                    body.append('+' + line)
            cursor = i2
        while cursor < end:
            body.append(' ' + before_lines[cursor])
            cursor += 1
    header = [f'diff --git a/{relative} b/{relative}',
              f'--- a/{relative}',
              f'+++ b/{relative}']
    return '\n'.join(header + body) + '\n'


def verify_patch(before_text, patch_text, relative, expected_after):
    """git apply --check, plus a token comparison of the resulting file."""
    scratch = tempfile.mkdtemp(prefix='patch-check-')
    try:
        target = os.path.join(scratch, relative.replace('/', os.sep))
        os.makedirs(os.path.dirname(target), exist_ok=True)
        with open(target, 'w', encoding='utf-8', newline='\n') as handle:
            handle.write(before_text)
        patch_path = os.path.join(scratch, 'candidate.patch')
        with open(patch_path, 'w', encoding='utf-8', newline='\n') as handle:
            handle.write(patch_text)
        completed = subprocess.run(['git', '-c', 'apply.whitespace=nowarn', 'apply', '--check', patch_path],
                                   cwd=scratch, capture_output=True, text=True,
                                   encoding='utf-8', errors='replace')
        if completed.returncode != 0:
            return False, f'git apply --check failed: {completed.stderr.strip()[:400]}'
        subprocess.run(['git', '-c', 'apply.whitespace=nowarn', 'apply', patch_path], cwd=scratch, check=True)
        applied = read_text(target)
        if token_squash(applied) != token_squash(expected_after):
            return False, 'patched file is not token-identical to the reference'
        return True, ''
    finally:
        shutil.rmtree(scratch, ignore_errors=True)


def main(argv):
    write = '--write' in argv
    use_reference = '--reference' in argv
    reference_path = None
    for index, arg in enumerate(argv):
        if arg == '--reference' and index + 1 < len(argv):
            reference_path = argv[index + 1]
        elif arg.startswith('--reference='):
            reference_path = arg.split('=', 1)[1]
    if use_reference:
        if not reference_path:
            print('error: --reference needs a path, e.g. '
                  'python tools/restore_reference.py 9589213 '
                  'assembled-mod-used-clean.cpp --out tmp/reference.cpp',
                  file=sys.stderr)
            return 2
        if not os.path.isabs(reference_path):
            reference_path = os.path.normpath(os.path.join(REPO_ROOT, reference_path))
        if not os.path.exists(reference_path):
            print(f'error: missing reference: {reference_path}', file=sys.stderr)
            return 2

    mods = dep_main.build_mods()
    if use_reference:
        # Re-derive everything from the mod that is actually in use, ignoring any
        # scratch edit left in the generated files.
        sections = reference_sections(mods, reference_path)
        print(f'source of truth: {os.path.basename(reference_path)}')
    else:
        # Default: treat the current generated files as the intended result, so a
        # hand edit is captured instead of being silently thrown away.
        sections = []
        for mod in mods:
            path = current_path(mod)
            if not os.path.exists(path):
                print(f'error: missing generated mod: {path}', file=sys.stderr)
                return 2
            sections.append(read_text(path))
        print('source of truth: current dependencies/modified-dependencies/*.wh.cpp')
    os.makedirs(PATCH_DIR, exist_ok=True)
    failures = []

    for mod, section in zip(mods, sections):
        relative = current_relative(mod)
        before_text = before_content(mod)
        before_lines = before_text.split('\n')
        after_lines = section.split('\n')

        ops, kept, skipped = semantic_hunks(before_lines, after_lines)
        if not kept:
            failures.append(f'{relative}: no semantic difference to patch')
            continue
        groups = group_hunks(ops, kept)
        patch_text = render_hunks(ops, groups, before_lines, after_lines, relative)

        added = sum(1 for line in patch_text.split('\n')
                    if line.startswith('+') and not line.startswith('+++'))
        removed = sum(1 for line in patch_text.split('\n')
                      if line.startswith('-') and not line.startswith('---'))
        ok, reason = verify_patch(before_text, patch_text, relative, section)
        patch_name = os.path.basename(relative) + '.patch'
        print(f'{patch_name}: +{added} -{removed} lines, {len(groups)} hunks '
              f'({skipped} formatting-only hunks ignored)')
        if not ok:
            failures.append(f'{patch_name}: {reason}')
            continue
        if write:
            with open(os.path.join(PATCH_DIR, patch_name), 'w',
                      encoding='utf-8', newline='\n') as handle:
                handle.write(patch_text)
            print(f'  wrote {os.path.join("dependencies", "patches", patch_name)}')

    if failures:
        for failure in failures:
            print(f'error: {failure}', file=sys.stderr)
        return 1
    if not write:
        print('dry run: pass --write to rewrite the patch files')
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
