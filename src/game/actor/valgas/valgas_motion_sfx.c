/* @unit 0c08a140-0c08a6c0 */
/* Valgas: sounds that follow the motions. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


/* Plays the sound effects, then the voices, of the running motion. The key is bank * 256 + motion id, and each
   call names the frame at which its sound starts. The sounds all fighters share come first. */
void pl_valgas_play_motion_sounds(Fighter *fighter)
{
    if (fighter->sfx_off == 1) {
        return;
    }
    pl_play_common_motion_sounds(fighter);
    pl_play_common_motion_voices(fighter);
    switch ((fighter->motion_bank << 8) + (unsigned char)((signed char)fighter->motion_id)) {
    case MOTION(MOT_BANK_ATTACK, 18):
        pl_play_side_se_at_frame(fighter, 5, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, 16):
        pl_play_side_se_at_frame(fighter, 10, 8);
        break;
    case MOTION(MOT_BANK_ATTACK, 17):
        pl_play_side_se_at_frame(fighter, 10, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 19):
        pl_play_side_se_at_frame(fighter, 13, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 0):
        pl_play_side_se_at_frame(fighter, 10, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 20):
        pl_play_side_se_at_frame(fighter, 9, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 5):
        pl_play_side_se_at_frame(fighter, 5, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, 24):
        pl_play_side_se_at_frame(fighter, 5, 8);
        break;
    case MOTION(MOT_BANK_ATTACK, 3):
        pl_play_side_se_at_frame(fighter, 8, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 29):
        pl_play_side_se_at_frame(fighter, 8, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 25):
        pl_play_side_se_at_frame(fighter, 6, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 10):
        pl_play_side_se_at_frame(fighter, 4, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, 12):
        pl_play_side_se_at_frame(fighter, 4, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_EDGE_KICK):
        pl_play_side_se_at_frame(fighter, 0, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_X):
        pl_play_side_se_at_frame(fighter, 10, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_Y):
        pl_play_side_se_at_frame(fighter, 10, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 98):
        pl_play_side_se_at_frame(fighter, 19, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 99):
        pl_play_side_se_at_frame(fighter, 8, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 100):
        pl_play_side_se_at_frame(fighter, 11, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_JUMP):
        pl_play_side_se_at_frame(fighter, 0, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_RUN):
        pl_play_side_se_at_frame(fighter, 0, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_AIR):
        pl_play_side_se_at_frame(fighter, 0, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_EDGE_START):
        pl_play_side_se_at_frame(fighter, 24, 11);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_RESULT_A):
        pl_play_side_se_at_frame(fighter, 28, SE_OBJECT_KICK);
        pl_play_side_se_at_frame(fighter, 58, SE_OBJECT_KICK);
        pl_play_side_se_at_frame(fighter, 98, SE_OBJECT_KICK);
        break;
    case MOTION(MOT_BANK_POWER, 0):
        pl_play_side_se_at_frame(fighter, 47, 11);
        pl_play_side_se_at_frame(fighter, 98, 11);
        break;
    case MOTION(MOT_BANK_POWER, 2):
        pl_play_side_se_at_frame(fighter, 47, 11);
        break;
    case MOTION(MOT_BANK_POWER, 7):
        pl_play_side_se_at_frame(fighter, 31, 11);
        break;
    }
    switch ((fighter->motion_bank << 8) + (unsigned char)((signed char)fighter->motion_id)) {
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_B):
        pl_play_voice_at_frame(fighter, 4, VOICE_EVADE_JUMP);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_C):
        pl_play_voice_at_frame(fighter, 4, VOICE_EVADE_JUMP);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_D):
        pl_play_voice_at_frame(fighter, 4, VOICE_EVADE_JUMP);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_CIRCLE):
        pl_play_voice_at_frame(fighter, 4, VOICE_EVADE_JUMP);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_THROW_COUNTER):
        pl_play_voice_at_frame(fighter, 4, VOICE_EVADE_JUMP);
        break;
    case MOTION(MOT_BANK_ATTACK, 18):
        pl_play_voice_at_frame(fighter, 4, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, 16):
        pl_play_voice_at_frame(fighter, 10, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, 17):
        pl_play_voice_at_frame(fighter, 10, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 19):
        pl_play_voice_at_frame(fighter, 13, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 0):
        pl_play_voice_at_frame(fighter, 10, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 20):
        pl_play_voice_at_frame(fighter, 9, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 5):
        pl_play_voice_at_frame(fighter, 5, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, 24):
        pl_play_voice_at_frame(fighter, 5, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, 3):
        pl_play_voice_at_frame(fighter, 8, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 29):
        pl_play_voice_at_frame(fighter, 8, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 25):
        pl_play_voice_at_frame(fighter, 6, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 10):
        pl_play_voice_at_frame(fighter, 4, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, 12):
        pl_play_voice_at_frame(fighter, 4, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_EDGE_KICK):
        pl_play_voice_at_frame(fighter, 0, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_X):
        pl_play_voice_at_frame(fighter, 10, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_Y):
        pl_play_voice_at_frame(fighter, 10, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 96):
        pl_play_voice_at_frame(fighter, 18, 24);
        break;
    case MOTION(MOT_BANK_ATTACK, 97):
        pl_play_voice_at_frame(fighter, 16, 24);
        break;
    case MOTION(MOT_BANK_ATTACK, 98):
        pl_play_voice_at_frame(fighter, 8, 25);
        break;
    case MOTION(MOT_BANK_ATTACK, 99):
        pl_play_voice_at_frame(fighter, 1, 26);
        break;
    case MOTION(MOT_BANK_ATTACK, 100):
        pl_play_voice_at_frame(fighter, 10, 27);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_JUMP):
        pl_play_voice_at_frame(fighter, 0, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_EDGE_START):
        pl_play_voice_at_frame(fighter, 24, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 101):
        pl_play_voice_at_frame(fighter, 24, 27);
        break;
    case MOTION(MOT_BANK_ATTACK, 102):
        pl_play_voice_at_frame(fighter, 39, 29);
        break;
    case MOTION(MOT_BANK_ATTACK, 104):
        pl_play_voice_at_frame(fighter, 21, 29);
        break;
    case MOTION(MOT_BANK_ATTACK, 106):
        pl_play_voice_at_frame(fighter, 18, 28);
        break;
    case MOTION(MOT_BANK_ATTACK, 107):
        pl_play_voice_at_frame(fighter, 16, 28);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_RUN):
        pl_play_voice_at_frame(fighter, 0, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_AIR):
        pl_play_voice_at_frame(fighter, 0, 5);
        break;
    case MOTION(MOT_BANK_COMMON, MOT_POLE_PULL):
        pl_play_voice_at_frame(fighter, 6, 5);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_ENTRANCE_A):
        pl_play_voice_at_frame(fighter, 13, 0);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_ENTRANCE_B):
        pl_play_voice_at_frame(fighter, 10, 30);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_RESULT_A):
        pl_play_voice_at_frame(fighter, 0, 19);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_RESULT_B):
        pl_play_voice_at_frame(fighter, 0, 20);
        break;
    case MOTION(MOT_BANK_POWER, 0):
        pl_play_voice_at_frame(fighter, 2, 7);
        pl_play_voice_at_frame(fighter, 55, 3);
        pl_play_voice_at_frame(fighter, 103, 5);
        break;
    case MOTION(MOT_BANK_POWER, 2):
        pl_play_voice_at_frame(fighter, 2, 7);
        pl_play_voice_at_frame(fighter, 61, 5);
        break;
    case MOTION(MOT_BANK_POWER, 7):
        pl_play_voice_at_frame(fighter, 31, 5);
        break;
    case 0x600:
        pl_play_voice_at_frame(fighter, 20, 25);
        break;
    case 0x601:
        pl_play_voice_at_frame(fighter, 7, 26);
        break;
    case 0x602:
        pl_play_voice_at_frame(fighter, 10, 27);
        break;
    }
}
