/* @unit 0c0b5d60-0c0b5f78 -extra=a=400 */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern void obj_set_record(GameObject *o, int id);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern void math_vec3_accumulate(Vec3 *a, Vec3 *b);
extern void fx_spawn_with_params(Vec3 *pos, float a, float b, float c, float d);
extern signed char hit_has_any_contact(GameObject *);
extern void snd_play_side_se(int side, int id);
void fx_update_01(GameObject *o);

/* Fires item shot 1 at 40 units a frame in direction ang with hit record 1. Part 1 is the streak
   behind it. */
void fx_spawn_01(Vec3 *pos, int ang, char side)
{
    GameObject *obj;
    ObjPart *part;

    if ((obj = obj_create(OBJ_CLASS_STAGE, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = side;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->timer = 0;
        obj->count_a = 0;
        obj->pos = *pos;
        obj->rot = k_fx_spawn_01_rot;
        obj->rot.y = ang;
        obj->scale = k_fx_spawn_01_scale;
        obj->vel.x = math_cos_angle16(HEADING_BASE - ang) * 40.0f;
        obj->vel.y = 0.0f;
        obj->vel.z = math_sin_angle16(HEADING_BASE - ang) * 40.0f;
        obj->hit_a = 1;
        obj->hit_b = 10;
        obj_set_record(obj, 1);
        obj->attach_mtx = 0;
        obj->update = fx_update_01;
        part = obj->part[0];
        obj_part_set_model(part, g_res_kyoutsuu, 56);
        part->active = 1;
        part->flags = DRAW_POS;
        part = obj->part[1];
        obj_part_set_model(part, g_res_kyoutsuu, 50);
        part->active = 1;
        part->flags = DRAW_POS | DRAW_SCALE;
        part->pos.z = -5.5f;
        part->scale.z = 0.0f;
    }
}

/* Shows a muzzle flash on the first frame, stretches the streak for ten frames and flies on until
   it hits something, then shows a flash there. A sound plays only when it hit the stage, not a
   fighter. */
void fx_update_01(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        fx_spawn_with_params(&obj->pos, 1.0f, 1.0f, 1.0f, 1.0f);
        goto inc;
    case 1:
        if (!obj->hit_count) {
            if (!hit_has_any_contact(obj)) {
                goto move;
            }
            snd_play_side_se(obj->slot, 44);
        }
        fx_spawn_with_params(&obj->pos, 1.0f, 1.0f, 1.0f, 1.0f);
    inc:
        obj->state++;
        break;
    move:
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U) {
        }
        if (++obj->timer <= 10) {
            obj->part[1]->scale.z += 0.19999999f;
        }
        math_vec3_accumulate(&obj->pos, &obj->vel);
        math_vec3_accumulate(&obj->vel, &obj->acc);
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
