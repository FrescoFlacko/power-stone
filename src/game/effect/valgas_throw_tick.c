/* @unit 0c0c8460-0c0c8acc -macsave=1 -extra=a=400 */
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
typedef struct {
    float min; /* 0x34 */
    float max; /* 0x38 */
    signed char grow; /* 0x3C */
    signed char color; /* 0x3D */
    signed char timer; /* 0x3E */
} PulseWork;
typedef struct {
    signed char frame;
    signed char timer;
} AnimWork;
extern ResModel g_spr_bank_player_fx[2];
extern float math_rand_float(void);
extern void obj_part_change_model(ObjPart *, void *, int);
extern int game_should_end_effects(void);
extern void obj_set_record_char(GameObject *o, int id);
extern float math_sin_angle16(int a);
extern float math_cos_angle16(int a);
#define RAND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))

void fx_thrown_object_emit_sprite(GameObject *o)
{
    ObjPart *p;

    if (--o->count_c == 0) {
        p = o->part[o->count_b];
        if (p->active) {
            o->count_c = 1;
        } else {
            o->count_c = RAND(4) + 1;
            o->count_b = (o->count_b + 1) % 3;
            p->active = 1;
            obj_part_change_model(p, &g_spr_bank_player_fx[o->slot], 28);
            p->rot.z = (float)(RAND(32) << 11) * 65536.0f / 360.0f;
            ((AnimWork *)(Vec3 *)&p->rvel)->frame = 0;
            ((AnimWork *)(Vec3 *)&p->rvel)->timer = 2;
        }
    }
}

char fx_thrown_object_pulse_parts(GameObject *o)
{
    int i;
    ObjPart *p;
    PulseWork *w;
    AnimWork *a;
    char n;

    for (i = 4; i < 6; i++) {
        p = o->part[i];
        w = (PulseWork *)&(*(Vec3 *)&p->rvel);
        if (i == 4) {
            p->rot.z += 0x71C;
        } else {
            p->rot.z -= 0x71C;
        }
        if (--w->timer == 0) {
            w->timer = 1;
            w->color = (w->color + 1) % 4;
            *(Vec3 *)&p->color.r = k_fx_thrown_object_pulse_parts_color[(unsigned int)(math_rand_float() * 255.0f) % 4];
        }
        if (w->grow != 0) {
            p->scale.x += 0.39999998f;
            if ((p->scale.y += 0.39999998f) >= w->max) {
                p->scale.x = w->max;
                p->scale.y = w->max;
                w->grow ^= 1;
                if ((w->max += 0.79999995f) >= 3.0f) {
                    w->max = 3.0f;
                }
            }
        } else {
            p->scale.x -= 0.39999998f;
            if ((p->scale.y -= 0.39999998f) <= w->min) {
                p->scale.x = w->min;
                p->scale.y = w->min;
                w->grow ^= 1;
                if ((w->min += 0.79999995f) >= 2.6f) {
                    w->max = 2.6f;
                }
            }
        }
        p->scale.x /= 1.5f;
        p->scale.y /= 1.5f;
        p->scale.z /= 1.5f;
    }
    n = 0;
    for (i = 0; i < 3; i++) {
        if (o->part[i]->active != 0) {
            n++;
            p = o->part[i];
            a = (AnimWork *)&(*(Vec3 *)&p->rvel);
            if (--a->timer == 0) {
                if (++a->frame >= 4) {
                    p->active = 0;
                } else {
                    a->timer = 2;
                    obj_part_change_model(p, &g_spr_bank_player_fx[o->slot], a->frame + 28);
                }
            }
        }
    }
    return n;
}

void fx_thrown_object_update(GameObject *o)
{
    Vec3 pos;
    int ang;
    float rad;
    ObjPart *p;

    if (game_should_end_effects()) {
        o->state = 5;
    }
    switch (o->state) {
    case 0:
        o->state++;
        o->hit_a = 3;
        o->hit_b = 0;
        obj_set_record_char(o, 122);
        pos = o->pos;
        pos.x += math_sin_angle16(o->rot.y) * 500.0f;
        pos.z += math_cos_angle16(o->rot.y) * 500.0f;
        pos.y += RAND(30) * 10.0f;
        if (o->count_a) {
            pos.y -= 150.0f;
        }
        ang = (float)RAND(32) * 134217728.0f / 360.0f;
        rad = -500.0f + ((float)RAND(10) + 1.0f) * 100.0f;
        pos.x += math_sin_angle16(ang) * rad;
        pos.z += math_cos_angle16(ang) * rad;
        o->pos = pos;
        o->timer = 10;
        o->count_b = 0;
        o->count_c = 1;
        break;
    case 1:
        fx_thrown_object_emit_sprite(o);
        fx_thrown_object_pulse_parts(o);
        if (--o->timer == 0) {
            o->state++;
        }
        break;
    case 2:
        if (fx_thrown_object_pulse_parts(o) == 0) {
            o->state++;
            o->part[3]->active = 1;
            o->timer = 2;
            o->count_c = 0;
            o->part[4]->active = 0;
            o->part[5]->active = 0;
        }
        break;
    case 3:
        if (--o->timer == 0) {
            o->timer = 2;
            if (++o->count_c == 5) {
                o->state++;
            }
            p = o->part[3];
            obj_part_change_model(p, &g_spr_bank_player_fx[o->slot], (char)o->count_c + 12);
        }
        break;
    case 4: {
        p = o->part[3];
        p->color.r -= 0.16666666f;
        p->color.g -= 0.16666666f;
        if ((p->color.b -= 0.16666666f) <= 0.0f) {
            o->state++;
        }
    } break;
    case 5:
        obj_destroy(o);
        break;
    }
}
