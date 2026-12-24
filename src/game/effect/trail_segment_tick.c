/* @unit 0c0c9760-0c0c9834 @fill 00 -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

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

/* Keeps the segment's attack record matched to the trail's kind and frame. It ends with the
   owner's special move or with the trail itself. */
void fx_update_trail_segment(TrailSeg *segment)
{
    Fighter *fighter = segment->owner;
    TrailChain *chain = segment->chain;
    if (fighter->state_id != PL_STATE_SPECIAL)
        segment->phase = 3;
    if (chain->update != fx_update_trail_chain)
        segment->phase = 3;
    if (game_should_end_effects())
        segment->phase = 3;
    switch (segment->phase) {
    case 0:
        segment->phase++;
        segment->_101 = 2;
        segment->_102 = 0;
    case 1:
        segment->_105 = 0;
        obj_set_record_char(
            (GameObject *)segment,
            (k_trail_segment_record_chars + (signed char)(chain->kind * 6))[segment->frame]);
        if (chain->flag)
            segment->_105 = 2;
        break;
    case 2:
        segment->phase++;
    case 3:
        obj_destroy((GameObject *)segment);
        break;
    }
}
