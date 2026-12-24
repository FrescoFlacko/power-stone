/* @unit 0c0b28a4-0c0b2c50 -extra=a=400 */
/* Gimmick 25: a part above a wall that drops straight down. */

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
    char p108[0x274 - 0x108];
    float ground_contact;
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

/* Gimmick 25: creates the waiting part. */
void stage_gimmick_25_spawn(Rec *rec)
{
    Obj *obj;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_GIMMICK, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->update = stage_gimmick_25_update;
        obj->kind = 15;
        obj->rec = rec;
        obj->f30e = rec->f1;
        obj->hit_a = rec->hit_a;
        obj->hit_b = rec->hit_b;
        obj->f105 = 1;
        obj->f106 = 1;
        obj->f107 = 0;
        stage_obj_load_layout_pos((GameObject *)obj);
        obj->scale = k_gimmick_25_scale;
        obj->vel = k_gimmick_25_vel;
        obj_part_set_model(obj->part, &g_res_stage_b, rec->model);
        obj->part->active = 1;
        obj->part->flags = DRAW_POS_ROT;
    }
}

/* Gimmick 25: waits for a fighter in the wall bounce; the hit then counts for the opponent. */
void stage_gimmick_25_update(Obj *obj)
{
    Obj *hit;

    switch (obj->state) {
    case 0:
        if ((hit = (Obj *)obj_find_hitting_player((GameObject *)obj)) != 0) {
            stage_gimmick_25_spawn_b(obj, 1 - hit->slot);
            obj->state++;
        }
        break;
    case 1:
        obj_destroy((GameObject *)obj);
        break;
    }
}

/* Gimmick 25: creates the falling part, with the hit of its subtype. */
void stage_gimmick_25_spawn_b(Obj *parent, signed char id)
{
    Obj *obj;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_STAGE, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = id;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->update = stage_gimmick_25_update_b;
        obj->kind = 15;
        obj->rec = parent->rec;
        obj->f30e = parent->f30e;
        switch (obj->f30e) {
        case 0:
            obj->hit_a = 19;
            obj->hit_b = 62;
            break;
        case 1:
            obj->hit_a = 37;
            obj->hit_b = 142;
            break;
        }
        obj->f105 = 0;
        obj->f106 = 1;
        obj->f107 = 0;
        obj->pos = parent->pos;
        obj->rot = parent->rot;
        obj->scale = k_gimmick_25_scale;
        obj->vel.y = -2.0f;
        obj->timer = 80;
        obj_part_set_model(obj->part, &g_res_stage_b, parent->rec->model);
        obj->part->active = 1;
        obj->part->flags = DRAW_POS_ROT | DRAW_ALPHA;
        obj->part->color.a = 1.0f;
    }
}

/* Gimmick 25: shakes, falls with an attack, lies and fades. */
void stage_gimmick_25_update_b(Obj *obj)
{
    int idx;

    switch (obj->state) {
    case 0:
        idx = obj->timer;
        idx &= 3;
        obj->rot.x -= k_gimmick_25_update_b_rot[idx];
        if (--obj->timer == 0) {
            obj->state++;
            obj_set_record((GameObject *)obj, 34);
        }
        break;
    case 1:
        obj->vel.y -= 1.0f;
        obj->pos.y += obj->vel.y;
        if (obj->ground_contact > 0.0f) {
            obj->vel.y = 0.0f;
            fx_spawn_spark_rings(obj->slot, &obj->pos, 1.0f, 100.0f);
            snd_play_stage_obj_se(g_stage_id, obj->slot, 1);
            obj->timer = 10;
            obj->state++;
        }
        break;
    case 2:
        if (--obj->timer == 0) {
            obj->timer = 30;
            obj->state++;
        }
        break;
    case 3:
        obj->f105 = 1;
        if (--obj->timer == 0) {
            obj->timer = 8;
            obj->state++;
        }
        break;
    case 4:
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
