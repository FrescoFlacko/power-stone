/* @unit 0c0526a0-0c053680 -extra=a=400 -macsave=1 */
/* The frame of a match and its phases 0 to 2: set-up, intro and the call of the round. */

#define OWN_g_game_state
#define OWN_g_game_work
#define OWN_g_pad_buttons
#define OWN_g_player_win_records
#define OWN_g_players
#define OWN_g_stage_id
#include "game/globals.h"
#include "../include/ps1_constants.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    int r, g, b;
} Rgb3;

typedef struct {
    signed char mode[4]; /* 0x00..0x03 */
    char pad04[0x0a - 0x04];
    short timer[4]; /* 0x0a..0x11 */
    char pad12[0x1f - 0x12];
    signed char round; /* 0x1f */
    signed char rounds; /* 0x20 */
    signed char clock[1]; /* 0x21 */
    signed char clock_frames; /* 0x22 */
    signed char winner; /* 0x23 */
    signed char move_ok; /* 0x24 */
    signed char stage; /* 0x25 */
    signed char area; /* 0x26 */
    signed char round_result[2]; /* 0x27..0x28 */
    signed char f29; /* 0x29 */
    signed char f2a; /* 0x2a */
    signed char f2b; /* 0x2b */
    char pad2c[0x42 - 0x2c];
    signed char join_locked; /* 0x42 */
    signed char join_locked_b; /* 0x43 */
    char pad44[1];
    unsigned char vs_mode; /* 0x45 */
    signed char prev_vs_mode; /* 0x46 */
    unsigned char vs_kind; /* 0x47 */
    char pad48[0x4b - 0x48];
    signed char first_hit_side; /* 0x4b */
    signed char world_mode; /* 0x4c */
    char pad4d[3];
    int frame; /* 0x50 */
    signed char f54; /* 0x54 */
    signed char ending; /* 0x55 */
    signed char eyecatch_on; /* 0x56 */
    char pad57[0x166 - 0x57];
    signed char freeze_mask; /* 0x166 */
    signed char f167; /* 0x167 */
    short freeze_timer; /* 0x168 */
    signed char power_bgm_on; /* 0x16a */
    signed char burst_count; /* 0x16b */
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

/* Tests the confirm buttons of the playing side(s) */
int game_poll_skip_button(void)
{
    int ret = 0;

    if (g_game_state.vs_mode) {
        switch (g_game_state.vs_mode) {
        case 0:
            break;
        case SLOT_MASK_P1:
        case SLOT_MASK_P2:
            if (((int)g_pad_buttons[(signed char)(g_game_state.vs_mode - 1)].press) &
                (BTN_XY | BTN_A)) {
                g_game_state.timer[0] = 1;
                ret = 1;
            }
            break;
        case SLOT_MASK_BOTH:
            if ((((int)g_pad_buttons[0].press) || ((int)g_pad_buttons[1].press)) &
                (BTN_XY | BTN_A)) {
                g_game_state.timer[0] = 1;
                ret = 1;
            }
            break;
        }
    }
    return ret;
}

/* Tests Start on the pad of whoever plays and shortens the running timer to one frame. */
int game_poll_start_button(void)
{
    int ret = 0;

    if (g_game_state.vs_mode) {
        switch (g_game_state.vs_mode) {
        case 0:
            break;
        case SLOT_MASK_P1:
        case SLOT_MASK_P2:
            if (((int)g_pad_buttons[(signed char)(g_game_state.vs_mode - 1)].press) & BTN_START) {
                g_game_state.timer[0] = 1;
                ret = 1;
            }
            break;
        case SLOT_MASK_BOTH:
            if ((((int)g_pad_buttons[0].press) & BTN_START) ||
                (((int)g_pad_buttons[1].press) & BTN_START)) {
                g_game_state.timer[0] = 1;
                ret = 1;
            }
            break;
        }
    }
    return ret;
}

/* The same for one given pad. */
int game_poll_start_button_pl(signed char slot)
{
    if (slot <= 1) {
        if (((int)g_pad_buttons[slot].press) & BTN_START) {
            g_game_state.timer[0] = 1;
            return 1;
        }
    }
    return 0;
}

/* One frame of a match: the handler of the current phase, then the world. */
void game_frame_update(void)
{
    g_tab_game_mode_handlers[g_game_state.mode[0]]();
    if (g_game_state.mode[0] != MATCH_SETUP) {
        game_frame_update_inner();
    }
}

/* Updates the world: fighters, items and objects, matrices, body contacts, then attacks.
   While a fighter has world_freeze set, only the fighters and shots of kind 5 move, until freeze_timer runs out. */
static void game_frame_update_inner(void)
{
    GameObject *obj;

    g_game_state.freeze_mask = 0;
    if (g_players[0].world_freeze) {
        g_game_state.freeze_mask = 1;
    }
    if (g_players[1].world_freeze) {
        g_game_state.freeze_mask |= 2;
    }
    if (g_game_state.freeze_mask) {
        g_game_state.world_mode = WORLD_FIGHTERS_ONLY;
        if (g_game_state.freeze_timer) {
            if (--g_game_state.freeze_timer == 0) {
                pl_refresh_climbing_fighters();
            }
        } else {
            g_players[1].world_freeze = 0;
            g_players[0].world_freeze = 0;
            g_game_state.freeze_mask = 0;
            g_game_state.world_mode = WORLD_RUNS;
        }
    }

    switch (g_game_state.world_mode) {
    case WORLD_RUNS:
        g_game_state.frame++;
        game_update_fighters();
        item_director_tick();
        obj_tick_class(OBJ_CLASS_STAGE);
        obj_tick_class(OBJ_CLASS_SHOT);
        obj_tick_class(OBJ_CLASS_GIMMICK);
        obj_tick_class(OBJ_CLASS_FIGHTER_FX);
        pl_build_model_matrix(&g_players[0]);
        pl_build_model_matrix(&g_players[1]);
        obj_update_matrices_class(OBJ_CLASS_STAGE);
        obj_update_matrices_class(OBJ_CLASS_SHOT);
        obj_update_matrices_class(OBJ_CLASS_GIMMICK);
        obj_update_matrices_class(OBJ_CLASS_FIGHTER_FX);
        hit_world_step();
        pl_build_model_matrix(&g_players[0]);
        pl_build_model_matrix(&g_players[1]);
        pl_sway_update(&g_players[0]);
        pl_sway_update(&g_players[1]);
        obj_update_matrices_displaced(OBJ_CLASS_STAGE);
        obj_update_matrices_displaced(OBJ_CLASS_SHOT);
        obj_update_matrices_displaced(OBJ_CLASS_GIMMICK);
        obj_update_matrices_displaced(OBJ_CLASS_FIGHTER_FX);
        if (g_game_state.mode[0] < MATCH_ROUND_RESULT) {
            hit_attack_step();
        }
        obj_tick_class(OBJ_CLASS_FX);
        obj_tick_class(OBJ_CLASS_FX_LATE);
        obj_update_matrices_class(OBJ_CLASS_FX);
        obj_update_matrices_class(OBJ_CLASS_FX_LATE);
        break;
    case WORLD_STOPS:
        break;
    case WORLD_FIGHTERS_ONLY:
        g_game_state.frame++;
        game_update_fighters();
        for (obj = g_obj_class_head[OBJ_CLASS_SHOT]; obj != 0; obj = obj->next) {
            if (obj->kind == 5) {
                obj->update(obj);
            }
        }
        obj_update_matrices_class(OBJ_CLASS_STAGE);
        obj_update_matrices_class(OBJ_CLASS_SHOT);
        obj_update_matrices_class(OBJ_CLASS_GIMMICK);
        obj_update_matrices_class(OBJ_CLASS_FIGHTER_FX);
        pl_build_model_matrix(&g_players[0]);
        pl_build_model_matrix(&g_players[1]);
        hit_world_step();
        pl_build_model_matrix(&g_players[0]);
        pl_build_model_matrix(&g_players[1]);
        pl_sway_update(&g_players[0]);
        pl_sway_update(&g_players[1]);
        obj_update_matrices_displaced(OBJ_CLASS_STAGE);
        obj_update_matrices_displaced(OBJ_CLASS_SHOT);
        obj_update_matrices_displaced(OBJ_CLASS_GIMMICK);
        obj_update_matrices_displaced(OBJ_CLASS_FIGHTER_FX);
        if (g_game_state.mode[0] < MATCH_ROUND_RESULT) {
            hit_attack_step();
        }
        break;
    }
    obj_tick_class(OBJ_CLASS_DELAYED);
    obj_update_matrices_class(OBJ_CLASS_DELAYED);
    if (!g_game_state.f172) {
        stage_update_object_culling();
    }
}

/* Puts the world back for a new round: objects, start positions, shadows, HUD, input history, AI and items. The
   last boss gets its own reset. */
void game_reset_state_block(void)
{
    g_game_state.freeze_timer = g_game_state.world_mode = g_game_state.freeze_mask = 0;
    g_screen_fade_rgb.rgb[0] = k_stage_fade_colors[g_game_state.stage].r;
    g_screen_fade_rgb.rgb[1] = k_stage_fade_colors[g_game_state.stage].g;
    g_screen_fade_rgb.rgb[2] = k_stage_fade_colors[g_game_state.stage].b;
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
    g_game_state.burst_count = 0;
    if (g_players[0].chara == CHARA_VALGAS_BOSS) {
        pl_boss_reset(&g_players[0]);
    }
    if (g_players[1].chara == CHARA_VALGAS_BOSS) {
        pl_boss_reset(&g_players[1]);
    }
}

/* Prepares the screen for a match and loads its sounds. On the ninth match of a single player (level 8) the stage
   and the opponent become those of the last boss. */
void game_reset_match_screen(void)
{
    int mode;

    obj_system_init();
    ui_init_hud();
    ui_disable_hud();
    ui_hud_hide_wins();
    g_screen_fade_rgb.rgb[0] = g_screen_fade_rgb.rgb[1] = g_screen_fade_rgb.rgb[2] = 0;
    if (!g_game_work.attract_active) {
        bgm_stop_streams();
    }
    switch (mode = g_game_state.vs_mode) {
    case SLOT_MASK_P1:
    case SLOT_MASK_P2:
        mode--;
        if (g_player_win_records[mode].level == 8) {
            g_game_state.stage = STAGE_LAST_BOSS;
            g_players[1 - mode].chara = CHARA_VALGAS_BOSS;
        }
        break;
    default:
        break;
    }
    res_switch_scene(RES_SCENE_MATCH);
    res_load_match_sound_banks(g_game_state.stage, g_players[0].chara, g_players[1].chara);
    g_game_state.eyecatch_on = 0;
}

/* Sets up a match. It loads both fighters, starts the music (region 1 has its own piece for stage 1), takes the
   number of rounds from the option for one or for two players, and clears the round results, times and combos. For
   a single player it then sets the CPU level: from the options in the first match, raised after a win, lowered
   after a continue. */
void game_flow_init_match(void)
{
    int i;
    int mode;

    for (i = 0; i < 2; i++) {
        pl_init_player_record(i);
        g_players[i].visible = 0;
    }
    pl_deform_init_all();
    if (!g_game_work.attract_active) {
        if (g_game_work.region == 1 && g_stage_id == 1 && !g_game_work.f30) {
            bgm_play_stage_theme(11);
        } else {
            bgm_play_stage_theme(g_game_state.stage);
        }
    }
    g_game_state.f29 = 0;
    switch (g_game_state.vs_mode) {
    case SLOT_MASK_P1:
    case SLOT_MASK_P2:
        g_game_state.rounds = g_game_work.rounds_1p + 1;
        break;
    case 0:
    case SLOT_MASK_BOTH:
    default:
        g_game_state.rounds = g_game_work.rounds_vs + 1;
        break;
    }
    g_game_state.round = 0;
    g_game_state.move_ok = 0;
    g_game_state.round_result[0] = g_game_state.round_result[1] = 0;
    g_game_state.f2b = 0;
    g_game_state.first_hit_side = 0;
    g_game_state.freeze_timer = g_game_state.world_mode = g_game_state.freeze_mask = 0;
    g_game_state.clock[0] = k_round_time_by_setting[g_game_work.round_time];
    g_game_state.clock_frames = 60;
    g_game_state.power_bgm_on = 0;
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
    g_game_state.vs_kind = g_game_state.vs_mode;
    fxslot_setup_scene_lights(2, g_game_state.stage);
    if (g_game_work.attract_active) {
        g_player_win_records[0].level = 7;
        g_player_win_records[1].level = 7;
    }
    switch (mode = g_game_state.vs_kind) {
    case SLOT_MASK_P1:
    case SLOT_MASK_P2:
        i = mode - 1;
        if (g_player_win_records[i].rejoined) {
            game_clamp_cpu_level_lower();
        } else if (g_player_win_records[i].level == 0) {
            game_init_cpu_level();
        } else {
            game_clamp_cpu_level_raise();
        }
        break;
    case 0:
    case SLOT_MASK_BOTH:
    default:
        break;
    }
    game_reset_state_block();
}

/* Battle mode 0: sets up fighters, stage and camera for a battle */
void game_mode0_init_battle(void)
{
    g_game_state.join_locked_b = 0;
    cam_reset_to_default();
    fxslot_stop_dim();
    g_game_state.f29 = 0;
    g_game_state.join_locked = 0;
    g_game_state.round_result[0] = 0;
    g_game_state.clock[0] = k_round_time_by_setting[g_game_work.round_time];
    g_game_state.clock_frames = 60;
    g_game_state.first_hit_side = 0;
    g_game_state.move_ok = 2;
    g_game_state.mode[0] = MATCH_FIGHT;
    g_game_state.mode[1] = g_game_state.mode[2] = g_game_state.mode[3] = 0;
}

/* Match phase 0, set-up. The first frame loads, the second one starts the intro, or the battle at once in the
   attract mode. */
void game_mode_handler_0(void)
{
    switch (g_game_state.mode[1]) {
    case 0:
        g_game_state.mode[1]++;
        game_reset_match_screen();
        game_flow_init_match();
    default:
        if (g_game_work.attract_active) {
            game_mode0_init_battle();
        } else {
            g_game_state.mode[0]++;
            g_game_state.mode[1] = g_game_state.mode[2] = g_game_state.mode[3] = 0;
        }
        break;
    }
}

/* Battle mode 1: waits before the fighter intro */
void game_mode1_start_wait(void)
{
    switch (g_game_state.mode[2]) {
    case 0:
        g_game_state.mode[2]++;
        g_game_state.join_locked = 0;
        g_game_state.join_locked_b = 0;
        if (g_game_state.vs_kind == SLOT_MASK_P1 || g_game_state.vs_kind == SLOT_MASK_P2) {
            if (g_player_win_records[(g_game_state.vs_kind == SLOT_MASK_P1) ? 0 : 1].level >= 8) {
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

/* Battle mode 1: plays the fighter intro poses */
void game_mode1_intro_poses(void)
{
    switch (g_game_state.mode[2]) {
    case 0:
        g_game_state.mode[2]++;
        g_game_state.timer[0] = 120;
        g_game_state.timer[3] = 0;
        g_players[0].rot.y -= ANGLE_90;
        ((Fighter *)g_players + 1)->rot.y += ANGLE_90;
        g_game_state.timer[2] = (unsigned int)(math_rand_float() * RAND_SPAN) % 2;
        pl_change_state(&g_players[g_game_state.timer[3]], PL_STATE_ENTRANCE,
                        g_game_state.timer[2]);
        pl_timer_arm_forever(&g_players[g_game_state.timer[3]]);
        cam_request_mode_01(k_intro_pose_cams[g_players[g_game_state.timer[3]].chara]
                                             [g_game_state.timer[3] * 2 + g_game_state.timer[2]]
                                             [(unsigned int)(math_rand_float() * RAND_SPAN) % 4]);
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
                g_game_state.timer[2] = (unsigned int)(math_rand_float() * RAND_SPAN) % 2;
            }
            pl_change_state(&g_players[g_game_state.timer[3]], PL_STATE_ENTRANCE,
                            g_game_state.timer[2]);
            pl_timer_arm_forever(&g_players[g_game_state.timer[3]]);
            cam_request_mode_01(
                k_intro_pose_cams[g_players[g_game_state.timer[3]].chara]
                                 [g_game_state.timer[3] * 2 + g_game_state.timer[2]]
                                 [(unsigned int)(math_rand_float() * RAND_SPAN) % 4]);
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
        pl_change_state(((Fighter *)g_players), PL_STATE_IDLE, 0);
        pl_change_state(((Fighter *)g_players + 1), PL_STATE_IDLE, 0);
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

/* Battle mode 1: plays the boss intro */
void game_mode1_boss_intro(void)
{
    signed char human = (g_game_state.vs_kind == SLOT_MASK_P1) ? 0 : 1;

    switch (g_game_state.mode[2]) {
    case 0:
        g_game_state.mode[2]++;
        g_game_state.timer[0] = 0;
        ui_fade_start(-1, 0, 0, 15);
        g_players[0].visible = 1;
        g_players[1].visible = 1;
        pl_change_state(&g_players[1 - human], PL_STATE_ENTRANCE, 0);
        pl_change_state(&g_players[human], PL_STATE_IDLE, 0);
        g_players[human].pos.x = 800.0f;
        g_players[human].pos.z = 800.0f;
        g_players[human].pos.y = -5.0f;
        g_players[1 - human].pos.x = 0.0f;
        g_players[1 - human].pos.z = 0.0f;
        g_players[1 - human].pos.y = -5.0f;
        g_players[0].rot.y = pl_angle_to_opponent(&g_players[0]);
        g_players[1].rot.y = pl_angle_to_opponent(&g_players[1]);
        pl_timer_disable(&g_players[0]);
        pl_timer_disable(&g_players[1]);
        cam_set_priority(0, 64);
        cam_request_mode_04(6, 1 - human);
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

/* Match phase 1, intro: wait, entrance poses, or the entrance of the boss. */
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

/* Battle mode 2: starts the round announcement */
void game_mode2_round_announce_start(void)
{
    int max_rounds;

    g_game_state.mode[1]++;
    g_game_state.mode[2] = 0;
    if (g_game_state.round) {
        game_reset_state_block();
        game_update_power_form_bgm();
    }
    ui_init_hud();
    ui_disable_hud();
    ui_hud_hide_wins();
    cmd_input_reset_all();
    ai_init_slots();
    g_game_state.f29 = 0;
    g_game_state.join_locked = 0;
    g_game_state.round_result[0] = 0;
    g_game_state.clock[0] = k_round_time_by_setting[g_game_work.round_time];
    g_game_state.clock_frames = 60;
    g_game_state.first_hit_side = 0;
    g_game_state.move_ok = 1;
    g_game_state.f16c[0] = g_game_state.f16c[1] = g_game_state.f16c[2] = g_game_state.f16c[3] =
        g_game_state.f16c[4] = 0;
    snd_stop_port(2);
    snd_stop_port(3);
    snd_stop_port(1);
    switch (g_game_state.vs_mode) {
    case SLOT_MASK_P1:
    case SLOT_MASK_P2:
        if (g_player_win_records[(unsigned char)(g_game_state.vs_mode - 1)].level >= 8) {
            g_game_state.rounds = 1;
            max_rounds = k_max_rounds_by_setting[0];
        } else {
            g_game_state.rounds = g_game_work.rounds_1p + 1;
            max_rounds = k_max_rounds_by_setting[g_game_work.rounds_1p];
            cam_request_mode_02((unsigned int)(math_rand_float() * RAND_SPAN) % 8);
        }
        break;
    case 0:
    case SLOT_MASK_BOTH:
    default:
        g_game_state.rounds = g_game_work.rounds_vs + 1;
        max_rounds = k_max_rounds_by_setting[g_game_work.rounds_vs];
        cam_request_mode_02((unsigned int)(math_rand_float() * RAND_SPAN) % 8);
        break;
    }
    {
        signed char sound = g_game_state.round;
        if (sound == max_rounds) {
            sound = 6;
        }
        snd_play_se_indexed(sound);
    }
    g_game_state.timer[0] = 150;
    fx_spawn_banner_challenge();
}

/* Battle mode 2: counts down to the fight call */
void game_mode2_round_announce_countdown(void)
{
    if (--g_game_state.timer[0] == 0) {
        g_game_state.mode[1]++;
        g_game_state.move_ok = 2;
        g_players[0].throw_protect_timer = 120;
        g_players[1].throw_protect_timer = 120;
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

/* Match phase 2: "round" and "fight". */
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
