/* @unit 0c0b87b0-0c0b8968 -extra=a=400 */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*SPR_BANK_SIZE))
extern void math_vec3_add(Vec3 *out, Vec3 *a, Vec3 *b);
extern int game_should_end_effects(void);
void fx_update_10(GameObject *o);

/* Leaves a ground flash (shot 10) where a lightning bolt landed. arg picks its size. */
void fx_spawn_10(GameObject *owner, int arg)
{
    register GameObject *obj;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->kind = arg;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_update_10;
        obj->rot = owner->rot;
        obj->pos = owner->pos;
        obj->scale = k_fx_spawn_10_scale[arg];
        for (i = 0; i < obj->nparts; i++) {
            obj->part[i]->active = 1;
            obj->part[i]->flags = DRAW_POS_ROT;
            obj_part_set_model(obj->part[i], SPR(owner->slot), 2);
        }
    }
}

/* Flickers the flash and grows it by its table step for eight frames. */
void fx_update_10(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 8;
        obj->count_a = 0;
    case 1:
        obj->count_a++;
        if (obj->count_a & 2) {
            obj->scale.z = obj->scale.x += 0.02f;
        } else {
            obj->scale.z = obj->scale.x -= 0.02f;
        }
        math_vec3_add(&obj->scale, &obj->scale, &k_fx_update_10_offset[obj->kind]);
        if (--obj->timer == 0) {
            obj_destroy(obj);
            return;
        }
        if (game_should_end_effects()) {
            obj->state++;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
