/* ps1_constants.h: names for the numbers the game code compares and stores.

   Only #defines, each with the plain value the code uses. An enum, a cast or a U suffix would be a new declaration or a new
   type, and either can change the code SHC generates.
   A value gets a name here when the code or ENGINE.md shows what it means. The others stay numbers in the source. */
#ifndef PS1_CONSTANTS_H
#define PS1_CONSTANTS_H

/* Buttons: Fighter.held/pressed/released, PadButtons.cur/press, PadState.held/trig. */
#define BTN_B 2
#define BTN_A 4
#define BTN_START 8
#define BTN_UP 0x10
#define BTN_DOWN 0x20
#define BTN_LEFT 0x40
#define BTN_RIGHT 0x80
#define BTN_Y 0x200
#define BTN_X 0x400
#define BTN_R 0x10000 /* set by game_pad_update when the trigger is pulled */
#define BTN_L 0x20000
#define BTN_DIRS 0xF0 /* any direction */
#define BTN_UP_DOWN 0x30
#define BTN_LEFT_RIGHT 0xC0
#define BTN_XY 0x600 /* the two attack buttons */
#define BTN_AX 0x404 /* the chords of a power attack */
#define BTN_AY 0x204

/* Character ids: Fighter.chara, WinRecord.chara. */
#define CHARA_FALCON 0
#define CHARA_RYOMA 1
#define CHARA_WANGTANG 2
#define CHARA_JACK 3
#define CHARA_GUNROCK 4
#define CHARA_GARUDA 5
#define CHARA_AYAME 6
#define CHARA_ROUGE 7
#define CHARA_KRAKEN 8
#define CHARA_VALGAS 9
#define CHARA_VALGAS_BOSS 10 /* second form, the last opponent */

/* Fighter.state_id and state_prev: index of g_pl_state_enter_tbl and g_pl_state_update_tbl (43 states).
   1 and 3 share the handlers of 0 and 2. 12, 18, 19, 20 and 40 have no name yet. */
#define PL_STATE_IDLE 0
#define PL_STATE_WALK 2
#define PL_STATE_JUMP_START 4 /* up to 4 frames on the ground */
#define PL_STATE_JUMP 5 /* in the air, under control */
#define PL_STATE_LAND 6
#define PL_STATE_SIDESTEP 7 /* hop or circle around the opponent */
#define PL_STATE_ROUND_LOST 8 /* waits while the winner poses */
#define PL_STATE_ITEM_GUARD 9 /* blocks a hit with a held item of kind 11 */
#define PL_STATE_ATTACK 10
#define PL_STATE_SPECIAL 11 /* attack of the power form */
#define PL_STATE_STUN 13 /* until the player mashes out of it */
#define PL_STATE_FALL 14
#define PL_STATE_DOWN 15
#define PL_STATE_GET_UP 16
#define PL_STATE_VAULT 17
#define PL_STATE_RESULT_POSE 21
#define PL_STATE_ENTRANCE 22
#define PL_STATE_POWER_CHANGE 23
#define PL_STATE_RECOVER 24 /* out of a hit reaction */
#define PL_STATE_PICKUP_BUSY 25 /* picks up an object whose mode is not 0 */
#define PL_STATE_CLIMB_FRONT 26 /* object of kind 3, faces the way the object does */
#define PL_STATE_HIT 27 /* runs the hit reaction */
#define PL_STATE_THROW 28
#define PL_STATE_THROWN 29
#define PL_STATE_HANG_HOP 30 /* hops back from an edge */
#define PL_STATE_RUN 31
#define PL_STATE_RUN_STOP 32
#define PL_STATE_CHAR_ACTION 33 /* g_char_state31_update_tab */
#define PL_STATE_CLIMB 34 /* object of kind 2 */
#define PL_STATE_PICKUP 35
#define PL_STATE_HANG 36 /* wall entry of kind 9 */
#define PL_STATE_THROW_TRY 37
#define PL_STATE_WALL_JUMP 38
#define PL_STATE_HANG_BAR 39 /* wall entry of kind 10, moves along its long side */
#define PL_STATE_SWING 41 /* object of kind 4: hangs from it, then leaps off */
#define PL_STATE_TRANSFORM 42 /* Valgas becomes the last boss */

/* Motion banks, the second argument of pl_start_motion, and the motion ids of each bank. MOTION(bank, id) is the number that
   the sound tables switch on: (motion_bank << 8) + motion_id. Attack ids 0 to 31 and 96 to 114 differ per character, so they
   stay numbers, as do the ids no function explains. */
#define MOT_BANK_BASIC 0
#define MOT_BANK_ATTACK \
    1 /* the same id is the same kind of attack, each character has a motion of its own */
#define MOT_BANK_COMMON 2 /* items, hits, climbing */
#define MOT_BANK_SCENE 3 /* entrance, result, power change */
#define MOT_BANK_POWER 4 /* power attacks that hold the opponent; its part starts at id 48 */
#define MOTION(bank, id) (((bank) << 8) + (id))

/* MOT_BANK_BASIC */
#define MOT_IDLE 0
#define MOT_WALK_AHEAD 3
#define MOT_WALK_BACK 4
#define MOT_JUMP_START 5
#define MOT_FALL 6 /* also the first jump */
#define MOT_JUMP_LATE 7
#define MOT_FALL_AFTER_MOVE 8 /* out of an attack or a sidestep */
#define MOT_LAND 9
#define MOT_JUMP_UP 10 /* second jump without the stick, jump out of a run */
#define MOT_JUMP_AHEAD 13 /* second jump ahead or sideways, jump off a wall */
#define MOT_JUMP_BACK 16
#define MOT_SIDESTEP_A 20 /* the four hops of k_pl_state07_motions */
#define MOT_SIDESTEP_B 21
#define MOT_SIDESTEP_C 22
#define MOT_SIDESTEP_D 23
#define MOT_RUN_START 24
#define MOT_RUN 25
#define MOT_RUN_STOP 26
#define MOT_WALK_SIDE_A 27 /* Fighter.move_dir 2 */
#define MOT_WALK_SIDE_B 28 /* Fighter.move_dir 1 */
#define MOT_RECOIL_A 33 /* pushed by a blocked hit */
#define MOT_RECOIL_A_END 34
#define MOT_RECOIL_B 35
#define MOT_RECOIL_B_END 36
#define MOT_RECOIL_AIR 37
#define MOT_RECOIL_AIR_END 38
#define MOT_SIDESTEP_CIRCLE 41
#define MOT_VAULT_START 48
#define MOT_JACK_GET_UP_BACK 51 /* Jack has his own two */
#define MOT_JACK_GET_UP_FRONT 52
#define MOT_THROW_COUNTER 55 /* pl_state28_sub2: the fighter and the opponent */
#define MOT_THROW_COUNTERED 56
#define MOT_VAULT_TOP 57
#define MOT_VAULT_OFF 58
#define MOT_RECOIL_CARRY 91 /* with a stage object in the hands */

/* MOT_BANK_ATTACK */
#define MOT_DIVE_START 53 /* MOVE_CLASS_DIVE */
#define MOT_DIVE 54
#define MOT_DIVE_NEXT 55 /* on the opponent, or landed: differs per character */
#define MOT_DIVE_END 56
#define MOT_BEHIND_Y 57 /* MOVE_CLASS_BEHIND */
#define MOT_KICK_OBJECT 59
#define MOT_THROW_OBJECT 60
#define MOT_EDGE_KICK 71 /* MOVE_CLASS_EDGE and _BAR without letting go */
#define MOT_BEHIND_X 74
#define MOT_GET_UP_ATTACK_BACK 75
#define MOT_GET_UP_ATTACK_FRONT 76
#define MOT_KICK_OBJECT_AHEAD 78
#define MOT_BREAK_FREE 82 /* state 19 */
#define MOT_THROW_ESCAPE 83
#define MOT_THROW_TRY 84
#define MOT_THROW_HOLD 86
#define MOT_THROW_HELD 87 /* the opponent */
#define MOT_DIVE_LAND 146
#define MOT_POLE_START 147 /* MOVE_CLASS_POLE */
#define MOT_POLE_SPIN 148
#define MOT_POLE_END 149
#define MOT_POLE_JUMP_START 150 /* MOVE_CLASS_POLE_JUMP */
#define MOT_POLE_JUMP 151
#define MOT_POLE_JUMP_END 152
#define MOT_KICK_OBJECT_BEHIND 153
#define MOT_KICK_OBJECT_BEHIND_END 154
#define MOT_WALL_RUN_START 156 /* MOVE_CLASS_WALL_RUN */
#define MOT_WALL_RUN 157
#define MOT_WALL_AIR_START 159 /* MOVE_CLASS_WALL_AIR */
#define MOT_WALL_AIR 160
#define MOT_WALL_AIR_END 161
#define MOT_EDGE_START 162 /* MOVE_CLASS_EDGE and _BAR */
#define MOT_EDGE_FLIGHT 163
#define MOT_EDGE_LAND 164
#define MOT_EDGE_BOUNCE 170
#define MOT_EDGE_BOUNCE_LAND 171

/* MOT_BANK_COMMON: one set of motions per kind of held item. CARRY is a stage object or the big bomb, BOMB also the bottle,
   GUN the recoil and stream guns, BURST both burst guns, SWING the three weapons to strike with. */
#define MOT_STRETCH_IDLE 26
#define MOT_STRETCH_WALK 31
#define MOT_STRETCH_JUMP_START 32
#define MOT_GUARD_IDLE 55
#define MOT_GUARD_WALK 56
#define MOT_GUARD_RUN_START 57
#define MOT_GUARD_RUN 58
#define MOT_GUARD_RUN_STOP 59
#define MOT_STRETCH_FALL 66
#define MOT_STRETCH_LAND 67
#define MOT_STRETCH_RUN_START 68
#define MOT_STRETCH_RUN 72
#define MOT_STRETCH_RUN_STOP 73
#define MOT_STRETCH_USE 74
#define MOT_STRIKE_RUN_START 78
#define MOT_BURST_IDLE 81
#define MOT_BURST_WALK 82
#define MOT_BURST_JUMP_START 83
#define MOT_BURST_FALL 84
#define MOT_BURST_LAND 85
#define MOT_BURST_USE 86
#define MOT_BURST_USE_NEXT 87
#define MOT_BURST_USE_AIR 88
#define MOT_BURST_USE_AIR_NEXT 89
#define MOT_POLE_PULL_START 90 /* pl_mode10_alt */
#define MOT_POLE_PULL 91
#define MOT_GUARD_JUMP_START 92
#define MOT_GUARD_FALL 93
#define MOT_GUARD_LAND 95
#define MOT_STRETCH_USE_NEXT 100
#define MOT_STRETCH_USE_AIR 101
#define MOT_STRETCH_USE_AIR_NEXT 102
#define MOT_AUTO_IDLE 104
#define MOT_AUTO_WALK 105
#define MOT_AUTO_JUMP_START 106
#define MOT_AUTO_FALL 107
#define MOT_GUARD_BLOCK 109 /* PL_STATE_ITEM_GUARD */
#define MOT_GUARD_BLOCK_NEXT 110
#define MOT_GUARD_BLOCK_AIR 113
#define MOT_GUARD_BLOCK_AIR_NEXT 114
#define MOT_AUTO_LAND 118
#define MOT_AUTO_USE 119
#define MOT_AUTO_USE_NEXT 120
#define MOT_AUTO_USE_AIR 121
#define MOT_AUTO_USE_AIR_NEXT 122
#define MOT_SWING_IDLE 194
#define MOT_SWING_WALK 196
#define MOT_SWING_USE 197
#define MOT_SWING_JUMP_START 198
#define MOT_SWING_FALL 199
#define MOT_SWING_LAND 200
#define MOT_SWING_USE_AIR 201
#define MOT_SWING_RUN_START 202
#define MOT_SWING_RUN 203
#define MOT_SWING_RUN_STOP 204
#define MOT_CARRY_IDLE 220
#define MOT_CARRY_WALK 221
#define MOT_CARRY_JUMP_START 222
#define MOT_CARRY_FALL 223
#define MOT_CARRY_LAND 224
#define MOT_CARRY_THROW_AIR 225 /* on the ground: MOT_THROW_OBJECT */
#define MOT_ITEM_PICKUP 226
#define MOT_BOMB_IDLE 230
#define MOT_BOMB_WALK 231
#define MOT_BOMB_JUMP_START 232
#define MOT_BOMB_FALL 233
#define MOT_BOMB_LAND 234
#define MOT_BOMB_USE 235
#define MOT_BOMB_USE_AIR 236
#define MOT_GUN_IDLE 238
#define MOT_GUN_WALK 239
#define MOT_GUN_JUMP_START 240
#define MOT_GUN_FALL 241
#define MOT_GUN_LAND 242
#define MOT_RECOIL_GUN_USE 243
#define MOT_RECOIL_GUN_USE_AIR 244
#define MOT_STREAM_GUN_USE 245
#define MOT_STREAM_GUN_USE_AIR 246
#define MOT_STRIKE_IDLE 248
#define MOT_STRIKE_WALK 249
#define MOT_STRIKE_JUMP_START 250
#define MOT_STRIKE_FALL 251
#define MOT_STRIKE_LAND 252
#define MOT_STRIKE_USE 253
#define MOT_STRIKE_USE_AIR 254

/* MOT_BANK_COMMON: hits and what follows. BACK and FRONT are what the fighter lies on (hit_side). */
#define MOT_BOUNCE_BACK 99
#define MOT_CRUMPLE 108
#define MOT_CRUMPLE_FLIGHT 111
#define MOT_LAUNCH_SPIN 112
#define MOT_LAUNCH_SPIN_BOUNCE 115
#define MOT_LAUNCH_TURNED 116
#define MOT_LAUNCH_TURNED_FLIGHT 117
#define MOT_BOUNCE_FRONT 131
#define MOT_DOWN_BACK 144
#define MOT_DOWN_FRONT 145
#define MOT_GET_UP_BACK 146
#define MOT_GET_UP_FRONT 147
#define MOT_CRAWL_START 148 /* gets up after a stun with the stick held */
#define MOT_BURIED 149
#define MOT_KNOCKBACK 152
#define MOT_WALL_FALL 153
#define MOT_RECOVER_A 156
#define MOT_RECOVER_B 157
#define MOT_CRAWL 158
#define MOT_CRAWL_END 159
#define MOT_SQUASHED 160
#define MOT_DAZED 161
#define MOT_STAGGER_A 162
#define MOT_HIT_LYING_BACK 163 /* also the bounce after a fall off an edge */
#define MOT_PUSHED 167
#define MOT_LAUNCH_UP_BACK 171 /* hit from behind */
#define MOT_PUSHED_FALL 172
#define MOT_LAUNCH_UP_FRONT 173
#define MOT_MASH_HOLD 174
#define MOT_STUN 175
#define MOT_RUBBLE 176
#define MOT_LAUNCH_HIGH 177
#define MOT_RUBBLE_BOUNCE 178
#define MOT_STUCK 181
#define MOT_STUCK_JUMP_OUT 182
#define MOT_HIT_LYING_FRONT 185
#define MOT_GUARD_PUSHED_END 186
#define MOT_OFF_CLIMB 187
#define MOT_OFF_HANG 189
#define MOT_STAGGER_B 191
#define MOT_GUARD_PUSHED 192
#define MOT_RUBBLE_FLIGHT 193

/* MOT_BANK_COMMON: walls, edges and climbing. */
#define MOT_WALL_BUMP 205 /* an air attack ran into a wall */
#define MOT_WALL_JUMP 206
#define MOT_HANG_GRAB 207
#define MOT_HANG 208
#define MOT_HANG_MOVE 209
#define MOT_HANG_HOP 210
#define MOT_CLIMB_GRAB 211
#define MOT_CLIMB_HOLD 212
#define MOT_CLIMB_UP 213
#define MOT_CLIMB_DOWN 214
#define MOT_CLIMB_FRONT_GRAB 215
#define MOT_CLIMB_FRONT_HOLD 216
#define MOT_CLIMB_FRONT_UP 217
#define MOT_CLIMB_FRONT_DOWN 218

/* MOT_BANK_SCENE */
#define MOT_ENTRANCE_A 0
#define MOT_ENTRANCE_B 1
#define MOT_RESULT_A 2
#define MOT_RESULT_B 3
#define MOT_RESULT_A_NEXT 5
#define MOT_RESULT_B_NEXT 6
#define MOT_CHAR_ACTION 7 /* PL_STATE_CHAR_ACTION */
#define MOT_POWER_ON 8
#define MOT_POWER_OFF 9 /* 10 to 12 are the later parts, in an order that differs per character */
#define MOT_TRANSFORM_A 13 /* MOT_TRANSFORM_* is Valgas only: PL_STATE_TRANSFORM, its four phases */
#define MOT_TRANSFORM_B 14
#define MOT_TRANSFORM_C 15
#define MOT_TRANSFORM_D 16
#define MOT_OWN_AIR_JUMP \
    16 /* second jump of Falcon and Ayame: the same id, but motions are per character */

/* Fighter.ctrl: who moves the fighter. */
#define PL_CTRL_SELF 0
#define PL_CTRL_HIT 1 /* the hit reaction */
#define PL_CTRL_THROWING 2
#define PL_CTRL_THROWN 3 /* the opponent's throw */

/* Fighter.move_class, the third argument of pl_change_state for PL_STATE_ATTACK: from where an attack started. The
   pl_modeNN functions carry the same number. */
#define MOVE_CLASS_GROUND 0
#define MOVE_CLASS_AIR 1
#define MOVE_CLASS_RUN 2
#define MOVE_CLASS_AIR_2 3 /* second set of air attacks, run by the functions of class 1 */
#define MOVE_CLASS_DIVE 4
#define MOVE_CLASS_THROW_OBJECT 5 /* the carried stage object */
#define MOVE_CLASS_KICK_OBJECT 6 /* a stage object in reach */
#define MOVE_CLASS_POLE_JUMP 7
#define MOVE_CLASS_EDGE 8 /* out of PL_STATE_HANG */
#define MOVE_CLASS_BAR 9 /* out of PL_STATE_HANG_BAR */
#define MOVE_CLASS_POLE 10 /* the pole in reach */
#define MOVE_CLASS_WALL_RUN 11 /* off a wall, out of a run */
#define MOVE_CLASS_WALL_AIR 12 /* off a wall in the air, or off a climbed front */
#define MOVE_CLASS_BEHIND 13 /* the opponent is behind */
#define MOVE_CLASS_GET_UP 14
#define MOVE_CLASS_ITEM 15

/* Fighter.attack_button */
#define ATTACK_BUTTON_X 0
#define ATTACK_BUTTON_Y 1

/* Fighter.attack_kind of the ten playable characters in PL_STATE_SPECIAL. The chords press jump and the button together and
   need something in the gauge. The last boss counts its attacks in its own way. */
#define POWER_ATTACK_GROUND_X 1
#define POWER_ATTACK_GROUND_Y 2
#define POWER_ATTACK_AIR_X 3
#define POWER_ATTACK_AIR_Y 4
#define POWER_CHORD_GROUND_X 5
#define POWER_CHORD_GROUND_Y 6
#define POWER_CHORD_AIR_X 7
#define POWER_CHORD_AIR_Y 8

/* Fighter.throw_kind */
#define THROW_KIND_MOVE 0 /* a move of the character, g_pl_special_move_tbl */
#define THROW_KIND_HOLD 1 /* both spin and mash */
#define THROW_KIND_COUNTER 2
#define THROW_KIND_ESCAPE_A 3
#define THROW_KIND_ESCAPE_B 4

/* pad_get_type */
#define PAD_TYPE_NONE 0
#define PAD_TYPE_A 1 /* keycfg_spawn_pad_model_type_a draws it, and type_b the other */
#define PAD_TYPE_B 2

#define MOVE_CMD_END 99 /* MoveCmd.kind: end of the list */

/* Fighter.jump_kind, the third argument of pl_change_state for PL_STATE_JUMP. */
#define JUMP_NORMAL 0
#define JUMP_SECOND 1 /* in the air */
#define JUMP_FROM_RUN 2
#define JUMP_OFF_WALL 3
#define JUMP_EVADE 4
#define JUMP_OVER_TOP 5 /* over the top of a climbed front */
#define JUMP_FALL 6 /* no jump, just falls */

/* Fighter.hit_reaction_id: index of g_hit_reaction_tab, and AttackRecord type. pl_hitreact_resolve_reaction_id replaces the id of
   the record when health, height or the previous state asks for another one. 24 to 26 have no name yet. */
#define HITREACT_FLINCH 0 /* slides back on the feet */
#define HITREACT_LAUNCH 1 /* the fighter may recover in the air */
#define HITREACT_LAUNCH_HARD 2 /* no recovery: also a defeat by stun */
#define HITREACT_LAUNCH_SPIN 3
#define HITREACT_LAUNCH_UP 4
#define HITREACT_CRUMPLE 5 /* sinks down first, then flies */
#define HITREACT_LAUNCH_TURNED 6 /* turned to the opponent, flies after a wait */
#define HITREACT_SHAKEN 7 /* shakes for 120 frames */
#define HITREACT_SQUASHED 8
#define HITREACT_DAZED 9 /* 180 frames */
#define HITREACT_MASH_HOLD 10 /* unused */
#define HITREACT_BURIED 11 /* until mashed free */
#define HITREACT_OBJECT_HOLD 12 /* caught by a stage object of kind 14 */
#define HITREACT_HIT_LYING 13
#define HITREACT_STAGGER 14
#define HITREACT_PUSHED 15
#define HITREACT_LAUNCH_HIGH 16 /* comes down as HITREACT_STUCK */
#define HITREACT_GUARD_PUSHED 17 /* the held item blocked the hit */
#define HITREACT_STUCK 18 /* in the ground for 180 frames */
#define HITREACT_OFF_CLIMB 19
#define HITREACT_OFF_HANG 20
#define HITREACT_RUBBLE 21 /* flies off with a trail of rubble */
#define HITREACT_WALL_BOUNCE 22
#define HITREACT_SPECIAL_HOLD 23 /* held by the opponent's power attack */
#define HITREACT_LAUNCH_POSED 27 /* the record picks the motion */
#define HITREACT_LOSE_FORM 28
#define HITREACT_GROUND_BOUNCE 29

/* Fighter.hit_side: from where the hit came. A fighter hit from the front lands on its back. */
#define HIT_SIDE_FRONT 0
#define HIT_SIDE_BACK 1
#define HIT_SIDE_FLANK_A 2 /* the two sides */
#define HIT_SIDE_FLANK_B 3

/* Fighter.status_effect: bits 0xE0 of HitRecord.effects, named after the tint they give. */
#define STATUS_MAGENTA 32 /* 300 frames, mashing shortens it */
#define STATUS_ORANGE 64
#define STATUS_CYCLE 96
#define STATUS_CYAN 128

/* pl_get_held_item_class: 0 = empty hands, 1 = a stage object, otherwise the item kind + 2. */
#define ITEM_CLASS_NONE 0
#define ITEM_CLASS_CARRY 1
#define ITEM_CLASS_RECOIL_GUN 2
#define ITEM_CLASS_STREAM_GUN 3
#define ITEM_CLASS_BURST_GUN_A 4
#define ITEM_CLASS_SWING_A 5 /* three weapons to strike with */
#define ITEM_CLASS_SWING_B 6
#define ITEM_CLASS_SWING_C 7
#define ITEM_CLASS_GROUND_STRIKE 8
#define ITEM_CLASS_BOMB_A 9
#define ITEM_CLASS_BOMB_B 10
#define ITEM_CLASS_BIG_BOMB 11 /* held like a carried object */
#define ITEM_CLASS_BOTTLE 12 /* burns */
#define ITEM_CLASS_GUARD 13
#define ITEM_CLASS_STRETCH 14
#define ITEM_CLASS_AUTO_GUN 15
#define ITEM_CLASS_BURST_GUN_B 16
#define ITEM_CLASS_PICKUP_A 17 /* pickups act at once and are not held */
#define ITEM_CLASS_PICKUP_B 18
#define ITEM_CLASS_PICKUP_C 19

/* GameObject.item_kind */
#define ITEM_KIND_RECOIL_GUN 0
#define ITEM_KIND_STREAM_GUN 1
#define ITEM_KIND_BURST_GUN_A 2
#define ITEM_KIND_SWING_A 3
#define ITEM_KIND_SWING_B 4
#define ITEM_KIND_SWING_C 5
#define ITEM_KIND_GROUND_STRIKE 6
#define ITEM_KIND_BOMB_A 7
#define ITEM_KIND_BOMB_B 8
#define ITEM_KIND_BIG_BOMB 9
#define ITEM_KIND_BOTTLE 10
#define ITEM_KIND_GUARD 11 /* blocks hits while it is held */
#define ITEM_KIND_STRETCH 12
#define ITEM_KIND_AUTO_GUN 13
#define ITEM_KIND_BURST_GUN_B 14
#define ITEM_KIND_PICKUP_A 15
#define ITEM_KIND_PICKUP_B 16
#define ITEM_KIND_PICKUP_C 17

/* Fighter.ground_mode */
#define GROUND_STAND 0
#define GROUND_RISE 1 /* getting up */
#define GROUND_AIR 2
#define GROUND_LYING 3

#define PL_HP_FULL 240

/* GameObject.cls: the ten object lists, the first argument of obj_create. 0 marks the two fighters. */
#define OBJ_CLASS_FIGHTER 0
#define OBJ_CLASS_FIGHTER_FX 1 /* effects, many of them bound to a fighter */
#define OBJ_CLASS_STAGE 2 /* items and stage objects */
#define OBJ_CLASS_SHOT 3 /* shots of items, gems */
#define OBJ_CLASS_GIMMICK 4 /* second objects of the stage gimmicks */
#define OBJ_CLASS_FX 5 /* effects, menu parts, screen texts */
#define OBJ_CLASS_DELAYED 6 /* act later: delayed sounds */
#define OBJ_CLASS_FX_LATE 7 /* updated after class 5 */

#define SLOT_NONE 2 /* GameObject.slot: the object belongs to no fighter */

/* GameObject.prio and Fighter.prio: one bit per light of g_fxslots. draw_set_layer_lighting uses the highest set bit whose
   light is on, so a flash (slots 3 and 4) replaces the scene light while it burns. */
#define LIGHT_SCENE 1
#define LIGHT_P1 2
#define LIGHT_P2 4
#define LIGHT_STEADY 32 /* slot 5: keeps the scene's own light through flashes */
#define LIGHTS_DEFAULT 25 /* slots 4, 3 and the scene */

/* GameObject.special_flag: how an object takes part in the pushing apart (hit_push_apart_*). */
#define PUSH_NORMAL 0
#define PUSH_FIXED 1 /* stays, the other one moves */
#define PUSH_OFF 2 /* neither pushes nor is pushed */

/* Shape of a hit volume: GameObject.shape, and the low four bits of the type byte of a hit table entry. */
#define SHAPE_SPHERE 0
#define SHAPE_CYLINDER 1
#define SHAPE_BOX 2

/* GameObject.kind of a class 2 object, as the fighters see it (obj_can_interact). */
#define OBJ_KIND_CARRY 1 /* stage object a fighter can pick up */
#define OBJ_KIND_CLIMB 2
#define OBJ_KIND_CLIMB_FRONT 3
#define OBJ_KIND_SWING 4
#define OBJ_KIND_ITEM 6

/* Rule of obj_can_interact and hit_find_interactable_contact: what the fighter wants to do with the object. */
#define INTERACT_ENABLED 0 /* only not switched off */
#define INTERACT_CLIMB 1
#define INTERACT_CLIMB_FRONT 2
#define INTERACT_VAULT 5 /* a stage object to carry whose record allows it */
#define INTERACT_HOLD 6
#define INTERACT_KICK 7
#define INTERACT_PUSH 9
#define INTERACT_ANY 10
#define INTERACT_SWING 11

/* GameObject.mode of an item */
#define ITEM_MODE_FREE 0 /* lies on the stage */
#define ITEM_MODE_GONE 3 /* taken away when its time on the stage is over */
#define ITEM_MODE_THROWN 4
#define ITEM_MODE_HELD 5
#define ITEM_MODE_USE 13 /* held, in use */
#define ITEM_MODE_FIRE 14
#define ITEM_MODE_SPECIAL_USE 15 /* bombs and the bottle: leaves the hand */
#define ITEM_MODE_FALLING 16
#define ITEM_MODE_EXPLODE 17
#define ITEM_MODE_CONSUMED 21

/* Sounds of snd_play_side_se (k_se_side) that have one meaning. The others stay numbers. */
#define SE_JUMP 13
#define SE_GRAB 14 /* an item, an edge, a pole */
#define SE_HIGH_JUMP 15
#define SE_STONES_OUT 17
#define SE_STONE_PICKUP 18
#define SE_POWER_CHANGE 19
#define SE_THROW 24
#define SE_BURST_GUN_A 26
#define SE_RECOIL_GUN 27
#define SE_STREAM_GUN 28
#define SE_OBJECT_KICK 35
#define SE_SPRING_BACK 36 /* a squashed fighter gets its size back */
#define SE_POWER_THROW_A 42 /* both at once */
#define SE_POWER_THROW_B 43
#define SE_CHEST_OPEN 45
#define SE_BOMB_BEEP 46 /* 3, 2 and 1 seconds before it explodes */
#define SE_ITEM_GUARD 51
#define SE_BURST_GUN_B 52
#define SE_BURST_GUN_B_MOVED 53 /* taken into the hand, thrown away */
#define SE_HEAL 54

/* Voices of snd_play_char_voice (k_se_char_voice) */
#define VOICE_THROW_OBJECT 9
#define VOICE_GRAB 15
#define VOICE_EVADE_JUMP 16
#define VOICE_HIGH_JUMP 17
#define VOICE_ITEM_PICKUP 18

/* Calls of the announcer, snd_play_se_indexed (k_se_common) */
#define CALL_KO 9
#define CALL_WIN 24
#define CALL_PERFECT 25
#define CALL_TIME_UP 27
#define CALL_CONTINUE 28
#define CALL_GAME_OVER 30

/* GameObject.mode of a stage object (obj_set_mode_owner) */
#define OBJ_MODE_FREE 0
#define OBJ_MODE_SHAKE 1 /* from a hit */
#define OBJ_MODE_BREAK 2
#define OBJ_MODE_GONE 3 /* until it comes back */
#define OBJ_MODE_DROPPED 4
#define OBJ_MODE_HELD 5
#define OBJ_MODE_THROWN_GROUND_X 6 /* where the thrower was, and the button */
#define OBJ_MODE_THROWN_GROUND_Y 7
#define OBJ_MODE_THROWN_AIR_X 8
#define OBJ_MODE_THROWN_AIR_Y 9
#define OBJ_MODE_KICKED 10
#define OBJ_MODE_KICKED_BACK 11
#define OBJ_MODE_SLIDING 12
#define OBJ_MODE_SWUNG 18 /* a pole used as a weapon */
#define OBJ_MODE_COMES_LOOSE 19 /* a fighter hangs from it */

/* GameObject.flags and ObjPart.flags: what mdl_apply_transform applies and how the object is drawn. */
#define DRAW_POS 1
#define DRAW_ROT_X 2
#define DRAW_ROT_Y 4
#define DRAW_ROT_Z 8
#define DRAW_SCALE 16
#define DRAW_BILLBOARD 32 /* faces the camera */
#define DRAW_TINT 0x200
#define DRAW_ALPHA 0x400
#define DRAW_POS_ROT 15
#define DRAW_POS_ROT_SCALE 31
#define DRAW_ALPHA_OFF 0xFBFF /* for &= */

/* GameState.stage: 0 to 9 are the stages of the select screen, not named yet. */
#define STAGE_LAST_BOSS 10

/* GameState.mode[0]: the phase of a match, index of g_tab_game_mode_handlers. 6, 7 and 9 also leave the match. */
#define MATCH_SETUP 0
#define MATCH_INTRO 1
#define MATCH_ROUND_START 2
#define MATCH_FIGHT 3
#define MATCH_ROUND_CALL 4
#define MATCH_ROUND_RESULT 5
#define MATCH_TO_GAME_OVER 8

/* GameState.results[0] and round_result[0]: how the round ended, in the upper four bits. The lower ones name the winner. */
#define ROUND_KO 0
#define ROUND_DOUBLE_KO 0x10
#define ROUND_TIME_UP 0x20

/* GameState.world_mode */
#define WORLD_RUNS 0
#define WORLD_STOPS 1
#define WORLD_FIGHTERS_ONLY 2

/* The byte at 0x0C7F2EE4 (GameWork.step[0], g_boot_screen_step[0]): what game_play_step runs. */
#define PLAY_RESET 0
#define PLAY_MENU 1
#define PLAY_CHARA_SELECT 2
#define PLAY_STAGE_SELECT 3
#define PLAY_MATCH 4
#define PLAY_AFTER_MATCH 5
#define PLAY_GAME_OVER_START 6
#define PLAY_GAME_OVER 7
#define PLAY_ENDING 8
#define PLAY_ENDING_SCENE 9

/* GameState.vs_mode and vs_kind: one bit per player slot. */
#define SLOT_MASK_P1 1
#define SLOT_MASK_P2 2
#define SLOT_MASK_BOTH 3

/* Binary angles: 0x10000 = 360 degrees. */
#define ANGLE_1 182
#define ANGLE_2 364
#define ANGLE_3 546
#define ANGLE_5 910
#define ANGLE_10 1820
#define ANGLE_15 2730
#define ANGLE_20 3640
#define ANGLE_25 4551
#define ANGLE_30 5461
#define ANGLE_45 0x2000
#define ANGLE_60 10922
#define ANGLE_75 13653
#define ANGLE_90 0x4000
#define ANGLE_135 0x6000
#define ANGLE_180 0x8000
#define ANGLE_270 0xC000
#define ANGLE_360 0x10000
#define ANGLE_MASK 0xFFFF
#define ANGLE_QUARTER_MASK \
    0xC000 /* a mask, not an angle: keeps the quarter turn; add ANGLE_45 first to round */
/* Turns a masked difference into -180..180 degrees: if (d & ANGLE_SIGN) d |= ANGLE_SIGN_EXT; */
#define ANGLE_SIGN 0x8000
#define ANGLE_SIGN_EXT 0xFFFF0000
/* degrees * ANGLE_TURN / DEGREES_TURN is a binary angle. */
#define ANGLE_TURN 65536.0f
#define DEGREES_TURN 360.0f
/* n * ANGLE_TURN_32 / DEGREES_TURN: the same for push_angle and launch_pitch, which count 32 steps a turn. */
#define ANGLE_TURN_32 737280.0f
/* cos and sin of (HEADING_BASE - heading) are the x and z of a heading (450 degrees); HEADING_BACK is the opposite way. */
#define HEADING_BASE 0x14000
#define HEADING_BACK 0x1C000

/* (unsigned int)(math_rand_float() * RAND_SPAN) % n: a random number below n. */
#define RAND_SPAN 255.0f

/* Fighter model part sets. */
#define PART_SET_BODY 0
#define PART_SET_FACE 1
#define PART_SET_HAND_R 2
#define PART_SET_HAND_L 3
#define PART_SET_EXTRA 4

/* AiSlot.level and mask: what may interrupt the running script. The higher level wins (ai_think). */
#define AI_INT_NONE 1
#define AI_INT_ITEM 2 /* an item in reach */
#define AI_INT_NEAR 4 /* the opponent is near */
#define AI_INT_NEAR_AHEAD 8 /* near and in front */
#define AI_INT_ATTACKED 16 /* the opponent starts an attack */
#define AI_INT_TARGET_DOWN 32
#define AI_INT_STUCK 64 /* walks without getting anywhere */
#define AI_INT_TARGET_CLIMBS 128
#define AI_INT_THREAT 256 /* an object is coming */
#define AI_INT_DOWN 512 /* down, getting up or stunned */
#define AI_INT_OBSTACLE 1024 /* something to jump on */
#define AI_INT_HIT 2048 /* hit into the air, or thrown */
#define AI_INT_CLIMB 4096 /* climbs, hangs or is blocked */
#define AI_TIMER_START 600

#endif
