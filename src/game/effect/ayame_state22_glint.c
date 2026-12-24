/* @unit 0c03a024-0c03a12c @fill 00 -extra=a=400 */

#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int, int, int, int);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_destroy(GameObject *);
void fx_tick_ayame_state22_glint(Fighter *fx);

/* Attaches a glint model to one of the owner's joints during the entrance animation. */
void fx_spawn_ayame_state22_glint(Fighter *owner)
{
    Fighter *glint;
    ObjPart *part;

    if ((glint = (Fighter *)obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        glint->active = 1;
        glint->visible = 1;
        glint->slot = owner->slot;
        glint->flags = DRAW_POS;
        glint->prio = LIGHTS_DEFAULT;
        glint->state = 0;
        glint->ctrl = 0;
        glint->timer = 0;
        glint->count_a = 0;
        glint->pos = g_321560;
        (*(Vec3 *)&glint->rot) = g_321578;
        glint->scale = g_32156c;
        glint->opponent = owner;
        glint->attach_mtx = (char *)owner + 0x880;
        glint->update = fx_tick_ayame_state22_glint;
        part = (ObjPart *)glint->held_prev;
        obj_part_set_model(
            part, ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * SPR_BANK_SIZE), 10);
        part->active = 1;
        part->flags = DRAW_POS;
    }
}

/* Keeps the glint for 75 frames, or until the owner leaves the entrance state. */
void fx_tick_ayame_state22_glint(Fighter *glint)
{
    switch (glint->state) {
    case 0:
        if (++glint->timer >= 75 || glint->opponent->state_id != PL_STATE_ENTRANCE) {
            glint->state++;
            return;
        }
        break;
    default:
        obj_destroy((GameObject *)glint);
    }
}
