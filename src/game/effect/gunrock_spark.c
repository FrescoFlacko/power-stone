/* @unit 0c0bc1ec-0c0bc690 -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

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

/* Fires Gunrock's shot from joint 8 with attack record 113. Kind 0 starts 10 degrees off level and
   then curves; kind 1 is aimed at the opponent's height. */
void fx_spawn_gunrock_spark(GameObject *source, char kind)
{
    GameObject *obj;
    Fighter *fighter;
    int dist_xz;
    float x, z;
    Vec3 to_target;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = source->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_update_gunrock_spark;
        obj->pos = source->pos;
        obj->rot = source->rot;
        obj->vel.x = obj->vel.y = obj->vel.z = 0.0f;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        thunk_math_mat_get_translate(
            &(fighter = PLAYER(source->slot))->body[fighter->power_form][8], &obj->pos);
        obj->hit_a = 1;
        obj->hit_b = 1;
        obj_set_record_char(obj, 113);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj_part_set_model(obj->part[0], &g_spr_bank_player_fx[source->slot], 0);
        obj->owner = source;
        obj->timer = 180;
        obj->state = kind;
        obj->sub = 0;
        switch (kind) {
        case 0:
            obj->rot.x = (unsigned short)(obj->rot.x + 0xF8E4);
            break;
        case 1:
            thunk_math_mat_get_translate(
                &(fighter = PLAYER(-obj->slot + 1))->body[fighter->power_form][0], &to_target);
            to_target.y -= obj->pos.y;
            to_target.x -= obj->pos.x;
            to_target.z -= obj->pos.z;
            obj->rot.x = math_atan2_angle16(
                (float)dist_xz,
                (dist_xz = (int)math_signed_sqrt((x = to_target.x) * x + (z = to_target.z) * z),
                 to_target.y));
            obj->rot.x -= ANGLE_90;
            break;
        }
    }
}

/* Flies the shot at 40 units a frame, leaving an afterimage every fourth frame. Kind 0 tilts one
   degree a frame; kind 1 keeps its angle. On a wall, a hit or after 180 frames it throws ten
   pieces and plays a voice clip. */
void fx_update_gunrock_spark(GameObject *obj)
{
    float speed;
    int i;
    int time_left;

    if (game_should_end_effects() == 1)
        obj->state = -1;
    switch (obj->state) {
    case 0:
        switch (obj->sub) {
        case 0:
            obj->rot.x = (unsigned short)(obj->rot.x + 0xB6);
            speed = 40.0f;
            obj->vel.x = math_cos_angle16(-obj->rot.y + HEADING_BASE) *
                         math_sin_angle16(-obj->rot.x + HEADING_BASE) * speed;
            obj->vel.z = math_sin_angle16(-obj->rot.y + HEADING_BASE) *
                         math_sin_angle16(-obj->rot.x + HEADING_BASE) * speed;
            obj->vel.y = -(math_cos_angle16(-obj->rot.x + HEADING_BASE) * speed);
            obj->pos.x += obj->vel.x;
            obj->pos.z += obj->vel.z;
            obj->pos.y += obj->vel.y;
            time_left = obj->timer;
            if ((char)(time_left & 3) == 0)
                fx_spawn_20(obj, 0);
            if (--obj->timer == 0 || obj->nwalls != 0) {
                for (i = 10; i != 0; i--)
                    fx_spawn_17(obj, 0);
                obj->sub++;
            } else if (pl_get_hit_count_of_opponent(obj)) {
                for (i = 10; i != 0; i--)
                    fx_spawn_17(obj, 2);
                obj->sub++;
            }
            break;
        case 1:
            snd_play_char_voice((Fighter *)obj->owner, 50);
            obj->state = 10;
            break;
        }
        break;
    case 1:
        switch (obj->sub) {
        case 0:
            speed = 40.0f;
            obj->vel.x = math_cos_angle16(-obj->rot.y + HEADING_BASE) *
                         math_sin_angle16(-obj->rot.x + HEADING_BASE) * speed;
            obj->vel.z = math_sin_angle16(-obj->rot.y + HEADING_BASE) *
                         math_sin_angle16(-obj->rot.x + HEADING_BASE) * speed;
            obj->vel.y = -(math_cos_angle16(-obj->rot.x + HEADING_BASE) * speed);
            obj->pos.x += obj->vel.x;
            obj->pos.z += obj->vel.z;
            obj->pos.y += obj->vel.y;
            time_left = obj->timer;
            if ((char)(time_left & 3) == 0)
                fx_spawn_20(obj, 0);
            if (--obj->timer == 0 || obj->nwalls != 0) {
                for (i = 10; i != 0; i--)
                    fx_spawn_17(obj, 0);
                obj->sub++;
            } else if (pl_get_hit_count_of_opponent(obj)) {
                for (i = 10; i != 0; i--)
                    fx_spawn_17(obj, 2);
                obj->sub++;
            }
            break;
        case 1:
            snd_play_char_voice((Fighter *)obj->owner, 50);
            obj->state = 10;
            break;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
