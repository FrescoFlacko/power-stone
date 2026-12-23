/* @unit 0c0b217c-0c0b2518 -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    signed char f0;
    signed char f1;
    signed char f2;
    signed char f3;
    signed char f4;
    signed char f5;
} Rec;

typedef struct Obj Obj;
struct Obj {
    unsigned char active, visible, f2;
    signed char id;
    signed char kind;
    unsigned char prio;
    short flags;
    signed char phase, f9;
    char p0a[0x10 - 0x0A];
    void (*update)(Obj *);
    char p14[0x20 - 0x14];
    Vec3 pos;
    Rot3 rot;
    Vec3 vel;
    Vec3 acc;
    Vec3 scale;
    char p5c[0xEC - 0x5C];
    short fec;
    char pee[0x101 - 0xEE];
    unsigned char f101;
    unsigned char f102;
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

void stage_gimmick_23_spawn(Rec *rec)
{
    Obj *o;

    if ((o = (Obj *)obj_create(4, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->id = 2;
        o->flags = 3;
        o->prio = 25;
        o->phase = 0;
        o->f9 = 0;
        o->update = stage_gimmick_23_update;
        o->kind = 15;
        o->rec = rec;
        o->f30e = rec->f1;
        o->f101 = rec->f4;
        o->f102 = rec->f5;
        o->f105 = 1;
        o->f106 = 1;
        o->f107 = 0;
        stage_obj_load_layout_pos((GameObject *)o);
        o->rot = k_gimmick_23_rot;
        o->scale = k_gimmick_23_scale;
        o->vel = k_gimmick_23_vel;
        obj_part_set_model(o->part, &g_res_stage_b, rec->f2);
        o->part->active = 1;
        o->part->flags = 15;
    }
}

void stage_gimmick_23_update(Obj *o)
{
    switch (o->phase) {
    case 0:
        if (obj_find_hitting_player((GameObject *)o) != 0) {
            stage_gimmick_23_spawn_b(o, 2);
            o->phase++;
        }
        break;
    case 1:
        obj_destroy((GameObject *)o);
        break;
    }
}

void stage_gimmick_23_spawn_b(Obj *src, signed char id)
{
    Obj *o;

    if ((o = (Obj *)obj_create(2, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->id = id;
        o->flags = 3;
        o->prio = 25;
        o->phase = 0;
        o->f9 = 0;
        o->update = stage_gimmick_23_update_b;
        o->kind = 15;
        o->rec = src->rec;
        o->f101 = 31;
        o->f102 = 124;
        o->f105 = 0;
        o->f106 = 1;
        o->f107 = 1;
        o->pos = src->pos;
        o->rot = src->rot;
        o->scale = k_gimmick_23_scale;
        o->fec = 90;
        obj_part_set_model(o->part, &g_res_stage_b, src->rec->f2);
        o->part->active = 1;
        o->part->flags = 0x40F;
        o->part->color.a = 1.0f;
    }
}

void stage_gimmick_23_update_b(Obj *o)
{
    int idx;

    switch (o->phase) {
    case 0:
        if (--o->fec <= 60) {
            idx = o->fec;
            idx &= 3;
            o->rot.x -= k_gimmick_23_update_b_rot[idx];
            if (o->fec == 0) {
                o->phase++;
                obj_set_record((GameObject *)o, 48);
            }
        }
        break;
    case 1:
        o->vel.x += 24.0f;
        o->rot.x -= o->vel.x;
        o->rot.x &= 0xFFFF;
        if (o->rot.x <= 0xC000) {
            o->f105 = 1;
            o->rot.x = 0xC000;
            fx_spawn_spark_rings(o->id, &o->pos, 2.0f, 300.0f);
            snd_play_stage_obj_se(g_stage_id, o->id, 4);
            cam_set_shake_ramp(20, 20);
            stage_obj_on_break((GameObject *)o);
            o->fec = 60;
            o->phase = -1;
        }
        break;
    case 2:
        o->f105 = 1;
        if (--o->fec == 0) {
            o->fec = 8;
            o->phase++;
        }
        break;
    case 3:
        o->f105 = 1;
        if ((o->part->color.a = (float)o->fec / 8.0f) <= 0.0f) {
            o->part->color.a = 0.0f;
            o->part->active = 0;
            o->phase++;
        }
        o->fec--;
        break;
    default:
        obj_destroy((GameObject *)o);
        break;
    }
}
