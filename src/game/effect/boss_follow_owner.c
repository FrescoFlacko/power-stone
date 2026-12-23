/* @unit 0c0cb50c-0c0cb994 -extra=a=400 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"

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

void fx_spawn_boss_shockwave(GameObject *src, char kind)
{
    GameObject *o;
    ObjPart *part;

    if ((o = obj_create(1, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = src->slot;
        o->visible = 1;
        o->flags = 0x41F;
        o->prio = 25;
        o->update = fx_update_boss_shockwave;
        o->pos = src->pos;
        o->scale = k_fx_spawn_boss_shockwave_scale;
        o->rot = k_fx_spawn_boss_shockwave_rot;
        o->rot.y = src->rot.y;
        o->alpha = 1.0f;
        o->count_c = kind;
        o->owner = src;
        o->attach_mtx = 0;
        o->hit_on[0] = 1;
        o->hit_on[1] = 1;
        o->hit_on[2] = 1;
        part = o->part[0];
        part->active = 1;
        obj_part_set_model(part, &g_spr_bank_player_fx[src->slot], 23);
        part->flags = 31;
        if (kind == 2)
            fx_follow_owner_create(o, kind);
    }
}

void fx_update_boss_shockwave(GameObject *o)
{
    Grow *w;

    if (game_should_end_effects())
        o->state = 2;
    w = &(*(Grow *)&o->rec);
    switch (o->state) {
    case 0:
        o->state++;
        o->pos.x += math_sin_angle16(o->rot.y) * 300.0f;
        o->pos.z += math_cos_angle16(o->rot.y) * 300.0f;
        o->timer = 20;
        o->vel.x = math_sin_angle16(o->rot.y) * 10.0f;
        o->vel.z = math_cos_angle16(o->rot.y) * 10.0f;
        o->acc.x = -(o->vel.x / 40.0f);
        o->acc.z = -(o->vel.z / 40.0f);
        w->a = k_boss_shockwave_fade_steps[o->count_c];
        w->b = 0.19999999f;
        w->da = -(w->a / 20.0f);
        w->db = -(w->b / 20.0f);
        break;
    case 1:
        o->pos.x += o->vel.x;
        o->pos.z += o->vel.z;
        o->vel.x += o->acc.x;
        o->vel.z += o->acc.z;
        o->scale.x += w->a;
        o->scale.z += w->a;
        w->a += w->da;
        if (w->a < 0.0f)
            w->a = 0.0f;
        if (!((o->scale.y += w->b) > 0.0f))
            o->state++;
        if (!(w->b > 0.0f)) {
            w->b += w->db * 2.0f;
            if (o->alpha != 0.0f) {
                if (!((o->alpha -= 0.049999997f) > 0.0f))
                    o->alpha = 0.0f;
            }
        } else {
            w->b += w->db;
        }
        break;
    case 2:
        o->state++;
    case 3:
        obj_destroy(o);
        break;
    }
}

void fx_follow_owner_create(GameObject *src, char kind)
{
    GameObject *o;

    if ((o = obj_create(1, 1, 0, 0)) != 0) {
        o->active = 1;
        o->slot = src->slot;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        o->update = fx_follow_owner_update;
        o->scale = k_fx_follow_owner_scale;
        o->owner = src;
        o->attach_mtx = 0;
        o->count_c = kind;
        o->hit_on[0] = 0;
        o->hit_on[1] = 1;
        o->hit_on[2] = 1;
        o->hit_a = 15;
        o->hit_b = 0;
        obj_set_record_char(o, 115);
    }
}

void fx_follow_owner_update(GameObject *o)
{
    GameObject *p;

    if (game_should_end_effects())
        o->state = 2;
    p = o->owner;
    if (p->update != fx_update_boss_shockwave)
        o->state = 2;
    switch (o->state) {
    case 0:
        o->rot = p->rot;
        o->pos = p->pos;
        o->pos.z += math_cos_angle16(o->rot.y) * 100.0f - math_sin_angle16(o->rot.y) * 0.0f;
        o->pos.x += math_sin_angle16(o->rot.y) * 100.0f + math_cos_angle16(o->rot.y) * 0.0f;
        o->pos.y += 80.0f;
        if (p->state >= 2)
            o->state++;
        break;
    case 1:
        o->state++;
    case 2:
        obj_destroy(o);
        break;
    }
}
