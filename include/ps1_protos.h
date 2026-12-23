/* ps1_protos.h: the functions the game's units call in each other and in the libraries, in address order.

   The width of a parameter is part of the original code (a char argument is sign-extended by the caller), so a function whose
   callers disagree is not here: see docs/externs.md. */
#ifndef PS1_PROTOS_H
#define PS1_PROTOS_H

#include "../include/ps1_globals.h"

extern void cache_purge_lines(void *, int);
extern void testmode_entry_2_noop_stub(void);
extern void testmode_entry_3_noop_stub(void);
extern void pl_reset_model_parts_noop_hook(Fighter *);
extern void pl_wangtang_action_default_noop_hook(int);
extern void vmu_init(void);
extern void thunk_buExit(void);
extern void vmu_unmount_current(void);
extern int vmu_get_ready_mask(void);
extern int vmu_get_savefile_mask(void);
extern int vmu_get_vmgame_mask(void);
extern int vmu_get_foreign_exec_mask(void);
extern int vmu_get_free_space_mask(void);
extern int vmu_get_vmgame_space_mask(void);
extern void opt_reset_system_settings(void);
extern void opt_reset_game_options(void);
extern void opt_reset_key_config(int);
extern void save_reset_all_data(void);
extern int vmu_step_save(int);
extern int vmu_step_load(int);
extern int vmu_step_write_vmgame(int, int);
extern int vmu_step_load_vmgame(int);
extern void vmu_check_task(void);
extern void vmu_check_step(void);
extern void vmu_check_create_obj(void);
extern void vmu_check_show_message(signed char);
extern void vmu_check_debug_print_stub(int, int);
extern int vmu_check_run_objects(void);
extern char vmu_check_start_pressed(void);
extern char vmu_check_pad_pressed(int);
extern void pad_state_clear(void);
extern void pad_poll_all(void);
extern void ending_spawn_obj_typed_b(signed char, signed char, signed char);
extern void ending_main(void);
extern void testmode_ending_viewer_update(void);
extern void testmode_ending_check_exit(void);
extern void eyecatch_finish(void);
extern void eyecatch_reset(void);
extern int eyecatch_update(void);
extern void eyecatch_init_tiles(void);
extern void eyecatch_update_tiles(void);
extern void ending_scene_main(void);
extern void ending_mode_frame(void);
extern void ending_fade_obj_update(GameObject *);
extern void keycfg_menu_init(void);
extern void keycfg_menu_main(void);
extern void keycfg_step_cursor_row(char);
extern void keycfg_edit_button_value(char, char);
extern void keycfg_queue_table_sprite(char);
extern void keycfg_queue_table_sprite_scaled(char, float, float);
extern void keycfg_load_settings_to_screen(void);
extern void keycfg_commit_screen_to_settings(void);
extern void keycfg_reset_system_settings(void);
extern void keycfg_reset_player_keys(char);
extern void keycfg_spawn_background(short);
extern void keycfg_spawn_pad_model_type_a(char, short);
extern void keycfg_spawn_pad_model_type_b(char, short);
extern void keycfg_spawn_action_labels(char, short);
extern void keycfg_spawn_cursor(char, short);
extern void keycfg_spawn_type_panel(char, short);
extern void keycfg_run_objects_in_mask(short);
extern char keycfg_obj_in_mask(GameObject *);
extern void opt_game_settings_init(void);
extern void opt_game_settings_main(void);
extern void opt_page1_init(void);
extern void opt_page1_main(void);
extern void opt_page1_submenu_main(void);
extern void opt_page1_spawn_menu_rows(short);
extern void opt_page1_spawn_cursor_pulse(short);
extern void opt_page1_spawn_bg_scroll(short);
extern void opt_page1_run_objects_in_mask(short);
extern signed char opt_page1_obj_in_mask(GameObject *);
extern signed char opt_page1_pad_pressed(int);
extern void opt_page2_init(void);
extern void opt_page2_main(void);
extern void opt_page2_sound_test_main(void);
extern void opt_page2_spawn_category_icons(short);
extern void opt_page2_spawn_category_label(short);
extern void opt_page2_spawn_bg_scroll(short);
extern void opt_page2_spawn_sound_panel(short);
extern void opt_page2_spawn_sound_cursor(short);
extern void opt_page2_spawn_sound_label(short);
extern void opt_page2_run_objects_in_mask(short);
extern signed char opt_page2_obj_in_mask(GameObject *);
extern signed char opt_page2_pad_pressed(int);
extern void opt_page3_init(void);
extern void opt_page3_main(void);
extern void opt_page3_tick_ending_icon(GameObject *);
extern void opt_page3_spawn_ending_icon(short, signed char);
extern void opt_page3_tick_name_label(GameObject *);
extern void opt_page3_spawn_name_label(short);
extern void opt_page3_tick_bg_scroll(GameObject *);
extern void opt_page3_spawn_bg_scroll(short);
extern void opt_page3_run_objects_in_mask(short);
extern signed char opt_page3_obj_in_mask(GameObject *);
extern short opt_page3_is_ending_unlocked(signed char);
extern signed char opt_page3_pad_pressed(signed char, int);
extern void opt_page3_move_cursor(void);
extern void opt_page4_init(void);
extern void opt_page4_main(char);
extern void opt_page4_spawn_static_icon(char);
extern void opt_page4_tick_pulsing_icon(GameObject *);
extern void opt_page4_spawn_pulsing_icon(void);
extern int opt_page4_pad_pressed(char, int);
extern int pad_get_start_mask(void);
extern void omake_menu_main(void);
extern void omake_state_reset(void);
extern void opt_page_leave_reset(void);
extern char omake_is_item_unlocked(unsigned char);
extern char omake_pad_pressed(char, int);
extern char omake_vmu_is_available(void);
extern void ui_draw_object_sprite(GameObject *);
extern void pause_menu_init(char);
extern void continue_menu_reset(void);
extern void pause_pad_lost_reset(void);
extern int pause_menu_update(void);
extern int continue_menu_update(void);
extern void pause_pad_lost_update(void);
extern void pause_menu_init_elements(void);
extern void pause_menu_update_elements(void);
extern void keycfg_menu_init_elements(void);
extern void keycfg_menu_update_elements(void);
extern void continue_menu_init_elements(void);
extern void continue_menu_update_elements(void);
extern void pause_pad_lost_init_elements(void);
extern void pause_pad_lost_update_elements(void);
extern char continue_menu_pad_pressed(char, int);
extern char pause_menu_pad_pressed(char, char, int);
extern char keycfg_menu_check_trigger_pair(unsigned char);
extern char keycfg_menu_map_button_index(unsigned char, char);
extern void vmu_menu_init(void);
extern void vmu_menu_reset(void);
extern void vmu_menu_autosave_prompt_main(void);
extern void vmu_menu_save_load_main(void);
extern void vmu_menu_save_prompt_main(void);
extern void vmu_menu_select_port(char, char);
extern void vmu_menu_tick_message(GameObject *);
extern void vmu_menu_spawn_message(signed char);
extern void vmu_menu_tick_choice_cursor(GameObject *);
extern void vmu_menu_spawn_choice_cursor(signed char);
extern void vmu_menu_tick_slot_grid(GameObject *);
extern void vmu_menu_spawn_slot_grid(char);
extern void vmu_menu_tick_destroy_if_closed(GameObject *);
extern void vmu_menu_debug_print_stub(int, int);
extern void vmu_menu_update_objs(void);
extern signed char vmu_menu_pad_pressed(int);
extern char vmu_menu_poll_confirm_cancel(int, int);
extern void vmu_menu_draw_buttons(void);
extern void thunk_hit_load_object_table(void);
extern void hit_world_step(void);
extern void hit_attack_step(void);
extern int hit_is_within_range_of_owner(Fighter *, float);
extern void conv_s16x6_to_f32(void *, short *);
extern void conv_s16x5_to_f32(void *, short *);
extern void conv_s16x4_to_f32(void *, short *);
extern int hit_side_sphere_sphere(void *, void *);
extern int hit_side_sphere_cylinder(void *, void *);
extern int hit_side_sphere_box(void *, void *);
extern int hit_side_cylinder_sphere(void *, void *);
extern int hit_side_cylinder_cylinder(void *, void *);
extern int hit_side_cylinder_box(void *, void *);
extern int hit_side_box_sphere(void *, void *);
extern int hit_side_box_cylinder(void *, void *);
extern int hit_side_box_box(void *, void *);
extern void hit_debug_draw_part_sets(void *, short, short);
extern void hit_debug_bind_shape_textures(void);
extern void cmd_input_reset_all(void);
extern void cmd_input_update(Fighter *);
extern int cmd_input_load_script(unsigned char, unsigned char, unsigned char);
extern int cmd_input_step_multi_press(unsigned char, unsigned char);
extern int cmd_input_step_press_exact(unsigned char, unsigned char);
extern int cmd_input_step_hold_exact(unsigned char, unsigned char);
extern int cmd_input_step_raw_any(unsigned char, unsigned char);
extern int cmd_input_step_raw_exact(unsigned char, unsigned char);
extern int cmd_input_step_exact(unsigned char, unsigned char);
extern int cmd_input_step_hold_time(unsigned char, unsigned char);
extern int cmd_input_step_change(unsigned char, unsigned char);
extern int cmd_input_step_change_dir(unsigned char, unsigned char);
extern int cmd_input_step_release(unsigned char, unsigned char);
extern int cmd_input_step_complete(unsigned char, unsigned char);
extern int cmd_input_step_restart(unsigned char, unsigned char);
extern int cmd_input_ayame_command_32_active(Fighter *);
extern int cmd_input_ayame_command_33_active(Fighter *);
extern void cmd_input_apply_to_fighter(Fighter *);
extern void cmd_input_apply_specials(Fighter *);
extern void stage_bind_light_texture(void);
extern void stage_clear_lights(void);
extern void stage_draw_lights(void);
extern void ui_sprite_queue_reset(void);
extern void ui_sprite_queue_clear_count(void);
extern void ui_sprite_queue_flush(void);
extern void demo_tick_keyframe_mover(GameObject *);
extern void demo_spawn_keyframe_mover(int, int, float);
extern void demo_tick_text_slide(GameObject *);
extern void demo_tick_picture_shake(GameObject *);
extern void demo_tick_effect_actor(GameObject *);
extern void demo_spawn_effect_actors(int, int);
extern void demo_spawn_speed_lines(int, int);
extern void demo_tick_falling_debris(GameObject *);
extern void demo_spawn_falling_debris(void);
extern void demo_tick_jitter_sparkle(GameObject *);
extern void demo_spawn_falling_petal(float);
extern void demo_attract_main(void);
extern void logo_tick_wave_background(GameObject *);
extern void logo_screen_update(void);
extern void title_tick_overlay(GameObject *);
extern void logo_spawn_overlay(float);
extern void title_tick_logo(GameObject *);
extern void title_tick_menu_reel(GameObject *);
extern void title_screen_update_intro(void);
extern void title_screen_update_skip_intro(void);
extern void mdl_setup_part_matrices(GameObject *);
extern void draw_fighter(Fighter *);
extern void draw_world(void);
extern void game_draw_frame(void);
extern void ui_init_hud(void);
extern void ui_enable_hud(void);
extern void ui_disable_hud(void);
extern void ui_hud_show_wins(void);
extern void ui_hud_hide_wins(void);
extern char ui_hud_enabled(void);
extern void ui_reset_hud_wins(void);
extern void ui_reset_hud_gauges(void);
extern void ui_draw_round_clock(void);
extern void ui_draw_hud_panels(void);
extern void ui_draw_hud_noop_stub_a(void);
extern void ui_update_hud_indicators(void);
extern void ui_draw_hud_cell_pair(void);
extern void ui_draw_hud_gauges(void);
extern void ui_draw_world_text(Vec3 *, char *, float, signed char);
extern void ui_draw_corner_logo(void);
extern void ui_draw_no_intro_bar(void);
extern void ui_draw_hud(void);
extern void ui_fade_init(void);
extern void ui_fade_reset(void);
extern void ui_fade_draw(void);
extern void fx_tick_falcon_atk57(GameObject *);
extern void fx_spawn_falcon_whirl(GameObject *, char);
extern void fx_tick_falcon_whirl(GameObject *);
extern void fx_spawn_falcon_atk68_ring(Fighter *, char);
extern void fx_tick_falcon_atk68_ring(GameObject *);
extern void fx_tick_falcon_attack68_burst(GameObject *);
extern void fx_spawn_ryoma_mode21(GameObject *);
extern void fx_tick_ryoma_mode21(GameObject *);
extern void fx_spawn_ryoma_shot_hit_flash(GameObject *);
extern void fx_tick_ryoma_shot_hit_flash(GameObject *);
extern void fx_spawn_ryoma_state11_petals(GameObject *);
extern void fx_tick_ryoma_state11_petals(GameObject *);
extern void fx_spawn_ryoma_atk68_flash(GameObject *);
extern void fx_tick_ryoma_atk68_flash(GameObject *);
extern void fx_spawn_ryoma_atk2_flash(GameObject *);
extern void fx_tick_ryoma_atk2_flash(GameObject *);
extern void fx_spawn_ryoma_spray_fade(GameObject *);
extern void fx_tick_ryoma_spray_fade(GameObject *);
extern void fx_spawn_ryoma_spin_flash(GameObject *);
extern void fx_tick_ryoma_spin_flash(GameObject *);
extern void fx_spawn_ryoma_joint_flash(GameObject *);
extern void fx_tick_ryoma_joint_flash(GameObject *);
extern void fx_tick_ryoma_st11_rising(GameObject *);
extern void fx_tick_ryoma_joint_trail(GameObject *);
extern void fx_spawn_ryoma_spinning_triplet(Fighter *);
extern void fx_tick_ryoma_spinning_triplet(GameObject *);
extern void fx_spawn_ryoma_st11_sparks(GameObject *);
extern void fx_tick_ryoma_st11_sparks(GameObject *);
extern void fx_tick_wangtang_spin_shot(GameObject *);
extern void fx_spawn_wangtang_atk24_burst(GameObject *, signed char);
extern void fx_tick_wangtang_atk24_burst(GameObject *);
extern void obj_spawn_wangtang_shot_impact(GameObject *, char);
extern void obj_tick_wangtang_shot_impact(GameObject *);
extern void fx_spawn_wangtang_moving_flash(GameObject *, unsigned char);
extern void fx_tick_wangtang_moving_flash(GameObject *);
extern void fx_tick_wangtang_drift_flash(GameObject *);
extern void fx_tick_wangtang_shot_trail(GameObject *);
extern void fx_tick_wangtang_trail_puff(GameObject *);
extern void obj_tick_wt_joint_rings(GameObject *);
extern void fx_spawn_jack_blade_glint(GameObject *, unsigned char);
extern void fx_tick_jack_blade_glint(GameObject *);
extern void fx_tick_jack_blade_spin_flash(GameObject *);
extern void fx_tick_jack_model_row(GameObject *);
extern void fx_tick_jack_owner_marker(GameObject *);
extern void fx_tick_jack_row_pulse(GameObject *);
extern void fx_spawn_jack_short_flash(Fighter *, unsigned char);
extern void fx_tick_jack_short_flash(GameObject *);
extern void fx_tick_gunrock_debris_burst(GameObject *);
extern void fx_spawn_ayame_chain(GameObject *);
extern void fx_tick_ayame_chain(GameObject *);
extern void fx_tick_ayame_part_chain(GameObject *);
extern void fx_spawn_ayame_throw3_flash(GameObject *, Vec3 *);
extern void fx_tick_ayame_throw3_flash(GameObject *);
extern void fx_spawn_ayame_state11_petals(Vec3 *, char);
extern void fx_tick_ayame_state11_petals(GameObject *);
extern void fx_spawn_ayame_throw3_spin_pair(Vec3 *, char);
extern void fx_tick_ayame_throw3_spin_pair(GameObject *);
extern void fx_spawn_ayame_throw3_sparks_default(Vec3 *, Rot3 *, signed char);
extern void fx_spawn_ayame_throw3_sparks(Vec3 *, Rot3 *, signed char, signed char);
extern void fx_tick_ayame_throw3_sparks(GameObject *);
extern void fx_tick_ayame_atk_glint(GameObject *);
extern void fx_spawn_ayame_state22_glint(Fighter *);
extern void fx_tick_ayame_state22_glint(Fighter *);
extern void fx_spawn_ayame_state22_petals(GameObject *);
extern void fx_spawn_ayame_atk_flash(Fighter *);
extern void fx_tick_ayame_atk_flash(GameObject *);
extern void fx_spawn_ayame_move2_petal_spin(Vec3 *, char);
extern void fx_tick_ayame_move2_petal_spin(GameObject *);
extern void fx_spawn_ayame_state11_ring(Vec3 *, signed char);
extern void fx_tick_ayame_state11_ring(GameObject *);
extern void fx_tick_ayame_blade_step(GameObject *);
extern void fx_spawn_rouge_spark_burst_set(GameObject *, signed char);
extern void fx_tick_rouge_spark_burst(GameObject *);
extern void fx_tick_rouge_flame_burst(GameObject *);
extern void fx_spawn_rouge_flame_pair(Fighter *);
extern void fx_tick_rouge_flame_pair(GameObject *);
extern void fx_spawn_rouge_shot_marker(GameObject *, int);
extern void fx_tick_rouge_shot_marker(GameObject *);
extern void fx_spawn_rouge_growing_flash(GameObject *, Vec3 *);
extern void fx_tick_rouge_growing_flash(GameObject *);
extern void fx_tick_rouge_joint_flame(GameObject *);
extern void fx_spawn_rouge_aura(GameObject *, int);
extern void fx_spawn_rouge_shot_afterglow(GameObject *, int);
extern void fx_tick_rouge_shot_afterglow(GameObject *);
extern void fx_tick_rouge_part_flash(GameObject *);
extern void fx_spawn_kraken_splash(GameObject *, signed char);
extern void fx_tick_kraken_splash(GameObject *);
extern void fx_tick_valgas_jnt_flash(GameObject *);
extern void fx_spawn_valgas_debris(GameObject *, short);
extern void fx_tick_valgas_debris(GameObject *);
extern void fx_spawn_valgas_spark_sequence(GameObject *, unsigned char);
extern void fx_tick_valgas_spark_sequence(GameObject *);
extern void fx_spawn_valgas_trail_afterglow(GameObject *);
extern void fx_tick_valgas_trail_afterglow(GameObject *);
extern void fx_spawn_valgas_sp(GameObject *);
extern void fx_tick_valgas_sp(GameObject *);
extern void fx_spawn_boss_target_beam(Fighter *);
extern void fx_tick_boss_random_shards(GameObject *);
extern void fx_tick_boss_blast_first(GameObject *);
extern void fx_spawn_boss_blast_beside(GameObject *);
extern void fx_tick_boss_blast(GameObject *);
extern void fx_spawn_player_part_glow(GameObject *);
extern void fx_tick_player_part_glow(GameObject *);
extern void fx_tick_boss_spinning_debris(GameObject *);
extern void fx_spawn_boss_segment_flash(GameObject *);
extern void fx_tick_boss_segment_flash(GameObject *);
extern void fx_spawn_state11_accent(GameObject *, signed char);
extern void fx_tick_state11_accent(GameObject *);
extern void cam_frame_stage_corners(GameObject *);
extern void fx_tick_ground_burst(GameObject *);
extern void fx_spawn_falling_sprite_kind85(Vec3 *, int);
extern void fx_tick_falling_sprite_kind85(GameObject *);
extern void fx_spawn_table_burst(Vec3 *, char, float);
extern void fx_spawn_with_params(Vec3 *, float, float, float, float);
extern GameObject *fx_spawn_burst_slot(char, char, char, Vec3 *, Vec3 *, Vec3 *);
extern void fx_tick_falling_random_sprites(GameObject *);
extern void fx_spawn_joint_rubble_ring(GameObject *);
extern void fx_tick_joint_rubble_ring(GameObject *);
extern void fx_spawn_falling_sprite_kind84(Vec3 *);
extern void fx_tick_falling_sprite_kind84(GameObject *);
extern void fx_spawn_knockback_sprite(Vec3 *, int);
extern void fx_tick_knockback_sprite(GameObject *);
extern void fx_tick_player_afterimage(GameObject *);
extern void fx_spawn_item_ring_column(Vec3 *);
extern void fx_spawn_joint_glitter(char);
extern void fx_tick_joint_glitter(GameObject *);
extern void fx_spawn_aimed_growing_streaks(Vec3 *, Rot3 *, signed char);
extern void fx_tick_aimed_growing_streaks(GameObject *);
extern void fx_spawn_item_grow_shrink(Vec3 *, signed char);
extern void fx_tick_item_grow_shrink(GameObject *);
extern void fx_spawn_capcom_logo_burst(void);
extern void fx_tick_capcom_logo_burst(GameObject *);
extern void fx_spawn_pickup_spin_rings(GameObject *);
extern void fx_tick_pickup_spin_rings(GameObject *);
extern void fx_spawn_hitreact_rubble(GameObject *);
extern void fx_tick_hitreact_rubble(GameObject *);
extern void fx_tick_linked_effect(GameObject *);
extern void fx_tick_model_effect(GameObject *);
extern void fx_spawn_item_sparkle(Vec3 *);
extern void fx_tick_item_sparkle(GameObject *);
extern void fx_spawn_hud_popup_marker(signed char);
extern void fx_tick_hud_popup_marker(GameObject *);
extern void fx_spawn_joint_rand_flash(GameObject *);
extern void fx_tick_joint_rand_flash(GameObject *);
extern void fx_tick_bgm_volume_fader(GameObject *);
extern void fx_spawn_joint_marker(GameObject *);
extern void fx_tick_joint_marker(GameObject *);
extern void fx_spawn_impact_burst_kind0(Vec3 *, float);
extern void fx_spawn_impact_burst_kind1(Vec3 *, float);
extern void fx_tick_impact_burst(GameObject *);
extern void fx_spawn_perturbed_rows_both_players(void);
extern void fx_spawn_perturbed_rows(int);
extern void fx_tick_perturbed_rows(GameObject *);
extern void fx_tick_on_player_model_part(GameObject *);
extern void fx_spawn_projectile_glitter_row(GameObject *);
extern void fx_tick_projectile_glitter_row(GameObject *);
extern void fx_spawn_hud_enable_mover(void);
extern void fx_tick_hud_enable_mover(GameObject *);
extern void item_spawn_pickup_popup(GameObject *, char);
extern void item_tick_pickup_popup(GameObject *);
extern void fx_tick_item_model_flash(GameObject *);
extern void fx_spawn_state13_ring(signed char);
extern void fx_tick_state13_ring(GameObject *);
extern void fx_spawn_state13_scatter(signed char);
extern void fx_tick_state13_scatter(GameObject *);
extern void fx_spawn_hit_freeze_sprites(GameObject *, signed char);
extern void fx_tick_hit_freeze_sprites(GameObject *);
extern void fx_spawn_hitreact_flash(char);
extern void fx_tick_hitreact_flash(GameObject *);
extern void fx_spawn_state23_ring_group(GameObject *);
extern void fx_tick_state23_ring_group(GameObject *);
extern void fx_spawn_state23_ring(GameObject *, signed char, signed char);
extern void fx_tick_state23_ring(GameObject *);
extern void fx_tick_hit_spark_anim(GameObject *);
extern void fx_tick_random_offset_task(GameObject *);
extern void fx_tick_hit_debris(GameObject *);
extern void fx_tick_hit_flash(GameObject *);
extern void ai_init_slots(void);
extern void ai_push_state(void);
extern void ai_nop(void);
extern void ai_clear_op_state(void);
extern void ai_script_branch(void);
extern unsigned short ai_angle_to_pad_dir(int);
extern int game_poll_start_button(void);
extern int game_poll_start_button_pl(signed char);
extern void game_frame_update(void);
extern void game_start_ranking_win_pose(char);
extern void game_frame_noop_hook(void);
extern void pl_update_health_bars_both(void);
extern int game_is_battle_active(void);
extern int game_is_win_pose_over(void);
extern int game_is_boss_event_active(void);
extern int game_is_any_player_down(void);
extern void game_update_power_form_bgm(void);
extern void save_record_character_clear(signed char);
extern void fx_spawn_banner_challenge(void);
extern void fx_spawn_banner_action(void);
extern void fx_spawn_banner_ko(void);
extern void fx_spawn_banner_time_up(void);
extern void fx_spawn_banner_hurry_up(void);
extern void fx_tick_banner_double_ko(GameObject *);
extern void fx_spawn_banner_double_ko(void);
extern void fx_spawn_banner_draw(void);
extern void fx_spawn_banner_char_name(int);
extern void fx_spawn_banner_victory(void);
extern void fx_spawn_banner_perfect(void);
extern void fx_spawn_banner_continue(void);
extern void fx_spawn_banner_continue_count(void);
extern void fx_spawn_banner_the_end(void);
extern void fx_spawn_banner_new_challenger(void);
extern void fx_tick_debug_font_viewer(GameObject *);
extern void item_clear_state(void);
extern void game_clear_unread_work_block(void);
extern void obj_system_init(void);
extern void obj_release_class(int);
extern GameObject *obj_create(int, int, int, int);
extern GameObject *obj_create_beside(int, GameObject *, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_update_matrices_class(int);
extern void obj_update_matrices_displaced(int);
extern void obj_tick_class(int);
extern void part_pool0_init(void);
extern void part_pool1_init(void);
extern void part_pool2_init(void);
extern float hit_calc_damage(Fighter *, float);
extern void game_init_cpu_level(void);
extern void game_clamp_cpu_level_raise(void);
extern void game_clamp_cpu_level_lower(void);
extern void pl_gauge_on_clock_tick(void);
extern void pl_gauge_on_cpu_state10_a(GameObject *);
extern void pl_gauge_on_cpu_state10_b(GameObject *);
extern void pl_gauge_on_cpu_state11_12_a(GameObject *);
extern void pl_gauge_on_cpu_state11_12_b(GameObject *);
extern void pl_add_gauge_by_percent(unsigned char);
extern void pl_add_gauge_by_value(unsigned char);
extern void pl_add_gauge_random(void);
extern void pl_gauge_adjust_by_table(unsigned char);
extern void pl_deform_init_all(void);
extern void pl_deform_apply(Fighter *);
extern void pl_weld_model_seams(Fighter *);
extern void item_draw_marker(GameObject *);
extern void item_init_hold_pose(GameObject *);
extern void item_spawn_weapon(signed char, signed char);
extern void item_tick_falling(GameObject *);
extern void item_tick_free(GameObject *);
extern void item_free_init(GameObject *);
extern void item_free_update(GameObject *);
extern void item_tick_held(GameObject *);
extern void item_attach_to_hand(GameObject *);
extern void item_held_noop(GameObject *);
extern void item_tick_mode15_action(GameObject *);
extern void obj_launch_owner_projectile(GameObject *);
extern void item_tick_mode15_emit(GameObject *);
extern void item_tick_thrown(GameObject *);
extern void item_thrown_launch(GameObject *);
extern void item_thrown_fly(GameObject *);
extern void item_thrown_blink_out(GameObject *);
extern void item_free_drop_dispatch(GameObject *);
extern void item_free_drop_init(GameObject *);
extern void item_free_drop_idle(GameObject *);
extern void item_held_dispatch(GameObject *);
extern void item_bomb_held_init(GameObject *);
extern void item_bomb_held_noop(GameObject *);
extern void item_bomb_tick_free(GameObject *);
extern void item_projectile_idle_start(GameObject *);
extern void item_projectile_idle_float(GameObject *);
extern void item_bomb_tick_thrown(GameObject *);
extern void item_projectile_drop_start(GameObject *);
extern void item_projectile_drop_fall(GameObject *);
extern void item_projectile_drop_land(GameObject *);
extern void obj_tick_owner_projectile(GameObject *);
extern void item_projectile_throw_start(GameObject *);
extern void item_projectile_throw_fly(GameObject *);
extern void item_projectile_throw_end(GameObject *);
extern void item_bomb_explode(GameObject *);
extern void item_kind1_tick_free(GameObject *);
extern void item_kind1_free_init(GameObject *);
extern void item_kind1_free_idle(GameObject *);
extern void item_kind1_tick_held(GameObject *);
extern void item_kind1_held_init(GameObject *);
extern void item_kind1_held_noop(GameObject *);
extern void item_kind1_tick_use(GameObject *);
extern void item_kind1_use_init(GameObject *);
extern void fx_tick_pulsing_emitter(GameObject *);
extern GameObject *obj_spawn_power_stone_burst(char);
extern void obj_spawn_power_stone_at(Vec3 *, char, char);
extern void obj_launch_power_stone(Vec3 *, int, float, char, char);
extern void obj_tick_power_stone_burst(GameObject *);
extern void obj_power_stone_tick_free(GameObject *);
extern void obj_power_stone_fly(GameObject *);
extern void obj_power_stone_idle(GameObject *);
extern void obj_power_stone_vanish(GameObject *);
extern void obj_power_stone_noop(GameObject *);
extern signed char obj_power_stone_is_near_fighter(GameObject *);
extern void item_chest_fade_near_camera(GameObject *);
extern void item_create(signed char, signed char);
extern void item_chest_appear(GameObject *);
extern void item_chest_wait_and_open(GameObject *);
extern void thunk_obj_destroy(GameObject *);
extern void item_kind11_tick_free(GameObject *);
extern void item_kind11_free_init(GameObject *);
extern void item_kind11_free_idle(GameObject *);
extern void item_kind11_tick_held(GameObject *);
extern void item_kind11_held_init(GameObject *);
extern void item_kind11_held_noop(GameObject *);
extern void item_kind12_tick_free(GameObject *);
extern void item_kind12_free_init(GameObject *);
extern void item_kind12_free_idle(GameObject *);
extern void item_kind12_tick_held(GameObject *);
extern void item_kind12_held_init(GameObject *);
extern void item_kind12_held_noop(GameObject *);
extern void item_kind12_tick_use(GameObject *);
extern void item_kind12_use_init(GameObject *);
extern void item_kind12_use_stretch(GameObject *);
extern void item_pickup_tick_free(GameObject *);
extern void item_pickup_free_init(GameObject *);
extern void item_pickup_free_idle(GameObject *);
extern void item_pickup_tick_consumed(GameObject *);
extern void item_pickup_consumed_init(GameObject *);
extern void item_pickup_consumed_grow(GameObject *);
extern void fxslot_init_all(void);
extern void fxslot_start_player_light(signed char);
extern void gfx_fog_disable(void);
extern void fxslot_update_all(void);
extern void draw_set_layer_lighting(int);
extern void fxslot_start_dim(int);
extern void fxslot_stop_dim(void);
extern void fxslot_start_long_dim(void);
extern void fxslot_stop_long_dim(void);
extern int res_load_file_raw(int);
extern int res_load_file_unpack(int);
extern int res_load_file_raw_c(int);
extern int res_load_file_raw_d(int);
extern void res_player_entries_release_all(void);
extern int res_load_pl_effect(char, char);
extern void res_pl_textures_release_all(void);
extern void res_load_pl_models(char);
extern void res_stage_release(void);
extern void res_stage_load(char);
extern void res_switch_scene(int);
extern int sys_load_file(void *, int);
extern int res_unpack_rle(unsigned short *, unsigned short *, int);
extern int res_unpack_rle_literal(unsigned short *);
extern int res_unpack_rle_repeat(unsigned short *);
extern void sys_vsync_handler_install(void);
extern void sys_blank_screen_black(void);
extern int sys_poll_disc_tray(void);
extern int sys_vsync_handler(void);
extern void sys_main_loop_step(void);
extern void sys_init_all(void);
extern void sys_shutdown_all(void);
extern void game_request_exit(int);
extern void math_vec3_add(Vec3 *, Vec3 *, Vec3 *);
extern void math_vec3_sub(Vec3 *, Vec3 *, Vec3 *);
extern void math_vec3_mul_xyz(Vec3 *, float, float, float);
extern float math_vec3_length(Vec3 *);
extern void math_vec3_normalize(Vec3 *);
extern float math_vec2_cos_between(float, float, float, float);
extern void math_mat_get_translate(void *, Vec3 *);
extern void math_vec3i_sub(unsigned int *, unsigned int *, unsigned int *);
extern int mdl_vtx_iter_next(void);
extern int res_load_pl_motion_data(char, char);
extern int hit_load_player_table(char, char);
extern int hit_load_object_table(void);
extern int dbgedit_player_load_noop_stub_b(void);
extern void pl_sway_reset(Fighter *);
extern void pl_sway_update(Fighter *);
extern char pl_held_item_set_mode15(Fighter *);
extern char pl_held_item_fire(Fighter *);
extern void pl_mode01_03_enter(Fighter *);
extern void pl_mode01_03_update(Fighter *);
extern void pl_mode04_enter(Fighter *);
extern void pl_mode04_update(Fighter *);
extern void pl_mode05_enter(Fighter *);
extern void pl_mode05_update(Fighter *);
extern void pl_mode06_enter(Fighter *);
extern void pl_mode06_update(Fighter *);
extern void pl_mode07_enter(Fighter *);
extern void pl_mode08_enter(Fighter *);
extern void pl_mode08_09_update_v1(Fighter *);
extern void pl_mode08_update(Fighter *);
extern void pl_mode09_enter(Fighter *);
extern void pl_mode09_update(Fighter *);
extern void pl_mode11_enter(Fighter *);
extern void pl_mode11_update(Fighter *);
extern void pl_mode12_enter(Fighter *);
extern void pl_mode12_update(Fighter *);
extern void pl_mode13_enter(Fighter *);
extern void pl_mode13_update(Fighter *);
extern void pl_mode14_enter(Fighter *);
extern void pl_mode14_update(void *);
extern void pl_mode15_enter(Fighter *);
extern void pl_special_a_dispatch(Fighter *);
extern void pl_falcon_state_enter(Fighter *);
extern void pl_falcon_state_update(Fighter *);
extern void pl_falcon_motion_sfx(Fighter *);
extern void pl_ryoma_attack_kind1_phase0(Fighter *);
extern void pl_ryoma_attack_kind1_phase1(Fighter *);
extern void pl_ryoma_attack_kind1(Fighter *);
extern void pl_ryoma_attack_kind68_phase0(Fighter *);
extern void pl_ryoma_attack_kind68_phase1(Fighter *);
extern void pl_ryoma_attack_kind68_phase2(Fighter *);
extern void pl_ryoma_attack_kind68_phase3(Fighter *);
extern void pl_ryoma_wait_anim_end_b(Fighter *);
extern void pl_ryoma_attack_kind68(Fighter *);
extern void pl_ryoma_attack_kind3_start_slash(Fighter *);
extern void pl_ryoma_attack_kind3_phase0(Fighter *);
extern void pl_ryoma_attack_kind3_phase1(Fighter *);
extern void pl_ryoma_attack_kind3(Fighter *);
extern void pl_ryoma_attack_kind2(Fighter *);
extern void pl_ryoma_attack_kind4(Fighter *);
extern void pl_ryoma_attack_kind5(Fighter *);
extern void pl_ryoma_attack_kind7(Fighter *);
extern void pl_ryoma_motion_sfx(Fighter *);
extern void pl_wangtang_mode04_update(Fighter *);
extern void pl_wangtang_mode12_update(Fighter *);
extern void pl_wangtang_mode07_update(Fighter *);
extern void pl_wangtang_mode11_update(Fighter *);
extern void pl_wangtang_mode10_update(Fighter *);
extern void pl_wangtang_attack_kind68(Fighter *);
extern void pl_wangtang_attack_kind13(Fighter *);
extern void pl_wangtang_attack_kind57(Fighter *);
extern void pl_wangtang_attack_kind24(Fighter *);
extern void pl_wangtang_special2_phase2(Fighter *);
extern void pl_wangtang_victim_phase0(Fighter *);
extern void pl_wangtang_victim_phase1(Fighter *);
extern void pl_wangtang_victim_phase2(Fighter *);
extern void pl_jack_mode11_update(Fighter *);
extern int pl_gunrock_frame_hook(int);
extern void pl_gunrock_stop_attack_voice(Fighter *);
extern void pl_set_effect_at_frame(Fighter *, unsigned char, signed char, signed char);
extern void pl_garuda_mode13_update(Fighter *);
extern void pl_garuda_mode04_enter(Fighter *);
extern void pl_garuda_mode04_update(Fighter *);
extern void pl_garuda_attack_kind7(Fighter *);
extern void pl_garuda_cue_at_frame(Fighter *, unsigned char, signed char, signed char);
extern void pl_ayame_play_motion_sounds(Fighter *);
extern void pl_rouge_attack_kind1(Fighter *);
extern void pl_rouge_attack_kind3(Fighter *);
extern void pl_rouge_play_motion_sounds(Fighter *);
extern void pl_valgas_steer_by_stick(Fighter *);
extern void pl_valgas_mode04_enter(Fighter *);
extern void pl_valgas_mode04_update(Fighter *);
extern void pl_valgas_attack_type1(Fighter *);
extern void pl_valgas_attack_type1_phase0(Fighter *);
extern void pl_valgas_attack_type1_phase1(Fighter *);
extern void pl_valgas_attack_type1_phase2(Fighter *);
extern void pl_valgas_attack_type1_phase3(Fighter *);
extern void pl_valgas_attack_type1_phase4(Fighter *);
extern void pl_valgas_attack_type2(Fighter *);
extern void pl_valgas_attack_type2_phase0(Fighter *);
extern void pl_valgas_attack_type2_phase1(Fighter *);
extern void pl_valgas_attack_type2_phase2(Fighter *);
extern void pl_valgas_attack_type2_phase3(Fighter *);
extern void pl_valgas_attack_type2_phase4(Fighter *);
extern void pl_valgas_attack_type2_phase5(Fighter *);
extern void pl_valgas_attack_type2_phase6(Fighter *);
extern void pl_valgas_attack_type2_phase7(Fighter *);
extern void pl_valgas_attack_type2_phase8(Fighter *);
extern void pl_valgas_attack_type3(Fighter *);
extern void pl_valgas_attack_type3_phase0(Fighter *);
extern void pl_valgas_attack_type3_phase1(Fighter *);
extern void pl_valgas_attack_type3_phase2(Fighter *);
extern void pl_valgas_attack_type3_phase3(Fighter *);
extern void pl_valgas_attack_type3_phase4(Fighter *);
extern void pl_valgas_attack_type4(Fighter *);
extern void pl_valgas_attack_type4_phase0(Fighter *);
extern void pl_valgas_attack_type4_phase1(Fighter *);
extern void pl_valgas_attack_type4_phase2(Fighter *);
extern void pl_valgas_attack_type5(Fighter *);
extern void pl_valgas_attack_type5_phase0(Fighter *);
extern void pl_valgas_attack_type5_phase1(Fighter *);
extern void pl_valgas_attack_type5_phase2(Fighter *);
extern void pl_valgas_attack_type5_phase3(Fighter *);
extern void pl_valgas_attack_type5_phase4(Fighter *);
extern void pl_valgas_attack_type6(Fighter *);
extern void pl_valgas_attack_type6_phase0(Fighter *);
extern void pl_valgas_attack_type6_phase1(Fighter *);
extern void pl_valgas_attack_type6_phase2(Fighter *);
extern void pl_valgas_attack_type6_phase3(Fighter *);
extern void pl_valgas_attack_type7(Fighter *);
extern void pl_valgas_attack_type7_phase0(Fighter *);
extern void pl_valgas_attack_type7_phase1(Fighter *);
extern void pl_valgas_attack_type7_phase2(Fighter *);
extern void pl_valgas_attack_type7_phase3(Fighter *);
extern void pl_valgas_attack_type7_phase4(Fighter *);
extern void pl_valgas_attack_type8(Fighter *);
extern void pl_valgas_attack_type8_phase0(Fighter *);
extern void pl_valgas_attack_type8_phase1(Fighter *);
extern void pl_valgas_attack_type8_phase2(Fighter *);
extern void pl_valgas_attack_type8_phase3(Fighter *);
extern void pl_valgas_special_id5(Fighter *);
extern void pl_valgas_play_motion_sounds(Fighter *);
extern void pl_boss_reset(Fighter *);
extern int pl_boss_update_limits(Fighter *);
extern void pl_boss_win_pose_update(Fighter *);
extern void pl_boss_victim_dispatch(Fighter *);
extern void pl_boss_play_motion_sounds(Fighter *);
extern void ai_reset_slot(Fighter *);
extern void hit_block_effect_noop(void *, char);
extern void hit_apply_damage(void *);
extern void pl_hitreact_run_reaction(Fighter *);
extern void pl_hitreact_finish(Fighter *);
extern void pl_hitreact_phase4_slide(Fighter *);
extern void pl_hitreact_phase4_update(Fighter *);
extern void pl_boss_update_action_f721e(GameObject *);
extern void obj_start_motion_2_0(GameObject *);
extern void obj_wait_motion_end_then_end_move(GameObject *);
extern void game_update_fighters(void);
extern int pl_is_wall_along_z(Fighter *);
extern void pl_boss_start_walk_motion(Fighter *);
extern void pl_boss_update_walk_motion(Fighter *);
extern char pl_boss_check_pair_attacks(Fighter *);
extern char pl_boss_check_button_attacks(Fighter *);
extern void pl_end_action_reset(Fighter *);
extern char pl_boss_check_state33_command(Fighter *);
extern void pl_state28_sub3_update(Fighter *);
extern void pl_state_dispatch_720a(Fighter *);
extern void pl_state29_update(Fighter *);
extern int pl_hitreact_check_obj_kind14(Fighter *);
extern void thunk_res_pl_textures_release_all(void);
extern void res_load_players_for_debug(void);
extern void pl_init_player_record(char);
extern void pl_reset_for_new_round(Fighter *);
extern void pl_place_start_positions(void);
extern void pl_set_spawn_position(Fighter *);
extern void pl_reset_scale(Fighter *);
extern void pl_reset_model_parts(Fighter *);
extern void pl_setup_noop(Fighter *);
extern void pl_clear_tint_flag(Fighter *);
extern void pl_set_tint_magenta(Fighter *);
extern void pl_set_tint_orange(Fighter *);
extern void pl_set_tint_cyan(Fighter *);
extern void pl_set_tint_cycle(Fighter *);
extern void pl_reset_pose(Fighter *);
extern void draw_set_euler_rotation(Rot3 *, Vec3 *);
extern void draw_apply_transform(Rot3 *, Vec3 *, Vec3 *);
extern void pl_build_model_matrix(Fighter *);
extern void pl_aim_joint_at_target(Fighter *);
extern void pl_timer_disable(Fighter *);
extern void pl_timer_arm_forever(Fighter *);
extern void pl_blend_motion_pose(Fighter *);
extern void mot_read_vec3_scaled(int *, short **);
extern void mot_read_vec3_float(float *, short **);
extern void math_angle3_delta_scaled(Rot3 *, Rot3 *, Rot3 *, float);
extern void math_vec3_sub_scaled(float *, float *, float *, float);
extern void math_angle3_delta(Rot3 *, Rot3 *, Rot3 *);
extern float mot_get_root_height(Fighter *);
extern void pl_vib_update(Fighter *);
extern void pl_vib_stop(Fighter *);
extern void vib_stop_all(void);
extern int vib_is_any_active(void);
extern void pl_update_hand_face_by_motion(Fighter *);
extern void pl_refresh_climbing_fighters(void);
extern void pl_spawn_hit_effect_with_se(Fighter *);
extern void pl_reset_combo_counter(Fighter *);
extern void pl_start_extra_pushback(Fighter *);
extern void pl_mash_reduce_counter(Fighter *, unsigned char *);
extern void pl_update_distance_flags(Fighter *);
extern Fighter *pl_find_opponent_in_hit_list(Fighter *);
extern Fighter *pl_find_opponent_in_target_list(Fighter *);
extern int pl_calc_wall_bounce_angle(Fighter *, signed char);
extern void pl_update_camera_side_flag(Fighter *);
extern void pl_apply_velocity(Fighter *);
extern void pl_apply_acceleration(Fighter *);
extern void pl_apply_gravity(Fighter *);
extern void pl_apply_motion_translation(Fighter *);
extern int pl_angle_to_opponent(Fighter *);
extern int math_angle_between_points_xz(Vec3 *, Vec3 *);
extern void pl_turn_to_opponent(Fighter *, int);
extern void pl_aim_move_at_opponent(Fighter *);
extern int pl_stick_dir_angle(Fighter *);
extern void pl_set_velocity_from_move_table(Fighter *, int);
extern void pl_load_gravity(Fighter *);
extern void pl_set_velocity_toward_target(Fighter *);
extern char pl_try_start_basic_attack(Fighter *);
extern void pl_start_item_action(Fighter *);
extern char pl_check_any_combo_input(Fighter *);
extern char pl_check_next_combo_move(Fighter *);
extern void pl_start_idle_motion(Fighter *);
extern void pl_update_walk_motion(Fighter *);
extern void pl_start_fall_motion(Fighter *);
extern void pl_set_run_velocity(Fighter *);
extern void pl_start_run_motion(Fighter *);
extern void pl_set_item_carry_motion(Fighter *, int);
extern void pl_set_power_form_on(Fighter *);
extern void pl_set_power_form_off(Fighter *);
extern void pl_end_action_choose_state(Fighter *);
extern signed char pl_check_power_form_attack_input(Fighter *);
extern signed char pl_try_dual_button_action(Fighter *);
extern signed char pl_start_power_form_attack(Fighter *);
extern char pl_try_char_special_move(Fighter *);
extern void pl_update_pos_delta(Fighter *);
extern void pl_run_attack_steer(Fighter *);
extern void snd_pad_update_noop(void);
extern void snd_play_se(int);
extern void bgm_stop_all(void);
extern void snd_stop_all_ports(void);
extern void bgm_stop_streams(void);
extern void bgm_stop_slot(char);
extern void snd_set_output_mode(unsigned char);
extern void bgm_duck(void);
extern void bgm_unduck(void);
extern void snd_init_adx(void);
extern void snd_check_adx_errors(void);
extern void res_load_select_sound_banks(void);
extern void res_load_ending_sound_banks(char);
extern void res_load_match_sound_banks(char, char, char);
extern void res_load_sound_test_bank(char);
extern void bgm_play_open(void);
extern void bgm_play_demo_00(void);
extern void bgm_play_player_select(void);
extern void bgm_play_stage_select(void);
extern void bgm_play_vs(void);
extern void bgm_play_here(void);
extern void bgm_play_continue(void);
extern void bgm_play_game_over(void);
extern void bgm_play_rank(void);
extern void bgm_play_win(void);
extern void bgm_play_hen_00(void);
extern void bgm_play_hen_01(void);
extern void bgm_play_demo_01(void);
extern void bgm_play_capcom(void);
extern void bgm_play_demo_w(void);
extern void bgm_play_demo_e(void);
extern void bgm_play_demo_m(void);
extern void bgm_play_omake(void);
extern void bgm_play_stage_theme(char);
extern void bgm_play_by_index(char);
extern void snd_play_coin_se(void);
extern void pl_play_common_motion_sounds(Fighter *);
extern void pl_play_common_motion_voices(Fighter *);
extern void snd_play_floor_footstep_se(char, char, char);
extern void snd_play_wall_hit_se(char);
extern void snd_play_ending_se(char);
extern void snd_play_attract_demo_se(char);
extern void snd_play_announcer(char, char);
extern void snd_play_ending_voice(char, char);
extern void snd_play_test_inst(char);
extern void snd_play_test_common_se(unsigned char);
extern void snd_play_test_player_voice(signed char, signed char);
extern void snd_play_test_select_se(signed char);
extern void snd_play_test_stage_se(signed char);
extern void snd_play_test_henshin_se(signed char);
extern void snd_play_test_ending_se(signed char);
extern void menu_scene1_update(void);
extern void menu_player_select_slot_update(Fighter *);
extern void menu_player_select_scene_update(void);
extern void menu_go_to_stage_select(void);
extern void menu_stage_select_scene_update(void);
extern GameObject *ui_task_create(void);
extern void menu_ui_spawn_01(void);
extern void menu_ui_task_01(GameObject *);
extern void menu_ui_spawn_02(void);
extern void menu_ui_task_02(GameObject *);
extern void menu_ui_spawn_03(void);
extern void menu_ui_task_03(GameObject *);
extern void menu_ui_spawn_04(void);
extern void menu_ui_task_04(GameObject *);
extern void menu_ui_spawn_05(void);
extern void menu_ui_task_05(GameObject *);
extern void menu_ui_spawn_06(void);
extern void menu_ui_task_06(GameObject *);
extern void menu_ui_task_07(GameObject *);
extern void menu_ui_spawn_08(void);
extern void menu_ui_task_08(GameObject *);
extern void menu_ui_spawn_09(signed char);
extern void menu_ui_task_09(GameObject *);
extern void menu_ui_spawn_10(GameObject *);
extern void menu_ui_task_10(GameObject *);
extern void menu_ui_spawn_11(void);
extern void menu_ui_task_11(GameObject *);
extern void menu_ui_spawn_12(void);
extern void menu_ui_task_12(GameObject *);
extern void menu_ui_spawn_13(signed char);
extern void menu_ui_task_13(GameObject *);
extern void menu_ui_spawn_14(signed char);
extern void menu_ui_task_14(GameObject *);
extern void menu_ui_spawn_15(void);
extern void menu_ui_task_15(GameObject *);
extern void menu_ui_spawn_16(signed char);
extern void menu_ui_spawn_17(void);
extern void menu_ui_task_17(GameObject *);
extern void menu_ui_spawn_18(void);
extern void menu_ui_task_18(GameObject *);
extern void menu_ui_spawn_19(void);
extern void menu_ui_task_19(GameObject *);
extern void menu_ui_spawn_20(void);
extern void menu_ui_task_20(GameObject *);
extern void menu_ui_spawn_21(signed char);
extern void menu_ui_task_21(GameObject *);
extern void menu_ui_spawn_22(void);
extern void menu_ui_task_22(GameObject *);
extern void menu_ui_spawn_23(GameObject *);
extern void menu_ui_task_23(GameObject *);
extern void menu_stage_select_spawn_marker(GameObject *);
extern void menu_stage_select_marker_task(GameObject *);
extern void menu_ui_spawn_24(void);
extern void menu_ui_task_24(GameObject *);
extern void menu_ui_spawn_25(signed char, signed char, signed char);
extern void menu_ui_task_25(GameObject *);
extern void menu_ui_spawn_26(GameObject *);
extern void menu_ui_task_26(GameObject *);
extern void menu_ui_spawn_27(GameObject *);
extern void menu_ui_task_27(GameObject *);
extern void menu_ui_spawn_28(void);
extern void menu_ui_task_28(GameObject *);
extern void menu_ui_spawn_29(GameObject *);
extern void menu_ui_task_29(GameObject *);
extern void menu_ui_spawn_30(GameObject *);
extern void menu_ui_task_30(GameObject *);
extern void menu_ui_spawn_31(void);
extern void menu_ui_task_31(GameObject *);
extern void menu_ui_spawn_32(char);
extern void menu_ui_task_32(GameObject *);
extern void menu_ui_spawn_33(void);
extern void menu_ui_task_33(GameObject *);
extern void menu_ui_spawn_34(GameObject *);
extern void menu_ui_task_34(GameObject *);
extern void menu_ui_spawn_35(char);
extern void menu_ui_task_35(GameObject *);
extern void menu_ui_spawn_36(signed char);
extern void menu_ui_task_36(GameObject *);
extern void menu_ui_spawn_37(void);
extern void menu_ui_task_37(GameObject *);
extern void menu_ui_spawn_38(void);
extern void menu_ui_task_38(GameObject *);
extern void stage_obj_load_layout_pos(GameObject *);
extern void obj_reset_part_transforms(GameObject *);
extern void obj_reset_part_pos_rot(GameObject *);
extern void stage_update_object_culling(void);
extern void stage_spawn_layout_objects(void);
extern void pl_boss_update_hit_body(GameObject *);
extern void stage_type03_update_nop(void);
extern void fx_spawn_burst_sprites(signed char);
extern void fx_update_debris_10(GameObject *);
extern void fx_spawn_smoke_and_debris(Vec3 *, char);
extern void stage_obj_on_break(GameObject *);
extern void fx_spawn_debris_sprites(Vec3 *, char);
extern void fx_update_debris_sprites(GameObject *);
extern void stage_obj_play_break_se(GameObject *);
extern void obj_update_distance_cull(GameObject *);
extern void stage_type01_update(GameObject *);
extern void stage_spawn_type01(StageRec *);
extern void obj_update_distance_cull_b(GameObject *);
extern void stage_type02_update(GameObject *);
extern void stage_spawn_type02(StageRec *);
extern void stage_type12_update(GameObject *);
extern void stage_type08_update(GameObject *);
extern void stage_gimmick_14_update(GameObject *);
extern void stage_gimmick_03_04_update(GameObject *);
extern void stage_type11_update(GameObject *);
extern void stage_spawn_type11(StageRec *);
extern void stage_spawn_type04(StageRec *);
extern void stage_gimmick_05_update(int *);
extern void stage_gimmick_06_update(GameObject *);
extern void stage_gimmick_07_update(void);
extern void stage_gimmick_08_update(GameObject *);
extern void stage_gimmick_09_update(GameObject *);
extern void stage_gimmick_10_update(GameObject *);
extern void stage_gimmick_10_spawn_flaps(GameObject *);
extern void stage_gimmick_10_update_flaps(GameObject *);
extern void stage_gimmick_11_update(GameObject *);
extern void stage_gimmick_11_update_b(GameObject *);
extern void stage_gimmick_update_hazard_sprite(GameObject *);
extern void stage_gimmick_15_update(GameObject *);
extern void stage_gimmick_16_update(GameObject *);
extern void stage_gimmick_17_update(GameObject *);
extern void stage_gimmick_18_update(GameObject *);
extern void stage_gimmick_19_update(GameObject *);
extern void stage_gimmick_20_update(GameObject *);
extern void stage_gimmick_21_update(GameObject *);
extern void stage_gimmick_21_spawn_b(GameObject *, char);
extern void stage_gimmick_21_update_b(GameObject *);
extern void stage_gimmick_22_update(GameObject *);
extern void stage_gimmick_22_spawn_b(GameObject *, char);
extern void stage_gimmick_22_update_b(GameObject *);
extern void stage_gimmick_26_update(GameObject *);
extern void stage_gimmick_26_spawn_b(GameObject *, char);
extern void stage_gimmick_26_update_b(GameObject *);
extern void stage_gimmick_27_update(GameObject *);
extern void stage_gimmick_27_idle_noop(GameObject *);
extern void stage_gimmick_27_crack(GameObject *);
extern void stage_gimmick_27_break(GameObject *);
extern void stage_gimmick_29_update(GameObject *);
extern void stage_gimmick_30_update(GameObject *);
extern void stage_gimmick_32_update(GameObject *);
extern void stage_gimmick_33_update(GameObject *);
extern void stage_gimmick_34_update(GameObject *);
extern void stage_gimmick_35_update(GameObject *);
extern void stage_gimmick_36_update(GameObject *);
extern void stage_gimmick_36_update_b(GameObject *);
extern void stage_gimmick_36_spawn_b(GameObject *);
extern void stage_gimmick_37_update(GameObject *);
extern void stage_gimmick_38_update(GameObject *);
extern void stage_gimmick_39_update(GameObject *);
extern void stage_gimmick_40_update(GameObject *);
extern void fx_spawn_01(Vec3 *, int, char);
extern void fx_update_01(GameObject *);
extern void fx_spawn_02(Vec3 *, int, signed char);
extern void fx_update_02(GameObject *);
extern void fx_update_03(GameObject *);
extern void fx_spawn_heading_shot(Vec3 *, Rot3 *, char, char);
extern void fx_update_heading_shot(GameObject *);
extern void fx_spawn_04(Vec3 *, char);
extern void fx_update_thrown_item_kind(GameObject *);
extern void fx_spawn_05(Vec3 *, int, signed char);
extern void fx_update_05(GameObject *);
extern void fx_spawn_06(GameObject *);
extern void fx_update_06(GameObject *);
extern void fx_calc_orbit_position(GameObject *, GameObject *);
extern void fx_spawn_07(Vec3 *, int, char);
extern void fx_update_07(GameObject *);
extern void fx_spawn_falcon_shot(GameObject *, char);
extern void fx_update_falcon_shot(GameObject *);
extern void fx_spawn_08(GameObject *, signed char);
extern void fx_update_08(GameObject *);
extern void fx_spawn_09(GameObject *, int);
extern void fx_update_09(GameObject *);
extern void fx_spawn_10(GameObject *, int);
extern void fx_update_10(GameObject *);
extern void fx_spawn_11(GameObject *);
extern void fx_update_11(GameObject *);
extern void fx_spawn_ryoma_spray(GameObject *, int);
extern void fx_update_ryoma_spray(GameObject *);
extern void fx_update_12(GameObject *);
extern void fx_spawn_13(GameObject *);
extern void fx_update_13(GameObject *);
extern void fx_spawn_14(Fighter *, unsigned char);
extern void fx_update_14(GameObject *);
extern void fx_update_15(GameObject *);
extern void fx_spawn_16(GameObject *, char);
extern void fx_update_16(GameObject *);
extern void fx_spawn_jack_projectile(Fighter *, unsigned char);
extern void fx_update_jack_projectile(GameObject *);
extern void fx_spawn_jack_projectile_alt(Fighter *, unsigned char);
extern void fx_update_jack_projectile_alt(GameObject *);
extern void fx_spawn_gunrock_spark(GameObject *, char);
extern void fx_update_gunrock_spark(GameObject *);
extern void fx_spawn_17(GameObject *, signed char);
extern void fx_update_17(GameObject *);
extern void fx_spawn_18(GameObject *, char);
extern void fx_update_18(GameObject *);
extern void fx_spawn_19(GameObject *, char);
extern void fx_update_19(GameObject *);
extern void fx_update_burst_sprites(GameObject *);
extern void fx_update_20(GameObject *);
extern void fx_spawn_gunrock_rock(Fighter *, char);
extern void fx_update_gunrock_rock(GameObject *);
extern void fx_spawn_garuda_fan_shot(GameObject *, char);
extern void fx_update_garuda_fan_shot(GameObject *);
extern void fx_spawn_garuda_debris(GameObject *, char);
extern void fx_update_garuda_debris(GameObject *);
extern void fx_update_21(GameObject *);
extern void fx_update_four_particle_trail(GameObject *);
extern void fx_spawn_garuda_falling_shot(Fighter *, signed char);
extern void fx_update_garuda_falling_shot(GameObject *);
extern void fx_update_garuda_throw_fx(GameObject *);
extern void fx_garuda_throw_follow_body(GameObject *);
extern void fx_garuda_throw_follow_part4(GameObject *);
extern void fx_update_garuda_spin_aura(GameObject *);
extern void fx_spawn_garuda_hand_shot(GameObject *, char);
extern void fx_update_garuda_hand_shot(GameObject *);
extern void math_calc_velocity_to_point(Vec3 *, float, Vec3 *, Vec3 *, int);
extern void fx_spawn_state11_pulse(GameObject *, signed char, signed char);
extern void fx_update_state11_pulse(GameObject *);
extern void fx_spawn_22(GameObject *);
extern void fx_update_22(GameObject *);
extern void fx_spawn_23(GameObject *, int, char);
extern void fx_update_23(GameObject *);
extern void fx_update_ayame_spin_burst(GameObject *);
extern GameObject *fx_spawn_25(GameObject *, char);
extern void fx_update_25(GameObject *);
extern void fx_spawn_26(GameObject *, int);
extern void fx_update_27(GameObject *);
extern void fx_update_28(GameObject *);
extern void fx_spawn_28(GameObject *, signed char);
extern void fx29_spawn_burst8(GameObject *, signed char);
extern void fx_update_29(GameObject *);
extern void fx_update_30(GameObject *);
extern void fx_spawn_32(GameObject *, char);
extern void fx_update_32(GameObject *);
extern void fx_spawn_33(GameObject *, char, Vec3 *, Vec3 *);
extern void fx_update_33(GameObject *);
extern void fx_update_kraken_hook(GameObject *);
extern void fx_spawn_kraken_bomb(GameObject *, signed char);
extern void fx_update_kraken_bomb(GameObject *);
extern void item_bomb_init_fuse_parts(GameObject *, signed char);
extern void item_bomb_update_fuse(GameObject *, signed char, signed char, float);
extern void fx_spawn_34(GameObject *, signed char);
extern void fx_spawn_35(GameObject *, unsigned char);
extern void fx_update_35(GameObject *);
extern void fx_homing_shell_create(GameObject *, unsigned char);
extern void fx_homing_shell_update(GameObject *);
extern void fx_burst_create(GameObject *, unsigned char);
extern void fx_burst_update(GameObject *);
extern void fx_thrown_object_create(GameObject *, unsigned char);
extern void fx_thrown_object_update(GameObject *);
extern void fx_spawn_trail_chain(GameObject *, unsigned char);
extern void fx_trail_resize_chain(GameObject *);
extern void fx_spawn_boss_beam(GameObject *, unsigned char);
extern void fx_follow_owner_boss_segment_flash(GameObject *);
extern int fx_is_owner_ending_boss_segment_flash(GameObject *);
extern void fx_update_boss_shot(GameObject *);
extern void fx_spawn_spark_pair(GameObject *);
extern void fx_update_spark_pair(GameObject *);
extern void fx_spawn_spark_pair_hit(GameObject *);
extern void fx_update_spark_pair_hit(GameObject *);
extern void fx_spawn_boss_shockwave(GameObject *, char);
extern void fx_update_boss_shockwave(GameObject *);
extern void fx_follow_owner_create(GameObject *, char);
extern void fx_follow_owner_update(GameObject *);
extern void fx_spawn_boss_slant_beam(GameObject *, char);
extern void fx_update_boss_slant_beam(GameObject *);
extern void fx_boss_slant_beam_spawn_ground(GameObject *);
extern void fx_update_boss_slant_beam_ground(GameObject *);
extern GameObject *fx_swirl_create(GameObject *, char);
extern void fx_swirl_update(GameObject *);
extern void item_director_init(void);
extern int item_director_count_free_slots(void);
extern int item_find_empty_spot(void);
extern int item_pick_free_spot(void);
extern int item_pick_farthest_free_spot(void);
extern int item_pick_nearest_free_spot(void);
extern int item_pick_spot(void);
extern int item_pick_farthest_spot(void);
extern int item_pick_nearest_other_spot(void);
extern void item_director_tick(void);
extern void item_director_phase0(void);
extern void item_director_phase1(void);
extern void item_director_phase2(void);
extern void item_director_phase3(void);
extern void item_director_phase4(void);
extern void item_director_update_spot_order(void);
extern void item_spawn_target_markers(void);
extern void item_update_target_markers(GameObject *);
extern void testmode_menu_scene_update(void);
extern void testmode_main_menu(void);
extern void testmode_game_check_menu(void);
extern void testmode_input_screen(void);
extern void testmode_output_screen(void);
extern void testmode_sound_screen(void);
extern void testmode_draw_color_bars(void);
extern void testmode_color_test_screen(void);
extern void testmode_dot_screen(void);
extern void testmode_game_data_counters_screen(void);
extern void testmode_configuration_screen(void);
extern void testmode_memory_check_screen(void);
extern void testmode_draw_string_list(int, int, int, char **);
extern void testmode_move_cursor(int, int, int, int);
extern void testmode_move_config_cursor(int, int, int, int);
extern void testmode_draw_config_values_a(int, int, int);
extern void testmode_draw_config_values_b(int, int, int);
extern void testmode_draw_game_config_values(int, int, int);
extern void testmode_adjust_option_value(int, signed char (*)[2], unsigned char *);
extern void testmode_draw_title_and_footer(char *);
extern void dbgmotion_update(void);
extern void dbgmotion_update_player(char);
extern void dbgedit_update(void);
extern void dbgedit_init_camera(void);
extern void dbgedit_update_camera(void);
extern void dbgedit_set_start_positions(GameObject *);
extern void dbgedit_draw_editor_screen(signed char);
extern int attract_take_step3_flag(void);
extern void game_clear_win_records(void);
extern void attract_mode_update(void);
extern void attract_run_sequence(void);
extern void attract_restart_sequence(void);
extern void attract_screen_capcom_logo(void);
extern void attract_screen_adx_logo(void);
extern void attract_screen_logo(void);
extern void attract_title_screen(void);
extern void attract_screen_urls(void);
extern void attract_press_start_screen(void);
extern int thunk_attract_check_start_button(void);
extern void attract_draw_press_start(void);
extern void attract_press_start_noop_stub_a(void);
extern void attract_press_start_noop_stub_b(void);
extern void game_play_request_omake_page(void);
extern void game_play_request_exit(int);
extern void game_play_step(void);
extern void game_play_dispatch_state(void);
extern void game_play_state_00(void);
extern void game_play_state_01(void);
extern void game_play_state_02(void);
extern void game_play_state_03(void);
extern void game_play_state_04(void);
extern void game_play_state_05(void);
extern void game_world_tick(void);
extern void game_play_state_06(void);
extern int game_play_is_state_07(void);
extern void game_play_state_07(void);
extern void game_clear_step_counters(void);
extern void game_play_state_10_noop(void);
extern void game_count_play_time(void);
extern void game_clear_omake_mode_flags(void);
extern void boot_screens_update(void);
extern void boot_screens_init(void);
extern void game_pad_update(void);
extern float ui_get_text_y_offset(void);
extern void ui_draw_challenger_info(void);
extern void entry_update_slot(WinRecord *);
extern int entry_slot_begin_wait(WinRecord *);
extern void ui_entry_draw_blinking_start_a(char);
extern void entry_slot_wait_start(WinRecord *);
extern void ui_entry_draw_blinking_start_b(char);
extern void entry_slot_check_leave(WinRecord *);
extern void ui_draw_continue_countdown(WinRecord *);
extern void name_entry_update(WinRecord *);
extern void entry_slot_game_over_countdown(WinRecord *);
extern void name_entry_update_pad_repeat(char);
extern void entry_start_player(int, int);
extern int entry_try_join(int, int);
extern void menu_option_set_player_side(int);
extern void menu_option_open_page(char);
extern void menu_option_scene_update(void);
extern void menu_option_update(void);
extern void menu_option_init(void);
extern void menu_option_return_to_title(void);
extern void menu_title_intro_update(void);
extern void menu_title_open_update(void);
extern void menu_title_select_update(void);
extern void menu_title_move_cursor(void);
extern int input_get_start_trigger_sides(void);
extern int input_get_trigger_sides(int);
extern void menu_option_start_omake_mode1(void);
extern void menu_option_start_omake_mode2(void);
extern void menu_option_run_item(void);
extern void vmu_autosave_scene_update(void);
extern void vmu_autosave_scene_step(void);
extern void cam_publish_active_position(char);
extern void cam_init_records(void);
extern void cam_update_view_matrices(void);
extern int cam_request_mode_with_args(char, unsigned char, Vec3 *, Vec3 *);
extern void cam_request_mode_25(char, char);
extern void cam_request_mode_01(int);
extern void cam_request_mode_02(int);
extern void cam_request_mode_06(char, char);
extern void cam_request_mode_03(int, int);
extern void cam_request_mode_04(int, signed char);
extern void cam_force_mode_10(int, char);
extern void cam_force_mode_23(int);
extern void cam_set_shake_ramp(int, int);
extern void cam_reset_shake(int, int, int, int);
extern void cam_reset_to_default(void);
extern void nl_set_user_clip_lists(int, int, int, int, int);
extern void nl_set_user_clip_mode(int, int);
extern void nlObjPutInit(void);
extern void nlObjPut(void *);
extern void nlObjPutTrnsl(void *, float);
extern void nlObjPutUseViewMatrixTrnsl(void *, float);
extern void nlObjPutSetGlobalAmbience(float);
extern void nl_set_light_direction_offset(float, float, float);
extern void nlSetLightColor(float, float, float);
extern void nlInvLightVector(void);
extern void nlInvLightVectorUseViewMatrix(void);
extern void nlobjput_sub(void *);
extern void nlobjput_sub_trnsl(void *, float);
extern void nlMakeModelViewProjectMatrix_objput(void);
extern void nl_texture_state_reset(void);
extern void nl_model_bind_textures(void *, void *);
extern void nl_model_release_textures(void *);
extern void nl_texture_tables_init(void *, int, int);
extern void nl_texture_set_slot_base(int);
extern void gfx_flip_frame_buffer(void);
extern void gfx_set_background_color(int, int, int);
extern void gfx_init_display_mode(int, int, int);
extern void gfx_set_border_color(int);
extern void gfx_set_buffer_size(int);
extern void gfx_init_renderer(void);
extern void gfx_set_display_mode(int);
extern void gfx_set_vertex_buffer(int);
extern void gfx_set_list_buffers(int, int, int, int);
extern void gfx_discard_vertex_buffer(void);
extern float math_signed_sqrt(float);
extern int math_atan_angle16(float);
extern int math_atan2_angle16(float, float);
extern float math_pow_float(float, float);
extern int math_rand_next(void);
extern float math_rand_float(void);
extern float math_round_away_float(float);
extern float math_tan_angle16(int);
extern void dbg_text_init(void);
extern void dbg_text_enable_wrap(void);
extern void dbg_set_cell_size(int, int);
extern void dbg_print_string(char *);
extern void dbg_set_cursor_cell(int, int);
extern void dbg_set_text_color(int);
extern void dbg_printf(char *, ...);
extern void gfx_set_fog_color(int);
extern void gfx_set_fog_density(int);
extern void thunk_kmSetFogTable(float *);
extern void gfx_set_fog_density_float(float);
extern void nlCalcPoint(Vec3 *, Vec3 *);
extern void nlCalcVector(Vec3 *, Vec3 *);
extern void nl_matrix_copy(float *, Joint *);
extern void nlStoreMatrix(void *);
extern void nlStoreMatrix8(int);
extern void nlGetTranslate(Vec3 *);
extern void nlInitMatrix(void *, int);
extern void nlInvertMatrix(void *);
extern void nlLoadMatrix(void *);
extern void nlLoadMatrix8(int);
extern void nlSelectMatrixStack(int);
extern void nlMultiMatrix(void *);
extern void nlMultiMatrixRevOrder8(int);
extern void nlPopMatrix(int);
extern void nlRotateAX(int);
extern void nlRotateAY(int);
extern void nlRotateAZ(int);
extern void nlScale(float, float, float);
extern void nlScaleV(Vec3 *);
extern void nlSetTranslate(Vec3 *);
extern void nlTransposeMatrix(void);
extern void nlTranslate(float, float, float);
extern void nlTranslateV(Vec3 *);
extern void nlUnitMatrix(void);
extern void math_vec3_accumulate(Vec3 *, Vec3 *);
extern float math_vec3_dot(Vec3 *, Vec3 *);
extern float math_vec3_distance(Vec3 *, Vec3 *);
extern float math_vec3_resize(float *, float *, float);
extern float math_vec3_length_fpu(Vec3 *);
extern void math_vec3_normalize_fast(Vec3 *);
extern void nlPerspective(int, float, float, float);
extern void nl_set_cull_radius_scale(float);
extern void nl_sprite_tables_init(void *, int, int);
extern void nl_sprite_set_register(void *, int);
extern void nl_sprite_set_release(void *, int);
extern void nl_sprite_draw(UiSprite *);
extern void sys_reset_interrupt_handlers(void);
extern void sys_set_interrupt_handler(int, int (*)(void));
extern void sys_set_exception_area(void *);
extern void syRtcInit(void);
extern void syRtcFinish(void);
extern void syRtcExecServer(void);
extern void syRtcSetServerMode(int);
extern int sys_get_video_standard(void);
extern void snd_driver_upload(void *, int);
extern int snd_bank_load(int, int);
extern void snd_bank_unload(int);
extern void snd_send_port_command(int, int, int);
extern void snd_send_command(unsigned int);
extern void snd_stream_setup(int, int, int);
extern void *memset(void *, int, unsigned int);
extern int sprintf(char *, char *, ...);
extern char *strcpy(char *, char *);
extern int strlen(char *);
extern int gdFsInit(int, int, int, int);
extern int gdFsCreateDirhn(int, int);
extern int gdFsChangeDir(char *);
extern int gdFsGetStat(int);
extern int gdFsReinit(void);
extern void gdFsFinish(void);
extern int gdFsGetSysHn(void);
extern void gdFsEntryErrFuncAll(void (*)(int, int), int);
extern int gdFsGetDrvStat(void);
extern int gdFsReqDrvStat(void);
extern void pdInitPeripheral(int, void *, void *);
extern void pdExecPeripheralServer(void);
extern void pdExitPeripheral(void);
extern void syMallocInit(int, int);
extern void syMallocFinish(void);
extern void syHwInit(void);
extern void syHwInit2(void);
extern int pdLcdGetDirection(void *);
extern void pdVmsLcdWrite(void *, void *, int);
extern int pdVmsLcdIsReady(void *);
extern void buInit(int, int, int, void (*)(void));
extern void buExit(void);
extern void buSetCompleteCallback(int (*)(int, int, int, int));
extern int buUnmount(int);
extern int buGetDiskFree(int, int);
extern int buFindExecFile(int, char *);
extern int buIsExistFile(int, char *);
extern int buGetFileSize(void *, char *);
extern int buDefragDisk(int, void *);
extern unsigned int buLoadFile(void *, char *, void *, unsigned int);
extern int buLoadFileEx(int, char *, void *, int, int);
extern int buRewriteExecFile(int, char *, void *, int, int);
extern int buMountDisk(int, void *, int);
extern void syCfgInit(int);
extern void syCfgExit(void);
extern void syCfgSetSoundMode(int);
extern void syCfgGetSoundMode(int *);
extern void sys_exit_to_bios(void);
extern int vib_port_has_vibration(int);
extern void ADXT_Init(void);
extern void ADXT_Finish(void);
extern void *ADXT_Create(int, void *, int);
extern void ADXT_StartFname(void *, char *);
extern void ADXT_Stop(void *);
extern int ADXT_GetStat(void *);
extern void ADXT_SetOutVol(void *, int);
extern int ADXT_GetOutVol(void *);
extern void ADXT_ExecServer(void);
extern int ADXT_GetErrCode(void *);
extern void ADXT_ClearErrCode(void *);
extern void ADXT_SetLpFlg(void *, int);
extern void *ADXF_Open(char *, void *);
extern void ADXF_Close(void *);
extern int ADXF_ReadNw(void *, int, void *);
extern void ADXF_Stop(void *);
extern int ADXF_GetFsizeSct(void *);
extern int ADXF_GetFsizeByte(void *);
extern int ADXF_GetStat(void *);
extern float _builtin_fabsf(float);
extern void _builtin_set_imask(int);
extern float _builtin_sqrtf(float);
extern void case0(GameObject *);
extern void case1(GameObject *);
extern void game_frame_update_inner(void);
extern void garuda_move1(Fighter *);
extern void garuda_move1_step0(Fighter *);
extern void garuda_move1_step1(Fighter *);
extern void garuda_move1_step2(Fighter *);
extern void garuda_move2(Fighter *);
extern void garuda_move2_step0(Fighter *);
extern void garuda_move2_step1(Fighter *);
extern void garuda_move2_step2(Fighter *);
extern void garuda_move2_step3(Fighter *);
extern void garuda_move2_step4(Fighter *);
extern void garuda_move2_step5(Fighter *);
extern void garuda_move3(Fighter *);
extern void garuda_move3_step0(Fighter *);
extern void garuda_move3_step1(Fighter *);
extern void garuda_move3_step2(Fighter *);
extern void garuda_move4(Fighter *);
extern void garuda_move4_step0(Fighter *);
extern void garuda_move4_step1(Fighter *);
extern void garuda_move4_step2(Fighter *);
extern void garuda_move4_step3(Fighter *);
extern void garuda_move4_step4(Fighter *);
extern void garuda_move5(Fighter *);
extern void garuda_move5_step0(Fighter *);
extern void garuda_move5_step1(Fighter *);
extern void garuda_move5_step2(Fighter *);
extern void garuda_move5_step3(Fighter *);
extern void garuda_move5_step4(Fighter *);
extern void garuda_move5_step5(Fighter *);
extern void garuda_move6(Fighter *);
extern void garuda_move6_step0(Fighter *);
extern void garuda_move6_step1(Fighter *);
extern void garuda_move6_step2(Fighter *);
extern void garuda_move6_step3(Fighter *);
extern void garuda_move6_step4(Fighter *);
extern void garuda_move6_step5(Fighter *);
extern void garuda_move8(Fighter *);
extern void garuda_move8_step0(Fighter *);
extern void item_falling_init(GameObject *);
extern void item_falling_update(GameObject *);
extern void jack_sp1_dispatch(Fighter *);
extern void jack_sp2_dispatch(Fighter *);
extern void jack_sp3_dispatch(Fighter *);
extern void jack_sp4_dispatch(Fighter *);
extern void jack_sp5_dispatch(Fighter *);
extern void jack_sp6_dispatch(Fighter *);
extern void jack_sp8_dispatch(Fighter *);
extern void nl_light_set_position(float, float, float);
extern void sub_c7b2(GameObject *);
extern void sub_c810(GameObject *);
extern void sub_c970(GameObject *);
extern void sub_ca2a(GameObject *);
extern void testmode_game_config_submenu(void);
extern void testmode_system_config_screen(void);

/* Most units read these as declared here. A unit that needs another type defines OWN_<name> before the #include and declares its own. */
#ifndef OWN_hit_build_part_shape
extern void hit_build_part_shape(Fighter *, void *);
#endif
#ifndef OWN_hit_get_body_top_or_bottom
extern float hit_get_body_top_or_bottom(Fighter *, int);
#endif
#ifndef OWN_hit_get_body_height
extern float hit_get_body_height(Fighter *);
#endif
#ifndef OWN_hit_has_any_contact
extern signed char hit_has_any_contact(GameObject *);
#endif
#ifndef OWN_ui_draw_mash_prompt
extern void ui_draw_mash_prompt(int);
#endif
#ifndef OWN_ui_fade_start
extern void ui_fade_start(int, int, int, int);
#endif
#ifndef OWN_fx_spawn_ground_burst
extern void fx_spawn_ground_burst(Vec3 *, int);
#endif
#ifndef OWN_fx_spawn_effect_at_point
extern void fx_spawn_effect_at_point(int, Vec3 *);
#endif
#ifndef OWN_fx_spawn_eight_point_effect
extern void fx_spawn_eight_point_effect(int, Vec3 *);
#endif
#ifndef OWN_fx_spawn_double_ring
extern void fx_spawn_double_ring(int, Vec3 *);
#endif
#ifndef OWN_fx_spawn_spark_rings
extern void fx_spawn_spark_rings(int, Vec3 *, float, float);
#endif
#ifndef OWN_fx_spawn_on_player_part
extern void fx_spawn_on_player_part(int, int, int, int, int, int, Vec3 *, Vec3 *);
#endif
#ifndef OWN_fx_spawn_hit_effect
extern void fx_spawn_hit_effect(Vec3 *, Rot3 *, int, int);
#endif
#ifndef OWN_game_should_end_effects
extern int game_should_end_effects(void);
#endif
#ifndef OWN_game_reset_objects
extern void game_reset_objects(void);
#endif
#ifndef OWN_fxslot_setup_scene_lights
extern void fxslot_setup_scene_lights(int, int);
#endif
#ifndef OWN_math_mat_transform_point
extern void math_mat_transform_point(Vec3 *, Joint *);
#endif
#ifndef OWN_math_vec3i_add
extern void math_vec3i_add(Rot3 *, Rot3 *, Rot3 *);
#endif
#ifndef OWN_obj_part_change_model
extern void obj_part_change_model(ObjPart *, void *, int);
#endif
#ifndef OWN_obj_part_set_model
extern void obj_part_set_model(ObjPart *, void *, int);
#endif
#ifndef OWN_obj_part_set_model_with_pose
extern void obj_part_set_model_with_pose(ObjPart *, void *, int);
#endif
#ifndef OWN_mdl_vtx_iter_begin
extern void mdl_vtx_iter_begin(void *, void *);
#endif
#ifndef OWN_mdl_vtx_get_pos
extern void mdl_vtx_get_pos(Vec3 *);
#endif
#ifndef OWN_mdl_vtx_get_uv
extern void mdl_vtx_get_uv(float *, float *);
#endif
#ifndef OWN_mdl_vtx_set_pos
extern void mdl_vtx_set_pos(Vec3 *);
#endif
#ifndef OWN_mdl_vtx_set_uv
extern void mdl_vtx_set_uv(float *, float *);
#endif
#ifndef OWN_pl_held_item_release
extern void pl_held_item_release(Fighter *);
#endif
#ifndef OWN_pl_set_jump_to_opponent
extern void pl_set_jump_to_opponent(void *, float, float);
#endif
#ifndef OWN_pl_mode07_update
extern void pl_mode07_update(Fighter *);
#endif
#ifndef OWN_pl_mode10_enter
extern void pl_mode10_enter(Fighter *);
#endif
#ifndef OWN_pl_mode10_update
extern void pl_mode10_update(Fighter *);
#endif
#ifndef OWN_pl_mode15_update
extern void pl_mode15_update(Fighter *);
#endif
#ifndef OWN_obj_force_owner_state27
extern void obj_force_owner_state27(Fighter *, int);
#endif
#ifndef OWN_obj_set_owner_hit_record
extern void obj_set_owner_hit_record(Fighter *, int);
#endif
#ifndef OWN_pl_start_motion
extern void pl_start_motion(Fighter *, int, int);
#endif
#ifndef OWN_pl_start_motion_owner
extern void pl_start_motion_owner(Fighter *, int, int);
#endif
#ifndef OWN_pl_step_motion
extern signed char pl_step_motion(Fighter *);
#endif
#ifndef OWN_pl_step_motion_owner
extern void pl_step_motion_owner(Fighter *);
#endif
#ifndef OWN_pl_spawn_floor_impact
extern void pl_spawn_floor_impact(void *);
#endif
#ifndef OWN_pl_start_hit_freeze
extern void pl_start_hit_freeze(void *, int);
#endif
#ifndef OWN_pl_get_held_item_class
extern signed char pl_get_held_item_class(Fighter *);
#endif
#ifndef OWN_pl_can_release_held_item
extern signed char pl_can_release_held_item(Fighter *);
#endif
#ifndef OWN_pl_get_hit_count_of_opponent
extern char pl_get_hit_count_of_opponent(void *);
#endif
#ifndef OWN_obj_place_linked_ahead
extern void obj_place_linked_ahead(Fighter *, int, float);
#endif
#ifndef OWN_hit_find_interactable_contact
extern signed char hit_find_interactable_contact(Fighter *, int);
#endif
#ifndef OWN_hit_find_contact_direction
extern signed char hit_find_contact_direction(Fighter *);
#endif
#ifndef OWN_hit_probe_step_by_velocity
extern char hit_probe_step_by_velocity(void *, float, void *);
#endif
#ifndef OWN_hit_probe_step_max
extern signed char hit_probe_step_max(Fighter *, float, float *);
#endif
#ifndef OWN_pl_tick_hitstop
extern signed char pl_tick_hitstop(GameObject *);
#endif
#ifndef OWN_pl_angle_to_target_pos
extern int pl_angle_to_target_pos(void *);
#endif
#ifndef OWN_pl_try_start_move
extern int pl_try_start_move(Fighter *);
#endif
#ifndef OWN_pl_button_jump_pressed
extern int pl_button_jump_pressed(Fighter *);
#endif
#ifndef OWN_pl_landed
extern signed char pl_landed(Fighter *, float);
#endif
#ifndef OWN_pl_no_ground
extern int pl_no_ground(Fighter *);
#endif
#ifndef OWN_pl_should_walk
extern signed char pl_should_walk(Fighter *);
#endif
#ifndef OWN_pl_has_item_action
extern signed char pl_has_item_action(Fighter *);
#endif
#ifndef OWN_pl_check_evade_input
extern signed char pl_check_evade_input(Fighter *);
#endif
#ifndef OWN_pl_snap_to_climb_obj_kind1
extern int pl_snap_to_climb_obj_kind1(Fighter *, float);
#endif
#ifndef OWN_obj_set_record_char
extern void obj_set_record_char(GameObject *, int);
#endif
#ifndef OWN_obj_set_record
extern void obj_set_record(GameObject *, int);
#endif
#ifndef OWN_pl_check_dual_button_input
extern signed char pl_check_dual_button_input(Fighter *);
#endif
#ifndef OWN_pl_enter_state_27_28
extern void pl_enter_state_27_28(Fighter *, int);
#endif
#ifndef OWN_pl_detect_special_input
extern char pl_detect_special_input(void *, void *);
#endif
#ifndef OWN_pl_change_state
extern void pl_change_state(Fighter *, int, int);
#endif
#ifndef OWN_snd_stop_port
extern void snd_stop_port(int);
#endif
#ifndef OWN_bgm_set_volume
extern void bgm_set_volume(int, int);
#endif
#ifndef OWN_snd_play_hit_se
extern void snd_play_hit_se(char, int);
#endif
#ifndef OWN_snd_play_side_se
extern void snd_play_side_se(int, int);
#endif
#ifndef OWN_pl_play_side_se_at_frame
extern void pl_play_side_se_at_frame(Fighter *, int, int);
#endif
#ifndef OWN_snd_play_char_voice
extern void snd_play_char_voice(Fighter *, int);
#endif
#ifndef OWN_pl_play_voice_at_frame
extern void pl_play_voice_at_frame(Fighter *, int, int);
#endif
#ifndef OWN_snd_play_floor_impact_se
extern void snd_play_floor_impact_se(int, int);
#endif
#ifndef OWN_snd_play_floor_land_se
extern void snd_play_floor_land_se(int, int);
#endif
#ifndef OWN_snd_play_floor_step_se
extern void snd_play_floor_step_se(int, int);
#endif
#ifndef OWN_snd_play_stage_obj_se
extern void snd_play_stage_obj_se(int, int, int);
#endif
#ifndef OWN_snd_play_se_indexed
extern void snd_play_se_indexed(int);
#endif
#ifndef OWN_obj_set_mode_owner
extern void obj_set_mode_owner(GameObject *, int, int);
#endif
#ifndef OWN_obj_find_contact_player
extern int obj_find_contact_player(GameObject *);
#endif
#ifndef OWN_obj_find_hitting_player
extern GameObject *obj_find_hitting_player(GameObject *);
#endif
#ifndef OWN_obj_touched_by_slot
extern signed char obj_touched_by_slot(GameObject *, int);
#endif
#ifndef OWN_obj_can_interact
extern int obj_can_interact(GameObject *, int, int);
#endif
#ifndef OWN_fx_spawn_03
extern void fx_spawn_03(Vec3 *, signed char, int, float);
#endif
#ifndef OWN_fx_spawn_thrown_item_kind
extern void fx_spawn_thrown_item_kind(Vec3 *, int);
#endif
#ifndef OWN_fx_spawn_15
extern void fx_spawn_15(void *, int);
#endif
#ifndef OWN_dbg_print_at
extern void dbg_print_at(char *, float, float, int, float, float);
#endif
#ifndef OWN_thunk_math_mat_get_translate
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
#endif
#ifndef OWN_pl_get_part_by_type
extern Joint *pl_get_part_by_type(Fighter *, int, int);
#endif
#ifndef OWN_testmode_check_exit_combo
extern void testmode_check_exit_combo(void);
#endif
#ifndef OWN_cam_set_priority
extern void cam_set_priority(int, int);
#endif
#ifndef OWN_cam_request_mode
extern void cam_request_mode(int, int, int);
#endif
#ifndef OWN_cam_force_mode
extern void cam_force_mode(int, int, int);
#endif
#ifndef OWN_math_cos_angle16
extern float math_cos_angle16(int);
#endif
#ifndef OWN_math_sin_angle16
extern float math_sin_angle16(int);
#endif
#ifndef OWN_nlPushMatrix
extern void nlPushMatrix(int);
#endif
#ifndef OWN_memcpy
extern void *memcpy(void *, void *, unsigned int);
#endif

#endif
