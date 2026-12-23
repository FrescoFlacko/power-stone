/* @unit 0c069536-0c069a98 @fill 00 */
#include "game/globals.h"
#include "game/protos.h"


void pl_falcon_motion_sfx(Fighter *pl)
{
    if (pl->sfx_off == 1) {
        return;
    }
    pl_play_common_motion_sounds(pl);
    pl_play_common_motion_voices(pl);
    switch ((pl->motion_bank << 8) + (unsigned char)((signed char)pl->motion_id)) {
    case 0x110:
        pl_play_side_se_at_frame(pl, 5, 7);
        break;
    case 0x111:
        pl_play_side_se_at_frame(pl, 9, 8);
        break;
    case 0x117:
        pl_play_side_se_at_frame(pl, 7, 8);
        break;
    case 0x112:
        pl_play_side_se_at_frame(pl, 8, 9);
        break;
    case 0x115:
        pl_play_side_se_at_frame(pl, 10, 9);
        break;
    case 0x113:
        pl_play_side_se_at_frame(pl, 13, 10);
        break;
    case 0x114:
        pl_play_side_se_at_frame(pl, 5, 10);
        break;
    case 0x10a:
        pl_play_side_se_at_frame(pl, 5, 7);
        break;
    case 0x10c:
        pl_play_side_se_at_frame(pl, 5, 10);
        break;
    case 0x139:
        pl_play_side_se_at_frame(pl, 5, 9);
        break;
    case 0x14a:
        pl_play_side_se_at_frame(pl, 5, 9);
        break;
    case 0x136:
        pl_play_side_se_at_frame(pl, 1, 8);
        break;
    case 0x137:
        pl_play_side_se_at_frame(pl, 15, 15);
        pl_play_side_se_at_frame(pl, 38, 9);
        break;
    case 0x147:
        pl_play_side_se_at_frame(pl, 5, 7);
        break;
    case 0x193:
        pl_play_side_se_at_frame(pl, 21, 11);
        break;
    case 0x194:
        pl_play_side_se_at_frame(pl, 0, 10);
        break;
    case 0x197:
        pl_play_side_se_at_frame(pl, 10, 9);
        break;
    case 0x19d:
        pl_play_side_se_at_frame(pl, 5, 9);
        break;
    case 0x1a0:
        pl_play_side_se_at_frame(pl, 0, 10);
        break;
    case 0x1a2:
        pl_play_side_se_at_frame(pl, 0, 11);
        break;
    case 0x307:
        pl_play_side_se_at_frame(pl, 11, 7);
        pl_play_side_se_at_frame(pl, 37, 7);
        pl_play_side_se_at_frame(pl, 62, 7);
        break;
    case 0x400:
        pl_play_side_se_at_frame(pl, 12, 7);
        pl_play_side_se_at_frame(pl, 39, 7);
        pl_play_side_se_at_frame(pl, 66, 10);
        break;
    case 0x402:
        pl_play_side_se_at_frame(pl, 32, 11);
        pl_play_side_se_at_frame(pl, 42, 11);
        pl_play_side_se_at_frame(pl, 52, 11);
        break;
    case 0x407:
        pl_play_side_se_at_frame(pl, 16, 12);
        break;
    case 0x118:
        pl_play_side_se_at_frame(pl, 5, 7);
        break;
    case 0x119:
        pl_play_side_se_at_frame(pl, 9, 8);
        break;
    case 0x11b:
        pl_play_side_se_at_frame(pl, 11, 9);
        break;
    case 0x11a:
        pl_play_side_se_at_frame(pl, 12, 10);
        break;
    case 0x11e:
        pl_play_side_se_at_frame(pl, 11, 10);
        break;
    case 0x14:
        pl_play_side_se_at_frame(pl, 0, 15);
        break;
    case 0x15:
        pl_play_side_se_at_frame(pl, 0, 15);
        break;
    case 0x16:
        pl_play_side_se_at_frame(pl, 0, 15);
        break;
    case 0x17:
        pl_play_side_se_at_frame(pl, 0, 15);
        break;
    case 0x37:
        pl_play_side_se_at_frame(pl, 12, 15);
        break;
    }
    switch ((pl->motion_bank << 8) + (unsigned char)((signed char)pl->motion_id)) {
    case 0x14:
        pl_play_voice_at_frame(pl, 0, 16);
        break;
    case 0x15:
        pl_play_voice_at_frame(pl, 0, 16);
        break;
    case 0x16:
        pl_play_voice_at_frame(pl, 0, 16);
        break;
    case 0x17:
        pl_play_voice_at_frame(pl, 0, 16);
        break;
    case 0x29:
        pl_play_voice_at_frame(pl, 0, 16);
        break;
    case 0x37:
        pl_play_voice_at_frame(pl, 0, 3);
        break;
    case 0x110:
        pl_play_voice_at_frame(pl, 10, 3);
        break;
    case 0x111:
        pl_play_voice_at_frame(pl, 10, 4);
        break;
    case 0x112:
        pl_play_voice_at_frame(pl, 8, 5);
        break;
    case 0x113:
        pl_play_voice_at_frame(pl, 14, 6);
        break;
    case 0x118:
        pl_play_voice_at_frame(pl, 10, 3);
        break;
    case 0x119:
        pl_play_voice_at_frame(pl, 10, 4);
        break;
    case 0x11b:
        pl_play_voice_at_frame(pl, 12, 5);
        break;
    case 0x11a:
        pl_play_voice_at_frame(pl, 10, 6);
        break;
    case 0x10a:
        pl_play_voice_at_frame(pl, 10, 3);
        break;
    case 0x10c:
        pl_play_voice_at_frame(pl, 10, 5);
        break;
    case 0x139:
        pl_play_voice_at_frame(pl, 10, 5);
        break;
    case 0x14a:
        pl_play_voice_at_frame(pl, 10, 5);
        break;
    case 0x147:
        pl_play_voice_at_frame(pl, 5, 3);
        break;
    case 0x136:
        pl_play_voice_at_frame(pl, 1, 3);
        break;
    case 0x137:
        pl_play_voice_at_frame(pl, 38, 5);
        break;
    case 0x194:
        pl_play_voice_at_frame(pl, 0, 5);
        break;
    case 0x197:
        pl_play_voice_at_frame(pl, 10, 5);
        break;
    case 0x19d:
        pl_play_voice_at_frame(pl, 10, 5);
        break;
    case 0x1a0:
        pl_play_voice_at_frame(pl, 0, 5);
        break;
    case 0x1a2:
        pl_play_voice_at_frame(pl, 25, 5);
        break;
    case 0x117:
        pl_play_voice_at_frame(pl, 8, 4);
        break;
    case 0x115:
        pl_play_voice_at_frame(pl, 11, 5);
        break;
    case 0x114:
        pl_play_voice_at_frame(pl, 12, 6);
        break;
    case 0x11e:
        pl_play_voice_at_frame(pl, 12, 6);
        break;
    case 0x300:
        pl_play_voice_at_frame(pl, 0, 0);
        pl_play_voice_at_frame(pl, 10, 52);
        pl_play_voice_at_frame(pl, 64, 52);
        break;
    case 0x301:
        pl_play_voice_at_frame(pl, 0, 28);
        break;
    case 0x302:
        pl_play_voice_at_frame(pl, 0, 19);
        break;
    case 0x303:
        pl_play_voice_at_frame(pl, 0, 20);
        break;
    case 0x400:
        pl_play_voice_at_frame(pl->opponent, 14, 10);
        pl_play_voice_at_frame(pl->opponent, 41, 10);
        pl_play_voice_at_frame(pl->opponent, 71, 12);
        break;
    case 0x402:
        pl_play_voice_at_frame(pl, 20, 7);
        break;
    case 0x403:
        pl_play_voice_at_frame(pl->opponent, 0, 12);
        break;
    case 0x407:
        pl_play_voice_at_frame(pl->opponent, 31, 12);
        pl_play_voice_at_frame(pl, 33, 5);
        break;
    }
}
