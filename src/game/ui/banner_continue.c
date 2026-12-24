/* @unit 0c057b3c-0c057e28 -macsave=1 -extra=a=400 */
/* The CONTINUE banner */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
typedef struct {
    Vec3 pos; /* 0x00 */
    Vec3 scale; /* 0x0C */
    signed char model; /* 0x18 */
    signed char model2; /* 0x19 */
    char p1a[2];
} FontPart;
extern FontPart k_banner_continue_parts[9];
extern int game_play_is_state_07(void);
extern void obj_part_set_model(ObjPart *p, void *res, int id);

/* Runs one letter of the CONTINUE banner. The letters open ten frames apart: the blue copy
   stretches out, the letter appears when it is half open, and the copy flattens away. They stay
   for up to 1,000 frames, or until the game leaves state 7. */
void fx_tick_banner_continue(GameObject *obj)
{
    if (game_play_is_state_07()) {
        obj->state = 2;
    }
    switch (obj->state) {
    case 0:
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj_part_set_model(obj->part[0], &g_res_font, k_banner_continue_parts[obj->kind].model);
        obj->part[0]->active = 0;
        obj->part[0]->pos = k_banner_continue_parts[obj->kind].pos;
        obj->part[0]->scale = k_banner_continue_parts[obj->kind].scale;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW | DRAW_TINT;
        obj->part[0]->color.r = 0.0f;
        obj->part[0]->color.g = 0.0f;
        obj->part[0]->color.b = 1.0f;
        obj_part_set_model(obj->part[1], &g_res_font,
                           k_banner_continue_parts[obj->kind].model2 + 1);
        obj->part[1]->active = 0;
        obj->part[1]->pos = k_banner_continue_parts[obj->kind].pos;
        obj->part[1]->scale = k_banner_continue_parts[obj->kind].scale;
        obj->part[1]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW | DRAW_TINT;
        obj->part[1]->color.r = 0.0f;
        obj->part[1]->color.g = 0.0f;
        obj->part[1]->color.b = 1.0f;
        obj->timer = 1;
        obj->state++;
    case 1:
        if (((signed char *)&g_game_state)[0] != 7) {
            obj->state++;
        }
        switch (obj->sub) {
        case 0:
            if (--obj->timer == 0) {
                obj->timer = obj->kind * 10 + 1;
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
            obj->part[1]->scale.z += 0.049999997f;
            if (obj->part[1]->scale.z > 0.5f) {
                obj->part[0]->active = 1;
                obj->sub++;
            }
            break;
        case 3:
            obj->part[1]->scale.z -= 0.049999997f;
            if (obj->part[1]->scale.z < 0.0f) {
                obj->part[1]->active = 0;
                obj->timer = 1000 - obj->kind * 10;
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

void fx_spawn_banner_continue(void)
{
    Vec3 scale;
    GameObject *obj;
    int i;

    scale = k_banner_continue_scale;
    for (i = 0; i < 9; i++) {
        if ((obj = obj_create(OBJ_CLASS_DELAYED, 1, 2, 0)) != 0) {
            obj->active = 1;
            obj->kind = i;
            obj->update = fx_tick_banner_continue;
            obj->scale = scale;
        }
    }
}
