"""Materialise a frozen reference file from git history.

The reference outputs are historical artefacts and are no longer kept in the
working tree.  Ask git for them by commit instead of relying on a path:

    python tools/restore_reference.py 9589213 assembled-mod-used.cpp
    python tools/restore_reference.py 9589213 assembled-mod-used-clean.cpp --out tmp/reference.cpp

Bytes are written verbatim (LF endings, no BOM), which PowerShell redirection
would break by re-encoding the stream to UTF-16.

Usage:
    python tools/restore_reference.py <commit> <path-in-repo> [--out <file>]
Exit codes: 0 written, 1 git could not read the object, 2 usage error.
"""

import os
import subprocess
import sys

DEFAULT_OUT_DIR = os.path.join('tmp')


def parse_args(argv):
    positional = []
    out_path = None
    index = 1
    while index < len(argv):
        arg = argv[index]
        if arg == '--out':
            if index + 1 < len(argv):
                out_path = argv[index + 1]
            index += 2
            continue
        if arg.startswith('--out='):
            out_path = arg.split('=', 1)[1]
            index += 1
            continue
        if arg.startswith('-'):
            index += 1
            continue
        positional.append(arg)
        index += 1
    return positional, out_path


def main(argv):
    positional, out_path = parse_args(argv)
    if len(positional) != 2:
        print(__doc__)
        return 2
    commit, repo_path = positional

    completed = subprocess.run(
        ['git', 'show', f'{commit}:{repo_path}'],
        capture_output=True)
    if completed.returncode != 0 or not completed.stdout:
        message = completed.stderr.decode('utf-8', 'replace').strip()
        print(f'error: git could not read {commit}:{repo_path}\n{message}',
              file=sys.stderr)
        return 1

    if out_path is None:
        os.makedirs(DEFAULT_OUT_DIR, exist_ok=True)
        out_path = os.path.join(DEFAULT_OUT_DIR, os.path.basename(repo_path))

    os.makedirs(os.path.dirname(out_path) or '.', exist_ok=True)
    with open(out_path, 'wb') as handle:
        handle.write(completed.stdout)
    print(f'wrote {out_path} ({len(completed.stdout)} bytes) from {commit}:{repo_path}')
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
