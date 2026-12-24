/* @unit 0c087604-0c087c34 */
/* Kraken: sounds that follow the motions. */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


/* Plays the sound effects, then the voices, of the running motion. The key is bank * 256 + motion id, and each
   call names the frame at which its sound starts. The sounds all fighters share come first. */
void pl_kraken_play_motion_sounds(Fighter *fighter)
{
    if (fighter->sfx_off == 1) {
        return;
    }
    pl_play_common_motion_sounds(fighter);
    pl_play_common_motion_voices(fighter);
    switch ((fighter->motion_bank << 8) + fighter->motion_id) {
    case MOTION(MOT_BANK_ATTACK, 16):
        pl_play_side_se_at_frame(fighter, 5, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, 19):
        pl_play_side_se_at_frame(fighter, 12, 8);
        break;
    case MOTION(MOT_BANK_ATTACK, 20):
        pl_play_side_se_at_frame(fighter, 16, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 17):
        pl_play_side_se_at_frame(fighter, 8, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 18):
        pl_play_side_se_at_frame(fighter, 19, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 15):
        pl_play_side_se_at_frame(fighter, 14, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 24):
        pl_play_side_se_at_frame(fighter, 8, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, 25):
        pl_play_side_se_at_frame(fighter, 0, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 1):
        pl_play_side_se_at_frame(fighter, 15, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 26):
        pl_play_side_se_at_frame(fighter, 19, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 28):
        pl_play_side_se_at_frame(fighter, 13, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 21):
        pl_play_side_se_at_frame(fighter, 5, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 31):
        pl_play_side_se_at_frame(fighter, 0, 8);
        break;
    case MOTION(MOT_BANK_ATTACK, 30):
        pl_play_side_se_at_frame(fighter, 5, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 27):
        pl_play_side_se_at_frame(fighter, 0, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 29):
        pl_play_side_se_at_frame(fighter, 16, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 23):
        pl_play_side_se_at_frame(fighter, 12, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 13):
        pl_play_side_se_at_frame(fighter, 5, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 2):
        pl_play_side_se_at_frame(fighter, 6, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 10):
        pl_play_side_se_at_frame(fighter, 5, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, 12):
        pl_play_side_se_at_frame(fighter, 5, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_X):
        pl_play_side_se_at_frame(fighter, 3, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_Y):
        pl_play_side_se_at_frame(fighter, 13, SE_BURST_GUN_A);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_RUN):
        pl_play_side_se_at_frame(fighter, 0, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_AIR):
        pl_play_side_se_at_frame(fighter, 0, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_START):
        pl_play_side_se_at_frame(fighter, 21, 11);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_SPIN):
        pl_play_side_se_at_frame(fighter, 0, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_JUMP):
        pl_play_side_se_at_frame(fighter, 0, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_DIVE_START):
        pl_play_side_se_at_frame(fighter, 5, SE_HIGH_JUMP);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_DIVE):
        pl_play_side_se_at_frame(fighter, 4, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_DIVE_NEXT):
        pl_play_side_se_at_frame(fighter, 7, 8);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_DIVE_END):
        pl_play_side_se_at_frame(fighter, 5, SE_HIGH_JUMP);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_EDGE_KICK):
        pl_play_side_se_at_frame(fighter, 5, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_EDGE_START):
        pl_play_side_se_at_frame(fighter, 25, 11);
        break;
    case MOTION(MOT_BANK_POWER, 0):
        pl_play_side_se_at_frame(fighter, 106, 9);
        break;
    case MOTION(MOT_BANK_POWER, 7):
        pl_play_side_se_at_frame(fighter, 32, 11);
        break;
    case MOTION(MOT_BANK_POWER, 2):
        pl_play_side_se_at_frame(fighter, 19, 11);
        break;
    }
    switch ((fighter->motion_bank << 8) + fighter->motion_id) {
    case MOTION(MOT_BANK_ATTACK, 16):
    case MOTION(MOT_BANK_ATTACK, 24):
        pl_play_voice_at_frame(fighter, 0, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, 19):
        pl_play_voice_at_frame(fighter, 0, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, 31):
        pl_play_voice_at_frame(fighter, 0, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, 18):
        pl_play_voice_at_frame(fighter, 0, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 28):
        pl_play_voice_at_frame(fighter, 0, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 13):
        pl_play_voice_at_frame(fighter, 0, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 30):
        pl_play_voice_at_frame(fighter, 0, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 10):
        pl_play_voice_at_frame(fighter, 5, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, 12):
        pl_play_voice_at_frame(fighter, 5, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_X):
        pl_play_voice_at_frame(fighter, 3, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_Y):
        pl_play_voice_at_frame(fighter, 13, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_RUN):
        pl_play_voice_at_frame(fighter, 0, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_AIR):
        pl_play_voice_at_frame(fighter, 0, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_SPIN):
        pl_play_voice_at_frame(fighter, 0, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_JUMP):
        pl_play_voice_at_frame(fighter, 0, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_DIVE):
        pl_play_voice_at_frame(fighter, 4, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_EDGE_KICK):
        pl_play_voice_at_frame(fighter, 5, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_EDGE_START):
        pl_play_voice_at_frame(fighter, 25, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 21):
        pl_play_voice_at_frame(fighter, 0, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 25):
        pl_play_voice_at_frame(fighter, 0, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 2):
        pl_play_voice_at_frame(fighter, 0, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 27):
        pl_play_voice_at_frame(fighter, 0, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 23):
        pl_play_voice_at_frame(fighter, 0, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 29):
        pl_play_voice_at_frame(fighter, 16, 6);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_ENTRANCE_A):
        pl_play_voice_at_frame(fighter, 0, 0);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_ENTRANCE_B):
        pl_play_voice_at_frame(fighter, 0, 29);
        break;
    case MOTION(MOT_BANK_POWER, 1):
        pl_play_voice_at_frame(fighter, 0, 7);
        break;
    case MOTION(MOT_BANK_POWER, 7):
        pl_play_voice_at_frame(fighter, 32, 5);
        break;
    case MOTION(MOT_BANK_POWER, 2):
        pl_play_voice_at_frame(fighter, 0, 3);
        pl_play_voice_at_frame(fighter, 19, 5);
        break;
    case MOTION(MOT_BANK_POWER, 0):
        pl_play_voice_at_frame(fighter, 41, 3);
        pl_play_voice_at_frame(fighter, 57, 4);
        pl_play_voice_at_frame(fighter, 70, 3);
        pl_play_voice_at_frame(fighter, 106, 5);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_A):
        pl_play_voice_at_frame(fighter, 0, VOICE_EVADE_JUMP);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_B):
        pl_play_voice_at_frame(fighter, 0, VOICE_EVADE_JUMP);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_C):
        pl_play_voice_at_frame(fighter, 0, VOICE_EVADE_JUMP);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_D):
        pl_play_voice_at_frame(fighter, 0, VOICE_EVADE_JUMP);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_CIRCLE):
        pl_play_voice_at_frame(fighter, 0, VOICE_EVADE_JUMP);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_THROW_COUNTER):
        pl_play_voice_at_frame(fighter, 0, VOICE_EVADE_JUMP);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_RESULT_A):
        pl_play_voice_at_frame(fighter, 0, 19);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_RESULT_B):
        pl_play_voice_at_frame(fighter, 0, 20);
        break;
    case MOTION(MOT_BANK_ATTACK, 96):
        pl_play_voice_at_frame(fighter, 13, 25);
        break;
    case MOTION(MOT_BANK_ATTACK, 99):
        pl_play_voice_at_frame(fighter, 13, 25);
        break;
    case MOTION(MOT_BANK_ATTACK, 100):
        pl_play_voice_at_frame(fighter, 21, 24);
        break;
    case MOTION(MOT_BANK_ATTACK, 101):
        pl_play_voice_at_frame(fighter, 21, 24);
        break;
    case MOTION(MOT_BANK_ATTACK, 104):
        pl_play_voice_at_frame(fighter, 0, 26);
        break;
    case MOTION(MOT_BANK_ATTACK, 112):
        pl_play_voice_at_frame(fighter, 0, 26);
        break;
    case MOTION(MOT_BANK_ATTACK, 107):
        pl_play_voice_at_frame(fighter, 10, 27);
        break;
    case MOTION(MOT_BANK_POWER, 4):
        pl_play_voice_at_frame(fighter, 20, 28);
        break;
    }
}
