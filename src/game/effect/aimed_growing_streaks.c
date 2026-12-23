/* @unit 0c04512c-0c0454b4 -extra=a=400 */

#define OWN_g_res_kyoutsuu
#include "game/globals.h"

extern char g_res_kyoutsuu;

extern void math_vec3_sub(Vec3 *out, Vec3 *a, Vec3 *b);
extern float math_vec3_length(Vec3 *v);
extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_part_change_model(ObjPart *p, void *res, signed char id);
extern float math_rand_float(void);

void fx_tick_aimed_growing_streaks(GameObject *o);

void fx_spawn_aimed_growing_streaks(Vec3 *pos, Rot3 *rot, signed char kind)
{
    Vec3 d;
    GameObject *o;
    ObjPart *p;
    signed char nparts;
    signed char i;

    math_vec3_sub(&d, &g_cam_records[0].eye[1], pos);
    if (math_vec3_length(&d) <= 300.0f) {
        return;
    }
    if (!kind) {
        nparts = 1;
    } else {
        nparts = 3;
    }
    if ((o = obj_create(5, 1, nparts, 0)) == 0) {
        return;
    }
    o->active = 1;
    o->visible = 1;
    o->slot = 2;
    o->flags = 31;
    o->prio = 1;
    o->update = fx_tick_aimed_growing_streaks;
    o->attach_mtx = 0;
    o->rot = *rot;
    o->pos = *pos;
    o->scale = k_aimed_growing_streaks_scale_one;
    p = o->part[0];
    obj_part_set_model(p, &g_res_kyoutsuu, 105);
    p->active = 1;
    p->flags = 536;
    p->rot.z = ((unsigned int)(math_rand_float() * 255.0f) % 32) << 11;
    p->scale.z = (float)((unsigned int)(math_rand_float() * 255.0f) % 6 + 5) / 10.0f;
    (*(Vec3 *)&p->color.r) = k_aimed_growing_streaks_scale_one;
    if ((o->step2 = kind) != 0) {
        o->scale.x = o->scale.y = o->scale.z = 1.199999928f;
        for (i = 1; i < 3; i++) {
            p = o->part[i];
            obj_part_set_model(p, &g_res_kyoutsuu, 122);
            p->active = 1;
            p->flags = 540;
            p->rot.y = i * 0x8000;
            p->rot.z = ((unsigned int)(math_rand_float() * 255.0f) % 32) << 11;
            p->scale = k_aimed_growing_streaks_scale_zero;
            (*(Vec3 *)&p->color.r) = k_aimed_growing_streaks_scale_one;
        }
    }
}

void fx_tick_aimed_growing_streaks(GameObject *o)
{
    ObjPart *p;
    signed char i;
    signed char id;

    if (o->step2) {
        id = g_frame_counter & 1;
        for (i = 1; i < 3; i++) {
            p = o->part[i];
            p->scale.x += 0.3999999762f;
            p->scale.y += 0.3999999762f;
            p->scale.z += 0.3999999762f;
            obj_part_change_model(p, &g_res_kyoutsuu, id + 122);
            switch (o->state) {
            case 2:
                p->color.r -= 0.09999999404f;
                p->color.g -= 0.09999999404f;
                p->color.b -= 0.09999999404f;
                break;
            }
        }
    }
    p = o->part[0];
    p->scale.x += 0.01999999955f;
    p->scale.y += 0.01999999955f;
    p->scale.z += 0.01999999955f;
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 8;
    case 1:
        if (--o->timer == 0) {
            o->state++;
        }
        break;
    case 2:
        p->color.r -= 0.09999999404f;
        p->color.g -= 0.09999999404f;
        p->color.b -= 0.09999999404f;
        if (p->color.r <= 0.0f) {
            o->state++;
        }
        break;
    case 3:
        obj_destroy(o);
        break;
    }
}
