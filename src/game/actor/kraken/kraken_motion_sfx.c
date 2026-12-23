/* @unit 0c087604-0c087c34 */

#include "game/globals.h"
#include "game/protos.h"


void pl_kraken_play_motion_sounds(Fighter *p)
{
    if (p->sfx_off == 1) {
        return;
    }
    pl_play_common_motion_sounds(p);
    pl_play_common_motion_voices(p);
    switch ((p->motion_bank << 8) + p->motion_id) {
    case 272:
        pl_play_side_se_at_frame(p, 5, 7);
        break;
    case 275:
        pl_play_side_se_at_frame(p, 12, 8);
        break;
    case 276:
        pl_play_side_se_at_frame(p, 16, 9);
        break;
    case 273:
        pl_play_side_se_at_frame(p, 8, 9);
        break;
    case 274:
        pl_play_side_se_at_frame(p, 19, 10);
        break;
    case 271:
        pl_play_side_se_at_frame(p, 14, 10);
        break;
    case 280:
        pl_play_side_se_at_frame(p, 8, 7);
        break;
    case 281:
        pl_play_side_se_at_frame(p, 0, 10);
        break;
    case 257:
        pl_play_side_se_at_frame(p, 15, 9);
        break;
    case 282:
        pl_play_side_se_at_frame(p, 19, 9);
        break;
    case 284:
        pl_play_side_se_at_frame(p, 13, 9);
        break;
    case 277:
        pl_play_side_se_at_frame(p, 5, 10);
        break;
    case 287:
        pl_play_side_se_at_frame(p, 0, 8);
        break;
    case 286:
        pl_play_side_se_at_frame(p, 5, 9);
        break;
    case 283:
        pl_play_side_se_at_frame(p, 0, 10);
        break;
    case 285:
        pl_play_side_se_at_frame(p, 16, 10);
        break;
    case 279:
        pl_play_side_se_at_frame(p, 12, 10);
        break;
    case 269:
        pl_play_side_se_at_frame(p, 5, 9);
        break;
    case 258:
        pl_play_side_se_at_frame(p, 6, 10);
        break;
    case 266:
        pl_play_side_se_at_frame(p, 5, 7);
        break;
    case 268:
        pl_play_side_se_at_frame(p, 5, 10);
        break;
    case 330:
        pl_play_side_se_at_frame(p, 3, 10);
        break;
    case 313:
        pl_play_side_se_at_frame(p, 13, 26);
        break;
    case 413:
        pl_play_side_se_at_frame(p, 0, 10);
        break;
    case 416:
        pl_play_side_se_at_frame(p, 0, 10);
        break;
    case 403:
        pl_play_side_se_at_frame(p, 21, 11);
        break;
    case 404:
        pl_play_side_se_at_frame(p, 0, 10);
        break;
    case 407:
        pl_play_side_se_at_frame(p, 0, 10);
        break;
    case 309:
        pl_play_side_se_at_frame(p, 5, 15);
        break;
    case 310:
        pl_play_side_se_at_frame(p, 4, 7);
        break;
    case 311:
        pl_play_side_se_at_frame(p, 7, 8);
        break;
    case 312:
        pl_play_side_se_at_frame(p, 5, 15);
        break;
    case 327:
        pl_play_side_se_at_frame(p, 5, 7);
        break;
    case 418:
        pl_play_side_se_at_frame(p, 25, 11);
        break;
    case 1024:
        pl_play_side_se_at_frame(p, 106, 9);
        break;
    case 1031:
        pl_play_side_se_at_frame(p, 32, 11);
        break;
    case 1026:
        pl_play_side_se_at_frame(p, 19, 11);
        break;
    }
    switch ((p->motion_bank << 8) + p->motion_id) {
    case 272:
    case 280:
        pl_play_voice_at_frame(p, 0, 3);
        break;
    case 275:
        pl_play_voice_at_frame(p, 0, 4);
        break;
    case 287:
        pl_play_voice_at_frame(p, 0, 4);
        break;
    case 274:
        pl_play_voice_at_frame(p, 0, 5);
        break;
    case 284:
        pl_play_voice_at_frame(p, 0, 5);
        break;
    case 269:
        pl_play_voice_at_frame(p, 0, 5);
        break;
    case 286:
        pl_play_voice_at_frame(p, 0, 5);
        break;
    case 266:
        pl_play_voice_at_frame(p, 5, 3);
        break;
    case 268:
        pl_play_voice_at_frame(p, 5, 5);
        break;
    case 330:
        pl_play_voice_at_frame(p, 3, 5);
        break;
    case 313:
        pl_play_voice_at_frame(p, 13, 5);
        break;
    case 413:
        pl_play_voice_at_frame(p, 0, 5);
        break;
    case 416:
        pl_play_voice_at_frame(p, 0, 5);
        break;
    case 404:
        pl_play_voice_at_frame(p, 0, 5);
        break;
    case 407:
        pl_play_voice_at_frame(p, 0, 5);
        break;
    case 310:
        pl_play_voice_at_frame(p, 4, 3);
        break;
    case 327:
        pl_play_voice_at_frame(p, 5, 3);
        break;
    case 418:
        pl_play_voice_at_frame(p, 25, 5);
        break;
    case 277:
        pl_play_voice_at_frame(p, 0, 6);
        break;
    case 281:
        pl_play_voice_at_frame(p, 0, 6);
        break;
    case 258:
        pl_play_voice_at_frame(p, 0, 6);
        break;
    case 283:
        pl_play_voice_at_frame(p, 0, 6);
        break;
    case 279:
        pl_play_voice_at_frame(p, 0, 6);
        break;
    case 285:
        pl_play_voice_at_frame(p, 16, 6);
        break;
    case 768:
        pl_play_voice_at_frame(p, 0, 0);
        break;
    case 769:
        pl_play_voice_at_frame(p, 0, 29);
        break;
    case 1025:
        pl_play_voice_at_frame(p, 0, 7);
        break;
    case 1031:
        pl_play_voice_at_frame(p, 32, 5);
        break;
    case 1026:
        pl_play_voice_at_frame(p, 0, 3);
        pl_play_voice_at_frame(p, 19, 5);
        break;
    case 1024:
        pl_play_voice_at_frame(p, 41, 3);
        pl_play_voice_at_frame(p, 57, 4);
        pl_play_voice_at_frame(p, 70, 3);
        pl_play_voice_at_frame(p, 106, 5);
        break;
    case 20:
        pl_play_voice_at_frame(p, 0, 16);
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
        pl_play_voice_at_frame(p, 0, 16);
        break;
    case 770:
        pl_play_voice_at_frame(p, 0, 19);
        break;
    case 771:
        pl_play_voice_at_frame(p, 0, 20);
        break;
    case 352:
        pl_play_voice_at_frame(p, 13, 25);
        break;
    case 355:
        pl_play_voice_at_frame(p, 13, 25);
        break;
    case 356:
        pl_play_voice_at_frame(p, 21, 24);
        break;
    case 357:
        pl_play_voice_at_frame(p, 21, 24);
        break;
    case 360:
        pl_play_voice_at_frame(p, 0, 26);
        break;
    case 368:
        pl_play_voice_at_frame(p, 0, 26);
        break;
    case 363:
        pl_play_voice_at_frame(p, 10, 27);
        break;
    case 1028:
        pl_play_voice_at_frame(p, 20, 28);
        break;
    }
}
