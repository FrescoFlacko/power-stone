/* @unit 0c0d2dd8-0c0d46e4 -macsave=1 -extra=a=400 */
#define OWN_g_game_state
#define OWN_g_game_work
#define OWN_g_pad_state
#define OWN_g_player_win_records
#define OWN_g_players
#define OWN_g_stage_id
#include "game/globals.h"

typedef signed char Name[4];
typedef short Rec[3];
typedef struct {
    float x, y;
    const char *str;
} TextItem;
extern GameState g_game_state;
extern void *memset(void *, int, unsigned int);
extern WinRecord g_player_win_records[2];
extern void gfx_set_background_color(int, int, int);
extern void thunk_hit_load_object_table(void);
extern void cam_init_records(void);
extern void cam_update_view_matrices(void);
extern void fxslot_update_all(void);
extern void game_frame_noop_hook(void);
extern void game_draw_frame(void);
void attract_run_sequence(void);
void attract_restart_sequence(void);
void attract_title_screen(void);
void attract_screen_capcom_logo(void);
void attract_screen_logo(void);
void attract_screen_urls(void);
void attract_screen_adx_logo(void);
void attract_press_start_screen(void);
extern void obj_system_init(void);
extern void game_reset_objects(void);
extern void bgm_stop_all(void);
extern void bgm_stop_streams(void);
extern void bgm_play_capcom(void);
extern void bgm_play_rank(void);
extern void snd_stop_port(int);
extern void snd_play_side_se(int, int);
extern void res_switch_scene(int);
extern void fxslot_setup_scene_lights(int, int);
extern void res_load_title_sound_noop(int);
extern void cam_request_mode(int, int, int);
extern void cam_reset_shake(int, int, int, int);
extern void ui_fade_start(int, int, int, int);
extern void fx_spawn_capcom_logo_burst(void);
extern void obj_tick_class(int);
extern void obj_update_matrices_class(int);
extern void obj_destroy(GameObject *);
extern int sprintf(char *, const char *, ...);
extern void ui_draw_text_stub(const char *, float, float, int, float, float);
extern void game_start_ranking_win_pose(char);
extern void ui_draw_sprite_string(signed char *, signed char, float, float, float, float, float);
extern void eyecatch_finish(void);
extern void dbg_set_cursor_cell(int, int);
extern void dbg_printf(char *, ...);
extern void logo_screen_update(void);
extern void demo_attract_main(void);
extern float math_rand_float(void);
extern void game_clear_step_counters(void);
extern void ui_draw_corner_logo(void);
extern void game_frame_update(void);
extern GameObject *obj_create(int, int, int, int);
extern GameWork g_game_work;
extern Fighter g_players[2];
extern PadState g_pad_state[2];
extern signed char g_stage_id;
extern int g_screen_fade_rgb[3];
extern TextItem k_attract_text_items[18];
int thunk_attract_check_start_button(void);
void attract_draw_press_start(void);
void attract_press_start_noop_stub_a(void);
void attract_press_start_noop_stub_b(void);

void attract_set_step3_flag(int v)
{
    g_attract_step3_flag = v;
}

int attract_take_step3_flag(void)
{
    int t = g_attract_step3_flag;
    g_attract_step3_flag = 0;
    return t;
}

void savedata_reset_keep_ranking(void)
{
    signed char order[10];
    Name name[10];
    Rec rec[10];
    signed char rank[10];
    Name name2[10];
    short t[10];
    int i;

    for (i = 0; i < 10; i++) {
        order[i] = g_game_state.time_chara[i];
        name[i][0] = g_game_state.time_name[i][0];
        name[i][1] = g_game_state.time_name[i][1];
        name[i][2] = g_game_state.time_name[i][2];
        rec[i][0] = g_game_state.time[i][0];
        rec[i][1] = g_game_state.time[i][1];
        rec[i][2] = g_game_state.time[i][2];
        rank[i] = g_game_state.win_chara[i];
        name2[i][0] = g_game_state.win_name[i][0];
        name2[i][1] = g_game_state.win_name[i][1];
        name2[i][2] = g_game_state.win_name[i][2];
        t[i] = g_game_state.win[i];
    }
    memset(&g_game_state, 0, 372);
    for (i = 0; i < 10; i++) {
        g_game_state.time_chara[i] = order[i];
        g_game_state.time_name[i][0] = name[i][0];
        g_game_state.time_name[i][1] = name[i][1];
        g_game_state.time_name[i][2] = name[i][2];
        g_game_state.time[i][0] = rec[i][0];
        g_game_state.time[i][1] = rec[i][1];
        g_game_state.time[i][2] = rec[i][2];
        g_game_state.win_chara[i] = rank[i];
        g_game_state.win_name[i][0] = name2[i][0];
        g_game_state.win_name[i][1] = name2[i][1];
        g_game_state.win_name[i][2] = name2[i][2];
        g_game_state.win[i] = t[i];
    }
}

void game_clear_win_records(void)
{
    memset(&g_player_win_records[0], 0, 120);
    memset(&g_player_win_records[1], 0, 120);
    g_player_win_records[0].side = 0;
    g_player_win_records[1].side = 1;
    savedata_reset_keep_ranking();
}

void attract_mode_update(void)
{
    switch (g_game_work.scene) {
    case 0:
        gfx_set_background_color(0xFF000000, 0xFF000000, 0xFF000000);
        g_game_work.scene = 1;
        g_game_work.step[0] = g_game_work.step[1] = g_game_work.step[2] = g_game_work.step[3] =
            g_game_work.step[4] = g_game_work.step[5] = g_game_work.step[6] = g_game_work.step[7] =
                g_game_work.step[8] = g_game_work.step[9] = 0;
        if (g_game_work.f139) {
            g_game_work.step[1] = 5;
        }
        g_game_work.f139 = 0;
        memset(&g_player_win_records[0], 0, 120);
        memset(&g_player_win_records[1], 0, 120);
        g_player_win_records[0].side = 0;
        g_player_win_records[1].side = 1;
        savedata_reset_keep_ranking();
        game_reset_objects();
        thunk_hit_load_object_table();
        cam_init_records();
        fxslot_setup_scene_lights(3, 0);
    case 1:
        if (!g_game_work.f12b && !g_game_work.f12e) {
            attract_run_sequence();
            cam_update_view_matrices();
            fxslot_update_all();
            game_frame_noop_hook();
        }
        game_draw_frame();
        break;
    }
}

void attract_run_sequence(void)
{
    unsigned char skip;

    switch (g_game_work.step[0]) {
    case 0:
        switch (g_game_work.step[1]) {
        case 1:
            attract_screen_capcom_logo();
            break;
        case 2:
            attract_title_screen();
            break;
        case 3:
            attract_screen_logo();
            break;
        case 4:
            attract_screen_urls();
            break;
        case 5:
            attract_screen_adx_logo();
            break;
        case 0:
        default:
            attract_restart_sequence();
            break;
        }
        attract_set_step3_flag(g_game_work.step[1] == 3 ? 1 : 0);
        if (g_game_work.step[1] != 6) {
            if (g_game_work.freeplay) {
                if (thunk_attract_check_start_button()) {
                    bgm_stop_all();
                    snd_play_side_se(0, 67);
                    return;
                }
            } else if (skip) {
                g_game_work.step[0] = 1;
                g_game_work.step[1] = g_game_work.step[2] = g_game_work.step[3] =
                    g_game_work.step[4] = 0;
            }
        }
        break;
    case 1:
        switch (g_game_work.step[1]) {
        case 0:
            game_reset_objects();
            g_game_work.step[1]++;
            g_game_work.step[2] = 0;
        case 1:
            attract_press_start_screen();
            return;
        }
        break;
    case 2:
        g_game_state.f44 = 1;
        g_game_state.f42 = 1;
        g_game_work.f23 = 0;
        break;
    }
}

void attract_restart_sequence(void)
{
    int z;

    game_reset_objects();
    bgm_stop_all();
    z = g_screen_fade_rgb[0] = g_screen_fade_rgb[1] = g_screen_fade_rgb[2] = 0;
    g_game_work.step[1] = 1;
    g_game_work.step[2] = g_game_work.step[3] = g_game_work.step[4] = 0;
    cam_reset_shake(0, z, 99, 0);
}

void attract_capcom_logo_start(void)
{
    switch (g_game_work.step[3]) {
    case 0:
        g_game_work.step[3]++;
        obj_system_init();
        bgm_stop_all();
        res_switch_scene(3);
        bgm_play_capcom();
        g_screen_fade_rgb[0] = g_screen_fade_rgb[1] = g_screen_fade_rgb[2] = 0;
        fxslot_setup_scene_lights(3, 0);
        cam_request_mode(28, 0, 0xf0);
        ui_fade_start(0xff000000, 0, 0, 1);
        break;
    }
    g_game_work.step[2]++;
    g_game_work.step[3] = g_game_work.step[4] = 0;
}

void attract_capcom_logo_wait(void)
{
    switch (g_game_work.step[3]) {
    case 0:
        g_game_work.step[3]++;
        g_game_work.f14 = 360;
        fx_spawn_capcom_logo_burst();
    case 1:
        if (--g_game_work.f14 == 0) {
            g_game_work.step[3]++;
            g_game_work.step[4] = 0;
            g_game_work.f14 = 17;
            ui_fade_start(0xff000000, 0, 1, 15);
        }
        break;
    default:
        if (--g_game_work.f14 == 0) {
            g_game_work.step[2]++;
            g_game_work.step[3] = g_game_work.step[4] = 0;
        }
        break;
    }
}

void attract_capcom_logo_end(void)
{
    g_game_work.step[1]++;
    g_game_work.step[2] = g_game_work.step[3] = g_game_work.step[4] = 0;
}

void attract_screen_capcom_logo(void)
{
    switch (g_game_work.step[2]) {
    case 0:
        attract_capcom_logo_start();
        break;
    case 1:
        attract_capcom_logo_wait();
        break;
    case 2:
        attract_capcom_logo_end();
        break;
    }
    obj_tick_class(5);
    obj_update_matrices_class(5);
}

void rank_draw_time_rows(GameObject *p)
{
    int i;

    switch (p->state) {
    case 0:
        p->state++;
        p->sub = 0;
        p->pos.y = 240.0f;
    case 1:
        switch (p->sub) {
        case 0:
            p->sub++;
            switch (p->kind) {
            case 1:
            case 3:
                p->scale.x = p->scale.y = 1.0f;
                p->pos.x = -640.0f;
                break;
            case 0:
                p->scale.x = 1.0f;
                p->scale.y = 2.0f;
                p->pos.x = 640.0f;
                break;
            case 2:
            case 4:
                p->scale.x = p->scale.y = 1.0f;
                p->pos.x = 640.0f;
                break;
            }
            break;
        case 1:
            switch (p->kind) {
            case 1:
            case 3:
                if ((p->pos.x += 10.0f) > 0.0f) {
                    p->pos.x = 0.0f;
                    p->sub++;
                }
                break;
            case 0:
            case 2:
            case 4:
                if ((p->pos.x -= 10.0f) < 0.0f) {
                    p->pos.x = 0.0f;
                    p->sub++;
                }
                break;
            }
            break;
        case 2:
            switch (p->kind) {
            case 0:
                break;
            case 1:
            case 2:
            case 3:
            case 4:
                p->pos.y += 2.0f;
                if (p->pos.y > 500.0f) {
                    p->state++;
                    p->sub = 0;
                }
                break;
            }
            break;
        }
        for (i = 0; i < 3; i++) {
            sprintf(g_dbg_text_buf, k_fmt_c, g_game_state.time_name[p->kind][i]);
            ui_draw_sprite_string((signed char *)g_dbg_text_buf, 2,
                                  p->pos.x + (float)((i + 15) * 32), p->pos.y, p->scale.x,
                                  p->scale.y, 7.0999999f);
        }
        sprintf(g_dbg_text_buf, k_fmt_s_d_d_d, k_rank_char_names[p->kind],
                g_game_state.time[p->kind][0], g_game_state.time[p->kind][1],
                (int)(g_game_state.time[p->kind][2] * 1.6666659f));
        ui_draw_sprite_string((signed char *)g_dbg_text_buf, 2, p->pos.x + 64.0f, p->pos.y,
                              p->scale.x, p->scale.y, 7.0999999f);
        if (0U)
            p->sub = 0;
        break;
    default:
        obj_destroy(p);
        break;
    }
}

void rank_start_time_rows(char kind)
{
    GameObject *p;

    if ((p = obj_create(6, 1, 1, 0)) != 0) {
        p->active = 1;
        p->update = rank_draw_time_rows;
        p->kind = kind;
    }
}

int rank_screen_time_ranking(void)
{
    unsigned char *ps;
    short *t;

    ui_draw_text_stub(k_txt_time_ranking, 128.0f, 96.0f, 2, 1.0f, 2.0f);
    ps = &g_game_work.step[5];
    t = &g_game_work.f1a;
    switch (*ps) {
    case 0:
        (*ps)++;
        g_game_work.f18 = 5;
        g_game_work.f1a = 1;
    case 1:
        if (--g_game_work.f1a == 0) {
            g_game_work.f18--;
            rank_start_time_rows(g_game_work.f18);
            if (g_game_work.f18 == 1) {
                g_game_work.f1a = 200;
            } else {
                g_game_work.f1a = 60;
            }
            if (g_game_work.f18 == 0) {
                g_game_work.step[5]++;
                g_game_work.f1a = 60;
                game_start_ranking_win_pose(0);
            }
        }
        break;
    case 2:
        if (--*t == 0) {
            g_game_work.step[5]++;
            g_game_work.f1a = 300;
        }
        break;
    case 3:
        if (--*t == 0) {
            g_game_work.step[5]++;
            g_game_work.f1a = 420;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

void rank_screen_1p_points(void)
{
    int i, j;

    ui_draw_text_stub(k_txt_1p_point_ranking, 50.0f, 96.0f, 2, 1.0f, 1.0f);
    for (i = 0; i < 10; i++) {
        sprintf(g_dbg_text_buf, k_fmt_2d, i + 1);
        ui_draw_text_stub(g_dbg_text_buf, 80.0f, ((float)i + 5.0f) * 32.0f, 1, 1.0f, 1.0f);
        for (j = 0; j < 3; j++) {
            sprintf(g_dbg_text_buf, k_fmt_c, g_game_state.score_name[i][j]);
            ui_draw_text_stub(g_dbg_text_buf, ((float)j + 10.0f) * 16.0f, ((float)i + 5.0f) * 32.0f,
                              1, 1.0f, 1.0f);
        }
        sprintf(g_dbg_text_buf, k_fmt_10d, g_game_state.score_value[i]);
        ui_draw_text_stub(g_dbg_text_buf, 320.0f, ((float)i + 5.0f) * 32.0f, 1, 1.0f, 1.0f);
    }
}

void rank_draw_vs_rows(GameObject *p)
{
    int i;

    switch (p->state) {
    case 0:
        p->state++;
        p->sub = 0;
        p->pos.y = 240.0f;
    case 1:
        switch (p->sub) {
        case 0:
            p->sub++;
            switch (p->kind) {
            case 1:
            case 3:
                p->scale.x = p->scale.y = 1.0f;
                p->pos.x = -640.0f;
                break;
            case 0:
                p->scale.x = 1.0f;
                p->scale.y = 2.0f;
                p->pos.x = 640.0f;
                break;
            case 2:
            case 4:
                p->scale.x = p->scale.y = 1.0f;
                p->pos.x = 640.0f;
                break;
            }
            break;
        case 1:
            switch (p->kind) {
            case 1:
            case 3:
                if ((p->pos.x += 10.0f) > 0.0f) {
                    p->pos.x = 0.0f;
                    p->sub++;
                }
                break;
            case 0:
            case 2:
            case 4:
                if ((p->pos.x -= 10.0f) < 0.0f) {
                    p->pos.x = 0.0f;
                    p->sub++;
                }
                break;
            }
            break;
        case 2:
            switch (p->kind) {
            case 0:
                break;
            case 1:
            case 2:
            case 3:
            case 4:
                p->pos.y += 2.0f;
                if (p->pos.y > 500.0f) {
                    p->state++;
                    p->sub = 0;
                }
                break;
            }
            break;
        }
        for (i = 0; i < 3; i++) {
            sprintf(g_dbg_text_buf, k_fmt_c, g_game_state.win_name[p->kind][i]);
            ui_draw_sprite_string((signed char *)g_dbg_text_buf, 2,
                                  p->pos.x + (float)((i + 15) * 32), p->pos.y, p->scale.x,
                                  p->scale.y, 7.0999999f);
        }
        sprintf(g_dbg_text_buf, k_fmt_s_dwins, k_rank_char_names[p->kind], g_game_state.win[p->kind]);
        ui_draw_sprite_string((signed char *)g_dbg_text_buf, 2, p->pos.x + 64.0f, p->pos.y,
                              p->scale.x, p->scale.y, 7.0999999f);
        break;
    default:
        obj_destroy(p);
        break;
    }
}

void rank_start_vs_rows(char kind)
{
    GameObject *p;

    if ((p = obj_create(6, 1, 1, 0)) != 0) {
        p->active = 1;
        p->update = rank_draw_vs_rows;
        p->kind = kind;
    }
}

int rank_screen_vs_ranking(void)
{
    unsigned char *ps;
    short *t;

    ui_draw_text_stub(k_txt_vs_ranking, 160.0f, 96.0f, 2, 1.0f, 2.0f);
    ps = &g_game_work.step[5];
    t = &g_game_work.f1a;
    switch (*ps) {
    case 0:
        (*ps)++;
        g_game_work.f18 = 5;
        g_game_work.f1a = 1;
    case 1:
        if (--g_game_work.f1a == 0) {
            g_game_work.f18--;
            rank_start_vs_rows(g_game_work.f18);
            if (g_game_work.f18 == 1) {
                g_game_work.f1a = 200;
            } else {
                g_game_work.f1a = 60;
            }
            if (g_game_work.f18 == 0) {
                g_game_work.step[5]++;
                g_game_work.f1a = 60;
                game_start_ranking_win_pose(0);
            }
        }
        break;
    case 2:
        if (--*t == 0) {
            g_game_work.step[5]++;
            g_game_work.f1a = 300;
        }
        break;
    case 3:
        if (--*t == 0) {
            g_game_work.step[5]++;
            g_game_work.f1a = 420;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

void attract_ranking_scene_start(void)
{
    int i;
    unsigned char *ps = &g_game_work.step[3];

    switch (*ps) {
    case 0:
        (*ps)++;
        g_game_work.step[4] = 0;
        game_reset_objects();
        bgm_stop_all();
        g_screen_fade_rgb[0] = g_screen_fade_rgb[1] = g_screen_fade_rgb[2] = -1;
        eyecatch_finish();
        g_players[0].slot = 0;
        g_players[0].chara = (!((unsigned char)g_game_work.f138) ? g_game_state.time_chara
                                                                 : g_game_state.win_chara)[0];
        g_players[0].cpu_controlled = 1;
        g_players[0].pad_no = 1;
        g_players[1].slot = 1;
        g_players[1].chara = (unsigned int)(math_rand_float() * 255.0f) % 8;
        g_players[1].cpu_controlled = 1;
        g_players[1].pad_no = (unsigned int)(math_rand_float() * 255.0f) % 2 + 1;
        g_stage_id = g_players[1].chara;
        for (i = 0; i < 2; i++) {
            if (g_players[i].chara == g_players[i].opponent->chara &&
                g_players[i].pad_no == g_players[i].opponent->pad_no) {
                g_players[i].pad_no = (g_players[i].pad_no == 1) ? 2 : 1;
            }
        }
        ui_fade_start(0xFF000000, 0, 0, 15);
        break;
    }
    g_game_work.step[2]++;
    g_game_work.step[3] = 0;
    g_game_work.step[4] = 0;
}

void attract_ranking_scene_step(void)
{
    unsigned char *ps = &g_game_work.step[3];

    switch (*ps) {
    case 0:
        (*ps)++;
        g_game_work.step[4] = 0;
        game_clear_step_counters();
    case 1:
        switch (g_game_work.step[4]) {
        case 0:
            g_game_work.step[4]++;
            g_game_work.step[5] = 0;
            g_game_work.f14 = 150;
        case 1:
            if (--g_game_work.f14 <= 0) {
                g_game_work.step[4] = ((unsigned char)g_game_work.f138) + 2;
                bgm_play_rank();
            }
            break;
        case 2:
            if (rank_screen_time_ranking()) {
                g_game_work.step[4] = 99;
            }
            break;
        case 3:
            if (rank_screen_vs_ranking()) {
                g_game_work.step[4] = 99;
            }
            break;
        default:
            g_game_work.step[3]++;
            g_game_work.step[4] = 0;
            g_game_work.f14 = 16;
            ui_fade_start(0xFF000000, 0, 1, 15);
            break;
        }
        ui_draw_corner_logo();
        game_frame_update();
        break;
    default:
        if (--g_game_work.f14 == 0) {
            g_game_work.step[2]++;
            g_game_work.step[3] = 0;
            g_game_work.step[4] = 0;
        }
        game_frame_update();
        ui_draw_corner_logo();
        break;
    }
}

void attract_ranking_scene_end(void)
{
    g_game_work.step[1] = 0;
    g_game_work.step[2] = 0;
    g_game_work.step[3] = 0;
}

void attract_screen_adx_logo(void)
{
    switch (g_game_work.step[2]) {
    case 0:
        attract_ranking_scene_start();
        break;
    case 1:
        attract_ranking_scene_step();
        break;
    default:
        attract_ranking_scene_end();
        break;
    }
}

void attract_unused_screen_start(void)
{
    GameWork *gw = &g_game_work;
    unsigned char *ps = &gw->step[3];

    switch (*ps) {
    case 0:
        (*ps)++;
        gw->step[4] = 0;
        game_reset_objects();
        bgm_stop_all();
        g_screen_fade_rgb[0] = g_screen_fade_rgb[1] = g_screen_fade_rgb[2] = -1;
        eyecatch_finish();
    }
    gw->step[2]++;
    gw->step[3] = 0;
    gw->step[4] = 0;
}

void attract_unused_screen_wait(void)
{
    GameWork *gw = &g_game_work;
    unsigned char *ps = &gw->step[3];

    switch (*ps) {
    case 0:
        (*ps)++;
        gw->f14 = 300;
    case 1:
        dbg_set_cursor_cell(20, 20);
        dbg_printf(k_txt_adx_logo);
        if (!gw->f14--)
            gw->step[3]++;
        break;
    default:
        gw->step[2]++;
        gw->step[3] = 0;
        gw->step[4] = 0;
        break;
    }
}

void attract_clear_step_counters(void)
{
    g_game_work.step[1] = 0;
    g_game_work.step[2] = 0;
    g_game_work.step[3] = 0;
}

void attract_logo_screen_start(void)
{
    GameWork *gw = &g_game_work;
    unsigned char *ps = &gw->step[3];

    switch (*ps) {
    case 0:
        (*ps)++;
        gw->step[4] = 0;
        obj_system_init();
        g_screen_fade_rgb[0] = g_screen_fade_rgb[1] = g_screen_fade_rgb[2] = -1;
        cam_request_mode(28, 0, 240);
        res_switch_scene(2);
    }
    gw->step[2]++;
    gw->step[3] = gw->step[4] = 0;
}

void attract_logo_screen_draw(void)
{
    logo_screen_update();
    obj_tick_class(5);
    obj_update_matrices_class(5);
}

void attract_logo_screen_wait(void)
{
    GameWork *gw = &g_game_work;
    unsigned char *ps = &gw->step[3];

    switch (*ps) {
    case 0:
        (*ps)++;
        gw->timer = 600;
    case 1:
        attract_logo_screen_draw();
        if (!--gw->timer) {
            gw->step[3]++;
            gw->timer = 16;
            ui_fade_start(0xFF000000, 0, 1, 15);
        }
        break;
    default:
        attract_logo_screen_draw();
        if (!--gw->timer) {
            gw->step[2]++;
            gw->step[3] = 0;
        }
        break;
    }
}

void attract_logo_screen_end(void)
{
    g_game_work.step[1]++;
    g_game_work.step[2] = g_game_work.step[3] = g_game_work.step[4] = 0;
}

void attract_screen_logo(void)
{
    switch (g_game_work.step[2]) {
    case 0:
        attract_logo_screen_start();
        break;
    case 1:
        attract_logo_screen_wait();
        break;
    case 2:
        attract_logo_screen_end();
        break;
    }
}

void attract_title_start(void)
{
    switch (g_game_work.step[3]) {
    case 0:
        g_game_work.step[3]++;
        g_game_work.step[4] = 0;
        obj_system_init();
        bgm_stop_all();
        g_screen_fade_rgb[0] = g_screen_fade_rgb[1] = g_screen_fade_rgb[2] = -1;
        fxslot_setup_scene_lights(3, 0);
        res_switch_scene(10);
        res_load_title_sound_noop(0);
        cam_request_mode(28, 0, 240);
        ui_fade_start(0xFF000000, 0, 0, 15);
        break;
    }
    g_game_work.step[2]++;
    g_game_work.step[3] = 0;
}

void attract_title_draw(void)
{
    demo_attract_main();
    obj_tick_class(5);
    obj_update_matrices_class(5);
}

void attract_fade_step_timer(void)
{
    switch (g_game_work.step[3]) {
    case 0:
        g_game_work.step[3]++;
        g_game_work.f14 = 16;
        ui_fade_start(0xFF000000, 0, 1, 15);
        break;
    }
    if (--g_game_work.f14 == 0) {
        g_game_work.step[1]++;
        g_game_work.step[2] = 0;
        g_game_work.step[3] = 0;
    }
}

void attract_title_screen(void)
{
    switch (g_game_work.step[2]) {
    case 0:
        attract_title_start();
        break;
    case 1:
        attract_title_draw();
        break;
    default:
        attract_fade_step_timer();
        break;
    }
}

void attract_setup_demo_round(void)
{
    int i;
    unsigned char *ps = &g_game_work.step[3];

    switch (*ps) {
    case 0:
        (*ps)++;
        g_game_work.step[4] = 0;
        game_reset_objects();
        bgm_stop_all();
        g_screen_fade_rgb[0] = g_screen_fade_rgb[1] = g_screen_fade_rgb[2] = -1;
        eyecatch_finish();
        g_game_work.f138 ^= 1;
        g_players[0].slot = 0;
        g_players[0].chara = (!((unsigned char)g_game_work.f138) ? g_game_state.time_chara
                                                                 : g_game_state.win_chara)[0];
        g_players[0].pad_no = g_players[0].cpu_controlled = 1;
        g_players[1].slot = 1;
        g_players[1].chara = (unsigned int)(math_rand_float() * 255.0f) % 8;
        g_players[1].cpu_controlled = 1;
        g_players[1].pad_no = (unsigned int)(math_rand_float() * 255.0f) % 2 + 1;
        g_stage_id = g_players[1].chara;
        for (i = 0; i < 2; i++) {
            Fighter *opp = g_players[i].opponent;
            if (g_players[i].chara == opp->chara && g_players[i].pad_no == opp->pad_no) {
                g_players[i].pad_no = (g_players[i].pad_no == 1) ? 2 : 1;
            }
        }
        ui_fade_start(0xFF000000, 0, 0, 15);
        break;
    }
    g_game_work.step[2]++;
    g_game_work.step[3] = 0;
    g_game_work.step[4] = 0;
}

void attract_ranking_step(void)
{
    unsigned char *ps = &g_game_work.step[3];

    switch (*ps) {
    case 0:
        (*ps)++;
        g_game_work.step[4] = 0;
        g_game_work.f14 = 1800;
        game_clear_step_counters();
    case 1:
        if (((unsigned int)g_game_work.frame) & 16) {
            attract_draw_press_start();
        }
        ui_draw_corner_logo();
        game_frame_update();
        if (--g_game_work.f14 == 0) {
            g_game_work.step[3]++;
            g_game_work.step[4] = 0;
            bgm_stop_streams();
            bgm_play_rank();
            cam_reset_shake(0, 0, 99, 0);
        }
        break;
    case 2:
        switch (g_game_work.step[4]) {
        case 0:
            g_game_work.step[5] = 0;
            g_game_work.step[4] = ((unsigned char)g_game_work.f138) + 1;
            break;
        case 1:
            if (rank_screen_time_ranking()) {
                g_game_work.step[4] = 3;
            }
            break;
        case 2:
            if (rank_screen_vs_ranking()) {
                g_game_work.step[4] = 3;
            }
            break;
        default:
            (*ps)++;
            g_game_work.step[4] = 0;
            g_game_work.f14 = 16;
            ui_fade_start(0xFF000000, 0, 1, 15);
            break;
        }
        ui_draw_corner_logo();
        game_frame_update();
        break;
    default:
        if (--g_game_work.f14 == 0) {
            g_game_work.step[2]++;
            g_game_work.step[3] = 0;
            g_game_work.step[4] = 0;
        }
        game_frame_update();
        ui_draw_corner_logo();
        break;
    }
}

void attract_urls_end(void)
{
    g_game_work.step[1] = 0;
    g_game_work.step[2] = 0;
    g_game_work.step[3] = 0;
}

void attract_screen_urls(void)
{
    switch (g_game_work.step[2]) {
    case 0:
        attract_setup_demo_round();
        break;
    case 1:
        attract_ranking_step();
        break;
    default:
        attract_urls_end();
        break;
    }
    if (g_region_variant == 0) {
        ui_draw_text_stub(k_txt_http_www_powerstone_com, 64.0f, 416.0f, 1, 1.0f, 1.0f);
    } else {
        ui_draw_text_stub(k_txt_http_www_capcom_com, 64.0f, 416.0f, 1, 1.0f, 1.0f);
    }
}

void attract_press_start_screen(void)
{
    switch (g_game_work.step[2]) {
    case 0:
        g_game_work.step[2]++;
        g_game_work.step[3] = 0;
        fxslot_setup_scene_lights(3, 0);
        g_screen_fade_rgb[0] = g_screen_fade_rgb[1] = g_screen_fade_rgb[2] = -1;
        bgm_stop_streams();
        snd_stop_port(0);
        snd_stop_port(2);
        snd_stop_port(1);
        snd_stop_port(1);
        snd_stop_port(2);
        snd_stop_port(3);
        snd_stop_port(4);
        res_switch_scene(2);
        cam_request_mode(28, 0, 240);
    case 1:
        logo_screen_update();
        obj_tick_class(5);
        obj_update_matrices_class(5);
        break;
    }
    if (((unsigned int)g_game_work.frame) & 16) {
        attract_press_start_noop_stub_a();
    }
    if (thunk_attract_check_start_button()) {
        bgm_stop_all();
        snd_play_side_se(0, 67);
    }
    attract_press_start_noop_stub_b();
}

int attract_check_start_button(void)
{
    int i;
    int ret = 0;

    for (i = 0; i < 2; i++) {
        if ((g_pad_state[0].trig & 8) || (g_pad_state[1].trig & 8)) {
            g_game_work.step[0] = 2;
            g_game_work.step[1] = g_game_work.step[2] = 0;
            ret = 1;
            if (g_game_work.f36) {
                break;
            }
        }
    }
    return ret;
}

int thunk_attract_check_start_button(void)
{
    return attract_check_start_button();
}

void attract_draw_text_item(int idx)
{
    ui_draw_text_stub(k_attract_text_items[idx].str, k_attract_text_items[idx].x * 16.0f,
                      k_attract_text_items[idx].y * 16.0f, 0, 1.0f, 1.0f);
}

void attract_draw_press_start(void)
{
    attract_draw_text_item(0);
}

void attract_press_start_noop_stub_a(void)
{
}

void attract_press_start_noop_stub_b(void)
{
}
