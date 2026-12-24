/* @unit 0c03cb28-0c03cc48 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    unsigned char active; /* 0x00 */
    unsigned char f1;
    short flags; /* 0x02 */
    Vec3 pos; /* 0x04 */
    Rot3 rot; /* 0x10 */
    Vec3 scale; /* 0x1C */
    Vec3 f28; /* 0x28 */
    Rot3 f34; /* 0x34 */
    float a, r, g, b; /* 0x40 */
    float mtx[16]; /* 0x50 */
    void *f90; /* 0x90 */
    char p94[0x9C - 0x94];
    void *model; /* 0x9C */
    int fa0;
} ObjPartView;
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*SPR_BANK_SIZE))
extern void fx_tick_rouge_aura(GameObject *o);
extern void obj_part_set_model_only(ObjPartView *part, void *res, int id);

/* Spawns Rouge's aura at the owner; kinds 0 and 1 start slightly larger. The model is copied
   behind the part, aligned to eight bytes, so that the tick function can change its vertices. */
void fx_spawn_rouge_aura(GameObject *owner, int kind)
{
    GameObject *obj;
    ObjPartView *part;
    float scale;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 1)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHT_STEADY;
        obj->update = fx_tick_rouge_aura;
        obj->pos = owner->pos;
        obj->slot = owner->slot;
        obj->kind = kind;
        obj->rot = owner->rot;
        scale = 0.099999994f;
        switch (kind) {
        case 0:
        case 1:
            obj->scale.x = obj->scale.y = obj->scale.z = 0.14999999f;
            break;
        case 2:
        case 3:
        default:
            obj->scale.x = obj->scale.y = obj->scale.z = scale;
            break;
        }
        obj->owner = owner;
        part = ((ObjPartView **)obj->part)[0];
        part->active = 1;
        part->flags = DRAW_POS_ROT_SCALE;
        obj_part_set_model_only(part, SPR(owner->slot), 0);
        memcpy((void *)(((int)&part[1] + 4) & ~7), part->model, 0x698);
        part->model = (void *)(((int)&part[1] + 4) & ~7);
        part->scale.x = part->scale.y = part->scale.z = 1.0f;
    }
}
