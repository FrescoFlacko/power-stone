/* @unit 0c03b86c-0c03ba28 -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern float math_rand_float(void);
extern void fx_tick_rouge_spark_burst(GameObject *o);

GameObject *fx_spawn_rouge_spark_burst(owner)
GameObject *owner;
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_rouge_spark_burst;
        obj->pos = owner->pos;
        (*(Vec3 *)&obj->rot) = (*(Vec3 *)&owner->rot);
        obj->scale.x = obj->scale.y = obj->scale.z = 0.099999994f;
        thunk_math_mat_get_translate(
            &PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form][12], &obj->pos);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_BILLBOARD | DRAW_TINT;
        obj_part_set_model(obj->part[0],
                           ((char *)g_spr_bank_player_fx) +
                               (signed char)(owner->slot * SPR_BANK_SIZE),
                           (unsigned int)(math_rand_float() * RAND_SPAN) % 16 + 10);
        obj->part[0]->scale.x = obj->scale.x;
        obj->part[0]->scale.y = obj->scale.y;
        obj->part[0]->scale.z = obj->scale.z;
        obj->part[0]->color.a = 1.0f;
        obj->part[0]->color.r = 1.0f;
        obj->part[0]->color.g = 1.0f;
        obj->part[0]->color.b = 1.0f;
        obj->owner = owner;
    }
    return obj;
}

/* Spawns the six variants of this effect around a fighter */
void fx_spawn_rouge_spark_burst_set(GameObject *owner, signed char variant)
{
    int i;
    GameObject *effect;

    for (i = 0; i < 6; i++) {
        if ((effect = fx_spawn_rouge_spark_burst(owner, variant)) != 0)
            effect->kind = i;
    }
}
