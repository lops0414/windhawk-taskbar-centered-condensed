"""Enable the repository pre-commit hook for this clone via local Git config only.

Usage: python tools/install_githooks.py
Sets core.hooksPath=.githooks in this repository's .git/config; no global config is touched.
"""
import subprocess
import sys
from pathlib import Path

HOOKS_PATH = ".githooks"


def _git(args, cwd):
    return subprocess.run(["git", *args], cwd=cwd, capture_output=True)


def _stderr_text(result):
    return result.stderr.decode("utf-8", errors="replace").strip() or "(no stderr)"


def main():
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")
    sys.stderr.reconfigure(encoding="utf-8", errors="replace")
    root_result = _git(["rev-parse", "--show-toplevel"], cwd=None)
    if root_result.returncode != 0:
        print(
            "install-githooks: not inside a Git worktree: " + _stderr_text(root_result),
            file=sys.stderr,
        )
        return 1
    root = Path(root_result.stdout.decode("utf-8", errors="replace").strip())
    hook = root / HOOKS_PATH / "pre-commit"
    checker = root / "tools" / "check_generated_commit.py"
    for required in (hook, checker):
        if not required.is_file():
            print(f"install-githooks: missing {required}; check out the full repository first", file=sys.stderr)
            return 1
    set_result = _git(["config", "--local", "core.hooksPath", HOOKS_PATH], cwd=root)
    if set_result.returncode != 0:
        print(
            "install-githooks: git config --local core.hooksPath failed: " + _stderr_text(set_result),
            file=sys.stderr,
        )
        return 1
    read_result = _git(["config", "--local", "--get", "core.hooksPath"], cwd=root)
    actual = read_result.stdout.decode("utf-8", errors="replace").strip()
    if read_result.returncode != 0 or actual != HOOKS_PATH:
        print(
            f"install-githooks: verification failed (expected {HOOKS_PATH}, got {actual!r}); "
            + _stderr_text(read_result),
            file=sys.stderr,
        )
        return 1
    print(f"install-githooks: core.hooksPath={actual} (repository-local) at {root}")
    print(f"install-githooks: pre-commit hook {hook}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
