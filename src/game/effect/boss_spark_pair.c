/* @unit 0c0cb00c-0c0cb50c -extra=a=400 -macsave=1 */
#define OWN_g_cam_records
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern char g_spr_bank_player_fx[];
#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*SPR_BANK_SIZE))
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern CamRecord g_cam_records[];
extern float math_rand_float(void);
extern int game_should_end_effects(void);
extern void obj_set_record_char(GameObject *o, int id);
#define RAND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))
void fx_update_spark_pair(GameObject *o);
void fx_spawn_spark_pair_hit(GameObject *src);
void fx_update_spark_pair_hit(GameObject *o);

void fx_spawn_spark_pair(GameObject *owner)
{
    GameObject *obj;
    ObjPart *part;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_update_spark_pair;
        obj->pos = owner->pos;
        obj->scale = k_fx_spawn_spark_pair_scale;
        obj->rot = k_fx_spawn_spark_pair_rot;
        obj->attach_mtx = 0;
        obj->hit_a = 0;
        obj->hit_b = 0;
        obj->hit_on[0] = 1;
        obj->hit_on[1] = 1;
        obj->hit_on[2] = 1;
        part = obj->part[0];
        part->active = 1;
        obj_part_set_model(part, SPR(obj->slot), 8);
        part->flags = DRAW_POS_ROT_SCALE | DRAW_TINT;
        part->pos = k_fx_spawn_spark_pair_pos;
        part->rot = k_fx_spawn_spark_pair_rot;
        part->scale.x = 0.9f;
        part->scale.y = 0.099999994f;
        part->vel.x = 0.02f;
        part->vel.y = 0.39999998f;
        part->rvel.x = 8;
        (*(Vec3 *)&part->color.r) = k_fx_spawn_spark_pair_scale;
        part = obj->part[1];
        part->active = 0;
        obj_part_set_model(part, SPR(obj->slot), 34);
        part->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        part->pos = k_fx_spawn_spark_pair_pos;
        part->pos.z += 30.0f;
        part->rot = k_fx_spawn_spark_pair_rot;
        part->scale = k_fx_spawn_spark_pair_scale;
        part->color.a = 0.0f;
        part->color.r = (float)RAND(6) / 10.0f + 0.5f;
        part->color.g = part->color.r / 4.0f;
        part->rvel.x = RAND(4) + 1;
        part->vel.y = 50.0f;
        part->vel.z = 8.0f;
        fx_spawn_spark_pair_hit(obj);
    }
}

/* Spark pair: grows and fades the flash */
signed char fx_spark_pair_update_flash(GameObject *obj)
{
    ObjPart *part = obj->part[0];

    part->scale.x += part->vel.x;
    part->scale.y += part->vel.y;
    if (part->rvel.x) {
        part->rvel.x--;
    } else {
        part->color.r -= 0.099999994f;
        part->color.g -= 0.099999994f;
        part->color.b -= 0.099999994f;
        if (part->color.b <= 0.0f) {
            part->active = 0;
        }
    }
    return part->active;
}

/* Spark pair: raises the second part */
void fx_spark_pair_update_column(GameObject *obj)
{
    ObjPart *part = obj->part[1];

    if (part->rvel.x) {
        part->rvel.x--;
    } else {
        part->active = 1;
        if (part->color.a < part->color.r) {
            part->color.a += part->color.r;
        }
        part->pos.y += part->vel.y;
        part->vel.y += part->vel.z;
        if (!(part->color.a < obj->part[0]->color.r)) {
            part->color.a = obj->part[0]->color.r;
        }
    }
}

/* Spark pair: tick */
void fx_update_spark_pair(GameObject *obj)
{
    if (game_should_end_effects()) {
        obj->state = 2;
    }
    obj->rot.y = g_cam_records[0].yaw[1];
    switch (obj->state) {
    case 0:
        obj->state++;
    case 1:
        if (!fx_spark_pair_update_flash(obj)) {
            obj->state++;
        }
        fx_spark_pair_update_column(obj);
        break;
    case 2:
        obj->state++;
    case 3:
        obj_destroy(obj);
        break;
    }
}

/* Spark pair: spawns the rising hit body */
void fx_spawn_spark_pair_hit(GameObject *source)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 0, 0)) != 0) {
        obj->active = 1;
        obj->slot = source->slot;
        obj->visible = 0;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_update_spark_pair_hit;
        obj->pos = source->pos;
        obj->rot = PLAYER(obj->slot)->rot;
        obj->scale = k_fx_spawn_spark_pair_scale;
        obj->attach_mtx = 0;
        obj->vel.x = obj->pos.y + 1000.0f;
        obj->timer = 4;
        obj->hit_a = 2;
        obj->hit_b = 0;
        obj->hit_on[0] = 1;
        obj->special_flag = 2;
    }
}

/* Spark pair: raises the hit body by 1000 units */
void fx_update_spark_pair_hit(GameObject *obj)
{
    if (game_should_end_effects()) {
        obj->state = 2;
    }
    switch (obj->state) {
    case 0:
        if (--obj->timer == 0) {
            obj->state++;
            obj->hit_on[0] = 0;
            obj_set_record_char(obj, 113);
        }
        break;
    case 1:
        obj->pos.y += 100.0f;
        if (obj->vel.x <= obj->pos.y) {
            obj->state++;
        }
        break;
    case 2:
        obj->state++;
    case 3:
        obj_destroy(obj);
        break;
    }
}
