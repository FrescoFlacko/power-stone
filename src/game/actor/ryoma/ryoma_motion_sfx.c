/* @unit 0c06d8b0-0c06dff0 @fill 00 -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"


void pl_ryoma_motion_sfx(Fighter *player)
{
    int move_code;

    if (player->sfx_off == 1) {
        return;
    }
    move_code = (player->motion_bank << 8) + player->motion_id;
    pl_play_common_motion_sounds(player);
    pl_play_common_motion_voices(player);
    switch (move_code) {
    case 272:
        pl_play_side_se_at_frame(player, 5, 7);
        break;
    case 273:
        pl_play_side_se_at_frame(player, 10, 8);
        break;
    case 274:
        pl_play_side_se_at_frame(player, 11, 9);
        break;
    case 278:
        pl_play_side_se_at_frame(player, 10, 9);
        break;
    case 275:
        pl_play_side_se_at_frame(player, 19, 10);
        break;
    case 279:
        pl_play_side_se_at_frame(player, 8, 10);
        break;
    case 282:
        pl_play_side_se_at_frame(player, 7, 9);
        break;
    case 270:
        pl_play_side_se_at_frame(player, 14, 10);
        break;
    case 268:
        pl_play_side_se_at_frame(player, 2, 7);
        break;
    case 266:
        pl_play_side_se_at_frame(player, 5, 9);
        break;
    case 330:
        pl_play_side_se_at_frame(player, 5, 9);
        break;
    case 313:
        pl_play_side_se_at_frame(player, 0, 9);
        break;
    case 280:
        pl_play_side_se_at_frame(player, 7, 7);
        break;
    case 281:
        pl_play_side_se_at_frame(player, 11, 8);
        break;
    case 284:
        pl_play_side_se_at_frame(player, 9, 9);
        break;
    case 283:
        pl_play_side_se_at_frame(player, 24, 10);
        break;
    case 256:
        pl_play_side_se_at_frame(player, 12, 10);
        break;
    case 285:
        pl_play_side_se_at_frame(player, 17, 10);
        break;
    case 20:
        pl_play_side_se_at_frame(player, 0, 14);
        break;
    case 21:
        pl_play_side_se_at_frame(player, 0, 14);
        break;
    case 22:
        pl_play_side_se_at_frame(player, 0, 14);
        break;
    case 23:
        pl_play_side_se_at_frame(player, 0, 14);
        break;
    case 41:
        pl_play_side_se_at_frame(player, 0, 14);
        break;
    case 55:
        pl_play_side_se_at_frame(player, 0, 14);
        break;
    case 352:
        pl_play_side_se_at_frame(player, 15, 7);
        break;
    case 356:
        pl_play_side_se_at_frame(player, 15, 8);
        break;
    case 353:
        pl_play_side_se_at_frame(player, 12, 9);
        break;
    case 357:
        pl_play_side_se_at_frame(player, 1, 9);
        break;
    case 359:
        pl_play_side_se_at_frame(player, 1, 10);
        break;
    case 1024:
        pl_play_side_se_at_frame(player, 137, 9);
        break;
    case 1031:
        pl_play_side_se_at_frame(player, 14, 11);
        break;
    case 413:
        pl_play_side_se_at_frame(player, 0, 9);
        break;
    case 416:
        pl_play_side_se_at_frame(player, 0, 9);
        break;
    case 403:
        pl_play_side_se_at_frame(player, 16, 11);
        break;
    case 404:
        pl_play_side_se_at_frame(player, 0, 9);
        break;
    case 407:
        pl_play_side_se_at_frame(player, 0, 9);
        break;
    case 421:
        pl_play_side_se_at_frame(player, 32, 11);
        break;
    case 309:
        pl_play_side_se_at_frame(player, 5, 15);
        break;
    case 310:
        pl_play_side_se_at_frame(player, 0, 9);
        break;
    case 311:
        pl_play_side_se_at_frame(player, 0, 9);
        break;
    case 405:
        pl_play_side_se_at_frame(player, 0, 9);
        pl_play_side_se_at_frame(player, 8, 9);
        pl_play_side_se_at_frame(player, 16, 9);
        break;
    case 327:
        pl_play_side_se_at_frame(player, 2, 7);
        break;
    case 418:
        pl_play_side_se_at_frame(player, 25, 9);
        break;
    }
    switch (move_code) {
    case 272:
        pl_play_voice_at_frame(player, 7, 3);
        break;
    case 280:
        pl_play_voice_at_frame(player, 10, 3);
        break;
    case 273:
        pl_play_voice_at_frame(player, 12, 4);
        break;
    case 281:
        pl_play_voice_at_frame(player, 13, 4);
        break;
    case 274:
        pl_play_voice_at_frame(player, 14, 5);
        break;
    case 284:
        pl_play_voice_at_frame(player, 13, 5);
        break;
    case 278:
        pl_play_voice_at_frame(player, 14, 5);
        break;
    case 282:
        pl_play_voice_at_frame(player, 10, 5);
        break;
    case 275:
        pl_play_voice_at_frame(player, 23, 6);
        break;
    case 279:
        pl_play_voice_at_frame(player, 11, 6);
        break;
    case 283:
        pl_play_voice_at_frame(player, 28, 6);
        break;
    case 270:
        pl_play_voice_at_frame(player, 19, 6);
        break;
    case 268:
        pl_play_voice_at_frame(player, 2, 3);
        break;
    case 266:
        pl_play_voice_at_frame(player, 5, 5);
        break;
    case 330:
        pl_play_voice_at_frame(player, 5, 5);
        break;
    case 313:
        pl_play_voice_at_frame(player, 0, 5);
        break;
    case 256:
        pl_play_voice_at_frame(player, 10, 5);
        break;
    case 285:
        pl_play_voice_at_frame(player, 16, 5);
        break;
    case 352:
        pl_play_voice_at_frame(player, 15, 24);
        break;
    case 354:
        pl_play_voice_at_frame(player, 8, 6);
        break;
    case 355:
        pl_play_voice_at_frame(player, 5, 24);
        pl_play_voice_at_frame(player, 4, 48);
        break;
    case 367:
        pl_play_voice_at_frame(player, 7, 25);
        pl_play_voice_at_frame(player, 8, 49);
        break;
    case 364:
        pl_play_voice_at_frame(player, 29, 27);
        break;
    case 365:
        pl_play_voice_at_frame(player, 29, 27);
        break;
    case 1024:
        pl_play_voice_at_frame(player, 0, 5);
        pl_play_voice_at_frame(player, 138, 6);
        break;
    case 1027:
        pl_play_voice_at_frame(player, 16, 4);
        break;
    case 1028:
        pl_play_voice_at_frame(player, 0, 5);
        break;
    case 20:
        pl_play_voice_at_frame(player, 1, 16);
        break;
    case 21:
        pl_play_voice_at_frame(player, 1, 16);
        break;
    case 22:
        pl_play_voice_at_frame(player, 1, 16);
        break;
    case 23:
        pl_play_voice_at_frame(player, 1, 16);
        break;
    case 41:
        pl_play_voice_at_frame(player, 2, 4);
        break;
    case 55:
        pl_play_voice_at_frame(player, 5, 4);
        break;
    case 83:
        pl_play_voice_at_frame(player, 0, 15);
        break;
    case 157:
        pl_play_voice_at_frame(player, 0, 17);
        break;
    case 1031:
        pl_play_voice_at_frame(player, 14, 5);
        pl_play_voice_at_frame((Fighter *)((void *)player->opponent), 26, 10);
        break;
    case 413:
        pl_play_voice_at_frame(player, 0, 5);
        break;
    case 416:
        pl_play_voice_at_frame(player, 0, 5);
        break;
    case 404:
        pl_play_voice_at_frame(player, 0, 5);
        break;
    case 407:
        pl_play_voice_at_frame(player, 0, 5);
        break;
    case 310:
        pl_play_voice_at_frame(player, 0, 4);
        break;
    case 311:
        pl_play_voice_at_frame(player, 0, 5);
        break;
    case 405:
        pl_play_voice_at_frame(player, 16, 5);
        break;
    case 327:
        pl_play_voice_at_frame(player, 2, 3);
        break;
    case 418:
        pl_play_voice_at_frame(player, 25, 5);
        break;
    case 768:
        pl_play_voice_at_frame(player, 68, 55);
        pl_play_voice_at_frame(player, 0, 0);
        break;
    case 769:
        pl_play_voice_at_frame(player, 32, 54);
        pl_play_voice_at_frame(player, 0, 28);
        break;
    case 770:
        pl_play_voice_at_frame(player, 80, 58);
        pl_play_voice_at_frame(player, 0, 19);
        break;
    case 771:
        pl_play_voice_at_frame(player, 135, 57);
        pl_play_voice_at_frame(player, 0, 20);
        break;
    case 775:
        pl_play_voice_at_frame(player, 0, 1);
        pl_play_voice_at_frame(player, 50, 56);
        pl_play_voice_at_frame(player, 66, 56);
        pl_play_voice_at_frame(player, 82, 56);
        break;
    }
}
