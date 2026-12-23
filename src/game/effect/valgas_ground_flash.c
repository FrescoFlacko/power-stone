/* @unit 0c03e354-0c03e918 -extra=a=400 */

#define OWN_g_spr_bank_player_fx
#define OWN_math_cos_angle16
#define OWN_math_sin_angle16
#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    unsigned char active;
    unsigned char f1;
    short flags;
    Vec3 pos;
    Rot3 rot;
    Vec3 scale;
    unsigned char f28[4];
} ObjPartView;

typedef struct Obj Obj;
struct Obj {
    unsigned char f0, f1, f2;
    signed char id;
    signed char kind;
    unsigned char f5;
    short f6;
    signed char f8;
    signed char f9;
    signed char fa;
    signed char fb;
    char p0c[4];
    void (*update)(Obj *);
    char p14[0x1C - 0x14];
    Obj *link;
    Vec3 pos;
    Rot3 rot;
    Vec3 vel;
    Vec3 acc;
    Vec3 scale;
    float alpha;
    char p60[0xEC - 0x60];
    short fec;
    short fee;
    char pf0[0x118 - 0xF0];
    int f118;
    char p11c[0x2E0 - 0x11C];
    ObjPartView *part[4];
    char p2f0[0x71BA - 0x2F0];
    signed char f71ba;
};

extern void obj_part_set_model(ObjPart *, void *, int);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern ResModel g_spr_bank_player_fx[2];


void fx_tick_valgas_ground_flash(Obj *o);

void fx_spawn_valgas_ground_flash(Obj *owner, unsigned char kind)
{
    Obj *o;
    ObjPartView *p;

    if ((o = (Obj *)obj_create(5, 1, 2, 0)) != 0) {
        o->f0 = 1;
        o->id = owner->id;
        o->f1 = 1;
        o->f6 = 15;
        o->f5 = 25;
        o->update = fx_tick_valgas_ground_flash;
        o->scale = k_valgas_ground_flash_scale_one;
        o->rot = owner->rot;
        o->pos = owner->pos;
        o->f118 = 0;
        o->link = owner;
        o->fee = kind;

        p = o->part[0];
        p->active = 0;
        obj_part_set_model((ObjPart *)p, &g_spr_bank_player_fx[owner->id], 20);
        p->flags = 31;
        p->scale = k_valgas_ground_flash_scale_zero;
        p->f28[0] = k_valgas_ground_flash_models_a[kind];

        p = o->part[1];
        p->active = 0;
        obj_part_set_model((ObjPart *)p, &g_spr_bank_player_fx[owner->id], 26);
        p->flags = 31;
        p->scale = k_valgas_ground_flash_scale_zero;
        p->f28[0] = k_valgas_ground_flash_models_b[kind];
    }
}

void fx_tick_valgas_ground_flash(Obj *o)
{
    ObjPartView *p;

    if (o->link->f71ba != 11) {
        o->f8 = 1;
    }

    switch (o->f8) {
    case 0:
        o->rot = o->link->rot;
        o->rot.x += k_valgas_ground_flash_rot[o->fee];
        o->pos = o->link->pos;
        o->pos.x += math_sin_angle16(o->rot.y) * k_valgas_ground_flash_pos[o->fee].z +
                    math_cos_angle16(o->rot.y) * k_valgas_ground_flash_pos[o->fee].x;
        o->pos.z += math_cos_angle16(o->rot.y) * k_valgas_ground_flash_pos[o->fee].z -
                    math_sin_angle16(o->rot.y) * k_valgas_ground_flash_pos[o->fee].x;
        o->pos.y += k_valgas_ground_flash_pos[o->fee].y;

        p = o->part[0];
        p->rot.z = ((unsigned int)(math_rand_float() * 255.0f) % 32) << 11;
        if (o->fa <= 2 && o->link->fee != 0) {
            o->fa = 3;
        }
        switch (o->fa) {
        case 0:
            if (--p->f28[0] <= 0.0f) {
                o->fa++;
                p->active = 1;
            }
            break;
        case 1:
            p->scale.y += k_valgas_ground_flash_scale_c[o->fee];
            p->scale.z += k_valgas_ground_flash_scale_c[o->fee];
            if ((p->scale.x += k_valgas_ground_flash_scale_c[o->fee]) >= k_valgas_ground_flash_scale_a[o->fee]) {
                o->fa++;
            }
            break;
        case 2:
            p->scale.y -= k_valgas_ground_flash_scale_c[o->fee];
            p->scale.z -= k_valgas_ground_flash_scale_c[o->fee];
            if ((p->scale.x -= k_valgas_ground_flash_scale_c[o->fee]) <= k_valgas_ground_flash_scale_b[o->fee]) {
                o->fa--;
            }
            break;
        case 3:
            p->scale.y -= k_valgas_ground_flash_scale_c[o->fee];
            p->scale.z -= k_valgas_ground_flash_scale_c[o->fee];
            if ((p->scale.x -= k_valgas_ground_flash_scale_c[o->fee]) <= 0.0f) {
                o->fa++;
                p->active = 0;
            }
            break;
        default:
            break;
        }

        if (o->fee >= 3) {
            p = o->part[1];
            p->rot.z = ((unsigned int)(math_rand_float() * 255.0f) % 32) << 11;
            if (o->fb <= 2 && o->link->fee != 0) {
                o->fb = 3;
            }
            switch (o->fb) {
            case 0:
                if (--p->f28[0] <= 0.0f) {
                    o->fb++;
                    p->active = 1;
                }
                break;
            case 1:
                p->scale.y += k_valgas_ground_flash_scale_c[o->fee];
                p->scale.z += k_valgas_ground_flash_scale_c[o->fee];
                if ((p->scale.x += k_valgas_ground_flash_scale_c[o->fee]) >= k_valgas_ground_flash_scale_a[o->fee]) {
                    o->fb++;
                }
                break;
            case 2:
                p->scale.y -= k_valgas_ground_flash_scale_c[o->fee];
                p->scale.z -= k_valgas_ground_flash_scale_c[o->fee];
                if ((p->scale.x -= k_valgas_ground_flash_scale_c[o->fee]) <= k_valgas_ground_flash_scale_b[o->fee]) {
                    o->fb--;
                }
                break;
            case 3:
                p->scale.y -= k_valgas_ground_flash_scale_c[o->fee];
                p->scale.z -= k_valgas_ground_flash_scale_c[o->fee];
                if ((p->scale.x -= k_valgas_ground_flash_scale_c[o->fee]) <= 0.0f) {
                    o->fb++;
                    p->active = 0;
                }
                break;
            }
        }
        break;

    case 1:
        obj_destroy((GameObject *)o);
        break;
    }
}
