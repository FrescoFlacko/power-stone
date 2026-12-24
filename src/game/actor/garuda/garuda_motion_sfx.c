/* @unit 0c07dd0c-0c07e774 */
/* Garuda: sounds that follow the motions. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


/* Plays the sound effects, then the voices, of the running motion. The key is bank * 256 + motion id, and each
   call names the frame at which its sound starts. In throw motions it also switches the hands and extra parts of both fighters. The sounds all fighters share come first. */
void pl_garuda_play_motion_sounds(Fighter *fighter)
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
    case MOTION(MOT_BANK_ATTACK, 24):
        pl_play_side_se_at_frame(fighter, 6, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, 18):
        pl_play_side_se_at_frame(fighter, 7, 8);
        break;
    case MOTION(MOT_BANK_ATTACK, 26):
        pl_play_side_se_at_frame(fighter, 8, 8);
        break;
    case MOTION(MOT_BANK_ATTACK, 20):
        pl_play_side_se_at_frame(fighter, 14, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 1):
        pl_play_side_se_at_frame(fighter, 16, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 21):
        pl_play_side_se_at_frame(fighter, 14, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 27):
        pl_play_side_se_at_frame(fighter, 13, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 19):
        pl_play_side_se_at_frame(fighter, 14, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 2):
        pl_play_side_se_at_frame(fighter, 16, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 28):
        pl_play_side_se_at_frame(fighter, 13, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 0):
        pl_play_side_se_at_frame(fighter, 14, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 29):
        pl_play_side_se_at_frame(fighter, 11, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_Y):
        pl_play_side_se_at_frame(fighter, 12, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 10):
        pl_play_side_se_at_frame(fighter, 3, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, 12):
        pl_play_side_se_at_frame(fighter, 9, 8);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_RUN_START):
        pl_play_side_se_at_frame(fighter, 16, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_JUMP):
        pl_play_side_se_at_frame(fighter, 9, 12);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_AIR):
        pl_play_side_se_at_frame(fighter, 0, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_EDGE_KICK):
        pl_play_side_se_at_frame(fighter, 0, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_EDGE_START):
        pl_play_side_se_at_frame(fighter, 25, 11);
        break;
    case MOTION(MOT_BANK_POWER, 0):
        pl_play_side_se_at_frame(fighter, 96, 12);
        break;
    case MOTION(MOT_BANK_ATTACK, 22):
        pl_play_side_se_at_frame(fighter, 3, 10);
        break;
    case MOTION(MOT_BANK_POWER, 1):
        pl_play_side_se_at_frame(fighter, 19, SE_JUMP);
        pl_play_side_se_at_frame(fighter, 50, 12);
        break;
    case MOTION(MOT_BANK_POWER, 2):
        pl_play_side_se_at_frame(fighter, 62, 12);
        break;
    case MOTION(MOT_BANK_POWER, 3):
        pl_play_side_se_at_frame(fighter, 43, 10);
        break;
    case MOTION(MOT_BANK_POWER, 4):
        pl_play_side_se_at_frame(fighter, 70, 10);
        break;
    case MOTION(MOT_BANK_POWER, 7):
        pl_play_side_se_at_frame(fighter, 25, 12);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_ENTRANCE_A):
        pl_play_side_se_at_frame(fighter, 23, SE_JUMP);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_ENTRANCE_B):
        pl_play_side_se_at_frame(fighter, 42, 9);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_CHAR_ACTION):
        pl_play_side_se_at_frame(fighter, 22, 8);
        break;
    }
    switch ((fighter->motion_bank << 8) + fighter->motion_id) {
    case MOTION(MOT_BANK_ATTACK, 16):
        pl_play_voice_at_frame(fighter, 5, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, 24):
        pl_play_voice_at_frame(fighter, 6, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, 18):
        pl_play_voice_at_frame(fighter, 7, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, 26):
        pl_play_voice_at_frame(fighter, 8, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, 20):
        pl_play_voice_at_frame(fighter, 14, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 1):
        pl_play_voice_at_frame(fighter, 16, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 21):
        pl_play_voice_at_frame(fighter, 14, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 27):
        pl_play_voice_at_frame(fighter, 13, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 19):
        pl_play_voice_at_frame(fighter, 14, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 2):
        pl_play_voice_at_frame(fighter, 16, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 28):
        pl_play_voice_at_frame(fighter, 13, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 0):
        pl_play_voice_at_frame(fighter, 14, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 29):
        pl_play_voice_at_frame(fighter, 11, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_Y):
        pl_play_voice_at_frame(fighter, 12, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 10):
        pl_play_voice_at_frame(fighter, 3, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, 12):
        pl_play_voice_at_frame(fighter, 9, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_RUN_START):
        pl_play_voice_at_frame(fighter, 16, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_JUMP):
        pl_play_voice_at_frame(fighter, 9, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_AIR):
        pl_play_voice_at_frame(fighter, 0, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_EDGE_KICK):
        pl_play_voice_at_frame(fighter, 0, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_EDGE_START):
        pl_play_voice_at_frame(fighter, 25, 5);
        break;
    case MOTION(MOT_BANK_POWER, 0):
        pl_play_voice_at_frame(fighter, 35, 7);
        break;
    case MOTION(MOT_BANK_POWER, 7):
        pl_play_voice_at_frame(fighter, 25, 4);
        break;
    case MOTION(MOT_BANK_POWER, 21):
        pl_play_voice_at_frame(fighter, 35, 26);
        break;
    case MOTION(MOT_BANK_ATTACK, 22):
        pl_play_voice_at_frame(fighter, 3, 5);
        break;
    case MOTION(MOT_BANK_POWER, 1):
        pl_play_voice_at_frame(fighter, 50, 4);
        break;
    case MOTION(MOT_BANK_POWER, 4):
        pl_play_voice_at_frame(fighter, 55, 5);
        break;
    case MOTION(MOT_BANK_POWER, 8):
        pl_play_voice_at_frame(fighter, 0, 7);
        break;
    case MOTION(MOT_BANK_POWER, 17):
        pl_play_voice_at_frame(fighter, 0, 7);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_A):
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_B):
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_C):
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_D):
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_CIRCLE):
        pl_play_voice_at_frame(fighter, 0, VOICE_EVADE_JUMP);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_THROW_COUNTER):
        pl_play_voice_at_frame(fighter, 10, 3);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_ENTRANCE_A):
        pl_play_voice_at_frame(fighter, 5, 0);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_ENTRANCE_B):
        pl_play_voice_at_frame(fighter, 5, 30);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_RESULT_A):
        pl_play_voice_at_frame(fighter, 0, 19);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_RESULT_B):
        pl_play_voice_at_frame(fighter, 0, 20);
        break;
    case MOTION(MOT_BANK_ATTACK, 98):
        pl_play_voice_at_frame(fighter, 1, 48);
        break;
    case MOTION(MOT_BANK_ATTACK, 101):
    case MOTION(MOT_BANK_ATTACK, 103):
    case MOTION(MOT_BANK_ATTACK, 107):
    case MOTION(MOT_BANK_ATTACK, 110):
        pl_play_voice_at_frame(fighter, 1, 51);
        break;
    }
    switch ((fighter->motion_bank << 8) + fighter->motion_id) {
    case MOTION(MOT_BANK_BASIC, MOT_RUN_STOP):
        pl_garuda_cue_at_frame(fighter, 0, 2, 1);
        pl_garuda_cue_at_frame(fighter, 12, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, 0):
        pl_garuda_cue_at_frame(fighter, 0, 2, 1);
        pl_garuda_cue_at_frame(fighter, 12, 0, 0);
        pl_garuda_cue_at_frame(fighter, 44, 1, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, 1):
        pl_garuda_cue_at_frame(fighter, 0, 2, 2);
        pl_garuda_cue_at_frame(fighter, 14, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, 2):
        pl_garuda_cue_at_frame(fighter, 0, 2, 1);
        pl_garuda_cue_at_frame(fighter, 11, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, 10):
        pl_garuda_cue_at_frame(fighter, 0, 0, 1);
        pl_garuda_cue_at_frame(fighter, 24, 0, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, 12):
        pl_garuda_cue_at_frame(fighter, 7, 2, 1);
        break;
    case MOTION(MOT_BANK_ATTACK, 18):
        pl_garuda_cue_at_frame(fighter, 0, 2, 1);
        pl_garuda_cue_at_frame(fighter, 6, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, 19):
        pl_garuda_cue_at_frame(fighter, 0, 2, 1);
        pl_garuda_cue_at_frame(fighter, 14, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, 20):
        pl_garuda_cue_at_frame(fighter, 0, 1, 1);
        pl_garuda_cue_at_frame(fighter, 25, 1, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, 21):
        pl_garuda_cue_at_frame(fighter, 0, 1, 1);
        pl_garuda_cue_at_frame(fighter, 49, 1, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, 22):
        pl_garuda_cue_at_frame(fighter, 0, 2, 1);
        pl_garuda_cue_at_frame(fighter, 31, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, 24):
        pl_garuda_cue_at_frame(fighter, 0, 2, 1);
        pl_garuda_cue_at_frame(fighter, 7, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, 26):
        pl_garuda_cue_at_frame(fighter, 0, 2, 1);
        pl_garuda_cue_at_frame(fighter, 8, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, 27):
        pl_garuda_cue_at_frame(fighter, 0, 2, 1);
        pl_garuda_cue_at_frame(fighter, 31, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, 28):
        pl_garuda_cue_at_frame(fighter, 0, 2, 1);
        pl_garuda_cue_at_frame(fighter, 13, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, 29):
        pl_garuda_cue_at_frame(fighter, 0, 2, 1);
        pl_garuda_cue_at_frame(fighter, 10, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_Y):
        pl_garuda_cue_at_frame(fighter, 0, 2, 2);
        pl_garuda_cue_at_frame(fighter, 14, 0, 0);
        pl_garuda_cue_at_frame(fighter, 14, 1, 1);
        pl_garuda_cue_at_frame(fighter, 41, 1, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_KICK_OBJECT):
        pl_garuda_cue_at_frame(fighter, 0, 2, 1);
        pl_garuda_cue_at_frame(fighter, 26, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_THROW_OBJECT):
        pl_garuda_cue_at_frame(fighter, 0, 2, 1);
        pl_garuda_cue_at_frame(fighter, 15, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_EDGE_KICK):
        pl_garuda_cue_at_frame(fighter, 0, 2, 1);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_X):
        pl_garuda_cue_at_frame(fighter, 0, 2, 1);
        pl_garuda_cue_at_frame(fighter, 33, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_KICK_OBJECT_AHEAD):
        pl_garuda_cue_at_frame(fighter, 0, 2, 1);
        pl_garuda_cue_at_frame(fighter, 9, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BREAK_FREE):
        pl_garuda_cue_at_frame(fighter, 0, 2, 1);
        pl_garuda_cue_at_frame(fighter, 17, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_THROW_ESCAPE):
        pl_garuda_cue_at_frame(fighter, 0, 2, 1);
        pl_garuda_cue_at_frame(fighter, 22, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_THROW_TRY):
        pl_garuda_cue_at_frame(fighter, 0, 2, 1);
        break;
    case MOTION(MOT_BANK_ATTACK, 85):
        pl_garuda_cue_at_frame(fighter, 0, 2, 1);
        break;
    case MOTION(MOT_BANK_ATTACK, 96):
        pl_garuda_cue_at_frame(fighter, 0, 1, 1);
        pl_garuda_cue_at_frame(fighter, 43, 1, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, 97):
        pl_garuda_cue_at_frame(fighter, 0, 1, 1);
        pl_garuda_cue_at_frame(fighter, 36, 1, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_JUMP):
        pl_garuda_cue_at_frame(fighter, 0, 1, 1);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_ENTRANCE_B):
        pl_garuda_cue_at_frame(fighter, 41, 1, 3);
        pl_garuda_cue_at_frame(fighter, 86, 1, 0);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_RESULT_A):
        pl_garuda_cue_at_frame(fighter, 0, 2, 2);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_RESULT_B):
        pl_garuda_cue_at_frame(fighter, 45, 1, 2);
        pl_garuda_cue_at_frame(fighter, 59, 1, 3);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_RESULT_A_NEXT):
        pl_garuda_cue_at_frame(fighter, 54, 2, 1);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_RESULT_B_NEXT):
        pl_garuda_cue_at_frame(fighter, 13, 0, 1);
        pl_garuda_cue_at_frame(fighter, 13, 1, 2);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_CHAR_ACTION):
        pl_garuda_cue_at_frame(fighter, 11, 2, 2);
        pl_garuda_cue_at_frame(fighter, 25, 2, 3);
        pl_garuda_cue_at_frame(fighter, 66, 2, 2);
        pl_garuda_cue_at_frame(fighter, 74, 2, 0);
        break;
    case MOTION(MOT_BANK_POWER, 0):
        pl_garuda_cue_at_frame(fighter, 0, 1, 1);
        pl_garuda_cue_at_frame(fighter, 108, 0, 1);
        break;
    case MOTION(MOT_BANK_POWER, 1):
        pl_garuda_cue_at_frame(fighter, 0, 2, 1);
        pl_garuda_cue_at_frame(fighter, 107, 2, 0);
        return;
    case MOTION(MOT_BANK_POWER, 3):
        pl_garuda_cue_at_frame(fighter, 0, 2, 1);
        pl_garuda_cue_at_frame(fighter, 50, 2, 0);
        break;
    case MOTION(MOT_BANK_POWER, 2):
    case MOTION(MOT_BANK_POWER, 4):
        pl_garuda_cue_at_frame(fighter, 0, 2, 1);
        pl_garuda_cue_at_frame(fighter, 86, 2, 0);
        break;
    }
}

/* Switches a hand or the extra part of the model at a motion frame. kind: 0 = left hand, 1 = the extra part, 2 = both, 3 = both of the opponent, 4 = right hand, 5 = right hand of the opponent (the last two only outside the power form). */
void pl_garuda_cue_at_frame(Fighter *fighter, unsigned char frame, signed char kind,
                            signed char value)
{
    if (fighter->motion_frame == frame) {
        switch (kind) {
        case 0:
            fighter->effect_flag_b = value;
            break;
        case 1:
            fighter->effect_flag_c = value;
            break;
        case 2:
            fighter->effect_flag_b = value;
            fighter->effect_flag_c = value;
            break;
        case 3:
            fighter->opponent->effect_flag_b = value;
            fighter->opponent->effect_flag_c = value;
            break;
        case 4:
            if (fighter->power_form == 0) {
                fighter->effect_flag_a = value;
            }
            break;
        case 5:
            if (!fighter->opponent->power_form) {
                fighter->opponent->effect_flag_a = value;
            }
            break;
        }
    }
}
