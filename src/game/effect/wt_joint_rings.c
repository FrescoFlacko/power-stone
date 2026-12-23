/* @unit 0c037ab8-0c037d88 -macsave=1 -extra=a=400 */
#define OWN_game_should_end_effects
#define OWN_g_players
#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"

extern void obj_part_set_model(ObjPart *part, void *res, char id);
extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern int game_should_end_effects(GameObject *o);

void obj_spawn_wt_joint_rings(GameObject *owner)
{
    GameObject *o;
    int i;

    if ((o = obj_create(1, 1, 3, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = owner->slot;
        o->update = obj_tick_wt_joint_rings;
        o->owner = owner;
        o->flags = 15;
        o->prio = 25;
        o->pos.x = 0.0f;
        o->pos.y = 0.0f;
        o->pos.z = -500.0f;
        o->rot.x = 0;
        o->rot.y = 0;
        o->rot.z = 0;
        for (i = 0; i < 3; i++) {
            obj_part_set_model(o->part[i],
                               ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * 24),
                               i + 23);
            o->part[i]->active = 1;
            o->part[i]->flags = 63;
            o->part[i]->scale.x = 0.0f;
            o->part[i]->scale.y = 0.0f;
            o->part[i]->scale.z = 0.0f;
            o->part[i]->rot.z = 0;
        }
    }
}

void obj_tick_wt_joint_rings(GameObject *o)
{
    Vec3 t;
    int i;

    if (game_should_end_effects(o)) {
        o->state = 4;
    }
    switch (o->state) {
    case 0:
        o->part[0]->scale.x = 1.0f;
        o->part[0]->scale.y = 1.0f;
        o->part[0]->scale.z = 1.0f;
        o->part[0]->active = 0;
        o->part[1]->active = 0;
        o->part[2]->active = 0;
        o->timer = 100;
        o->state++;
    case 1:
        thunk_math_mat_get_translate(
            &PLAYER(o->owner->slot)->body[PLAYER(o->owner->slot)->power_form][18], &t);
        o->pos.x = t.x;
        o->pos.y = t.y;
        o->pos.z = t.z;
        if (--o->timer == 0) {
            o->part[0]->active = 0;
            o->part[1]->active = 1;
            o->part[2]->active = 1;
            o->timer = 36;
            o->state++;
        }
        break;
    case 2:
        thunk_math_mat_get_translate(
            &PLAYER(o->owner->slot)->body[PLAYER(o->owner->slot)->power_form][18], &t);
        o->pos.x = t.x;
        o->pos.y = t.y;
        o->pos.z = t.z;
        for (i = 0; i < 3; i++) {
            o->part[i]->scale.x += 0.049999997f;
            o->part[i]->scale.y += 0.049999997f;
            o->part[i]->scale.z += 0.049999997f;
            o->part[i]->rot.z += -182;
        }
        if (--o->timer == 0) {
            o->state++;
        }
        break;
    case 3:
    case 4:
        obj_destroy(o);
        break;
    }
}
