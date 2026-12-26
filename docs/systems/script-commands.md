# Script commands

The commands a script calls by number (CALL, `ScriptRunner_CallNative` in src/scriptvm_021280a0.cpp and
`FieldScene::CallNative` in src/script_native_game.cpp). The names are ours, taken from what each command does; the
parameters are in the order in which a script pushes them. "Gives back": the value left on the stack. There are 315
commands; the 31 without a name of ours stand in the second table.
See [scripts-events.md](scripts-events.md) for the virtual machine.

| number | name | parameters | gives back |
|---|---|---|---|
| 0x002 | `wait` | Number | - |
| 0x003 | `go_to` | Scene | - |
| 0x004 | `go_to` | Scene, Number | - |
| 0x005 | `go_to` | Scene, Number, Number | - |
| 0x006 | `go_to` | Scene, Number, Number, Number | - |
| 0x007 | `go_to` | Scene, Number, Number, Number, Number | - |
| 0x008 | `go_to` | Scene, Number, Number, Number, Number, Number | - |
| 0x009 | `go_to` | Scene, Number, Number, Number, Number, Number, Number | - |
| 0x00A | `go_to` | Scene, Number, Number, Number, Number, Number, Number, Number | - |
| 0x00B | `scene_state` | Scene | Number |
| 0x00C | `current_event` | - | Number |
| 0x00D | `set_event` | Number | - |
| 0x00E | `argument` | Number | Number |
| 0x010 | `random_number` | - | Number |
| 0x011 | `random` | Number, Number | Number |
| 0x012 | `opposite` | Direction | Direction |
| 0x013 | `clear_field` | - | - |
| 0x014 | `hide_carried_pets` | - | - |
| 0x015 | `restore_field` | - | - |
| 0x016 | `place` | Person, Number, Number, Direction | - |
| 0x017 | `place_animal` | Person, Number, Number, Direction, Number | - |
| 0x018 | `place_as` | Person, Number, Number, Direction, Number | - |
| 0x019 | `x_of` | Person | Number |
| 0x01A | `y_of` | Person | Number |
| 0x01B | `place_of` | Person | Place |
| 0x01C | `face` | Person, Direction | - |
| 0x01D | `face_now` | Person, Direction | - |
| 0x01E | `put_at` | Person, Number, Number | - |
| 0x01F | `facing` | Person | Direction |
| 0x020 | `set_draw_priority` | Person, Number | - |
| 0x022 | `pose` | Person, Number | - |
| 0x024 | `player_action` | Number | - |
| 0x025 | `animation_step_over` | Person | YesNo |
| 0x026 | `walk_x` | Person, Number, Number | - |
| 0x027 | `walk_y` | Person, Number, Number | - |
| 0x028 | `walking` | Person | YesNo |
| 0x029 | `hide` | Person | - |
| 0x02A | `show_sign` | Person, Sign, Number | - |
| 0x02B | `hide_sign` | Person | - |
| 0x02C | `place_sprite_team` | Person, Number, Number, Number | - |
| 0x02D | `say` | Text | - |
| 0x02E | `say_slowly` | Text | - |
| 0x02F | `say_fast` | Text | - |
| 0x030 | `say_at_once` | Text | - |
| 0x031 | `menu` | Text, Text, Number | - |
| 0x032 | `menu` | Text, Text, Text, Number | - |
| 0x033 | `menu` | Text, Text, Text, Text, Number | - |
| 0x034 | `menu` | Text, Text, Text, Text, Text, Number | - |
| 0x035 | `menu` | Text, Text, Text, Text, Text, Text, Number | - |
| 0x036 | `question` | Text, Text, Text, Number | - |
| 0x037 | `question` | Text, Text, Text, Text, Number | - |
| 0x038 | `question` | Text, Text, Text, Text, Text, Number | - |
| 0x039 | `chosen` | - | Number |
| 0x03A | `clear_text` | - | - |
| 0x03B | `slot_text` | Number, Text | - |
| 0x03C | `slot_number` | Number, Number | - |
| 0x03D | `slot_digits` | Number, Number | - |
| 0x03E | `talk_window` | Person, Person, Person, Person, Number, Number, Number | Number |
| 0x03F | `talk_names` | Person, Person | - |
| 0x040 | `talk_background` | Number | - |
| 0x041 | `talk_speaking` | YesNo, YesNo | - |
| 0x042 | `talk_moods` | Number, Number | - |
| 0x043 | `talk_portraits` | Person, Person | - |
| 0x044 | `talk_background_of` | Place | Number |
| 0x045 | `current_place` | - | Place |
| 0x046 | `leave_place` | - | - |
| 0x047 | `new_spot_behind_door` | - | - |
| 0x048 | `new_spot_at_mine_entrance` | - | - |
| 0x049 | `new_spot_mine_below` | - | - |
| 0x04A | `new_spot_in_mine` | - | - |
| 0x04B | `set_new_place` | Place | - |
| 0x04C | `change_place` | - | - |
| 0x04D | `arrive` | - | - |
| 0x04E | `look_at` | Place, Number, Number | - |
| 0x04F | `look_at_in_season` | Place, Number, Number, Season | - |
| 0x050 | `pan_to` | Number, Number, Number | - |
| 0x051 | `panning` | - | YesNo |
| 0x052 | `shake` | Number, Number | - |
| 0x053 | `shaking` | - | YesNo |
| 0x054 | `music` | Music | - |
| 0x055 | `stop_music` | Number | Music |
| 0x056 | `sound` | Sound | - |
| 0x057 | `stop_sound` | - | - |
| 0x058 | `music_here` | - | Music |
| 0x059 | `fade` | Number, Number, Number | - |
| 0x05A | `fading` | Number | YesNo |
| 0x05B | `flag` | Flag | YesNo |
| 0x05C | `set_flag` | Flag, YesNo | - |
| 0x05D | `weather` | - | Number |
| 0x05E | `weather_tomorrow` | - | Number |
| 0x05F | `year` | - | Number |
| 0x060 | `season` | - | Season |
| 0x061 | `day` | - | Number |
| 0x062 | `hour` | - | Number |
| 0x063 | `minute` | - | Number |
| 0x064 | `weekday` | - | Weekday |
| 0x065 | `set_date` | Number, Season, Number, Number, Number | - |
| 0x066 | `advance_clock_to` | Number, Number | - |
| 0x067 | `next_day` | - | - |
| 0x068 | `skip_three_years` | - | - |
| 0x069 | `has_item_in` | Slot | YesNo |
| 0x06A | `item_in` | Slot | Item |
| 0x06B | `level_in` | Slot | Number |
| 0x06C | `count_in` | Slot | Number |
| 0x06D | `lift_held_item` | - | - |
| 0x06E | `item_in_motion` | - | YesNo |
| 0x06F | `player_stand` | - | - |
| 0x070 | `take_item` | Slot, YesNo | - |
| 0x071 | `lift_item` | Slot, Item, Number, Number | - |
| 0x073 | `next_picture` | - | - |
| 0x074 | `give_item` | Slot, Item, Number, Number | - |
| 0x076 | `add_stamina` | Number | - |
| 0x077 | `fill_stamina` | - | - |
| 0x078 | `reduce_fatigue` | Number | - |
| 0x079 | `clear_fatigue` | - | - |
| 0x07A | `ship` | Item, Number, Number, Number | - |
| 0x07B | `show_carried` | YesNo | - |
| 0x07C | `riding_horse` | - | YesNo |
| 0x07E | `is_food` | Item, Number | YesNo |
| 0x07F | `is_dish` | Item, Number | YesNo |
| 0x080 | `gift_reaction` | Person, Item, Number | Number |
| 0x081 | `remove_all` | Item, Number | - |
| 0x082 | `find_item` | Storage, Item, Number | Number |
| 0x083 | `clear_slot` | Storage, Number | - |
| 0x084 | `store_item` | Storage, Item, Number, Number | - |
| 0x085 | `has_room` | Storage, Item, Number, Number | YesNo |
| 0x086 | `birthday_today` | Person | YesNo |
| 0x087 | `friendship` | Person | Number |
| 0x088 | `add_friendship` | Person, Number | - |
| 0x089 | `set_friendship` | Person, Number | - |
| 0x08A | `affection` | Person | Number |
| 0x08B | `add_affection` | Person, Number | - |
| 0x08C | `set_affection` | Person, Number | - |
| 0x08E | `mark_talked` | Person | - |
| 0x08F | `set_met` | Person, YesNo | - |
| 0x091 | `child_affection` | - | Number |
| 0x092 | `set_wedding_date` | Person, Season, Number | - |
| 0x093 | `wedding_today` | Person | YesNo |
| 0x094 | `anniversary_today` | - | YesNo |
| 0x095 | `mark_given` | Person | - |
| 0x096 | `talked_today` | Person | YesNo |
| 0x097 | `talked_here` | Person | YesNo |
| 0x098 | `has_met` | Person | YesNo |
| 0x099 | `given_today` | Person | YesNo |
| 0x09A | `current_screen` | - | Number |
| 0x09B | `show_screen` | Number | Number |
| 0x09C | `enter_name` | Person | Number |
| 0x09D | `animal_game` | Person, Number, Number | - |
| 0x09E | `tv_program` | Number | Number |
| 0x09F | `set_furniture` | Number, YesNo | - |
| 0x0A0 | `money` | - | Number |
| 0x0A1 | `add_money` | Number | - |
| 0x0A2 | `set_money` | Number | - |
| 0x0A3 | `medals` | - | Number |
| 0x0A4 | `add_medals` | Number | - |
| 0x0A5 | `set_medals` | Number | - |
| 0x0A6 | `unread_count` | Number | Number |
| 0x0A7 | `send_animal_away` | Person | - |
| 0x0A8 | `call_animals_back` | - | - |
| 0x0A9 | `dish_rank` | - | Number |
| 0x0AA | `in_collection` | Number | YesNo |
| 0x0AB | `add_to_collection` | Number | - |
| 0x0AC | `var` | Variable | Number |
| 0x0AD | `set_var` | Variable, Number | - |
| 0x0AE | `add_var` | Variable, Number | - |
| 0x0B0 | `open_mine_door` | Number | - |
| 0x0B1 | `open_door` | Number | - |
| 0x0B2 | `close_door` | Number | - |
| 0x0B3 | `door_used` | - | Number |
| 0x0B4 | `add_map_animation` | Number | - |
| 0x0B5 | `apply_patch_set` | Number | - |
| 0x0B6 | `draw_farm_building` | Number, Number, Number, Number | - |
| 0x0B7 | `draw_field_cell` | Number, Number, Number | - |
| 0x0B8 | `put_patch` | Number, Number, Number | - |
| 0x0B9 | `erase_patch` | Number, Number, Number | - |
| 0x0BA | `reload_place` | - | - |
| 0x0BB | `clear_mine_cell` | Number, Number | - |
| 0x0BC | `set_stock` | Number, Number | - |
| 0x0BD | `stock_of` | Number | Number |
| 0x0BE | `raise_stock` | Number, Number | - |
| 0x0BF | `lower_stock` | Number, Number | - |
| 0x0C0 | `strip_begin` | - | - |
| 0x0C1 | `strip_load` | Number, Number, Number, Number | - |
| 0x0C2 | `strip_wipe_in` | Number, Number, Number | - |
| 0x0C3 | `strip_grow` | Number | - |
| 0x0C4 | `strip_slide` | Number, Number, Number | - |
| 0x0C5 | `strip_shrink` | Number | - |
| 0x0C6 | `strip_wipe_out` | Number | - |
| 0x0C7 | `strip_end` | - | - |
| 0x0C8 | `strip_busy` | Number | YesNo |
| 0x0C9 | `hide_clock` | - | - |
| 0x0CA | `show_clock` | - | - |
| 0x0CE | `choose_building_spot` | - | - |
| 0x0CF | `building_spot_result` | - | Number |
| 0x0D0 | `cancel_sprite_hire` | - | YesNo |
| 0x0D1 | `can_cancel_sprite_hire` | - | YesNo |
| 0x0D2 | `can_restore_sprites` | - | YesNo |
| 0x0D3 | `sprite_stamina_level` | - | Number |
| 0x0D5 | `any_dry_crop` | - | YesNo |
| 0x0D6 | `any_debris` | - | YesNo |
| 0x0D7 | `any_harvestable` | - | YesNo |
| 0x0D8 | `count_crops` | Place | Number |
| 0x0D9 | `count_debris` | Place | Number |
| 0x0DA | `count_harvestable` | Place | Number |
| 0x0DC | `sprite_timer_full` | Person | YesNo |
| 0x0DD | `restore_sprites` | - | - |
| 0x0DE | `sprites_found` | - | Number |
| 0x0DF | `find_sprite` | Person | - |
| 0x0E0 | `sprite_hire_waiting` | - | YesNo |
| 0x0E1 | `sprites_hired` | - | YesNo |
| 0x0E5 | `contest_wins` | Person, Number | Number |
| 0x0E6 | `add_contest_win` | Person, Number | - |
| 0x0E7 | `birth_due` | - | YesNo |
| 0x0E8 | `animal_died` | - | YesNo |
| 0x0E9 | `improve_product` | Person | - |
| 0x0EA | `count_animals` | Animal, Stage, Health | Number |
| 0x0EB | `count_barns` | - | Number |
| 0x0EC | `count_coops` | - | Number |
| 0x0ED | `incubation_days` | Place | Number |
| 0x0EE | `start_incubation` | Place, Number, Number | - |
| 0x0EF | `remove_animals` | Animal, Health | - |
| 0x0F0 | `report_ill_animals` | - | - |
| 0x0F1 | `slot_name` | Number, Person | - |
| 0x0F3 | `add_newborn` | YesNo | Person |
| 0x0F4 | `count_animals` | Animal | Number |
| 0x0F5 | `animal_kind` | Person | Animal |
| 0x0F6 | `animal_stage` | Person | Stage |
| 0x0F7 | `animal_health` | Person | Health |
| 0x0F8 | `has_all_wool` | Person | YesNo |
| 0x0F9 | `cow_look` | Person | Number |
| 0x0FA | `cure_all_animals` | - | - |
| 0x0FB | `show_picture` | Number | - |
| 0x0FC | `days_expecting` | Person | Number |
| 0x0FD | `animal_in_front` | - | Person |
| 0x0FE | `make_pregnant` | Person | - |
| 0x0FF | `cure_animal` | Person | - |
| 0x100 | `barn_busy` | Place | YesNo |
| 0x101 | `chosen_animal` | - | Person |
| 0x102 | `remove_animal` | Person | - |
| 0x103 | `reset_grown_crops` | - | - |
| 0x104 | `multiply_income` | Number | - |
| 0x105 | `count_item` | Item, Number | Number |
| 0x106 | `tool_experience` | Number | Number |
| 0x107 | `house_level` | - | Number |
| 0x108 | `add_stock` | Stock, Number | Number |
| 0x109 | `add_item` | Item, Number, Number | Number |
| 0x10A | `stamina` | - | Number |
| 0x10B | `fatigue` | - | Number |
| 0x10C | `ship_big_crop` | - | - |
| 0x10D | `counter` | Number | Number |
| 0x10E | `set_counter` | Number, Number | - |
| 0x113 | `slot_item_name` | Number, Item | - |
| 0x114 | `slot_fish_name` | Number, Number | - |
| 0x115 | `slot_animal_variant` | Number, Number | - |
| 0x116 | `show_sprite` | Number, Number, Number, Number, Number | - |
| 0x117 | `move_sprite` | Number, Number, Number | - |
| 0x118 | `sprite_priority` | Number, Number | - |
| 0x119 | `hide_sprite` | Number | - |
| 0x11D | `add_to_collection_again` | Number | - |
| 0x11E | `place_extra_figure` | Person, Number, Number | - |
| 0x11F | `show_tv_picture` | Number | - |
| 0x120 | `hide_tv_picture` | - | - |
| 0x121 | `show_map_icon` | Number, Number, Number | - |
| 0x122 | `tv_game_start` | Number | - |
| 0x123 | `tv_game_stop` | - | - |
| 0x124 | `fish_caught` | Number | Number |
| 0x125 | `fish_caught_total` | - | Number |
| 0x126 | `shipped_total` | - | Number |
| 0x127 | `return_to_title` | - | - |
| 0x128 | `show_credits` | - | Number |
| 0x129 | `sleep` | - | - |
| 0x12B | `mine_floor` | - | Number |
| 0x12C | `knows_recipes_for` | Number | YesNo |
| 0x12D | `carry_out_order` | Number | - |
| 0x12E | `set_tool_level` | Number, Number | - |
| 0x12F | `has_no_buildings` | - | YesNo |
| 0x132 | `has_building` | Number | YesNo |
| 0x133 | `show_affection_panel` | Person | - |
| 0x134 | `clock_fast` | - | - |
| 0x135 | `clock_normal` | - | - |
| 0x138 | `load_item_colors` | Item | - |
| 0x139 | `load_item_colors_at_level` | Item, Number | - |
| 0x13B | `set_position` | Person, Number, Number | - |
| 0x13C | `resume_player_action` | - | - |

Details that the table does not show:

* 0x073 `next_picture` does nothing in this version.
* 0x085 `has_room` ignores its last number. 0x0DC `sprite_timer_full` ignores the person and 0x104 `multiply_income` the
  number: it sets the multiplier of the next income (`GameDataFBC::incomeMultiplier`) to a random 2..5.
* 0x08A `affection` leaves nothing on the stack for anyone but a villager or a farm animal, 0x094 `anniversary_today`
  nothing when the player is not married.
* 0x096 `talked_today` and 0x099 `given_today` read flags that `HumanNpc_DailyUpdate` clears; 0x097 `talked_here` is also
  cleared when the villager goes to the next stop; 0x098 `has_met` is never cleared.

## Commands without a name

| number | parameters | gives back | what the code does |
|---|---|---|---|
| 0x021 | Person, Number | - | sets the sprite flag byte 0x1D of the figure |
| 0x023 | Person, Number, YesNo | - | like `pose` (0x022), with a flag for keeping the current frame |
| 0x072 | - | YesNo | player: ends the actions of Player+0xB4 / +0xFC (carrying) with animation 0x23; 0 if there was none |
| 0x075 | Number | - | nothing |
| 0x07D | Item, Number | YesNo | always 1 |
| 0x08D | Person | Number | `NpcRef::GetCounter`: days since the last talk or gift |
| 0x090 | - | Number | `Marriage_GetSpouseValue2` |
| 0x0AF | - | - | `MineGrid_EraseTopPatch` |
| 0x0CB | - | YesNo | the player has a DVD player and at least one DVD (game flags 0x47..0x33A) |
| 0x0CC | - | YesNo | any of the game flags 0x689..0x6BD is set |
| 0x0CD | - | YesNo | `Maker_HasReadyProduct(2)` |
| 0x0D4 | - | YesNo | the lumber shed or the stone shed stands |
| 0x0DB | Person | Number | a value of a Harvest Sprite (accessor v10), 0 for others |
| 0x0E2 | Person, Number | - | adds to a value of a Harvest Sprite (Add10) |
| 0x0E3 / 0x0E4 | Animal / Animal, Number | Number / - | reads / writes a value of a farm animal (accessors vF0 / vF4) |
| 0x0F2 | - | Number | kind of the animal that is due to be born or hatched |
| 0x10F / 0x110 | Number | YesNo / - | tests / sets the game flag 0x6BE + number |
| 0x111 | Number | - | sets the game flag 0x33B + number |
| 0x112 | - | YesNo | the byte FieldScene+0xC03 is not 0 |
| 0x11A | - | Number | number of basement rooms |
| 0x11B / 0x11C | Number / Number, Item | Item / - | season stone of a basement room: reads / sets it |
| 0x12A | Slot, Number, Number | Number | puts string b of cons_msg block 0xA into the slot, gives back c * 0x260 + b |
| 0x130 | - | Number | `GameCounter_Get(0xD)` |
| 0x131 | - | Number | reads and clears GameData+0x8E46; 1 if one of the two words at +0x8E50 is not -1 |
| 0x136 / 0x137 | - | - | player action 0x17 or 0x16 / 0x19 or 0x18, depending on FieldScene+0xC09 |
| 0x13A | Person | - | clears the byte 0x37 of the figure |
| 0x13D | - | YesNo | FieldScene+0xC09 is 0x10, 0x11, 0x13 or 0x14 |
