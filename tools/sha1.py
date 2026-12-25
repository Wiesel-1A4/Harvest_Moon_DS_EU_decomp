"""Compare a file's SHA1 with the expected value; on success touch the stamp file.

usage: python tools/sha1.py <file> <expected_sha1> <stamp>
"""
import hashlib
import sys

path, expected, stamp = sys.argv[1], sys.argv[2].lower(), sys.argv[3]
with open(path, "rb") as f:
    actual = hashlib.sha1(f.read()).hexdigest()
if actual != expected:
    print(f"{path}: SHA1 MISMATCH\n  expected {expected}\n  actual   {actual}", file=sys.stderr)
    sys.exit(1)
print(f"{path}: OK ({actual})")
open(stamp, "w").close()
