/* @unit 0c0c67c4-0c0c6e6c -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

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
    short fee;
    short ff0;
    short ff2;
    char pf4[0x101 - 0xF4];
    signed char f101, f102, f103, f104, f105[3], f108, f109, f10a;
    char p10b[0x118 - 0x10B];
    void *f118; /* 0x118 */
    char p11c[0x270 - 0x11C];
    float f270, f274, f278; /* 0x270 */
    char p27c[0x2A8 - 0x27C];
    signed char f2a8; /* 0x2A8 */
    char p2a9[0x2D4 - 0x2A9];
    float ground; /* 0x2D4 */
    signed char f2d8; /* 0x2D8 */
    signed char f2d9, f2da, f2db;
    signed char nparts; /* 0x2DC */
    char p2dd[0x2E0 - 0x2DD];
    ObjPart *part[10]; /* 0x2E0 */
    float f308; /* 0x308 */
    char p30c[0x71A4 - 0x30C];
    signed char f71a4; /* 0x71A4 */
    unsigned char f71a5; /* 0x71A5 */
};
#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*24))
typedef struct {
    int yaw;
    int pitch;
} FxAngle;
extern FxAngle k_fx_update_34_rot[];

void obj_integrate_motion(Obj *o)
{
    o->pos.x += o->vel.x;
    o->pos.y += o->vel.y;
    o->pos.z += o->vel.z;
    o->vel.x += o->acc.x;
    o->vel.y += o->acc.y;
    o->vel.z += o->acc.z;
}

void fx34_pulse_scale(Obj *o)
{
    float *d = &o->f308;

    o->scale.x += *d;
    o->scale.y += *d;
    o->scale.z += *d;
    if (*d >= 0.0f) {
        if (o->scale.x >= 8.0f) {
            *d *= -1.0f;
            o->scale.x = o->scale.y = o->scale.z = 8.0f;
        }
    } else {
        if (o->scale.x <= 4.0f) {
            *d *= -1.0f;
            o->scale.x = o->scale.y = o->scale.z = 4.0f;
        }
    }
}

void fx34_space_tail_parts(Obj *o, float f)
{
    int i;

    for (i = 0; i < 3; i++) {
        ObjPart *q = o->part[i + 1];

        q->pos.z = -(i * (f / 1.5f));
    }
}

void fx34_home_on_opponent(Obj *o, int lim)
{
    Vec3 v;
    Obj *t;
    int a;

    if (--o->ff2 == 0) {
        o->ff2 = o->ff0;
        t = o->owner->owner;
        v.x = t->pos.x - o->pos.x;
        v.y = t->pos.y - o->pos.y + 100.0f;
        v.z = t->pos.z - o->pos.z;
        a = math_atan2_angle16(v.x, v.z);
        a -= o->rot.y;
        a &= 0xFFFF;
        if (a & 0x8000) {
            a |= 0xFFFF0000;
        }
        if (a > 0) {
            if (a > lim) {
                o->rot.y += lim;
            } else {
                o->rot.y += a;
            }
        } else {
            if (a < -lim) {
                o->rot.y -= lim;
            } else {
                o->rot.y += a;
            }
        }
        v.x = _builtin_sqrtf(math_pow_float(v.x, 2.0f) + math_pow_float(v.z, 2.0f));
        a = -math_atan2_angle16(v.y, v.x);
        a -= o->rot.x;
        a &= 0xFFFF;
        if (a & 0x8000) {
            a |= 0xFFFF0000;
        }
        if (a > 0) {
            if (a > lim) {
                o->rot.x += lim;
            } else {
                o->rot.x += a;
            }
        } else {
            if (a < -lim) {
                o->rot.x -= lim;
            } else {
                o->rot.x += a;
            }
        }
    }
}

char fx34_try_launch(Obj *o)
{
    Obj *p = o->owner;

    if (p->f71a4 == 1) {
        if (p->f71a5 == 104) {
            goto fail;
        }
        if (p->f71a5 == 105) {
            goto fail;
        }
        if (p->f71a5 == 112) {
            goto fail;
        }
        if (p->f71a5 == 113) {
            goto fail;
        }
    }
    o->sub = 4;
    o->fee = 10;
    o->f105[0] = o->f105[1] = o->f105[2] = 1;
    o->vel.x = math_sin_angle16(o->rot.y) * math_cos_angle16(o->rot.x) * 30.0f;
    o->vel.y = -(math_sin_angle16(o->rot.x) * 30.0f);
    o->vel.z = math_cos_angle16(o->rot.y) * math_cos_angle16(o->rot.x) * 30.0f;
    return 1;
fail:
    return 0;
}

void fx_update_34(Obj *o)
{
    int i;
    float *d = &o->f308;

    switch (o->state) {
    case 0:
        *d = 0.19999999f;
        for (i = 0; i < 3; i++) {
            ObjPart *p = o->part[i + 1];

            p->color.r = k_fx_update_34_color[i][1];
            p->color.g = k_fx_update_34_color[i][1];
            p->color.b = k_fx_update_34_color[i][1];
        }
        o->rot.x = -k_fx_update_34_rot[o->kind].pitch;
        o->rot.y += k_fx_update_34_rot[o->kind].yaw;
        o->vel.x = math_sin_angle16(o->rot.y) * math_cos_angle16(o->rot.x) * 10.0f;
        o->vel.y = -(math_sin_angle16(o->rot.x) * 10.0f);
        o->vel.z = math_cos_angle16(o->rot.y) * math_cos_angle16(o->rot.x) * 10.0f;
        o->acc.x = o->acc.y = o->acc.z = 0.0f;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->tint.x = o->tint.y = o->tint.z = 1.0f;
        o->timer = 150;
        o->fee = 10;
        o->state++;
    case 1:
        switch (o->sub) {
        case 0:
            if (fx34_try_launch(o)) {
                break;
            }
            obj_integrate_motion(o);
            o->scale.x += 0.7f;
            o->scale.y += 0.7f;
            o->scale.z += 0.7f;
            fx34_space_tail_parts(o, 10.0f);
            if (--o->fee == 0) {
                o->scale.x = o->scale.y = o->scale.z = 8.0f;
                o->sub++;
                o->ff0 = 4;
                o->ff2 = 1;
            }
            break;
        case 1:
            if (fx34_try_launch(o)) {
                break;
            }
            fx34_home_on_opponent(o, 512);
            fx34_pulse_scale(o);
            if (o->owner->ff2 == 0) {
                o->fee = (o->kind & 15) * 10;
                o->sub++;
                o->ff0 = 4;
                o->ff2 = 1;
            }
            break;
        case 2:
            if (fx34_try_launch(o)) {
                break;
            }
            fx34_home_on_opponent(o, 512);
            fx34_pulse_scale(o);
            if (o->fee == 0) {
                o->f101 = 3;
                o->f102 = 3;
                obj_set_record_char((GameObject *)o, (o->kind >> 4) + 118);
                o->fee = 15;
                o->ff0 = 3;
                o->ff2 = 1;
                o->sub++;
            } else {
                o->fee--;
            }
            break;
        case 3:
            if (fx34_try_launch(o)) {
                break;
            }
            o->vel.x = math_sin_angle16(o->rot.y) * math_cos_angle16(o->rot.x) * 30.0f;
            o->vel.y = -(math_sin_angle16(o->rot.x) * 30.0f);
            o->vel.z = math_cos_angle16(o->rot.y) * math_cos_angle16(o->rot.x) * 30.0f;
            obj_integrate_motion(o);
            fx34_home_on_opponent(o, 2048);
            fx34_pulse_scale(o);
            fx34_space_tail_parts(o, 30.0f);
            if (o->fee == 0) {
                o->fee = 45;
                o->vel.x = math_sin_angle16(o->rot.y) * math_cos_angle16(o->rot.x) * 30.0f;
                o->vel.y = -(math_sin_angle16(o->rot.x) * 30.0f);
                o->vel.z = math_cos_angle16(o->rot.y) * math_cos_angle16(o->rot.x) * 30.0f;
                o->sub++;
            } else {
                o->fee--;
            }
            break;
        case 4:
            obj_integrate_motion(o);
            fx34_pulse_scale(o);
            o->tint.x += -0.02222222f;
            o->tint.y += -0.02222222f;
            o->tint.z += -0.02222222f;
            fx34_space_tail_parts(o, 30.0f);
            if (--o->fee == 0) {
                o->state++;
            }
            break;
        }
        for (i = 0; i < 3; i++) {
            ObjPart *p = o->part[i + 1];

            p->scale.x = k_fx_update_34_color[i][0] * o->scale.x;
            p->scale.y = k_fx_update_34_color[i][0] * o->scale.y;
            p->scale.z = k_fx_update_34_color[i][0] * o->scale.z;
            p->rot.z += 1024;
            p->rot.z &= 0xFFFF;
        }
        if (--o->timer == 0 || o->f2d8) {
            o->state = 2;
        }
        break;
    case 2:
        o->state++;
    case 3:
        obj_destroy((GameObject *)o);
        break;
    }
}
