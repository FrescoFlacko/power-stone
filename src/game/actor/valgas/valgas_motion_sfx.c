/* @unit 0c08a140-0c08a6c0 */
#include "game/globals.h"
#include "game/protos.h"


void pl_valgas_play_motion_sounds(Fighter *pl)
{
    if (pl->sfx_off == 1) {
        return;
    }
    pl_play_common_motion_sounds(pl);
    pl_play_common_motion_voices(pl);
    switch ((pl->motion_bank << 8) + (unsigned char)((signed char)pl->motion_id)) {
    case 0x112:
        pl_play_side_se_at_frame(pl, 5, 7);
        break;
    case 0x110:
        pl_play_side_se_at_frame(pl, 10, 8);
        break;
    case 0x111:
        pl_play_side_se_at_frame(pl, 10, 9);
        break;
    case 0x113:
        pl_play_side_se_at_frame(pl, 13, 10);
        break;
    case 0x100:
        pl_play_side_se_at_frame(pl, 10, 9);
        break;
    case 0x114:
        pl_play_side_se_at_frame(pl, 9, 10);
        break;
    case 0x105:
        pl_play_side_se_at_frame(pl, 5, 7);
        break;
    case 0x118:
        pl_play_side_se_at_frame(pl, 5, 8);
        break;
    case 0x103:
        pl_play_side_se_at_frame(pl, 8, 9);
        break;
    case 0x11d:
        pl_play_side_se_at_frame(pl, 8, 10);
        break;
    case 0x119:
        pl_play_side_se_at_frame(pl, 6, 10);
        break;
    case 0x10a:
        pl_play_side_se_at_frame(pl, 4, 7);
        break;
    case 0x10c:
        pl_play_side_se_at_frame(pl, 4, 9);
        break;
    case 0x147:
        pl_play_side_se_at_frame(pl, 0, 7);
        break;
    case 0x14a:
        pl_play_side_se_at_frame(pl, 10, 9);
        break;
    case 0x139:
        pl_play_side_se_at_frame(pl, 10, 9);
        break;
    case 0x162:
        pl_play_side_se_at_frame(pl, 19, 9);
        break;
    case 0x163:
        pl_play_side_se_at_frame(pl, 8, 9);
        break;
    case 0x164:
        pl_play_side_se_at_frame(pl, 11, 10);
        break;
    case 0x197:
        pl_play_side_se_at_frame(pl, 0, 10);
        break;
    case 0x19d:
        pl_play_side_se_at_frame(pl, 0, 10);
        break;
    case 0x1a0:
        pl_play_side_se_at_frame(pl, 0, 10);
        break;
    case 0x1a2:
        pl_play_side_se_at_frame(pl, 24, 11);
        break;
    case 0x302:
        pl_play_side_se_at_frame(pl, 28, 35);
        pl_play_side_se_at_frame(pl, 58, 35);
        pl_play_side_se_at_frame(pl, 98, 35);
        break;
    case 0x400:
        pl_play_side_se_at_frame(pl, 47, 11);
        pl_play_side_se_at_frame(pl, 98, 11);
        break;
    case 0x402:
        pl_play_side_se_at_frame(pl, 47, 11);
        break;
    case 0x407:
        pl_play_side_se_at_frame(pl, 31, 11);
        break;
    }
    switch ((pl->motion_bank << 8) + (unsigned char)((signed char)pl->motion_id)) {
    case 0x15:
        pl_play_voice_at_frame(pl, 4, 16);
        break;
    case 0x16:
        pl_play_voice_at_frame(pl, 4, 16);
        break;
    case 0x17:
        pl_play_voice_at_frame(pl, 4, 16);
        break;
    case 0x29:
        pl_play_voice_at_frame(pl, 4, 16);
        break;
    case 0x37:
        pl_play_voice_at_frame(pl, 4, 16);
        break;
    case 0x112:
        pl_play_voice_at_frame(pl, 4, 3);
        break;
    case 0x110:
        pl_play_voice_at_frame(pl, 10, 4);
        break;
    case 0x111:
        pl_play_voice_at_frame(pl, 10, 5);
        break;
    case 0x113:
        pl_play_voice_at_frame(pl, 13, 6);
        break;
    case 0x100:
        pl_play_voice_at_frame(pl, 10, 5);
        break;
    case 0x114:
        pl_play_voice_at_frame(pl, 9, 6);
        break;
    case 0x105:
        pl_play_voice_at_frame(pl, 5, 3);
        break;
    case 0x118:
        pl_play_voice_at_frame(pl, 5, 4);
        break;
    case 0x103:
        pl_play_voice_at_frame(pl, 8, 5);
        break;
    case 0x11d:
        pl_play_voice_at_frame(pl, 8, 6);
        break;
    case 0x119:
        pl_play_voice_at_frame(pl, 6, 6);
        break;
    case 0x10a:
        pl_play_voice_at_frame(pl, 4, 3);
        break;
    case 0x10c:
        pl_play_voice_at_frame(pl, 4, 3);
        break;
    case 0x147:
        pl_play_voice_at_frame(pl, 0, 3);
        break;
    case 0x14a:
        pl_play_voice_at_frame(pl, 10, 5);
        break;
    case 0x139:
        pl_play_voice_at_frame(pl, 10, 5);
        break;
    case 0x160:
        pl_play_voice_at_frame(pl, 18, 24);
        break;
    case 0x161:
        pl_play_voice_at_frame(pl, 16, 24);
        break;
    case 0x162:
        pl_play_voice_at_frame(pl, 8, 25);
        break;
    case 0x163:
        pl_play_voice_at_frame(pl, 1, 26);
        break;
    case 0x164:
        pl_play_voice_at_frame(pl, 10, 27);
        break;
    case 0x197:
        pl_play_voice_at_frame(pl, 0, 5);
        break;
    case 0x1a2:
        pl_play_voice_at_frame(pl, 24, 5);
        break;
    case 0x165:
        pl_play_voice_at_frame(pl, 24, 27);
        break;
    case 0x166:
        pl_play_voice_at_frame(pl, 39, 29);
        break;
    case 0x168:
        pl_play_voice_at_frame(pl, 21, 29);
        break;
    case 0x16a:
        pl_play_voice_at_frame(pl, 18, 28);
        break;
    case 0x16b:
        pl_play_voice_at_frame(pl, 16, 28);
        break;
    case 0x19d:
        pl_play_voice_at_frame(pl, 0, 5);
        break;
    case 0x1a0:
        pl_play_voice_at_frame(pl, 0, 5);
        break;
    case 0x25b:
        pl_play_voice_at_frame(pl, 6, 5);
        break;
    case 0x300:
        pl_play_voice_at_frame(pl, 13, 0);
        break;
    case 0x301:
        pl_play_voice_at_frame(pl, 10, 30);
        break;
    case 0x302:
        pl_play_voice_at_frame(pl, 0, 19);
        break;
    case 0x303:
        pl_play_voice_at_frame(pl, 0, 20);
        break;
    case 0x400:
        pl_play_voice_at_frame(pl, 2, 7);
        pl_play_voice_at_frame(pl, 55, 3);
        pl_play_voice_at_frame(pl, 103, 5);
        break;
    case 0x402:
        pl_play_voice_at_frame(pl, 2, 7);
        pl_play_voice_at_frame(pl, 61, 5);
        break;
    case 0x407:
        pl_play_voice_at_frame(pl, 31, 5);
        break;
    case 0x600:
        pl_play_voice_at_frame(pl, 20, 25);
        break;
    case 0x601:
        pl_play_voice_at_frame(pl, 7, 26);
        break;
    case 0x602:
        pl_play_voice_at_frame(pl, 10, 27);
        break;
    }
}
