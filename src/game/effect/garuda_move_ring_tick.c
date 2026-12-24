/* @unit 0c0c00aa-0c0c033c @fill 00 -extra=a=400 */
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

extern char g_spr_bank_player_fx[];
typedef struct {
    char p[0x71BA];
    signed char state;
} Own;
#define STATE(o) (((Own *)(o))->state)

/* Turns and fades Garuda's aura parts */
void fx_update_garuda_spin_aura(GameObject *obj)
{
    int owner_state;

    if (game_should_end_effects() == 1)
        obj->state = -1;
    owner_state = STATE(obj->owner);
    if (owner_state != 11)
        if (owner_state != 28)
            obj->state = -1;
    obj->hit_on[0] = obj->hit_on[1] = obj->hit_on[2] = 2;
    switch (obj->state) {
    case 0:
        switch (obj->sub) {
        case 0:
            obj->part[0]->rot.y -= 970;
            obj->part[1]->rot.y += 970;
            obj->part[1]->color.r = (float)obj->timer / 15.0f;
            obj->part[1]->color.g = (float)obj->timer / 15.0f;
            obj->part[1]->color.b = (float)obj->timer / 15.0f;
            obj->part[0]->color.r = (float)obj->timer / 15.0f;
            obj->part[0]->color.g = (float)obj->timer / 15.0f;
            if ((obj->part[0]->color.b = (float)obj->timer / 15.0f) >= 1.0f) {
                obj->part[0]->color.r = obj->part[0]->color.g = obj->part[0]->color.b = 1.0f;
                obj->part[1]->color.r = obj->part[1]->color.g = obj->part[1]->color.b = 1.0f;
                obj_part_change_model(
                    obj->part[0], g_spr_bank_player_fx + (signed char)(obj->slot * SPR_BANK_SIZE),
                    21);
                obj_part_change_model(
                    obj->part[1], g_spr_bank_player_fx + (signed char)(obj->slot * SPR_BANK_SIZE),
                    21);
                obj->part[0]->rot.y += 10922;
                obj->part[1]->rot.y -= 10922;
                obj->sub++;
            }
            obj->timer++;
            break;
        case 1:
            if (obj->owner->work_d == 1) {
                obj->part[0]->rot.z += 3640;
                obj->part[1]->rot.z -= 3640;
                obj->sub++;
            }
            break;
        case 2:
            if (obj->owner->work_d == 2) {
                obj->timer = 4;
                obj->sub++;
            }
            break;
        case 3:
            obj->part[1]->color.r = (float)obj->timer / 4.0f;
            obj->part[1]->color.g = (float)obj->timer / 4.0f;
            obj->part[1]->color.b = (float)obj->timer / 4.0f;
            obj->part[0]->color.r = (float)obj->timer / 4.0f;
            obj->part[0]->color.g = (float)obj->timer / 4.0f;
            if ((obj->part[0]->color.b = (float)obj->timer / 4.0f) <= 0.0f) {
                obj->part[0]->color.r = obj->part[0]->color.g = obj->part[0]->color.b = 0.0f;
                obj->part[1]->color.r = obj->part[1]->color.g = obj->part[1]->color.b = 0.0f;
                obj->state++;
            }
            obj->timer--;
            break;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
