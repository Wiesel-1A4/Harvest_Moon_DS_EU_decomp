"""Run a Metrowerks tool (mwccarm/mwldarm/mwasmarm) with the license file configured.

Without LM_LICENSE_FILE the FlexLM DLL waits on a hidden dialog and the tool hangs forever.

usage: python tools/mw.py [--dep <out.d>] <exe> [args...]

--dep: mwccarm -MD writes <source stem>.d into the current directory; move it to <out.d>.
"""
import os
import subprocess
import sys
from pathlib import Path

from paths import license_file

args = sys.argv[1:]
dep_out = None
if args[:1] == ["--dep"]:
    dep_out, args = args[1], args[2:]

env = dict(os.environ)
env["LM_LICENSE_FILE"] = str(license_file())
exe = os.path.abspath(args[0])  # CreateProcess rejects relative paths with forward slashes
code = subprocess.run([exe] + args[1:], env=env).returncode

if dep_out and "-c" in args:
    produced = Path(Path(args[args.index("-c") + 1]).stem + ".d")
    if produced.exists():
        os.replace(produced, dep_out)
sys.exit(code)
