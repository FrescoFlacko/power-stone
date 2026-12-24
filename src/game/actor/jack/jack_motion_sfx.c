/* @unit 0c076d98-0c077428 -extra=a=400 */
/* Jack: sounds that follow his motions. */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


/* Plays the sound effects, then the voices, of the running motion. The key is bank * 256 + motion id, and each
   call names the frame at which its sound starts. */
void pl_jack_motion_sfx(Fighter *player)
{
    int move_code;

    if (player->sfx_off == 1) {
        return;
    }
    pl_play_common_motion_sounds(player);
    pl_play_common_motion_voices(player);
    move_code = (player->motion_bank << 8) + player->motion_id;
    switch (move_code) {
    case MOTION(MOT_BANK_ATTACK, 16):
        pl_play_side_se_at_frame(player, 5, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, 17):
        pl_play_side_se_at_frame(player, 9, 8);
        break;
    case MOTION(MOT_BANK_ATTACK, 18):
        pl_play_side_se_at_frame(player, 8, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 4):
        pl_play_side_se_at_frame(player, 10, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 26):
    case MOTION(MOT_BANK_ATTACK, 27):
        pl_play_side_se_at_frame(player, 10, 9);
        pl_play_side_se_at_frame(player, 20, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 24):
        pl_play_side_se_at_frame(player, 5, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, 1):
        pl_play_side_se_at_frame(player, 9, 8);
        break;
    case MOTION(MOT_BANK_ATTACK, 2):
        pl_play_side_se_at_frame(player, 9, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 3):
        pl_play_side_se_at_frame(player, 9, 11);
        break;
    case MOTION(MOT_BANK_ATTACK, 0):
        pl_play_side_se_at_frame(player, 5, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 21):
        pl_play_side_se_at_frame(player, 10, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 19):
        pl_play_side_se_at_frame(player, 13, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 23):
        pl_play_side_se_at_frame(player, 7, 8);
        break;
    case MOTION(MOT_BANK_ATTACK, 25):
        pl_play_side_se_at_frame(player, 9, 8);
        break;
    case MOTION(MOT_BANK_ATTACK, 30):
        pl_play_side_se_at_frame(player, 11, 10);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_B):
        pl_play_side_se_at_frame(player, 0, SE_GRAB);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_C):
        pl_play_side_se_at_frame(player, 0, SE_GRAB);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_D):
        pl_play_side_se_at_frame(player, 0, SE_GRAB);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_CIRCLE):
        pl_play_side_se_at_frame(player, 0, SE_GRAB);
        break;
    case MOTION(MOT_BANK_ATTACK, 10):
        pl_play_side_se_at_frame(player, 5, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, 12):
        pl_play_side_se_at_frame(player, 5, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_X):
        pl_play_side_se_at_frame(player, 6, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_Y):
        pl_play_side_se_at_frame(player, 3, 11);
        break;
    case MOTION(MOT_BANK_POWER, 0):
        pl_play_side_se_at_frame(player, 21, 7);
        pl_play_side_se_at_frame(player, 32, 7);
        pl_play_side_se_at_frame(player, 48, 7);
        pl_play_side_se_at_frame(player, 64, 7);
        pl_play_side_se_at_frame(player, 80, 7);
        pl_play_side_se_at_frame(player, 98, 3);
        break;
    case MOTION(MOT_BANK_POWER, 7):
        pl_play_side_se_at_frame(player, 12, 11);
        break;
    case MOTION(MOT_BANK_POWER, 3):
        pl_play_side_se_at_frame(player, 36, 7);
        pl_play_side_se_at_frame(player, 44, 7);
        pl_play_side_se_at_frame(player, 49, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_RUN):
        pl_play_side_se_at_frame(player, 9, 7);
        pl_play_side_se_at_frame(player, 18, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_EDGE_KICK):
        pl_play_side_se_at_frame(player, 5, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_EDGE_START):
        pl_play_side_se_at_frame(player, 25, 11);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_AIR_START):
        pl_play_side_se_at_frame(player, 0, SE_HIGH_JUMP);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_JUMP):
        pl_play_side_se_at_frame(player, 0, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_START):
        pl_play_side_se_at_frame(player, 9, 11);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_SPIN):
        pl_play_side_se_at_frame(player, 0, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_DIVE_START):
        pl_play_side_se_at_frame(player, 5, SE_HIGH_JUMP);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_DIVE):
        pl_play_side_se_at_frame(player, 0, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_DIVE_NEXT):
        pl_play_side_se_at_frame(player, 3, 12);
        break;
    default:
        break;
    }
    switch (move_code) {
    case MOTION(MOT_BANK_ATTACK, 96):
        pl_play_voice_at_frame(player, 10, 24);
        goto L_355_end;
    case MOTION(MOT_BANK_ATTACK, 97):
    case MOTION(MOT_BANK_ATTACK, 100):
    case MOTION(MOT_BANK_ATTACK, 102):
        pl_play_voice_at_frame(player, 10, 24);
    L_353_end:
        pl_play_voice_at_frame(player, 10, 48);
        break;
    case MOTION(MOT_BANK_ATTACK, 98):
        pl_play_voice_at_frame(player, 10, 26);
        goto L_353_end;
    case MOTION(MOT_BANK_ATTACK, 101):
        pl_play_voice_at_frame(player, 10, 26);
        goto L_353_end;
    case MOTION(MOT_BANK_ATTACK, 99):
        pl_play_voice_at_frame(player, 10, 26);
    L_355_end:
        pl_play_voice_at_frame(player, 10, 48);
        break;
    case MOTION(MOT_BANK_ATTACK, 103):
        pl_play_voice_at_frame(player, 10, 26);
        pl_play_voice_at_frame(player, 10, 48);
        break;
    case MOTION(MOT_BANK_ATTACK, 104):
    case MOTION(MOT_BANK_ATTACK, 109):
        pl_play_voice_at_frame(player, 10, 27);
        pl_play_voice_at_frame(player, 30, 49);
        break;
    case MOTION(MOT_BANK_ATTACK, 107):
        pl_play_voice_at_frame(player, 0, 28);
        pl_play_voice_at_frame(player, 0, 50);
        break;
    case MOTION(MOT_BANK_ATTACK, 16):
        pl_play_voice_at_frame(player, 10, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, 24):
        pl_play_voice_at_frame(player, 10, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, 17):
        pl_play_voice_at_frame(player, 10, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, 1):
        pl_play_voice_at_frame(player, 10, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, 18):
        pl_play_voice_at_frame(player, 8, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 2):
        pl_play_voice_at_frame(player, 8, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 3):
        pl_play_voice_at_frame(player, 8, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 4):
        pl_play_voice_at_frame(player, 8, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 26):
        pl_play_voice_at_frame(player, 10, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 27):
        pl_play_voice_at_frame(player, 10, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 0):
        pl_play_voice_at_frame(player, 10, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, 49):
        pl_play_voice_at_frame(player, 10, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, 10):
        pl_play_voice_at_frame(player, 4, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 12):
        pl_play_voice_at_frame(player, 5, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_X):
        pl_play_voice_at_frame(player, 6, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_Y):
        pl_play_voice_at_frame(player, 3, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_EDGE_KICK):
        pl_play_voice_at_frame(player, 5, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_EDGE_START):
        pl_play_voice_at_frame(player, 25, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_RUN_START):
        pl_play_voice_at_frame(player, 0, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_AIR):
        pl_play_voice_at_frame(player, 0, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_JUMP):
        pl_play_voice_at_frame(player, 0, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_SPIN):
        pl_play_voice_at_frame(player, 0, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_DIVE_START):
        pl_play_voice_at_frame(player, 0, 5);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_ENTRANCE_A):
        pl_play_voice_at_frame(player, 0, 29);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_ENTRANCE_B):
        pl_play_voice_at_frame(player, 0, 0);
        break;
    case MOTION(MOT_BANK_POWER, 0):
        pl_play_voice_at_frame(player, 21, 7);
        pl_play_voice_at_frame(player, 91, 5);
        break;
    case MOTION(MOT_BANK_POWER, 1):
        pl_play_voice_at_frame(player, 30, 7);
        pl_play_voice_at_frame(player, 90, 5);
        break;
    case MOTION(MOT_BANK_POWER, 3):
        pl_play_voice_at_frame(player, 0, 3);
        pl_play_voice_at_frame(player, 30, 7);
        break;
    case MOTION(MOT_BANK_POWER, 7):
        pl_play_voice_at_frame((Fighter *)((void *)player->opponent), 31, 12);
        pl_play_voice_at_frame(player, 40, 6);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_RESULT_A):
        pl_play_voice_at_frame(player, 0, 19);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_RESULT_B):
        pl_play_voice_at_frame(player, 0, 20);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_B):
        pl_play_voice_at_frame(player, 0, VOICE_EVADE_JUMP);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_C):
        pl_play_voice_at_frame(player, 0, VOICE_EVADE_JUMP);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_D):
        pl_play_voice_at_frame(player, 0, VOICE_EVADE_JUMP);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_CIRCLE):
        pl_play_voice_at_frame(player, 0, VOICE_EVADE_JUMP);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_THROW_COUNTER):
        pl_play_voice_at_frame(player, 0, VOICE_EVADE_JUMP);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_THROW_COUNTERED):
        pl_play_voice_at_frame(player, 0, VOICE_EVADE_JUMP);
        break;
    default:
        break;
    }
}
