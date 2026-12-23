/* @unit 0c037d88-0c0380d4 -extra=a=400 -macsave=1 */
#define OWN_g_players
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *part, void *res, char id);
extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*24))
extern int game_should_end_effects(void);
extern void fx_spawn_jack_blade_spin_flash(GameObject *o, int n);
#define OWNER ((Fighter *)o->owner)
void fx_tick_jack_blade_glint(GameObject *o);

void fx_spawn_jack_blade_glint(GameObject *owner, unsigned char n)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = owner->slot;
        o->update = fx_tick_jack_blade_glint;
        o->owner = owner;
        o->flags = 31;
        o->prio = 25;
        o->count_c = n;
        thunk_math_mat_get_translate(
            &PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form][k_jack_glint_parts[n]], &o->pos);
        obj_part_set_model(o->part[0], SPR(owner->slot), 0);
        o->part[0]->active = 1;
        o->part[0]->flags = 31;
        o->part[0]->scale.x = 3.0f;
        o->part[0]->scale.y = 1.5f;
        o->part[0]->scale.z = 1.5f;
        o->part[0]->rot.x = 0;
        o->part[0]->rot.y = 0;
        o->part[0]->rot.z = 0;
    }
}

void fx_tick_jack_blade_glint(GameObject *o)
{
    if (game_should_end_effects())
        o->state = 4;
    switch (o->state) {
    case 0:
        o->timer = 3;
        o->state++;
    case 1:
        if (o->owner->step2 > 5 || OWNER->state_id != 11) {
            o->part[0]->active = 0;
            o->timer = 20;
            o->state++;
            break;
        }
        thunk_math_mat_get_translate(
            &PLAYER(o->owner->slot)
                 ->body[PLAYER(o->owner->slot)->power_form][k_jack_glint_parts[o->count_c]],
            &o->pos);
        if (k_jack_glint_parts[o->count_c] == 8) {
            o->rot.x = OWNER->hand_l[OWNER->power_form][0].rot.x + 0x4000;
            o->rot.y = o->owner->rot.y;
            o->rot.z = 0;
            o->scale.x = OWNER->hand_l[OWNER->power_form][0].scale.x;
            o->scale.y = OWNER->hand_l[OWNER->power_form][0].scale.y;
            o->scale.z = OWNER->hand_l[OWNER->power_form][0].scale.z;
        } else {
            o->rot.x = OWNER->extra[OWNER->power_form][0].rot.x + 0x4000;
            o->rot.y = o->owner->rot.y;
            o->rot.z = 0;
            o->scale.x = OWNER->extra[OWNER->power_form][0].scale.x;
            o->scale.y = OWNER->extra[OWNER->power_form][0].scale.y;
            o->scale.z = OWNER->extra[OWNER->power_form][0].scale.z;
        }
        if (--o->timer == 0) {
            fx_spawn_jack_blade_spin_flash(o, 0);
            o->timer = 3;
        }
        break;
    case 2:
        if (--o->timer == 0)
            o->state++;
        break;
    case 3:
    case 4:
        obj_destroy(o);
        break;
    }
}
