/* slots.h: fighters, match state and pads by player slot, as the camera and HUD modules reach them. */
#ifndef SLOTS_H
#define SLOTS_H

#include "game/game.h"

extern Fighter g_players[];

/* fighter i: the game indexes the array with a 16-bit multiply (mulu.w), so the offset is (unsigned short)(i * 0x72D0) */
#define FIGHTER(i)                   \
    ((Fighter *)((char *)g_players + \
                 (unsigned short)((unsigned short)(i) * (unsigned short)sizeof(Fighter))))

/* the game state record (0x0C7F302C) and the bytes of it the code reads by their own names */
extern signed char g_game_state[];
extern signed char g_stage_id; /* 0x0C7F3051 = g_game_state[0x25] */
#define GAME_VS_KIND \
    (*(unsigned char *)&g_game_state[0x47]) /* 0..3; 3 = people play both slots (0x0C7F3073) */

/* pad records, 36 bytes per slot (0x0C7F31F0); +8 is `press`, the buttons that went down
   this frame (BTN_A is 4), not a kind of device as the name PAD_KIND says */
extern char g_pad_buttons[];
/* the game indexes these with a byte-wide offset: (signed char)(slot * 36) */
#define PAD_KIND(slot) (*(int *)(g_pad_buttons + (signed char)((slot)*36) + 8))
#define PAD_BITS(slot) (*(int *)(g_pad_buttons + (signed char)((signed char)(slot)*36)))

#endif
