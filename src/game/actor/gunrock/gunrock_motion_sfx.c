/* @unit 0c07a1e4-0c07ac0c */
/* Gunrock: sounds that follow the motions. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


/* Plays the sound effects, then the voices, of the running motion. The key is bank * 256 + motion id, and each
   call names the frame at which its sound starts. In throw motions it also switches the hands and extra parts of both fighters. The sounds all fighters share come first. */
void pl_gunrock_play_motion_sounds(Fighter *fighter)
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
        pl_play_side_se_at_frame(fighter, 12, 8);
        break;
    case MOTION(MOT_BANK_ATTACK, 1):
        pl_play_side_se_at_frame(fighter, 15, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 26):
        pl_play_side_se_at_frame(fighter, 19, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 28):
        pl_play_side_se_at_frame(fighter, 13, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 14):
        pl_play_side_se_at_frame(fighter, 1, 7);
        pl_play_side_se_at_frame(fighter, 12, 7);
        pl_play_side_se_at_frame(fighter, 23, 7);
        pl_play_side_se_at_frame(fighter, 30, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, 10):
        pl_play_side_se_at_frame(fighter, 3, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, 12):
        pl_play_side_se_at_frame(fighter, 6, 8);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_X):
        pl_play_side_se_at_frame(fighter, 14, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_Y):
        pl_play_side_se_at_frame(fighter, 14, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_RUN):
        pl_play_side_se_at_frame(fighter, 4, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_AIR):
        pl_play_side_se_at_frame(fighter, 0, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_JUMP):
        pl_play_side_se_at_frame(fighter, 4, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_EDGE_KICK):
        pl_play_side_se_at_frame(fighter, 2, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_EDGE_START):
        pl_play_side_se_at_frame(fighter, 13, 9);
        break;
    case MOTION(MOT_BANK_POWER, 3):
        pl_play_side_se_at_frame(fighter, 10, 12);
        pl_play_side_se_at_frame(fighter, 80, SE_THROW);
        break;
    case MOTION(MOT_BANK_POWER, 2):
        pl_play_side_se_at_frame(fighter, 65, 10);
        break;
    case MOTION(MOT_BANK_POWER, 7):
        pl_play_side_se_at_frame(fighter, 10, 12);
        break;
    case MOTION(MOT_BANK_POWER, 55):
        pl_play_side_se_at_frame(fighter, 58, 12);
        break;
    }
    switch ((fighter->motion_bank << 8) + fighter->motion_id) {
    case MOTION(MOT_BANK_ATTACK, 16):
        pl_play_voice_at_frame(fighter, 5, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, 24):
        pl_play_voice_at_frame(fighter, 8, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, 19):
        pl_play_voice_at_frame(fighter, 12, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, 25):
        pl_play_voice_at_frame(fighter, 12, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, 1):
        pl_play_voice_at_frame(fighter, 15, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 17):
        pl_play_voice_at_frame(fighter, 8, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 20):
        pl_play_voice_at_frame(fighter, 16, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 15):
        pl_play_voice_at_frame(fighter, 14, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 28):
        pl_play_voice_at_frame(fighter, 13, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 26):
        pl_play_voice_at_frame(fighter, 19, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 18):
        pl_play_voice_at_frame(fighter, 19, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 14):
        pl_play_voice_at_frame(fighter, 27, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, 10):
        pl_play_voice_at_frame(fighter, 3, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, 12):
        pl_play_voice_at_frame(fighter, 6, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_X):
        pl_play_voice_at_frame(fighter, 14, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_Y):
        pl_play_voice_at_frame(fighter, 14, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_RUN):
        pl_play_voice_at_frame(fighter, 4, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_AIR):
        pl_play_voice_at_frame(fighter, 0, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_JUMP):
        pl_play_voice_at_frame(fighter, 4, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_EDGE_KICK):
        pl_play_voice_at_frame(fighter, 2, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_EDGE_START):
        pl_play_voice_at_frame(fighter, 13, 5);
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
    case MOTION(MOT_BANK_POWER, 3):
        pl_play_voice_at_frame(fighter, 0, 7);
        break;
    case MOTION(MOT_BANK_POWER, 5):
        pl_play_voice_at_frame(fighter, 5, 7);
        pl_play_voice_at_frame(fighter, 50, 4);
        break;
    case MOTION(MOT_BANK_POWER, 7):
        pl_play_voice_at_frame(fighter, 26, 7);
        break;
    case MOTION(MOT_BANK_POWER, 2):
        pl_play_voice_at_frame(fighter, 0, 3);
        pl_play_voice_at_frame(fighter, 60, 7);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_ENTRANCE_A):
        pl_play_voice_at_frame(fighter, 0, 0);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_ENTRANCE_B):
        pl_play_voice_at_frame(fighter, 0, 29);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_RESULT_A):
        pl_play_voice_at_frame(fighter, 0, 19);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_RESULT_B):
        pl_play_voice_at_frame(fighter, 0, 20);
        break;
    }
    switch ((fighter->motion_bank << 8) + fighter->motion_id) {
    case MOTION(MOT_BANK_BASIC, MOT_FALL):
    case MOTION(MOT_BANK_BASIC, MOT_FALL_AFTER_MOVE):
    case MOTION(MOT_BANK_BASIC, MOT_JUMP_UP):
    case MOTION(MOT_BANK_BASIC, MOT_JUMP_AHEAD):
    case MOTION(MOT_BANK_BASIC, MOT_JUMP_BACK):
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_CIRCLE):
    case MOTION(MOT_BANK_BASIC, MOT_THROW_COUNTER):
    case MOTION(MOT_BANK_ATTACK, MOT_BREAK_FREE):
    case MOTION(MOT_BANK_ATTACK, MOT_THROW_ESCAPE):
    case MOTION(MOT_BANK_ATTACK, MOT_THROW_TRY):
    case MOTION(MOT_BANK_ATTACK, 85):
        pl_set_effect_at_frame(fighter, 0, 2, 2);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_THROW_COUNTERED):
        pl_set_effect_at_frame(fighter, 0, 2, 2);
        pl_set_effect_at_frame(fighter, 40, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, 10):
        pl_set_effect_at_frame(fighter, 0, 2, 1);
        pl_set_effect_at_frame(fighter, 6, 2, 0);
        pl_set_effect_at_frame(fighter, 25, 2, 1);
        break;
    case MOTION(MOT_BANK_ATTACK, 12):
        pl_set_effect_at_frame(fighter, 0, 2, 2);
        break;
    case MOTION(MOT_BANK_ATTACK, 14):
        pl_set_effect_at_frame(fighter, 0, 1, 2);
        break;
    case MOTION(MOT_BANK_ATTACK, 15):
        pl_set_effect_at_frame(fighter, 14, 0, 1);
        pl_set_effect_at_frame(fighter, 26, 0, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, 18):
        pl_set_effect_at_frame(fighter, 0, 0, 2);
        pl_set_effect_at_frame(fighter, 0, 1, 1);
        pl_set_effect_at_frame(fighter, 18, 0, 0);
        pl_set_effect_at_frame(fighter, 18, 1, 2);
        pl_set_effect_at_frame(fighter, 40, 1, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, 19):
        pl_set_effect_at_frame(fighter, 0, 2, 2);
        pl_set_effect_at_frame(fighter, 33, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, 20):
        pl_set_effect_at_frame(fighter, 0, 2, 2);
        pl_set_effect_at_frame(fighter, 21, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, 24):
        pl_set_effect_at_frame(fighter, 0, 2, 2);
        pl_set_effect_at_frame(fighter, 29, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, 26):
        pl_set_effect_at_frame(fighter, 0, 2, 1);
        pl_set_effect_at_frame(fighter, 48, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_DIVE):
        pl_set_effect_at_frame(fighter, 0, 2, 1);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_DIVE_NEXT):
        pl_set_effect_at_frame(fighter, 0, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_DIVE_END):
        pl_set_effect_at_frame(fighter, 0, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_Y):
        pl_set_effect_at_frame(fighter, 0, 2, 1);
        pl_set_effect_at_frame(fighter, 44, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_KICK_OBJECT):
        pl_set_effect_at_frame(fighter, 0, 2, 2);
        pl_set_effect_at_frame(fighter, 30, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_THROW_OBJECT):
        pl_set_effect_at_frame(fighter, 0, 2, 2);
        pl_set_effect_at_frame(fighter, 31, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_KICK_OBJECT_AHEAD):
        pl_set_effect_at_frame(fighter, 0, 2, 3);
        pl_set_effect_at_frame(fighter, 19, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, 96):
        pl_set_effect_at_frame(fighter, 53, 2, 1);
        break;
    case MOTION(MOT_BANK_ATTACK, 97):
        pl_set_effect_at_frame(fighter, 0, 2, 1);
        pl_set_effect_at_frame(fighter, 11, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, 99):
        pl_set_effect_at_frame(fighter, 0, 2, 1);
        break;
    case MOTION(MOT_BANK_ATTACK, 100):
        pl_set_effect_at_frame(fighter, 0, 2, 1);
        break;
    case MOTION(MOT_BANK_ATTACK, 101):
        pl_set_effect_at_frame(fighter, 0, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, 102):
        pl_set_effect_at_frame(fighter, 4, 1, 2);
        pl_set_effect_at_frame(fighter, 12, 1, 0);
        pl_set_effect_at_frame(fighter, 16, 0, 2);
        pl_set_effect_at_frame(fighter, 23, 0, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, 104):
        pl_set_effect_at_frame(fighter, 0, 2, 1);
        break;
    case MOTION(MOT_BANK_ATTACK, 105):
        pl_set_effect_at_frame(fighter, 0, 2, 1);
        pl_set_effect_at_frame(fighter, 76, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_JUMP_START):
        pl_set_effect_at_frame(fighter, 0, 2, 2);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_JUMP):
        pl_set_effect_at_frame(fighter, 0, 2, 1);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_JUMP_END):
        pl_set_effect_at_frame(fighter, 0, 2, 1);
        pl_set_effect_at_frame(fighter, 24, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_KICK_OBJECT_BEHIND):
        pl_set_effect_at_frame(fighter, 0, 2, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_KICK_OBJECT_BEHIND_END):
        pl_set_effect_at_frame(fighter, 0, 2, 3);
        pl_set_effect_at_frame(fighter, 17, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_RUN):
        pl_set_effect_at_frame(fighter, 0, 2, 1);
        pl_set_effect_at_frame(fighter, 71, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_AIR):
        pl_set_effect_at_frame(fighter, 0, 2, 1);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_AIR_END):
        pl_set_effect_at_frame(fighter, 0, 2, 1);
        pl_set_effect_at_frame(fighter, 24, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_EDGE_START):
        pl_set_effect_at_frame(fighter, 0, 2, 1);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_ENTRANCE_A):
        pl_set_effect_at_frame(fighter, 59, 2, 1);
        pl_set_effect_at_frame(fighter, 117, 2, 0);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_ENTRANCE_B):
        pl_set_effect_at_frame(fighter, 48, 1, 1);
        pl_set_effect_at_frame(fighter, 116, 1, 0);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_RESULT_A):
        pl_set_effect_at_frame(fighter, 51, 2, 1);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_RESULT_B):
        pl_set_effect_at_frame(fighter, 133, 2, 1);
        pl_set_effect_at_frame(fighter, 206, 2, 0);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_POWER_ON):
        pl_set_effect_at_frame(fighter, 0, 2, 1);
        pl_set_effect_at_frame(fighter, 75, 2, 0);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_POWER_OFF):
        pl_set_effect_at_frame(fighter, 0, 2, 1);
        break;
    case MOTION(MOT_BANK_SCENE, 11):
        pl_set_effect_at_frame(fighter, 0, 2, 1);
        break;
    case MOTION(MOT_BANK_POWER, 2):
        pl_set_effect_at_frame(fighter, 66, 2, 2);
        break;
    case MOTION(MOT_BANK_POWER, 3):
        pl_set_effect_at_frame(fighter, 0, 0, 2);
        pl_set_effect_at_frame(fighter, 26, 2, 2);
        break;
    case MOTION(MOT_BANK_POWER, 5):
        pl_set_effect_at_frame(fighter, 52, 2, 2);
        pl_set_effect_at_frame(fighter, 60, 3, 0);
        break;
    case MOTION(MOT_BANK_POWER, 7):
        pl_set_effect_at_frame(fighter, 63, 2, 2);
        break;
    }
}

/* Switches a hand or the extra part of the model at a motion frame. kind: 0 = left hand, 1 = the extra part, 2 = both, 3 = both of the opponent, 4 = right hand, 5 = right hand of the opponent (the last two only outside the power form). */
void pl_set_effect_at_frame(Fighter *fighter, unsigned char frame, signed char kind,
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
