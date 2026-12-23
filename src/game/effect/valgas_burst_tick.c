/* @unit 0c0c7c2c-0c0c82b8 -extra=a=400 */

#define OWN_g_spr_bank_player_fx
#include "game/globals.h"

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

void fx_burst_place_sprites(GameObject *o)
{
    if (--o->count_a == 0) {
        o->count_a = 2;
        o->part[0]->rot.z = (int)((float)((unsigned int)(math_rand_float() * 255.0f) % 32 * 10) *
                                  65536.0f / 360.0f);
        o->part[1]->rot.z = (int)((float)((unsigned int)(math_rand_float() * 255.0f) % 32 * 10) *
                                  65536.0f / 360.0f);
        o->part[0]->scale.x = o->part[0]->scale.z =
            (float)((unsigned int)(math_rand_float() * 255.0f) % 30) / 100.0f + 1.0f;
        o->part[1]->scale.x = o->part[1]->scale.z =
            (float)((unsigned int)(math_rand_float() * 255.0f) % 30) / 100.0f + 1.0f;
    }

    switch (o->sub) {
    case 0:
    case 2:
        if (--o->count_b != 0) {
            break;
        }
        o->sub++;
        obj_part_change_model(o->part[0], &g_spr_bank_player_fx[o->slot], 18);
        obj_part_change_model(o->part[1], &g_spr_bank_player_fx[o->slot], 18);
        o->part[0]->flags |= 0x200;
        o->part[1]->flags |= 0x200;
        o->count_b = 6;
    case 1:
    case 3:
        *(Vec3 *)((char *)o->part[0] + 0x44) =
            k_valgas_burst_colors[(unsigned int)(math_rand_float() * 255.0f) % 4];
        (*(Color4 *)&o->part[1]->color) = (*(Color4 *)&o->part[0]->color);
        if (--o->count_b == 0) {
            o->sub++;
            obj_part_change_model(o->part[0], &g_spr_bank_player_fx[o->slot], 33);
            obj_part_change_model(o->part[1], &g_spr_bank_player_fx[o->slot], 33);
            o->part[0]->flags = 0x21F;
            o->part[1]->flags = o->part[0]->flags;
            (*(Color4 *)&o->part[0]->color).rgb.x = (*(Color4 *)&o->part[0]->color).rgb.z = 1.0f;
            (*(Color4 *)&o->part[1]->color).rgb = (*(Color4 *)&o->part[0]->color).rgb;
            o->count_b = 6;
        }
        break;
    }
}

void fx_burst_update(GameObject *o)
{
    Vec3 v;
    int ang;
    float dist;

    if (game_should_end_effects() != 0) {
        o->state = 3;
    }

    switch (o->state) {
    case 0:
        o->state++;
        v = o->pos;
        v.x += math_sin_angle16(o->rot.y) * 500.0f;
        v.z += math_cos_angle16(o->rot.y) * 500.0f;
        v.y += (float)((unsigned int)(math_rand_float() * 255.0f) % 30) * 10.0f;
        if (o->count_c != 0) {
            v.y -= 150.0f;
        }
        ang = (int)((float)((unsigned int)(math_rand_float() * 255.0f) % 32) *
                    (2048.0f * 65536.0f) / 360.0f);
        dist = -300.0f + (float)((unsigned int)(math_rand_float() * 255.0f) % 6) * 100.0f;
        v.x += math_sin_angle16(ang) * dist;
        v.z += math_cos_angle16(ang) * dist;
        o->pos = v;
        o->rot = k_fx_burst_rot;
        o->part[0]->rot.x =
            (int)((float)((unsigned int)(math_rand_float() * 255.0f) % 61) * 65536.0f / 360.0f) -
            5461;
        o->part[0]->rot.y =
            (int)((float)((unsigned int)(math_rand_float() * 255.0f) % 61) * 65536.0f / 360.0f) -
            5461;
        o->part[1]->rot.x = o->part[0]->rot.x;
        o->timer = 20;
        o->count_a = 1;
        o->count_b = 8;
        o->sub = 0;
        o->hit_on[0] = 0;
    case 1:
        fx_burst_place_sprites(o);
        if (--o->timer == 0) {
            o->state++;
            o->timer = 6;
        }
        break;
    case 2:
        fx_burst_place_sprites(o);
        (*(Color4 *)&o->part[0]->color).rgb.x *= 0.79999995f;
        (*(Color4 *)&o->part[0]->color).rgb.y *= 0.79999995f;
        (*(Color4 *)&o->part[0]->color).rgb.z *= 0.79999995f;
        (*(Color4 *)&o->part[1]->color).rgb.x *= 0.79999995f;
        (*(Color4 *)&o->part[1]->color).rgb.y *= 0.79999995f;
        (*(Color4 *)&o->part[1]->color).rgb.z *= 0.79999995f;
        if (--o->timer == 0) {
            o->state++;
            o->hit_on[0] = 1;
        }
        break;
    case 3:
        obj_destroy(o);
        break;
    }
}
