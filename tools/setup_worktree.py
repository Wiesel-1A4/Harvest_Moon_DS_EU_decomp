"""Make a git worktree buildable: copy the ROM extract from the main checkout.

Tools (tools/bin, tools/mwccarm) and the Ghidra export are used from the main checkout by path
(see tools/paths.py), so nothing else is needed. Never use junctions/symlinks for these folders:
`git worktree remove` follows them and deletes the main checkout's files.

usage (inside the worktree): python tools/setup_worktree.py
remove a worktree afterwards with: git worktree remove --force <path>
"""
import shutil
import sys

from paths import REPO, main_root


def main() -> int:
    main = main_root()
    if main == REPO:
        print("this is the main checkout; nothing to do")
        return 0
    src, dst = main / "extract", REPO / "extract"
    if dst.is_symlink() or (dst.exists() and dst.is_dir() and not any(dst.iterdir())):
        sys.exit(f"{dst} is a link or empty placeholder; remove it with `cmd /c rmdir` first")
    if dst.exists():
        print("extract/ already present")
    else:
        shutil.copytree(src, dst)
        print(f"copied extract/ from {main}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
