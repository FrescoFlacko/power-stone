/* @unit 0c05821c-0c0584e8 -macsave=1 -extra=a=400 */
/* The THE END banner */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
typedef struct {
    Vec3 pos; /* 0x00 */
    Vec3 scale; /* 0x0C */
    signed char id0; /* 0x18 */
    signed char id1; /* 0x19 */
} Row;
extern Row k_banner_the_end_parts[6];
extern int game_play_is_state_07(void);

/* Runs THE END: the grey copy flies in and flattens, then the red text appears and stays for 600
   frames. */
void fx_tick_banner_the_end(GameObject *obj)
{
    if (game_play_is_state_07()) {
        obj->state = 2;
    }
    switch (obj->state) {
    case 0:
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U) {
            obj->kind = k_banner_the_end_parts[0].id0;
        }
        obj_part_set_model(obj->part[0], g_res_font, k_banner_the_end_parts[obj->kind].id0);
        obj->part[0]->active = 0;
        obj->part[0]->pos = k_banner_the_end_parts[obj->kind].pos;
        obj->part[0]->scale = k_banner_the_end_parts[obj->kind].scale;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW | DRAW_TINT;
        obj->part[0]->color.r = 1.0f;
        obj->part[0]->color.g = 0.0f;
        obj->part[0]->color.b = 0.0f;
        obj_part_set_model(obj->part[1], g_res_font, k_banner_the_end_parts[obj->kind].id1 + 1);
        obj->part[1]->active = 0;
        obj->part[1]->pos = k_banner_the_end_parts[obj->kind].pos;
        obj->part[1]->scale = k_banner_the_end_parts[obj->kind].scale;
        obj->part[1]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW | DRAW_TINT;
        obj->part[1]->color.r = 0.799999952f;
        obj->part[1]->color.g = 0.799999952f;
        obj->part[1]->color.b = 0.799999952f;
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
                obj->part[1]->active = 1;
                obj->part[1]->pos.z = 0.0f;
                obj->part[1]->scale.z = 1.0f;
                obj->sub++;
            }
            break;
        case 2:
            obj->part[1]->pos.z -= 0.199999988f;
            if (obj->part[1]->pos.z <= -5.0f) {
                obj->sub++;
                return;
            }
            break;
        case 3:
            obj->part[1]->scale.z -= 0.0199999996f;
            if (obj->part[1]->scale.z < 0.0f) {
                obj->part[0]->active = 1;
                obj->timer = 600;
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
    default:
        obj_destroy(obj);
        break;
    }
}

void fx_spawn_banner_the_end(void)
{
    Vec3 scale;
    GameObject *obj;
    int i;

    scale = k_banner_the_end_scale;
    for (i = 0; i < 6; i++) {
        if ((obj = obj_create(OBJ_CLASS_DELAYED, 1, 2, 0)) != 0) {
            obj->active = 1;
            obj->kind = i;
            obj->update = fx_tick_banner_the_end;
            obj->scale = scale;
        }
    }
}
