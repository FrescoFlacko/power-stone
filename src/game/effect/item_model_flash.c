/* @unit 0c04a13c-0c04a294 -macsave=1 -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"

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


void fx_spawn_item_model_flash(FighterView *f)
{
    GameObject *o;
    ObjPart *part;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->flags = 0x20F;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->timer = 0;
        o->count_a = 0;
        o->pos = t335f70[11];
        o->rot = ((Rot3 *)t336048)[11];
        o->scale = k_item_model_flash_scale;
        o->tint.x = 1.0f;
        o->tint.y = 1.0f;
        o->tint.z = 1.0f;
        o->attach_mtx = f->blocks[f->block_idx].mat;
        o->update = fx_tick_item_model_flash;
        part = o->part[0];
        part->active = 1;
        part->flags = 1;
    }
}

void fx_tick_item_model_flash(GameObject *o)
{
    switch (o->state) {
    case 0:
        obj_part_set_model(o->part[0], ((char *)&g_res_item), k_item_flash_models[o->timer]);
        if (o->timer >= 6) {
            o->tint.x -= 0.199999988f;
            o->tint.y -= 0.199999988f;
            o->tint.z -= 0.199999988f;
        }
        if (++o->timer >= 10) {
            o->state++;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
