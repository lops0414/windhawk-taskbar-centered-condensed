"""Pre-commit gate: staged assembled-mod.cpp must match a fresh generator run on the staged index.

The generator runs inside a throwaway checkout of the full index, never in the caller's worktree.
Exit codes: 0 = pass, 1 = reject (mismatch, missing artifact, generator timeout/failure, gate error).

Usage: python tools/check_generated_commit.py
Environment:
  WIN_DOCK_GENERATOR_TIMEOUT  generator timeout in seconds (default: 300)
"""
import hashlib
import math
import os
import subprocess
import sys
import tempfile
from pathlib import Path

GENERATOR_NAME = "assemble-mod.py"
ARTIFACT_NAME = "assembled-mod.cpp"
DEFAULT_GENERATOR_TIMEOUT = 300.0
SUMMARY_LIMIT = 4000
GIT_LOCATION_ENV = (
    "GIT_DIR",
    "GIT_WORK_TREE",
    "GIT_INDEX_FILE",
    "GIT_COMMON_DIR",
    "GIT_OBJECT_DIRECTORY",
    "GIT_ALTERNATE_OBJECT_DIRECTORIES",
    "GIT_PREFIX",
    "GIT_NAMESPACE",
    "GIT_CEILING_DIRECTORIES",
)
FIX_ADVICE = """\
Fix (run from the repository worktree):
  python assemble-mod.py
  git add assembled-mod.cpp
  git commit
Stage any other regenerated tracked outputs as well (for example README.md,
dependencies/modified-dependencies/*.wh.cpp, mod-parts/mod-build-version.txt).
The gate regenerates from the staged index snapshot, not from the worktree, so make sure
the worktree holds the source changes that are staged when you run the generator."""


class GateError(Exception):
    """Expected rejection or gate failure carrying the message to print."""

    def __init__(self, title, body, advice=True):
        super().__init__(body)
        self.title = title
        self.body = body
        self.advice = advice


def _sha256(data):
    return hashlib.sha256(data).hexdigest()


def _decode(data):
    if not data:
        return ""
    return data.decode("utf-8", errors="replace")


def _tail(text, limit=SUMMARY_LIMIT):
    text = text.rstrip()
    if len(text) <= limit:
        return text
    return "...[truncated]...\n" + text[-limit:].rstrip()


def _format_output(stdout, stderr):
    out = _tail(_decode(stdout)) or "(empty)"
    err = _tail(_decode(stderr)) or "(empty)"
    return (
        "--- generator stdout (tail) ---\n"
        + out
        + "\n--- generator stderr (tail) ---\n"
        + err
    )


def _run_git(args, cwd):
    return subprocess.run(["git", *args], cwd=cwd, capture_output=True)


def _repo_root():
    result = _run_git(["rev-parse", "--show-toplevel"], cwd=None)
    if result.returncode != 0:
        raise GateError(
            "GATE ERROR (not a Git worktree)",
            "  git rev-parse --show-toplevel failed with exit code "
            f"{result.returncode}: {_decode(result.stderr).strip() or '(no stderr)'}",
            advice=False,
        )
    root = _decode(result.stdout).strip()
    if not root:
        raise GateError(
            "GATE ERROR (not a Git worktree)",
            "  git rev-parse --show-toplevel returned an empty path",
            advice=False,
        )
    return Path(root).resolve()


def _generator_timeout():
    raw = os.environ.get("WIN_DOCK_GENERATOR_TIMEOUT")
    if raw is None or not raw.strip():
        return DEFAULT_GENERATOR_TIMEOUT
    try:
        timeout = float(raw)
    except ValueError:
        raise GateError(
            "GATE ERROR (invalid generator timeout)",
            f"  WIN_DOCK_GENERATOR_TIMEOUT={raw!r} is not a number of seconds",
            advice=False,
        )
    if not math.isfinite(timeout) or timeout <= 0:
        raise GateError(
            "GATE ERROR (invalid generator timeout)",
            f"  WIN_DOCK_GENERATOR_TIMEOUT={raw!r} must be a positive finite number of seconds",
            advice=False,
        )
    return timeout


def _read_staged_artifact(repo_root):
    result = _run_git(["cat-file", "blob", f":{ARTIFACT_NAME}"], cwd=repo_root)
    if result.returncode != 0:
        raise GateError(
            "REJECT (missing staged artifact)",
            f"  cannot read '{ARTIFACT_NAME}' from the index with "
            f"`git cat-file blob :{ARTIFACT_NAME}`\n"
            f"  git exit code: {result.returncode}\n"
            f"  git stderr: {_decode(result.stderr).strip() or '(empty)'}",
        )
    return result.stdout


def _export_index_snapshot(repo_root, snapshot_root):
    try:
        snapshot_root.relative_to(repo_root)
    except ValueError:
        pass
    else:
        raise GateError(
            "GATE ERROR (unsafe snapshot location)",
            f"  temporary snapshot {snapshot_root} resolved inside the worktree {repo_root}",
            advice=False,
        )
    prefix = snapshot_root.as_posix().rstrip("/") + "/"
    result = _run_git(["checkout-index", "--all", f"--prefix={prefix}"], cwd=repo_root)
    if result.returncode != 0:
        raise GateError(
            "GATE ERROR (index export failed)",
            "  `git checkout-index --all --prefix=<temp>/` failed\n"
            f"  git exit code: {result.returncode}\n"
            f"  git stdout: {_tail(_decode(result.stdout)) or '(empty)'}\n"
            f"  git stderr: {_tail(_decode(result.stderr)) or '(empty)'}",
            advice=False,
        )
    generator = snapshot_root / GENERATOR_NAME
    if not generator.is_file():
        raise GateError(
            "GATE ERROR (missing generator in index)",
            f"  {GENERATOR_NAME} is not present in the staged index snapshot",
            advice=False,
        )
    return generator


def _generator_env(snapshot_root):
    env = os.environ.copy()
    for name in GIT_LOCATION_ENV:
        env.pop(name, None)
    env["GIT_CEILING_DIRECTORIES"] = snapshot_root.parent.as_posix()
    env["PYTHONIOENCODING"] = "utf-8"
    env["PYTHONDONTWRITEBYTECODE"] = "1"
    return env


def _run_generator(generator, snapshot_root, timeout):
    env = _generator_env(snapshot_root)
    command = [sys.executable, str(generator)]
    context = (
        f"  generator command: {sys.executable} {generator}\n"
        f"  snapshot cwd: {snapshot_root}\n"
        f"  timeout: {timeout:g}s"
    )
    try:
        result = subprocess.run(
            command,
            cwd=snapshot_root,
            env=env,
            capture_output=True,
            timeout=timeout,
        )
    except subprocess.TimeoutExpired as error:
        raise GateError(
            "REJECT (generator TIMEOUT)",
            f"{context}\n  generator did not finish within {timeout:g}s\n"
            + _format_output(error.stdout, error.stderr),
        )
    except OSError as error:
        raise GateError(
            "GATE ERROR (generator launch failed)",
            f"{context}\n  could not start generator: {error}",
            advice=False,
        )
    if result.returncode != 0:
        raise GateError(
            "REJECT (generator FAILED)",
            f"{context}\n  generator exit code: {result.returncode}\n"
            + _format_output(result.stdout, result.stderr),
        )
    generated_path = snapshot_root / ARTIFACT_NAME
    if not generated_path.is_file():
        raise GateError(
            "REJECT (generator produced no artifact)",
            f"{context}\n  generator exited 0 but did not write {ARTIFACT_NAME}\n"
            + _format_output(result.stdout, result.stderr),
        )
    try:
        return generated_path.read_bytes()
    except OSError as error:
        raise GateError(
            "GATE ERROR (cannot read generated artifact)",
            f"{context}\n  cannot read {generated_path}: {error}",
            advice=False,
        )


def _print_reject(error):
    lines = [
        f"pre-commit generated-artifact gate: {error.title}",
        error.body.rstrip(),
    ]
    if error.advice:
        lines.extend(["", FIX_ADVICE])
    print("\n".join(lines), file=sys.stderr)


def main():
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")
    sys.stderr.reconfigure(encoding="utf-8", errors="replace")
    try:
        repo_root = _repo_root()
        staged_bytes = _read_staged_artifact(repo_root)
        staged_sha = _sha256(staged_bytes)
        timeout = _generator_timeout()
        with tempfile.TemporaryDirectory(prefix="windock-precommit-") as temp_dir:
            snapshot_root = Path(temp_dir).resolve()
            generator = _export_index_snapshot(repo_root, snapshot_root)
            generated_bytes = _run_generator(generator, snapshot_root, timeout)
        generated_sha = _sha256(generated_bytes)
        if staged_sha != generated_sha:
            raise GateError(
                "REJECT (staged assembled-mod.cpp does not match generator output)",
                f"  staged index blob sha256:      {staged_sha} ({len(staged_bytes)} bytes)\n"
                f"  regenerated from index sha256: {generated_sha} ({len(generated_bytes)} bytes)\n"
                f"  staged bytes source: `git cat-file blob :{ARTIFACT_NAME}`\n"
                f"  generated bytes source: fresh `{GENERATOR_NAME}` run on a "
                "`git checkout-index --all` snapshot of the index",
            )
    except GateError as error:
        _print_reject(error)
        return 1
    print("pre-commit generated-artifact gate: PASS")
    print(f"  staged assembled-mod.cpp sha256:      {staged_sha}")
    print(f"  regenerated assembled-mod.cpp sha256: {generated_sha}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
