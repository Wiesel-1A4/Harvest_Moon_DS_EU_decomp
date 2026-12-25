"""Compile / assemble reference library sources into ELF objects for signature matching.

Reference repos are expected (shallow clones) in external/refs/ (not in git):
  pokediamond         https://github.com/pret/pokediamond      NitroSDK 3.2 C, MSL/NNS/runtime asm   -> pd_sdk pd_msl pd_nns pd_asm
  ntrtwl-NitroSDK     https://github.com/ntrtwl/NitroSDK       NitroSDK 4.2 C reconstruction       -> ntr_sdk
  ntrtwl-NitroSystem  https://github.com/ntrtwl/NitroSystem    NitroSystem 071126 C reconstruction -> ntr_nns
  st                  https://github.com/zeldaret/st (sparse: config libs tools)  MSL C sources -> st_msl

usage:
  python tools/sdk_id/build_refs.py pd_asm pd_msl pd_nns ntr_nns              # default compiler of each set
  python tools/sdk_id/build_refs.py pd_sdk ntr_sdk --cc 2.0/base --tag 20base # -> refs/pd_sdk.20base, ...
  python tools/sdk_id/build_refs.py pd_sdk --cc 2.0/base --tag x --extra=-O4,s
Objects go to build/sdk_id/refs/<set>[.<tag>]/<file>.o (ntrtwl objects are named <lib>_<file>.o).
"""
import argparse
import os
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from common import BUILD, REFS, ROOT  # noqa: E402

MW = ROOT / "tools" / "mw.py"
PD = REFS / "pokediamond" / "arm9"
NTR = REFS / "ntrtwl-NitroSDK"
ST = REFS / "st"  # https://github.com/zeldaret/st (sparse: config, libs, tools)
ST_CFLAGS = ["-O4,p", "-enum", "int", "-char", "signed", "-str", "reuse", "-proc", "arm946e", "-gccext,on", "-fp", "soft",
             "-inline", "noauto", "-lang=c++", "-Cpp_exceptions", "off", "-RTTI", "off", "-interworking", "-w", "off",
             "-sym", "on", "-gccinc", "-msgstyle", "gcc", "-ipa", "file"]
NNS = REFS / "ntrtwl-NitroSystem"  # https://github.com/ntrtwl/NitroSystem (NitroSystem 071126 C reconstruction)
STUBINC = Path(__file__).resolve().parent / "stubinc"  # minimal std headers for the ntrtwl sources

PD_INC = ["-i", "../include", "-ir", "../include-mw", "-ir", "lib/MSL_C/include", "-ir", "lib/libnns/include",
          "-ir", "lib/NitroSDK/include"]
PD_CFLAGS = ["-O4,p", "-sym", "on", "-gccext,on", "-proc", "arm946e", "-msgstyle", "gcc", "-gccinc", "-fp", "soft",
             "-lang", "c99", "-Cpp_exceptions", "off", "-inline", "on,noauto", "-interworking", "-DFS_IMPLEMENT",
             "-enum", "int", "-DDIAMOND", "-DENGLISH", "-w", "off"]
PD_ASFLAGS = ["-proc", "arm5te", "-g", "-i", "../include", "-i", "..", "-i", ".", "-DDIAMOND", "-DENGLISH"]

ASM_PREFIXES = ("MSL_", "RUNTIME_", "NNS_", "CTRDG_", "DGT_", "RTC_", "SPI_", "STD_", "WM_", "CPS_", "SOC_",
                "SSL_", "WCM_", "DWC_", "libVCT")

NTR_DEFS = ["-DSDK_CW_FORCE_EXPORT_SUPPORT", "-DSDK_TS", "-DSDK_4M", "-DSDK_ARM9", "-DSDK_CW", "-DSDK_FINALROM",
            "-DSDK_CODE_ARM", "-DSDK_TEG_EXCLUDED", "-DNNS_FINALROM"]
NTR_CFLAGS = ["-O4,p", "-proc", "arm946e", "-enum", "int", "-lang", "c99", "-Cpp_exceptions", "off", "-gccext,on",
              "-msgstyle", "gcc", "-interworking", "-inline", "on,noauto", "-char", "signed", "-fp", "soft",
              "-w", "off", "-sym", "on"]


def ref_sets():
    """name -> (cwd, [(src, kind)], default cc, base flags)"""
    sets = {}
    sets["pd_sdk"] = (PD, [(p, "c") for p in sorted((PD / "lib/NitroSDK/src").glob("*.c"))], "1.2/sp2p3",
                      PD_CFLAGS + PD_INC)
    sets["pd_msl"] = (PD, [(p, "c") for p in sorted((PD / "lib/MSL_C/src").glob("*.c"))], "2.0/sp1",
                      PD_CFLAGS + ["-ipa", "file"] + PD_INC)
    sets["pd_nns"] = (PD, [(p, "c") for p in sorted((PD / "lib/libnns/src").glob("*.c"))], "1.2/sp3",
                      PD_CFLAGS + PD_INC)
    asm = [p for p in sorted((PD / "asm").glob("*.s")) if p.name.startswith(ASM_PREFIXES)]
    asm += [PD / "lib/syscall/_svc_mw.s"]
    sets["pd_asm"] = (PD, [(p, "s") for p in asm], "2.0/sp1", PD_ASFLAGS)
    if NTR.exists():
        # fx_const.h is generated (python -I gen/nitro/fx/gen_fx_const.py gen/nitro/fx/fx_const.csv <out>)
        gen = BUILD / "ntr_gen" / "nitro" / "fx" / "fx_const.h"
        if not gen.exists():
            gen.parent.mkdir(parents=True, exist_ok=True)
            subprocess.run([sys.executable, "-I", str(NTR / "gen/nitro/fx/gen_fx_const.py"),
                            str(NTR / "gen/nitro/fx/fx_const.csv"), str(gen)], check=True)
        incs = ["-gccinc", "-i", str(BUILD / "ntr_gen"), "-i", "include", "-i", str(STUBINC)]
        for d in [str(p.relative_to(NTR)) for p in sorted(NTR.glob("libraries/*/include"))]:
            incs += ["-i", d.replace("\\", "/")]
        srcs = []
        for p in sorted(NTR.glob("libraries/*/src/*.c")):
            srcs.append((p, "c"))
        for p in sorted(NTR.glob("libraries/*/src/ARM9/*.c")):
            srcs.append((p, "c"))
        sets["ntr_sdk"] = (NTR, srcs, "2.0/sp1p5", NTR_CFLAGS + NTR_DEFS + incs)
    if ST.exists():
        # zeldaret/st MSL C sources (written to match a newer MSL; used here only to identify the MSL compiler)
        srcs = [(p, "c") for p in sorted((ST / "libs/c/src").rglob("*.c"))]
        sets["st_msl"] = (ST, srcs, "2.0/sp1", ST_CFLAGS + ["-i", "libs/c/include", "-i", "include"])
    if NTR.exists() and NNS.exists():
        incs = ["-gccinc", "-i", "include", "-i", str(BUILD / "ntr_gen"), "-i", str(NTR / "include"),
                "-i", str(STUBINC)]
        srcs = [(p, "c") for lib in ("fnd", "snd") for p in sorted(NNS.glob(f"libraries/{lib}/src/*.c"))]
        sets["ntr_nns"] = (NNS, srcs, "1.2/sp3", NTR_CFLAGS + NTR_DEFS + incs)
    return sets


def obj_stem(src: Path) -> str:
    """Object name; ntrtwl sources (libraries/<lib>/src/x.c) get '<lib>_' prefixed unless already there."""
    parts = src.parts
    if "libraries" in parts:
        lib = parts[parts.index("libraries") + 1]
        if not src.stem.lower().startswith(lib.lower()):
            return f"{lib}_{src.stem}"
    return src.stem


def build_one(cwd, src, kind, cc, flags, out):
    exe = ROOT / "tools" / "mwccarm" / cc / ("mwccarm.exe" if kind == "c" else "mwasmarm.exe")
    rel = os.path.relpath(src, cwd).replace("\\", "/")
    if kind == "c":
        cmd = [sys.executable, str(MW), str(exe), *flags, "-c", rel, "-o", str(out)]
    else:
        cmd = [sys.executable, str(MW), str(exe), *flags, "-o", str(out), rel]
    env = dict(os.environ)
    env["MWCIncludes"] = str(cwd)
    r = subprocess.run(cmd, cwd=cwd, capture_output=True, text=True, env=env)
    ok = r.returncode == 0 and out.exists()
    return ok, (r.stdout + r.stderr)[-2000:]


def build_set(name, cc=None, extra=(), tag=None, only=None, jobs=8, quiet=False):
    cwd, srcs, dcc, flags = ref_sets()[name]
    cc = cc or dcc
    outdir = BUILD / "refs" / (name + (f".{tag}" if tag else ""))
    outdir.mkdir(parents=True, exist_ok=True)
    todo = []
    for src, kind in srcs:
        if only and src.stem not in only and src.name not in only and obj_stem(src) not in only:
            continue
        out = outdir / (obj_stem(src) + ".o")
        if out.exists() and out.stat().st_mtime > src.stat().st_mtime:
            continue
        todo.append((src, kind, out))
    fails = []

    def work(t):
        src, kind, out = t
        if out.exists():
            out.unlink()
        ok, log = build_one(cwd, src, kind, cc, list(flags) + list(extra) if kind == "c" else flags, out)
        return src, ok, log

    with ThreadPoolExecutor(jobs) as ex:
        for src, ok, log in ex.map(work, todo):
            if not ok:
                fails.append((src, log))
    if not quiet:
        print(f"{name}{'.' + tag if tag else ''}: {len(todo) - len(fails)}/{len(todo)} built ({cc}) -> {outdir}")
        for src, log in fails[:50]:
            print(f"  FAIL {src.name}: {log.strip().splitlines()[-1] if log.strip() else ''}")
    return outdir, fails


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("sets", nargs="*")
    ap.add_argument("--cc")
    ap.add_argument("--extra", default="")
    ap.add_argument("--tag")
    ap.add_argument("--only", nargs="*")
    ap.add_argument("-j", type=int, default=8)
    a = ap.parse_args()
    names = a.sets or list(ref_sets())
    for n in names:
        build_set(n, a.cc, a.extra.split(), a.tag, a.only, a.j)


if __name__ == "__main__":
    main()
