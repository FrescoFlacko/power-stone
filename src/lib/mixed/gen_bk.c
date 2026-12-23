/* Straight-line functions with calls and guards (batch gen_bk): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

struct o0_int { int v; };
struct o0_short { short v; };
struct o0_uchar { unsigned char v; };
struct o0_uint { unsigned int v; };
struct o0_ushort { unsigned short v; };
struct o1_uchar { char p[0x1]; unsigned char v; };
struct o102_uchar { char p[0x102]; unsigned char v; };
struct o10E8_int { char p[0x10E8]; int v; };
struct o1C_float { char p[0x1C]; float v; };
struct o2_short { char p[0x2]; short v; };
struct o2_uchar { char p[0x2]; unsigned char v; };
struct o20_float { char p[0x20]; float v; };
struct o24_float { char p[0x24]; float v; };
struct o26_ushort { char p[0x26]; unsigned short v; };
struct o28_float { char p[0x28]; float v; };
struct o2E0_int { char p[0x2E0]; int v; };
struct o38_float { char p[0x38]; float v; };
struct o38_ushort { char p[0x38]; unsigned short v; };
struct o3C_float { char p[0x3C]; float v; };
struct o4_int { char p[0x4]; int v; };
struct o4_uint { char p[0x4]; unsigned int v; };
struct o4_ushort { char p[0x4]; unsigned short v; };
struct o40_float { char p[0x40]; float v; };
struct o44_float { char p[0x44]; float v; };
struct o48_float { char p[0x48]; float v; };
struct o4C_float { char p[0x4C]; float v; };
struct o5C_float { char p[0x5C]; float v; };
struct o6C_int { char p[0x6C]; int v; };
struct o71A8_uchar { char p[0x71A8]; unsigned char v; };
struct o71A9_uchar { char p[0x71A9]; unsigned char v; };
struct o71BA_uchar { char p[0x71BA]; unsigned char v; };
struct o71BC_uchar { char p[0x71BC]; unsigned char v; };
struct o71C8_int { char p[0x71C8]; int v; };
struct o721A_uchar { char p[0x721A]; unsigned char v; };
struct o7228_ushort { char p[0x7228]; unsigned short v; };
struct o8_int { char p[0x8]; int v; };
struct o8_uint { char p[0x8]; unsigned int v; };
struct oB_uchar { char p[0xB]; unsigned char v; };
struct oC_uchar { char p[0xC]; unsigned char v; };
struct oEC_short { char p[0xEC]; short v; };
struct oEC_ushort { char p[0xEC]; unsigned short v; };
struct oEE_short { char p[0xEE]; short v; };
struct oEE_ushort { char p[0xEE]; unsigned short v; };
int ADXCRS_Lock(void);
int ADXCRS_Unlock(void);
int ADXERR_CallErrFunc(int, ...);
int ADXSTM_OpenRange(int, int, int);
int keycfg_obj_in_mask(int);
extern int hit_get_capsule_entry();
int hit_offset_point_by_owner(int, int, int);
int fx_spawn_on_player_part(int, int, int, int, int, int, int, int);
int ai_clear_op_state(void);
int ai_script_branch(int, int);
int game_should_end_effects(void);
int obj_release(int);
int obj_destroy(int);
int pl_garuda_victim_phase0(int);
int pl_garuda_victim_phase1(int);
int pl_garuda_victim_phase2(int);
int pl_garuda_victim_phase3(int);
int pl_garuda_victim_phase4(int);
int pl_garuda_victim_phase5(int);
int pl_garuda_victim_phase6(int);
int pl_garuda_victim_phase8(int);
int pl_garuda_victim_phase9(int, int, int, int);
int obj_force_owner_state27(int, int);
int obj_set_owner_hit_record(int, int);
int pl_timer_disable(int);
int pl_start_motion(int, int, int);
int pl_step_motion(int);
int pl_step_motion_owner(int);
int pl_spawn_floor_impact(int);
int pl_mash_reduce_counter(int, int);
int pl_apply_velocity(int);
int pl_apply_acceleration(int);
int pl_apply_motion_translation(int);
int pl_landed(int);
int pl_start_idle_motion(int);
int pl_end_action_choose_state(int);
int pl_set_velocity_forward(int, int, float);
int pl_change_state(int, int, int, int);
int bgm_stop_streams(void);
int menu_stage_select_open(int);
int menu_stage_select_state_step(int, int, int, int);
int menu_stage_select_auto_next_step(int);
int fx_spark_pair_update_flash(int);
int cam_set_shake_ramp(int, int);
float math_signed_sqrt(float);
float math_cos_angle16(int);
float math_sin_angle16(int);
int snd_send_command(int);
int gdGdcReqDmaTrans(int, int);
int pdVibGetInfo(int, int);
int adxt_start_stm(int);
int ADXT_Stop(int, int, int, int);
int ADXF_GetFileRange(int, int, int, int);
int kmLoadTexture(int, int, int, int);
int syCacheOCBI(int, int);
int cache_purge_range(int, int);
int syChainDeleteHandler(int);
int kdRecvFrame(void);
int syBtCfgSet(int, int, int);
int SJMEM_Lock(void);
int SJMEM_Unlock(int, int);
extern int _builtin_tas(char *);
int gdFsClose(int);
int kdSetCallback(int, int, int);
int kdSetGetMediaInfoEx(int, int, int, int);
int mpdrv_dpf(int, int, int, int, int);
int mpdrv_set_allstatreq_ns(int);
int mpdrv_set_arctrl_ns(int, int);
int mpdrv_set_bread_ns(int, int, int, int, int);
int mpdrv_set_dkill_ns(int);
int mpdrv_set_dreq_ns(int);
int mpdrv_set_ft4ctrl_ns(int, int);
int mpdrv_set_getcond_ns(int, int);
int mpdrv_set_getlerr_ns(int, int, int, int, int);
int syCfgConvLang(int);
int syCfgGetDefaultLanguage(int, int);
int fx_tick_wangtang_trail_puff(int a4);
int pl_wangtang_special3_phase1(int a4);
int fx_update_spark_pair(int a4, int a5, int a6, int a7);
int pl_enter_state_38(int a4, int a5);
int gdFsFinishG(void);
int obj_release_all_but_class(int a4);
int pl_garuda_victim_phase7(int a4, int a5, int a6, int a7);
int pl_gunrock_mode04_phase2(int a4);
int pl_valgas_mode04_phase2(int a4);
int ADXT_StartAfs(int a4, int a5, int a6, int a7);
int kdSetBlockReadEx(int a4, int a5, int a6, int a7, int a8, int a9);
int kdSetGetLastErrorEx(int a4, int a5, int a6, int a7, int a8, int a9);
int hit_test_capsules_unused(int a4, int a5, int a6, int a7);
int pl_kraken_mode04_phase0(int a4);
int syCfgGetLanguage(int a4, int a5, int a6);
int pdVibEnumerateUnit(int a4, int a5, int a6);
int SJMEM_IsGetChunk(int a4, int a5, int a6, int a7);
int fx_tick_boss_spinning_debris(int a4);
int ai_op81_wait_while_target_busy(int a4);
int pl_wangtang_start_motion_fx_17(int a4);
int pl_hitreact_07_update(int a4, int a5, int a6, int a7);
int pl_state_idle_init(int a4, int a5);
int menu_stage_select_step_dispatch(int a4, int a5, int a6, int a7);
int nl_matrix_stack_drop(int a4);
int snd_set_master_volume(int a4, int a5);
int kdSetDeviceRequestEx(int a4, int a5, int a6, int a7);
int kdSetAllStatusRequestEx(int a4, int a5, int a6, int a7);
int kdSetGetConditionEx(int a4, int a5, int a6, int a7);
int kdSetDeviceKillEx(int a4, int a5, int a6, int a7);
int kdSetARControlEx(int a4, int a5, int a6, int a7);
int kdSetFT4ControlEx(int a4, int a5, int a6, int a7);
int pl_garuda_victim_dispatch(int a4, int a5, int a6, int a7);
int menu_stage_select_start_step(void);
int nl_texture_slot_load_data(int a4, int a5);
int ai_op84_get_held_item_kind(int a4);
int pl_gunrock_mode04_phase3(int a4);
int gdDcfTrans32_(int a4, int a5, int a6);
int ai_op65(void);
int ai_op43(int a4);
int keycfg_tick_type_panel(int a4);
int ai_op31_jump_if_reg_ne(int a4, int a5);
int ai_op29_jump_if_reg_le(int a4, int a5);
int ai_op_end_frame(void);
float ai_op16_get_dist_from_center(int a4);

int gdFsFinishG(void)
{
    register int t0;
    register int t1;
    register int t2;

    t0 = (((struct o4_int *)0xC346BD8)->v);
    if (t0 != 0) {
        t1 = (syChainDeleteHandler(t0));
    }
    t0 = (((struct o8_int *)0xC346BD8)->v);
    t2 = t1;
    if (t0 != 0) {
        t2 = (syChainDeleteHandler(t0));
    }
    (((struct o4_uint *)0xC346BD8)->v) = 0x0;
    (((struct o8_uint *)0xC346BD8)->v) = 0x0;
    t0 = t2;
    t1 = (((((struct o0_int *)0xC346BD8)->v)) + 0x1080);
    t2 = 0x0;
    for (;;) {
        if ((int)t2 >= (int)((*(int *)((((((struct o0_int *)0xC346BD8)->v)) + 0x0))) + 0x1)) {
            break;
        }
        t0 = (gdFsClose(t1));
        t2 = (t2 + 0x1);
        t1 = (t1 + 0x54);
    }
    (((struct o0_uint *)0xC346BD8)->v) = 0x0;
    return t0;
}

int ADXT_StartAfs(int a4, int a5, int a6, int a7)
{
    int stk[7];
    register int t8;

    *(unsigned int *)(((int)stk + 20)) = a5;
    *(unsigned int *)(((int)stk + 24)) = a6;
    ADXT_Stop(a4, a5, a6, a7);
    ADXCRS_Lock();
    ADXF_GetFileRange((*(int *)(((int)stk + 20))), (*(int *)(((int)stk + 24))), ((int)stk + 12), (((int)stk + 12) + 0x4));
    t8 = ADXSTM_OpenRange((*(int *)(((int)stk + 12))), (*(int *)(((int)stk + 16))), (*(int *)((a4 + 0x10))));
    *(unsigned int *)((a4 + 0x8)) = t8;
    if (t8 == 0) {
        ADXCRS_Unlock();
        *(int *)((int)stk + 8) = ((*(int *)(((int)stk + 24))));
        *(int *)((int)stk + 4) = ((*(int *)(((int)stk + 20))));
        *(int *)((int)stk + 0) = 0xC15A7D8;
        ADXERR_CallErrFunc(0xC15A7D8);
    } else {
        adxt_start_stm(a4);
    }
    return (ADXCRS_Unlock());
}

int kdSetBlockReadEx(int a4, int a5, int a6, int a7, int a8, int a9)
{
    register int t2;

    if (_builtin_tas((char *)(*(int *)0xC112F54)) == 0) {
        mpdrv_dpf(a4, a5, a6, a7, 0xC15B054);
        return 0xFFFFFFFE;
    }
    t2 = mpdrv_set_bread_ns(a4, a5, a6, a7, a8);
    if ((int)t2 > 0) {
        kdSetCallback(a4, a9, t2);
    }
    *(unsigned char *)(((*(int *)0xC112F54) + 0x0)) = 0x0;
    if (((((struct o10E8_int *)((*(int *)0xC843924)))->v)) != 0) {
        kdRecvFrame();
    }
    return t2;
}

int kdSetGetLastErrorEx(int a4, int a5, int a6, int a7, int a8, int a9)
{
    register int t2;

    if (_builtin_tas((char *)(*(int *)0xC112F54)) == 0) {
        mpdrv_dpf(a4, a5, a6, a7, 0xC15B054);
        return 0xFFFFFFFE;
    }
    t2 = mpdrv_set_getlerr_ns(a4, a5, a6, a7, a8);
    if ((int)t2 > 0) {
        kdSetCallback(a4, a9, t2);
    }
    *(unsigned char *)(((*(int *)0xC112F54) + 0x0)) = 0x0;
    if (((((struct o10E8_int *)((*(int *)0xC843924)))->v)) != 0) {
        kdRecvFrame();
    }
    return t2;
}

int syCfgGetLanguage(int a4, int a5, int a6)
{
    int stk[1];
    register int t0;
    register int t1;
    register int t3;

    if (a4 != 0) {
        *(unsigned int *)((a4 + 0x0)) = 0x0;
        t0 = *(int *)0xC346C14;
        if (t0 != 0) {
            t1 = syBtCfgSet(0x0, t0, a6);
            if (t1 == -1) {
                return 0xFFFFFFFF;
            }
            t3 = *(signed char *)0x8C00007D;
            if ((signed char)t3 == -1) {
                syCfgGetDefaultLanguage(((int)stk + 0), t3);
                if ((*(int *)(((int)stk + 0))) == -1) {
                    *(unsigned int *)((a4 + 0x0)) = 0x1;
                } else {
                    *(unsigned int *)((a4 + 0x0)) = (syCfgConvLang((*(int *)(((int)stk + 0)))));
                }
            } else {
                *(unsigned int *)((a4 + 0x0)) = (signed char)t3;
            }
            return 0x0;
        }
        return 0xFFFFFFFF;
    }
    return 0xFFFFFFFF;
}

int pdVibEnumerateUnit(int a4, int a5, int a6)
{
    register int t0;
    register int t1;

    t0 = 0xFFFFFFFF;
    if ((*(int *)((((a4 * 0x1C) + 0xC7FF2C8) + 0x0))) == 0) {
        *(unsigned int *)((((a4 * 0x1C) + 0xC7FF2C8) + 0x0)) = 0x1;
        *(unsigned int *)((((a4 * 0x1C) + 0xC7FF2C8) + 0x4)) = 0x0;
        *(unsigned int *)((((a4 * 0x1C) + 0xC7FF2C8) + 0x8)) = a6;
        *(unsigned int *)((((a4 * 0x1C) + 0xC7FF2C8) + 0xC)) = 0x0;
        *(unsigned int *)((((a4 * 0x1C) + 0xC7FF2C8) + 0x10)) = a5;
        *(unsigned int *)((((a4 * 0x1C) + 0xC7FF2C8) + 0x14)) = 0x1;
        t1 = pdVibGetInfo(a4, (((a4 * 0x1C) + 0xC7FF2C8) + 0x18));
        t0 = t1;
        if ((int)t1 >= 0) {
            t1 = kdSetGetMediaInfoEx(a4, 0x100, 0x1, 0xC0F4430);
            t0 = 0x0;
            if ((int)t1 < 0) {
                *(unsigned int *)((((a4 * 0x1C) + 0xC7FF2C8) + 0x0)) = 0x0;
                t0 = 0xFFFFFFFF;
            }
        }
    }
    return t0;
}

int SJMEM_IsGetChunk(int a4, int a5, int a6, int a7)
{
    register int t0;
    register int t1;
    register int t3;

    t0 = SJMEM_Lock();
    t1 = 0x0;
    if (a5 == 0) {
    } else {
        if (a5 == 1) {
            t1 = *(int *)((a4 + 0xC));
            t3 = a6;
            if ((int)t1 < (int)a6) {
                t3 = t1;
            }
            t1 = t3;
        } else {
            if ((*(int *)((a4 + 0x1C))) != 0) {
                t3 = ((int (*)(int, int, int, int))((*(int *)((a4 + 0x1C)))))((*(int *)((a4 + 0x20))), 0xFFFFFFFD, a6, a7);
            }
            t1 = 0x0;
        }
    }
    *(unsigned int *)((a7 + 0x0)) = t1;
    SJMEM_Unlock(a4, t0);
    return (((t1 == a6)) ? 1 : 0);
}

int nl_matrix_stack_drop(int a4)
{
    register int t0;
    register int t1;
    register int t3;
    register int t4;
    register int t6;

    t0 = (((struct o0_short *)0xC7FCCB4)->v);
    t1 = a4;
    if ((int)a4 <= 0) {
        t1 = 0x1;
    }
    t3 = (((struct o2_short *)0xC7FCCB4)->v);
    t4 = (t0 - t1);
    if ((int)t0 < (int)t1) {
        t4 = 0x0;
    }
    t6 = (((struct o4_int *)0xC7FCCB4)->v);
    (((struct o0_ushort *)0xC7FCCB4)->v) = t4;
    if ((int)t4 < (int)t3) {
        (((struct o8_uint *)0xC7FCCB4)->v) = (t6 + ((unsigned int)(t4 << 8) >> 2));
    }
    return ((((int)t0 >= (int)t1)) ? 1 : 0);
}

int snd_set_master_volume(int a4, int a5)
{
    register int t5;
    register int t0;

    t5 = 0xFFFFFFFE;
    if (a4 != 0xA3) {
    } else {
        t0 = snd_send_command((a4 + ((a5 & 0xF) << 16)));
        t5 = t0;
        if (t0 != 0) {
        } else {
            t5 = (snd_send_command(((a4 + ((a5 & 0xF) << 16)) + 0x100)));
        }
    }
    return t5;
}

int kdSetDeviceRequestEx(int a4, int a5, int a6, int a7)
{
    register int t2;

    if (_builtin_tas((char *)(*(int *)0xC112F54)) == 0) {
        mpdrv_dpf(a4, a5, a6, a7, 0xC15B054);
        return 0xFFFFFFFE;
    }
    t2 = mpdrv_set_dreq_ns(a4);
    if ((int)t2 > 0) {
        kdSetCallback(a4, a5, t2);
    }
    *(unsigned char *)(((*(int *)0xC112F54) + 0x0)) = 0x0;
    if (((((struct o10E8_int *)((*(int *)0xC843924)))->v)) != 0) {
        kdRecvFrame();
    }
    return t2;
}

int kdSetAllStatusRequestEx(int a4, int a5, int a6, int a7)
{
    register int t2;

    if (_builtin_tas((char *)(*(int *)0xC112F54)) == 0) {
        mpdrv_dpf(a4, a5, a6, a7, 0xC15B054);
        return 0xFFFFFFFE;
    }
    t2 = mpdrv_set_allstatreq_ns(a4);
    if ((int)t2 > 0) {
        kdSetCallback(a4, a5, t2);
    }
    *(unsigned char *)(((*(int *)0xC112F54) + 0x0)) = 0x0;
    if (((((struct o10E8_int *)((*(int *)0xC843924)))->v)) != 0) {
        kdRecvFrame();
    }
    return t2;
}

int kdSetGetConditionEx(int a4, int a5, int a6, int a7)
{
    register int t2;

    if (_builtin_tas((char *)(*(int *)0xC112F54)) == 0) {
        mpdrv_dpf(a4, a5, a6, a7, 0xC15B054);
        return 0xFFFFFFFE;
    }
    t2 = mpdrv_set_getcond_ns(a4, a5);
    if ((int)t2 > 0) {
        kdSetCallback(a4, a6, t2);
    }
    *(unsigned char *)(((*(int *)0xC112F54) + 0x0)) = 0x0;
    if (((((struct o10E8_int *)((*(int *)0xC843924)))->v)) != 0) {
        kdRecvFrame();
    }
    return t2;
}

int kdSetDeviceKillEx(int a4, int a5, int a6, int a7)
{
    register int t2;

    if (_builtin_tas((char *)(*(int *)0xC112F54)) == 0) {
        mpdrv_dpf(a4, a5, a6, a7, 0xC15B054);
        return 0xFFFFFFFE;
    }
    t2 = mpdrv_set_dkill_ns(a4);
    if ((int)t2 > 0) {
        kdSetCallback(a4, a5, t2);
    }
    *(unsigned char *)(((*(int *)0xC112F54) + 0x0)) = 0x0;
    if (((((struct o10E8_int *)((*(int *)0xC843924)))->v)) != 0) {
        kdRecvFrame();
    }
    return t2;
}

int kdSetARControlEx(int a4, int a5, int a6, int a7)
{
    register int t2;

    if (_builtin_tas((char *)(*(int *)0xC112F54)) == 0) {
        mpdrv_dpf(a4, a5, a6, a7, 0xC15B054);
        return 0xFFFFFFFE;
    }
    t2 = mpdrv_set_arctrl_ns(a4, a5);
    if ((int)t2 > 0) {
        kdSetCallback(a4, a6, t2);
    }
    *(unsigned char *)(((*(int *)0xC112F54) + 0x0)) = 0x0;
    if (((((struct o10E8_int *)((*(int *)0xC843924)))->v)) != 0) {
        kdRecvFrame();
    }
    return t2;
}

int kdSetFT4ControlEx(int a4, int a5, int a6, int a7)
{
    register int t2;

    if (_builtin_tas((char *)(*(int *)0xC112F54)) == 0) {
        mpdrv_dpf(a4, a5, a6, a7, 0xC15B054);
        return 0xFFFFFFFE;
    }
    t2 = mpdrv_set_ft4ctrl_ns(a4, a5);
    if ((int)t2 > 0) {
        kdSetCallback(a4, a6, t2);
    }
    *(unsigned char *)(((*(int *)0xC112F54) + 0x0)) = 0x0;
    if (((((struct o10E8_int *)((*(int *)0xC843924)))->v)) != 0) {
        kdRecvFrame();
    }
    return t2;
}

int gdDcfTrans32_(int a4, int a5, int a6)
{
    int stk[2];
    register int t0;

    *(unsigned int *)((((int)stk + 0) + 0x0)) = a5;
    *(unsigned int *)((((int)stk + 0) + 0x4)) = a6;
    t0 = gdGdcReqDmaTrans(a4, ((int)stk + 0));
    if ((t0 == 0) && (a6 != 0)) {
        if ((((int)a5 >> 28) & 0xF) != 10) {
            if ((0x1F & a5) == 0) {
                syCacheOCBI(a5, a6);
            } else {
                cache_purge_range(a5, a6);
            }
        }
    }
    return t0;
}

