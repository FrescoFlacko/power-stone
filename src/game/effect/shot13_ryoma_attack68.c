/* @unit 0c0b9694-0c0b97c0 -extra=a=400 */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*SPR_BANK_SIZE))
extern void obj_set_record_char(GameObject *o, int n);
extern int game_should_end_effects(void);
void fx_update_13(GameObject *o);

/* Creates the hidden hit sphere of Ryoma's column attack (shot 13) with attack record 124. */
void fx_spawn_13(GameObject *owner)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 0, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 0;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = 0;
        obj->update = fx_update_13;
        obj->pos = owner->pos;
        obj->scale.x = obj->scale.y = obj->scale.z = 0.0f;
        obj->hit_a = 7;
        obj->hit_b = 1;
        obj->hit_on[0] = 0;
        obj->hit_on[1] = 0;
        obj->hit_on[2] = 0;
        obj_set_record_char(obj, 124);
    }
}

/* Grows the hit sphere for ten frames, keeps it for five and destroys it. */
void fx_update_13(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 10;
    case 1:
        switch (obj->sub) {
        case 0:
            obj->scale.y = obj->scale.z = obj->scale.x += 1.19999993f;
            if (--obj->timer <= 0) {
                obj->sub++;
                obj->timer = 5;
            }
            break;
        default:
            if (--obj->timer <= 0) {
                obj->state++;
            }
        }
        if (game_should_end_effects()) {
            obj->state++;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
