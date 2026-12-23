/* @unit 0c0b6dcc-0c0b6f5c -extra=a=400 */

#include "game/globals.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern void obj_set_record(GameObject *o, int id);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern void math_vec3_accumulate(Vec3 *dst, Vec3 *src);
extern void obj_destroy(GameObject *o);

void fx_update_05(GameObject *o);

void fx_spawn_05(Vec3 *pos, int ang, signed char id)
{
    GameObject *o;
    ObjPart *part;
    ObjPart **pp;

    if ((o = obj_create(2, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = id;
        o->flags = 21;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->timer = 0;
        o->count_a = 0;
        o->pos = *pos;
        o->rot = k_fx_spawn_05_rot;
        o->rot.y = ang;
        o->scale = k_fx_spawn_05_scale;
        o->vel.x = math_cos_angle16(0x14000 - ang) * 20.0f;
        o->vel.y = 0.0f;
        o->vel.z = math_sin_angle16(0x14000 - ang) * 20.0f;
        o->hit_a = 2;
        o->hit_b = 11;
        o->hit_on[1] = 1;
        o->hit_on[2] = 1;
        obj_set_record(o, 15);
        o->update = fx_update_05;
        pp = o->part;
        part = *pp;
        obj_part_set_model(part, &g_res_item, 29);
        part->active = 1;
        part->flags = 1;
    }
}

void fx_update_05(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->timer++;
        if (o->timer > 30) {
            o->state++;
            return;
        }
        if (o->hit_count != 0) {
            o->state++;
            return;
        }
        if (o->timer < 30) {
            o->scale.x += 0.03f;
            o->scale.y += 0.03f;
            o->scale.z += 0.03f;
        }
        math_vec3_accumulate(&o->pos, &o->vel);
        break;
    default:
        obj_destroy(o);
        break;
    }
}
