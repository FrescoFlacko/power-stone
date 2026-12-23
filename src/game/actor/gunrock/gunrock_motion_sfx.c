/* @unit 0c07a1e4-0c07ac0c */
#include "game/globals.h"
#include "game/protos.h"


void pl_gunrock_play_motion_sounds(Fighter *p)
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
    case 0x113:
        pl_play_side_se_at_frame(p, 12, 8);
        break;
    case 0x114:
        pl_play_side_se_at_frame(p, 16, 9);
        break;
    case 0x111:
        pl_play_side_se_at_frame(p, 8, 9);
        break;
    case 0x112:
        pl_play_side_se_at_frame(p, 19, 10);
        break;
    case 0x10F:
        pl_play_side_se_at_frame(p, 14, 10);
        break;
    case 0x118:
        pl_play_side_se_at_frame(p, 8, 7);
        break;
    case 0x119:
        pl_play_side_se_at_frame(p, 12, 8);
        break;
    case 0x101:
        pl_play_side_se_at_frame(p, 15, 9);
        break;
    case 0x11A:
        pl_play_side_se_at_frame(p, 19, 9);
        break;
    case 0x11C:
        pl_play_side_se_at_frame(p, 13, 10);
        break;
    case 0x10E:
        pl_play_side_se_at_frame(p, 1, 7);
        pl_play_side_se_at_frame(p, 12, 7);
        pl_play_side_se_at_frame(p, 23, 7);
        pl_play_side_se_at_frame(p, 30, 7);
        break;
    case 0x10A:
        pl_play_side_se_at_frame(p, 3, 7);
        break;
    case 0x10C:
        pl_play_side_se_at_frame(p, 6, 8);
        break;
    case 0x14A:
        pl_play_side_se_at_frame(p, 14, 9);
        break;
    case 0x139:
        pl_play_side_se_at_frame(p, 14, 9);
        break;
    case 0x19D:
        pl_play_side_se_at_frame(p, 4, 10);
        break;
    case 0x1A0:
        pl_play_side_se_at_frame(p, 0, 10);
        break;
    case 0x197:
        pl_play_side_se_at_frame(p, 4, 10);
        break;
    case 0x147:
        pl_play_side_se_at_frame(p, 2, 7);
        break;
    case 0x1A2:
        pl_play_side_se_at_frame(p, 13, 9);
        break;
    case 0x403:
        pl_play_side_se_at_frame(p, 10, 12);
        pl_play_side_se_at_frame(p, 80, 24);
        break;
    case 0x402:
        pl_play_side_se_at_frame(p, 65, 10);
        break;
    case 0x407:
        pl_play_side_se_at_frame(p, 10, 12);
        break;
    case 0x437:
        pl_play_side_se_at_frame(p, 58, 12);
        break;
    }
    switch ((p->motion_bank << 8) + p->motion_id) {
    case 0x110:
        pl_play_voice_at_frame(p, 5, 3);
        break;
    case 0x118:
        pl_play_voice_at_frame(p, 8, 3);
        break;
    case 0x113:
        pl_play_voice_at_frame(p, 12, 4);
        break;
    case 0x119:
        pl_play_voice_at_frame(p, 12, 4);
        break;
    case 0x101:
        pl_play_voice_at_frame(p, 15, 5);
        break;
    case 0x111:
        pl_play_voice_at_frame(p, 8, 5);
        break;
    case 0x114:
        pl_play_voice_at_frame(p, 16, 6);
        break;
    case 0x10F:
        pl_play_voice_at_frame(p, 14, 6);
        break;
    case 0x11C:
        pl_play_voice_at_frame(p, 13, 6);
        break;
    case 0x11A:
        pl_play_voice_at_frame(p, 19, 6);
        break;
    case 0x112:
        pl_play_voice_at_frame(p, 19, 6);
        break;
    case 0x10E:
        pl_play_voice_at_frame(p, 27, 4);
        break;
    case 0x10A:
        pl_play_voice_at_frame(p, 3, 3);
        break;
    case 0x10C:
        pl_play_voice_at_frame(p, 6, 4);
        break;
    case 0x14A:
        pl_play_voice_at_frame(p, 14, 4);
        break;
    case 0x139:
        pl_play_voice_at_frame(p, 14, 3);
        break;
    case 0x19D:
        pl_play_voice_at_frame(p, 4, 4);
        break;
    case 0x1A0:
        pl_play_voice_at_frame(p, 0, 5);
        break;
    case 0x197:
        pl_play_voice_at_frame(p, 4, 4);
        break;
    case 0x147:
        pl_play_voice_at_frame(p, 2, 3);
        break;
    case 0x1A2:
        pl_play_voice_at_frame(p, 13, 5);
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
    case 0x403:
        pl_play_voice_at_frame(p, 0, 7);
        break;
    case 0x405:
        pl_play_voice_at_frame(p, 5, 7);
        pl_play_voice_at_frame(p, 50, 4);
        break;
    case 0x407:
        pl_play_voice_at_frame(p, 26, 7);
        break;
    case 0x402:
        pl_play_voice_at_frame(p, 0, 3);
        pl_play_voice_at_frame(p, 60, 7);
        break;
    case 0x300:
        pl_play_voice_at_frame(p, 0, 0);
        break;
    case 0x301:
        pl_play_voice_at_frame(p, 0, 29);
        break;
    case 0x302:
        pl_play_voice_at_frame(p, 0, 19);
        break;
    case 0x303:
        pl_play_voice_at_frame(p, 0, 20);
        break;
    }
    switch ((p->motion_bank << 8) + p->motion_id) {
    case 0x6:
    case 0x8:
    case 0xA:
    case 0xD:
    case 0x10:
    case 0x29:
    case 0x37:
    case 0x152:
    case 0x153:
    case 0x154:
    case 0x155:
        pl_set_effect_at_frame(p, 0, 2, 2);
        break;
    case 0x38:
        pl_set_effect_at_frame(p, 0, 2, 2);
        pl_set_effect_at_frame(p, 40, 2, 0);
        break;
    case 0x10A:
        pl_set_effect_at_frame(p, 0, 2, 1);
        pl_set_effect_at_frame(p, 6, 2, 0);
        pl_set_effect_at_frame(p, 25, 2, 1);
        break;
    case 0x10C:
        pl_set_effect_at_frame(p, 0, 2, 2);
        break;
    case 0x10E:
        pl_set_effect_at_frame(p, 0, 1, 2);
        break;
    case 0x10F:
        pl_set_effect_at_frame(p, 14, 0, 1);
        pl_set_effect_at_frame(p, 26, 0, 0);
        break;
    case 0x112:
        pl_set_effect_at_frame(p, 0, 0, 2);
        pl_set_effect_at_frame(p, 0, 1, 1);
        pl_set_effect_at_frame(p, 18, 0, 0);
        pl_set_effect_at_frame(p, 18, 1, 2);
        pl_set_effect_at_frame(p, 40, 1, 0);
        break;
    case 0x113:
        pl_set_effect_at_frame(p, 0, 2, 2);
        pl_set_effect_at_frame(p, 33, 2, 0);
        break;
    case 0x114:
        pl_set_effect_at_frame(p, 0, 2, 2);
        pl_set_effect_at_frame(p, 21, 2, 0);
        break;
    case 0x118:
        pl_set_effect_at_frame(p, 0, 2, 2);
        pl_set_effect_at_frame(p, 29, 2, 0);
        break;
    case 0x11A:
        pl_set_effect_at_frame(p, 0, 2, 1);
        pl_set_effect_at_frame(p, 48, 2, 0);
        break;
    case 0x136:
        pl_set_effect_at_frame(p, 0, 2, 1);
        break;
    case 0x137:
        pl_set_effect_at_frame(p, 0, 2, 0);
        break;
    case 0x138:
        pl_set_effect_at_frame(p, 0, 2, 0);
        break;
    case 0x139:
        pl_set_effect_at_frame(p, 0, 2, 1);
        pl_set_effect_at_frame(p, 44, 2, 0);
        break;
    case 0x13B:
        pl_set_effect_at_frame(p, 0, 2, 2);
        pl_set_effect_at_frame(p, 30, 2, 0);
        break;
    case 0x13C:
        pl_set_effect_at_frame(p, 0, 2, 2);
        pl_set_effect_at_frame(p, 31, 2, 0);
        break;
    case 0x14E:
        pl_set_effect_at_frame(p, 0, 2, 3);
        pl_set_effect_at_frame(p, 19, 2, 0);
        break;
    case 0x160:
        pl_set_effect_at_frame(p, 53, 2, 1);
        break;
    case 0x161:
        pl_set_effect_at_frame(p, 0, 2, 1);
        pl_set_effect_at_frame(p, 11, 2, 0);
        break;
    case 0x163:
        pl_set_effect_at_frame(p, 0, 2, 1);
        break;
    case 0x164:
        pl_set_effect_at_frame(p, 0, 2, 1);
        break;
    case 0x165:
        pl_set_effect_at_frame(p, 0, 2, 0);
        break;
    case 0x166:
        pl_set_effect_at_frame(p, 4, 1, 2);
        pl_set_effect_at_frame(p, 12, 1, 0);
        pl_set_effect_at_frame(p, 16, 0, 2);
        pl_set_effect_at_frame(p, 23, 0, 0);
        break;
    case 0x168:
        pl_set_effect_at_frame(p, 0, 2, 1);
        break;
    case 0x169:
        pl_set_effect_at_frame(p, 0, 2, 1);
        pl_set_effect_at_frame(p, 76, 2, 0);
        break;
    case 0x196:
        pl_set_effect_at_frame(p, 0, 2, 2);
        break;
    case 0x197:
        pl_set_effect_at_frame(p, 0, 2, 1);
        break;
    case 0x198:
        pl_set_effect_at_frame(p, 0, 2, 1);
        pl_set_effect_at_frame(p, 24, 2, 0);
        break;
    case 0x199:
        pl_set_effect_at_frame(p, 0, 2, 3);
        break;
    case 0x19A:
        pl_set_effect_at_frame(p, 0, 2, 3);
        pl_set_effect_at_frame(p, 17, 2, 0);
        break;
    case 0x19D:
        pl_set_effect_at_frame(p, 0, 2, 1);
        pl_set_effect_at_frame(p, 71, 2, 0);
        break;
    case 0x1A0:
        pl_set_effect_at_frame(p, 0, 2, 1);
        break;
    case 0x1A1:
        pl_set_effect_at_frame(p, 0, 2, 1);
        pl_set_effect_at_frame(p, 24, 2, 0);
        break;
    case 0x1A2:
        pl_set_effect_at_frame(p, 0, 2, 1);
        break;
    case 0x300:
        pl_set_effect_at_frame(p, 59, 2, 1);
        pl_set_effect_at_frame(p, 117, 2, 0);
        break;
    case 0x301:
        pl_set_effect_at_frame(p, 48, 1, 1);
        pl_set_effect_at_frame(p, 116, 1, 0);
        break;
    case 0x302:
        pl_set_effect_at_frame(p, 51, 2, 1);
        break;
    case 0x303:
        pl_set_effect_at_frame(p, 133, 2, 1);
        pl_set_effect_at_frame(p, 206, 2, 0);
        break;
    case 0x308:
        pl_set_effect_at_frame(p, 0, 2, 1);
        pl_set_effect_at_frame(p, 75, 2, 0);
        break;
    case 0x309:
        pl_set_effect_at_frame(p, 0, 2, 1);
        break;
    case 0x30B:
        pl_set_effect_at_frame(p, 0, 2, 1);
        break;
    case 0x402:
        pl_set_effect_at_frame(p, 66, 2, 2);
        break;
    case 0x403:
        pl_set_effect_at_frame(p, 0, 0, 2);
        pl_set_effect_at_frame(p, 26, 2, 2);
        break;
    case 0x405:
        pl_set_effect_at_frame(p, 52, 2, 2);
        pl_set_effect_at_frame(p, 60, 3, 0);
        break;
    case 0x407:
        pl_set_effect_at_frame(p, 63, 2, 2);
        break;
    }
}

void pl_set_effect_at_frame(Fighter *p, unsigned char frame, signed char kind, signed char on)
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
