/* @unit 0c0b217c-0c0b2518 -extra=a=400 */
/* Gimmick 23: like gimmick 22, but it falls around X. */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    signed char type;
    signed char f1;
    signed char model;
    signed char f3;
    signed char hit_a;
    signed char hit_b;
} Rec;

typedef struct Obj Obj;
struct Obj {
    unsigned char active, visible, cls;
    signed char slot;
    signed char kind;
    unsigned char prio;
    short flags;
    signed char state, sub;
    char p0a[0x10 - 0x0A];
    void (*update)(Obj *);
    char p14[0x20 - 0x14];
    Vec3 pos;
    Rot3 rot;
    Vec3 vel;
    Vec3 acc;
    Vec3 scale;
    char p5c[0xEC - 0x5C];
    short timer;
    char pee[0x101 - 0xEE];
    unsigned char hit_a;
    unsigned char hit_b;
    char p103[0x105 - 0x103];
    unsigned char f105;
    unsigned char f106;
    unsigned char f107;
    char p108[0x2E0 - 0x108];
    ObjPart *part;
    char p2e4[0x308 - 0x2E4];
    Rec *rec;
    char p30c[0x30E - 0x30C];
    signed char f30e;
};


void stage_gimmick_23_update(Obj *o);
void stage_gimmick_23_spawn_b(Obj *src, signed char id);
void stage_gimmick_23_update_b(Obj *o);

/* Gimmick 23: creates the standing part. */
void stage_gimmick_23_spawn(Rec *rec)
{
    Obj *obj;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_GIMMICK, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS | DRAW_ROT_X;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->update = stage_gimmick_23_update;
        obj->kind = 15;
        obj->rec = rec;
        obj->f30e = rec->f1;
        obj->hit_a = rec->hit_a;
        obj->hit_b = rec->hit_b;
        obj->f105 = 1;
        obj->f106 = 1;
        obj->f107 = 0;
        stage_obj_load_layout_pos((GameObject *)obj);
        obj->rot = k_gimmick_23_rot;
        obj->scale = k_gimmick_23_scale;
        obj->vel = k_gimmick_23_vel;
        obj_part_set_model(obj->part, &g_res_stage_b, rec->model);
        obj->part->active = 1;
        obj->part->flags = DRAW_POS_ROT;
    }
}

/* Gimmick 23: waits for a fighter in the wall bounce. */
void stage_gimmick_23_update(Obj *obj)
{
    switch (obj->state) {
    case 0:
        if (obj_find_hitting_player((GameObject *)obj) != 0) {
            stage_gimmick_23_spawn_b(obj, 2);
            obj->state++;
        }
        break;
    case 1:
        obj_destroy((GameObject *)obj);
        break;
    }
}

/* Gimmick 23: creates the falling part. */
void stage_gimmick_23_spawn_b(Obj *parent, signed char id)
{
    Obj *obj;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_STAGE, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = id;
        obj->flags = DRAW_POS | DRAW_ROT_X;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->update = stage_gimmick_23_update_b;
        obj->kind = 15;
        obj->rec = parent->rec;
        obj->hit_a = 31;
        obj->hit_b = 124;
        obj->f105 = 0;
        obj->f106 = 1;
        obj->f107 = 1;
        obj->pos = parent->pos;
        obj->rot = parent->rot;
        obj->scale = k_gimmick_23_scale;
        obj->timer = 90;
        obj_part_set_model(obj->part, &g_res_stage_b, parent->rec->model);
        obj->part->active = 1;
        obj->part->flags = DRAW_POS_ROT | DRAW_ALPHA;
        obj->part->color.a = 1.0f;
    }
}

/* Gimmick 23: shakes for a second, tips over with an attack, breaks and fades. */
void stage_gimmick_23_update_b(Obj *obj)
{
    int idx;

    switch (obj->state) {
    case 0:
        if (--obj->timer <= 60) {
            idx = obj->timer;
            idx &= 3;
            obj->rot.x -= k_gimmick_23_update_b_rot[idx];
            if (obj->timer == 0) {
                obj->state++;
                obj_set_record((GameObject *)obj, 48);
            }
        }
        break;
    case 1:
        obj->vel.x += 24.0f;
        obj->rot.x -= obj->vel.x;
        obj->rot.x &= ANGLE_MASK;
        if (obj->rot.x <= ANGLE_270) {
            obj->f105 = 1;
            obj->rot.x = ANGLE_270;
            fx_spawn_spark_rings(obj->slot, &obj->pos, 2.0f, 300.0f);
            snd_play_stage_obj_se(g_stage_id, obj->slot, 4);
            cam_set_shake_ramp(20, 20);
            stage_obj_on_break((GameObject *)obj);
            obj->timer = 60;
            obj->state = -1;
        }
        break;
    case 2:
        obj->f105 = 1;
        if (--obj->timer == 0) {
            obj->timer = 8;
            obj->state++;
        }
        break;
    case 3:
        obj->f105 = 1;
        if ((obj->part->color.a = (float)obj->timer / 8.0f) <= 0.0f) {
            obj->part->color.a = 0.0f;
            obj->part->active = 0;
            obj->state++;
        }
        obj->timer--;
        break;
    default:
        obj_destroy((GameObject *)obj);
        break;
    }
}
