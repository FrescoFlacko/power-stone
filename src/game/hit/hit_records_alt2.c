/* attack records, hit data setup, hit-stop shake, combo counter, damage helpers (0c08d644-0c09111e) */

/* named globals (symbols.txt) */
extern char g_attack_record_tab[];
struct o71BD_uchar {
    char p[0x71BD];
    unsigned char v;
};
struct o71DD_uchar {
    char p[0x71DD];
    unsigned char v;
};
struct o7294_uint {
    char p[0x7294];
    unsigned int v;
};
struct oF8_int {
    char p[0xF8];
    int v;
};
struct oF8_uint {
    char p[0xF8];
    unsigned int v;
};
int pl_inc_owner_combo(int);
int hit_apply_damage(void);
int pl_drop_power_stones_on_hit(int);
int pl_vib_start_preset(int, int);
struct o72A4_short {
    char p[0x72A4];
    short v;
};
int game_is_battle_active(void);
int pl_clear_status_timer(int);
int pl_can_enter_state34_climb(int);
int pl_change_state(int, int, int, int, int, int, int, int, int);

int obj_set_owner_hit_record(int a4, int a5)
{
    register int t9;

    (((struct o71BD_uchar *)((*(int *)((a4 + 0x1C)))))->v) = a5;
    (((struct o7294_uint *)((*(int *)((a4 + 0x1C)))))->v) = a4;
    (((struct oF8_uint *)((*(int *)((a4 + 0x1C)))))->v) =
        (((((unsigned char)a5 << 2) + (unsigned char)a5) << 2) +
         (*(int *)((((int)g_attack_record_tab) + ((*(signed char *)((a4 + 0x4))) << 2)))));
    pl_inc_owner_combo((*(int *)((a4 + 0x1C))));
    *(volatile int *)((a4 + 0x1C));
    hit_apply_damage();
    t9 = *(int *)((a4 + 0x1C));
    (((struct o71DD_uchar *)(t9))->v) = (*(signed char *)((((((struct oF8_int *)(t9))->v)) + 0x0)));
    pl_drop_power_stones_on_hit((*(int *)((a4 + 0x1C))));
    return pl_vib_start_preset((*(int *)((a4 + 0x1C))), 0x7);
}

int pl_hitreact_try_grab_climb_obj(int a4)
{
    int stk[2];
    register int t3;
    register int t4;
    register int t1;
    int t2;

    if (((*(signed char *)((a4 + 0x71DD))) != 2) &&
        ((t1 = *(signed char *)((a4 + 0x72AC)), t1 != 0) &&
         (t2 = (((struct o72A4_short *)(a4))->v), t2 == 0))) {
        t3 = game_is_battle_active();
        if (t3 != 0) {
            t4 = pl_can_enter_state34_climb(a4);
            if ((signed char)t4 != 0) {
                pl_clear_status_timer(a4);
                pl_change_state(a4, 0x22, 0x0, 0x0, *(int *)((int)stk + 0),
                                *(int *)((int)stk + 0 + 4), *(int *)((int)stk + 0 + 8),
                                *(int *)((int)stk + 0 + 12), *(int *)((int)stk + 0 + 16));
                return 0x1;
            }
            return 0x0;
        }
        return 0x0;
    }
    return 0x0;
}
