/* @unit 0c0bc690-0c0bcc64 -extra=a=400 */

#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_set_record_char(GameObject *, int);
extern int game_should_end_effects(void);
extern float math_rand_float(void);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern ResModel g_spr_bank_player_fx[2];

void fx_update_17(GameObject *o);

/* Throws one piece of rock (shot 17) in a random direction. Kinds 0 and 2 are fast pieces with
   attack record 118, but kind 2 starts with its hits switched off. Kinds 1 and 3 are slower pieces
   for show only; kind 3 starts at the owner's owner. */
void fx_spawn_17(GameObject *owner, signed char kind)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_update_17;
        obj->pos = owner->pos;
        obj->rot = owner->rot;
        obj->vel.x = obj->vel.y = obj->vel.z = 0.0f;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->state = kind;
        obj->sub = 0;

        switch (kind) {
        case 0:
        case 2:
            obj_part_set_model(obj->part[0], &g_spr_bank_player_fx[owner->slot], 2);
            obj->part[0]->active = 1;
            obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
            obj->part[0]->color.a = 1.0f;
            obj->hit_a = 2;
            obj->hit_b = 2;
            obj_set_record_char(obj, 118);
            if (kind == 2) {
                obj->hit_on[0] = obj->hit_on[1] = obj->hit_on[2] = 1;
            }
            obj->part[0]->scale.x = obj->part[0]->scale.y = obj->part[0]->scale.z =
                k_fx_spawn_17_scale[(unsigned int)(math_rand_float() * RAND_SPAN) % 8] + 3.0f;
            obj->rot.x += (int)((float)((unsigned int)(math_rand_float() * RAND_SPAN) % 360) *
                                ANGLE_TURN / DEGREES_TURN);
            obj->rot.y += (int)((float)((unsigned int)(math_rand_float() * RAND_SPAN) % 360) *
                                ANGLE_TURN / DEGREES_TURN);
            obj->rot.z += (int)((float)((unsigned int)(math_rand_float() * RAND_SPAN) % 360) *
                                ANGLE_TURN / DEGREES_TURN);
            obj->rot.x &= ANGLE_MASK;
            obj->rot.y &= ANGLE_MASK;
            obj->rot.z &= ANGLE_MASK;
            obj->vel.x = math_cos_angle16(HEADING_BASE - obj->rot.y) *
                         math_sin_angle16(HEADING_BASE - obj->rot.x) * 60.0f;
            obj->vel.z = math_sin_angle16(HEADING_BASE - obj->rot.y) *
                         math_sin_angle16(HEADING_BASE - obj->rot.x) * 60.0f;
            obj->vel.y = -(math_cos_angle16(HEADING_BASE - obj->rot.x) * 60.0f);
            obj->owner = owner;
            obj->timer = 10;
            break;

        case 1:
        case 3:
            if (kind == 3) {
                obj->pos = owner->owner->pos;
                /* never runs: steers SHC's register and scheduling choices (README.md) */
                if (0U) {
                    obj->vel.x = math_cos_angle16(0);
                    obj->vel.x = ANGLE_TURN;
                    obj->vel.x = 360.0f;
                    obj->vel.y = 360.0f;
                    obj->vel.x = math_sin_angle16(0);
                    obj->vel.y = math_sin_angle16(0);
                    obj->vel.x = 255.0f;
                    obj->vel.y = 255.0f;
                    obj->vel.x = math_rand_float();
                    obj->vel.y = math_rand_float();
                    owner->rot.x = HEADING_BASE;
                    owner->rot.y = HEADING_BASE;
                    owner->rot.z = 360;
                }
            }
            obj_part_set_model(obj->part[0], &g_spr_bank_player_fx[owner->slot], 2);
            obj->part[0]->active = 1;
            obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
            obj->part[0]->color.a = 1.0f;
            obj->part[0]->scale.x = obj->part[0]->scale.y = obj->part[0]->scale.z =
                k_fx_spawn_17_scale[(unsigned int)(math_rand_float() * RAND_SPAN) % 8] + 2.0f;
            obj->rot.x += (int)((float)((unsigned int)(math_rand_float() * RAND_SPAN) % 360) *
                                ANGLE_TURN / DEGREES_TURN);
            obj->rot.z += (int)((float)((unsigned int)(math_rand_float() * RAND_SPAN) % 360) *
                                ANGLE_TURN / DEGREES_TURN);
            obj->vel.x = math_cos_angle16(HEADING_BASE - obj->rot.y) *
                         math_sin_angle16(HEADING_BASE - obj->rot.x) * 30.0f;
            obj->vel.z = math_sin_angle16(HEADING_BASE - obj->rot.y) *
                         math_sin_angle16(HEADING_BASE - obj->rot.x) * 30.0f;
            obj->vel.y = -(math_cos_angle16(HEADING_BASE - obj->rot.x) * 30.0f);
            obj->owner = owner;
            obj->timer = 4;
            break;
        }
    }
}

/* Tumbles the piece outwards, then fades it out over four frames: after ten frames for kinds 0 and
   2, after four for kinds 1 and 3. */
void fx_update_17(GameObject *obj)
{
    if (game_should_end_effects() == 1) {
        obj->state = -1;
    }

    switch (obj->state) {
    case 0:
    case 2:
        switch (obj->sub) {
        case 0:
            if (--obj->timer == 0) {
                obj->hit_on[0] = obj->hit_on[1] = obj->hit_on[2] = 1;
                obj->timer = 4;
                obj->sub++;
            }
            break;
        case 1:
            if ((obj->part[0]->color.a = (float)obj->timer / 4.0f) <= 0.0f) {
                obj->state = 10;
            }
            obj->timer--;
            break;
        }
        obj->pos.x += obj->vel.x;
        obj->pos.z += obj->vel.z;
        obj->pos.y += obj->vel.y;
        obj->part[0]->rot.x += 0x200;
        obj->part[0]->rot.y += 0x200;
        obj->part[0]->rot.z += 0x200;
        break;

    case 1:
    case 3:
        obj->hit_on[0] = obj->hit_on[1] = obj->hit_on[2] = 2;
        switch (obj->sub) {
        case 0:
            if (--obj->timer == 0) {
                obj->timer = 4;
                obj->sub++;
            }
            break;
        case 1:
            if ((obj->part[0]->color.a = (float)obj->timer / 4.0f) <= 0.0f) {
                obj->state = 10;
            }
            obj->timer--;
            break;
        }
        obj->pos.x += obj->vel.x;
        obj->pos.z += obj->vel.z;
        obj->pos.y += obj->vel.y;
        obj->part[0]->rot.x += 0x200;
        obj->part[0]->rot.y += 0x200;
        obj->part[0]->rot.z += 0x200;
        break;

    default:
        obj_destroy(obj);
        break;
    }
}
