/* @unit 0c036a6c-0c036fe4 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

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
    signed char f101, f102, f103, f104;
    unsigned char f105;
    signed char f106;
    unsigned char f107;
    signed char f108, f109, f10a;
    char p10b[0x118 - 0x10B];
    void *f118; /* 0x118 */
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
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*24))
#define PLAYER(n) (&g_players[n])
void fx_tick_wangtang_scatter(Obj *o);
typedef struct {
    signed char cnt[10]; /* 0x00 */
} BeamWork;
#define RAND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))
#define RAND_ANGLE() ((int)((float)RAND(360) * 10.0f * 65536.0f / 360.0f))

void fx_spawn_wangtang_scatter(Obj *owner, unsigned char k)
{
    Obj *o;
    int i;

    if ((o = (Obj *)obj_create(6, 1, 10, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->id = owner->id;
        o->update = fx_tick_wangtang_scatter;
        o->owner = owner;
        o->flags = 15;
        o->prio = 25;
        o->pos.x = owner->pos.x;
        o->pos.y = owner->pos.y;
        o->pos.z = owner->pos.z;
        o->vel.x = 0.0f;
        o->vel.y = 0.0f;
        o->vel.z = 0.0f;
        o->rot.x = 0;
        o->rot.y = 0;
        o->rot.z = 0;
        o->ff2 = k;
        for (i = 0; i < 10; i++) {
            obj_part_set_model(o->part[i], SPR(owner->id), 6);
            o->part[i]->active = 1;
            o->part[i]->flags = 31;
        }
    }
}

void fx_tick_wangtang_scatter(Obj *o)
{
    BeamWork *w = (BeamWork *)o->f308;
    int i;

    if (game_should_end_effects()) {
        o->state = 3;
    }
    switch (o->state) {
    case 0:
        for (i = 0; i < 10; i++) {
            o->part[i]->rot.x = RAND_ANGLE();
            o->part[i]->rot.y = RAND_ANGLE();
            o->part[i]->rot.z = 0;
            o->part[i]->scale.x = 0.099999994f;
            o->part[i]->scale.y = 0.099999994f;
            o->part[i]->scale.z = 0.0f;
            w->cnt[i] = o->ff2 * 10 + i + 20;
        }
        o->f107 = o->f106 = o->f105 = 1;
        o->timer = o->ff2 * 10 + 50;
        o->ff0 = 0;
        o->state++;
    case 1:
        o->pos.x = o->owner->pos.x;
        o->pos.y = o->owner->pos.y;
        o->pos.z = o->owner->pos.z;
        if (((Fighter *)o->owner->owner)->state_id != 11) {
            o->ff0 = 1;
        }
        if (o->owner->owner->fb > 2) {
            o->ff0 = 1;
        }
        if (--o->timer == 0 && o->ff0 != 0) {
            o->state++;
            return;
        }
        if (!o->timer) {
            o->timer = 30;
        }
        for (i = 0; i < 10; i++) {
            if (--w->cnt[i] == 0) {
                o->part[i]->rot.x = RAND_ANGLE();
                o->part[i]->rot.y = RAND_ANGLE();
            }
            if (!w->cnt[i]) {
                w->cnt[i] = 30;
            }
            o->part[i]->scale.z = (float)w->cnt[i] / 60.0f;
            o->part[i]->pos.x = -(((float)w->cnt[i] / 60.0f + o->owner->scale.x) *
                                  math_sin_angle16(-o->part[i]->rot.x + 0x14000) *
                                  math_cos_angle16(-o->part[i]->rot.y + 0x14000) * 1000.0f);
            o->part[i]->pos.y = +1000.0f * ((float)w->cnt[i] / 60.0f + o->owner->scale.y) *
                                math_cos_angle16(-o->part[i]->rot.x + 0x14000);
            o->part[i]->pos.z = -(((float)w->cnt[i] / 60.0f + o->owner->scale.z) *
                                  math_sin_angle16(-o->part[i]->rot.x + 0x14000) *
                                  math_sin_angle16(-o->part[i]->rot.y + 0x14000) * 1000.0f);
        }
        break;
    case 2:
    case 3:
        obj_destroy((GameObject *)o);
        break;
    }
}
