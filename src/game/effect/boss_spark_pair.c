/* @unit 0c0cb00c-0c0cb50c -extra=a=400 -macsave=1 */
#define OWN_g_cam_records
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern char g_spr_bank_player_fx[];
#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*24))
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern CamRecord g_cam_records[];
extern float math_rand_float(void);
extern int game_should_end_effects(void);
extern void obj_set_record_char(GameObject *o, int id);
#define RAND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))
void fx_update_spark_pair(GameObject *o);
void fx_spawn_spark_pair_hit(GameObject *src);
void fx_update_spark_pair_hit(GameObject *o);

void fx_spawn_spark_pair(GameObject *owner)
{
    GameObject *o;
    ObjPart *p;

    if ((o = obj_create(1, 1, 2, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        o->update = fx_update_spark_pair;
        o->pos = owner->pos;
        o->scale = k_fx_spawn_spark_pair_scale;
        o->rot = k_fx_spawn_spark_pair_rot;
        o->attach_mtx = 0;
        o->hit_a = 0;
        o->hit_b = 0;
        o->hit_on[0] = 1;
        o->hit_on[1] = 1;
        o->hit_on[2] = 1;
        p = o->part[0];
        p->active = 1;
        obj_part_set_model(p, SPR(o->slot), 8);
        p->flags = 0x21F;
        p->pos = k_fx_spawn_spark_pair_pos;
        p->rot = k_fx_spawn_spark_pair_rot;
        p->scale.x = 0.9f;
        p->scale.y = 0.099999994f;
        p->vel.x = 0.02f;
        p->vel.y = 0.39999998f;
        p->rvel.x = 8;
        (*(Vec3 *)&p->color.r) = k_fx_spawn_spark_pair_scale;
        p = o->part[1];
        p->active = 0;
        obj_part_set_model(p, SPR(o->slot), 34);
        p->flags = 0x41F;
        p->pos = k_fx_spawn_spark_pair_pos;
        p->pos.z += 30.0f;
        p->rot = k_fx_spawn_spark_pair_rot;
        p->scale = k_fx_spawn_spark_pair_scale;
        p->color.a = 0.0f;
        p->color.r = (float)RAND(6) / 10.0f + 0.5f;
        p->color.g = p->color.r / 4.0f;
        p->rvel.x = RAND(4) + 1;
        p->vel.y = 50.0f;
        p->vel.z = 8.0f;
        fx_spawn_spark_pair_hit(o);
    }
}

signed char fx_spark_pair_update_flash(GameObject *o)
{
    ObjPart *p = o->part[0];

    p->scale.x += p->vel.x;
    p->scale.y += p->vel.y;
    if (p->rvel.x) {
        p->rvel.x--;
    } else {
        p->color.r -= 0.099999994f;
        p->color.g -= 0.099999994f;
        p->color.b -= 0.099999994f;
        if (p->color.b <= 0.0f) {
            p->active = 0;
        }
    }
    return p->active;
}

void fx_spark_pair_update_column(GameObject *o)
{
    ObjPart *p = o->part[1];

    if (p->rvel.x) {
        p->rvel.x--;
    } else {
        p->active = 1;
        if (p->color.a < p->color.r) {
            p->color.a += p->color.r;
        }
        p->pos.y += p->vel.y;
        p->vel.y += p->vel.z;
        if (!(p->color.a < o->part[0]->color.r)) {
            p->color.a = o->part[0]->color.r;
        }
    }
}

void fx_update_spark_pair(GameObject *o)
{
    if (game_should_end_effects()) {
        o->state = 2;
    }
    o->rot.y = g_cam_records[0].yaw[1];
    switch (o->state) {
    case 0:
        o->state++;
    case 1:
        if (!fx_spark_pair_update_flash(o)) {
            o->state++;
        }
        fx_spark_pair_update_column(o);
        break;
    case 2:
        o->state++;
    case 3:
        obj_destroy(o);
        break;
    }
}

void fx_spawn_spark_pair_hit(GameObject *src)
{
    GameObject *o;

    if ((o = obj_create(1, 1, 0, 0)) != 0) {
        o->active = 1;
        o->slot = src->slot;
        o->visible = 0;
        o->flags = 15;
        o->prio = 25;
        o->update = fx_update_spark_pair_hit;
        o->pos = src->pos;
        o->rot = PLAYER(o->slot)->rot;
        o->scale = k_fx_spawn_spark_pair_scale;
        o->attach_mtx = 0;
        o->vel.x = o->pos.y + 1000.0f;
        o->timer = 4;
        o->hit_a = 2;
        o->hit_b = 0;
        o->hit_on[0] = 1;
        o->special_flag = 2;
    }
}

void fx_update_spark_pair_hit(GameObject *o)
{
    if (game_should_end_effects()) {
        o->state = 2;
    }
    switch (o->state) {
    case 0:
        if (--o->timer == 0) {
            o->state++;
            o->hit_on[0] = 0;
            obj_set_record_char(o, 113);
        }
        break;
    case 1:
        o->pos.y += 100.0f;
        if (o->vel.x <= o->pos.y) {
            o->state++;
        }
        break;
    case 2:
        o->state++;
    case 3:
        obj_destroy(o);
        break;
    }
}
