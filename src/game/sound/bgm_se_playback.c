/* @unit 0c0a2eec-0c0a4030 -extra=a=400 -macsave=1 */
#define OWN_g_game_work
#define OWN_g_players
#define OWN_g_stage_id
#include "game/globals.h"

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

void snd_play_se(int cmd)
{
    if (g_game_work.demo_sound || !g_game_work.f23) {
        snd_send_command(cmd);
    }
}

void snd_play_se_raw(int cmd)
{
    snd_send_command(cmd);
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

void snd_stop_all_ports(void)
{
    snd_send_port_command(0, 0x300a0, 0);
}

void snd_stop_port(char port)
{
    snd_send_port_command(port, 0x1300a0, 0);
}

void snd_port_noop_hook(void)
{
}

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

void bgm_set_volume(char slot, char vol)
{
    register int n;

    if (vol != 0) {
        n = vol - 127;
        ADXT_SetOutVol(g_bgm_handles[slot], g_bgm_base_volume + n);
    } else {
        ADXT_SetOutVol(g_bgm_handles[slot], -960);
    }
}

void bgm_stop_slot(char slot)
{
    if (g_bgm_handles[slot] != 0 && ADXT_GetStat(g_bgm_handles[slot]) != 0) {
        ADXT_Stop(g_bgm_handles[slot]);
    }
}

void snd_set_output_mode(unsigned char on)
{
    if (on == 0) {
        snd_send_port_command(0, 0x900a0, 0);
        g_bgm_base_volume = -55;
    } else {
        snd_send_port_command(0, 0x800a0, 0);
        g_bgm_base_volume = -15;
    }
}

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

void bgm_unduck(void)
{
    if (ADXT_GetStat(g_bgm_handles[0]) != 0) {
        ADXT_SetOutVol(g_bgm_handles[0], g_bgm_duck_saved_vol[0]);
    }
    if (ADXT_GetStat(g_bgm_handles[1]) != 0) {
        ADXT_SetOutVol(g_bgm_handles[1], g_bgm_duck_saved_vol[1]);
    }
}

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

void res_load_select_sound_banks(void)
{
    snd_bank_unload(4);
    snd_bank_unload(3);
    snd_bank_unload(2);
    res_load_file_raw_c(200);
    {
        int r = snd_bank_load(0xcc00000, 2);
    }
}

void res_load_title_sound_noop(void)
{
}

void res_load_ending_sound_banks(char n)
{
    snd_bank_unload(4);
    snd_bank_unload(3);
    snd_bank_unload(2);
    res_load_file_raw_c(234);
    snd_bank_load(0xcc00000, 2);
    res_load_file_raw_c(k_snd_ending_bank_files[n]);
    {
        int r = snd_bank_load(0xcc00000, 3);
    }
}

void res_load_match_sound_banks(char stage, char a, char b)
{
    snd_bank_unload(4);
    snd_bank_unload(3);
    snd_bank_unload(2);
    if (g_game_work.region == 1 && g_game_work.f30 == 0) {
        res_load_file_raw_c(k_snd_char_bank_files_2p[a]);
    } else {
        res_load_file_raw_c(k_snd_char_bank_files_1p[a]);
    }
    snd_bank_load(0xcc00000, 2);
    if (g_game_work.region == 1 && g_game_work.f30 == 0) {
        res_load_file_raw_c(k_snd_char_bank_files_2p[b]);
    } else {
        res_load_file_raw_c(k_snd_char_bank_files_1p[b]);
    }
    snd_bank_load(0xcc00000, 3);
    res_load_file_raw_c(k_snd_stage_bank_files[stage]);
    {
        int r = snd_bank_load(0xcc00000, 4);
    }
}

void res_load_sound_test_bank(char n)
{
    snd_bank_unload(4);
    snd_bank_unload(3);
    snd_bank_unload(2);
    res_load_file_raw_c(k_snd_char_bank_files_1p[n]);
    {
        int r = snd_bank_load(0xcc00000, 2);
    }
}

void bgm_play_open(void)
{
    bgm_start_file(0, 257);
    if (g_7f2f0e) {
        ADXT_SetOutVol(g_bgm_handles[0], 70);
    } else {
        ADXT_SetOutVol(g_bgm_handles[0], 0);
    }
}

void bgm_play_demo_00(void)
{
    bgm_start_file(0, 258);
    ADXT_SetLpFlg(g_bgm_handles[0], 1);
}

void bgm_play_player_select(void)
{
    bgm_start_file(0, 259);
    ADXT_SetLpFlg(g_bgm_handles[0], 1);
}

void bgm_play_stage_select(void)
{
    bgm_start_file(0, 260);
    ADXT_SetLpFlg(g_bgm_handles[0], 1);
}

void bgm_play_vs(void)
{
    bgm_start_file(0, 261);
}

void bgm_play_here(void)
{
    bgm_start_file(0, 262);
    if (g_7f2f0e) {
        ADXT_SetOutVol(g_bgm_handles[0], -10);
    } else {
        ADXT_SetOutVol(g_bgm_handles[0], -10);
    }
}

void bgm_play_continue(void)
{
    bgm_start_file(0, 263);
    ADXT_SetLpFlg(g_bgm_handles[0], 1);
}

void bgm_play_game_over(void)
{
    bgm_start_file(0, 264);
    ADXT_SetLpFlg(g_bgm_handles[0], 1);
}

void bgm_play_rank(void)
{
    bgm_start_file(0, 265);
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
    bgm_start_file(0, 266);
    ADXT_SetLpFlg(g_bgm_handles[0], 1);
}

void bgm_play_hen_00(void)
{
    bgm_start_file(1, 279);
    ADXT_SetLpFlg(g_bgm_handles[1], 1);
}

void bgm_play_hen_01(void)
{
    bgm_start_file(1, 280);
    ADXT_SetLpFlg(g_bgm_handles[1], 1);
}

void bgm_play_demo_01(void)
{
    bgm_start_file(0, 267);
    if (g_7f2f0e) {
        ADXT_SetOutVol(g_bgm_handles[0], 65);
    } else {
        ADXT_SetOutVol(g_bgm_handles[0], -5);
    }
}

void bgm_play_capcom(void)
{
    bgm_start_file(0, 296);
}

void bgm_play_ending_start(void)
{
    bgm_start_file(0, 293);
    if (g_7f2f0e) {
        ADXT_SetOutVol(g_bgm_handles[0], 65);
    } else {
        ADXT_SetOutVol(g_bgm_handles[0], -5);
    }
}

void bgm_play_demo_w(void)
{
    bgm_start_file(1, 297);
    if (g_7f2f0e) {
        ADXT_SetOutVol(g_bgm_handles[1], 70);
    } else {
        ADXT_SetOutVol(g_bgm_handles[1], 0);
    }
}

void bgm_play_demo_e(void)
{
    bgm_start_file(1, 298);
    if (g_7f2f0e) {
        ADXT_SetOutVol(g_bgm_handles[1], 70);
    } else {
        ADXT_SetOutVol(g_bgm_handles[1], 0);
    }
}

void bgm_play_demo_m(void)
{
    bgm_start_file(1, 299);
    if (g_7f2f0e) {
        ADXT_SetOutVol(g_bgm_handles[1], 70);
    } else {
        ADXT_SetOutVol(g_bgm_handles[1], 0);
    }
}

void bgm_play_omake(void)
{
    bgm_start_file(0, 300);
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

void bgm_play_by_index(char n)
{
    if ((unsigned char)n <= 42) {
        bgm_start_file(0, g_bgm_by_index_tbl[(unsigned char)n]);
        if (g_7f2f0e) {
            ADXT_SetOutVol(g_bgm_handles[0], 45);
        } else {
            ADXT_SetOutVol(g_bgm_handles[0], -25);
        }
        ADXT_SetLpFlg(g_bgm_handles[0], 1);
    }
}

void snd_play_coin_se(void)
{
    snd_play_se_raw(425);
}

void snd_play_hit_se(char side, char id)
{
    if ((unsigned char)id > 10) {
        return;
    }
    side &= 1;
    snd_play_se(k_se_hit[id] + side);
}

void snd_block_se_noop(void)
{
}

void snd_play_side_se(char side, char id)
{
    if ((unsigned char)id > 79) {
        return;
    }
    if ((unsigned char)id >= 55 && (unsigned char)id <= 63) {
        return;
    }
    side &= 1;
    snd_play_se(k_se_side[id] + side);
}

void pl_play_side_se_at_frame(Fighter *p, unsigned char frame, char id)
{
    if (p->motion_frame == frame) {
        snd_play_side_se(p->slot, id);
    }
}

void pl_play_common_motion_sounds(Fighter *p)
{
    switch ((p->motion_bank << 8) + p->motion_id) {
    case 21:
    case 22:
    case 23:
    case 41:
        pl_play_side_se_at_frame(p, 0, 15);
        break;
    case 55:
        pl_play_side_se_at_frame(p, 0, 14);
        break;
    case 672:
        pl_play_side_se_at_frame(p, 0, 25);
        break;
    case 687:
        pl_play_side_se_at_frame(p, 10, 37);
        break;
    case 586:
        pl_play_side_se_at_frame(p, 3, 10);
        break;
    case 613:
        pl_play_side_se_at_frame(p, 9, 10);
        break;
    case 709:
        pl_play_side_se_at_frame(p, 9, 11);
        break;
    case 713:
        pl_play_side_se_at_frame(p, 10, 10);
        break;
    case 747:
        pl_play_side_se_at_frame(p, 5, 7);
        break;
    case 748:
        pl_play_side_se_at_frame(p, 8, 7);
        break;
    case 765:
        pl_play_side_se_at_frame(p, 10, 12);
        break;
    case 766:
        pl_play_side_se_at_frame(p, 13, 11);
        break;
    case 603:
        pl_play_side_se_at_frame(p, 5, 12);
        break;
    case 316:
        pl_play_side_se_at_frame(p, 11, 9);
        break;
    case 737:
        pl_play_side_se_at_frame(p, 7, 9);
        break;
    }
}

void snd_play_char_voice(Fighter *p, char id)
{
    if ((unsigned char)id > 63) {
        return;
    }
    if ((unsigned char)id >= 32 && (unsigned char)id <= 47) {
        return;
    }
    snd_play_se(k_se_char_voice[id] + (p->chara << 9) + p->slot);
}

void pl_play_voice_at_frame(Fighter *p, unsigned char frame, char id)
{
    if (p->hp >= 0 && p->motion_frame == frame) {
        snd_play_char_voice(p, id);
    }
}

void pl_play_common_motion_voices(Fighter *p)
{
    switch ((p->motion_bank << 8) + p->motion_id) {
    case 775:
        pl_play_voice_at_frame(p, 0, 1);
        break;
    case 83:
        pl_play_voice_at_frame(p, 0, 15);
        break;
    case 686:
        pl_play_voice_at_frame(p, 36, 14);
        break;
    case 688:
    case 692:
        if (p->hp < 0) {
            return;
        }
        pl_play_voice_at_frame(p, 0, 13);
        break;
    case 340:
        pl_play_voice_at_frame(p, 11, 8);
        break;
    case 747:
    case 748:
        pl_play_voice_at_frame(p, 16, 3);
        break;
    case 598:
    case 600:
        pl_play_voice_at_frame(p, 9, 3);
        break;
    case 709:
    case 713:
        pl_play_voice_at_frame(p, 4, 4);
        break;
    case 586:
    case 613:
        pl_play_voice_at_frame(p, 4, 5);
        break;
    case 755:
    case 756:
        pl_play_voice_at_frame(p, 22, 5);
        break;
    case 757:
    case 758:
        pl_play_voice_at_frame(p, 5, 5);
        break;
    case 765:
    case 766:
        pl_play_voice_at_frame(p, 10, 5);
        break;
    case 512:
    case 515:
    case 518:
    case 521:
    case 524:
    case 527:
    case 530:
    case 539:
    case 545:
    case 548:
    case 551:
    case 554:
    case 557:
    case 560:
    case 563:
    case 572:
    case 575:
    case 581:
    case 587:
    case 624:
    case 672:
    case 673:
    case 674:
    case 675:
    case 689:
    case 697:
    case 699:
    case 701:
    case 703:
        if (p->hp < 0) {
            return;
        }
        if ((unsigned int)(math_rand_float() * 255.0f) % 2 == 0) {
            pl_play_voice_at_frame(p, 0, 10);
        } else {
            pl_play_voice_at_frame(p, 0, 11);
        }
        break;
    case 608:
    case 620:
    case 628:
    case 640:
    case 664:
        if (p->hp < 0) {
            return;
        }
        pl_play_voice_at_frame(p, 0, 12);
        break;
    }
}

void snd_play_jump_se(char side, char kind)
{
    side &= 1;
    if (kind == 0) {
        snd_play_se(k_se_side[13] + side);
    } else {
        snd_play_se(k_se_side[15] + side);
    }
}

void snd_play_high_jump_se(char side)
{
    side &= 1;
    snd_play_se(k_se_side[15] + side);
    snd_play_se(k_se_char_voice[17] + (g_players[side].chara << 9) + side);
}

void snd_play_throw_start_se(char side)
{
    side &= 1;
    if (g_players[side].power_form == 0) {
        snd_play_se(k_se_side[24] - side + 1);
    } else {
        snd_play_se(k_se_side[42] + side);
        snd_play_se(k_se_side[43] + side);
    }
}

void snd_play_floor_impact_se(char side, char id)
{
    if ((unsigned char)id <= 5) {
        side &= 1;
        if (k_se_floor_impact[g_stage_id * 6 + id] != 0xffffff) {
            snd_play_se(k_se_floor_impact[g_stage_id * 6 + id] + side);
        }
    }
}

void snd_play_floor_land_se(char side, char id)
{
    if ((unsigned char)id <= 5) {
        side &= 1;
        if (k_se_floor_land[g_stage_id * 6 + id] != 0xffffff) {
            snd_play_se(k_se_floor_land[g_stage_id * 6 + id] + side);
        }
    }
}

void snd_play_floor_footstep_se(char side, char id, char alt)
{
    if ((unsigned char)id <= 5) {
        side &= 1;
        if (k_se_floor_footstep[g_stage_id * 6 + id] != 0xffffff) {
            if (alt == 0) {
                snd_play_se(k_se_floor_footstep[g_stage_id * 6 + id] + side);
            } else {
                snd_play_se(k_se_floor_footstep[g_stage_id * 6 + id] + side + 0x10000);
            }
        }
    }
}

void snd_play_floor_step_se(char side, char id)
{
    if ((unsigned char)id <= 5) {
        side &= 1;
        if (k_se_floor_step[g_stage_id * 6 + id] != 0xffffff) {
            snd_play_se(k_se_floor_step[g_stage_id * 6 + id] + side);
        }
    }
}

void snd_play_wall_hit_se(char side)
{
    side &= 1;
    snd_play_se(side + 0x502a9);
}

void snd_play_stage_obj_se(int unused, char side, char id)
{
    if ((unsigned char)id > 8) {
        return;
    }
    side &= 1;
    snd_play_se(k_se_stage_obj[id] + side);
}

void snd_play_ending_se(char id)
{
    if ((unsigned char)id <= 19) {
        snd_play_se(k_se_ending[(unsigned char)id]);
    }
}

void snd_play_boss_event_se(char id)
{
    if ((unsigned char)id <= 7) {
        snd_play_se(k_se_boss_event[(unsigned char)id]);
    }
}

void snd_play_se_indexed(char id)
{
    if ((unsigned char)id <= 45) {
        snd_play_se(k_se_common[id]);
    }
}

void snd_play_attract_demo_se(char id)
{
    if ((unsigned char)id >= 3 && (unsigned char)id <= 7) {
        snd_play_se(k_se_attract_demo[id]);
    }
}

void snd_play_announcer(char side, char id)
{
    unsigned char n;

    side &= 1;
    n = side * 11 + id;
    if (n <= 24) {
        snd_play_se(k_se_announcer[n]);
    }
}

void snd_play_ending_voice(char a, char b)
{
    if (b <= 15) {
        snd_play_se(k_se_ending_voice[b] + (a << 8));
    }
}

void snd_play_test_inst(char id)
{
    if ((unsigned char)id <= 39) {
        snd_play_se(k_se_test_inst[id]);
    }
}
