/* @unit 0c0cfe04-0c0d24ec @data 0c154360-0c154390 -macsave=1 -extra=a=400 */
#include "game/game.h"

typedef struct {
    char m[4];
} ModelBank;
typedef struct {
    unsigned char active;
    char visible; /* 0x01 */
    char p2;
    signed char id; /* 0x03 */
    signed char kind; /* 0x04 */
    char p5[3];
    signed char f8;
    char p9[0x20 - 9];
    Vec3 pos; /* 0x20 */
    Rot3 rot; /* 0x2C */
    char p38[0x101 - 0x38];
    unsigned char f101;
    unsigned char f102;
    char p103[0x718C - 0x103];
    int f718c;
    int f7190;
    int f7194;
    char p7198[0x719E - 0x7198];
    short frame; /* 0x719E */
    char p71a0[0x71A8 - 0x71A0];
    char f71a8;
    char f71a9;
    char p71aa[0x71EC - 0x71AA];
    char f71ec;
    char p71ed[0x71F1 - 0x71ED];
    signed char form; /* 0x71F1 */
    char p71f2[0x72D0 - 0x71F2];
} Pl;
typedef struct {
    signed char step;
    signed char mode; /* 0x01 */
    signed char menu; /* 0x02 */
    signed char item; /* 0x03 */
    signed char target; /* 0x04 */
    signed char slot; /* 0x05 */
    signed char kind; /* 0x06 */
    signed char form; /* 0x07 */
    signed char bank_no; /* 0x08 */
    signed char motion; /* 0x09 */
    signed char fa;
    char pb;
    int param; /* 0x0C */
    char p10[4];
    unsigned char delay; /* 0x14 */
    unsigned char paused; /* 0x15 */
    unsigned char count[1]; /* 0x16 */
    unsigned char f17;
    char p18[4];
    Pl *pl; /* 0x1C */
    union {
        Pl *pl;
        GameObject *obj;
    } work[3]; /* 0x20 */
    char p2c[0x44 - 0x2C];
    int held; /* 0x44 */
    int pad; /* 0x48 */
    char p4c[0x64 - 0x4C];
    short f64;
    char p66[2];
    short f68;
    char p6a[0x9C - 0x6A];
    unsigned short model; /* 0x9C */
    unsigned char stage; /* 0x9E */
    char p9f;
    unsigned short table; /* 0xA0 */
    short frame; /* 0xA2 */
    short bank; /* 0xA4 */
    char pa6[2];
} DbgEdit;
typedef struct {
    char p0[4];
    signed char id;
    char p5[0x44 - 5];
    int f44;
    int f48;
    char p4c[0x54 - 0x4C];
    short f54;
    short f56;
    char p58[0x64 - 0x58];
    unsigned short f64;
    short f66;
    unsigned short f68;
} Menu;
typedef struct {
    unsigned short n;
    unsigned short pad[2];
    unsigned short m;
} MenuMax;
#define MAX_N(i) (((MenuMax *)&k_dbgedit_hit_max_values[i])->n)
#define MAX_M(i) (((MenuMax *)&k_dbgedit_hit_max_values[i])->m)
typedef struct {
    signed char f0;
    signed char f1;
    unsigned short f2;
} HitEntry;
typedef struct Menu_4 Menu_4;
struct Menu_4 {
    char p0[0x44 - 0x0];
    int f44; /* 0x0044 */
    int f48; /* 0x0048 */
    char p4c[0x56 - 0x4C];
    unsigned short f56; /* 0x0056 */
    char p58[0x64 - 0x58];
    unsigned short f64; /* 0x0064 */
    char p66[0x80 - 0x66];
    unsigned short f80; /* 0x0080 */
    char p82[0x84 - 0x82];
    unsigned short f84; /* 0x0084 */
    unsigned short f86; /* 0x0086 */
    char p88[0x8C - 0x88];
    HitEntry *f8c; /* 0x008C */
    unsigned short *f90; /* 0x0090 */
    char p94[0x9A - 0x94];
    unsigned short f9a; /* 0x009A */
    char p9c[0xA0 - 0x9C];
    unsigned short fa0; /* 0x00A0 */
};
typedef struct {
    char p0[4];
    signed char f4;
    char p5[0x44 - 5];
    int f44;
    int f48;
    char p4c[0x54 - 0x4C];
    unsigned short f54;
    unsigned short f56;
    char p58[0x64 - 0x58];
    unsigned short f64;
    char p66[2];
    unsigned short f68;
    char p6a[2];
    HitEntry *f6c;
    HitEntry *f70;
    char p74[0x80 - 0x74];
    unsigned short f80;
    unsigned short f82;
    unsigned short f84;
    unsigned short f86;
    unsigned short f88;
    unsigned short f8a;
    HitEntry *f8c;
    unsigned short *f90;
    short *f94;
    unsigned short f98;
    unsigned short f9a;
    char p9c[0xA0 - 0x9C];
    unsigned short fa0;
} DbgObj;
extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, short);
extern void obj_set_record(GameObject *, int);
extern char g_res_stage_b[];
extern StagePos g_stage_obj_pos_tbl[10];
extern char g_res_kyoutsuu[];
extern char g_dbg_text_buf[];
extern char k_fmt_03d[];
extern char k_txt_object_number[];
extern char k_txt_stage_number[];
extern int sprintf(char *, char *, ...);
extern void dbg_print_at(char *, float, float, int, float, float);
extern void res_stage_release(void);
extern void res_stage_load(char);
extern int hit_load_object_table(void);
extern unsigned short k_dbgedit_hit_max_values[];
extern unsigned short *g_hit_table_desc[][8];
extern unsigned short k_dbgedit_hit_row_widths_a[];
extern unsigned short k_dbgedit_hit_entry_limits[6][3];
extern unsigned short k_dbgedit_hit_row_widths_b[];
extern unsigned short k_dbgedit_hit_step_sizes[][3];
typedef int (*DbgFunc)(DbgObj *);
typedef struct {
    DbgFunc f[3][4];
} DbgFuncTab;
extern DbgFuncTab k_dbgedit_hit_handlers;

extern Pl g_players[2];
extern DbgEdit g_dbgedit_work[2];
extern PadButtons g_pad_buttons[2];
extern CamRecord g_cam_records[];
extern unsigned char g_debug_scene_step[];
extern Rot3 g_dbgedit_player_rot[2];
extern unsigned short k_dbgedit_player_tables[];
extern ResModel g_spr_bank_player_fx[];
extern void fxslot_setup_scene_lights(signed char a, signed char b);
extern void res_pl_textures_release_all(void);
extern void game_reset_objects(void);
extern void *memset(void *, int, unsigned int);
extern void thunk_hit_load_object_table(void);
extern void obj_tick_class(int);
extern void obj_update_matrices_class(int);
extern void draw_world(void);
extern void ui_sprite_queue_flush(void);
extern void fxslot_update_all(void);
extern void testmode_check_exit_combo(void);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void nlSelectMatrixStack(int);
extern void nlUnitMatrix(void);
extern void nlLookAt(Vec3 *, Vec3 *, int);
extern void thunk_res_pl_textures_release_all(void);
extern void res_load_players_for_debug(void);
extern void pl_init_player_record(char);
extern void pl_start_motion(Fighter *, int, int);
extern signed char pl_step_motion(Fighter *);
extern void pl_reset_model_parts(Fighter *);
extern void res_player_entries_release_all(void);
extern int res_load_pl_effect(char, char);
extern int hit_load_player_table(char, char);
extern void dbgedit_player_load_noop_stub_a(signed char slot, signed char kind);
extern int dbgedit_player_load_noop_stub_b(void);
extern void dbgkey_update_pad_repeat(DbgEdit *);
extern void dbgedit_draw_hit_shapes(DbgEdit *);
extern void dbgedit_draw_noop_stub(DbgEdit *);
extern void dbgkey_draw_info(DbgEdit *);
extern void dbgatk_edit_params(DbgEdit *);
extern void pl_blend_motion_pose(Fighter *);
extern void pl_build_model_matrix(Fighter *);
extern void pl_sway_update(Fighter *);
extern char k_txt_player[];
extern char k_txt_shell[];
extern char k_txt_set_b[];
extern char k_txt_char_mode[];
extern char k_txt_edit_mode[];
extern char k_txt_menu_mode[];
extern char k_txt_cursor_work_player[];
extern char k_txt_work_change_a[];
extern char k_txt_player_change_a[];
extern char k_txt_save_a[];
extern char k_txt_lode[];
extern char k_txt_work_change_b[];
extern char k_txt_player_work[];
extern char k_txt_player_shell_work[];
extern char k_txt_set_work[];
extern char k_txt_player_change_b[];
extern char k_txt_roket[];
extern char k_txt_samurai[];
extern char k_txt_jack[];
extern char k_txt_tyuugoku[];
extern char k_txt_gunrock[];
extern char k_txt_jeronimo[];
extern char k_txt_geinin[];
extern char k_txt_arabu[];
extern char k_txt_kaizoku[];
extern char k_txt_boss[];
extern char k_txt_save_b[];
extern char k_txt_load[];
extern char k_txt_cursor_attack_edit[];
extern char k_txt_player_number[];
void dbgedit_init_camera(void);
void dbgedit_update_camera(void);
void dbgedit_set_start_positions(GameObject *o);
void dbgedit_spawn_player_tasks(DbgEdit *e);
void dbgedit_draw_editor_screen(signed char slot);
void dbgedit_work_player_menu(DbgEdit *e);
void dbgedit_update_player_editor(DbgEdit *e);
void dbgedit_edit_player_params(DbgEdit *e);
void dbgedit_select_player_object(DbgEdit *o);
void dbgedit_select_stage_object(DbgEdit *m);
void dbgedit_hit_update(DbgObj *p);

void dbgedit_update(void)
{
    signed char i;

    switch (g_debug_scene_step[0]) {
    case 0:
        fxslot_setup_scene_lights(0, 0);
        res_pl_textures_release_all();
        g_players[0].f8 = 0;
        g_players[1].f8 = 0;
        g_debug_scene_step[0]++;
        game_reset_objects();
        memset(&g_dbgedit_work[0], 0, sizeof(DbgEdit));
        memset(&g_dbgedit_work[1], 0, sizeof(DbgEdit));
        thunk_hit_load_object_table();
        dbgedit_init_camera();
    case 1:
        dbgedit_update_camera();
        for (i = 0; i < 2; i++) {
            dbgedit_draw_editor_screen(i);
        }
        obj_tick_class(2);
        obj_tick_class(1);
        obj_tick_class(5);
        obj_update_matrices_class(2);
        obj_update_matrices_class(1);
        obj_update_matrices_class(5);
        draw_world();
        ui_sprite_queue_flush();
        break;
    }
    fxslot_update_all();
    testmode_check_exit_combo();
}

void dbgedit_init_camera(void)
{
    g_cam_records[0].dist[0] = 400.0f;
    g_cam_records[0].yaw[0] = 0x4000;
}

void dbgedit_update_camera(void)
{
    if (((int)g_pad_buttons[0].cur) & 0x10000) {
        if (((int)g_pad_buttons[0].cur) & 1) {
            g_cam_records[0].dist[0] += 10.0f;
        } else if (((int)g_pad_buttons[0].cur) & 0x200) {
            g_cam_records[0].dist[0] -= 10.0f;
        }
    }
    if (((int)g_pad_buttons[0].cur) & 0x400) {
        if (((int)g_pad_buttons[0].cur) & 1) {
            g_cam_records[0].yaw[0] += 0x100;
            g_cam_records[0].yaw[0] = (unsigned short)g_cam_records[0].yaw[0];
        } else if (((int)g_pad_buttons[0].cur) & 0x200) {
            g_cam_records[0].yaw[0] -= 0x100;
            g_cam_records[0].yaw[0] = (unsigned short)g_cam_records[0].yaw[0];
        }
    }
    g_cam_records[0].look[1].x = (g_players[0].pos.x + g_players[1].pos.x) / 2.0f;
    g_cam_records[0].look[1].z = (g_players[0].pos.z + g_players[1].pos.z) / 2.0f;
    g_cam_records[0].look[1].y = 100.0f;
    g_cam_records[0].eye[1].x =
        g_cam_records[0].look[1].x +
        g_cam_records[0].dist[0] * math_cos_angle16(g_cam_records[0].yaw[0]);
    g_cam_records[0].eye[1].z =
        g_cam_records[0].look[1].z +
        g_cam_records[0].dist[0] * math_sin_angle16(g_cam_records[0].yaw[0]);
    g_cam_records[0].eye[1].y = g_cam_records[0].look[1].y;
    nlSelectMatrixStack(2);
    nlUnitMatrix();
    nlLookAt(&g_cam_records[0].eye[1], &g_cam_records[0].look[1], 0);
    nlSelectMatrixStack(1);
}

void dbgedit_set_start_positions(GameObject *o)
{
    Vec3 pos[2] = {{-70.0f, 0.0f, 0.0f}, {70.0f, 0.0f, 0.0f}};
    Rot3 rot[2] = {{0, 0x4000, 0}, {0, 0xC000, 0}};

    o->pos = pos[o->slot];
    o->rot = rot[o->slot];
}

void dbgedit_player_task(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 120;
        break;
    case 1:
        break;
    }
}

void dbgedit_player_task_noop_stub(GameObject *o, int model)
{
}

void dbgedit_spawn_player_tasks(DbgEdit *e)
{
    GameObject *o;

    g_players[e->slot].f71ec = 1;
    thunk_res_pl_textures_release_all();
    res_load_players_for_debug();
    pl_init_player_record(e->slot);
    fxslot_setup_scene_lights(0, 0);
    dbgedit_set_start_positions((GameObject *)&g_players[e->slot]);
    pl_start_motion((Fighter *)&g_players[e->slot], g_dbgedit_work[e->slot].bank_no,
                    g_dbgedit_work[e->slot].motion);
    g_players[e->slot].f7194 = g_players[e->slot].f718c;
    g_players[e->slot].f7190 = g_players[e->slot].f718c;
    e->work[0].pl = &g_players[e->slot];
    if ((o = obj_create(1, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 0;
        o->slot = e->slot;
        o->flags = 15;
        o->prio = 25;
        o->update = dbgedit_player_task;
        o->state = 0;
        o->sub = 0;
        o->pos.x = 0.0f;
        o->pos.y = 0.0f;
        o->pos.z = 0.0f;
        dbgedit_set_start_positions(o);
        o->rot.x = 0;
        o->rot.y = 0;
        o->rot.z = 0;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
        obj_part_set_model(o->part[0], g_spr_bank_player_fx, 0);
    }
    e->work[1].obj = o;
    if ((o = obj_create(2, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 0;
        o->slot = e->slot;
        o->flags = 15;
        o->prio = 25;
        o->update = dbgedit_player_task;
        o->state = 0;
        o->sub = 0;
        dbgedit_set_start_positions(o);
        o->rot.x = 0;
        o->rot.y = 0;
        o->rot.z = 0;
        dbgedit_player_task_noop_stub(o, e->model);
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        obj_part_set_model(o->part[0], &g_res_stage_b, e->model);
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
    }
    e->work[2].obj = o;
    e->pl = e->work[0].pl;
    e->kind = e->pl->kind;
}

void dbgedit_draw_editor_screen(signed char slot)
{
    DbgEdit *e = &g_dbgedit_work[slot];
    float x;

    switch (e->step) {
    case 0:
        e->step++;
        e->kind = 0;
        e->form = 0;
        e->bank_no = 0;
        e->motion = 0;
        e->fa = 0;
        e->param = 0;
        e->target = 0;
        e->delay = 0;
        e->paused = 0;
        e->count[0] = 0;
        e->f17 = 0;
        e->slot = slot;
        e->model = 0;
        if (!slot) {
            res_stage_release();
            if (0U) {
                sprintf(g_dbg_text_buf, k_txt_player);
            }
            res_stage_load(g_dbgedit_work[slot].stage);
        }
        res_load_pl_effect(0, g_players[0].kind);
        dbgedit_spawn_player_tasks(e);
    case 1:
        dbgkey_update_pad_repeat(&g_dbgedit_work[slot]);
        switch (g_dbgedit_work[slot].target) {
        case 0:
            sprintf(g_dbg_text_buf, k_txt_player);
            dbg_print_at(g_dbg_text_buf, (slot * 30 + 20) * 8, 0.0f, 7, 8.0f, 8.0f);
            break;
        case 1:
            sprintf(g_dbg_text_buf, k_txt_shell);
            dbg_print_at(g_dbg_text_buf, (slot * 30 + 20) * 8, 0.0f, 7, 8.0f, 8.0f);
            break;
        case 2:
            sprintf(g_dbg_text_buf, k_txt_set_b);
            dbg_print_at(g_dbg_text_buf, (slot * 30 + 20) * 8, 0.0f, 7, 8.0f, 8.0f);
            break;
        }
        x = (slot * 30 + 10) * 8;
        switch (e->mode) {
        case 0:
            sprintf(g_dbg_text_buf, k_txt_char_mode);
            dbg_print_at(g_dbg_text_buf, x, 0.0f, 7, 8.0f, 8.0f);
            if (((int)g_pad_buttons[slot].press) & 8) {
                e->mode++;
            } else {
                switch (e->target) {
                case 0:
                    dbgedit_edit_player_params(&g_dbgedit_work[slot]);
                    break;
                case 1:
                    dbgedit_select_player_object(&g_dbgedit_work[slot]);
                    break;
                case 2:
                    dbgedit_select_stage_object(&g_dbgedit_work[slot]);
                    break;
                }
            }
            e->f64 = g_players[slot].f101;
            e->f68 = g_players[slot].f102;
            dbgedit_draw_hit_shapes(&g_dbgedit_work[slot]);
            dbgkey_draw_info(&g_dbgedit_work[slot]);
            break;
        case 1:
            sprintf(g_dbg_text_buf, k_txt_edit_mode);
            dbg_print_at(g_dbg_text_buf, x, 0.0f, 7, 8.0f, 8.0f);
            if (((int)g_pad_buttons[slot].press) & 8) {
                e->mode++;
                e->menu = 0;
                e->pl->visible = 0;
            } else {
                dbgedit_update_player_editor(&g_dbgedit_work[slot]);
            }
            dbgedit_draw_hit_shapes(&g_dbgedit_work[slot]);
            dbgedit_draw_noop_stub(&g_dbgedit_work[slot]);
            dbgkey_draw_info(&g_dbgedit_work[slot]);
            dbgatk_edit_params(&g_dbgedit_work[slot]);
            break;
        case 2:
            sprintf(g_dbg_text_buf, k_txt_menu_mode);
            dbg_print_at(g_dbg_text_buf, x, 0.0f, 7, 8.0f, 8.0f);
            if (((int)g_pad_buttons[slot].press) & 8) {
                e->mode = 0;
                e->pl->visible = 1;
            } else {
                dbgedit_work_player_menu(&g_dbgedit_work[slot]);
            }
            break;
        }
        pl_blend_motion_pose((Fighter *)&g_players[slot]);
        pl_build_model_matrix((Fighter *)&g_players[slot]);
        pl_sway_update((Fighter *)&g_players[slot]);
        break;
    }
}

void dbgedit_work_player_menu(DbgEdit *e)
{
    switch (e->menu) {
    case 0:
        sprintf(g_dbg_text_buf, k_txt_cursor_work_player);
        dbg_print_at(g_dbg_text_buf, (e->slot * 30 + 10) * 8, (e->item + 15) * 8, 7, 8.0f, 8.0f);
        sprintf(g_dbg_text_buf, k_txt_work_change_a);
        dbg_print_at(g_dbg_text_buf, (e->slot * 30 + 12) * 8, 120.0f, 7, 8.0f, 8.0f);
        sprintf(g_dbg_text_buf, k_txt_player_change_a);
        dbg_print_at(g_dbg_text_buf, (e->slot * 30 + 12) * 8, 128.0f, 7, 8.0f, 8.0f);
        sprintf(g_dbg_text_buf, k_txt_save_a);
        dbg_print_at(g_dbg_text_buf, (e->slot * 30 + 12) * 8, 136.0f, 7, 8.0f, 8.0f);
        sprintf(g_dbg_text_buf, k_txt_lode);
        dbg_print_at(g_dbg_text_buf, (e->slot * 30 + 12) * 8, 144.0f, 7, 8.0f, 8.0f);
        if (e->pad & 0x10) {
            if (--e->item < 0) {
                e->item = 3;
            }
        } else if (e->pad & 0x20) {
            if (++e->item > 3) {
                e->item = 0;
            }
        }
        if (e->pad & 4) {
            e->menu++;
        }
        break;
    case 1:
        switch (e->item) {
        case 0:
            sprintf(g_dbg_text_buf, k_txt_work_change_b);
            dbg_print_at(g_dbg_text_buf, (e->slot * 30 + 12) * 8, 120.0f, 7, 8.0f, 8.0f);
            sprintf(g_dbg_text_buf, k_txt_cursor_work_player);
            dbg_print_at(g_dbg_text_buf, (e->slot * 30 + 10) * 8, (e->target + 17) * 8, 7, 8.0f,
                         8.0f);
            sprintf(g_dbg_text_buf, k_txt_player_work);
            dbg_print_at(g_dbg_text_buf, (e->slot * 30 + 12) * 8, 136.0f, 7, 8.0f, 8.0f);
            sprintf(g_dbg_text_buf, k_txt_player_shell_work);
            dbg_print_at(g_dbg_text_buf, (e->slot * 30 + 12) * 8, 144.0f, 7, 8.0f, 8.0f);
            sprintf(g_dbg_text_buf, k_txt_set_work);
            dbg_print_at(g_dbg_text_buf, (e->slot * 30 + 12) * 8, 152.0f, 7, 8.0f, 8.0f);
            if (e->pad & 0x10) {
                if (--e->target < 0) {
                    e->target = 2;
                }
            }
            if (e->pad & 0x20) {
                if (++e->target > 2) {
                    e->target = 0;
                }
            }
            e->table = k_dbgedit_player_tables[e->target + e->slot * 3];
            e->pl->visible = 0;
            e->pl = e->work[e->target].pl;
            e->pl->visible = 1;
            if (e->pad & 4) {
                e->menu = 0;
            }
            break;
        case 1:
            if (e->target == 2) {
                dbgedit_select_stage_object(e);
            } else {
                sprintf(g_dbg_text_buf, k_txt_player_change_b);
                dbg_print_at(g_dbg_text_buf, (e->slot * 30 + 12) * 8, 120.0f, 7, 8.0f, 8.0f);
                sprintf(g_dbg_text_buf, k_txt_cursor_work_player);
                dbg_print_at(g_dbg_text_buf, (e->slot * 30 + 10) * 8, (e->kind + 17) * 8, 7, 8.0f,
                             8.0f);
                sprintf(g_dbg_text_buf, k_txt_roket);
                dbg_print_at(g_dbg_text_buf, (e->slot * 30 + 12) * 8, 136.0f, 7, 8.0f, 8.0f);
                sprintf(g_dbg_text_buf, k_txt_samurai);
                dbg_print_at(g_dbg_text_buf, (e->slot * 30 + 12) * 8, 144.0f, 7, 8.0f, 8.0f);
                sprintf(g_dbg_text_buf, k_txt_jack);
                dbg_print_at(g_dbg_text_buf, (e->slot * 30 + 12) * 8, 152.0f, 7, 8.0f, 8.0f);
                sprintf(g_dbg_text_buf, k_txt_tyuugoku);
                dbg_print_at(g_dbg_text_buf, (e->slot * 30 + 12) * 8, 160.0f, 7, 8.0f, 8.0f);
                sprintf(g_dbg_text_buf, k_txt_gunrock);
                dbg_print_at(g_dbg_text_buf, (e->slot * 30 + 12) * 8, 168.0f, 7, 8.0f, 8.0f);
                sprintf(g_dbg_text_buf, k_txt_jeronimo);
                dbg_print_at(g_dbg_text_buf, (e->slot * 30 + 12) * 8, 176.0f, 7, 8.0f, 8.0f);
                sprintf(g_dbg_text_buf, k_txt_geinin);
                dbg_print_at(g_dbg_text_buf, (e->slot * 30 + 12) * 8, 184.0f, 7, 8.0f, 8.0f);
                sprintf(g_dbg_text_buf, k_txt_arabu);
                dbg_print_at(g_dbg_text_buf, (e->slot * 30 + 12) * 8, 192.0f, 7, 8.0f, 8.0f);
                sprintf(g_dbg_text_buf, k_txt_kaizoku);
                dbg_print_at(g_dbg_text_buf, (e->slot * 30 + 12) * 8, 200.0f, 7, 8.0f, 8.0f);
                sprintf(g_dbg_text_buf, k_txt_boss);
                dbg_print_at(g_dbg_text_buf, (e->slot * 30 + 12) * 8, 208.0f, 7, 8.0f, 8.0f);
                if (e->pad & 0x10) {
                    if (--e->kind < 0) {
                        e->kind = 10;
                    }
                } else if (e->pad & 0x20) {
                    if (++e->kind > 10) {
                        e->kind = 0;
                    }
                }
            }
            if (e->pad & 4) {
                e->menu = 0;
                thunk_res_pl_textures_release_all();
                res_load_players_for_debug();
                e->pl->kind = e->kind;
                thunk_res_pl_textures_release_all();
                res_load_players_for_debug();
                pl_init_player_record(e->slot);
                fxslot_setup_scene_lights(0, 0);
                e->form = 0;
                dbgedit_set_start_positions((GameObject *)e->pl);
                pl_start_motion((Fighter *)e->pl, e->bank_no, e->motion);
            } else if (e->pad & 2) {
                e->menu = 0;
            }
            break;
        case 2:
            sprintf(g_dbg_text_buf, k_txt_save_b);
            dbg_print_at(g_dbg_text_buf, (e->slot * 30 + 12) * 8, 120.0f, 7, 8.0f, 8.0f);
            if (e->target == 2) {
                dbgedit_player_load_noop_stub_b();
                hit_load_object_table();
            } else {
                dbgedit_player_load_noop_stub_a(e->slot, e->kind);
                hit_load_player_table(e->slot, e->kind);
            }
            e->menu = 0;
            e->item = 0;
            break;
        case 3:
            sprintf(g_dbg_text_buf, k_txt_load);
            dbg_print_at(g_dbg_text_buf, (e->slot * 30 + 12) * 8, 120.0f, 7, 8.0f, 8.0f);
            if (e->target == 2) {
                hit_load_object_table();
            } else {
                hit_load_player_table(e->slot, e->kind);
            }
            e->menu = 0;
            e->item = 0;
            break;
        }
        break;
    }
}

void dbgedit_update_player_editor(DbgEdit *e)
{
    if (((int)g_pad_buttons[e->slot].cur) & 0) {
        switch (e->frame) {
        case 0:
            pl_start_motion((Fighter *)e->pl, e->bank_no, e->motion);
            dbgedit_set_start_positions((GameObject *)e->pl);
            break;
        case 1:
            if (pl_step_motion((Fighter *)e->pl) == 64) {
                e->frame = g_players[e->slot].frame;
            }
            break;
        }
        if (((int)g_pad_buttons[0].press) & 0x20) {
            if (pl_step_motion((Fighter *)e->pl) == 64) {
                e->frame = g_players[e->slot].frame;
            }
        }
    } else if (((int)g_pad_buttons[e->slot].cur) & 1) {
        dbgedit_edit_player_params(e);
    } else {
        dbgedit_hit_update((DbgObj *)e);
    }
}

void dbgedit_edit_player_params(DbgEdit *e)
{
    signed char slot = e->slot;
    Pl *pl = &g_players[slot];
    int d;
    signed char m;

    if (e->pad & 0x10) {
        g_dbgedit_work[slot].param--;
    }
    if (e->pad & 0x20) {
        g_dbgedit_work[slot].param++;
    }
    g_dbgedit_work[slot].param &= 3;
    sprintf(g_dbg_text_buf, k_txt_cursor_attack_edit);
    dbg_print_at(g_dbg_text_buf, (e->slot * 30 + 8) * 8, (g_dbgedit_work[slot].param + 3) * 8, 7,
                 8.0f, 8.0f);
    if (e->pad & 0xC0) {
        e->frame = 0;
        d = e->pad & 0x40 ? -1 : 1;
        switch (g_dbgedit_work[slot].param) {
        case 0:
            g_dbgedit_work[slot].kind += d;
            if (g_dbgedit_work[slot].kind < 0) {
                g_dbgedit_work[slot].kind = 10;
            }
            if (g_dbgedit_work[slot].kind > 10) {
                g_dbgedit_work[slot].kind = 0;
            }
            thunk_res_pl_textures_release_all();
            res_load_players_for_debug();
            pl->kind = g_dbgedit_work[slot].kind;
            thunk_res_pl_textures_release_all();
            res_load_players_for_debug();
            pl_init_player_record(slot);
            ((void (*)(int, int))fxslot_setup_scene_lights)(0, 0);
            g_dbgedit_work[slot].form = 0;
            dbgedit_set_start_positions((GameObject *)pl);
            pl_start_motion((Fighter *)pl, g_dbgedit_work[slot].bank_no, g_dbgedit_work[slot].motion);
            break;
        case 1:
            g_dbgedit_work[slot].form += d;
            g_dbgedit_work[slot].form &= 1;
            pl->form = g_dbgedit_work[slot].form;
            pl_reset_model_parts((Fighter *)pl);
            break;
        case 2:
            g_dbgedit_work[slot].bank_no += d;
            if (g_dbgedit_work[slot].bank_no < 0) {
                g_dbgedit_work[slot].bank_no = 4;
            }
            if (g_dbgedit_work[slot].bank_no > 4) {
                g_dbgedit_work[slot].bank_no = 0;
            }
            pl_start_motion((Fighter *)pl, g_dbgedit_work[slot].bank_no, g_dbgedit_work[slot].motion);
            pl->f71a8 = pl->f71a9 = 1;
            dbgedit_set_start_positions((GameObject *)pl);
            break;
        case 3:
            g_dbgedit_work[slot].motion += d;
            m = g_dbgedit_work[slot].motion;
            pl_start_motion((Fighter *)pl, g_dbgedit_work[slot].bank_no, m);
            pl->f71a8 = pl->f71a9 = 1;
            dbgedit_set_start_positions((GameObject *)pl);
            break;
        }
    }
    if (e->pad & 4) {
        pl_start_motion((Fighter *)pl, g_dbgedit_work[slot].bank_no, g_dbgedit_work[slot].motion);
        pl->f71a8 = pl->f71a9 = 1;
        g_dbgedit_player_rot[pl->id] = pl->rot;
        dbgedit_set_start_positions((GameObject *)pl);
        pl->rot = g_dbgedit_player_rot[pl->id];
        e->frame = 0;
    }
    if (e->pad & 0x400) {
        g_dbgedit_work[slot].paused++;
        g_dbgedit_work[slot].paused &= 1;
    }
    if (e->pad & 0) {
        g_dbgedit_work[slot].delay++;
        g_dbgedit_work[slot].delay &= 3;
    }
    if (e->pad & 2) {
        pl->rot.y += 0x2000;
        pl->rot.y &= 0xFFFF;
    }
    if (g_dbgedit_work[slot].paused) {
        if (e->pad & 0x200) {
            if (pl_step_motion((Fighter *)pl) == 64) {
                if (e->frame == 0) {
                    e->frame = g_players[e->slot].frame;
                }
            }
        }
    } else {
        if (++g_dbgedit_work[slot].count[0] > g_dbgedit_work[slot].delay) {
            g_dbgedit_work[slot].count[0] = 0;
            if (pl_step_motion((Fighter *)pl) == 64) {
                if (e->frame == 0) {
                    e->frame = g_players[e->slot].frame;
                }
            }
        }
    }
}

void dbgedit_select_player_object(DbgEdit *o)
{
    GameObject *target;
    Pl *pl;

    pl = &g_players[o->slot];
    target = o->work[1].obj;
    if (o->pad & 0x10) {
        if (--o->model > 255)
            o->model = 255;
    }
    if (o->pad & 0x20) {
        if (++o->model > 255)
            o->model = 0;
    }
    if (o->pad & 0x40) {
        if (g_dbgedit_work[o->slot].kind > 0)
            g_dbgedit_work[o->slot].kind--;
        thunk_res_pl_textures_release_all();
        res_load_players_for_debug();
        pl->kind = g_dbgedit_work[o->slot].kind;
        thunk_res_pl_textures_release_all();
        res_load_players_for_debug();
        pl_init_player_record(o->slot);
        fxslot_setup_scene_lights(0, 0);
        pl->visible = 0;
        res_player_entries_release_all();
        res_load_pl_effect(o->slot, g_dbgedit_work[o->slot].kind);
        hit_load_player_table(o->slot, g_dbgedit_work[o->slot].kind);
    }
    if (o->pad & 0x80) {
        if (g_dbgedit_work[o->slot].kind < 10)
            g_dbgedit_work[o->slot].kind++;
        thunk_res_pl_textures_release_all();
        res_load_players_for_debug();
        pl->kind = g_dbgedit_work[o->slot].kind;
        thunk_res_pl_textures_release_all();
        res_load_players_for_debug();
        pl_init_player_record(o->slot);
        fxslot_setup_scene_lights(0, 0);
        pl->visible = 0;
        res_player_entries_release_all();
        res_load_pl_effect(o->slot, g_dbgedit_work[o->slot].kind);
        hit_load_player_table(o->slot, g_dbgedit_work[o->slot].kind);
    }
    obj_part_set_model(target->part[0], g_spr_bank_player_fx, o->model);
    sprintf(g_dbg_text_buf, k_txt_player_number);
    dbg_print_at(g_dbg_text_buf, 80.0f, 104.0f, 7, 8.0f, 8.0f);
    sprintf(g_dbg_text_buf, k_fmt_03d, g_dbgedit_work[o->slot].kind);
    dbg_print_at(g_dbg_text_buf, 200.0f, 104.0f, 7, 8.0f, 8.0f);
    sprintf(g_dbg_text_buf, k_txt_object_number);
    dbg_print_at(g_dbg_text_buf, 80.0f, 112.0f, 7, 8.0f, 8.0f);
    sprintf(g_dbg_text_buf, k_fmt_03d, o->model);
    dbg_print_at(g_dbg_text_buf, 200.0f, 112.0f, 7, 8.0f, 8.0f);
}

void dbgedit_select_stage_object(DbgEdit *m)
{
    GameObject *o = m->work[2].obj;

    if (m->pad & 0x10) {
        if (--m->model > 255)
            m->model = 255;
    }
    if (m->pad & 0x20) {
        if (++m->model > 255)
            m->model = 0;
    }
    if (m->pad & 0x40) {
        if (m->stage > 0)
            m->stage--;
        res_stage_release();
        res_stage_load(m->stage);
        hit_load_object_table();
    }
    if (m->pad & 0x80) {
        if (m->stage < 9)
            m->stage++;
        res_stage_release();
        res_stage_load(m->stage);
        hit_load_object_table();
    }
    if (m->pad & 0) {
        if (m->bank)
            m->bank = 0;
        else
            m->bank = 1;
    }
    if (m->bank) {
        o->rot = g_stage_obj_pos_tbl[m->stage].rot[m->model];
        obj_part_set_model(o->part[0], &g_res_stage_b, m->model);
    } else {
        obj_part_set_model(o->part[0], &g_res_kyoutsuu, m->model);
    }
    sprintf(g_dbg_text_buf, k_txt_stage_number);
    dbg_print_at(g_dbg_text_buf, 80.0f, 104.0f, 7, 8.0f, 8.0f);
    sprintf(g_dbg_text_buf, k_fmt_03d, m->stage);
    dbg_print_at(g_dbg_text_buf, 200.0f, 104.0f, 7, 8.0f, 8.0f);
    sprintf(g_dbg_text_buf, k_txt_object_number);
    dbg_print_at(g_dbg_text_buf, 80.0f, 112.0f, 7, 8.0f, 8.0f);
    sprintf(g_dbg_text_buf, k_fmt_03d, m->model);
    dbg_print_at(g_dbg_text_buf, 200.0f, 112.0f, 7, 8.0f, 8.0f);
}

void dbgedit_select_object(DbgEdit *m)
{
    GameObject *o = m->work[2].obj;

    if (m->pad & 0x40) {
        if (--m->model > 255)
            m->model = 255;
    }
    if (m->pad & 0x80) {
        if (++m->model > 255)
            m->model = 0;
    }
    if (m->pad & 0) {
        if (m->bank)
            m->bank = 0;
        else
            m->bank = 1;
    }
    if (m->bank) {
        o->rot = g_stage_obj_pos_tbl[m->stage].rot[m->model];
        obj_part_set_model(o->part[0], &g_res_stage_b, m->model);
    } else {
        obj_part_set_model(o->part[0], &g_res_kyoutsuu, m->model);
    }
    sprintf(g_dbg_text_buf, k_txt_object_number);
    dbg_print_at(g_dbg_text_buf, 40.0f, 136.0f, 7, 8.0f, 8.0f);
    sprintf(g_dbg_text_buf, k_fmt_03d, m->model);
    dbg_print_at(g_dbg_text_buf, 160.0f, 136.0f, 7, 8.0f, 8.0f);
}

void dbgedit_hit_select_set_a(Menu *m)
{
    if (m->f44 == 16 || m->f44 == 32 || m->f44 == 64 || m->f44 == 128) {
        if (m->f48 & 16) {
            m->f54 = 1;
        }
        if (m->f48 & 32) {
            m->f54 = 1;
        }
        if (m->f48 & 64) {
            if (--m->f64 > MAX_N(m->id) - 1) {
                m->f64 = MAX_N(m->id) - 1;
            }
        }
        if (m->f48 & 128) {
            if (++m->f64 > MAX_N(m->id) - 1) {
                m->f64 = 0;
            }
        }
    }
    if (m->f48 & 4) {
        m->f56 = 1;
    }
}

void dbgedit_hit_select_set_b(Menu *m)
{
    if (m->f44 == 16 || m->f44 == 32 || m->f44 == 64 || m->f44 == 128) {
        if (m->f48 & 16) {
            m->f54 = 0;
        }
        if (m->f48 & 32) {
            m->f54 = 0;
        }
        if (m->f48 & 64) {
            if (--m->f68 > MAX_M(m->id) - 1) {
                m->f68 = MAX_M(m->id) - 1;
            }
        }
        if (m->f48 & 128) {
            if (++m->f68 > MAX_M(m->id) - 1) {
                m->f68 = 0;
            }
        }
    }
    if (m->f48 & 4) {
        m->f56 = 1;
    }
}

void dbgedit_hit_select_entry_a(Menu_4 *m)
{
    if (m->f44 == 16 || m->f44 == 32 || m->f44 == 64 || m->f44 == 128) {
        if (m->f48 & 16) {
            if (--m->f84 > 2) {
                m->f84 = 2;
            }
        }
        if (m->f48 & 32) {
            if (++m->f84 > 2) {
                m->f84 = 0;
            }
        }
        if (m->f48 & 64) {
            if (--m->f86 > m->f80 - 1) {
                m->f86 = m->f80 - 1;
            }
        }
        if (m->f48 & 128) {
            if (++m->f86 > m->f80 - 1) {
                m->f86 = 0;
            }
        }
    }
    if (m->f48 & 2) {
        m->f56 = 0;
    }
    if (m->f48 & 4) {
        m->f56 = 2;
        m->f8c = (HitEntry *)g_hit_table_desc[m->fa0][0] + m->f80 * m->f64 + m->f86;
        m->f90 = g_hit_table_desc[m->fa0][2] + k_dbgedit_hit_row_widths_a[m->f8c->f1] * m->f8c->f2;
        m->f9a = k_dbgedit_hit_row_widths_a[m->f8c->f1];
    }
}

void dbgedit_hit_select_entry_b(DbgObj *o)
{
    if (o->f44 == 0x10 || o->f44 == 0x20 || o->f44 == 0x40 || o->f44 == 0x80) {
        if (o->f48 & 0x10) {
            if (--o->f88 > 2) {
                o->f88 = 2;
            }
        }
        if (o->f48 & 0x20) {
            if (++o->f88 > 2) {
                o->f88 = 0;
            }
        }
        if (o->f48 & 0x40) {
            if (--o->f8a > o->f82 - 1) {
                o->f8a = o->f82 - 1;
            }
        }
        if (o->f48 & 0x80) {
            if (++o->f8a > o->f82 - 1) {
                o->f8a = 0;
            }
        }
    }
    if (o->f48 & 2) {
        o->f56 = 0;
    }
    if (o->f48 & 4) {
        o->f56 = 2;
        if (o->f8a == 0) {
            o->f54 = 2;
            o->f8c = (HitEntry *)g_hit_table_desc[o->fa0][1] + o->f82 * o->f68 + o->f8a;
            o->f90 =
                g_hit_table_desc[o->fa0][o->f8c->f1 + 3] + k_dbgedit_hit_row_widths_b[o->f8c->f1] * o->f8c->f2;
            o->f9a = k_dbgedit_hit_row_widths_b[o->f8c->f1];
        } else {
            o->f8c = (HitEntry *)g_hit_table_desc[o->fa0][1] + o->f82 * o->f68 + o->f8a;
            o->f90 = g_hit_table_desc[o->fa0][2] + k_dbgedit_hit_row_widths_a[o->f8c->f1] * o->f8c->f2;
            o->f9a = k_dbgedit_hit_row_widths_a[o->f8c->f1];
        }
    }
}

void dbgedit_hit_edit_entry_a(DbgObj *o)
{
    o->f8c = (HitEntry *)g_hit_table_desc[o->fa0][0] + o->f80 * o->f64 + o->f86;
    if (o->f44 == 0x10 || o->f44 == 0x20 || o->f44 == 0x40 || o->f44 == 0x80) {
        switch (o->f84) {
        case 0:
            if (o->f48 & 0x40) {
                if (--o->f8c->f0 < -1) {
                    o->f8c->f0 = 18;
                }
            }
            if (o->f48 & 0x80) {
                if (++o->f8c->f0 > 18) {
                    o->f8c->f0 = -1;
                }
            }
            break;
        case 1:
            if (o->f48 & 0x40) {
                if (--o->f8c->f1 < 0) {
                    o->f8c->f1 = 2;
                }
            }
            if (o->f48 & 0x80) {
                if (++o->f8c->f1 > 2) {
                    o->f8c->f1 = 0;
                }
            }
            break;
        case 2:
            if (o->f48 & 0x40) {
                o->f8c->f2--;
            }
            if (o->f48 & 0x80) {
                o->f8c->f2++;
            }
            if (o->f8c->f2 >= k_dbgedit_hit_entry_limits[o->f8c->f1][o->f4]) {
                o->f8c->f2 = 0;
            }
            break;
        }
    }
    o->f9a = k_dbgedit_hit_row_widths_a[o->f8c->f1];
    o->f90 = g_hit_table_desc[o->fa0][2] + k_dbgedit_hit_row_widths_a[o->f8c->f1] * o->f8c->f2;
    if (o->f48 & 2) {
        o->f56 = 1;
    }
    if (o->f48 & 4) {
        o->f56 = 3;
    }
}

void dbgedit_hit_edit_entry_b(DbgObj *o)
{
    o->f8c = (HitEntry *)g_hit_table_desc[o->fa0][1] + o->f82 * o->f68 + o->f8a;
    if (o->f44 == 0x10 || o->f44 == 0x20 || o->f44 == 0x40 || o->f44 == 0x80) {
        switch (o->f88) {
        case 0:
            if (o->f48 & 0x40) {
                if (--o->f8c->f0 < -1) {
                    o->f8c->f0 = 18;
                }
            }
            if (o->f48 & 0x80) {
                if (++o->f8c->f0 > 18) {
                    o->f8c->f0 = -1;
                }
            }
            break;
        case 1:
            if (o->f48 & 0x40) {
                if (--o->f8c->f1 < 0) {
                    o->f8c->f1 = 2;
                }
            }
            if (o->f48 & 0x80) {
                if (++o->f8c->f1 > 2) {
                    o->f8c->f1 = 0;
                }
            }
            break;
        case 2:
            if (o->f48 & 0x40) {
                o->f8c->f2--;
            }
            if (o->f48 & 0x80) {
                o->f8c->f2++;
            }
            if (o->f8c->f2 >= k_dbgedit_hit_entry_limits[o->f8c->f1][o->f4]) {
                o->f8c->f2 = 0;
            }
            break;
        }
    }
    o->f9a = k_dbgedit_hit_row_widths_a[o->f8c->f1];
    o->f90 = g_hit_table_desc[o->fa0][2] + k_dbgedit_hit_row_widths_a[o->f8c->f1] * o->f8c->f2;
    if (o->f48 & 2) {
        o->f56 = 1;
    }
    if (o->f48 & 4) {
        o->f56 = 3;
    }
}

void dbgedit_hit_edit_entry_c(DbgObj *o)
{
    o->f8c = (HitEntry *)g_hit_table_desc[o->fa0][1] + o->f82 * o->f68 + o->f8a;
    if (o->f44 == 0x10 || o->f44 == 0x20 || o->f44 == 0x40 || o->f44 == 0x80) {
        switch (o->f88) {
        case 0:
            if (o->f48 & 0x40) {
                if (--o->f8c->f0 < -1) {
                    o->f8c->f0 = 18;
                }
            }
            if (o->f48 & 0x80) {
                if (++o->f8c->f0 > 18) {
                    o->f8c->f0 = -1;
                }
            }
            break;
        case 1:
            if (o->f48 & 0x40) {
                if (--o->f8c->f1 < 0) {
                    o->f8c->f1 = 2;
                }
            }
            if (o->f48 & 0x80) {
                if (++o->f8c->f1 > 2) {
                    o->f8c->f1 = 0;
                }
            }
            break;
        case 2:
            if (o->f48 & 0x40) {
                o->f8c->f2--;
            }
            if (o->f48 & 0x80) {
                o->f8c->f2++;
            }
            if (o->f8c->f2 >= k_dbgedit_hit_entry_limits[o->f8c->f1 + 3][o->f4]) {
                o->f8c->f2 = 0;
            }
            break;
        }
    }
    o->f9a = k_dbgedit_hit_row_widths_b[o->f8c->f1];
    o->f90 = g_hit_table_desc[o->fa0][o->f8c->f1 + 3] + k_dbgedit_hit_row_widths_b[o->f8c->f1] * o->f8c->f2;
    if (o->f48 & 2) {
        o->f54 = 1;
        o->f56 = 1;
    }
    if (o->f48 & 4) {
        o->f56 = 3;
    }
}

void dbgedit_hit_change_shape_value(DbgObj *p)
{
    if (p->f44 == 0x10 || p->f44 == 0x20 || p->f44 == 0x40 || p->f44 == 0x80) {
        if (p->f48 & 0x10) {
            if (--p->f98 >= p->f9a) {
                p->f98 = 0;
            }
        }
        if (p->f48 & 0x20) {
            if (++p->f98 >= p->f9a) {
                p->f98 = p->f9a - 1;
            }
        }
    }
    p->f94 = (short *)&p->f90[p->f98];
    if (p->f48 & 0x40) {
        *p->f94 = *p->f94 - 1;
    }
    if (p->f48 & 0x80) {
        *p->f94 = *p->f94 + 1;
    }
}

void dbgedit_hit_edit_shape_a(DbgObj *p)
{
    if (p->f48 & 2) {
        p->f56 = 2;
    }
    p->f8c = (HitEntry *)g_hit_table_desc[p->fa0][0] + p->f80 * p->f64 + p->f86;
    p->f90 = g_hit_table_desc[p->fa0][2] + k_dbgedit_hit_row_widths_a[p->f8c->f1] * p->f8c->f2;
    dbgedit_hit_change_shape_value(p);
}

void dbgedit_hit_edit_shape_b(DbgObj *p)
{
    if (p->f48 & 2) {
        p->f56 = 2;
    }
    p->f8c = (HitEntry *)g_hit_table_desc[p->fa0][1] + p->f82 * p->f68 + p->f8a;
    p->f90 = g_hit_table_desc[p->fa0][2] + k_dbgedit_hit_row_widths_a[p->f8c->f1] * p->f8c->f2;
    dbgedit_hit_change_shape_value(p);
}

void dbgedit_hit_edit_shape_c(DbgObj *p)
{
    if (p->f48 & 2) {
        p->f56 = 2;
    }
    p->f8c = (HitEntry *)g_hit_table_desc[p->fa0][1] + p->f82 * p->f68 + p->f8a;
    p->f90 = g_hit_table_desc[p->fa0][p->f8c->f1 + 3] + k_dbgedit_hit_row_widths_b[p->f8c->f1] * p->f8c->f2;
    dbgedit_hit_change_shape_value(p);
}

void dbgedit_hit_update(DbgObj *p)
{
    DbgFuncTab tab;

    tab = k_dbgedit_hit_handlers;
    p->f80 = k_dbgedit_hit_step_sizes[0][p->f4];
    p->f82 = k_dbgedit_hit_step_sizes[1][p->f4];
    switch (tab.f[p->f54][p->f56](p)) {
    }
    p->f6c = (HitEntry *)g_hit_table_desc[p->fa0][0] + p->f80 * p->f64;
    p->f70 = (HitEntry *)g_hit_table_desc[p->fa0][1] + p->f82 * p->f68;
    if (p->f4 == 2 && (p->f44 & 2)) {
        dbgedit_select_object((DbgEdit *)p);
    }
}
