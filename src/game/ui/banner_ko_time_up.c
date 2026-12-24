/* @unit 0c056340-0c0567c4 -extra=a=400 -macsave=1 */
/* The TIME UP banner, the spawner of KO and the update of HURRY UP */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
typedef struct {
    Vec3 pos;
    Vec3 scale;
    signed char id0, id1, id2, id3;
} Rec;
extern Rec k_banner_time_up_parts[6];
extern Rec k_banner_hurry_up_parts[6];
extern int game_play_is_state_07(void);
extern int fx_tick_banner_ko;

void fx_spawn_banner_ko(void)
{
    GameObject *obj;
    int i;
    Vec3 scale;

    scale = k_banner_ko_scale;
    for (i = 0; i < 2; i++) {
        if ((obj = obj_create(OBJ_CLASS_DELAYED, 1, 2, 0)) != 0) {
            obj->active = 1;
            obj->kind = i;
            obj->update = (void (*)(GameObject *)) & fx_tick_banner_ko;
            obj->scale = scale;
        }
    }
}

void fx_tick_banner_time_up(GameObject *obj)
{
    if (game_play_is_state_07())
        obj->state = 2;
    switch (obj->state) {
    case 0:
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj_part_set_model(obj->part[0], g_res_font, k_banner_time_up_parts[obj->kind].id0);
        obj->part[0]->active = 1;
        obj->part[0]->pos = k_banner_time_up_parts[obj->kind].pos;
        obj->part[0]->scale = k_banner_time_up_parts[obj->kind].scale;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW;
        obj_part_set_model(obj->part[1], g_res_font, k_banner_time_up_parts[obj->kind].id1 + 1);
        obj->part[1]->active = 1;
        obj->part[1]->pos = k_banner_time_up_parts[obj->kind].pos;
        obj->part[1]->scale = k_banner_time_up_parts[obj->kind].scale;
        obj->part[1]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW | DRAW_TINT;
        obj->part[1]->color.r = 0.0f;
        obj->part[1]->color.g = 0.0f;
        obj->part[1]->color.b = 1.0f;
        obj->timer = 1;
        obj->state++;
    case 1:
        switch (obj->sub) {
        case 0:
            if (--obj->timer == 0) {
                obj->timer = 1;
                obj->sub++;
            }
        case 1:
            if (--obj->timer == 0) {
                obj->part[0]->active = 1;
                obj->part[1]->active = 1;
                obj->part[0]->pos.x += 4.0f;
                obj->part[1]->pos.x += 4.0f;
                obj->part[1]->scale.z = 0.29999998f;
                obj->sub++;
            }
            break;
        case 2:
            obj->part[0]->pos.x -= 0.099999994f;
            obj->part[1]->pos.x -= 0.099999994f;
            if (obj->part[0]->pos.x < -4.0f)
                obj->state++;
            break;
        }
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U) {
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

void fx_spawn_banner_time_up(void)
{
    GameObject *obj;
    int i;
    Vec3 scale;

    scale = k_banner_time_up_scale;
    for (i = 0; i < 6; i++) {
        if ((obj = obj_create(OBJ_CLASS_DELAYED, 1, 2, 0)) != 0) {
            obj->active = 1;
            obj->kind = i;
            obj->update = fx_tick_banner_time_up;
            obj->scale = scale;
        }
    }
}

void fx_tick_banner_hurry_up(GameObject *obj)
{
    if (game_play_is_state_07())
        obj->state = 2;
    switch (obj->state) {
    case 0:
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj_part_set_model(obj->part[0], g_res_font, k_banner_hurry_up_parts[obj->kind].id0);
        obj->part[0]->active = 1;
        obj->part[0]->pos = k_banner_hurry_up_parts[obj->kind].pos;
        obj->part[0]->scale = k_banner_hurry_up_parts[obj->kind].scale;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW | DRAW_TINT | DRAW_ALPHA;
        obj->part[0]->color.a = 0.59999996f;
        obj->part[0]->color.r = 1.0f;
        obj->part[0]->color.g = 0.0f;
        obj->part[0]->color.b = 0.0f;
        obj->timer = 1;
        obj->state++;
    case 1:
        switch (obj->sub) {
        case 0:
            if (--obj->timer == 0) {
                obj->timer = 1;
                obj->sub++;
            }
        case 1:
            if (--obj->timer == 0) {
                obj->part[0]->active = 1;
                obj->part[0]->pos.x += 4.0f;
                obj->sub++;
            }
            break;
        case 2:
            obj->part[0]->pos.x -= 0.099999994f;
            if (obj->part[0]->pos.x < -4.0f)
                obj->state++;
            break;
        }
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U) {
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
