/* @unit 0c083ce0-0c084168 */
/* Rouge: sounds that follow the motions. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


/* Plays the sound effects, then the voices, of the running motion. The key is bank * 256 + motion id, and each
   call names the frame at which its sound starts. The sounds all fighters share come first. */
void pl_rouge_play_motion_sounds(Fighter *fighter)
{
    if (fighter->sfx_off == 1)
        return;
    pl_play_common_motion_sounds(fighter);
    pl_play_common_motion_voices(fighter);
    switch ((fighter->motion_bank << 8) + fighter->motion_id) {
    case MOTION(MOT_BANK_SCENE, MOT_ENTRANCE_B):
        pl_play_side_se_at_frame(fighter, 73, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, 0):
        pl_play_side_se_at_frame(fighter, 11, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 1):
        pl_play_side_se_at_frame(fighter, 11, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 2):
        pl_play_side_se_at_frame(fighter, 11, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 3):
        pl_play_side_se_at_frame(fighter, 9, 8);
        break;
    case MOTION(MOT_BANK_ATTACK, 5):
        pl_play_side_se_at_frame(fighter, 11, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 10):
        pl_play_side_se_at_frame(fighter, 8, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, 12):
        pl_play_side_se_at_frame(fighter, 8, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, 14):
        pl_play_side_se_at_frame(fighter, 25, 11);
        break;
    case MOTION(MOT_BANK_ATTACK, 16):
        pl_play_side_se_at_frame(fighter, 8, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, 17):
        pl_play_side_se_at_frame(fighter, 9, 8);
        break;
    case MOTION(MOT_BANK_ATTACK, 18):
        pl_play_side_se_at_frame(fighter, 9, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 19):
        pl_play_side_se_at_frame(fighter, 10, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 24):
        pl_play_side_se_at_frame(fighter, 8, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, 25):
        pl_play_side_se_at_frame(fighter, 9, 8);
        break;
    case MOTION(MOT_BANK_ATTACK, 26):
        pl_play_side_se_at_frame(fighter, 10, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 27):
        pl_play_side_se_at_frame(fighter, 0, 9);
        pl_play_side_se_at_frame(fighter, 26, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 28):
        pl_play_side_se_at_frame(fighter, 10, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_DIVE_START):
        pl_play_side_se_at_frame(fighter, 0, SE_HIGH_JUMP);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_DIVE):
        pl_play_side_se_at_frame(fighter, 0, 10);
        pl_play_voice_at_frame(fighter, 0, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_DIVE_NEXT):
        pl_play_side_se_at_frame(fighter, 16, SE_HIGH_JUMP);
        pl_play_side_se_at_frame(fighter, 36, 10);
        pl_play_voice_at_frame(fighter, 36, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_Y):
        pl_play_side_se_at_frame(fighter, 0, 9);
        pl_play_voice_at_frame(fighter, 0, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_X):
        pl_play_side_se_at_frame(fighter, 0, 9);
        pl_play_voice_at_frame(fighter, 0, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_EDGE_KICK):
        pl_play_side_se_at_frame(fighter, 0, 7);
        pl_play_voice_at_frame(fighter, 0, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_START):
        pl_play_side_se_at_frame(fighter, 5, 11);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_SPIN):
        pl_play_side_se_at_frame(fighter, 0, 10);
        pl_play_voice_at_frame(fighter, 0, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_JUMP):
        pl_play_side_se_at_frame(fighter, 0, 10);
        pl_play_voice_at_frame(fighter, 0, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_JUMP_END):
        pl_play_side_se_at_frame(fighter, 0, 7);
        pl_play_voice_at_frame(fighter, 0, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_RUN):
        pl_play_side_se_at_frame(fighter, 0, 9);
        pl_play_voice_at_frame(fighter, 0, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_AIR):
        pl_play_side_se_at_frame(fighter, 0, 9);
        pl_play_voice_at_frame(fighter, 0, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_EDGE_START):
        pl_play_side_se_at_frame(fighter, 0, 12);
        pl_play_voice_at_frame(fighter, 0, 4);
        break;
    }
    switch ((fighter->motion_bank << 8) + fighter->motion_id) {
    case MOTION(MOT_BANK_ATTACK, 2):
        pl_play_voice_at_frame(fighter, 11, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 3):
        pl_play_voice_at_frame(fighter, 9, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, 0):
    case MOTION(MOT_BANK_ATTACK, 1):
    case MOTION(MOT_BANK_ATTACK, 5):
        pl_play_voice_at_frame(fighter, 11, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 10):
        pl_play_voice_at_frame(fighter, 8, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, 12):
        pl_play_voice_at_frame(fighter, 8, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, 14):
        pl_play_voice_at_frame(fighter, 11, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 16):
        pl_play_voice_at_frame(fighter, 8, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, 17):
        pl_play_voice_at_frame(fighter, 9, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, 18):
        pl_play_voice_at_frame(fighter, 9, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 19):
        pl_play_voice_at_frame(fighter, 10, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 24):
        pl_play_voice_at_frame(fighter, 8, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, 25):
        pl_play_voice_at_frame(fighter, 9, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, 26):
        pl_play_voice_at_frame(fighter, 10, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 27):
        pl_play_voice_at_frame(fighter, 11, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 28):
        pl_play_voice_at_frame(fighter, 10, 5);
        break;
    case MOTION(MOT_BANK_POWER, 1):
        pl_play_voice_at_frame(fighter, 0, 7);
        pl_play_voice_at_frame(fighter, 44, 50);
        break;
    case MOTION(MOT_BANK_POWER, 2):
        pl_play_side_se_at_frame(fighter, 51, 12);
        pl_play_voice_at_frame(fighter, 51, 7);
        break;
    case MOTION(MOT_BANK_POWER, 7):
        pl_play_side_se_at_frame(fighter, 21, SE_HIGH_JUMP);
        pl_play_side_se_at_frame(fighter, 74, 9);
        pl_play_voice_at_frame(fighter, 21, 7);
        pl_play_voice_at_frame(fighter, 74, 5);
        pl_play_side_se_at_frame(fighter, 74, 3);
        pl_play_voice_at_frame(fighter->opponent, 74, 12);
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
        pl_play_voice_at_frame(fighter, 1, VOICE_EVADE_JUMP);
        break;
    }
}
