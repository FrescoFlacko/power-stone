/* @unit 0c03adf8-0c03af38 -macsave=1 -extra=a=400 */
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern ResModel g_spr_bank_player_fx[2];

void fx_tick_ayame_atk_flash(GameObject *o);

/* Attaches a flash model to joint 8 of the fighter's current form, at a fixed offset and angle. */
void fx_spawn_ayame_atk_flash(Fighter *fighter)
{
    GameObject *obj;
    ObjPart *part;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = fighter->slot;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->timer = 0;
        obj->count_a = 0;
        obj->pos.x = -2.0f;
        obj->pos.y = -12.0f;
        obj->pos.z = 22.0f;
        obj->rot.x = 0xC17;
        obj->rot.y = 0xF99B;
        obj->rot.z = 0x1555;
        obj->scale = k_ayame_atk_flash_scale;
        obj->owner = (GameObject *)fighter;
        obj->attach_mtx = (char *)fighter->body[fighter->power_form][8].m;
        obj->update = fx_tick_ayame_atk_flash;
        part = obj->part[0];
        obj_part_set_model(part, &g_spr_bank_player_fx[fighter->slot], 9);
        part->active = 1;
        part->flags = DRAW_POS;
    }
}

/* Keeps the flash for 108 frames, or until the owner leaves its character-action state. */
void fx_tick_ayame_atk_flash(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        if (++obj->timer >= 108)
            obj->state++;
        if (((Fighter *)obj->owner)->state_id != PL_STATE_CHAR_ACTION) {
            obj->state++;
            return;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
