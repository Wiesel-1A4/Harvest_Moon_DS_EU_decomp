"""Locations of untracked assets.

Downloaded tools (tools/bin, tools/mwccarm) and the Ghidra export (build/ghidra_c) exist only in
the main checkout. Git worktrees use them from there by path - never via junctions/symlinks,
because `git worktree remove` and some recursive deletes follow links and wipe the target.
"""
import functools
import subprocess
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent


@functools.lru_cache(maxsize=None)
def main_root() -> Path:
    try:
        out = subprocess.run(["git", "rev-parse", "--path-format=absolute", "--git-common-dir"],
                             cwd=REPO, capture_output=True, text=True, check=True).stdout.strip()
        return Path(out).resolve().parent
    except (OSError, subprocess.CalledProcessError):
        return REPO


def tools_dir() -> Path:
    return main_root() / "tools"


def bin_path(name: str) -> Path:
    return tools_dir() / "bin" / name


def mwcc_dir(version: str) -> Path:
    return tools_dir() / "mwccarm" / version


def license_file() -> Path:
    return tools_dir() / "mwccarm" / "license.dat"


def ghidra_c_dir() -> Path:
    return main_root() / "build" / "ghidra_c"
