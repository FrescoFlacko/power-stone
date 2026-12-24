/* @unit 0c0342a0-0c034530 -extra=a=400 */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern float math_rand_float(void);
extern float math_sin_angle16(int a);
extern float math_cos_angle16(int a);
extern void math_vec3_add(Vec3 *d, Vec3 *a, Vec3 *b);
#define RAND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))
void fx_tick_ryoma_state11_petals(GameObject *o);

/* Spawns one petal at a random spot on a circle of radius 150 around Ryoma, 50 to 430 units up,
   for his victory pose. */
void fx_spawn_ryoma_state11_petals(GameObject *owner)
{
    GameObject *obj;
    ObjPart *part;
    int i, angle;
    float sine, cosine;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->owner = owner;
        if (owner->slot)
            obj->prio = LIGHT_P2;
        else
            obj->prio = LIGHT_P1;
        obj->update = fx_tick_ryoma_state11_petals;
        obj->rot = owner->rot;
        obj->pos = owner->pos;
        obj->pos.y += 50.0f + 20.0f * RAND(20);
        angle = RAND(16) << 12;
        sine = math_sin_angle16(angle);
        cosine = math_cos_angle16(angle);
        obj->pos.x += 150.0f * sine;
        obj->pos.z += 150.0f * cosine;
        obj->vel.y = -2.0f;
        angle = RAND(16) << 10;
        sine = math_sin_angle16(angle);
        cosine = math_cos_angle16(angle);
        obj->vel.x = -(sine * 2.0f);
        obj->vel.z = -(cosine * 2.0f);
        for (i = 0; i < obj->nparts; i++) {
            part = obj->part[i];
            part->active = 1;
            part->flags = DRAW_POS_ROT;
            obj_part_set_model(
                part, ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * SPR_BANK_SIZE),
                k_ryoma_petal_models[0]);
        }
    }
}

/* Lets the petal tumble down until it reaches the ground or the pose ends. */
void fx_tick_ryoma_state11_petals(GameObject *obj)
{
    if (((Fighter *)obj->owner)->state_id != PL_STATE_RESULT_POSE) {
        obj_destroy(obj);
        return;
    }
    switch (obj->state) {
    case 0:
        obj->state++;
    case 1:
        math_vec3_add(&obj->pos, &obj->pos, &obj->vel);
        obj->rot.x += 0x38E;
        obj->rot.y += 0x71C;
        obj->rot.z += 0xAAA;
        if (obj->pos.y <= 0.0f)
            obj->state++;
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
