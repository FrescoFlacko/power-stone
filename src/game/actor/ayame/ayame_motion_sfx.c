/* @unit 0c080804-0c080ff4 @fill 00 */
/* Ayame: sounds that follow her motions. */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


/* Plays the sound effects, then the voices, of the running motion. The key is bank * 256 + motion id, and each
   call names the frame at which its sound starts. The sounds all fighters share come first. */
void pl_ayame_play_motion_sounds(Fighter *fighter)
{
    if (fighter->sfx_off == 1) {
        return;
    }
    pl_play_common_motion_sounds(fighter);
    pl_play_common_motion_voices(fighter);
    switch ((fighter->motion_bank << 8) + fighter->motion_id) {
    case MOTION(MOT_BANK_ATTACK, 16):
    case MOTION(MOT_BANK_ATTACK, 24):
        pl_play_side_se_at_frame(fighter, 5, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, 17):
        pl_play_side_se_at_frame(fighter, 5, 8);
        break;
    case MOTION(MOT_BANK_ATTACK, 25):
        pl_play_side_se_at_frame(fighter, 5, 8);
        break;
    case MOTION(MOT_BANK_ATTACK, 14):
        pl_play_side_se_at_frame(fighter, 5, 8);
        break;
    case MOTION(MOT_BANK_ATTACK, 21):
        pl_play_side_se_at_frame(fighter, 5, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 1):
        pl_play_side_se_at_frame(fighter, 5, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 29):
        pl_play_side_se_at_frame(fighter, 5, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 0):
        pl_play_side_se_at_frame(fighter, 5, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 26):
        pl_play_side_se_at_frame(fighter, 5, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 22):
        pl_play_side_se_at_frame(fighter, 14, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 27):
        pl_play_side_se_at_frame(fighter, 5, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 18):
        pl_play_side_se_at_frame(fighter, 5, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 28):
        pl_play_side_se_at_frame(fighter, 5, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 20):
        pl_play_side_se_at_frame(fighter, 5, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 3):
        pl_play_side_se_at_frame(fighter, 5, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 10):
        pl_play_side_se_at_frame(fighter, 5, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, 12):
        pl_play_side_se_at_frame(fighter, 5, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_X):
        pl_play_side_se_at_frame(fighter, 5, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_Y):
        pl_play_side_se_at_frame(fighter, 5, 9);
        pl_play_side_se_at_frame(fighter, 10, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_DIVE_START):
        pl_play_side_se_at_frame(fighter, 5, SE_HIGH_JUMP);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_DIVE):
        pl_play_side_se_at_frame(fighter, 5, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_DIVE_NEXT):
        pl_play_side_se_at_frame(fighter, 13, SE_HIGH_JUMP);
        pl_play_side_se_at_frame(fighter, 29, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_RUN):
        pl_play_side_se_at_frame(fighter, 5, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_AIR):
        pl_play_side_se_at_frame(fighter, 5, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_START):
        pl_play_side_se_at_frame(fighter, 15, 11);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_SPIN):
        pl_play_side_se_at_frame(fighter, 5, 11);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_JUMP):
        pl_play_side_se_at_frame(fighter, 5, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_EDGE_START):
        pl_play_side_se_at_frame(fighter, 25, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_EDGE_KICK):
        pl_play_side_se_at_frame(fighter, 5, 7);
        break;
    case MOTION(MOT_BANK_POWER, 1):
        pl_play_side_se_at_frame(fighter, 13, SE_HIGH_JUMP);
        pl_play_side_se_at_frame(fighter, 39, 7);
        pl_play_side_se_at_frame(fighter, 64, 7);
        pl_play_side_se_at_frame(fighter, 92, 7);
        pl_play_side_se_at_frame(fighter, 116, SE_HIGH_JUMP);
        break;
    case MOTION(MOT_BANK_POWER, 3):
        pl_play_side_se_at_frame(fighter, 9, SE_HIGH_JUMP);
        pl_play_side_se_at_frame(fighter, 28, 7);
        pl_play_side_se_at_frame(fighter, 48, 7);
        pl_play_side_se_at_frame(fighter, 62, 7);
        pl_play_side_se_at_frame(fighter, 76, 7);
        pl_play_side_se_at_frame(fighter, 89, 7);
        pl_play_side_se_at_frame(fighter, 106, SE_HIGH_JUMP);
        break;
    case MOTION(MOT_BANK_POWER, 7):
        pl_play_side_se_at_frame(fighter, 12, SE_HIGH_JUMP);
        pl_play_side_se_at_frame(fighter, 75, 9);
        pl_play_side_se_at_frame(fighter, 76, 3);
        break;
    }
    switch ((fighter->motion_bank << 8) + fighter->motion_id) {
    case MOTION(MOT_BANK_SCENE, MOT_ENTRANCE_A):
        pl_play_voice_at_frame(fighter, 0, 0);
        pl_play_voice_at_frame(fighter, 48, 52);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_ENTRANCE_B):
        pl_play_voice_at_frame(fighter, 0, 29);
        pl_play_side_se_at_frame(fighter, 56, SE_HIGH_JUMP);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_RESULT_A):
        pl_play_voice_at_frame(fighter, 0, 19);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_RESULT_B):
        pl_play_voice_at_frame(fighter, 0, 20);
        pl_play_side_se_at_frame(fighter, 137, SE_GRAB);
        break;
    case MOTION(MOT_BANK_ATTACK, 97):
        pl_play_voice_at_frame(fighter, 0, 25);
        pl_play_voice_at_frame(fighter, 5, 49);
        break;
    case MOTION(MOT_BANK_ATTACK, 99):
    case MOTION(MOT_BANK_ATTACK, 101):
        pl_play_voice_at_frame(fighter, 0, 24);
        pl_play_voice_at_frame(fighter, 5, 51);
        break;
    case MOTION(MOT_BANK_ATTACK, 103):
        pl_play_voice_at_frame(fighter, 0, 28);
        break;
    case MOTION(MOT_BANK_ATTACK, 104):
        pl_play_voice_at_frame(fighter, 0, 28);
        break;
    case MOTION(MOT_BANK_ATTACK, 105):
        pl_play_voice_at_frame(fighter, 0, 26);
        pl_play_voice_at_frame(fighter, 0, 48);
        break;
    case MOTION(MOT_BANK_ATTACK, 112):
    case MOTION(MOT_BANK_ATTACK, 114):
        pl_play_voice_at_frame(fighter, 0, 27);
        pl_play_voice_at_frame(fighter, 8, 3);
        pl_play_voice_at_frame(fighter, 34, 3);
        pl_play_voice_at_frame(fighter, 53, 3);
        pl_play_voice_at_frame(fighter, 79, 4);
        pl_play_voice_at_frame(fighter, 123, 4);
        pl_play_voice_at_frame(fighter, 153, 5);
        pl_play_voice_at_frame(fighter, 205, 6);
        pl_play_voice_at_frame((Fighter *)((void *)fighter->opponent), 10, 10);
        pl_play_voice_at_frame((Fighter *)((void *)fighter->opponent), 36, 10);
        pl_play_voice_at_frame((Fighter *)((void *)fighter->opponent), 56, 11);
        pl_play_voice_at_frame((Fighter *)((void *)fighter->opponent), 81, 11);
        pl_play_voice_at_frame((Fighter *)((void *)fighter->opponent), 125, 11);
        pl_play_voice_at_frame((Fighter *)((void *)fighter->opponent), 155, 12);
        pl_play_voice_at_frame((Fighter *)((void *)fighter->opponent), 208, 12);
        break;
    case MOTION(MOT_BANK_ATTACK, 16):
        pl_play_voice_at_frame(fighter, 0, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, 24):
        pl_play_voice_at_frame(fighter, 0, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, 17):
        pl_play_voice_at_frame(fighter, 0, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, 25):
        pl_play_voice_at_frame(fighter, 0, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, 14):
        pl_play_voice_at_frame(fighter, 0, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, 21):
        pl_play_voice_at_frame(fighter, 0, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 1):
        pl_play_voice_at_frame(fighter, 0, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 29):
        pl_play_voice_at_frame(fighter, 0, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 0):
        pl_play_voice_at_frame(fighter, 0, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 26):
        pl_play_voice_at_frame(fighter, 0, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 22):
        pl_play_voice_at_frame(fighter, 0, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 27):
        pl_play_voice_at_frame(fighter, 0, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 18):
        pl_play_voice_at_frame(fighter, 0, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 28):
        pl_play_voice_at_frame(fighter, 0, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 20):
        pl_play_voice_at_frame(fighter, 0, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 3):
        pl_play_voice_at_frame(fighter, 0, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 10):
        pl_play_voice_at_frame(fighter, 0, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, 12):
        pl_play_voice_at_frame(fighter, 0, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_X):
        pl_play_voice_at_frame(fighter, 0, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_Y):
        pl_play_voice_at_frame(fighter, 0, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_DIVE):
        pl_play_voice_at_frame(fighter, 0, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_DIVE_NEXT):
        pl_play_voice_at_frame(fighter, 33, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_RUN):
        pl_play_voice_at_frame(fighter, 0, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_AIR):
        pl_play_voice_at_frame(fighter, 0, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_SPIN):
        pl_play_voice_at_frame(fighter, 5, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_JUMP):
        pl_play_voice_at_frame(fighter, 0, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_EDGE_START):
        pl_play_voice_at_frame(fighter, 25, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_EDGE_KICK):
        pl_play_voice_at_frame(fighter, 5, 3);
        break;
    case MOTION(MOT_BANK_POWER, 0):
        pl_play_voice_at_frame(fighter, 30, 7);
        pl_play_voice_at_frame(fighter, 80, 6);
        break;
    case MOTION(MOT_BANK_POWER, 1):
        pl_play_voice_at_frame(fighter, 13, 5);
        pl_play_voice_at_frame(fighter, 42, 3);
        pl_play_voice_at_frame(fighter, 70, 3);
        pl_play_voice_at_frame(fighter, 99, 3);
        pl_play_voice_at_frame(fighter, 127, 5);
        pl_play_voice_at_frame((Fighter *)((void *)fighter->opponent), 20, 10);
        pl_play_voice_at_frame((Fighter *)((void *)fighter->opponent), 42, 10);
        pl_play_voice_at_frame((Fighter *)((void *)fighter->opponent), 70, 11);
        break;
    case MOTION(MOT_BANK_POWER, 3):
        pl_play_voice_at_frame(fighter, 9, 3);
        pl_play_voice_at_frame(fighter, 28, 4);
        pl_play_voice_at_frame(fighter, 48, 5);
        pl_play_voice_at_frame(fighter, 62, 5);
        pl_play_voice_at_frame(fighter, 76, 5);
        pl_play_voice_at_frame(fighter, 89, 5);
        pl_play_voice_at_frame(fighter, 106, VOICE_GRAB);
        pl_play_voice_at_frame((Fighter *)((void *)fighter->opponent), 31, 10);
        pl_play_voice_at_frame((Fighter *)((void *)fighter->opponent), 50, 10);
        pl_play_voice_at_frame((Fighter *)((void *)fighter->opponent), 64, 11);
        pl_play_voice_at_frame((Fighter *)((void *)fighter->opponent), 91, 10);
        break;
    case MOTION(MOT_BANK_POWER, 7):
        pl_play_voice_at_frame(fighter, 25, 7);
        pl_play_voice_at_frame(fighter, 75, 3);
        pl_play_voice_at_frame((Fighter *)((void *)fighter->opponent), 74, 12);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_B):
        pl_play_voice_at_frame(fighter, 0, 5);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_C):
        pl_play_voice_at_frame(fighter, 0, 5);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_D):
        pl_play_voice_at_frame(fighter, 0, 5);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_CIRCLE):
        pl_play_voice_at_frame(fighter, 0, VOICE_EVADE_JUMP);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_THROW_COUNTER):
        pl_play_voice_at_frame(fighter, 1, 4);
        break;
    }
}
