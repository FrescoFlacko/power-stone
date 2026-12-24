/* @unit 0c0cfe04-0c0d24ec @data 0c154360-0c154390 -macsave=1 -extra=a=400 */
/* Debug editor (test mode, "work" entry): moves fighters and stage objects and edits hit
 * shapes with the pad */
#include "game/game.h"
#include "../include/ps1_ui_constants.h"

/* What the editor works on */
#define EDIT_TARGET_PLAYER 0
#define EDIT_TARGET_SHELL 1
#define EDIT_TARGET_SET 2

/* Editor modes, switched with START */
#define EDIT_MODE_CHAR 0
#define EDIT_MODE_EDIT 1
#define EDIT_MODE_MENU 2

/* Rows of the player menu */
#define EDIT_ITEM_WORK_CHANGE 0
#define EDIT_ITEM_PLAYER_CHANGE 1
#define EDIT_ITEM_SAVE 2
#define EDIT_ITEM_LOAD 3

/* Rows of the character parameters */
#define EDIT_PARAM_CHARA 0
#define EDIT_PARAM_FORM 1
#define EDIT_PARAM_BANK 2
#define EDIT_PARAM_MOTION 3

/* Rows of a hit entry */
#define HIT_ROW_JOINT 0
#define HIT_ROW_SHAPE 1
#define HIT_ROW_INDEX 2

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
    signed char state;
    char p9[0x20 - 9];
    Vec3 pos; /* 0x20 */
    Rot3 rot; /* 0x2C */
    char p38[0x101 - 0x38];
    unsigned char hit_a;
    unsigned char hit_b;
    char p103[0x718C - 0x103];
    int key_data;
    int key_data_prev;
    int key_data_older;
    char p7198[0x719E - 0x7198];
    short frame; /* 0x719E */
    char p71a0[0x71A8 - 0x71A0];
    char motion_dirty_a;
    char motion_dirty_b;
    char p71aa[0x71EC - 0x71AA];
    char pad_no;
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
    short atk_set;
    char p66[2];
    short def_set;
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
    int held;
    int pad;
    char p4c[0x54 - 0x4C];
    short side;
    short mode;
    char p58[0x64 - 0x58];
    unsigned short atk_set;
    short f66;
    unsigned short def_set;
} Menu;
typedef struct {
    unsigned short n;
    unsigned short pad[2];
    unsigned short m;
} MenuMax;
#define MAX_N(i) (((MenuMax *)&k_dbgedit_hit_max_values[i])->n)
#define MAX_M(i) (((MenuMax *)&k_dbgedit_hit_max_values[i])->m)
typedef struct {
    signed char joint;
    signed char shape;
    unsigned short index;
} HitEntry;
typedef struct Menu_4 Menu_4;
struct Menu_4 {
    char p0[0x44 - 0x0];
    int held; /* 0x0044 */
    int pad; /* 0x0048 */
    char p4c[0x56 - 0x4C];
    unsigned short mode; /* 0x0056 */
    char p58[0x64 - 0x58];
    unsigned short atk_set; /* 0x0064 */
    char p66[0x80 - 0x66];
    unsigned short atk_count; /* 0x0080 */
    char p82[0x84 - 0x82];
    unsigned short atk_row; /* 0x0084 */
    unsigned short atk_col; /* 0x0086 */
    char p88[0x8C - 0x88];
    HitEntry *entry; /* 0x008C */
    unsigned short *list; /* 0x0090 */
    char p94[0x9A - 0x94];
    unsigned short list_count; /* 0x009A */
    char p9c[0xA0 - 0x9C];
    unsigned short table; /* 0x00A0 */
};
typedef struct {
    char p0[4];
    signed char id;
    char p5[0x44 - 5];
    int held;
    int pad;
    char p4c[0x54 - 0x4C];
    unsigned short side;
    unsigned short mode;
    char p58[0x64 - 0x58];
    unsigned short atk_set;
    char p66[2];
    unsigned short def_set;
    char p6a[2];
    HitEntry *atk;
    HitEntry *def;
    char p74[0x80 - 0x74];
    unsigned short atk_count;
    unsigned short def_count;
    unsigned short atk_row;
    unsigned short atk_col;
    unsigned short def_row;
    unsigned short def_col;
    HitEntry *entry;
    unsigned short *list;
    short *value;
    unsigned short list_row;
    unsigned short list_count;
    char p9c[0xA0 - 0x9C];
    unsigned short table;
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
        fxslot_setup_scene_lights(SCENE_LIGHTS_DEBUG, 0);
        res_pl_textures_release_all();
        g_players[0].state = 0;
        g_players[1].state = 0;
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
        obj_tick_class(OBJ_CLASS_STAGE);
        obj_tick_class(OBJ_CLASS_FIGHTER_FX);
        obj_tick_class(OBJ_CLASS_FX);
        obj_update_matrices_class(OBJ_CLASS_STAGE);
        obj_update_matrices_class(OBJ_CLASS_FIGHTER_FX);
        obj_update_matrices_class(OBJ_CLASS_FX);
        draw_world();
        ui_sprite_queue_flush();
        break;
    }
    fxslot_update_all();
    testmode_check_exit_combo();
}

/* Hit editor: sets the camera distance and yaw */
void dbgedit_init_camera(void)
{
    g_cam_records[0].dist[0] = 400.0f;
    g_cam_records[0].yaw[0] = ANGLE_90;
}

void dbgedit_update_camera(void)
{
    if (((int)g_pad_buttons[0].cur) & BTN_R) {
        if (((int)g_pad_buttons[0].cur) & BTN_C) {
            g_cam_records[0].dist[0] += 10.0f;
        } else if (((int)g_pad_buttons[0].cur) & BTN_Y) {
            g_cam_records[0].dist[0] -= 10.0f;
        }
    }
    if (((int)g_pad_buttons[0].cur) & BTN_X) {
        if (((int)g_pad_buttons[0].cur) & BTN_C) {
            g_cam_records[0].yaw[0] += 0x100;
            g_cam_records[0].yaw[0] = (unsigned short)g_cam_records[0].yaw[0];
        } else if (((int)g_pad_buttons[0].cur) & BTN_Y) {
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

void dbgedit_set_start_positions(GameObject *obj)
{
    Vec3 pos[2] = {{-70.0f, 0.0f, 0.0f}, {70.0f, 0.0f, 0.0f}};
    Rot3 rot[2] = {{0, ANGLE_90, 0}, {0, ANGLE_270, 0}};

    obj->pos = pos[obj->slot];
    obj->rot = rot[obj->slot];
}

/* Hit editor: fighter task, sets its timer once */
void dbgedit_player_task(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 120;
        break;
    case 1:
        break;
    }
}

/* Hit editor: empty fighter task hook */
void dbgedit_player_task_noop_stub(GameObject *obj, int model)
{
}

/* Loads one player for the work editor, starts its motion, and creates a hidden effect object and
   a hidden stage object next to it, so that the editor can switch between all three. */
void dbgedit_spawn_player_tasks(DbgEdit *edit)
{
    GameObject *obj;

    g_players[edit->slot].pad_no = 1;
    thunk_res_pl_textures_release_all();
    res_load_players_for_debug();
    pl_init_player_record(edit->slot);
    fxslot_setup_scene_lights(SCENE_LIGHTS_DEBUG, 0);
    dbgedit_set_start_positions((GameObject *)&g_players[edit->slot]);
    pl_start_motion((Fighter *)&g_players[edit->slot], g_dbgedit_work[edit->slot].bank_no,
                    g_dbgedit_work[edit->slot].motion);
    g_players[edit->slot].key_data_older = g_players[edit->slot].key_data;
    g_players[edit->slot].key_data_prev = g_players[edit->slot].key_data;
    edit->work[0].pl = &g_players[edit->slot];
    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 0;
        obj->slot = edit->slot;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = dbgedit_player_task;
        obj->state = 0;
        obj->sub = 0;
        obj->pos.x = 0.0f;
        obj->pos.y = 0.0f;
        obj->pos.z = 0.0f;
        dbgedit_set_start_positions(obj);
        obj->rot.x = 0;
        obj->rot.y = 0;
        obj->rot.z = 0;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj_part_set_model(obj->part[0], g_spr_bank_player_fx, 0);
    }
    edit->work[1].obj = obj;
    if ((obj = obj_create(OBJ_CLASS_STAGE, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 0;
        obj->slot = edit->slot;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = dbgedit_player_task;
        obj->state = 0;
        obj->sub = 0;
        dbgedit_set_start_positions(obj);
        obj->rot.x = 0;
        obj->rot.y = 0;
        obj->rot.z = 0;
        dbgedit_player_task_noop_stub(obj, edit->model);
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj_part_set_model(obj->part[0], &g_res_stage_b, edit->model);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
    }
    edit->work[2].obj = obj;
    edit->pl = edit->work[0].pl;
    edit->kind = edit->pl->kind;
}

/* Runs the work editor for one player. The first pass resets the editor and loads the stage and
   the player; then START cycles through character mode, edit mode and menu mode, and the matching
   handler runs. The fighter's pose and matrices are rebuilt every frame. */
void dbgedit_draw_editor_screen(signed char slot)
{
    DbgEdit *edit = &g_dbgedit_work[slot];
    float x;

    switch (edit->step) {
    case 0:
        edit->step++;
        edit->kind = 0;
        edit->form = 0;
        edit->bank_no = 0;
        edit->motion = 0;
        edit->fa = 0;
        edit->param = 0;
        edit->target = 0;
        edit->delay = 0;
        edit->paused = 0;
        edit->count[0] = 0;
        edit->f17 = 0;
        edit->slot = slot;
        edit->model = 0;
        if (!slot) {
            res_stage_release();
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U) {
                sprintf(g_dbg_text_buf, k_txt_player);
            }
            res_stage_load(g_dbgedit_work[slot].stage);
        }
        res_load_pl_effect(0, g_players[0].kind);
        dbgedit_spawn_player_tasks(edit);
    case 1:
        dbgkey_update_pad_repeat(&g_dbgedit_work[slot]);
        switch (g_dbgedit_work[slot].target) {
        case EDIT_TARGET_PLAYER:
            sprintf(g_dbg_text_buf, k_txt_player);
            dbg_print_at(g_dbg_text_buf, (slot * DBG_PANEL_COLS + 20) * 8, 0.0f, DBG_COLOR_TEXT,
                         DBG_CHAR_W, DBG_CHAR_H);
            break;
        case EDIT_TARGET_SHELL:
            sprintf(g_dbg_text_buf, k_txt_shell);
            dbg_print_at(g_dbg_text_buf, (slot * DBG_PANEL_COLS + 20) * 8, 0.0f, DBG_COLOR_TEXT,
                         DBG_CHAR_W, DBG_CHAR_H);
            break;
        case EDIT_TARGET_SET:
            sprintf(g_dbg_text_buf, k_txt_set_b);
            dbg_print_at(g_dbg_text_buf, (slot * DBG_PANEL_COLS + 20) * 8, 0.0f, DBG_COLOR_TEXT,
                         DBG_CHAR_W, DBG_CHAR_H);
            break;
        }
        x = (slot * 30 + 10) * 8;
        switch (edit->mode) {
        case EDIT_MODE_CHAR:
            sprintf(g_dbg_text_buf, k_txt_char_mode);
            dbg_print_at(g_dbg_text_buf, x, 0.0f, DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
            if (((int)g_pad_buttons[slot].press) & BTN_START) {
                edit->mode++;
            } else {
                switch (edit->target) {
                case EDIT_TARGET_PLAYER:
                    dbgedit_edit_player_params(&g_dbgedit_work[slot]);
                    break;
                case EDIT_TARGET_SHELL:
                    dbgedit_select_player_object(&g_dbgedit_work[slot]);
                    break;
                case EDIT_TARGET_SET:
                    dbgedit_select_stage_object(&g_dbgedit_work[slot]);
                    break;
                }
            }
            edit->atk_set = g_players[slot].hit_a;
            edit->def_set = g_players[slot].hit_b;
            dbgedit_draw_hit_shapes(&g_dbgedit_work[slot]);
            dbgkey_draw_info(&g_dbgedit_work[slot]);
            break;
        case EDIT_MODE_EDIT:
            sprintf(g_dbg_text_buf, k_txt_edit_mode);
            dbg_print_at(g_dbg_text_buf, x, 0.0f, DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
            if (((int)g_pad_buttons[slot].press) & BTN_START) {
                edit->mode++;
                edit->menu = 0;
                edit->pl->visible = 0;
            } else {
                dbgedit_update_player_editor(&g_dbgedit_work[slot]);
            }
            dbgedit_draw_hit_shapes(&g_dbgedit_work[slot]);
            dbgedit_draw_noop_stub(&g_dbgedit_work[slot]);
            dbgkey_draw_info(&g_dbgedit_work[slot]);
            dbgatk_edit_params(&g_dbgedit_work[slot]);
            break;
        case EDIT_MODE_MENU:
            sprintf(g_dbg_text_buf, k_txt_menu_mode);
            dbg_print_at(g_dbg_text_buf, x, 0.0f, DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
            if (((int)g_pad_buttons[slot].press) & BTN_START) {
                edit->mode = EDIT_MODE_CHAR;
                edit->pl->visible = 1;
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

/* Runs the editor's menu mode: change the edited object, change the character, save or load. The
   first level picks the entry and the second shows and runs it. Save has no code behind it in this
   build (its handlers are empty stubs) and reloads the hit tables instead. */
void dbgedit_work_player_menu(DbgEdit *edit)
{
    switch (edit->menu) {
    case 0:
        sprintf(g_dbg_text_buf, k_txt_cursor_work_player);
        dbg_print_at(g_dbg_text_buf, (edit->slot * DBG_PANEL_COLS + 10) * 8, (edit->item + 15) * 8,
                     7, 8.0f, 8.0f);
        sprintf(g_dbg_text_buf, k_txt_work_change_a);
        dbg_print_at(g_dbg_text_buf, (edit->slot * DBG_PANEL_COLS + 12) * 8, 120.0f, DBG_COLOR_TEXT,
                     DBG_CHAR_W, DBG_CHAR_H);
        sprintf(g_dbg_text_buf, k_txt_player_change_a);
        dbg_print_at(g_dbg_text_buf, (edit->slot * DBG_PANEL_COLS + 12) * 8, 128.0f, DBG_COLOR_TEXT,
                     DBG_CHAR_W, DBG_CHAR_H);
        sprintf(g_dbg_text_buf, k_txt_save_a);
        dbg_print_at(g_dbg_text_buf, (edit->slot * DBG_PANEL_COLS + 12) * 8, 136.0f, DBG_COLOR_TEXT,
                     DBG_CHAR_W, DBG_CHAR_H);
        sprintf(g_dbg_text_buf, k_txt_lode);
        dbg_print_at(g_dbg_text_buf, (edit->slot * DBG_PANEL_COLS + 12) * 8, 144.0f, DBG_COLOR_TEXT,
                     DBG_CHAR_W, DBG_CHAR_H);
        if (edit->pad & BTN_UP) {
            if (--edit->item < 0) {
                edit->item = 3;
            }
        } else if (edit->pad & BTN_DOWN) {
            if (++edit->item > 3) {
                edit->item = 0;
            }
        }
        if (edit->pad & BTN_A) {
            edit->menu++;
        }
        break;
    case 1:
        switch (edit->item) {
        case EDIT_ITEM_WORK_CHANGE:
            sprintf(g_dbg_text_buf, k_txt_work_change_b);
            dbg_print_at(g_dbg_text_buf, (edit->slot * DBG_PANEL_COLS + 12) * 8, 120.0f,
                         DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
            sprintf(g_dbg_text_buf, k_txt_cursor_work_player);
            dbg_print_at(g_dbg_text_buf, (edit->slot * DBG_PANEL_COLS + 10) * 8,
                         (edit->target + 17) * 8, 7, 8.0f, 8.0f);
            sprintf(g_dbg_text_buf, k_txt_player_work);
            dbg_print_at(g_dbg_text_buf, (edit->slot * DBG_PANEL_COLS + 12) * 8, 136.0f,
                         DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
            sprintf(g_dbg_text_buf, k_txt_player_shell_work);
            dbg_print_at(g_dbg_text_buf, (edit->slot * DBG_PANEL_COLS + 12) * 8, 144.0f,
                         DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
            sprintf(g_dbg_text_buf, k_txt_set_work);
            dbg_print_at(g_dbg_text_buf, (edit->slot * DBG_PANEL_COLS + 12) * 8, 152.0f,
                         DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
            if (edit->pad & BTN_UP) {
                if (--edit->target < 0) {
                    edit->target = EDIT_TARGET_SET;
                }
            }
            if (edit->pad & BTN_DOWN) {
                if (++edit->target > EDIT_TARGET_SET) {
                    edit->target = 0;
                }
            }
            edit->table = k_dbgedit_player_tables[edit->target + edit->slot * 3];
            edit->pl->visible = 0;
            edit->pl = edit->work[edit->target].pl;
            edit->pl->visible = 1;
            if (edit->pad & BTN_A) {
                edit->menu = 0;
            }
            break;
        case EDIT_ITEM_PLAYER_CHANGE:
            if (edit->target == EDIT_TARGET_SET) {
                dbgedit_select_stage_object(edit);
            } else {
                sprintf(g_dbg_text_buf, k_txt_player_change_b);
                dbg_print_at(g_dbg_text_buf, (edit->slot * DBG_PANEL_COLS + 12) * 8, 120.0f,
                             DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
                sprintf(g_dbg_text_buf, k_txt_cursor_work_player);
                dbg_print_at(g_dbg_text_buf, (edit->slot * DBG_PANEL_COLS + 10) * 8,
                             (edit->kind + 17) * 8, 7, 8.0f, 8.0f);
                sprintf(g_dbg_text_buf, k_txt_roket);
                dbg_print_at(g_dbg_text_buf, (edit->slot * DBG_PANEL_COLS + 12) * 8, 136.0f,
                             DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
                sprintf(g_dbg_text_buf, k_txt_samurai);
                dbg_print_at(g_dbg_text_buf, (edit->slot * DBG_PANEL_COLS + 12) * 8, 144.0f,
                             DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
                sprintf(g_dbg_text_buf, k_txt_jack);
                dbg_print_at(g_dbg_text_buf, (edit->slot * DBG_PANEL_COLS + 12) * 8, 152.0f,
                             DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
                sprintf(g_dbg_text_buf, k_txt_tyuugoku);
                dbg_print_at(g_dbg_text_buf, (edit->slot * DBG_PANEL_COLS + 12) * 8, 160.0f,
                             DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
                sprintf(g_dbg_text_buf, k_txt_gunrock);
                dbg_print_at(g_dbg_text_buf, (edit->slot * DBG_PANEL_COLS + 12) * 8, 168.0f,
                             DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
                sprintf(g_dbg_text_buf, k_txt_jeronimo);
                dbg_print_at(g_dbg_text_buf, (edit->slot * DBG_PANEL_COLS + 12) * 8, 176.0f,
                             DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
                sprintf(g_dbg_text_buf, k_txt_geinin);
                dbg_print_at(g_dbg_text_buf, (edit->slot * DBG_PANEL_COLS + 12) * 8, 184.0f,
                             DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
                sprintf(g_dbg_text_buf, k_txt_arabu);
                dbg_print_at(g_dbg_text_buf, (edit->slot * DBG_PANEL_COLS + 12) * 8, 192.0f,
                             DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
                sprintf(g_dbg_text_buf, k_txt_kaizoku);
                dbg_print_at(g_dbg_text_buf, (edit->slot * DBG_PANEL_COLS + 12) * 8, 200.0f,
                             DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
                sprintf(g_dbg_text_buf, k_txt_boss);
                dbg_print_at(g_dbg_text_buf, (edit->slot * DBG_PANEL_COLS + 12) * 8, 208.0f,
                             DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
                if (edit->pad & BTN_UP) {
                    if (--edit->kind < 0) {
                        edit->kind = CHARA_VALGAS_BOSS;
                    }
                } else if (edit->pad & BTN_DOWN) {
                    if (++edit->kind > CHARA_VALGAS_BOSS) {
                        edit->kind = 0;
                    }
                }
            }
            if (edit->pad & BTN_A) {
                edit->menu = 0;
                thunk_res_pl_textures_release_all();
                res_load_players_for_debug();
                edit->pl->kind = edit->kind;
                thunk_res_pl_textures_release_all();
                res_load_players_for_debug();
                pl_init_player_record(edit->slot);
                fxslot_setup_scene_lights(SCENE_LIGHTS_DEBUG, 0);
                edit->form = 0;
                dbgedit_set_start_positions((GameObject *)edit->pl);
                pl_start_motion((Fighter *)edit->pl, edit->bank_no, edit->motion);
            } else if (edit->pad & BTN_B) {
                edit->menu = 0;
            }
            break;
        case EDIT_ITEM_SAVE:
            sprintf(g_dbg_text_buf, k_txt_save_b);
            dbg_print_at(g_dbg_text_buf, (edit->slot * DBG_PANEL_COLS + 12) * 8, 120.0f,
                         DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
            if (edit->target == EDIT_TARGET_SET) {
                dbgedit_player_load_noop_stub_b();
                hit_load_object_table();
            } else {
                dbgedit_player_load_noop_stub_a(edit->slot, edit->kind);
                hit_load_player_table(edit->slot, edit->kind);
            }
            edit->menu = 0;
            edit->item = 0;
            break;
        case EDIT_ITEM_LOAD:
            sprintf(g_dbg_text_buf, k_txt_load);
            dbg_print_at(g_dbg_text_buf, (edit->slot * DBG_PANEL_COLS + 12) * 8, 120.0f,
                         DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
            if (edit->target == EDIT_TARGET_SET) {
                hit_load_object_table();
            } else {
                hit_load_player_table(edit->slot, edit->kind);
            }
            edit->menu = 0;
            edit->item = 0;
            break;
        }
        break;
    }
}

/* Hit editor: chooses motion, parameter or hit editing by the held button */
void dbgedit_update_player_editor(DbgEdit *edit)
{
    if (((int)g_pad_buttons[edit->slot].cur) & 0) {
        switch (edit->frame) {
        case 0:
            pl_start_motion((Fighter *)edit->pl, edit->bank_no, edit->motion);
            dbgedit_set_start_positions((GameObject *)edit->pl);
            break;
        case 1:
            if (pl_step_motion((Fighter *)edit->pl) == 64) {
                edit->frame = g_players[edit->slot].frame;
            }
            break;
        }
        if (((int)g_pad_buttons[0].press) & BTN_DOWN) {
            if (pl_step_motion((Fighter *)edit->pl) == 64) {
                edit->frame = g_players[edit->slot].frame;
            }
        }
    } else if (((int)g_pad_buttons[edit->slot].cur) & BTN_C) {
        dbgedit_edit_player_params(edit);
    } else {
        dbgedit_hit_update((DbgObj *)edit);
    }
}

/* Hit editor: changes character, motion and form */
void dbgedit_edit_player_params(DbgEdit *edit)
{
    signed char slot = edit->slot;
    Pl *fighter = &g_players[slot];
    int delta;
    signed char motion_id;

    if (edit->pad & BTN_UP) {
        g_dbgedit_work[slot].param--;
    }
    if (edit->pad & BTN_DOWN) {
        g_dbgedit_work[slot].param++;
    }
    g_dbgedit_work[slot].param &= 3;
    sprintf(g_dbg_text_buf, k_txt_cursor_attack_edit);
    dbg_print_at(g_dbg_text_buf, (edit->slot * DBG_PANEL_COLS + 8) * 8,
                 (g_dbgedit_work[slot].param + 3) * 8, 7, 8.0f, 8.0f);
    if (edit->pad & BTN_LEFT_RIGHT) {
        edit->frame = 0;
        delta = edit->pad & BTN_LEFT ? -1 : 1;
        switch (g_dbgedit_work[slot].param) {
        case EDIT_PARAM_CHARA:
            g_dbgedit_work[slot].kind += delta;
            if (g_dbgedit_work[slot].kind < 0) {
                g_dbgedit_work[slot].kind = CHARA_VALGAS_BOSS;
            }
            if (g_dbgedit_work[slot].kind > CHARA_VALGAS_BOSS) {
                g_dbgedit_work[slot].kind = 0;
            }
            thunk_res_pl_textures_release_all();
            res_load_players_for_debug();
            fighter->kind = g_dbgedit_work[slot].kind;
            thunk_res_pl_textures_release_all();
            res_load_players_for_debug();
            pl_init_player_record(slot);
            ((void (*)(int, int))fxslot_setup_scene_lights)(0, 0);
            g_dbgedit_work[slot].form = 0;
            dbgedit_set_start_positions((GameObject *)fighter);
            pl_start_motion((Fighter *)fighter, g_dbgedit_work[slot].bank_no,
                            g_dbgedit_work[slot].motion);
            break;
        case EDIT_PARAM_FORM:
            g_dbgedit_work[slot].form += delta;
            g_dbgedit_work[slot].form &= 1;
            fighter->form = g_dbgedit_work[slot].form;
            pl_reset_model_parts((Fighter *)fighter);
            break;
        case EDIT_PARAM_BANK:
            g_dbgedit_work[slot].bank_no += delta;
            if (g_dbgedit_work[slot].bank_no < 0) {
                g_dbgedit_work[slot].bank_no = 4;
            }
            if (g_dbgedit_work[slot].bank_no > 4) {
                g_dbgedit_work[slot].bank_no = 0;
            }
            pl_start_motion((Fighter *)fighter, g_dbgedit_work[slot].bank_no,
                            g_dbgedit_work[slot].motion);
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            dbgedit_set_start_positions((GameObject *)fighter);
            break;
        case EDIT_PARAM_MOTION:
            g_dbgedit_work[slot].motion += delta;
            motion_id = g_dbgedit_work[slot].motion;
            pl_start_motion((Fighter *)fighter, g_dbgedit_work[slot].bank_no, motion_id);
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            dbgedit_set_start_positions((GameObject *)fighter);
            break;
        }
    }
    if (edit->pad & BTN_A) {
        pl_start_motion((Fighter *)fighter, g_dbgedit_work[slot].bank_no,
                        g_dbgedit_work[slot].motion);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        g_dbgedit_player_rot[fighter->id] = fighter->rot;
        dbgedit_set_start_positions((GameObject *)fighter);
        fighter->rot = g_dbgedit_player_rot[fighter->id];
        edit->frame = 0;
    }
    if (edit->pad & BTN_X) {
        g_dbgedit_work[slot].paused++;
        g_dbgedit_work[slot].paused &= 1;
    }
    if (edit->pad & 0) {
        g_dbgedit_work[slot].delay++;
        g_dbgedit_work[slot].delay &= 3;
    }
    if (edit->pad & BTN_B) {
        fighter->rot.y += ANGLE_45;
        fighter->rot.y &= ANGLE_MASK;
    }
    if (g_dbgedit_work[slot].paused) {
        if (edit->pad & BTN_Y) {
            if (pl_step_motion((Fighter *)fighter) == 64) {
                if (edit->frame == 0) {
                    edit->frame = g_players[edit->slot].frame;
                }
            }
        }
    } else {
        if (++g_dbgedit_work[slot].count[0] > g_dbgedit_work[slot].delay) {
            g_dbgedit_work[slot].count[0] = 0;
            if (pl_step_motion((Fighter *)fighter) == 64) {
                if (edit->frame == 0) {
                    edit->frame = g_players[edit->slot].frame;
                }
            }
        }
    }
}

void dbgedit_select_player_object(DbgEdit *edit)
{
    GameObject *target;
    Pl *fighter;

    fighter = &g_players[edit->slot];
    target = edit->work[1].obj;
    if (edit->pad & BTN_UP) {
        if (--edit->model > 255)
            edit->model = 255;
    }
    if (edit->pad & BTN_DOWN) {
        if (++edit->model > 255)
            edit->model = 0;
    }
    if (edit->pad & BTN_LEFT) {
        if (g_dbgedit_work[edit->slot].kind > 0)
            g_dbgedit_work[edit->slot].kind--;
        thunk_res_pl_textures_release_all();
        res_load_players_for_debug();
        fighter->kind = g_dbgedit_work[edit->slot].kind;
        thunk_res_pl_textures_release_all();
        res_load_players_for_debug();
        pl_init_player_record(edit->slot);
        fxslot_setup_scene_lights(SCENE_LIGHTS_DEBUG, 0);
        fighter->visible = 0;
        res_player_entries_release_all();
        res_load_pl_effect(edit->slot, g_dbgedit_work[edit->slot].kind);
        hit_load_player_table(edit->slot, g_dbgedit_work[edit->slot].kind);
    }
    if (edit->pad & BTN_RIGHT) {
        if (g_dbgedit_work[edit->slot].kind < CHARA_VALGAS_BOSS)
            g_dbgedit_work[edit->slot].kind++;
        thunk_res_pl_textures_release_all();
        res_load_players_for_debug();
        fighter->kind = g_dbgedit_work[edit->slot].kind;
        thunk_res_pl_textures_release_all();
        res_load_players_for_debug();
        pl_init_player_record(edit->slot);
        fxslot_setup_scene_lights(SCENE_LIGHTS_DEBUG, 0);
        fighter->visible = 0;
        res_player_entries_release_all();
        res_load_pl_effect(edit->slot, g_dbgedit_work[edit->slot].kind);
        hit_load_player_table(edit->slot, g_dbgedit_work[edit->slot].kind);
    }
    obj_part_set_model(target->part[0], g_spr_bank_player_fx, edit->model);
    sprintf(g_dbg_text_buf, k_txt_player_number);
    dbg_print_at(g_dbg_text_buf, 80.0f, 104.0f, DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
    sprintf(g_dbg_text_buf, k_fmt_03d, g_dbgedit_work[edit->slot].kind);
    dbg_print_at(g_dbg_text_buf, 200.0f, 104.0f, DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
    sprintf(g_dbg_text_buf, k_txt_object_number);
    dbg_print_at(g_dbg_text_buf, 80.0f, 112.0f, DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
    sprintf(g_dbg_text_buf, k_fmt_03d, edit->model);
    dbg_print_at(g_dbg_text_buf, 200.0f, 112.0f, DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
}

void dbgedit_select_stage_object(DbgEdit *edit)
{
    GameObject *obj = edit->work[2].obj;

    if (edit->pad & BTN_UP) {
        if (--edit->model > 255)
            edit->model = 255;
    }
    if (edit->pad & BTN_DOWN) {
        if (++edit->model > 255)
            edit->model = 0;
    }
    if (edit->pad & BTN_LEFT) {
        if (edit->stage > 0)
            edit->stage--;
        res_stage_release();
        res_stage_load(edit->stage);
        hit_load_object_table();
    }
    if (edit->pad & BTN_RIGHT) {
        if (edit->stage < 9)
            edit->stage++;
        res_stage_release();
        res_stage_load(edit->stage);
        hit_load_object_table();
    }
    if (edit->pad & 0) {
        if (edit->bank)
            edit->bank = 0;
        else
            edit->bank = 1;
    }
    if (edit->bank) {
        obj->rot = g_stage_obj_pos_tbl[edit->stage].rot[edit->model];
        obj_part_set_model(obj->part[0], &g_res_stage_b, edit->model);
    } else {
        obj_part_set_model(obj->part[0], &g_res_kyoutsuu, edit->model);
    }
    sprintf(g_dbg_text_buf, k_txt_stage_number);
    dbg_print_at(g_dbg_text_buf, 80.0f, 104.0f, DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
    sprintf(g_dbg_text_buf, k_fmt_03d, edit->stage);
    dbg_print_at(g_dbg_text_buf, 200.0f, 104.0f, DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
    sprintf(g_dbg_text_buf, k_txt_object_number);
    dbg_print_at(g_dbg_text_buf, 80.0f, 112.0f, DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
    sprintf(g_dbg_text_buf, k_fmt_03d, edit->model);
    dbg_print_at(g_dbg_text_buf, 200.0f, 112.0f, DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
}

void dbgedit_select_object(DbgEdit *edit)
{
    GameObject *obj = edit->work[2].obj;

    if (edit->pad & BTN_LEFT) {
        if (--edit->model > 255)
            edit->model = 255;
    }
    if (edit->pad & BTN_RIGHT) {
        if (++edit->model > 255)
            edit->model = 0;
    }
    if (edit->pad & 0) {
        if (edit->bank)
            edit->bank = 0;
        else
            edit->bank = 1;
    }
    if (edit->bank) {
        obj->rot = g_stage_obj_pos_tbl[edit->stage].rot[edit->model];
        obj_part_set_model(obj->part[0], &g_res_stage_b, edit->model);
    } else {
        obj_part_set_model(obj->part[0], &g_res_kyoutsuu, edit->model);
    }
    sprintf(g_dbg_text_buf, k_txt_object_number);
    dbg_print_at(g_dbg_text_buf, 40.0f, 136.0f, DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
    sprintf(g_dbg_text_buf, k_fmt_03d, edit->model);
    dbg_print_at(g_dbg_text_buf, 160.0f, 136.0f, DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
}

/* Hit editor group 0: chooses a hit set */
void dbgedit_hit_select_set_a(Menu *menu)
{
    if (menu->held == BTN_UP || menu->held == BTN_DOWN || menu->held == BTN_LEFT ||
        menu->held == BTN_RIGHT) {
        if (menu->pad & BTN_UP) {
            menu->side = 1;
        }
        if (menu->pad & BTN_DOWN) {
            menu->side = 1;
        }
        if (menu->pad & BTN_LEFT) {
            if (--menu->atk_set > MAX_N(menu->id) - 1) {
                menu->atk_set = MAX_N(menu->id) - 1;
            }
        }
        if (menu->pad & BTN_RIGHT) {
            if (++menu->atk_set > MAX_N(menu->id) - 1) {
                menu->atk_set = 0;
            }
        }
    }
    if (menu->pad & BTN_A) {
        menu->mode = 1;
    }
}

/* Hit editor groups 1 and 2: chooses a hit set */
void dbgedit_hit_select_set_b(Menu *menu)
{
    if (menu->held == BTN_UP || menu->held == BTN_DOWN || menu->held == BTN_LEFT ||
        menu->held == BTN_RIGHT) {
        if (menu->pad & BTN_UP) {
            menu->side = 0;
        }
        if (menu->pad & BTN_DOWN) {
            menu->side = 0;
        }
        if (menu->pad & BTN_LEFT) {
            if (--menu->def_set > MAX_M(menu->id) - 1) {
                menu->def_set = MAX_M(menu->id) - 1;
            }
        }
        if (menu->pad & BTN_RIGHT) {
            if (++menu->def_set > MAX_M(menu->id) - 1) {
                menu->def_set = 0;
            }
        }
    }
    if (menu->pad & BTN_A) {
        menu->mode = 1;
    }
}

/* Hit editor group 0: chooses an entry of the set */
void dbgedit_hit_select_entry_a(Menu_4 *menu)
{
    if (menu->held == BTN_UP || menu->held == BTN_DOWN || menu->held == BTN_LEFT ||
        menu->held == BTN_RIGHT) {
        if (menu->pad & BTN_UP) {
            if (--menu->atk_row > 2) {
                menu->atk_row = 2;
            }
        }
        if (menu->pad & BTN_DOWN) {
            if (++menu->atk_row > 2) {
                menu->atk_row = 0;
            }
        }
        if (menu->pad & BTN_LEFT) {
            if (--menu->atk_col > menu->atk_count - 1) {
                menu->atk_col = menu->atk_count - 1;
            }
        }
        if (menu->pad & BTN_RIGHT) {
            if (++menu->atk_col > menu->atk_count - 1) {
                menu->atk_col = 0;
            }
        }
    }
    if (menu->pad & BTN_B) {
        menu->mode = 0;
    }
    if (menu->pad & BTN_A) {
        menu->mode = 2;
        menu->entry = (HitEntry *)g_hit_table_desc[menu->table][0] +
                      menu->atk_count * menu->atk_set + menu->atk_col;
        menu->list = g_hit_table_desc[menu->table][2] +
                     k_dbgedit_hit_row_widths_a[menu->entry->shape] * menu->entry->index;
        menu->list_count = k_dbgedit_hit_row_widths_a[menu->entry->shape];
    }
}

/* Hit editor groups 1 and 2: chooses an entry of the set */
void dbgedit_hit_select_entry_b(DbgObj *obj)
{
    if (obj->held == BTN_UP || obj->held == BTN_DOWN || obj->held == BTN_LEFT ||
        obj->held == BTN_RIGHT) {
        if (obj->pad & BTN_UP) {
            if (--obj->def_row > 2) {
                obj->def_row = 2;
            }
        }
        if (obj->pad & BTN_DOWN) {
            if (++obj->def_row > 2) {
                obj->def_row = 0;
            }
        }
        if (obj->pad & BTN_LEFT) {
            if (--obj->def_col > obj->def_count - 1) {
                obj->def_col = obj->def_count - 1;
            }
        }
        if (obj->pad & BTN_RIGHT) {
            if (++obj->def_col > obj->def_count - 1) {
                obj->def_col = 0;
            }
        }
    }
    if (obj->pad & BTN_B) {
        obj->mode = 0;
    }
    if (obj->pad & BTN_A) {
        obj->mode = 2;
        if (obj->def_col == 0) {
            obj->side = 2;
            obj->entry = (HitEntry *)g_hit_table_desc[obj->table][1] +
                         obj->def_count * obj->def_set + obj->def_col;
            obj->list = g_hit_table_desc[obj->table][obj->entry->shape + 3] +
                        k_dbgedit_hit_row_widths_b[obj->entry->shape] * obj->entry->index;
            obj->list_count = k_dbgedit_hit_row_widths_b[obj->entry->shape];
        } else {
            obj->entry = (HitEntry *)g_hit_table_desc[obj->table][1] +
                         obj->def_count * obj->def_set + obj->def_col;
            obj->list = g_hit_table_desc[obj->table][2] +
                        k_dbgedit_hit_row_widths_a[obj->entry->shape] * obj->entry->index;
            obj->list_count = k_dbgedit_hit_row_widths_a[obj->entry->shape];
        }
    }
}

/* Hit editor group 0: changes part, shape and index of an entry */
void dbgedit_hit_edit_entry_a(DbgObj *obj)
{
    obj->entry =
        (HitEntry *)g_hit_table_desc[obj->table][0] + obj->atk_count * obj->atk_set + obj->atk_col;
    if (obj->held == BTN_UP || obj->held == BTN_DOWN || obj->held == BTN_LEFT ||
        obj->held == BTN_RIGHT) {
        switch (obj->atk_row) {
        case HIT_ROW_JOINT:
            if (obj->pad & BTN_LEFT) {
                if (--obj->entry->joint < -1) {
                    obj->entry->joint = 18;
                }
            }
            if (obj->pad & BTN_RIGHT) {
                if (++obj->entry->joint > 18) {
                    obj->entry->joint = -1;
                }
            }
            break;
        case HIT_ROW_SHAPE:
            if (obj->pad & BTN_LEFT) {
                if (--obj->entry->shape < 0) {
                    obj->entry->shape = 2;
                }
            }
            if (obj->pad & BTN_RIGHT) {
                if (++obj->entry->shape > 2) {
                    obj->entry->shape = 0;
                }
            }
            break;
        case HIT_ROW_INDEX:
            if (obj->pad & BTN_LEFT) {
                obj->entry->index--;
            }
            if (obj->pad & BTN_RIGHT) {
                obj->entry->index++;
            }
            if (obj->entry->index >= k_dbgedit_hit_entry_limits[obj->entry->shape][obj->id]) {
                obj->entry->index = 0;
            }
            break;
        }
    }
    obj->list_count = k_dbgedit_hit_row_widths_a[obj->entry->shape];
    obj->list = g_hit_table_desc[obj->table][2] +
                k_dbgedit_hit_row_widths_a[obj->entry->shape] * obj->entry->index;
    if (obj->pad & BTN_B) {
        obj->mode = 1;
    }
    if (obj->pad & BTN_A) {
        obj->mode = 3;
    }
}

/* Hit editor group 1: changes part, shape and index of an entry */
void dbgedit_hit_edit_entry_b(DbgObj *obj)
{
    obj->entry =
        (HitEntry *)g_hit_table_desc[obj->table][1] + obj->def_count * obj->def_set + obj->def_col;
    if (obj->held == BTN_UP || obj->held == BTN_DOWN || obj->held == BTN_LEFT ||
        obj->held == BTN_RIGHT) {
        switch (obj->def_row) {
        case HIT_ROW_JOINT:
            if (obj->pad & BTN_LEFT) {
                if (--obj->entry->joint < -1) {
                    obj->entry->joint = 18;
                }
            }
            if (obj->pad & BTN_RIGHT) {
                if (++obj->entry->joint > 18) {
                    obj->entry->joint = -1;
                }
            }
            break;
        case HIT_ROW_SHAPE:
            if (obj->pad & BTN_LEFT) {
                if (--obj->entry->shape < 0) {
                    obj->entry->shape = 2;
                }
            }
            if (obj->pad & BTN_RIGHT) {
                if (++obj->entry->shape > 2) {
                    obj->entry->shape = 0;
                }
            }
            break;
        case HIT_ROW_INDEX:
            if (obj->pad & BTN_LEFT) {
                obj->entry->index--;
            }
            if (obj->pad & BTN_RIGHT) {
                obj->entry->index++;
            }
            if (obj->entry->index >= k_dbgedit_hit_entry_limits[obj->entry->shape][obj->id]) {
                obj->entry->index = 0;
            }
            break;
        }
    }
    obj->list_count = k_dbgedit_hit_row_widths_a[obj->entry->shape];
    obj->list = g_hit_table_desc[obj->table][2] +
                k_dbgedit_hit_row_widths_a[obj->entry->shape] * obj->entry->index;
    if (obj->pad & BTN_B) {
        obj->mode = 1;
    }
    if (obj->pad & BTN_A) {
        obj->mode = 3;
    }
}

/* Hit editor group 2: changes part, shape and index of an entry */
void dbgedit_hit_edit_entry_c(DbgObj *obj)
{
    obj->entry =
        (HitEntry *)g_hit_table_desc[obj->table][1] + obj->def_count * obj->def_set + obj->def_col;
    if (obj->held == BTN_UP || obj->held == BTN_DOWN || obj->held == BTN_LEFT ||
        obj->held == BTN_RIGHT) {
        switch (obj->def_row) {
        case HIT_ROW_JOINT:
            if (obj->pad & BTN_LEFT) {
                if (--obj->entry->joint < -1) {
                    obj->entry->joint = 18;
                }
            }
            if (obj->pad & BTN_RIGHT) {
                if (++obj->entry->joint > 18) {
                    obj->entry->joint = -1;
                }
            }
            break;
        case HIT_ROW_SHAPE:
            if (obj->pad & BTN_LEFT) {
                if (--obj->entry->shape < 0) {
                    obj->entry->shape = 2;
                }
            }
            if (obj->pad & BTN_RIGHT) {
                if (++obj->entry->shape > 2) {
                    obj->entry->shape = 0;
                }
            }
            break;
        case HIT_ROW_INDEX:
            if (obj->pad & BTN_LEFT) {
                obj->entry->index--;
            }
            if (obj->pad & BTN_RIGHT) {
                obj->entry->index++;
            }
            if (obj->entry->index >= k_dbgedit_hit_entry_limits[obj->entry->shape + 3][obj->id]) {
                obj->entry->index = 0;
            }
            break;
        }
    }
    obj->list_count = k_dbgedit_hit_row_widths_b[obj->entry->shape];
    obj->list = g_hit_table_desc[obj->table][obj->entry->shape + 3] +
                k_dbgedit_hit_row_widths_b[obj->entry->shape] * obj->entry->index;
    if (obj->pad & BTN_B) {
        obj->side = 1;
        obj->mode = 1;
    }
    if (obj->pad & BTN_A) {
        obj->mode = 3;
    }
}

/* Hit editor: chooses and changes one value of a shape */
void dbgedit_hit_change_shape_value(DbgObj *edit)
{
    if (edit->held == BTN_UP || edit->held == BTN_DOWN || edit->held == BTN_LEFT ||
        edit->held == BTN_RIGHT) {
        if (edit->pad & BTN_UP) {
            if (--edit->list_row >= edit->list_count) {
                edit->list_row = 0;
            }
        }
        if (edit->pad & BTN_DOWN) {
            if (++edit->list_row >= edit->list_count) {
                edit->list_row = edit->list_count - 1;
            }
        }
    }
    edit->value = (short *)&edit->list[edit->list_row];
    if (edit->pad & BTN_LEFT) {
        *edit->value = *edit->value - 1;
    }
    if (edit->pad & BTN_RIGHT) {
        *edit->value = *edit->value + 1;
    }
}

/* Hit editor group 0: changes the shape of an entry */
void dbgedit_hit_edit_shape_a(DbgObj *edit)
{
    if (edit->pad & BTN_B) {
        edit->mode = 2;
    }
    edit->entry = (HitEntry *)g_hit_table_desc[edit->table][0] + edit->atk_count * edit->atk_set +
                  edit->atk_col;
    edit->list = g_hit_table_desc[edit->table][2] +
                 k_dbgedit_hit_row_widths_a[edit->entry->shape] * edit->entry->index;
    dbgedit_hit_change_shape_value(edit);
}

/* Hit editor group 1: changes the shape of an entry */
void dbgedit_hit_edit_shape_b(DbgObj *edit)
{
    if (edit->pad & BTN_B) {
        edit->mode = 2;
    }
    edit->entry = (HitEntry *)g_hit_table_desc[edit->table][1] + edit->def_count * edit->def_set +
                  edit->def_col;
    edit->list = g_hit_table_desc[edit->table][2] +
                 k_dbgedit_hit_row_widths_a[edit->entry->shape] * edit->entry->index;
    dbgedit_hit_change_shape_value(edit);
}

/* Hit editor group 2: changes the shape of an entry */
void dbgedit_hit_edit_shape_c(DbgObj *edit)
{
    if (edit->pad & BTN_B) {
        edit->mode = 2;
    }
    edit->entry = (HitEntry *)g_hit_table_desc[edit->table][1] + edit->def_count * edit->def_set +
                  edit->def_col;
    edit->list = g_hit_table_desc[edit->table][edit->entry->shape + 3] +
                 k_dbgedit_hit_row_widths_b[edit->entry->shape] * edit->entry->index;
    dbgedit_hit_change_shape_value(edit);
}

/* Hit editor: runs the handler of the current group and step */
void dbgedit_hit_update(DbgObj *edit)
{
    DbgFuncTab tab;

    tab = k_dbgedit_hit_handlers;
    edit->atk_count = k_dbgedit_hit_step_sizes[0][edit->id];
    edit->def_count = k_dbgedit_hit_step_sizes[1][edit->id];
    switch (tab.f[edit->side][edit->mode](edit)) {
    }
    edit->atk = (HitEntry *)g_hit_table_desc[edit->table][0] + edit->atk_count * edit->atk_set;
    edit->def = (HitEntry *)g_hit_table_desc[edit->table][1] + edit->def_count * edit->def_set;
    if (edit->id == 2 && (edit->held & BTN_B)) {
        dbgedit_select_object((DbgEdit *)edit);
    }
}
