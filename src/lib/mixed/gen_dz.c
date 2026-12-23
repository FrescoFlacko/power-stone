/* Straight-line functions with calls and guards (batch gen_dz): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

struct o0_float { float v; };
struct o0_int { int v; };
struct o0_uint { unsigned int v; };
struct o10_float { char p[0x10]; float v; };
struct o10_uint { char p[0x10]; unsigned int v; };
struct o101_uchar { char p[0x101]; unsigned char v; };
struct o102_uchar { char p[0x102]; unsigned char v; };
struct o105_uchar { char p[0x105]; unsigned char v; };
struct o107_uchar { char p[0x107]; unsigned char v; };
struct o10B4_int { char p[0x10B4]; int v; };
struct o118_uint { char p[0x118]; unsigned int v; };
struct o14_float { char p[0x14]; float v; };
struct o14_uint { char p[0x14]; unsigned int v; };
struct o18_float { char p[0x18]; float v; };
struct o18_uint { char p[0x18]; unsigned int v; };
struct o1C_float { char p[0x1C]; float v; };
struct o1C_uint { char p[0x1C]; unsigned int v; };
struct o20_float { char p[0x20]; float v; };
struct o20_uint { char p[0x20]; unsigned int v; };
struct o24_float { char p[0x24]; float v; };
struct o24_uint { char p[0x24]; unsigned int v; };
struct o274_float { char p[0x274]; float v; };
struct o28_uchar { char p[0x28]; unsigned char v; };
struct o28_uint { char p[0x28]; unsigned int v; };
struct o2C_uint { char p[0x2C]; unsigned int v; };
struct o2E0_int { char p[0x2E0]; int v; };
struct o2E4_int { char p[0x2E4]; int v; };
struct o2E8_int { char p[0x2E8]; int v; };
struct o30_uint { char p[0x30]; unsigned int v; };
struct o34_uint { char p[0x34]; unsigned int v; };
struct o38_float { char p[0x38]; float v; };
struct o38_uint { char p[0x38]; unsigned int v; };
struct o3C_float { char p[0x3C]; float v; };
struct o4_float { char p[0x4]; float v; };
struct o4_int { char p[0x4]; int v; };
struct o4_uint { char p[0x4]; unsigned int v; };
struct o40_float { char p[0x40]; float v; };
struct o48_int { char p[0x48]; int v; };
struct o48_uint { char p[0x48]; unsigned int v; };
struct o50_float { char p[0x50]; float v; };
struct o54_float { char p[0x54]; float v; };
struct o58_float { char p[0x58]; float v; };
struct o58_int { char p[0x58]; int v; };
struct o710B_uchar { char p[0x710B]; unsigned char v; };
struct o710C_uchar { char p[0x710C]; unsigned char v; };
struct o71A8_uchar { char p[0x71A8]; unsigned char v; };
struct o71A9_uchar { char p[0x71A9]; unsigned char v; };
struct o7243_uchar { char p[0x7243]; unsigned char v; };
struct o8_float { char p[0x8]; float v; };
struct o8_int { char p[0x8]; int v; };
struct o8_uint { char p[0x8]; unsigned int v; };
struct o90_int { char p[0x90]; int v; };
struct oC_float { char p[0xC]; float v; };
struct oC_int { char p[0xC]; int v; };
struct oC_uint { char p[0xC]; unsigned int v; };
struct oEC_short { char p[0xEC]; short v; };
struct oEC_ushort { char p[0xEC]; unsigned short v; };
struct oEE_ushort { char p[0xEE]; unsigned short v; };
struct oF0_ushort { char p[0xF0]; unsigned short v; };
int pad_get_type(int);
int ui_draw_element_sprite(int);
int keycfg_menu_map_button_index(int, int);
float math_interval_overlap(float, float, float, float, float, float, float);
int hit_has_any_contact(int);
int ui_project_fighter_to_screen(int, int);
int fx_spawn_ayame_atk_glint(int, int);
int fx_spawn_with_params(int, float, float, float, float);
int fx_spawn_item_sparkle(int);
int fx_spawn_hit_effect(int, int, int, int, int, int, int, int, int, int, int, int);
int game_should_end_effects(void);
int obj_create(int, int, int);
int obj_destroy(int, int, int, int);
int obj_part_set_model(int, int, int);
int obj_part_set_model_with_pose(int, int, int);
int pl_mode01_03_enter(int);
int pl_mode04_enter(int);
int pl_mode05_enter(int);
int pl_mode06_enter(int);
int pl_mode07_enter(int);
int pl_mode10_alt_phase0(int);
int pl_mode10_alt_phase1(int);
int pl_mode10_alt_phase2(int);
int pl_mode10_enter(int);
int pl_mode08_enter(int);
int pl_mode09_enter(int, int, int, int);
int pl_mode11_enter(int);
int pl_mode12_enter(int);
int pl_mode13_enter(int);
int pl_mode14_enter(int);
int pl_mode15_enter(int, int, int);
int pl_jack_mode01_03_enter(int);
int pl_start_motion(int, int, int);
int pl_start_motion_owner(int, int, int);
int obj_place_linked_ahead(int, int, float);
int obj_set_record(int, int);
int pl_end_action_choose_state(int);
int snd_play_side_se(int, int);
int pl_get_part_by_type(int, int, int);
int attract_logo_screen_wait(void);
int nl_texture_slot_free(int);
float math_cos_angle16(int);
int math_rand_next(void);
float math_rand_float(void);
float math_sin_angle16(int);
int nlStoreMatrix(int);
int nlLoadMatrix(int);
int nlSelectMatrixStack(int);
int math_vec3_accumulate(int, int);
int _modls(void);
int _modlu(void);
extern int _quick_odd_mvn();
int res_texture_slot_tick_release(int);
int kmFreeTexture(int);
int mw_rna_stop_noop_hook(void);
int mwlRnaIsCopyEnd(int);
int mwlRnaAddWrPos(int);
int mwlRnaAddFlushPos(int);
int mwRnaSetTransSw(int, int);
int mwRnaSetPlaySw(int, int);
int mwlRnaAddRdPos(int);
int mwlRnaStartCopy(int);
int mwlRnaStartFlushCopy(int);
extern int mwRnaGetTransSw();
int mwRnaGetPlaySw(int);
int mpdrv_update_root(int, int, int, int);
int mpdrv_update_expansion(int, int, int, int, int);
extern void _builtin_ftrv(float *, float *);
extern void _builtin_prefetch(void *);
int gdFsGetLE4(int);
int gdFsGetTokenSize(int, int, int);
int gdFsMemcpy(int, int, int);
int gdFsReadWG(int, int, int);
int gdFsStrncmpi(int, int, int);
int kmiBGPlaneCountWords(int);
int kmiBGPlaneSetPCW(int, int, int);
int nlCalcPoint(int, int);
int nlInvertMatrix(int);
int thunk_math_mat_get_translate(int, int);
int pl_special_c_start(int a4);
int kmiProcessVertex_00(int a4);
int fx_spawn_01(int a4, int a5, int a6);
int fx_spawn_07(int a4, int a5, int a6);
int nl_display_strip_spd_ofst(int a4, int a5, int a6, int a7, float f4, float f5, float f6, float f7, float f8, float f9, float f10, float f11);
int gdFsSearchPath(int a4, int a5, int a6, int a7);
int ui_update_hud_transparency(void);
int fx_spawn_valgas_ground_flash(int a4, int a5);
int pl_weld_model_seams(int a4);
int menu_ui_task_07(int a4, int a5, int a6, int a7);
int stage_gimmick_10_update_flaps(int a4, int a5);
int nl_model_release_textures(int a4, int a5, int a6, int a7);
int mwlRnaExecSvrHndl(int a4, int a5, int a6, int a7);
int mpdrv_make_devicedata(int a4, int a5);
int keycfg_menu_tick_action_label(int a4);
int item_bomb_tick_free(int a4, int a5, int a6, int a7);
int fx_spawn_ryoma_spin_flash(int a4);
int pl_mode10_alt_update(int a4);
int pl_jack_state_enter(int a4, int a5, int a6, int a7);
int pl_ayame_attack_init(int a4, int a5, int a6, int a7);
int fx_update_01(int a4, int a5, int a6, int a7);
int fx_update_07(int a4, int a5, int a6, int a7);
int attract_screen_logo(void);
int ADX_DecodeMono2(int a4, int a5, int a6, int a7);
int hit_side_cylinder_box(int a4, int a5, float f4, float f5, float f6, float f7, float f8, float f9, float f10);
int kmiExecuteDMAChain(void);

int kmiProcessVertex_00(int a4)
{
    int stk[4];
    register int t3;
    register int t5;
    register int t31;

    *(unsigned int *)(((((int)stk + 0) + 0x4) + 0x0)) = (*(int *)((a4 + 0x0)));
    *(unsigned int *)((((((int)stk + 0) + 0x4) + 0x4) + 0x0)) = (*(int *)((a4 + 0x4)));
    *(unsigned int *)((((((int)stk + 0) + 0x4) + 0x8) + 0x0)) = (*(int *)((a4 + 0x8)));
    t3 = (((struct o4_int *)0xC81715C)->v);
    *(unsigned int *)(((int)stk + 0)) = ((((struct o8_int *)0xC81715C)->v));
    t5 = (((struct oC_int *)0xC81715C)->v);
    (((struct o0_uint *)0xC817064)->v) = t3;
    (((struct o4_uint *)0xC817064)->v) = (*(int *)(((int)stk + 0)));
    (((struct o8_uint *)0xC817064)->v) = t5;
    (((struct oC_uint *)0xC817064)->v) = (*(int *)(((*(int *)(((((int)stk + 0) + 0x4) + 0x0))) + 0x4)));
    (((struct o10_uint *)0xC817064)->v) = (*(int *)(((*(int *)(((((int)stk + 0) + 0x4) + 0x0))) + 0x8)));
    (((struct o14_uint *)0xC817064)->v) = (*(int *)(((*(int *)(((((int)stk + 0) + 0x4) + 0x0))) + 0xC)));
    (((struct o18_uint *)0xC817064)->v) = (*(int *)(((*(int *)(((((int)stk + 0) + 0x4) + 0x0))) + 0x18)));
    (((struct o1C_uint *)0xC817064)->v) = (*(int *)(((*(int *)((((((int)stk + 0) + 0x4) + 0x4) + 0x0))) + 0x4)));
    (((struct o20_uint *)0xC817064)->v) = (*(int *)(((*(int *)((((((int)stk + 0) + 0x4) + 0x4) + 0x0))) + 0x8)));
    (((struct o24_uint *)0xC817064)->v) = (*(int *)(((*(int *)((((((int)stk + 0) + 0x4) + 0x4) + 0x0))) + 0xC)));
    (((struct o28_uint *)0xC817064)->v) = (*(int *)(((*(int *)((((((int)stk + 0) + 0x4) + 0x4) + 0x0))) + 0x18)));
    (((struct o2C_uint *)0xC817064)->v) = (*(int *)(((*(int *)((((((int)stk + 0) + 0x4) + 0x8) + 0x0))) + 0x4)));
    (((struct o30_uint *)0xC817064)->v) = (*(int *)(((*(int *)((((((int)stk + 0) + 0x4) + 0x8) + 0x0))) + 0x8)));
    (((struct o34_uint *)0xC817064)->v) = (*(int *)(((*(int *)((((((int)stk + 0) + 0x4) + 0x8) + 0x0))) + 0xC)));
    (((struct o38_uint *)0xC817064)->v) = (*(int *)(((*(int *)((((((int)stk + 0) + 0x4) + 0x8) + 0x0))) + 0x18)));
    (((struct o0_uint *)0xC81715C)->v) = 0x3C;
    t31 = kmiBGPlaneCountWords(t3);
    kmiBGPlaneSetPCW(t31, 0x0, 0x0);
    (((struct o14_uint *)0xC81715C)->v) = (*(int *)(((*(int *)(((((int)stk + 0) + 0x4) + 0x0))) + 0xC)));
    return 0x0;
}

int gdFsSearchPath(int a4, int a5, int a6, int a7)
{
    int stk[6];

    register int R1;
    register int R2;
    register int R3;
    int R8;
    register int T_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register int v0_4;
    register int v0_5;
    register int v0_6;
    register int v0_7;
    register int v0_8;
    v0_6 = a4;
    v0_1 = a5;
    v0_0 = a6;
    v0_3 = a7;
    *(unsigned int *)(((int)stk + 8)) = v0_1;
    *(unsigned int *)(((int)stk + 16)) = v0_0;
    *(unsigned int *)(((int)stk + 20)) = 0x1;
    *(unsigned int *)(((int)stk + 12)) = 0x0;
    *(unsigned int *)(((int)stk + 0)) = (0x800 + v0_6);
    v0_5 = v0_6;
    v0_1 = (0x0);
    v0_2 = (0x1);
    v0_3 = ((v0_3 + 0x1));
    v0_4 = ((0x800 + v0_6));
    v0_6 = (0x0);
    R8 = (0x1);
    v0_5 = v0_5;
    L_C0FE694:;
    v0_6 = (v0_4);
    if (((unsigned int)v0_4 >= (unsigned int)(*(int *)(((int)stk + 0))))) goto L_C0FE6B2;
    if (((unsigned int)((((unsigned char)(*(signed char *)((v0_6 + 0x0))) + ((unsigned char)(*(signed char *)((v0_6 + 0x0))) & 0x1)) + 0x8) + v0_4) < (unsigned int)(*(int *)(((int)stk + 0))))) goto L_C0FE6DC;
    L_C0FE6B2:;
    gdFsMemcpy(v0_4, (v0_5 - ((v0_5 - v0_4) + 0x800)), ((v0_5 - v0_4) + 0x800));
    v0_7 = (gdFsReadWG((*(int *)(((int)stk + 8))), 0x1, v0_5)) != 0;
    v0_6 = ((v0_5 - ((v0_5 - v0_4) + 0x800)));
    if (v0_7) goto L_C0FE750;
    *(unsigned int *)(((int)stk + 8)) = ((*(int *)(((int)stk + 8))) + 0x1);
    v0_4 = (v0_6);
    L_C0FE6DC:;
    gdFsMemcpy((v0_6 + 0x6), (((int)stk + 0) + 0x4), 0x2);
    if (((unsigned short)(*(short *)(((int)stk + 4))) != (*(int *)(((int)stk + 20))))) goto L_C0FE734;
    if ((v0_2 == 1)) goto L_C0FE70E;
    if (((unsigned char)(*(signed char *)((v0_6 + 0x0))) != v0_1)) goto L_C0FE734;
    v0_7 = (gdFsStrncmpi((v0_6 + 0x8), v0_3, v0_1)) == 0;
    if (v0_7) goto L_C0FE734;
    L_C0FE70E:;
    *(unsigned int *)(((int)stk + 20)) = v0_2;
    v0_7 = (*(signed char *)(((v0_3 + v0_1) + 0x0))) != 0;
    v0_3 = ((v0_3 + v0_1));
    if (v0_7) goto L_C0FE724;
    v0_0 = ((gdFsGetLE4((v0_6 + 0x2))));
    L_C0FE752:;
    return v0_0;
    L_C0FE724:;
    if ((v0_2 == 1)) goto L_C0FE72C;
    v0_3 = ((v0_3 + 0x1));
    L_C0FE72C:;
    v0_1 = ((gdFsGetTokenSize(v0_3, 0xC15AF30, v0_0)));
    L_C0FE734:;
    v0_7 = *(signed char *)((v0_6 + 0x0));
    v0_8 = *(int *)(((int)stk + 12));
    *(unsigned int *)(((int)stk + 12)) = (v0_8 + ((((unsigned char)v0_7 & R8) + (unsigned char)v0_7) + 0x8));
    v0_2 = ((v0_2 + 0x1));
    v0_4 = ((v0_4 + ((((unsigned char)v0_7 & R8) + (unsigned char)v0_7) + 0x8)));
    v0_6 = ((unsigned char)v0_7);
    if (((int)(v0_8 + ((((unsigned char)v0_7 & R8) + (unsigned char)v0_7) + 0x8)) < (int)(*(int *)(((int)stk + 16))))) goto L_C0FE694;
    L_C0FE750:;
    v0_0 = (0x0);
    goto L_C0FE752;
}

int mwlRnaExecSvrHndl(int a4, int a5, int a6, int a7)
{
    int t0;
    int t1;
    register int t2;
    int t3;
    register int t4;
    register int t5;
    int t6;
    int t7;
    register int t8;

    t8 = ((int (*)(int, int, int, int))(mwRnaGetTransSw))(a4, a5, a6, a7);
    if ((t8 == 1) && (t0 = *(signed char *)((a4 + 0x5)), (unsigned char)t0 == 1)) {
        t0 = mwlRnaIsCopyEnd(a4);
        if (t0 == 1) {
            mwlRnaAddWrPos(a4);
            *(unsigned char *)((a4 + 0x5)) = 0x0;
        }
    }
    if ((unsigned char)(*(signed char *)((a4 + 0x6))) == 1) {
        t0 = *(int *)((a4 + 0x10));
        t8 = ((int (*)(int, int, int, int))((*(int *)(((*(int *)((t0 + 0x0))) + 0x24)))))(t0, 0x1, a6, a7);
        if ((int)t8 < (int)0x20) {
            mwRnaSetTransSw(a4, 0x0);
            *(unsigned char *)((a4 + 0x6)) = 0x0;
        }
    }
    t0 = mwRnaGetPlaySw(a4);
    if (t0 == 1) {
        mwlRnaAddRdPos(a4);
        t0 = ((int (*)(int))(mwRnaGetTransSw))(a4);
        if ((t0 == 0) && (t1 = *(int *)((a4 + 0x30)), t2 = (((struct o58_int *)(a4))->v), (int)t2 < (int)t1)) {
            if ((unsigned char)(*(signed char *)((a4 + 0x5))) == 1) {
                t0 = mwlRnaIsCopyEnd(a4);
                if (t0 == 1) {
                    mwlRnaAddFlushPos(a4);
                    *(unsigned char *)((a4 + 0x5)) = 0x0;
                }
            }
            if ((*(signed char *)((a4 + 0x5))) == 0) {
                mwlRnaStartFlushCopy(a4);
                *(unsigned char *)((a4 + 0x5)) = 0x1;
            }
        }
    }
    t0 = ((int (*)(int))(mwRnaGetTransSw))(a4);
    if ((t0 == 1) && (t3 = *(signed char *)((a4 + 0x5)), t3 == 0)) {
        mwlRnaStartCopy(a4);
        *(unsigned char *)((a4 + 0x5)) = 0x1;
    }
    if (((unsigned char)(*(signed char *)((a4 + 0x1))) == 5) && ((t4 = *(int *)((a4 + 0x3C)), t5 = (((struct o48_int *)(a4))->v), (int)t4 >= (int)t5) && (t6 = *(signed char *)((a4 + 0x7)), t6 == 0))) {
        mwRnaSetPlaySw(a4, 0x1);
        (((struct o48_uint *)(a4))->v) = 0x7FFFFFFF;
    }
    t0 = *(signed char *)((a4 + 0x1));
    if (((unsigned char)t0 == 6) && (t7 = *(int *)((a4 + 0x3C)), t7 == 0)) {
        mwRnaSetPlaySw(a4, 0x0);
        return mw_rna_stop_noop_hook();
    }
    return (unsigned char)t0;
}

int mpdrv_make_devicedata(int a4, int a5)
{
    register int t0;
    register int t1;
    register int t2;
    register int t3;
    register int t4;
    register int t5;

    t0 = *(int *)0xC843924;
    t1 = *(int *)0xC843924;
    t2 = *(int *)0xC843924;
    t3 = *(int *)0xC843924;
    t4 = (((struct o10B4_int *)(t3))->v);
    t5 = *(int *)(((a4 << 2) + ((t3 + 0xFE8) + (((((((-t4) + 0x1) << 1) + ((-t4) + 0x1)) << 2) << 2) << 1))));
    *(unsigned char *)((((t1 + 0x28) + (a4 * 0x2C)) + 0x1)) = (*(signed char *)((((t1 + 0x28) + (a4 * 0x2C)) + 0x0)));
    *(unsigned char *)((((t1 + 0x28) + (a4 * 0x2C)) + 0x5)) = (*(signed char *)((((t1 + 0x28) + (a4 * 0x2C)) + 0x4)));
    if ((*(int *)((((t1 + 0x28) + (a4 * 0x2C)) + 0x1C))) != 0) {
        *(unsigned int *)((((t1 + 0x28) + (a4 * 0x2C)) + 0x20)) = (*(int *)((((t1 + 0x28) + (a4 * 0x2C)) + 0x1C)));
        *(unsigned int *)((((t1 + 0x28) + (a4 * 0x2C)) + 0x1C)) = 0x0;
    }
    t3 = *(signed char *)((a4 + 0xC15B694));
    if ((unsigned char)(t3 & 0x1F) != 0) {
        t4 = (mpdrv_update_expansion((t3 & 0x1F), (((a5 << 2) << 1) + (t0 + 0x4)), ((t2 + 0x44C) + (a4 * 0x78)), ((t1 + 0x28) + (a4 * 0x2C)), (t5)));
    } else {
        t4 = (mpdrv_update_root(a5, ((t2 + 0x44C) + (a4 * 0x78)), ((t1 + 0x28) + (a4 * 0x2C)), t5));
    }
    if ((*(signed char *)((((t1 + 0x28) + (a4 * 0x2C)) + 0x7))) != 0) {
        t0 = *(int *)0xC843924;
        t2 = (((struct o10B4_int *)(t0))->v);
        *(unsigned int *)((((t1 + 0x28) + (a4 * 0x2C)) + 0x10)) = (*(int *)((((((((((-t2) + 0x1) << 1) + ((-t2) + 0x1)) << 2) << 2) << 1) + (t0 + 0xFE8)) + (a4 << 2))));
    }
    if ((*(signed char *)((((t1 + 0x28) + (a4 * 0x2C)) + 0xD))) != 0) {
        *(unsigned char *)((((t1 + 0x28) + (a4 * 0x2C)) + 0xC)) = 0x0;
        *(unsigned char *)((((t1 + 0x28) + (a4 * 0x2C)) + 0xD)) = 0x0;
    }
    *(unsigned char *)((((t1 + 0x28) + (a4 * 0x2C)) + 0xC)) = ((*(signed char *)((((t1 + 0x28) + (a4 * 0x2C)) + 0xC))) | (*(signed char *)((((t1 + 0x28) + (a4 * 0x2C)) + 0x2))));
    *(unsigned char *)((((t1 + 0x28) + (a4 * 0x2C)) + 0xC)) = ((*(signed char *)((((t1 + 0x28) + (a4 * 0x2C)) + 0xC))) | (*(signed char *)((((t1 + 0x28) + (a4 * 0x2C)) + 0x3))));
    return t4;
}

int ADX_DecodeMono2(int a4, int a5, int a6, int a7)
{
    int stk[9];
    register int t4;
    register int t5;
    register int t7;
    register int t8;
    register int t11;
    register int t12;
    register int t13;
    register int t14;
    register int t15;
    register int t20;
    register int t23;
    register int t24;
    register int t2;
    register int t3;
    register int t6;

    t8 = *(short *)((a7 + 0x0));
    *(unsigned int *)(((int)stk + 8)) = (a7 + 0x2);
    t7 = *(short *)(((a7 + 0x2) + 0x0));
    *(unsigned int *)(((int)stk + 0)) = 0x0;
    t4 = a6;
    t5 = a4;
    for (;;) {
        if ((int)(*(int *)(((int)stk + 0))) >= (int)a5) {
            *(unsigned short *)((a7 + 0x0)) = t8;
            *(unsigned short *)(((*(int *)(((int)stk + 8))) + 0x0)) = t7;
            t2 = a5;
            return t2;
        }
        t11 = *(short *)((t5 + 0x0));
        if ((0x8000 & (short)((unsigned char)((int)t11 >> 8) | ((t11 << 8) & 0xFFFFFF00))) != 0) {
            break;
        }
        t5 = (t5 + 0x2);
        t6 = 0x1FFF;
        t6 = (t6 & (short)((unsigned char)((int)t11 >> 8) | ((t11 << 8) & 0xFFFFFF00)));
        t6 = (t6 + 0x1);
        t12 = 0x0;
        for (;;) {
            t13 = *(signed char *)((t5 + 0x0));
            t5 = (t5 + 0x1);
            *(unsigned int *)(((int)stk + 4)) = t13;
            t2 = 0x28;
            t14 = *(short *)((((int)stk + 0) + t2));
            t2 = 0x2C;
            t15 = *(short *)((((int)stk + 0) + t2));
            if ((int)((((int)t13 >> 4) * t6) + ((int)((t14 * t8) + (t15 * t7)) >> 12)) > (int)0x7FFF) {
                *(unsigned short *)((t4 + 0x0)) = 0x7FFF;
            } else {
                if ((int)((((int)t13 >> 4) * t6) + ((int)((t14 * t8) + (t15 * t7)) >> 12)) < (int)0xFFFF8000) {
                    *(unsigned short *)((t4 + 0x0)) = 0xFFFF8000;
                } else {
                    *(unsigned short *)((t4 + 0x0)) = ((((int)t13 >> 4) * t6) + ((int)((t14 * t8) + (t15 * t7)) >> 12));
                }
            }
            t2 = (*(int *)(((int)stk + 4)));
            t20 = t8;
            t8 = (*(short *)((t4 + 0x0)));
            t4 = (t4 + 0x2);
            t2 = (t2 & 0xF);
            t7 = t2;
            t2 = 0xC15BB80;
            t7 = (t7 << 2);
            t7 = (*(int *)((t7 + t2)));
            t2 = 0x28;
            t23 = *(short *)((((int)stk + 0) + t2));
            t2 = 0x2C;
            t24 = *(short *)((((int)stk + 0) + t2));
            t7 = (t7 * t6);
            if ((int)(((int)((t23 * t8) + (t24 * t20)) >> 12) + t7) > (int)0x7FFF) {
                *(unsigned short *)((t4 + 0x0)) = 0x7FFF;
            } else {
                if ((int)(((int)((t23 * t8) + (t24 * t20)) >> 12) + t7) < (int)0xFFFF8000) {
                    *(unsigned short *)((t4 + 0x0)) = 0xFFFF8000;
                } else {
                    *(unsigned short *)((t4 + 0x0)) = (((int)((t23 * t8) + (t24 * t20)) >> 12) + t7);
                }
            }
            t7 = t8;
            t12 = (t12 + 0x2);
            t8 = (*(short *)((t4 + 0x0)));
            t4 = (t4 + 0x2);
            if ((int)t12 >= (int)0x20) {
                break;
            }
        }
        t3 = (*(int *)(((int)stk + 0)));
        t3 = (t3 + 0x1);
        *(unsigned int *)(((int)stk + 0)) = t3;
    }
    return (*(int *)(((int)stk + 0)));
}

int kmiExecuteDMAChain(void)
{
    register int t0;
    register int t1;
    register int t2;
    register int t3;

    t0 = (((struct o0_int *)0xC8426BC)->v);
    t1 = (((struct o4_int *)0xC8426BC)->v);
    *(unsigned int *)(((((t1 << 8) + 0xC8424A8) + (((t0 << 2) << 2) << 1)) + 0x18)) = ((*(int *)(((((t1 << 8) + 0xC8424A8) + (((t0 << 2) << 2) << 1)) + 0x18))) & 0xFFFFFFFC);
    t0 = 0x0;
    for (;;) {
        t1 = *(int *)((0xC8426B4 + (t0 << 2)));
        if (((*(int *)(((((t0 << 8) + 0xC8424A8) + (((t1 << 2) << 2) << 1)) + 0x18))) & 0x3) == 1) {
            break;
        }
        t0 = (t0 + 0x1);
        if ((unsigned int)t0 >= (unsigned int)0x2) {
            return 0x0;
        }
    }
    *(unsigned int *)(((((t0 << 8) + 0xC8424A8) + (((t1 << 2) << 2) << 1)) + 0x18)) = (((*(int *)(((((t0 << 8) + 0xC8424A8) + (((t1 << 2) << 2) << 1)) + 0x18))) & 0xFFFFFFFC) | 0x2);
    (((struct o0_uint *)0xFFA00020)->v) = (*(int *)(((((t0 << 8) + 0xC8424A8) + (((t1 << 2) << 2) << 1)) + 0x4)));
    (((struct o4_uint *)0xFFA00020)->v) = (((*(int *)(((((t0 << 8) + 0xC8424A8) + (((t1 << 2) << 2) << 1)) + 0xC))) + 0xF0000000) << 1);
    (((struct o8_uint *)0xFFA00020)->v) = ((unsigned int)((unsigned int)((unsigned int)(*(int *)(((((t0 << 8) + 0xC8424A8) + (((t1 << 2) << 2) << 1)) + 0x14))) >> 2) >> 2) >> 1);
    t2 = 0x241;
    if (((*(int *)(((((t0 << 8) + 0xC8424A8) + (((t1 << 2) << 2) << 1)) + 0x18))) & 4) == 0) {
        t2 = 0x2C1;
    }
    t3 = t2;
    if (((*(int *)(((((t0 << 8) + 0xC8424A8) + (((t1 << 2) << 2) << 1)) + 0x18))) & 16) != 0) {
        t3 = (t2 | 0x1000);
    }
    (((struct oC_uint *)0xFFA00020)->v) = t3;
    (((struct o0_uint *)0xA05F6800)->v) = (*(int *)(((((t0 << 8) + 0xC8424A8) + (((t1 << 2) << 2) << 1)) + 0xC)));
    (((struct o4_uint *)0xA05F6800)->v) = (*(int *)(((((t0 << 8) + 0xC8424A8) + (((t1 << 2) << 2) << 1)) + 0x14)));
    (((struct o8_uint *)0xA05F6800)->v) = 0x1;
    (((struct o0_uint *)0xC8426BC)->v) = t1;
    (((struct o4_uint *)0xC8426BC)->v) = t0;
    *(unsigned int *)((((t0 << 2) + 0xC8426B4) + 0x0)) = (((*(int *)((((t0 << 2) + 0xC8426B4) + 0x0))) + 0x1) & 0x7);
    return 0x1;
}
