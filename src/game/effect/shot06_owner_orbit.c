/* @unit 0c0b6f5c-0c0b7150 -extra=a=400 */
#include "game/globals.h"

extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_set_record(GameObject *, int);
extern void math_vec3_accumulate(Vec3 *, Vec3 *);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
void fx_update_06(GameObject *o);
void fx_calc_orbit_position(GameObject *o, GameObject *owner);

void fx_spawn_06(GameObject *owner)
{
    GameObject *o;

    if ((o = obj_create(2, 1, 0, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = owner->slot;
        o->flags = 1;
        o->prio = 25;
        fx_calc_orbit_position(o, owner);
        o->rot = k_fx_spawn_06_rot;
        o->scale = k_fx_spawn_06_scale;
        o->hit_a = 1;
        o->hit_b = 10;
        o->hit_on[1] = 1;
        o->hit_on[2] = 1;
        obj_set_record(o, 11);
        o->update = fx_update_06;
        o->owner = owner;
    }
}

void fx_update_06(GameObject *o)
{
    GameObject *link = o->owner;

    if (!link->hitstop) {
        fx_calc_orbit_position(o, link);
        switch (o->state) {
        case 0:
            if (++o->timer >= 14) {
                o->state++;
                return;
            }
            if (!((Fighter *)o->owner)->held_kind) {
                o->state++;
                return;
            }
            if (o->hit_count) {
                switch (o->count_a) {
                case 0:
                    obj_set_record(o, 11);
                    break;
                case 1:
                    obj_set_record(o, 12);
                    break;
                default:
                    o->state++;
                    return;
                }
                o->count_a++;
            }
            math_vec3_accumulate(&o->pos, &o->vel);
            break;
        default:
            obj_destroy(o);
            break;
        }
    }
}

void fx_calc_orbit_position(GameObject *o, GameObject *owner)
{
    float size;
    float r;
    float dx;
    float dy;
    float dz;

    size = ((Fighter *)owner)->body_scale;
    r = ((float)o->timer * 70.0f + 200.0f) * size;
    dx = math_cos_angle16(-owner->rot.y + 0x14000) * r;
    dz = math_sin_angle16(-owner->rot.y + 0x14000) * r;
    dy = math_sin_angle16(owner->rot.x) * r;
    o->pos = owner->pos;
    o->pos.x += dx;
    o->pos.z += dz;
    o->pos.y -= dy;
    o->pos.y += size * 100.0f;
}
