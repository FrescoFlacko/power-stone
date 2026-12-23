/* @unit 0c0526a0-0c053680 -extra=a=400 -macsave=1 */

#define OWN_g_game_state
#define OWN_g_game_work
#define OWN_g_pad_buttons
#define OWN_g_player_win_records
#define OWN_g_players
#define OWN_g_stage_id
#include "game/globals.h"

typedef struct {
    int r, g, b;
} Rgb3;

typedef struct {
    signed char mode[4]; /* 0x00..0x03 */
    char pad04[0x0a - 0x04];
    short timer[4]; /* 0x0a..0x11 */
    char pad12[0x1f - 0x12];
    signed char f1f; /* 0x1f */
    signed char f20; /* 0x20 */
    signed char f21[1]; /* 0x21 */
    signed char f22; /* 0x22 */
    signed char f23; /* 0x23 */
    signed char f24; /* 0x24 */
    signed char stage_id; /* 0x25 */
    signed char f26; /* 0x26 */
    signed char f27[2]; /* 0x27..0x28 */
    signed char f29; /* 0x29 */
    signed char f2a; /* 0x2a */
    signed char f2b; /* 0x2b */
    char pad2c[0x42 - 0x2c];
    signed char f42; /* 0x42 */
    signed char f43; /* 0x43 */
    char pad44[1];
    unsigned char vs_mode; /* 0x45 */
    signed char f46; /* 0x46 */
    unsigned char f47; /* 0x47 */
    char pad48[0x4b - 0x48];
    signed char f4b; /* 0x4b */
    signed char f4c; /* 0x4c */
    char pad4d[3];
    int frame_counter; /* 0x50 */
    signed char f54; /* 0x54 */
    signed char f55; /* 0x55 */
    signed char f56; /* 0x56 */
    char pad57[0x166 - 0x57];
    signed char f166; /* 0x166 */
    signed char f167; /* 0x167 */
    short f168; /* 0x168 */
    signed char f16a; /* 0x16a */
    signed char f16b; /* 0x16b */
    signed char f16c[5]; /* 0x16c..0x170 */
    char pad171[1];
    signed char f172; /* 0x172 */
} GameStateView;

extern PadButtons g_pad_buttons[2];
extern GameStateView g_game_state;
extern GameWork g_game_work;
extern WinRecord g_player_win_records[2];
extern Fighter g_players[2];
extern ScreenFade g_screen_fade_rgb;
extern Rgb3 k_stage_fade_colors[16];
extern signed char g_stage_id;

extern void pl_refresh_climbing_fighters(void);
extern void game_update_fighters(void);
extern void item_director_tick(void);
extern void obj_tick_class(int);
extern void pl_build_model_matrix(Fighter *);
extern void obj_update_matrices_class(int);
extern void hit_world_step(void);
extern void pl_sway_update(Fighter *);
extern void obj_update_matrices_displaced(int);
extern void hit_attack_step(void);
extern void stage_update_object_culling(void);

extern void obj_system_init(void);
extern void pl_place_start_positions(void);
extern void fx_spawn_stage_corner_frame(int);
extern void ui_init_hud(void);
extern void ui_enable_hud(void);
extern void ui_disable_hud(void);
extern void ui_hud_show_wins(void);
extern void ui_hud_hide_wins(void);
extern void cmd_input_reset_all(void);
extern void ai_init_slots(void);
extern void item_director_init(void);
extern void fxslot_stop_dim(void);
extern void pl_boss_reset(Fighter *);
extern void bgm_stop_streams(void);
extern void res_switch_scene(int);
extern void res_load_match_sound_banks(char, char, char);
extern void pl_init_player_record(char);
extern void pl_deform_init_all(void);
extern void bgm_play_stage_theme(char);
extern void fxslot_setup_scene_lights(int, int);
extern void game_clamp_cpu_level_lower(void);
extern void game_init_cpu_level(void);
extern void game_clamp_cpu_level_raise(void);

extern void cam_reset_to_default(void);
extern void pl_change_state(Fighter *, int, int);
extern float math_rand_float(void);
extern void pl_timer_arm_forever(Fighter *);
extern void cam_request_mode_01(int);
extern int pl_angle_to_opponent(Fighter *);
extern void pl_timer_disable(Fighter *);
extern void ui_fade_start(int, int, int, int);
extern void cam_set_priority(int, int);
extern void cam_request_mode_04(int, signed char);
extern void game_update_power_form_bgm(void);
extern void snd_stop_port(int);
extern void cam_request_mode_02(int);
extern void snd_play_se_indexed(signed char);
extern void fx_spawn_banner_challenge(void);
extern void fx_spawn_banner_action(void);

static void game_frame_update_inner(void);

int game_poll_skip_button(void)
{
    int ret = 0;

    if (g_game_state.vs_mode) {
        switch (g_game_state.vs_mode) {
        case 0:
            break;
        case 1:
        case 2:
            if (((int)g_pad_buttons[(signed char)(g_game_state.vs_mode - 1)].press) & 0x604) {
                g_game_state.timer[0] = 1;
                ret = 1;
            }
            break;
        case 3:
            if ((((int)g_pad_buttons[0].press) || ((int)g_pad_buttons[1].press)) & 0x604) {
                g_game_state.timer[0] = 1;
                ret = 1;
            }
            break;
        }
    }
    return ret;
}

int game_poll_start_button(void)
{
    int ret = 0;

    if (g_game_state.vs_mode) {
        switch (g_game_state.vs_mode) {
        case 0:
            break;
        case 1:
        case 2:
            if (((int)g_pad_buttons[(signed char)(g_game_state.vs_mode - 1)].press) & 8) {
                g_game_state.timer[0] = 1;
                ret = 1;
            }
            break;
        case 3:
            if ((((int)g_pad_buttons[0].press) & 8) || (((int)g_pad_buttons[1].press) & 8)) {
                g_game_state.timer[0] = 1;
                ret = 1;
            }
            break;
        }
    }
    return ret;
}

int game_poll_start_button_pl(signed char pl)
{
    if (pl <= 1) {
        if (((int)g_pad_buttons[pl].press) & 8) {
            g_game_state.timer[0] = 1;
            return 1;
        }
    }
    return 0;
}

void game_frame_update(void)
{
    g_tab_game_mode_handlers[g_game_state.mode[0]]();
    if (g_game_state.mode[0] != 0) {
        game_frame_update_inner();
    }
}

static void game_frame_update_inner(void)
{
    GameObject *obj;

    g_game_state.f166 = 0;
    if (g_players[0].f7232) {
        g_game_state.f166 = 1;
    }
    if (g_players[1].f7232) {
        g_game_state.f166 |= 2;
    }
    if (g_game_state.f166) {
        g_game_state.f4c = 2;
        if (g_game_state.f168) {
            if (--g_game_state.f168 == 0) {
                pl_refresh_climbing_fighters();
            }
        } else {
            g_players[1].f7232 = 0;
            g_players[0].f7232 = 0;
            g_game_state.f166 = 0;
            g_game_state.f4c = 0;
        }
    }

    switch (g_game_state.f4c) {
    case 0:
        g_game_state.frame_counter++;
        game_update_fighters();
        item_director_tick();
        obj_tick_class(2);
        obj_tick_class(3);
        obj_tick_class(4);
        obj_tick_class(1);
        pl_build_model_matrix(&g_players[0]);
        pl_build_model_matrix(&g_players[1]);
        obj_update_matrices_class(2);
        obj_update_matrices_class(3);
        obj_update_matrices_class(4);
        obj_update_matrices_class(1);
        hit_world_step();
        pl_build_model_matrix(&g_players[0]);
        pl_build_model_matrix(&g_players[1]);
        pl_sway_update(&g_players[0]);
        pl_sway_update(&g_players[1]);
        obj_update_matrices_displaced(2);
        obj_update_matrices_displaced(3);
        obj_update_matrices_displaced(4);
        obj_update_matrices_displaced(1);
        if (g_game_state.mode[0] < 5) {
            hit_attack_step();
        }
        obj_tick_class(5);
        obj_tick_class(7);
        obj_update_matrices_class(5);
        obj_update_matrices_class(7);
        break;
    case 1:
        break;
    case 2:
        g_game_state.frame_counter++;
        game_update_fighters();
        for (obj = g_obj_class_head[3]; obj != 0; obj = obj->next) {
            if (obj->kind == 5) {
                obj->update(obj);
            }
        }
        obj_update_matrices_class(2);
        obj_update_matrices_class(3);
        obj_update_matrices_class(4);
        obj_update_matrices_class(1);
        pl_build_model_matrix(&g_players[0]);
        pl_build_model_matrix(&g_players[1]);
        hit_world_step();
        pl_build_model_matrix(&g_players[0]);
        pl_build_model_matrix(&g_players[1]);
        pl_sway_update(&g_players[0]);
        pl_sway_update(&g_players[1]);
        obj_update_matrices_displaced(2);
        obj_update_matrices_displaced(3);
        obj_update_matrices_displaced(4);
        obj_update_matrices_displaced(1);
        if (g_game_state.mode[0] < 5) {
            hit_attack_step();
        }
        break;
    }
    obj_tick_class(6);
    obj_update_matrices_class(6);
    if (!g_game_state.f172) {
        stage_update_object_culling();
    }
}

void game_reset_state_block(void)
{
    g_game_state.f168 = g_game_state.f4c = g_game_state.f166 = 0;
    g_screen_fade_rgb.rgb[0] = k_stage_fade_colors[g_game_state.stage_id].r;
    g_screen_fade_rgb.rgb[1] = k_stage_fade_colors[g_game_state.stage_id].g;
    g_screen_fade_rgb.rgb[2] = k_stage_fade_colors[g_game_state.stage_id].b;
    obj_system_init();
    pl_place_start_positions();
    fx_spawn_stage_corner_frame(0);
    fx_spawn_stage_corner_frame(1);
    ui_init_hud();
    ui_disable_hud();
    ui_hud_hide_wins();
    cmd_input_reset_all();
    ai_init_slots();
    item_director_init();
    fxslot_stop_dim();
    g_game_state.f16b = 0;
    if (g_players[0].chara == 10) {
        pl_boss_reset(&g_players[0]);
    }
    if (g_players[1].chara == 10) {
        pl_boss_reset(&g_players[1]);
    }
}

void game_reset_match_screen(void)
{
    int mode;

    obj_system_init();
    ui_init_hud();
    ui_disable_hud();
    ui_hud_hide_wins();
    g_screen_fade_rgb.rgb[0] = g_screen_fade_rgb.rgb[1] = g_screen_fade_rgb.rgb[2] = 0;
    if (!g_game_work.f23) {
        bgm_stop_streams();
    }
    switch (mode = g_game_state.vs_mode) {
    case 1:
    case 2:
        mode--;
        if (g_player_win_records[mode].level == 8) {
            g_game_state.stage_id = 10;
            g_players[1 - mode].chara = 10;
        }
        break;
    default:
        break;
    }
    res_switch_scene(7);
    res_load_match_sound_banks(g_game_state.stage_id, g_players[0].chara, g_players[1].chara);
    g_game_state.f56 = 0;
}

void game_flow_init_match(void)
{
    int i;
    int mode;

    for (i = 0; i < 2; i++) {
        pl_init_player_record(i);
        g_players[i].visible = 0;
    }
    pl_deform_init_all();
    if (!g_game_work.f23) {
        if (g_game_work.region == 1 && g_stage_id == 1 && !g_game_work.f30) {
            bgm_play_stage_theme(11);
        } else {
            bgm_play_stage_theme(g_game_state.stage_id);
        }
    }
    g_game_state.f29 = 0;
    switch (g_game_state.vs_mode) {
    case 1:
    case 2:
        g_game_state.f20 = g_game_work.f34 + 1;
        break;
    case 0:
    case 3:
    default:
        g_game_state.f20 = g_game_work.f35 + 1;
        break;
    }
    g_game_state.f1f = 0;
    g_game_state.f24 = 0;
    g_game_state.f27[0] = g_game_state.f27[1] = 0;
    g_game_state.f2b = 0;
    g_game_state.f4b = 0;
    g_game_state.f168 = g_game_state.f4c = g_game_state.f166 = 0;
    g_game_state.f21[0] = k_round_time_by_setting[g_game_work.f38];
    g_game_state.f22 = 60;
    g_game_state.f16a = 0;
    g_game_state.f16c[0] = g_game_state.f16c[1] = g_game_state.f16c[2] = g_game_state.f16c[3] =
        g_game_state.f16c[4] = 0;
    g_game_state.f54 = 0;
    for (i = 0; i < 2; i++) {
        g_player_win_records[i].wins = 0;
        g_player_win_records[i].result[0] = g_player_win_records[i].result[1] =
            g_player_win_records[i].result[2] = g_player_win_records[i].result[3] =
                g_player_win_records[i].result[4] = 0;
        g_player_win_records[i].time[1][0] = 0;
        g_player_win_records[i].time[1][1] = 0;
        g_player_win_records[i].time[1][2] = 0;
        g_player_win_records[i].max_combo = 0;
    }
    g_game_state.f47 = g_game_state.vs_mode;
    fxslot_setup_scene_lights(2, g_game_state.stage_id);
    if (g_game_work.f23) {
        g_player_win_records[0].level = 7;
        g_player_win_records[1].level = 7;
    }
    switch (mode = g_game_state.f47) {
    case 1:
    case 2:
        i = mode - 1;
        if (g_player_win_records[i].f4d) {
            game_clamp_cpu_level_lower();
        } else if (g_player_win_records[i].level == 0) {
            game_init_cpu_level();
        } else {
            game_clamp_cpu_level_raise();
        }
        break;
    case 0:
    case 3:
    default:
        break;
    }
    game_reset_state_block();
}

void game_mode0_init_battle(void)
{
    g_game_state.f43 = 0;
    cam_reset_to_default();
    fxslot_stop_dim();
    g_game_state.f29 = 0;
    g_game_state.f42 = 0;
    g_game_state.f27[0] = 0;
    g_game_state.f21[0] = k_round_time_by_setting[g_game_work.f38];
    g_game_state.f22 = 60;
    g_game_state.f4b = 0;
    g_game_state.f24 = 2;
    g_game_state.mode[0] = 3;
    g_game_state.mode[1] = g_game_state.mode[2] = g_game_state.mode[3] = 0;
}

void game_mode_handler_0(void)
{
    switch (g_game_state.mode[1]) {
    case 0:
        g_game_state.mode[1]++;
        game_reset_match_screen();
        game_flow_init_match();
    default:
        if (g_game_work.f23) {
            game_mode0_init_battle();
        } else {
            g_game_state.mode[0]++;
            g_game_state.mode[1] = g_game_state.mode[2] = g_game_state.mode[3] = 0;
        }
        break;
    }
}

void game_mode1_start_wait(void)
{
    switch (g_game_state.mode[2]) {
    case 0:
        g_game_state.mode[2]++;
        g_game_state.f42 = 0;
        g_game_state.f43 = 0;
        if (g_game_state.f47 == 1 || g_game_state.f47 == 2) {
            if (g_player_win_records[(g_game_state.f47 == 1) ? 0 : 1].level >= 8) {
                g_game_state.mode[1] = 2;
                g_game_state.mode[2] = 0;
                return;
            }
        }
        cam_reset_to_default();
        g_players[0].visible = 0;
        g_players[1].visible = 0;
        g_game_state.timer[1] = 65;
    case 1:
        g_players[0].visible = 0;
        g_players[1].visible = 0;
        if (--g_game_state.timer[1] < 0) {
            g_game_state.mode[1]++;
            g_game_state.mode[2] = 0;
        }
        break;
    }
}

void game_mode1_intro_poses(void)
{
    switch (g_game_state.mode[2]) {
    case 0:
        g_game_state.mode[2]++;
        g_game_state.timer[0] = 120;
        g_game_state.timer[3] = 0;
        g_players[0].rot.y -= 0x4000;
        ((Fighter *)g_players + 1)->rot.y += 0x4000;
        g_game_state.timer[2] = (unsigned int)(math_rand_float() * 255.0f) % 2;
        pl_change_state(&g_players[g_game_state.timer[3]], 22, g_game_state.timer[2]);
        pl_timer_arm_forever(&g_players[g_game_state.timer[3]]);
        cam_request_mode_01(k_intro_pose_cams[g_players[g_game_state.timer[3]].chara]
                                         [g_game_state.timer[3] * 2 + g_game_state.timer[2]]
                                         [(unsigned int)(math_rand_float() * 255.0f) % 4]);
        g_players[g_game_state.timer[3]].visible = 1;
        g_players[1 - g_game_state.timer[3]].visible = 0;
    case 1:
        g_players[g_game_state.timer[3]].visible = 1;
        g_players[1 - g_game_state.timer[3]].visible = 0;
        if (game_poll_start_button()) {
            g_game_state.mode[2] = 99;
            break;
        }
        if (--g_game_state.timer[0] < 0) {
            g_game_state.mode[2]++;
            g_game_state.timer[0] = 120;
            g_game_state.timer[3] = 1 - g_game_state.timer[3];
            if (g_players[0].chara == ((Fighter *)g_players + 1)->chara) {
                g_game_state.timer[2] = (g_game_state.timer[2] ? 0 : 1);
            } else {
                g_game_state.timer[2] = (unsigned int)(math_rand_float() * 255.0f) % 2;
            }
            pl_change_state(&g_players[g_game_state.timer[3]], 22, g_game_state.timer[2]);
            pl_timer_arm_forever(&g_players[g_game_state.timer[3]]);
            cam_request_mode_01(k_intro_pose_cams[g_players[g_game_state.timer[3]].chara]
                                             [g_game_state.timer[3] * 2 + g_game_state.timer[2]]
                                             [(unsigned int)(math_rand_float() * 255.0f) % 4]);
            g_players[g_game_state.timer[3]].visible = 1;
            g_players[1 - g_game_state.timer[3]].visible = 0;
        }
        break;
    case 2:
        g_players[g_game_state.timer[3]].visible = 1;
        g_players[1 - g_game_state.timer[3]].visible = 0;
        if (game_poll_start_button()) {
            g_game_state.mode[2] = 99;
            break;
        }
        if (--g_game_state.timer[0] < 0) {
            g_game_state.mode[2]++;
        }
        break;
    default:
        cam_reset_to_default();
        ((Fighter *)g_players)->visible = 1;
        ((Fighter *)g_players + 1)->visible = 1;
        pl_change_state(((Fighter *)g_players), 0, 0);
        pl_change_state(((Fighter *)g_players + 1), 0, 0);
        ((Fighter *)g_players)->pos.y -= 10.0f;
        ((Fighter *)g_players + 1)->pos.y -= 10.0f;
        ((Fighter *)g_players)->rot.y = pl_angle_to_opponent(((Fighter *)g_players));
        ((Fighter *)g_players + 1)->rot.y = pl_angle_to_opponent(((Fighter *)g_players + 1));
        pl_timer_disable(((Fighter *)g_players));
        pl_timer_disable(((Fighter *)g_players + 1));
        g_game_state.mode[1] = 99;
        g_game_state.mode[2] = (((signed char)g_players[0].visible), 0);
        break;
    }
}

void game_mode1_boss_intro(void)
{
    signed char p = (g_game_state.f47 == 1) ? 0 : 1;

    switch (g_game_state.mode[2]) {
    case 0:
        g_game_state.mode[2]++;
        g_game_state.timer[0] = 0;
        ui_fade_start(-1, 0, 0, 15);
        g_players[0].visible = 1;
        g_players[1].visible = 1;
        pl_change_state(&g_players[1 - p], 22, 0);
        pl_change_state(&g_players[p], 0, 0);
        g_players[p].pos.x = 800.0f;
        g_players[p].pos.z = 800.0f;
        g_players[p].pos.y = -5.0f;
        g_players[1 - p].pos.x = 0.0f;
        g_players[1 - p].pos.z = 0.0f;
        g_players[1 - p].pos.y = -5.0f;
        g_players[0].rot.y = pl_angle_to_opponent(&g_players[0]);
        g_players[1].rot.y = pl_angle_to_opponent(&g_players[1]);
        pl_timer_disable(&g_players[0]);
        pl_timer_disable(&g_players[1]);
        cam_set_priority(0, 64);
        cam_request_mode_04(6, 1 - p);
    case 1:
        if (++g_game_state.timer[0] >= 162) {
            g_game_state.mode[2]++;
        }
        break;
    default:
        g_players[0].visible = 1;
        g_players[1].visible = 1;
        g_players[0].pos.y -= 10.0f;
        g_players[1].pos.y -= 10.0f;
        g_game_state.mode[1] = 99;
        g_game_state.mode[2] = 0;
        break;
    }
}

void game_mode_handler_1(void)
{
    switch (g_game_state.mode[1]) {
    case 0:
        game_mode1_start_wait();
        break;
    case 1:
        game_mode1_intro_poses();
        break;
    case 2:
        game_mode1_boss_intro();
        break;
    default:
        g_game_state.mode[0]++;
        g_game_state.mode[1] = 0;
        g_game_state.mode[2] = 0;
        g_game_state.mode[3] = 0;
        break;
    }
}

void game_mode2_round_announce_start(void)
{
    int max_rounds;

    g_game_state.mode[1]++;
    g_game_state.mode[2] = 0;
    if (g_game_state.f1f) {
        game_reset_state_block();
        game_update_power_form_bgm();
    }
    ui_init_hud();
    ui_disable_hud();
    ui_hud_hide_wins();
    cmd_input_reset_all();
    ai_init_slots();
    g_game_state.f29 = 0;
    g_game_state.f42 = 0;
    g_game_state.f27[0] = 0;
    g_game_state.f21[0] = k_round_time_by_setting[g_game_work.f38];
    g_game_state.f22 = 60;
    g_game_state.f4b = 0;
    g_game_state.f24 = 1;
    g_game_state.f16c[0] = g_game_state.f16c[1] = g_game_state.f16c[2] = g_game_state.f16c[3] =
        g_game_state.f16c[4] = 0;
    snd_stop_port(2);
    snd_stop_port(3);
    snd_stop_port(1);
    switch (g_game_state.vs_mode) {
    case 1:
    case 2:
        if (g_player_win_records[(unsigned char)(g_game_state.vs_mode - 1)].level >= 8) {
            g_game_state.f20 = 1;
            max_rounds = k_max_rounds_by_setting[0];
        } else {
            g_game_state.f20 = g_game_work.f34 + 1;
            max_rounds = k_max_rounds_by_setting[g_game_work.f34];
            cam_request_mode_02((unsigned int)(math_rand_float() * 255.0f) % 8);
        }
        break;
    case 0:
    case 3:
    default:
        g_game_state.f20 = g_game_work.f35 + 1;
        max_rounds = k_max_rounds_by_setting[g_game_work.f35];
        cam_request_mode_02((unsigned int)(math_rand_float() * 255.0f) % 8);
        break;
    }
    {
        signed char se = g_game_state.f1f;
        if (se == max_rounds) {
            se = 6;
        }
        snd_play_se_indexed(se);
    }
    g_game_state.timer[0] = 150;
    fx_spawn_banner_challenge();
}

void game_mode2_round_announce_countdown(void)
{
    if (--g_game_state.timer[0] == 0) {
        g_game_state.mode[1]++;
        g_game_state.f24 = 2;
        g_players[0].f720c = 120;
        g_players[1].f720c = 120;
        ui_enable_hud();
        ui_hud_show_wins();
        snd_play_se_indexed(8);
        g_screen_fade_rgb.mode = 1;
        g_screen_fade_rgb.count = 6;
    }
    if (g_game_state.timer[0] == 60) {
        snd_play_se_indexed(7);
    }
    if (g_game_state.timer[0] == 60) {
        fx_spawn_banner_action();
    }
}

void game_mode_handler_2(void)
{
    switch (g_game_state.mode[1]) {
    case 0:
        game_mode2_round_announce_start();
        break;
    case 1:
        game_mode2_round_announce_countdown();
        break;
    default:
        g_game_state.mode[0]++;
        g_game_state.mode[1] = 0;
        g_game_state.mode[2] = 0;
        g_game_state.mode[3] = 0;
        break;
    }
}
