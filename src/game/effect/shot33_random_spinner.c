/* @unit 0c0c5108-0c0c571c -extra=a=400 */
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern ResModel g_spr_bank_player_fx[2];
extern void obj_destroy(GameObject *o);
extern void obj_part_change_model(ObjPart *part, void *res, char id);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern float math_tan_angle16(int a);
extern float math_rand_float(void);
extern void snd_play_side_se(int side, int id);
#define RAND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))

/* Effect 33: steps the sixteen-frame sprite */
void fx33_step_sprite(GameObject *obj)
{
    if (++obj->count_c >= 16)
        obj->count_c = 0;
    obj_part_change_model(obj->part[0], &g_spr_bank_player_fx[obj->slot], obj->count_c + 10);
}

/* Runs one spark: kind 0 stays in place for 15 frames; the others fly out in a random direction
   for ten. Then it drifts on and darkens over 15 frames. */
void fx_update_33(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        switch (obj->kind) {
        case 0:
            obj->acc.x = obj->acc.z = obj->acc.y = 0.0f;
            obj->vel.x = obj->vel.z = obj->vel.y = 0.0f;
            obj->timer = 15;
            break;
        case 1:
        default:
            obj->timer = 10;
            obj->pos.y -= 50.0f;
            obj->acc.x = obj->acc.z = obj->acc.y = 0.0f;
            obj->vel.x =
                math_sin_angle16(
                    (obj->rot.y + (int)((float)RAND(90) * ANGLE_TURN / DEGREES_TURN) - ANGLE_45) &
                    ANGLE_MASK) *
                20.0f;
            obj->vel.z =
                math_cos_angle16(
                    (obj->rot.y + (int)((float)RAND(90) * ANGLE_TURN / DEGREES_TURN) - ANGLE_45) &
                    ANGLE_MASK) *
                20.0f;
            obj->acc.y = (float)RAND(2) + 0.5f;
            obj->vel.y = -(math_tan_angle16(obj->rot.x) * 20.0f);
            if (obj->vel.y < -10.0f)
                obj->vel.y = -10.0f;
            break;
        }
    case 1:
        fx33_step_sprite(obj);
        switch (obj->kind) {
        case 0:
            break;
        case 1:
        default:
            if (obj->vel.y > 10.0f) {
                obj->vel.y = 10.0f;
                obj->acc.y = 0.0f;
            }
            break;
        }
        if (--obj->timer == 0) {
            obj->state++;
            obj->timer = 15;
            obj->vel.x = math_sin_angle16(obj->rot.y) * 2.0f;
            obj->vel.z = math_cos_angle16(obj->rot.y) * 2.0f;
            obj->vel.y = 2.0f;
        } else {
            obj->vel.x += obj->acc.x;
            obj->vel.y += obj->acc.y;
            obj->vel.z += obj->acc.z;
            obj->pos.x += obj->vel.x;
            obj->pos.y += obj->vel.y;
            obj->pos.z += obj->vel.z;
        }
        break;
    case 2:
        if (--obj->timer == 0)
            obj->state++;
        obj->part[0]->color.r -= 0.099999994f;
        obj->part[0]->color.g -= 0.099999994f;
        obj->part[0]->color.b -= 0.099999994f;
        if (obj->part[0]->color.r < 0.0f)
            obj->part[0]->color.r = 0.0f;
        if (obj->part[0]->color.g < 0.0f)
            obj->part[0]->color.g = 0.0f;
        if (obj->part[0]->color.b < 0.0f)
            obj->part[0]->color.b = 0.0f;
        obj->pos.x += obj->vel.x;
        obj->pos.y += obj->vel.y;
        obj->pos.z += obj->vel.z;
        fx33_step_sprite(obj);
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

/* Grows a flash to its size with a sound, then fades it */
void fx_update_expanding_flash(GameObject *obj)
{
    int se_id;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->acc.y = obj->acc.x / 10.0f;
        if (obj->acc.x <= 0.29999998f)
            se_id = 32;
        else if (obj->acc.x <= 0.59999996f)
            se_id = 33;
        else
            se_id = 34;
        snd_play_side_se(obj->slot, se_id);
    case 1:
        obj->rot.y += 109;
        obj->scale.x += obj->acc.y;
        obj->scale.y += obj->acc.y;
        obj->scale.z += obj->acc.y;
        switch (obj->sub) {
        case 0:
            if (!(obj->scale.x < obj->acc.x)) {
                obj->sub++;
                obj->vel.x = 0.0625f;
            }
            break;
        case 1:
            obj->tint.x -= obj->vel.x;
            obj->tint.y -= obj->vel.x;
            obj->tint.z -= obj->vel.x;
            if (obj->tint.x <= 0.0f)
                obj->state++;
            break;
        }
        break;
    case 2:
    case 3:
        obj_destroy(obj);
        break;
    }
}

/* Waits, then drifts forward and fades */
void fx_update_drifting_fade(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 15;
    case 1:
        if (--obj->timer == 0) {
            obj->state++;
            obj->timer = 15;
            obj->vel.x = math_sin_angle16(obj->rot.y) * 2.0f;
            obj->vel.z = math_cos_angle16(obj->rot.y) * 2.0f;
            obj->vel.y = 2.0f;
        }
        break;
    case 2:
        if (--obj->timer == 0)
            obj->state++;
        obj->part[0]->color.r -= 0.099999994f;
        obj->part[0]->color.g -= 0.099999994f;
        obj->part[0]->color.b -= 0.099999994f;
        if (obj->part[0]->color.r < 0.0f)
            obj->part[0]->color.r = 0.0f;
        if (obj->part[0]->color.g < 0.0f)
            obj->part[0]->color.g = 0.0f;
        if (obj->part[0]->color.b < 0.0f)
            obj->part[0]->color.b = 0.0f;
        obj->pos.x += obj->vel.x;
        obj->pos.y += obj->vel.y;
        obj->pos.z += obj->vel.z;
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
