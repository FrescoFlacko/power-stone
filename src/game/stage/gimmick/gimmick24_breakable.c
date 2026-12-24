/* @unit 0c0b2518-0c0b28a4 -extra=a=400 */
/* Gimmick 24: like gimmick 23, but the hit counts for the opponent of the thrown fighter. */

#define OWN_snd_play_stage_obj_se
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
} LayoutCfg;

typedef struct Obj Obj;
struct Obj {
    unsigned char active;
    unsigned char visible;
    unsigned char cls;
    signed char slot;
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
    unsigned char hit_a;
    unsigned char hit_b;
    char p103[2];
    signed char f105;
    signed char f106;
    signed char f107;
    char p108[0x2E0 - 0x108];
    ObjPart *part[1];
    char p2e4[0x308 - 0x2E4];
    LayoutCfg *rec;
    char p30c[2];
    signed char f30e;
};

extern void snd_play_stage_obj_se(signed char stage, signed char side, int id);


void stage_gimmick_24_update(Obj *o);
void stage_gimmick_24_spawn_b(Obj *src, signed char id);
void stage_gimmick_24_update_b(Obj *o);

/* Gimmick 24: creates the standing part. */
void stage_gimmick_24_spawn(LayoutCfg *rec)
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
        obj->update = stage_gimmick_24_update;
        obj->kind = 15;
        obj->rec = rec;
        obj->f30e = rec->f1;
        obj->hit_a = rec->hit_a;
        obj->hit_b = rec->hit_b;
        obj->f105 = 1;
        obj->f106 = 1;
        obj->f107 = 0;
        stage_obj_load_layout_pos((GameObject *)obj);
        obj->rot = k_gimmick_24_rot;
        obj->scale = k_gimmick_24_scale;
        obj->vel = k_gimmick_24_vel;
        obj_part_set_model(obj->part[0], &g_res_stage_b, rec->model);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
    }
}

/* Gimmick 24: waits for a fighter in the wall bounce. */
void stage_gimmick_24_update(Obj *obj)
{
    Obj *hitter;

    switch (obj->state) {
    case 0:
        if ((hitter = (Obj *)obj_find_hitting_player((GameObject *)obj)) != 0) {
            stage_gimmick_24_spawn_b(obj, -hitter->slot + 1);
            obj->state++;
        }
        break;
    case 1:
        obj_destroy((GameObject *)obj);
        break;
    }
}

/* Gimmick 24: creates the falling part. */
void stage_gimmick_24_spawn_b(Obj *parent, signed char id)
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
        obj->update = stage_gimmick_24_update_b;
        obj->kind = 15;
        obj->rec = parent->rec;
        obj->hit_a = 36;
        obj->hit_b = 141;
        obj->f105 = 0;
        obj->f106 = 1;
        obj->f107 = 1;
        obj->pos = parent->pos;
        obj->rot = parent->rot;
        obj->scale = k_gimmick_24_scale;
        obj->timer = 90;
        obj_part_set_model(obj->part[0], &g_res_stage_b, parent->rec->model);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT | DRAW_ALPHA;
        obj->part[0]->color.a = 1.0f;
    }
}

/* Gimmick 24: shakes for a second, tips over with an attack and fades. */
void stage_gimmick_24_update_b(Obj *obj)
{

    switch (obj->state) {
    case 0:
        if (--obj->timer <= 60) {
            int idx = obj->timer;
            idx &= 3;
            obj->rot.x -= k_gimmick_24_update_b_rot[idx];
            if (obj->timer == 0) {
                obj->state++;
                obj_set_record((GameObject *)obj, 53);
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
            snd_play_stage_obj_se(g_stage_id, obj->slot, 2);
            obj->timer = 60;
            obj->state++;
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
        if ((obj->part[0]->color.a = (float)obj->timer / 8.0f) <= 0.0f) {
            obj->part[0]->color.a = 0.0f;
            obj->part[0]->active = 0;
            obj->state++;
        }
        obj->timer--;
        break;
    default:
        obj_destroy((GameObject *)obj);
        break;
    }
}
