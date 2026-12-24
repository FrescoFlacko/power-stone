/* @unit 0c036a6c-0c036fe4 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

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
    signed char step2; /* 0x00B */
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
    short count_b;
    short count_c;
    char pf4[0x101 - 0xF4];
    signed char f101, f102, f103, f104;
    unsigned char hit_on_a;
    signed char hit_on_b;
    unsigned char hit_on_c;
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
    signed char work[20]; /* 0x308 */
};
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*SPR_BANK_SIZE))
#define PLAYER(n) (&g_players[n])
void fx_tick_wangtang_scatter(Obj *o);
typedef struct {
    signed char cnt[10]; /* 0x00 */
} BeamWork;
#define RAND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))
#define RAND_ANGLE() ((int)((float)RAND(360) * 10.0f * ANGLE_TURN / DEGREES_TURN))

/* Spawns ten streaks around the shot Wang-Tang is charging; k delays them. */
void fx_spawn_wangtang_scatter(Obj *owner, unsigned char k)
{
    Obj *obj;
    int i;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_DELAYED, 1, 10, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->id = owner->id;
        obj->update = fx_tick_wangtang_scatter;
        obj->owner = owner;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->pos.x = owner->pos.x;
        obj->pos.y = owner->pos.y;
        obj->pos.z = owner->pos.z;
        obj->vel.x = 0.0f;
        obj->vel.y = 0.0f;
        obj->vel.z = 0.0f;
        obj->rot.x = 0;
        obj->rot.y = 0;
        obj->rot.z = 0;
        obj->count_c = k;
        for (i = 0; i < 10; i++) {
            obj_part_set_model(obj->part[i], SPR(owner->id), 6);
            obj->part[i]->active = 1;
            obj->part[i]->flags = DRAW_POS_ROT_SCALE;
        }
    }
}

/* Draws the ten streaks in from random directions towards the shot. Each takes 30 frames,
   shortening as it goes, and then restarts at a new angle. The effect ends at the next 30-frame
   mark after the special move is past step 2 or over. It never hits anything. */
void fx_tick_wangtang_scatter(Obj *obj)
{
    BeamWork *work = (BeamWork *)obj->work;
    int i;

    if (game_should_end_effects()) {
        obj->state = 3;
    }
    switch (obj->state) {
    case 0:
        for (i = 0; i < 10; i++) {
            obj->part[i]->rot.x = RAND_ANGLE();
            obj->part[i]->rot.y = RAND_ANGLE();
            obj->part[i]->rot.z = 0;
            obj->part[i]->scale.x = 0.099999994f;
            obj->part[i]->scale.y = 0.099999994f;
            obj->part[i]->scale.z = 0.0f;
            work->cnt[i] = obj->count_c * 10 + i + 20;
        }
        obj->hit_on_c = obj->hit_on_b = obj->hit_on_a = 1;
        obj->timer = obj->count_c * 10 + 50;
        obj->count_b = 0;
        obj->state++;
    case 1:
        obj->pos.x = obj->owner->pos.x;
        obj->pos.y = obj->owner->pos.y;
        obj->pos.z = obj->owner->pos.z;
        if (((Fighter *)obj->owner->owner)->state_id != PL_STATE_SPECIAL) {
            obj->count_b = 1;
        }
        if (obj->owner->owner->step2 > 2) {
            obj->count_b = 1;
        }
        if (--obj->timer == 0 && obj->count_b != 0) {
            obj->state++;
            return;
        }
        if (!obj->timer) {
            obj->timer = 30;
        }
        for (i = 0; i < 10; i++) {
            if (--work->cnt[i] == 0) {
                obj->part[i]->rot.x = RAND_ANGLE();
                obj->part[i]->rot.y = RAND_ANGLE();
            }
            if (!work->cnt[i]) {
                work->cnt[i] = 30;
            }
            obj->part[i]->scale.z = (float)work->cnt[i] / 60.0f;
            obj->part[i]->pos.x =
                -(((float)work->cnt[i] / 60.0f + obj->owner->scale.x) *
                  math_sin_angle16(-obj->part[i]->rot.x + HEADING_BASE) *
                  math_cos_angle16(-obj->part[i]->rot.y + HEADING_BASE) * 1000.0f);
            obj->part[i]->pos.y = +1000.0f * ((float)work->cnt[i] / 60.0f + obj->owner->scale.y) *
                                  math_cos_angle16(-obj->part[i]->rot.x + HEADING_BASE);
            obj->part[i]->pos.z =
                -(((float)work->cnt[i] / 60.0f + obj->owner->scale.z) *
                  math_sin_angle16(-obj->part[i]->rot.x + HEADING_BASE) *
                  math_sin_angle16(-obj->part[i]->rot.y + HEADING_BASE) * 1000.0f);
        }
        break;
    case 2:
    case 3:
        obj_destroy((GameObject *)obj);
        break;
    }
}
