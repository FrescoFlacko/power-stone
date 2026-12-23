/* @unit 0c0357e0-0c03598c -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*24))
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

void fx_spawn_ryoma_joint_trail(Pl *owner, int n)
{
    GameObject *o;
    ObjPart *part;
    int i;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = owner->id;
        o->visible = 1;
        o->flags = 15;
        if (owner->id) {
            o->prio = 4;
        } else {
            o->prio = 2;
        }
        o->update = fx_tick_ryoma_joint_trail;
        o->timer = 0;
        o->count_a = n;
        o->count_b = 0;
        for (i = 0; i < o->nparts; i++) {
            part = o->part[i];
            part->active = 1;
            part->flags = 15;
            obj_part_set_model(part, SPR(owner->id), k_ryoma_trail_models[i]);
            if (!owner->form) {
                part->mtx_ptr = &owner->mats[12];
            } else {
                part->mtx_ptr = owner->mats2;
            }
        }
    }
}

void fx_tick_ryoma_joint_trail(GameObject *o)
{
    Vec3 v;

    switch (o->state) {
    case 0:
        o->state++;
    case 1:
        o->timer++;
        if (o->timer == k_ryoma_trail_times[o->count_b]) {
            v.x = -5.0f;
            v.y = -21.0f;
            v.z = 18.0f;
            math_mat_transform_point(&v, (Joint *)o->part[0]->mtx);
            fx_spawn_table_burst(&v, 0, 0.125f);
            o->count_b++;
        }
        if (o->timer >= o->count_a) {
            o->state++;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
