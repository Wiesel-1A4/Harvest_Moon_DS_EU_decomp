# Harvest Moon DS (EU) – matching decompilation

C/C++ source that rebuilds the European version of Harvest Moon DS (game code `ABCP`) byte for byte:

`build/hmds_eur.nds`, SHA1 `c7613da82c02d41607a5b4ba44d08cf0cbee8846`

**This repository contains no ROM and no graphics, sound or script files from the game. You need your own
copy of the game to build it.**

## Status

* **All 5059 functions of the main program are done.** In detail:

  | | functions | code bytes |
  |---|---|---|
  | C/C++ | 4984 (98.5 %) | 99.2 % |
  | library routines kept as readable assembly | 75 (1.5 %) | 0.8 % |

* The library routines are low-level code of the NitroSDK and the compiler's runtime, such as memory copies and
  floating-point arithmetic, written as assembly with real instruction names. The game's own code contains no assembly.
* Some functions contain small parts without any effect that only steer the compiler to the original bytes, such as
  unused variables. The original source surely looked different there; the comments in the code say so
  ([docs/STATUS.md](docs/STATUS.md)).
* These numbers cover the game's main program (ARM9). The small program for the second processor (ARM7) is not
  decompiled; the build takes it from your ROM.
* All tables, texts and class tables of the main program are defined in the source, most of them with real types and
  names: villager schedules, gift reactions, shop goods, mine floors, map doors and so on. The pictures inside the
  program (160 KB of character graphics, window frames and palettes) are not part of the source; the build takes them
  from your ROM.
* Every function has a name. About 890 of 8,150 data symbols still have placeholder names (`data_XXXXXXXX`),
  and about 270 are only named after the function that uses them.
* Code and data can grow or shrink: everything is linked from relocatable objects, so references follow
  when the layout moves.

## Setup (Windows)

You need Windows, [Python 3.12](https://www.python.org/) and your own ROM of the European version.

1. Download this repository (green **Code** button, **Download ZIP**, then unzip it; or `git clone`) and open
   PowerShell or a command prompt in its folder.
2. Install the Python packages:

   ```powershell
   python -m pip install capstone pyelftools ndspy
   ```

3. Download these tools. They are not part of the repository:

   | download | from | put it here |
   |---|---|---|
   | `dsd-windows-x86_64.exe` | [ds-decomp 0.12.1](https://github.com/AetiasHax/ds-decomp/releases/tag/v0.12.1) | rename it to `tools\bin\dsd.exe` |
   | `ninja-win.zip` | [ninja 1.13.2](https://github.com/ninja-build/ninja/releases/tag/v1.13.2) | unzip `ninja.exe` into `tools\bin\` |
   | `mwccarm.zip` | [decompme/compilers](https://github.com/decompme/compilers/releases/tag/compilers) | unzip into `tools\`, so that `tools\mwccarm\license.dat` exists |
   | `objdiff-cli-windows-x86_64.exe` | [objdiff 3.8.2](https://github.com/encounter/objdiff/releases/tag/v3.8.2) | optional: rename it to `tools\bin\objdiff-cli.exe` |

   Create the folder `tools\bin` yourself.

4. Create the folder `extract` and copy your ROM to `extract\baserom_eur.nds`. Check that it is the right one:

   ```powershell
   certutil -hashfile extract\baserom_eur.nds SHA1
   ```

   It must print `c7613da82c02d41607a5b4ba44d08cf0cbee8846`.
5. Unpack the ROM:

   ```powershell
   tools\bin\dsd.exe rom extract --rom extract\baserom_eur.nds --output-path extract\eur
   ```

## Build

```powershell
python tools/build.py
```

The first build takes about a minute. It ends with `build\hmds_eur.nds: OK (c7613da8…)` when the ROM is identical
to the original. The finished ROM is `build\hmds_eur.nds`.

After you change code, the ROM no longer matches, and that build stops with "module(s) didn't pass the checks". This
is expected. To build only the ROM, without the checks:

```powershell
python tools/build.py build/hmds_eur.nds
```

If you replace files in `extract/eur/files/`, delete `build/eur/hmds_eur_raw.nds` first; the build does not
notice changes there.

## Working on the code

* [docs/MATCHING.md](docs/MATCHING.md): how to decompile a function and get it to match, with an index of
  the compiler rules in [docs/idioms/](docs/idioms/).
* `python tools/func.py 0xADDRESS`: assembly, callers and callees of a function, and Ghidra pseudo-C if you
  made the export below.
* `python tools/fmatch.py src/file.cpp`: compile one file and compare its functions with the original.
* `python tools/rename.py OLD NEW`: rename a symbol everywhere.
* `python tools/progress.py`: progress numbers.
* `powershell -File tools/ghidra/run_export.ps1`: Ghidra pseudo-C export (optional). It expects Ghidra 11.2.1
  with the dsd-ghidra extension, and JDK 21, unpacked in `external/`.
* Compiler research: `tools/sched/` (models of mwcc's instruction scheduler) and `tools/ra/` (a simulator of
  its register allocator).

## About the binary

* One ARM9 executable without overlays, NITRO-SDK 3.0. The game code (0x02000BB4–0x021311E8) is C++ built
  with CodeWarrior for DS 2.0 (`mwccarm 2.0/sp1p5`, `-O4,p`, `-str reuse`).
* Libraries: NitroSDK (2.0/base), NitroSystem FND/SND (1.2/sp3), MSL C and the CodeWarrior runtime. See
  [docs/sdk_report.md](docs/sdk_report.md).
* The original file boundaries (about 490 files) were recovered from data references, string literals and marker
  words: [docs/tu_split.md](docs/tu_split.md).
* The secure-area checksum in the ROM header needs the ARM7 BIOS key. `tools/fix_header.py` copies it from
  your ROM.

## Documentation

| file | contents |
|---|---|
| [docs/STATUS.md](docs/STATUS.md) | what is done, where the source is only a stand-in, open work |
| [docs/JOURNEY.md](docs/JOURNEY.md) | how the project was done, and lessons for other decompilations |
| [docs/MATCHING.md](docs/MATCHING.md) | matching guide and tool overview |
| [docs/idioms/](docs/idioms/) | compiler rules by problem: register allocation, scheduling, classes, data, … |
| [docs/systems/](docs/systems/README.md) | what the game code does, system by system |

## How it was made

The decompilation of the game code, the tools and the documentation were made entirely by Claude, an AI model
by Anthropic. [docs/JOURNEY.md](docs/JOURNEY.md) describes the method.

## Credits

This project builds on the work of others:

* [pret/pokediamond](https://github.com/pret/pokediamond), [ntrtwl/NitroSDK](https://github.com/ntrtwl/NitroSDK) and
  [ntrtwl/NitroSystem](https://github.com/ntrtwl/NitroSystem): most of the NitroSDK headers and much of the NitroSDK and
  NitroSystem code in `libs/` comes from or closely follows their reconstructions.
* [zeldaret/st](https://github.com/zeldaret/st): much of the C library code in `libs/msl/`.
* [AetiasHax/ds-decomp](https://github.com/AetiasHax/ds-decomp), [encounter/objdiff](https://github.com/encounter/objdiff)
  and the compiler collection of [decomp.me](https://decomp.me): the toolchain.

## Legal

This is an unofficial fan project for research and preservation. It is not affiliated with or endorsed by
the game's developers or publishers, or by Nintendo. All trademarks and rights to the game belong to their
owners.
