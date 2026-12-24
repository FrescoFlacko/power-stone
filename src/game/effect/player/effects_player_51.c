/* @unit 0c0c67c4-0c0c6e6c -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct Obj Obj;
struct Obj {
    unsigned char active; /* 0x000 */
    unsigned char visible; /* 0x001 */
    unsigned char cls;
    signed char id; /* 0x003 */
    signed char kind; /* 0x004 */
    unsigned char prio; /* 0x005 */
    short flags; /* 0x006 */
    signed char state; /* 0x008 */
    signed char sub; /* 0x009 */
    signed char step; /* 0x00A */
    signed char fb; /* 0x00B */
    signed char fc;
    signed char fd;
    signed char fe; /* 0x00E */
    signed char ff; /* 0x00F */
    void (*update)(Obj *); /* 0x010 */
    char p14[4];
    Obj *next; /* 0x018 */
    Obj *owner; /* 0x01C */
    Vec3 pos; /* 0x020 */
    Rot3 rot; /* 0x02C */
    Vec3 vel; /* 0x038 */
    Vec3 acc; /* 0x044 */
    Vec3 scale; /* 0x050 */
    float alpha; /* 0x05C */
    Vec3 tint; /* 0x060 */
    char p6c[0xEC - 0x6C];
    short timer; /* 0x0EC */
    short count_a;
    short count_b;
    short count_c;
    char pf4[0x101 - 0xF4];
    signed char hit_a, hit_b, f103, f104, hit_on[3], f108, f109, f10a;
    char p10b[0x118 - 0x10B];
    void *f118; /* 0x118 */
    char p11c[0x270 - 0x11C];
    float f270, f274, f278; /* 0x270 */
    char p27c[0x2A8 - 0x27C];
    signed char f2a8; /* 0x2A8 */
    char p2a9[0x2D4 - 0x2A9];
    float ground; /* 0x2D4 */
    signed char nwalls; /* 0x2D8 */
    signed char f2d9, f2da, f2db;
    signed char nparts; /* 0x2DC */
    char p2dd[0x2E0 - 0x2DD];
    ObjPart *part[10]; /* 0x2E0 */
    float rec; /* 0x308 */
    char p30c[0x71A4 - 0x30C];
    signed char motion_bank; /* 0x71A4 */
    unsigned char motion_id; /* 0x71A5 */
};
#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*SPR_BANK_SIZE))
typedef struct {
    int yaw;
    int pitch;
} FxAngle;
extern FxAngle k_fx_update_34_rot[];

void obj_integrate_motion(Obj *obj)
{
    obj->pos.x += obj->vel.x;
    obj->pos.y += obj->vel.y;
    obj->pos.z += obj->vel.z;
    obj->vel.x += obj->acc.x;
    obj->vel.y += obj->acc.y;
    obj->vel.z += obj->acc.z;
}

/* Effect 34: grows and shrinks between scales 4 and 8 */
void fx34_pulse_scale(Obj *obj)
{
    float *scale_step = &obj->rec;

    obj->scale.x += *scale_step;
    obj->scale.y += *scale_step;
    obj->scale.z += *scale_step;
    if (*scale_step >= 0.0f) {
        if (obj->scale.x >= 8.0f) {
            *scale_step *= -1.0f;
            obj->scale.x = obj->scale.y = obj->scale.z = 8.0f;
        }
    } else {
        if (obj->scale.x <= 4.0f) {
            *scale_step *= -1.0f;
            obj->scale.x = obj->scale.y = obj->scale.z = 4.0f;
        }
    }
}

/* Effect 34: spaces the three tail parts */
void fx34_space_tail_parts(Obj *obj, float length)
{
    int i;

    for (i = 0; i < 3; i++) {
        ObjPart *part = obj->part[i + 1];

        part->pos.z = -(i * (length / 1.5f));
    }
}

/* Effect 34: turns to the opponent by a limited angle */
void fx34_home_on_opponent(Obj *obj, int lim)
{
    Vec3 to_target;
    Obj *target;
    int angle;

    if (--obj->count_c == 0) {
        obj->count_c = obj->count_b;
        target = obj->owner->owner;
        to_target.x = target->pos.x - obj->pos.x;
        to_target.y = target->pos.y - obj->pos.y + 100.0f;
        to_target.z = target->pos.z - obj->pos.z;
        angle = math_atan2_angle16(to_target.x, to_target.z);
        angle -= obj->rot.y;
        angle &= ANGLE_MASK;
        if (angle & ANGLE_SIGN) {
            angle |= ANGLE_SIGN_EXT;
        }
        if (angle > 0) {
            if (angle > lim) {
                obj->rot.y += lim;
            } else {
                obj->rot.y += angle;
            }
        } else {
            if (angle < -lim) {
                obj->rot.y -= lim;
            } else {
                obj->rot.y += angle;
            }
        }
        to_target.x =
            _builtin_sqrtf(math_pow_float(to_target.x, 2.0f) + math_pow_float(to_target.z, 2.0f));
        angle = -math_atan2_angle16(to_target.y, to_target.x);
        angle -= obj->rot.x;
        angle &= ANGLE_MASK;
        if (angle & ANGLE_SIGN) {
            angle |= ANGLE_SIGN_EXT;
        }
        if (angle > 0) {
            if (angle > lim) {
                obj->rot.x += lim;
            } else {
                obj->rot.x += angle;
            }
        } else {
            if (angle < -lim) {
                obj->rot.x -= lim;
            } else {
                obj->rot.x += angle;
            }
        }
    }
}

/* Effect 34: starts flying when the owner leaves the cast motion */
char fx34_try_launch(Obj *obj)
{
    Obj *owner = obj->owner;

    if (owner->motion_bank == 1) {
        if (owner->motion_id == 104) {
            goto fail;
        }
        if (owner->motion_id == 105) {
            goto fail;
        }
        if (owner->motion_id == 112) {
            goto fail;
        }
        if (owner->motion_id == 113) {
            goto fail;
        }
    }
    obj->sub = 4;
    obj->count_a = 10;
    obj->hit_on[0] = obj->hit_on[1] = obj->hit_on[2] = 1;
    obj->vel.x = math_sin_angle16(obj->rot.y) * math_cos_angle16(obj->rot.x) * 30.0f;
    obj->vel.y = -(math_sin_angle16(obj->rot.x) * 30.0f);
    obj->vel.z = math_cos_angle16(obj->rot.y) * math_cos_angle16(obj->rot.x) * 30.0f;
    return 1;
fail:
    return 0;
}

/* Runs Kraken's homing shot: it grows out of his hand for ten frames, follows the opponent slowly
   while he holds it, waits its turn (the low bits of kind), then flies at 30 units a frame with
   stronger homing and finally darkens over 45 frames. Three smaller parts trail behind it. It ends
   at a wall or after 150 frames. */
void fx_update_34(Obj *obj)
{
    int i;
    float *scale_step = &obj->rec;

    switch (obj->state) {
    case 0:
        *scale_step = 0.19999999f;
        for (i = 0; i < 3; i++) {
            ObjPart *part = obj->part[i + 1];

            part->color.r = k_fx_update_34_color[i][1];
            part->color.g = k_fx_update_34_color[i][1];
            part->color.b = k_fx_update_34_color[i][1];
        }
        obj->rot.x = -k_fx_update_34_rot[obj->kind].pitch;
        obj->rot.y += k_fx_update_34_rot[obj->kind].yaw;
        obj->vel.x = math_sin_angle16(obj->rot.y) * math_cos_angle16(obj->rot.x) * 10.0f;
        obj->vel.y = -(math_sin_angle16(obj->rot.x) * 10.0f);
        obj->vel.z = math_cos_angle16(obj->rot.y) * math_cos_angle16(obj->rot.x) * 10.0f;
        obj->acc.x = obj->acc.y = obj->acc.z = 0.0f;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->tint.x = obj->tint.y = obj->tint.z = 1.0f;
        obj->timer = 150;
        obj->count_a = 10;
        obj->state++;
    case 1:
        switch (obj->sub) {
        case 0:
            if (fx34_try_launch(obj)) {
                break;
            }
            obj_integrate_motion(obj);
            obj->scale.x += 0.7f;
            obj->scale.y += 0.7f;
            obj->scale.z += 0.7f;
            fx34_space_tail_parts(obj, 10.0f);
            if (--obj->count_a == 0) {
                obj->scale.x = obj->scale.y = obj->scale.z = 8.0f;
                obj->sub++;
                obj->count_b = 4;
                obj->count_c = 1;
            }
            break;
        case 1:
            if (fx34_try_launch(obj)) {
                break;
            }
            fx34_home_on_opponent(obj, 512);
            fx34_pulse_scale(obj);
            if (obj->owner->count_c == 0) {
                obj->count_a = (obj->kind & 15) * 10;
                obj->sub++;
                obj->count_b = 4;
                obj->count_c = 1;
            }
            break;
        case 2:
            if (fx34_try_launch(obj)) {
                break;
            }
            fx34_home_on_opponent(obj, 512);
            fx34_pulse_scale(obj);
            if (obj->count_a == 0) {
                obj->hit_a = 3;
                obj->hit_b = 3;
                obj_set_record_char((GameObject *)obj, (obj->kind >> 4) + 118);
                obj->count_a = 15;
                obj->count_b = 3;
                obj->count_c = 1;
                obj->sub++;
            } else {
                obj->count_a--;
            }
            break;
        case 3:
            if (fx34_try_launch(obj)) {
                break;
            }
            obj->vel.x = math_sin_angle16(obj->rot.y) * math_cos_angle16(obj->rot.x) * 30.0f;
            obj->vel.y = -(math_sin_angle16(obj->rot.x) * 30.0f);
            obj->vel.z = math_cos_angle16(obj->rot.y) * math_cos_angle16(obj->rot.x) * 30.0f;
            obj_integrate_motion(obj);
            fx34_home_on_opponent(obj, 2048);
            fx34_pulse_scale(obj);
            fx34_space_tail_parts(obj, 30.0f);
            if (obj->count_a == 0) {
                obj->count_a = 45;
                obj->vel.x = math_sin_angle16(obj->rot.y) * math_cos_angle16(obj->rot.x) * 30.0f;
                obj->vel.y = -(math_sin_angle16(obj->rot.x) * 30.0f);
                obj->vel.z = math_cos_angle16(obj->rot.y) * math_cos_angle16(obj->rot.x) * 30.0f;
                obj->sub++;
            } else {
                obj->count_a--;
            }
            break;
        case 4:
            obj_integrate_motion(obj);
            fx34_pulse_scale(obj);
            obj->tint.x += -0.02222222f;
            obj->tint.y += -0.02222222f;
            obj->tint.z += -0.02222222f;
            fx34_space_tail_parts(obj, 30.0f);
            if (--obj->count_a == 0) {
                obj->state++;
            }
            break;
        }
        for (i = 0; i < 3; i++) {
            ObjPart *part = obj->part[i + 1];

            part->scale.x = k_fx_update_34_color[i][0] * obj->scale.x;
            part->scale.y = k_fx_update_34_color[i][0] * obj->scale.y;
            part->scale.z = k_fx_update_34_color[i][0] * obj->scale.z;
            part->rot.z += 1024;
            part->rot.z &= ANGLE_MASK;
        }
        if (--obj->timer == 0 || obj->nwalls) {
            obj->state = 2;
        }
        break;
    case 2:
        obj->state++;
    case 3:
        obj_destroy((GameObject *)obj);
        break;
    }
}
