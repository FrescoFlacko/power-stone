/* @unit 0c0a2eec-0c0a4030 -extra=a=400 -macsave=1 */
/* Music (two ADX streams), sound effects, voices and the sound banks of each scene */
#define OWN_g_game_work
#define OWN_g_players
#define OWN_g_stage_id
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

/* Music files, as bgm_start_file numbers them */
#define BGM_FILE_OPEN 257
#define BGM_FILE_DEMO_00 258
#define BGM_FILE_PLAYER_SELECT 259
#define BGM_FILE_STAGE_SELECT 260
#define BGM_FILE_VS 261
#define BGM_FILE_HERE 262
#define BGM_FILE_CONTINUE 263
#define BGM_FILE_GAME_OVER 264
#define BGM_FILE_RANK 265
#define BGM_FILE_WIN 266
#define BGM_FILE_DEMO_01 267
#define BGM_FILE_HEN_00 279
#define BGM_FILE_HEN_01 280
#define BGM_FILE_ENDING_START 293
#define BGM_FILE_CAPCOM 296
#define BGM_FILE_DEMO_W 297
#define BGM_FILE_DEMO_E 298
#define BGM_FILE_DEMO_M 299
#define BGM_FILE_OMAKE 300

extern void snd_send_command(unsigned int);
extern void snd_send_port_command(int, int, int);
extern int ADXT_GetStat(void *);
extern void ADXT_Stop(void *);
extern void ADXT_StartFname(void *, char *);
extern void ADXT_SetOutVol(void *, int);

extern GameWork g_game_work;

extern int ADXT_GetOutVol(void *);
extern void ADXT_SetLpFlg(void *, int);
extern void *ADXT_Create(int, void *, int);
extern int ADXT_GetErrCode(void *);
extern void ADXT_ClearErrCode(void *);
extern void snd_driver_upload(void *, int);
extern void snd_bank_unload(int);
extern int snd_bank_load(int, int);
extern void snd_stream_setup(int, int, int);
extern int res_load_file_raw_c(int);
extern float math_rand_float(void);

extern Fighter g_players[2];
extern signed char g_stage_id;

void snd_play_stage_obj_se(int unused, char side, char id);
void bgm_stop_streams(void);
void snd_stop_all_ports(void);

void snd_play_se(int command)
{
    if (g_game_work.demo_sound || !g_game_work.attract_active) {
        snd_send_command(command);
    }
}

void snd_play_se_raw(int command)
{
    snd_send_command(command);
}

void bgm_start_file(int slot, int file)
{
    if (g_bgm_handles[slot]) {
        ADXT_StartFname(g_bgm_handles[slot], g_file_name_tbl[file]);
        ADXT_SetOutVol(g_bgm_handles[slot], g_bgm_base_volume);
    }
}

void bgm_stop_all(void)
{
    snd_stop_all_ports();
    bgm_stop_streams();
}

/* Sends the stop command to the sound driver */
void snd_stop_all_ports(void)
{
    snd_send_port_command(0, 0x300a0, 0);
}

/* Sends the stop command for one sound port */
void snd_stop_port(char port)
{
    snd_send_port_command(port, 0x1300a0, 0);
}

void snd_port_noop_hook(void)
{
}

/* Stops both music streams */
void bgm_stop_streams(void)
{
    if (g_bgm_handles[0] != 0 && ADXT_GetStat(g_bgm_handles[0]) != 0)
        ADXT_Stop(g_bgm_handles[0]);
    if (g_bgm_handles[1] != 0 && ADXT_GetStat(g_bgm_handles[1]) != 0)
        ADXT_Stop(g_bgm_handles[1]);
}

void bgm_noop_hook_a(void)
{
}

void bgm_noop_hook_b(void)
{
}

void bgm_noop_hook_c(void)
{
}

void bgm_noop_hook_d(void)
{
}

/* Sets a stream's volume, 0 (silent) to 127 */
void bgm_set_volume(char slot, char vol)
{
    register int offset;

    if (vol != 0) {
        offset = vol - 127;
        ADXT_SetOutVol(g_bgm_handles[slot], g_bgm_base_volume + offset);
    } else {
        ADXT_SetOutVol(g_bgm_handles[slot], -960);
    }
}

/* Stops one music stream */
void bgm_stop_slot(char slot)
{
    if (g_bgm_handles[slot] != 0 && ADXT_GetStat(g_bgm_handles[slot]) != 0) {
        ADXT_Stop(g_bgm_handles[slot]);
    }
}

/* Sets the sound output mode and the base music volume */
void snd_set_output_mode(unsigned char stereo)
{
    if (stereo == 0) {
        snd_send_port_command(0, 0x900a0, 0);
        g_bgm_base_volume = -55;
    } else {
        snd_send_port_command(0, 0x800a0, 0);
        g_bgm_base_volume = -15;
    }
}

/* Starts the stage object sounds of the stages that have them */
void snd_play_stage_obj_se_by_stage(void)
{
    switch (g_stage_id) {
    case 0:
        snd_play_stage_obj_se(0, 0, 7);
        break;
    case 3:
        snd_play_stage_obj_se(0, 0, 7);
        return;
    case 5:
        snd_play_stage_obj_se(0, 0, 5);
        snd_play_stage_obj_se(0, 0, 7);
        break;
    case 1:
    case 2:
    case 4:
    case 6:
    case 8:
    case 9:
        break;
    case 7:
        snd_play_stage_obj_se(0, 0, 3);
        return;
    }
}

/* Silences the music and the sound effects, keeping the volume for bgm_unduck */
void bgm_duck(void)
{
    if (ADXT_GetStat(g_bgm_handles[0]) != 0) {
        g_bgm_duck_saved_vol[0] = ADXT_GetOutVol(g_bgm_handles[0]);
        ADXT_SetOutVol(g_bgm_handles[0], -960);
        snd_stop_all_ports();
    }
    if (ADXT_GetStat(g_bgm_handles[1]) != 0) {
        g_bgm_duck_saved_vol[1] = ADXT_GetOutVol(g_bgm_handles[1]);
        ADXT_SetOutVol(g_bgm_handles[1], -960);
        snd_stop_all_ports();
    }
}

/* Restores the volume bgm_duck kept */
void bgm_unduck(void)
{
    if (ADXT_GetStat(g_bgm_handles[0]) != 0) {
        ADXT_SetOutVol(g_bgm_handles[0], g_bgm_duck_saved_vol[0]);
    }
    if (ADXT_GetStat(g_bgm_handles[1]) != 0) {
        ADXT_SetOutVol(g_bgm_handles[1], g_bgm_duck_saved_vol[1]);
    }
}

/* Uploads the sound driver, loads the common banks and creates the two music streams */
void snd_init_adx(void)
{
    snd_driver_upload(k_snd_driver_image, 0);
    snd_bank_unload(1);
    snd_bank_unload(0);
    res_load_file_raw_c(197);
    snd_bank_load(0xcc00000, 0);
    res_load_file_raw_c(199);
    snd_bank_load(0xcc00000, 1);
    snd_stream_setup(4, 2, 0);
    g_bgm_handles[0] = ADXT_Create(2, g_bgm_adx_work[0], 0x2d0c4);
    g_bgm_handles[1] = ADXT_Create(2, g_bgm_adx_work[1], 0x2d0c4);
}

/* Stops ADX streams that report an error and counts the errors */
void snd_check_adx_errors(void)
{
    int i;
    int err;

    for (i = 0; i < 2; i++) {
        if (g_bgm_handles[i] != 0) {
            err = ADXT_GetErrCode(g_bgm_handles[i]);
            if (err != 0) {
                ADXT_ClearErrCode(g_bgm_handles[i]);
                ADXT_Stop(g_bgm_handles[i]);
                g_snd_adx_error_count++;
            }
        }
    }
}

void snd_noop_hook_a(void)
{
}

void snd_noop_hook_b(void)
{
}

/* Loads the sound bank of the select screens */
void res_load_select_sound_banks(void)
{
    snd_bank_unload(4);
    snd_bank_unload(3);
    snd_bank_unload(2);
    res_load_file_raw_c(200);
    {
        int result = snd_bank_load(0xcc00000, 2);
    }
}

/* Empty sound bank hook of the title screen */
void res_load_title_sound_noop(void)
{
}

/* Loads the sound banks of an ending */
void res_load_ending_sound_banks(char index)
{
    snd_bank_unload(4);
    snd_bank_unload(3);
    snd_bank_unload(2);
    res_load_file_raw_c(234);
    snd_bank_load(0xcc00000, 2);
    res_load_file_raw_c(k_snd_ending_bank_files[index]);
    {
        int result = snd_bank_load(0xcc00000, 3);
    }
}

/* Loads both fighters' voice banks and the stage's bank */
void res_load_match_sound_banks(char stage, char chara1, char chara2)
{
    snd_bank_unload(4);
    snd_bank_unload(3);
    snd_bank_unload(2);
    if (g_game_work.region == 1 && g_game_work.f30 == 0) {
        res_load_file_raw_c(k_snd_char_bank_files_2p[chara1]);
    } else {
        res_load_file_raw_c(k_snd_char_bank_files_1p[chara1]);
    }
    snd_bank_load(0xcc00000, 2);
    if (g_game_work.region == 1 && g_game_work.f30 == 0) {
        res_load_file_raw_c(k_snd_char_bank_files_2p[chara2]);
    } else {
        res_load_file_raw_c(k_snd_char_bank_files_1p[chara2]);
    }
    snd_bank_load(0xcc00000, 3);
    res_load_file_raw_c(k_snd_stage_bank_files[stage]);
    {
        int result = snd_bank_load(0xcc00000, 4);
    }
}

/* Loads a voice bank for the sound test */
void res_load_sound_test_bank(char chara)
{
    snd_bank_unload(4);
    snd_bank_unload(3);
    snd_bank_unload(2);
    res_load_file_raw_c(k_snd_char_bank_files_1p[chara]);
    {
        int result = snd_bank_load(0xcc00000, 2);
    }
}

void bgm_play_open(void)
{
    bgm_start_file(0, BGM_FILE_OPEN);
    if (g_7f2f0e) {
        ADXT_SetOutVol(g_bgm_handles[0], 70);
    } else {
        ADXT_SetOutVol(g_bgm_handles[0], 0);
    }
}

void bgm_play_demo_00(void)
{
    bgm_start_file(0, BGM_FILE_DEMO_00);
    ADXT_SetLpFlg(g_bgm_handles[0], 1);
}

void bgm_play_player_select(void)
{
    bgm_start_file(0, BGM_FILE_PLAYER_SELECT);
    ADXT_SetLpFlg(g_bgm_handles[0], 1);
}

void bgm_play_stage_select(void)
{
    bgm_start_file(0, BGM_FILE_STAGE_SELECT);
    ADXT_SetLpFlg(g_bgm_handles[0], 1);
}

void bgm_play_vs(void)
{
    bgm_start_file(0, BGM_FILE_VS);
}

void bgm_play_here(void)
{
    bgm_start_file(0, BGM_FILE_HERE);
    if (g_7f2f0e) {
        ADXT_SetOutVol(g_bgm_handles[0], -10);
    } else {
        ADXT_SetOutVol(g_bgm_handles[0], -10);
    }
}

void bgm_play_continue(void)
{
    bgm_start_file(0, BGM_FILE_CONTINUE);
    ADXT_SetLpFlg(g_bgm_handles[0], 1);
}

void bgm_play_game_over(void)
{
    bgm_start_file(0, BGM_FILE_GAME_OVER);
    ADXT_SetLpFlg(g_bgm_handles[0], 1);
}

void bgm_play_rank(void)
{
    bgm_start_file(0, BGM_FILE_RANK);
    if (g_7f2f0e) {
        ADXT_SetOutVol(g_bgm_handles[0], 65);
    } else {
        ADXT_SetOutVol(g_bgm_handles[0], -5);
    }
    ADXT_SetLpFlg(g_bgm_handles[0], 1);
}

void snd_noop_hook_c(void)
{
}

void bgm_play_win(void)
{
    bgm_start_file(0, BGM_FILE_WIN);
    ADXT_SetLpFlg(g_bgm_handles[0], 1);
}

void bgm_play_hen_00(void)
{
    bgm_start_file(1, BGM_FILE_HEN_00);
    ADXT_SetLpFlg(g_bgm_handles[1], 1);
}

void bgm_play_hen_01(void)
{
    bgm_start_file(1, BGM_FILE_HEN_01);
    ADXT_SetLpFlg(g_bgm_handles[1], 1);
}

void bgm_play_demo_01(void)
{
    bgm_start_file(0, BGM_FILE_DEMO_01);
    if (g_7f2f0e) {
        ADXT_SetOutVol(g_bgm_handles[0], 65);
    } else {
        ADXT_SetOutVol(g_bgm_handles[0], -5);
    }
}

/* Jingle of the CAPCOM logo */
void bgm_play_capcom(void)
{
    bgm_start_file(0, BGM_FILE_CAPCOM);
}

void bgm_play_ending_start(void)
{
    bgm_start_file(0, BGM_FILE_ENDING_START);
    if (g_7f2f0e) {
        ADXT_SetOutVol(g_bgm_handles[0], 65);
    } else {
        ADXT_SetOutVol(g_bgm_handles[0], -5);
    }
}

void bgm_play_demo_w(void)
{
    bgm_start_file(1, BGM_FILE_DEMO_W);
    if (g_7f2f0e) {
        ADXT_SetOutVol(g_bgm_handles[1], 70);
    } else {
        ADXT_SetOutVol(g_bgm_handles[1], 0);
    }
}

void bgm_play_demo_e(void)
{
    bgm_start_file(1, BGM_FILE_DEMO_E);
    if (g_7f2f0e) {
        ADXT_SetOutVol(g_bgm_handles[1], 70);
    } else {
        ADXT_SetOutVol(g_bgm_handles[1], 0);
    }
}

void bgm_play_demo_m(void)
{
    bgm_start_file(1, BGM_FILE_DEMO_M);
    if (g_7f2f0e) {
        ADXT_SetOutVol(g_bgm_handles[1], 70);
    } else {
        ADXT_SetOutVol(g_bgm_handles[1], 0);
    }
}

void bgm_play_omake(void)
{
    bgm_start_file(0, BGM_FILE_OMAKE);
    if (g_7f2f0e) {
        ADXT_SetOutVol(g_bgm_handles[0], 20);
    } else {
        ADXT_SetOutVol(g_bgm_handles[0], -50);
    }
    ADXT_SetLpFlg(g_bgm_handles[0], 1);
}

void bgm_play_stage_theme(char stage)
{
    if ((unsigned char)stage <= 11) {
        bgm_start_file(0, g_151c2c[stage]);
        ADXT_SetLpFlg(g_bgm_handles[0], 1);
    }
}

void bgm_play_by_index(char index)
{
    if ((unsigned char)index <= 42) {
        bgm_start_file(0, g_bgm_by_index_tbl[(unsigned char)index]);
        if (g_7f2f0e) {
            ADXT_SetOutVol(g_bgm_handles[0], 45);
        } else {
            ADXT_SetOutVol(g_bgm_handles[0], -25);
        }
        ADXT_SetLpFlg(g_bgm_handles[0], 1);
    }
}

/* Plays the coin sound (425) */
void snd_play_coin_se(void)
{
    snd_play_se_raw(425);
}

/* Plays the hit sound 0-10 on the side of a fighter */
void snd_play_hit_se(char side, char se_id)
{
    if ((unsigned char)se_id > 10) {
        return;
    }
    side &= 1;
    snd_play_se(k_se_hit[se_id] + side);
}

/* Empty sound hook of a blocked hit */
void snd_block_se_noop(void)
{
}

void snd_play_side_se(char side, char se_id)
{
    if ((unsigned char)se_id > 79) {
        return;
    }
    if ((unsigned char)se_id >= 55 && (unsigned char)se_id <= 63) {
        return;
    }
    side &= 1;
    snd_play_se(k_se_side[se_id] + side);
}

void pl_play_side_se_at_frame(Fighter *fighter, unsigned char frame, char se_id)
{
    if (fighter->motion_frame == frame) {
        snd_play_side_se(fighter->slot, se_id);
    }
}

/* Plays the common sounds by motion and frame */
void pl_play_common_motion_sounds(Fighter *fighter)
{
    switch ((fighter->motion_bank << 8) + fighter->motion_id) {
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_B):
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_C):
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_D):
    case MOTION(MOT_BANK_BASIC, MOT_SIDESTEP_CIRCLE):
        pl_play_side_se_at_frame(fighter, 0, SE_HIGH_JUMP);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_THROW_COUNTER):
        pl_play_side_se_at_frame(fighter, 0, SE_GRAB);
        break;
    case MOTION(MOT_BANK_COMMON, MOT_SQUASHED):
        pl_play_side_se_at_frame(fighter, 0, 25);
        break;
    case MOTION(MOT_BANK_COMMON, MOT_STUN):
        pl_play_side_se_at_frame(fighter, 10, 37);
        break;
    case MOTION(MOT_BANK_COMMON, MOT_STRETCH_USE):
        pl_play_side_se_at_frame(fighter, 3, 10);
        break;
    case MOTION(MOT_BANK_COMMON, MOT_STRETCH_USE_AIR):
        pl_play_side_se_at_frame(fighter, 9, 10);
        break;
    case MOTION(MOT_BANK_COMMON, MOT_SWING_USE):
        pl_play_side_se_at_frame(fighter, 9, 11);
        break;
    case MOTION(MOT_BANK_COMMON, MOT_SWING_USE_AIR):
        pl_play_side_se_at_frame(fighter, 10, 10);
        break;
    case MOTION(MOT_BANK_COMMON, MOT_BOMB_USE):
        pl_play_side_se_at_frame(fighter, 5, 7);
        break;
    case MOTION(MOT_BANK_COMMON, MOT_BOMB_USE_AIR):
        pl_play_side_se_at_frame(fighter, 8, 7);
        break;
    case MOTION(MOT_BANK_COMMON, MOT_STRIKE_USE):
        pl_play_side_se_at_frame(fighter, 10, 12);
        break;
    case MOTION(MOT_BANK_COMMON, MOT_STRIKE_USE_AIR):
        pl_play_side_se_at_frame(fighter, 13, 11);
        break;
    case MOTION(MOT_BANK_COMMON, MOT_POLE_PULL):
        pl_play_side_se_at_frame(fighter, 5, 12);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_THROW_OBJECT):
        pl_play_side_se_at_frame(fighter, 11, 9);
        break;
    case MOTION(MOT_BANK_COMMON, MOT_CARRY_THROW_AIR):
        pl_play_side_se_at_frame(fighter, 7, 9);
        break;
    }
}

void snd_play_char_voice(Fighter *fighter, char se_id)
{
    if ((unsigned char)se_id > 63) {
        return;
    }
    if ((unsigned char)se_id >= 32 && (unsigned char)se_id <= 47) {
        return;
    }
    snd_play_se(k_se_char_voice[se_id] + (fighter->chara << 9) + fighter->slot);
}

void pl_play_voice_at_frame(Fighter *fighter, unsigned char frame, char se_id)
{
    if (fighter->hp >= 0 && fighter->motion_frame == frame) {
        snd_play_char_voice(fighter, se_id);
    }
}

/* Plays the common voices by motion and frame */
void pl_play_common_motion_voices(Fighter *fighter)
{
    switch ((fighter->motion_bank << 8) + fighter->motion_id) {
    case MOTION(MOT_BANK_SCENE, MOT_CHAR_ACTION):
        pl_play_voice_at_frame(fighter, 0, 1);
        break;
    case MOTION(MOT_BANK_BASIC, 83):
        pl_play_voice_at_frame(fighter, 0, VOICE_GRAB);
        break;
    case MOTION(MOT_BANK_COMMON, MOT_MASH_HOLD):
        pl_play_voice_at_frame(fighter, 36, 14);
        break;
    case MOTION(MOT_BANK_COMMON, MOT_RUBBLE):
    case MOTION(MOT_BANK_COMMON, 180):
        if (fighter->hp < 0) {
            return;
        }
        pl_play_voice_at_frame(fighter, 0, 13);
        break;
    case MOTION(MOT_BANK_ATTACK, MOT_THROW_TRY):
        pl_play_voice_at_frame(fighter, 11, 8);
        break;
    case MOTION(MOT_BANK_COMMON, MOT_BOMB_USE):
    case MOTION(MOT_BANK_COMMON, MOT_BOMB_USE_AIR):
        pl_play_voice_at_frame(fighter, 16, 3);
        break;
    case MOTION(MOT_BANK_COMMON, MOT_BURST_USE):
    case MOTION(MOT_BANK_COMMON, MOT_BURST_USE_AIR):
        pl_play_voice_at_frame(fighter, 9, 3);
        break;
    case MOTION(MOT_BANK_COMMON, MOT_SWING_USE):
    case MOTION(MOT_BANK_COMMON, MOT_SWING_USE_AIR):
        pl_play_voice_at_frame(fighter, 4, 4);
        break;
    case MOTION(MOT_BANK_COMMON, MOT_STRETCH_USE):
    case MOTION(MOT_BANK_COMMON, MOT_STRETCH_USE_AIR):
        pl_play_voice_at_frame(fighter, 4, 5);
        break;
    case MOTION(MOT_BANK_COMMON, MOT_RECOIL_GUN_USE):
    case MOTION(MOT_BANK_COMMON, MOT_RECOIL_GUN_USE_AIR):
        pl_play_voice_at_frame(fighter, 22, 5);
        break;
    case MOTION(MOT_BANK_COMMON, MOT_STREAM_GUN_USE):
    case MOTION(MOT_BANK_COMMON, MOT_STREAM_GUN_USE_AIR):
        pl_play_voice_at_frame(fighter, 5, 5);
        break;
    case MOTION(MOT_BANK_COMMON, MOT_STRIKE_USE):
    case MOTION(MOT_BANK_COMMON, MOT_STRIKE_USE_AIR):
        pl_play_voice_at_frame(fighter, 10, 5);
        break;
    case MOTION(MOT_BANK_COMMON, 0):
    case MOTION(MOT_BANK_COMMON, 3):
    case MOTION(MOT_BANK_COMMON, 6):
    case MOTION(MOT_BANK_COMMON, 9):
    case MOTION(MOT_BANK_COMMON, 12):
    case MOTION(MOT_BANK_COMMON, 15):
    case MOTION(MOT_BANK_COMMON, 18):
    case MOTION(MOT_BANK_COMMON, 27):
    case MOTION(MOT_BANK_COMMON, 33):
    case MOTION(MOT_BANK_COMMON, 36):
    case MOTION(MOT_BANK_COMMON, 39):
    case MOTION(MOT_BANK_COMMON, 42):
    case MOTION(MOT_BANK_COMMON, 45):
    case MOTION(MOT_BANK_COMMON, 48):
    case MOTION(MOT_BANK_COMMON, 51):
    case MOTION(MOT_BANK_COMMON, 60):
    case MOTION(MOT_BANK_COMMON, 63):
    case MOTION(MOT_BANK_COMMON, 69):
    case MOTION(MOT_BANK_COMMON, 75):
    case MOTION(MOT_BANK_COMMON, MOT_LAUNCH_SPIN):
    case MOTION(MOT_BANK_COMMON, MOT_SQUASHED):
    case MOTION(MOT_BANK_COMMON, MOT_DAZED):
    case MOTION(MOT_BANK_COMMON, MOT_STAGGER_A):
    case MOTION(MOT_BANK_COMMON, MOT_HIT_LYING_BACK):
    case MOTION(MOT_BANK_COMMON, MOT_LAUNCH_HIGH):
    case MOTION(MOT_BANK_COMMON, MOT_HIT_LYING_FRONT):
    case MOTION(MOT_BANK_COMMON, MOT_OFF_CLIMB):
    case MOTION(MOT_BANK_COMMON, MOT_OFF_HANG):
    case MOTION(MOT_BANK_COMMON, MOT_STAGGER_B):
        if (fighter->hp < 0) {
            return;
        }
        if ((unsigned int)(math_rand_float() * RAND_SPAN) % 2 == 0) {
            pl_play_voice_at_frame(fighter, 0, 10);
        } else {
            pl_play_voice_at_frame(fighter, 0, 11);
        }
        break;
    case MOTION(MOT_BANK_COMMON, 96):
    case MOTION(MOT_BANK_COMMON, MOT_CRUMPLE):
    case MOTION(MOT_BANK_COMMON, MOT_LAUNCH_TURNED):
    case MOTION(MOT_BANK_COMMON, 128):
    case MOTION(MOT_BANK_COMMON, MOT_KNOCKBACK):
        if (fighter->hp < 0) {
            return;
        }
        pl_play_voice_at_frame(fighter, 0, 12);
        break;
    }
}

/* Plays the jump sound */
void snd_play_jump_se(char side, char kind)
{
    side &= 1;
    if (kind == 0) {
        snd_play_se(k_se_side[SE_JUMP] + side);
    } else {
        snd_play_se(k_se_side[SE_HIGH_JUMP] + side);
    }
}

/* Plays the high jump sound and the character voice */
void snd_play_high_jump_se(char side)
{
    side &= 1;
    snd_play_se(k_se_side[SE_HIGH_JUMP] + side);
    snd_play_se(k_se_char_voice[VOICE_HIGH_JUMP] + (g_players[side].chara << 9) + side);
}

/* Plays the throw sound for the normal or power form */
void snd_play_throw_start_se(char side)
{
    side &= 1;
    if (g_players[side].power_form == 0) {
        snd_play_se(k_se_side[SE_THROW] - side + 1);
    } else {
        snd_play_se(k_se_side[SE_POWER_THROW_A] + side);
        snd_play_se(k_se_side[SE_POWER_THROW_B] + side);
    }
}

/* Plays the hard impact sound of the floor type */
void snd_play_floor_impact_se(char side, char se_id)
{
    if ((unsigned char)se_id <= 5) {
        side &= 1;
        if (k_se_floor_impact[g_stage_id * 6 + se_id] != 0xffffff) {
            snd_play_se(k_se_floor_impact[g_stage_id * 6 + se_id] + side);
        }
    }
}

/* Plays the landing sound of the floor type */
void snd_play_floor_land_se(char side, char se_id)
{
    if ((unsigned char)se_id <= 5) {
        side &= 1;
        if (k_se_floor_land[g_stage_id * 6 + se_id] != 0xffffff) {
            snd_play_se(k_se_floor_land[g_stage_id * 6 + se_id] + side);
        }
    }
}

/* Plays the footstep sound of the floor type */
void snd_play_floor_footstep_se(char side, char se_id, char alt)
{
    if ((unsigned char)se_id <= 5) {
        side &= 1;
        if (k_se_floor_footstep[g_stage_id * 6 + se_id] != 0xffffff) {
            if (alt == 0) {
                snd_play_se(k_se_floor_footstep[g_stage_id * 6 + se_id] + side);
            } else {
                snd_play_se(k_se_floor_footstep[g_stage_id * 6 + se_id] + side + 0x10000);
            }
        }
    }
}

/* Plays the hop step sound of the floor type */
void snd_play_floor_step_se(char side, char se_id)
{
    if ((unsigned char)se_id <= 5) {
        side &= 1;
        if (k_se_floor_step[g_stage_id * 6 + se_id] != 0xffffff) {
            snd_play_se(k_se_floor_step[g_stage_id * 6 + se_id] + side);
        }
    }
}

/* Plays the sound of a fighter hitting a wall */
void snd_play_wall_hit_se(char side)
{
    side &= 1;
    snd_play_se(side + 0x502a9);
}

void snd_play_stage_obj_se(int unused, char side, char se_id)
{
    if ((unsigned char)se_id > 8) {
        return;
    }
    side &= 1;
    snd_play_se(k_se_stage_obj[se_id] + side);
}

/* Plays a sound of the ending scripts */
void snd_play_ending_se(char se_id)
{
    if ((unsigned char)se_id <= 19) {
        snd_play_se(k_se_ending[(unsigned char)se_id]);
    }
}

/* Plays a sound of the boss transformation event */
void snd_play_boss_event_se(char se_id)
{
    if ((unsigned char)se_id <= 7) {
        snd_play_se(k_se_boss_event[(unsigned char)se_id]);
    }
}

void snd_play_se_indexed(char se_id)
{
    if ((unsigned char)se_id <= 45) {
        snd_play_se(k_se_common[se_id]);
    }
}

/* Plays a sound of the attract demo */
void snd_play_attract_demo_se(char se_id)
{
    if ((unsigned char)se_id >= 3 && (unsigned char)se_id <= 7) {
        snd_play_se(k_se_attract_demo[se_id]);
    }
}

void snd_play_announcer(char side, char se_id)
{
    unsigned char index;

    side &= 1;
    index = side * 11 + se_id;
    if (index <= 24) {
        snd_play_se(k_se_announcer[index]);
    }
}

/* Plays a voice line of the ending script; `ending` says whose ending runs and picks the sound bank */
void snd_play_ending_voice(char ending, char voice_id)
{
    if (voice_id <= 15) {
        snd_play_se(k_se_ending_voice[voice_id] + (ending << 8));
    }
}

/* Sound test row INST: plays a music or instrument request 0-39 */
void snd_play_test_inst(char se_id)
{
    if ((unsigned char)se_id <= 39) {
        snd_play_se(k_se_test_inst[se_id]);
    }
}
