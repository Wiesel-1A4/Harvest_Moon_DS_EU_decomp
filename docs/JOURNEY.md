# How this decompilation was done

From an extracted ROM to C++ that rebuilds the game byte for byte: what worked, what did not, and what
other decompilations can take from it. The compiler rules are in [MATCHING.md](MATCHING.md) and
[idioms/](idioms/), the current state is in [STATUS.md](STATUS.md).

The work was done entirely by Claude, an AI model by Anthropic. "Workers" and "helpers" in
these documents are separate Claude agents working in parallel. Tags such as `[GY]` name the round of work that
found something ([idioms/batches.md](idioms/batches.md)). The library code in `libs/` builds on earlier community
projects (see Credits in the [README](../README.md)).

## Where it ended

| | |
|---|---|
| Functions done | **5059 / 5059**, of which 4984 (98.5 %) are C/C++ and 75 are library assembly |
| Code bytes done | **all** (0x147ACC), 99.2 % in C/C++ |
| ROM | byte-identical, SHA1 `c7613da8…` |
| Source | 372 game files (52 of them villager schedules), 119 library files, 93 headers of the game |
| Data | all tables and texts are defined in the source, in 354 files; pictures inside the program come from the ROM |

## Progress

| stage | milestone | functions / code bytes done |
|---|---|---|
| start | the ROM rebuilds from "asm baseline" sources; first batches; NitroSDK | – |
| breadth | parallel workers on address-ordered batches | 79.6 % / 51.0 % → 89.8 % / 59.0 % |
| depth | script engine, pets, font module; first data passes | 91.9 % / 62.5 % → 95.0 % / 68.1 % |
| compiler study | the register allocator modelled (tools/ra/sim.py) | 95.3 % / 69.6 % |
| | script-native switch (25 KB) and diary (14 KB) matched | 96.8 % / 83.8 % |
| long tail | credits, pets, console pen tests, C++ runtime | 99.1 % / 93.0 % |
| | **Player_Update (32 KB) matched** with dead `double`s | 99.5 % / 96.4 % |
| | aliasing, single-definition locals, hidden parameters | 99.9 % / 98.3 % |
| | **ContestEntry_Update (16 KB) matched** | 99.92 % / 99.55 % |
| end | the last four: two shops, the card list, the C++ runtime's stack unwinder | **100 % / 100 %** |

## Phase 1 – a ROM that rebuilds before anything is decompiled

The project uses [ds-decomp (dsd)](https://github.com/AetiasHax/ds-decomp). The ROM is extracted and split into
modules, and every function starts as an "asm baseline": CodeWarrior inline assembly that reproduces the
original bytes. From the first commit the build produced the exact ROM, and every later change was checked
against that. Early obstacles:

* mwccarm hangs on a hidden license dialog unless `LM_LICENSE_FILE` points to its `license.dat`
  (`tools/mw.py` sets it);
* the ROM header's secure-area CRC needs the ARM7 BIOS key; `tools/fix_header.py` copies it from the base ROM;
* dsd's function boundaries needed fixes in a few library spots (split or merged runtime functions).

The tool behind everything afterwards was written at once: `tools/fmatch.py` compiles one file and compares
each function with the original, instruction by instruction.

## Phase 2 – breadth

The game was cut into address-ordered batches. Several workers each took one in its own git worktree,
decompiled, matched and committed; `tools/integrate.py` replayed their renames and merged the result, always
checking the ROM again. The libraries came first and fast: NitroSDK, NitroSystem FND/SND and MSL were
identified by comparing against known SDK objects ([sdk_report.md](sdk_report.md)), and their C is based on the
reconstructions of other projects, built with their own compiler versions (`// mwcc:` lines). The game code followed: main loop, scenes, state machine, menus,
shops, the farm, animals, the map, the player, mini games.

MATCHING.md grew out of this phase. Each worker added the compiler rules it found: how mwcc orders loads, how it
allocates registers for `this`, which casts change code, how classes and vtables must be declared.

## Phase 3 – data, names and documentation

* **Data passes**: files whose functions all match took over their strings, tables and vtables, so the C
  defines them instead of the extracted binary (tools/datapass/).
* **Names**: thousands of `func_`/`data_` placeholders got real names (log: config/eur/renames.txt), and
  [systems/](systems/README.md) describes each game system.
* **The giants**: very large functions were attacked with generators that write the C from the assembly
  (tools/gen_native_switch.py) and an aligned diff (tools/adiff.py).

## Phase 4 – the compiler becomes the subject

Around 95 %, rounds started matching only a handful of functions each. What was left was code where the
obvious C produced almost the right instructions, with registers or instruction order slightly different.
Guessing source variants stopped working.

The breakthrough was to study mwccarm itself and to model two of its passes:

* **the instruction scheduler**: two passes per basic block (before and after register allocation), a
  register-pressure mode in pass 1, and a block split every 100 pcodes (tools/sched/);
* **the register allocator**: graph colouring with a specific simplify/select order and spill-cost formula,
  reproduced by `tools/ra/sim.py`, plus patched compiler copies that dump the allocator's state.

With models, near-misses became search problems: find what the compiler needs to see, then find the source
that makes it see it.

## Phase 5 – the long tail

Each discovery solved a whole family of functions:

* **Dead doubles** [GY]: unused `double` locals are kept by the front end, counted toward the 100-pcode block
  split, and deleted before they produce code. An inline helper with N of them moves a split by 4N pcodes: a
  code-free block boundary anywhere. Player_Update, the biggest function in the game, matched with it.
* **Aliasing** [MX]: the scheduler compares only alias records, never stack offsets. An outgoing stack argument
  has the worst-case alias set and is ordered behind any load of a *writable* global. Declaring one global
  `const` matched two menu constructors.
* **Register numbering** [NX]: a local assigned once from a load gets no allocator node of its own;
  uninitialised variables interfere only at their definitions; division and remainder create their
  temporaries walking blocks backwards.
* **A hidden parameter** [OX]: a callee read r2, so it really took a third argument. Passing it gave the ROM's
  registers.
* **Twice-assigned locals** [FB]: `u32 t = (u32)text; ... t = (int)t;` is not constant-propagated, so the value gets
  its own register and dependence chain, and the allocator deletes the copy. ContestEntry_Update matched.
* **Compiler versions and flags** [PX]: a sweep of every mwccarm release and about 230 flags and pragmas on the
  remaining functions changed nothing. All 2.0 releases from sp1 to sp2 give identical code for them.
* **Impossibility** [XS]: for the shop constructors, the decoded cost rule indicated that no source form reaches
  the ROM's register order with the unpatched compiler. This was wrong (phase 7).

At this point four functions were left. Each needed one compiler behaviour no source form was found for.

## Phase 6 – the data

The functions were done, but about 70 % of the tables and texts still came from the extracted binary.

* **Names**: 6,500 data symbols got names from the code that uses them and from what the values do.
* **Villager schedules**: 91 KB of small tables in a seemingly random order. mwcc sorts the constants of a file by
  size, with a sort that shuffles equal sizes in a fixed way. Written in the order a person would write them (steps of
  a stop, the stop, the route of the day, at the end the table of routes), all 52 files came out in the order of the ROM
  at the first try. A strange order can be a hint at the source order.
* **Typed tables** (tools/datapass/typed.py): the generator reads the struct definitions from the headers and writes a
  table with its fields; the compiled result is compared at once. That turned the hex words of about 150 files into records.
* **False pointers**: numbers that look like addresses had cut tables in two and made pictures begin at the wrong
  place. Coordinate pairs, sine values and gift reactions were among them.
* **Pointers as numbers**: a table can match although it holds an address as a plain number. It breaks when the code
  moves. tools/pointer_check.py compares the relocations of the objects with the known ones.

## Phase 7 – the last four functions

After the data was done, the four functions got another try, and all four matched on one day. What was different:

* **A random search on small pieces.** A script wrote thousands of equal versions of one loop and compared each with
  the ROM (about 40 per second). It found a natural form with the "impossible" `mul` within a minute. The form did not
  fit elsewhere, but it proved that the instruction does not need a patched compiler.
* **Code that vanishes late** [FM]. mwcc removes useless code at several points. What it removes early has no effect at
  all; what it removes late has already changed its decisions. `(int)((u64)x << 32)` is always 0, but mwcc notices
  only after it has selected the instructions. A read or a second use hidden in it can renumber a stack slot or keep
  an addition in place, and no instruction is left.
* **The names of the compiler's switches.** The table of pragma names in mwccarm.exe led to
  `opt_optimizecontrolflow`. With it off, a branch that is never taken survives until the loops have been
  measured and is gone in the output. That made the two shop constructors match.

These four are exact, but they are stand-ins: the original programmers surely wrote something simpler
([STATUS.md](STATUS.md)).

## Lessons for other projects

1. Get a byte-identical rebuild first; then every change is testable.
2. Breadth first. Most functions match with ordinary, careful C, and a shared, growing rulebook lets several
   workers cover a whole game quickly.
3. For the tail, study the compiler, not the source. Almost every late match came from a rule read out of the
   compiler's behaviour.
4. A patched compiler that produces the exact bytes is the best way to know what the source must make the
   compiler do, and to know when to stop.
5. Keep one source of truth: every rule goes into one place, with an example address, so later work starts
   where earlier work stopped.
6. Yields fall steeply at the end. The last few functions are worth it only when a new idea comes along.
7. Do not write "impossible" too early. A rule that seems to exclude every source form may only exclude the forms
   that were tried.
7. Do not trust address-like data. Values that only look like pointers do not disturb a matching build, but
   they break as soon as the layout moves.
