/* @unit 0c04a13c-0c04a294 -macsave=1 -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    char pad[0x840];
    float mat[16];
    char pad2[0xDC0 - 0x880];
} MatBlock;

typedef struct {
    char pad0[0x300];
    MatBlock blocks[4];
    char pad1[0x71F1 - 0x300 - 4 * 0xDC0];
    signed char block_idx;
    char pad2[0x72D0 - 0x71F2];
} FighterView;


/* Attaches an item flash to joint block 11 of the fighter's placement tables. */
void fx_spawn_item_model_flash(FighterView *fighter)
{
    GameObject *obj;
    ObjPart *part;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT | DRAW_TINT;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->timer = 0;
        obj->count_a = 0;
        obj->pos = t335f70[11];
        obj->rot = ((Rot3 *)t336048)[11];
        obj->scale = k_item_model_flash_scale;
        obj->tint.x = 1.0f;
        obj->tint.y = 1.0f;
        obj->tint.z = 1.0f;
        obj->attach_mtx = fighter->blocks[fighter->block_idx].mat;
        obj->update = fx_tick_item_model_flash;
        part = obj->part[0];
        part->active = 1;
        part->flags = DRAW_POS;
    }
}

/* Shows a different item model each frame for ten frames, darkening it from the seventh. */
void fx_tick_item_model_flash(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj_part_set_model(obj->part[0], ((char *)&g_res_item), k_item_flash_models[obj->timer]);
        if (obj->timer >= 6) {
            obj->tint.x -= 0.199999988f;
            obj->tint.y -= 0.199999988f;
            obj->tint.z -= 0.199999988f;
        }
        if (++obj->timer >= 10) {
            obj->state++;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
