/* @unit 0c0b6568-0c0b68b4 -extra=a=400 */
#include "game/globals.h"

extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_set_record(GameObject *, int);
typedef struct {
    char m[4];
} ModelBank;
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern int math_rand_next(void);
extern void mdl_slot_set_model(void *, void *, int);
extern void fx_spawn_impact_burst_kind0(Vec3 *, float);
extern void math_vec3_accumulate(Vec3 *, Vec3 *);
void fx_update_heading_shot(GameObject *o);

void fx_spawn_heading_shot(Vec3 *pos, Rot3 *rot, char id, char variant)
{
    GameObject *o;
    ObjPart *p;

    if ((o = obj_create(2, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = id;
        o->flags = 1;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->timer = 0;
        o->count_a = 0;
        o->pos = *pos;
        o->rot = *rot;
        o->scale = k_fx_spawn_heading_shot_scale_one;
        o->vel.x = math_cos_angle16(0x14000 - rot->y) * 30.0f;
        o->vel.y = 0.0f;
        o->vel.z = math_sin_angle16(0x14000 - rot->y) * 30.0f;
        o->acc.x = o->vel.x / -30.0f;
        o->acc.y = 0.099999994f;
        o->acc.z = o->vel.z / -30.0f;
        if (variant) {
            o->hit_a = 5;
            o->hit_on[0] = 0;
        } else {
            o->hit_a = 0;
            o->hit_on[0] = 1;
        }
        o->hit_on[1] = 1;
        o->hit_on[2] = 1;
        obj_set_record(o, 4);
        o->attach_mtx = 0;
        o->update = fx_update_heading_shot;
        p = o->part[0];
        obj_part_set_model(p, &g_res_kyoutsuu, 72);
        p->active = 1;
        p->flags = 569;
        p->rot.z = (int)((float)(math_rand_next() % 360) * 65536.0f / 360.0f + 0.5f) & 0xFFFF;
        p->scale = k_fx_spawn_heading_shot_scale_b;
        p->color.r = 0.0f;
        p->color.g = 0.0f;
        p->color.b = 0.0f;
    }
}

void fx_update_heading_shot(GameObject *o)
{
    ObjPart *p;

    switch (o->state) {
    case 0:
        o->state++;
        break;
    case 1:
        p = o->part[0];
        mdl_slot_set_model(((char *)&p->model), &g_res_kyoutsuu, o->timer / 4 + 72);
        switch (o->sub) {
        case 0:
            p->scale.x += 0.06999999f;
            p->scale.y += 0.06999999f;
            p->scale.z += 0.06999999f;
            p->color.r += 0.08f;
            p->color.g += 0.08f;
            p->color.b += 0.08f;
            if (++o->timer >= 10) {
                o->sub++;
                o->timer = 0;
            }
            break;
        case 1:
            p->scale.x += 0.06999999f;
            p->scale.y += 0.06999999f;
            p->scale.z += 0.06999999f;
            if (++o->timer >= 10) {
                o->sub++;
                o->timer = 0;
            }
            break;
        default:
            p->scale.x += 0.06999999f;
            p->scale.y += 0.06999999f;
            p->scale.z += 0.06999999f;
            p->color.r -= 0.049999997f;
            p->color.g -= 0.049999997f;
            p->color.b -= 0.049999997f;
            if (++o->timer >= 10) {
                o->state++;
                o->timer = 0;
                fx_spawn_impact_burst_kind0(&o->pos, 1.0f);
            }
            break;
        }
        math_vec3_accumulate(&o->pos, &o->vel);
        math_vec3_accumulate(&o->vel, &o->acc);
        break;
    default:
        obj_destroy(o);
        break;
    }
}
