/* @unit 0c0c2e5c-0c0c3268 -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#define OWN_math_cos_angle16
#define OWN_math_sin_angle16
#define OWN_obj_part_set_model
#define OWN_obj_set_record_char
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

extern void obj_part_set_model(ObjPart *, void *, int);
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern ResModel g_spr_bank_player_fx[];
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*SPR_BANK_SIZE))
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void obj_set_record_char(GameObject *o, int n);

/* Spawns Rouge's floating flame (shot 30) at joint 4 with attack record 119. */
void fx_spawn_30(GameObject *owner)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_update_30;
        obj->scale.x = obj->scale.y = obj->scale.z = 0.19999999f;
        obj->rot = owner->rot;
        thunk_math_mat_get_translate(&PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form][4],
                                     &obj->pos);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE;
        obj_part_set_model(obj->part[0], SPR(owner->slot), 9);
        obj->part[0]->scale.x = 1.0f;
        obj->part[0]->scale.y = 1.0f;
        obj->part[0]->scale.z = 1.0f;
        obj->owner = owner;
        obj->hit_a = 3;
        obj->hit_b = 3;
        obj_set_record_char(obj, 119);
        obj->hit_on[1] = 1;
        obj->hit_on[2] = 1;
    }
}

/* Flies the flame in a circle, bobbing on a sine wave, and drops a marker every eighth
   frame. After 120 frames, or when it hits, touches a wall or the owner's move ends, it stops
   hitting and darkens. */
void fx_update_30(GameObject *obj)
{
    Fighter *fighter;
    short phase;

    fighter = (Fighter *)obj->owner;
    if (!game_is_battle_active()) {
        obj_destroy(obj);
        return;
    }
    if (!obj->owner) {
        obj_destroy(obj);
        return;
    }
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 120;
        obj->vel.x = math_sin_angle16(obj->rot.y) * 8.0f;
        obj->vel.z = math_cos_angle16(obj->rot.y) * 8.0f;
        obj->vel.y = obj->pos.y;
    case 1:
        if (--obj->timer == 0 || obj->hit_count || obj->nwalls ||
            fighter->state_id != PL_STATE_SPECIAL || fighter->ctrl == PL_CTRL_THROWING ||
            fighter->step >= 2) {
            obj->state++;
            obj->timer = 10;
            obj->hit_on[0] = 1;
            obj->hit_on[1] = 1;
            obj->hit_on[2] = 1;
            obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_TINT;
            obj->part[0]->color.r = 1.0f;
            obj->part[0]->color.g = 1.0f;
            obj->part[0]->color.b = 1.0f;
        }
        obj->rot.y += 546;
        obj->rot.y &= ANGLE_MASK;
        obj->vel.x = math_sin_angle16(obj->rot.y) * 10.0f;
        obj->vel.z = math_cos_angle16(obj->rot.y) * 10.0f;
        obj->count_a += 0x200;
        phase = obj->count_a;
        obj->pos.y = math_sin_angle16(phase) * 20.0f;
        obj->pos.x += obj->vel.x;
        obj->pos.y += obj->vel.y;
        obj->pos.z += obj->vel.z;
        obj->part[0]->rot.y += 0x1111;
        obj->part[0]->rot.y &= ANGLE_MASK;
        if (obj->timer % 8 == 0) {
            fx_spawn_rouge_shot_marker(obj, 0);
        }
        break;
    case 2:
        if (--obj->timer == 0) {
            obj->state++;
        }
        obj->part[0]->color.r -= 0.099999994f;
        obj->part[0]->color.g -= 0.099999994f;
        obj->part[0]->color.b -= 0.099999994f;
        if (obj->part[0]->color.r < 0.0f) {
            obj->part[0]->color.r = 0.0f;
        }
        if (obj->part[0]->color.g < 0.0f) {
            obj->part[0]->color.g = 0.0f;
        }
        if (obj->part[0]->color.b < 0.0f) {
            obj->part[0]->color.b = 0.0f;
        }
        obj->count_a += 0x200;
        phase = obj->count_a;
        obj->pos.y = math_sin_angle16(phase) * 20.0f;
        obj->pos.x += obj->vel.x;
        obj->pos.y += obj->vel.y;
        obj->pos.z += obj->vel.z;
        obj->rot.y += 0x1111;
        obj->rot.y &= ANGLE_MASK;
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
