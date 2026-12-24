/* @unit 0c0b6f5c-0c0b7150 -extra=a=400 */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_set_record(GameObject *, int);
extern void math_vec3_accumulate(Vec3 *, Vec3 *);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
void fx_update_06(GameObject *o);
void fx_calc_orbit_position(GameObject *o, GameObject *owner);

/* Creates the hit box of a swung item (shot 6). It has no model, only hit record 11, and follows
   its owner. */
void fx_spawn_06(GameObject *owner)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_STAGE, 1, 0, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = owner->slot;
        obj->flags = DRAW_POS;
        obj->prio = LIGHTS_DEFAULT;
        fx_calc_orbit_position(obj, owner);
        obj->rot = k_fx_spawn_06_rot;
        obj->scale = k_fx_spawn_06_scale;
        obj->hit_a = 1;
        obj->hit_b = 10;
        obj->hit_on[1] = 1;
        obj->hit_on[2] = 1;
        obj_set_record(obj, 11);
        obj->update = fx_update_06;
        obj->owner = owner;
    }
}

/* Moves the hit box outwards in front of the owner for 14 frames, unless the owner is in hit stop.
   It hits up to three times, using record 12 for the last one, and ends early when the owner no
   longer holds the item. */
void fx_update_06(GameObject *obj)
{
    GameObject *link = obj->owner;

    if (!link->hitstop) {
        fx_calc_orbit_position(obj, link);
        switch (obj->state) {
        case 0:
            if (++obj->timer >= 14) {
                obj->state++;
                return;
            }
            if (!((Fighter *)obj->owner)->held_kind) {
                obj->state++;
                return;
            }
            if (obj->hit_count) {
                switch (obj->count_a) {
                case 0:
                    obj_set_record(obj, 11);
                    break;
                case 1:
                    obj_set_record(obj, 12);
                    break;
                default:
                    obj->state++;
                    return;
                }
                obj->count_a++;
            }
            math_vec3_accumulate(&obj->pos, &obj->vel);
            break;
        default:
            obj_destroy(obj);
            break;
        }
    }
}

/* Places the hit box in front of the owner along their facing and tilt, 200 units out plus 70 per
   frame, scaled by the fighter's body size. */
void fx_calc_orbit_position(GameObject *obj, GameObject *owner)
{
    float size;
    float radius;
    float dx;
    float dy;
    float dz;

    size = ((Fighter *)owner)->body_scale;
    radius = ((float)obj->timer * 70.0f + 200.0f) * size;
    dx = math_cos_angle16(-owner->rot.y + HEADING_BASE) * radius;
    dz = math_sin_angle16(-owner->rot.y + HEADING_BASE) * radius;
    dy = math_sin_angle16(owner->rot.x) * radius;
    obj->pos = owner->pos;
    obj->pos.x += dx;
    obj->pos.z += dz;
    obj->pos.y -= dy;
    obj->pos.y += size * 100.0f;
}
