/* @unit 0c0357e0-0c03598c -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*SPR_BANK_SIZE))
typedef struct {
    char p000[3];
    signed char id; /* 0x0003 */
    char p004[5];
    signed char sub; /* 0x0009 */
    signed char step; /* 0x000A */
    char p00b[0x20 - 0x00B];
    Vec3 pos; /* 0x0020 */
    Rot3 rot; /* 0x002C */
    char p038[0x300 - 0x038];
    Joint mats[32]; /* 0x0300 */
    Joint mats2[128]; /* 0x1900 */
    char p7100[0x71A4 - 0x300 - 8 * 20 * 0xB0];
    signed char f71a4; /* 0x71A4 */
    unsigned char f71a5;
    char p71a6[0x71BA - 0x71A6];
    signed char state_id; /* 0x71BA */
    char p71bb[0x71DD - 0x71BB];
    signed char f71dd; /* 0x71DD */
    char p71de[0x71F1 - 0x71DE];
    signed char form; /* 0x71F1 */
    char p71f2[0x72D0 - 0x71F2];
} Pl;
#define PLAYER(n) (&((Pl *)g_players)[n])

/* Attaches a model to one of the owner's joints for time frames. The two players use different draw
   priorities. */
void fx_spawn_ryoma_joint_trail(Pl *owner, int time)
{
    GameObject *obj;
    ObjPart *part;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->id;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        if (owner->id) {
            obj->prio = LIGHT_P2;
        } else {
            obj->prio = LIGHT_P1;
        }
        obj->update = fx_tick_ryoma_joint_trail;
        obj->timer = 0;
        obj->count_a = time;
        obj->count_b = 0;
        for (i = 0; i < obj->nparts; i++) {
            part = obj->part[i];
            part->active = 1;
            part->flags = DRAW_POS_ROT;
            obj_part_set_model(part, SPR(owner->id), k_ryoma_trail_models[i]);
            if (!owner->form) {
                part->mtx_ptr = &owner->mats[12];
            } else {
                part->mtx_ptr = owner->mats2;
            }
        }
    }
}

/* Throws a small burst from the model at each frame listed in k_ryoma_trail_times, until the time
   is up. */
void fx_tick_ryoma_joint_trail(GameObject *obj)
{
    Vec3 offset;

    switch (obj->state) {
    case 0:
        obj->state++;
    case 1:
        obj->timer++;
        if (obj->timer == k_ryoma_trail_times[obj->count_b]) {
            offset.x = -5.0f;
            offset.y = -21.0f;
            offset.z = 18.0f;
            math_mat_transform_point(&offset, (Joint *)obj->part[0]->mtx);
            fx_spawn_table_burst(&offset, 0, 0.125f);
            obj->count_b++;
        }
        if (obj->timer >= obj->count_a) {
            obj->state++;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
