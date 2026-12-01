"""Regenerate dependencies/patches/*.patch from the current dependency mods.

Each dependency mod is downloaded from a pinned upstream revision, its clashing
symbols are renamed and a section banner is prefixed; every remaining difference
- the injected mod-parts, the reference line layout, all hand edits - is carried
by a patch file.  This tool renders the "before" state with exactly the same
code path the generator uses, diffs it against the committed "after" file and
rewrites the header paths so ``git apply`` can apply the patch from the
repository root.

Run it after editing ``dependencies/modified-dependencies/*.wh.cpp`` by hand.

Usage:
    python tools/make_patch.py [--write]
"""

import os
import subprocess
import sys
import tempfile

REPO_ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PATCH_DIR = os.path.join(REPO_ROOT, 'dependencies', 'patches')
MODIFIED_DIR = os.path.join('dependencies', 'modified-dependencies')

sys.path.insert(0, REPO_ROOT)
from dependencies import main as dep_main  # noqa: E402


def before_content(mod):
    """The file content the generator produces before the patch is applied."""
    content = mod.download().strip()
    content = mod.apply_generic_renames(content)
    return dep_main.generate_slash_block(mod.name) + content


def rewrite_headers(diff_text, relative_path):
    """Point git-style diff headers at the repository-relative target path."""
    lines = []
    for line in diff_text.split('\n'):
        if line.startswith('diff --git '):
            lines.append(f'diff --git a/{relative_path} b/{relative_path}')
        elif line.startswith('--- '):
            lines.append(f'--- a/{relative_path}')
        elif line.startswith('+++ '):
            lines.append(f'+++ b/{relative_path}')
        else:
            lines.append(line)
    return '\n'.join(lines)


def build_patch(mod):
    relative = os.path.join(
        MODIFIED_DIR, f'{mod.injection_order}_{mod.url.split("/")[-1]}')
    relative = relative.replace('\\', '/')
    target = os.path.join(REPO_ROOT, relative.replace('/', os.sep))
    if not os.path.exists(target):
        raise SystemExit(f'missing generated mod: {target}')

    with tempfile.TemporaryDirectory(prefix='make-patch-') as workdir:
        before_path = os.path.join(workdir, os.path.basename(relative))
        with open(before_path, 'w', encoding='utf-8', newline='\n') as handle:
            handle.write(before_content(mod))
        completed = subprocess.run(
            ['git', 'diff', '--no-index', '--no-color', '--no-ext-diff',
             '--', before_path, target],
            capture_output=True, text=True, encoding='utf-8', errors='replace')
        if completed.returncode not in (0, 1):
            raise SystemExit(f'git diff failed for {relative}:\n{completed.stderr}')
        diff_text = completed.stdout

    patch_text = rewrite_headers(diff_text, relative)
    return relative, patch_text


def main(argv):
    write = '--write' in argv
    os.makedirs(PATCH_DIR, exist_ok=True)
    problems = []

    for mod in dep_main.build_mods():
        relative, patch_text = build_patch(mod)
        patch_name = os.path.basename(relative) + '.patch'
        patch_path = os.path.join(PATCH_DIR, patch_name)
        added = sum(1 for line in patch_text.split('\n')
                    if line.startswith('+') and not line.startswith('+++'))
        removed = sum(1 for line in patch_text.split('\n')
                      if line.startswith('-') and not line.startswith('---'))
        print(f'{patch_name}: {added} added, {removed} removed, '
              f'{len(patch_text.splitlines())} patch lines')
        if added + removed == 0:
            problems.append(f'{patch_name} is empty - {relative} matches the '
                            f'pristine upstream file, so the patch would be a no-op')
            continue
        if not write:
            continue
        with open(patch_path, 'w', encoding='utf-8', newline='\n') as handle:
            handle.write(patch_text)
        print(f'  wrote {os.path.relpath(patch_path, REPO_ROOT)}')

    if problems:
        for problem in problems:
            print(f'error: {problem}', file=sys.stderr)
        return 1
    if not write:
        print('dry run: pass --write to rewrite the patch files')
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
