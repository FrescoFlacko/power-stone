/* @unit 0c0abe44-0c0abf64 @data 0c152d90-0c152d98 @fill 00 -macsave=1 -extra=a=400 */
/* Change of the object mode. */

#define OWN_g_players
#define OWN_obj_set_mode_owner
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern Vec3 g_vec3_zero_339c90;
extern Vec3 g_vec3_zero_339ca8;
extern Fighter g_players[2];

/* Starts a mode and hands the object to a fighter (0, 1) or to nobody (2). Objects to carry and poles also get
   their part transform and alpha back. */
void obj_set_mode_owner(GameObject *obj, signed char mode, signed char owner)
{
    obj->state = 0;
    obj->sub = 0;
    obj->timer = 0;
    obj->count_a = 0;
    obj->mode = mode;
    if (((signed char)obj->cls) == OBJ_CLASS_STAGE && obj->kind == 16)
        return;
    if (((signed char)obj->cls) == OBJ_CLASS_STAGE) {
        if (obj->kind == OBJ_KIND_CARRY || obj->kind == OBJ_KIND_CLIMB) {
            obj->part[0]->pos = g_vec3_zero_339c90;
            (*(Vec3 *)&obj->part[0]->rot) = g_vec3_zero_339ca8;
            obj->alpha = 1.0f;
            if (((signed char)obj->cls) == OBJ_CLASS_STAGE) {
                if (obj->kind == OBJ_KIND_CARRY || obj->kind == OBJ_KIND_CLIMB) {
                    obj->slot = owner;
                }
            }
        }
    }
    if (((signed char)obj->cls) == OBJ_CLASS_SHOT && obj->kind == OBJ_KIND_ITEM) {
        obj->slot = owner;
    }
    if (owner == 2) {
        obj->owner = 0;
    } else {
        obj->owner = (GameObject *)(&g_players[(unsigned short)owner]);
    }
}

/* Forgets what a fighter can reach. */
void obj_clear_slot_contact(signed char slot)
{
    signed char classes[2] = {2, 3};
    signed char i;
    GameObject *obj;

    for (i = 0; i < 2; i++) {
        for (obj = g_obj_class_head[classes[i]]; obj != 0; obj = obj->next) {
            obj->touched[slot] = 0;
        }
    }
}
