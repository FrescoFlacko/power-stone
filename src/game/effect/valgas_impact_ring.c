/* @unit 0c03ef18-0c03f004 @fill 00 -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct Part {
    unsigned char active; /* 0x00 */
    char _01;
    unsigned short model; /* 0x02 */
    char _04[0x0C - 0x04];
    float size; /* 0x0C */
    char _10[0x1C - 0x10];
    Vec3 color; /* 0x1C */
    unsigned char blend[1]; /* 0x28 */
} Part;

typedef struct Fx {
    unsigned char active; /* 0x000 */
    unsigned char visible; /* 0x001 */
    char _002;
    signed char slot; /* 0x003 */
    char _004;
    unsigned char prio; /* 0x005 */
    unsigned short kind; /* 0x006 */
    char _008[0x10 - 0x008];
    void (*update)(); /* 0x010 */
    char _014[0x1C - 0x014];
    struct Fx *owner; /* 0x01C */
    Vec3 pos; /* 0x020 */
    Vec3 rot; /* 0x02C */
    char _038[0x50 - 0x038];
    Vec3 scale; /* 0x050 */
    char _05c[0xEE - 0x05C];
    unsigned short arg; /* 0x0EE */
    char _0f0[0x118 - 0x0F0];
    int count; /* 0x118 */
    char _11c[0x2E0 - 0x11C];
    Part *part; /* 0x2E0 */
} Fx;

extern void fx_tick_valgas_impact_ring();

/* Spawns a hidden ring for Valgas; arg picks its offset, sizes and delay from tables. */
void fx_spawn_valgas_impact_ring(Fx *owner, int index)
{
    unsigned char arg = index;
    Fx *ring;
    Part *part;

    (void)&arg;
    if ((ring = (Fx *)obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        ring->active = 1;
        ring->slot = owner->slot;
        ring->visible = 1;
        ring->kind = 33;
        ring->prio = LIGHTS_DEFAULT;
        ring->update = fx_tick_valgas_impact_ring;
        ring->scale = k_valgas_impact_ring_scale;
        ring->rot = k_valgas_impact_ring_rot;
        ring->pos = owner->pos;
        ring->count = 0;
        ring->owner = owner;
        ring->arg = arg;
        part = ring->part;
        part->active = 0;
        obj_part_set_model(
            (ObjPart *)part,
            ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * SPR_BANK_SIZE), 19);
        part->model = 31;
        part->color = k_valgas_impact_ring_color;
        part->blend[0] = k_valgas_ring_blend[arg];
        part->size = 100.0f;
    }
}
