/* Straight-line functions with calls and guards (batch gen_h): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

struct o0_short {
    short v;
};
struct o0_uchar {
    unsigned char v;
};
struct o0_ushort {
    unsigned short v;
};
struct o1_uchar {
    char p[0x1];
    unsigned char v;
};
struct o10_float {
    char p[0x10];
    float v;
};
struct o106_uchar {
    char p[0x106];
    unsigned char v;
};
struct o13_float {
    char p[0x13];
    float v;
};
struct o14_float {
    char p[0x14];
    float v;
};
struct o18_float {
    char p[0x18];
    float v;
};
struct o1C_float {
    char p[0x1C];
    float v;
};
struct o2_uchar {
    char p[0x2];
    unsigned char v;
};
struct o20_float {
    char p[0x20];
    float v;
};
struct o24_float {
    char p[0x24];
    float v;
};
struct o248_uchar {
    char p[0x248];
    unsigned char v;
};
struct o24C_float {
    char p[0x24C];
    float v;
};
struct o250_float {
    char p[0x250];
    float v;
};
struct o254_float {
    char p[0x254];
    float v;
};
struct o258_float {
    char p[0x258];
    float v;
};
struct o25C_float {
    char p[0x25C];
    float v;
};
struct o264_ushort {
    char p[0x264];
    unsigned short v;
};
struct o266_ushort {
    char p[0x266];
    unsigned short v;
};
struct o268_ushort {
    char p[0x268];
    unsigned short v;
};
struct o26A_ushort {
    char p[0x26A];
    unsigned short v;
};
struct o26C_ushort {
    char p[0x26C];
    unsigned short v;
};
struct o26E_ushort {
    char p[0x26E];
    unsigned short v;
};
struct o28_float {
    char p[0x28];
    float v;
};
struct o2C_float {
    char p[0x2C];
    float v;
};
struct o2D4_float {
    char p[0x2D4];
    float v;
};
struct o2DC_int {
    char p[0x2DC];
    int v;
};
struct o30_float {
    char p[0x30];
    float v;
};
struct o34_float {
    char p[0x34];
    float v;
};
struct o38_float {
    char p[0x38];
    float v;
};
struct o3C_float {
    char p[0x3C];
    float v;
};
struct o4_float {
    char p[0x4];
    float v;
};
struct o4_uchar {
    char p[0x4];
    unsigned char v;
};
struct o4_ushort {
    char p[0x4];
    unsigned short v;
};
struct o44_uint {
    char p[0x44];
    unsigned int v;
};
struct o4F_uchar {
    char p[0x4F];
    unsigned char v;
};
struct o7_float {
    char p[0x7];
    float v;
};
struct o71D4_short {
    char p[0x71D4];
    short v;
};
struct o720C_short {
    char p[0x720C];
    short v;
};
struct o74_uchar {
    char p[0x74];
    unsigned char v;
};
struct o8_float {
    char p[0x8];
    float v;
};
struct oB_float {
    char p[0xB];
    float v;
};
struct oC_float {
    char p[0xC];
    float v;
};
struct oF_float {
    char p[0xF];
    float v;
};
struct oF8_int {
    char p[0xF8];
    int v;
};
int eyecatch_draw_tile(int);
int eyecatch_init_tiles(void);
extern int eyecatch_update_tiles();
int pause_menu_init_elements(void);
int pause_menu_update_elements(int, int, int);
int keycfg_menu_init_elements(int, int, int);
extern int keycfg_menu_update_elements();
int pause_menu_pad_pressed(int, int, int);
int keycfg_menu_check_trigger_pair(int);
int keycfg_menu_map_button_index(int, int);
int hit_is_within_range_of_owner(int, float);
int math_dir_xz_normalized(int, int, int, int, float, float, float, float);
float math_interval_overlap(float, float, float, float);
int snd_play_ending_se(int);
int snd_play_ending_voice(int, int);
int menu_set_next_cpu_opponent(int);
extern int _modls();
int _modlu(int);
int bgm_play_by_index(int);
int cam_reset_shake(int, int, int, int);
int ending_spawn_obj_t02(int);
int ending_spawn_obj_t03(int);
int ending_spawn_obj_t04(int);
int ending_spawn_obj_t06(int);
int ending_spawn_obj_t08(void);
int ending_spawn_obj_t0a(int);
int ending_spawn_obj_t0b(int);
int ending_spawn_obj_t0e(int);
int ending_spawn_obj_typed(int, int, int, int);
int game_reset_objects(void);
int hit_find_part_entry(int, int, int, int);
int hit_get_box_entry(int, int, int);
int hit_get_cylinder_entry(int, int, int);
int hit_get_sphere_entry(int, int, int);
int hit_load_box_world(int, int, int);
int hit_load_cylinder_world(int, int, int);
int hit_load_sphere_world(int, int, int);
float math_cos_angle16(int);
float math_rand_float(void);
float math_signed_sqrt(float);
float math_sin_angle16(int);
int menu_find_cursor_task(void);
int menu_ui_spawn_25(int, int, int);
int menu_ui_spawn_36(int);
int obj_step_pos_vel_acc(int);
int opt_reset_key_config(int);
int pl_angle_to_opponent(int);
int pl_stick_dir_angle(int);
int snd_play_side_se(int, int);
int thunk_math_mat_get_translate(int, int);
int pause_menu_update(int, int, int, int, float, float, float, float, float, float, float);
int hit_push_apart_box_sphere(int a4, int a5, int a6, int a7);
int pl_detect_special_input(int a4, int a5);
int hit_push_apart_cylinder_cylinder(int a4, int a5, int a6, int a7, float f4, float f5, float f6, float f7);
int game_record_round_result(void);
int hit_list_load_body_volumes(int a4);
int ending_exec_command(int a4, int a5, int a6, int a7);
int ui_update_gauge_shards(void);
int menu_stage_select_auto_next_step(int a4);
int eyecatch_tick_title_tile(int a4);
int eyecatch_update(int a4, int a5, int a6, int a7, float f4, float f5, float f6, float f7, float f8,
                 float f9, float f10);
int pl_apply_air_control(int a4);

int pause_menu_update(int a4, int a5, int a6, int a7, float f4, float f5, float f6, float f7,
                      float f8, float f9, float f10)
{
    int stk[7];

    register int R1;
    register int R2;
    register int R3;
    register int T_;
    register int v0_0;
    register int v0_1;
    register int v0_10;
    register int v0_11;
    register int v0_2;
    register int v0_3;
    register int v0_4;
    register int v0_5;
    register int v0_6;
    register int v0_7;
    register int v0_8;
    register int v0_9;
    v0_3 = a5;
    v0_4 = a6;
    *(unsigned int *)(((int)stk + 24)) = 0x0;
    v0_6 = *(signed char *)0xC362378;
    v0_9 = ((unsigned char)v0_6);
    v0_0 = (0x0);
    v0_5 = (0x1);
    v0_1 = (0xC362378);
    v0_2 = (0x2);
    if (((unsigned char)v0_6 == 0))
        goto L_C01D372;
    if ((v0_9 == 1))
        goto L_C01D3A6;
    if ((v0_9 != 2))
        goto L_C01D366;
L_C01D7D6:;
    *(unsigned int *)(((int)stk + 24)) = v0_5;
L_C01D7D8:;
    return (*(int *)(((int)stk + 24)));
L_C01D366:;
    if ((v0_9 != 3))
        goto L_C01D36E;
    *(unsigned int *)(((int)stk + 24)) = v0_2;
    goto L_C01D7D8;
L_C01D36E:;
    goto L_C01D7D6;
L_C01D3A6:;
    *(unsigned int *)((v0_1 + 0x10)) = (unsigned short)((*(int *)((v0_1 + 0x10))) + 0x5B0);
    v0_7 = *(signed char *)((v0_1 + 0x1));
    v0_9 = ((unsigned char)v0_7);
    v0_6 = (0xC0A3796);
    v0_6 = ((v0_1 + 0x2));
    if (((unsigned char)v0_7 == 0))
        goto L_C01D3D2;
    if ((v0_9 != 1))
        goto L_C01D3C6;
    v0_5 = *(signed char *)((v0_6 + 0x0));
    v0_9 = ((unsigned char)v0_5);
    if (((unsigned char)v0_5 == 0))
        goto L_C01D51E;
    if ((v0_9 == 1))
        goto L_C01D528;
L_C01D776:;
    v0_0 = ((int (*)(int, int, int, int, float, float, float, float, float, float, float))(
        keycfg_menu_update_elements))(v0_6, v0_3, v0_4, a7, f4, f5, f6, f7, f8, f9, f10);
    goto L_C01D7D8;
L_C01D528:;
    v0_7 = (v0_0);
    v0_8 = (0xC7F4750);
L_C01D76C:;
    if (((int)(signed char)v0_7 >= (int)v0_2))
        goto L_C01D776;
    v0_9 = (signed char)(pause_menu_pad_pressed(v0_7, 0x2, 0x20)) == 0;
    v0_5 = ((signed char)v0_7);
    if (v0_9)
        goto L_C01D564;
    snd_play_side_se(0x0, 0x4B);
    *(unsigned char *)((((v0_1 + 0x8) + v0_5) + 0x0)) =
        ((*(signed char *)((((v0_1 + 0x8) + v0_5) + 0x0))) + 0x1);
    *(unsigned char *)((((v0_1 + 0x8) + v0_5) + 0x0)) =
        ((int)((int)(*(signed char *)((((v0_1 + 0x8) + v0_5) + 0x0))) % (int)0x8));
    v0_6 = (((v0_1 + 0x8) + v0_5));
L_C01D6DC:;
    v0_9 = (signed char)(pause_menu_pad_pressed(v0_7, 0x2, 0x8)) != 0;
    if (v0_9)
        goto L_C01D6F8;
    v0_9 = (signed char)(pause_menu_pad_pressed(v0_7, 0x2, 0x4)) == 0;
    if (v0_9)
        goto L_C01D76A;
L_C01D6F8:;
    v0_6 = *(signed char *)((v0_5 + (v0_1 + 0x8)));
    v0_9 = (v0_6);
    if ((v0_6 != 7))
        goto L_C01D728;
    snd_play_side_se(0x0, 0x4D);
    *(unsigned char *)((v0_1 + 0x2)) = v0_0;
    *(unsigned char *)((v0_1 + 0x1)) = v0_0;
    *(unsigned char *)((v0_1 + 0x5)) = v0_0;
    v0_6 = (v0_1);
L_C01D76A:;
    v0_7 = ((v0_7 + 0x1));
    goto L_C01D76C;
L_C01D728:;
    if ((v0_9 != 6))
        goto L_C01D748;
    snd_play_side_se(0x0, 0x4D);
    v0_6 = opt_reset_key_config((signed char)v0_7);
    *(unsigned char *)((((v0_1 + 0x8) + v0_5) + 0x0)) =
        ((*(signed char *)((((v0_1 + 0x8) + v0_5) + 0x0))) + 0x1);
    v0_9 = (v0_6);
L_C01D75A:;
    *(unsigned char *)((((v0_1 + 0x8) + v0_5) + 0x0)) =
        ((int)((int)(*(signed char *)((((v0_1 + 0x8) + v0_5) + 0x0))) % (int)0x8));
    v0_6 = (((v0_1 + 0x8) + v0_5));
    goto L_C01D76A;
L_C01D748:;
    v0_6 = snd_play_side_se(0x0, 0x4B);
    *(unsigned char *)((((v0_1 + 0x8) + v0_5) + 0x0)) =
        ((*(signed char *)((((v0_1 + 0x8) + v0_5) + 0x0))) + 0x1);
    v0_9 = (v0_6);
    goto L_C01D75A;
L_C01D564:;
    v0_9 = (signed char)(pause_menu_pad_pressed(v0_7, 0x2, 0x10)) == 0;
    if (v0_9)
        goto L_C01D5B4;
    snd_play_side_se(0x0, 0x4B);
    *(unsigned char *)((((v0_1 + 0x8) + v0_5) + 0x0)) =
        ((*(signed char *)((((v0_1 + 0x8) + v0_5) + 0x0))) - 1);
    if (((int)(*(signed char *)((((v0_1 + 0x8) + v0_5) + 0x0))) < 0))
        goto L_C01D596;
    goto L_C01D6DC;
L_C01D596:;
    *(unsigned char *)((((v0_1 + 0x8) + v0_5) + 0x0)) = 0x7;
    goto L_C01D6DC;
L_C01D5B4:;
    if (((int)(*(signed char *)((((v0_1 + 0x8) + v0_5) + 0x0))) < (int)0x6))
        goto L_C01D5C6;
    goto L_C01D6DC;
L_C01D5C6:;
    *(unsigned int *)(((int)stk + 8)) = (((signed char)v0_7 << 2) << 1);
    v0_9 = (signed char)(pause_menu_pad_pressed(v0_7, 0x2, 0x80)) == 0;
    if (v0_9)
        goto L_C01D658;
    snd_play_side_se(0x0, 0x4C);
    v0_9 = *(int *)(((int)stk + 8));
    *(int *)((int)stk + 4) = ((v0_8 + 0x1D) + v0_9);
    v0_10 = keycfg_menu_map_button_index(v0_7, (*(signed char *)((((v0_1 + 0x8) + v0_5) + 0x0))));
    *(unsigned char *)((((signed char)v0_10 + ((v0_8 + 0x1D) + v0_9)) + 0x0)) =
        ((*(signed char *)((((signed char)v0_10 + ((v0_8 + 0x1D) + v0_9)) + 0x0))) + 0x1);
    v0_9 = *(int *)(((int)stk + 8));
    *(int *)((int)stk + 4) = ((v0_8 + 0x1D) + v0_9);
    v0_10 = keycfg_menu_map_button_index(v0_7, (*(signed char *)((((v0_1 + 0x8) + v0_5) + 0x0))));
    *(int *)((int)stk + 4) = ((signed char)v0_10 + ((v0_8 + 0x1D) + v0_9));
    v0_11 = *(int *)(((int)stk + 8));
    *(int *)((int)stk + 0) = ((v0_8 + 0x1D) + v0_11);
    *(unsigned char *)((((signed char)v0_10 + ((v0_8 + 0x1D) + v0_9)) + 0x0)) =
        ((int)((int)(*(
                   signed char *)((((signed char)(keycfg_menu_map_button_index(
                                        v0_7, (*(signed char *)((((v0_1 + 0x8) + v0_5) + 0x0))))) +
                                    ((v0_8 + 0x1D) + v0_11)) +
                                   0x0))) %
               (int)0x9));
    goto L_C01D6DC;
L_C01D658:;
    v0_9 = (signed char)(pause_menu_pad_pressed(v0_7, 0x2, 0x40)) == 0;
    if (v0_9)
        goto L_C01D6DC;
    snd_play_side_se(0x0, 0x4C);
    v0_9 = *(int *)(((int)stk + 8));
    *(int *)((int)stk + 4) = ((v0_8 + 0x1D) + v0_9);
    v0_10 = keycfg_menu_map_button_index(v0_7, (*(signed char *)((((v0_1 + 0x8) + v0_5) + 0x0))));
    *(unsigned char *)((((signed char)v0_10 + ((v0_8 + 0x1D) + v0_9)) + 0x0)) =
        ((*(signed char *)((((signed char)v0_10 + ((v0_8 + 0x1D) + v0_9)) + 0x0))) - 1);
    v0_9 = *(int *)(((int)stk + 8));
    *(int *)((int)stk + 4) = ((v0_8 + 0x1D) + v0_9);
    v0_9 =
        (int)(*(signed char *)((
            ((signed char)(keycfg_menu_map_button_index(v0_7, (*(signed char *)((((v0_1 + 0x8) + v0_5) + 0x0))))) +
             ((v0_8 + 0x1D) + v0_9)) +
            0x0))) >= 0;
    if (v0_9)
        goto L_C01D6DC;
    v0_9 = *(int *)(((int)stk + 8));
    *(int *)((int)stk + 4) = ((v0_8 + 0x1D) + v0_9);
    *(unsigned char *)((
        ((signed char)(keycfg_menu_map_button_index(v0_7, (*(signed char *)((((v0_1 + 0x8) + v0_5) + 0x0))))) +
         ((v0_8 + 0x1D) + v0_9)) +
        0x0)) = 0x8;
    goto L_C01D6DC;
L_C01D51E:;
    keycfg_menu_init_elements(v0_6, v0_3, v0_4);
    *(unsigned char *)((v0_1 + 0x2)) = ((*(signed char *)((v0_1 + 0x2))) + 0x1);
    goto L_C01D528;
L_C01D3C6:;
    if ((v0_9 != 2))
        goto L_C01D3CE;
    v0_3 = (signed char)(pause_menu_pad_pressed((*(signed char *)((v0_1 + 0x6))), 0x2, 0x8)) == 0;
    if (v0_3)
        goto L_C01D79A;
    *(unsigned char *)((v0_1 + 0x0)) = v0_2;
    *(unsigned char *)((v0_1 + 0x1)) = v0_0;
    *(unsigned char *)((v0_1 + 0x4)) = v0_0;
    goto L_C01D7D6;
L_C01D79A:;
    v0_2 = (signed char)(keycfg_menu_check_trigger_pair((*(signed char *)((v0_1 + 0x6))))) == 0;
    if (v0_2)
        goto L_C01D7D8;
    *(unsigned char *)((v0_1 + 0x2)) = v0_0;
    *(unsigned char *)((v0_1 + 0x1)) = v0_0;
    *(unsigned char *)((v0_1 + 0x5)) = v0_0;
    *(unsigned char *)((v0_1 + 0x4)) = v0_5;
    *(unsigned int *)(((int)stk + 12)) = (v0_1 + 0xA);
    *(unsigned char *)((((v0_1 + 0xA) + 0x2) + 0x1)) = v0_0;
    *(unsigned char *)((((v0_1 + 0xA) + 0x2) + 0x0)) = v0_0;
    *(unsigned char *)(((v0_1 + 0xA) + 0x1)) = v0_0;
    *(unsigned char *)(((v0_1 + 0xA) + 0x0)) = v0_0;
    goto L_C01D7D8;
L_C01D3CE:;
    goto L_C01D7D8;
L_C01D3D2:;
    v0_7 = *(signed char *)((v0_6 + 0x0));
    v0_9 = ((unsigned char)v0_7);
    if (((unsigned char)v0_7 == 0))
        goto L_C01D3E2;
    if ((v0_9 == 1))
        goto L_C01D3EC;
L_C01D506:;
    pause_menu_update_elements(v0_6, v0_3, v0_4);
    goto L_C01D7D8;
L_C01D3EC:;
    v0_7 = (signed char)(pause_menu_pad_pressed((*(signed char *)((v0_1 + 0x6))), 0x2, 0x20)) == 0;
    if (v0_7)
        goto L_C01D42C;
    *(unsigned char *)((v0_1 + 0x7)) = ((*(signed char *)((v0_1 + 0x7))) + 0x1);
    snd_play_side_se(0x0, 0x4B);
    *(unsigned char *)((v0_1 + 0x7)) = ((int)((int)(*(signed char *)((v0_1 + 0x7))) % (int)0x3));
L_C01D456:;
    v0_7 = (signed char)(pause_menu_pad_pressed((*(signed char *)((v0_1 + 0x6))), 0x2, 0x8)) != 0;
    if (v0_7)
        goto L_C01D4B8;
    v0_7 = (signed char)(pause_menu_pad_pressed((*(signed char *)((v0_1 + 0x6))), 0x2, 0x4)) == 0;
    if (v0_7)
        goto L_C01D4C8;
    v0_7 = *(signed char *)((v0_1 + 0x7));
    v0_9 = (v0_7);
    if ((v0_7 == 0))
        goto L_C01D4B8;
    if ((v0_9 == 1))
        goto L_C01D48C;
    if (!((v0_9 == 2)))
        goto L_C01D4B8;
    *(unsigned char *)((v0_1 + 0x0)) = 0x3;
    *(unsigned char *)((v0_1 + 0x1)) = v0_0;
    *(unsigned char *)((v0_1 + 0x2)) = v0_0;
    *(unsigned char *)((v0_1 + 0x4)) = v0_0;
    *(unsigned int *)(((int)stk + 24)) = v0_2;
    goto L_C01D506;
L_C01D4B8:;
    *(unsigned char *)((v0_1 + 0x0)) = v0_2;
    *(unsigned char *)((v0_1 + 0x1)) = v0_0;
    *(unsigned char *)((v0_1 + 0x2)) = v0_0;
    *(unsigned char *)((v0_1 + 0x4)) = v0_0;
    *(unsigned int *)(((int)stk + 24)) = v0_5;
    goto L_C01D506;
L_C01D48C:;
    snd_play_side_se(0x0, 0x4D);
    *(unsigned char *)((v0_1 + 0x1)) = v0_5;
    *(unsigned char *)((v0_1 + 0x2)) = v0_0;
    *(unsigned char *)((v0_1 + 0x5)) = v0_5;
    goto L_C01D506;
L_C01D4C8:;
    v0_5 = (signed char)(keycfg_menu_check_trigger_pair((*(signed char *)((v0_1 + 0x6))))) == 0;
    if (v0_5)
        goto L_C01D506;
    *(unsigned char *)((v0_1 + 0x1)) = v0_2;
    *(unsigned char *)((v0_1 + 0x2)) = v0_0;
    *(unsigned char *)((v0_1 + 0x5)) = v0_2;
    *(unsigned char *)((v0_1 + 0x4)) = v0_0;
    *(unsigned int *)(((int)stk + 16)) = (v0_1 + 0xA);
    *(unsigned char *)((((v0_1 + 0xA) + 0x2) + 0x1)) = v0_0;
    *(unsigned char *)((((v0_1 + 0xA) + 0x2) + 0x0)) = v0_0;
    *(unsigned char *)(((v0_1 + 0xA) + 0x1)) = v0_0;
    *(unsigned char *)(((v0_1 + 0xA) + 0x0)) = v0_0;
    v0_6 = (((v0_1 + 0xA) + 0x2));
    v0_3 = ((v0_1 + 0xA));
    v0_4 = ((v0_1 + 0xA));
    goto L_C01D506;
L_C01D42C:;
    v0_7 = (signed char)(pause_menu_pad_pressed((*(signed char *)((v0_1 + 0x6))), 0x2, 0x10)) == 0;
    if (v0_7)
        goto L_C01D456;
    *(unsigned char *)((v0_1 + 0x7)) = ((*(signed char *)((v0_1 + 0x7))) - 1);
    snd_play_side_se(0x0, 0x4B);
    if (((int)(*(signed char *)((v0_1 + 0x7))) >= 0))
        goto L_C01D456;
    *(unsigned char *)((v0_1 + 0x7)) = v0_2;
    goto L_C01D456;
L_C01D3E2:;
    pause_menu_init_elements();
    *(unsigned char *)((v0_1 + 0x2)) = ((*(signed char *)((v0_1 + 0x2))) + 0x1);
    goto L_C01D3EC;
L_C01D372:;
    *(unsigned char *)((v0_1 + 0x4)) = v0_5;
    *(unsigned char *)((v0_1 + 0x5)) = v0_0;
    *(unsigned char *)((v0_1 + 0x7)) = v0_0;
    *(unsigned char *)((v0_1 + 0x8)) = 0x7;
    *(unsigned char *)((v0_1 + 0x9)) = 0x7;
    *(unsigned int *)(((int)stk + 20)) = (v0_1 + 0xA);
    *(unsigned char *)((((v0_1 + 0xA) + 0x2) + 0x1)) = v0_0;
    *(unsigned char *)((((v0_1 + 0xA) + 0x2) + 0x0)) = v0_0;
    *(unsigned char *)(((v0_1 + 0xA) + 0x1)) = v0_0;
    *(unsigned char *)(((v0_1 + 0xA) + 0x0)) = v0_0;
    *(unsigned int *)((v0_1 + 0x10)) = v0_0;
    *(unsigned char *)((v0_1 + 0x0)) = ((*(signed char *)((v0_1 + 0x0))) + 0x1);
    v0_3 = (((v0_1 + 0xA) + 0x2));
    v0_4 = ((v0_1 + 0xA));
    goto L_C01D3A6;
}

int hit_push_apart_box_sphere(int a4, int a5, int a6, int a7)
{
    int stk[6];

    register int R1;
    register int R2;
    register int R3;
    register float F7;
    register int T_;
    register int FPUL_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register int v0_4;
    register int v0_5;
    register int v0_6;
    register int v0_7;
    register int v0_8;
    register int v0_9;
    register float w0_0;
    register float w0_1;
    register float w0_2;
    register float w0_3;
    register float w0_4;
    register float w0_5;
    v0_9 = a4;
    v0_6 = a5;
    v0_7 = a6;
    v0_8 = a7;
    w0_4 = *(float *)((v0_7 + 0x0));
    w0_5 = *(float *)((v0_8 + 0x0));
    v0_2 = (0xC);
    v0_4 = (v0_8);
    v0_5 = (v0_7);
    v0_3 = (v0_9);
    v0_1 = (v0_6);
    v0_0 = ((((int)stk + 0) + 0xC));
    w0_2 = (0.0f);
    w0_3 = ((((((struct oC_float *)(v0_7))->v)) + ((((struct oC_float *)(v0_8))->v))));
    w0_0 = ((w0_4 - w0_5));
    w0_1 = (w0_5);
    w0_2 = (w0_4);
    if ((!(0.0f > (w0_4 - w0_5))))
        goto L_C021E56;
    w0_1 = ((w0_1 - w0_2));
L_C021E58:;
    *(float *)((v0_0 + 0x0)) = (w0_3 - w0_1);
    w0_4 = (((struct o8_float *)(v0_5))->v);
    w0_5 = (((struct o8_float *)(v0_4))->v);
    w0_0 = (((((struct o14_float *)(v0_5))->v)) + (*(float *)((v0_4 + v0_2))));
    v0_2 = (0x8);
    w0_3 = w0_0;
    w0_0 = (w0_5);
    w0_1 = ((w0_4 - w0_5));
    w0_2 = (w0_4);
    if ((!(0.0f > (w0_4 - w0_5))))
        goto L_C021E7A;
    w0_1 = ((w0_0 - w0_2));
L_C021E7C:;
    *(float *)((v0_0 + v0_2)) = (w0_3 - w0_1);
    w0_4 = (((struct o4_float *)(v0_5))->v);
    w0_5 = (((struct o4_float *)(v0_4))->v);
    v0_2 = (0x4);
    w0_3 = ((((((struct o10_float *)(v0_5))->v)) + ((((struct oC_float *)(v0_4))->v))));
    w0_0 = ((w0_4 - w0_5));
    w0_1 = (w0_4);
    w0_2 = (w0_5);
    if ((!(0.0f > (w0_4 - w0_5))))
        goto L_C021EA4;
    w0_1 = ((w0_2 - w0_1));
L_C021EA6:;
    *(float *)((v0_0 + v0_2)) = (w0_3 - w0_1);
    w0_1 = (0.0f);
    if (!((!(0.0f > (*(float *)((v0_0 + 0x0)))))))
        goto L_C022210;
    if ((!(w0_1 > ((((struct o8_float *)(v0_0))->v)))))
        goto L_C021EC2;
    goto L_C022210;
L_C022210:;
    v0_2 = (0x0);
L_C022212:;
    return v0_2;
L_C021EC2:;
    if ((!(0.0f > ((((struct o4_float *)(v0_0))->v)))))
        goto L_C021ED0;
    goto L_C022210;
L_C021ED0:;
    v0_2 = *(signed char *)((v0_3 + 0x2D9));
    v0_9 = (v0_2);
    if (!(((signed char)v0_2 != 2)))
        goto L_C02220C;
    if (((*(signed char *)((v0_1 + 0x2D9))) != 2))
        goto L_C021EEA;
    goto L_C02220C;
L_C02220C:;
    v0_2 = (0x1);
    goto L_C022212;
L_C021EEA:;
    if (((signed char)v0_9 == 0))
        goto L_C021EFC;
    if (((*(signed char *)((v0_1 + 0x2D9))) == 0))
        goto L_C021EFC;
    goto L_C02220C;
L_C021EFC:;
    math_dir_xz_normalized(((int)stk + 0), v0_6, v0_7, v0_8, (*(float *)((v0_5 + 0x0))),
                           ((((struct o8_float *)(v0_5))->v)), (*(float *)((v0_4 + 0x0))),
                           ((((struct o8_float *)(v0_4))->v)));
    w0_3 = *(float *)((v0_0 + 0x0));
    w0_0 = (2.0f);
    w0_1 = (w0_3);
    w0_2 = (w0_3);
    if ((w0_3 > ((((struct o4_float *)(v0_0))->v))))
        goto L_C021F3C;
    if ((w0_2 > ((((struct o8_float *)(v0_0))->v))))
        goto L_C021F3C;
    v0_2 = (0x2D9);
    if (!(((*(signed char *)((v0_3 + 0x2D9))) == 0)))
        goto L_C0220A6;
    if (((*(signed char *)((v0_1 + v0_2))) == 0))
        goto L_C021F38;
    goto L_C0220BE;
L_C0220A6:;
    w0_0 = ((((struct o20_float *)(v0_1))->v));
    w0_0 = w0_0 + (*(float *)((v0_0 + 0x0))) * (*(float *)(((int)stk + 0)));
    (((struct o20_float *)(v0_1))->v) = w0_0;
    v0_2 = (0x28);
    w0_3 = ((*(float *)((v0_0 + 0x0))));
L_C022154:;
    w0_0 = (*(float *)((v0_1 + v0_2)));
    w0_0 = w0_0 + w0_3 * ((((struct o8_float *)(((int)stk + 0)))->v));
    *(float *)((v0_1 + v0_2)) = w0_0;
    goto L_C02220C;
L_C0220BE:;
    v0_2 = (0x20);
    if ((!((*(float *)((v0_4 + 0x0))) > (*(float *)((v0_5 + 0x0))))))
        goto L_C0220D2;
    w0_1 = ((-((((struct oC_float *)(((int)stk + 0)))->v))));
L_C02218A:;
    *(float *)((v0_3 + v0_2)) = ((*(float *)((v0_3 + v0_2))) + w0_1);
    goto L_C02220C;
L_C0220D2:;
    w0_1 = (((((struct oC_float *)(((int)stk + 0)))->v)));
    goto L_C02218A;
L_C021F38:;
L_C0220DA:;
    v0_2 = (0x20);
    if ((!((*(float *)((v0_4 + 0x0))) > (*(float *)((v0_5 + 0x0))))))
        goto L_C0220F4;
    w0_3 = (2.0f);
    w0_1 = ((-((((struct oC_float *)(((int)stk + 0)))->v))));
    FPUL_ = (0x40000000);
L_C022100:;
    *(float *)((v0_3 + v0_2)) = ((*(float *)((v0_3 + v0_2))) + (w0_1 / w0_3));
    *(float *)((v0_1 + v0_2)) =
        ((*(float *)((v0_1 + v0_2))) +
         ((((*(float *)(((int)stk + 0))) * (*(float *)((v0_0 + 0x0)))) / w0_0)));
    (((struct o28_float *)(v0_1))->v) =
        (((((struct o28_float *)(v0_1))->v)) +
         (((((((struct o8_float *)(((int)stk + 0)))->v)) * (*(float *)((v0_0 + 0x0)))) / w0_0)));
    goto L_C02220C;
L_C0220F4:;
    w0_3 = (2.0f);
    w0_1 = (((((struct oC_float *)(((int)stk + 0)))->v)));
    FPUL_ = (0x40000000);
    goto L_C022100;
L_C021F3C:;
    w0_2 = (((struct o8_float *)(v0_0))->v);
    w0_3 = (w0_2);
    if ((!(w0_1 > w0_2)))
        goto L_C021F66;
    if ((!(((((struct o4_float *)(v0_0))->v)) > w0_3)))
        goto L_C021F66;
    v0_2 = (0x2D9);
    if (!(((*(signed char *)((v0_3 + 0x2D9))) == 0)))
        goto L_C02213C;
    if (((*(signed char *)((v0_1 + v0_2))) == 0))
        goto L_C021F62;
    goto L_C022168;
L_C02213C:;
    w0_0 = ((((struct o20_float *)(v0_1))->v));
    w0_0 = w0_0 + ((((struct o8_float *)(v0_0))->v)) * (*(float *)(((int)stk + 0)));
    (((struct o20_float *)(v0_1))->v) = w0_0;
    v0_2 = (0x28);
    w0_3 = (((((struct o8_float *)(v0_0))->v)));
    goto L_C022154;
L_C022168:;
    v0_2 = (0x28);
    if ((!(((((struct o8_float *)(v0_4))->v)) > ((((struct o8_float *)(v0_5))->v)))))
        goto L_C022184;
    w0_1 = ((-((((struct o14_float *)(((int)stk + 0)))->v))));
    goto L_C02218A;
L_C022184:;
    w0_1 = (((((struct o14_float *)(((int)stk + 0)))->v)));
    goto L_C02218A;
L_C021F62:;
L_C0221A0:;
    v0_2 = (0x28);
    if ((!(((((struct o8_float *)(v0_4))->v)) > ((((struct o8_float *)(v0_5))->v)))))
        goto L_C0221C2;
    w0_3 = (2.0f);
    w0_1 = ((-((((struct o14_float *)(((int)stk + 0)))->v))));
    FPUL_ = (0x40000000);
L_C0221CE:;
    *(float *)((v0_3 + v0_2)) = ((*(float *)((v0_3 + v0_2))) + (w0_1 / w0_3));
    (((struct o20_float *)(v0_1))->v) =
        (((((struct o20_float *)(v0_1))->v)) +
         ((((*(float *)(((int)stk + 0))) * ((((struct o8_float *)(v0_0))->v))) / w0_0)));
    (((struct o28_float *)(v0_1))->v) =
        (((((struct o28_float *)(v0_1))->v)) +
         (((((((struct o8_float *)(((int)stk + 0)))->v)) * ((((struct o8_float *)(v0_0))->v))) /
           w0_0)));
    goto L_C02220C;
L_C0221C2:;
    w0_3 = (2.0f);
    w0_1 = (((((struct o14_float *)(((int)stk + 0)))->v)));
    FPUL_ = (0x40000000);
    goto L_C0221CE;
L_C021F66:;
    w0_4 = (((struct o4_float *)(v0_0))->v);
    v0_2 = (0x4);
    w0_2 = (w0_4);
    if ((!(w0_4 > w0_1)))
        goto L_C021F72;
    goto L_C02220C;
L_C021F72:;
    if ((!(w0_2 > w0_3)))
        goto L_C021F7A;
    goto L_C02220C;
L_C021F7A:;
    if ((!((*(float *)((v0_5 + v0_2))) > (*(float *)((v0_4 + v0_2))))))
        goto L_C022070;
    v0_2 = (0x2D9);
    if (((*(signed char *)((v0_3 + 0x2D9))) == 0))
        goto L_C021F9C;
    (((struct o24_float *)(v0_1))->v) = (((((struct o24_float *)(v0_1))->v)) - w0_2);
    goto L_C02220C;
L_C021F9C:;
    if (((*(signed char *)((v0_1 + v0_2))) == 0))
        goto L_C021FE2;
    w0_2 = *(float *)((v0_0 + 0x0));
    w0_3 = (((struct o8_float *)(v0_0))->v);
    v0_2 = (0x20);
    w0_0 = (w0_3);
    w0_1 = (w0_2);
    if ((!(w0_3 > w0_2)))
        goto L_C021FB4;
    w0_1 = (w0_1);
L_C021FB6:;
    *(float *)((v0_3 + v0_2)) =
        ((*(float *)((v0_3 + v0_2))) + ((-((*(float *)(((int)stk + 0))) * w0_1))));
    w0_2 = *(float *)((v0_0 + 0x0));
    w0_3 = (((struct o8_float *)(v0_0))->v);
    v0_2 = (0x28);
    w0_0 = (w0_2);
    w0_1 = (w0_3);
    if ((!(w0_3 > w0_2)))
        goto L_C021FD4;
    w0_3 = (w0_0);
L_C021FD6:;
    w0_1 = ((-(((((struct o8_float *)(((int)stk + 0)))->v)) * w0_3)));
    goto L_C02218A;
L_C021FD4:;
    w0_3 = (w0_1);
    goto L_C021FD6;
L_C021FB4:;
    w0_1 = (w0_0);
    goto L_C021FB6;
L_C021FE2:;
    w0_3 = *(float *)((v0_0 + 0x0));
    w0_4 = (((struct o8_float *)(v0_0))->v);
    v0_2 = (0x20);
    w0_1 = (w0_3);
    w0_2 = (w0_4);
    if ((!(w0_4 > w0_3)))
        goto L_C021FF4;
    w0_1 = (w0_1);
L_C021FF6:;
    *(float *)((v0_3 + v0_2)) =
        ((*(float *)((v0_3 + v0_2))) + (((-((*(float *)(((int)stk + 0))) * w0_1)) / w0_0)));
    w0_3 = *(float *)((v0_0 + 0x0));
    w0_4 = (((struct o8_float *)(v0_0))->v);
    v0_2 = (0x28);
    w0_1 = (w0_3);
    w0_2 = (w0_4);
    if ((!(w0_4 > w0_3)))
        goto L_C022016;
    w0_3 = (w0_1);
L_C022018:;
    *(float *)((v0_3 + v0_2)) =
        ((*(float *)((v0_3 + v0_2))) +
         (((-(((((struct o8_float *)(((int)stk + 0)))->v)) * w0_3)) / w0_0)));
    w0_3 = *(float *)((v0_0 + 0x0));
    w0_4 = (((struct o8_float *)(v0_0))->v);
    v0_2 = (0x20);
    w0_1 = (w0_3);
    w0_2 = (w0_4);
    if ((!(w0_4 > w0_3)))
        goto L_C02203C;
    w0_1 = (w0_1);
L_C02203E:;
    *(float *)((v0_1 + v0_2)) =
        ((*(float *)((v0_1 + v0_2))) + ((((*(float *)(((int)stk + 0))) * w0_1) / w0_0)));
    w0_3 = *(float *)((v0_0 + 0x0));
    w0_4 = (((struct o8_float *)(v0_0))->v);
    v0_2 = (0x28);
    w0_1 = (w0_3);
    w0_2 = (w0_4);
    if ((!(w0_4 > w0_3)))
        goto L_C02205C;
    w0_3 = (w0_1);
L_C02205E:;
    *(float *)((v0_1 + v0_2)) = ((*(float *)((v0_1 + v0_2))) +
                                 (((((((struct o8_float *)(((int)stk + 0)))->v)) * w0_3) / w0_0)));
    goto L_C02220C;
L_C02205C:;
    w0_3 = (w0_2);
    goto L_C02205E;
L_C02203C:;
    w0_1 = (w0_2);
    goto L_C02203E;
L_C022016:;
    w0_3 = (w0_2);
    goto L_C022018;
L_C021FF4:;
    w0_1 = (w0_2);
    goto L_C021FF6;
L_C022070:;
    if (((*(signed char *)((v0_1 + 0x2D9))) == 0))
        goto L_C022084;
    (((struct o24_float *)(v0_3))->v) = (((((struct o24_float *)(v0_3))->v)) - w0_2);
    goto L_C02220C;
L_C022084:;
    if (((*(signed char *)((v0_3 + 0x2DA))) != 0))
        goto L_C022090;
    (((struct o24_float *)(v0_1))->v) = (((((struct o24_float *)(v0_1))->v)) + w0_2);
    goto L_C02220C;
L_C022090:;
    w0_2 = (5.0f);
    if ((!(w0_3 > w0_1)))
        goto L_C02212C;
    if ((!(w0_1 > w0_2)))
        goto L_C02209E;
    *(float *)((v0_0 + 0x0)) = w0_2;
L_C02209E:;
    v0_2 = (0x2D9);
    if (((*(signed char *)((v0_3 + 0x2D9))) == 0))
        goto L_C0220B8;
    goto L_C0220A6;
L_C0220B8:;
    if (((*(signed char *)((v0_1 + v0_2))) == 0))
        goto L_C0220DA;
    goto L_C0220BE;
L_C02212C:;
    if ((!(w0_3 > w0_2)))
        goto L_C022134;
    (((struct o8_float *)(v0_0))->v) = w0_2;
L_C022134:;
    v0_2 = (0x2D9);
    if (((*(signed char *)((v0_3 + 0x2D9))) == 0))
        goto L_C022162;
    goto L_C02213C;
L_C022162:;
    if (((*(signed char *)((v0_1 + v0_2))) == 0))
        goto L_C0221A0;
    goto L_C022168;
L_C021EA4:;
    w0_1 = (w0_0);
    goto L_C021EA6;
L_C021E7A:;
    w0_1 = (w0_1);
    goto L_C021E7C;
L_C021E56:;
    w0_1 = (w0_0);
    goto L_C021E58;
}

int pl_detect_special_input(int a4, int a5)
{
    int stk[7];

    register int R1;
    register int R2;
    register int R3;
    register int R8;
    int R11;
    register float F2;
    register int T_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register int v0_4;
    register int v0_5;
    register int v0_6;
    register float w0_0;
    register float w0_1;
    register float w0_2;
    register float w0_3;
    register float w0_4;
    register float w0_5;
    v0_3 = a4;
    v0_4 = a5;
    v0_0 = (v0_4);
    v0_1 = (v0_3);
    if (((*(signed char *)(((*(int *)((v0_3 + 0x1C))) + 0x4))) != 10))
        goto L_C0A28DC;
L_C0A2BE2:;
    v0_3 = (0x0);
L_C0A2BE4:;
    return v0_3;
L_C0A28DC:;
    if (((unsigned char)(*(signed char *)((v0_0 + 0x0))) != 3))
        goto L_C0A28EE;
    if (((*(signed char *)((0x71BA + (*(int *)((v0_1 + 0x1C)))))) == 24))
        goto L_C0A2906;
L_C0A28EE:;
    v0_3 = (0x720C);
    if ((((((struct o720C_short *)(v0_1))->v)) == 0))
        goto L_C0A28FA;
    goto L_C0A2BE2;
L_C0A28FA:;
    if (((*(short *)(((*(int *)((v0_1 + 0x1C))) + v0_3))) == 0))
        goto L_C0A2906;
    goto L_C0A2BE2;
L_C0A2906:;
    v0_3 = (0xC338D38);
    if (((*(signed char *)((
             (((*(signed char *)(((*(int *)((v0_1 + 0x1C))) + 0x71BA))) << 2) + 0xC338D38) +
             0x2))) != 0))
        goto L_C0A291C;
    goto L_C0A2BE2;
L_C0A291C:;
    if (((*(signed char *)(((v0_3 + ((*(signed char *)((v0_1 + 0x71BA))) << 2)) + 0x1))) != 0))
        goto L_C0A292E;
    goto L_C0A2BE2;
L_C0A292E:;
    if (((*(signed char *)((v0_1 + 0x71BA))) != 10))
        goto L_C0A295C;
    if (((*(signed char *)((((*(signed char *)((v0_1 + 0x721F))) << 1) + 0xC338DE9))) != 0))
        goto L_C0A2948;
    goto L_C0A2BE2;
L_C0A2948:;
    if (((*(signed char *)((v0_1 + 0x71BA))) != 10))
        goto L_C0A295C;
    if (((*(signed char *)((v0_1 + 0x721F))) != 2))
        goto L_C0A295C;
    goto L_C0A2BE2;
L_C0A295C:;
    v0_4 = *(signed char *)((v0_0 + 0x0));
    v0_3 = ((unsigned char)v0_4);
    R11 = (0x8000);
    v0_2 = (0xFFFF0000);
    w0_0 = (100.0f);
    if (((unsigned char)v0_4 == 0))
        goto L_C0A29A0;
    if ((v0_3 == 1))
        goto L_C0A2A00;
    if ((v0_3 != 2))
        goto L_C0A2978;
    v0_3 = (0x71BC);
    if (((*(signed char *)((v0_1 + 0x71BC))) == 0))
        goto L_C0A2AF8;
    goto L_C0A2BE2;
L_C0A2AF8:;
    v0_4 = *(signed char *)(((*(int *)((v0_1 + 0x1C))) + v0_3));
    v0_3 = (v0_4);
    if ((v0_4 == 0))
        goto L_C0A2B08;
    if ((v0_3 != 1))
        goto L_C0A2BE2;
L_C0A2B08:;
    w0_4 = (((struct o24_float *)(v0_1))->v);
    w0_5 = (((struct o24_float *)((*(int *)((v0_1 + 0x1C)))))->v);
    w0_1 = (w0_5);
    w0_2 = (w0_4);
    w0_3 = ((w0_4 - w0_5));
    if ((!(0.0f > (w0_4 - w0_5))))
        goto L_C0A2B20;
    w0_1 = ((w0_1 - w0_2));
L_C0A2B22:;
    if ((!(w0_0 > w0_1)))
        goto L_C0A2BE2;
    v0_5 = *(int *)((v0_1 + 0x30));
    v0_6 = pl_angle_to_opponent(v0_1);
    v0_3 = ((unsigned short)(v0_5 - v0_6));
    v0_4 = ((*(int *)((v0_0 + 0x10))));
    if ((((unsigned short)(v0_5 - v0_6) & R11) == 0))
        goto L_C0A2B3C;
    v0_3 = ((v0_3 | v0_2));
L_C0A2B3C:;
    if (((int)v0_3 < (int)(-v0_4)))
        goto L_C0A2BE2;
    if (((int)v0_3 > (int)v0_4))
        goto L_C0A2BE2;
    v0_4 = *(int *)((v0_1 + 0x30));
    v0_5 = *(int *)(((*(int *)((v0_1 + 0x1C))) + 0x30));
    v0_3 = ((unsigned short)(v0_4 - v0_5));
    if (((R11 & (unsigned short)(v0_4 - v0_5)) == 0))
        goto L_C0A2B56;
    v0_3 = ((v0_3 | v0_2));
L_C0A2B56:;
    if (((int)v0_3 < (int)0xFFFFD556))
        goto L_C0A2BE2;
    if (((int)v0_3 > (int)0x2AAA))
        goto L_C0A2BE2;
L_C0A2BD0:;
    v0_0 = (hit_is_within_range_of_owner(v0_1, ((((struct o4_float *)(v0_0))->v)))) == 0;
    if (v0_0)
        goto L_C0A2BE2;
L_C0A2BDE:;
    v0_3 = (0x1);
    goto L_C0A2BE4;
L_C0A2B20:;
    w0_1 = (w0_3);
    goto L_C0A2B22;
L_C0A2978:;
    if ((v0_3 != 3))
        goto L_C0A2980;
    if (((*(signed char *)((v0_1 + 0x71BC))) != 0))
        goto L_C0A2BE2;
    if (((*(signed char *)((v0_1 + 0x71F1))) != 0))
        goto L_C0A2BE2;
    v0_4 = *(signed char *)(((*(int *)((v0_1 + 0x1C))) + 0x71BC));
    v0_3 = (v0_4);
    if ((v0_4 == 0))
        goto L_C0A2B88;
    if ((v0_3 != 1))
        goto L_C0A2BE2;
L_C0A2B88:;
    w0_4 = (((struct o24_float *)(v0_1))->v);
    w0_5 = (((struct o24_float *)((*(int *)((v0_1 + 0x1C)))))->v);
    w0_1 = (w0_4);
    w0_2 = (w0_5);
    w0_3 = ((w0_4 - w0_5));
    if ((!(0.0f > (w0_4 - w0_5))))
        goto L_C0A2BAC;
    w0_1 = ((w0_2 - w0_1));
L_C0A2BAE:;
    if ((!(w0_0 > w0_1)))
        goto L_C0A2BE2;
    v0_5 = *(int *)((v0_1 + 0x30));
    v0_6 = pl_angle_to_opponent(v0_1);
    v0_3 = ((unsigned short)(v0_5 - v0_6));
    v0_4 = ((*(int *)((v0_0 + 0x10))));
    if (((R11 & (unsigned short)(v0_5 - v0_6)) == 0))
        goto L_C0A2BC6;
    v0_3 = ((v0_3 | v0_2));
L_C0A2BC6:;
    if (((int)v0_3 < (int)(-v0_4)))
        goto L_C0A2BE2;
    if (((int)v0_3 > (int)v0_4))
        goto L_C0A2BE2;
    goto L_C0A2BD0;
L_C0A2BAC:;
    w0_1 = (w0_3);
    goto L_C0A2BAE;
L_C0A2980:;
    goto L_C0A2BE2;
L_C0A2A00:;
    if (((*(signed char *)((v0_1 + 0x71BC))) == 2))
        goto L_C0A2A0C;
    goto L_C0A2BE2;
L_C0A2A0C:;
    if (((*(signed char *)((0x71BC + (*(int *)((v0_1 + 0x1C)))))) == 2))
        goto L_C0A2A1A;
    goto L_C0A2BE2;
L_C0A2A1A:;
    if ((!(50.0f > ((((struct o24_float *)(v0_1))->v)))))
        goto L_C0A2A2A;
    goto L_C0A2BE2;
L_C0A2A2A:;
    v0_2 = *(signed char *)((v0_1 + 0x3));
    *(unsigned int *)(((int)stk + 0)) =
        ((unsigned short)((unsigned short)v0_2 * (unsigned short)0x72D0) + 0xC7E40C4);
    thunk_math_mat_get_translate(
        (((((unsigned short)((unsigned short)v0_2 * (unsigned short)0x72D0) + 0xC7E40C4) + 0x300) +
          (short)((short)(*(signed char *)((
                      ((unsigned short)((unsigned short)v0_2 * (unsigned short)0x72D0) +
                       0xC7E40C4) +
                      0x71F1))) *
                  (short)0xDC0)) +
         0x160),
        (int)stk + 16);
    v0_2 = *(signed char *)(((*(int *)((v0_1 + 0x1C))) + 0x3));
    *(unsigned int *)(((int)stk + 0)) =
        ((unsigned short)((unsigned short)v0_2 * (unsigned short)0x72D0) + 0xC7E40C4);
    thunk_math_mat_get_translate(
        (((((unsigned short)((unsigned short)v0_2 * (unsigned short)0x72D0) + 0xC7E40C4) + 0x300) +
          (short)((short)(*(signed char *)((
                      ((unsigned short)((unsigned short)v0_2 * (unsigned short)0x72D0) +
                       0xC7E40C4) +
                      0x71F1))) *
                  (short)0xDC0)) +
         0x160),
        (int)stk + 4);
    w0_0 = (((struct oC_float *)(v0_0))->v);
    w0_1 = ((w0_0 * 2.0f));
    if ((!(((((*(float *)(((int)stk + 20))) + ((((struct o8_float *)(v0_0))->v))) -
             (*(float *)(((int)stk + 8)))) +
            w0_0) > (w0_0 * 2.0f))))
        goto L_C0A2AB2;
    goto L_C0A2BE2;
L_C0A2AB2:;
    v0_0 = (hit_is_within_range_of_owner(v0_1, ((((struct o4_float *)(v0_0))->v)))) != 0;
    if (v0_0)
        goto L_C0A2AC4;
    goto L_C0A2BE2;
L_C0A2AC4:;
    goto L_C0A2BDE;
L_C0A29A0:;
    v0_3 = (0x71BC);
    if (((*(signed char *)((v0_1 + 0x71BC))) == 0))
        goto L_C0A29AC;
    goto L_C0A2BE2;
L_C0A29AC:;
    v0_2 = *(signed char *)(((*(int *)((v0_1 + 0x1C))) + v0_3));
    v0_3 = (v0_2);
    if ((v0_2 == 0))
        goto L_C0A29DE;
    if ((v0_3 == 1))
        goto L_C0A29DE;
    if ((v0_3 == 2))
        goto L_C0A29C8;
    goto L_C0A2BE2;
L_C0A29C8:;
    w0_2 = (((struct o24_float *)(v0_1))->v);
    w0_1 = (w0_2);
    if ((!(w0_2 > (((((struct o2D4_float *)(v0_1))->v)) + 50.0f))))
        goto L_C0A29DE;
    goto L_C0A2BE2;
L_C0A29DE:;
    w0_4 = (((struct o24_float *)(v0_1))->v);
    w0_5 = (((struct o24_float *)((*(int *)((v0_1 + 0x1C)))))->v);
    w0_1 = ((w0_4 - w0_5));
    w0_2 = (w0_4);
    w0_3 = (w0_5);
    if ((!(0.0f > (w0_4 - w0_5))))
        goto L_C0A29F6;
    w0_1 = ((w0_3 - w0_2));
L_C0A29F8:;
    if ((w0_0 > w0_1))
        goto L_C0A2AB2;
    goto L_C0A2BE2;
L_C0A29F6:;
    w0_1 = (w0_1);
    goto L_C0A29F8;
}

int hit_push_apart_cylinder_cylinder(int a4, int a5, int a6, int a7, float f4, float f5, float f6, float f7)
{
    int stk[9];

    register int R1;
    register int R2;
    register int R3;
    register float F1;
    register float F2;
    register float F12;
    register float F13;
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
    register float w0_0;
    register float w0_1;
    register float w0_2;
    register float w0_3;
    register float w0_4;
    register float w0_5;
    register float w0_6;
    register float w0_7;
    v0_3 = a4;
    v0_0 = a5;
    v0_1 = a6;
    v0_2 = a7;
    w0_4 = f4;
    w0_0 = f5;
    w0_0 = f6;
    w0_0 = f7;
    w0_0 = (((struct oC_float *)(v0_1))->v);
    w0_1 = (((struct oC_float *)(v0_2))->v);
    w0_2 = *(float *)((v0_1 + 0x0));
    w0_3 = *(float *)((v0_2 + 0x0));
    *(float *)(((int)stk + 0)) = (w0_2 - w0_3);
    w0_4 = (((struct o8_float *)(v0_2))->v);
    w0_5 = (((struct o8_float *)(v0_1))->v);
    *(float *)(((int)stk + 4)) = (w0_5 - w0_4);
    w0_4 = ((w0_5 - w0_4) * (w0_5 - w0_4));
    w0_4 = w0_4 + ((w0_2 - w0_3)) * ((w0_2 - w0_3));
    w0_2 = math_signed_sqrt(w0_4);
    w0_3 = (((struct o4_float *)(v0_2))->v);
    *(float *)(((int)stk + 12)) = w0_3;
    w0_4 = (((struct o10_float *)(v0_2))->v);
    *(float *)(((int)stk + 20)) = w0_4;
    w0_5 = *(float *)(((int)stk + 12));
    w0_6 = (((struct o4_float *)(v0_1))->v);
    *(float *)(((int)stk + 16)) = w0_6;
    w0_7 = (((struct o10_float *)(v0_1))->v);
    *(float *)(((int)stk + 8)) = w0_7;
    w0_4 = math_interval_overlap((w0_7 + (*(float *)(((int)stk + 16)))), (w0_6 - w0_7),
                                 (w0_4 + w0_5), (w0_3 - w0_4));
    v0_4 = (v0_3);
    v0_6 = (v0_2);
    v0_7 = (v0_1);
    v0_5 = (v0_0);
    w0_3 = (w0_4);
    w0_3 = (((w0_0 + w0_1) - w0_2));
    w0_5 = (0.0f);
    w0_4 = (w0_4);
    if ((!(0.0f > ((w0_0 + w0_1) - w0_2))))
        goto L_C02164E;
L_C0217F4:;
    v0_0 = (0x0);
L_C0217F6:;
    return v0_0;
L_C02164E:;
    if ((!(w0_5 > w0_4)))
        goto L_C021656;
    goto L_C0217F4;
L_C021656:;
    v0_8 = *(signed char *)((v0_4 + 0x2D9));
    v0_3 = (v0_8);
    if (!(((signed char)v0_8 != 2)))
        goto L_C0217F0;
    if (((*(signed char *)((v0_5 + 0x2D9))) != 2))
        goto L_C021670;
    goto L_C0217F0;
L_C0217F0:;
    v0_0 = (0x1);
    goto L_C0217F6;
L_C021670:;
    if (((signed char)v0_3 == 0))
        goto L_C021682;
    if (((*(signed char *)((v0_5 + 0x2D9))) == 0))
        goto L_C021682;
    goto L_C0217F0;
L_C021682:;
    if ((!(w0_4 > w0_3)))
        goto L_C0216B0;
    math_dir_xz_normalized((((int)stk + 0) + 0x18), v0_0, v0_1, v0_2, (*(float *)((v0_6 + 0x0))),
                           ((((struct o8_float *)(v0_6))->v)), (*(float *)((v0_7 + 0x0))),
                           ((((struct o8_float *)(v0_7))->v)));
    v0_0 = (0x2D9);
    if (((*(signed char *)((v0_4 + 0x2D9))) != 0))
        goto L_C021730;
    if (((*(signed char *)((v0_5 + v0_0))) != 0))
        goto L_C02175C;
L_C021784:;
    w0_0 = *(float *)0xC021868;
    (((struct o20_float *)(v0_4))->v) =
        (((((struct o20_float *)(v0_4))->v)) +
         (((((((struct o18_float *)(((int)stk + 0)))->v)) * w0_3) / w0_0)));
    (((struct o28_float *)(v0_4))->v) =
        (((((struct o28_float *)(v0_4))->v)) +
         (((((((struct o20_float *)(((int)stk + 0)))->v)) * w0_3) / w0_0)));
    (((struct o20_float *)(v0_5))->v) =
        (((((struct o20_float *)(v0_5))->v)) +
         (((-(((((struct o18_float *)(((int)stk + 0)))->v)) * w0_3)) / w0_0)));
    (((struct o28_float *)(v0_5))->v) =
        (((((struct o28_float *)(v0_5))->v)) +
         (((-(((((struct o20_float *)(((int)stk + 0)))->v)) * w0_3)) / w0_0)));
    goto L_C0217F0;
L_C02175C:;
    w0_0 = ((((struct o20_float *)(v0_4))->v));
    w0_0 = w0_0 + w0_3 * ((((struct o18_float *)(((int)stk + 0)))->v));
    (((struct o20_float *)(v0_4))->v) = w0_0;
    w0_0 = ((((struct o28_float *)(v0_4))->v));
    w0_0 = w0_0 + w0_3 * ((((struct o20_float *)(((int)stk + 0)))->v));
    (((struct o28_float *)(v0_4))->v) = w0_0;
    w0_3 = (w0_3);
    goto L_C0217F0;
L_C021730:;
    (((struct o20_float *)(v0_5))->v) =
        (((((struct o20_float *)(v0_5))->v)) +
         ((-(((((struct o18_float *)(((int)stk + 0)))->v)) * w0_3))));
    (((struct o28_float *)(v0_5))->v) =
        (((((struct o28_float *)(v0_5))->v)) +
         ((-(((((struct o20_float *)(((int)stk + 0)))->v)) * w0_3))));
    goto L_C0217F0;
L_C0216B0:;
    w0_0 = (5.0f);
    if ((!(((((struct o4_float *)(v0_7))->v)) > ((((struct o4_float *)(v0_6))->v)))))
        goto L_C02170A;
    if (((*(signed char *)((v0_5 + 0x2DA))) == 0))
        goto L_C0216EE;
    math_dir_xz_normalized((((int)stk + 0) + 0x18), v0_0, v0_1, v0_2, (*(float *)((v0_6 + 0x0))),
                           ((((struct o8_float *)(v0_6))->v)), (*(float *)((v0_7 + 0x0))),
                           ((((struct o8_float *)(v0_7))->v)));
    if ((!(w0_3 > w0_0)))
        goto L_C0216DC;
    w0_3 = (w0_0);
L_C0216DC:;
    v0_0 = (0x2D9);
    if (((*(signed char *)((v0_4 + 0x2D9))) != 0))
        goto L_C021730;
    if (((*(signed char *)((v0_5 + v0_0))) == 0))
        goto L_C021784;
    goto L_C02175C;
L_C0216EE:;
    if (((*(signed char *)((v0_4 + 0x2D9))) == 0))
        goto L_C021700;
    (((struct o24_float *)(v0_5))->v) = (((((struct o24_float *)(v0_5))->v)) - w0_4);
    goto L_C0217F0;
L_C021700:;
    (((struct o24_float *)(v0_4))->v) = (((((struct o24_float *)(v0_4))->v)) + w0_4);
    goto L_C0217F0;
L_C02170A:;
    if (((*(signed char *)((v0_4 + 0x2DA))) == 0))
        goto L_C0217D6;
    math_dir_xz_normalized((((int)stk + 0) + 0x18), v0_0, v0_1, v0_2, (*(float *)((v0_6 + 0x0))),
                           ((((struct o8_float *)(v0_6))->v)), (*(float *)((v0_7 + 0x0))),
                           ((((struct o8_float *)(v0_7))->v)));
    if ((!(w0_3 > w0_0)))
        goto L_C021728;
    w0_3 = (w0_0);
L_C021728:;
    v0_0 = (0x2D9);
    if (((*(signed char *)((v0_4 + 0x2D9))) == 0))
        goto L_C021756;
    goto L_C021730;
L_C021756:;
    if (((*(signed char *)((v0_5 + v0_0))) == 0))
        goto L_C021784;
    goto L_C02175C;
L_C0217D6:;
    if (((*(signed char *)((v0_5 + 0x2D9))) == 0))
        goto L_C0217E8;
    (((struct o24_float *)(v0_4))->v) = (((((struct o24_float *)(v0_4))->v)) - w0_4);
    goto L_C0217F0;
L_C0217E8:;
    (((struct o24_float *)(v0_5))->v) = (((((struct o24_float *)(v0_5))->v)) + w0_4);
    goto L_C0217F0;
}

int game_record_round_result(void)
{
    int t0;
    int t1;
    register int t2;
    register int t3;

    if (((int)(*(short *)0xC7EB298) < 0) && (t0 = *(short *)0xC7F2568, (int)t0 < 0)) {
        *(unsigned char *)((((*(signed char *)0xC7F2E3F) + 0xC7F2E40) + 0x0)) = 0x50;
        *(unsigned char *)((((*(signed char *)0xC7F2EB7) + 0xC7F2EB8) + 0x0)) = 0x50;
        *(unsigned char *)0xC7F2E3F = ((*(signed char *)0xC7F2E3F) + 0x1);
        *(unsigned char *)0xC7F2EB7 = ((*(signed char *)0xC7F2EB7) + 0x1);
        (((struct o4_uchar *)0xC7F304F)->v) = 0x13;
        (((struct o0_uchar *)0xC7F304F)->v) = 0x0;
        t0 = 0x23;
    } else {
        if (((int)(*(short *)0xC7EB298) >= 0) && (t1 = *(short *)0xC7F2568, (int)t1 >= 0)) {
            if ((*(short *)0xC7EB298) == (*(short *)0xC7F2568)) {
                *(unsigned char *)((((*(signed char *)0xC7F2E3F) + 0xC7F2E40) + 0x0)) = 0x50;
                *(unsigned char *)((((*(signed char *)0xC7F2EB7) + 0xC7F2EB8) + 0x0)) = 0x50;
                *(unsigned char *)0xC7F2E3F = ((*(signed char *)0xC7F2E3F) + 0x1);
                *(unsigned char *)0xC7F2EB7 = ((*(signed char *)0xC7F2EB7) + 0x1);
                (((struct o0_uchar *)0xC7F304F)->v) = 0x0;
                *(unsigned char *)0xC7E41CA = 0x7F;
                *(unsigned char *)0xC7EB49A = 0x7F;
                (((struct o4_uchar *)0xC7F304F)->v) = 0x23;
            } else {
                t1 = 0x1;
                if ((int)(*(short *)0xC7EB298) > (int)(*(short *)0xC7F2568)) {
                    t1 = 0x0;
                }
                if (((((struct o71D4_short *)((0xC7E40C4 +
                                               (unsigned short)((unsigned short)(signed char)t1 *
                                                                (unsigned short)0x72D0))))
                          ->v)) == 0xF0) {
                    *(unsigned char *)((
                        ((*(signed char *)((
                             ((unsigned char)((unsigned short)t1 * (unsigned short)0x78) +
                              0xC7F2DF0) +
                             0x4F))) +
                         (((unsigned char)((unsigned short)t1 * (unsigned short)0x78) + 0xC7F2DF0) +
                          0x50)) +
                        0x0)) = 0x40;
                } else {
                    *(unsigned char *)((
                        ((*(signed char *)((
                             ((unsigned char)((unsigned short)t1 * (unsigned short)0x78) +
                              0xC7F2DF0) +
                             0x4F))) +
                         (((unsigned char)((unsigned short)t1 * (unsigned short)0x78) + 0xC7F2DF0) +
                          0x50)) +
                        0x0)) = 0x20;
                }
                (((struct o4F_uchar *)(((unsigned char)((unsigned short)t1 * (unsigned short)0x78) +
                                        0xC7F2DF0)))
                     ->v) =
                    ((*(signed char *)((
                         ((unsigned char)((unsigned short)t1 * (unsigned short)0x78) + 0xC7F2DF0) +
                         0x4F))) +
                     0x1);
                (((struct o0_uchar *)0xC7F304F)->v) = t1;
                (((struct o106_uchar *)((
                      (unsigned short)((unsigned short)(signed char)t1 * (unsigned short)0x72D0) +
                      0xC7E40C4)))
                     ->v) = 0x7F;
                (((struct o4_uchar *)0xC7F304F)->v) = (t1 + 0x21);
            }
        } else {
            t1 = 0x1;
            if ((int)(*(short *)0xC7EB298) > (int)(*(short *)0xC7F2568)) {
                t1 = 0x0;
            }
            (((struct o4_uchar *)0xC7F304F)->v) = (t1 + 0x1);
            if (((((struct o71D4_short *)((
                       (unsigned short)((unsigned short)(signed char)t1 * (unsigned short)0x72D0) +
                       0xC7E40C4)))
                      ->v)) == 0xF0) {
                *(unsigned char *)((
                    ((*(signed char *)((
                         (0x4F + ((unsigned char)((unsigned short)t1 * (unsigned short)0x78) +
                                  0xC7F2DF0)) +
                         0x0))) +
                     (((unsigned char)((unsigned short)t1 * (unsigned short)0x78) + 0xC7F2DF0) +
                      0x50)) +
                    0x0)) = 0x40;
            } else {
                t2 = *(signed char *)((
                    ((((struct oF8_int *)((
                           (unsigned short)((unsigned short)(0x1 - (signed char)t1) *
                                            (unsigned short)0x72D0) +
                           0xC7E40C4)))
                          ->v)) +
                    0x4));
                if (((unsigned char)t2 != 4) && ((unsigned char)t2 != 3)) {
                    t2 =
                        ((*(signed char *)((
                             (0x4F + ((unsigned char)((unsigned short)t1 * (unsigned short)0x78) +
                                      0xC7F2DF0)) +
                             0x0))) +
                         (((unsigned char)((unsigned short)t1 * (unsigned short)0x78) + 0xC7F2DF0) +
                          0x50));
                    t3 = 0x10;
                } else {
                    t2 =
                        ((*(signed char *)((
                             (0x4F + ((unsigned char)((unsigned short)t1 * (unsigned short)0x78) +
                                      0xC7F2DF0)) +
                             0x0))) +
                         (((unsigned char)((unsigned short)t1 * (unsigned short)0x78) + 0xC7F2DF0) +
                          0x50));
                    t3 = 0x30;
                }
                *(unsigned char *)((t2 + 0x0)) = t3;
            }
            (((struct o4F_uchar *)(((unsigned char)((unsigned short)t1 * (unsigned short)0x78) +
                                    0xC7F2DF0)))
                 ->v) =
                ((*(signed char *)((
                     ((unsigned char)((unsigned short)t1 * (unsigned short)0x78) + 0xC7F2DF0) +
                     0x4F))) +
                 0x1);
            (((struct o0_uchar *)0xC7F304F)->v) = t1;
            (((struct o106_uchar *)((
                  (unsigned short)((unsigned short)(signed char)t1 * (unsigned short)0x72D0) +
                  0xC7E40C4)))
                 ->v) = 0x7F;
        }
        t0 = 0x106;
    }
    return t0;
}

int hit_list_load_body_volumes(int a4)
{
    int stk[15];

    register int R0;
    register int R1;
    register int R2;
    register int R3;
    register int R5;
    register int R6;
    register int R7;
    register int R9;
    register int R11;
    int R12;
    register int T_;
    register int FPUL_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register float w0_0;
    v0_0 = a4;
    R12 = (0xF);
    v0_0 = (v0_0);
L_C02465A:;
    if ((v0_0 == 0))
        goto L_C024662;
    v0_2 = hit_find_part_entry(v0_0, 0x1, (*(signed char *)((v0_0 + 0x102))), 0x0);
    v0_1 = *(signed char *)((v0_2 + 0x1));
    R0 = ((v0_1 & R12));
    v0_2 = (v0_2);
    if (((v0_1 & R12) == 0))
        goto L_C0244AC;
    if ((R0 == 1))
        goto L_C02451A;
    if ((R0 != 2))
        goto L_C02447A;
    hit_get_box_entry(v0_0, (*(short *)((v0_2 + 0x2))), (((int)stk + 0) + 0x14));
    (((struct o264_ushort *)(v0_0))->v) = (int)(*(float *)(((int)stk + 20)));
    (((struct o266_ushort *)(v0_0))->v) = (int)(*(float *)(((int)stk + 24)));
    (((struct o268_ushort *)(v0_0))->v) = (int)(*(float *)(((int)stk + 28)));
    (((struct o26A_ushort *)(v0_0))->v) = (int)(*(float *)(((int)stk + 32)));
    (((struct o26C_ushort *)(v0_0))->v) = (int)(*(float *)(((int)stk + 36)));
    (((struct o26E_ushort *)(v0_0))->v) = (int)(*(float *)(((int)stk + 40)));
    hit_load_box_world(v0_0, (((int)stk + 0) + 0x14), (((int)stk + 0) + 0x14));
    (((struct o24C_float *)(v0_0))->v) = (*(float *)(((int)stk + 20)));
    (((struct o250_float *)(v0_0))->v) = (*(float *)(((int)stk + 24)));
    (((struct o254_float *)(v0_0))->v) = (*(float *)(((int)stk + 28)));
    (((struct o258_float *)(v0_0))->v) = (*(float *)(((int)stk + 32)));
    (((struct o25C_float *)(v0_0))->v) = (*(float *)(((int)stk + 36)));
    R0 = (0x260);
    w0_0 = ((*(float *)(((int)stk + 40))));
L_C02464A:;
    *(float *)((v0_0 + R0)) = w0_0;
L_C02464C:;
    v0_1 = *(signed char *)((v0_2 + 0x1));
    (((struct o248_uchar *)(v0_0))->v) = (v0_1 & 0xF);
    R0 = ((v0_1 & 0xF));
    v0_0 = ((*(int *)((v0_0 + 0x18))));
    goto L_C02465A;
L_C02447A:;
    goto L_C02464C;
L_C02451A:;
    hit_get_cylinder_entry(v0_0, (*(short *)((v0_2 + 0x2))), ((int)stk + 0));
    (((struct o264_ushort *)(v0_0))->v) = (int)(*(float *)(((int)stk + 0)));
    (((struct o266_ushort *)(v0_0))->v) = (int)(*(float *)(((int)stk + 4)));
    (((struct o268_ushort *)(v0_0))->v) = (int)(*(float *)(((int)stk + 8)));
    (((struct o26A_ushort *)(v0_0))->v) = (int)(*(float *)(((int)stk + 12)));
    (((struct o26C_ushort *)(v0_0))->v) = (int)(*(float *)(((int)stk + 16)));
    hit_load_cylinder_world(v0_0, ((int)stk + 0), ((int)stk + 0));
    (((struct o24C_float *)(v0_0))->v) = (*(float *)(((int)stk + 0)));
    (((struct o250_float *)(v0_0))->v) = (*(float *)(((int)stk + 4)));
    (((struct o254_float *)(v0_0))->v) = (*(float *)(((int)stk + 8)));
    (((struct o258_float *)(v0_0))->v) = (*(float *)(((int)stk + 12)));
    R0 = (0x25C);
    w0_0 = ((*(float *)(((int)stk + 16))));
    goto L_C02464A;
L_C0244AC:;
    hit_get_sphere_entry(v0_0, (*(short *)((v0_2 + 0x2))), (((int)stk + 0) + 0x2C));
    (((struct o264_ushort *)(v0_0))->v) = (int)(*(float *)(((int)stk + 44)));
    (((struct o266_ushort *)(v0_0))->v) = (int)(*(float *)(((int)stk + 48)));
    (((struct o268_ushort *)(v0_0))->v) = (int)(*(float *)(((int)stk + 52)));
    (((struct o26A_ushort *)(v0_0))->v) = (int)(*(float *)(((int)stk + 56)));
    hit_load_sphere_world(v0_0, (((int)stk + 0) + 0x2C), (((int)stk + 0) + 0x2C));
    (((struct o24C_float *)(v0_0))->v) = (*(float *)(((int)stk + 44)));
    (((struct o250_float *)(v0_0))->v) = (*(float *)(((int)stk + 48)));
    (((struct o254_float *)(v0_0))->v) = (*(float *)(((int)stk + 52)));
    R0 = (0x258);
    w0_0 = ((*(float *)(((int)stk + 56))));
    goto L_C02464A;
L_C024662:;
    return R0;
}

int ending_exec_command(int a4, int a5, int a6, int a7)
{
    int stk[3];

    register int R1;
    register int R2;
    register int R3;
    register int R12;
    register int R13;
    register float F3;
    register int T_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register int v0_4;
    register int v0_5;
    register int v0_6;
    v0_1 = a4;
    v0_2 = a7;
    v0_0 = R13;
    *(int *)((int)stk + 8) = v0_0;
    v0_4 = R12;
    *(int *)((int)stk + 4) = v0_4;
    v0_3 = *(signed char *)((v0_1 + 0x3));
    *(unsigned int *)(((int)stk + 4)) = v0_0;
    *(unsigned int *)(((int)stk + 0)) = v0_4;
    v0_4 = ((unsigned char)v0_3);
    R12 = (0x0);
    R13 = (0xC7F302C);
    v0_0 = (v0_1);
    v0_1 = (0x1);
    v0_5 = (0xC7F3046);
    v0_6 = (0x0);
    if (((unsigned char)v0_3 != 1))
        goto L_C014DEA;
    *(unsigned short *)((R13 + 0x18)) = v0_6;
    v0_1 = (*(signed char *)0xC7F2F08) != 0;
    if (v0_1)
        goto L_C014F94;
    v0_1 = *(signed char *)((v0_0 + 0x5));
    v0_6 = (v0_1);
    v0_2 = (0x0);
L_C014FA4:;
    ending_spawn_obj_typed((*(signed char *)((v0_0 + 0x3))), (*(signed char *)((v0_0 + 0x4))), v0_6,
                           v0_2);
L_C014FC4:;
    *(volatile int *)((int)stk + 0);
    *(volatile int *)((int)stk + 4);
    return R12;
L_C014F94:;
    v0_1 = *(signed char *)(((*(signed char *)((R13 + 0x55))) + 0xC17AFB4));
    v0_2 = *(signed char *)((v0_0 + 0x5));
    v0_6 = ((v0_2 + v0_1));
    v0_2 = (0x0);
    goto L_C014FA4;
L_C014DEA:;
    if ((v0_4 != 2))
        goto L_C014DF2;
    ending_spawn_obj_t02(0x0);
    goto L_C014FC4;
L_C014DF2:;
    if ((v0_4 != 3))
        goto L_C014DFA;
    ending_spawn_obj_t03((*(signed char *)((v0_0 + 0x4))));
    goto L_C014FC4;
L_C014DFA:;
    if ((v0_4 != 4))
        goto L_C014E02;
    ending_spawn_obj_t04(0x0);
    goto L_C014FC4;
L_C014E02:;
    if ((v0_4 != 6))
        goto L_C014E0A;
    ending_spawn_obj_t06((*(signed char *)((v0_0 + 0x4))));
    goto L_C014FC4;
L_C014E0A:;
    if ((v0_4 != 10))
        goto L_C014E12;
    ending_spawn_obj_t0a((*(signed char *)((v0_0 + 0x4))));
    goto L_C014FC4;
L_C014E12:;
    if ((v0_4 != 11))
        goto L_C014E1A;
    ending_spawn_obj_t0b((*(signed char *)((v0_0 + 0x4))));
    goto L_C014FC4;
L_C014E1A:;
    if ((v0_4 == 0xF0))
        goto L_C014E74;
    if ((v0_4 == 0xF1))
        goto L_C014EC8;
    if ((v0_4 == 0xF2))
        goto L_C014ED0;
    if ((v0_4 == 0xF5))
        goto L_C014ED8;
    if ((v0_4 == 0xF6))
        goto L_C014EE8;
    if ((v0_4 == 0xF7))
        goto L_C014EF4;
    if ((v0_4 == 0xF8))
        goto L_C014F04;
    if ((v0_4 == 0xF9))
        goto L_C014F18;
    if ((v0_4 != 0xFB))
        goto L_C014E54;
    goto L_C014FC4;
L_C014E54:;
    if ((v0_4 == 0xFC))
        goto L_C014EC0;
    if ((v0_4 == 0xFD))
        goto L_C014EC4;
    if ((v0_4 != 0xFE))
        goto L_C014E6A;
    goto L_C014FC4;
L_C014E6A:;
    if ((v0_4 == 0xFF))
        goto L_C014F0E;
    ending_spawn_obj_typed((*(signed char *)((v0_0 + 0x3))), (*(signed char *)((v0_0 + 0x4))),
                           (*(signed char *)((v0_0 + 0x5))), (*(signed char *)((v0_0 + 0x6))));
    goto L_C014FC4;
L_C014F0E:;
    *(unsigned char *)((R13 + 0x3)) = ((*(signed char *)((R13 + 0x3))) + 0x1);
    R12 = (v0_1);
    goto L_C014FC4;
L_C014EC4:;
    *(unsigned short *)((v0_5 + 0x0)) = v0_6;
    goto L_C014FC4;
L_C014EC0:;
    *(unsigned short *)((v0_5 + 0x0)) = v0_1;
    goto L_C014FC4;
L_C014F18:;
    *(unsigned char *)((R13 + 0x1)) = (*(signed char *)((v0_0 + 0x4)));
    v0_1 = (unsigned char)(*(signed char *)((v0_0 + 0x4))) != 6;
    if (v0_1)
        goto L_C014F2C;
    ending_spawn_obj_t08();
    goto L_C014FC4;
L_C014F2C:;
    v0_1 = (unsigned char)(*(signed char *)((v0_0 + 0x4))) != 4;
    if (v0_1)
        goto L_C014F3C;
    v0_1 = (*(signed char *)0xC7F301E) != 0;
    if (v0_1)
        goto L_C014FC4;
L_C014F3C:;
    ending_spawn_obj_t03((*(signed char *)((v0_0 + 0x4))));
    goto L_C014FC4;
L_C014F04:;
    ending_spawn_obj_t0e((*(signed char *)((v0_0 + 0x4))));
    goto L_C014FC4;
L_C014EF4:;
    snd_play_ending_voice((*(signed char *)((R13 + 0x55))), (*(signed char *)((v0_0 + 0x4))));
    goto L_C014FC4;
L_C014EE8:;
    snd_play_ending_se((*(signed char *)((v0_0 + 0x4))));
    goto L_C014FC4;
L_C014ED8:;
    (((struct o0_uchar *)0xC361C5D)->v) = (*(signed char *)((v0_0 + 0x4)));
    bgm_play_by_index((*(signed char *)0xC361C5D));
    goto L_C014FC4;
L_C014ED0:;
    *(unsigned short *)((R13 + 0x14)) = v0_1;
    goto L_C014FC4;
L_C014EC8:;
    *(unsigned short *)((R13 + 0x16)) = v0_1;
    goto L_C014FC4;
L_C014E74:;
    game_reset_objects();
    *(float *)0x0C361C70 = 0.0f;
    *(float *)0x0C361C6C = 0.0f;
    *(float *)0x0C361C68 = 0.0f;
    *(float *)0x0C361C64 = 0.0f;
    goto L_C014FC4;
}


int menu_stage_select_auto_next_step(int a4)
{
    register int t0;
    register int t1;
    register int t2;
    register int t3;

    t0 = *(signed char *)0xC7F2EE7;
    if ((unsigned char)t0 != 0) {
        if ((unsigned char)t0 != 1) {
            if ((unsigned char)t0 != 2) {
                if ((unsigned char)t0 == 3) {
                    t1 = *(signed char *)0xC7F2EE8;
                    if ((unsigned char)t1 != 0) {
                        if ((unsigned char)t1 != 1) {
                            if ((unsigned char)t1 != 2) {
                                (((struct o1_uchar *)0xC7F2EE6)->v) =
                                    ((*(signed char *)0xC7F2EE7) + 0x1);
                                (((struct o2_uchar *)0xC7F2EE6)->v) = 0x0;
                                *(unsigned short *)0xC7F3036 = 0x1E;
                                t1 = 0x1E;
                            } else {
                                if (((*(int *)(((signed char)((((a4 << 2) << 1) + a4) << 2) +
                                                0xC7F31F8))) &
                                     0x604) != 0) {
                                    *(unsigned short *)0xC7F3036 = 0x1;
                                }
                                t2 = *(short *)0xC7F3036;
                                *(unsigned short *)0xC7F3036 = (t2 - 1);
                                t3 = (short)(t2 - 1);
                                if ((int)(short)(t2 - 1) <= 0) {
                                    t2 = *(signed char *)0xC7F2EE8;
                                    (((struct o2_uchar *)0xC7F2EE6)->v) = (t2 + 0x1);
                                    t3 = (t2 + 0x1);
                                }
                                t1 = t3;
                            }
                            t2 = t1;
                        } else {
                            t1 = *(short *)0xC7F3036;
                            *(unsigned short *)0xC7F3036 = (t1 - 1);
                            t3 = (short)(t1 - 1);
                            if ((int)(short)(t1 - 1) <= 0) {
                                (((struct o2_uchar *)0xC7F2EE6)->v) =
                                    ((*(signed char *)0xC7F2EE8) + 0x1);
                                *(unsigned short *)0xC7F3036 = 0x78;
                                t3 = 0x78;
                            }
                            t2 = t3;
                        }
                        t1 = t2;
                    } else {
                        (((struct o2_uchar *)0xC7F2EE6)->v) = ((*(signed char *)0xC7F2EE8) + 0x1);
                        *(unsigned short *)0xC7F3036 = 0x78;
                        t2 = *(short *)0xC7F3036;
                        *(unsigned short *)0xC7F3036 = (t2 - 1);
                        t3 = (short)(t2 - 1);
                        if ((int)(short)(t2 - 1) <= 0) {
                            (((struct o2_uchar *)0xC7F2EE6)->v) =
                                ((*(signed char *)0xC7F2EE8) + 0x1);
                            *(unsigned short *)0xC7F3036 = 0x78;
                            t3 = 0x78;
                        }
                        t1 = t3;
                    }
                    t2 = t1;
                } else {
                    if ((unsigned char)t0 == 4) {
                        t1 = *(short *)0xC7F3036;
                        *(unsigned short *)0xC7F3036 = (t1 - 1);
                        t3 = (unsigned char)t0;
                        if ((int)(short)(t1 - 1) <= 0) {
                            (((struct o1_uchar *)0xC7F2EE6)->v) =
                                ((*(signed char *)0xC7F2EE7) + 0x1);
                            (((struct o2_uchar *)0xC7F2EE6)->v) = 0x0;
                            t3 = 0x0;
                        }
                        t0 = t3;
                    } else {
                        (((struct o0_uchar *)0xC7F2EE6)->v) = 0x63;
                        (((struct o1_uchar *)0xC7F2EE6)->v) = 0x0;
                        t0 = 0x0;
                    }
                    t2 = t0;
                }
                return t2;
            }
            t0 = *(signed char *)0xC7F2EE8;
            if ((unsigned char)t0 != 0) {
                if ((unsigned char)t0 == 1) {
                    t0 = *(short *)0xC7F3036;
                    *(unsigned short *)0xC7F3036 = (t0 - 1);
                    t1 = (short)(t0 - 1);
                    if ((int)(short)(t0 - 1) <= 0) {
                        t0 = *(signed char *)0xC7F2EE8;
                        (((struct o2_uchar *)0xC7F2EE6)->v) = (t0 + 0x1);
                        t1 = (t0 + 0x1);
                    }
                    return t1;
                }
                (((struct o1_uchar *)0xC7F2EE6)->v) = ((*(signed char *)0xC7F2EE7) + 0x1);
                (((struct o2_uchar *)0xC7F2EE6)->v) = 0x0;
                t0 = 0x7;
                if ((int)(*(signed char *)((
                        ((unsigned char)((unsigned short)a4 * (unsigned short)0x78) + 0xC7F2DF0) +
                        0x56))) >= (int)0x7) {
                    t0 = 0x8;
                }
                menu_ui_spawn_25(
                    a4,
                    (*(signed char *)((
                        ((unsigned char)((unsigned short)a4 * (unsigned short)0x78) + 0xC7F2DF0) +
                        0x56))),
                    t0);
                t0 = *(signed char *)((
                    ((unsigned char)((unsigned short)a4 * (unsigned short)0x78) + 0xC7F2DF0) +
                    0x56));
                if (((int)t0 > 0) && ((int)t0 <= (int)0xA)) {
                    return menu_ui_spawn_36((*(signed char *)((
                        ((unsigned char)((unsigned short)a4 * (unsigned short)0x78) + 0xC7F2DF0) +
                        0x56))));
                }
                return 0x56;
            }
            t0 = menu_find_cursor_task();
            t1 = *(signed char *)((t0 + 0x8));
            t2 = t1;
            if (t1 != 2) {
            } else {
                t1 = *(signed char *)((t0 + 0x9));
                t0 = t1;
                if (t1 != 3) {
                } else {
                    (((struct o2_uchar *)0xC7F2EE6)->v) = ((*(signed char *)0xC7F2EE8) + 0x1);
                    *(unsigned short *)0xC7F3036 = 0x3C;
                    t1 = *(signed char *)((
                        ((unsigned char)((unsigned short)a4 * (unsigned short)0x78) + 0xC7F2DF0) +
                        0x56));
                    t3 = t1;
                    if (t1 != 7) {
                    } else {
                        t1 = 0x74;
                        if ((*(signed char *)((
                                ((unsigned char)((unsigned short)a4 * (unsigned short)0x78) +
                                 0xC7F2DF0) +
                                0x74))) != 0) {
                        } else {
                            cam_reset_shake(0x5, 0x3C, 0x2, 0x5);
                            (((struct o74_uchar *)((
                                  (unsigned char)((unsigned short)a4 * (unsigned short)0x78) +
                                  0xC7F2DF0)))
                                 ->v) = 0x1;
                            *(unsigned short *)0xC7F3036 = 0x78;
                            t1 = 0x78;
                        }
                        t3 = t1;
                    }
                    t0 = t3;
                }
                t2 = t0;
            }
            return t2;
        }
    } else {
        (((struct o1_uchar *)0xC7F2EE6)->v) = ((*(signed char *)0xC7F2EE7) + 0x1);
    }
    (((struct o1_uchar *)0xC7F2EE6)->v) = ((*(signed char *)0xC7F2EE7) + 0x1);
    (((struct o2_uchar *)0xC7F2EE6)->v) = 0x0;
    return menu_set_next_cpu_opponent(a4);
}

int eyecatch_tick_title_tile(int a4)
{

    register int R1;
    register int R2;
    register int R3;
    register int R7;
    register int R10;
    register int R12;
    register int R13;
    register int R14;
    register float F3;
    register float F5;
    register float F10;
    register int T_;
    register int FPUL_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register float w0_0;
    register float w0_1;
    register float w0_2;
    v0_1 = a4;
    v0_0 = R14;
    v0_2 = R13;
    v0_3 = (*(int *)0xC7F3028) == 0;
    R14 = (v0_1);
    if (v0_3)
        goto L_C015FEE;
L_C0161A8:;
    v0_1 = *(signed char *)((R14 + 0x7));
    v0_0 = (v0_1);
    if ((v0_1 == 0))
        goto L_C0161B8;
    return eyecatch_draw_tile(R14);
L_C0161B8:;
    return v0_0;
L_C015FEE:;
    v0_1 = *(signed char *)((R14 + 0x0));
    v0_0 = ((unsigned char)v0_1);
    R13 = (0x0);
    w0_0 = (0.0f);
    if (((unsigned char)v0_1 == 0))
        goto L_C016002;
    if ((v0_0 == 1))
        goto L_C016054;
    goto L_C0161A8;
L_C016054:;
    v0_2 = *(signed char *)((R14 + 0x1));
    v0_0 = ((unsigned char)v0_2);
    v0_1 = (0xC361C78);
    if (((unsigned char)v0_2 == 0))
        goto L_C016072;
    if ((v0_0 == 1))
        goto L_C0160DC;
    if ((v0_0 == 2))
        goto L_C016140;
    if ((v0_0 != 3))
        goto L_C01606E;
    *(unsigned char *)((R14 + 0x0)) = ((*(signed char *)((R14 + 0x0))) + 0x1);
    *(unsigned char *)((R14 + 0x3)) = R13;
    *(unsigned char *)((R14 + 0x2)) = R13;
    *(unsigned char *)((R14 + 0x1)) = R13;
    *(unsigned char *)((R14 + 0x7)) = R13;
    goto L_C0161A8;
L_C01606E:;
    goto L_C0161A8;
L_C016140:;
    v0_1 = *(signed char *)((R14 + 0x2));
    v0_0 = ((unsigned char)v0_1);
    if (((unsigned char)v0_1 == 0))
        goto L_C016150;
    if ((v0_0 == 1))
        goto L_C016172;
    goto L_C0161A8;
L_C016172:;
    obj_step_pos_vel_acc(R14);
    v0_0 = !(((((struct o20_float *)(R14))->v)) > 586.0f);
    if (v0_0)
        goto L_C0161A8;
    *(unsigned char *)((R14 + 0x1)) = ((*(signed char *)((R14 + 0x1))) + 0x1);
    *(unsigned char *)((R14 + 0x3)) = R13;
    *(unsigned char *)((R14 + 0x2)) = R13;
    goto L_C0161A8;
L_C016150:;
    *(unsigned char *)((R14 + 0x2)) = ((*(signed char *)((R14 + 0x2))) + 0x1);
    (((struct o28_float *)(R14))->v) = w0_0;
    (((struct o34_float *)(R14))->v) = w0_0;
    (((struct o2C_float *)(R14))->v) = w0_0;
    (((struct o38_float *)(R14))->v) = 0.75f;
    (((struct o30_float *)(R14))->v) = w0_0;
    (((struct o3C_float *)(R14))->v) = w0_0;
    goto L_C016172;
L_C0160DC:;
    v0_2 = *(signed char *)((R14 + 0x2));
    v0_0 = ((unsigned char)v0_2);
    if (((unsigned char)v0_2 == 0))
        goto L_C0160EC;
    if ((v0_0 == 1))
        goto L_C016124;
    goto L_C0161A8;
L_C016124:;
    v0_0 = *(int *)((R14 + 0x8));
    *(unsigned int *)((R14 + 0x8)) = (v0_0 - 1);
    if (((v0_0 - 1) != 0))
        goto L_C0161A8;
    *(unsigned char *)((R14 + 0x1)) = ((*(signed char *)((R14 + 0x1))) + 0x1);
    *(unsigned char *)((R14 + 0x3)) = R13;
    *(unsigned char *)((R14 + 0x2)) = R13;
    goto L_C0161A8;
L_C0160EC:;
    v0_0 = (unsigned char)(*(signed char *)((v0_1 + 0x1))) != 3;
    if (v0_0)
        goto L_C0161A8;
    *(unsigned char *)((R14 + 0x2)) = ((*(signed char *)((R14 + 0x2))) + 0x1);
    w0_0 = math_rand_float();
    v0_0 = (0xC0161C4);
    w0_1 = (w0_0);
    w0_1 = (2.14748365e+09f);
    w0_2 = ((w0_0 * 255.0f));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_0 * 255.0f)))
        goto L_C016114;
    w0_0 = (w0_2 - (w0_1 + w0_1));
    w0_1 = ((w0_1 + w0_1));
    w0_2 = w0_0;
L_C016114:;
    *(unsigned int *)((R14 + 0x8)) = (((int)((unsigned int)(int)w0_2 % (unsigned int)0x1E)) + 0x1);
    FPUL_ = ((int)w0_2);
    goto L_C0161A8;
L_C016072:;
    (((struct o10_float *)(R14))->v) = (((((struct o10_float *)(R14))->v)) + 0.0384615362f);
    v0_0 = (unsigned char)(*(signed char *)((v0_1 + 0x1))) == 2;
    FPUL_ = (0x3D1D89D8);
    if (v0_0)
        goto L_C01608C;
    goto L_C0161A8;
L_C01608C:;
    *(unsigned char *)((R14 + 0x1)) = ((*(signed char *)((R14 + 0x1))) + 0x1);
    *(unsigned char *)((R14 + 0x3)) = R13;
    *(unsigned char *)((R14 + 0x2)) = R13;
    (((struct o10_float *)(R14))->v) = 1.0f;
    goto L_C0161A8;
L_C016002:;
    *(unsigned char *)((R14 + 0x0)) = ((*(signed char *)((R14 + 0x0))) + 0x1);
    *(unsigned char *)((R14 + 0x7)) = 0x1;
    *(unsigned char *)((R14 + 0xC)) = R13;
    v0_0 = *(signed char *)((R14 + 0x5));
    (((struct o1C_float *)(R14))->v) =
        (*(float *)((((((unsigned char)v0_0 << 2) << 1) + 0xC17EB2C) + 0x0)));
    (((struct o20_float *)(R14))->v) =
        ((((struct o4_float *)(((((unsigned char)v0_0 << 2) << 1) + 0xC17EB2C)))->v));
    (((struct o18_float *)(R14))->v) = 1.5f;
    (((struct o14_float *)(R14))->v) = 1.5f;
    (((struct o24_float *)(R14))->v) = 6.00099993f;
    (((struct o44_uint *)(R14))->v) =
        (*(int *)(((((unsigned char)(*(signed char *)((R14 + 0x5))) << 2) + 0xC17EA30) + 0x0)));
    (((struct o10_float *)(R14))->v) = w0_0;
    goto L_C016054;
}

int eyecatch_update(int a4, int a5, int a6, int a7, float f4, float f5, float f6, float f7, float f8,
                 float f9, float f10)
{
    int stk[4];

    register int R1;
    register int R2;
    register int R3;
    register float F0;
    register int T_;
    register int FPUL_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register int v0_4;
    register int v0_5;
    register int v0_6;
    register int v0_7;
    int v0_8;
    register int v0_9;
    register float w0_0;
    register float w0_1;
    register float w0_2;
    register float w0_3;
    register float w0_4;
    v0_6 = a4;
    v0_1 = a5;
    v0_2 = a6;
    *(unsigned int *)(((int)stk + 12)) = 0x0;
    v0_5 = *(signed char *)0xC361C78;
    v0_4 = ((unsigned char)v0_5);
    v0_3 = (0xFFFFFFFF);
    v0_0 = (0xC361C78);
    if (((unsigned char)v0_5 == 0))
        goto L_C015926;
    if ((v0_4 != 1))
        goto L_C01591A;
L_C015A40:;
    v0_1 = ((int (*)(int, int, int, int, float, float, float, float, float, float, float))(
        eyecatch_update_tiles))(v0_6, v0_1, v0_2, a7, f4, f5, f6, f7, f8, f9, f10);
    if (((*(int *)0xC7F3028) != 0))
        goto L_C015AB0;
    v0_2 = *(signed char *)(((v0_0 + 0x1) + 0x0));
    v0_4 = ((unsigned char)v0_2);
    v0_6 = ((v0_0 + 0x1));
    v0_1 = (0xC361C7C);
    if (((unsigned char)v0_2 == 0))
        goto L_C015A6A;
    if ((v0_4 == 1))
        goto L_C015A74;
    if ((v0_4 == 2))
        goto L_C015A84;
    if ((v0_4 == 3))
        goto L_C015A92;
L_C015A92:;
    v0_1 = (((struct o0_short *)0xC361C7A)->v);
    (((struct o0_ushort *)0xC361C7A)->v) = (v0_1 - 1);
    if (((short)(v0_1 - 1) != 0))
        goto L_C015AB0;
    *(unsigned int *)(((int)stk + 12)) = 0x1;
    *(unsigned char *)((v0_0 + 0x0)) = ((*(signed char *)((v0_0 + 0x0))) + 0x1);
L_C015AB0:;
    return (*(int *)(((int)stk + 12)));
L_C015A84:;
    if (((*(signed char *)0xC7F3082) != 0))
        goto L_C015A92;
L_C015A8C:;
    *(unsigned char *)((v0_0 + 0x1)) = ((*(signed char *)((v0_0 + 0x1))) + 0x1);
    goto L_C015A92;
L_C015A74:;
    v0_2 = *(short *)((v0_1 + 0x0));
    *(unsigned short *)((v0_1 + 0x0)) = (v0_2 - 1);
    if (((int)(short)(v0_2 - 1) < 0))
        goto L_C015A8C;
    goto L_C015A92;
L_C015A6A:;
    *(unsigned char *)((v0_6 + 0x0)) = ((*(signed char *)((v0_6 + 0x0))) + 0x1);
    *(unsigned short *)((v0_1 + 0x0)) = 0x1A;
    goto L_C015A74;
L_C01591A:;
    if (!((v0_4 != 2)))
        goto L_C015AAC;
    goto L_C015AAC;
L_C015AAC:;
    *(unsigned int *)(((int)stk + 12)) = 0x1;
    goto L_C015AB0;
L_C015926:;
    *(unsigned char *)((v0_0 + 0x0)) = ((*(signed char *)((v0_0 + 0x0))) + 0x1);
    (((struct o0_ushort *)0xC361C7A)->v) = 0x12C;
    (((struct o4_ushort *)0xC361C7A)->v) = 0x63;
    eyecatch_init_tiles();
    v0_6 = (0x14);
    v0_1 = (0xC17E9C0);
    v0_2 = (0xC361C80);
    v0_4 = (0xC361C80);
    v0_5 = (0x14);
L_C015964:;
    if ((v0_6 != 0))
        goto L_C01595C;
    w0_3 = *(float *)0xC015BD8;
    w0_4 = math_rand_float();
    v0_6 = (0xC0DF940);
    w0_0 = (w0_3);
    w0_2 = (2.14748365e+09f);
    w0_1 = ((w0_4 * w0_3));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_4 * w0_3)))
        goto L_C015982;
    w0_1 = ((w0_1 - (w0_2 + w0_2)));
L_C015982:;
    *(unsigned char *)(((int)stk + 8)) =
        (*(signed char *)((0xC17EA84 + ((int)((unsigned int)(int)w0_1 % (unsigned int)0x8)))));
    w0_3 = math_rand_float();
    w0_2 = (2.14748365e+09f);
    w0_1 = ((w0_3 * w0_0));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_3 * w0_0)))
        goto L_C0159A6;
    w0_1 = ((w0_1 - (w0_2 + w0_2)));
L_C0159A6:;
    v0_6 = (int)((unsigned int)(int)w0_1 % (unsigned int)0x4);
    *(unsigned int *)(((int)stk + 4)) = (0xC17EA34 + (signed char)(((v0_6 << 2) + v0_6) << 2));
    v0_8 = *(signed char *)(((int)stk + 8));
    *(unsigned int *)(((int)stk + 0)) = v0_8;
    v0_7 = (0x0);
    v0_6 = ((signed char)(((v0_6 << 2) + v0_6) << 2));
    FPUL_ = ((int)w0_1);
    if (((int)v0_8 <= 0))
        goto L_C015A40;
L_C0159CC:;
    w0_3 = math_rand_float();
    w0_2 = (2.14748365e+09f);
    w0_1 = ((w0_3 * w0_0));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_3 * w0_0)))
        goto L_C0159E2;
    w0_1 = ((w0_1 - (w0_2 + w0_2)));
L_C0159E2:;
    v0_9 = (int)((unsigned int)(int)w0_1 % (unsigned int)0x7);
    v0_8 = (v0_9);
    FPUL_ = ((int)w0_1);
    if (((signed char)v0_9 != (signed char)v0_3))
        goto L_C015A00;
    v0_8 = ((0x7 & (v0_8 + 0x1)));
L_C015A00:;
    w0_3 = math_rand_float();
    w0_2 = (2.14748365e+09f);
    w0_1 = ((w0_3 * w0_0));
    FPUL_ = (0x4F000000);
    if ((2.14748365e+09f > (w0_3 * w0_0)))
        goto L_C015A16;
    w0_1 = ((w0_1 - (w0_2 + w0_2)));
L_C015A16:;
    *(unsigned int *)(((((*(signed char *)(((*(int *)(((int)stk + 4))) +
                                            ((int)((unsigned int)(int)w0_1 % (unsigned int)v0_5)))))
                         << 2) +
                        v0_4) +
                       0x0)) = (*(int *)((((signed char)v0_8 << 2) + 0xC17EA10)));
    v0_9 = (int)(v0_7 + 0x1) < (int)(*(int *)(((int)stk + 0)));
    v0_3 = (v0_8);
    v0_7 = ((v0_7 + 0x1));
    FPUL_ = ((int)w0_1);
    if (v0_9)
        goto L_C0159CC;
    goto L_C015A40;
L_C01595C:;
    *(unsigned int *)((v0_2 + 0x0)) = (*(int *)((v0_1 + 0x0)));
    v0_6 = ((v0_6 - 1));
    v0_1 = ((v0_1 + 0x4));
    v0_2 = ((v0_2 + 0x4));
    goto L_C015964;
}

int pl_apply_air_control(int a4)
{
    register int t0;
    register int t1;
    register int t2;
    register int t4;
    register float u0;
    register float u1;

    t0 = (((struct o2DC_int *)(a4))->v);
    t1 = t0;
    if ((t0 & 240) == 0) {
    } else {
        t0 = pl_stick_dir_angle(a4);
        t2 = *(short *)0xC7F31E0;
        t1 = *(signed char *)((a4 + 0x721B));
        if ((t1 != 0) && (t1 != 1)) {
            if (t1 == 2) {
                u0 = (((struct o34_float *)((
                           (((short)(*(signed char *)((a4 + 0x4))) * (short)0x98) + 0xC339540) +
                           (unsigned char)((unsigned short)(*(
                                               signed char *)(((0x71F1 + a4) + 0x0))) *
                                           (unsigned short)0x4C))))
                          ->v);
                u1 = ((((struct o20_float *)(a4))->v));
                u1 = u1 + u0 * (math_cos_angle16((0x14000 - (unsigned short)(t0 + t2))));
                (((struct o20_float *)(a4))->v) = u1;
                u0 = (((struct o34_float *)((
                           (0xC339540 + ((short)(*(signed char *)((a4 + 0x4))) * (short)0x98)) +
                           (unsigned char)((unsigned short)(*(
                                               signed char *)(((0x71F1 + a4) + 0x0))) *
                                           (unsigned short)0x4C))))
                          ->v);
                u1 = ((((struct o28_float *)(a4))->v));
                u1 = u1 + u0 * (math_sin_angle16((0x14000 - (unsigned short)(t0 + t2))));
                (((struct o28_float *)(a4))->v) = u1;
                t4 = 0x34;
            } else {
                if (t1 != 3) {
                    if (t1 != 4) {
                        t4 = t1;
                        if (t1 == 5) {
                        } else {
                            u0 = (((struct o1C_float *)((
                                       (((short)(*(signed char *)((a4 + 0x4))) * (short)0x98) +
                                        0xC339540) +
                                       (unsigned char)((unsigned short)(*(
                                                           signed char *)(((0x71F1 + a4) + 0x0))) *
                                                       (unsigned short)0x4C))))
                                      ->v);
                            u1 = ((((struct o20_float *)(a4))->v));
                            u1 =
                                u1 + u0 * (math_cos_angle16((0x14000 - (unsigned short)(t0 + t2))));
                            (((struct o20_float *)(a4))->v) = u1;
                            u0 = (((struct o1C_float *)((
                                       (0xC339540 +
                                        ((short)(*(signed char *)((a4 + 0x4))) * (short)0x98)) +
                                       (unsigned char)((unsigned short)(*(
                                                           signed char *)(((0x71F1 + a4) + 0x0))) *
                                                       (unsigned short)0x4C))))
                                      ->v);
                            u1 = ((((struct o28_float *)(a4))->v));
                            u1 =
                                u1 + u0 * (math_sin_angle16((0x14000 - (unsigned short)(t0 + t2))));
                            (((struct o28_float *)(a4))->v) = u1;
                            t4 = 0x1C;
                        }
                        t1 = t4;
                    } else {
                        u0 = (((struct o1C_float *)((
                                   (((short)(*(signed char *)((a4 + 0x4))) * (short)0x98) +
                                    0xC339540) +
                                   (unsigned char)((unsigned short)(*(
                                                       signed char *)(((0x71F1 + a4) + 0x0))) *
                                                   (unsigned short)0x4C))))
                                  ->v);
                        u1 = ((((struct o20_float *)(a4))->v));
                        u1 = u1 + u0 * (math_cos_angle16((0x14000 - (unsigned short)(t0 + t2))));
                        (((struct o20_float *)(a4))->v) = u1;
                        u0 = (((struct o1C_float *)((
                                   (0xC339540 +
                                    ((short)(*(signed char *)((a4 + 0x4))) * (short)0x98)) +
                                   (unsigned char)((unsigned short)(*(
                                                       signed char *)(((0x71F1 + a4) + 0x0))) *
                                                   (unsigned short)0x4C))))
                                  ->v);
                        u1 = ((((struct o28_float *)(a4))->v));
                        u1 = u1 + u0 * (math_sin_angle16((0x14000 - (unsigned short)(t0 + t2))));
                        (((struct o28_float *)(a4))->v) = u1;
                        t1 = 0x1C;
                    }
                    t4 = t1;
                } else {
                    u0 = (((struct o30_float *)((
                               (((short)(*(signed char *)((a4 + 0x4))) * (short)0x98) + 0xC339540) +
                               (unsigned char)((unsigned short)(*(
                                                   signed char *)(((0x71F1 + a4) + 0x0))) *
                                               (unsigned short)0x4C))))
                              ->v);
                    u1 = ((((struct o20_float *)(a4))->v));
                    u1 = u1 + u0 * (math_cos_angle16((0x14000 - (unsigned short)(t0 + t2))));
                    (((struct o20_float *)(a4))->v) = u1;
                    u0 = (((struct o30_float *)((
                               (0xC339540 + ((short)(*(signed char *)((a4 + 0x4))) * (short)0x98)) +
                               (unsigned char)((unsigned short)(*(
                                                   signed char *)(((0x71F1 + a4) + 0x0))) *
                                               (unsigned short)0x4C))))
                              ->v);
                    u1 = ((((struct o28_float *)(a4))->v));
                    u1 = u1 + u0 * (math_sin_angle16((0x14000 - (unsigned short)(t0 + t2))));
                    (((struct o28_float *)(a4))->v) = u1;
                    t4 = 0x30;
                }
            }
            t1 = t4;
        } else {
            u0 = (((struct o1C_float *)((
                       (((short)(*(signed char *)((a4 + 0x4))) * (short)0x98) + 0xC339540) +
                       (unsigned char)((unsigned short)(*(signed char *)(((0x71F1 + a4) + 0x0))) *
                                       (unsigned short)0x4C))))
                      ->v);
            u1 = ((((struct o20_float *)(a4))->v));
            u1 = u1 + u0 * (math_cos_angle16((0x14000 - (unsigned short)(t0 + t2))));
            (((struct o20_float *)(a4))->v) = u1;
            u0 = (((struct o1C_float *)((
                       (0xC339540 + ((short)(*(signed char *)((a4 + 0x4))) * (short)0x98)) +
                       (unsigned char)((unsigned short)(*(signed char *)(((0x71F1 + a4) + 0x0))) *
                                       (unsigned short)0x4C))))
                      ->v);
            u1 = ((((struct o28_float *)(a4))->v));
            u1 = u1 + u0 * (math_sin_angle16((0x14000 - (unsigned short)(t0 + t2))));
            (((struct o28_float *)(a4))->v) = u1;
            t1 = 0x1C;
        }
    }
    return t1;
}
