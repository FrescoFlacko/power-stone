/* @unit 0c09d544-0c09d89c -extra=a=400 */
/* Step test for walking and running, and the bounce off a wall. */

#include "game/globals.h"
#include "../include/ps1_constants.h"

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

/* Tests for a step in the direction of the movement. Looks at all touched stage volumes and solid objects on that
   side and takes the highest one; `out` is its height. Returns 0 for none, 1 when it is higher than `thresh` or
   the object is disabled, 2 when it can be climbed. */
int hit_probe_step_max(Fighter *fighter, float thresh, float *out)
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
    if (!fighter->vel.x) {
        fighter->vel.x = 0.00001f;
    }
    angle = math_atan_angle16(-fighter->vel.z / fighter->vel.x);
    if (fighter->vel.x < 0.0f) {
        angle += ANGLE_180;
    }
    angle = (unsigned short)(angle + ANGLE_90);
    sector = (unsigned short)(angle + ANGLE_45) / ANGLE_90 + 4;
    target = hit_build_part_shape(fighter, &buf);
    ref_h = buf.pos.y - buf.size.y;
    {
        HitShape *own_shape;
        for (i = 0, own_shape = &buf; i < fighter->nwalls; i++) {
            if (0U) /* no effect: steers SHC's registers */
                return sector;
            res = hit_dispatch_shape_pair(target, fighter->wall_shape[i], own_shape,
                                          ((int *)fighter->wall_vol)[i]);
            if (res == sector || res == 8) {
                dist = hit_get_volume_top(fighter->wall_shape[i], ((int *)fighter->wall_vol)[i]) -
                       ref_h;
                if (dist > best) {
                    best = dist;
                }
            }
        }
    }
    {
        HitShape *own_shape;
        for (i = 0, own_shape = &buf; i < fighter->ncontacts; i++) {
            if (((signed char)fighter->contacts[i]->cls) == OBJ_CLASS_STAGE &&
                fighter->contacts[i]->special_flag != PUSH_OFF) {
                if (obj_can_interact((GameObject *)fighter->contacts[i], INTERACT_ENABLED,
                                     fighter->slot) == 0) {
                    if (0U) { /* no effect: steers SHC's registers */
                        i = (int)fighter;
                    }
                    return 1;
                }
                if (hit_test_part_vs_slot(target, fighter->contact_shape[i], own_shape,
                                          ((int *)fighter->contact_vol)[i],
                                          fighter->contacts[i]) == sector) {
                    dist = hit_get_body_top_or_bottom(fighter->contacts[i], 0) - ref_h;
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

/* Returns the height of a step that can be walked up */
int hit_calc_step_up_height(Fighter *fighter, float thresh, float *out)
{
    HitShape buf;
    HitShape *shape = &buf;
    float best;
    float ref_h;
    float dist;
    int i;

    best = 0.0f;
    hit_build_part_shape(fighter, shape);
    ref_h = shape->pos.y - shape->size.y;
    for (i = 0; i < fighter->nwalls; i++) {
        dist = hit_get_volume_top(fighter->wall_shape[i], ((int *)fighter->wall_vol)[i]) - ref_h;
        if (dist > best) {
            best = dist;
        }
    }
    for (i = 0; i < fighter->ncontacts; i++) {
        if (0U) /* no effect: steers SHC's registers */
            best = dist;
        if (((signed char)fighter->contacts[i]->cls) == OBJ_CLASS_STAGE &&
            fighter->contacts[i]->special_flag != PUSH_OFF) {
            if (obj_can_interact((GameObject *)fighter->contacts[i], INTERACT_ENABLED,
                                 fighter->slot) == 0) {
                return 1;
            }
            dist = hit_get_body_top_or_bottom(fighter->contacts[i], 0) - ref_h;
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

/* Returns the angle between the movement and its reflection at a wall */
int pl_calc_wall_bounce_angle(Fighter *fighter, signed char dir)
{
    Vec3 delta;
    Vec3 reflected;

    reflected.x = delta.x = fighter->pos_delta.x;
    reflected.z = delta.z = fighter->pos_delta.z;
    switch (dir) {
    case 5:
    case 7:
        reflected.z = -reflected.z;
        break;
    case 4:
    case 6:
        reflected.x = -reflected.x;
        break;
    }
    return (int)(math_vec2_cos_between(delta.x, delta.z, reflected.x, reflected.z) * ANGLE_TURN /
                 DEGREES_TURN);
}
