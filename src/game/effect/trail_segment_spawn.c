/* @unit 0c0c964c-0c0c9760 @fill 00 -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"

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

Seg *fx_trail_spawn_segment(Seg *owner)
{
    Seg *s;
    float zero;

    if ((s = (Seg *)obj_create_beside(1, (GameObject *)owner, 1, 1, 0)) != 0) {
        s->active = 1;
        s->slot = owner->slot;
        s->visible = 0;
        s->kind = 15;
        s->prio = 25;
        s->update = fx_update_trail_segment;
        s->pos = owner->pos;
        s->rot = owner->rot;
        zero = 0.0f;
        s->vel.x = zero;
        s->vel.y = zero;
        s->vel.z = zero;
        s->scale.x = s->scale.y = s->scale.z = (s->frame = owner->frame) <= 2 ? 1.5f : 3.0f;
        obj_part_set_model(s->part,
                           ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * 24), 0);
        s->part->active = 1;
        s->part->flags = 0x61F;
        s->part->color.a = 0.9f;
        s->part->color.r = zero;
        s->part->color.g = zero;
        s->part->color.b = zero;
        s->owner = owner->owner;
        s->chain = owner;
    }
    return s;
}
