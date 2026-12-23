/* @unit 0c0355cc-0c0357e0 -macsave=1 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct Player {
    unsigned char f0, active, f2;
    signed char id;
    char p04[0x20 - 4];
    Vec3 pos;
    Rot3 rot;
    char p38[0x21F0 - 0x38];
    char mat0[0x3690 - 0x21F0];
    char mat1[0x7198 - 0x3690];
    short f7198;
    char p719a[0x71BA - 0x719A];
    signed char f71ba;
    char p71bb[0x71F1 - 0x71BB];
    signed char f71f1;
    char p71f2[0x72D0 - 0x71F2];
} Player;
#define PLAYER(n) ((Player *)(((char *)g_players) + (unsigned short)((n)*0x72D0)))

void fx_spawn_ryoma_st11_rising(Player *owner)
{
    GameObject *o;
    ObjPart *part;
    int i;

    if ((o = obj_create(5, 1, 2, 0)) != 0) {
        o->active = 1;
        o->slot = owner->id;
        o->visible = 1;
        o->flags = 15;
        o->owner = (GameObject *)owner;
        if (owner->id) {
            o->prio = 4;
        } else {
            o->prio = 2;
        }
        o->update = fx_tick_ryoma_st11_rising;
        o->rot = owner->rot;
        o->pos = owner->pos;
        o->count_b = owner->f7198;
        for (i = 0; i < o->nparts; i++) {
            part = o->part[i];
            part->active = 1;
            part->flags = 15;
            obj_part_set_model(part, ((char *)g_spr_bank_player_fx) + (signed char)(owner->id * 24),
                               k_ryoma_rising_models[i]);
            if (i == 0) {
                if (!owner->f71f1) {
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

void fx_tick_ryoma_st11_rising(GameObject *o)
{
    ObjPart *part;

    if (((Player *)o->owner)->f71ba != 21) {
        obj_destroy(o);
        return;
    }
    switch (o->state) {
    case 0:
        o->state++;
    case 1:
        part = o->part[1];
        math_vec3_add(&part->pos, &part->pos, &part->vel);
        o->part[1]->rot.x += 0x2000;
        o->part[1]->vel.y -= 1.0f;
        if (o->count_b != PLAYER(o->slot)->f7198) {
            o->state++;
        }
        if (PLAYER(o->slot)->active == 0) {
            o->state++;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
