/* @unit 0c071e60-0c072818 @fill 00 -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"


void pl_wangtang_cue_at_frame(Fighter *p, signed char frame, signed char mode, unsigned char val)
{
    if (p->motion_frame != frame) {
        return;
    }
    switch (mode) {
    case 0:
        p->effect_flag_b = val;
        break;
    case 1:
        p->effect_flag_c = val;
        break;
    case 2:
        p->effect_flag_b = val;
        p->effect_flag_c = val;
        break;
    case 3:
        ((Fighter *)((void *)p->opponent))->effect_flag_b = val;
        ((Fighter *)((void *)p->opponent))->effect_flag_c = val;
        break;
    case 4:
        if (p->power_form == 0) {
            p->effect_flag_a = val;
        }
        break;
    case 5:
        if (!((Fighter *)((void *)p->opponent))->power_form) {
            ((Fighter *)((void *)p->opponent))->effect_flag_a = val;
        }
        break;
    }
}

void pl_wangtang_motion_sfx(Fighter *p)
{
    int move_code;

    if (p->sfx_off == 1) {
        return;
    }
    pl_play_common_motion_sounds(p);
    pl_play_common_motion_voices(p);
    move_code = (p->motion_bank << 8) + p->motion_id;
    switch (move_code) {
    case 257:
        pl_play_side_se_at_frame(p, 1, 7);
        pl_play_side_se_at_frame(p, 14, 7);
        break;
    case 270:
        pl_play_side_se_at_frame(p, 5, 10);
        break;
    case 276:
        pl_play_side_se_at_frame(p, 5, 9);
        break;
    case 272:
        pl_play_side_se_at_frame(p, 5, 7);
        break;
    case 273:
        pl_play_side_se_at_frame(p, 9, 8);
        break;
    case 279:
        pl_play_side_se_at_frame(p, 7, 8);
        break;
    case 274:
        pl_play_side_se_at_frame(p, 8, 9);
        break;
    case 277:
        pl_play_side_se_at_frame(p, 10, 9);
        break;
    case 275:
        pl_play_side_se_at_frame(p, 13, 10);
        break;
    case 280:
        pl_play_side_se_at_frame(p, 5, 7);
        break;
    case 281:
        pl_play_side_se_at_frame(p, 9, 8);
        break;
    case 283:
        pl_play_side_se_at_frame(p, 11, 10);
        break;
    case 282:
        pl_play_side_se_at_frame(p, 5, 9);
        pl_play_side_se_at_frame(p, 18, 9);
        break;
    case 266:
        pl_play_side_se_at_frame(p, 11, 7);
        break;
    case 268:
        pl_play_side_se_at_frame(p, 11, 9);
        break;
    case 330:
        pl_play_side_se_at_frame(p, 11, 9);
        break;
    case 313:
        pl_play_side_se_at_frame(p, 2, 8);
        pl_play_side_se_at_frame(p, 11, 9);
        break;
    case 309:
        pl_play_side_se_at_frame(p, 1, 15);
        break;
    case 310:
        pl_play_side_se_at_frame(p, 6, 7);
        break;
    case 311:
        pl_play_side_se_at_frame(p, 5, 8);
        break;
    case 312:
        pl_play_side_se_at_frame(p, 7, 15);
        break;
    case 286:
        pl_play_side_se_at_frame(p, 11, 10);
        break;
    case 413:
        pl_play_side_se_at_frame(p, 11, 9);
        break;
    case 403:
        pl_play_side_se_at_frame(p, 25, 11);
        break;
    case 404:
        pl_play_side_se_at_frame(p, 1, 10);
        break;
    case 424:
        pl_play_side_se_at_frame(p, 1, 7);
        pl_play_side_se_at_frame(p, 5, 7);
        pl_play_side_se_at_frame(p, 9, 7);
        pl_play_side_se_at_frame(p, 13, 7);
        pl_play_side_se_at_frame(p, 17, 8);
        break;
    case 407:
        pl_play_side_se_at_frame(p, 1, 9);
        break;
    case 421:
        pl_play_side_se_at_frame(p, 15, 12);
        break;
    case 416:
        pl_play_side_se_at_frame(p, 1, 9);
        break;
    case 423:
        pl_play_side_se_at_frame(p, 1, 7);
        pl_play_side_se_at_frame(p, 1, 7);
        pl_play_side_se_at_frame(p, 1, 7);
        break;
    case 418:
        pl_play_side_se_at_frame(p, 1, 10);
        break;
    case 21:
        pl_play_side_se_at_frame(p, 0, 14);
        break;
    case 22:
        pl_play_side_se_at_frame(p, 0, 14);
        break;
    case 23:
        pl_play_side_se_at_frame(p, 0, 14);
        break;
    case 41:
        pl_play_side_se_at_frame(p, 0, 14);
        break;
    case 769:
        pl_play_side_se_at_frame(p, 6, 7);
        pl_play_side_se_at_frame(p, 32, 15);
        break;
    case 775:
        pl_play_side_se_at_frame(p, 7, 15);
        pl_play_side_se_at_frame(p, 18, 14);
        break;
    case 1024:
        pl_play_side_se_at_frame(p, 31, 7);
        pl_play_side_se_at_frame(p, 44, 7);
        pl_play_side_se_at_frame(p, 56, 7);
        pl_play_side_se_at_frame(p, 69, 7);
        pl_play_side_se_at_frame(p, 80, 7);
        pl_play_side_se_at_frame(p, 92, 7);
        pl_play_side_se_at_frame(p, 117, 9);
        break;
    case 1031:
        pl_play_side_se_at_frame(p, 10, 11);
        break;
    case 1027:
        pl_play_side_se_at_frame(p, 10, 12);
        break;
    }
    switch (move_code) {
    case 353:
        pl_play_voice_at_frame(p, 12, 50);
        break;
    case 354:
        pl_play_voice_at_frame(p, 29, 50);
        break;
    case 352:
    case 359:
        pl_play_voice_at_frame(p, 0, 24);
        pl_play_voice_at_frame(p, 14, 50);
        break;
    case 360:
        pl_play_voice_at_frame(p, 12, 50);
        break;
    case 361:
        pl_play_voice_at_frame(p, 29, 50);
        break;
    case 355:
        pl_play_voice_at_frame(p, 19, 25);
        pl_play_voice_at_frame(p, 19, 54);
        break;
    case 357:
        pl_play_voice_at_frame(p, 0, 28);
        break;
    case 368:
        pl_play_voice_at_frame(p, 0, 28);
        break;
    case 362:
        pl_play_voice_at_frame(p, 0, 27);
        break;
    case 272:
        pl_play_voice_at_frame(p, 10, 3);
        break;
    case 280:
        pl_play_voice_at_frame(p, 10, 3);
        break;
    case 273:
        pl_play_voice_at_frame(p, 10, 4);
        break;
    case 281:
        pl_play_voice_at_frame(p, 10, 4);
        break;
    case 274:
        pl_play_voice_at_frame(p, 10, 5);
        break;
    case 257:
        pl_play_voice_at_frame(p, 10, 5);
        break;
    case 276:
        pl_play_voice_at_frame(p, 10, 5);
        break;
    case 282:
        pl_play_voice_at_frame(p, 10, 5);
        break;
    case 275:
        pl_play_voice_at_frame(p, 10, 6);
        break;
    case 270:
        pl_play_voice_at_frame(p, 10, 6);
        break;
    case 277:
        pl_play_voice_at_frame(p, 10, 6);
        break;
    case 283:
        pl_play_voice_at_frame(p, 10, 6);
        break;
    case 258:
        pl_play_voice_at_frame(p, 10, 3);
        pl_play_voice_at_frame(p, 20, 5);
        break;
    case 286:
        pl_play_voice_at_frame(p, 10, 5);
        break;
    case 284:
        pl_play_voice_at_frame(p, 10, 3);
        pl_play_voice_at_frame(p, 20, 4);
        break;
    case 266:
        pl_play_voice_at_frame(p, 1, 3);
        break;
    case 268:
        pl_play_voice_at_frame(p, 1, 5);
        break;
    case 330:
        pl_play_voice_at_frame(p, 1, 5);
        break;
    case 313:
        pl_play_voice_at_frame(p, 1, 4);
        pl_play_voice_at_frame(p, 1, 5);
        break;
    case 310:
        pl_play_voice_at_frame(p, 6, 3);
        break;
    case 311:
        pl_play_voice_at_frame(p, 5, 4);
        break;
    case 413:
        pl_play_voice_at_frame(p, 1, 5);
        break;
    case 404:
        pl_play_voice_at_frame(p, 1, 5);
        break;
    case 1024:
        pl_play_voice_at_frame(p, 31, 3);
        pl_play_voice_at_frame(p, 44, 3);
        pl_play_voice_at_frame(p, 56, 3);
        pl_play_voice_at_frame(p, 69, 3);
        pl_play_voice_at_frame(p, 80, 3);
        pl_play_voice_at_frame(p, 92, 3);
        pl_play_voice_at_frame(p, 117, 7);
        break;
    case 407:
        pl_play_voice_at_frame(p, 1, 4);
        break;
    case 421:
        pl_play_voice_at_frame(p, 1, 5);
        break;
    case 416:
        pl_play_voice_at_frame(p, 1, 4);
        break;
    case 423:
        pl_play_voice_at_frame(p, 1, 5);
        break;
    case 418:
        pl_play_voice_at_frame(p, 1, 4);
        break;
    case 1025:
        pl_play_voice_at_frame(p, 40, 5);
        break;
    case 1031:
        pl_play_voice_at_frame((Fighter *)((void *)p->opponent), 31, 12);
        pl_play_voice_at_frame(p, 30, 5);
        break;
    case 1028:
        pl_play_voice_at_frame(p, 1, 5);
        break;
    case 768:
        pl_play_voice_at_frame(p, 20, 0);
        break;
    case 769:
        pl_play_voice_at_frame(p, 10, 29);
        break;
    case 770:
        pl_play_voice_at_frame(p, 0, 19);
        break;
    case 771:
        pl_play_voice_at_frame(p, 0, 20);
        break;
    case 21:
        pl_play_voice_at_frame(p, 0, 16);
        break;
    case 22:
        pl_play_voice_at_frame(p, 0, 16);
        break;
    case 23:
        pl_play_voice_at_frame(p, 0, 16);
        break;
    case 41:
        pl_play_voice_at_frame(p, 0, 16);
        break;
    case 55:
        pl_play_voice_at_frame(p, 0, 3);
        break;
    case 56:
        pl_play_voice_at_frame(p, 0, 3);
        break;
    }
    switch ((p->motion_bank << 8) + p->motion_id) {
    case 266:
        pl_wangtang_cue_at_frame(p, 0, 2, 0);
        pl_wangtang_cue_at_frame(p, 3, 1, 2);
        pl_wangtang_cue_at_frame(p, 31, 1, 0);
        break;
    case 268:
        pl_wangtang_cue_at_frame(p, 0, 2, 0);
        pl_wangtang_cue_at_frame(p, 6, 2, 2);
        pl_wangtang_cue_at_frame(p, 25, 2, 0);
        break;
    case 272:
        pl_wangtang_cue_at_frame(p, 0, 2, 0);
        pl_wangtang_cue_at_frame(p, 6, 2, 2);
        pl_wangtang_cue_at_frame(p, 13, 2, 0);
        break;
    case 273:
        pl_wangtang_cue_at_frame(p, 0, 2, 0);
        pl_wangtang_cue_at_frame(p, 4, 2, 2);
        pl_wangtang_cue_at_frame(p, 22, 2, 0);
        break;
    case 274:
        pl_wangtang_cue_at_frame(p, 0, 2, 0);
        pl_wangtang_cue_at_frame(p, 7, 1, 2);
        pl_wangtang_cue_at_frame(p, 9, 0, 2);
        pl_wangtang_cue_at_frame(p, 25, 2, 0);
        break;
    case 276:
        pl_wangtang_cue_at_frame(p, 0, 2, 0);
        pl_wangtang_cue_at_frame(p, 6, 2, 2);
        pl_wangtang_cue_at_frame(p, 26, 2, 0);
        break;
    case 277:
        pl_wangtang_cue_at_frame(p, 0, 2, 2);
        pl_wangtang_cue_at_frame(p, 26, 2, 0);
        break;
    case 330:
        pl_wangtang_cue_at_frame(p, 0, 2, 0);
        pl_wangtang_cue_at_frame(p, 7, 2, 2);
        pl_wangtang_cue_at_frame(p, 29, 2, 0);
        break;
    case 776:
        pl_wangtang_cue_at_frame(p, 0, 2, 0);
        pl_wangtang_cue_at_frame(p, 6, 2, 2);
        pl_wangtang_cue_at_frame(p, 83, 2, 0);
        break;
    case 1024:
        pl_wangtang_cue_at_frame(p, 0, 2, 0);
        pl_wangtang_cue_at_frame(p, 31, 2, 2);
        pl_wangtang_cue_at_frame(p, -98, 2, 0);
        break;
    }
}
