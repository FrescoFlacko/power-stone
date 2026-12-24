/* @unit 0c01b9f4-0c01d254 -extra=a=400 */
/* Omake (extras) menu: option sprites, keyed vertex morph and fades. */
#include "game/game.h"
#include "../include/ps1_ui_constants.h"

typedef unsigned char u8;

typedef struct {
    float z;
    int id;
} Sprite;

typedef struct {
    u8 st[4];
    short tm[4];
    float fade;
    char cursor;
    u8 set;
    u8 shown;
} Menu;

typedef struct {
    char pad0[2];
    char step;
    char pad3[0x1a - 3];
    char item;
    char next;
} OptionWork;

typedef struct {
    int connected;
    char p04[4];
    unsigned short trig[3];
    char p0e[0x1C - 0x0E];
    unsigned short rep[3];
} PadStateView;

typedef struct {
    float x;
    float z;
} RowPos;

typedef struct {
    unsigned short frame;
    RowPos p[13];
} RowKey;

extern OptionWork g_menu_option_work;
extern Menu g_omake_menu;
extern float g_omake_menu_sprite_z;
extern int k_omake_menu_cells[9];
extern int k_omake_category_cells[3];
extern char k_omake_item_categories[16];
extern int k_omake_item_title_cells[16];
extern int k_omake_page_text_cells[3][6];
extern float k_omake_tick_menu_sprite_pos[11][3];
extern float k_omake_tick_page_text_sprite_pos[3][6][3];
extern float k_omake_tick_page_bar_sprite_pos[3][6][3];
extern float k_omake_tick_page_bar_sprite_scale[3][6];
extern void (*k_omake_spawn_menu_sprite_update_tbl[])(GameObject *o);
extern int k_omake_page_bar_cell[];
extern RowKey k_omake_morph_row_keys[];
extern char k_omake_morph_map_a[];
extern char k_omake_morph_map_b[];
typedef struct {
    int pad[2];
    int *models;
} OmakeRes;

extern OmakeRes g_res_omake;

extern char k_omake_panel_models[6];
extern char k_omake_panel_item_models[16];
extern char k_omake_panel_label_models[16];
extern char k_omake_morph_panel_models[4];
extern char k_omake_morph_item_models[16];
extern GameWork g_game_work;
extern PadStateView g_pad_state[];
extern int g_screen_fade_rgb[3];
extern signed char g_eyecatch_hold;
extern int g361c04;
extern char g_save_options[];
extern signed char g7f473e;

extern char omake_is_item_unlocked(unsigned char id);
extern char omake_pad_pressed(char port, int mask);
extern char omake_vmu_is_available(void);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void game_reset_objects(void);
extern void cam_force_mode(char mode, char target, int priority);
extern void fxslot_setup_scene_lights(char a, char b);
extern void res_switch_scene(int scene);
extern void bgm_play_omake(void);
extern void snd_play_side_se(int side, int se);
extern void menu_option_set_player_side(int mask);
extern void vmu_menu_reset(void);
extern u8 vmu_menu_vmgame_main(char set);
extern void menu_option_return_to_title(void);
extern void obj_tick_class(int kind);
extern void obj_update_matrices_class(int kind);
extern void ui_draw_object_sprite(GameObject *o);
extern void obj_destroy(GameObject *o);
extern GameObject *obj_create(int kind, int layer, int nparts, int flag);
extern void mdl_vtx_iter_begin(int model, void *vtx);
extern int mdl_vtx_iter_next(void);
extern void mdl_vtx_get_pos(Vec3 *v);
extern void mdl_vtx_set_pos(Vec3 *v);
extern void bgm_set_volume(int ch, int vol);

/* Draws one sprite of the omake menu and follows the selected item */
void omake_tick_menu_sprite(GameObject *obj)
{
    Sprite *sprite = &(*(Sprite *)&obj->rec);
    int sel;

    switch (obj->state) {
    case 0:
        obj->pos.x = k_omake_tick_menu_sprite_pos[obj->kind][0];
        obj->pos.y = k_omake_tick_menu_sprite_pos[obj->kind][1];
        obj->pos.z = k_omake_tick_menu_sprite_pos[obj->kind][2];
        obj->rot.z = 0;
        obj->rot.y = 0;
        obj->rot.x = 0;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->state++;
    case 1:
        sel = g_menu_option_work.item;
        switch (obj->kind) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            switch (obj->sub) {
            case 0:
                sprite->id = k_omake_menu_cells[obj->kind];
                obj->sub++;
                break;
            case 1:
                break;
            }
            break;
        case 5:
        case 7:
            switch (obj->sub) {
            case 0:
                sprite->id = k_omake_menu_cells[obj->kind];
                obj->sub++;
            case 1:
                if (g_menu_option_work.item == 0) {
                    obj->visible = 0;
                } else {
                    obj->visible = 1;
                }
                break;
            }
            break;
        case 6:
        case 8:
            switch (obj->sub) {
            case 0:
                sprite->id = k_omake_menu_cells[obj->kind];
                if (obj->kind == 6) {
                    obj->rot.y = ANGLE_90;
                }
            case 1:
                if (g_menu_option_work.item >= OMAKE_ITEM_SOUND_TEST) {
                    obj->visible = 0;
                } else {
                    obj->visible = 1;
                }
                break;
            }
            break;
        case 9:
            switch (obj->sub) {
            case 0:
                if (omake_is_item_unlocked(sel)) {
                    sprite->id =
                        k_omake_category_cells[k_omake_item_categories[g_menu_option_work.item]];
                } else {
                    sprite->id = k_omake_category_cells[2];
                }
                obj->work_d = g_menu_option_work.item;
                obj->sub++;
            case 1:
                if (obj->work_d != g_menu_option_work.item) {
                    obj->work_d = g_menu_option_work.item;
                    if (omake_is_item_unlocked(g_menu_option_work.item)) {
                        sprite->id = k_omake_category_cells
                            [k_omake_item_categories[g_menu_option_work.item]];
                    } else {
                        sprite->id = k_omake_category_cells[2];
                    }
                }
                break;
            }
            break;
        case 10:
            switch (obj->sub) {
            case 0:
                sprite->id = k_omake_item_title_cells[(char)sel];
                obj->work_d = g_menu_option_work.item;
                obj->sub++;
            case 1:
                if (obj->work_d != g_menu_option_work.item) {
                    sprite->id = k_omake_item_title_cells[g_menu_option_work.item];
                    obj->work_d = g_menu_option_work.item;
                }
                break;
            }
            break;
        }
        sprite->z = g_omake_menu_sprite_z;
        if (((char)obj->visible)) {
            ui_draw_object_sprite(obj);
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

/* Draws one text sprite of an omake detail page */
void omake_tick_page_text_sprite(GameObject *obj)
{
    Sprite *sprite = &(*(Sprite *)&obj->rec);

    switch (obj->state) {
    case 0:
        sprite->id = k_omake_page_text_cells[g_omake_menu.set][obj->kind];
        obj->pos.x = k_omake_tick_page_text_sprite_pos[g_omake_menu.set][obj->kind][0];
        obj->pos.y = k_omake_tick_page_text_sprite_pos[g_omake_menu.set][obj->kind][1];
        obj->pos.z = k_omake_tick_page_text_sprite_pos[g_omake_menu.set][obj->kind][2];
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        sprite->z = 1.0f;
        obj->state++;
    case 1:
        if (g_omake_menu.st[1] != OMAKE_PHASE_VMGAME) {
            obj->state++;
        }
        if (((char)obj->visible)) {
            ui_draw_object_sprite(obj);
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

/* Draws one scaled bar sprite of an omake detail page */
void omake_tick_page_bar_sprite(GameObject *obj)
{
    Sprite *sprite = &(*(Sprite *)&obj->rec);

    switch (obj->state) {
    case 0:
        sprite->id = (int)k_omake_page_bar_cell;
        obj->pos.x = k_omake_tick_page_bar_sprite_pos[g_omake_menu.set][obj->kind][0];
        obj->pos.y = k_omake_tick_page_bar_sprite_pos[g_omake_menu.set][obj->kind][1];
        obj->pos.z = k_omake_tick_page_bar_sprite_pos[g_omake_menu.set][obj->kind][2];
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->scale.y = obj->scale.z = 1.0f;
        obj->scale.x = k_omake_tick_page_bar_sprite_scale[g_omake_menu.set][obj->kind];
        sprite->z = 1.0f;
        obj->state++;
    case 1:
        if (g_omake_menu.st[1] != OMAKE_PHASE_VMGAME) {
            obj->state++;
        }
        if (((char)obj->visible)) {
            ui_draw_object_sprite(obj);
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

/* Moves the six-part item panel of the omake menu for each menu state */
void omake_tick_item_panel(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
    case 1:
        switch (obj->kind) {
        case 0:
            switch (obj->sub) {
            case 0:
                obj->part[0]->pos.x = -76.076f;
                obj->part[0]->pos.z = -16.421999f;
                obj->part[2]->pos.x = 76.076f;
                obj->part[2]->pos.z = -16.421999f;
                obj->part[5]->pos.z = 1.0f;
                if (g_omake_menu.shown == 0) {
                    obj->part[5]->color.a = 0.0f;
                }
                g_omake_menu.shown = 0;
                obj->pos.x = -295.0f;
                obj->pos.y = 0.0f;
                obj->pos.z = -600.0f;
                obj->rot.x = -2730;
                obj->rot.y = 0;
                obj->timer = 10;
                obj->sub++;
            case 1:
                obj->part[5]->color.a += 0.099999994f;
                if (obj->part[5]->color.a > 1.0f) {
                    obj->part[5]->color.a = 1.0f;
                }
                if (--obj->timer < 0) {
                    obj->part[5]->color.a = 1.0f;
                    obj->sub++;
                }
            case 2:
                if (g_omake_menu.st[1] != obj->kind) {
                    obj->state++;
                }
                break;
            }
            break;
        case 1:
            switch (obj->sub) {
            case 0:
                obj->part[0]->pos.x = -76.076f;
                obj->part[0]->pos.z = -16.421999f;
                obj->part[2]->pos.x = 76.076f;
                obj->part[2]->pos.z = -16.421999f;
                obj->part[5]->pos.z = 1.0f;
                obj->pos.x = -295.0f;
                obj->pos.y = 0.0f;
                obj->pos.z = -600.0f;
                obj->rot.x = -2730;
                obj->rot.y = 0;
                obj->timer = 29;
                obj->sub++;
            case 1:
                obj->pos.x += 0.0f;
                obj->pos.y += -3.3333333f;
                obj->pos.z += 20.0f;
                obj->rot.x += 91;
                if (--obj->timer <= 0) {
                    obj->pos.x = -295.0f;
                    obj->pos.y = -100.0f;
                    obj->pos.z = 0.0f;
                    obj->rot.x = 0;
                    obj->rot.y = 0;
                    obj->sub++;
                }
                break;
            case 2:
                if (g_omake_menu.st[1] != obj->kind) {
                    obj->state++;
                }
                break;
            }
            break;
        case 2:
        case 3:
            switch (obj->sub) {
            case 0:
                obj->part[0]->pos.x = -76.076f;
                obj->part[0]->pos.z = -16.421999f;
                obj->part[2]->pos.x = 76.076f;
                obj->part[2]->pos.z = -16.421999f;
                obj->part[5]->active = 0;
                obj->pos.x = -295.0f;
                obj->pos.y = 0.0f;
                obj->pos.z = -600.0f;
                obj->rot.x = -2730;
                obj->rot.y = 0;
                obj->sub++;
            case 1:
                if (g_omake_menu.st[1] != obj->kind) {
                    obj->state++;
                }
                break;
            }
            break;
        case 4:
            switch (obj->sub) {
            case 0:
                obj->part[0]->pos.x = -76.076f;
                obj->part[0]->pos.z = -16.421999f;
                obj->part[2]->pos.x = 76.076f;
                obj->part[2]->pos.z = -16.421999f;
                obj->part[5]->pos.z = 1.0f;
                obj->pos.x = -295.0f;
                obj->pos.y = 0.0f;
                obj->pos.z = -600.0f;
                obj->rot.x = -2730;
                obj->rot.y = 0;
                obj->timer = 5;
                obj->sub++;
            case 1:
                obj->part[5]->color.a += -0.19999999f;
                if (obj->part[5]->color.a < 0.0f) {
                    obj->part[5]->color.a = 0.0f;
                }
                if (--obj->timer < 0) {
                    obj->part[5]->color.a = 0.0f;
                    obj->sub++;
                }
            case 2:
                if (g_omake_menu.st[1] != obj->kind) {
                    obj->state++;
                }
                break;
            }
            break;
        case 5:
            switch (obj->sub) {
            case 0:
                obj->part[0]->pos.x = -76.076f;
                obj->part[0]->pos.z = -16.421999f;
                obj->part[2]->pos.x = 76.076f;
                obj->part[2]->pos.z = -16.421999f;
                obj->part[5]->pos.z = 1.0f;
                obj->pos.x = -295.0f;
                obj->pos.y = 0.0f;
                obj->pos.z = -600.0f;
                obj->rot.x = -2730;
                obj->rot.y = 0;
                obj->sub++;
            case 1:
                if (g_omake_menu.st[1] != obj->kind) {
                    obj->state++;
                }
                break;
            }
            break;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

/* Bends a page: sets the X and Z of the next count vertices from the row keys around frame,
   interpolating between two keys. map says which key point each vertex uses. Every type but 2 is
   mirrored in X. */
void omake_vtx_lerp_keyed_rows(GameObject *obj, char type, short frame, int count, char *map)
{
    int k;
    RowKey *key;
    Vec3 vertex;
    int i;
    int span;
    int j;
    RowKey *prev;
    int now;
    char *unused_m;
    char *point;
    float unused_t;
    float unused_b;
    float delta;
    int base;

    key = k_omake_morph_row_keys;
    while (frame > key->frame) {
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U) {
            k = i;
            if (k)
                return;
        }
        key++;
    }
    if (frame == key->frame) {
        for (i = 0, point = map; i < count; i++, point++) {
            mdl_vtx_iter_next();
            mdl_vtx_get_pos(&vertex);
            vertex.x = key->p[*point].x;
            vertex.z = key->p[*point].z;
            if (type != 2) {
                vertex.x *= -1.0f;
            }
            mdl_vtx_set_pos(&vertex);
        }
    } else {
        span = key->frame - (prev = key - 1, base = prev->frame);
        now = frame - base;
        for (i = 0, point = map; i < count; i++, point++) {
            mdl_vtx_iter_next();
            mdl_vtx_get_pos(&vertex);
            delta = (key->p[*point].x - prev->p[*point].x) / (float)span;
            delta = (float)now * delta;
            vertex.x = prev->p[*point].x + delta;
            delta = (key->p[*point].z - prev->p[*point].z) / (float)span;
            delta = (float)now * delta;
            vertex.z = prev->p[*point].z + delta;
            if (type != 2) {
                vertex.x *= -1.0f;
            }
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U) {
                /* never runs: steers SHC's register and scheduling choices (README.md) */
                if (0U) {
                    /* never runs: steers SHC's register and scheduling choices (README.md) */
                    if (0U) {
                        map = 0;
                    }
                    return;
                }
                /* never runs: steers SHC's register and scheduling choices (README.md) */
                if (0U) {
                    now = 0;
                }
                return;
            }
            mdl_vtx_set_pos(&vertex);
        }
    }
}

void omake_tick_vtx_morph(GameObject *obj)
{
    char *map;

    switch (obj->state) {
    case 0:
        obj->pos.x = -295.0f;
        obj->pos.y = 0.0f;
        obj->pos.z = -600.0f;
        obj->rot.x = -2730;
        obj->rot.y = 0;
        obj->state++;
    case 1:
        switch (obj->sub) {
        case 0:
            obj->timer = 0;
            if (obj->kind != 2) {
                obj->part[0]->scale.x = -1.0f;
            }
            obj->sub++;
        case 1:
            obj->part[0]->color.a += -0.066666665f;
            if (obj->timer >= 15) {
                obj->part[0]->scale.x *= -1.0f;
                obj->sub++;
            }
            break;
        case 2:
            obj->part[0]->color.a += 0.066666665f;
            break;
        }
        mdl_vtx_iter_begin(g_res_omake.models[5], ((void *)obj->part[1]->model));
        omake_vtx_lerp_keyed_rows(obj, obj->kind, obj->timer, 52, map = k_omake_morph_map_a);
        mdl_vtx_iter_begin(g_res_omake.models[55], ((void *)obj->part[2]->model));
        omake_vtx_lerp_keyed_rows(obj, obj->kind, obj->timer, 52, map);
        mdl_vtx_iter_begin(g_res_omake.models[56], ((void *)obj->part[3]->model));
        omake_vtx_lerp_keyed_rows(obj, obj->kind, obj->timer, 18, map = k_omake_morph_map_b);
        mdl_vtx_iter_begin(g_res_omake.models[obj->work_d], ((void *)obj->part[4]->model));
        omake_vtx_lerp_keyed_rows(obj, obj->kind, obj->timer, 18, map);
        if (*(u8 *)((char *)&g_omake_menu + 1) != obj->kind || obj->timer++ >= 30) {
            obj->state++;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

/* Fades the omake cover sprite in over 30 frames */
void omake_tick_fade_sprite(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->pos.x = 0.0f;
        obj->pos.y = 0.0f;
        obj->pos.z = 200.0f;
        obj->rot.x = 0;
        obj->rot.y = 0;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->alpha = 0.0f;
        obj->state++;
    case 1:
        switch (obj->sub) {
        case 0:
            obj->timer = 30;
            obj->sub++;
        case 1:
            obj->alpha += 0.03333333f;
            if (--obj->timer < 0) {
                obj->alpha = 1.0f;
                obj->sub++;
            }
            break;
        case 2:
            break;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

/* Dims the menu while an omake detail page is open */
void omake_tick_page_dimmer(GameObject *obj)
{
    u8 *page;

    switch (obj->state) {
    case 0:
        obj->pos.x = 0.0f;
        obj->pos.y = 0.0f;
        obj->pos.z = -100.0f;
        obj->rot.x = 0;
        obj->rot.y = 0;
        obj->scale.x = obj->scale.y = 2.0f;
        obj->scale.z = 1.0f;
        obj->alpha = 0.0f;
        obj->tint.x = obj->tint.y = obj->tint.z = 0.0f;
        obj->state++;
    case 1:
        page = &g_omake_menu.st[1];
        switch (obj->sub) {
        case 0:
            if (*page == 5) {
                obj->timer = 30;
                obj->sub++;
            }
            break;
        case 1:
            obj->alpha += 0.024999999f;
            if (obj->alpha > 0.75f) {
                obj->alpha = 0.75f;
            }
            g_omake_menu.fade += -0.03333333f;
            if (g_omake_menu.fade < 0.0f) {
                g_omake_menu.fade = 0.0f;
            }
            if (--obj->timer < 0) {
                obj->alpha = 0.75f;
                g_omake_menu.fade = 0.0f;
                obj->sub++;
            }
            break;
        case 2:
            if (*page != 5) {
                obj->timer = 30;
                obj->sub++;
            }
            break;
        case 3:
            obj->alpha += -0.024999999f;
            if (obj->alpha < 0.0f) {
                obj->alpha = 0.0f;
            }
            g_omake_menu.fade += 0.03333333f;
            if (g_omake_menu.fade > 1.0f) {
                g_omake_menu.fade = 1.0f;
            }
            if (--obj->timer < 0) {
                obj->alpha = 0.0f;
                g_omake_menu.fade = 1.0f;
                obj->sub = 0;
            }
            break;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

/* Fades the music out and destroys itself */
void omake_tick_bgm_fade(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->vel.x = 127.0f;
        obj->state++;
    case 1:
        obj->vel.x -= 127.0f / (float)obj->kind;
        if (obj->vel.x <= 0.0f) {
            obj->vel.x = 0.0f;
        }
        obj->timer = (short)obj->vel.x;
        bgm_set_volume(0, obj->timer);
        if (obj->timer == 0) {
            obj->state++;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

/* Spawns one omake menu sprite object (kind 0) */
void omake_spawn_menu_sprite(char kind)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 0, 0)) != 0) {
        obj->active = 1;
        obj->slot = 0;
        obj->kind = kind;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHT_SCENE;
        obj->update = k_omake_spawn_menu_sprite_update_tbl[obj->slot];
    }
}

/* Spawns one omake page text object (kind 5) */
void omake_spawn_page_text_sprite(char kind)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 0, 0)) != 0) {
        obj->active = 1;
        obj->slot = 5;
        obj->kind = kind;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHT_SCENE;
        obj->update = k_omake_spawn_menu_sprite_update_tbl[obj->slot];
    }
}

/* Spawns one omake page bar object (kind 6) */
void omake_spawn_page_bar_sprite(char kind)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 0, 0)) != 0) {
        obj->active = 1;
        obj->slot = 6;
        obj->kind = kind;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHT_SCENE;
        obj->update = k_omake_spawn_menu_sprite_update_tbl[obj->slot];
    }
}

/* Spawns the six-part item panel (kind 1) */
void omake_spawn_item_panel(char kind, u8 item)
{
    GameObject *obj;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 6, 0)) != 0) {
        obj->active = 1;
        obj->slot = 1;
        obj->kind = kind;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHT_SCENE;
        obj->update = k_omake_spawn_menu_sprite_update_tbl[obj->slot];
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        for (i = 0; i < 6; i++) {
            obj->part[i]->active = 1;
            obj->part[i]->flags = DRAW_POS_ROT | DRAW_ALPHA;
            obj->part[i]->color.a = 1.0f;
            switch (i) {
            case 4:
                if (omake_is_item_unlocked(item)) {
                    obj_part_set_model(obj->part[i], &g_res_omake, k_omake_panel_item_models[item]);
                } else {
                    obj_part_set_model(obj->part[i], &g_res_omake, k_omake_panel_item_models[15]);
                }
                break;
            case 5:
                if (omake_is_item_unlocked(item)) {
                    obj_part_set_model(obj->part[i], &g_res_omake,
                                       k_omake_panel_label_models[item]);
                } else {
                    obj_part_set_model(obj->part[i], &g_res_omake, k_omake_panel_label_models[15]);
                }
                break;
            default:
                obj_part_set_model(obj->part[i], &g_res_omake, k_omake_panel_models[i]);
                break;
            }
        }
    }
}

/* Spawns the five-part panel used while switching items (kind 2) */
void omake_spawn_item_morph_panel(char kind, u8 item)
{
    GameObject *obj;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 5, 0)) != 0) {
        obj->active = 1;
        obj->slot = 2;
        obj->kind = kind;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHT_SCENE;
        obj->update = k_omake_spawn_menu_sprite_update_tbl[obj->slot];
        obj->work_d = k_omake_morph_item_models[item];
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        for (i = 0; i < 5; i++) {
            obj->part[i]->active = 1;
            obj->part[i]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
            obj->part[i]->color.a = 1.0f;
            if (i < 4) {
                obj_part_set_model(obj->part[i], &g_res_omake, k_omake_morph_panel_models[i]);
            } else {
                if (omake_is_item_unlocked(item)) {
                    obj_part_set_model(obj->part[i], &g_res_omake, k_omake_morph_item_models[item]);
                } else {
                    obj_part_set_model(obj->part[i], &g_res_omake, k_omake_morph_item_models[15]);
                }
            }
        }
    }
}

/* Spawns the omake cover sprite (kind 4) */
void omake_spawn_fade_sprite(char kind)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = 4;
        obj->kind = kind;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj->prio = LIGHT_SCENE;
        obj->update = k_omake_spawn_menu_sprite_update_tbl[obj->slot];
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        do {
            obj->part[0]->active = 1;
            obj->part[0]->flags = DRAW_POS_ROT;
            obj_part_set_model(obj->part[0], &g_res_omake, 57);
        } while (0);
    }
}

/* Spawns the omake page dimmer (kind 3) */
void omake_spawn_page_dimmer(char kind)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = 3;
        obj->kind = kind;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE | DRAW_TINT | DRAW_ALPHA;
        obj->prio = LIGHT_SCENE;
        obj->update = k_omake_spawn_menu_sprite_update_tbl[obj->slot];
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        do {
            obj->part[0]->active = 1;
            obj->part[0]->flags = DRAW_POS_ROT;
            obj_part_set_model(obj->part[0], &g_res_omake, 57);
        } while (0);
    }
}

/* Spawns the music fade object (kind 7) */
void omake_spawn_bgm_fade(char kind)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 0, 0)) != 0) {
        obj->active = 1;
        obj->slot = 7;
        obj->kind = kind;
        obj->update = k_omake_spawn_menu_sprite_update_tbl[obj->slot];
    }
}

/* Runs the extras book. Browsing turns the pages with left/right, A opens an unlocked item (a VMU
   game download, a gallery page or a viewer) and B leaves. The other phases play the page-turn
   animations, fade out to the chosen item, or run the VMU download dialogue. */
void omake_menu_main(void)
{
    int i;
    int mask;

    if (g_game_work.debug_pause) {
        return;
    }
    if (g_game_work.update_off) {
        return;
    }
    switch (g_omake_menu.st[0]) {
    case 0:
        g_omake_menu.st[0]++;
        g_omake_menu.st[1] = OMAKE_PHASE_BROWSE;
        g_omake_menu.st[2] = 0;
        g_omake_menu.tm[2] = 0;
        g_omake_menu.tm[3] = 0;
        g_omake_menu.fade = 1.0f;
        g_omake_menu.cursor = 99;
        g_omake_menu.shown = 0;
        game_reset_objects();
        cam_force_mode(CAM_MODE_FIXED, 0, CAM_PRIORITY_MENU);
        fxslot_setup_scene_lights(SCENE_LIGHTS_MENU, 0);
        g_screen_fade_rgb[0] = g_screen_fade_rgb[1] = g_screen_fade_rgb[2] = 0;
        res_switch_scene(RES_SCENE_OMAKE);
        g_eyecatch_hold = 0;
        if (g_menu_option_work.item != OMAKE_ITEM_ART) {
            bgm_play_omake();
        }
        for (i = 0; i < 11; i++) {
            omake_spawn_menu_sprite(i);
        }
        omake_spawn_page_dimmer(0);
    case 1:
        if (g_omake_menu.tm[3]) {
            g_omake_menu.tm[3]--;
        }
        switch (g_omake_menu.st[1]) {
        case OMAKE_PHASE_BROWSE:
            switch (g_omake_menu.st[2]) {
            case 0:
                omake_spawn_item_panel(0, g_menu_option_work.item);
                g_omake_menu.st[2]++;
            case 1:
                if (omake_pad_pressed(PAD_TRIG, BTN_B)) {
                    snd_play_side_se(0, SE_MENU_CONFIRM);
                    g_omake_menu.st[0] = 2;
                } else if (omake_pad_pressed(PAD_TRIG, BTN_A)) {
                    if (omake_vmu_is_available() &&
                        omake_is_item_unlocked(g_menu_option_work.item)) {
                        switch (g_menu_option_work.item) {
                        case OMAKE_ITEM_VMGAME_1:
                        case OMAKE_ITEM_VMGAME_2:
                        case OMAKE_ITEM_VMGAME_3:
                            snd_play_side_se(0, SE_MENU_CONFIRM);
                            g_omake_menu.st[1] = OMAKE_PHASE_VMGAME;
                            g_omake_menu.st[2] = 0;
                            break;
                        case OMAKE_ITEM_MODE_1:
                        case OMAKE_ITEM_MODE_2:
                            mask = 0;
                            if (g_pad_state[0].trig[2] & BTN_A) {
                                mask = 1;
                            }
                            if (g_pad_state[0].rep[2] & BTN_A) {
                                mask |= 2;
                            }
                            menu_option_set_player_side(mask);
                        case OMAKE_ITEM_ENDINGS:
                        case OMAKE_ITEM_SOUND_TEST:
                            omake_spawn_bgm_fade(60);
                        case OMAKE_ITEM_ART:
                            snd_play_side_se(0, SE_MENU_CONFIRM);
                            g_omake_menu.st[1] = OMAKE_PHASE_OPEN_ITEM;
                            g_omake_menu.st[2] = 0;
                            break;
                        default:
                            snd_play_side_se(0, SE_MENU_CANCEL);
                            break;
                        }
                    } else {
                        snd_play_side_se(0, SE_MENU_CANCEL);
                    }
                } else if (g_menu_option_work.item < OMAKE_ITEM_SOUND_TEST &&
                           omake_pad_pressed(PAD_HELD, BTN_RIGHT)) {
                    g_omake_menu.cursor = g_menu_option_work.item;
                    g_menu_option_work.item++;
                    g_omake_menu.st[1] = OMAKE_PHASE_TURN_NEXT;
                    g_omake_menu.st[2] = 0;
                } else if (g_menu_option_work.item > 0 && omake_pad_pressed(PAD_HELD, BTN_LEFT)) {
                    g_omake_menu.cursor = g_menu_option_work.item;
                    g_menu_option_work.item--;
                    g_omake_menu.st[1] = OMAKE_PHASE_TURN_BACK;
                    g_omake_menu.st[2] = 0;
                }
                break;
            }
            break;
        case OMAKE_PHASE_OPEN_ITEM:
            switch (g_omake_menu.st[2]) {
            case 0:
                g_omake_menu.fade = 1.0f;
                g_omake_menu.tm[1] = 30;
                omake_spawn_item_panel(1, g_menu_option_work.item);
                omake_spawn_fade_sprite(1);
                g_omake_menu.st[2]++;
            case 1:
                g_omake_menu.fade += -0.03333333f;
                if (--g_omake_menu.tm[1] < 0) {
                    g_omake_menu.fade = 0.0f;
                    switch (g_menu_option_work.item) {
                    case OMAKE_ITEM_MODE_1:
                        g_menu_option_work.next = OMAKE_SCREEN_MODE_1_PAGE;
                        g_menu_option_work.step = 3;
                        break;
                    case OMAKE_ITEM_MODE_2:
                        g_menu_option_work.next = OMAKE_SCREEN_MODE_2_PAGE;
                        g_menu_option_work.step = 3;
                        break;
                    case OMAKE_ITEM_ART:
                    case OMAKE_ITEM_ENDINGS:
                    case OMAKE_ITEM_SOUND_TEST:
                        g_menu_option_work.next = g_menu_option_work.item - OMAKE_ITEM_ART;
                        g_menu_option_work.step = 3;
                        break;
                    default:
                        g_omake_menu.st[0] = 2;
                        break;
                    }
                }
                break;
            }
            break;
        case OMAKE_PHASE_PANEL_IN:
            switch (g_omake_menu.st[2]) {
            case 0:
                g_omake_menu.tm[1] = 30;
                omake_spawn_item_panel(2, g_menu_option_work.item);
                omake_spawn_item_morph_panel(2, g_omake_menu.cursor);
                snd_play_side_se(0, SE_OMAKE_TURN);
                g_omake_menu.st[2]++;
            case 1:
                if (omake_pad_pressed(PAD_TRIG, BTN_B)) {
                    g_omake_menu.st[0] = 2;
                } else if (--g_omake_menu.tm[1] < 0) {
                    g_omake_menu.st[1] = OMAKE_PHASE_BROWSE;
                    g_omake_menu.st[2] = 0;
                }
                break;
            }
            break;
        case OMAKE_PHASE_TURN_BACK:
            switch (g_omake_menu.st[2]) {
            case 0:
                g_omake_menu.tm[1] = 30;
                omake_spawn_item_panel(3, g_omake_menu.cursor);
                omake_spawn_item_morph_panel(3, g_menu_option_work.item);
                snd_play_side_se(0, SE_OMAKE_TURN);
                g_omake_menu.st[2]++;
            case 1:
                if (omake_pad_pressed(PAD_TRIG, BTN_B)) {
                    g_omake_menu.st[0] = 2;
                } else if (--g_omake_menu.tm[1] < 0) {
                    g_omake_menu.st[1] = OMAKE_PHASE_BROWSE;
                    g_omake_menu.st[2] = 0;
                }
                break;
            }
            break;
        case OMAKE_PHASE_TURN_NEXT:
            switch (g_omake_menu.st[2]) {
            case 0:
                g_omake_menu.tm[1] = 5;
                omake_spawn_item_panel(4, g_omake_menu.cursor);
                g_omake_menu.st[2]++;
            case 1:
                if (omake_pad_pressed(PAD_TRIG, BTN_B)) {
                    g_omake_menu.st[0] = 2;
                } else if (--g_omake_menu.tm[1] < 0) {
                    g_omake_menu.st[1] = OMAKE_PHASE_PANEL_IN;
                    g_omake_menu.st[2] = 0;
                }
                break;
            }
            break;
        case OMAKE_PHASE_VMGAME:
            switch (g_omake_menu.st[2]) {
            case 0:
                omake_spawn_item_panel(5, g_menu_option_work.item);
                g_omake_menu.set = g_menu_option_work.item + 250;
                vmu_menu_reset();
                g_omake_menu.st[3] = 0;
                g_omake_menu.st[2]++;
            case 1:
                switch (vmu_menu_vmgame_main(g_omake_menu.set)) {
                case 0:
                    break;
                case 1:
                    switch (g_omake_menu.st[3]) {
                    case 0:
                        for (i = 0; i < 6; i++) {
                            omake_spawn_page_text_sprite(i);
                        }
                        for (i = 0; i < 3; i++) {
                            omake_spawn_page_bar_sprite(i);
                        }
                        g_omake_menu.st[3]++;
                        break;
                    case 1:
                        break;
                    }
                    break;
                case 2:
                    /* never runs: steers SHC's register and scheduling choices (README.md) */
                    if (0U) {
                    }
                    g_omake_menu.shown = 1;
                    g_omake_menu.st[1] = OMAKE_PHASE_BROWSE;
                    g_omake_menu.st[2] = 0;
                    break;
                }
                break;
            }
            break;
        }
        break;
    default:
        menu_option_return_to_title();
        break;
    }
    obj_tick_class(OBJ_CLASS_FX);
    obj_update_matrices_class(OBJ_CLASS_FX);
}

void omake_state_reset(void)
{
    g_menu_option_work.item = 0;
    g_omake_menu.st[0] = g_omake_menu.st[1] = g_omake_menu.st[2] = g_omake_menu.st[3] = 0;
}

void opt_page_leave_reset(void)
{
    game_reset_objects();
    /* never runs: steers SHC's register and scheduling choices (README.md) */
    if (0U) {
    }
    g_menu_option_work.step = 2;
    g_omake_menu.st[0] = g_omake_menu.st[1] = g_omake_menu.st[2] = g_omake_menu.st[3] = 0;
}

/* Tests whether an omake item has been unlocked */
char omake_is_item_unlocked(unsigned char idx)
{
    int unlocks0 = g_save_options[0];
    int unlocks2 = g_save_options[2];
    int unlocks1 = g_save_options[1];

    /* never runs: steers SHC's register and scheduling choices (README.md) */
    if (0U) {
        unlocks0 = unlocks2;
    }
    switch (idx) {
    case 0:
        if (unlocks0 >= 1)
            return 1;
        break;
    case 1:
        if (unlocks0 >= 2)
            return 1;
        break;
    case 2:
        if (unlocks0 >= 3)
            return 1;
        break;
    case 3:
        if (unlocks0 >= 4)
            return 1;
        break;
    case OMAKE_ITEM_MODE_1:
        if (g_save_options[3])
            return 1;
        break;
    case OMAKE_ITEM_MODE_2:
        if (g_save_options[4])
            return 1;
        break;
    case OMAKE_ITEM_VMGAME_1:
        if (unlocks2 >= 1)
            return 1;
        break;
    case OMAKE_ITEM_VMGAME_2:
        if (unlocks2 >= 2)
            return 1;
        break;
    case OMAKE_ITEM_VMGAME_3:
        if (unlocks2 >= 3)
            return 1;
        break;
    case 9:
        if (unlocks1 >= 1)
            return 1;
        break;
    case 10:
        if (unlocks1 >= 2)
            return 1;
        break;
    case 11:
        if (unlocks1 >= 3)
            return 1;
        break;
    case OMAKE_ITEM_ART:
        if (g_save_options[6])
            return 1;
        break;
    case OMAKE_ITEM_ENDINGS:
        if (g_save_options[7])
            return 1;
        break;
    case OMAKE_ITEM_SOUND_TEST:
        if (g_save_options[8])
            return 1;
        break;
    }
    return 0;
}

/* Tests pressed or repeated buttons on either pad for the omake menu */
char omake_pad_pressed(char port, int mask)
{
    switch (port) {
    case PAD_HELD:
        if ((g_pad_state->trig[0] & mask) || (g_pad_state->rep[0] & mask))
            return 1;
        break;
    case PAD_PREV:
        if ((g_pad_state->trig[1] & mask) || (g_pad_state->rep[1] & mask))
            return 1;
        break;
    case PAD_TRIG:
        if ((g_pad_state->trig[2] & mask) || (g_pad_state->rep[2] & mask))
            return 1;
        break;
    }
    return 0;
}

/* Tests whether the VMU mini-game items of the omake menu can be opened */
char omake_vmu_is_available(void)
{
    if (g7f473e == 5) {
        if (g_pad_state[0].connected == 0)
            return 0;
        if (g361c04 == 0)
            return 0;
    }
    return 1;
}
