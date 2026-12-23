/* @unit 0c0b28a4-0c0b2c50 -extra=a=400 */

#define OWN_snd_play_stage_obj_se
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
    char p108[0x274 - 0x108];
    float f274;
    char p278[0x2E0 - 0x278];
    ObjPart *part;
    char p2e4[0x308 - 0x2E4];
    Rec *rec;
    char p30c[0x30E - 0x30C];
    signed char f30e;
};


extern void snd_play_stage_obj_se(signed char stage, signed char id, signed char se);

void stage_gimmick_25_update(Obj *o);
void stage_gimmick_25_spawn_b(Obj *src, signed char id);
void stage_gimmick_25_update_b(Obj *o);

void stage_gimmick_25_spawn(Rec *rec)
{
    Obj *o;

    if ((o = (Obj *)obj_create(4, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->id = 2;
        o->flags = 15;
        o->prio = 25;
        o->phase = 0;
        o->f9 = 0;
        o->update = stage_gimmick_25_update;
        o->kind = 15;
        o->rec = rec;
        o->f30e = rec->f1;
        o->f101 = rec->f4;
        o->f102 = rec->f5;
        o->f105 = 1;
        o->f106 = 1;
        o->f107 = 0;
        stage_obj_load_layout_pos((GameObject *)o);
        o->scale = k_gimmick_25_scale;
        o->vel = k_gimmick_25_vel;
        obj_part_set_model(o->part, &g_res_stage_b, rec->f2);
        o->part->active = 1;
        o->part->flags = 15;
    }
}

void stage_gimmick_25_update(Obj *o)
{
    Obj *hit;

    switch (o->phase) {
    case 0:
        if ((hit = (Obj *)obj_find_hitting_player((GameObject *)o)) != 0) {
            stage_gimmick_25_spawn_b(o, 1 - hit->id);
            o->phase++;
        }
        break;
    case 1:
        obj_destroy((GameObject *)o);
        break;
    }
}

void stage_gimmick_25_spawn_b(Obj *src, signed char id)
{
    Obj *o;

    if ((o = (Obj *)obj_create(2, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->id = id;
        o->flags = 15;
        o->prio = 25;
        o->phase = 0;
        o->f9 = 0;
        o->update = stage_gimmick_25_update_b;
        o->kind = 15;
        o->rec = src->rec;
        o->f30e = src->f30e;
        switch (o->f30e) {
        case 0:
            o->f101 = 19;
            o->f102 = 62;
            break;
        case 1:
            o->f101 = 37;
            o->f102 = 142;
            break;
        }
        o->f105 = 0;
        o->f106 = 1;
        o->f107 = 0;
        o->pos = src->pos;
        o->rot = src->rot;
        o->scale = k_gimmick_25_scale;
        o->vel.y = -2.0f;
        o->fec = 80;
        obj_part_set_model(o->part, &g_res_stage_b, src->rec->f2);
        o->part->active = 1;
        o->part->flags = 0x40F;
        o->part->color.a = 1.0f;
    }
}

void stage_gimmick_25_update_b(Obj *o)
{
    int idx;

    switch (o->phase) {
    case 0:
        idx = o->fec;
        idx &= 3;
        o->rot.x -= k_gimmick_25_update_b_rot[idx];
        if (--o->fec == 0) {
            o->phase++;
            obj_set_record((GameObject *)o, 34);
        }
        break;
    case 1:
        o->vel.y -= 1.0f;
        o->pos.y += o->vel.y;
        if (o->f274 > 0.0f) {
            o->vel.y = 0.0f;
            fx_spawn_spark_rings(o->id, &o->pos, 1.0f, 100.0f);
            snd_play_stage_obj_se(g_stage_id, o->id, 1);
            o->fec = 10;
            o->phase++;
        }
        break;
    case 2:
        if (--o->fec == 0) {
            o->fec = 30;
            o->phase++;
        }
        break;
    case 3:
        o->f105 = 1;
        if (--o->fec == 0) {
            o->fec = 8;
            o->phase++;
        }
        break;
    case 4:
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
