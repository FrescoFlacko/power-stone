/* @unit 0c03e354-0c03e918 -extra=a=400 */

#define OWN_g_spr_bank_player_fx
#define OWN_math_cos_angle16
#define OWN_math_sin_angle16
#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    unsigned char active;
    unsigned char f1;
    short flags;
    Vec3 pos;
    Rot3 rot;
    Vec3 scale;
    unsigned char timer[4];
} ObjPartView;

typedef struct Obj Obj;
struct Obj {
    unsigned char active, visible, f2;
    signed char id;
    signed char kind;
    unsigned char prio;
    short flags;
    signed char state;
    signed char f9;
    signed char step;
    signed char step2;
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
    short count_a;
    char pf0[0x118 - 0xF0];
    int attach_mtx;
    char p11c[0x2E0 - 0x11C];
    ObjPartView *part[4];
    char p2f0[0x71BA - 0x2F0];
    signed char state_id;
};

extern void obj_part_set_model(ObjPart *, void *, int);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern ResModel g_spr_bank_player_fx[2];


void fx_tick_valgas_ground_flash(Obj *o);

/* Spawns the glow around Valgas's special move, hidden until its delay runs out. kind picks the
   delays, offset, tilt and size from tables. */
void fx_spawn_valgas_ground_flash(Obj *owner, unsigned char kind)
{
    Obj *obj;
    ObjPartView *part;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_FX, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->id = owner->id;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_valgas_ground_flash;
        obj->scale = k_valgas_ground_flash_scale_one;
        obj->rot = owner->rot;
        obj->pos = owner->pos;
        obj->attach_mtx = 0;
        obj->link = owner;
        obj->count_a = kind;

        part = obj->part[0];
        part->active = 0;
        obj_part_set_model((ObjPart *)part, &g_spr_bank_player_fx[owner->id], 20);
        part->flags = DRAW_POS_ROT_SCALE;
        part->scale = k_valgas_ground_flash_scale_zero;
        part->timer[0] = k_valgas_ground_flash_models_a[kind];

        part = obj->part[1];
        part->active = 0;
        obj_part_set_model((ObjPart *)part, &g_spr_bank_player_fx[owner->id], 26);
        part->flags = DRAW_POS_ROT_SCALE;
        part->scale = k_valgas_ground_flash_scale_zero;
        part->timer[0] = k_valgas_ground_flash_models_b[kind];
    }
}

/* Follows Valgas with a random roll every frame and pulses part 0 between two table sizes; kinds 3
   and up pulse part 1 as well. When the owner's count_a is set each part shrinks away. The object
   itself is destroyed when Valgas leaves the special-move state. */
void fx_tick_valgas_ground_flash(Obj *obj)
{
    ObjPartView *part;

    if (obj->link->state_id != PL_STATE_SPECIAL) {
        obj->state = 1;
    }

    switch (obj->state) {
    case 0:
        obj->rot = obj->link->rot;
        obj->rot.x += k_valgas_ground_flash_rot[obj->count_a];
        obj->pos = obj->link->pos;
        obj->pos.x += math_sin_angle16(obj->rot.y) * k_valgas_ground_flash_pos[obj->count_a].z +
                      math_cos_angle16(obj->rot.y) * k_valgas_ground_flash_pos[obj->count_a].x;
        obj->pos.z += math_cos_angle16(obj->rot.y) * k_valgas_ground_flash_pos[obj->count_a].z -
                      math_sin_angle16(obj->rot.y) * k_valgas_ground_flash_pos[obj->count_a].x;
        obj->pos.y += k_valgas_ground_flash_pos[obj->count_a].y;

        part = obj->part[0];
        part->rot.z = ((unsigned int)(math_rand_float() * RAND_SPAN) % 32) << 11;
        if (obj->step <= 2 && obj->link->count_a != 0) {
            obj->step = 3;
        }
        switch (obj->step) {
        case 0:
            if (--part->timer[0] <= 0.0f) {
                obj->step++;
                part->active = 1;
            }
            break;
        case 1:
            part->scale.y += k_valgas_ground_flash_scale_c[obj->count_a];
            part->scale.z += k_valgas_ground_flash_scale_c[obj->count_a];
            if ((part->scale.x += k_valgas_ground_flash_scale_c[obj->count_a]) >=
                k_valgas_ground_flash_scale_a[obj->count_a]) {
                obj->step++;
            }
            break;
        case 2:
            part->scale.y -= k_valgas_ground_flash_scale_c[obj->count_a];
            part->scale.z -= k_valgas_ground_flash_scale_c[obj->count_a];
            if ((part->scale.x -= k_valgas_ground_flash_scale_c[obj->count_a]) <=
                k_valgas_ground_flash_scale_b[obj->count_a]) {
                obj->step--;
            }
            break;
        case 3:
            part->scale.y -= k_valgas_ground_flash_scale_c[obj->count_a];
            part->scale.z -= k_valgas_ground_flash_scale_c[obj->count_a];
            if ((part->scale.x -= k_valgas_ground_flash_scale_c[obj->count_a]) <= 0.0f) {
                obj->step++;
                part->active = 0;
            }
            break;
        default:
            break;
        }

        if (obj->count_a >= 3) {
            part = obj->part[1];
            part->rot.z = ((unsigned int)(math_rand_float() * RAND_SPAN) % 32) << 11;
            if (obj->step2 <= 2 && obj->link->count_a != 0) {
                obj->step2 = 3;
            }
            switch (obj->step2) {
            case 0:
                if (--part->timer[0] <= 0.0f) {
                    obj->step2++;
                    part->active = 1;
                }
                break;
            case 1:
                part->scale.y += k_valgas_ground_flash_scale_c[obj->count_a];
                part->scale.z += k_valgas_ground_flash_scale_c[obj->count_a];
                if ((part->scale.x += k_valgas_ground_flash_scale_c[obj->count_a]) >=
                    k_valgas_ground_flash_scale_a[obj->count_a]) {
                    obj->step2++;
                }
                break;
            case 2:
                part->scale.y -= k_valgas_ground_flash_scale_c[obj->count_a];
                part->scale.z -= k_valgas_ground_flash_scale_c[obj->count_a];
                if ((part->scale.x -= k_valgas_ground_flash_scale_c[obj->count_a]) <=
                    k_valgas_ground_flash_scale_b[obj->count_a]) {
                    obj->step2--;
                }
                break;
            case 3:
                part->scale.y -= k_valgas_ground_flash_scale_c[obj->count_a];
                part->scale.z -= k_valgas_ground_flash_scale_c[obj->count_a];
                if ((part->scale.x -= k_valgas_ground_flash_scale_c[obj->count_a]) <= 0.0f) {
                    obj->step2++;
                    part->active = 0;
                }
                break;
            }
        }
        break;

    case 1:
        obj_destroy((GameObject *)obj);
        break;
    }
}
