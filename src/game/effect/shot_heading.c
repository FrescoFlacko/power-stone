/* @unit 0c0b6568-0c0b68b4 -extra=a=400 */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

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

/* Spawns a puff at pos that moves along rot at 30 units a frame and slows down. With a variant it
   can hit fighters; without one it hits nothing. */
void fx_spawn_heading_shot(Vec3 *pos, Rot3 *rot, char slot, char variant)
{
    GameObject *obj;
    ObjPart *part;

    if ((obj = obj_create(OBJ_CLASS_STAGE, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = slot;
        obj->flags = DRAW_POS;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->timer = 0;
        obj->count_a = 0;
        obj->pos = *pos;
        obj->rot = *rot;
        obj->scale = k_fx_spawn_heading_shot_scale_one;
        obj->vel.x = math_cos_angle16(HEADING_BASE - rot->y) * 30.0f;
        obj->vel.y = 0.0f;
        obj->vel.z = math_sin_angle16(HEADING_BASE - rot->y) * 30.0f;
        obj->acc.x = obj->vel.x / -30.0f;
        obj->acc.y = 0.099999994f;
        obj->acc.z = obj->vel.z / -30.0f;
        if (variant) {
            obj->hit_a = 5;
            obj->hit_on[0] = 0;
        } else {
            obj->hit_a = 0;
            obj->hit_on[0] = 1;
        }
        obj->hit_on[1] = 1;
        obj->hit_on[2] = 1;
        obj_set_record(obj, 4);
        obj->attach_mtx = 0;
        obj->update = fx_update_heading_shot;
        part = obj->part[0];
        obj_part_set_model(part, &g_res_kyoutsuu, 72);
        part->active = 1;
        part->flags = DRAW_POS | DRAW_ROT_Z | DRAW_SCALE | DRAW_BILLBOARD | DRAW_TINT;
        part->rot.z =
            (int)((float)(math_rand_next() % 360) * ANGLE_TURN / DEGREES_TURN + 0.5f) & ANGLE_MASK;
        part->scale = k_fx_spawn_heading_shot_scale_b;
        part->color.r = 0.0f;
        part->color.g = 0.0f;
        part->color.b = 0.0f;
    }
}

/* Grows the puff for 30 frames while it brightens, holds and darkens in ten-frame steps, then ends
   it with an impact burst. */
void fx_update_heading_shot(GameObject *obj)
{
    ObjPart *part;

    switch (obj->state) {
    case 0:
        obj->state++;
        break;
    case 1:
        part = obj->part[0];
        mdl_slot_set_model(((char *)&part->model), &g_res_kyoutsuu, obj->timer / 4 + 72);
        switch (obj->sub) {
        case 0:
            part->scale.x += 0.06999999f;
            part->scale.y += 0.06999999f;
            part->scale.z += 0.06999999f;
            part->color.r += 0.08f;
            part->color.g += 0.08f;
            part->color.b += 0.08f;
            if (++obj->timer >= 10) {
                obj->sub++;
                obj->timer = 0;
            }
            break;
        case 1:
            part->scale.x += 0.06999999f;
            part->scale.y += 0.06999999f;
            part->scale.z += 0.06999999f;
            if (++obj->timer >= 10) {
                obj->sub++;
                obj->timer = 0;
            }
            break;
        default:
            part->scale.x += 0.06999999f;
            part->scale.y += 0.06999999f;
            part->scale.z += 0.06999999f;
            part->color.r -= 0.049999997f;
            part->color.g -= 0.049999997f;
            part->color.b -= 0.049999997f;
            if (++obj->timer >= 10) {
                obj->state++;
                obj->timer = 0;
                fx_spawn_impact_burst_kind0(&obj->pos, 1.0f);
            }
            break;
        }
        math_vec3_accumulate(&obj->pos, &obj->vel);
        math_vec3_accumulate(&obj->vel, &obj->acc);
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
