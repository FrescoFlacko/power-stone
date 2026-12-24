/* @unit 0c057128-0c057850 -macsave=1 -extra=a=400 */
/* The VICTORY banner with the winner's name */
#define OWN_g_players
#define OWN_g_res_font
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    Vec3 pos; /* 0x00 */
    Vec3 scale; /* 0x0C */
    signed char model; /* 0x18 */
    signed char model2; /* 0x19 */
    char p1a[2];
} FontPart;

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern int fx_tick_banner_winner_name;
extern int game_play_is_state_07(void);
extern int game_is_win_pose_over(void);

extern Fighter g_players[2];
extern int g_res_font;
extern FontPart *k_banner_name_parts_region0[];
extern FontPart *k_banner_name_parts_region1[];
extern FontPart k_banner_victory_parts[7];

void fx_spawn_banner_winner_name(void)
{
    Vec3 scale;
    GameObject *obj;
    int i;
    int length;

    scale = k_banner_winner_name_scale;
    length = k_banner_name_lengths[g_players[g_round_winner_side].chara];
    for (i = 0; i < length; i++) {
        if ((obj = obj_create(OBJ_CLASS_DELAYED, 1, 2, 0)) != 0) {
            obj->active = 1;
            obj->kind = i;
            obj->update = (void (*)(GameObject *)) & fx_tick_banner_winner_name;
            obj->scale = scale;
        }
    }
}

/* Runs one letter of a character's name (count_c is the character), from the name table of this
   region. The letters open four frames apart, hold until all are done, and fade out. The times are
   adjusted when frame skipping is on. */
void fx_tick_banner_char_name(GameObject *obj)
{
    FontPart *letters;
    int i;

    switch (obj->state) {
    case 0:
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        if (g_region_variant == 0) {
            letters = k_banner_name_parts_region0[obj->count_c];
        } else {
            letters = k_banner_name_parts_region1[obj->count_c];
        }
        for (i = 0; i < 2; i++) {
            obj_part_set_model(obj->part[i], &g_res_font, letters[obj->kind].model + i);
            obj->part[i]->active = 0;
            obj->part[i]->pos = letters[obj->kind].pos;
            obj->part[i]->scale = letters[obj->kind].scale;
            if (i == 0) {
                obj->part[i]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW | DRAW_TINT | DRAW_ALPHA;
                obj->part[i]->color.a = 1.0f;
                obj->part[i]->color.r = 1.0f;
                obj->part[i]->color.g = 1.0f;
                obj->part[i]->color.b = 1.0f;
            } else {
                obj->part[i]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW;
            }
        }
        obj->timer = 1;
        obj->state++;
    case 1:
        switch (obj->sub) {
        case 0:
            if (--obj->timer == 0) {
                obj->timer = obj->kind * 4 + 1;
                if (g_render_frame_skip_on) {
                    obj->timer = (int)((float)obj->timer / 1.19999993f);
                    if (obj->timer == 0) {
                        obj->timer = 1;
                    }
                }
                obj->sub++;
            }
        case 1:
            if (--obj->timer == 0) {
                obj->part[1]->active = 1;
                obj->part[1]->scale.z = 0.0f;
                obj->sub++;
            }
            break;
        case 2:
            if (g_render_frame_skip_on) {
                obj->part[1]->scale.z += 0.06f;
            } else {
                obj->part[1]->scale.z += 0.049999997f;
            }
            if (obj->part[1]->scale.z > 0.5f) {
                obj->part[0]->active = 1;
                obj->sub++;
            }
            break;
        case 3:
            if (g_render_frame_skip_on) {
                obj->part[1]->scale.z -= 0.06f;
            } else {
                obj->part[1]->scale.z -= 0.049999997f;
            }
            if (obj->part[1]->scale.z < 0.0f) {
                obj->part[1]->active = 0;
                obj->timer = 44 - obj->kind * 4;
                if (g_render_frame_skip_on) {
                    obj->timer = (int)((float)obj->timer / 1.19999993f);
                }
                obj->sub++;
            }
            break;
        case 4:
            if (--obj->timer == 0) {
                obj->sub++;
            }
            break;
        case 5:
            if (g_render_frame_skip_on) {
                obj->part[0]->color.a -= 0.12f;
            } else {
                obj->part[0]->color.a -= 0.099999994f;
            }
            if (obj->part[0]->color.a <= 0.0f) {
                obj->part[0]->color.a = 0.0f;
                obj->state++;
            }
            break;
        }
        return;
    }
    obj_destroy(obj);
}

void fx_spawn_banner_char_name(int chara)
{
    Vec3 scale;
    GameObject *obj;
    int i;
    int length;

    scale = k_banner_char_name_scale;
    length = k_banner_name_lengths[chara];
    for (i = 0; i < length; i++) {
        if ((obj = obj_create(OBJ_CLASS_FX, 1, 2, 0)) != 0) {
            obj->active = 1;
            obj->kind = i;
            obj->count_c = chara;
            obj->update = fx_tick_banner_char_name;
            obj->scale = scale;
        }
    }
}

/* Runs the victory banner: the text and its copy fly in, the copy flattens away and the text stays
   for 60 frames. It ends early when the win pose is over. */
void fx_tick_banner_victory(GameObject *obj)
{
    if (game_play_is_state_07() || game_is_win_pose_over()) {
        obj->state = 2;
    }
    switch (obj->state) {
    case 0:
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj_part_set_model(obj->part[0], &g_res_font, k_banner_victory_parts[obj->kind].model);
        obj->part[0]->active = 0;
        obj->part[0]->pos = k_banner_victory_parts[obj->kind].pos;
        obj->part[0]->scale = k_banner_victory_parts[obj->kind].scale;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW | DRAW_TINT;
        obj->part[0]->color.r = 1.0f;
        obj->part[0]->color.g = 0.0f;
        obj->part[0]->color.b = 0.0f;
        obj_part_set_model(obj->part[1], &g_res_font, k_banner_victory_parts[obj->kind].model2 + 1);
        obj->part[1]->active = 0;
        obj->part[1]->pos = k_banner_victory_parts[obj->kind].pos;
        obj->part[1]->scale = k_banner_victory_parts[obj->kind].scale;
        obj->part[1]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW | DRAW_TINT;
        obj->part[1]->color.r = 1.0f;
        obj->part[1]->color.g = 0.0f;
        obj->part[1]->color.b = 0.0f;
        obj->timer = 1;
        obj->state++;
    case 1:
        switch (obj->sub) {
        case 0:
            if (--obj->timer == 0) {
                obj->timer = 1;
                obj->sub++;
            }
            break;
        case 1:
            if (--obj->timer == 0) {
                obj->part[0]->active = 1;
                obj->part[1]->active = 1;
                obj->part[0]->pos.z = 0.0f;
                obj->part[1]->pos.z = 0.0f;
                obj->part[1]->scale.z = 1.0f;
                obj->sub++;
            }
            break;
        case 2:
            obj->part[0]->pos.z -= 0.199999988f;
            obj->part[1]->pos.z -= 0.199999988f;
            if (obj->part[1]->pos.z <= -5.0f) {
                obj->part[0]->active = 1;
                obj->sub++;
            }
            break;
        case 3:
            obj->part[1]->scale.z -= 0.04f;
            if (obj->part[1]->scale.z < 0.0f) {
                obj->timer = 60;
                obj->sub++;
            }
            break;
        case 4:
            if (--obj->timer == 0) {
                obj->state++;
            }
            break;
        }
        return;
    }
    obj_destroy(obj);
}

void fx_spawn_banner_victory(void)
{
    Vec3 scale;
    GameObject *obj;
    int i;

    scale = k_banner_victory_scale;
    for (i = 0; i < 7; i++) {
        if ((obj = obj_create(OBJ_CLASS_DELAYED, 1, 2, 0)) != 0) {
            obj->active = 1;
            obj->kind = i;
            obj->update = fx_tick_banner_victory;
            obj->scale = scale;
        }
    }
}
