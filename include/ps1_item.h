/* ps1_item.h: the item director (g_item_state): what lies on the stage and what comes next. */
#ifndef PS1_ITEM_H
#define PS1_ITEM_H

#include "../include/ps1_object.h"

typedef struct ItemState ItemState;
struct ItemState {
    char _pad000[0x1 - 0x0];
    signed char active; /* 0x001 */
    char _pad002[0x8 - 0x2];
    signed char state; /* 0x008 */
    signed char sub; /* 0x009 */
    signed char f0a; /* 0x00A */
    signed char f0b; /* 0x00B */
    signed char kind_index; /* 0x00C */
    char _pad00D[0xEC - 0xD];
    short timer; /* 0x0EC */
    char _pad0EE[0x2DD - 0xEE];
    signed char anim[4]; /* 0x2DD */
    signed char camera_zone; /* 0x2E1 item_director_get_camera_zone */
    char _pad2E2[0x2E8 - 0x2E2];
    int f2e8; /* 0x2E8 */
    int f2ec[4][2]; /* 0x2EC */
    int f30c; /* 0x30C */
    signed char slots[3]; /* 0x310 */
    signed char spot_mode; /* 0x313 */
    signed char spawn_now; /* 0x314 the phase asks for a new item */
    signed char last_spot; /* 0x315 spot of the item taken last */
    signed char spot_used; /* 0x316 last_spot is valid */
    char _pad317[0x318 - 0x317];
    GameObject *items[5]; /* 0x318 items on the stage */
    signed char count; /* 0x32C */
    signed char queued; /* 0x32D */
    signed char queue[5]; /* 0x32E */
};

#endif
