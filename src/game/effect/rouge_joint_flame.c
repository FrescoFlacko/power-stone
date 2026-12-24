/* @unit 0c03c904-0c03cb28 -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))

void fx_spawn_rouge_joint_flame(owner, k) GameObject *owner;
char k;
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_rouge_joint_flame;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->owner = owner;
        obj->kind = k;
        thunk_math_mat_get_translate(
            &PLAYER(owner->owner->slot)->body[PLAYER(owner->owner->slot)->power_form][4],
            &obj->pos);
        obj->pos.y += 50.0f;
        obj->rot.y = k * ANGLE_90;
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE;
        obj_part_set_model(
            obj->part[0],
            ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * SPR_BANK_SIZE), 9);
        obj->part[0]->scale.x = 0.099999994f;
        obj->part[0]->scale.y = 0.099999994f;
        obj->part[0]->scale.z = 0.099999994f;
    }
}

/* Spawns the four variants of this effect */
void fx_spawn_rouge_joint_flame_set(GameObject *owner)
{
    int i;

    for (i = 0; i < 4; i++)
        fx_spawn_rouge_joint_flame(owner, i);
}

void fx_tick_rouge_joint_flame(GameObject *obj)
{
    if (!obj->owner) {
        obj_destroy(obj);
        return;
    }
    obj->visible = obj->owner->visible;
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 60;
        obj->vel = obj->pos;
    case 1:
        if (--obj->timer < 0)
            obj->state++;
        obj->rot.y += 910;
        obj->rot.y &= ANGLE_MASK;
        obj->pos.x = obj->vel.x + math_sin_angle16(obj->rot.y) * 50.0f;
        obj->pos.z = obj->vel.z + math_cos_angle16(obj->rot.y) * 50.0f;
        obj->part[0]->rot.y += 3640;
        obj->part[0]->rot.y &= ANGLE_MASK;
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
