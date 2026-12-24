/* @unit 0c06d8b0-0c06dff0 @fill 00 -extra=a=400 */
/* Ryoma: sounds that follow the motions. */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


/* Plays the sound effects, then the voices, of the running motion. The key is bank * 256 + motion id, and each
   call names the frame at which its sound starts. The sounds all fighters share come first. */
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
    case MOTION(MOT_BANK_ATTACK, 16):
        pl_play_side_se_at_frame(player, 5, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, 17):
        pl_play_side_se_at_frame(player, 10, 8);
        break;
    case MOTION(MOT_BANK_ATTACK, 18):
        pl_play_side_se_at_frame(player, 11, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 22):
        pl_play_side_se_at_frame(player, 10, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 19):
        pl_play_side_se_at_frame(player, 19, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 23):
        pl_play_side_se_at_frame(player, 8, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 26):
        pl_play_side_se_at_frame(player, 7, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 14):
        pl_play_side_se_at_frame(player, 14, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 12):
        pl_play_side_se_at_frame(player, 2, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, 10):
        pl_play_side_se_at_frame(player, 5, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_X):
        pl_play_side_se_at_frame(player, 5, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_Y):
        pl_play_side_se_at_frame(player, 0, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 24):
        pl_play_side_se_at_frame(player, 7, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, 25):
        pl_play_side_se_at_frame(player, 11, 8);
        break;
    case MOTION(MOT_BANK_ATTACK, 28):
        pl_play_side_se_at_frame(player, 9, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 27):
        pl_play_side_se_at_frame(player, 24, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 0):
        pl_play_side_se_at_frame(player, 12, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 29):
        pl_play_side_se_at_frame(player, 17, 10);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_A):
        pl_play_side_se_at_frame(player, 0, SE_GRAB);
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
    case MOTION(MOT_BANK_BASIC, MOT_THROW_COUNTER):
        pl_play_side_se_at_frame(player, 0, SE_GRAB);
        break;
    case MOTION(MOT_BANK_ATTACK, 96):
        pl_play_side_se_at_frame(player, 15, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, 100):
        pl_play_side_se_at_frame(player, 15, 8);
        break;
    case MOTION(MOT_BANK_ATTACK, 97):
        pl_play_side_se_at_frame(player, 12, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 101):
        pl_play_side_se_at_frame(player, 1, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 103):
        pl_play_side_se_at_frame(player, 1, 10);
        break;
    case MOTION(MOT_BANK_POWER, 0):
        pl_play_side_se_at_frame(player, 137, 9);
        break;
    case MOTION(MOT_BANK_POWER, 7):
        pl_play_side_se_at_frame(player, 14, 11);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_RUN):
        pl_play_side_se_at_frame(player, 0, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_AIR):
        pl_play_side_se_at_frame(player, 0, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_START):
        pl_play_side_se_at_frame(player, 16, 11);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_SPIN):
        pl_play_side_se_at_frame(player, 0, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_JUMP):
        pl_play_side_se_at_frame(player, 0, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 165):
        pl_play_side_se_at_frame(player, 32, 11);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_DIVE_START):
        pl_play_side_se_at_frame(player, 5, SE_HIGH_JUMP);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_DIVE):
        pl_play_side_se_at_frame(player, 0, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_DIVE_NEXT):
        pl_play_side_se_at_frame(player, 0, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_END):
        pl_play_side_se_at_frame(player, 0, 9);
        pl_play_side_se_at_frame(player, 8, 9);
        pl_play_side_se_at_frame(player, 16, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_EDGE_KICK):
        pl_play_side_se_at_frame(player, 2, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_EDGE_START):
        pl_play_side_se_at_frame(player, 25, 9);
        break;
    }
    switch (move_code) {
    case MOTION(MOT_BANK_ATTACK, 16):
        pl_play_voice_at_frame(player, 7, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, 24):
        pl_play_voice_at_frame(player, 10, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, 17):
        pl_play_voice_at_frame(player, 12, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, 25):
        pl_play_voice_at_frame(player, 13, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, 18):
        pl_play_voice_at_frame(player, 14, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 28):
        pl_play_voice_at_frame(player, 13, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 22):
        pl_play_voice_at_frame(player, 14, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 26):
        pl_play_voice_at_frame(player, 10, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 19):
        pl_play_voice_at_frame(player, 23, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 23):
        pl_play_voice_at_frame(player, 11, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 27):
        pl_play_voice_at_frame(player, 28, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 14):
        pl_play_voice_at_frame(player, 19, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 12):
        pl_play_voice_at_frame(player, 2, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, 10):
        pl_play_voice_at_frame(player, 5, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_X):
        pl_play_voice_at_frame(player, 5, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_Y):
        pl_play_voice_at_frame(player, 0, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 0):
        pl_play_voice_at_frame(player, 10, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 29):
        pl_play_voice_at_frame(player, 16, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 96):
        pl_play_voice_at_frame(player, 15, 24);
        break;
    case MOTION(MOT_BANK_ATTACK, 98):
        pl_play_voice_at_frame(player, 8, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 99):
        pl_play_voice_at_frame(player, 5, 24);
        pl_play_voice_at_frame(player, 4, 48);
        break;
    case MOTION(MOT_BANK_ATTACK, 111):
        pl_play_voice_at_frame(player, 7, 25);
        pl_play_voice_at_frame(player, 8, 49);
        break;
    case MOTION(MOT_BANK_ATTACK, 108):
        pl_play_voice_at_frame(player, 29, 27);
        break;
    case MOTION(MOT_BANK_ATTACK, 109):
        pl_play_voice_at_frame(player, 29, 27);
        break;
    case MOTION(MOT_BANK_POWER, 0):
        pl_play_voice_at_frame(player, 0, 5);
        pl_play_voice_at_frame(player, 138, 6);
        break;
    case MOTION(MOT_BANK_POWER, 3):
        pl_play_voice_at_frame(player, 16, 4);
        break;
    case MOTION(MOT_BANK_POWER, 4):
        pl_play_voice_at_frame(player, 0, 5);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_A):
        pl_play_voice_at_frame(player, 1, VOICE_EVADE_JUMP);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_B):
        pl_play_voice_at_frame(player, 1, VOICE_EVADE_JUMP);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_C):
        pl_play_voice_at_frame(player, 1, VOICE_EVADE_JUMP);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_D):
        pl_play_voice_at_frame(player, 1, VOICE_EVADE_JUMP);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_CIRCLE):
        pl_play_voice_at_frame(player, 2, 4);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_THROW_COUNTER):
        pl_play_voice_at_frame(player, 5, 4);
        break;
    case MOTION(MOT_BANK_BASIC, 83):
        pl_play_voice_at_frame(player, 0, VOICE_GRAB);
        break;
    case MOTION(MOT_BANK_BASIC, 157):
        pl_play_voice_at_frame(player, 0, VOICE_HIGH_JUMP);
        break;
    case MOTION(MOT_BANK_POWER, 7):
        pl_play_voice_at_frame(player, 14, 5);
        pl_play_voice_at_frame((Fighter *)((void *)player->opponent), 26, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_RUN):
        pl_play_voice_at_frame(player, 0, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_AIR):
        pl_play_voice_at_frame(player, 0, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_SPIN):
        pl_play_voice_at_frame(player, 0, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_JUMP):
        pl_play_voice_at_frame(player, 0, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_DIVE):
        pl_play_voice_at_frame(player, 0, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_DIVE_NEXT):
        pl_play_voice_at_frame(player, 0, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_END):
        pl_play_voice_at_frame(player, 16, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_EDGE_KICK):
        pl_play_voice_at_frame(player, 2, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_EDGE_START):
        pl_play_voice_at_frame(player, 25, 5);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_ENTRANCE_A):
        pl_play_voice_at_frame(player, 68, 55);
        pl_play_voice_at_frame(player, 0, 0);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_ENTRANCE_B):
        pl_play_voice_at_frame(player, 32, 54);
        pl_play_voice_at_frame(player, 0, 28);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_RESULT_A):
        pl_play_voice_at_frame(player, 80, 58);
        pl_play_voice_at_frame(player, 0, 19);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_RESULT_B):
        pl_play_voice_at_frame(player, 135, 57);
        pl_play_voice_at_frame(player, 0, 20);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_CHAR_ACTION):
        pl_play_voice_at_frame(player, 0, 1);
        pl_play_voice_at_frame(player, 50, 56);
        pl_play_voice_at_frame(player, 66, 56);
        pl_play_voice_at_frame(player, 82, 56);
        break;
    }
}
