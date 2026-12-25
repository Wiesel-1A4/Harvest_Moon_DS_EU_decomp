# Switches and jump tables

> Written while the work was going on: "stays asm", "open", "unsolved" and draft percentages describe the state at
> that time. Today every function matches except the four listed in [unsolved.md](unsolved.md).

Symptom: `addls pc, pc, rX, lsl #2` jump tables, compare trees, case bodies in another order, or a giant
switch function. Compare chains outside switches: control_flow.md.

## Basic shapes

* Dense cases become `addls pc, pc, rX, lsl #2` + a branch table; if/else chains don't. Switches compare
  in ascending order.
* [PU] A table `subs r0, v, #lo; addpl pc` that ours splits (`bge` to the last case, then a shorter
  table) needs one do-nothing `case N: break;` inside the range (Player_UpdateAction; any single value
  worked). A table whose do-nothing entries are each an inline `pop {r3, pc}` also needs them as one
  `case ...: break;` group (0x0210B3A0, confirms [BC]).
* [PU] Per-case comparison of any switch function: `tools/cmp_native_switch.py SRC --func ADDR --end
  END --nids N --first LO` (the first jump table splits it; the code before the first body is case
  "head", `--case head` / `--case default`); push/pop lists are ignored by `--regs`.
* Case bodies follow source order (write cases 0x40..0x5F after 0x79 when the ROM does) [Q].
* Switches that assign to a variable (instead of returning) give the `moveq/movne` order.
* A switch with `case -1` becomes a jump table (the compare chain is `case 0..2` + `if (x == -1)`) [Q].
  `switch (x) { case -1: break; ... default: ...; return TRUE; } return FALSE;` puts the -1 block last [O].
* Jump tables with entries for the do-nothing values (`case 0..5`, 0/2/3/4 jumping to the end) need those
  cases written out with `break` (an absent case gives a compare chain) [BC].
* `case` fallthrough for a jump-table entry into the middle of another case; a case that assigns nothing
  reproduces a store of an unset register [AB]. `default: case 2:` placed between cases 1 and 3 [BB].
* A do-nothing `case 1: break;` whose jump-table entry goes to the function end (like `default`) still
  counts as a case value and moves mwcc's compare-tree split: 0x020E50B4 (cases 0, 2..5, 8 and
  0xC7..0xE2 in two groups) built its second table from 0xCC without it and from 0xCD with 0xCC as a
  single compare (the ROM) with it; `case 6` or `case 7` instead gave the same match, two or three
  of them did not [CT].
* Splitting a `switch` into range groups reproduces mwcc's case clusters; `switch (++self->counter)`
  with grouped cases (5/15/25, 10/20/30, 35) gives the ROM's compare tree; a switch assigning a direction
  followed by one call reproduces a `beq` chain where nested `?:` does not [X].
* A language byte compared 1..5 is an `if/else` chain, not a `switch` (0x020EAB14) [X].
* Cases whose `return 1` is shared (`b` to the final `mov r0, #1; add sp; pop`) are `break`s to the
  function's final `return 1;`; inline `add sp; mov r0, #X; pop` copies are `return X;` [BA].
* Nested `switch`es with `break` and one `return` after them [BB].
* 35 per-language texts in `switch`es: state_messages.md (0x0207CD38) [U].

## Big switches are generated, not typed [V, BA]

* A `switch` returning constants (nested jump tables on a second argument, compare chains, `sub r0, r2,
  #n` = constants derived from the bound literal) matched at the first try when every case label and body
  was emitted in *body address order* (cases sharing a body grouped) - Item_ToMsgIndex 0x020A9470 (0x1668
  bytes), Item_IsDish (140 cases). For sparse compare trees, simulate the tree over the value range to get
  the case set (0x020A8A20, 0x020A8848).
* **tools/switch_sim.py** executes the dsd compare tree / jump tables for every value in a range and
  prints the case values per body label in body-address order (write the cases in that order; generate
  the bodies with a script). Example: `python tools/switch_sim.py 0x02128100 .L_02128684 r0 0 0x1000
  0x02128eb4 0x0212975c --default .L_0212975c`. The 137-case event-id switch of `event_state` and the 74
  natives were written that way and matched at the first try (batch BA: src/scriptvm_021280a0.cpp =
  ScriptRunner::CallNative, the 13 KB common native dispatcher; src/field_scene_02117154.cpp +
  game/FieldScene.h, the field scene).

## Giant switches compared per case [BB]

* `tools/gen_native_switch.py [--manual FILE] [--out FILE] [--list] [--case 0x16]` translates the
  straight-line cases of the listing symbolically (pops, calls with inferred arity, loads/stores, stack
  objects, StateMsg posts, virtual calls) and takes the others from hand-written `//@case 0xNN` blocks in
  tools/native_switch/*.cpp (`//@proto` blocks = shared types/prototypes); it writes
  build/scratch/native_gen.cpp.
* `tools/cmp_native_switch.py SRC --regs --epi --stack [--case X]` splits original and compiled function
  at their jump tables and compares every case body on its own (branch targets relative to the case,
  callee-saved register names, frame size and sp offsets normalised), so case bodies can be fixed
  independently of the global allocation. `--stacklist` prints the sp offsets per case (stack layout
  experiments).
* Stack slot order of the 0x91C-byte frame: stack_frames.md.
* From the helpers (cases of _ZN2vt10FieldScene10CallNativeEi): an `ldrsb` of a call result used together with a later
  `P(0x5c4)` call needs a local first; `BOOL f = POP() != 0;` at pop time; `int v =
  gd->entityPos[POP()].dir;` (pop inside the index) for the early load; `Item item = {0};` for zeroing
  stores through a pointer register; an inline *member* `gd->Rec(n)->f` keeps `base + i * 8` unfolded.
* Message 9/10 menus with n rows in the natives: state_messages.md (tools/native_switch/messages.cpp).

### How _ZN2vt10FieldScene10CallNativeEi was matched (25 KB field-scene native switch, src/script_native_game.cpp)

The steps in the order they were found; the last one, [NS2], is the version in the source.

* `python tools/gen_native_switch.py` (all tools/native_switch/*.cpp) writes build/scratch/native_gen.cpp.
  BB: 238/242 bodies written, 0x9D, 0xA9, 0xEF, 0x12E missing (TODO in the draft).
* Round 2 (worker BF, cut short; tools/native_switch/h3.cpp): 0x9D, 0xA9 and 0x12E written (first drafts,
  80/116/106 common instructions; all cases now 89.7% normalised / 58.6% exact, compiled size 0x5E58 of
  0x61B0). 0x9D writes `sm->arg` as `StateArg t; t.unk0 = 2; t.sub = s;` with `StateArgSub s = {a2, a3,
  k, v}` (four scalars: every field forwarded from registers, the dead copy of `s` stored late at the
  lower slot; the 0x9E shape with an array tail gives the zeroing + ldm/stm instead).
* Still TODO 0xEF: like 0xF0 (H2ByteBuf) with a rotated `id = Animal_FindNext(a2, -1, a1, id)` loop (the
  -1 derived from the zero register, `u8` count, `if (count) buf.data[pos++] = 10;`,
  FarmAnimal_ListRemove(P(0x35c8), id), `if (a1 == 3 || a1 == 5) GameVar_Add(0xbe, 1)`), then the animal name
  `s_AnimalDeathCauses[(lang - 1) * 3 + k]` with k from `a1 != 5 ? (a1 != 3 ? 0 : 1) : 2` (the k = 0 index comes
  out as `(1 - lang) * -3`) and the format `lang == 4 ? s_Txt_AnimalDeathPlural_IT : (count > 1 ? s_AnimalDeathTextsPlural :
  s_AnimalDeathTexts)[lang - 1]`, written out in both count branches.
* Open: `this` lands in r6/r7 instead of r4 (single cases such as 0x4E or 0x33 move it; the
  member-function form `EventScript::CallNative` does not help), which shifts every case's callee-saved
  registers; the stack layout above the inline-local groups (compare with `--stacklist`; Batch BA's
  "12-byte named objects first" group explains 0xEF/0xF0/0xF3/0xF7 at the top of the frame).
* Clues for the `this` register (not yet tested) [BF]: in the ROM case 0x12E reuses r4 for its second pop
  (`this` is dead there), so `this` is simply the first-coloured callee-saved value. In a
  graph-colouring allocator, the huge-degree `this` gets r4 only if it is simplified last. A case with
  more simultaneously live values than the original blocks simplification and pushes `this` early, which
  fits BB's finding that single cases move it. So bisect by register pressure (`--only` groups) and
  compare the per-case callee-saved counts with the ROM. Script_PostText (PostMsg8) has one call (0x1840,
  `s_EmptyString`), and later cases still inline StateMachine_Post. So it is not a "stop inlining after N
  in source order" limit.
* [RA] Measured with the allocator dump (regalloc.md [RA]; the BB draft compiled alone: `sed -n
  16,3056p src/script_native_game.cpp > only.cpp`, `probe.py only.cpp CallNative --cc=.../cc_dump
  --dump --keep=nat.bin`): the function is coloured twice (attempt 1 spills, attempt 2 succeeds);
  `this` (v16, degree 719) is the 4th node coloured in attempt 2 because three values of **case 0x33**
  (the popped int and two strings of the 4-row menu, kept in callee-saved registers across the
  PopString calls; degree 18) are still in the graph when `this` drops below degree 14, and are
  coloured before it (r4-r6, `this` r7). Removing them in tools/ra/sim.py moves the problem to
  **case 0x34** (four values, `this` r8), then to the animal-list loop with `pos` (the unfinished
  0xEF-like case at pcode block B502, `this` r7); with those three groups gone `this` gets r4. The
  ROM shows why: it **spills more** in exactly these cases - 0x33 keeps its 4th pop in `[sp, #0x14]`
  (ours: fp), 0x34 spills the 2nd and 4th pops (`[sp, #0x18]`, `[sp, #0x1c]`; ours the 3rd and 4th
  at 0x14/0x18) - so their clusters are small and `this` is simplified last. Spill choice = lowest
  cost/degree in attempt 1 (cost = use counts, see FUN_00592340/xSpill.c), so these cases need the
  ROM's pressure: the template copies there use two-instruction `add rX, sp, #0x400; add rX, rX,
  #0xc8` addresses in the ROM's bigger frame (0x91C vs 0x8D4) - frame layout first, then the spills
  and `this` should follow.
* [NS] **239 of 242 cases identical** (99.1 % exact, frame 0x91C, every sp offset as in the ROM,
  `this` in r4; draft in the `#if 0` block of src/script_native_game.cpp - it is now the source of
  truth: tools/native_switch/*.cpp still have the pre-rename names and lack the NS edits). What did it:
  1. **Case 0xEF written** (the sold-animals text: `u8 count`, `if (count) buf.data[pos++] = 10;`,
     `buf.data[pos++] = 0xff; buf.data[pos++] = id - 12;`, `Animal_FindNext(a2, -1, a1, id)` again
     after `FarmAnimal_ListRemove`, then 4 sprintf calls; the kind name is a ternary of three loads
     `k != 5 ? (k != 3 ? names[lang * 3 - 3] : names[lang * 3 - 2]) : names[lang * 3 - 1]` - the
     `- 3` form gives the ROM's `(1 - lang) * -3`). With it alone `this` moved from r7 to r4: the
     RA dump's third cluster ("animal-list loop at B502") was the missing case, not a spill choice.
  2. **Inline budget**: with 0xEF in, mwcc's `inline_max_total_size` (default) left the menu message
     constructors (MenuRowsMsg, 0x31..0x37) out of line; the ROM inlines everything except the text
     message constructor (StateMsg_InitText/StateMsg_Dtor, called explicitly in the draft), so the draft
     sets `#pragma inline_max_total_size(100000)` before the function.
  3. **Slot groups** (stack_frames.md [NS]): text messages (0x2D..0x30, 0x35, 0x38, 0xEF, 0xF0) and
     0x3E's PlayerArg three inline levels deep (NsText -> NsText2 -> NsText3 { TextMsg msg }); the
     messages of 0x9D/0x9E as case locals instead of StateMachine_Post1 (depth 0, not 1); the objects
     after 0xDB as temporaries (`NsARef(a1).Data()->v0C()`, `NScreenStateArg(5, NScreenArg(a1))`);
     0xEF/0xF0's buffers and 0xF3/0xF7's AnimalRefs as function-scope locals (top of the frame);
     the small Items/clocks of 0x49, 0x4A, 0x71, 0x74, 0x105, 0x109 as temporaries.
  4. Case fixes: 0x9D keeps a dead 16-byte copy of the payload below the StateArg (`StateArg t;
     NsSubD s = {a2, a3, k, v}; t.unk0 = 2; t.sub = s.Sub();` - a plain `StateArgSub s = {...}` is
     scalarised away) and writes `self->arg` through a struct view (`((NsSelfArg *)self)->arg = t`
     gives `add rX, this, #0x294; add rY, rX, #0x3400`; `*(StateArg *)P(0x3690)` gives `this + 0x690
     + 0x3000 + 4`; same for 0xFB); `switch (a1)` body order 0xc, 7, 6; `int msg;` declared before
     `v`. 0x101/0x104/0xB0/0xCE/0x6D/0xA9/0x9E: helper H1 (CSE breaks, declaration order).
* [NS] Open: **0xEF/0xF0**: the ROM keeps the buffer's `this` in a register across `new[]` (`add r5,
  sp, #0x910 ... str r0, [r5, #8]; mov r0, r5`), which the inline H2ByteBuf *constructor* on a case
  local gives but `NsByteBuf::Init` on the function-scope object does not (every form folds `this`
  into sp offsets; placement new adds a null check). The faithful layout is probably: these four
  objects are the only *named* locals and every other object of the second slot group is a
  temporary (0xDB's conditional SpriteRef temporary sits in that group in source order). The
  messages convert without code changes as `StateMachine_Message(sm, (StateMsg *)&StateMsgW2(4, a2,
  a1))` (mwcc accepts the address of a temporary; a `const StateMsgW2 &` inline parameter moves the
  `add r1, sp` one slot), 0x9E as `NScreenStateArg(4, NScreenArg(a1))` (two scheduling slots off),
  but 0x9D's forwarded payload copy has no temporary form yet (constructor temporaries are copied by
  ldm, not forwarded). **0x3E**: the three byte stores of PlayerArg are scheduled before the halfword
  stores (ROM: after `p[3] = 0`); store order in the constructor does not move them.
* **[NS2] MATCH** (src/script_native_game.cpp is C++ now; the asm baseline is gone). What did it:
  1. The faithful layout was the [NS] guess: the **only named stack objects are the case locals**
     `H2ByteBuf bufEF(0x100)` / `bufF0(0x100)` (the inline constructor keeps `this` in r5 across `new[]`,
     exactly the ROM's `add r5, sp, #0x904 ... str r0, [r5, #8]; mov r0, r5`) and `RefObj refF3` /
     `refF7` declared in their cases; every other object (0x3E's arg, the 0x3F..0x43 / 0x9B / 0x122 /
     0x123 messages, 0x9C / 0xCE StateArgs, 0x9D / 0x9E, the SpriteRef/AnimalRef accessors of 0x8E, 0x8F,
     0x95, 0x97, 0xA7, 0xA8) is a **temporary** (`StateMachine_Message(sm, (StateMsg *)&StateMsgW2(4, a2,
     a1))`, `SpriteRefT(a1).Data()->v18(0)`, `NsARef(a1).Data()->v108(1)`). The frame (0x91C) and every
     offset stay as before; the compiled size became the ROM's (0x61B0) and the literal pool fell into place.
  2. 0x9D: nested temporaries `self->arg = NsStateArg2(2, NsSub4(a2, a3, k, v))` with the payload
     *assigned in the constructor body through a cast* (items_structs.md [NS2]); 0x9E
     `NScreenStateArg(4, NScreenArg(a1))` was right (its two "scheduling slots" were only the
     one-instruction `add rX, sp, #N` of the wrong offset).
  3. 0x3E: PlayerArg zeroed in memory order `p[0]; p[1]; p[2];` (scheduling.md [NS2]).
  4. Register fix-ups after the conversion: 0xCE's StateArg temporary takes its value as `const int &`
     (`NsStateArg3(const int &v) { unk0 = 3; sub.unk0 = v; }` - with `int v` the load is created before
     the constant 3, swapping r5/r6); 0xA8's loop `AnimalRefT(id).Set108(0)` (an inline member doing
     `((RefData *)Data())->v108(v)`; `((RefData *)&AnimalRefT(id).dataVtable)->v108(0)` also works, the
     cast of `.Data()` in the caller swaps the address registers); 0xEF `int id; u8 count = 0; id =
     Animal_FindNext(...)` (id declared before count).
* Tool note [NS2]: `cmp_native_switch.py --case` now accumulates (`--case 0x9d --case 0x9e` used to
  compare only the last one). To check a temporary form before the rest of the frame is
  converted, add pad temporaries (no arrays: a temporary holding a u8 array went to the top of the
  frame) right after the case in source order until its offsets reach the ROM's, then compare with `--epi`.
* Case bodies laid out 0, 2, 1, 3 (or 0, 1, 3, 2) mean the cases are written in that order in the source
  [FP] (farm K2 0x020CD85C both direction switches, pets 0x020F8C00 / 0x020FAC64, helper PET).
* Small sparse switch [EX] (MapAreaView_Update 0x02004D18): bodies come out in source order with the
  last-compared case falling through - the ROM's 0x12f, 0x12c, 0x128 order came from writing the cases
  in that order.
