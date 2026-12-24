/* @unit 0c038a0c-0c038b98 -macsave=1 -extra=a=400 */

#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern int game_should_end_effects(GameObject *o);

void fx_tick_jack_short_flash(GameObject *o);

/* Attaches a flash model to one of Jack's powered-form joints; idx picks the joint. */
void fx_spawn_jack_short_flash(Fighter *owner, unsigned char idx)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = owner->slot;
        obj->update = fx_tick_jack_short_flash;
        obj->owner = (GameObject *)owner;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->attach_mtx = (void *)(&owner->body[1][k_jack_flash_parts[idx]]);
        obj->count_c = idx;
        obj->pos.x = 0.0f;
        obj->pos.y = 0.0f;
        obj->pos.z = 0.0f;
        obj->rot.x = 0;
        obj->rot.y = 0;
        obj->rot.z = 0;
        obj->scale.x = 1.0f;
        obj->scale.y = 1.0f;
        obj->scale.z = 1.0f;
        obj_part_set_model(
            obj->part[0],
            ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * SPR_BANK_SIZE), 7);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE;
        obj->part[0]->scale.x = 3.0f;
        obj->part[0]->scale.y = 1.5f;
        obj->part[0]->scale.z = 1.5f;
        obj->part[0]->rot.x = 0;
        obj->part[0]->rot.y = 0;
        obj->part[0]->rot.z = 0;
    }
}

/* Keeps the flash until the special move is past step 3 or over. */
void fx_tick_jack_short_flash(GameObject *obj)
{
    if (game_should_end_effects(obj)) {
        obj->state = 3;
    }
    switch (obj->state) {
    case 0:
        obj->timer = 3;
        obj->state++;
    case 1:
        if (((Fighter *)obj->owner)->step2 > 3 ||
            ((Fighter *)obj->owner)->state_id != PL_STATE_SPECIAL) {
            obj->state++;
        }
        break;
    case 2:
    case 3:
        obj_destroy(obj);
        break;
    }
}
