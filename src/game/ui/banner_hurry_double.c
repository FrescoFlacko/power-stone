/* @unit 0c0567c4-0c056bb4 -macsave=1 -extra=a=400 */
/* The DOUBLE KO banner and the spawner of HURRY UP */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    Vec3 pos;
    Vec3 scale;
    signed char model;
    signed char model2;
    char pad[2];
} LabelDef;

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern int game_play_is_state_07(void);
extern int fx_tick_banner_hurry_up;
extern LabelDef k_banner_double_ko_parts[8];

void fx_tick_banner_double_ko(GameObject *o);

void fx_spawn_banner_hurry_up(void)
{
    Vec3 scale;
    GameObject *obj;
    int i;

    scale = k_banner_hurry_up_scale;
    for (i = 0; i < 7; i++) {
        if ((obj = obj_create(OBJ_CLASS_DELAYED, 1, 1, 0)) != 0) {
            obj->active = 1;
            obj->kind = i;
            obj->update = (void (*)(GameObject *)) & fx_tick_banner_hurry_up;
            obj->scale = scale;
        }
    }
}

/* Runs one letter of the DOUBLE K.O. banner. The letters fly in five frames apart, their copies
   flatten away, and all leave together. The first six (DOUBLE) are blue and the rest orange. */
void fx_tick_banner_double_ko(GameObject *obj)
{
    if (game_play_is_state_07()) {
        obj->state = 2;
    }
    switch (obj->state) {
    case 0:
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        if (obj->kind < 6) {
            obj_part_set_model(obj->part[0], &g_res_font,
                               k_banner_double_ko_parts[obj->kind].model);
            obj->part[0]->active = 0;
            obj->part[0]->pos = k_banner_double_ko_parts[obj->kind].pos;
            obj->part[0]->scale = k_banner_double_ko_parts[obj->kind].scale;
            obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW | DRAW_TINT;
            obj->part[0]->color.r = 0.0f;
            obj->part[0]->color.g = 0.0f;
            obj->part[0]->color.b = 1.0f;
            obj_part_set_model(obj->part[1], &g_res_font,
                               k_banner_double_ko_parts[obj->kind].model2 + 1);
            obj->part[1]->active = 0;
            obj->part[1]->pos = k_banner_double_ko_parts[obj->kind].pos;
            obj->part[1]->scale = k_banner_double_ko_parts[obj->kind].scale;
            obj->part[1]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW;
        } else {
            obj_part_set_model(obj->part[0], &g_res_font,
                               k_banner_double_ko_parts[obj->kind].model);
            obj->part[0]->active = 0;
            obj->part[0]->pos = k_banner_double_ko_parts[obj->kind].pos;
            obj->part[0]->scale = k_banner_double_ko_parts[obj->kind].scale;
            obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW | DRAW_TINT;
            obj->part[0]->color.r = 1.0f;
            obj->part[0]->color.g = 0.299999982f;
            obj->part[0]->color.b = 0.0f;
            obj_part_set_model(obj->part[1], &g_res_font,
                               k_banner_double_ko_parts[obj->kind].model2 + 1);
            obj->part[1]->active = 0;
            obj->part[1]->pos = k_banner_double_ko_parts[obj->kind].pos;
            obj->part[1]->scale = k_banner_double_ko_parts[obj->kind].scale;
            obj->part[1]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW;
        }
        obj->timer = 1;
        obj->state++;
    case 1:
        switch (obj->sub) {
        case 0:
            if (--obj->timer == 0) {
                obj->timer = obj->kind * 5 + 1;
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
                obj->timer = 60 - obj->kind * 5;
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

void fx_spawn_banner_double_ko(void)
{
    Vec3 scale;
    GameObject *obj;
    int i;

    scale = k_banner_double_ko_scale;
    for (i = 0; i < 8; i++) {
        if ((obj = obj_create(OBJ_CLASS_DELAYED, 1, 2, 0)) != 0) {
            obj->active = 1;
            obj->kind = i;
            obj->update = fx_tick_banner_double_ko;
            obj->scale = scale;
        }
    }
}
