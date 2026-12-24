/* @unit 0c0b5a5c-0c0b5d60 -extra=a=400 */
/* Gimmick 41: a part that drops an item when a fighter is thrown against it. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    char p00[2];
    signed char model; /* 0x02 */
    char p03[2];
    signed char f5; /* 0x05 */
} Layout;
typedef struct Obj Obj;
struct Obj {
    unsigned char active; /* 0x000 */
    unsigned char visible; /* 0x001 */
    unsigned char cls;
    signed char slot; /* 0x003 */
    signed char kind; /* 0x004 */
    unsigned char prio; /* 0x005 */
    short flags; /* 0x006 */
    signed char state; /* 0x008 */
    signed char sub; /* 0x009 */
    signed char step; /* 0x00A */
    char p0b[0x10 - 0x0B];
    void (*update)(Obj *); /* 0x010 */
    char p14[0x1C - 0x14];
    Fighter *owner; /* 0x01C */
    Vec3 pos; /* 0x020 */
    Rot3 rot; /* 0x02C */
    Vec3 vel; /* 0x038 */
    Vec3 acc; /* 0x044 */
    Vec3 scale; /* 0x050 */
    float alpha; /* 0x05C */
    Vec3 tint; /* 0x060 */
    char p6c[0xEC - 0x6C];
    short timer; /* 0x0EC */
    short count_a;
    short count_b;
    short count_c;
    char pf4[0x101 - 0xF4];
    signed char hit_a; /* 0x101 */
    unsigned char hit_b; /* 0x102 */
    char p103[2];
    signed char f105; /* 0x105 */
    signed char f106; /* 0x106 */
    signed char f107; /* 0x107 */
    char p108[0x274 - 0x108];
    float ground_contact; /* 0x274 */
    char p278[0x2DC - 0x278];
    signed char nparts; /* 0x2DC */
    char p2dd[3];
    ObjPart *part[10]; /* 0x2E0 */
    Layout *rec; /* 0x308 */
};
void stage_gimmick_41_update(Obj *o);
void stage_gimmick_41_spawn_b(Obj *src, char id);
void stage_gimmick_41_update_b(Obj *o);

/* Gimmick 41: creates the waiting part. */
void stage_gimmick_41_spawn(Layout *layout)
{
    Obj *obj;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_GIMMICK, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS | DRAW_ROT_Y;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->update = stage_gimmick_41_update;
        obj->kind = 15;
        obj->rec = layout;
        obj->hit_b = layout->f5;
        obj->f105 = 1;
        obj->f106 = 1;
        obj->f107 = 0;
        stage_obj_load_layout_pos((GameObject *)obj);
        obj->scale = k_gimmick_41_scale;
        obj->vel = k_gimmick_41_vel;
        obj_part_set_model(obj->part[0], &g_res_stage_b, layout->model);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
    }
}

/* Gimmick 41: waits for a fighter in the wall bounce. */
void stage_gimmick_41_update(Obj *obj)
{
    Fighter *fighter;

    switch (obj->state) {
    case 0:
        if ((fighter = (Fighter *)obj_find_hitting_player((GameObject *)obj)) != 0) {
            stage_gimmick_41_spawn_b(obj, 1 - fighter->slot);
            obj->state++;
        }
        break;
    case 1:
        obj_destroy((GameObject *)obj);
        break;
    }
}

/* Gimmick 41: creates the loose part. */
void stage_gimmick_41_spawn_b(Obj *parent, char id)
{
    Obj *obj;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_STAGE, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = id;
        obj->flags = DRAW_POS | DRAW_ROT_Y;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->update = stage_gimmick_41_update_b;
        obj->kind = 15;
        obj->rec = parent->rec;
        obj->hit_b = 172;
        obj->f105 = 1;
        obj->f106 = 1;
        obj->f107 = 0;
        obj->pos = parent->pos;
        obj->rot = parent->rot;
        obj->scale = k_gimmick_41_scale;
        obj->vel.y = -2.0f;
        obj->timer = 30;
        obj_part_set_model(obj->part[0], &g_res_stage_b, parent->rec->model);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS | DRAW_ALPHA;
        obj->part[0]->color.a = 1.0f;
    }
}

/* Gimmick 41: shakes for 30 frames, falls, breaks and leaves an item. */
void stage_gimmick_41_update_b(Obj *obj)
{
    switch (obj->state) {
    case 0:
        obj->part[0]->pos.x = obj->timer % 2 ? -5.0f : 5.0f;
        if (--obj->timer <= 0) {
            obj->state++;
            obj->part[0]->pos.x = 0.0f;
        }
        break;
    case 1:
        obj->vel.y -= 1.0f;
        obj->pos.y += obj->vel.y;
        if (obj->ground_contact > 0.0f) {
            obj->vel.y = 0.0f;
            stage_obj_on_break((GameObject *)obj);
            snd_play_stage_obj_se(g_stage_id, obj->slot, 3);
            fx_spawn_thrown_item_kind(&obj->pos, 1);
            obj->timer = 30;
            obj->sub++;
        }
        break;
    case 2:
        if (--obj->timer < 0) {
            obj->state++;
        }
        break;
    default:
        obj_destroy((GameObject *)obj);
        break;
    }
}
