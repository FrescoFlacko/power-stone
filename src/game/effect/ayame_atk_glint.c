/* @unit 0c039ed8-0c03a024 -macsave=1 -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    char pad[0x580];
    Joint m8;
    char pad2[0xDC0 - 0x580 - 0xB0];
} MatSet;

typedef struct {
    char p000[3];
    signed char id;
    char p004[0x300 - 0x004];
    MatSet mats[8];
    char p7100[0x71A4 - 0x300 - 8 * 0xDC0];
    signed char motion_bank;
    unsigned char motion_id;
    char p71a6[0x71F1 - 0x71A6];
    signed char form;
} Pl;


/* Attaches a glint model to the owner's joint 8 for param frames, and remembers which motion the
   owner was playing. */
void fx_spawn_ayame_atk_glint(Pl *owner, int param)
{
    GameObject *obj;
    ObjPart *part;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = owner->id;
        obj->flags = DRAW_POS | DRAW_ROT_Y | DRAW_ROT_Z;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->timer = 0;
        obj->count_a = param;
        obj->count_b = owner->motion_bank;
        obj->count_c = owner->motion_id;
        obj->pos = k_ayame_atk_glint_pos;
        obj->rot = k_ayame_atk_glint_rot;
        obj->scale = k_ayame_atk_glint_scale;
        obj->owner = (GameObject *)owner;
        obj->attach_mtx = &owner->mats[owner->form].m8;
        obj->update = fx_tick_ayame_atk_glint;
        part = obj->part[0];
        obj_part_set_model(
            part, ((char *)g_spr_bank_player_fx) + (signed char)(owner->id * SPR_BANK_SIZE), 19);
        part->active = 1;
        part->flags = DRAW_POS;
    }
}

/* Destroys the glint when its time runs out or the owner starts another motion. */
void fx_tick_ayame_atk_glint(GameObject *obj)
{
    Pl *fighter;

    if (++obj->timer >= obj->count_a) {
        obj_destroy(obj);
        return;
    }
    fighter = (Pl *)obj->owner;
    if (obj->count_b != fighter->motion_bank || obj->count_c != fighter->motion_id) {
        obj_destroy(obj);
    }
}
