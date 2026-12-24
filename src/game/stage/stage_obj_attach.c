/* @unit 0c0ac8dc-0c0aca24 -macsave=1 -extra=a=400 */
/* Hit bodies of the last boss, which is too large for one volume. */
#include "game/globals.h"
#include "../include/ps1_constants.h"

typedef struct {
    char pad[0xB0];
} MatSlot;
typedef struct {
    char p0[3];
    signed char slot;
    char p4[0x300 - 4];
    MatSlot mats[8][20];
    char pad[0x71F1 - 0x300 - 8 * 20 * 0xB0];
    signed char power_form;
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

/* Spawns the eight hit bodies of the boss */
void pl_boss_spawn_hit_bodies(Player *owner)
{
    unsigned int i;

    for (i = 0; i < 8; i++) {
        pl_boss_spawn_hit_body(owner, i);
    }
}

/* Spawns one hit body bound to a boss part */
void pl_boss_spawn_hit_body(Player *owner, signed char idx)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_STAGE, 1, 0, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = owner->slot;
        obj->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = pl_boss_update_hit_body;
        obj->kind = 13;
        obj->rot = k_boss_spawn_hit_body_rot;
        obj->scale = k_boss_spawn_hit_body_scale;
        obj->hit_on[0] = 1;
        obj->hit_on[1] = 1;
        obj->hit_on[2] = 0;
        obj->special_flag = PUSH_FIXED;
        obj->attach_mtx = 0;
        obj->owner = (GameObject *)owner;
        obj->timer = k_boss_spawn_hit_body_timer_tbl[idx].f0;
        obj->hit_a = 0;
        obj->hit_b = k_boss_spawn_hit_body_timer_tbl[idx].f1;
        obj->vel = k_boss_spawn_hit_body_timer_tbl[idx].pos;
    }
}

/* Moves a hit body with its boss part */
void pl_boss_update_hit_body(GameObject *obj)
{
    Player *owner = (Player *)obj->owner;

    obj->pos = obj->vel;
    math_mat_transform_point(&obj->pos, (Joint *)&owner->mats[owner->power_form][obj->timer]);
}
