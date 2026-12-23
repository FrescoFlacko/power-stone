/* @unit 0c0bc1ec-0c0bc690 -macsave=1 -extra=a=400 */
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
extern void fx_spawn_17(GameObject *, signed char);
extern void fx_spawn_20(GameObject *o, int n);
extern char pl_get_hit_count_of_opponent(void *);
extern void snd_play_char_voice(Fighter *, int);
void fx_update_gunrock_spark(GameObject *o);

void fx_spawn_gunrock_spark(GameObject *src, char kind)
{
    GameObject *o;
    Fighter *pl;
    int d;
    float x, z;
    Vec3 v;

    if ((o = obj_create(1, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = src->slot;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        o->update = fx_update_gunrock_spark;
        o->pos = src->pos;
        o->rot = src->rot;
        o->vel.x = o->vel.y = o->vel.z = 0.0f;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        thunk_math_mat_get_translate(&(pl = PLAYER(src->slot))->body[pl->power_form][8], &o->pos);
        o->hit_a = 1;
        o->hit_b = 1;
        obj_set_record_char(o, 113);
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
        obj_part_set_model(o->part[0], &g_spr_bank_player_fx[src->slot], 0);
        o->owner = src;
        o->timer = 180;
        o->state = kind;
        o->sub = 0;
        switch (kind) {
        case 0:
            o->rot.x = (unsigned short)(o->rot.x + 0xF8E4);
            break;
        case 1:
            thunk_math_mat_get_translate(&(pl = PLAYER(-o->slot + 1))->body[pl->power_form][0], &v);
            v.y -= o->pos.y;
            v.x -= o->pos.x;
            v.z -= o->pos.z;
            o->rot.x = math_atan2_angle16(
                (float)d, (d = (int)math_signed_sqrt((x = v.x) * x + (z = v.z) * z), v.y));
            o->rot.x -= 0x4000;
            break;
        }
    }
}

void fx_update_gunrock_spark(GameObject *o)
{
    float spd;
    int i;
    int n;

    if (game_should_end_effects() == 1)
        o->state = -1;
    switch (o->state) {
    case 0:
        switch (o->sub) {
        case 0:
            o->rot.x = (unsigned short)(o->rot.x + 0xB6);
            spd = 40.0f;
            o->vel.x =
                math_cos_angle16(-o->rot.y + 0x14000) * math_sin_angle16(-o->rot.x + 0x14000) * spd;
            o->vel.z =
                math_sin_angle16(-o->rot.y + 0x14000) * math_sin_angle16(-o->rot.x + 0x14000) * spd;
            o->vel.y = -(math_cos_angle16(-o->rot.x + 0x14000) * spd);
            o->pos.x += o->vel.x;
            o->pos.z += o->vel.z;
            o->pos.y += o->vel.y;
            n = o->timer;
            if ((char)(n & 3) == 0)
                fx_spawn_20(o, 0);
            if (--o->timer == 0 || o->nwalls != 0) {
                for (i = 10; i != 0; i--)
                    fx_spawn_17(o, 0);
                o->sub++;
            } else if (pl_get_hit_count_of_opponent(o)) {
                for (i = 10; i != 0; i--)
                    fx_spawn_17(o, 2);
                o->sub++;
            }
            break;
        case 1:
            snd_play_char_voice((Fighter *)o->owner, 50);
            o->state = 10;
            break;
        }
        break;
    case 1:
        switch (o->sub) {
        case 0:
            spd = 40.0f;
            o->vel.x =
                math_cos_angle16(-o->rot.y + 0x14000) * math_sin_angle16(-o->rot.x + 0x14000) * spd;
            o->vel.z =
                math_sin_angle16(-o->rot.y + 0x14000) * math_sin_angle16(-o->rot.x + 0x14000) * spd;
            o->vel.y = -(math_cos_angle16(-o->rot.x + 0x14000) * spd);
            o->pos.x += o->vel.x;
            o->pos.z += o->vel.z;
            o->pos.y += o->vel.y;
            n = o->timer;
            if ((char)(n & 3) == 0)
                fx_spawn_20(o, 0);
            if (--o->timer == 0 || o->nwalls != 0) {
                for (i = 10; i != 0; i--)
                    fx_spawn_17(o, 0);
                o->sub++;
            } else if (pl_get_hit_count_of_opponent(o)) {
                for (i = 10; i != 0; i--)
                    fx_spawn_17(o, 2);
                o->sub++;
            }
            break;
        case 1:
            snd_play_char_voice((Fighter *)o->owner, 50);
            o->state = 10;
            break;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
