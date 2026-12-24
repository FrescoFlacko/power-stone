/* @unit 0c0c7c2c-0c0c82b8 -extra=a=400 */

#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    float a;
    Vec3 rgb;
} Color4;

extern void obj_destroy(GameObject *);
extern void obj_part_change_model(ObjPart *, void *, int);
extern int game_should_end_effects(void);
extern float math_rand_float(void);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern ResModel g_spr_bank_player_fx[2];

/* Flickers the two sprites: every second frame it gives them a new random roll and width, and it
   alternates between the plain model and one with random table colours. */
void fx_burst_place_sprites(GameObject *obj)
{
    if (--obj->count_a == 0) {
        obj->count_a = 2;
        obj->part[0]->rot.z =
            (int)((float)((unsigned int)(math_rand_float() * RAND_SPAN) % 32 * 10) * ANGLE_TURN /
                  DEGREES_TURN);
        obj->part[1]->rot.z =
            (int)((float)((unsigned int)(math_rand_float() * RAND_SPAN) % 32 * 10) * ANGLE_TURN /
                  DEGREES_TURN);
        obj->part[0]->scale.x = obj->part[0]->scale.z =
            (float)((unsigned int)(math_rand_float() * RAND_SPAN) % 30) / 100.0f + 1.0f;
        obj->part[1]->scale.x = obj->part[1]->scale.z =
            (float)((unsigned int)(math_rand_float() * RAND_SPAN) % 30) / 100.0f + 1.0f;
    }

    switch (obj->sub) {
    case 0:
    case 2:
        if (--obj->count_b != 0) {
            break;
        }
        obj->sub++;
        obj_part_change_model(obj->part[0], &g_spr_bank_player_fx[obj->slot], 18);
        obj_part_change_model(obj->part[1], &g_spr_bank_player_fx[obj->slot], 18);
        obj->part[0]->flags |= DRAW_TINT;
        obj->part[1]->flags |= DRAW_TINT;
        obj->count_b = 6;
    case 1:
    case 3:
        *(Vec3 *)((char *)obj->part[0] + 0x44) =
            k_valgas_burst_colors[(unsigned int)(math_rand_float() * RAND_SPAN) % 4];
        (*(Color4 *)&obj->part[1]->color) = (*(Color4 *)&obj->part[0]->color);
        if (--obj->count_b == 0) {
            obj->sub++;
            obj_part_change_model(obj->part[0], &g_spr_bank_player_fx[obj->slot], 33);
            obj_part_change_model(obj->part[1], &g_spr_bank_player_fx[obj->slot], 33);
            obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_TINT;
            obj->part[1]->flags = obj->part[0]->flags;
            (*(Color4 *)&obj->part[0]->color).rgb.x = (*(Color4 *)&obj->part[0]->color).rgb.z =
                1.0f;
            (*(Color4 *)&obj->part[1]->color).rgb = (*(Color4 *)&obj->part[0]->color).rgb;
            obj->count_b = 6;
        }
        break;
    }
}

/* Moves the burst to a random spot about 500 units ahead of the owner, lets it hit for 20 frames
   while it flickers, then darkens it over six. */
void fx_burst_update(GameObject *obj)
{
    Vec3 ahead;
    int ang;
    float dist;

    if (game_should_end_effects() != 0) {
        obj->state = 3;
    }

    switch (obj->state) {
    case 0:
        obj->state++;
        ahead = obj->pos;
        ahead.x += math_sin_angle16(obj->rot.y) * 500.0f;
        ahead.z += math_cos_angle16(obj->rot.y) * 500.0f;
        ahead.y += (float)((unsigned int)(math_rand_float() * RAND_SPAN) % 30) * 10.0f;
        if (obj->count_c != 0) {
            ahead.y -= 150.0f;
        }
        ang = (int)((float)((unsigned int)(math_rand_float() * RAND_SPAN) % 32) *
                    (2048.0f * ANGLE_TURN) / 360.0f);
        dist = -300.0f + (float)((unsigned int)(math_rand_float() * RAND_SPAN) % 6) * 100.0f;
        ahead.x += math_sin_angle16(ang) * dist;
        ahead.z += math_cos_angle16(ang) * dist;
        obj->pos = ahead;
        obj->rot = k_fx_burst_rot;
        obj->part[0]->rot.x = (int)((float)((unsigned int)(math_rand_float() * RAND_SPAN) % 61) *
                                    ANGLE_TURN / DEGREES_TURN) -
                              5461;
        obj->part[0]->rot.y = (int)((float)((unsigned int)(math_rand_float() * RAND_SPAN) % 61) *
                                    ANGLE_TURN / DEGREES_TURN) -
                              5461;
        obj->part[1]->rot.x = obj->part[0]->rot.x;
        obj->timer = 20;
        obj->count_a = 1;
        obj->count_b = 8;
        obj->sub = 0;
        obj->hit_on[0] = 0;
    case 1:
        fx_burst_place_sprites(obj);
        if (--obj->timer == 0) {
            obj->state++;
            obj->timer = 6;
        }
        break;
    case 2:
        fx_burst_place_sprites(obj);
        (*(Color4 *)&obj->part[0]->color).rgb.x *= 0.79999995f;
        (*(Color4 *)&obj->part[0]->color).rgb.y *= 0.79999995f;
        (*(Color4 *)&obj->part[0]->color).rgb.z *= 0.79999995f;
        (*(Color4 *)&obj->part[1]->color).rgb.x *= 0.79999995f;
        (*(Color4 *)&obj->part[1]->color).rgb.y *= 0.79999995f;
        (*(Color4 *)&obj->part[1]->color).rgb.z *= 0.79999995f;
        if (--obj->timer == 0) {
            obj->state++;
            obj->hit_on[0] = 1;
        }
        break;
    case 3:
        obj_destroy(obj);
        break;
    }
}
