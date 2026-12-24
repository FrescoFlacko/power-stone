/* @unit 0c03fab4-0c03fd08 -macsave=1 -extra=a=400 */

#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct Obj Obj;
struct Obj {
    unsigned char active;
    unsigned char visible;
    unsigned char f2;
    signed char id;
    signed char f4;
    unsigned char prio;
    short flags;
    signed char phase;
    char pad09[0x10 - 9];
    void (*update)(Obj *);
    char pad14[0x1c - 0x14];
    Obj *owner;
    Vec3 pos;
    Rot3 rot;
    char pad38[0x40 - 0x38];
    float rad;
    char pad44[0x50 - 0x44];
    Vec3 scale;
    char pad5c[0xec - 0x5c];
    short timer;
    char padee[0x118 - 0xee];
    int attach_mtx;
    char pad11c[0x2e0 - 0x11c];
    ObjPart *part[3];
    char pad2ec[0x300 - 0x2ec];
    Joint mats[8][20];
    char pad7100[0x71f3 - 0x300 - 8 * 20 * 0xB0];
    signed char active_form;
};

extern void obj_part_set_model(ObjPart *, void *, char);

void fx_tick_valgas_shrinkring(Obj *o);

/* Spawns three sprites spaced evenly on a circle of radius 200 around Valgas. */
void fx_spawn_valgas_shrinkring(Obj *owner)
{
    Obj *obj;
    ObjPart *part;
    int i;
    int ang;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_FX, 1, 3, 0)) != 0) {
        obj->active = 1;
        obj->id = owner->id;
        obj->visible = 1;
        obj->flags = DRAW_POS | DRAW_ROT_Z | DRAW_BILLBOARD;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_valgas_shrinkring;
        obj->scale = k_valgas_shrinkring_scale;
        obj->rot = k_valgas_shrinkring_rot;
        obj->attach_mtx = 0;
        obj->owner = owner;
        obj->rad = 200.0f;
        ang = 0;
        for (i = 0; i < 3; i++) {
            part = obj->part[i];
            part->active = 1;
            obj_part_set_model(part, g_res_kyoutsuu, i + 89);
            part->flags = DRAW_POS_ROT_SCALE;
            part->pos.x = math_cos_angle16(ang) * obj->rad;
            part->pos.y = math_sin_angle16(ang) * obj->rad;
            part->pos.z = 0.0f;
            part->rvel.z = ang;
            ang = (unsigned short)(ang + 0x5555);
        }
    }
}

/* Follows Valgas and turns the circle 20 degrees a frame while its radius shrinks to zero over 30
   frames. The sprites turn back by the same amount so that they stay upright. */
void fx_tick_valgas_shrinkring(Obj *obj)
{
    ObjPart *part;
    int i;

    obj->pos.x = 0.0f;
    obj->pos.y = 30.0f;
    obj->pos.z = 30.0f;
    math_mat_transform_point(&obj->pos, &obj->owner->mats[obj->owner->active_form][0]);
    switch (obj->phase) {
    case 0:
        obj->phase++;
        obj->timer = 30;
    case 1:
        obj->rot.z = (unsigned short)(obj->rot.z + 3640);
        obj->rad -= 6.66666651f;
        for (i = 0; i < 3; i++) {
            part = obj->part[i];
            part->rot.z = (unsigned short)(-obj->rot.z);
            part->pos.x = math_cos_angle16(part->rvel.z) * obj->rad;
            part->pos.y = math_sin_angle16(part->rvel.z) * obj->rad;
            part->scale.x -= 0.0166666657f;
            part->scale.y -= 0.0166666657f;
            part->scale.z -= 0.0166666657f;
        }
        if (--obj->timer == 0) {
            obj->phase++;
        }
        break;
    case 2:
        obj_destroy((GameObject *)obj);
        break;
    }
}
