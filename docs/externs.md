# Shared declarations

`include/ps1_globals.h` declares the game's data (1440 objects) and `include/ps1_protos.h` its functions (1595), each once. Units of `src/game/`
include them by `game/globals.h` and `game/protos.h` (two forwarders: the matching compiler looks for a header only from `src/`).

| | before | now |
|---|---|---|
| objects declared with conflicting types | 114 of 1,758 | 67 |
| functions declared with conflicting types | 583 of 4,352 | 78 |
| units on `ps1_globals.h` / `ps1_protos.h` | 0 | 559 / 349 |

## Why some units still declare their own

The types and the declarations are part of what SHC 5.0r32 compiles. Two cases stay local, always with the bytes as the test:

- **A reader needs another type.** The compiler sign-extends an argument by its prototype, and tells `char *` from a struct pointer when it
  allocates registers. Where the shared type changes the code, the unit defines `OWN_<name>` before the `#include` and declares its own
  type; the header leaves that name out for it. The tables below list every name with more than one type.
- **The code depends on the declarations themselves.** The compiler numbers symbols as it reads them, and ties between registers and pool
  constants follow the numbers. A unit whose code changes when its externs move to a header keeps them, with the same types. For a guarded
  name it also defines `OWN_<name>`, so an `OWN_` line alone does not mean that the type differs.

A new unit starts with `#include "game/globals.h"` and `#include "game/protos.h"`, and falls back to one of the two only if the build says so.

## Objects

"Guarded" is a name the header declares behind `#ifndef OWN_<name>`; the numbers count units that declare the name themselves.

| Object | Guarded | Types in use |
|---|---|---|
| `g_players` | yes | `Fighter []` 80, `char []` 54, `a struct of its own []` 12, `struct Player []` 4, `struct FighterView []` 1, `struct Pl_5 []` 1, `struct Pl []` 1, `struct Player_1 []` 1 |
| `g_spr_bank_player_fx` | yes | `ResModel []` 48, `char []` 16, `a struct of its own []` 2 |
| `g_game_state` | yes | `GameState` 25, `a struct of its own` 7, `struct G` 2 |
| `g_screen_fade_rgb` |  | `a struct of its own` 7, `int []` 6, `ScreenFade` 4, `unsigned int []` 2, `Rot3` 2, `struct FadeRgb` 1, `GameObject` 1 |
| `g_game_work` | yes | `GameWork` 12, `a struct of its own` 8, `struct G` 1, `unsigned char []` 1 |
| `g_res_kyoutsuu` | yes | `char []` 10, `int` 8, `char` 1, `ResModel` 1, `a struct of its own` 1, `void *` 1 |
| `g_res_stage_b` | yes | `char []` 11, `int` 3, `a struct of its own` 3, `char` 2 |
| `g_save_options` |  | `a struct of its own` 8, `SaveOptions` 7, `char []` 2, `struct SaveOptionsView` 1 |
| `g_cam_yaw16` | yes | `int` 8, `short` 7 |
| `g_pad_state` | yes | `PadState []` 10, `a struct of its own []` 4, `PadButtons` 1 |
| `g_player_win_records` | yes | `WinRecord []` 9, `a struct of its own []` 6 |
| `g_ai_slots` | yes | `AiSlot []` 12, `a struct of its own []` 1 |
| `g_frame_counter` | yes | `int` 8, `unsigned int` 4, `a struct of its own` 1 |
| `g_stage_id` | yes | `signed char` 12, `a struct of its own` 1 |
| `g_cam_records` | yes | `CamRecord []` 9, `a struct of its own []` 2 |
| `g_boot_screen_step` | yes | `unsigned char []` 6, `a struct of its own` 1 |
| `g_pad_buttons` | yes | `PadButtons []` 5, `a struct of its own []` 2 |
| `g_menu_option_work` |  | `a struct of its own` 5, `struct OptWork` 1 |
| `g_res_font` | yes | `int` 4, `char []` 2 |
| `g_pl_char_param_tbl` |  | `a struct of its own [][2]` 5 |
| `g_pl_motion_data` |  | `a struct of its own []` 5 |
| `g_res_art_model` |  | `a struct of its own` 3, `int` 2 |
| `g_2f11` |  | `signed char` 3, `a struct of its own` 1 |
| `g_hud_state` |  | `a struct of its own` 4 |
| `g_res_csel_ksel` | yes | `char []` 2, `a struct of its own` 2 |
| `g_res_csel_ssel` |  | `char []` 3, `ResModel` 1 |
| `g_res_stage_c` |  | `int` 3, `a struct of its own` 1 |
| `k_item_spawn_spots` |  | `a struct of its own [][3]` 2, `char []` 1 |
| `g_cmd_entry_groups` |  | `a struct of its own [][40]` 2, `char []` 1 |
| `g_pl_hit_freeze_timer` |  | `short` 2, `a struct of its own` 1 |
| `g_coin_work` |  | `a struct of its own` 2, `struct Scratch` 1 |
| `g_attack_record_tab` |  | `a struct of its own *[]` 2, `char *[]` 1 |
| `g_cam_forward_xz` |  | `Vec3` 2, `a struct of its own` 1 |
| `g_item_state` | yes | `a struct of its own` 1, `char []` 1, `ItemState` 1 |
| `g_res_capcom_logo` |  | `int` 2, `a struct of its own` 1 |
| `g_res_cockpit_faces` |  | `a struct of its own []` 2, `char []` 1 |
| `g_res_ending_b` |  | `int` 2, `a struct of its own` 1 |
| `g_res_syukyaku` | yes | `int` 2, `char []` 1 |
| `g_vmu_ctl` |  | `unsigned int` 2, `a struct of its own` 1 |
| `t1_e138` |  | `unsigned char []` 2, `unsigned char [][9]` 1 |
| `k_stage_corner_frame_alphas` |  | `a struct of its own` 1, `float []` 1 |
| `k_valgas_sp_defs` |  | `a struct of its own []` 2 |
| `k_item_weapon_timers` |  | `a struct of its own []` 2 |
| `k_pl_tex_entries` |  | `a struct of its own [][2]` 1, `a struct of its own [][2][2]` 1 |
| `g_keycfg_pad_press` |  | `a struct of its own []` 2 |
| `g_res_logo_models` |  | `int` 1, `void **` 1 |
| `g_start_both_sides` |  | `signed char` 1, `signed char []` 1 |
| `g_keycfg_saved` |  | `a struct of its own` 1, `struct OptBackup` 1 |
| `g8_c3f3` |  | `signed char []` 1, `unsigned char []` 1 |
| `g_363290` |  | `a struct of its own []` 2 |
| `g_363748` |  | `a struct of its own []` 2 |
| `g_proj_def_tbl` |  | `a struct of its own []` 2 |
| `g_res_art_art` |  | `int` 1, `a struct of its own` 1 |
| `g_res_csel_open` |  | `ResModel` 1, `a struct of its own` 1 |
| `g_res_demo_comn` |  | `int` 1, `a struct of its own` 1 |
| `g_res_ending` |  | `char []` 1, `a struct of its own` 1 |
| `g_res_key_cfg` |  | `int` 1, `a struct of its own` 1 |
| `g_res_omake` |  | `a struct of its own` 2 |
| `g_res_pl_textures` |  | `a struct of its own []` 1, `a struct of its own [][5][2]` 1 |
| `g_res_stage_a` |  | `a struct of its own` 2 |
| `g_res_test_tex` |  | `a struct of its own` 2 |
| `g_select_ready_mask` |  | `signed char` 1, `signed char []` 1 |
| `g_ui_sprite_queue` |  | `a struct of its own []` 2 |
| `g_vec3_zero_339c90` |  | `Vec3` 1, `struct V` 1 |
| `g_vec3_zero_339ca8` |  | `Vec3` 1, `struct V` 1 |
| `g_vmu_menu_work` |  | `struct R` 1, `a struct of its own` 1 |
| `g_res_item` | yes | `a struct of its own` 1, `int` |

## Functions

| Function | Guarded | Types in use |
|---|---|---|
| `obj_part_set_model` | yes | `void (ObjPart *, void *, int)` 149, `void (ObjPart *, void *, char)` 23, `void (ObjPart *, char *, char)` 2, `void (char *, int, int)` 2, `void (ObjPart *, void *, signed char)` 1, `void (ObjPart *, void *, short)` 1, `void (a struct of its own *, void *, signed char)` 1, `void (ObjPart *, char **, char)` 1, `void (struct T *, int, int)` 1 |
| `math_sin_angle16` | yes | `float (int)` 113, `float ()` 1 |
| `math_cos_angle16` | yes | `float (int)` 93, `float ()` 1 |
| `game_should_end_effects` | yes | `int (void)` 46, `int (GameObject *)` 15, `int (Fighter *)` 1, `int (void *)` 1 |
| `pl_start_motion` | yes | `void (Fighter *, int, int)` 36, `void (struct FighterView *, char, int)` 2, `void (void *, char, int)` 2, `void (int, int, int)` 2, `void (void *, char, char)` 2, `void (Fighter *, char, char)` 2, `void (Fighter *, char, int)` 2, `void (struct Pl *, int, unsigned char)` 1, `void (struct Player *, char, int)` 1, `void (Fighter *, int, signed char)` 1, `void (struct Pl *, char, char)` 1, `void (Fighter *, signed char, short)` 1 |
| `snd_play_side_se` | yes | `void (int, int)` 38, `void (char, int)` 1, `void (signed char, int)` 1 |
| `obj_part_change_model` | yes | `void (ObjPart *, void *, int)` 26, `void (ObjPart *, void *, char)` 7, `void (ObjPart *, void *, signed char)` 5, `int (ObjPart *, void *, char)` 1 |
| `pl_change_state` | yes | `void (Fighter *, int, int)` 21, `void (void *, int, char)` 2, `void (Fighter *, int, char)` 1, `void (Fighter *, char, char)` 1 |
| `pl_landed` | yes | `signed char (Fighter *, float)` 20, `char (void *)` 3, `char (Fighter *)` 2 |
| `fx_spawn_hit_effect` | yes | `void (Vec3 *, Rot3 *, int, int)` 18, `void (void *, void *, signed char, int)` 1 |
| `obj_force_owner_state27` | yes | `void (Fighter *, int)` 17, `void (struct Pl *, signed char)` 1 |
| `obj_set_owner_hit_record` | yes | `void (Fighter *, int)` 17, `void (struct Pl *, signed char)` 1 |
| `pl_get_hit_count_of_opponent` | yes | `char (void *)` 13, `int (struct Player *)` 1 |
| `fxslot_setup_scene_lights` | yes | `void (int, int)` 10, `void (char, char)` 2, `void (signed char, signed char)` 1 |
| `snd_play_hit_se` | yes | `void (char, int)` 12, `void (int, signed char)` 1 |
| `game_reset_objects` | yes | `void (void)` 12, `void ()` 1 |
| `mdl_vtx_iter_begin` | yes | `void (void *, void *)` 10, `void (int, void *)` 1, `void (int *, int)` 1 |
| `ui_sprite_queue_add` |  | `void (UiSprite *, void *, int, int, int, int)` 5, `void (UiSprite *, void *, int, int, char, char)` 2, `void (UiSprite *, ResModel *, short, int, char, char)` 1, `void (a struct of its own *, ResModel *, short, int, char, char)` 1, `void (void *, int, int, int, int, int)` 1, `void (a struct of its own *, int *, int, int, char, int)` 1 |
| `snd_play_stage_obj_se` | yes | `void (int, int, int)` 4, `void (char, int, int)` 2, `void (int, char, char)` 1, `void (signed char, signed char, int)` 1, `void (signed char, signed char, signed char)` 1 |
| `obj_part_set_model_with_pose` | yes | `void (ObjPart *, void *, int)` 7, `void (ObjPart *, void *, char)` 1 |
| `mdl_slot_set_model` |  | `void (void *, void *, int)` 4, `void (void *, void *, char)` 1, `void (char *, char *, char)` 1, `void (void *, void *, unsigned char)` 1, `void (a struct of its own *, a struct of its own *, unsigned char)` 1 |
| `obj_set_mode_owner` | yes | `void (GameObject *, int, int)` 7, `void (a struct of its own *, int, signed char)` 1 |
| `snd_play_se_indexed` | yes | `void (int)` 7, `void (signed char)` 1 |
| `dbg_print_at` | yes | `void (char *, float, float, int, float, float)` 6, `void (char *, float, float, float, float, int)` 1 |
| `cam_force_mode` | yes | `void (int, int, int)` 4, `void (signed char, signed char, int)` 1, `void (char, char, int)` 1 |
| `hit_dispatch_shape_pair` |  | `char (int, char, float *, void *)` 1, `signed char (int, signed char, a struct of its own *, int)` 1, `char (int, int, void *, int)` 1, `int (char, char, void *, void *)` 1, `signed char (int, int, void *, void *)` 1, `signed char (int, int, a struct of its own *, void *)` 1 |
| `obj_can_interact` | yes | `int (GameObject *, int, int)` 4, `int (a struct of its own *, int, signed char)` 1, `int (int, int, int)` 1 |
| `pl_set_velocity_forward` |  | `void (Fighter *, int, float)` 3, `void (Fighter *, float, int)` 1, `void (struct Player *, float, int)` 1, `void (void *, float, int)` 1 |
| `snd_play_floor_impact_se` | yes | `void (int, int)` 3, `void (char, int)` 2 |
| `hit_probe_step_max` | yes | `signed char (Fighter *, float, float *)` 4, `char (GameObject *, float *, float)` 1 |
| `memcpy` | yes | `void *(void *, void *, unsigned int)` 3, `void (void *, void *, int)` 2 |
| `nlPushMatrix` | yes | `void (int)` 3, `void (void *)` 1, `void (float *)` 1 |
| `obj_find_contact_player` | yes | `int (GameObject *)` 2, `Fighter *(GameObject *)` 1, `GameObject *(GameObject *)` 1 |
| `fx_spawn_on_player_part` | yes | `void (int, int, int, int, int, int, Vec3 *, Vec3 *)` 3, `void (int, int, int, int, char, int, Vec3 *, Vec3 *)` 1 |
| `testmode_check_exit_combo` | yes | `void (void)` 3, `char (void)` 1 |
| `hit_get_volume_top` |  | `float (char, void *)` 2, `float (signed char, int)` 1 |
| `obj_part_set_model_only` |  | `void (a struct of its own *, void *, int)` 2, `int (ObjPart *, a struct of its own *, unsigned char)` 1 |
| `pl_clear_status_timer` |  | `void (void *)` 2, `void (struct Pl *)` 1 |
| `pl_hitreact_calc_launch_velocity` |  | `void (void *)` 2, `void (struct Pl_4 *)` 1 |
| `pl_is_attack_button_pressed` |  | `signed char (struct FighterView *, int)` 1, `signed char (struct Player *, int)` 1, `char (char *, int)` 1 |
| `pl_snap_to_climb_obj_kind1` | yes | `int (Fighter *, float)` 2, `signed char (Fighter *, float)` 1 |
| `_quick_odd_mvn` |  | `char` 2, `void (void)` 1 |
| `fx_spawn_model_effect` |  | `GameObject *(int, int, int, int, int, short, char, int, int)` 1, `char *(char, Joint *, char *, int, char *, short, char, int, int)` 1, `GameObject *(char, Joint *, int, int, void *, short, char, int, int)` 1 |
| `fx_update_trail_chain` |  | `void (GameObject *)` 2, `void ()` 1 |
| `hit_build_part_shape` | yes | `void (Fighter *, void *)` 2, `int (Fighter *, a struct of its own *)` 1 |
| `hit_probe_step_by_velocity` | yes | `char (void *, float, void *)` 2, `char (Fighter *, float *, float)` 1 |
| `nlLookAt` |  | `void (Vec3 *, Vec3 *, int)` 2, `void (a struct of its own *, a struct of its own *, int)` 1 |
| `pl_start_knockback_reaction` |  | `char (void *)` 2, `signed char (struct Pl_11 *)` 1 |
| `ui_draw_sprite_string` |  | `void (signed char *, signed char, float, float, float, float, float)` 2, `void (char *, float, float, signed char, float, float, float)` 1 |
| `vmu_menu_vmgame_main` |  | `unsigned char (char)` 1, `int (char)` 1 |
| `pl_force_hit_by_record` |  | `void (struct Pl *, signed char)` 1, `void (void *, int)` 1 |
| `pl_force_grounded_opponent_hit` |  | `void (struct Player *, int)` 1, `int (struct Pl *, signed char)` 1 |
| `pl_set_status_effect` |  | `void (struct Pl_3 *, unsigned char)` 1, `void (Fighter *, int)` 1 |
| `hit_apply_record_extras` |  | `void (struct Pl_3 *)` 1, `void (void *)` 1 |
| `pl_is_in_air_hit_reaction` |  | `signed char (struct FighterView *)` 1, `int (a struct of its own *)` 1 |
| `pl_hitreact_step_knockback` |  | `void (struct Pl *, short *)` 1, `void (void *, short *)` 1 |
| `pl_hitreact_start_ground_motion` |  | `void (struct Pl_11 *)` 1, `void (void *)` 1 |
| `pl_hitreact_return_zero_stub` |  | `signed char (struct Pl_11 *)` 1, `char (void *)` 1 |
| `pl_step_extra_pushback` |  | `signed char (struct Pl *)` 1, `char (struct FighterView *)` 1 |
| `pl_can_enter_state34_climb` |  | `char (void *)` 1, `signed char (Fighter *)` 1 |
| `fx_update_boss_beam` |  | `void (GameObject *)` 1, `void (struct Obj *)` 1 |
| `pdVibSetStopTime` |  | `void (int, char *, char *, int)` 1, `int (int, void *, void *, int)` 1 |
| `pdVibStart` |  | `void (int, signed char *, int)` 1, `int (int, void *, int)` 1 |
| `ai_calc_angle_to_target` |  | `int (struct FighterView *)` 1, `int (Fighter *)` 1 |
| `ai_calc_goal_angle` |  | `void (GameObject *)` 1, `int (Fighter *)` 1 |
| `ai_draw_debug_info` |  | `void (struct FighterView *)` 1, `void (a struct of its own *)` 1 |
| `fx_spawn_state11_aura` |  | `void (Fighter *, int)` 1, `void (void *, int)` 1 |
| `fx_update_trail_segment` |  | `void ()` 1, `void (struct Seg *)` 1 |
| `hit_test_part_vs_slot` |  | `char (int, char, float *, void *, struct Obj *)` 1, `signed char (int, signed char, a struct of its own *, int, Fighter *)` 1 |
| `menu_ui_task_16` |  | `void (void)` 1, `void (GameObject *)` 1 |
| `nlObjPutUseViewMatrix` |  | `void (void *)` 1, `void (a struct of its own *, float)` 1 |
| `pad_get_type` |  | `int (int)` 1, `int (unsigned char)` 1 |
| `pdVibMxStop` |  | `void (int)` 1, `int (int)` 1 |
| `pl_hitreact_start_vibration` |  | `void (struct Pl *)` 1, `void (void *)` 1 |
| `pl_hitreact_update` |  | `void (struct Pl *)` 1, `void (struct FighterView *)` 1 |
| `pl_reduce_life_clamped` |  | `void (struct Pl *, float)` 1, `void (void *)` 1 |
| `pl_update_hitstop_shake` |  | `void (struct Pl_3 *, int)` 1, `void (Fighter *, int)` 1 |
| `pl_setup_return_zero` |  | `void (struct Pl *)` 1, `void (void *)` 1 |
