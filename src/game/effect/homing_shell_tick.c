/* @unit 0c0c7668-0c0c7aa0 -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"
#include "../include/ps1_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern int game_should_end_effects(void);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern int math_atan_angle16(float);
extern float math_signed_sqrt(float);
extern void math_vec3_sub(Vec3 *, Vec3 *, Vec3 *);

/* Returns the yaw and pitch from target to source's root joint. It nudges zero distances to avoid
   dividing by zero. */
Rot3 fx_calc_aim_angles(GameObject *source, GameObject *target)
{
    Vec3 from_target;
    Rot3 aim;

    thunk_math_mat_get_translate(PLAYER(source->slot)->body[PLAYER(source->slot)->power_form],
                                 &from_target);
    math_vec3_sub(&from_target, &from_target, &target->pos);
    if (!from_target.z) {
        from_target.z = 0.00001f;
    }
    aim.y = math_atan_angle16(from_target.x / from_target.z);
    if (from_target.z < 0.0f) {
        aim.y += 0x8000;
    }
    if (!from_target.y) {
        from_target.y = 0.00001f;
    }
    aim.x = math_atan_angle16(
                math_signed_sqrt(from_target.x * from_target.x + from_target.z * from_target.z) /
                from_target.y) -
            ANGLE_90;
    if (from_target.y < 0.0f) {
        aim.x += 0x8000;
    }
    return aim;
}

/* Flies the shell at 20 units a frame while it spins and pulses. After ten frames it may turn up
   to 5 degrees a frame towards the opponent for ten frames. When it hits or touches a wall it
   flattens and fades out; after 600 frames it just disappears. */
void fx_homing_shell_update(GameObject *obj)
{
    Rot3 aim;
    float pulse;
    int turn;

    if (game_should_end_effects()) {
        obj->state = 3;
    }
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 600;
        obj->count_a = 10;
        obj->count_b = 10;
        obj->count_c = 0;
    case 1:
        obj->part[0]->rot.x += 3640;
        obj->part[0]->rot.y += 1820;
        obj->count_c = obj->count_c + 0x800;
        if ((pulse = math_sin_angle16(obj->count_c)) <= 0.0f) {
            pulse = 0.0f;
            obj->count_c = 0;
        }
        obj->part[0]->scale.x = pulse / 2.0f + 1.0f;
        obj->part[0]->scale.y = pulse / 2.0f + 1.0f;
        obj->part[0]->scale.z = pulse / 2.0f + 1.0f;
        obj->part[1]->scale.x = obj->part[0]->scale.x / 10.0f;
        obj->part[1]->scale.y = obj->part[0]->scale.y / 10.0f;
        obj->part[1]->scale.z = obj->part[0]->scale.z / 10.0f;
        if (obj->count_b != 0) {
            obj->count_b--;
        }
        if (obj->count_a && !obj->count_b) {
            obj->count_a--;
            aim = fx_calc_aim_angles(obj->owner->owner, obj);
            turn = (unsigned short)(aim.y - obj->rot.y);
            if (turn >= 2730 && turn <= 0xF556) {
                if (turn < ANGLE_180) {
                    obj->rot.y += 910;
                } else {
                    obj->rot.y -= 910;
                }
            }
            turn = (unsigned short)(aim.x - obj->rot.x);
            if (turn >= 2730 && turn <= 0xF556) {
                if (turn < ANGLE_180) {
                    obj->rot.x += 910;
                } else {
                    obj->rot.x -= 910;
                }
            }
        }
        obj->pos.x += math_sin_angle16(obj->rot.y) * math_cos_angle16(obj->rot.x) * 20.0f;
        obj->pos.z += math_cos_angle16(obj->rot.y) * math_cos_angle16(obj->rot.x) * 20.0f;
        obj->pos.y += -(math_sin_angle16(obj->rot.x) * 20.0f);
        if (obj->nwalls || obj->hit_count) {
            obj->state++;
            obj->part[1]->active = 0;
            obj->part[0]->rot = k_fx_homing_shell_rot_b;
            obj->part[0]->scale = k_fx_homing_shell_scale;
        }
        if (--obj->timer == 0) {
            obj->state = 3;
        }
        break;
    case 2:
        obj->pos.x += math_sin_angle16(obj->rot.y) * math_cos_angle16(obj->rot.x) * 5.0f;
        obj->pos.z += math_cos_angle16(obj->rot.y) * math_cos_angle16(obj->rot.x) * 5.0f;
        obj->pos.y += -(math_sin_angle16(obj->rot.x) * 5.0f);
        obj->part[0]->color.a -= 0.19999999f;
        obj->part[0]->scale.x += 0.79999995f;
        obj->part[0]->scale.y += 0.79999995f;
        if ((obj->part[0]->scale.z -= 0.19999999f) <= 0.0f) {
            obj->state++;
        }
        break;
    case 3:
        obj_destroy(obj);
        break;
    }
}
