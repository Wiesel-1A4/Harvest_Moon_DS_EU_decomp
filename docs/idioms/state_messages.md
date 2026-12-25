# State messages (`StateMachine_Post`)

> Written while the work was going on: "stays asm", "open", "unsolved" and draft percentages describe the state at
> that time. Today every function matches except the four listed in [unsolved.md](unsolved.md).

States talk to the state machine by building a 0x28-byte `StateMsg` on the stack (vptr
`vtbl_StateMsg`, `type`, an 8-byte `StateMsgArg`) and calling `StateMachine_Message`. Recognise it
in asm by `dcd vtbl_StateMsg` + `bl StateMachine_Message`, an 8-byte temporary zeroed through a
pointer (`add rX, sp, #N; str z, [rX, #4]; str z, [rX]`), a `ldrb` of its byte 7 and the
temporary's fields stored twice (temporary + message). Write it with the helpers in
`include/game/StateMachine.h`:

```cpp
StateMachine_Post(self->owner, 8, (u32)ConsMsg_Get(&self->text, index), 2, 1, 0);  // with arg block
StateMachine_Post(self->unk20C, 0xb);                                                // type only
```

What matters for the register allocation (all other shapes - temporary passed by const reference,
named locals, assignments in the constructor body - give the right instructions with the wrong
registers):
* the state machine is an **argument of an inline function** (`StateMachine_Post`), so it is loaded
  *before* the message is built (`ldr rX, [self, #8]` right at the start of the block);
* `StateMsg`'s constructor initialises `vtable`, `type` and then `arg(StateMsgArg(v, a, b, c))` -
  the argument block is a temporary built **inside** the constructor, after the vptr/type;
* `StateMsgArg(v, a, b, c)` zeroes both words through a `u32 *` (`p[1] = 0; p[0] = 0;`) and then
  assigns the fields; `arg` is then built from that temporary member-wise but with the value taken
  from `v` again (`StateMsgArg(const StateMsgArg &tmp, u32 v)`), which produces the reload of byte 7.

Each message in a different branch gets its own stack slots (earlier declared = higher address).

## Constant text: `StateMachine_PostText(sm, data_X, a, b, c)`

When the text is an address constant that the ROM loads *before* the vptr (literal pool order text,
vptr; the per-language titles `if (g_GameData->language == 2) StateMachine_PostText(owner,
s_Txt_FarmKingChannel_Construct_FR, 2, 1, 1); else if (== 3) ...`, 0x0204D460, 0x020544D8), the text was a **local
variable**: `StateMachine_PostText` copies it into `u32 v` and StateMsg uses `v` twice (temporary and
copy). Why it works: mwcc forward-substitutes a local that is assigned once and used once (so a plain
`u32 t = (u32)data_X;` or a constant argument is folded into its use inside the constructor, after the
vptr), but keeps a local with two or more uses as a variable; its virtual register is then created
before the message's, and mwcc colours virtual registers in creation order - the text gets the register
the vptr would get (text/vptr/8 in lr/ip/r7 instead of r7/lr/ip). If the ROM loads the vptr first, pass
the constant straight to `StateMachine_Post(sm, 8, (u32)data_X, ...)` (0x02011A58).
`u32 text = (u32)data_X; StateMachine_Post(sm, 8, text, ...);` is equivalent (any local passed to
StateMachine_Post has two uses), but one inline level shallower: when the function also sends direct
StateMachine_Post messages, the PostText message's stack slot comes out after theirs - use the explicit
local then (0x0206ED60). The same "constant materialised too early = local with 2+ uses" idea applies to
other constants.
* Per-language texts in a function that also posts plain messages: `u32 text = (u32)data_X;
  StateMachine_Post(sm, 8, text, 0, 0, 0);` (same inline depth, so slots follow source order;
  StateMachine_PostText put them below the plain message), also for 35 texts in `switch`es (0x0207CD38) [U].
* The explicit-local text post can be wrapped in a `do {} while (0)` macro without adding inline depth [W].
* Vptr-first does not rule out PostText (0x02052594 matched with it): try both.
* The out-of-line message-8 helper Script_PostText (split from _ZN2vt10FieldScene10CallNativeEi) is literally `BOOL
  Script_PostText(StateMachine *sm, u32 v) { return StateMachine_Post(sm, 8, v, 0, 0, 0) != -1; }`:
  the parameter goes straight into the constructor (stored to the temporary and the copy, b7 read
  back from the zeroed temporary) [LO].

## Zero registers and constant copies

Messages right after members were zeroed (0x0204743C) copy byte 4 with `ldrsb` and bytes 5/6 with `and
rX, zero, #0xff` (hence `s8 b4`): those are plain constant `0, 0, 0` arguments - mwcc keeps 0 in a
register that is live from before the base-constructor call (its stack argument and the field zeroing)
and copies from it. An `and rX, rY, #0xff` copy of an argument where rY holds a constant just stored to a
field is a local int (`int shown = 1; self->f = shown; ... Post(.., shown, ..)`; passing `self->f`
reloads the field, 0x020435B4); a zero register reused for a/b/c right after an inline constructor zeroed
a member is that member read back (`int z = b2->touch.state;` right after `b2->InitBases()`, then `Post(..,
z, z, z)`, 0x020508E4).

## Message stack slots

Message stack slots follow inline depth: messages sent through more inline levels (PostText, a
`ClearText()` wrapper) get their slots after the direct StateMachine_Post ones, same depth = source order
(0x02046F4C, 0x020435B4). In huge functions: type-only messages depth 1, `StateMsgArg` temporaries of
menu messages depth 2, out-of-line constructed text messages (StateMsg_InitText + StateMsg D1 StateMsg_Dtor)
deeper (stack_frames.md) [BB, BE].

## Message 9 (`StateMachine_PostMenu`) and message 10 (`StateMachine_PostMenu4`)

* Message 9 (open a menu) builds its WindowMode3Data copy *inside* the message constructor after the
  vptr/type, then copies it member-wise [O]. Three dead stack copies of a message argument = three
  separate `*(MsgWords *)&msg->arg` copies [O].
* Message 10 (`StateMenu4Msg` / `StateMachine_PostMenu4(sm, tmpl, t1, t2, t3, flag)`) is in
  game/UiScreenMsg.h (init-list vptr/type, template copied and filled in the constructor) [W].
* 0x02066924 (96.6%) got closer with the vptr stored in the constructor *body* after the template copy was
  filled (`: type(10) { d = tmpl; d.unk8.w[0] = t2; d.unk8.w[1] = t3; d.unk18 = 0; d.unk0 = t1; vtable =
  ...; unk0 = d.unk0; ... }`, literal order t1, t2, d.unk4, t3, vptr; `d.unk0` filled last gives the
  msg.unk0-before-d.unk0 store order) but still swaps two registers [W].
* Message 9/10 menus with n rows: one constructor with `if (n > k) d.unk4.w[k] = t;` and the flag in
  unk1C/unk18 (tools/native_switch/messages.cpp); the state machine is computed inside the inline from
  `self` (`add r0, r4, #0x3680` right before the call) [BB].
* Message 9 with two rows: loading t1 into r1 and sm/zero into ip/lr needed the inline's parameters in
  the order (tmpl, t2, t1) with the body `d = tmpl; w[0] = t1; w[1] = t2; vtable; type; d.unk1C = 0;
  ...` (vptr and t2 registers still swapped; 60 permutations scored) [BE].
* Diary (0x02012BA8): message 10 loads t2/t3 in another order per language (2/4/1: w1 first; 3/5: w0
  first) [BE].
* Open message cases: unsolved.md (0x020330D4); 0x02019B94, 0x0200A52C, 0x02048BCC, 0x02066924
  and 0x020647E8 matched [N2] (below).
* **Why the vptr/type store lands after the `add rX, sp, #d+N` [M9]** (scheduling.md "How mwcc
  schedules"): the order is decided in the *pre-RA* scheduling pass. With the cc_nopost compiler
  (tools/sched/patch.py) our 0x02048BCC pass-1 order is `... mov #9, str vt, add r6, str type ...`;
  the post-RA model (tools/sched/model.py) turns exactly one pass-1 order into the ROM's: the same with
  `str type` before `add r6`. In pass 1 the message block runs in and out of the register-pressure
  mode: `str vt` is a pressure pick (frees the vt register), which drops the live count below the
  threshold, so the next pick is the highest instruction (the frame-address add, latency 2) instead
  of the next freeing store. Checks: disabling the pressure mode (cc_nopress) reorders the whole block;
  one more value live across the block (`lang` used after the chain) gives type-before-add but also
  other changes - the ROM needs a value live only around the vt/type stores. Not found; the 0x0200A52C,
  0x02066924, 0x02019B94 and 0x020647E8 messages show the same "add one slot early" pattern.
* **SOLVED [N2]: an early-created, late-stored 2-use local** (helper MS). The extra live value the
  ROM needs around the vt/type stores is one of the message's own data words: load it into a local
  right after `d = tmpl`, store it *after* vptr/type, twice with different casts (the [RA] "placing a
  value's creation point" trick - the front end drops the duplicate store, but the local stays a
  variable created at its definition). Its load stays early (so its vreg number and register do not
  change), and its live range raises the pass-1 live count exactly at the `str type` / `str vt` pick,
  so pass 1 stays in pressure mode and stores before the frame-address `add`. 0x02048BCC:
  `WindowMode3Data d = tmpl; u32 w1 = (u32)t2; d.unk4.w[0] = (u32)t1; vtable = vtbl_StateMsg; type =
  9; d.unk4.w[1] = w1; d.unk4.w[1] = (int)w1; d.unk1C = 0; unk0 = d.unk0; unk4 = d.unk4; unk1C = 0;`.
  0x0200A52C / 0x02066924 (message 10): `u32 x = (u32)t2` (t3 in 0x02066924) the same way, `d.unk8.w[0]`,
  `d.unk0` filled before the vptr/type, `d.unk18` after the doubled store (no init-list `type`).
  0x02019B94 needed the vptr in such a local too (`u32 vp = (u32)vtbl_StateMsg; d.unk0 = t0; vtable =
  (void *)vp; vtable = (void *)(int)vp;` - sim.py said t0 must be created after the vptr; a `char *vp`
  local folds the duplicate store). Model notes: pass 1 without `--zero` (the zero is a `mov #0`
  inside each menu block, hoisted only after pass 1), threshold 13, live count from 0 at block entry
  reproduce cc_nopost. 0x020647E8
  matched with the same message-10 form (`u32 x3 = (u32)t3;`, plus regalloc.md [N2] for its
  rotation). Applied in round GI: the two-row menu of the contest 0x0205C660 (`u32 w1 = (u32)t2;`
  early, `d.unk4.w[1] = w1; d.unk4.w[1] = (int)w1;` after vptr/type: all ten menu blocks identical)
  and the diary 0x02012BA8 load-path menus (t3 early, a private DiaryMenuMsg; no per-language
  variant needed). The diary's save-path menu with texts from a table stays the plain
  UiScreenMsg.h StateMachine_PostMenu4 with the index `s_Diary_PostCancel_5[lang * 3 - 3]`, `[lang * 3 -
  2]`, `[lang * 3 - 1]` (gives the ROM's `rsb; sub r0, r4, #0xd; mul`; `(lang - 1) * 3`, a 2-D table
  and the [N2] message do not) [GD].
* **Message slot groups of the diary [GD]**: the eight `s_EmptyString` cancel posts sit one inline
  level deeper than the other posts (their messages below the depth-1 messages, between the depth-2
  template copies; their temporaries below the other temporaries): an inline helper around the post
  (`static inline void Diary_PostCancel(self) { StateMachine_Post(self->owner, 8,
  (u32)s_EmptyString, 0, 0, 0); }`). The StateMachine_PostText posts were one level too deep: the
  explicit-local form in a `do { u32 text_ = (u32)t; StateMachine_Post(sm, 8, text_, 0, 0, 0); }
  while (0)` macro. All 164 slot events then matched (0x02012BA8).
* Tried in [M9] without effect on the 0x02048BCC menus (99.0 % stays): the message (or its data
  part) with a user-declared / virtual destructor, vptr+type in a (polymorphic) base class
  constructor (moves the vptr loads first: 92.9 %), the filled template returned by value from an
  inline (also as a non-POD class; 18 %), the post three inline levels deep (91.8 %), the template by
  value / `const T &` / outer-built (89.7 %), type and/or vptr as constructor or inline parameters,
  init-list forms, reference/pointer aliases of `d` and of the message, `*(U32x6 *)((u8 *)&d + 4)`,
  a scoped empty-destructor object around the post, a hoisted vptr local (kept in lr), `switch` /
  re-read / u8 / GameData-pointer language tests, an `owner` local, `step = 1` per branch.
* **Message 10 with the owner rotated into r4** [SH2] (0x0207B9B0 MedalShop_Update, helper mu): right
  instructions and schedule (after the [N2] form, 86.4 -> 90.4 %), but const 1 / &d / template / owner
  in r5/r6/r7/r4 instead of the ROM's r4/r5/r6/r7. The owner (`self->owner`, the inline's argument) is
  loaded first and interferes with 16 nodes, so it is stuck in the first simplify sweep and coloured
  before them; `sim.py` showed that numbering 3 of the message temporaries below it fixes it (moving
  the load later cannot: the pass-2 model needs it among the first pass-1 instructions). Source form:
  the texts as `u32` locals at the call site in the order t3, t2, t1 (`u32 c = (u32)data_X; u32 b =
  ...; u32 a = ...; PostM10(self->owner, s_MedalShop_Update_FR, a, b, c);`), and in the constructor every
  parameter stored twice with different casts (`d.unk8.w[0] = t2; d.unk8.w[0] = (int)t2;` likewise
  t3, and `unk0 = d.unk0; unk0 = (int)t1;`): the front end drops the duplicates, the locals stay
  variables created before the owner load. All three doubled stores are needed (90.4 / 85.1 % without
  one); t3 must be defined before t1 (orders cba, bca, cab match; abc, acb, bac 96.0 %). MATCH.
* Card table menus [FIN] (helper FU, 0x02055ADC MATCH): message 10 with a wrong size or global
  register shifts = the text table indexed `tbl[lang * 3 - 3]`, `- 2`, `- 1` ([GD] form; also fixed
  every message-8 post's registers); 3-row table menus: sm as the *first* inline parameter at both
  call sites; 2-row menu with sm in lr instead of r5 and the zero in a callee-saved register: sm first
  and `d.unk1C = 0;` between the two text stores; per-language constant menus with the owner rotated
  (ROM sm r7): the [SH2] form (u32 text locals at the call site in the order t3, t1, t2, each stored
  twice in the constructor, vptr/type after the first text). Two-row message 9 of CardTable_Draw
  0x02056FD8 matched at once with the same forms (helper FD, CardMenu2Msg).

## State arguments (TalkArg / StateArg)

* The StateArg passed to the TalkScreenState constructors is TalkArg (zeroed word-wise in its
  constructor, then copied member-wise); for `StateArg {3, value}` write `sa.sub.unk0 = v; sa.unk0 = 3;`
  (that store order) [P].
* Shop states 0x44..0x4D over TalkScreenState (src/shop_02072dc8.cpp .. shop_02079a80.cpp,
  include/game/ShopState.h): the TalkArg must be built as `arg.unk0 = 1; arg.sub = TalkArgSub(...)`
  (assignment; a TalkArg constructor taking the sub-struct gives other registers) [R].
* `sm->arg` from four scalars: `StateArg t; t.unk0 = 2; t.sub = s;` with `StateArgSub s = {a2, a3, k, v}`
  (native 0x9D, switches.md) [BF].
