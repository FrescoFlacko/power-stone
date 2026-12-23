/* @unit 0c083ce0-0c084168 */
#include "game/globals.h"
#include "game/protos.h"


void pl_rouge_play_motion_sounds(Fighter *pl)
{
    if (pl->sfx_off == 1)
        return;
    pl_play_common_motion_sounds(pl);
    pl_play_common_motion_voices(pl);
    switch ((pl->motion_bank << 8) + pl->motion_id) {
    case 0x301:
        pl_play_side_se_at_frame(pl, 73, 7);
        break;
    case 0x100:
        pl_play_side_se_at_frame(pl, 11, 10);
        break;
    case 0x101:
        pl_play_side_se_at_frame(pl, 11, 10);
        break;
    case 0x102:
        pl_play_side_se_at_frame(pl, 11, 10);
        break;
    case 0x103:
        pl_play_side_se_at_frame(pl, 9, 8);
        break;
    case 0x105:
        pl_play_side_se_at_frame(pl, 11, 10);
        break;
    case 0x10A:
        pl_play_side_se_at_frame(pl, 8, 7);
        break;
    case 0x10C:
        pl_play_side_se_at_frame(pl, 8, 7);
        break;
    case 0x10E:
        pl_play_side_se_at_frame(pl, 25, 11);
        break;
    case 0x110:
        pl_play_side_se_at_frame(pl, 8, 7);
        break;
    case 0x111:
        pl_play_side_se_at_frame(pl, 9, 8);
        break;
    case 0x112:
        pl_play_side_se_at_frame(pl, 9, 9);
        break;
    case 0x113:
        pl_play_side_se_at_frame(pl, 10, 9);
        break;
    case 0x118:
        pl_play_side_se_at_frame(pl, 8, 7);
        break;
    case 0x119:
        pl_play_side_se_at_frame(pl, 9, 8);
        break;
    case 0x11A:
        pl_play_side_se_at_frame(pl, 10, 9);
        break;
    case 0x11B:
        pl_play_side_se_at_frame(pl, 0, 9);
        pl_play_side_se_at_frame(pl, 26, 10);
        break;
    case 0x11C:
        pl_play_side_se_at_frame(pl, 10, 9);
        break;
    case 0x135:
        pl_play_side_se_at_frame(pl, 0, 15);
        break;
    case 0x136:
        pl_play_side_se_at_frame(pl, 0, 10);
        pl_play_voice_at_frame(pl, 0, 4);
        break;
    case 0x137:
        pl_play_side_se_at_frame(pl, 16, 15);
        pl_play_side_se_at_frame(pl, 36, 10);
        pl_play_voice_at_frame(pl, 36, 4);
        break;
    case 0x139:
        pl_play_side_se_at_frame(pl, 0, 9);
        pl_play_voice_at_frame(pl, 0, 4);
        break;
    case 0x14A:
        pl_play_side_se_at_frame(pl, 0, 9);
        pl_play_voice_at_frame(pl, 0, 4);
        break;
    case 0x147:
        pl_play_side_se_at_frame(pl, 0, 7);
        pl_play_voice_at_frame(pl, 0, 3);
        break;
    case 0x193:
        pl_play_side_se_at_frame(pl, 5, 11);
        break;
    case 0x194:
        pl_play_side_se_at_frame(pl, 0, 10);
        pl_play_voice_at_frame(pl, 0, 4);
        break;
    case 0x197:
        pl_play_side_se_at_frame(pl, 0, 10);
        pl_play_voice_at_frame(pl, 0, 3);
        break;
    case 0x198:
        pl_play_side_se_at_frame(pl, 0, 7);
        pl_play_voice_at_frame(pl, 0, 4);
        break;
    case 0x19D:
        pl_play_side_se_at_frame(pl, 0, 9);
        pl_play_voice_at_frame(pl, 0, 4);
        break;
    case 0x1A0:
        pl_play_side_se_at_frame(pl, 0, 9);
        pl_play_voice_at_frame(pl, 0, 4);
        break;
    case 0x1A2:
        pl_play_side_se_at_frame(pl, 0, 12);
        pl_play_voice_at_frame(pl, 0, 4);
        break;
    }
    switch ((pl->motion_bank << 8) + pl->motion_id) {
    case 0x102:
        pl_play_voice_at_frame(pl, 11, 6);
        break;
    case 0x103:
        pl_play_voice_at_frame(pl, 9, 4);
        break;
    case 0x100:
    case 0x101:
    case 0x105:
        pl_play_voice_at_frame(pl, 11, 6);
        break;
    case 0x10A:
        pl_play_voice_at_frame(pl, 8, 3);
        break;
    case 0x10C:
        pl_play_voice_at_frame(pl, 8, 3);
        break;
    case 0x10E:
        pl_play_voice_at_frame(pl, 11, 6);
        break;
    case 0x110:
        pl_play_voice_at_frame(pl, 8, 3);
        break;
    case 0x111:
        pl_play_voice_at_frame(pl, 9, 4);
        break;
    case 0x112:
        pl_play_voice_at_frame(pl, 9, 5);
        break;
    case 0x113:
        pl_play_voice_at_frame(pl, 10, 5);
        break;
    case 0x118:
        pl_play_voice_at_frame(pl, 8, 3);
        break;
    case 0x119:
        pl_play_voice_at_frame(pl, 9, 4);
        break;
    case 0x11A:
        pl_play_voice_at_frame(pl, 10, 5);
        break;
    case 0x11B:
        pl_play_voice_at_frame(pl, 11, 6);
        break;
    case 0x11C:
        pl_play_voice_at_frame(pl, 10, 5);
        break;
    case 0x401:
        pl_play_voice_at_frame(pl, 0, 7);
        pl_play_voice_at_frame(pl, 44, 50);
        break;
    case 0x402:
        pl_play_side_se_at_frame(pl, 51, 12);
        pl_play_voice_at_frame(pl, 51, 7);
        break;
    case 0x407:
        pl_play_side_se_at_frame(pl, 21, 15);
        pl_play_side_se_at_frame(pl, 74, 9);
        pl_play_voice_at_frame(pl, 21, 7);
        pl_play_voice_at_frame(pl, 74, 5);
        pl_play_side_se_at_frame(pl, 74, 3);
        pl_play_voice_at_frame(pl->opponent, 74, 12);
        break;
    case 20:
        pl_play_voice_at_frame(pl, 0, 16);
        break;
    case 21:
        pl_play_voice_at_frame(pl, 0, 16);
        break;
    case 22:
        pl_play_voice_at_frame(pl, 0, 16);
        break;
    case 23:
        pl_play_voice_at_frame(pl, 0, 16);
        break;
    case 41:
        pl_play_voice_at_frame(pl, 0, 16);
        break;
    case 55:
        pl_play_voice_at_frame(pl, 1, 16);
        break;
    }
}
