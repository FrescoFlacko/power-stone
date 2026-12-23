/* @unit 0c0a41a0-0c0a71c4 -extra=a=400 -macsave=1 */
#include "game/game.h"

typedef struct {
    int f0, f4, f8;
    char pc[36 - 12];
} Pad;
typedef struct {
    char p0[73];
    signed char f73;
    char p74[2];
    signed char f76, f77, f78;
    char p79[85 - 79];
    signed char cur[2];
    char p87[90 - 87];
    signed char step[4];
    signed char f94[2];
    short tm[2];
    signed char pos[20];
} Rec;
typedef struct {
    char p0;
    signed char f1;
} SaveOpts;
typedef struct {
    Vec3 a, b;
} VecPair;
typedef struct {
    unsigned int held;
    char p4[32];
} PadHeld;
typedef struct {
    int r, g, b;
} Rgb;
extern Fighter g_players[2];
extern Rec g_player_win_records[2];
extern Pad g_pad_buttons[2];
extern GameState g_game_state;
extern GameWork g_game_work;
extern Rgb g_screen_fade_rgb;
extern Rgb k_csel_fade_colors[];
extern float g_csel_cam_eye_x;
extern float g_csel_cam_eye_y;
extern float g_csel_cam_eye_z;
extern float g_csel_cam_target_x;
extern float g_csel_cam_target_y;
extern float g_csel_cam_target_z;
extern void game_reset_objects(void);
extern void bgm_stop_streams(void);
extern void eyecatch_finish(void);
extern void res_switch_scene(int id);
extern void res_load_select_sound_banks(void);
extern void bgm_play_demo_00(void);
extern void fxslot_setup_scene_lights(int a, int b);
extern void cam_set_priority(int a, int b);
extern int cam_request_mode_with_args(char, unsigned char, Vec3 *, Vec3 *);
extern void menu_ui_spawn_01(void);
extern void menu_ui_spawn_02(void);
extern void menu_ui_spawn_03(void);
extern void menu_ui_spawn_04(void);
extern void menu_ui_spawn_05(void);
extern void menu_ui_spawn_06(void);
extern void ui_fade_start(int a, int b, int c, int d);
extern void fx_spawn_bgm_volume_fader(int a, int b, int c, int d);
extern signed char k_cpu_opponent_orders[12][9];
typedef struct Task Task;
struct Task {
    char p0[3];
    signed char side;
    char p4[4];
    signed char f8, f9;
    char p10[6];
    void (*func)(void);
    char p20[4];
    Task *next;
};
extern signed char g_csel_valgas_unlocked;
extern char g_ui_task_list_head[];
extern signed char k_csel_slot_chars[], k_csel_char_slots[];
extern char k_fmt_csel_timer_2d[], g_dbg_text_buf[];
extern int sprintf(char *buf, const char *fmt, ...);
extern float math_rand_float(void);
extern void ui_draw_text_stub(char *s, float x, float y, int n, float w, float h);
extern void snd_play_side_se(signed char side, int id);
extern void snd_play_announcer(char, char);
extern void bgm_stop_all(void);
extern void bgm_play_player_select(void);
extern void cam_force_mode_23(int n);
extern void eyecatch_reset(void);
extern void game_clear_step_counters(void);
extern void menu_ui_task_16(void);
extern void menu_ui_spawn_08(void);
void menu_ui_spawn_09(signed char id);
extern void menu_ui_spawn_11(void);
extern void menu_ui_spawn_12(void);
extern void menu_ui_spawn_13(signed char);
extern void menu_ui_spawn_14(signed char);
extern void menu_ui_spawn_15(void);
extern void menu_ui_spawn_17(void);
extern void menu_ui_spawn_18(void);
extern void menu_ui_spawn_19(void);
extern void menu_ui_spawn_20(void);
extern void menu_ui_spawn_22(void);
extern SaveOpts g_save_options;
extern signed char k_csel_announce_names[];
extern signed char k_ssel_stage_slots[];
extern signed char k_ssel_slot_stages[];
extern Vec3 k_ui_task_scale_one;
extern void item_clear_state(void);
extern void game_clear_unread_work_block(void);
extern void obj_system_init(void);
extern GameObject *obj_create(int a, int b, int c, int d);
extern void bgm_play_stage_select(void);
extern void bgm_play_vs(void);
extern void snd_stop_port(int n);
extern void cam_reset_shake(int a, int b, int c, int d);
void menu_ui_task_08(GameObject *o);
extern void menu_ui_spawn_23(GameObject *);
extern void menu_stage_select_spawn_marker(GameObject *);
extern void menu_ui_spawn_24(void);
extern void menu_ui_spawn_25(signed char, signed char, signed char);
extern void menu_ui_spawn_26(GameObject *);
extern void menu_ui_spawn_28(void);
extern void menu_ui_spawn_30(GameObject *);
extern void menu_ui_spawn_31(void);
extern void menu_ui_spawn_32(char);
extern void menu_ui_spawn_33(void);
extern void menu_ui_spawn_35(char);
extern void menu_ui_spawn_36(signed char n);
extern void menu_ui_spawn_38(void);
void menu_player_select_slot_update(Fighter *o);

extern ResModel g_res_csel_open;
extern char g_res_csel_ksel[];
extern Vec3 k_menu_ui_spawn_00_pos;
extern Vec3 k_menu_ui_spawn_00_rot;
extern Vec3 k_menu_ui_spawn_00_scale;
extern Vec3 k_menu_ui_spawn_01_scale;
extern Vec3 k_menu_ui_spawn_02_scale;
extern Vec3 k_menu_ui_spawn_03_scale;
extern Vec3 k_menu_ui_spawn_04_scale;
extern Vec3 k_menu_ui_spawn_05_scale;
extern VecPair k_csel_model2_vecs;
extern short k_ssel_marker_times[];
extern unsigned char g_select_player_mode;
extern PadHeld g_pad_held_by_player[2];
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model_with_pose(ObjPart *, void *, int);
void menu_ui_task_01(GameObject *o);
void menu_ui_task_02(GameObject *o);
void menu_ui_task_03(GameObject *o);
void menu_ui_task_04(GameObject *o);
void menu_ui_task_05(GameObject *o);
void menu_ui_task_09(GameObject *o);
void menu_ui_spawn_10(GameObject *owner);
extern void menu_ui_task_10(GameObject *o);

signed char menu_pad_any_button(signed char n)
{
    return ((g_pad_buttons[n].f8 & 4) || (g_pad_buttons[n].f8 & 2) ||
            (g_pad_buttons[n].f8 & 0x400) || (g_pad_buttons[n].f8 & 0x200))
               ? 1
               : 0;
}

void menu_scene1_update(void)
{
    switch (g_game_work.step[1]) {
    case 0:
        g_game_work.step[1]++;
        g_game_work.step[2] = 0;
        game_reset_objects();
        bgm_stop_streams();
        {
            Rgb *q = &g_screen_fade_rgb;
            q->r = q->g = q->b = 0;
        }
        eyecatch_finish();
        res_switch_scene(4);
        res_load_select_sound_banks();
        bgm_play_demo_00();
        fxslot_setup_scene_lights(1, 0);
        g_csel_cam_eye_x = 0.0f;
        g_csel_cam_eye_y = 110.0f;
        g_csel_cam_eye_z = 0.0f;
        g_csel_cam_target_x = 0.0f;
        g_csel_cam_target_y = 110.0f;
        g_csel_cam_target_z = 0.0f;
        cam_set_priority(0, 64);
        cam_request_mode_with_args(23, 64, (Vec3 *)&g_csel_cam_eye_x, (Vec3 *)&g_csel_cam_target_x);
        {
            Rgb *q = &g_screen_fade_rgb;
            q->r = q->g = q->b = 0;
        }
    case 1:
        g_game_work.step[1]++;
        g_game_state.timer[0] = 180;
        menu_ui_spawn_01();
        menu_ui_spawn_02();
        menu_ui_spawn_03();
        menu_ui_spawn_04();
        menu_ui_spawn_05();
        menu_ui_spawn_06();
        break;
    case 2:
        switch (g_game_state.vs_mode) {
        case 1:
            if (g_pad_buttons[0].f8 & 8) {
                g_game_state.timer[0] = 0;
            }
            break;
        case 2:
            if (g_pad_buttons[1].f8 & 8) {
                g_game_state.timer[0] = 0;
            }
            break;
        case 3:
            if (g_pad_buttons[0].f8 & 8) {
                g_game_state.timer[0] = 0;
            }
            if (g_pad_buttons[1].f8 & 8) {
                g_game_state.timer[0] = 0;
            }
            break;
        }
        if (--g_game_state.timer[0] <= 0) {
            g_game_work.step[1]++;
        }
        if (g_game_state.timer[0] == 16) {
            ui_fade_start(-1, 0, 1, 15);
            fx_spawn_bgm_volume_fader(0, 0, 15, 0);
        }
        break;
    default:
        g_game_work.step[0] = 2;
        g_game_work.step[1] = g_game_work.step[2] = g_game_work.step[3] = 0;
        break;
    }
}

void menu_set_next_cpu_opponent(signed char n)
{
    g_game_state.area = g_game_state.stage =
        k_cpu_opponent_orders[g_player_win_records[n].cur[0]][g_player_win_records[n].cur[1]];
    g_players[1 - n].chara = g_game_state.stage;
    g_players[1 - n].pad_no = 1;
    if (g_players[n].chara == g_players[1 - n].chara) {
        if (g_players[n].pad_no == g_players[1 - n].pad_no) {
            g_players[1 - n].pad_no = g_players[1 - n].pad_no == 1 ? 2 : 1;
        }
    }
}

void menu_player_select_init(void)
{
    g_game_work.step[2] = g_game_work.step[3] = 0;
    g_player_win_records[0].step[0] = 0;
    g_player_win_records[1].step[0] = 0;
    g_player_win_records[0].f78 = 0;
    g_player_win_records[1].f78 = 0;
    g_players[0].visible = g_players[1].visible = 0;
    if (g_game_work.f13c) {
        g_game_state.f48 = 0;
        g_game_state.vs_mode = 3;
    }
    g_screen_fade_rgb.r = k_csel_fade_colors[0].r;
    g_screen_fade_rgb.g = k_csel_fade_colors[0].g;
    g_screen_fade_rgb.b = k_csel_fade_colors[0].b;
    menu_ui_spawn_17();
    menu_ui_spawn_18();
    menu_ui_spawn_19();
    menu_ui_spawn_20();
    menu_ui_spawn_15();
    menu_ui_spawn_08();
    menu_ui_spawn_09(0);
    menu_ui_spawn_09(1);
    menu_ui_spawn_11();
    menu_ui_spawn_12();
    if (g_csel_valgas_unlocked)
        menu_ui_spawn_22();
    bgm_stop_all();
    bgm_play_player_select();
    snd_play_announcer(0, 23);
    snd_play_announcer(0, 24);
    fxslot_setup_scene_lights(1, 0);
    cam_force_mode_23(2);
    ui_fade_start(-1, 0, 0, 15);
    eyecatch_finish();
}

void menu_player_select_update_slots(void)
{
    switch (g_game_state.vs_mode) {
    case 1:
        menu_player_select_slot_update(&g_players[0]);
        break;
    case 2:
        menu_player_select_slot_update(&g_players[1]);
        break;
    case 3:
        menu_player_select_slot_update(&g_players[0]);
        menu_player_select_slot_update(&g_players[1]);
        break;
    }
    if (g_game_state.f48 == g_game_state.vs_mode) {
        g_game_work.step[1]++;
        g_game_work.step[2] = 0;
    }
}

void menu_player_select_finish_step(void)
{
    int n;

    switch (g_game_work.step[2]) {
    case 0:
        g_game_work.step[2]++;
        g_game_work.f0e = 0;
    case 1:
        g_game_work.f0e++;
        if (g_game_work.f0e == 40)
            fx_spawn_bgm_volume_fader(0, 0, 20, 0);
        if (g_game_work.f0e >= 60)
            g_game_work.step[2]++;
        break;
    case 2:
        if (g_game_state.vs_mode <= 2 && g_player_win_records[g_game_state.vs_mode - 1].f77) {
            g_game_work.step[2]++;
            g_game_state.f42 = 1;
            g_game_state.timer[0] = 31;
            n = g_game_state.vs_mode - 1;
            menu_set_next_cpu_opponent(n);
            g_game_state.f56 = 1;
            eyecatch_reset();
        } else {
            g_game_work.step[0] = 3;
            g_game_work.step[1] = 0;
            g_game_work.step[2] = 0;
            g_game_work.step[3] = 1;
        }
        break;
    case 3:
        if (--g_game_state.timer[0] <= 0)
            g_game_work.step[2]++;
        break;
    default:
        g_game_work.step[0] = 4;
        g_game_work.step[1] = 0;
        game_clear_step_counters();
        break;
    }
}

void menu_player_select_slot_update(Fighter *o)
{
    signed char m;
    Task *t;

    switch (g_player_win_records[o->slot].step[0]) {
    case 0:
        g_player_win_records[o->slot].step[0]++;
        g_player_win_records[o->slot].tm[0] = 20;
        g_player_win_records[o->slot].tm[1] = 60;
        if (g_game_state.f48 & (o->slot + 1)) {
            g_player_win_records[o->slot].pos[0] = k_csel_char_slots[o->chara];
        } else if (!g_player_win_records[o->slot].f76) {
            g_player_win_records[o->slot].pos[0] = o->slot == 0 ? 1 : 8;
            g_player_win_records[o->slot].cur[0] = (unsigned int)(math_rand_float() * 255.0f) % 8;
        } else {
            g_player_win_records[o->slot].pos[0] = k_csel_char_slots[g_player_win_records[o->slot].f73];
        }
        o->chara = k_csel_slot_chars[g_player_win_records[o->slot].pos[0]];
        menu_ui_spawn_14(o->slot);
        break;
    case 1:
        if (~g_game_state.f48 & (o->slot + 1)) {
            g_player_win_records[o->slot].step[0]++;
            o->pad_no = 0;
            menu_ui_spawn_13(o->slot);
        }
        break;
    case 2:
        m = g_csel_valgas_unlocked;
        if (g_pad_buttons[o->slot].f8 & 0x80) {
            g_player_win_records[o->slot].pos[0]++;
            switch (m) {
            case 0:
                if (g_player_win_records[o->slot].pos[0] > 8)
                    g_player_win_records[o->slot].pos[0] = 1;
                break;
            case 1:
                if (g_player_win_records[o->slot].pos[0] > 8)
                    g_player_win_records[o->slot].pos[0] = 0;
                break;
            case 2:
                if (g_player_win_records[o->slot].pos[0] > 9)
                    g_player_win_records[o->slot].pos[0] = 0;
                break;
            case 3:
                if (g_game_work.f13c) {
                    if (g_player_win_records[o->slot].pos[0] == 10 && o->opponent->chara == 10)
                        g_player_win_records[o->slot].pos[0]++;
                    if (g_player_win_records[o->slot].pos[0] > 10)
                        g_player_win_records[o->slot].pos[0] = 0;
                } else {
                    if (g_player_win_records[o->slot].pos[0] > 9)
                        g_player_win_records[o->slot].pos[0] = 0;
                }
                break;
            }
            snd_play_side_se(o->slot, 65);
        } else if (g_pad_buttons[o->slot].f8 & 0x40) {
            g_player_win_records[o->slot].pos[0]--;
            switch (m) {
            case 0:
                if (g_player_win_records[o->slot].pos[0] < 1)
                    g_player_win_records[o->slot].pos[0] = 8;
                break;
            case 1:
                if (g_player_win_records[o->slot].pos[0] < 0)
                    g_player_win_records[o->slot].pos[0] = 8;
                break;
            case 2:
                if (g_player_win_records[o->slot].pos[0] < 0)
                    g_player_win_records[o->slot].pos[0] = 9;
                break;
            case 3:
                if (g_game_work.f13c) {
                    if (g_player_win_records[o->slot].pos[0] < 0)
                        g_player_win_records[o->slot].pos[0] = 10;
                    if (g_player_win_records[o->slot].pos[0] == 10 && o->opponent->chara == 10)
                        g_player_win_records[o->slot].pos[0]--;
                } else {
                    if (g_player_win_records[o->slot].pos[0] < 0)
                        g_player_win_records[o->slot].pos[0] = 9;
                }
                break;
            }
            snd_play_side_se(o->slot, 65);
        }
        o->chara = k_csel_slot_chars[g_player_win_records[o->slot].pos[0]];
        if (g_player_win_records[o->slot].tm[0]) {
            if (--g_player_win_records[o->slot].tm[1] == 0) {
                g_player_win_records[o->slot].tm[1] = 60;
                g_player_win_records[o->slot].tm[0]--;
            }
        }
        sprintf(g_dbg_text_buf, k_fmt_csel_timer_2d, g_player_win_records[o->slot].tm[0]);
        ui_draw_text_stub(g_dbg_text_buf, !o->slot ? 208 : 400, 280.0f, 1, 1.0f, 1.0f);
        if (menu_pad_any_button(o->slot) || g_player_win_records[o->slot].tm[0] == 0) {
            g_game_work.chara_counts[o->chara]++;
            snd_play_side_se(o->slot, 66);
            if (g_pad_buttons[o->slot].f8 != 2) {
                o->pad_no = 1;
                if (o->chara == o->opponent->chara && o->opponent->pad_no == 1) {
                    switch (g_game_state.vs_mode) {
                    case 0:
                    case 3:
                        o->pad_no = 2;
                        break;
                    case 1:
                    case 2:
                        o->opponent->pad_no = 2;
                        break;
                    }
                }
            } else {
                o->pad_no = 2;
                if (o->chara == o->opponent->chara && o->opponent->pad_no == 2) {
                    switch (g_game_state.vs_mode) {
                    case 0:
                    case 3:
                        o->pad_no = 1;
                        break;
                    case 1:
                    case 2:
                        o->opponent->pad_no = 1;
                        break;
                    }
                }
            }
            g_player_win_records[o->slot].step[0] += 3;
        }
        break;
    case 3:
        if (--g_player_win_records[o->slot].tm[1] <= 0) {
            g_player_win_records[o->slot].step[0]++;
            g_player_win_records[o->slot].tm[0] = 20;
            g_player_win_records[o->slot].tm[1] = 60;
        }
        break;
    case 4:
        if (g_pad_buttons[o->slot].f8 & 0xF0) {
            t = *(Task **)g_ui_task_list_head;
            goto test;
        next:
            t = t->next;
        test:
            if (t->func != menu_ui_task_16 || t->side != o->slot)
                goto next;
            if (0U)
                t = t->next;
            if (t->f8 == 2 && t->f9 == 0)
                g_player_win_records[o->slot].f94[0] ^= 1;
        }
        if (g_player_win_records[o->slot].tm[0]) {
            if (--g_player_win_records[o->slot].tm[1] == 0) {
                g_player_win_records[o->slot].tm[1] = 60;
                g_player_win_records[o->slot].tm[0]--;
            }
        }
        sprintf(g_dbg_text_buf, k_fmt_csel_timer_2d, g_player_win_records[o->slot].tm[0]);
        ui_draw_text_stub(g_dbg_text_buf, !o->slot ? 240 : 400, 280.0f, 1, 1.0f, 1.0f);
        if (menu_pad_any_button(o->slot) || g_player_win_records[o->slot].tm[0] == 0) {
            g_player_win_records[o->slot].step[0]++;
        }
        break;
    default:
        g_game_state.f49 = g_game_state.f48;
        g_game_state.f48 |= o->slot + 1;
        g_player_win_records[o->slot].f73 = o->chara;
        break;
    }
}

void menu_player_select_scene_update(void)
{
    switch (g_game_work.step[1]) {
    case 0:
        g_game_work.step[1] = 2;
        item_clear_state();
        game_clear_unread_work_block();
        obj_system_init();
        res_switch_scene(5);
        menu_player_select_init();
        break;
    case 1:
        g_game_work.step[1]++;
        item_clear_state();
        game_clear_unread_work_block();
        obj_system_init();
        res_load_select_sound_banks();
        res_switch_scene(5);
        g_game_state.f56 = 0;
        menu_player_select_init();
        break;
    case 2:
        menu_player_select_update_slots();
        break;
    default:
        menu_player_select_finish_step();
        break;
    }
}

int menu_check_start_button(signed char n)
{
    if (g_pad_buttons[n].f8 & 8) {
        g_game_work.step[1] = 99;
        g_game_work.step[2] = 0;
        menu_set_next_cpu_opponent(n);
        return 1;
    }
    return 0;
}

int menu_check_start_any_pad(void)
{
    if ((g_pad_buttons[0].f8 & 8) || (g_pad_buttons[1].f8 & 8)) {
        g_game_work.step[1] = 99;
        g_game_work.step[2] = 0;
        return 1;
    }
    return 0;
}

int menu_check_start_for_mode(void)
{
    switch (g_game_state.vs_mode) {
    case 1:
    case 2:
        if (menu_check_start_button(g_game_state.vs_mode - 1))
            return 1;
        break;
    case 0:
    case 3:
    default:
        if (menu_check_start_any_pad())
            return 1;
        break;
    }
    return 0;
}

void menu_go_to_stage_select(void)
{
    g_game_work.step[0] = 3;
    g_game_work.step[1] = g_game_work.step[2] = g_game_work.step[3] = 0;
}

Task *menu_find_cursor_task(void)
{
    Task *t = *(Task **)g_ui_task_list_head;
    goto test;
next:
    t = t->next;
test:
    if (t->func != (void (*)(void))menu_ui_task_08)
        goto next;
    return t;
}

void menu_stage_select_spawn_ui(void)
{
    Task *t = menu_find_cursor_task();
    if (t) {
        menu_ui_spawn_23((GameObject *)t);
        menu_stage_select_spawn_marker((GameObject *)t);
        menu_ui_spawn_26((GameObject *)t);
        menu_ui_spawn_30((GameObject *)t);
    }
}

void menu_stage_select_start_step(void)
{
    switch (g_game_work.step[2]) {
    case 0:
        g_game_work.step[2]++;
        bgm_stop_streams();
        break;
    }
    switch (g_game_state.vs_mode) {
    case 0:
    case 3:
        g_game_work.step[1] = 1;
        g_game_work.step[2] = 0;
        g_game_work.step[3] = 0;
        break;
    case 1:
    case 2:
    default:
        g_game_work.step[1] = 2;
        g_game_work.step[2] = 0;
        break;
    }
}

void menu_stage_select_init(signed char n)
{
    switch (g_game_work.step[3]) {
    case 0:
        g_game_work.step[3]++;
        bgm_play_stage_select();
        g_game_state.timer[3] = 30;
        cam_force_mode_23(1);
        menu_ui_spawn_24();
        menu_ui_spawn_28();
        menu_ui_spawn_35(n);
        menu_stage_select_spawn_ui();
    case 1:
        if (--g_game_state.timer[3] <= 0)
            g_game_work.step[3]++;
        break;
    default:
        g_game_work.step[2]++;
        g_game_work.step[3] = 0;
        break;
    }
}

void menu_stage_select_move_cursor(signed char dir, signed char side)
{
    if (dir == 0) {
        g_game_state.timer[6]++;
        switch (g_save_options.f1) {
        case 0:
        default:
            if (g_game_state.timer[6] == 2)
                g_game_state.timer[6]++;
            else if (g_game_state.timer[6] == 7)
                g_game_state.timer[6]++;
            break;
        case 1:
            if (g_game_state.timer[6] == 7)
                g_game_state.timer[6]++;
            break;
        case 2:
        case 3:
            break;
        }
        if (g_game_state.timer[6] > 9)
            g_game_state.timer[6] = 0;
    } else {
        g_game_state.timer[6]--;
        switch (g_save_options.f1) {
        case 0:
        default:
            if (g_game_state.timer[6] == 2)
                g_game_state.timer[6]--;
            else if (g_game_state.timer[6] == 7)
                g_game_state.timer[6]--;
            break;
        case 1:
            if (g_game_state.timer[6] == 7)
                g_game_state.timer[6]--;
            break;
        case 2:
        case 3:
            break;
        }
        if (g_game_state.timer[6] < 0)
            g_game_state.timer[6] = 9;
    }
    snd_play_side_se(side, 65);
}

void menu_stage_select_pick_step(signed char n)
{
    Task *t;
    short tmp;

    switch (g_game_work.step[3]) {
    case 0:
        g_game_work.step[3]++;
        g_game_work.step[4] = 0;
        g_game_state.timer[3] = 20;
        g_game_state.timer[4] = 60;
        g_game_state.timer[6] = k_ssel_stage_slots[g_players[n].chara];
        g_game_state.stage = k_ssel_slot_stages[g_game_state.timer[6]];
        if (g_players[0].chara == 10 || g_players[1].chara == 10) {
            g_game_state.timer[6] = k_ssel_stage_slots[9];
            g_game_state.stage = 10;
        }
    case 1:
        if (g_game_state.timer[3]) {
            if (--g_game_state.timer[4] == 0) {
                g_game_state.timer[4] = 60;
                g_game_state.timer[3]--;
            }
        }
        switch (g_game_work.step[4]) {
        case 0:
            t = *(Task **)g_ui_task_list_head;
            goto test;
        next:
            t = t->next;
        test:
            if (t->func != (void (*)(void))menu_ui_task_08)
                goto next;
            if (t->f8 == 2 && t->f9 == 3) {
                g_game_work.step[4]++;
            } else {
                g_game_state.timer[7] = 20;
                if (g_pad_buttons[n].f8 & 0x80) {
                    tmp = g_game_state.timer[6] + 1;
                    if (tmp > 9)
                        tmp = 0;
                    if (g_game_state.timer[5] == tmp) {
                        g_game_state.timer[5] = g_game_state.timer[6];
                        menu_stage_select_move_cursor(0, n);
                    }
                } else if (g_pad_buttons[n].f8 & 0x40) {
                    tmp = g_game_state.timer[6] - 1;
                    if (tmp < 0)
                        tmp = 9;
                    if (g_game_state.timer[5] == tmp) {
                        g_game_state.timer[5] = g_game_state.timer[6];
                        menu_stage_select_move_cursor(1, n);
                    }
                }
            }
            g_game_state.stage = k_ssel_slot_stages[g_game_state.timer[6]];
            break;
        case 1:
            if (g_players[0].chara == 10 || g_players[1].chara == 10) {
                g_game_state.stage = 10;
                g_game_work.step[3]++;
                g_game_work.step[4] = 0;
            } else if (g_game_state.timer[3] <= 0 || menu_pad_any_button(n)) {
                g_game_work.step[3]++;
                g_game_work.step[4] = 0;
                snd_play_side_se(n, 66);
                g_game_state.stage = k_ssel_slot_stages[g_game_state.timer[6]];
                g_game_work.stage_counts[g_game_state.stage]++;
            } else {
                g_game_state.timer[5] = g_game_state.timer[6];
                if (g_game_state.timer[7]) {
                    g_game_state.timer[7]--;
                    if (g_pad_buttons[n].f8 & 0x80) {
                        menu_stage_select_move_cursor(0, n);
                        g_game_work.step[4]--;
                    } else if (g_pad_buttons[n].f8 & 0x40) {
                        menu_stage_select_move_cursor(1, n);
                        g_game_work.step[4]--;
                    }
                } else {
                    if (g_pad_buttons[n].f0 & 0x80) {
                        menu_stage_select_move_cursor(0, n);
                        g_game_work.step[4]--;
                    } else if (g_pad_buttons[n].f0 & 0x40) {
                        menu_stage_select_move_cursor(1, n);
                        g_game_work.step[4]--;
                    }
                }
                g_game_state.stage = k_ssel_slot_stages[g_game_state.timer[6]];
            }
            break;
        }
        sprintf(g_dbg_text_buf, k_fmt_csel_timer_2d, g_game_state.timer[3]);
        ui_draw_text_stub(g_dbg_text_buf, !n ? 260 : 380, 280.0f, 1, 1.0f, 1.0f);
        break;
    default:
        g_game_work.step[2]++;
        g_game_work.step[3] = 0;
        break;
    }
}

void menu_stage_select_confirm_step(void)
{
    register Task *t;

    switch (g_game_work.step[3]) {
    case 0:
        g_game_work.step[3]++;
        g_game_work.step[4] = 0;
    case 1:
        switch (g_game_work.step[4]) {
        case 0:
            t = *(Task **)g_ui_task_list_head;
            goto test;
        next:
            t = t->next;
        test:
            if (t->func != (void (*)(void))menu_ui_task_08)
                goto next;
            if (t->f8 == 2 && t->f9 == 3) {
                g_game_work.step[4]++;
                g_game_state.timer[0] = 60;
            }
            break;
        case 1:
            if (--g_game_state.timer[0] <= 0)
                g_game_work.step[4]++;
            break;
        case 2:
            g_game_work.step[3]++;
            g_game_work.step[4] = 0;
            break;
        }
        break;
    default:
        g_game_work.step[2]++;
        g_game_work.step[3] = 0;
        break;
    }
}

void menu_stage_select_free_dispatch(void)
{
    signed char n;

    switch (g_game_state.f49 ^ g_game_state.f48) {
    case 1:
        n = 0;
        break;
    case 2:
        n = 1;
        break;
    default:
        n = 0;
        break;
    }
    switch (g_game_work.step[2]) {
    case 0:
        menu_stage_select_init(n);
        break;
    case 1:
        menu_stage_select_pick_step(n);
        break;
    case 2:
        menu_stage_select_confirm_step();
        break;
    default:
        g_game_work.step[1] = 3;
        g_game_work.step[2] = 0;
        break;
    }
}

void menu_stage_select_auto_start(void)
{
    switch (g_game_work.step[3]) {
    case 0:
        g_game_work.step[2] = 2;
        break;
    default:
        g_game_work.step[2] = 1;
        break;
    }
    g_game_work.step[3] = 0;
}

void menu_stage_select_open(signed char n)
{
    switch (g_game_work.step[3]) {
    case 0:
        g_game_work.step[3]++;
        g_game_work.step[4] = 0;
        bgm_play_stage_select();
        g_game_state.stage =
            k_cpu_opponent_orders[g_player_win_records[n].cur[0]][g_player_win_records[n].cur[1]];
        g_game_state.area = g_game_state.stage;
        menu_ui_spawn_28();
        menu_stage_select_spawn_ui();
        g_game_state.timer[0] = 30;
        cam_force_mode_23(1);
        break;
    case 1:
        if (--g_game_state.timer[0] <= 0)
            g_game_work.step[3]++;
        break;
    case 2:
    default:
        g_game_work.step[2] += 2;
        g_game_work.step[3] = 0;
        break;
    }
}

void menu_stage_select_state_step(signed char n)
{
    switch (g_game_work.step[3]) {
    case 0:
        g_game_work.step[3]++;
        g_game_work.step[4] = 0;
        g_players[0].visible = g_players[1].visible = 0;
        item_clear_state();
        game_clear_unread_work_block();
        obj_system_init();
        fxslot_setup_scene_lights(1, 0);
        g_screen_fade_rgb.r = k_csel_fade_colors[0].r;
        g_screen_fade_rgb.g = k_csel_fade_colors[0].g;
        g_screen_fade_rgb.b = k_csel_fade_colors[0].b;
        res_switch_scene(6);
        res_load_select_sound_banks();
        bgm_play_stage_select();
        g_game_state.f56 = 0;
        menu_ui_spawn_08();
        menu_ui_spawn_09(0);
        menu_ui_spawn_09(1);
        menu_ui_spawn_11();
        menu_ui_spawn_12();
        menu_ui_spawn_28();
        menu_stage_select_spawn_ui();
        cam_force_mode_23(3);
        g_game_state.timer[0] = 65;
    case 1:
        if (--g_game_state.timer[0] < 0) {
            g_game_work.step[3]++;
            g_game_work.step[4] = 0;
        }
        break;
    case 2:
        switch (g_game_work.step[4]) {
        case 0:
            if (g_game_state.vs_kind == 3) {
                g_game_work.step[4] = 99;
            } else {
                g_game_work.step[4]++;
                menu_ui_spawn_31();
                g_game_state.timer[0] = 70;
                if (g_player_win_records[n].cur[1] > 0) {
                    menu_ui_spawn_25(n, g_player_win_records[n].cur[1] - 1, 7);
                    menu_ui_spawn_36(g_player_win_records[n].cur[1]);
                }
            }
        case 1:
            if (--g_game_state.timer[0] <= 0)
                g_game_work.step[4]++;
            break;
        default:
            if (g_player_win_records[n].cur[1] >= 7) {
                g_game_work.step[3]++;
                g_game_work.step[4] = 0;
            } else {
                g_game_work.step[3] += 2;
            }
            break;
        }
        break;
    case 3:
        g_game_work.step[3]++;
        if (!g_player_win_records[n].pos[16])
            menu_ui_spawn_38();
        break;
    default:
        g_game_work.step[2]++;
        g_game_work.step[3] = 0;
        break;
    }
}

void menu_stage_select_auto_next_step(signed char n)
{
    Task *t;

    switch (g_game_work.step[3]) {
    case 0:
        g_game_work.step[3]++;
    case 1:
        g_game_work.step[3]++;
        g_game_work.step[4] = 0;
        menu_set_next_cpu_opponent(n);
        break;
    case 2:
        switch (g_game_work.step[4]) {
        case 0:
            t = menu_find_cursor_task();
            if (t->f8 == 2 && t->f9 == 3) {
                g_game_work.step[4]++;
                g_game_state.timer[0] = 60;
                if (g_player_win_records[n].cur[1] == 7 && g_player_win_records[n].pos[16] == 0) {
                    cam_reset_shake(5, 60, 2, 5);
                    g_player_win_records[n].pos[16] = 1;
                    g_game_state.timer[0] = 120;
                }
            }
            break;
        case 1:
            if (--g_game_state.timer[0] <= 0)
                g_game_work.step[4]++;
            break;
        default:
            g_game_work.step[3]++;
            g_game_work.step[4] = 0;
            if (g_player_win_records[n].cur[1] >= 7)
                menu_ui_spawn_25(n, g_player_win_records[n].cur[1], 8);
            else
                menu_ui_spawn_25(n, g_player_win_records[n].cur[1], 7);
            if (g_player_win_records[n].cur[1] > 0 && g_player_win_records[n].cur[1] <= 10)
                menu_ui_spawn_36(g_player_win_records[n].cur[1]);
            break;
        }
        break;
    case 3:
        switch (g_game_work.step[4]) {
        case 0:
            g_game_work.step[4]++;
            g_game_state.timer[0] = 120;
        case 1:
            if (--g_game_state.timer[0] <= 0) {
                g_game_work.step[4]++;
                g_game_state.timer[0] = 120;
            }
            break;
        case 2:
            if (g_pad_buttons[n].f8 & 0x604)
                g_game_state.timer[0] = 1;
            if (--g_game_state.timer[0] <= 0)
                g_game_work.step[4]++;
            break;
        default:
            g_game_work.step[3]++;
            g_game_work.step[4] = 0;
            g_game_state.timer[0] = 30;
            break;
        }
        break;
    case 4:
        if (--g_game_state.timer[0] <= 0) {
            g_game_work.step[3]++;
            g_game_work.step[4] = 0;
        }
        break;
    default:
        g_game_work.step[2] = 99;
        g_game_work.step[3] = 0;
        break;
    }
}

void menu_stage_select_step_dispatch(void)
{
    signed char n = g_game_state.vs_mode - 1;

    switch (g_game_work.step[2]) {
    case 0:
        menu_stage_select_auto_start();
        break;
    case 1:
        menu_stage_select_open(n);
        menu_check_start_for_mode();
        break;
    case 2:
        menu_stage_select_state_step(n);
        if (g_game_work.step[3] > 1)
            menu_check_start_for_mode();
        break;
    case 3:
        menu_stage_select_auto_next_step(n);
        menu_check_start_for_mode();
        break;
    default:
        g_game_work.step[1] = 3;
        g_game_work.step[2] = 0;
        break;
    }
}

void menu_vs_intro_step(void)
{
    switch (g_game_work.step[3]) {
    case 0:
        g_game_work.step[3]++;
        g_game_work.f14 = 30;
        cam_reset_shake(0, 0, 99, 0);
    case 1:
        if (--g_game_work.f14 < 0) {
            g_game_work.step[3]++;
            bgm_stop_streams();
            snd_stop_port(4);
            bgm_play_vs();
        }
        break;
    default:
        g_game_work.step[2]++;
        g_game_work.step[3] = 0;
        break;
    }
}

void menu_vs_announce_names(void)
{
    switch (g_game_work.step[3]) {
    case 0:
        g_game_work.step[3]++;
        g_game_work.f14 = 0;
        menu_ui_spawn_32(0);
        menu_ui_spawn_32(1);
        menu_ui_spawn_33();
    case 1:
        if (g_game_work.f14 == 0) {
            if (((signed char)g_game_work.region) && g_players[0].chara == 0)
                snd_play_announcer(0, g_players[0].chara + 10);
            else
                snd_play_announcer(0, k_csel_announce_names[g_players[0].chara]);
        }
        if (g_game_work.f14 == 40)
            snd_play_announcer(0, 22);
        if (g_game_work.f14 == 80) {
            if (((signed char)g_game_work.region) != 0 && !g_players[1].chara)
                snd_play_announcer(1, g_players[1].chara + 10);
            else
                snd_play_announcer(1, k_csel_announce_names[g_players[1].chara]);
        }
        if (++g_game_work.f14 > 160)
            g_game_work.step[3]++;
        break;
    default:
        g_game_work.step[2]++;
        g_game_work.step[3] = 0;
        break;
    }
}

void menu_vs_screen_dispatch(void)
{
    switch (g_game_work.step[2]) {
    case 0:
        menu_vs_intro_step();
        break;
    case 1:
        menu_vs_announce_names();
        break;
    default:
        g_game_work.step[1]++;
        g_game_work.step[2] = 0;
        break;
    }
    menu_check_start_for_mode();
}

void menu_stage_select_finish_step(void)
{
    switch (g_game_work.step[2]) {
    case 0:
        g_game_work.step[2]++;
        g_game_work.step[3] = 0;
        g_game_state.timer[0] = 31;
        g_game_state.f56 = 1;
        eyecatch_reset();
        fx_spawn_bgm_volume_fader(0, 0, 20, 0);
        break;
    case 1:
        if (--g_game_state.timer[0] <= 0)
            g_game_work.step[2]++;
        break;
    default:
        g_game_state.f42 = 1;
        g_game_work.step[0] = 4;
        g_game_work.step[1] = 0;
        g_game_work.step[2] = 0;
        g_game_work.step[3] = 0;
        g_game_work.step[4] = 0;
        game_clear_step_counters();
        bgm_stop_all();
        break;
    }
}

void menu_stage_select_scene_update(void)
{
    switch (g_game_work.step[1]) {
    case 0:
        menu_stage_select_start_step();
        break;
    case 1:
        menu_stage_select_free_dispatch();
        break;
    case 2:
        menu_stage_select_step_dispatch();
        break;
    case 3:
        menu_vs_screen_dispatch();
        break;
    default:
        menu_stage_select_finish_step();
        break;
    }
}

GameObject *ui_task_create(void)
{
    Vec3 scale;
    GameObject *o;

    scale = k_ui_task_scale_one;
    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->scale = scale;
    }
    return o;
}
extern Vec3 k_menu_ui_spawn_06_scale;
void menu_ui_task_06(GameObject *o);
extern Vec3 k_menu_ui_spawn_07_scale;
void menu_ui_task_07(GameObject *o);

GameObject *menu_ui_spawn_00(void)
{
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
    GameObject *o;

    pos = k_menu_ui_spawn_00_pos;
    rot = k_menu_ui_spawn_00_rot;
    scale = k_menu_ui_spawn_00_scale;
    if ((o = obj_create(5, 1, 1, 2)) != 0) {
        o->active = 1;
        o->visible = o->slot = 0;
        o->flags = 128;
        o->state = o->sub = o->step = o->step2 = 0;
        o->pos = pos;
        o->acc = pos;
        o->vel = pos;
        o->timer = 0;
        o->count_a = 0;
        *(Vec3 *)&o->part[0]->rot.x = rot;
        o->scale = scale;
        o->part[0]->scale = scale;
    }
    return o;
}

void menu_ui_spawn_01(void)
{
    Vec3 scale;
    GameObject *o;

    scale = k_menu_ui_spawn_01_scale;
    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->scale = scale;
        o->update = menu_ui_task_01;
    }
}

void menu_ui_task_01(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 120;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        obj_part_set_model_with_pose(o->part[0], &g_res_csel_open, 0);
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
    case 1:
        if (g_game_work.step[0] >= 2) {
            o->state++;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void menu_ui_spawn_02(void)
{
    Vec3 scale;
    GameObject *o;

    scale = k_menu_ui_spawn_02_scale;
    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->scale = scale;
        o->update = menu_ui_task_02;
    }
}

void menu_ui_task_02(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 15;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        obj_part_set_model_with_pose(o->part[0], &g_res_csel_open, 1);
        o->part[0]->rot.x = o->part[0]->rot.y = o->part[0]->rot.z = 0;
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
    case 1:
        if (--o->timer <= 0) {
            o->state++;
            o->timer = 30;
        }
        break;
    case 2:
        if (g_game_work.step[0] >= 2) {
            o->state++;
        } else {
            switch (o->sub) {
            case 0:
                if (o->timer) {
                    o->timer--;
                    o->part[0]->rot.z += 0x444;
                    o->part[0]->rot.z &= 0xFFFF;
                    if (o->part[0]->rot.z > 0x8000)
                        o->part[0]->rot.z = 0x8000;
                } else {
                    o->sub++;
                }
                break;
            case 1:
                break;
            }
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void menu_ui_spawn_03(void)
{
    Vec3 scale;
    GameObject *o;

    scale = k_menu_ui_spawn_03_scale;
    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->scale = scale;
        o->update = menu_ui_task_03;
    }
}

void menu_ui_task_03(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 15;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        obj_part_set_model_with_pose(o->part[0], &g_res_csel_open, 2);
        o->part[0]->rot.x = o->part[0]->rot.y = 0;
        o->part[0]->rot.z = 0;
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
    case 1:
        if (--o->timer <= 0) {
            o->state++;
            o->timer = 30;
        }
        break;
    case 2:
        if (g_game_work.step[0] >= 2) {
            o->state++;
        } else {
            switch (o->sub) {
            case 0:
                if (o->timer) {
                    o->timer--;
                    o->part[0]->rot.z += 0x444;
                    o->part[0]->rot.z &= 0xFFFF;
                    if (o->part[0]->rot.z > 0x4000)
                        o->part[0]->rot.z = 0x4000;
                } else {
                    o->sub++;
                }
                break;
            case 1:
                break;
            }
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void menu_ui_spawn_04(void)
{
    Vec3 scale;
    GameObject *o;

    scale = k_menu_ui_spawn_04_scale;
    if ((o = obj_create(5, 1, 2, 0)) != 0) {
        o->active = 1;
        o->scale = scale;
        o->update = menu_ui_task_04;
    }
}

void menu_ui_task_04(GameObject *o)
{
    int i;

    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 15;
        o->flags = 31;
        o->prio = 25;
        o->pos.y = -10.0f;
        i = 0;
        while (1) {
            obj_part_set_model_with_pose(o->part[i], &g_res_csel_open, i + 3);
            o->part[i]->rot.x = o->part[i]->rot.y = o->part[i]->rot.z = 0;
            o->part[i]->active = 1;
            o->part[i]->flags = 15;
            i++;
            if (i >= 2)
                break;
        }
        o->scale.x = 0.5f;
        o->scale.y = 0.0f;
        o->scale.z = 0.5f;
    case 1:
        if (--o->timer <= 0) {
            o->state++;
            o->visible = 1;
            o->timer = 0;
        }
        break;
    case 2:
        if (g_game_work.step[0] >= 2) {
            o->state++;
        } else {
            o->part[0]->rot.z += 0x444;
            o->part[0]->rot.z &= 0xFFFF;
            if (o->part[0]->rot.z > 0x8000)
                o->part[0]->rot.z = 0x8000;
            o->timer++;
            if (o->timer < 30) {
                o->scale.x += 0.049999997f;
                if (o->scale.x >= 1.0f)
                    o->scale.x = 1.0f;
                o->scale.y += 0.049999997f;
                if (o->scale.y >= 1.5f)
                    o->scale.y = 1.5f;
                o->scale.z += 0.049999997f;
                if (o->scale.z >= 1.0f)
                    o->scale.z = 1.0f;
            } else {
                o->scale.y -= 0.049999997f;
                if (o->scale.y <= 0.29999998f)
                    o->scale.y = 0.29999998f;
            }
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void menu_ui_spawn_05(void)
{
    Vec3 scale;
    GameObject *o;

    scale = k_menu_ui_spawn_05_scale;
    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->scale = scale;
        o->update = menu_ui_task_05;
    }
}

void menu_ui_task_05(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 130;
        o->flags = 15;
        o->prio = 25;
        obj_part_set_model_with_pose(o->part[0], &g_res_csel_open, 5);
        o->part[0]->pos.y = 150.0f;
        o->part[0]->active = 1;
        o->part[0]->flags = 0x40F;
        o->part[0]->color.a = 0.0f;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
    case 1:
        if (--o->timer <= 0) {
            o->state++;
            o->visible = 1;
        }
        break;
    case 2:
        if (g_game_work.step[0] >= 2) {
            o->state++;
        }
        o->part[0]->pos.y += 4.0f;
        o->part[0]->color.a += 0.024999999f;
        if (o->part[0]->color.a >= 1.0f)
            o->part[0]->color.a = 1.0f;
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void menu_ui_task_open_model7(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 85;
        o->flags = 31;
        o->prio = 25;
        obj_part_set_model_with_pose(o->part[0], &g_res_csel_open, 7);
        o->part[0]->active = 1;
        o->part[0]->flags = 31;
        o->scale.x = o->scale.y = o->scale.z = 0.29999998f;
    case 1:
        if (--o->timer <= 0) {
            o->state++;
            o->visible = 1;
            o->timer = 15;
        }
        break;
    case 2:
        if (g_game_work.step[0] >= 2) {
            o->state++;
        } else {
            o->part[0]->rot.y += 0x1000;
            o->part[0]->rot.y &= 0xFFFF;
            if (o->timer) {
                o->scale.x = o->scale.y = o->scale.z += 0.049999997f;
                if (o->scale.z > 1.0f)
                    o->scale.x = o->scale.y = o->scale.z = 1.0f;
            } else {
                o->scale.x = o->scale.y = o->scale.z = 1.0f;
            }
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void menu_ui_spawn_06(void)
{
    Vec3 scale;
    GameObject *o;

    scale = k_menu_ui_spawn_06_scale;
    if ((o = obj_create(5, 1, 10, 0)) != 0) {
        o->active = 1;
        o->scale = scale;
        o->update = menu_ui_task_06;
    }
}

void menu_ui_task_06(GameObject *o)
{
    int i;

    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 60;
        o->count_b = 0;
        o->count_a = 0;
        o->flags = 31;
        o->prio = 25;
        for (i = 0; i < 10; i++) {
            obj_part_set_model_with_pose(o->part[i], &g_res_csel_open, 8);
            o->part[i]->active = 1;
            o->part[i]->flags = 0x41F;
            o->part[i]->scale.x = 0.59999996f;
            o->part[i]->scale.y = 0.59999996f;
            o->part[i]->scale.z = 0.59999996f;
            o->part[i]->color.a = 1.0f;
        }
    case 1:
        if (--o->timer <= 0) {
            o->state++;
            o->visible = 1;
        }
        break;
    case 2:
        if (g_game_work.step[0] >= 2) {
            o->state++;
        } else {
            o->count_a++;
            if (o->count_a == 10) {
                o->count_a = 0;
                if (o->count_b < 9)
                    o->count_b++;
            }
            if (o->count_b) {
                for (i = 0; i < o->count_b; i++) {
                    o->part[i]->rot.y +=
                        (int)((1.0f / o->part[i]->scale.x + 12.0f) * 65536.0f / 360.0f);
                    o->part[i]->rot.y &= 0xFFFF;
                    o->part[i]->scale.x -= 0.01f;
                    o->part[i]->scale.z = o->part[i]->scale.x;
                    if (o->part[i]->scale.x <= 0.03f) {
                        o->part[i]->scale.x = 0.59999996f;
                        o->part[i]->scale.z = 0.59999996f;
                        o->part[i]->color.a = 1.0f;
                    }
                    if (o->part[i]->scale.x <= 0.099999994f) {
                        o->part[i]->color.a -= 0.19999999f;
                        if (o->part[i]->color.a <= 0.0f)
                            o->part[i]->color.a = 0.0f;
                    }
                }
            }
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void menu_ui_task_07(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 120;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        obj_part_set_model_with_pose(o->part[0], &g_res_csel_open, 13);
        o->part[0]->active = 1;
        o->part[0]->flags = 48;
        o->part[0]->scale.x = o->part[0]->scale.y = o->part[0]->scale.z = 1.0f;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->pos.x = -100.0f;
        o->pos.y = 0.0f;
        o->vel.y = (unsigned int)(math_rand_float() * 255.0f) % 10 + 20;
    case 1:
        if (g_game_work.step[0] >= 2 || o->pos.y > 500.0f) {
            o->state++;
            break;
        }
        o->pos.y += o->vel.y;
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void menu_ui_spawn_07(void)
{
    Vec3 scale;
    GameObject *o;

    scale = k_menu_ui_spawn_07_scale;
    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->scale = scale;
        o->update = menu_ui_task_07;
    }
}

void menu_ui_task_07_spawner(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 130;
        o->count_a = 0;
    case 1:
        if (--o->timer <= 0) {
            o->state++;
        }
        break;
    case 2:
        if (g_game_work.step[0] >= 2) {
            o->state++;
        }
        o->count_a++;
        if (o->count_a % 5 == 0) {
            menu_ui_spawn_07();
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void menu_ui_task_open_model6(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 120;
        o->flags = 31;
        o->prio = 25;
        obj_part_set_model_with_pose(o->part[0], &g_res_csel_open, 6);
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
        o->scale.x = o->scale.y = o->scale.z = 0.03f;
    case 1:
        if (--o->timer <= 0) {
            o->state++;
            o->visible = 1;
            o->timer = 10;
        }
        break;
    case 2:
        o->scale.z += 0.099999994f;
        if (o->scale.z >= 1.0f)
            o->scale.z = 1.0f;
        o->scale.x = o->scale.y = o->scale.z;
        if (o->scale.z > 60.0f) {
            o->state++;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

int menu_select_player_skip_held(void)
{
    int n = g_select_player_mode;
    int k;

    if (0U) {
        obj_destroy(0);
    }
    if (n == 0 || n == 3)
        return 0;
    k = n - 1;
    return ((g_pad_held_by_player[k].held & 0x400) || (g_pad_held_by_player[k].held & 0x200) ||
            (g_pad_held_by_player[k].held & 4))
               ? 1
               : 0;
}

void menu_ui_spawn_08(void)
{
    GameObject *o;

    if ((o = ui_task_create()) != 0) {
        o->update = menu_ui_task_08;
    }
    menu_ui_spawn_10(o);
}

void menu_ui_task_08(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->timer = 0;
        o->count_a = 0;
        o->count_b = 0;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        obj_part_set_model_with_pose(o->part[0], &g_res_csel_ksel, 1);
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
        o->pos.y = 0.0f;
        o->pos.x = 0.0f;
        o->pos.z = 0.0f;
        o->scale.y = 1.0f;
        o->scale.x = 1.0f;
        o->scale.z = 1.0f;
        o->count_a = 0;
        if (g_game_work.step[0] >= 3) {
            o->sub = 2;
            o->kind = k_ssel_stage_slots[k_csel_announce_names[g_game_state.stage]];
            o->timer = k_ssel_marker_times[k_csel_announce_names[g_game_state.stage]];
            o->part[0]->rot.y = (int)(o->timer * 65536.0f / 360.0f);
            o->part[0]->rot.y &= 0xFFFF;
        }
        break;
    case 1:
        o->state++;
    case 2: {
        signed char *tbl = k_ssel_stage_slots;

        switch (o->sub) {
        case 0:
            o->part[0]->rot.y += 32;
            o->part[0]->rot.y &= 0xFFFF;
            if (g_game_work.step[0] >= 3) {
                o->sub++;
                o->timer = (short)(o->part[0]->rot.y * 360.0f / 65536.0f);
                o->timer &= ~1;
            }
            break;
        case 1: {
            unsigned char *st = g_game_work.step;

            if (st[2] > 0 && st[3] > 0) {
                o->sub++;
            }
            break;
        }
        case 2:
            o->kind = tbl[k_csel_announce_names[g_game_state.stage]];
            if (o->timer != k_ssel_marker_times[k_csel_announce_names[g_game_state.stage]]) {
                o->count_a = k_ssel_marker_times[k_csel_announce_names[g_game_state.stage]] - o->timer;
                if (o->count_a >= 360)
                    o->count_a -= 360;
                if (o->count_a < 0)
                    o->count_a += 360;
                if (o->count_a < 180) {
                    o->timer += 2;
                    o->count_b = 1;
                } else {
                    o->timer -= 2;
                    o->count_b = 0;
                }
            } else {
                o->sub++;
            }
            if (o->timer >= 360)
                o->timer -= 360;
            if (o->timer < 0)
                o->timer += 360;
            o->part[0]->rot.y = (int)(o->timer * 65536.0f / 360.0f);
            o->part[0]->rot.y &= 0xFFFF;
            break;
        case 3:
            if (o->kind != tbl[k_csel_announce_names[g_game_state.stage]]) {
                o->kind = tbl[k_csel_announce_names[g_game_state.stage]];
                o->sub--;
            }
            break;
        }
        break;
    }
    case 3:
    default:
        obj_destroy(o);
        break;
    }
}

void menu_ui_spawn_09(signed char id)
{
    GameObject *o;

    if ((o = ui_task_create()) != 0) {
        o->kind = id;
        o->update = menu_ui_task_09;
    }
}

void menu_ui_task_09(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->timer = 10;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        obj_part_set_model_with_pose(o->part[0], &g_res_csel_ksel, o->kind == 0 ? 0 : 2);
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
        o->pos.y = 0.0f;
        o->pos.x = 0.0f;
        o->pos.z = 0.0f;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        break;
    case 1:
        if (o->kind == 0) {
            o->part[0]->active ^= 1;
        }
        break;
    case 2:
    case 3:
    default:
        obj_destroy(o);
        break;
    }
}

void menu_ui_task_char_select_model2(GameObject *o)
{
    VecPair *tbl = &k_csel_model2_vecs;

    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->timer = 10;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        obj_part_set_model_with_pose(o->part[0], &g_res_csel_ksel, 2);
        o->part[0]->frame = 0.0f;
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
        o->pos = tbl->a;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        if (g_game_work.step[0] >= 3) {
            o->pos = tbl->b;
            o->part[0]->rot.y = 0x8000;
        }
        break;
    case 1:
        if (g_game_work.step[0] >= 3) {
            o->state++;
            o->vel.y = (tbl->b.y - o->pos.y) / 36.0f;
        }
        break;
    case 2:
        if (o->pos.y > tbl->b.y) {
            o->pos.y += o->vel.y;
        }
        if (o->part[0]->rot.y < 0x8000) {
            o->part[0]->rot.y += 910;
        } else {
            o->part[0]->rot.y = 0x8000;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void menu_ui_spawn_10(GameObject *owner)
{
    register int i;
    register int n;
    GameObject *o;

    n = 8;
    i = 0;
loop:
    if ((o = ui_task_create()) != 0) {
        o->kind = i;
        o->update = menu_ui_task_10;
        o->owner = owner;
    }
    if (++i < n) {
        goto loop;
    }
}
