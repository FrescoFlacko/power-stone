/* @unit 0c0318e0-0c03202c -macsave=1 -extra=a=400 */

#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    Joint m[20];
} Form;

typedef struct {
    char d[0x14A0];
} Form2;

typedef struct Player Player;
struct Player {
    char p0[3];
    signed char id; /* 0x0003 */
    char p4[0x20 - 4];
    Vec3 pos; /* 0x0020 */
    Rot3 rot; /* 0x002C */
    char p38[0x300 - 0x38];
    Form forms[2]; /* 0x0300 */
    Form2 face[4]; /* 0x1E80 */
    char p7100[0x71BA - 0x7100];
    signed char state_id; /* 0x71BA */
    char p71bb[0x71C8 - 0x71BB];
    Player *target; /* 0x71C8 */
    char p71cc[0x71F1 - 0x71CC];
    signed char form; /* 0x71F1 */
    char p71f2[0x72D0 - 0x71F2];
};


extern Player g_players[2];


/* Spawns one of Falcon's special-move effects. Modes 0 and 2 attach a wind model to the fighter,
   mode 1 puts three streaks on each of two joints, mode 3 grows a model at joint 7, and mode 10
   leaves a large wind model that follows the target. */
void fx_spawn_falcon_atk57(Player *owner, signed char mode)
{
    GameObject *obj;
    int i;

    switch (mode) {
    case 0:
    case 2:
        if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
            obj->active = 1;
            obj->slot = owner->id;
            obj->visible = 1;
            obj->prio = LIGHTS_DEFAULT;
            obj->update = fx_tick_falcon_atk57;
            obj->owner = (GameObject *)owner;
            obj->state = mode;
            obj->flags = DRAW_POS_ROT_SCALE;
            obj->pos.x = obj->pos.z = 0.0f;
            obj->pos.y = -22.0f;
            obj->rot = owner->rot;
            obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
            obj->part[0]->active = 1;
            obj->part[0]->flags = DRAW_POS_ROT_SCALE;
            obj_part_set_model(
                obj->part[0],
                ((char *)g_spr_bank_player_fx) + (signed char)(owner->id * SPR_BANK_SIZE), 3);
            obj->part[0]->scale.x = obj->part[0]->scale.y = obj->part[0]->scale.z = 1.0f;
            obj->attach_mtx = &g_players[obj->slot].face[g_players[obj->slot].form];
            obj->timer = 0;
            obj->count_a = 40;
        }
        break;
    case 1:
        if ((obj = obj_create(OBJ_CLASS_FX, 1, 6, 0)) != 0) {
            obj->active = 1;
            obj->slot = owner->id;
            obj->visible = 1;
            obj->prio = LIGHTS_DEFAULT;
            obj->update = fx_tick_falcon_atk57;
            obj->owner = (GameObject *)owner;
            obj->state = mode;
            obj->flags = DRAW_POS_ROT;
            obj->pos.x = obj->pos.z = obj->pos.y = 0.0f;
            obj->rot = owner->rot;
            obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
            for (i = 0; i < 6; i++) {
                obj->part[i]->active = 1;
                obj->part[i]->flags = DRAW_POS_ROT_SCALE;
                obj_part_set_model(
                    obj->part[i],
                    ((char *)g_spr_bank_player_fx) + (signed char)(owner->id * SPR_BANK_SIZE), 2);
                obj->part[i]->scale.x = 1.0f;
                obj->part[i]->scale.y = 0.0f;
                obj->part[i]->scale.z = 1.0f;
                obj->part[i]->pos.x = k_falcon_atk57_pos[i].x;
                obj->part[i]->pos.y = k_falcon_atk57_pos[i].y;
                obj->part[i]->pos.z = k_falcon_atk57_pos[i].z;
                if (i < 3) {
                    obj->part[i]->rot.z = 0x6000;
                    obj->part[i]->rot.x = ANGLE_45;
                    obj->part[i]->mtx_ptr =
                        &g_players[obj->slot].forms[g_players[obj->slot].form].m[11];
                } else {
                    obj->part[i]->rot.z = -0x6000;
                    obj->part[i]->rot.x = ANGLE_45;
                    obj->part[i]->mtx_ptr =
                        &g_players[obj->slot].forms[g_players[obj->slot].form].m[7];
                }
            }
            obj->timer = 0;
        }
        break;
    case 3:
        if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
            obj->active = 1;
            obj->slot = owner->id;
            obj->visible = 1;
            obj->prio = LIGHTS_DEFAULT;
            obj->update = fx_tick_falcon_atk57;
            obj->owner = (GameObject *)owner;
            obj->state = mode;
            obj->flags = DRAW_POS_ROT_SCALE;
            obj->scale.x = obj->scale.y = obj->scale.z = 0.099999994f;
            obj->attach_mtx =
                &((char *)g_players[obj->slot].forms[g_players[obj->slot].form].m[7].m)[0];
            obj->part[0]->active = 1;
            obj->part[0]->flags = DRAW_POS_ROT_SCALE;
            obj_part_set_model(
                obj->part[0],
                ((char *)g_spr_bank_player_fx) + (signed char)(owner->id * SPR_BANK_SIZE), 5);
            obj->part[0]->pos.x = obj->part[0]->pos.z = 0.0f;
            obj->part[0]->pos.y = -60.0f;
            obj->part[0]->scale.x = obj->part[0]->scale.y = obj->part[0]->scale.z = 1.0f;
            obj->part[0]->rot.x = ANGLE_90;
            obj->timer = 10;
        }
        break;
    case 10:
        if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
            obj->active = 1;
            obj->slot = owner->id;
            obj->visible = 1;
            obj->prio = LIGHTS_DEFAULT;
            obj->update = fx_tick_falcon_atk57;
            obj->owner = (GameObject *)owner;
            obj->state = mode;
            obj->flags = DRAW_POS_ROT_SCALE;
            obj->pos = owner->pos;
            obj->rot = owner->rot;
            obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
            obj->part[0]->active = 1;
            obj->part[0]->flags = DRAW_POS_ROT_SCALE;
            obj_part_set_model(
                obj->part[0],
                ((char *)g_spr_bank_player_fx) + (signed char)(owner->id * SPR_BANK_SIZE), 3);
            obj->part[0]->scale.x = obj->part[0]->scale.y = obj->part[0]->scale.z = 3.0f;
            obj->timer = 0;
            obj->count_a = 40;
        }
        break;
    }
}

/* Animates the effect by mode: modes 0 and 2 spin and pulse, mode 1 stretches the streaks out and
   back over 120 frames, mode 3 grows for ten frames and mode 10 follows the target's position.
   Modes 0, 1 and 3 end when the owner leaves the special-move state, and mode 2 when it stops
   jumping. */
void fx_tick_falcon_atk57(GameObject *obj)
{
    int i;
    float wave;

    switch (obj->state) {
    case 0:
        obj->timer += 55;
        wave =
            (math_sin_angle16((int)((float)obj->timer * ANGLE_TURN / DEGREES_TURN)) + 1.0f) / 2.0f;
        obj->scale.x = obj->scale.z = 0.79999995f + wave * 0.199999988f;
        obj->scale.y = 0.79999995f + wave * 0.79999995f;
        obj->rot.y = (obj->rot.y + 0x4321) & ANGLE_MASK;
        if (((Player *)obj->owner)->state_id != PL_STATE_SPECIAL) {
            obj->state = 5;
        }
        break;
    case 1:
        for (i = 0; i < 6; i++) {
            if (obj->timer < 30) {
                obj->part[i]->scale.y += 0.03333333134651184f;
            } else if (obj->timer > 100) {
                obj->part[i]->scale.y -= 0.049999997f;
            }
        }
        if (obj->timer++ > 120 || ((Player *)obj->owner)->state_id != PL_STATE_SPECIAL) {
            obj->state = 5;
        }
        break;
    case 2:
        obj->timer += 55;
        wave =
            (math_sin_angle16((int)((float)obj->timer * ANGLE_TURN / DEGREES_TURN)) + 1.0f) / 2.0f;
        if (obj->count_a > 30) {
            obj->scale.x = obj->scale.z = wave * 0.199999988f + 1.0f;
            obj->scale.y = wave * 0.79999995f + 1.0f;
        } else {
            obj->scale.x = obj->scale.z = wave * 0.199999988f + 0.5f;
            obj->scale.y = wave * 0.79999995f + 0.79999995f;
        }
        obj->rot.y = (obj->rot.y + 0x4321) & ANGLE_MASK;
        if (--obj->count_a == 0 || ((Player *)obj->owner)->state_id != PL_STATE_JUMP) {
            obj->state = 5;
        }
        break;
    case 3:
        obj->scale.x += 0.099999994f;
        obj->scale.z += 0.099999994f;
        obj->scale.y += 0.099999994f;
        if (--obj->timer <= 0 || ((Player *)obj->owner)->state_id != PL_STATE_SPECIAL) {
            obj->state = 5;
        }
        break;
    case 10:
        if (((Player *)obj->owner)->target != 0) {
            obj->pos = ((Player *)obj->owner)->target->pos;
        } else {
            obj->pos.x = obj->pos.y = obj->pos.z = 0.0f;
        }
        break;
    case 4:
    case 5:
        obj_destroy(obj);
        break;
    }
}
