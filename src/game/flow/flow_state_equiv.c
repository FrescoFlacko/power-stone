/* mode 5..9 handlers, state predicates, HP gauge tick (0c054114-0c0559bc) */

/* named globals (symbols.txt) */
int game_update_power_form_bgm(void);
extern char g_game_substate[];
int fx_spawn_stage_corner_frame(int);
int obj_release_class(int);
int item_director_init(void);
struct o0_uchar {
    unsigned char v;
};
struct o1_uchar {
    char p[0x1];
    unsigned char v;
};
struct o2_uchar {
    char p[0x2];
    unsigned char v;
};
struct o3_uchar {
    char p[0x3];
    unsigned char v;
};
int bgm_stop_streams(void);
int game_clear_step_counters(void);
struct o71D4_short {
    char p[0x71D4];
    short v;
};
struct o71D4_ushort {
    char p[0x71D4];
    unsigned short v;
};
struct o71D6_short {
    char p[0x71D6];
    short v;
};
struct o71D8_short {
    char p[0x71D8];
    short v;
};
struct o71D8_ushort {
    char p[0x71D8];
    unsigned short v;
};
struct o720F_uchar {
    char p[0x720F];
    unsigned char v;
};
int game_get_power_form_side(void);
int bgm_set_volume(int, int);
int bgm_play_hen_00(void);
int bgm_play_hen_01(void);
typedef struct {
    char pad0;
    signed char level;
    char pad2;
    signed char flag_3;
    signed char flag_4;
    char pad5[5];
    unsigned short buttons;
} level_rec;

int pl_update_health_bar(int a4);

int game_is_all_stages_cleared(void)
{
    register int t0;

    t0 = *(signed char *)0xC7F3073;
    if (((unsigned char)t0 != 1) && ((unsigned char)t0 != 2)) {
        return 0x0;
    }
    if ((int)(*(signed char *)((
            (unsigned char)((unsigned short)(t0 + 0xFF) * (unsigned short)0x78) + 0xC7F2E46))) >
        (int)0x8) {
        return 0x1;
    }
    return 0x0;
}

int game_clear_round_objects(void)
{
    obj_release_class(0x2);
    obj_release_class(0x3);
    obj_release_class(0x4);
    obj_release_class(0x5);
    item_director_init();
    fx_spawn_stage_corner_frame(0x0);
    return fx_spawn_stage_corner_frame(0x1);
}

int game_flow_to_continue(void)
{
    bgm_stop_streams();
    (((struct o0_uchar *)0xC7F302C)->v) = 0x7;
    (((struct o1_uchar *)0xC7F302C)->v) = 0x0;
    (((struct o2_uchar *)0xC7F302C)->v) = 0x0;
    (((struct o3_uchar *)0xC7F302C)->v) = 0x0;
    return 0x0;
}

int game_mode_handler_5(void)
{
    register int t0;

    t0 = *(signed char *)g_game_substate;
    if (t0 != 0) {
        if (t0 != 1) {
            if (t0 != 2) {
                if (t0 != 3) {
                    if (t0 != 4) {
                        return t0;
                    }
                    return ((int (*)(void))(0xC05471C))();
                }
                return ((int (*)(void))(0xC054B50))();
            }
            return ((int (*)(void))(0xC054B04))();
        }
        return ((int (*)(void))(0xC054664))();
    }
    return ((int (*)(void))(0xC05417A))();
}

int game_mode_handler_6(void)
{
    register int t0;

    t0 = *(signed char *)g_game_substate;
    if (t0 != 0) {
        if (t0 != 1) {
            return ((int (*)(void))(0xC054DD0))();
        }
        return ((int (*)(void))(0xC054DC2))();
    }
    return ((int (*)(void))(0xC054DB4))();
}

int game_mode_handler_8(void)
{
    *(unsigned char *)0xC7F2EE4 = 0x6;
    return game_clear_step_counters();
}

int game_mode_handler_9(void)
{
    *(unsigned char *)((
        (0xC7E40C5 + (unsigned short)((unsigned short)((-(*(signed char *)0xC7F304F)) + 0x1) *
                                      (unsigned short)0x72D0)) +
        0x0)) = 0x0;
    return 0x0;
}

void game_frame_noop_hook(void)
{
}

int pl_update_health_bar(int a4)
{
    int t0;
    register int t1;
    register int t2;

    t2 = *(signed char *)((a4 + 0x720F));
    (((struct o720F_uchar *)(a4))->v) = (t2 - 1);
    if (((int)(unsigned char)(t2 - 1) <= 0) &&
        (t0 = (((struct o71D4_short *)(a4))->v), t1 = (((struct o71D6_short *)(a4))->v),
         (int)(t0 + 0x1) < (int)(t1 + 0x1))) {
        (((struct o71D4_ushort *)(a4))->v) = (((((struct o71D4_short *)(a4))->v)) + 0x1);
        (((struct o720F_uchar *)(a4))->v) = 0x28;
    }
    t0 = *(int *)0xC7F307C;
    t1 = t0;
    if ((t0 & 1) == 0) {
        t0 = 0x71D6;
        if ((int)(((((struct o71D8_short *)(a4))->v)) + 0x1) >
            (int)(((((struct o71D6_short *)(a4))->v)) + 0x1)) {
            (((struct o71D8_ushort *)(a4))->v) = (((((struct o71D8_short *)(a4))->v)) - 1);
            t0 = 0x71D8;
        }
        t1 = t0;
    }
    return t1;
}

int pl_update_health_bars_both(void)
{
    pl_update_health_bar(0xC7E40C4);
    return pl_update_health_bar(0xC7EB394);
}

int game_is_battle_active(void)
{
    int t1;

    if (((*(signed char *)0xC7F302C) == 3) && (t1 = *(signed char *)g_game_substate, t1 == 0)) {
        return 0x1;
    }
    return 0x0;
}

int game_should_end_effects(void)
{
    register int t0;

    t0 = *(signed char *)0xC7F302C;
    if ((t0 == 5) || (t0 == 9)) {
        *(unsigned char *)0xC7F3199 = 0x1;
    }
    return (*(signed char *)0xC7F3199);
}

int game_is_win_pose_over(void)
{
    int t1;

    if (((*(signed char *)0xC7F302C) == 5) &&
        (t1 = *(signed char *)g_game_substate, (int)t1 <= (int)0x1)) {
        return 0x0;
    }
    return 0x1;
}

int game_is_boss_event_active(void)
{
    int t1;

    if (((*(signed char *)0xC7F302C) == 5) && (t1 = *(signed char *)g_game_substate, t1 == 3)) {
        *(unsigned char *)0xC7F319B = 0x1;
    }
    return (*(signed char *)0xC7F319B);
}

int game_is_any_player_down(void)
{
    if ((int)(*(short *)0xC7EB298) >= 0) {
        if ((int)(*(short *)0xC7F2568) < 0) {
            return 0x1;
        }
        return 0x0;
    }
    return 0x1;
}


int save_unlock_set0_by_clear_count(int a4)
{
    register int t0;
    register int t5;

    t0 = *(signed char *)0xC7F4750;
    if (((int)t0 < (int)0x4) && ((int)a4 >= (int)0x4)) {
        *(unsigned char *)0xC7F4750 = 0x4;
    }
    if (((int)(*(signed char *)0xC7F4750) < (int)0x3) && ((int)a4 >= (int)0x3)) {
        *(unsigned char *)0xC7F4750 = 0x3;
    }
    if (((int)(*(signed char *)0xC7F4750) < (int)0x2) && ((int)a4 >= (int)0x2)) {
        *(unsigned char *)0xC7F4750 = 0x2;
    }
    if (((int)(*(signed char *)0xC7F4750) < (int)0x1) && ((int)a4 >= (int)0x1)) {
        *(unsigned char *)0xC7F4750 = 0x1;
    }
    t5 = 0x0;
    if (t0 != (*(signed char *)0xC7F4750)) {
        t5 = 0x1;
    }
    return t5;
}

int save_unlock_set2_by_clear_count(int a4)
{
    register int t0;
    register int t10;

    t0 = *(signed char *)0xC7F4752;
    if (((int)t0 < (int)0x3) && ((int)a4 >= (int)0x7)) {
        *(unsigned char *)0xC7F4752 = 0x3;
    }
    if (((int)(*(signed char *)0xC7F4752) < (int)0x2) && ((int)a4 >= (int)0x6)) {
        *(unsigned char *)0xC7F4752 = 0x2;
    }
    if (((int)(*(signed char *)0xC7F4752) < (int)0x1) && ((int)a4 >= (int)0x5)) {
        *(unsigned char *)0xC7F4752 = 0x1;
    }
    t10 = 0x0;
    if (t0 != (*(signed char *)0xC7F4752)) {
        t10 = 0x1;
    }
    return t10;
}

int save_unlock_set1_by_clears(int value_arg, unsigned int row_arg)
{
    level_rec *rec = (level_rec *)0xC7F4750;
    unsigned char *tbl = (unsigned char *)0xC7F2E3C;
    int old_level = rec->level;
    int changed = 0;
    if (old_level < 1) {
        if (value_arg >= 8)
            rec->level = 1;
    }
    if (rec->level < 2) {
        if (rec->buttons & 0x100)
            rec->level = 2;
    }
    if (rec->level < 3) {
        if (rec->buttons & 0x200) {
            if (tbl[(unsigned char)((unsigned short)row_arg * 120)] == 0)
                rec->level = 3;
        }
    }
    if (old_level != rec->level)
        changed = 1;
    return changed;
}

int save_unlock_set3_4_by_character(void)
{
    level_rec *rec = (level_rec *)0xC7F4750;
    int old3 = rec->flag_3;
    int old4 = rec->flag_4;
    int changed = 0;
    if (old3 < 1) {
        if (rec->buttons & 0x100)
            rec->flag_3 = 1;
    }
    if (rec->flag_4 < 1) {
        if (rec->buttons & 0x200)
            rec->flag_4 = 1;
    }
    if (old3 != rec->flag_3)
        changed = 1;
    if (old4 != rec->flag_4)
        changed = 1;
    return changed;
}
