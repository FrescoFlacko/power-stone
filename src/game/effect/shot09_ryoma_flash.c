/* @unit 0c0b8460-0c0b87b0 -extra=a=400 */

#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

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

/* Drops one of Ryoma's lightning bolts (shot 9) from 300 units up with attack record 114. arg
   picks its angle, distance and size from tables, and is also the number of bolts left to drop. */
void fx_spawn_09(GameObject *owner, int arg)
{
    GameObject *obj;
    int i;
    int ang;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 2, 0)) == 0) {
        return;
    }
    obj->active = 1;
    obj->slot = owner->slot;
    obj->kind = owner->kind;
    obj->visible = 1;
    obj->count_b = arg;
    obj->flags = DRAW_POS_ROT_SCALE;
    obj->prio = LIGHTS_DEFAULT;
    obj->update = fx_update_09;
    obj->rot = owner->rot;
    obj->pos = owner->pos;
    obj->owner = owner;
    ang = -obj->rot.y + k_ryoma_flash9_angles[arg] + HEADING_BASE;
    obj->pos.x += math_cos_angle16(ang) * k_fx_spawn_09_pos[arg];
    obj->pos.z += math_sin_angle16(ang) * k_fx_spawn_09_pos[arg];
    obj->pos.y += 300.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = k_fx_spawn_09_scale[arg];
    obj->hit_a = 2;
    obj->hit_b = 1;
    obj_set_record_char(obj, 114);
    for (i = 0; i < obj->nparts; i++) {
        obj->part[i]->active = 1;
        obj->part[i]->flags = DRAW_POS_ROT;
        obj_part_set_model(obj->part[i], &g_spr_bank_player_fx[owner->slot], i);
    }
    obj->part[1]->pos.y = owner->ground_height - obj->pos.y;
}

/* Drops the bolt 30 units a frame while it flickers. It starts the next bolt after ten frames, or
   when it lands if that comes first. On the ground it leaves a flash (shot 10), plays a voice
   clip, stays dangerous for three frames and then widens for three more. */
void fx_update_09(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 0;
        obj->count_a = 0;
    case 1:
        obj->count_a++;
        if (obj->count_a & 1) {
            obj->part[1]->rot.y = 0;
        } else {
            obj->part[1]->rot.y = ANGLE_90;
        }
        if (obj->count_a & 2) {
            obj->scale.z = obj->scale.x += 0.19999999f;
        } else {
            obj->scale.z = obj->scale.x -= 0.19999999f;
        }
        switch (obj->sub) {
        case 0:
            obj->pos.y -= 30.0f;
            obj->timer++;
            if (obj->timer > 1) {
                obj->part[1]->pos.y = 30.0f;
            }
            if (obj->count_b > 1 && obj->timer == 10) {
                fx_spawn_09(obj->owner, obj->count_b - 1);
            }
            if (obj->pos.y < obj->ground_height) {
                if (obj->timer < 10 && obj->count_b > 1) {
                    fx_spawn_09(obj->owner, obj->count_b - 1);
                }
                obj->sub++;
                obj->timer = 3;
                fx_spawn_10(obj, obj->count_b);
                snd_play_char_voice((Fighter *)obj->owner, 50);
            }
            break;
        case 1:
            obj->part[1]->pos.y = 0.0f;
            if (--obj->timer == 0) {
                obj->sub++;
                obj->timer = 3;
                obj->hit_a = 0;
                obj->hit_b = 0;
            }
            break;
        case 2:
            obj->scale.x += k_fx_update_09_scale[obj->count_b];
            obj->scale.z = obj->scale.x;
            if (--obj->timer == 0) {
                obj->state++;
            }
            break;
        }
        if (game_should_end_effects()) {
            obj->state++;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
