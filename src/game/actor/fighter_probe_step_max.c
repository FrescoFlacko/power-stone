/* @unit 0c09d544-0c09d89c -extra=a=400 */

#include "game/globals.h"

typedef struct {
    Vec3 pos;
    Vec3 size;
} HitShape;

extern int math_atan_angle16(float a);
extern int hit_build_part_shape(Fighter *o, HitShape *buf);
extern signed char hit_dispatch_shape_pair(int a, signed char b, HitShape *buf, int c);
extern float hit_get_volume_top(signed char a, int b);
extern int obj_can_interact(GameObject *, int, int);
extern signed char hit_test_part_vs_slot(int a, signed char b, HitShape *buf, int c, Fighter *d);
extern float hit_get_body_top_or_bottom(Fighter *o, int b);
extern float math_vec2_cos_between(float ax, float az, float bx, float bz);

int hit_probe_step_max(Fighter *o, float thresh, float *out)
{
    HitShape buf;
    float best;
    float ref_h;
    float dist;
    int angle;
    signed char sector;
    int target;
    int i;
    signed char res;

    best = 0.0f;
    if (!o->vel.x) {
        o->vel.x = 0.00001f;
    }
    angle = math_atan_angle16(-o->vel.z / o->vel.x);
    if (o->vel.x < 0.0f) {
        angle += 0x8000;
    }
    angle = (unsigned short)(angle + 0x4000);
    sector = (unsigned short)(angle + 0x2000) / 0x4000 + 4;
    target = hit_build_part_shape(o, &buf);
    ref_h = buf.pos.y - buf.size.y;
    {
        HitShape *q1;
        for (i = 0, q1 = &buf; i < o->nwalls; i++) {
            if (0U)
                return sector;
            res = hit_dispatch_shape_pair(target, o->wall_shape[i], q1, ((int *)o->wall_vol)[i]);
            if (res == sector || res == 8) {
                dist = hit_get_volume_top(o->wall_shape[i], ((int *)o->wall_vol)[i]) - ref_h;
                if (dist > best) {
                    best = dist;
                }
            }
        }
    }
    {
        HitShape *q2;
        for (i = 0, q2 = &buf; i < o->ncontacts; i++) {
            if (((signed char)o->contacts[i]->cls) == 2 && o->contacts[i]->special_flag != 2) {
                if (obj_can_interact((GameObject *)o->contacts[i], 0, o->slot) == 0) {
                    if (0U) {
                        i = (int)o;
                    }
                    return 1;
                }
                if (hit_test_part_vs_slot(target, o->contact_shape[i], q2,
                                          ((int *)o->contact_vol)[i], o->contacts[i]) == sector) {
                    dist = hit_get_body_top_or_bottom(o->contacts[i], 0) - ref_h;
                    if (dist > best) {
                        best = dist;
                    }
                }
            }
        }
    }
    *out = best;
    if (best) {
        if (best > thresh) {
            return 1;
        }
        return 2;
    }
    return 0;
}

int hit_calc_step_up_height(Fighter *o, float thresh, float *out)
{
    HitShape buf;
    HitShape *q = &buf;
    float best;
    float ref_h;
    float dist;
    int i;

    best = 0.0f;
    hit_build_part_shape(o, q);
    ref_h = q->pos.y - q->size.y;
    for (i = 0; i < o->nwalls; i++) {
        dist = hit_get_volume_top(o->wall_shape[i], ((int *)o->wall_vol)[i]) - ref_h;
        if (dist > best) {
            best = dist;
        }
    }
    for (i = 0; i < o->ncontacts; i++) {
        if (0U)
            best = dist;
        if (((signed char)o->contacts[i]->cls) == 2 && o->contacts[i]->special_flag != 2) {
            if (obj_can_interact((GameObject *)o->contacts[i], 0, o->slot) == 0) {
                return 1;
            }
            dist = hit_get_body_top_or_bottom(o->contacts[i], 0) - ref_h;
            if (dist > best) {
                best = dist;
            }
        }
    }
    *out = best;
    if (best) {
        if (best > thresh) {
            return 1;
        }
        return 2;
    }
    return 0;
}

int pl_calc_wall_bounce_angle(Fighter *o, signed char dir)
{
    Vec3 v1;
    Vec3 v2;

    v2.x = v1.x = o->pos_delta.x;
    v2.z = v1.z = o->pos_delta.z;
    switch (dir) {
    case 5:
    case 7:
        v2.z = -v2.z;
        break;
    case 4:
    case 6:
        v2.x = -v2.x;
        break;
    }
    return (int)(math_vec2_cos_between(v1.x, v1.z, v2.x, v2.z) * 65536.0f / 360.0f);
}
