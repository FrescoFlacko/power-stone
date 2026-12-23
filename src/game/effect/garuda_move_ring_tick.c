/* @unit 0c0c00aa-0c0c033c @fill 00 -extra=a=400 */
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "game/protos.h"

extern char g_spr_bank_player_fx[];
typedef struct {
    char p[0x71BA];
    signed char state;
} Own;
#define STATE(o) (((Own *)(o))->state)

void fx_update_garuda_spin_aura(GameObject *o)
{
    int st;

    if (game_should_end_effects() == 1)
        o->state = -1;
    st = STATE(o->owner);
    if (st != 11)
        if (st != 28)
            o->state = -1;
    o->hit_on[0] = o->hit_on[1] = o->hit_on[2] = 2;
    switch (o->state) {
    case 0:
        switch (o->sub) {
        case 0:
            o->part[0]->rot.y -= 970;
            o->part[1]->rot.y += 970;
            o->part[1]->color.r = (float)o->timer / 15.0f;
            o->part[1]->color.g = (float)o->timer / 15.0f;
            o->part[1]->color.b = (float)o->timer / 15.0f;
            o->part[0]->color.r = (float)o->timer / 15.0f;
            o->part[0]->color.g = (float)o->timer / 15.0f;
            if ((o->part[0]->color.b = (float)o->timer / 15.0f) >= 1.0f) {
                o->part[0]->color.r = o->part[0]->color.g = o->part[0]->color.b = 1.0f;
                o->part[1]->color.r = o->part[1]->color.g = o->part[1]->color.b = 1.0f;
                obj_part_change_model(o->part[0], g_spr_bank_player_fx + (signed char)(o->slot * 24), 21);
                obj_part_change_model(o->part[1], g_spr_bank_player_fx + (signed char)(o->slot * 24), 21);
                o->part[0]->rot.y += 10922;
                o->part[1]->rot.y -= 10922;
                o->sub++;
            }
            o->timer++;
            break;
        case 1:
            if (o->owner->f0f == 1) {
                o->part[0]->rot.z += 3640;
                o->part[1]->rot.z -= 3640;
                o->sub++;
            }
            break;
        case 2:
            if (o->owner->f0f == 2) {
                o->timer = 4;
                o->sub++;
            }
            break;
        case 3:
            o->part[1]->color.r = (float)o->timer / 4.0f;
            o->part[1]->color.g = (float)o->timer / 4.0f;
            o->part[1]->color.b = (float)o->timer / 4.0f;
            o->part[0]->color.r = (float)o->timer / 4.0f;
            o->part[0]->color.g = (float)o->timer / 4.0f;
            if ((o->part[0]->color.b = (float)o->timer / 4.0f) <= 0.0f) {
                o->part[0]->color.r = o->part[0]->color.g = o->part[0]->color.b = 0.0f;
                o->part[1]->color.r = o->part[1]->color.g = o->part[1]->color.b = 0.0f;
                o->state++;
            }
            o->timer--;
            break;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
