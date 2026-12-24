/* @unit 0c071e60-0c072818 @fill 00 -extra=a=400 */
/* Wang Tang: sounds that follow the motions. */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


/* Switches a hand or the extra part of the model at a motion frame. mode: 0 = left hand, 1 = the extra part, 2 = both, 3 = both of the opponent, 4 = right hand, 5 = right hand of the opponent (the last two only outside the power form). */
void pl_wangtang_cue_at_frame(Fighter *fighter, signed char frame, signed char mode,
                              unsigned char val)
{
    if (fighter->motion_frame != frame) {
        return;
    }
    switch (mode) {
    case 0:
        fighter->effect_flag_b = val;
        break;
    case 1:
        fighter->effect_flag_c = val;
        break;
    case 2:
        fighter->effect_flag_b = val;
        fighter->effect_flag_c = val;
        break;
    case 3:
        ((Fighter *)((void *)fighter->opponent))->effect_flag_b = val;
        ((Fighter *)((void *)fighter->opponent))->effect_flag_c = val;
        break;
    case 4:
        if (fighter->power_form == 0) {
            fighter->effect_flag_a = val;
        }
        break;
    case 5:
        if (!((Fighter *)((void *)fighter->opponent))->power_form) {
            ((Fighter *)((void *)fighter->opponent))->effect_flag_a = val;
        }
        break;
    }
}

/* Plays the sound effects, then the voices, of the running motion. The key is bank * 256 + motion id, and each
   call names the frame at which its sound starts. In throw motions it also switches the hands and extra parts of both fighters. The sounds all fighters share come first. */
void pl_wangtang_motion_sfx(Fighter *fighter)
{
    int move_code;

    if (fighter->sfx_off == 1) {
        return;
    }
    pl_play_common_motion_sounds(fighter);
    pl_play_common_motion_voices(fighter);
    move_code = (fighter->motion_bank << 8) + fighter->motion_id;
    switch (move_code) {
    case MOTION(MOT_BANK_ATTACK, 1):
        pl_play_side_se_at_frame(fighter, 1, 7);
        pl_play_side_se_at_frame(fighter, 14, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, 14):
        pl_play_side_se_at_frame(fighter, 5, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 20):
        pl_play_side_se_at_frame(fighter, 5, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 16):
        pl_play_side_se_at_frame(fighter, 5, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, 17):
        pl_play_side_se_at_frame(fighter, 9, 8);
        break;
    case MOTION(MOT_BANK_ATTACK, 23):
        pl_play_side_se_at_frame(fighter, 7, 8);
        break;
    case MOTION(MOT_BANK_ATTACK, 18):
        pl_play_side_se_at_frame(fighter, 8, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 21):
        pl_play_side_se_at_frame(fighter, 10, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 19):
        pl_play_side_se_at_frame(fighter, 13, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 24):
        pl_play_side_se_at_frame(fighter, 5, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, 25):
        pl_play_side_se_at_frame(fighter, 9, 8);
        break;
    case MOTION(MOT_BANK_ATTACK, 27):
        pl_play_side_se_at_frame(fighter, 11, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 26):
        pl_play_side_se_at_frame(fighter, 5, 9);
        pl_play_side_se_at_frame(fighter, 18, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 10):
        pl_play_side_se_at_frame(fighter, 11, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, 12):
        pl_play_side_se_at_frame(fighter, 11, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_X):
        pl_play_side_se_at_frame(fighter, 11, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_Y):
        pl_play_side_se_at_frame(fighter, 2, 8);
        pl_play_side_se_at_frame(fighter, 11, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_DIVE_START):
        pl_play_side_se_at_frame(fighter, 1, SE_HIGH_JUMP);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_DIVE):
        pl_play_side_se_at_frame(fighter, 6, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_DIVE_NEXT):
        pl_play_side_se_at_frame(fighter, 5, 8);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_DIVE_END):
        pl_play_side_se_at_frame(fighter, 7, SE_HIGH_JUMP);
        break;
    case MOTION(MOT_BANK_ATTACK, 30):
        pl_play_side_se_at_frame(fighter, 11, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_RUN):
        pl_play_side_se_at_frame(fighter, 11, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_START):
        pl_play_side_se_at_frame(fighter, 25, 11);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_SPIN):
        pl_play_side_se_at_frame(fighter, 1, 10);
        break;
    case MOTION(MOT_BANK_ATTACK, 168):
        pl_play_side_se_at_frame(fighter, 1, 7);
        pl_play_side_se_at_frame(fighter, 5, 7);
        pl_play_side_se_at_frame(fighter, 9, 7);
        pl_play_side_se_at_frame(fighter, 13, 7);
        pl_play_side_se_at_frame(fighter, 17, 8);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_JUMP):
        pl_play_side_se_at_frame(fighter, 1, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 165):
        pl_play_side_se_at_frame(fighter, 15, 12);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_AIR):
        pl_play_side_se_at_frame(fighter, 1, 9);
        break;
    case MOTION(MOT_BANK_ATTACK, 167):
        pl_play_side_se_at_frame(fighter, 1, 7);
        pl_play_side_se_at_frame(fighter, 1, 7);
        pl_play_side_se_at_frame(fighter, 1, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_EDGE_START):
        pl_play_side_se_at_frame(fighter, 1, 10);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_B):
        pl_play_side_se_at_frame(fighter, 0, SE_GRAB);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_C):
        pl_play_side_se_at_frame(fighter, 0, SE_GRAB);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_D):
        pl_play_side_se_at_frame(fighter, 0, SE_GRAB);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_CIRCLE):
        pl_play_side_se_at_frame(fighter, 0, SE_GRAB);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_ENTRANCE_B):
        pl_play_side_se_at_frame(fighter, 6, 7);
        pl_play_side_se_at_frame(fighter, 32, SE_HIGH_JUMP);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_CHAR_ACTION):
        pl_play_side_se_at_frame(fighter, 7, SE_HIGH_JUMP);
        pl_play_side_se_at_frame(fighter, 18, SE_GRAB);
        break;
    case MOTION(MOT_BANK_POWER, 0):
        pl_play_side_se_at_frame(fighter, 31, 7);
        pl_play_side_se_at_frame(fighter, 44, 7);
        pl_play_side_se_at_frame(fighter, 56, 7);
        pl_play_side_se_at_frame(fighter, 69, 7);
        pl_play_side_se_at_frame(fighter, 80, 7);
        pl_play_side_se_at_frame(fighter, 92, 7);
        pl_play_side_se_at_frame(fighter, 117, 9);
        break;
    case MOTION(MOT_BANK_POWER, 7):
        pl_play_side_se_at_frame(fighter, 10, 11);
        break;
    case MOTION(MOT_BANK_POWER, 3):
        pl_play_side_se_at_frame(fighter, 10, 12);
        break;
    }
    switch (move_code) {
    case MOTION(MOT_BANK_ATTACK, 97):
        pl_play_voice_at_frame(fighter, 12, 50);
        break;
    case MOTION(MOT_BANK_ATTACK, 98):
        pl_play_voice_at_frame(fighter, 29, 50);
        break;
    case MOTION(MOT_BANK_ATTACK, 96):
    case MOTION(MOT_BANK_ATTACK, 103):
        pl_play_voice_at_frame(fighter, 0, 24);
        pl_play_voice_at_frame(fighter, 14, 50);
        break;
    case MOTION(MOT_BANK_ATTACK, 104):
        pl_play_voice_at_frame(fighter, 12, 50);
        break;
    case MOTION(MOT_BANK_ATTACK, 105):
        pl_play_voice_at_frame(fighter, 29, 50);
        break;
    case MOTION(MOT_BANK_ATTACK, 99):
        pl_play_voice_at_frame(fighter, 19, 25);
        pl_play_voice_at_frame(fighter, 19, 54);
        break;
    case MOTION(MOT_BANK_ATTACK, 101):
        pl_play_voice_at_frame(fighter, 0, 28);
        break;
    case MOTION(MOT_BANK_ATTACK, 112):
        pl_play_voice_at_frame(fighter, 0, 28);
        break;
    case MOTION(MOT_BANK_ATTACK, 106):
        pl_play_voice_at_frame(fighter, 0, 27);
        break;
    case MOTION(MOT_BANK_ATTACK, 16):
        pl_play_voice_at_frame(fighter, 10, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, 24):
        pl_play_voice_at_frame(fighter, 10, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, 17):
        pl_play_voice_at_frame(fighter, 10, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, 25):
        pl_play_voice_at_frame(fighter, 10, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, 18):
        pl_play_voice_at_frame(fighter, 10, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 1):
        pl_play_voice_at_frame(fighter, 10, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 20):
        pl_play_voice_at_frame(fighter, 10, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 26):
        pl_play_voice_at_frame(fighter, 10, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 19):
        pl_play_voice_at_frame(fighter, 10, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 14):
        pl_play_voice_at_frame(fighter, 10, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 21):
        pl_play_voice_at_frame(fighter, 10, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 27):
        pl_play_voice_at_frame(fighter, 10, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 2):
        pl_play_voice_at_frame(fighter, 10, 3);
        pl_play_voice_at_frame(fighter, 20, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 30):
        pl_play_voice_at_frame(fighter, 10, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, 28):
        pl_play_voice_at_frame(fighter, 10, 3);
        pl_play_voice_at_frame(fighter, 20, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, 10):
        pl_play_voice_at_frame(fighter, 1, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, 12):
        pl_play_voice_at_frame(fighter, 1, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_X):
        pl_play_voice_at_frame(fighter, 1, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_Y):
        pl_play_voice_at_frame(fighter, 1, 4);
        pl_play_voice_at_frame(fighter, 1, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_DIVE):
        pl_play_voice_at_frame(fighter, 6, 3);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_DIVE_NEXT):
        pl_play_voice_at_frame(fighter, 5, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_RUN):
        pl_play_voice_at_frame(fighter, 1, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_SPIN):
        pl_play_voice_at_frame(fighter, 1, 5);
        break;
    case MOTION(MOT_BANK_POWER, 0):
        pl_play_voice_at_frame(fighter, 31, 3);
        pl_play_voice_at_frame(fighter, 44, 3);
        pl_play_voice_at_frame(fighter, 56, 3);
        pl_play_voice_at_frame(fighter, 69, 3);
        pl_play_voice_at_frame(fighter, 80, 3);
        pl_play_voice_at_frame(fighter, 92, 3);
        pl_play_voice_at_frame(fighter, 117, 7);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_POLE_JUMP):
        pl_play_voice_at_frame(fighter, 1, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, 165):
        pl_play_voice_at_frame(fighter, 1, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_WALL_AIR):
        pl_play_voice_at_frame(fighter, 1, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, 167):
        pl_play_voice_at_frame(fighter, 1, 5);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_EDGE_START):
        pl_play_voice_at_frame(fighter, 1, 4);
        break;
    case MOTION(MOT_BANK_POWER, 1):
        pl_play_voice_at_frame(fighter, 40, 5);
        break;
    case MOTION(MOT_BANK_POWER, 7):
        pl_play_voice_at_frame((Fighter *)((void *)fighter->opponent), 31, 12);
        pl_play_voice_at_frame(fighter, 30, 5);
        break;
    case MOTION(MOT_BANK_POWER, 4):
        pl_play_voice_at_frame(fighter, 1, 5);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_ENTRANCE_A):
        pl_play_voice_at_frame(fighter, 20, 0);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_ENTRANCE_B):
        pl_play_voice_at_frame(fighter, 10, 29);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_RESULT_A):
        pl_play_voice_at_frame(fighter, 0, 19);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_RESULT_B):
        pl_play_voice_at_frame(fighter, 0, 20);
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
        pl_play_voice_at_frame(fighter, 0, 3);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_THROW_COUNTERED):
        pl_play_voice_at_frame(fighter, 0, 3);
        break;
    }
    switch ((fighter->motion_bank << 8) + fighter->motion_id) {
    case MOTION(MOT_BANK_ATTACK, 10):
        pl_wangtang_cue_at_frame(fighter, 0, 2, 0);
        pl_wangtang_cue_at_frame(fighter, 3, 1, 2);
        pl_wangtang_cue_at_frame(fighter, 31, 1, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, 12):
        pl_wangtang_cue_at_frame(fighter, 0, 2, 0);
        pl_wangtang_cue_at_frame(fighter, 6, 2, 2);
        pl_wangtang_cue_at_frame(fighter, 25, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, 16):
        pl_wangtang_cue_at_frame(fighter, 0, 2, 0);
        pl_wangtang_cue_at_frame(fighter, 6, 2, 2);
        pl_wangtang_cue_at_frame(fighter, 13, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, 17):
        pl_wangtang_cue_at_frame(fighter, 0, 2, 0);
        pl_wangtang_cue_at_frame(fighter, 4, 2, 2);
        pl_wangtang_cue_at_frame(fighter, 22, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, 18):
        pl_wangtang_cue_at_frame(fighter, 0, 2, 0);
        pl_wangtang_cue_at_frame(fighter, 7, 1, 2);
        pl_wangtang_cue_at_frame(fighter, 9, 0, 2);
        pl_wangtang_cue_at_frame(fighter, 25, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, 20):
        pl_wangtang_cue_at_frame(fighter, 0, 2, 0);
        pl_wangtang_cue_at_frame(fighter, 6, 2, 2);
        pl_wangtang_cue_at_frame(fighter, 26, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, 21):
        pl_wangtang_cue_at_frame(fighter, 0, 2, 2);
        pl_wangtang_cue_at_frame(fighter, 26, 2, 0);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_BEHIND_X):
        pl_wangtang_cue_at_frame(fighter, 0, 2, 0);
        pl_wangtang_cue_at_frame(fighter, 7, 2, 2);
        pl_wangtang_cue_at_frame(fighter, 29, 2, 0);
        break;
    case MOTION(MOT_BANK_SCENE, MOT_POWER_ON):
        pl_wangtang_cue_at_frame(fighter, 0, 2, 0);
        pl_wangtang_cue_at_frame(fighter, 6, 2, 2);
        pl_wangtang_cue_at_frame(fighter, 83, 2, 0);
        break;
    case MOTION(MOT_BANK_POWER, 0):
        pl_wangtang_cue_at_frame(fighter, 0, 2, 0);
        pl_wangtang_cue_at_frame(fighter, 31, 2, 2);
        pl_wangtang_cue_at_frame(fighter, -98, 2, 0);
        break;
    }
}
