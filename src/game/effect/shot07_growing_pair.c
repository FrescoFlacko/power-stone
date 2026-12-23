/* @unit 0c0b7150-0c0b7368 -extra=a=400 */
#include "game/globals.h"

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
void fx_update_07(GameObject *o);

void fx_spawn_07(Vec3 *pos, int ang, char side)
{
    GameObject *o;
    ObjPart *part;

    if ((o = obj_create(2, 1, 2, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = side;
        o->flags = 15;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->timer = 0;
        o->count_a = 0;
        o->pos = *pos;
        o->rot = k_fx_spawn_07_rot;
        o->rot.y = ang;
        o->scale = k_fx_spawn_07_scale;
        o->vel.x = math_cos_angle16(0x14000 - ang) * 40.0f;
        o->vel.y = 0.0f;
        o->vel.z = math_sin_angle16(0x14000 - ang) * 40.0f;
        o->hit_a = 1;
        o->hit_b = 10;
        obj_set_record(o, 13);
        o->attach_mtx = 0;
        o->update = fx_update_07;
        part = o->part[0];
        obj_part_set_model(part, g_res_kyoutsuu, 56);
        part->active = 1;
        part->flags = 1;
        part = o->part[1];
        obj_part_set_model(part, g_res_kyoutsuu, 50);
        part->active = 1;
        part->flags = 17;
        part->pos.z = -5.5f;
        part->scale.z = 0.0f;
    }
}

void fx_update_07(GameObject *o)
{
    switch (o->state) {
    case 0:
        fx_spawn_with_params(&o->pos, 1.0f, 1.0f, 1.0f, 1.0f);
        goto inc;
    case 1:
        if (!o->hit_count) {
            if (!hit_has_any_contact(o)) {
                goto move;
            }
            snd_play_side_se(o->slot, 44);
        }
        fx_spawn_with_params(&o->pos, 1.0f, 1.0f, 1.0f, 1.0f);
    inc:
        o->state++;
        break;
    move:
        if (0U) {
        }
        if (++o->timer <= 10) {
            o->part[1]->scale.z += 0.19999999f;
        }
        math_vec3_accumulate(&o->pos, &o->vel);
        math_vec3_accumulate(&o->vel, &o->acc);
        break;
    default:
        obj_destroy(o);
        break;
    }
}
