/* @unit 0c040550-0c040a84 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*SPR_BANK_SIZE))
#define RAND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))
#define DEG(x) ((int)((x)*ANGLE_TURN / DEGREES_TURN))
#define COLOR(p) (*(Vec3 *)&(p)->color.r)
#define ACCEL(p) (*(float *)&(p)->rvel.y)

void fx_spawn_boss_random_shards(int slot, char k, Vec3 *pos)
{
    GameObject *obj;
    ObjPart *part;
    int i;
    int ang;
    float speed;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 5, 0)) != 0) {
        obj->active = 1;
        obj->slot = slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_boss_random_shards;
        obj->pos = *pos;
        obj->scale = k_boss_random_shards_scale_one;
        obj->rot = k_boss_random_shards_rot;
        obj->attach_mtx = 0;
        part = obj->part[0];
        part->active = 1;
        obj_part_set_model(part, SPR(slot), k + 9);
        part->flags = DRAW_POS_ROT_SCALE | DRAW_TINT;
        part->scale = k_boss_random_shards_scale_zero;
        part->rot = k_boss_random_shards_rot;
        part->rot.y = DEG((float)(RAND(36) * 10));
        COLOR(part) = k_boss_random_shards_scale_one;
        part->vel.x = part->vel.y = part->vel.z = 0.125f;
        part->color.a = 10.0f;
        for (i = 1; i < 5; i++) {
            part = obj->part[i];
            part->active = 0;
            part->color.a = 0.0f;
            obj_part_set_model(part, SPR(slot), i % 2 + 14);
            part->flags = DRAW_POS_ROT_SCALE | DRAW_BILLBOARD | DRAW_TINT;
            part->pos = k_boss_random_shards_scale_zero;
            part->scale = k_boss_random_shards_scale_one;
            part->rot = k_boss_random_shards_rot;
            part->rot.z = DEG((float)(RAND(36) * 10));
            COLOR(part) = k_boss_random_shards_scale_one;
            ang = DEG((float)RAND(16) * 22.5f);
            speed = (float)RAND(10) + 10.0f;
            part->vel.x = math_sin_angle16(ang) * speed;
            part->vel.z = math_cos_angle16(ang) * speed;
            part->vel.y = (float)RAND(20) + 20.0f;
            ACCEL(part) = -(part->vel.y / 10.0f);
            part->rvel.x = RAND(4) + 4;
        }
    }
}

/* Grows and fades the core part of this effect */
int fx_fade_core_boss_random_shards(GameObject *obj)
{
    ObjPart *part = obj->part[0];

    if (part->active == 0) {
        return 0;
    }
    math_vec3_add(&part->scale, &part->scale, &part->vel);
    if (part->color.a) {
        part->color.a--;
    } else {
        part->color.r -= 0.125f;
        part->color.g -= 0.125f;
        part->color.b -= 0.125f;
        if (part->color.b <= 0.0f) {
            part->active = 0;
        }
    }
    return 1;
}

/* Moves and fades the four spark parts of this effect */
int fx_fade_sparks_boss_random_shards(GameObject *obj)
{
    ObjPart *part;
    int alive = 0;
    int i;

    for (i = 1; i < 5; i++) {
        part = obj->part[i];
        if (part->scale.x) {
            alive++;
            if (part->color.a) {
                part->color.a--;
            } else {
                part->active = 1;
                math_vec3_add(&part->pos, &part->pos, &part->vel);
                part->vel.y += ACCEL(part);
                if ((float)part->rvel.x == 0.0f) {
                    part->color.r -= 0.099999994f;
                    part->color.g -= 0.099999994f;
                    part->color.b -= 0.099999994f;
                    part->scale.x -= 0.099999994f;
                    if ((part->scale.y -= 0.099999994f) <= 0.0f) {
                        part->scale = k_boss_random_shards_scale_zero;
                        COLOR(part) = k_boss_random_shards_scale_zero;
                        part->active = 0;
                    }
                } else {
                    part->rvel.x--;
                }
            }
        }
    }
    return alive;
}

void fx_tick_boss_random_shards(GameObject *obj)
{
    char alive;

    alive = fx_fade_core_boss_random_shards(obj);
    if ((char)(alive + fx_fade_sparks_boss_random_shards(obj)) == 0) {
        obj_destroy(obj);
    }
}
