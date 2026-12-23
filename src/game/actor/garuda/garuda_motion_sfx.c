/* @unit 0c07dd0c-0c07e774 */
#include "game/globals.h"
#include "game/protos.h"


void pl_garuda_play_motion_sounds(Fighter *p)
{
    if (p->sfx_off == 1) {
        return;
    }
    pl_play_common_motion_sounds(p);
    pl_play_common_motion_voices(p);
    switch ((p->motion_bank << 8) + p->motion_id) {
    case 0x110:
        pl_play_side_se_at_frame(p, 5, 7);
        break;
    case 0x118:
        pl_play_side_se_at_frame(p, 6, 7);
        break;
    case 0x112:
        pl_play_side_se_at_frame(p, 7, 8);
        break;
    case 0x11A:
        pl_play_side_se_at_frame(p, 8, 8);
        break;
    case 0x114:
        pl_play_side_se_at_frame(p, 14, 9);
        break;
    case 0x101:
        pl_play_side_se_at_frame(p, 16, 9);
        break;
    case 0x115:
        pl_play_side_se_at_frame(p, 14, 9);
        break;
    case 0x11B:
        pl_play_side_se_at_frame(p, 13, 9);
        break;
    case 0x113:
        pl_play_side_se_at_frame(p, 14, 10);
        break;
    case 0x102:
        pl_play_side_se_at_frame(p, 16, 10);
        break;
    case 0x11C:
        pl_play_side_se_at_frame(p, 13, 10);
        break;
    case 0x100:
        pl_play_side_se_at_frame(p, 14, 10);
        break;
    case 0x11D:
        pl_play_side_se_at_frame(p, 11, 10);
        break;
    case 0x139:
        pl_play_side_se_at_frame(p, 12, 9);
        break;
    case 0x10A:
        pl_play_side_se_at_frame(p, 3, 7);
        break;
    case 0x10C:
        pl_play_side_se_at_frame(p, 9, 8);
        break;
    case 0x19C:
        pl_play_side_se_at_frame(p, 16, 10);
        break;
    case 0x197:
        pl_play_side_se_at_frame(p, 9, 12);
        break;
    case 0x1A0:
        pl_play_side_se_at_frame(p, 0, 10);
        break;
    case 0x147:
        pl_play_side_se_at_frame(p, 0, 7);
        break;
    case 0x1A2:
        pl_play_side_se_at_frame(p, 25, 11);
        break;
    case 0x400:
        pl_play_side_se_at_frame(p, 96, 12);
        break;
    case 0x116:
        pl_play_side_se_at_frame(p, 3, 10);
        break;
    case 0x401:
        pl_play_side_se_at_frame(p, 19, 13);
        pl_play_side_se_at_frame(p, 50, 12);
        break;
    case 0x402:
        pl_play_side_se_at_frame(p, 62, 12);
        break;
    case 0x403:
        pl_play_side_se_at_frame(p, 43, 10);
        break;
    case 0x404:
        pl_play_side_se_at_frame(p, 70, 10);
        break;
    case 0x407:
        pl_play_side_se_at_frame(p, 25, 12);
        break;
    case 0x300:
        pl_play_side_se_at_frame(p, 23, 13);
        break;
    case 0x301:
        pl_play_side_se_at_frame(p, 42, 9);
        break;
    case 0x307:
        pl_play_side_se_at_frame(p, 22, 8);
        break;
    }
    switch ((p->motion_bank << 8) + p->motion_id) {
    case 0x110:
        pl_play_voice_at_frame(p, 5, 3);
        break;
    case 0x118:
        pl_play_voice_at_frame(p, 6, 3);
        break;
    case 0x112:
        pl_play_voice_at_frame(p, 7, 4);
        break;
    case 0x11A:
        pl_play_voice_at_frame(p, 8, 4);
        break;
    case 0x114:
        pl_play_voice_at_frame(p, 14, 5);
        break;
    case 0x101:
        pl_play_voice_at_frame(p, 16, 5);
        break;
    case 0x115:
        pl_play_voice_at_frame(p, 14, 5);
        break;
    case 0x11B:
        pl_play_voice_at_frame(p, 13, 5);
        break;
    case 0x113:
        pl_play_voice_at_frame(p, 14, 6);
        break;
    case 0x102:
        pl_play_voice_at_frame(p, 16, 6);
        break;
    case 0x11C:
        pl_play_voice_at_frame(p, 13, 6);
        break;
    case 0x100:
        pl_play_voice_at_frame(p, 14, 6);
        break;
    case 0x11D:
        pl_play_voice_at_frame(p, 11, 6);
        break;
    case 0x139:
        pl_play_voice_at_frame(p, 12, 5);
        break;
    case 0x10A:
        pl_play_voice_at_frame(p, 3, 3);
        break;
    case 0x10C:
        pl_play_voice_at_frame(p, 9, 4);
        break;
    case 0x19C:
        pl_play_voice_at_frame(p, 16, 4);
        break;
    case 0x197:
        pl_play_voice_at_frame(p, 9, 4);
        break;
    case 0x1A0:
        pl_play_voice_at_frame(p, 0, 5);
        break;
    case 0x147:
        pl_play_voice_at_frame(p, 0, 3);
        break;
    case 0x1A2:
        pl_play_voice_at_frame(p, 25, 5);
        break;
    case 0x400:
        pl_play_voice_at_frame(p, 35, 7);
        break;
    case 0x407:
        pl_play_voice_at_frame(p, 25, 4);
        break;
    case 0x415:
        pl_play_voice_at_frame(p, 35, 26);
        break;
    case 0x116:
        pl_play_voice_at_frame(p, 3, 5);
        break;
    case 0x401:
        pl_play_voice_at_frame(p, 50, 4);
        break;
    case 0x404:
        pl_play_voice_at_frame(p, 55, 5);
        break;
    case 0x408:
        pl_play_voice_at_frame(p, 0, 7);
        break;
    case 0x411:
        pl_play_voice_at_frame(p, 0, 7);
        break;
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x29:
        pl_play_voice_at_frame(p, 0, 16);
        break;
    case 0x37:
        pl_play_voice_at_frame(p, 10, 3);
        break;
    case 0x300:
        pl_play_voice_at_frame(p, 5, 0);
        break;
    case 0x301:
        pl_play_voice_at_frame(p, 5, 30);
        break;
    case 0x302:
        pl_play_voice_at_frame(p, 0, 19);
        break;
    case 0x303:
        pl_play_voice_at_frame(p, 0, 20);
        break;
    case 0x162:
        pl_play_voice_at_frame(p, 1, 48);
        break;
    case 0x165:
    case 0x167:
    case 0x16B:
    case 0x16E:
        pl_play_voice_at_frame(p, 1, 51);
        break;
    }
    switch ((p->motion_bank << 8) + p->motion_id) {
    case 0x1A:
        pl_garuda_cue_at_frame(p, 0, 2, 1);
        pl_garuda_cue_at_frame(p, 12, 2, 0);
        break;
    case 0x100:
        pl_garuda_cue_at_frame(p, 0, 2, 1);
        pl_garuda_cue_at_frame(p, 12, 0, 0);
        pl_garuda_cue_at_frame(p, 44, 1, 0);
        break;
    case 0x101:
        pl_garuda_cue_at_frame(p, 0, 2, 2);
        pl_garuda_cue_at_frame(p, 14, 2, 0);
        break;
    case 0x102:
        pl_garuda_cue_at_frame(p, 0, 2, 1);
        pl_garuda_cue_at_frame(p, 11, 2, 0);
        break;
    case 0x10A:
        pl_garuda_cue_at_frame(p, 0, 0, 1);
        pl_garuda_cue_at_frame(p, 24, 0, 0);
        break;
    case 0x10C:
        pl_garuda_cue_at_frame(p, 7, 2, 1);
        break;
    case 0x112:
        pl_garuda_cue_at_frame(p, 0, 2, 1);
        pl_garuda_cue_at_frame(p, 6, 2, 0);
        break;
    case 0x113:
        pl_garuda_cue_at_frame(p, 0, 2, 1);
        pl_garuda_cue_at_frame(p, 14, 2, 0);
        break;
    case 0x114:
        pl_garuda_cue_at_frame(p, 0, 1, 1);
        pl_garuda_cue_at_frame(p, 25, 1, 0);
        break;
    case 0x115:
        pl_garuda_cue_at_frame(p, 0, 1, 1);
        pl_garuda_cue_at_frame(p, 49, 1, 0);
        break;
    case 0x116:
        pl_garuda_cue_at_frame(p, 0, 2, 1);
        pl_garuda_cue_at_frame(p, 31, 2, 0);
        break;
    case 0x118:
        pl_garuda_cue_at_frame(p, 0, 2, 1);
        pl_garuda_cue_at_frame(p, 7, 2, 0);
        break;
    case 0x11A:
        pl_garuda_cue_at_frame(p, 0, 2, 1);
        pl_garuda_cue_at_frame(p, 8, 2, 0);
        break;
    case 0x11B:
        pl_garuda_cue_at_frame(p, 0, 2, 1);
        pl_garuda_cue_at_frame(p, 31, 2, 0);
        break;
    case 0x11C:
        pl_garuda_cue_at_frame(p, 0, 2, 1);
        pl_garuda_cue_at_frame(p, 13, 2, 0);
        break;
    case 0x11D:
        pl_garuda_cue_at_frame(p, 0, 2, 1);
        pl_garuda_cue_at_frame(p, 10, 2, 0);
        break;
    case 0x139:
        pl_garuda_cue_at_frame(p, 0, 2, 2);
        pl_garuda_cue_at_frame(p, 14, 0, 0);
        pl_garuda_cue_at_frame(p, 14, 1, 1);
        pl_garuda_cue_at_frame(p, 41, 1, 0);
        break;
    case 0x13B:
        pl_garuda_cue_at_frame(p, 0, 2, 1);
        pl_garuda_cue_at_frame(p, 26, 2, 0);
        break;
    case 0x13C:
        pl_garuda_cue_at_frame(p, 0, 2, 1);
        pl_garuda_cue_at_frame(p, 15, 2, 0);
        break;
    case 0x147:
        pl_garuda_cue_at_frame(p, 0, 2, 1);
        break;
    case 0x14A:
        pl_garuda_cue_at_frame(p, 0, 2, 1);
        pl_garuda_cue_at_frame(p, 33, 2, 0);
        break;
    case 0x14E:
        pl_garuda_cue_at_frame(p, 0, 2, 1);
        pl_garuda_cue_at_frame(p, 9, 2, 0);
        break;
    case 0x152:
        pl_garuda_cue_at_frame(p, 0, 2, 1);
        pl_garuda_cue_at_frame(p, 17, 2, 0);
        break;
    case 0x153:
        pl_garuda_cue_at_frame(p, 0, 2, 1);
        pl_garuda_cue_at_frame(p, 22, 2, 0);
        break;
    case 0x154:
        pl_garuda_cue_at_frame(p, 0, 2, 1);
        break;
    case 0x155:
        pl_garuda_cue_at_frame(p, 0, 2, 1);
        break;
    case 0x160:
        pl_garuda_cue_at_frame(p, 0, 1, 1);
        pl_garuda_cue_at_frame(p, 43, 1, 0);
        break;
    case 0x161:
        pl_garuda_cue_at_frame(p, 0, 1, 1);
        pl_garuda_cue_at_frame(p, 36, 1, 0);
        break;
    case 0x197:
        pl_garuda_cue_at_frame(p, 0, 1, 1);
        break;
    case 0x301:
        pl_garuda_cue_at_frame(p, 41, 1, 3);
        pl_garuda_cue_at_frame(p, 86, 1, 0);
        break;
    case 0x302:
        pl_garuda_cue_at_frame(p, 0, 2, 2);
        break;
    case 0x303:
        pl_garuda_cue_at_frame(p, 45, 1, 2);
        pl_garuda_cue_at_frame(p, 59, 1, 3);
        break;
    case 0x305:
        pl_garuda_cue_at_frame(p, 54, 2, 1);
        break;
    case 0x306:
        pl_garuda_cue_at_frame(p, 13, 0, 1);
        pl_garuda_cue_at_frame(p, 13, 1, 2);
        break;
    case 0x307:
        pl_garuda_cue_at_frame(p, 11, 2, 2);
        pl_garuda_cue_at_frame(p, 25, 2, 3);
        pl_garuda_cue_at_frame(p, 66, 2, 2);
        pl_garuda_cue_at_frame(p, 74, 2, 0);
        break;
    case 0x400:
        pl_garuda_cue_at_frame(p, 0, 1, 1);
        pl_garuda_cue_at_frame(p, 108, 0, 1);
        break;
    case 0x401:
        pl_garuda_cue_at_frame(p, 0, 2, 1);
        pl_garuda_cue_at_frame(p, 107, 2, 0);
        return;
    case 0x403:
        pl_garuda_cue_at_frame(p, 0, 2, 1);
        pl_garuda_cue_at_frame(p, 50, 2, 0);
        break;
    case 0x402:
    case 0x404:
        pl_garuda_cue_at_frame(p, 0, 2, 1);
        pl_garuda_cue_at_frame(p, 86, 2, 0);
        break;
    }
}

void pl_garuda_cue_at_frame(Fighter *p, unsigned char frame, signed char kind, signed char on)
{
    if (p->motion_frame == frame) {
        switch (kind) {
        case 0:
            p->effect_flag_b = on;
            break;
        case 1:
            p->effect_flag_c = on;
            break;
        case 2:
            p->effect_flag_b = on;
            p->effect_flag_c = on;
            break;
        case 3:
            p->opponent->effect_flag_b = on;
            p->opponent->effect_flag_c = on;
            break;
        case 4:
            if (p->power_form == 0) {
                p->effect_flag_a = on;
            }
            break;
        case 5:
            if (!p->opponent->power_form) {
                p->opponent->effect_flag_a = on;
            }
            break;
        }
    }
}
