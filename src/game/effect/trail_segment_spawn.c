/* @unit 0c0c964c-0c0c9760 @fill 00 -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct Seg {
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
    void *owner; /* 0x01C */
    Vec3 pos; /* 0x020 */
    Vec3 rot; /* 0x02C */
    Vec3 vel; /* 0x038 */
    char _044[0x50 - 0x044];
    Vec3 scale; /* 0x050 */
    char _05c[0xEE - 0x05C];
    short frame; /* 0x0EE */
    char _0f0[0x2E0 - 0x0F0];
    ObjPart *part; /* 0x2E0 */
    char _2e4[0x308 - 0x2E4];
    struct Seg *chain; /* 0x308 */
} Seg;

extern void fx_update_trail_segment();

/* Spawns one hidden segment of a trail beside its owner. The segment's size depends on the owner's
   frame, and it links back to the trail that made it. */
Seg *fx_trail_spawn_segment(Seg *owner)
{
    Seg *segment;
    float zero;

    if ((segment = (Seg *)obj_create_beside(OBJ_CLASS_FIGHTER_FX, (GameObject *)owner, 1, 1, 0)) !=
        0) {
        segment->active = 1;
        segment->slot = owner->slot;
        segment->visible = 0;
        segment->kind = 15;
        segment->prio = LIGHTS_DEFAULT;
        segment->update = fx_update_trail_segment;
        segment->pos = owner->pos;
        segment->rot = owner->rot;
        zero = 0.0f;
        segment->vel.x = zero;
        segment->vel.y = zero;
        segment->vel.z = zero;
        segment->scale.x = segment->scale.y = segment->scale.z =
            (segment->frame = owner->frame) <= 2 ? 1.5f : 3.0f;
        obj_part_set_model(
            segment->part,
            ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * SPR_BANK_SIZE), 0);
        segment->part->active = 1;
        segment->part->flags = DRAW_POS_ROT_SCALE | DRAW_TINT | DRAW_ALPHA;
        segment->part->color.a = 0.9f;
        segment->part->color.r = zero;
        segment->part->color.g = zero;
        segment->part->color.b = zero;
        segment->owner = owner->owner;
        segment->chain = owner;
    }
    return segment;
}
