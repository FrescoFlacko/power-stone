/* @unit 0c0ac8dc-0c0aca24 -macsave=1 -extra=a=400 */
#include "game/globals.h"

typedef struct {
    char pad[0xB0];
} MatSlot;
typedef struct {
    char p0[3];
    signed char id;
    char p4[0x300 - 4];
    MatSlot mats[8][20];
    char pad[0x71F1 - 0x300 - 8 * 20 * 0xB0];
    signed char f71f1;
} Player;
typedef struct {
    signed char f0;
    signed char f1;
    short pad;
    Vec3 pos;
} HitboxDef;
extern GameObject *obj_create(int, int, int, int);
extern void math_mat_transform_point(Vec3 *, Joint *);
extern HitboxDef k_boss_spawn_hit_body_timer_tbl[];

void pl_boss_spawn_hit_body(Player *owner, signed char idx);
void pl_boss_update_hit_body(GameObject *o);

void pl_boss_spawn_hit_bodies(Player *owner)
{
    unsigned int i;

    for (i = 0; i < 8; i++) {
        pl_boss_spawn_hit_body(owner, i);
    }
}

void pl_boss_spawn_hit_body(Player *owner, signed char idx)
{
    GameObject *o;

    if ((o = obj_create(2, 1, 0, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = owner->id;
        o->flags = 0x41F;
        o->prio = 25;
        o->update = pl_boss_update_hit_body;
        o->kind = 13;
        o->rot = k_boss_spawn_hit_body_rot;
        o->scale = k_boss_spawn_hit_body_scale;
        o->hit_on[0] = 1;
        o->hit_on[1] = 1;
        o->hit_on[2] = 0;
        o->special_flag = 1;
        o->attach_mtx = 0;
        o->owner = (GameObject *)owner;
        o->timer = k_boss_spawn_hit_body_timer_tbl[idx].f0;
        o->hit_a = 0;
        o->hit_b = k_boss_spawn_hit_body_timer_tbl[idx].f1;
        o->vel = k_boss_spawn_hit_body_timer_tbl[idx].pos;
    }
}

void pl_boss_update_hit_body(GameObject *o)
{
    Player *owner = (Player *)o->owner;

    o->pos = o->vel;
    math_mat_transform_point(&o->pos, (Joint *)&owner->mats[owner->f71f1][o->timer]);
}
