/* @unit 0c03de24-0c03dfd0 -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"

#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*24))
extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))

void fx_spawn_valgas_jnt_flash(GameObject *owner)
{
    GameObject *o;
    ObjPart *part;
    float s;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        o->update = fx_tick_valgas_jnt_flash;
        o->pos = k_valgas_jnt_flash_pos;
        o->scale = k_valgas_jnt_flash_scale;
        o->rot = k_valgas_jnt_flash_rot;
        o->attach_mtx = 0;
        o->owner = owner;
        part = o->part[0];
        part->active = 1;
        obj_part_set_model(part, SPR(owner->slot), 2);
        part->flags = 0x23F;
        s = 0.39999998f;
        part->scale.x = s;
        part->scale.y = s;
        *(Vec3 *)&part->color.r = k_valgas_jnt_flash_scale;
        thunk_math_mat_get_translate(
            &PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form][15], &part->pos);
    }
}

void fx_tick_valgas_jnt_flash(GameObject *o)
{
    ObjPart *part = o->part[0];

    part->pos.y += 4.0f;
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 4;
    case 1:
        if (--o->timer == 0) {
            o->state++;
        }
        break;
    case 2:
        part->color.r -= 0.125f;
        part->color.g -= 0.125f;
        part->color.b -= 0.125f;
        if (part->color.b <= 0.0f) {
            o->state++;
        }
        break;
    case 3:
        obj_destroy(o);
        break;
    }
}
