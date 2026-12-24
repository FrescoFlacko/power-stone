/* @unit 0c040a84-0c040cd0 -macsave=1 -extra=a=400 */

#define OWN_game_should_end_effects
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#define OWN_obj_part_set_model
#define OWN_snd_play_char_voice
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

extern void obj_part_set_model(ObjPart *, void *, int);
extern int game_should_end_effects(void);
extern void snd_play_char_voice(Fighter *, int);

extern ResModel g_spr_bank_player_fx[2];
extern Fighter g_players[2];


/* Spawns the blast's central column five units above pos, facing angle_y, and the ring of pillars
   around it (fx_spawn_boss_blast_beside). A nonzero flag makes the blast play a voice clip. */
void fx_spawn_boss_blast(signed char player, int angle_y, Vec3 *pos, signed char flag)
{
    GameObject *obj;
    ObjPart *part;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = player;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_boss_blast_first;
        obj->pos = *pos;
        obj->pos.y += 5.0f;
        obj->scale = k_boss_blast_spawn_scale;
        obj->rot = k_boss_blast_spawn_rot;
        obj->rot.y = angle_y;
        obj->attach_mtx = 0;
        obj->timer = 20;
        obj->count_a = flag;
        part = obj->part[0];
        part->active = 1;
        obj_part_set_model(part, &g_spr_bank_player_fx[player], 12);
        part->flags = DRAW_POS_ROT_SCALE | DRAW_TINT | DRAW_CULL_RADIUS;
        part->scale = k_boss_blast_spawn_scale;
        (*(Vec3 *)&part->color.r) = k_boss_blast_color_zero;
        part->size = 3.0f;
        fx_spawn_boss_blast_beside(obj);
    }
}

/* Brightens the column, holds it until the 20-frame timer runs out, then plays the optional voice
   clip, spawns the spark pair and widens the column while it darkens. */
void fx_tick_boss_blast_first(GameObject *obj)
{
    ObjPart *part;

    if (game_should_end_effects()) {
        obj->state = 3;
    }
    switch (obj->state) {
    case 0:
        part = obj->part[0];
        part->color.r += 0.25f;
        part->color.g += 0.25f;
        part->color.b += 0.25f;
        if (part->color.b >= 1.0f) {
            obj->state++;
            (*(Vec3 *)&part->color.r) = k_boss_blast_spawn_scale;
        }
        break;
    case 1:
        if (--obj->timer == 0) {
            obj->state++;
            if (obj->count_a) {
                snd_play_char_voice(&g_players[obj->slot], 54);
            }
            fx_spawn_spark_pair(obj);
        }
        break;
    case 2:
        part = obj->part[0];
        part->scale.x += 0.049999997f;
        part->scale.z += 0.049999997f;
        part->color.r -= 0.0249999985f;
        part->color.g -= 0.0249999985f;
        part->color.b -= 0.0249999985f;
        if (part->color.b <= 0.0f) {
            obj->state++;
        }
        break;
    case 3:
        obj_destroy(obj);
        break;
    }
}
