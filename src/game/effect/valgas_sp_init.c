/* @unit 0c03f2c8-0c03f434 -macsave=1 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    short a, b, c;
} Entry;
extern Entry k_valgas_sp_defs[10];

void fx_spawn_valgas_sp(GameObject *owner)
{
    GameObject *o;
    ObjPart *p;
    int i;

    if ((o = obj_create(5, 1, 10, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 33;
        o->prio = 25;
        o->update = fx_tick_valgas_sp;
        o->scale = k_valgas_sp_init_scale_one;
        o->rot = k_valgas_sp_init_rot;
        o->attach_mtx = 0;
        o->owner = owner;
        o->timer = 0;
        o->rot.x = 0;
        o->count_c = k_valgas_sp_defs[o->rot.x].a;
        o->count_b = k_valgas_sp_defs[o->rot.x].b;
        o->count_a = 1;
        for (i = 0; i < 9; i++) {
            p = o->part[i];
            p->active = 0;
            obj_part_set_model(p, ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * 24),
                               34);
            p->flags = 31;
            p->pos.z = 1.0f;
        }
        p = o->part[9];
        p->active = 1;
        obj_part_set_model(p, ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * 24), 38);
        p->flags = 0x21F;
        (*(Vec3 *)&p->color.r) = k_valgas_sp_init_scale_one;
        p->scale = k_valgas_sp_init_scale_zero;
        p->vel.x = 0.399999976f;
        p->rvel.x = 0;
        p->pos.z = 0.0f;
    }
}
