/* @unit 0c01e798-0c020258 -extra=a=400 */
#include "game/globals.h"

typedef struct {
    char st[5]; /* 0x00: screen, mode, state, step, sub-step */
    char p5[0x8 - 5];
    short choice; /* 0x08 */
    short fa; /* 0x0A */
    int ready; /* 0x0C */
    int space; /* 0x10 */
    int save; /* 0x14 */
    int vmgame; /* 0x18 */
    int f1c;
    int port; /* 0x20 */
    int foreign; /* 0x24 */
    float f28; /* 0x28 */
    signed char cur_x; /* 0x2C */
    signed char cur_y; /* 0x2D */
    signed char done; /* 0x2E */
    char f2f; /* 0x2F */
    char f30; /* 0x30 */
    char f31; /* 0x31 */
    char f32; /* 0x32 */
    char f33; /* 0x33 */
    char f34; /* 0x34 */
    char f35; /* 0x35 */
    char p36[2];
} VmuMenu;
extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *part, void *res, char id);
extern float math_sin_angle16(int);
typedef struct {
    char x;
} FontRes;
#define g_res_system_font_ (*(FontRes *)g_res_system_font)
extern VmuMenu g_vmu_menu_work;
extern int vmu_get_ready_mask(void);
extern int vmu_get_savefile_mask(void);
extern int vmu_get_free_space_mask(void);
extern int vmu_get_vmgame_mask(void);
extern int vmu_get_foreign_exec_mask(void);
extern int vmu_get_vmgame_space_mask(void);
extern void snd_play_side_se(int side, int se);
typedef union {
    short s;
    signed char b;
} VmuMenuSel;
typedef struct {
    Vec3 pos;
    signed char model;
    char pad[3];
} CursorPos;
extern CursorPos k_vmu_message_parts[];
extern VmuMenuSel g_vmu_sel;
extern void *memset(void *s, int c, unsigned int n);
extern void menu_option_return_to_title(void);
extern void vmu_menu_draw_buttons(void);
extern int vmu_step_save(int port);
extern int vmu_step_load(int port);
extern int vmu_step_load_vmgame(int port);
extern int vmu_step_write_vmgame(int, int);
extern int vmu_step_rewrite_vmgame(int port, char kind);

void vmu_menu_init(void);
void vmu_menu_reset(void);
void vmu_menu_autosave_prompt_main(void);
void vmu_menu_save_load_main(void);
void vmu_menu_save_prompt_main(void);
int vmu_menu_vmgame_main(char arg);
void vmu_menu_run_save(VmuMenu *w);
int vmu_menu_run_vmgame_save(VmuMenu *w);
void vmu_menu_run_load(VmuMenu *w);
int vmu_menu_run_vmgame_write(VmuMenu *w);
void vmu_menu_save_flow_dispatch(VmuMenu *w);
void vmu_menu_vmgame_save_flow_dispatch(VmuMenu *w);
void vmu_menu_load_flow_dispatch(VmuMenu *w);
void vmu_menu_step_no_card_save(VmuMenu *w);
void vmu_menu_step_no_card_load(VmuMenu *w);
void vmu_menu_step_no_card_vmgame_save(VmuMenu *w);
void vmu_menu_step_card_lost_vmgame(VmuMenu *w);
void vmu_menu_step_notice_no_space(VmuMenu *w);
void vmu_menu_step_notice_by_kind(VmuMenu *w);
void vmu_menu_step_notice_no_save_file(VmuMenu *w);
void vmu_menu_step_choose_yes_no(VmuMenu *w);
void vmu_menu_state_save(VmuMenu *w);
void vmu_menu_step_save_done_notice(VmuMenu *w);
void vmu_menu_step_notice_wait_ok(VmuMenu *w);
void vmu_menu_state_load(VmuMenu *w);
void vmu_menu_step_load_done_notice(VmuMenu *w);
void vmu_menu_step_notice_wait_ok_flag(VmuMenu *w);
void vmu_menu_state_write_vmgame(VmuMenu *w);
void vmu_menu_state_rewrite_vmgame(VmuMenu *w);
void vmu_menu_select_port(char x, char y);
void vmu_menu_tick_message(GameObject *o);
void vmu_menu_spawn_message(signed char kind);
void vmu_menu_tick_choice_cursor(GameObject *o);
void vmu_menu_spawn_choice_cursor(signed char kind);
void vmu_menu_tick_slot_grid(GameObject *o);
void vmu_menu_spawn_slot_grid(char kind);
void vmu_menu_tick_destroy_if_closed(GameObject *o);
void vmu_menu_debug_print_stub(int a, int b);
char vmu_menu_scan_port_masks(VmuMenu *w);
char vmu_menu_check_save_card(VmuMenu *w);
char vmu_menu_check_vmgame_save_card(VmuMenu *w);
char vmu_menu_check_vmgame_card(VmuMenu *work);
char vmu_menu_check_load_card(VmuMenu *work);
void vmu_menu_update_objs(void);
signed char vmu_menu_pad_pressed(int mask);
void vmu_menu_move_slot_cursor(VmuMenu *work);
char vmu_menu_poll_yes_no(VmuMenu *work);
char vmu_menu_poll_yes_no_delayed(VmuMenu *work);
char vmu_menu_poll_confirm_cancel(int confirm, int cancel);
void vmu_menu_step_save_slot_select(VmuMenu *w);
void vmu_menu_step_vmgame_slot_select(VmuMenu *w);
void vmu_menu_step_load_slot_select(VmuMenu *w);

void vmu_menu_init(void)
{
    memset(&g_vmu_menu_work, 0, sizeof(VmuMenu));
}

void vmu_menu_reset(void)
{
    memset(&g_vmu_menu_work, 0, sizeof(VmuMenu));
}

void vmu_menu_autosave_prompt_main(void)
{
    if (g_vmu_menu_work.f35) {
        if (--g_vmu_menu_work.f35 == 0) {
            ((signed char *)&g_game_work_sub)[0] = 2;
        }
        return;
    }
    switch (g_vmu_menu_work.st[0]) {
    case 0:
        g_vmu_menu_work.st[0]++;
        g_vmu_menu_work.fa = 0;
        g_vmu_menu_work.choice = 1;
        g_vmu_menu_work.f2f = 99;
        g_vmu_menu_work.f30 = 0;
    case 1:
        g_vmu_menu_work.st[0]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(14);
        vmu_menu_spawn_choice_cursor(14);
    case 2:
        switch (vmu_menu_poll_yes_no_delayed(&g_vmu_menu_work)) {
        case 0:
            g_vmu_menu_work.st[0]++;
            g_vmu_menu_work.st[2] = g_vmu_menu_work.st[3] = 0;
            break;
        case 1:
            g_vmu_menu_work.st[0] = 99;
            break;
        }
        break;
    case 3:
        vmu_menu_run_save(&g_vmu_menu_work);
        break;
    default:
        g_vmu_menu_work.f35 = 45;
        break;
    }
}

void vmu_menu_save_load_main(void)
{
    switch (g_vmu_menu_work.st[0]) {
    case 0:
        g_vmu_menu_work.st[0]++;
        g_vmu_menu_work.st[1] = 1;
        g_vmu_menu_work.fa = 0;
        g_vmu_menu_work.f2f = 1;
        g_vmu_menu_work.f30 = 1;
    case 1:
        g_vmu_menu_work.st[0]++;
        vmu_menu_update_objs();
    case 2:
        if (vmu_menu_pad_pressed(0x40)) {
            g_vmu_menu_work.st[1] = 0;
            snd_play_side_se(0, 76);
        } else if (vmu_menu_pad_pressed(0x80)) {
            g_vmu_menu_work.st[1] = 1;
            snd_play_side_se(0, 76);
        }
        vmu_menu_draw_buttons();
        if (vmu_menu_pad_pressed(4)) {
            g_vmu_menu_work.st[0]++;
            g_vmu_menu_work.st[2] = g_vmu_menu_work.st[3] = 0;
            snd_play_side_se(0, 77);
            break;
        } else if (vmu_menu_pad_pressed(8)) {
            g_vmu_menu_work.st[0] = 99;
            snd_play_side_se(0, 77);
        }
        break;
    case 3:
        switch (g_vmu_menu_work.st[1]) {
        case 0:
            vmu_menu_run_save(&g_vmu_menu_work);
            break;
        case 1:
            vmu_menu_run_load(&g_vmu_menu_work);
            break;
        }
        break;
    default:
        menu_option_return_to_title();
        break;
    }
}

void vmu_menu_save_prompt_main(void)
{
    switch (g_vmu_menu_work.st[0]) {
    case 0:
        g_vmu_menu_work.st[0]++;
        g_vmu_menu_work.st[1] = 0;
        g_vmu_menu_work.fa = 0;
        g_vmu_menu_work.choice = 1;
        g_vmu_menu_work.f2f = 99;
        g_vmu_menu_work.f30 = 0;
    case 1:
        g_vmu_menu_work.st[0]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(13);
        vmu_menu_spawn_choice_cursor(13);
    case 2:
        switch (vmu_menu_poll_yes_no(&g_vmu_menu_work)) {
        case 0:
            g_vmu_menu_work.st[0]++;
            g_vmu_menu_work.st[2] = g_vmu_menu_work.st[3] = 0;
            break;
        case 1:
            g_vmu_menu_work.st[0] = 99;
            break;
        }
        break;
    case 3:
        vmu_menu_run_save(&g_vmu_menu_work);
        break;
    default:
        menu_option_return_to_title();
        break;
    }
}

int vmu_menu_vmgame_main(char arg)
{
    switch (g_vmu_menu_work.st[0]) {
    case 0:
        g_vmu_menu_work.st[0]++;
        g_vmu_menu_work.fa = 0;
        g_vmu_menu_work.choice = 1;
        g_vmu_menu_work.f28 = 100.0f;
        g_vmu_menu_work.f34 = arg;
    case 1:
        g_vmu_menu_work.st[0]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(15);
        vmu_menu_spawn_choice_cursor(15);
    case 2:
        switch (vmu_menu_poll_yes_no(&g_vmu_menu_work)) {
        case 0:
            g_vmu_menu_work.st[0]++;
            break;
        case 1:
            g_vmu_menu_work.st[0] = 99;
        }
        return 0;
    case 3:
        g_vmu_menu_work.st[0]++;
        vmu_menu_update_objs();
        g_vmu_menu_work.choice = 1;
        vmu_menu_spawn_message(16);
        vmu_menu_spawn_choice_cursor(16);
    case 4:
        switch (vmu_menu_poll_yes_no(&g_vmu_menu_work)) {
        case 0:
            g_vmu_menu_work.st[0]++;
            break;
        case 1:
            g_vmu_menu_work.st[0] = 99;
        }
        return 0;
    case 5:
        g_vmu_menu_work.st[0]++;
        g_vmu_menu_work.f2f = 7;
        g_vmu_menu_work.f30 = 99;
        g_vmu_menu_work.st[1] = 0;
        g_vmu_menu_work.st[2] = 0;
        g_vmu_menu_work.f31 = 0;
    case 6:
        return vmu_menu_run_vmgame_save(&g_vmu_menu_work);
        break;
    case 7:
        g_vmu_menu_work.st[0]++;
        g_vmu_menu_work.st[2] = g_vmu_menu_work.st[3] = 0;
        g_vmu_menu_work.f31 = 0;
    case 8:
        return vmu_menu_run_vmgame_write(&g_vmu_menu_work);
        break;
    default:
        vmu_menu_update_objs();
        return 2;
    }
}

void vmu_menu_run_save(VmuMenu *w)
{
    switch (w->st[2]) {
    case 0:
        w->st[2]++;
        w->st[3] = 0;
        w->cur_x = 0;
        w->cur_y = 0;
    case 1:
        vmu_menu_scan_port_masks(w);
        break;
    case 2:
        if (!vmu_menu_scan_port_masks(w)) {
            vmu_menu_step_no_card_save(w);
        }
        break;
    case 3:
    case 4:
        vmu_menu_step_save_slot_select(w);
        break;
    default:
        vmu_menu_update_objs();
        g_vmu_menu_work.st[0] = w->f30;
        break;
    }
}

int vmu_menu_run_vmgame_save(VmuMenu *w)
{
    switch (w->st[2]) {
    case 0:
        w->st[2]++;
        w->st[3] = 0;
        w->cur_x = 0;
        w->cur_y = 0;
    case 1:
        vmu_menu_scan_port_masks(w);
        break;
    case 2:
        if (!vmu_menu_scan_port_masks(w)) {
            vmu_menu_step_no_card_vmgame_save(w);
        }
        break;
    case 3:
    case 4:
        vmu_menu_step_vmgame_slot_select(w);
        break;
    default:
        vmu_menu_update_objs();
        g_vmu_menu_work.st[0] = w->f30;
        break;
    }
    return 0;
}

void vmu_menu_run_load(VmuMenu *w)
{
    switch (w->st[2]) {
    case 0:
        w->st[2]++;
        w->st[3] = 0;
        w->cur_x = 0;
        w->cur_y = 0;
    case 1:
        vmu_menu_scan_port_masks(w);
        break;
    case 2:
        if (!vmu_menu_scan_port_masks(w)) {
            vmu_menu_step_no_card_load(w);
        }
        break;
    case 3:
    case 4:
        vmu_menu_step_load_slot_select(w);
        break;
    default:
        vmu_menu_update_objs();
        w->st[0] = w->f30;
        break;
    }
}

int vmu_menu_run_vmgame_write(VmuMenu *w)
{
    switch (w->f31) {
    case 0:
        vmu_menu_check_vmgame_card(w);
        return 0;
    case 2:
        vmu_menu_step_card_lost_vmgame(w);
        return 0;
    case 3:
    case 17:
        if (vmu_menu_check_vmgame_card(w) >= 0) {
            vmu_menu_step_notice_by_kind(w);
        }
        break;
    case 16:
        vmu_menu_state_rewrite_vmgame(w);
        return 1;
    case 14:
        vmu_menu_state_write_vmgame(w);
        return 1;
    case 15:
        switch (w->st[4]) {
        case 0:
            w->st[4]++;
            vmu_menu_update_objs();
            vmu_menu_spawn_message(19);
            vmu_menu_spawn_message(22);
        case 1:
            if (vmu_menu_poll_confirm_cancel(0x3060E, 0)) {
                vmu_menu_update_objs();
                g_vmu_menu_work.st[0] = 99;
            }
            break;
        }
        return 1;
    case 13:
        switch (w->st[4]) {
        case 0:
            w->st[4]++;
            vmu_menu_update_objs();
            vmu_menu_spawn_message(17);
            vmu_menu_spawn_message(22);
        case 1:
            if (vmu_menu_poll_confirm_cancel(0x3060E, 0)) {
                vmu_menu_update_objs();
                g_vmu_menu_work.st[0] = 99;
            }
            break;
        }
        return 1;
    default:
        vmu_menu_update_objs();
        g_vmu_menu_work.st[0] = w->f30;
        break;
    }
    return 0;
}

void vmu_menu_save_flow_dispatch(VmuMenu *w)
{
    switch (w->f31) {
    case 0:
        if (vmu_menu_check_save_card(w) < 0) {
            return;
        }
        break;
    case 2:
        if (vmu_menu_check_save_card(w) < 0) {
            return;
        }
        g_vmu_menu_work.st[2] = 2;
        g_vmu_menu_work.st[3] = 0;
        break;
    case 5:
        if (vmu_menu_check_save_card(w) < 0) {
            return;
        }
        vmu_menu_step_choose_yes_no(w);
        break;
    case 3:
        if (vmu_menu_check_save_card(w) < 0) {
            return;
        }
        vmu_menu_step_notice_no_space(w);
        break;
    case 4:
        g_vmu_menu_work.f31 = 6;
        g_vmu_menu_work.st[4] = 0;
    case 6:
        vmu_menu_state_save(w);
        break;
    case 7:
        vmu_menu_step_save_done_notice(w);
        break;
    case 8:
        vmu_menu_step_notice_wait_ok(w);
        break;
    }
}

void vmu_menu_vmgame_save_flow_dispatch(VmuMenu *w)
{
    switch (w->f31) {
    case 0:
        if (vmu_menu_check_vmgame_save_card(w) < 0) {
            return;
        }
        break;
    case 2:
        if (vmu_menu_check_vmgame_save_card(w) < 0) {
            return;
        }
        g_vmu_menu_work.st[2] = 2;
        g_vmu_menu_work.st[3] = 0;
        break;
    case 5:
        if (vmu_menu_check_vmgame_save_card(w) < 0) {
            return;
        }
        vmu_menu_step_choose_yes_no(w);
        break;
    case 3:
    case 17:
        if (vmu_menu_check_vmgame_save_card(w) < 0) {
            return;
        }
        vmu_menu_step_notice_by_kind(w);
        break;
    case 6:
        vmu_menu_state_save(w);
        break;
    case 7:
        g_vmu_menu_work.st[0] = w->f2f;
        break;
    case 8:
        vmu_menu_step_notice_wait_ok(w);
        break;
    }
}

void vmu_menu_load_flow_dispatch(VmuMenu *w)
{
    switch (w->f31) {
    case 0:
        if (vmu_menu_check_load_card(w) < 0) {
            return;
        }
        break;
    case 2:
        if (vmu_menu_check_load_card(w) < 0) {
            return;
        }
        g_vmu_menu_work.st[2] = 2;
        g_vmu_menu_work.st[3] = 0;
        break;
    case 5:
        if (vmu_menu_check_load_card(w) < 0) {
            return;
        }
        g_vmu_menu_work.f31 = 9;
        g_vmu_menu_work.st[4] = 0;
        break;
    case 4:
        if (vmu_menu_check_load_card(w) < 0) {
            return;
        }
        vmu_menu_step_notice_no_save_file(w);
        break;
    case 9:
        vmu_menu_state_load(w);
        break;
    case 10:
        vmu_menu_step_load_done_notice(w);
        break;
    case 11:
        vmu_menu_step_notice_wait_ok_flag(w);
        break;
    default:
        vmu_menu_update_objs();
        g_vmu_menu_work.st[0] = w->f30;
        break;
    }
}

void vmu_menu_step_no_card_save(VmuMenu *w)
{
    switch (w->st[3]) {
    case 0:
        w->st[3]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(1);
        vmu_menu_debug_print_stub(0, 4);
    case 1:
        if (vmu_menu_poll_confirm_cancel(0x3060E, 0)) {
            vmu_menu_update_objs();
            g_vmu_menu_work.st[0] = g_vmu_menu_work.f30;
        }
        break;
    }
}

void vmu_menu_step_no_card_load(VmuMenu *w)
{
    switch (w->st[3]) {
    case 0:
        w->st[3]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(0);
    case 1:
        if (vmu_menu_poll_confirm_cancel(0x3060E, 0)) {
            vmu_menu_update_objs();
            g_vmu_menu_work.st[0] = 1;
        }
        break;
    }
}

void vmu_menu_step_no_card_vmgame_save(VmuMenu *w)
{
    switch (w->st[3]) {
    case 0:
        w->st[3]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(2);
        vmu_menu_debug_print_stub(1, 4);
        vmu_menu_debug_print_stub(2, 128);
    case 1:
        if (vmu_menu_poll_confirm_cancel(0x3060E, 0)) {
            vmu_menu_update_objs();
            g_vmu_menu_work.st[0] = g_vmu_menu_work.f30;
        }
        break;
    }
}

void vmu_menu_step_card_lost_vmgame(VmuMenu *w)
{
    switch (w->st[4]) {
    case 0:
        w->st[4]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(2);
        vmu_menu_debug_print_stub(1, 4);
        vmu_menu_debug_print_stub(2, 128);
    case 1:
        if (vmu_menu_poll_confirm_cancel(0x3060E, 0)) {
            vmu_menu_update_objs();
            g_vmu_menu_work.st[0] = g_vmu_menu_work.f30;
        }
        break;
    }
}

void vmu_menu_step_notice_no_space(VmuMenu *w)
{
    switch (w->st[4]) {
    case 0:
        w->st[4]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(8);
        vmu_menu_debug_print_stub(0, 4);
    case 1:
        if (vmu_menu_poll_confirm_cancel(0x3060E, 0)) {
            w->st[2] = 0;
        }
        break;
    }
}

void vmu_menu_step_notice_by_kind(VmuMenu *w)
{
    switch (w->st[4]) {
    case 0:
        w->st[4]++;
        vmu_menu_update_objs();
        switch (w->f33) {
        case 0:
            vmu_menu_spawn_message(20);
            vmu_menu_debug_print_stub(0, 4);
            vmu_menu_debug_print_stub(2, 128);
            break;
        case 1:
            vmu_menu_spawn_message(21);
            vmu_menu_debug_print_stub(0, 128);
            break;
        case 2:
            vmu_menu_spawn_message(24);
            vmu_menu_spawn_message(25);
            break;
        }
    case 1:
        if (vmu_menu_poll_confirm_cancel(0x3060E, 0)) {
            w->st[0] = 5;
        }
        break;
    }
}

void vmu_menu_step_notice_no_save_file(VmuMenu *w)
{
    switch (w->st[4]) {
    case 0:
        w->st[4]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(3);
        vmu_menu_spawn_message(22);
    case 1:
        if (vmu_menu_poll_confirm_cancel(0x3060E, 0)) {
            w->st[2] = 0;
        }
        break;
    }
}

void vmu_menu_step_choose_yes_no(VmuMenu *w)
{
    switch (w->st[4]) {
    case 0:
        w->st[4]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(9);
        w->choice = 1;
        vmu_menu_spawn_choice_cursor(9);
    case 1:
        switch (vmu_menu_poll_yes_no(w)) {
        case 0:
            g_vmu_menu_work.f31 = 6;
            g_vmu_menu_work.st[4] = 0;
            break;
        case 1:
            w->st[2] = 0;
            break;
        }
        break;
    }
}

void vmu_menu_state_save(VmuMenu *w)
{
    switch (w->st[4]) {
    case 0:
        w->st[4]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(10);
        w->f32 = 60;
    case 1:
        switch (vmu_step_save(w->port)) {
        case -1:
            break;
        case 0:
            g_vmu_menu_work.f31 = 7;
            g_vmu_menu_work.st[4] = 0;
            break;
        default:
            g_vmu_menu_work.f31 = 8;
            g_vmu_menu_work.st[4] = 0;
            break;
        }
        break;
    }
}

void vmu_menu_step_save_done_notice(VmuMenu *w)
{
    switch (w->st[4]) {
    case 0:
        w->st[4]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(11);
        vmu_menu_spawn_message(22);
    case 1:
        if (vmu_menu_poll_confirm_cancel(0x3060E, 0)) {
            w->st[4]++;
            vmu_menu_update_objs();
            g_vmu_menu_work.st[0] = w->f2f;
        }
        break;
    }
}

void vmu_menu_step_notice_wait_ok(VmuMenu *w)
{
    switch (w->st[4]) {
    case 0:
        w->st[4]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(12);
        vmu_menu_spawn_message(22);
    case 1:
        if (vmu_menu_poll_confirm_cancel(0x3060E, 0)) {
            w->st[2] = 0;
        }
        break;
    }
}

void vmu_menu_state_load(VmuMenu *w)
{
    switch (w->st[4]) {
    case 0:
        w->st[4]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(5);
        w->f32 = 60;
    case 1:
        switch (vmu_step_load(w->port)) {
        case -1:
            break;
        case 0:
            if (w->vmgame & (1 << w->port)) {
                w->st[4]++;
                break;
            }
            g_vmu_menu_work.f31 = 10;
            g_vmu_menu_work.st[4] = 0;
            break;
        default:
            g_vmu_menu_work.f31 = 11;
            g_vmu_menu_work.st[4] = 0;
            break;
        }
        break;
    case 2:
        switch (vmu_step_load_vmgame(w->port)) {
        case -1:
            break;
        case 0:
            g_vmu_menu_work.f31 = 10;
            g_vmu_menu_work.st[4] = 0;
            break;
        default:
            g_vmu_menu_work.f31 = 11;
            g_vmu_menu_work.st[4] = 0;
            break;
        }
        break;
    }
}

void vmu_menu_step_load_done_notice(VmuMenu *w)
{
    switch (w->st[4]) {
    case 0:
        w->st[4]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(6);
        vmu_menu_spawn_message(22);
    case 1:
        if (vmu_menu_poll_confirm_cancel(0x3060E, 0)) {
            vmu_menu_update_objs();
            g_vmu_menu_work.st[0] = 1;
        }
        break;
    }
}

void vmu_menu_step_notice_wait_ok_flag(VmuMenu *w)
{
    switch (w->st[4]) {
    case 0:
        w->st[4]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(7);
        vmu_menu_spawn_message(22);
    case 1:
        if (vmu_menu_poll_confirm_cancel(0x3060E, 0)) {
            g_vmu_menu_work.st[0] = 1;
            w->st[2] = 0;
        }
        break;
    }
}

void vmu_menu_state_write_vmgame(VmuMenu *w)
{
    switch (w->st[4]) {
    case 0:
        w->st[4]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(18);
        w->f32 = 60;
    case 1:
        switch (vmu_step_write_vmgame(w->port, w->f34)) {
        case -1:
            break;
        case 0:
            g_vmu_menu_work.f31 = 15;
            g_vmu_menu_work.st[4] = 0;
            break;
        default:
            g_vmu_menu_work.f31 = 13;
            g_vmu_menu_work.st[4] = 0;
            break;
        }
        break;
    }
}

void vmu_menu_state_rewrite_vmgame(VmuMenu *w)
{
    switch (w->st[4]) {
    case 0:
        w->st[4]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(18);
        w->f32 = 60;
    case 1:
        switch (vmu_step_rewrite_vmgame(w->port, w->f34)) {
        case -1:
            break;
        case 0:
            g_vmu_menu_work.f31 = 15;
            g_vmu_menu_work.st[4] = 0;
            break;
        default:
            g_vmu_menu_work.f31 = 13;
            g_vmu_menu_work.st[4] = 0;
            break;
        }
        break;
    }
}

void vmu_menu_select_port(char x, char y)
{
    g_vmu_menu_work.port = x * 2 + y;
}

void vmu_menu_tick_message(GameObject *o)
{
    if (g_vmu_menu_work.done) {
        obj_destroy(o);
    }
}

void vmu_menu_spawn_message(signed char kind)
{
    GameObject *o;

    g_vmu_menu_work.done = 0;
    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = 2;
        o->visible = 1;
        o->update = vmu_menu_tick_message;
        o->flags = 15;
        o->prio = 0;
        o->pos.x = o->pos.y = o->pos.z = 0.0f;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->kind = kind;
        o->pos.y = g_vmu_menu_work.f28;
        o->part[0]->active = 1;
        o->part[0]->f01 = 0;
        o->part[0]->flags = 15;
        obj_part_set_model(o->part[0], g_res_system_font, k_vmu_message_parts[kind].model);
        o->part[0]->pos = k_vmu_message_parts[kind].pos;
    }
}

void vmu_menu_tick_choice_cursor(GameObject *o)
{
    if (o->f0f != g_vmu_sel.s) {
        o->f0f = g_vmu_sel.b;
        o->part[0]->pos.x = -60.0f + o->f0f * 120.0f;
    }
    o->timer = 0x5B0 + o->timer;
    o->part[0]->color.a = 0.75f + math_sin_angle16(o->timer) * 0.25f;
    if (g_vmu_menu_work.done) {
        obj_destroy(o);
    }
}

void vmu_menu_spawn_choice_cursor(signed char kind)
{
    GameObject *o;
    VmuMenu *work = &g_vmu_menu_work;

    work->done = 0;
    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = 2;
        o->visible = 1;
        o->update = vmu_menu_tick_choice_cursor;
        o->flags = 15;
        o->prio = 0;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->f0f = *(signed char *)&work->choice;
        o->timer = 0;
        o->pos = k_vmu_message_parts[kind].pos;
        o->pos.y = work->f28;
        o->part[0]->active = 1;
        o->part[0]->f01 = 0;
        o->part[0]->flags = 0x40F;
        obj_part_set_model(o->part[0], g_res_system_font, 15);
        o->part[0]->pos.x = -60.0f + o->f0f * 120.0f;
        o->part[0]->color.a = 0.75f + math_sin_angle16(o->timer) * 0.25f;
    }
}

void vmu_menu_tick_slot_grid(GameObject *o)
{
    int i;
    int mask;
    char cur;
    ObjPart *part;
    VmuMenu *work = &g_vmu_menu_work;

    if (o->kind) {
    }
    mask = work->ready;
    for (i = 0; i < 8; i++) {
        part = o->part[i];
        part->pos.x = 0.0f + (i & 1) * 120.0f;
        part->pos.y = 0.0f - (i >> 1) * 30.0f;
        if (0U) {
            o->alpha = mask;
        }
        if (mask & (1 << i)) {
            o->part[i]->color.a = 1.0f;
        } else {
            o->part[i]->color.a = 0.5f;
        }
    }
    cur = work->cur_x;
    if (o->f0e != cur || o->f0f != work->cur_y) {
        o->f0e = cur;
        o->f0f = work->cur_y;
        part = o->part[8];
        part->pos.x = 0.0f + o->f0f * 120.0f;
        part->pos.y = -(o->f0e * 30.0f) + 0.0f;
    }
    o->timer = o->timer + 0x5B0;
    o->part[8]->color.a = 0.75f + math_sin_angle16(o->timer) * 0.25f;
    if (work->done) {
        obj_destroy(o);
    }
}

void vmu_menu_spawn_slot_grid(char kind)
{
    GameObject *o;
    int i;
    char c;

    g_vmu_slot_grid_state = 0;
    if ((o = obj_create(5, 1, 9, 0)) != 0) {
        o->active = 1;
        o->slot = 2;
        o->visible = 1;
        o->update = vmu_menu_tick_slot_grid;
        o->flags = 15;
        o->prio = 0;
        o->pos.x = o->pos.y = o->pos.z = 0.0f;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->f0e = 99;
        o->f0f = 99;
        o->kind = kind;
        o->timer = 0;
        o->pos.y = g_vmu_slot_grid_pos;
        for (i = 0; i < 8; i++) {
            o->part[i]->active = 1;
            o->part[i]->f01 = 0;
            o->part[i]->flags = 1039;
            obj_part_set_model(o->part[i], g_res_system_font, (i & 1) + 12);
        }
        o->part[8]->active = 1;
        o->part[8]->f01 = 0;
        o->part[8]->flags = 1039;
        obj_part_set_model(o->part[8], g_res_system_font, 35);
        o->part[8]->color.a = math_sin_angle16(o->timer) * 0.25f + 0.75f;
    }
}

void vmu_menu_tick_destroy_if_closed(GameObject *o)
{
    if (g_vmu_slot_grid_state)
        obj_destroy(o);
}

void vmu_menu_debug_print_stub(int a, int b)
{
    int x[1];
}

char vmu_menu_scan_port_masks(VmuMenu *w)
{
    int m;

    if ((m = vmu_get_ready_mask()) < 0)
        return -1;
    w->ready = m;
    if (m == 0) {
        if (w->st[2] == 2)
            return 0;
        g_vmu_menu_work.st[2] = 2;
        g_vmu_menu_work.st[3] = 0;
        return 1;
    }
    w->save = vmu_get_savefile_mask();
    w->space = vmu_get_free_space_mask();
    w->vmgame = vmu_get_vmgame_mask();
    w->f1c = vmu_get_vmgame_space_mask();
    switch (w->st[1]) {
    case 0:
        if (w->save | w->space) {
            if (w->st[2] == 4)
                return 0;
            g_vmu_menu_work.st[2] = 4;
            g_vmu_menu_work.st[3] = 0;
            return 1;
        } else {
            if (w->st[2] == 3)
                return 0;
            g_vmu_menu_work.st[2] = 3;
            g_vmu_menu_work.st[3] = 0;
            return 1;
        }
        break;
    case 1:
    case 2:
        if (w->save) {
            if (w->st[2] == 4)
                return 0;
            g_vmu_menu_work.st[2] = 4;
            g_vmu_menu_work.st[3] = 0;
            return 1;
        } else {
            if (w->st[2] == 3)
                return 0;
            g_vmu_menu_work.st[2] = 3;
            g_vmu_menu_work.st[3] = 0;
            return 1;
        }
        break;
    }
    return 0;
}

char vmu_menu_check_save_card(VmuMenu *w)
{
    int bit, s, f;
    int m;
    int r;

    if ((m = vmu_get_ready_mask()) < 0)
        return -1;
    bit = 1 << w->port;
    w->ready = m;
    if (!(w->ready & bit)) {
        if (w->f31 == 2)
            return 0;
        g_vmu_menu_work.f31 = 2;
        g_vmu_menu_work.st[4] = 0;
        return 1;
    } else {
        s = w->save = vmu_get_savefile_mask();
        s &= bit;
        f = w->space = vmu_get_free_space_mask();
        f &= bit;
        if (s) {
            if (w->f31 == 5)
                return 0;
            g_vmu_menu_work.f31 = 5;
            g_vmu_menu_work.st[4] = 0;
            return 1;
        } else if (f && !s) {
            if (w->f31 == 4)
                return 0;
            g_vmu_menu_work.f31 = 4;
            g_vmu_menu_work.st[4] = 0;
            return 1;
        } else {
            if (w->f31 == 3)
                return 0;
            g_vmu_menu_work.f31 = 3;
            g_vmu_menu_work.st[4] = 0;
            return 1;
        }
    }
}

char vmu_menu_check_vmgame_save_card(VmuMenu *w)
{
    int bit, s, f, x, v, e;
    int m;

    if ((m = vmu_get_ready_mask()) < 0)
        return -1;
    bit = 1 << w->port;
    w->ready = m;
    if (!(w->ready & bit)) {
        if (w->f31 == 2)
            return 0;
        g_vmu_menu_work.f31 = 2;
        g_vmu_menu_work.st[4] = 0;
        return 1;
    } else {
        s = (w->save = vmu_get_savefile_mask()) & bit;
        f = (w->space = vmu_get_free_space_mask()) & bit;
        x = (w->f1c = vmu_get_vmgame_space_mask()) & bit;
        v = (w->vmgame = vmu_get_vmgame_mask()) & bit;
        e = (w->foreign = vmu_get_foreign_exec_mask()) & bit;
        if (e) {
            if (w->f31 == 17)
                return 0;
            g_vmu_menu_work.f31 = 17;
            g_vmu_menu_work.st[4] = 0;
            w->f33 = 2;
            return 1;
        } else {
            if (s & bit & x) {
                if (w->f31 == 5)
                    return 0;
                g_vmu_menu_work.f31 = 5;
                g_vmu_menu_work.st[4] = 0;
                return 1;
            } else if (f & bit & x) {
                if (w->f31 == 6)
                    return 0;
                g_vmu_menu_work.f31 = 6;
                g_vmu_menu_work.st[4] = 0;
                return 1;
            } else if (s & bit & v) {
                if (w->f31 == 5)
                    return 0;
                g_vmu_menu_work.f31 = 5;
                g_vmu_menu_work.st[4] = 0;
                return 1;
            } else if (f & bit & v) {
                if (w->f31 == 6)
                    return 0;
                g_vmu_menu_work.f31 = 6;
                g_vmu_menu_work.st[4] = 0;
                return 1;
            } else {
                if (w->f31 == 3)
                    return 0;
                g_vmu_menu_work.f31 = 3;
                g_vmu_menu_work.st[4] = 0;
                if (s & bit)
                    w->f33 = 1;
                else if (!(f & bit))
                    w->f33 = 0;
                else if (bit & x)
                    w->f33 = 1;
                else
                    w->f33 = 1;
                return 1;
            }
        }
    }
}

char vmu_menu_check_vmgame_card(VmuMenu *work)
{
    int ready;
    int bit;
    int has_save;
    int has_free;
    int has_1c;
    int has_vmgame;
    int has_foreign;

    if ((ready = vmu_get_ready_mask()) < 0) {
        return -1;
    }
    bit = 1 << work->port;
    work->ready = ready;
    if (!(work->ready & bit)) {
        if (work->f31 == 2) {
            return 0;
        }
        g_vmu_menu_work.f31 = 2;
        g_vmu_menu_work.st[4] = 0;
        return 1;
    } else {
        has_save = (work->save = vmu_get_savefile_mask()) & bit;
        has_free = (work->space = vmu_get_free_space_mask()) & bit;
        has_1c = (work->f1c = vmu_get_vmgame_space_mask()) & bit;
        has_vmgame = (work->vmgame = vmu_get_vmgame_mask()) & bit;
        has_foreign = (work->foreign = vmu_get_foreign_exec_mask()) & bit;
        if (has_foreign) {
            if (work->f31 == 17) {
                return 0;
            }
            g_vmu_menu_work.f31 = 17;
            g_vmu_menu_work.st[4] = 0;
            work->f33 = 2;
            return 1;
        } else if (has_1c & bit) {
            if (work->f31 == 14) {
                return 0;
            }
            g_vmu_menu_work.f31 = 14;
            g_vmu_menu_work.st[4] = 0;
            return 1;
        } else if (has_vmgame & bit) {
            if (work->f31 == 16) {
                return 0;
            }
            g_vmu_menu_work.f31 = 16;
            g_vmu_menu_work.st[4] = 0;
            return 1;
        } else {
            if (work->f31 == 3) {
                return 0;
            }
            g_vmu_menu_work.f31 = 3;
            g_vmu_menu_work.st[4] = 0;
            if (has_save & bit) {
                work->f33 = 1;
            } else if (!(has_free & bit)) {
                work->f33 = 0;
            } else if (has_1c & bit) {
                work->f33 = 1;
            } else {
                work->f33 = 1;
            }
            return 1;
        }
    }
}

char vmu_menu_check_load_card(VmuMenu *work)
{
    int ready;
    int bit;
    int save;

    if ((ready = vmu_get_ready_mask()) < 0) {
        return -1;
    }
    bit = 1 << work->port;
    work->ready = ready;
    if (!(work->ready & bit)) {
        if (work->f31 == 2) {
            return 0;
        }
        g_vmu_menu_work.f31 = 2;
        g_vmu_menu_work.st[4] = 0;
        return 1;
    } else {
        work->vmgame = vmu_get_vmgame_mask();
        save = (work->save = vmu_get_savefile_mask()) & bit;
        if (save) {
            if (work->f31 == 5) {
                return 0;
            }
            g_vmu_menu_work.f31 = 5;
            g_vmu_menu_work.st[4] = 0;
            return 1;
        } else {
            if (work->f31 == 4) {
                return 0;
            }
            g_vmu_menu_work.f31 = 4;
            g_vmu_menu_work.st[4] = 0;
            return 1;
        }
    }
}

void vmu_menu_update_objs(void)
{
    GameObject *o;

    g_vmu_slot_grid_state = 1;
    o = g_obj_class_head[5];
    goto check;
loop:
    if (o->active) {
        if (o->update == vmu_menu_tick_message || o->update == vmu_menu_tick_choice_cursor ||
            o->update == vmu_menu_tick_slot_grid || o->update == vmu_menu_tick_destroy_if_closed) {
            o->update(o);
        }
    }
    o = o->next;
check:
    if (o != 0) {
        goto loop;
    } else {
        g_vmu_slot_grid_state = 0;
    }
}

signed char vmu_menu_pad_pressed(int mask)
{
    if ((g_pad_state[0].trig & mask) || (g_pad_state[1].trig & mask)) {
        return 1;
    }
    return 0;
}

void vmu_menu_move_slot_cursor(VmuMenu *work)
{
    if (vmu_menu_pad_pressed(0x10)) {
        snd_play_side_se(0, 75);
        if (--work->cur_x < 0) {
            work->cur_x = 3;
        }
    } else if (vmu_menu_pad_pressed(0x20)) {
        snd_play_side_se(0, 75);
        if (++work->cur_x > 3) {
            work->cur_x = 0;
        }
    } else if (vmu_menu_pad_pressed(0x40)) {
        snd_play_side_se(0, 76);
        work->cur_y = 0;
    } else if (vmu_menu_pad_pressed(0x80)) {
        snd_play_side_se(0, 76);
        work->cur_y = 1;
    }
}

char vmu_menu_poll_yes_no(VmuMenu *work)
{
    short old = work->choice;

    if (vmu_menu_pad_pressed(0x40)) {
        work->choice = 0;
    }
    if (vmu_menu_pad_pressed(0x80)) {
        work->choice = 1;
    }
    if (work->choice != old) {
        snd_play_side_se(0, 76);
    }
    if (vmu_menu_pad_pressed(4)) {
        snd_play_side_se(0, 77);
        return work->choice;
    } else if (vmu_menu_pad_pressed(2)) {
        snd_play_side_se(0, 78);
        return 1;
    }
    return -1;
}

char vmu_menu_poll_yes_no_delayed(VmuMenu *work)
{
    short old = work->choice;

    if (vmu_menu_pad_pressed(0x40)) {
        work->choice = 0;
    }
    if (vmu_menu_pad_pressed(0x80)) {
        work->choice = 1;
    }
    if (work->choice != old) {
        snd_play_side_se(0, 76);
    }
    if (vmu_menu_pad_pressed(4)) {
        snd_play_side_se(0, 77);
        if (work->choice == 1) {
            work->f35 = 45;
        }
        return work->choice;
    } else if (vmu_menu_pad_pressed(2)) {
        snd_play_side_se(0, 78);
        work->f35 = 30;
        return 1;
    }
    return -1;
}

char vmu_menu_poll_confirm_cancel(int confirm, int cancel)
{
    if (vmu_menu_pad_pressed(confirm)) {
        snd_play_side_se(0, 77);
        return 1;
    }
    if (vmu_menu_pad_pressed(cancel)) {
        snd_play_side_se(0, 78);
        return 1;
    }
    return 0;
}

void vmu_menu_step_save_slot_select(VmuMenu *w)
{
    switch (w->st[3]) {
    case 0:
        w->st[3]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(4);
        w->cur_x = w->cur_y = 0;
        vmu_menu_spawn_slot_grid(0);
    case 1:
        if (vmu_menu_scan_port_masks(w)) {
            return;
        }
        vmu_menu_move_slot_cursor(w);
        if (vmu_menu_pad_pressed(2)) {
            vmu_menu_update_objs();
            snd_play_side_se(0, 78);
            w->st[0] = w->f30;
        } else if (vmu_menu_pad_pressed(4)) {
            if (w->ready & (1 << (w->cur_x * 2 + w->cur_y))) {
                w->st[3] = 2;
                w->f31 = 0;
                vmu_menu_select_port(w->cur_x, w->cur_y);
                snd_play_side_se(0, 77);
            } else {
                snd_play_side_se(0, 78);
            }
        }
        break;
    case 2:
        vmu_menu_save_flow_dispatch(w);
        break;
    }
}

void vmu_menu_step_vmgame_slot_select(VmuMenu *w)
{
    switch (w->st[3]) {
    case 0:
        w->st[3]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(4);
        w->cur_x = w->cur_y = 0;
        vmu_menu_spawn_slot_grid(0);
    case 1:
        if (vmu_menu_scan_port_masks(w)) {
            return;
        }
        vmu_menu_move_slot_cursor(w);
        if (vmu_menu_pad_pressed(2)) {
            vmu_menu_update_objs();
            w->st[0] = g_vmu_menu_work.f30;
            snd_play_side_se(0, 78);
        } else if (vmu_menu_pad_pressed(4)) {
            if (w->ready & (1 << (w->cur_x * 2 + w->cur_y))) {
                w->st[3] = 2;
                w->f31 = 0;
                vmu_menu_select_port(w->cur_x, w->cur_y);
                snd_play_side_se(0, 77);
            } else {
                snd_play_side_se(0, 78);
            }
        }
        break;
    case 2:
        vmu_menu_vmgame_save_flow_dispatch(w);
        break;
    }
}

void vmu_menu_step_load_slot_select(VmuMenu *w)
{
    switch (w->st[3]) {
    case 0:
        w->st[3]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(4);
        w->cur_x = w->cur_y = 0;
        vmu_menu_spawn_slot_grid(1);
    case 1:
        if (vmu_menu_scan_port_masks(w)) {
            return;
        }
        vmu_menu_move_slot_cursor(w);
        if (vmu_menu_pad_pressed(2)) {
            vmu_menu_update_objs();
            w->st[0] = g_vmu_menu_work.f30;
            snd_play_side_se(0, 78);
        } else if (vmu_menu_pad_pressed(4)) {
            if (w->ready & (1 << (w->cur_x * 2 + w->cur_y))) {
                w->st[3] = 2;
                w->f31 = 0;
                vmu_menu_select_port(w->cur_x, w->cur_y);
                snd_play_side_se(0, 77);
            } else {
                snd_play_side_se(0, 78);
            }
        }
        break;
    case 2:
        vmu_menu_load_flow_dispatch(w);
        break;
    }
}
