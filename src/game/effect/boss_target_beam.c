/* @unit 0c03fd08-0c040260 -extra=a=400 */
#include "game/globals.h"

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
    signed char fb; /* 0x00B */
    signed char fc;
    signed char fd;
    signed char fe; /* 0x00E */
    signed char ff; /* 0x00F */
    void (*update)(Obj *); /* 0x010 */
    char p14[4];
    Obj *next; /* 0x018 */
    Obj *owner; /* 0x01C */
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
    signed char f101, f102, f103, f104, f105, f106, f107, f108, f109, f10a;
    char p10b[0x118 - 0x10B];
    int f118; /* 0x118 */
    char p11c[0x270 - 0x11C];
    float f270, f274, f278; /* 0x270 */
    char p27c[0x2A8 - 0x27C];
    signed char f2a8; /* 0x2A8 */
    char p2a9[0x2D4 - 0x2A9];
    float ground; /* 0x2D4 */
    signed char f2d8; /* 0x2D8 */
    signed char f2d9, f2da, f2db;
    signed char nparts; /* 0x2DC */
    char p2dd[0x2E0 - 0x2DD];
    ObjPart *part[10]; /* 0x2E0 */
    signed char f308[20]; /* 0x308 */
};
extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*24))
#define PLAYER(n) (&g_players[n])
extern GameObject *obj_create_beside(int, GameObject *, int, int, int);
extern void obj_part_change_model(ObjPart *p, void *res, int id);
extern void math_mat_transform_point(Vec3 *v, Joint *m);
extern void math_vec3_sub(Vec3 *out, Vec3 *a, Vec3 *b);
extern int math_atan_angle16(float x);
extern float math_sin_angle16(int a);
extern void fx_tick_boss_scatter(Obj *o);
void fx_aim_at_target(Obj *o, Fighter *tgt);
void fx_tick_boss_target_beam(Obj *o);
void fx_spawn_boss_scatter(Obj *owner);
#define COLOR(p) (*(Vec3 *)&(p)->color.r)
#define AIM_MAT(pl) ((Joint *)((char *)(pl) + 0x47C0))
#define PHASE(p) (*(short *)&(p)->vel.x)

void fx_spawn_boss_target_beam(Fighter *owner)
{
    Obj *o;
    ObjPart *p;

    if ((o = (Obj *)obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->id = ((Obj *)owner)->id;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        o->update = fx_tick_boss_target_beam;
        o->pos = k_boss_scatter_zero;
        o->scale = k_boss_scatter_one;
        o->rot = k_boss_target_beam_rot;
        o->pos.z = 50.0f;
        o->pos.y = -30.0f;
        o->fee = 80;
        o->ff2 = 0;
        o->f118 = (int)((Joint *)((Fighter *)owner)->hand_r);
        o->owner = (Obj *)owner;
        p = o->part[0];
        p->active = 1;
        obj_part_set_model(p, SPR(((Obj *)owner)->id), 17);
        p->flags = 0x230;
        p->pos = k_boss_scatter_zero;
        p->scale = k_boss_scatter_zero;
        p->scale.z = 1.0f;
        COLOR(p) = k_boss_scatter_zero;
        fx_spawn_boss_scatter(o);
        fx_spawn_boss_scatter(o);
        fx_spawn_boss_scatter(o);
    }
}

void fx_aim_at_target(Obj *o, Fighter *tgt)
{
    Vec3 d;
    int a;

    o->pos.x = 0.0f;
    o->pos.y = 0.0f;
    o->pos.z = 70.0f;
    math_mat_transform_point(&o->pos, AIM_MAT(tgt));
    o->pos.y = tgt->pos.y + 200.0f;
    math_vec3_sub(&d, &o->pos, &tgt->pos);
    if (d.z == 0.0f) {
        d.z = 9.99999975e-06f;
    }
    a = math_atan_angle16(d.x / d.z);
    if (d.z < 0.0f) {
        a += 0x8000;
    }
    o->rot = tgt->rot;
    o->rot.x += tgt->f7244;
    o->rot.y = a;
}

void fx_tick_boss_target_beam(register Obj *o)
{
    Fighter *owner = (Fighter *)o->owner;
    ObjPart *p;
    ObjPart *q;

    if (owner->state_id != 11) {
        o->state = 9;
    }
    if (o->fee != 0) {
        o->fee--;
    }
    p = o->part[0];
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 60;
    case 1:
        q = o->part[0];
        if (q->color.r < 1.0f) {
            q->color.r += 0.0333333313f;
            q->color.g += 0.0333333313f;
            q->color.b = q->color.b + 0.0333333313f;
            if (q->color.b >= 1.0f) {
                COLOR(q) = k_boss_scatter_one;
            }
        }
        if (q->scale.x < 2.0f) {
            q->scale.x += 0.0333333313f;
            q->scale.y += 0.0333333313f;
        }
        if (--o->timer == 0) {
            o->state++;
        }
        break;
    case 2:
        if (o->fee == 0) {
            o->state++;
            o->ff2 = 1;
        }
        break;
    case 3:
        p = o->part[0];
        p->scale.x -= 0.133333325f;
        p->scale.y -= 0.133333325f;
        if (p->scale.y <= 0.0f) {
            o->state++;
            o->visible = 1;
            o->f118 = 0;
            obj_part_change_model(p, SPR(o->id), 13);
            o->pos.z = 130.0f;
            p->flags = 16;
            p->scale.x = p->scale.y = 0.5f;
            p->scale.z = 1.0f;
            fx_aim_at_target(o, owner);
        }
        break;
    case 4:
        fx_aim_at_target(o, owner);
        if (owner->motion_id != 99) {
            o->state++;
            PHASE(p) = 0x1000;
        }
        break;
    case 5:
        fx_aim_at_target(o, owner);
        p->scale.x = p->scale.y = math_sin_angle16(PHASE(p)) * 1.0f;
        PHASE(p) = (PHASE(p) + 0x1000) & 0x3FFF;
        if (((Obj *)owner)->fee != 0) {
            o->state = 8;
            p->vel.y = p->scale.x / 10.0f;
        }
        break;
    case 8:
        fx_aim_at_target(o, owner);
        q = o->part[0];
        q->scale.x -= q->vel.y;
        q->scale.y -= q->vel.y;
        if (q->scale.y <= 0.0f) {
            o->state++;
        }
        break;
    case 9:
        obj_destroy((GameObject *)o);
        break;
    }
}

void fx_spawn_boss_scatter(Obj *owner)
{
    Obj *o;
    ObjPart *p;
    int i;

    if ((o = (Obj *)obj_create_beside(5, (GameObject *)owner, 1, 10, 0)) != 0) {
        o->active = 1;
        o->id = owner->id;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        o->update = fx_tick_boss_scatter;
        o->pos = owner->pos;
        o->scale = k_boss_scatter_one;
        o->rot = k_boss_target_beam_rot;
        o->f118 = owner->f118;
        o->owner = owner;
        for (i = 0; i < 10; i++) {
            p = o->part[i];
            p->active = 0;
            obj_part_set_model(p, SPR(o->id), 16);
            p->flags = 0x221;
            p->scale = k_boss_scatter_one;
            p->rot = k_boss_target_beam_rot;
        }
    }
}
