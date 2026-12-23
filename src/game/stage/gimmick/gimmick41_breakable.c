/* @unit 0c0b5a5c-0c0b5d60 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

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
    signed char id; /* 0x003 */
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
    short fee;
    short ff0;
    short ff2;
    char pf4[0x101 - 0xF4];
    signed char f101; /* 0x101 */
    unsigned char f102; /* 0x102 */
    char p103[2];
    signed char f105; /* 0x105 */
    signed char f106; /* 0x106 */
    signed char f107; /* 0x107 */
    char p108[0x274 - 0x108];
    float f274; /* 0x274 */
    char p278[0x2DC - 0x278];
    signed char nparts; /* 0x2DC */
    char p2dd[3];
    ObjPart *part[10]; /* 0x2E0 */
    Layout *layout; /* 0x308 */
};
void stage_gimmick_41_update(Obj *o);
void stage_gimmick_41_spawn_b(Obj *src, char id);
void stage_gimmick_41_update_b(Obj *o);

void stage_gimmick_41_spawn(Layout *layout)
{
    Obj *o;

    if ((o = (Obj *)obj_create(4, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->id = 2;
        o->flags = 5;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->update = stage_gimmick_41_update;
        o->kind = 15;
        o->layout = layout;
        o->f102 = layout->f5;
        o->f105 = 1;
        o->f106 = 1;
        o->f107 = 0;
        stage_obj_load_layout_pos((GameObject *)o);
        o->scale = k_gimmick_41_scale;
        o->vel = k_gimmick_41_vel;
        obj_part_set_model(o->part[0], &g_res_stage_b, layout->model);
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
    }
}

void stage_gimmick_41_update(Obj *o)
{
    Fighter *pl;

    switch (o->state) {
    case 0:
        if ((pl = (Fighter *)obj_find_hitting_player((GameObject *)o)) != 0) {
            stage_gimmick_41_spawn_b(o, 1 - pl->slot);
            o->state++;
        }
        break;
    case 1:
        obj_destroy((GameObject *)o);
        break;
    }
}

void stage_gimmick_41_spawn_b(Obj *src, char id)
{
    Obj *o;

    if ((o = (Obj *)obj_create(2, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->id = id;
        o->flags = 5;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->update = stage_gimmick_41_update_b;
        o->kind = 15;
        o->layout = src->layout;
        o->f102 = 172;
        o->f105 = 1;
        o->f106 = 1;
        o->f107 = 0;
        o->pos = src->pos;
        o->rot = src->rot;
        o->scale = k_gimmick_41_scale;
        o->vel.y = -2.0f;
        o->timer = 30;
        obj_part_set_model(o->part[0], &g_res_stage_b, src->layout->model);
        o->part[0]->active = 1;
        o->part[0]->flags = 0x401;
        o->part[0]->color.a = 1.0f;
    }
}

void stage_gimmick_41_update_b(Obj *o)
{
    switch (o->state) {
    case 0:
        o->part[0]->pos.x = o->timer % 2 ? -5.0f : 5.0f;
        if (--o->timer <= 0) {
            o->state++;
            o->part[0]->pos.x = 0.0f;
        }
        break;
    case 1:
        o->vel.y -= 1.0f;
        o->pos.y += o->vel.y;
        if (o->f274 > 0.0f) {
            o->vel.y = 0.0f;
            stage_obj_on_break((GameObject *)o);
            snd_play_stage_obj_se(g_stage_id, o->id, 3);
            fx_spawn_thrown_item_kind(&o->pos, 1);
            o->timer = 30;
            o->sub++;
        }
        break;
    case 2:
        if (--o->timer < 0) {
            o->state++;
        }
        break;
    default:
        obj_destroy((GameObject *)o);
        break;
    }
}
