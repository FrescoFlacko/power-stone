/* @unit 0c039ed8-0c03a024 -macsave=1 -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    char pad[0x580];
    Joint m8;
    char pad2[0xDC0 - 0x580 - 0xB0];
} MatSet;

typedef struct {
    char p000[3];
    signed char id;
    char p004[0x300 - 0x004];
    MatSet mats[8];
    char p7100[0x71A4 - 0x300 - 8 * 0xDC0];
    signed char f71a4;
    unsigned char f71a5;
    char p71a6[0x71F1 - 0x71A6];
    signed char form;
} Pl;


void fx_spawn_ayame_atk_glint(Pl *owner, int param)
{
    GameObject *o;
    ObjPart *part;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = owner->id;
        o->flags = 13;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->timer = 0;
        o->count_a = param;
        o->count_b = owner->f71a4;
        o->count_c = owner->f71a5;
        o->pos = k_ayame_atk_glint_pos;
        o->rot = k_ayame_atk_glint_rot;
        o->scale = k_ayame_atk_glint_scale;
        o->owner = (GameObject *)owner;
        o->attach_mtx = &owner->mats[owner->form].m8;
        o->update = fx_tick_ayame_atk_glint;
        part = o->part[0];
        obj_part_set_model(part, ((char *)g_spr_bank_player_fx) + (signed char)(owner->id * 24),
                           19);
        part->active = 1;
        part->flags = 1;
    }
}

void fx_tick_ayame_atk_glint(GameObject *o)
{
    Pl *pl;

    if (++o->timer >= o->count_a) {
        obj_destroy(o);
        return;
    }
    pl = (Pl *)o->owner;
    if (o->count_b != pl->f71a4 || o->count_c != pl->f71a5) {
        obj_destroy(o);
    }
}
