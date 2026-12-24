/* @unit 0c0355cc-0c0357e0 -macsave=1 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct Player {
    unsigned char f0, active, f2;
    signed char id;
    char p04[0x20 - 4];
    Vec3 pos;
    Rot3 rot;
    char p38[0x21F0 - 0x38];
    char mat0[0x3690 - 0x21F0];
    char mat1[0x7198 - 0x3690];
    short motion_base;
    char p719a[0x71BA - 0x719A];
    signed char state_id;
    char p71bb[0x71F1 - 0x71BB];
    signed char power_form;
    char p71f2[0x72D0 - 0x71F2];
} Player;
#define PLAYER(n) ((Player *)(((char *)g_players) + (unsigned short)((n)*0x72D0)))

/* Spawns the two-part prop of Ryoma's victory pose: one part stays on his body and the other is
   thrown into the air in front of him. */
void fx_spawn_ryoma_st11_rising(Player *owner)
{
    GameObject *obj;
    ObjPart *part;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->id;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->owner = (GameObject *)owner;
        if (owner->id) {
            obj->prio = LIGHT_P2;
        } else {
            obj->prio = LIGHT_P1;
        }
        obj->update = fx_tick_ryoma_st11_rising;
        obj->rot = owner->rot;
        obj->pos = owner->pos;
        obj->count_b = owner->motion_base;
        for (i = 0; i < obj->nparts; i++) {
            part = obj->part[i];
            part->active = 1;
            part->flags = DRAW_POS_ROT;
            obj_part_set_model(
                part, ((char *)g_spr_bank_player_fx) + (signed char)(owner->id * SPR_BANK_SIZE),
                k_ryoma_rising_models[i]);
            if (i == 0) {
                if (!owner->power_form) {
                    part->mtx_ptr = owner->mat0;
                } else {
                    part->mtx_ptr = owner->mat1;
                }
            } else {
                part->pos.z = 140.0f;
                part->vel.x = 0.0f;
                part->vel.y = 27.0f;
                part->vel.z = 1.0f;
            }
        }
    }
}

/* Throws the second part up with gravity while it spins. It ends when the pose or its motion
   changes, or the fighter is no longer active. */
void fx_tick_ryoma_st11_rising(GameObject *obj)
{
    ObjPart *part;

    if (((Player *)obj->owner)->state_id != PL_STATE_RESULT_POSE) {
        obj_destroy(obj);
        return;
    }
    switch (obj->state) {
    case 0:
        obj->state++;
    case 1:
        part = obj->part[1];
        math_vec3_add(&part->pos, &part->pos, &part->vel);
        obj->part[1]->rot.x += ANGLE_45;
        obj->part[1]->vel.y -= 1.0f;
        if (obj->count_b != PLAYER(obj->slot)->motion_base) {
            obj->state++;
        }
        if (PLAYER(obj->slot)->active == 0) {
            obj->state++;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
