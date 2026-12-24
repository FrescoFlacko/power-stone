/* @unit 0c0559bc-0c055d38 -macsave=1 -extra=a=400 */
/* The CHALLENGE banner */

#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    Vec3 pos;
    Vec3 scale;
    signed char model;
    signed char model2;
    char pad[2];
} Title;

extern Title k_banner_challenge_parts[11];

extern int game_play_is_state_07(void);
extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, signed char id);

/* Runs one letter of the challenge banner. The orange copy stretches out, the letter appears when
   it is half open, the copy flattens again and the letter fades. Kind 10 is the number, whose
   model depends on g_7f304b. */
void fx_tick_banner_challenge(GameObject *obj)
{
    if (game_play_is_state_07()) {
        obj->state = 2;
    }
    switch (obj->state) {
    case 0:
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        if (obj->kind != 10) {
            obj_part_set_model(obj->part[0], &g_res_font,
                               k_banner_challenge_parts[obj->kind].model);
            obj->part[0]->active = 0;
            obj->part[0]->pos = k_banner_challenge_parts[obj->kind].pos;
            obj->part[0]->scale = k_banner_challenge_parts[obj->kind].scale;
            obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW;
            obj_part_set_model(obj->part[1], &g_res_font,
                               k_banner_challenge_parts[obj->kind].model2 + 1);
            obj->part[1]->active = 0;
            obj->part[1]->pos = k_banner_challenge_parts[obj->kind].pos;
            obj->part[1]->scale = k_banner_challenge_parts[obj->kind].scale;
            obj->part[1]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW | DRAW_TINT;
            obj->part[1]->color.r = 1.0f;
            obj->part[1]->color.g = 0.6999999881f;
            obj->part[1]->color.b = 0.0f;
        } else {
            obj_part_set_model(obj->part[0], &g_res_font,
                               k_banner_challenge_parts[obj->kind].model + g_7f304b);
            obj->part[0]->active = 0;
            obj->part[0]->pos = k_banner_challenge_parts[obj->kind].pos;
            obj->part[0]->scale = k_banner_challenge_parts[obj->kind].scale;
            obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW;
            obj_part_set_model(obj->part[1], &g_res_font,
                               k_banner_challenge_parts[obj->kind].model2 + g_7f304b * 2);
            obj->part[1]->active = 0;
            obj->part[1]->pos = k_banner_challenge_parts[obj->kind].pos;
            obj->part[1]->scale = k_banner_challenge_parts[obj->kind].scale;
            obj->part[1]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW | DRAW_TINT;
            obj->part[1]->color.r = 1.0f;
            obj->part[1]->color.g = 0.6999999881f;
            obj->part[1]->color.b = 0.0f;
        }
        obj->timer = 1;
        obj->state++;
    case 1:
        switch (obj->sub) {
        case 0:
            if (--obj->timer == 0) {
                obj->timer = obj->kind * 2 + 1;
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
            obj->part[1]->scale.z += 0.04999999702f;
            if (obj->part[1]->scale.z > 0.5f) {
                obj->part[0]->active = 1;
                obj->sub++;
            }
            break;
        case 3:
            obj->part[1]->scale.z -= 0.04999999702f;
            if (obj->part[1]->scale.z < 0.0f) {
                obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW | DRAW_TINT | DRAW_ALPHA;
                obj->part[0]->color.a = 1.0f;
                obj->part[0]->color.r = 1.0f;
                obj->part[0]->color.g = 1.0f;
                obj->part[0]->color.b = 1.0f;
                obj->part[1]->active = 0;
                obj->sub++;
            }
            break;
        case 4:
            obj->part[0]->color.a -= 0.04999999702f;
            if (obj->part[0]->color.a < 0.0f) {
                obj->state++;
            }
            break;
        }
        return;
    }
    obj_destroy(obj);
}

void fx_spawn_banner_challenge(void)
{
    GameObject *obj;
    int i;
    Vec3 scale;

    scale = k_banner_challenge_scale;
    for (i = 0; i < 11; i++) {
        if ((obj = obj_create(OBJ_CLASS_DELAYED, 1, 2, 0)) != 0) {
            obj->active = 1;
            obj->kind = i;
            obj->update = fx_tick_banner_challenge;
            obj->scale = scale;
        }
    }
}
