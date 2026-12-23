/* @unit 0c0c5108-0c0c571c -extra=a=400 */
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"

extern ResModel g_spr_bank_player_fx[2];
extern void obj_destroy(GameObject *o);
extern void obj_part_change_model(ObjPart *part, void *res, char id);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern float math_tan_angle16(int a);
extern float math_rand_float(void);
extern void snd_play_side_se(int side, int id);
#define RAND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))

void fx33_step_sprite(GameObject *o)
{
    if (++o->count_c >= 16)
        o->count_c = 0;
    obj_part_change_model(o->part[0], &g_spr_bank_player_fx[o->slot], o->count_c + 10);
}

void fx_update_33(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        switch (o->kind) {
        case 0:
            o->acc.x = o->acc.z = o->acc.y = 0.0f;
            o->vel.x = o->vel.z = o->vel.y = 0.0f;
            o->timer = 15;
            break;
        case 1:
        default:
            o->timer = 10;
            o->pos.y -= 50.0f;
            o->acc.x = o->acc.z = o->acc.y = 0.0f;
            o->vel.x =
                math_sin_angle16((o->rot.y + (int)((float)RAND(90) * 65536.0f / 360.0f) - 0x2000) &
                                 0xFFFF) *
                20.0f;
            o->vel.z =
                math_cos_angle16((o->rot.y + (int)((float)RAND(90) * 65536.0f / 360.0f) - 0x2000) &
                                 0xFFFF) *
                20.0f;
            o->acc.y = (float)RAND(2) + 0.5f;
            o->vel.y = -(math_tan_angle16(o->rot.x) * 20.0f);
            if (o->vel.y < -10.0f)
                o->vel.y = -10.0f;
            break;
        }
    case 1:
        fx33_step_sprite(o);
        switch (o->kind) {
        case 0:
            break;
        case 1:
        default:
            if (o->vel.y > 10.0f) {
                o->vel.y = 10.0f;
                o->acc.y = 0.0f;
            }
            break;
        }
        if (--o->timer == 0) {
            o->state++;
            o->timer = 15;
            o->vel.x = math_sin_angle16(o->rot.y) * 2.0f;
            o->vel.z = math_cos_angle16(o->rot.y) * 2.0f;
            o->vel.y = 2.0f;
        } else {
            o->vel.x += o->acc.x;
            o->vel.y += o->acc.y;
            o->vel.z += o->acc.z;
            o->pos.x += o->vel.x;
            o->pos.y += o->vel.y;
            o->pos.z += o->vel.z;
        }
        break;
    case 2:
        if (--o->timer == 0)
            o->state++;
        o->part[0]->color.r -= 0.099999994f;
        o->part[0]->color.g -= 0.099999994f;
        o->part[0]->color.b -= 0.099999994f;
        if (o->part[0]->color.r < 0.0f)
            o->part[0]->color.r = 0.0f;
        if (o->part[0]->color.g < 0.0f)
            o->part[0]->color.g = 0.0f;
        if (o->part[0]->color.b < 0.0f)
            o->part[0]->color.b = 0.0f;
        o->pos.x += o->vel.x;
        o->pos.y += o->vel.y;
        o->pos.z += o->vel.z;
        fx33_step_sprite(o);
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void fx_update_expanding_flash(GameObject *o)
{
    int se;

    switch (o->state) {
    case 0:
        o->state++;
        o->acc.y = o->acc.x / 10.0f;
        if (o->acc.x <= 0.29999998f)
            se = 32;
        else if (o->acc.x <= 0.59999996f)
            se = 33;
        else
            se = 34;
        snd_play_side_se(o->slot, se);
    case 1:
        o->rot.y += 109;
        o->scale.x += o->acc.y;
        o->scale.y += o->acc.y;
        o->scale.z += o->acc.y;
        switch (o->sub) {
        case 0:
            if (!(o->scale.x < o->acc.x)) {
                o->sub++;
                o->vel.x = 0.0625f;
            }
            break;
        case 1:
            o->tint.x -= o->vel.x;
            o->tint.y -= o->vel.x;
            o->tint.z -= o->vel.x;
            if (o->tint.x <= 0.0f)
                o->state++;
            break;
        }
        break;
    case 2:
    case 3:
        obj_destroy(o);
        break;
    }
}

void fx_update_drifting_fade(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 15;
    case 1:
        if (--o->timer == 0) {
            o->state++;
            o->timer = 15;
            o->vel.x = math_sin_angle16(o->rot.y) * 2.0f;
            o->vel.z = math_cos_angle16(o->rot.y) * 2.0f;
            o->vel.y = 2.0f;
        }
        break;
    case 2:
        if (--o->timer == 0)
            o->state++;
        o->part[0]->color.r -= 0.099999994f;
        o->part[0]->color.g -= 0.099999994f;
        o->part[0]->color.b -= 0.099999994f;
        if (o->part[0]->color.r < 0.0f)
            o->part[0]->color.r = 0.0f;
        if (o->part[0]->color.g < 0.0f)
            o->part[0]->color.g = 0.0f;
        if (o->part[0]->color.b < 0.0f)
            o->part[0]->color.b = 0.0f;
        o->pos.x += o->vel.x;
        o->pos.y += o->vel.y;
        o->pos.z += o->vel.z;
        break;
    default:
        obj_destroy(o);
        break;
    }
}
