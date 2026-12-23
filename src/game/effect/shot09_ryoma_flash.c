/* @unit 0c0b8460-0c0b87b0 -extra=a=400 */

#define OWN_g_spr_bank_player_fx
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern void obj_set_record_char(GameObject *o, int id);
extern void obj_part_set_model(ObjPart *part, void *res, int id);
extern void fx_spawn_10(GameObject *o, int arg);
extern void snd_play_char_voice(Fighter *, int);
extern int game_should_end_effects(void);

extern ResModel g_spr_bank_player_fx[2];

void fx_update_09(GameObject *o);

void fx_spawn_09(GameObject *s, int arg)
{
    GameObject *o;
    int i;
    int ang;

    if ((o = obj_create(1, 1, 2, 0)) == 0) {
        return;
    }
    o->active = 1;
    o->slot = s->slot;
    o->kind = s->kind;
    o->visible = 1;
    o->count_b = arg;
    o->flags = 31;
    o->prio = 25;
    o->update = fx_update_09;
    o->rot = s->rot;
    o->pos = s->pos;
    o->owner = s;
    ang = -o->rot.y + k_ryoma_flash9_angles[arg] + 0x14000;
    o->pos.x += math_cos_angle16(ang) * k_fx_spawn_09_pos[arg];
    o->pos.z += math_sin_angle16(ang) * k_fx_spawn_09_pos[arg];
    o->pos.y += 300.0f;
    o->scale.x = o->scale.y = o->scale.z = k_fx_spawn_09_scale[arg];
    o->hit_a = 2;
    o->hit_b = 1;
    obj_set_record_char(o, 114);
    for (i = 0; i < o->nparts; i++) {
        o->part[i]->active = 1;
        o->part[i]->flags = 15;
        obj_part_set_model(o->part[i], &g_spr_bank_player_fx[s->slot], i);
    }
    o->part[1]->pos.y = s->ground_height - o->pos.y;
}

void fx_update_09(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 0;
        o->count_a = 0;
    case 1:
        o->count_a++;
        if (o->count_a & 1) {
            o->part[1]->rot.y = 0;
        } else {
            o->part[1]->rot.y = 0x4000;
        }
        if (o->count_a & 2) {
            o->scale.z = o->scale.x += 0.19999999f;
        } else {
            o->scale.z = o->scale.x -= 0.19999999f;
        }
        switch (o->sub) {
        case 0:
            o->pos.y -= 30.0f;
            o->timer++;
            if (o->timer > 1) {
                o->part[1]->pos.y = 30.0f;
            }
            if (o->count_b > 1 && o->timer == 10) {
                fx_spawn_09(o->owner, o->count_b - 1);
            }
            if (o->pos.y < o->ground_height) {
                if (o->timer < 10 && o->count_b > 1) {
                    fx_spawn_09(o->owner, o->count_b - 1);
                }
                o->sub++;
                o->timer = 3;
                fx_spawn_10(o, o->count_b);
                snd_play_char_voice((Fighter *)o->owner, 50);
            }
            break;
        case 1:
            o->part[1]->pos.y = 0.0f;
            if (--o->timer == 0) {
                o->sub++;
                o->timer = 3;
                o->hit_a = 0;
                o->hit_b = 0;
            }
            break;
        case 2:
            o->scale.x += k_fx_update_09_scale[o->count_b];
            o->scale.z = o->scale.x;
            if (--o->timer == 0) {
                o->state++;
            }
            break;
        }
        if (game_should_end_effects()) {
            o->state++;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
