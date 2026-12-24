/* @unit 0c04b054-0c04b1f0 -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_res_kyoutsuu
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern ResModel g_spr_bank_player_fx[];
#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*SPR_BANK_SIZE))
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern char g_res_kyoutsuu[];
void fx_tick_hitreact_flash(GameObject *o);

/* Attaches a flash model to the player's root joint, 50 units along it. */
void fx_spawn_hitreact_flash(char slot)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = slot;
        obj->visible = 1;
        obj->state = 0;
        obj->timer = 0;
        obj->kind = 0;
        obj->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_hitreact_flash;
        obj->owner = (GameObject *)PLAYER(slot);
        obj->alpha = 1.0f;
        obj->rot.x = ANGLE_90;
        obj->scale = k_hitreact_flash_scale;
        obj_part_set_model(obj->part[0], g_res_kyoutsuu, 49);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj->attach_mtx = PLAYER(obj->slot)->body[PLAYER(obj->slot)->power_form];
        obj->pos.y = 50.0f;
    }
}

/* Flickers the flash's size on a four-frame cycle for 30 frames, fading it out over the second
   half. */
void fx_tick_hitreact_flash(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        if (++obj->timer >= 15) {
            obj->state++;
            obj->timer = 0;
        }
        obj->scale.x = 0.5f + 0.25f * (float)(obj->timer % 4);
        obj->scale.y = 0.5f + 0.25f * (float)(obj->timer % 4);
        break;
    case 1:
        if (++obj->timer >= 15) {
            obj->state++;
        }
        obj->alpha -= 0.0714285672f;
        obj->scale.x = 0.5f + 0.25f * (float)(obj->timer % 4);
        obj->scale.y = 0.5f + 0.25f * (float)(obj->timer % 4);
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
