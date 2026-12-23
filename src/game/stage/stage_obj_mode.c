/* @unit 0c0abe44-0c0abf64 @data 0c152d90-0c152d98 @fill 00 -macsave=1 -extra=a=400 */

#define OWN_g_players
#define OWN_obj_set_mode_owner
#include "game/globals.h"
#include "game/protos.h"

extern Vec3 g_vec3_zero_339c90;
extern Vec3 g_vec3_zero_339ca8;
extern Fighter g_players[2];

void obj_set_mode_owner(GameObject *o, signed char mode, signed char owner)
{
    o->state = 0;
    o->sub = 0;
    o->timer = 0;
    o->count_a = 0;
    o->mode = mode;
    if (((signed char)o->cls) == 2 && o->kind == 16)
        return;
    if (((signed char)o->cls) == 2) {
        if (o->kind == 1 || o->kind == 2) {
            o->part[0]->pos = g_vec3_zero_339c90;
            (*(Vec3 *)&o->part[0]->rot) = g_vec3_zero_339ca8;
            o->alpha = 1.0f;
            if (((signed char)o->cls) == 2) {
                if (o->kind == 1 || o->kind == 2) {
                    o->slot = owner;
                }
            }
        }
    }
    if (((signed char)o->cls) == 3 && o->kind == 6) {
        o->slot = owner;
    }
    if (owner == 2) {
        o->owner = 0;
    } else {
        o->owner = (GameObject *)(&g_players[(unsigned short)owner]);
    }
}

void obj_clear_slot_contact(signed char slot)
{
    signed char classes[2] = {2, 3};
    signed char i;
    GameObject *o;

    for (i = 0; i < 2; i++) {
        for (o = g_obj_class_head[classes[i]]; o != 0; o = o->next) {
            o->touched[slot] = 0;
        }
    }
}
