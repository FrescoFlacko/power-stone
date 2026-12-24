/* @unit 0c03202c-0c032fd4 @fill 00 -macsave=1 -extra=a=400 */
/* Charge-up particles circling a player: spawn, per-frame update and the particle reset. */
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    Vec3 scale;
    int angle;
    float y;
} Ring;
extern ResModel g_spr_bank_player_fx[2];
extern Ring k_fx_spawn_falcon_whirl_pos[4];
extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern int game_should_end_effects(void);
extern float math_rand_float(void);
extern float math_sin_angle16(int a);
extern float math_cos_angle16(int a);
void fx_tick_falcon_whirl(GameObject *o);

#define RAND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))
#define OWNER(o) ((Fighter *)(o)->owner)
#define PART_AT(ofs) (*(ObjPart **)((char *)obj->part + (ofs)))

void fx_randomize_particle(ObjPart *part)
{
    part->vel.x = 10.0f * (float)RAND(10) + 20.0f;
    part->vel.z = part->vel.x + 10.0f * (float)RAND(10) + 1.0f;
    part->rot.y = (int)((float)(360 / (RAND(36) + 1)) * ANGLE_TURN / DEGREES_TURN);
    part->pos.x = math_cos_angle16(0x10000 - part->rot.y) * part->vel.x;
    part->pos.z = math_sin_angle16(0x10000 - part->rot.y) * part->vel.x;
    part->pos.y = 10.0f * (float)RAND(10) + 10.0f;
    part->scale.x = part->scale.y = part->scale.z = part->vel.x / 100.0f + 1.0f;
    part->rvel.y = (int)((float)(RAND(20) + 15) * ANGLE_TURN / DEGREES_TURN);
    part->vel.y = (float)RAND(8) + 3.5f;
    part->color.g = part->color.b = part->color.r = 0.00999999978f;
}

/* Spawns one of the four parts of Falcon's whirling attack effect */
void fx_spawn_falcon_whirl(GameObject *source, char kind)
{
    GameObject *obj;
    int i, ofs;
    float k;

    switch (kind) {
    case 0:
        if ((obj = obj_create(OBJ_CLASS_FX, 1, 10, 0)) == 0)
            return;
        obj->active = 1;
        obj->slot = source->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_falcon_whirl;
        obj->pos = source->pos;
        obj->rot = source->rot;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        for (i = 0; i < 10; i++) {
            obj->part[i]->active = 1;
            obj->part[i]->flags = DRAW_POS_ROT_SCALE | DRAW_TINT;
            obj_part_set_model(obj->part[i], &g_spr_bank_player_fx[source->slot],
                               k_falcon_whirl_models[RAND(100) % 3]);
            fx_randomize_particle(obj->part[i]);
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U) {
                math_rand_float();
            }
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U) {
                continue;
            }
        }
        break;
    case 1:
        if ((obj = obj_create(OBJ_CLASS_FX, 1, 4, 0)) == 0)
            return;
        obj->active = 1;
        obj->slot = source->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_falcon_whirl;
        obj->pos = source->pos;
        obj->rot = source->rot;
        obj->scale.z = obj->scale.y = obj->scale.x = 1.0f;
        for (i = 0; i < 4; i++) {
            obj->part[i]->active = 1;
            obj->part[i]->flags = DRAW_POS_ROT_SCALE;
            obj_part_set_model(obj->part[i], &g_spr_bank_player_fx[source->slot], 7);
            obj->part[i]->pos.x = obj->part[i]->pos.z = 0.0f;
            obj->part[i]->pos.y = k_fx_spawn_falcon_whirl_pos[i].y;
            obj->part[i]->scale = k_fx_spawn_falcon_whirl_pos[i].scale;
            obj->part[i]->rot.y = k_fx_spawn_falcon_whirl_pos[i].angle;
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U) {
                continue;
            }
            continue;
        }
        break;
    case 2:
        if ((obj = obj_create(OBJ_CLASS_FX, 1, 10, 0)) == 0)
            return;
        obj->active = 1;
        obj->slot = source->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_falcon_whirl;
        obj->pos = source->pos;
        obj->rot = source->rot;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        i = 0;
        ofs = 0;
        k = 360.0f;
        for (; i < 10; i++, ofs += 4) {
            PART_AT(ofs)->active = 1;
            PART_AT(ofs)->flags = DRAW_POS_ROT_SCALE;
            obj_part_set_model(PART_AT(ofs), &g_spr_bank_player_fx[source->slot], RAND(3) + 8);
            PART_AT(ofs)->vel.x = 10.0f * (float)RAND(20) + 50.0f;
            PART_AT(ofs)->rot.y = (int)((float)(360 / (RAND(36) + 1)) * ANGLE_TURN / k);
            PART_AT(ofs)->pos.x =
                math_cos_angle16(0x10000 - PART_AT(ofs)->rot.y) * PART_AT(ofs)->vel.x;
            PART_AT(ofs)->pos.z =
                math_sin_angle16(0x10000 - PART_AT(ofs)->rot.y) * PART_AT(ofs)->vel.x;
            PART_AT(ofs)->pos.y = 0.0f;
            PART_AT(ofs)->scale.x = PART_AT(ofs)->scale.y = PART_AT(ofs)->scale.z = 1.5f;
            PART_AT(ofs)->rvel.y = (int)((float)(RAND(5) + 5) * ANGLE_TURN / k);
            PART_AT(ofs)->vel.y = (float)RAND(8) + 0.5f;
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U) {
                continue;
            }
            continue;
        }
        break;
    default:
        return;
    }
    obj->state = kind;
    obj->owner = source;
    obj->timer = 300;
}

#define TURN(p)                \
    (p)->rot.y += (p)->rvel.y; \
    (p)->pos.y += (p)->vel.y
#define PLACE(p)                                                      \
    (p)->pos.x = math_cos_angle16(0x10000 - (p)->rot.y) * (p)->vel.x; \
    (p)->pos.z = math_sin_angle16(0x10000 - (p)->rot.y) * (p)->vel.x

/* Moves the parts of Falcon's whirling attack effect */
void fx_tick_falcon_whirl(GameObject *obj)
{
    int i;

    if (game_should_end_effects())
        obj->state = 5;
    switch (obj->state) {
    case 0:
        switch (obj->sub) {
        case 0:
            for (i = 0; i < 10; i++) {
                TURN(obj->part[i]);
                PLACE(obj->part[i]);
                if (obj->part[i]->vel.x > obj->part[i]->vel.z)
                    obj->part[i]->vel.x += 5.0f;
                if (obj->part[i]->color.r < 1.0f) {
                    obj->part[i]->color.r += ((float)RAND(10) + 1.0f) / 30.0f;
                    if (obj->part[i]->color.r > 1.0f)
                        obj->part[i]->color.r = 1.0f;
                    obj->part[i]->color.g = obj->part[i]->color.b = obj->part[i]->color.r;
                }
                if (OWNER(obj)->pos.y + 300.0f < obj->part[i]->pos.y)
                    fx_randomize_particle(obj->part[i]);
            }
            if (--obj->timer == 0 || OWNER(obj)->state_id != PL_STATE_SPECIAL ||
                (OWNER(obj)->attack_kind != POWER_ATTACK_GROUND_Y &&
                 OWNER(obj)->attack_kind != POWER_ATTACK_AIR_Y) ||
                OWNER(obj)->step > 2) {
                obj->sub++;
                obj->timer = 20;
            }
            break;
        case 1:
            for (i = 0; i < 10; i++) {
                if (obj->part[i]->active) {
                    if (!RAND(10))
                        obj->part[i]->active = 0;
                    TURN(obj->part[i]);
                    obj->part[i]->vel.x += (float)RAND(3) + 3.0f;
                    PLACE(obj->part[i]);
                    if (obj->part[i]->color.r > 0.0f) {
                        obj->part[i]->color.r -= ((float)RAND(10) + 1.0f) / 30.0f;
                        if (obj->part[i]->color.r < 0.0f) {
                            obj->part[i]->color.r = 0.0f;
                            obj->part[i]->active = 0;
                        }
                        obj->part[i]->color.g = obj->part[i]->color.b = obj->part[i]->color.r;
                    }
                }
            }
            if (--obj->timer == 0)
                obj->state = 5;
            break;
        }
        break;
    case 1:
        if (OWNER(obj)->state_id == PL_STATE_SPECIAL ||
            (OWNER(obj)->attack_kind != POWER_ATTACK_GROUND_Y &&
             OWNER(obj)->attack_kind != POWER_ATTACK_AIR_Y)) {
            obj->state = 5;
            break;
        }
        switch (obj->sub) {
        case 0:
            obj->rot.y = (unsigned short)(obj->rot.y + 0x5B0);
            if (--obj->timer == 0 || OWNER(obj)->step > 2) {
                obj->flags |= DRAW_TINT;
                obj->tint.y = obj->tint.z = obj->tint.x = 1.0f;
                obj->timer = 20;
                obj->sub++;
            }
            break;
        case 1:
            obj->tint.y = obj->tint.z = obj->tint.x *= 0.899999976f;
            obj->rot.y = (unsigned short)(obj->rot.y + (*(short *)&OWNER(obj)->target_yaw) * 2);
            if (--obj->timer == 0)
                obj->state = 5;
            break;
        }
        break;
    case 2:
        switch (obj->sub) {
        case 0:
            for (i = 0; i < 10; i++) {
                TURN(obj->part[i]);
                PLACE(obj->part[i]);
                if (OWNER(obj)->pos.y + 300.0f < obj->part[i]->pos.y)
                    obj->part[i]->pos.y = obj->pos.y;
            }
            if (--obj->timer == 0 || OWNER(obj)->state_id != PL_STATE_SPECIAL ||
                (OWNER(obj)->attack_kind != POWER_ATTACK_GROUND_Y &&
                 OWNER(obj)->attack_kind != POWER_ATTACK_AIR_Y)) {
                obj->sub++;
                obj->timer = 20;
            }
            break;
        case 1:
            for (i = 0; i < 10; i++) {
                if (obj->part[i]->active) {
                    if (!RAND(10))
                        obj->part[i]->active = 0;
                    TURN(obj->part[i]);
                    obj->part[i]->vel.x += (float)RAND(3) + 3.0f;
                    PLACE(obj->part[i]);
                }
            }
            if (--obj->timer == 0)
                obj->state = 5;
            break;
        }
        break;
    case 4:
    case 5:
        obj_destroy(obj);
        break;
    }
}
