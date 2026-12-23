/* @unit 0c0c1b64-0c0c209c -extra=a=400 -macsave=1 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern ResModel g_spr_bank_player_fx[];
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*24))
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern void obj_set_record_char(GameObject *o, int id);
extern float math_rand_float(void);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern void math_vec3_accumulate(Vec3 *a, Vec3 *b);
extern void obj_part_change_model(ObjPart *part, void *res, char id);
#define RAND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))
void fx_update_25(GameObject *o);

GameObject *fx_spawn_25(GameObject *owner, char kind)
{
    GameObject *o;

    if ((o = obj_create(1, 1, 1, 0)) == 0) {
        return;
    }
    o->active = 1;
    o->slot = owner->slot;
    o->visible = 1;
    o->flags = 31;
    o->prio = 25;
    o->update = fx_update_25;
    o->kind = kind;
    o->pos = owner->pos;
    o->rot = owner->rot;
    o->scale.x = o->scale.y = o->scale.z = 0.049999997f;
    thunk_math_mat_get_translate(&PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form][12],
                                 &o->pos);
    o->part[0]->active = 1;
    o->part[0]->flags = 0x23F;
    obj_part_set_model(o->part[0], SPR(owner->slot), RAND(16) + 10);
    o->part[0]->scale.x = o->scale.x;
    o->part[0]->scale.y = o->scale.y;
    o->part[0]->scale.z = o->scale.z;
    o->part[0]->color.r = 0.0f;
    o->part[0]->color.g = 0.0f;
    o->part[0]->color.b = 0.0f;
    o->owner = owner;
    o->hit_a = 4;
    o->hit_b = 4;
    obj_set_record_char(o, 113);
    o->hit_on[0] = 1;
    o->hit_on[1] = 1;
    o->hit_on[2] = 1;
    return o;
}

void fx25_spawn_burst10(GameObject *owner)
{
    GameObject *o;
    int i;

    for (i = 0; i < 10; i++) {
        if ((o = fx_spawn_25(owner, i)) != 0) {
            o->timer = i * 5;
        }
    }
}

void fx25_step_sprite(GameObject *o)
{
    if (--o->count_b < 0) {
        o->count_b = 4;
        if (++o->count_c > 7) {
            o->count_c = 0;
        }
        obj_part_change_model(o->part[0], SPR(o->slot), o->count_c + 10);
    }
}

void fx_update_25(GameObject *o)
{
    if (o->owner == 0) {
        obj_destroy(o);
        return;
    }
    switch (o->state) {
    case 0:
        if (o->timer) {
            o->timer--;
        }
        if (o->timer == 0) {
            o->state++;
            o->sub = 0;
            o->timer = 40;
            o->count_a = 0;
            o->vel.x = math_sin_angle16(o->rot.y) * 40.0f;
            o->vel.z = math_cos_angle16(o->rot.y) * 40.0f;
            o->vel.y = 0.0f;
            o->acc.x = o->vel.x / -40.0f;
            o->acc.y = 0.099999994f;
            o->acc.z = o->vel.z / -40.0f;
            o->scale.z = 0.01f;
            o->visible = 1;
            o->hit_on[0] = 0;
        }
        break;
    case 1:
        if (--o->timer == 0) {
            o->state++;
        }
        switch (o->sub) {
        case 0:
            o->sub++;
            o->step = 0;
            o->count_a = 0;
        case 1:
            o->part[0]->color.r += 0.099999994f;
            o->part[0]->color.g += 0.099999994f;
            o->part[0]->color.b += 0.099999994f;
            o->scale.x += 0.01f;
            o->scale.y += 0.01f;
            o->scale.z += 0.01f;
            if (o->scale.x > 1.0f) {
                o->scale.x = 1.0f;
            }
            if (o->scale.y > 1.0f) {
                o->scale.y = 1.0f;
            }
            if (o->scale.z > 1.0f) {
                o->scale.z = 1.0f;
            }
            if (++o->count_a >= 30) {
                o->sub++;
                o->step = 0;
                o->count_a = 0;
                o->vel.y = 2.0f;
                o->hit_on[0] = 1;
                o->hit_on[1] = 1;
            }
            break;
        case 2:
            o->part[0]->color.r -= 0.099999994f;
            o->part[0]->color.g -= 0.099999994f;
            o->part[0]->color.b -= 0.099999994f;
            if (++o->count_a >= 10) {
                o->sub++;
                o->step = 0;
                o->count_a = 0;
            }
            break;
        default:
            break;
        }
        if (o->part[0]->color.r > 1.0f) {
            o->part[0]->color.r = 1.0f;
        }
        if (o->part[0]->color.g > 1.0f) {
            o->part[0]->color.g = 1.0f;
        }
        if (o->part[0]->color.b > 1.0f) {
            o->part[0]->color.b = 1.0f;
        }
        if (o->part[0]->color.r < 0.0f) {
            o->part[0]->color.r = 0.0f;
        }
        if (o->part[0]->color.g < 0.0f) {
            o->part[0]->color.g = 0.0f;
        }
        if (o->part[0]->color.b < 0.0f) {
            o->part[0]->color.b = 0.0f;
        }
        o->part[0]->scale.x = o->scale.x;
        o->part[0]->scale.y = o->scale.y;
        o->part[0]->scale.z = o->scale.z;
        math_vec3_accumulate(&o->pos, &o->vel);
        math_vec3_accumulate(&o->vel, &o->acc);
        fx25_step_sprite(o);
        break;
    default:
        obj_destroy(o);
        break;
    }
}
