/* @unit 0c0bed78-0c0bf488 -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern ResModel g_spr_bank_player_fx[2];
extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_set_record_char(GameObject *, int);
extern int game_should_end_effects(void);
extern signed char pl_tick_hitstop(GameObject *);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern float math_rand_float(void);
extern void snd_play_char_voice(Fighter *, int);
extern void fx_spawn_four_particle_trail(GameObject *, int);

#define RAND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))

void fx_update_garuda_falling_shot(GameObject *o);

void fx_spawn_garuda_falling_shot(Fighter *src, signed char kind)
{
    GameObject *o;

    if ((o = obj_create(1, 1, 5, 0)) != 0) {
        o->active = 1;
        o->slot = src->slot;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        o->update = fx_update_garuda_falling_shot;
        o->pos = src->pos;
        o->vel.x = 0.0f;
        o->vel.y = -40.0f;
        o->vel.z = 0.0f;
        o->acc.x = 0.0f;
        o->acc.y = -1.0f;
        o->acc.z = 0.0f;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->rot.x = 0x4000;
        o->rot.y = 0;
        o->rot.z = 0;
        o->owner = (GameObject *)src;
        o->visible = 0;
        o->f0f = kind;
        o->hit_a = 2;
        o->hit_b = 2;
        if (o->f0f < 5)
            obj_set_record_char(o, 117);
        else
            obj_set_record_char(o, 113);
        o->hit_on[0] = o->hit_on[1] = o->hit_on[2] = 1;
        obj_part_set_model(o->part[0], &g_spr_bank_player_fx[src->slot], 0);
        o->part[0]->active = 1;
        o->part[0]->flags = 0x41F;
        o->part[0]->color.a = 1.0f;
        o->part[0]->scale.z = 3.0f;
        o->timer = k_fx_spawn_garuda_falling_shot_timer_tbl[o->f0f] + 10;
        obj_part_set_model(o->part[1], &g_spr_bank_player_fx[src->slot], 1);
        o->part[1]->active = 1;
        o->part[1]->flags = 0x41F;
        o->part[1]->color.a = 1.0f;
        o->part[1]->scale.z = 3.0f;
        obj_part_set_model(o->part[2], &g_spr_bank_player_fx[src->slot], 15);
        o->part[2]->active = 1;
        o->part[2]->flags = 0x41F;
        o->part[2]->color.a = 1.0f;
        o->part[2]->pos.z += 350.0f;
        o->part[2]->scale.x = 0.0f;
        o->part[2]->scale.y = 0.0f;
        o->part[2]->scale.z = 0.0f;
        obj_part_set_model(o->part[3], &g_spr_bank_player_fx[src->slot], 16);
        o->part[3]->active = 1;
        o->part[3]->flags = 0x41F;
        o->part[3]->color.a = 1.0f;
        o->part[3]->pos.z += 100.0f;
        o->part[3]->scale.x = 0.0f;
        o->part[3]->scale.y = 0.0f;
        o->part[3]->scale.z = 0.0f;
        o->count_a = 10;
        obj_part_set_model(o->part[4], &g_spr_bank_player_fx[src->slot], 17);
        o->part[4]->active = 1;
        o->part[4]->flags = 0x41F;
        o->part[4]->color.a = 1.0f;
        o->part[4]->pos.z -= 100.0f;
        o->part[4]->scale.x = 1.0f;
        o->part[4]->scale.y = 1.0f;
        o->part[4]->scale.z = 1.0f;
    }
}

void fx_update_garuda_falling_shot(GameObject *o)
{
    Vec3 v;
    signed char t;

    if (game_should_end_effects() == 1)
        o->state = -1;
    switch (o->state) {
    case 0:
        if (!pl_tick_hitstop(o->owner)) {
            if (o->timer == 10) {
                thunk_math_mat_get_translate(
                    &PLAYER(1 - o->slot)->body[PLAYER(1 - o->slot)->power_form][0], &o->pos);
                if (o->f0f <= 2) {
                } else {
                    o->pos.x += (float)RAND(20) * 10.0f - 100.0f;
                    o->pos.z += (float)RAND(20) * 10.0f - 100.0f;
                }
                o->pos.y += 700.0f;
            }
            if (o->timer-- == 0) {
                o->timer = 180;
                o->visible = 1;
                snd_play_char_voice((Fighter *)o->owner, 50);
                o->state++;
            }
        }
        if (((Fighter *)o->owner)->state_id != 11)
            o->state = -1;
        break;
    case 1:
        o->vel.y += o->acc.y;
        o->pos.y += o->vel.y;
        t = o->timer;
        t &= 7;
        o->part[1]->scale.x = o->part[1]->scale.y = o->part[1]->scale.z = k_fx_update_garuda_falling_shot_scale_a[t];
        t = o->timer;
        t &= 3;
        o->part[2]->scale.x = o->part[2]->scale.y = o->part[2]->scale.z = k_fx_update_garuda_falling_shot_scale_b[t];
        o->part[2]->rot.z += 0x2000;
        o->part[3]->scale.x += 0.25f;
        o->part[3]->scale.y += 0.25f;
        o->part[3]->scale.z += 0.25f;
        o->part[3]->rot.z += 0x2000;
        o->part[3]->pos.z += 20.0f;
        if (--o->count_a == 0) {
            o->count_a = 10;
            o->part[3]->scale.x = 0.0f;
            o->part[3]->scale.y = 0.0f;
            o->part[3]->scale.z = 0.0f;
            o->part[3]->pos.z += 0.0f;
        }
        o->part[4]->scale.z += 0.03f;
        if (--o->timer == 0) {
            o->state = 4;
            break;
        }
        thunk_math_mat_get_translate(&PLAYER(1 - o->slot)->body[PLAYER(1 - o->slot)->power_form][0],
                                     &v);
        if (o->pos.y > v.y + 0.0f) {
            o->hit_on[0] = o->hit_on[1] = o->hit_on[2] = 1;
        } else {
            o->hit_on[0] = o->hit_on[1] = o->hit_on[2] = 0;
        }
        if (o->nwalls) {
            o->part[1]->active = 0;
            o->part[2]->active = 0;
            o->part[3]->active = 0;
            o->hit_on[0] = o->hit_on[1] = o->hit_on[2] = 1;
            fx_spawn_four_particle_trail(o, 0);
            o->timer = 8;
            o->state = -1;
        }
        break;
    case 2:
        t = o->timer;
        t &= 15;
        o->rot.y += k_fx_update_garuda_falling_shot_rot[t];
        o->rot.y &= 0xFFFF;
        o->part[4]->color.a = (float)o->timer / 8.0f;
        if (--o->timer == 0) {
            o->part[4]->active = 0;
            o->timer = 10;
            o->state++;
        }
        break;
    case 3:
        if ((o->part[0]->color.a = (float)o->timer / 8.0f) <= 0.0f) {
            o->part[0]->color.a = 0.0f;
            o->part[0]->active = 0;
            o->state++;
        }
        o->timer--;
        break;
    default:
        obj_destroy(o);
        break;
    }
}
