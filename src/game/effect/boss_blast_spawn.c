/* @unit 0c040a84-0c040cd0 -macsave=1 -extra=a=400 */

#define OWN_game_should_end_effects
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#define OWN_obj_part_set_model
#define OWN_snd_play_char_voice
#include "game/globals.h"
#include "game/protos.h"

extern void obj_part_set_model(ObjPart *, void *, int);
extern int game_should_end_effects(void);
extern void snd_play_char_voice(Fighter *, int);

extern ResModel g_spr_bank_player_fx[2];
extern Fighter g_players[2];


void fx_spawn_boss_blast(signed char player, int angle_y, Vec3 *pos, signed char flag)
{
    GameObject *o;
    ObjPart *part;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = player;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        o->update = fx_tick_boss_blast_first;
        o->pos = *pos;
        o->pos.y += 5.0f;
        o->scale = k_boss_blast_spawn_scale;
        o->rot = k_boss_blast_spawn_rot;
        o->rot.y = angle_y;
        o->attach_mtx = 0;
        o->timer = 20;
        o->count_a = flag;
        part = o->part[0];
        part->active = 1;
        obj_part_set_model(part, &g_spr_bank_player_fx[player], 12);
        part->flags = 0x121f;
        part->scale = k_boss_blast_spawn_scale;
        (*(Vec3 *)&part->color.r) = k_boss_blast_color_zero;
        part->size = 3.0f;
        fx_spawn_boss_blast_beside(o);
    }
}

void fx_tick_boss_blast_first(GameObject *o)
{
    ObjPart *part;

    if (game_should_end_effects()) {
        o->state = 3;
    }
    switch (o->state) {
    case 0:
        part = o->part[0];
        part->color.r += 0.25f;
        part->color.g += 0.25f;
        part->color.b += 0.25f;
        if (part->color.b >= 1.0f) {
            o->state++;
            (*(Vec3 *)&part->color.r) = k_boss_blast_spawn_scale;
        }
        break;
    case 1:
        if (--o->timer == 0) {
            o->state++;
            if (o->count_a) {
                snd_play_char_voice(&g_players[o->slot], 54);
            }
            fx_spawn_spark_pair(o);
        }
        break;
    case 2:
        part = o->part[0];
        part->scale.x += 0.049999997f;
        part->scale.z += 0.049999997f;
        part->color.r -= 0.0249999985f;
        part->color.g -= 0.0249999985f;
        part->color.b -= 0.0249999985f;
        if (part->color.b <= 0.0f) {
            o->state++;
        }
        break;
    case 3:
        obj_destroy(o);
        break;
    }
}
