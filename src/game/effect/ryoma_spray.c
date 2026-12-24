/* @unit 0c0b8ddc-0c0b9288 -macsave=1 -extra=a=400 */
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
extern int math_atan_angle16(float t);
extern int math_atan2_angle16(float y, float x);
extern float math_signed_sqrt(float x);
extern void math_vec3_sub(Vec3 *out, Vec3 *a, Vec3 *b);
extern void math_vec3_add(Vec3 *out, Vec3 *a, Vec3 *b);
extern void obj_set_record_char(GameObject *o, int id);
extern int game_should_end_effects(void);
extern void fx_spawn_ryoma_spray_fade(GameObject *o);
extern void obj_part_set_model(ObjPart *part, void *res, int id);
void fx_update_ryoma_spray(GameObject *o);

/* Fires one shot of Ryoma's spray from his root joint at 15 units a frame with attack record 121.
   index picks its direction from tables and which way it is rolled. */
void fx_spawn_ryoma_spray(GameObject *source, int index)
{
    register GameObject *obj;
    Fighter *fighter;
    register ObjPart *part;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = source->slot;
        obj->visible = 1;
        obj->owner = source->owner;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_update_ryoma_spray;
        thunk_math_mat_get_translate(
            &(fighter = PLAYER(source->slot))->body[fighter->power_form][0], &obj->pos);
        obj->rot = source->rot;
        obj->rot.y += k_fx_spawn_ryoma_spray_rot_a[index];
        obj->rot.x += k_fx_spawn_ryoma_spray_rot_b[index];
        obj->vel.x = math_cos_angle16(-obj->rot.y + HEADING_BASE) * 15.0f;
        obj->vel.z = math_sin_angle16(-obj->rot.y + HEADING_BASE) * 15.0f;
        obj->vel.y = math_sin_angle16(-obj->rot.x) * 15.0f;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->acc.x = 15.0f;
        obj->hit_a = 8;
        obj->hit_b = 1;
        obj_set_record_char(obj, 121);
        for (i = 0; i < obj->nparts; i++) {
            part = obj->part[i];
            part->active = 1;
            part->flags = DRAW_POS_ROT_SCALE;
            obj_part_set_model(part, &g_spr_bank_player_fx[source->slot], 16);
            part->scale.x = part->scale.y = part->scale.z = 0.59999996f;
            if (index & 1)
                part->rot.z = ANGLE_45;
            else
                part->rot.z = -ANGLE_45;
        }
    }
}

/* Flies the shot for 90 frames. After 25 frames it homes in on the opponent for 16, turning up to
   15 degrees in yaw and 10 in pitch per frame and speeding up. It shrinks away when its time is
   up, and leaves a fading flash when it hits something. */
void fx_update_ryoma_spray(register GameObject *obj)
{
    Fighter *fighter;
    float z, x;
    Vec3 to_target;
    register float unused_z;
    register int angle;
    float len;

    switch (obj->state) {
    case 0:
        obj->timer = 90;
        obj->count_a = 25;
        obj->count_b = 40;
        obj->state++;
    case 1:
        obj->part[0]->rot.y += 0x11C7;
        if (obj->count_b != 0) {
            obj->count_b--;
            if (--obj->count_a == 0) {
                thunk_math_mat_get_translate(
                    &(fighter = PLAYER(-obj->slot + 1))->body[fighter->power_form][0], &to_target);
                math_vec3_sub(&to_target, &to_target, &obj->pos);
                if (to_target.x == 0.0f)
                    to_target.x = 1e-6f;
                angle = ANGLE_MASK & math_atan_angle16(-to_target.z / to_target.x);
                if (to_target.x < 0.0f)
                    angle += ANGLE_180;
                angle = (angle + ANGLE_90) & ANGLE_MASK;
                angle = (angle - obj->rot.y) & ANGLE_MASK;
                if (angle & ANGLE_SIGN)
                    angle |= ANGLE_SIGN_EXT;
                if (angle > 0) {
                    if (angle > 2730)
                        angle = 2730;
                } else if (angle < -2730) {
                    angle = -2730;
                }
                obj->rot.y = (unsigned short)(obj->rot.y + angle);
                len = math_signed_sqrt((x = to_target.x) * x + (z = to_target.z) * z);
                if (len == 0.0f)
                    len = 1e-6f;
                angle = math_atan2_angle16(-to_target.y, len);
                angle = (unsigned short)(angle - obj->rot.x);
                if (angle & ANGLE_SIGN)
                    angle |= ANGLE_SIGN_EXT;
                if (angle > 0) {
                    if (angle > 1820)
                        angle = 1820;
                } else if (angle < -1820) {
                    angle = -1820;
                }
                obj->rot.x = (unsigned short)(obj->rot.x + angle);
                obj->count_a = 1;
                obj->acc.x += 0.27777776f;
                obj->vel.y = math_sin_angle16(-obj->rot.x) * obj->acc.x;
                obj->vel.x = math_cos_angle16(-obj->rot.y + HEADING_BASE) * obj->acc.x;
                obj->vel.z = math_sin_angle16(-obj->rot.y + HEADING_BASE) * obj->acc.x;
            }
        }
        math_vec3_add(&obj->pos, &obj->pos, &obj->vel);
        obj->timer--;
        if (obj->timer == 0) {
            obj->hit_a = 0;
            obj->hit_b = 0;
            obj->state = 2;
            obj->timer = 10;
        }
        if (obj->hit_count || obj->hit_effect_on) {
            obj->hit_a = 0;
            obj->hit_b = 0;
            obj->state = 3;
        }
        if (game_should_end_effects())
            obj->state = 4;
        break;
    case 2:
        obj->scale.y = obj->scale.z = (obj->scale.x -= 0.099999994f);
        if (--obj->timer == 0)
            obj->state = 4;
        break;
    case 3:
        fx_spawn_ryoma_spray_fade(obj);
    default:
        obj_destroy(obj);
        break;
    }
}
