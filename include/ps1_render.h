/* ps1_render.h: lights and the screen tint. */
#ifndef PS1_RENDER_H
#define PS1_RENDER_H

#include "../include/ps1_types.h"

/* g_fxslots[8]: an animated light. */
typedef struct LightSlot LightSlot;
struct LightSlot {
    unsigned char active; /* 0x000 */
    unsigned char prio; /* 0x001 a new start needs at least the current one */
    unsigned char key; /* 0x002 */
    signed char slot; /* 0x003 */
    unsigned char kind; /* 0x004 */
    char _pad005[0x8 - 0x5];
    int fixed; /* 0x008 */
    void *keys; /* 0x00C animation table */
    short time; /* 0x010 */
    short timer; /* 0x012 */
    Vec3 pos; /* 0x014 */
    Vec3 pos_vel; /* 0x020 */
    Vec3 target; /* 0x02C */
    Vec3 target_vel; /* 0x038 */
    Vec3 dir; /* 0x044 */
    int color; /* 0x050 */
    int color_goal; /* 0x054 */
    char _pad058[0x70 - 0x58];
    float power; /* 0x070 */
    float scale; /* 0x074 */
    float level; /* 0x078 */
    float ambience; /* 0x07C */
    char _pad080[0x84 - 0x80];
    Vec3 out; /* 0x084 */
};

/* g_screen_fade_rgb */
typedef struct ScreenFade ScreenFade;
struct ScreenFade {
    int rgb[3]; /* 0x000 */
    char _pad00C[0x14 - 0xC];
    signed char mode; /* 0x014 */
    signed char count; /* 0x015 */
};

#endif
