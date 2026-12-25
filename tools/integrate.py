"""Integrate a worker branch into the current branch (main) by replaying, not merging.

Renames touch many files (asm baselines call functions by name), so plain git merges of parallel
branches conflict constantly. Instead:
  1. src/ and libs/ files the worker really edited are taken from the branch (each worker owns its
     files); files the branch changed only through its renames keep main's version; if main changed
     a taken file by more than renames since the fork, a 3-way merge is attempted;
  2. include/ and docs/ files and config/*/arm9/delinks.txt are 3-way merged (git merge-file);
     symbols.txt, relocs.txt and tools/ files are taken from the branch when main left them alone
     since the fork (else: symbols.txt relies on the replay, the others are reported as conflicts);
  3. renames logged on the branch (config/<ver>/renames.txt) are replayed over the whole tree, and
     renames logged on main since the fork are replayed too (so the taken files see them);
  4. the ROM is rebuilt and must match; then everything is committed.
Other changes on the branch are listed but not applied.

usage: python tools/integrate.py BRANCH [--version eur] [--no-commit]
"""
import argparse
import re
import subprocess
import sys
from pathlib import Path

from paths import REPO


def git(*args, check=True, text=True) -> str:
    return subprocess.run(["git", *args], cwd=REPO, capture_output=True, text=text, check=check).stdout


def show(rev: str, path: str):
    r = subprocess.run(["git", "show", f"{rev}:{path}"], cwd=REPO, capture_output=True)
    return r.stdout if r.returncode == 0 else None


def merge3(path: str, base: str, theirs: str) -> bool:
    """3-way merge branch version into the working file. Returns False on conflict."""
    tmp = REPO / "build" / "integrate"
    tmp.mkdir(parents=True, exist_ok=True)
    b, t = tmp / "base", tmp / "theirs"
    b.write_bytes(show(base, path) or b"")
    t.write_bytes(show(theirs, path) or b"")
    mine = REPO / path
    if not mine.exists():
        mine.parent.mkdir(parents=True, exist_ok=True)
        mine.write_bytes(b"")
    # notes appended to the same docs/*.md by two batches: keep both sides instead of conflicting
    union = ["--union"] if path.startswith("docs/") and path.endswith(".md") else []
    r = subprocess.run(["git", "merge-file", *union, str(mine), str(b), str(t)], cwd=REPO)
    return r.returncode == 0


def apply_renames(text: bytes, lines: list[str]) -> bytes:
    """What tools/rename.py would make of `text` (same rules), applied in order."""
    from rename import final_mapping, rename_text
    pairs = [tuple(l.split()[:2]) for l in lines
             if len(l.split()) >= 2 and not l.startswith(("+ ", "fold "))]
    s = text.decode("utf-8", errors="surrogateescape")
    return rename_text(s, final_mapping(pairs)).encode("utf-8", errors="surrogateescape")


def renames_between(rev_a: str, rev_b: str, version: str) -> list[str]:
    path = f"config/{version}/renames.txt"
    a = (show(rev_a, path) or b"").decode().splitlines()
    b = (show(rev_b, path) or b"").decode().splitlines()
    return b[len(a):] if b[:len(a)] == a else [l for l in b if l not in set(a)]


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("branch")
    ap.add_argument("--version", default="eur")
    ap.add_argument("--no-commit", action="store_true")
    a = ap.parse_args()

    if git("status", "--porcelain", "--untracked-files=no", "--", "src", "libs", "include", "config", "tools").strip():
        sys.exit("src/libs/include/config/tools have uncommitted changes; commit or stash them first")
    base = git("merge-base", "HEAD", a.branch).strip()
    changed = [l.split("\t") for l in git("diff", "--name-status", "--no-renames", base, a.branch).splitlines()]
    renames_file = f"config/{a.version}/renames.txt"
    delinks = f"config/{a.version}/arm9/delinks.txt"
    main_changed = set(git("diff", "--name-only", base, "HEAD").split())
    branch_renames = renames_between(base, a.branch, a.version)
    main_renames = renames_between(base, "HEAD", a.version)

    conflicts, skipped, taken = [], [], []
    rename_only = 0
    for status, path in changed:
        if path.startswith(("src/", "libs/")):
            base_t, branch_t = show(base, path), show(a.branch, path)
            if status == "D":
                (REPO / path).unlink(missing_ok=True)
            elif base_t is not None and apply_renames(base_t, branch_renames) == branch_t:
                rename_only += 1  # only the branch's renames touched it: main's version + replay
                continue
            elif path not in main_changed or (
                    base_t is not None and (REPO / path).exists()
                    and apply_renames(base_t, main_renames) == (REPO / path).read_bytes()):
                # main changed it at most by renames (replayed below): the worker's version wins
                (REPO / path).parent.mkdir(parents=True, exist_ok=True)
                (REPO / path).write_bytes(branch_t)
            elif not merge3(path, base, a.branch):
                conflicts.append(path)
            taken.append(path)
        elif path.startswith(("include/", "docs/")) and not path.endswith((".png", ".bin")) or path == delinks:
            if status == "D":
                (REPO / path).unlink(missing_ok=True)
            elif not merge3(path, base, a.branch):
                conflicts.append(path)
            taken.append(path)
        elif path == renames_file:
            continue  # replayed below
        elif path.endswith(("symbols.txt", "relocs.txt")) or path.startswith("tools/"):
            if path not in main_changed:
                # main left it alone since the fork: the branch's version is exact (data passes add and
                # fold symbols and rewrite relocs; the rename replay below is idempotent on top of it)
                if status == "D":
                    (REPO / path).unlink(missing_ok=True)
                else:
                    (REPO / path).parent.mkdir(parents=True, exist_ok=True)
                    (REPO / path).write_bytes(show(a.branch, path))
                taken.append(path)
            elif path.endswith("symbols.txt"):
                continue  # both changed it: rely on replaying the renames
            else:
                conflicts.append(path)  # both changed relocs.txt or a tool: merge by hand
        else:
            skipped.append(f"{status} {path}")

    replay = REPO / "build" / "integrate" / "replay.txt"
    replay.parent.mkdir(parents=True, exist_ok=True)
    # main's renames first (bring the taken files up to date), then the branch's
    replay.write_text("\n".join(main_renames + branch_renames) + "\n", newline="\n")
    subprocess.run([sys.executable, str(REPO / "tools" / "rename.py"), "--replay", str(replay)], cwd=REPO,
                   check=True)
    if branch_renames:
        with open(REPO / renames_file, "a", newline="\n") as f:
            f.write("\n".join(branch_renames) + "\n")

    print(f"taken/merged {len(taken)} file(s), {rename_only} rename-only file(s) left to replay, "
          f"replayed {len(branch_renames)} branch rename(s)")
    for s in skipped:
        print("not applied:", s)
    if conflicts:
        print("CONFLICTS (resolve, then build and commit by hand):", *conflicts, sep="\n  ")
        return 1

    subprocess.run([sys.executable, str(REPO / "configure.py"), "--version", a.version], cwd=REPO, check=True)
    r = subprocess.run([sys.executable, str(REPO / "tools" / "build.py")], cwd=REPO, capture_output=True, text=True)
    tail = (r.stdout + r.stderr).strip().splitlines()[-3:]
    print("\n".join(tail))
    if r.returncode != 0:
        print("BUILD FAILED: nothing committed; inspect and fix, or `git checkout . && git clean -fd src libs`")
        return 1
    if not a.no_commit:
        git("add", "-A", "src", "libs", "include", "config", "docs", "tools")
        git("commit", "-q", "-m", f"Integrate {a.branch}")
        print("committed")
    return 0


if __name__ == "__main__":
    sys.exit(main())
