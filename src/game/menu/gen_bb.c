/* Straight-line functions with calls and guards (batch gen_bb): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

struct o0_int {
    int v;
};
struct o14_uchar {
    char p[0x14];
    unsigned char v;
};
struct o15_uchar {
    char p[0x15];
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
struct o28_float {
    char p[0x28];
    float v;
};
struct o2C_uchar {
    char p[0x2C];
    unsigned char v;
};
struct o2D_uchar {
    char p[0x2D];
    unsigned char v;
};
struct o2DC_int {
    char p[0x2DC];
    int v;
};
struct o31_uchar {
    char p[0x31];
    unsigned char v;
};
struct o4_int {
    char p[0x4];
    int v;
};
struct o719E_short {
    char p[0x719E];
    short v;
};
struct o71CC_int {
    char p[0x71CC];
    int v;
};
struct o71CC_uint {
    char p[0x71CC];
    unsigned int v;
};
struct o7236_uchar {
    char p[0x7236];
    unsigned char v;
};
struct o8_int {
    char p[0x8];
    int v;
};
struct oF2_short {
    char p[0xF2];
    short v;
};
struct oF2_ushort {
    char p[0xF2];
    unsigned short v;
};
int vmu_menu_load_flow_dispatch(int, int, int, int);
int vmu_menu_select_port(int, int);
int vmu_menu_spawn_slot_grid(int);
int vmu_menu_move_slot_cursor(int);
int ui_sprite_queue_clear_count(void);
int ui_sprite_queue_flush(void);
int draw_world(void);
int draw_frame_should_skip(void);
int ui_draw_no_intro_bar(void);
int fx_spawn_ground_burst(int, int);
int pl_held_item_release(int);
int pl_state26_climb_by_stick(int);
int pl_can_release_held_item(int);
int snd_play_floor_footstep_se(int, int, int);
int nl_set_user_clip_lists(int, int, int, int, int);
int nl_set_user_clip_mode(int, int);
int nlSetLightColor(float, float, float);
int nlLoadMatrix(int);
int nlSelectMatrixStack(int);
int nlTranslate(float, float, float);
int nlPerspective(int, float, float, float);
int fx_spawn_falling_sprite_kind85(int, int);
int fx_spawn_eight_point_effect(int, int);
int fx_spawn_on_player_part(int, int, int, int, int, int, int, int);
int gfx_set_background_color(int, int, int);
float math_cos_angle16(int);
float math_sin_angle16(int);
int nlUnitMatrix(void);
int obj_set_mode_owner(int, int, int);
int pl_apply_motion_translation(int);
int pl_apply_velocity(int);
int pl_change_state(int, int, int);
int pl_end_action_choose_state(int, int, int, int, int, int, int, int, int, int, int, int);
int pl_start_motion(int, int, int);
int pl_step_motion(int);
int snd_play_side_se(int, int);
int stage_draw_lights(void);
int ui_draw_hud(void);
int ui_fade_draw(void);
int vmu_menu_pad_pressed(int);
int vmu_menu_scan_port_masks(int);
int vmu_menu_spawn_message(int);
extern int vmu_menu_update_objs();
int game_draw_frame(void);
int pl_mode15_cls08_f0(int a4);
int pl_state26_phase2(int a4);
int vmu_menu_step_load_slot_select(int a4, int a5, int a6, int a7);

int game_draw_frame(void)
{
    register int t0;
    int t1;
    register int t2;
    register int t3;
    register int t4;
    register int t5;
    int t6;
    register int t7;

    t7 = draw_frame_should_skip();
    if (t7 != 0) {
        return ui_sprite_queue_clear_count();
    }
    if ((*(signed char *)0xC7F31D0) != 0) {
        if (((*(signed char *)0xC7F300B) == 0) && ((t0 = *(signed char *)0xC7F300E, t0 == 0) &&
                                                   (t1 = *(signed char *)0xC494D20, t1 == 0))) {
            (((struct o15_uchar *)0xC7F31BC)->v) = ((*(signed char *)0xC7F31D1) - 1);
        }
        t0 = *(signed char *)0xC7F31D0;
        if (t0 != 1) {
            if (t0 != 2) {
            } else {
                gfx_set_background_color(0xFFFF0000, 0xFFFF0000, 0xFFFF0000);
            }
        } else {
            gfx_set_background_color(0xFFC0C0C0, 0xFFC0C0C0, 0xFFC0C0C0);
        }
        if ((int)(*(signed char *)0xC7F31D1) > 0) {
        } else {
            (((struct o15_uchar *)0xC7F31BC)->v) = 0x0;
            (((struct o14_uchar *)0xC7F31BC)->v) = 0x0;
        }
    } else {
        gfx_set_background_color(((((struct o0_int *)0xC7F31BC)->v)),
                                 ((((struct o4_int *)0xC7F31BC)->v)),
                                 ((((struct o8_int *)0xC7F31BC)->v)));
        if ((*(signed char *)0xC7F319E) == 0) {
            *(unsigned int *)0xC321190 = 0x0;
            nlSelectMatrixStack(0x3);
            nlUnitMatrix();
            nlPerspective(0x1D28, 1.33333325f, 0.299999982f, 12000.0f);
            nlSelectMatrixStack(0x2);
            nlLoadMatrix(0xC7F2A24);
            draw_world();
        } else {
            nl_set_user_clip_lists(0x0, 0x0, 0x9, 0xE, 0x5);
            nlSelectMatrixStack(0x3);
            nlUnitMatrix();
            nlTranslate(-0.5f, 0.0f, 0.0f);
            nlPerspective(0x1D28, 2.66666651f, 0.299999982f, 12000.0f);
            nlSelectMatrixStack(0x2);
            nlLoadMatrix(0xC7F2A24);
            *(unsigned int *)0xC321190 = 0x2;
            draw_world();
            nl_set_user_clip_mode(0xF, 0x2);
            nl_set_user_clip_lists(0x0, 0x0, 0x9, 0xE, 0x5);
            nlSelectMatrixStack(0x3);
            nlUnitMatrix();
            nlTranslate(0.5f, 0.0f, 0.0f);
            nlPerspective(0x1D28, 2.66666651f, 0.299999982f, 12000.0f);
            nlSelectMatrixStack(0x2);
            nlLoadMatrix(0xC7F2C20);
            *(unsigned int *)0xC321190 = 0x3;
            draw_world();
            nl_set_user_clip_mode(0xF, 0x3);
            nl_set_user_clip_lists(0x0, 0x0, 0x9, 0xE, 0x5);
            *(unsigned int *)0xC321190 = 0x0;
            ui_draw_no_intro_bar();
            nl_set_user_clip_mode(0xF, 0x0);
        }
    }
    if (((unsigned char)(*(signed char *)0xC7F2EE4) == 4) &&
        ((t2 = *(signed char *)0xC7F302C, (int)t2 >= (int)0x1) &&
         ((t3 = *(signed char *)0xC7F2F03, t3 == 0) &&
          ((t4 = *(signed char *)0xC7F300B, t4 == 0) &&
           ((t5 = *(signed char *)0xC7F300E, t5 == 0) &&
            (t6 = *(signed char *)0xC494D20, t6 == 0)))))) {
        ui_draw_hud();
    }
    nlSetLightColor(1.0f, 1.0f, 1.0f);
    stage_draw_lights();
    ui_sprite_queue_flush();
    return ui_fade_draw();
}

int pl_mode15_cls08_f0(int a4)
{
    int stk[9];
    register int t0;
    register int t2;
    register float u27;
    register float u32;

    t0 = pl_step_motion(a4);
    if ((signed char)t0 != 0) {
        t2 = pl_can_release_held_item(a4);
        if ((signed char)t2 != 0) {
            pl_held_item_release(a4);
            (((struct o7236_uchar *)(a4))->v) = 0x0;
            (((struct o71CC_uint *)(a4))->v) = 0x0;
        } else {
            obj_set_mode_owner(((((struct o71CC_int *)(a4))->v)), 0x5,
                               (*(signed char *)((a4 + 0x3))));
        }
        return (pl_end_action_choose_state(
            a4, 0x0, 0x0, 0x0, *(int *)((int)stk + 16), *(int *)((int)stk + 16 + 4),
            *(int *)((int)stk + 16 + 8), *(int *)((int)stk + 16 + 12), *(int *)((int)stk + 16 + 16),
            *(int *)((int)stk + 16 + 20), *(int *)((int)stk + 16 + 24),
            *(int *)((int)stk + 16 + 28)));
    }
    if ((unsigned short)((((struct o719E_short *)(a4))->v)) == 20) {
        obj_set_mode_owner(((((struct o71CC_int *)(a4))->v)), 0xD, (*(signed char *)((a4 + 0x3))));
    }
    if ((unsigned short)((((struct o719E_short *)(a4))->v)) == 10) {
        *(int *)((int)stk + 12) = 0xC14EB88;
        *(int *)((int)stk + 8) = 0xC14EB7C;
        *(int *)((int)stk + 4) = 0x43;
        *(int *)((int)stk + 0) = 0x14;
        fx_spawn_on_player_part((*(signed char *)((a4 + 0x3))), 0x0, 0x8, 0x1, 0x14, 0x43,
                                0xC14EB7C, 0xC14EB88);
    }
    if ((unsigned short)((((struct o719E_short *)(a4))->v)) == 19) {
        u27 = ((((struct o20_float *)(a4))->v));
        u27 = u27 +
              (*(float *)0xC0662C8) * (math_cos_angle16(((-(*(int *)((a4 + 0x30)))) + 0x14000)));
        *(float *)(((int)stk + 16)) = u27;
        u32 = ((((struct o28_float *)(a4))->v));
        u32 = u32 +
              (*(float *)0xC0662C8) * (math_sin_angle16(((-(*(int *)((a4 + 0x30)))) + 0x14000)));
        *(float *)(((int)stk + 24)) = u32;
        *(float *)(((int)stk + 20)) = ((((struct o24_float *)(a4))->v));
        if ((*(signed char *)((a4 + 0x27C))) == 2) {
            fx_spawn_ground_burst(((int)stk + 16), 0x1);
        } else {
            fx_spawn_eight_point_effect((*(signed char *)((a4 + 0x3))), ((int)stk + 16));
            fx_spawn_falling_sprite_kind85(((int)stk + 16), (unsigned short)((*(int *)((a4 + 0x30))) + 0x8000));
        }
    }
    return (pl_apply_motion_translation(a4));
}

int pl_state26_phase2(int a4)
{
    int stk[2];
    register int t1;

    if ((((((struct o2DC_int *)(a4))->v)) & 48) != 0) {
        t1 = pl_state26_climb_by_stick(a4);
        if ((signed char)t1 != 1) {
            if ((signed char)t1 != 2) {
                pl_step_motion(a4);
                pl_apply_velocity(a4);
                if (((((struct oF2_short *)(a4))->v)) == 0) {
                    snd_play_floor_footstep_se((*(signed char *)((a4 + 0x3))), (*(signed char *)((a4 + 0x27C))),
                                 0x0);
                    (((struct oF2_ushort *)(a4))->v) = 0x18;
                }
                if (((((struct oF2_short *)(a4))->v)) == 12) {
                    snd_play_floor_footstep_se((*(signed char *)((a4 + 0x3))), (*(signed char *)((a4 + 0x27C))),
                                 0x1);
                }
                (((struct oF2_ushort *)(a4))->v) = (((((struct oF2_short *)(a4))->v)) - 1);
                return 0xF2;
            }
            *(unsigned int *)((a4 + 0x30)) = (unsigned short)((*(int *)((a4 + 0x30))) + 0x8000);
            return pl_change_state(a4, 0x5, 0x5);
        }
        return pl_change_state(a4, 0x6, 0x0);
    }
    pl_start_motion(a4, 0x2, 0xD8);
    *(unsigned char *)((a4 + 0xA)) = 0x0;
    return 0x0;
}

int vmu_menu_step_load_slot_select(int a4, int a5, int a6, int a7)
{
    register int t0;
    register int t1;
    register int t2;

    t0 = *(signed char *)((a4 + 0x3));
    if (t0 != 0) {
        if (t0 != 1) {
            if (t0 != 2) {
                return t0;
            }
            return vmu_menu_load_flow_dispatch(a4, a5, a6, a7);
        }
    } else {
        *(unsigned char *)((a4 + 0x3)) = ((*(signed char *)((a4 + 0x3))) + 0x1);
        t0 = ((int (*)(int, int, int, int))(vmu_menu_update_objs))(a4, a5, a6, a7);
        vmu_menu_spawn_message(0x4);
        (((struct o2D_uchar *)(a4))->v) = 0x0;
        (((struct o2C_uchar *)(a4))->v) = 0x0;
        vmu_menu_spawn_slot_grid(0x1);
    }
    t0 = vmu_menu_scan_port_masks(
        a4); /* the original passes the menu object (mov r14,r4 in the delay slot) */
    if ((signed char)t0 == 0) {
        vmu_menu_move_slot_cursor(a4);
        t1 = vmu_menu_pad_pressed(0x2);
        if ((signed char)t1 != 0) {
            t1 = ((int (*)(void))(vmu_menu_update_objs))();
            *(unsigned char *)((a4 + 0x0)) = (*(signed char *)0xC362A80);
            return snd_play_side_se(0x0, 0x4E);
        }
        t1 = vmu_menu_pad_pressed(0x4);
        if ((signed char)t1 != 0) {
            t2 = 0x4E;
            if ((((int)0x1 << (int)(((*(signed char *)((a4 + 0x2C))) << 1) +
                                    (*(signed char *)((a4 + 0x2D))))) &
                 (*(int *)((a4 + 0xC)))) != 0) {
                *(unsigned char *)((a4 + 0x3)) = 0x2;
                (((struct o31_uchar *)(a4))->v) = 0x0;
                vmu_menu_select_port((*(signed char *)((a4 + 0x2C))), (*(signed char *)((a4 + 0x2D))));
                t2 = 0x4D;
            }
            return snd_play_side_se(0x0, t2);
        }
        return (signed char)t1;
    }
    return (signed char)t0;
}
