/* @unit 0c0b2518-0c0b28a4 -extra=a=400 */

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
} LayoutCfg;

typedef struct Obj Obj;
struct Obj {
    unsigned char active;
    unsigned char visible;
    unsigned char cls;
    signed char id;
    signed char kind;
    unsigned char prio;
    short flags;
    signed char state;
    signed char sub;
    char p0a[0x10 - 0xA];
    void (*update)(Obj *);
    char p14[0x20 - 0x14];
    Vec3 pos;
    Rot3 rot;
    Vec3 vel;
    char p44[0x50 - 0x44];
    Vec3 scale;
    char p5c[0xEC - 0x5C];
    short timer;
    char pee[0x101 - 0xEE];
    unsigned char f101;
    unsigned char f102;
    char p103[2];
    signed char f105;
    signed char f106;
    signed char f107;
    char p108[0x2E0 - 0x108];
    ObjPart *part[1];
    char p2e4[0x308 - 0x2E4];
    LayoutCfg *cfg;
    char p30c[2];
    signed char f30e;
};

extern void snd_play_stage_obj_se(signed char stage, signed char side, int id);


void stage_gimmick_24_update(Obj *o);
void stage_gimmick_24_spawn_b(Obj *src, signed char id);
void stage_gimmick_24_update_b(Obj *o);

void stage_gimmick_24_spawn(LayoutCfg *cfg)
{
    Obj *o;

    if ((o = (Obj *)obj_create(4, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->id = 2;
        o->flags = 3;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->update = stage_gimmick_24_update;
        o->kind = 15;
        o->cfg = cfg;
        o->f30e = cfg->f1;
        o->f101 = cfg->f4;
        o->f102 = cfg->f5;
        o->f105 = 1;
        o->f106 = 1;
        o->f107 = 0;
        stage_obj_load_layout_pos((GameObject *)o);
        o->rot = k_gimmick_24_rot;
        o->scale = k_gimmick_24_scale;
        o->vel = k_gimmick_24_vel;
        obj_part_set_model(o->part[0], &g_res_stage_b, cfg->f2);
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
    }
}

void stage_gimmick_24_update(Obj *o)
{
    Obj *p;

    switch (o->state) {
    case 0:
        if ((p = (Obj *)obj_find_hitting_player((GameObject *)o)) != 0) {
            stage_gimmick_24_spawn_b(o, -p->id + 1);
            o->state++;
        }
        break;
    case 1:
        obj_destroy((GameObject *)o);
        break;
    }
}

void stage_gimmick_24_spawn_b(Obj *src, signed char id)
{
    Obj *o;

    if ((o = (Obj *)obj_create(2, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->id = id;
        o->flags = 3;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->update = stage_gimmick_24_update_b;
        o->kind = 15;
        o->cfg = src->cfg;
        o->f101 = 36;
        o->f102 = 141;
        o->f105 = 0;
        o->f106 = 1;
        o->f107 = 1;
        o->pos = src->pos;
        o->rot = src->rot;
        o->scale = k_gimmick_24_scale;
        o->timer = 90;
        obj_part_set_model(o->part[0], &g_res_stage_b, src->cfg->f2);
        o->part[0]->active = 1;
        o->part[0]->flags = 0x40F;
        o->part[0]->color.a = 1.0f;
    }
}

void stage_gimmick_24_update_b(Obj *o)
{

    switch (o->state) {
    case 0:
        if (--o->timer <= 60) {
            int idx = o->timer;
            idx &= 3;
            o->rot.x -= k_gimmick_24_update_b_rot[idx];
            if (o->timer == 0) {
                o->state++;
                obj_set_record((GameObject *)o, 53);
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
            snd_play_stage_obj_se(g_stage_id, o->id, 2);
            o->timer = 60;
            o->state++;
        }
        break;
    case 2:
        o->f105 = 1;
        if (--o->timer == 0) {
            o->timer = 8;
            o->state++;
        }
        break;
    case 3:
        o->f105 = 1;
        if ((o->part[0]->color.a = (float)o->timer / 8.0f) <= 0.0f) {
            o->part[0]->color.a = 0.0f;
            o->part[0]->active = 0;
            o->state++;
        }
        o->timer--;
        break;
    default:
        obj_destroy((GameObject *)o);
        break;
    }
}
