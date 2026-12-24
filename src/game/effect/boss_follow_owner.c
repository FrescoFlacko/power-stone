/* @unit 0c0cb50c-0c0cb994 -extra=a=400 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    float a, b, da, db;
} Grow;
extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern Fighter g_players[2];
#define PLAYER(n) ((Pl *)(g_players + (unsigned short)((n)*0x72D0)))
extern ResModel g_spr_bank_player_fx[2];
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern int math_atan2_angle16(float y, float x);
extern float math_signed_sqrt(float x);
extern float math_rand_float(void);
extern void obj_set_record_char(GameObject *o, int id);
extern int game_should_end_effects(void);
extern void obj_part_set_model(ObjPart *part, void *res, int id);
void fx_update_boss_shockwave(GameObject *o);
void fx_follow_owner_create(GameObject *src, char kind);
void fx_follow_owner_update(GameObject *o);

/* Spawns the shock wave in front of the boss */
void fx_spawn_boss_shockwave(GameObject *source, char kind)
{
    GameObject *obj;
    ObjPart *part;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = source->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_update_boss_shockwave;
        obj->pos = source->pos;
        obj->scale = k_fx_spawn_boss_shockwave_scale;
        obj->rot = k_fx_spawn_boss_shockwave_rot;
        obj->rot.y = source->rot.y;
        obj->alpha = 1.0f;
        obj->count_c = kind;
        obj->owner = source;
        obj->attach_mtx = 0;
        obj->hit_on[0] = 1;
        obj->hit_on[1] = 1;
        obj->hit_on[2] = 1;
        part = obj->part[0];
        part->active = 1;
        obj_part_set_model(part, &g_spr_bank_player_fx[source->slot], 23);
        part->flags = DRAW_POS_ROT_SCALE;
        if (kind == 2)
            fx_follow_owner_create(obj, kind);
    }
}

/* Spreads and fades the boss shock wave */
void fx_update_boss_shockwave(GameObject *obj)
{
    Grow *grow;

    if (game_should_end_effects())
        obj->state = 2;
    grow = &(*(Grow *)&obj->rec);
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->pos.x += math_sin_angle16(obj->rot.y) * 300.0f;
        obj->pos.z += math_cos_angle16(obj->rot.y) * 300.0f;
        obj->timer = 20;
        obj->vel.x = math_sin_angle16(obj->rot.y) * 10.0f;
        obj->vel.z = math_cos_angle16(obj->rot.y) * 10.0f;
        obj->acc.x = -(obj->vel.x / 40.0f);
        obj->acc.z = -(obj->vel.z / 40.0f);
        grow->a = k_boss_shockwave_fade_steps[obj->count_c];
        grow->b = 0.19999999f;
        grow->da = -(grow->a / 20.0f);
        grow->db = -(grow->b / 20.0f);
        break;
    case 1:
        obj->pos.x += obj->vel.x;
        obj->pos.z += obj->vel.z;
        obj->vel.x += obj->acc.x;
        obj->vel.z += obj->acc.z;
        obj->scale.x += grow->a;
        obj->scale.z += grow->a;
        grow->a += grow->da;
        if (grow->a < 0.0f)
            grow->a = 0.0f;
        if (!((obj->scale.y += grow->b) > 0.0f))
            obj->state++;
        if (!(grow->b > 0.0f)) {
            grow->b += grow->db * 2.0f;
            if (obj->alpha != 0.0f) {
                if (!((obj->alpha -= 0.049999997f) > 0.0f))
                    obj->alpha = 0.0f;
            }
        } else {
            grow->b += grow->db;
        }
        break;
    case 2:
        obj->state++;
    case 3:
        obj_destroy(obj);
        break;
    }
}

void fx_follow_owner_create(GameObject *source, char kind)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 0, 0)) != 0) {
        obj->active = 1;
        obj->slot = source->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_follow_owner_update;
        obj->scale = k_fx_follow_owner_scale;
        obj->owner = source;
        obj->attach_mtx = 0;
        obj->count_c = kind;
        obj->hit_on[0] = 0;
        obj->hit_on[1] = 1;
        obj->hit_on[2] = 1;
        obj->hit_a = 15;
        obj->hit_b = 0;
        obj_set_record_char(obj, 115);
    }
}

void fx_follow_owner_update(GameObject *obj)
{
    GameObject *owner;

    if (game_should_end_effects())
        obj->state = 2;
    owner = obj->owner;
    if (owner->update != fx_update_boss_shockwave)
        obj->state = 2;
    switch (obj->state) {
    case 0:
        obj->rot = owner->rot;
        obj->pos = owner->pos;
        obj->pos.z += math_cos_angle16(obj->rot.y) * 100.0f - math_sin_angle16(obj->rot.y) * 0.0f;
        obj->pos.x += math_sin_angle16(obj->rot.y) * 100.0f + math_cos_angle16(obj->rot.y) * 0.0f;
        obj->pos.y += 80.0f;
        if (owner->state >= 2)
            obj->state++;
        break;
    case 1:
        obj->state++;
    case 2:
        obj_destroy(obj);
        break;
    }
}
