/* @unit 0c0c033c-0c0c07bc -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern Fighter g_players[2];
#define PLAYER(n) ((Fighter *)(((char *)g_players) + (unsigned short)((n)*0x72D0)))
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
extern signed char pl_tick_hitstop(GameObject *pl);
void fx_update_garuda_hand_shot(GameObject *o);

void fx_spawn_garuda_hand_shot(GameObject *src, char kind)
{
    GameObject *o;
    int i;

    if ((o = obj_create(1, 1, 2, 0)) != 0) {
        o->active = 1;
        o->slot = src->slot;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        o->update = fx_update_garuda_hand_shot;
        o->pos = src->pos;
        o->rot = src->rot;
        o->vel.x = o->vel.y = o->vel.z = 0.0f;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        i = 0;
        for (; i < 2; i++) {
            o->part[i]->active = 1;
            o->part[i]->flags = 0x41F;
            obj_part_set_model(o->part[i], &g_spr_bank_player_fx[src->slot], i);
            o->part[i]->color.a = 1.0f;
            continue;
        }
        o->owner = src;
        o->sub = kind;
        switch (kind) {
        case 0:
            o->state = 10;
            o->hit_on[0] = o->hit_on[1] = o->hit_on[2] = 1;
            o->attach_mtx =
                (void *)((int)&((Fighter *)src)->body[((Fighter *)src)->power_form][12]);
            o->pos.x = -20.0f;
            o->pos.y = 0.0f;
            o->pos.z = 0.0f;
            o->scale.x = 0.0f;
            o->scale.y = 0.0f;
            o->scale.z = 0.0f;
            o->rot.x += 0x4000;
            o->rot.z += 0x38E;
            o->part[1]->active = 0;
            o->timer = 20;
            o->count_a = 50;
            o->count_b = 64;
            break;
        case 10:
            o->hit_on[0] = o->hit_on[1] = o->hit_on[2] = 1;
            o->state = 10;
            o->pos.x += 0.0f;
            o->pos.y += 100.0f;
            o->pos.z += 0.0f;
            o->scale.x = 0.0f;
            o->scale.y = 0.0f;
            o->scale.z = 0.0f;
            o->rot.x -= 0x4000;
            o->rot.y += 0x4000;
            o->part[1]->active = 0;
            o->timer = 20;
            o->count_a = 50;
            o->count_b = 64;
            break;
        }
    }
}

void fx_update_garuda_hand_shot(GameObject *o)
{
    Fighter *pl;
    float spd;

    if (game_should_end_effects() == 1)
        o->state = -1;
    if (((Fighter *)o->owner)->state_id != 11)
        o->state = -1;
    o->hit_on[0] = o->hit_on[1] = o->hit_on[2] = 2;
    switch (o->state) {
    case 10:
        if (pl_tick_hitstop(o->owner))
            break;
        o->scale.x += 0.049999997f;
        o->scale.y += 0.049999997f;
        o->scale.z += 0.049999997f;
        if (--o->timer == 0)
            o->state++;
        o->count_a--;
        o->count_b--;
        break;
    case 11:
        if (pl_tick_hitstop(o->owner))
            break;
        o->scale.z += 0.066666663f;
        if (--o->count_a == 0)
            o->state++;
        o->count_b--;
        break;
    case 12:
        if (!pl_tick_hitstop(o->owner) && --o->count_b == 0) {
            o->timer = 0;
            o->count_a = 120;
            o->state++;
            o->attach_mtx = 0;
            o->rot.x = o->owner->rot.x;
            o->rot.y = o->owner->rot.y;
            o->rot.z = o->owner->rot.z;
            if (o->sub == 0) {
                thunk_math_mat_get_translate(&(pl = PLAYER(o->slot))->body[pl->power_form][12],
                                             &o->pos);
                o->rot.x -= 0x31C7;
            } else {
                o->rot.x -= 0x4000;
            }
            o->part[1]->active = 1;
        }
        break;
    case 13:
        spd = 80.0f;
        o->vel.x =
            math_cos_angle16(-o->rot.y + 0x14000) * math_sin_angle16(-o->rot.x + 0x14000) * spd;
        o->vel.z =
            math_sin_angle16(-o->rot.y + 0x14000) * math_sin_angle16(-o->rot.x + 0x14000) * spd;
        o->vel.y = -(math_cos_angle16(-o->rot.x + 0x14000) * spd);
        o->pos.x += o->vel.x;
        o->pos.z += o->vel.z;
        o->pos.y += o->vel.y;
        if (--o->count_a == 0 || o->nwalls != 0)
            o->state++;
        break;
    default:
        obj_destroy(o);
        break;
    }
}
