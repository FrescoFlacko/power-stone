/* @unit 0c01b9f4-0c01d254 -extra=a=400 */
/* Omake (extras) menu: option sprites, keyed vertex morph and fades. */
#include "game/game.h"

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
    int f0;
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

void omake_tick_menu_sprite(GameObject *o)
{
    Sprite *s = &(*(Sprite *)&o->rec);
    int sel;

    switch (o->state) {
    case 0:
        o->pos.x = k_omake_tick_menu_sprite_pos[o->kind][0];
        o->pos.y = k_omake_tick_menu_sprite_pos[o->kind][1];
        o->pos.z = k_omake_tick_menu_sprite_pos[o->kind][2];
        o->rot.z = 0;
        o->rot.y = 0;
        o->rot.x = 0;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->state++;
    case 1:
        sel = g_menu_option_work.item;
        switch (o->kind) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            switch (o->sub) {
            case 0:
                s->id = k_omake_menu_cells[o->kind];
                o->sub++;
                break;
            case 1:
                break;
            }
            break;
        case 5:
        case 7:
            switch (o->sub) {
            case 0:
                s->id = k_omake_menu_cells[o->kind];
                o->sub++;
            case 1:
                if (g_menu_option_work.item == 0) {
                    o->visible = 0;
                } else {
                    o->visible = 1;
                }
                break;
            }
            break;
        case 6:
        case 8:
            switch (o->sub) {
            case 0:
                s->id = k_omake_menu_cells[o->kind];
                if (o->kind == 6) {
                    o->rot.y = 0x4000;
                }
            case 1:
                if (g_menu_option_work.item >= 14) {
                    o->visible = 0;
                } else {
                    o->visible = 1;
                }
                break;
            }
            break;
        case 9:
            switch (o->sub) {
            case 0:
                if (omake_is_item_unlocked(sel)) {
                    s->id = k_omake_category_cells[k_omake_item_categories[g_menu_option_work.item]];
                } else {
                    s->id = k_omake_category_cells[2];
                }
                o->f0f = g_menu_option_work.item;
                o->sub++;
            case 1:
                if (o->f0f != g_menu_option_work.item) {
                    o->f0f = g_menu_option_work.item;
                    if (omake_is_item_unlocked(g_menu_option_work.item)) {
                        s->id = k_omake_category_cells[k_omake_item_categories[g_menu_option_work.item]];
                    } else {
                        s->id = k_omake_category_cells[2];
                    }
                }
                break;
            }
            break;
        case 10:
            switch (o->sub) {
            case 0:
                s->id = k_omake_item_title_cells[(char)sel];
                o->f0f = g_menu_option_work.item;
                o->sub++;
            case 1:
                if (o->f0f != g_menu_option_work.item) {
                    s->id = k_omake_item_title_cells[g_menu_option_work.item];
                    o->f0f = g_menu_option_work.item;
                }
                break;
            }
            break;
        }
        s->z = g_omake_menu_sprite_z;
        if (((char)o->visible)) {
            ui_draw_object_sprite(o);
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void omake_tick_page_text_sprite(GameObject *o)
{
    Sprite *s = &(*(Sprite *)&o->rec);

    switch (o->state) {
    case 0:
        s->id = k_omake_page_text_cells[g_omake_menu.set][o->kind];
        o->pos.x = k_omake_tick_page_text_sprite_pos[g_omake_menu.set][o->kind][0];
        o->pos.y = k_omake_tick_page_text_sprite_pos[g_omake_menu.set][o->kind][1];
        o->pos.z = k_omake_tick_page_text_sprite_pos[g_omake_menu.set][o->kind][2];
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        s->z = 1.0f;
        o->state++;
    case 1:
        if (g_omake_menu.st[1] != 5) {
            o->state++;
        }
        if (((char)o->visible)) {
            ui_draw_object_sprite(o);
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void omake_tick_page_bar_sprite(GameObject *o)
{
    Sprite *s = &(*(Sprite *)&o->rec);

    switch (o->state) {
    case 0:
        s->id = (int)k_omake_page_bar_cell;
        o->pos.x = k_omake_tick_page_bar_sprite_pos[g_omake_menu.set][o->kind][0];
        o->pos.y = k_omake_tick_page_bar_sprite_pos[g_omake_menu.set][o->kind][1];
        o->pos.z = k_omake_tick_page_bar_sprite_pos[g_omake_menu.set][o->kind][2];
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->scale.y = o->scale.z = 1.0f;
        o->scale.x = k_omake_tick_page_bar_sprite_scale[g_omake_menu.set][o->kind];
        s->z = 1.0f;
        o->state++;
    case 1:
        if (g_omake_menu.st[1] != 5) {
            o->state++;
        }
        if (((char)o->visible)) {
            ui_draw_object_sprite(o);
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void omake_tick_item_panel(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
    case 1:
        switch (o->kind) {
        case 0:
            switch (o->sub) {
            case 0:
                o->part[0]->pos.x = -76.076f;
                o->part[0]->pos.z = -16.421999f;
                o->part[2]->pos.x = 76.076f;
                o->part[2]->pos.z = -16.421999f;
                o->part[5]->pos.z = 1.0f;
                if (g_omake_menu.shown == 0) {
                    o->part[5]->color.a = 0.0f;
                }
                g_omake_menu.shown = 0;
                o->pos.x = -295.0f;
                o->pos.y = 0.0f;
                o->pos.z = -600.0f;
                o->rot.x = -2730;
                o->rot.y = 0;
                o->timer = 10;
                o->sub++;
            case 1:
                o->part[5]->color.a += 0.099999994f;
                if (o->part[5]->color.a > 1.0f) {
                    o->part[5]->color.a = 1.0f;
                }
                if (--o->timer < 0) {
                    o->part[5]->color.a = 1.0f;
                    o->sub++;
                }
            case 2:
                if (g_omake_menu.st[1] != o->kind) {
                    o->state++;
                }
                break;
            }
            break;
        case 1:
            switch (o->sub) {
            case 0:
                o->part[0]->pos.x = -76.076f;
                o->part[0]->pos.z = -16.421999f;
                o->part[2]->pos.x = 76.076f;
                o->part[2]->pos.z = -16.421999f;
                o->part[5]->pos.z = 1.0f;
                o->pos.x = -295.0f;
                o->pos.y = 0.0f;
                o->pos.z = -600.0f;
                o->rot.x = -2730;
                o->rot.y = 0;
                o->timer = 29;
                o->sub++;
            case 1:
                o->pos.x += 0.0f;
                o->pos.y += -3.3333333f;
                o->pos.z += 20.0f;
                o->rot.x += 91;
                if (--o->timer <= 0) {
                    o->pos.x = -295.0f;
                    o->pos.y = -100.0f;
                    o->pos.z = 0.0f;
                    o->rot.x = 0;
                    o->rot.y = 0;
                    o->sub++;
                }
                break;
            case 2:
                if (g_omake_menu.st[1] != o->kind) {
                    o->state++;
                }
                break;
            }
            break;
        case 2:
        case 3:
            switch (o->sub) {
            case 0:
                o->part[0]->pos.x = -76.076f;
                o->part[0]->pos.z = -16.421999f;
                o->part[2]->pos.x = 76.076f;
                o->part[2]->pos.z = -16.421999f;
                o->part[5]->active = 0;
                o->pos.x = -295.0f;
                o->pos.y = 0.0f;
                o->pos.z = -600.0f;
                o->rot.x = -2730;
                o->rot.y = 0;
                o->sub++;
            case 1:
                if (g_omake_menu.st[1] != o->kind) {
                    o->state++;
                }
                break;
            }
            break;
        case 4:
            switch (o->sub) {
            case 0:
                o->part[0]->pos.x = -76.076f;
                o->part[0]->pos.z = -16.421999f;
                o->part[2]->pos.x = 76.076f;
                o->part[2]->pos.z = -16.421999f;
                o->part[5]->pos.z = 1.0f;
                o->pos.x = -295.0f;
                o->pos.y = 0.0f;
                o->pos.z = -600.0f;
                o->rot.x = -2730;
                o->rot.y = 0;
                o->timer = 5;
                o->sub++;
            case 1:
                o->part[5]->color.a += -0.19999999f;
                if (o->part[5]->color.a < 0.0f) {
                    o->part[5]->color.a = 0.0f;
                }
                if (--o->timer < 0) {
                    o->part[5]->color.a = 0.0f;
                    o->sub++;
                }
            case 2:
                if (g_omake_menu.st[1] != o->kind) {
                    o->state++;
                }
                break;
            }
            break;
        case 5:
            switch (o->sub) {
            case 0:
                o->part[0]->pos.x = -76.076f;
                o->part[0]->pos.z = -16.421999f;
                o->part[2]->pos.x = 76.076f;
                o->part[2]->pos.z = -16.421999f;
                o->part[5]->pos.z = 1.0f;
                o->pos.x = -295.0f;
                o->pos.y = 0.0f;
                o->pos.z = -600.0f;
                o->rot.x = -2730;
                o->rot.y = 0;
                o->sub++;
            case 1:
                if (g_omake_menu.st[1] != o->kind) {
                    o->state++;
                }
                break;
            }
            break;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void omake_vtx_lerp_keyed_rows(GameObject *o, char type, short frame, int n, char *map)
{
    int k;
    RowKey *key;
    Vec3 v;
    int i;
    int span;
    int j;
    RowKey *prev;
    int now;
    char *m2;
    char *m;
    float t;
    float b;
    float d;
    int base;

    key = k_omake_morph_row_keys;
    while (frame > key->frame) {
        if (0U) {
            k = i;
            if (k)
                return;
        }
        key++;
    }
    if (frame == key->frame) {
        for (i = 0, m = map; i < n; i++, m++) {
            mdl_vtx_iter_next();
            mdl_vtx_get_pos(&v);
            v.x = key->p[*m].x;
            v.z = key->p[*m].z;
            if (type != 2) {
                v.x *= -1.0f;
            }
            mdl_vtx_set_pos(&v);
        }
    } else {
        span = key->frame - (prev = key - 1, base = prev->frame);
        now = frame - base;
        for (i = 0, m = map; i < n; i++, m++) {
            mdl_vtx_iter_next();
            mdl_vtx_get_pos(&v);
            d = (key->p[*m].x - prev->p[*m].x) / (float)span;
            d = (float)now * d;
            v.x = prev->p[*m].x + d;
            d = (key->p[*m].z - prev->p[*m].z) / (float)span;
            d = (float)now * d;
            v.z = prev->p[*m].z + d;
            if (type != 2) {
                v.x *= -1.0f;
            }
            if (0U) {
                if (0U) {
                    if (0U) {
                        map = 0;
                    }
                    return;
                }
                if (0U) {
                    now = 0;
                }
                return;
            }
            mdl_vtx_set_pos(&v);
        }
    }
}

void omake_tick_vtx_morph(GameObject *o)
{
    char *map;

    switch (o->state) {
    case 0:
        o->pos.x = -295.0f;
        o->pos.y = 0.0f;
        o->pos.z = -600.0f;
        o->rot.x = -2730;
        o->rot.y = 0;
        o->state++;
    case 1:
        switch (o->sub) {
        case 0:
            o->timer = 0;
            if (o->kind != 2) {
                o->part[0]->scale.x = -1.0f;
            }
            o->sub++;
        case 1:
            o->part[0]->color.a += -0.066666665f;
            if (o->timer >= 15) {
                o->part[0]->scale.x *= -1.0f;
                o->sub++;
            }
            break;
        case 2:
            o->part[0]->color.a += 0.066666665f;
            break;
        }
        mdl_vtx_iter_begin(g_res_omake.models[5], ((void *)o->part[1]->model));
        omake_vtx_lerp_keyed_rows(o, o->kind, o->timer, 52, map = k_omake_morph_map_a);
        mdl_vtx_iter_begin(g_res_omake.models[55], ((void *)o->part[2]->model));
        omake_vtx_lerp_keyed_rows(o, o->kind, o->timer, 52, map);
        mdl_vtx_iter_begin(g_res_omake.models[56], ((void *)o->part[3]->model));
        omake_vtx_lerp_keyed_rows(o, o->kind, o->timer, 18, map = k_omake_morph_map_b);
        mdl_vtx_iter_begin(g_res_omake.models[o->f0f], ((void *)o->part[4]->model));
        omake_vtx_lerp_keyed_rows(o, o->kind, o->timer, 18, map);
        if (*(u8 *)((char *)&g_omake_menu + 1) != o->kind || o->timer++ >= 30) {
            o->state++;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void omake_tick_fade_sprite(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->pos.x = 0.0f;
        o->pos.y = 0.0f;
        o->pos.z = 200.0f;
        o->rot.x = 0;
        o->rot.y = 0;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->alpha = 0.0f;
        o->state++;
    case 1:
        switch (o->sub) {
        case 0:
            o->timer = 30;
            o->sub++;
        case 1:
            o->alpha += 0.03333333f;
            if (--o->timer < 0) {
                o->alpha = 1.0f;
                o->sub++;
            }
            break;
        case 2:
            break;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void omake_tick_page_dimmer(GameObject *o)
{
    u8 *page;

    switch (o->state) {
    case 0:
        o->pos.x = 0.0f;
        o->pos.y = 0.0f;
        o->pos.z = -100.0f;
        o->rot.x = 0;
        o->rot.y = 0;
        o->scale.x = o->scale.y = 2.0f;
        o->scale.z = 1.0f;
        o->alpha = 0.0f;
        o->tint.x = o->tint.y = o->tint.z = 0.0f;
        o->state++;
    case 1:
        page = &g_omake_menu.st[1];
        switch (o->sub) {
        case 0:
            if (*page == 5) {
                o->timer = 30;
                o->sub++;
            }
            break;
        case 1:
            o->alpha += 0.024999999f;
            if (o->alpha > 0.75f) {
                o->alpha = 0.75f;
            }
            g_omake_menu.fade += -0.03333333f;
            if (g_omake_menu.fade < 0.0f) {
                g_omake_menu.fade = 0.0f;
            }
            if (--o->timer < 0) {
                o->alpha = 0.75f;
                g_omake_menu.fade = 0.0f;
                o->sub++;
            }
            break;
        case 2:
            if (*page != 5) {
                o->timer = 30;
                o->sub++;
            }
            break;
        case 3:
            o->alpha += -0.024999999f;
            if (o->alpha < 0.0f) {
                o->alpha = 0.0f;
            }
            g_omake_menu.fade += 0.03333333f;
            if (g_omake_menu.fade > 1.0f) {
                g_omake_menu.fade = 1.0f;
            }
            if (--o->timer < 0) {
                o->alpha = 0.0f;
                g_omake_menu.fade = 1.0f;
                o->sub = 0;
            }
            break;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void omake_tick_bgm_fade(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->vel.x = 127.0f;
        o->state++;
    case 1:
        o->vel.x -= 127.0f / (float)o->kind;
        if (o->vel.x <= 0.0f) {
            o->vel.x = 0.0f;
        }
        o->timer = (short)o->vel.x;
        bgm_set_volume(0, o->timer);
        if (o->timer == 0) {
            o->state++;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void omake_spawn_menu_sprite(char id)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 0, 0)) != 0) {
        o->active = 1;
        o->slot = 0;
        o->kind = id;
        o->visible = 1;
        o->flags = 15;
        o->prio = 1;
        o->update = k_omake_spawn_menu_sprite_update_tbl[o->slot];
    }
}

void omake_spawn_page_text_sprite(char id)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 0, 0)) != 0) {
        o->active = 1;
        o->slot = 5;
        o->kind = id;
        o->visible = 1;
        o->flags = 15;
        o->prio = 1;
        o->update = k_omake_spawn_menu_sprite_update_tbl[o->slot];
    }
}

void omake_spawn_page_bar_sprite(char id)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 0, 0)) != 0) {
        o->active = 1;
        o->slot = 6;
        o->kind = id;
        o->visible = 1;
        o->flags = 15;
        o->prio = 1;
        o->update = k_omake_spawn_menu_sprite_update_tbl[o->slot];
    }
}

void omake_spawn_item_panel(char id, u8 item)
{
    GameObject *o;
    int i;

    if ((o = obj_create(5, 1, 6, 0)) != 0) {
        o->active = 1;
        o->slot = 1;
        o->kind = id;
        o->visible = 1;
        o->flags = 15;
        o->prio = 1;
        o->update = k_omake_spawn_menu_sprite_update_tbl[o->slot];
        o->rot.x = o->rot.y = o->rot.z = 0;
        for (i = 0; i < 6; i++) {
            o->part[i]->active = 1;
            o->part[i]->flags = 1039;
            o->part[i]->color.a = 1.0f;
            switch (i) {
            case 4:
                if (omake_is_item_unlocked(item)) {
                    obj_part_set_model(o->part[i], &g_res_omake, k_omake_panel_item_models[item]);
                } else {
                    obj_part_set_model(o->part[i], &g_res_omake, k_omake_panel_item_models[15]);
                }
                break;
            case 5:
                if (omake_is_item_unlocked(item)) {
                    obj_part_set_model(o->part[i], &g_res_omake, k_omake_panel_label_models[item]);
                } else {
                    obj_part_set_model(o->part[i], &g_res_omake, k_omake_panel_label_models[15]);
                }
                break;
            default:
                obj_part_set_model(o->part[i], &g_res_omake, k_omake_panel_models[i]);
                break;
            }
        }
    }
}

void omake_spawn_item_morph_panel(char id, u8 item)
{
    GameObject *o;
    int i;

    if ((o = obj_create(5, 1, 5, 0)) != 0) {
        o->active = 1;
        o->slot = 2;
        o->kind = id;
        o->visible = 1;
        o->flags = 15;
        o->prio = 1;
        o->update = k_omake_spawn_menu_sprite_update_tbl[o->slot];
        o->f0f = k_omake_morph_item_models[item];
        o->rot.x = o->rot.y = o->rot.z = 0;
        for (i = 0; i < 5; i++) {
            o->part[i]->active = 1;
            o->part[i]->flags = 1055;
            o->part[i]->color.a = 1.0f;
            if (i < 4) {
                obj_part_set_model(o->part[i], &g_res_omake, k_omake_morph_panel_models[i]);
            } else {
                if (omake_is_item_unlocked(item)) {
                    obj_part_set_model(o->part[i], &g_res_omake, k_omake_morph_item_models[item]);
                } else {
                    obj_part_set_model(o->part[i], &g_res_omake, k_omake_morph_item_models[15]);
                }
            }
        }
    }
}

void omake_spawn_fade_sprite(char id)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = 4;
        o->kind = id;
        o->visible = 1;
        o->flags = 1055;
        o->prio = 1;
        o->update = k_omake_spawn_menu_sprite_update_tbl[o->slot];
        o->rot.x = o->rot.y = o->rot.z = 0;
        do {
            o->part[0]->active = 1;
            o->part[0]->flags = 15;
            obj_part_set_model(o->part[0], &g_res_omake, 57);
        } while (0);
    }
}

void omake_spawn_page_dimmer(char id)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = 3;
        o->kind = id;
        o->visible = 1;
        o->flags = 1567;
        o->prio = 1;
        o->update = k_omake_spawn_menu_sprite_update_tbl[o->slot];
        o->rot.x = o->rot.y = o->rot.z = 0;
        do {
            o->part[0]->active = 1;
            o->part[0]->flags = 15;
            obj_part_set_model(o->part[0], &g_res_omake, 57);
        } while (0);
    }
}

void omake_spawn_bgm_fade(char id)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 0, 0)) != 0) {
        o->active = 1;
        o->slot = 7;
        o->kind = id;
        o->update = k_omake_spawn_menu_sprite_update_tbl[o->slot];
    }
}

void omake_menu_main(void)
{
    int i;
    int mask;

    if (g_game_work.f12b) {
        return;
    }
    if (g_game_work.f12e) {
        return;
    }
    switch (g_omake_menu.st[0]) {
    case 0:
        g_omake_menu.st[0]++;
        g_omake_menu.st[1] = 0;
        g_omake_menu.st[2] = 0;
        g_omake_menu.tm[2] = 0;
        g_omake_menu.tm[3] = 0;
        g_omake_menu.fade = 1.0f;
        g_omake_menu.cursor = 99;
        g_omake_menu.shown = 0;
        game_reset_objects();
        cam_force_mode(28, 0, 240);
        fxslot_setup_scene_lights(3, 0);
        g_screen_fade_rgb[0] = g_screen_fade_rgb[1] = g_screen_fade_rgb[2] = 0;
        res_switch_scene(12);
        g_eyecatch_hold = 0;
        if (g_menu_option_work.item != 12) {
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
        case 0:
            switch (g_omake_menu.st[2]) {
            case 0:
                omake_spawn_item_panel(0, g_menu_option_work.item);
                g_omake_menu.st[2]++;
            case 1:
                if (omake_pad_pressed(2, 2)) {
                    snd_play_side_se(0, 77);
                    g_omake_menu.st[0] = 2;
                } else if (omake_pad_pressed(2, 4)) {
                    if (omake_vmu_is_available() && omake_is_item_unlocked(g_menu_option_work.item)) {
                        switch (g_menu_option_work.item) {
                        case 6:
                        case 7:
                        case 8:
                            snd_play_side_se(0, 77);
                            g_omake_menu.st[1] = 5;
                            g_omake_menu.st[2] = 0;
                            break;
                        case 4:
                        case 5:
                            mask = 0;
                            if (g_pad_state[0].trig[2] & 4) {
                                mask = 1;
                            }
                            if (g_pad_state[0].rep[2] & 4) {
                                mask |= 2;
                            }
                            menu_option_set_player_side(mask);
                        case 13:
                        case 14:
                            omake_spawn_bgm_fade(60);
                        case 12:
                            snd_play_side_se(0, 77);
                            g_omake_menu.st[1] = 1;
                            g_omake_menu.st[2] = 0;
                            break;
                        default:
                            snd_play_side_se(0, 78);
                            break;
                        }
                    } else {
                        snd_play_side_se(0, 78);
                    }
                } else if (g_menu_option_work.item < 14 && omake_pad_pressed(0, 128)) {
                    g_omake_menu.cursor = g_menu_option_work.item;
                    g_menu_option_work.item++;
                    g_omake_menu.st[1] = 4;
                    g_omake_menu.st[2] = 0;
                } else if (g_menu_option_work.item > 0 && omake_pad_pressed(0, 64)) {
                    g_omake_menu.cursor = g_menu_option_work.item;
                    g_menu_option_work.item--;
                    g_omake_menu.st[1] = 3;
                    g_omake_menu.st[2] = 0;
                }
                break;
            }
            break;
        case 1:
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
                    case 4:
                        g_menu_option_work.next = 5;
                        g_menu_option_work.step = 3;
                        break;
                    case 5:
                        g_menu_option_work.next = 6;
                        g_menu_option_work.step = 3;
                        break;
                    case 12:
                    case 13:
                    case 14:
                        g_menu_option_work.next = g_menu_option_work.item - 12;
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
        case 2:
            switch (g_omake_menu.st[2]) {
            case 0:
                g_omake_menu.tm[1] = 30;
                omake_spawn_item_panel(2, g_menu_option_work.item);
                omake_spawn_item_morph_panel(2, g_omake_menu.cursor);
                snd_play_side_se(0, 79);
                g_omake_menu.st[2]++;
            case 1:
                if (omake_pad_pressed(2, 2)) {
                    g_omake_menu.st[0] = 2;
                } else if (--g_omake_menu.tm[1] < 0) {
                    g_omake_menu.st[1] = 0;
                    g_omake_menu.st[2] = 0;
                }
                break;
            }
            break;
        case 3:
            switch (g_omake_menu.st[2]) {
            case 0:
                g_omake_menu.tm[1] = 30;
                omake_spawn_item_panel(3, g_omake_menu.cursor);
                omake_spawn_item_morph_panel(3, g_menu_option_work.item);
                snd_play_side_se(0, 79);
                g_omake_menu.st[2]++;
            case 1:
                if (omake_pad_pressed(2, 2)) {
                    g_omake_menu.st[0] = 2;
                } else if (--g_omake_menu.tm[1] < 0) {
                    g_omake_menu.st[1] = 0;
                    g_omake_menu.st[2] = 0;
                }
                break;
            }
            break;
        case 4:
            switch (g_omake_menu.st[2]) {
            case 0:
                g_omake_menu.tm[1] = 5;
                omake_spawn_item_panel(4, g_omake_menu.cursor);
                g_omake_menu.st[2]++;
            case 1:
                if (omake_pad_pressed(2, 2)) {
                    g_omake_menu.st[0] = 2;
                } else if (--g_omake_menu.tm[1] < 0) {
                    g_omake_menu.st[1] = 2;
                    g_omake_menu.st[2] = 0;
                }
                break;
            }
            break;
        case 5:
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
                    if (0U) {
                    }
                    g_omake_menu.shown = 1;
                    g_omake_menu.st[1] = 0;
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
    obj_tick_class(5);
    obj_update_matrices_class(5);
}

void omake_state_reset(void)
{
    g_menu_option_work.item = 0;
    g_omake_menu.st[0] = g_omake_menu.st[1] = g_omake_menu.st[2] = g_omake_menu.st[3] = 0;
}

void opt_page_leave_reset(void)
{
    game_reset_objects();
    if (0U) {
    }
    g_menu_option_work.step = 2;
    g_omake_menu.st[0] = g_omake_menu.st[1] = g_omake_menu.st[2] = g_omake_menu.st[3] = 0;
}

char omake_is_item_unlocked(unsigned char idx)
{
    int a = g_save_options[0];
    int b = g_save_options[2];
    int c = g_save_options[1];

    if (0U) {
        a = b;
    }
    switch (idx) {
    case 0:
        if (a >= 1)
            return 1;
        break;
    case 1:
        if (a >= 2)
            return 1;
        break;
    case 2:
        if (a >= 3)
            return 1;
        break;
    case 3:
        if (a >= 4)
            return 1;
        break;
    case 4:
        if (g_save_options[3])
            return 1;
        break;
    case 5:
        if (g_save_options[4])
            return 1;
        break;
    case 6:
        if (b >= 1)
            return 1;
        break;
    case 7:
        if (b >= 2)
            return 1;
        break;
    case 8:
        if (b >= 3)
            return 1;
        break;
    case 9:
        if (c >= 1)
            return 1;
        break;
    case 10:
        if (c >= 2)
            return 1;
        break;
    case 11:
        if (c >= 3)
            return 1;
        break;
    case 12:
        if (g_save_options[6])
            return 1;
        break;
    case 13:
        if (g_save_options[7])
            return 1;
        break;
    case 14:
        if (g_save_options[8])
            return 1;
        break;
    }
    return 0;
}

char omake_pad_pressed(char port, int mask)
{
    switch (port) {
    case 0:
        if ((g_pad_state->trig[0] & mask) || (g_pad_state->rep[0] & mask))
            return 1;
        break;
    case 1:
        if ((g_pad_state->trig[1] & mask) || (g_pad_state->rep[1] & mask))
            return 1;
        break;
    case 2:
        if ((g_pad_state->trig[2] & mask) || (g_pad_state->rep[2] & mask))
            return 1;
        break;
    }
    return 0;
}

char omake_vmu_is_available(void)
{
    if (g7f473e == 5) {
        if (g_pad_state[0].f0 == 0)
            return 0;
        if (g361c04 == 0)
            return 0;
    }
    return 1;
}
