/* @unit 0c0b6dcc-0c0b6f5c -extra=a=400 */

#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern void obj_set_record(GameObject *o, int id);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern void math_vec3_accumulate(Vec3 *dst, Vec3 *src);
extern void obj_destroy(GameObject *o);

void fx_update_05(GameObject *o);

/* Fires item shot 5 at 20 units a frame in direction ang with hit record 15. It ignores
   the stage and cannot be hit itself. */
void fx_spawn_05(Vec3 *pos, int ang, signed char slot)
{
    GameObject *obj;
    ObjPart *part;
    ObjPart **part_slot;

    if ((obj = obj_create(OBJ_CLASS_STAGE, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = slot;
        obj->flags = DRAW_POS | DRAW_ROT_Y | DRAW_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->timer = 0;
        obj->count_a = 0;
        obj->pos = *pos;
        obj->rot = k_fx_spawn_05_rot;
        obj->rot.y = ang;
        obj->scale = k_fx_spawn_05_scale;
        obj->vel.x = math_cos_angle16(HEADING_BASE - ang) * 20.0f;
        obj->vel.y = 0.0f;
        obj->vel.z = math_sin_angle16(HEADING_BASE - ang) * 20.0f;
        obj->hit_a = 2;
        obj->hit_b = 11;
        obj->hit_on[1] = 1;
        obj->hit_on[2] = 1;
        obj_set_record(obj, 15);
        obj->update = fx_update_05;
        part_slot = obj->part;
        part = *part_slot;
        obj_part_set_model(part, &g_res_item, 29);
        part->active = 1;
        part->flags = DRAW_POS;
    }
}

/* Grows the shot as it flies, and destroys it after 30 frames or when it hits. */
void fx_update_05(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->timer++;
        if (obj->timer > 30) {
            obj->state++;
            return;
        }
        if (obj->hit_count != 0) {
            obj->state++;
            return;
        }
        if (obj->timer < 30) {
            obj->scale.x += 0.03f;
            obj->scale.y += 0.03f;
            obj->scale.z += 0.03f;
        }
        math_vec3_accumulate(&obj->pos, &obj->vel);
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
