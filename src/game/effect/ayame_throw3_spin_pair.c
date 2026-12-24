/* @unit 0c039aa0-0c039c6c -extra=a=400 */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*SPR_BANK_SIZE))
extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
void fx_tick_ayame_throw3_spin_pair(GameObject *o);

/* Spawns two tinted billboards at pos that will spin against each other. */
void fx_spawn_ayame_throw3_spin_pair(Vec3 *pos, char slot)
{
    GameObject *obj;
    ObjPart *part;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = slot;
        obj->flags = DRAW_POS;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->timer = 0;
        obj->count_a = 0;
        obj->pos = *pos;
        obj->rot = k_ayame_throw3_spin_pair_rot;
        obj->scale = k_ayame_throw3_spin_pair_scale;
        obj->attach_mtx = 0;
        obj->update = fx_tick_ayame_throw3_spin_pair;
        for (i = 0; i < 2; i++) {
            part = obj->part[i];
            obj_part_set_model(part, SPR(slot), 21);
            part->active = 1;
            part->flags = DRAW_POS | DRAW_ROT_Z | DRAW_SCALE | DRAW_BILLBOARD | DRAW_TINT;
            part->color.r = 1.0f;
            part->color.g = 1.0f;
            part->color.b = 1.0f;
        }
    }
}

/* Spins the two billboards in opposite directions while they grow and darken, and destroys them
   after ten frames. */
void fx_tick_ayame_throw3_spin_pair(GameObject *obj)
{
    int i;
    ObjPart *part;

    obj->timer++;
    switch (obj->state) {
    case 0:
        obj->state++;
        break;
    case 1:
        for (i = 0; i < 2; i++) {
            part = obj->part[i];
            if (i == 0)
                part->rot.z += 1456;
            else
                part->rot.z -= 1456;
            part->scale.x += 0.19999999f;
            part->scale.y += 0.19999999f;
            part->color.r -= 0.089999996f;
            part->color.g -= 0.089999996f;
            part->color.b -= 0.089999996f;
            if (part->color.r <= 0.0f)
                part->color.r = 0.0f;
            if (part->color.g <= 0.0f)
                part->color.g = 0.0f;
            if (part->color.b <= 0.0f)
                part->color.b = 0.0f;
        }
        if (obj->timer >= 10)
            obj->state++;
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
