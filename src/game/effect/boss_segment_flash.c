/* @unit 0c041820-0c0419a8 -extra=a=400 */

#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern void fx_follow_owner_boss_segment_flash(GameObject *o);
extern int fx_is_owner_ending_boss_segment_flash(GameObject *o);

void fx_tick_boss_segment_flash(GameObject *o);

/* Spawns the flash model that follows one of the boss's body segments. */
void fx_spawn_boss_segment_flash(GameObject *owner)
{
    GameObject *obj;
    ObjPart *part;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_boss_segment_flash;
        obj->pos = k_boss_segment_flash_pos;
        obj->scale = k_boss_segment_flash_scale;
        obj->rot = k_boss_segment_flash_rot;
        obj->attach_mtx = 0;
        obj->owner = owner;
        part = obj->part[0];
        part->active = 1;
        obj_part_set_model(
            part, ((char *)g_spr_bank_player_fx) + (signed char)(obj->slot * SPR_BANK_SIZE), 11);
        part->flags = DRAW_POS_ROT_SCALE;
    }
}

/* Follows the owner and, while the timer is set, pulses the flash: it grows to full size, shrinks
   to half and grows back. With no timer it is hidden and rewound. It is destroyed when the owner
   is ending. */
void fx_tick_boss_segment_flash(GameObject *obj)
{
    ObjPart *part;

    fx_follow_owner_boss_segment_flash(obj);
    part = obj->part[0];
    if (obj->timer) {
        part->active = 1;
        switch (obj->state) {
        case 0:
            obj->state++;
            part->scale.x = 0.25f;
            break;
        case 1:
            part->scale.x += 0.25f;
            if (part->scale.x >= 1.0f) {
                obj->state++;
                part->scale.x = 1.0f;
            }
            break;
        case 2:
            part->scale.x -= 0.25f;
            if (part->scale.x <= 0.5f) {
                obj->state++;
            }
            break;
        case 3:
            part->scale.x += 0.25f;
            if (part->scale.x >= 1.0f) {
                obj->state++;
            }
            break;
        }
        part->scale.z = part->scale.x;
    } else {
        part->active = 0;
        obj->state = 0;
    }
    if (fx_is_owner_ending_boss_segment_flash(obj)) {
        obj_destroy(obj);
    }
}
