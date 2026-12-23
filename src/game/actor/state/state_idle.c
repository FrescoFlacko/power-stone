/* @unit 0c09303c-0c093998 -extra=a=400 -macsave=1 */
#define OWN_pl_start_motion
#include "game/globals.h"
#include "game/protos.h"

typedef struct FighterView FighterView;
struct FighterView {
    char p0000[0x1];
    signed char visible;
    char p0002[0x1];
    signed char id;
    signed char chr;
    char p0005[0x3];
    signed char f8;
    signed char f9;
    signed char step;
    signed char step2;
    char p000c[0x14];
    Vec3 pos;
    int rot_x;
    int yaw;
    int rot_z;
    Vec3 vel;
    Vec3 acc;
    char p0050[0x9C];
    short timer;
    char p00ee[0x17];
    signed char f105;
    signed char f106;
    signed char f107;
    signed char f108;
    char p0109[0x2];
    signed char hitstop;
    char p010c[0x1CD];
    signed char f2d9;
    char p02da[0x2];
    unsigned int buttons;
    char p02e0[0x4];
    int f2e4;
    char p02e8[0x6E23];
    signed char f710b;
    signed char f710c;
    char p710d[0x7F];
    int f718c;
    int f7190;
    int f7194;
    char p7198[0x6];
    short f719e;
    char p71a0[0x4];
    signed char f71a4;
    signed char f71a5;
    signed char f71a6;
    signed char f71a7;
    signed char f71a8;
    signed char f71a9;
    char p71aa[0xB];
    signed char f71b5;
    signed char f71b6;
    char p71b7[0x1];
    short f71b8;
    signed char state_id;
    char p71bb[0x1];
    signed char f71bc;
    char p71bd[0xF];
    int f71cc;
    char p71d0[0x20];
    signed char f71f0;
    signed char form;
    char p71f2[0x2];
    short f71f4;
    char p71f6[0x2];
    int f71f8;
    int f71fc;
    char p7200[0xC];
    short f720c;
    char p720e[0x6];
    signed char f7214;
    unsigned char f7215;
    char p7216[0x10];
    signed char f7226;
    char p7227[0x1];
    short f7228;
    char p722a[0x6];
    signed char f7230;
    char p7231[0x5];
    signed char f7236;
    char p7237[0x7];
    signed char f723e[3];
    signed char f7241;
    char p7242[0x22];
    Vec3 f7264;
    char p7270[0x2C];
    float f729c;
    short f72a0;
    short f72a2;
    char p72a4[0xC];
    signed char f72b0;
    char p72b1[0x1F];
};
extern void pl_start_motion(FighterView *f, char group, int id);
extern void (*g_pl_state_update_tbl[])(FighterView *f);
extern char pl_step_extra_pushback(FighterView *f);
extern char pl_can_start_state33(FighterView *f);
typedef struct {
    signed char v[1];
} VibByte;
typedef struct {
    unsigned char f0, f1, f2, f3, f4;
} VibTest;
typedef struct {
    char p0[8];
    int held;
    char p0c[0x2C - 0x0C];
    int trig;
} PadPair;
typedef struct {
    char p0[0x27];
    signed char f27[1];
    char p28[0x50 - 0x28];
    int f50;
    char p54[0x166 - 0x54];
    signed char f166;
    char p167[0x172 - 0x167];
    signed char f172;
} GameStateView;
typedef struct {
    unsigned char f0, f1, f2, f3, f4;
} VibParam;
extern VibByte k_vib_byte_default;
extern VibTest g_vib_test;
extern void (*g_pl_char_frame_hook_tbl[])(FighterView *f);
extern int pdVibStart(int port, void *p, int n);
extern int pdVibSetStopTime(int port, void *a, void *b, int n);
extern int pdVibMxStop(int port);
extern void obj_clear_slot_contact(int id);
extern void obj_collect_slot_contacts(Fighter *);
extern char pl_check_item_pickup(FighterView *f);
extern char pl_is_below_wall_kind9(FighterView *f);
extern void pl_hitreact_update(FighterView *f);
extern void pl_apply_part_changes_by_motion(FighterView *f, void *tbl);
static void pl_idle_frame_init(FighterView *f);
static void pl_idle_frame_update(FighterView *f);
void pl_update_state(FighterView *f);

void dbg_vibration_test_screen(void)
{
    VibParam v;
    signed char a[1];
    signed char b;
    signed char *q;

    *(VibByte *)a = k_vib_byte_default;
    b = k_vib_menu_marks[0];
    q = &b;
    dbg_set_cursor_cell(20, 20);
    dbg_printf(k_fmt_power_x, g_vib_test.f0);
    dbg_set_cursor_cell(20, 21);
    dbg_printf(k_fmt_freq_x, g_vib_test.f1);
    dbg_set_cursor_cell(20, 22);
    dbg_printf(k_fmt_time_d, g_vib_test.f2);
    dbg_set_cursor_cell(20, 23);
    dbg_printf(k_fmt_inc_d, g_vib_test.f4);
    switch (g_vib_test.f3) {
    case 0:
        dbg_set_cursor_cell(20, 24);
        dbg_printf(k_txt_continuous);
        break;
    case 1:
        dbg_set_cursor_cell(20, 24);
        dbg_printf(k_txt_exhalation);
        break;
    case 2:
        dbg_set_cursor_cell(20, 24);
        dbg_printf(k_txt_convergence);
        break;
    }
    if ((*(PadPair *)g_pad_buttons).trig & 0x10)
        g_vib_test.f0++;
    if ((*(PadPair *)g_pad_buttons).trig & 0x20)
        g_vib_test.f0--;
    if ((*(PadPair *)g_pad_buttons).trig & 0x40)
        g_vib_test.f1++;
    if ((*(PadPair *)g_pad_buttons).trig & 0x80)
        g_vib_test.f1--;
    if ((*(PadPair *)g_pad_buttons).trig & 0x20000)
        g_vib_test.f2++;
    if ((*(PadPair *)g_pad_buttons).trig & 0x10000)
        g_vib_test.f2--;
    if ((*(PadPair *)g_pad_buttons).held & 0x10)
        g_vib_test.f4++;
    if ((*(PadPair *)g_pad_buttons).held & 0x20)
        g_vib_test.f4--;
    if ((*(PadPair *)g_pad_buttons).trig & 2) {
        unsigned char *p = &g_vib_test.f3;

        (*p)++;
        if (*p > 2)
            g_vib_test.f3 = 0;
    }
    if ((*(PadPair *)g_pad_buttons).trig & 0x400) {
        v.f0 = 1;
        switch (g_vib_test.f3) {
        case 0:
            v.f1 = 1;
            break;
        case 1:
            v.f1 = 8;
            break;
        case 2:
            v.f1 = 0x80;
            break;
        }
        v.f2 = g_vib_test.f0;
        v.f3 = g_vib_test.f1;
        v.f4 = g_vib_test.f4;
        *q = g_vib_test.f2;
        switch (pdVibStart(2, &v, 1)) {
        case -2:
            break;
        case -1:
            break;
        case 0:
            break;
        }
    }
    if ((*(PadPair *)g_pad_buttons).trig & 0x200) {
        *q = g_vib_test.f2;
        switch (pdVibSetStopTime(2, a, q, 1)) {
        case -2:
            break;
        case -1:
            break;
        case 0:
            break;
        }
    }
    if ((*(PadPair *)g_pad_buttons).trig & 4) {
        switch (pdVibMxStop(2)) {
        case -2:
            break;
        case -1:
            break;
        case 0:
            break;
        }
    }
}

void pl_update_frame(FighterView *f)
{
    switch (f->f8) {
    case 0:
        pl_idle_frame_init(f);
        break;
    case 1:
        pl_idle_frame_update(f);
        break;
    }
}

static void pl_idle_frame_init(FighterView *f)
{
    f->f8++;
    f->state_id = 0;
    f->f71bc = 0;
    pl_start_motion(f, 0, 0);
    f->f7194 = f->f718c;
    f->f7190 = f->f718c;
    f->f7214 = k_pl_stun_limit_by_char[f->chr];
    pl_change_state((Fighter *)f, 0, 0);
}

static void pl_idle_frame_update(FighterView *f)
{
    GameStateView *g = ((GameStateView *)&g_game_state);
    int (*fp)(void);

    obj_clear_slot_contact(f->id);
    if ((f->f9 == 0 && k_pl_state_idle_attrs[f->state_id][0]) || f->f9 == 1 ||
        (f->state_id == 16 && f->step == 1)) {
        if (!pl_get_held_item_class((Fighter *)f))
            obj_collect_slot_contacts((Fighter *)f);
    }
    if (f->f9 == 0 && game_is_battle_active()) {
        if (pl_check_item_pickup(f) == 1 || (!f->form && f->state_id != 23 && f->f7230 >= 3)) {
            if (f->f7230 < 3) {
                snd_play_side_se(f->id, 18);
                item_spawn_pickup_popup((GameObject *)f, 0);
            }
            if (!f->form && f->f7230 >= 3) {
                pl_change_state((Fighter *)f, 23, 0);
                return;
            }
        }
    }
    if (!g->f166) {
        if (f->f720c)
            f->f720c--;
        if (f->f7215) {
            if (--f->f7215 == 0)
                f->f7214 = k_pl_stun_limit_by_char[f->chr];
        }
    }
    if (f->f7228 || f->f7226 || game_should_end_effects()) {
        switch (f->f7226) {
        case 32:
            pl_set_tint_magenta((Fighter *)f);
            pl_mash_reduce_counter((Fighter *)f, (unsigned char *)&f->f723e[2]);
            if (f->f723e[2] == 0 && f->f7228 > 0) {
                f->f723e[2] = 20;
                if ((f->f7228 -= 30) <= 0)
                    f->f7228 = 0;
            }
            break;
        case 64:
            pl_set_tint_orange((Fighter *)f);
            break;
        case 96:
            pl_set_tint_cycle((Fighter *)f);
            break;
        case 128:
            pl_set_tint_cyan((Fighter *)f);
            break;
        }
        if (--f->f7228 <= 0) {
            f->f7226 = 0;
            f->f7228 = 0;
            pl_clear_tint_flag((Fighter *)f);
        }
    } else {
        pl_clear_tint_flag((Fighter *)f);
    }
    fp = game_is_battle_active;
    if (f->form) {
        if (fp()) {
            if (f->form && f->f71f4 <= 0 && !f->f9 && f->state_id != 10 && f->state_id != 11 &&
                f->state_id != 23 && !g->f27[0]) {
                pl_change_state((Fighter *)f, 23, 0);
                return;
            }
            if (f->f71f4) {
                if (!g_pl_effect_timer_frozen)
                    f->f71f4--;
                if (f->visible && !g->f172 && fp() && !(g->f50 & 7))
                    fx_spawn_joint_glitter(f->id);
            }
        }
    } else if (f->f7230 >= 2 && f->visible && !g->f172 && fp() && !(g->f50 & 7)) {
        fx_spawn_joint_glitter(f->id);
    }
    pl_update_camera_side_flag((Fighter *)f);
    f->f7264 = f->pos;
    if (f->f105)
        f->f105 = f->f105 - 1;
    if (f->f106)
        f->f106 = f->f106 - 1;
    if (f->f107)
        f->f107 = f->f107 - 1;
    if (f->f7241)
        f->f7241 = f->f7241 - 1;
    f->f2d9 = 0;
    if (f->f71bc == 2 && !f->f729c && pl_is_below_wall_kind9(f)) {
        f->f729c = f->pos.y;
        f->f72a0 = f->pos.x;
        f->f72a2 = f->pos.z;
    }
    g_pl_char_frame_hook_tbl[f->chr](f);
    switch (f->f9) {
    case 0:
        pl_update_state(f);
        break;
    case 1:
        pl_hitreact_update(f);
        break;
    case 2:
        pl_state_dispatch_720a((Fighter *)f);
        break;
    case 3:
        pl_state29_update((Fighter *)f);
        break;
    }
    pl_apply_part_changes_by_motion(f, g_pl_char_param_ptr_tbl[f->chr]);
    pl_update_hand_face_by_motion((Fighter *)f);
    f->f71fc = f->f71f8;
    f->f71f8 = f->f2e4;
    f->f71cc = 0;
    pl_update_pos_delta((Fighter *)f);
    if (f->f71a4 == f->f71b5 && f->f71a5 == f->f71b6 && f->f719e == f->f71b8)
        f->f72b0 = 1;
    else
        f->f72b0 = 0;
    f->f71b5 = f->f71a4;
    f->f71b6 = f->f71a5;
    f->f71b8 = f->f719e;
}

void pl_update_state(FighterView *f)
{
    if (f->f71f0 && !f->hitstop) {
        f->f71f0--;
    }
    if (f->state_id != 10 && f->state_id != 11) {
        if (pl_tick_hitstop((GameObject *)f)) {
            return;
        }
    }
    if (f->form && f->state_id != 11 && game_is_battle_active() && pl_step_extra_pushback(f)) {
        if (f->state_id == 36) {
            f->pos.y += 2.0f;
        }
        return;
    }
    g_pl_state_update_tbl[f->state_id](f);
}

void pl_state08_update(FighterView *f)
{
    if (game_is_battle_active()) {
        pl_end_action_choose_state((Fighter *)f);
    }
}

void pl_state_idle_update(FighterView *f)
{
    if (f->f7236 && pl_can_release_held_item((Fighter *)f)) {
        pl_held_item_release((Fighter *)f);
        pl_start_idle_motion((Fighter *)f);
    }
    pl_step_motion((Fighter *)f);
    if (pl_no_ground((Fighter *)f)) {
        pl_change_state((Fighter *)f, 14, 0);
        return;
    }
    if (pl_check_power_form_attack_input((Fighter *)f) &&
        pl_start_power_form_attack((Fighter *)f)) {
        return;
    }
    if (pl_check_dual_button_input((Fighter *)f) && pl_try_dual_button_action((Fighter *)f)) {
        return;
    }
    if (pl_try_start_move((Fighter *)f)) {
        pl_change_state((Fighter *)f, 10, 0);
        return;
    }
    if (pl_check_evade_input((Fighter *)f)) {
        pl_start_item_action((Fighter *)f);
        return;
    }
    if (pl_button_jump_pressed((Fighter *)f)) {
        pl_change_state((Fighter *)f, 4, 0);
        return;
    }
    if (pl_has_item_action((Fighter *)f)) {
        pl_change_state((Fighter *)f, 31, 0);
        return;
    }
    if (f->buttons & 0xF0) {
        if (pl_should_walk((Fighter *)f)) {
            if (0U) {
                f = 0;
            }
            pl_change_state((Fighter *)f, 2, 0);
            return;
        }
        pl_change_state((Fighter *)f, 31, 1);
        return;
    }
    if (pl_can_start_state33(f)) {
        pl_change_state((Fighter *)f, 33, 0);
        return;
    }
    if (f->f71bc == 1) {
        f->f71bc = 0;
        pl_change_state((Fighter *)f, 0, 0);
        f->f71a6 = f->f71a7 = 10;
    }
}
