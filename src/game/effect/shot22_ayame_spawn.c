/* @unit 0c0c0c70-0c0c0e3c -extra=a=400 */
#define OWN_g_spr_bank_player_fx
#define OWN_math_cos_angle16
#define OWN_math_sin_angle16
#include "game/globals.h"
#include "game/protos.h"

extern char g_spr_bank_player_fx[];
#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*24))
extern float math_cos_angle16();
extern float math_sin_angle16();
extern void fx_spawn_linked_effect(char id, void *a, GameObject *o, void *res, int n, int m, int k,
                                   Vec3 *u, Vec3 *v);

void fx_spawn_22(GameObject *owner)
{
    GameObject *o;

    if ((o = obj_create(1, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = owner->slot;
        o->flags = 5;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->timer = 0;
        o->count_a = 0;
        o->update = fx_update_22;
        o->owner = owner;
        o->pos = owner->pos;
        o->pos.x += math_cos_angle16(0x14000 - owner->rot.y) * k_fx_spawn_22_pos.x;
        o->pos.y += k_fx_spawn_22_pos.y;
        o->pos.z += math_sin_angle16(0x14000 - owner->rot.y) * k_fx_spawn_22_pos.z;
        o->rot = owner->rot;
        o->scale = k_fx_spawn_22_scale;
        o->vel.x = math_cos_angle16(0x14000 - o->rot.y) * 40.0f;
        o->vel.y = 0.0f;
        o->vel.z = math_sin_angle16(0x14000 - o->rot.y) * 40.0f;
        o->hit_a = 3;
        o->hit_b = 1;
        o->hit_on[1] = 1;
        obj_set_record_char(o, 125);
        obj_part_set_model(o->part[0], SPR(owner->slot), 3);
        o->part[0]->active = 1;
        o->part[0]->flags = 11;
        o->part[0]->rot.z = 0x4000;
        fx_spawn_linked_effect(owner->slot, ((char *)o->mtx), o, SPR(owner->slot), 5, 120, 111,
                               &k_ayame_shot22_link_left, &k_ayame_shot22_link_right);
    }
}
