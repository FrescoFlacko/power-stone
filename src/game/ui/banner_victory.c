/* @unit 0c057128-0c057850 -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_res_font
#include "game/globals.h"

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
    GameObject *o;
    int i;
    int n;

    scale = k_banner_winner_name_scale;
    n = k_banner_name_lengths[g_players[g_round_winner_side].chara];
    for (i = 0; i < n; i++) {
        if ((o = obj_create(6, 1, 2, 0)) != 0) {
            o->active = 1;
            o->kind = i;
            o->update = (void (*)(GameObject *)) & fx_tick_banner_winner_name;
            o->scale = scale;
        }
    }
}

void fx_tick_banner_char_name(GameObject *o)
{
    FontPart *fp;
    int i;

    switch (o->state) {
    case 0:
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        if (g_region_variant == 0) {
            fp = k_banner_name_parts_region0[o->count_c];
        } else {
            fp = k_banner_name_parts_region1[o->count_c];
        }
        for (i = 0; i < 2; i++) {
            obj_part_set_model(o->part[i], &g_res_font, fp[o->kind].model + i);
            o->part[i]->active = 0;
            o->part[i]->pos = fp[o->kind].pos;
            o->part[i]->scale = fp[o->kind].scale;
            if (i == 0) {
                o->part[i]->flags = 0x71F;
                o->part[i]->color.a = 1.0f;
                o->part[i]->color.r = 1.0f;
                o->part[i]->color.g = 1.0f;
                o->part[i]->color.b = 1.0f;
            } else {
                o->part[i]->flags = 0x11F;
            }
        }
        o->timer = 1;
        o->state++;
    case 1:
        switch (o->sub) {
        case 0:
            if (--o->timer == 0) {
                o->timer = o->kind * 4 + 1;
                if (g_render_frame_skip_on) {
                    o->timer = (int)((float)o->timer / 1.19999993f);
                    if (o->timer == 0) {
                        o->timer = 1;
                    }
                }
                o->sub++;
            }
        case 1:
            if (--o->timer == 0) {
                o->part[1]->active = 1;
                o->part[1]->scale.z = 0.0f;
                o->sub++;
            }
            break;
        case 2:
            if (g_render_frame_skip_on) {
                o->part[1]->scale.z += 0.06f;
            } else {
                o->part[1]->scale.z += 0.049999997f;
            }
            if (o->part[1]->scale.z > 0.5f) {
                o->part[0]->active = 1;
                o->sub++;
            }
            break;
        case 3:
            if (g_render_frame_skip_on) {
                o->part[1]->scale.z -= 0.06f;
            } else {
                o->part[1]->scale.z -= 0.049999997f;
            }
            if (o->part[1]->scale.z < 0.0f) {
                o->part[1]->active = 0;
                o->timer = 44 - o->kind * 4;
                if (g_render_frame_skip_on) {
                    o->timer = (int)((float)o->timer / 1.19999993f);
                }
                o->sub++;
            }
            break;
        case 4:
            if (--o->timer == 0) {
                o->sub++;
            }
            break;
        case 5:
            if (g_render_frame_skip_on) {
                o->part[0]->color.a -= 0.12f;
            } else {
                o->part[0]->color.a -= 0.099999994f;
            }
            if (o->part[0]->color.a <= 0.0f) {
                o->part[0]->color.a = 0.0f;
                o->state++;
            }
            break;
        }
        return;
    }
    obj_destroy(o);
}

void fx_spawn_banner_char_name(int id)
{
    Vec3 scale;
    GameObject *o;
    int i;
    int n;

    scale = k_banner_char_name_scale;
    n = k_banner_name_lengths[id];
    for (i = 0; i < n; i++) {
        if ((o = obj_create(5, 1, 2, 0)) != 0) {
            o->active = 1;
            o->kind = i;
            o->count_c = id;
            o->update = fx_tick_banner_char_name;
            o->scale = scale;
        }
    }
}

void fx_tick_banner_victory(GameObject *o)
{
    if (game_play_is_state_07() || game_is_win_pose_over()) {
        o->state = 2;
    }
    switch (o->state) {
    case 0:
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        obj_part_set_model(o->part[0], &g_res_font, k_banner_victory_parts[o->kind].model);
        o->part[0]->active = 0;
        o->part[0]->pos = k_banner_victory_parts[o->kind].pos;
        o->part[0]->scale = k_banner_victory_parts[o->kind].scale;
        o->part[0]->flags = 0x31F;
        o->part[0]->color.r = 1.0f;
        o->part[0]->color.g = 0.0f;
        o->part[0]->color.b = 0.0f;
        obj_part_set_model(o->part[1], &g_res_font, k_banner_victory_parts[o->kind].model2 + 1);
        o->part[1]->active = 0;
        o->part[1]->pos = k_banner_victory_parts[o->kind].pos;
        o->part[1]->scale = k_banner_victory_parts[o->kind].scale;
        o->part[1]->flags = 0x31F;
        o->part[1]->color.r = 1.0f;
        o->part[1]->color.g = 0.0f;
        o->part[1]->color.b = 0.0f;
        o->timer = 1;
        o->state++;
    case 1:
        switch (o->sub) {
        case 0:
            if (--o->timer == 0) {
                o->timer = 1;
                o->sub++;
            }
            break;
        case 1:
            if (--o->timer == 0) {
                o->part[0]->active = 1;
                o->part[1]->active = 1;
                o->part[0]->pos.z = 0.0f;
                o->part[1]->pos.z = 0.0f;
                o->part[1]->scale.z = 1.0f;
                o->sub++;
            }
            break;
        case 2:
            o->part[0]->pos.z -= 0.199999988f;
            o->part[1]->pos.z -= 0.199999988f;
            if (o->part[1]->pos.z <= -5.0f) {
                o->part[0]->active = 1;
                o->sub++;
            }
            break;
        case 3:
            o->part[1]->scale.z -= 0.04f;
            if (o->part[1]->scale.z < 0.0f) {
                o->timer = 60;
                o->sub++;
            }
            break;
        case 4:
            if (--o->timer == 0) {
                o->state++;
            }
            break;
        }
        return;
    }
    obj_destroy(o);
}

void fx_spawn_banner_victory(void)
{
    Vec3 scale;
    GameObject *o;
    int i;

    scale = k_banner_victory_scale;
    for (i = 0; i < 7; i++) {
        if ((o = obj_create(6, 1, 2, 0)) != 0) {
            o->active = 1;
            o->kind = i;
            o->update = fx_tick_banner_victory;
            o->scale = scale;
        }
    }
}
