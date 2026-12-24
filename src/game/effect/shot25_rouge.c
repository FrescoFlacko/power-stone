/* @unit 0c0c1b64-0c0c209c -extra=a=400 -macsave=1 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern ResModel g_spr_bank_player_fx[];
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*SPR_BANK_SIZE))
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern void obj_set_record_char(GameObject *o, int id);
extern float math_rand_float(void);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern void math_vec3_accumulate(Vec3 *a, Vec3 *b);
extern void obj_part_change_model(ObjPart *part, void *res, char id);
#define RAND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))
void fx_update_25(GameObject *o);

GameObject *fx_spawn_25(GameObject *owner, char kind)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 1, 0)) == 0) {
        return;
    }
    obj->active = 1;
    obj->slot = owner->slot;
    obj->visible = 1;
    obj->flags = DRAW_POS_ROT_SCALE;
    obj->prio = LIGHTS_DEFAULT;
    obj->update = fx_update_25;
    obj->kind = kind;
    obj->pos = owner->pos;
    obj->rot = owner->rot;
    obj->scale.x = obj->scale.y = obj->scale.z = 0.049999997f;
    thunk_math_mat_get_translate(&PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form][12],
                                 &obj->pos);
    obj->part[0]->active = 1;
    obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_BILLBOARD | DRAW_TINT;
    obj_part_set_model(obj->part[0], SPR(owner->slot), RAND(16) + 10);
    obj->part[0]->scale.x = obj->scale.x;
    obj->part[0]->scale.y = obj->scale.y;
    obj->part[0]->scale.z = obj->scale.z;
    obj->part[0]->color.r = 0.0f;
    obj->part[0]->color.g = 0.0f;
    obj->part[0]->color.b = 0.0f;
    obj->owner = owner;
    obj->hit_a = 4;
    obj->hit_b = 4;
    obj_set_record_char(obj, 113);
    obj->hit_on[0] = 1;
    obj->hit_on[1] = 1;
    obj->hit_on[2] = 1;
    return obj;
}

void fx25_spawn_burst10(GameObject *owner)
{
    GameObject *obj;
    int i;

    for (i = 0; i < 10; i++) {
        if ((obj = fx_spawn_25(owner, i)) != 0) {
            obj->timer = i * 5;
        }
    }
}

/* Effect 25: steps the eight-frame sprite */
void fx25_step_sprite(GameObject *obj)
{
    if (--obj->count_b < 0) {
        obj->count_b = 4;
        if (++obj->count_c > 7) {
            obj->count_c = 0;
        }
        obj_part_change_model(obj->part[0], SPR(obj->slot), obj->count_c + 10);
    }
}

/* Runs Rouge's flame wave: it waits out its delay, then rolls forward for 40 frames while it slows
   down, brightens and grows. After 30 frames it stops hitting, rises and darkens. */
void fx_update_25(GameObject *obj)
{
    if (obj->owner == 0) {
        obj_destroy(obj);
        return;
    }
    switch (obj->state) {
    case 0:
        if (obj->timer) {
            obj->timer--;
        }
        if (obj->timer == 0) {
            obj->state++;
            obj->sub = 0;
            obj->timer = 40;
            obj->count_a = 0;
            obj->vel.x = math_sin_angle16(obj->rot.y) * 40.0f;
            obj->vel.z = math_cos_angle16(obj->rot.y) * 40.0f;
            obj->vel.y = 0.0f;
            obj->acc.x = obj->vel.x / -40.0f;
            obj->acc.y = 0.099999994f;
            obj->acc.z = obj->vel.z / -40.0f;
            obj->scale.z = 0.01f;
            obj->visible = 1;
            obj->hit_on[0] = 0;
        }
        break;
    case 1:
        if (--obj->timer == 0) {
            obj->state++;
        }
        switch (obj->sub) {
        case 0:
            obj->sub++;
            obj->step = 0;
            obj->count_a = 0;
        case 1:
            obj->part[0]->color.r += 0.099999994f;
            obj->part[0]->color.g += 0.099999994f;
            obj->part[0]->color.b += 0.099999994f;
            obj->scale.x += 0.01f;
            obj->scale.y += 0.01f;
            obj->scale.z += 0.01f;
            if (obj->scale.x > 1.0f) {
                obj->scale.x = 1.0f;
            }
            if (obj->scale.y > 1.0f) {
                obj->scale.y = 1.0f;
            }
            if (obj->scale.z > 1.0f) {
                obj->scale.z = 1.0f;
            }
            if (++obj->count_a >= 30) {
                obj->sub++;
                obj->step = 0;
                obj->count_a = 0;
                obj->vel.y = 2.0f;
                obj->hit_on[0] = 1;
                obj->hit_on[1] = 1;
            }
            break;
        case 2:
            obj->part[0]->color.r -= 0.099999994f;
            obj->part[0]->color.g -= 0.099999994f;
            obj->part[0]->color.b -= 0.099999994f;
            if (++obj->count_a >= 10) {
                obj->sub++;
                obj->step = 0;
                obj->count_a = 0;
            }
            break;
        default:
            break;
        }
        if (obj->part[0]->color.r > 1.0f) {
            obj->part[0]->color.r = 1.0f;
        }
        if (obj->part[0]->color.g > 1.0f) {
            obj->part[0]->color.g = 1.0f;
        }
        if (obj->part[0]->color.b > 1.0f) {
            obj->part[0]->color.b = 1.0f;
        }
        if (obj->part[0]->color.r < 0.0f) {
            obj->part[0]->color.r = 0.0f;
        }
        if (obj->part[0]->color.g < 0.0f) {
            obj->part[0]->color.g = 0.0f;
        }
        if (obj->part[0]->color.b < 0.0f) {
            obj->part[0]->color.b = 0.0f;
        }
        obj->part[0]->scale.x = obj->scale.x;
        obj->part[0]->scale.y = obj->scale.y;
        obj->part[0]->scale.z = obj->scale.z;
        math_vec3_accumulate(&obj->pos, &obj->vel);
        math_vec3_accumulate(&obj->vel, &obj->acc);
        fx25_step_sprite(obj);
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
