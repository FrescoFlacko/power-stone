/* @unit 0c0c9760-0c0c9834 @fill 00 -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"

typedef struct TrailChain {
    char _00[0x0A];
    signed char kind; /* 0x0A */
    char _0B;
    signed char flag; /* 0x0C */
    char _0D[0x10 - 0x0D];
    void (*update)(); /* 0x10 */
} TrailChain;

typedef struct TrailSeg {
    char _000[8];
    signed char phase; /* 0x008 */
    char _009[0x1C - 0x009];
    Fighter *owner; /* 0x01C */
    char _020[0xEE - 0x020];
    short frame; /* 0x0EE */
    char _0F0[0x101 - 0x0F0];
    unsigned char _101;
    unsigned char _102;
    char _103[2];
    unsigned char _105;
    char _106[0x308 - 0x106];
    TrailChain *chain; /* 0x308 */
} TrailSeg;

extern void fx_update_trail_chain();

void fx_update_trail_segment(TrailSeg *s)
{
    Fighter *f = s->owner;
    TrailChain *chain = s->chain;
    if (f->state_id != 11)
        s->phase = 3;
    if (chain->update != fx_update_trail_chain)
        s->phase = 3;
    if (game_should_end_effects())
        s->phase = 3;
    switch (s->phase) {
    case 0:
        s->phase++;
        s->_101 = 2;
        s->_102 = 0;
    case 1:
        s->_105 = 0;
        obj_set_record_char((GameObject *)s,
                            (k_trail_segment_record_chars + (signed char)(chain->kind * 6))[s->frame]);
        if (chain->flag)
            s->_105 = 2;
        break;
    case 2:
        s->phase++;
    case 3:
        obj_destroy((GameObject *)s);
        break;
    }
}
