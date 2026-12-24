/* @unit 0c01e798-0c020258 -extra=a=400 */
/* VMU screens: save, load and the VMU game copy, each a flow of card checks, prompts and
 * notices */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    char st[5]; /* 0x00: screen, mode, state, step, sub-step */
    char p5[0x8 - 5];
    short choice; /* 0x08 */
    short f0a; /* 0x0A */
    int ready; /* 0x0C */
    int space; /* 0x10 */
    int save; /* 0x14 */
    int vmgame; /* 0x18 */
    int vmgame_space;
    int port; /* 0x20 */
    int foreign; /* 0x24 */
    float message_y; /* 0x28 */
    signed char cur_x; /* 0x2C */
    signed char cur_y; /* 0x2D */
    signed char done; /* 0x2E */
    char screen_done; /* 0x2F */
    char screen_back; /* 0x30 */
    char flow; /* 0x31 */
    char busy_timer; /* 0x32 */
    char notice; /* 0x33 */
    char vmgame_option; /* 0x34 */
    char close_delay; /* 0x35 */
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

/* Asks whether to save, runs the save flow and ends after a short wait */
void vmu_menu_autosave_prompt_main(void)
{
    if (g_vmu_menu_work.close_delay) {
        if (--g_vmu_menu_work.close_delay == 0) {
            ((signed char *)&g_game_work_sub)[0] = 2;
        }
        return;
    }
    switch (g_vmu_menu_work.st[0]) {
    case 0:
        g_vmu_menu_work.st[0]++;
        g_vmu_menu_work.f0a = 0;
        g_vmu_menu_work.choice = 1;
        g_vmu_menu_work.screen_done = 99;
        g_vmu_menu_work.screen_back = 0;
    case 1:
        g_vmu_menu_work.st[0]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(VMU_MSG_AUTOSAVE_PROMPT);
        vmu_menu_spawn_choice_cursor(14);
    case 2:
        switch (vmu_menu_poll_yes_no_delayed(&g_vmu_menu_work)) {
        case VMU_ANSWER_YES:
            g_vmu_menu_work.st[0]++;
            g_vmu_menu_work.st[2] = g_vmu_menu_work.st[3] = 0;
            break;
        case VMU_ANSWER_NO:
            g_vmu_menu_work.st[0] = VMU_MENU_EXIT;
            break;
        }
        break;
    case 3:
        vmu_menu_run_save(&g_vmu_menu_work);
        break;
    default:
        g_vmu_menu_work.close_delay = 45;
        break;
    }
}

/* VMU menu with a save and a load button */
void vmu_menu_save_load_main(void)
{
    switch (g_vmu_menu_work.st[0]) {
    case 0:
        g_vmu_menu_work.st[0]++;
        g_vmu_menu_work.st[1] = VMU_MENU_LOAD;
        g_vmu_menu_work.f0a = 0;
        g_vmu_menu_work.screen_done = 1;
        g_vmu_menu_work.screen_back = 1;
    case 1:
        g_vmu_menu_work.st[0]++;
        vmu_menu_update_objs();
    case 2:
        if (vmu_menu_pad_pressed(BTN_LEFT)) {
            g_vmu_menu_work.st[1] = VMU_MENU_SAVE;
            snd_play_side_se(0, SE_MENU_CHANGE);
        } else if (vmu_menu_pad_pressed(BTN_RIGHT)) {
            g_vmu_menu_work.st[1] = VMU_MENU_LOAD;
            snd_play_side_se(0, SE_MENU_CHANGE);
        }
        vmu_menu_draw_buttons();
        if (vmu_menu_pad_pressed(BTN_A)) {
            g_vmu_menu_work.st[0]++;
            g_vmu_menu_work.st[2] = g_vmu_menu_work.st[3] = 0;
            snd_play_side_se(0, SE_MENU_CONFIRM);
            break;
        } else if (vmu_menu_pad_pressed(BTN_START)) {
            g_vmu_menu_work.st[0] = VMU_MENU_EXIT;
            snd_play_side_se(0, SE_MENU_CONFIRM);
        }
        break;
    case 3:
        switch (g_vmu_menu_work.st[1]) {
        case VMU_MENU_SAVE:
            vmu_menu_run_save(&g_vmu_menu_work);
            break;
        case VMU_MENU_LOAD:
            vmu_menu_run_load(&g_vmu_menu_work);
            break;
        }
        break;
    default:
        menu_option_return_to_title();
        break;
    }
}

/* Asks whether to save, then runs the save flow */
void vmu_menu_save_prompt_main(void)
{
    switch (g_vmu_menu_work.st[0]) {
    case 0:
        g_vmu_menu_work.st[0]++;
        g_vmu_menu_work.st[1] = VMU_MENU_SAVE;
        g_vmu_menu_work.f0a = 0;
        g_vmu_menu_work.choice = 1;
        g_vmu_menu_work.screen_done = 99;
        g_vmu_menu_work.screen_back = 0;
    case 1:
        g_vmu_menu_work.st[0]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(VMU_MSG_SAVE_PROMPT);
        vmu_menu_spawn_choice_cursor(13);
    case 2:
        switch (vmu_menu_poll_yes_no(&g_vmu_menu_work)) {
        case VMU_ANSWER_YES:
            g_vmu_menu_work.st[0]++;
            g_vmu_menu_work.st[2] = g_vmu_menu_work.st[3] = 0;
            break;
        case VMU_ANSWER_NO:
            g_vmu_menu_work.st[0] = VMU_MENU_EXIT;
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

/* Flow that saves the game and writes the VMU mini-game */
int vmu_menu_vmgame_main(char arg)
{
    switch (g_vmu_menu_work.st[0]) {
    case 0:
        g_vmu_menu_work.st[0]++;
        g_vmu_menu_work.f0a = 0;
        g_vmu_menu_work.choice = 1;
        g_vmu_menu_work.message_y = 100.0f;
        g_vmu_menu_work.vmgame_option = arg;
    case 1:
        g_vmu_menu_work.st[0]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(VMU_MSG_VMGAME_PROMPT_1);
        vmu_menu_spawn_choice_cursor(15);
    case 2:
        switch (vmu_menu_poll_yes_no(&g_vmu_menu_work)) {
        case VMU_ANSWER_YES:
            g_vmu_menu_work.st[0]++;
            break;
        case VMU_ANSWER_NO:
            g_vmu_menu_work.st[0] = VMU_MENU_EXIT;
        }
        return 0;
    case 3:
        g_vmu_menu_work.st[0]++;
        vmu_menu_update_objs();
        g_vmu_menu_work.choice = 1;
        vmu_menu_spawn_message(VMU_MSG_VMGAME_PROMPT_2);
        vmu_menu_spawn_choice_cursor(16);
    case 4:
        switch (vmu_menu_poll_yes_no(&g_vmu_menu_work)) {
        case VMU_ANSWER_YES:
            g_vmu_menu_work.st[0]++;
            break;
        case VMU_ANSWER_NO:
            g_vmu_menu_work.st[0] = VMU_MENU_EXIT;
        }
        return 0;
    case 5:
        g_vmu_menu_work.st[0]++;
        g_vmu_menu_work.screen_done = 7;
        g_vmu_menu_work.screen_back = 99;
        g_vmu_menu_work.st[1] = VMU_MENU_SAVE;
        g_vmu_menu_work.st[2] = VMU_SLOTS_INIT;
        g_vmu_menu_work.flow = VMU_FLOW_CHECK;
    case 6:
        return vmu_menu_run_vmgame_save(&g_vmu_menu_work);
        break;
    case 7:
        g_vmu_menu_work.st[0]++;
        g_vmu_menu_work.st[2] = g_vmu_menu_work.st[3] = 0;
        g_vmu_menu_work.flow = VMU_FLOW_CHECK;
    case 8:
        return vmu_menu_run_vmgame_write(&g_vmu_menu_work);
        break;
    default:
        vmu_menu_update_objs();
        return 2;
    }
}

/* Save flow: scan the ports, handle no card, then choose a slot */
void vmu_menu_run_save(VmuMenu *menu)
{
    switch (menu->st[2]) {
    case VMU_SLOTS_INIT:
        menu->st[2]++;
        menu->st[3] = 0;
        menu->cur_x = 0;
        menu->cur_y = 0;
    case VMU_SLOTS_SCAN:
        vmu_menu_scan_port_masks(menu);
        break;
    case VMU_SLOTS_NO_CARD:
        if (!vmu_menu_scan_port_masks(menu)) {
            vmu_menu_step_no_card_save(menu);
        }
        break;
    case VMU_SLOTS_NONE_FIT:
    case VMU_SLOTS_SELECT:
        vmu_menu_step_save_slot_select(menu);
        break;
    default:
        vmu_menu_update_objs();
        g_vmu_menu_work.st[0] = menu->screen_back;
        break;
    }
}

/* Save flow that runs before the mini-game is written */
int vmu_menu_run_vmgame_save(VmuMenu *menu)
{
    switch (menu->st[2]) {
    case VMU_SLOTS_INIT:
        menu->st[2]++;
        menu->st[3] = 0;
        menu->cur_x = 0;
        menu->cur_y = 0;
    case VMU_SLOTS_SCAN:
        vmu_menu_scan_port_masks(menu);
        break;
    case VMU_SLOTS_NO_CARD:
        if (!vmu_menu_scan_port_masks(menu)) {
            vmu_menu_step_no_card_vmgame_save(menu);
        }
        break;
    case VMU_SLOTS_NONE_FIT:
    case VMU_SLOTS_SELECT:
        vmu_menu_step_vmgame_slot_select(menu);
        break;
    default:
        vmu_menu_update_objs();
        g_vmu_menu_work.st[0] = menu->screen_back;
        break;
    }
    return 0;
}

/* Load flow: scan the ports, handle no card, then choose a slot */
void vmu_menu_run_load(VmuMenu *menu)
{
    switch (menu->st[2]) {
    case VMU_SLOTS_INIT:
        menu->st[2]++;
        menu->st[3] = 0;
        menu->cur_x = 0;
        menu->cur_y = 0;
    case VMU_SLOTS_SCAN:
        vmu_menu_scan_port_masks(menu);
        break;
    case VMU_SLOTS_NO_CARD:
        if (!vmu_menu_scan_port_masks(menu)) {
            vmu_menu_step_no_card_load(menu);
        }
        break;
    case VMU_SLOTS_NONE_FIT:
    case VMU_SLOTS_SELECT:
        vmu_menu_step_load_slot_select(menu);
        break;
    default:
        vmu_menu_update_objs();
        menu->st[0] = menu->screen_back;
        break;
    }
}

/* Runs the states that write or rewrite the VMU mini-game */
int vmu_menu_run_vmgame_write(VmuMenu *menu)
{
    switch (menu->flow) {
    case VMU_FLOW_CHECK:
        vmu_menu_check_vmgame_card(menu);
        return 0;
    case VMU_FLOW_NO_CARD:
        vmu_menu_step_card_lost_vmgame(menu);
        return 0;
    case VMU_FLOW_NO_SPACE:
    case VMU_FLOW_VMGAME_FOREIGN:
        if (vmu_menu_check_vmgame_card(menu) >= 0) {
            vmu_menu_step_notice_by_kind(menu);
        }
        break;
    case VMU_FLOW_VMGAME_REWRITE:
        vmu_menu_state_rewrite_vmgame(menu);
        return 1;
    case VMU_FLOW_VMGAME_WRITE:
        vmu_menu_state_write_vmgame(menu);
        return 1;
    case VMU_FLOW_VMGAME_DONE:
        switch (menu->st[4]) {
        case 0:
            menu->st[4]++;
            vmu_menu_update_objs();
            vmu_menu_spawn_message(VMU_MSG_VMGAME_DONE);
            vmu_menu_spawn_message(VMU_MSG_PRESS_BUTTON);
        case 1:
            if (vmu_menu_poll_confirm_cancel(BTN_ANY, 0)) {
                vmu_menu_update_objs();
                g_vmu_menu_work.st[0] = VMU_MENU_EXIT;
            }
            break;
        }
        return 1;
    case VMU_FLOW_VMGAME_FAILED:
        switch (menu->st[4]) {
        case 0:
            menu->st[4]++;
            vmu_menu_update_objs();
            vmu_menu_spawn_message(VMU_MSG_VMGAME_FAILED);
            vmu_menu_spawn_message(VMU_MSG_PRESS_BUTTON);
        case 1:
            if (vmu_menu_poll_confirm_cancel(BTN_ANY, 0)) {
                vmu_menu_update_objs();
                g_vmu_menu_work.st[0] = VMU_MENU_EXIT;
            }
            break;
        }
        return 1;
    default:
        vmu_menu_update_objs();
        g_vmu_menu_work.st[0] = menu->screen_back;
        break;
    }
    return 0;
}

/* Save: runs the current VMU_FLOW_ step */
void vmu_menu_save_flow_dispatch(VmuMenu *menu)
{
    switch (menu->flow) {
    case VMU_FLOW_CHECK:
        if (vmu_menu_check_save_card(menu) < 0) {
            return;
        }
        break;
    case VMU_FLOW_NO_CARD:
        if (vmu_menu_check_save_card(menu) < 0) {
            return;
        }
        g_vmu_menu_work.st[2] = VMU_SLOTS_NO_CARD;
        g_vmu_menu_work.st[3] = 0;
        break;
    case VMU_FLOW_FILE_EXISTS:
        if (vmu_menu_check_save_card(menu) < 0) {
            return;
        }
        vmu_menu_step_choose_yes_no(menu);
        break;
    case VMU_FLOW_NO_SPACE:
        if (vmu_menu_check_save_card(menu) < 0) {
            return;
        }
        vmu_menu_step_notice_no_space(menu);
        break;
    case VMU_FLOW_NO_FILE:
        g_vmu_menu_work.flow = VMU_FLOW_SAVING;
        g_vmu_menu_work.st[4] = 0;
    case VMU_FLOW_SAVING:
        vmu_menu_state_save(menu);
        break;
    case VMU_FLOW_SAVED:
        vmu_menu_step_save_done_notice(menu);
        break;
    case VMU_FLOW_SAVE_FAILED:
        vmu_menu_step_notice_wait_ok(menu);
        break;
    }
}

/* Dispatches the states of the save that comes before the mini-game write */
void vmu_menu_vmgame_save_flow_dispatch(VmuMenu *menu)
{
    switch (menu->flow) {
    case VMU_FLOW_CHECK:
        if (vmu_menu_check_vmgame_save_card(menu) < 0) {
            return;
        }
        break;
    case VMU_FLOW_NO_CARD:
        if (vmu_menu_check_vmgame_save_card(menu) < 0) {
            return;
        }
        g_vmu_menu_work.st[2] = VMU_SLOTS_NO_CARD;
        g_vmu_menu_work.st[3] = 0;
        break;
    case VMU_FLOW_FILE_EXISTS:
        if (vmu_menu_check_vmgame_save_card(menu) < 0) {
            return;
        }
        vmu_menu_step_choose_yes_no(menu);
        break;
    case VMU_FLOW_NO_SPACE:
    case VMU_FLOW_VMGAME_FOREIGN:
        if (vmu_menu_check_vmgame_save_card(menu) < 0) {
            return;
        }
        vmu_menu_step_notice_by_kind(menu);
        break;
    case VMU_FLOW_SAVING:
        vmu_menu_state_save(menu);
        break;
    case VMU_FLOW_SAVED:
        g_vmu_menu_work.st[0] = menu->screen_done;
        break;
    case VMU_FLOW_SAVE_FAILED:
        vmu_menu_step_notice_wait_ok(menu);
        break;
    }
}

/* Dispatches the states of the load flow */
void vmu_menu_load_flow_dispatch(VmuMenu *menu)
{
    switch (menu->flow) {
    case VMU_FLOW_CHECK:
        if (vmu_menu_check_load_card(menu) < 0) {
            return;
        }
        break;
    case VMU_FLOW_NO_CARD:
        if (vmu_menu_check_load_card(menu) < 0) {
            return;
        }
        g_vmu_menu_work.st[2] = VMU_SLOTS_NO_CARD;
        g_vmu_menu_work.st[3] = 0;
        break;
    case VMU_FLOW_FILE_EXISTS:
        if (vmu_menu_check_load_card(menu) < 0) {
            return;
        }
        g_vmu_menu_work.flow = VMU_FLOW_LOADING;
        g_vmu_menu_work.st[4] = 0;
        break;
    case VMU_FLOW_NO_FILE:
        if (vmu_menu_check_load_card(menu) < 0) {
            return;
        }
        vmu_menu_step_notice_no_save_file(menu);
        break;
    case VMU_FLOW_LOADING:
        vmu_menu_state_load(menu);
        break;
    case VMU_FLOW_LOADED:
        vmu_menu_step_load_done_notice(menu);
        break;
    case VMU_FLOW_LOAD_FAILED:
        vmu_menu_step_notice_wait_ok_flag(menu);
        break;
    default:
        vmu_menu_update_objs();
        g_vmu_menu_work.st[0] = menu->screen_back;
        break;
    }
}

/* Shows the no-card message of the save flow */
void vmu_menu_step_no_card_save(VmuMenu *menu)
{
    switch (menu->st[3]) {
    case 0:
        menu->st[3]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(VMU_MSG_NO_CARD_SAVE);
        vmu_menu_debug_print_stub(0, 4);
    case 1:
        if (vmu_menu_poll_confirm_cancel(BTN_ANY, 0)) {
            vmu_menu_update_objs();
            g_vmu_menu_work.st[0] = g_vmu_menu_work.screen_back;
        }
        break;
    }
}

/* Shows the no-card message of the load flow */
void vmu_menu_step_no_card_load(VmuMenu *menu)
{
    switch (menu->st[3]) {
    case 0:
        menu->st[3]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(VMU_MSG_NO_CARD_LOAD);
    case 1:
        if (vmu_menu_poll_confirm_cancel(BTN_ANY, 0)) {
            vmu_menu_update_objs();
            g_vmu_menu_work.st[0] = 1;
        }
        break;
    }
}

/* Shows the no-card message before the mini-game save */
void vmu_menu_step_no_card_vmgame_save(VmuMenu *menu)
{
    switch (menu->st[3]) {
    case 0:
        menu->st[3]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(VMU_MSG_NO_CARD_VMGAME);
        vmu_menu_debug_print_stub(1, 4);
        vmu_menu_debug_print_stub(2, 128);
    case 1:
        if (vmu_menu_poll_confirm_cancel(BTN_ANY, 0)) {
            vmu_menu_update_objs();
            g_vmu_menu_work.st[0] = g_vmu_menu_work.screen_back;
        }
        break;
    }
}

/* Shows the no-card message during the mini-game write */
void vmu_menu_step_card_lost_vmgame(VmuMenu *menu)
{
    switch (menu->st[4]) {
    case 0:
        menu->st[4]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(VMU_MSG_NO_CARD_VMGAME);
        vmu_menu_debug_print_stub(1, 4);
        vmu_menu_debug_print_stub(2, 128);
    case 1:
        if (vmu_menu_poll_confirm_cancel(BTN_ANY, 0)) {
            vmu_menu_update_objs();
            g_vmu_menu_work.st[0] = g_vmu_menu_work.screen_back;
        }
        break;
    }
}

/* Shows the not-enough-space message and returns to the scan */
void vmu_menu_step_notice_no_space(VmuMenu *menu)
{
    switch (menu->st[4]) {
    case 0:
        menu->st[4]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(VMU_MSG_NO_SPACE);
        vmu_menu_debug_print_stub(0, 4);
    case 1:
        if (vmu_menu_poll_confirm_cancel(BTN_ANY, 0)) {
            menu->st[2] = VMU_SLOTS_INIT;
        }
        break;
    }
}

/* Notice for a card that cannot take the VMU game: no room, or another game's file */
void vmu_menu_step_notice_by_kind(VmuMenu *menu)
{
    switch (menu->st[4]) {
    case 0:
        menu->st[4]++;
        vmu_menu_update_objs();
        switch (menu->notice) {
        case 0:
            vmu_menu_spawn_message(VMU_MSG_VMGAME_SPACE_1);
            vmu_menu_debug_print_stub(0, 4);
            vmu_menu_debug_print_stub(2, 128);
            break;
        case 1:
            vmu_menu_spawn_message(VMU_MSG_VMGAME_SPACE_2);
            vmu_menu_debug_print_stub(0, 128);
            break;
        case 2:
            vmu_menu_spawn_message(VMU_MSG_VMGAME_FOREIGN_1);
            vmu_menu_spawn_message(VMU_MSG_VMGAME_FOREIGN_2);
            break;
        }
    case 1:
        if (vmu_menu_poll_confirm_cancel(BTN_ANY, 0)) {
            menu->st[0] = 5;
        }
        break;
    }
}

/* Shows the no-save-file message and returns to the scan */
void vmu_menu_step_notice_no_save_file(VmuMenu *menu)
{
    switch (menu->st[4]) {
    case 0:
        menu->st[4]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(VMU_MSG_NO_SAVE_FILE);
        vmu_menu_spawn_message(VMU_MSG_PRESS_BUTTON);
    case 1:
        if (vmu_menu_poll_confirm_cancel(BTN_ANY, 0)) {
            menu->st[2] = VMU_SLOTS_INIT;
        }
        break;
    }
}

/* Asks before overwriting an existing save */
void vmu_menu_step_choose_yes_no(VmuMenu *menu)
{
    switch (menu->st[4]) {
    case 0:
        menu->st[4]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(VMU_MSG_OVERWRITE);
        menu->choice = 1;
        vmu_menu_spawn_choice_cursor(9);
    case 1:
        switch (vmu_menu_poll_yes_no(menu)) {
        case VMU_ANSWER_YES:
            g_vmu_menu_work.flow = VMU_FLOW_SAVING;
            g_vmu_menu_work.st[4] = 0;
            break;
        case VMU_ANSWER_NO:
            menu->st[2] = VMU_SLOTS_INIT;
            break;
        }
        break;
    }
}

/* Writes the save file, then goes to SAVED or SAVE_FAILED */
void vmu_menu_state_save(VmuMenu *menu)
{
    switch (menu->st[4]) {
    case 0:
        menu->st[4]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(VMU_MSG_SAVING);
        menu->busy_timer = 60;
    case 1:
        switch (vmu_step_save(menu->port)) {
        case VMU_STEP_BUSY:
            break;
        case VMU_STEP_OK:
            g_vmu_menu_work.flow = VMU_FLOW_SAVED;
            g_vmu_menu_work.st[4] = 0;
            break;
        default:
            g_vmu_menu_work.flow = VMU_FLOW_SAVE_FAILED;
            g_vmu_menu_work.st[4] = 0;
            break;
        }
        break;
    }
}

/* "Saved" notice */
void vmu_menu_step_save_done_notice(VmuMenu *menu)
{
    switch (menu->st[4]) {
    case 0:
        menu->st[4]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(VMU_MSG_SAVED);
        vmu_menu_spawn_message(VMU_MSG_PRESS_BUTTON);
    case 1:
        if (vmu_menu_poll_confirm_cancel(BTN_ANY, 0)) {
            menu->st[4]++;
            vmu_menu_update_objs();
            g_vmu_menu_work.st[0] = menu->screen_done;
        }
        break;
    }
}

/* "Save failed" notice */
void vmu_menu_step_notice_wait_ok(VmuMenu *menu)
{
    switch (menu->st[4]) {
    case 0:
        menu->st[4]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(VMU_MSG_SAVE_FAILED);
        vmu_menu_spawn_message(VMU_MSG_PRESS_BUTTON);
    case 1:
        if (vmu_menu_poll_confirm_cancel(BTN_ANY, 0)) {
            menu->st[2] = VMU_SLOTS_INIT;
        }
        break;
    }
}

/* Loads the save file, then the VMU game's data when the card has it */
void vmu_menu_state_load(VmuMenu *menu)
{
    switch (menu->st[4]) {
    case 0:
        menu->st[4]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(VMU_MSG_LOADING);
        menu->busy_timer = 60;
    case 1:
        switch (vmu_step_load(menu->port)) {
        case VMU_STEP_BUSY:
            break;
        case VMU_STEP_OK:
            if (menu->vmgame & (1 << menu->port)) {
                menu->st[4]++;
                break;
            }
            g_vmu_menu_work.flow = VMU_FLOW_LOADED;
            g_vmu_menu_work.st[4] = 0;
            break;
        default:
            g_vmu_menu_work.flow = VMU_FLOW_LOAD_FAILED;
            g_vmu_menu_work.st[4] = 0;
            break;
        }
        break;
    case 2:
        switch (vmu_step_load_vmgame(menu->port)) {
        case VMU_STEP_BUSY:
            break;
        case VMU_STEP_OK:
            g_vmu_menu_work.flow = VMU_FLOW_LOADED;
            g_vmu_menu_work.st[4] = 0;
            break;
        default:
            g_vmu_menu_work.flow = VMU_FLOW_LOAD_FAILED;
            g_vmu_menu_work.st[4] = 0;
            break;
        }
        break;
    }
}

/* Shows the load-finished message */
void vmu_menu_step_load_done_notice(VmuMenu *menu)
{
    switch (menu->st[4]) {
    case 0:
        menu->st[4]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(VMU_MSG_LOADED);
        vmu_menu_spawn_message(VMU_MSG_PRESS_BUTTON);
    case 1:
        if (vmu_menu_poll_confirm_cancel(BTN_ANY, 0)) {
            vmu_menu_update_objs();
            g_vmu_menu_work.st[0] = 1;
        }
        break;
    }
}

/* "Load failed" notice */
void vmu_menu_step_notice_wait_ok_flag(VmuMenu *menu)
{
    switch (menu->st[4]) {
    case 0:
        menu->st[4]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(VMU_MSG_LOAD_FAILED);
        vmu_menu_spawn_message(VMU_MSG_PRESS_BUTTON);
    case 1:
        if (vmu_menu_poll_confirm_cancel(BTN_ANY, 0)) {
            g_vmu_menu_work.st[0] = 1;
            menu->st[2] = VMU_SLOTS_INIT;
        }
        break;
    }
}

/* Writes the VMU game to the card */
void vmu_menu_state_write_vmgame(VmuMenu *menu)
{
    switch (menu->st[4]) {
    case 0:
        menu->st[4]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(VMU_MSG_VMGAME_WRITING);
        menu->busy_timer = 60;
    case 1:
        switch (vmu_step_write_vmgame(menu->port, menu->vmgame_option)) {
        case VMU_STEP_BUSY:
            break;
        case VMU_STEP_OK:
            g_vmu_menu_work.flow = VMU_FLOW_VMGAME_DONE;
            g_vmu_menu_work.st[4] = 0;
            break;
        default:
            g_vmu_menu_work.flow = VMU_FLOW_VMGAME_FAILED;
            g_vmu_menu_work.st[4] = 0;
            break;
        }
        break;
    }
}

/* Writes over the VMU game already on the card */
void vmu_menu_state_rewrite_vmgame(VmuMenu *menu)
{
    switch (menu->st[4]) {
    case 0:
        menu->st[4]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(VMU_MSG_VMGAME_WRITING);
        menu->busy_timer = 60;
    case 1:
        switch (vmu_step_rewrite_vmgame(menu->port, menu->vmgame_option)) {
        case VMU_STEP_BUSY:
            break;
        case VMU_STEP_OK:
            g_vmu_menu_work.flow = VMU_FLOW_VMGAME_DONE;
            g_vmu_menu_work.st[4] = 0;
            break;
        default:
            g_vmu_menu_work.flow = VMU_FLOW_VMGAME_FAILED;
            g_vmu_menu_work.st[4] = 0;
            break;
        }
        break;
    }
}

/* Stores the selected port from its grid column and row */
void vmu_menu_select_port(char x, char y)
{
    g_vmu_menu_work.port = x * 2 + y;
}

void vmu_menu_tick_message(GameObject *obj)
{
    if (g_vmu_menu_work.done) {
        obj_destroy(obj);
    }
}

void vmu_menu_spawn_message(signed char kind)
{
    GameObject *obj;

    g_vmu_menu_work.done = 0;
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = 2;
        obj->visible = 1;
        obj->update = vmu_menu_tick_message;
        obj->flags = DRAW_POS_ROT;
        obj->prio = 0;
        obj->pos.x = obj->pos.y = obj->pos.z = 0.0f;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->kind = kind;
        obj->pos.y = g_vmu_menu_work.message_y;
        obj->part[0]->active = 1;
        obj->part[0]->timer = 0;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj_part_set_model(obj->part[0], g_res_system_font, k_vmu_message_parts[kind].model);
        obj->part[0]->pos = k_vmu_message_parts[kind].pos;
    }
}

void vmu_menu_tick_choice_cursor(GameObject *obj)
{
    if (obj->work_d != g_vmu_sel.s) {
        obj->work_d = g_vmu_sel.b;
        obj->part[0]->pos.x = -60.0f + obj->work_d * 120.0f;
    }
    obj->timer = 0x5B0 + obj->timer;
    obj->part[0]->color.a = 0.75f + math_sin_angle16(obj->timer) * 0.25f;
    if (g_vmu_menu_work.done) {
        obj_destroy(obj);
    }
}

void vmu_menu_spawn_choice_cursor(signed char kind)
{
    GameObject *obj;
    VmuMenu *work = &g_vmu_menu_work;

    work->done = 0;
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = 2;
        obj->visible = 1;
        obj->update = vmu_menu_tick_choice_cursor;
        obj->flags = DRAW_POS_ROT;
        obj->prio = 0;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->work_d = *(signed char *)&work->choice;
        obj->timer = 0;
        obj->pos = k_vmu_message_parts[kind].pos;
        obj->pos.y = work->message_y;
        obj->part[0]->active = 1;
        obj->part[0]->timer = 0;
        obj->part[0]->flags = DRAW_POS_ROT | DRAW_ALPHA;
        obj_part_set_model(obj->part[0], g_res_system_font, 15);
        obj->part[0]->pos.x = -60.0f + obj->work_d * 120.0f;
        obj->part[0]->color.a = 0.75f + math_sin_angle16(obj->timer) * 0.25f;
    }
}

/* Updates the eight VMU slot icons and the slot cursor */
void vmu_menu_tick_slot_grid(GameObject *obj)
{
    int i;
    int mask;
    char cur;
    ObjPart *part;
    VmuMenu *work = &g_vmu_menu_work;

    if (obj->kind) {
    }
    mask = work->ready;
    for (i = 0; i < 8; i++) {
        part = obj->part[i];
        part->pos.x = 0.0f + (i & 1) * 120.0f;
        part->pos.y = 0.0f - (i >> 1) * 30.0f;
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U) {
            obj->alpha = mask;
        }
        if (mask & (1 << i)) {
            obj->part[i]->color.a = 1.0f;
        } else {
            obj->part[i]->color.a = 0.5f;
        }
    }
    cur = work->cur_x;
    if (obj->work_c != cur || obj->work_d != work->cur_y) {
        obj->work_c = cur;
        obj->work_d = work->cur_y;
        part = obj->part[8];
        part->pos.x = 0.0f + obj->work_d * 120.0f;
        part->pos.y = -(obj->work_c * 30.0f) + 0.0f;
    }
    obj->timer = obj->timer + 0x5B0;
    obj->part[8]->color.a = 0.75f + math_sin_angle16(obj->timer) * 0.25f;
    if (work->done) {
        obj_destroy(obj);
    }
}

/* Spawns the eight VMU slot icons and the slot cursor */
void vmu_menu_spawn_slot_grid(char kind)
{
    GameObject *obj;
    int i;
    char unused_c;

    g_vmu_slot_grid_state = 0;
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 9, 0)) != 0) {
        obj->active = 1;
        obj->slot = 2;
        obj->visible = 1;
        obj->update = vmu_menu_tick_slot_grid;
        obj->flags = DRAW_POS_ROT;
        obj->prio = 0;
        obj->pos.x = obj->pos.y = obj->pos.z = 0.0f;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->work_c = 99;
        obj->work_d = 99;
        obj->kind = kind;
        obj->timer = 0;
        obj->pos.y = g_vmu_slot_grid_pos;
        for (i = 0; i < 8; i++) {
            obj->part[i]->active = 1;
            obj->part[i]->timer = 0;
            obj->part[i]->flags = DRAW_POS_ROT | DRAW_ALPHA;
            obj_part_set_model(obj->part[i], g_res_system_font, (i & 1) + 12);
        }
        obj->part[8]->active = 1;
        obj->part[8]->timer = 0;
        obj->part[8]->flags = DRAW_POS_ROT | DRAW_ALPHA;
        obj_part_set_model(obj->part[8], g_res_system_font, 35);
        obj->part[8]->color.a = math_sin_angle16(obj->timer) * 0.25f + 0.75f;
    }
}

/* Destroys a menu object once the menu objects are closed */
void vmu_menu_tick_destroy_if_closed(GameObject *obj)
{
    if (g_vmu_slot_grid_state)
        obj_destroy(obj);
}

/* Empty debug print left in the VMU menu */
void vmu_menu_debug_print_stub(int unused_a, int unused_b)
{
    int x[1];
}

/* Refreshes the card masks and picks the slot screen that fits; 1 when the screen changes, -1
 * while busy */
char vmu_menu_scan_port_masks(VmuMenu *menu)
{
    int ready;

    if ((ready = vmu_get_ready_mask()) < 0)
        return -1;
    menu->ready = ready;
    if (ready == 0) {
        if (menu->st[2] == VMU_SLOTS_NO_CARD)
            return 0;
        g_vmu_menu_work.st[2] = VMU_SLOTS_NO_CARD;
        g_vmu_menu_work.st[3] = 0;
        return 1;
    }
    menu->save = vmu_get_savefile_mask();
    menu->space = vmu_get_free_space_mask();
    menu->vmgame = vmu_get_vmgame_mask();
    menu->vmgame_space = vmu_get_vmgame_space_mask();
    switch (menu->st[1]) {
    case VMU_MENU_SAVE:
        if (menu->save | menu->space) {
            if (menu->st[2] == VMU_SLOTS_SELECT)
                return 0;
            g_vmu_menu_work.st[2] = VMU_SLOTS_SELECT;
            g_vmu_menu_work.st[3] = 0;
            return 1;
        } else {
            if (menu->st[2] == VMU_SLOTS_NONE_FIT)
                return 0;
            g_vmu_menu_work.st[2] = VMU_SLOTS_NONE_FIT;
            g_vmu_menu_work.st[3] = 0;
            return 1;
        }
        break;
    case VMU_MENU_LOAD:
    case 2:
        if (menu->save) {
            if (menu->st[2] == VMU_SLOTS_SELECT)
                return 0;
            g_vmu_menu_work.st[2] = VMU_SLOTS_SELECT;
            g_vmu_menu_work.st[3] = 0;
            return 1;
        } else {
            if (menu->st[2] == VMU_SLOTS_NONE_FIT)
                return 0;
            g_vmu_menu_work.st[2] = VMU_SLOTS_NONE_FIT;
            g_vmu_menu_work.st[3] = 0;
            return 1;
        }
        break;
    }
    return 0;
}

/* Checks the chosen card for the save flow and selects the next state */
char vmu_menu_check_save_card(VmuMenu *menu)
{
    int bit, has_save, has_space;
    int ready;
    int unused_r;

    if ((ready = vmu_get_ready_mask()) < 0)
        return -1;
    bit = 1 << menu->port;
    menu->ready = ready;
    if (!(menu->ready & bit)) {
        if (menu->flow == VMU_FLOW_NO_CARD)
            return 0;
        g_vmu_menu_work.flow = VMU_FLOW_NO_CARD;
        g_vmu_menu_work.st[4] = 0;
        return 1;
    } else {
        has_save = menu->save = vmu_get_savefile_mask();
        has_save &= bit;
        has_space = menu->space = vmu_get_free_space_mask();
        has_space &= bit;
        if (has_save) {
            if (menu->flow == VMU_FLOW_FILE_EXISTS)
                return 0;
            g_vmu_menu_work.flow = VMU_FLOW_FILE_EXISTS;
            g_vmu_menu_work.st[4] = 0;
            return 1;
        } else if (has_space && !has_save) {
            if (menu->flow == VMU_FLOW_NO_FILE)
                return 0;
            g_vmu_menu_work.flow = VMU_FLOW_NO_FILE;
            g_vmu_menu_work.st[4] = 0;
            return 1;
        } else {
            if (menu->flow == VMU_FLOW_NO_SPACE)
                return 0;
            g_vmu_menu_work.flow = VMU_FLOW_NO_SPACE;
            g_vmu_menu_work.st[4] = 0;
            return 1;
        }
    }
}

/* Checks the chosen card for the save before the mini-game write */
char vmu_menu_check_vmgame_save_card(VmuMenu *menu)
{
    int bit, has_save, has_space, x, has_vmgame, has_foreign;
    int ready;

    if ((ready = vmu_get_ready_mask()) < 0)
        return -1;
    bit = 1 << menu->port;
    menu->ready = ready;
    if (!(menu->ready & bit)) {
        if (menu->flow == VMU_FLOW_NO_CARD)
            return 0;
        g_vmu_menu_work.flow = VMU_FLOW_NO_CARD;
        g_vmu_menu_work.st[4] = 0;
        return 1;
    } else {
        has_save = (menu->save = vmu_get_savefile_mask()) & bit;
        has_space = (menu->space = vmu_get_free_space_mask()) & bit;
        x = (menu->vmgame_space = vmu_get_vmgame_space_mask()) & bit;
        has_vmgame = (menu->vmgame = vmu_get_vmgame_mask()) & bit;
        has_foreign = (menu->foreign = vmu_get_foreign_exec_mask()) & bit;
        if (has_foreign) {
            if (menu->flow == VMU_FLOW_VMGAME_FOREIGN)
                return 0;
            g_vmu_menu_work.flow = VMU_FLOW_VMGAME_FOREIGN;
            g_vmu_menu_work.st[4] = 0;
            menu->notice = 2;
            return 1;
        } else {
            if (has_save & bit & x) {
                if (menu->flow == VMU_FLOW_FILE_EXISTS)
                    return 0;
                g_vmu_menu_work.flow = VMU_FLOW_FILE_EXISTS;
                g_vmu_menu_work.st[4] = 0;
                return 1;
            } else if (has_space & bit & x) {
                if (menu->flow == VMU_FLOW_SAVING)
                    return 0;
                g_vmu_menu_work.flow = VMU_FLOW_SAVING;
                g_vmu_menu_work.st[4] = 0;
                return 1;
            } else if (has_save & bit & has_vmgame) {
                if (menu->flow == VMU_FLOW_FILE_EXISTS)
                    return 0;
                g_vmu_menu_work.flow = VMU_FLOW_FILE_EXISTS;
                g_vmu_menu_work.st[4] = 0;
                return 1;
            } else if (has_space & bit & has_vmgame) {
                if (menu->flow == VMU_FLOW_SAVING)
                    return 0;
                g_vmu_menu_work.flow = VMU_FLOW_SAVING;
                g_vmu_menu_work.st[4] = 0;
                return 1;
            } else {
                if (menu->flow == VMU_FLOW_NO_SPACE)
                    return 0;
                g_vmu_menu_work.flow = VMU_FLOW_NO_SPACE;
                g_vmu_menu_work.st[4] = 0;
                if (has_save & bit)
                    menu->notice = 1;
                else if (!(has_space & bit))
                    menu->notice = 0;
                else if (bit & x)
                    menu->notice = 1;
                else
                    menu->notice = 1;
                return 1;
            }
        }
    }
}

/* Checks the chosen card for the mini-game write */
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
        if (work->flow == VMU_FLOW_NO_CARD) {
            return 0;
        }
        g_vmu_menu_work.flow = VMU_FLOW_NO_CARD;
        g_vmu_menu_work.st[4] = 0;
        return 1;
    } else {
        has_save = (work->save = vmu_get_savefile_mask()) & bit;
        has_free = (work->space = vmu_get_free_space_mask()) & bit;
        has_1c = (work->vmgame_space = vmu_get_vmgame_space_mask()) & bit;
        has_vmgame = (work->vmgame = vmu_get_vmgame_mask()) & bit;
        has_foreign = (work->foreign = vmu_get_foreign_exec_mask()) & bit;
        if (has_foreign) {
            if (work->flow == VMU_FLOW_VMGAME_FOREIGN) {
                return 0;
            }
            g_vmu_menu_work.flow = VMU_FLOW_VMGAME_FOREIGN;
            g_vmu_menu_work.st[4] = 0;
            work->notice = 2;
            return 1;
        } else if (has_1c & bit) {
            if (work->flow == VMU_FLOW_VMGAME_WRITE) {
                return 0;
            }
            g_vmu_menu_work.flow = VMU_FLOW_VMGAME_WRITE;
            g_vmu_menu_work.st[4] = 0;
            return 1;
        } else if (has_vmgame & bit) {
            if (work->flow == VMU_FLOW_VMGAME_REWRITE) {
                return 0;
            }
            g_vmu_menu_work.flow = VMU_FLOW_VMGAME_REWRITE;
            g_vmu_menu_work.st[4] = 0;
            return 1;
        } else {
            if (work->flow == VMU_FLOW_NO_SPACE) {
                return 0;
            }
            g_vmu_menu_work.flow = VMU_FLOW_NO_SPACE;
            g_vmu_menu_work.st[4] = 0;
            if (has_save & bit) {
                work->notice = 1;
            } else if (!(has_free & bit)) {
                work->notice = 0;
            } else if (has_1c & bit) {
                work->notice = 1;
            } else {
                work->notice = 1;
            }
            return 1;
        }
    }
}

/* Checks the chosen card for the load flow */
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
        if (work->flow == VMU_FLOW_NO_CARD) {
            return 0;
        }
        g_vmu_menu_work.flow = VMU_FLOW_NO_CARD;
        g_vmu_menu_work.st[4] = 0;
        return 1;
    } else {
        work->vmgame = vmu_get_vmgame_mask();
        save = (work->save = vmu_get_savefile_mask()) & bit;
        if (save) {
            if (work->flow == VMU_FLOW_FILE_EXISTS) {
                return 0;
            }
            g_vmu_menu_work.flow = VMU_FLOW_FILE_EXISTS;
            g_vmu_menu_work.st[4] = 0;
            return 1;
        } else {
            if (work->flow == VMU_FLOW_NO_FILE) {
                return 0;
            }
            g_vmu_menu_work.flow = VMU_FLOW_NO_FILE;
            g_vmu_menu_work.st[4] = 0;
            return 1;
        }
    }
}

void vmu_menu_update_objs(void)
{
    GameObject *obj;

    g_vmu_slot_grid_state = 1;
    obj = g_obj_class_head[5];
    goto check;
loop:
    if (obj->active) {
        if (obj->update == vmu_menu_tick_message || obj->update == vmu_menu_tick_choice_cursor ||
            obj->update == vmu_menu_tick_slot_grid ||
            obj->update == vmu_menu_tick_destroy_if_closed) {
            obj->update(obj);
        }
    }
    obj = obj->next;
check:
    if (obj != 0) {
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

/* Moves the slot cursor on the four-by-two grid */
void vmu_menu_move_slot_cursor(VmuMenu *work)
{
    if (vmu_menu_pad_pressed(BTN_UP)) {
        snd_play_side_se(0, SE_MENU_MOVE);
        if (--work->cur_x < 0) {
            work->cur_x = 3;
        }
    } else if (vmu_menu_pad_pressed(BTN_DOWN)) {
        snd_play_side_se(0, SE_MENU_MOVE);
        if (++work->cur_x > 3) {
            work->cur_x = 0;
        }
    } else if (vmu_menu_pad_pressed(BTN_LEFT)) {
        snd_play_side_se(0, SE_MENU_CHANGE);
        work->cur_y = 0;
    } else if (vmu_menu_pad_pressed(BTN_RIGHT)) {
        snd_play_side_se(0, SE_MENU_CHANGE);
        work->cur_y = 1;
    }
}

char vmu_menu_poll_yes_no(VmuMenu *work)
{
    short old = work->choice;

    if (vmu_menu_pad_pressed(BTN_LEFT)) {
        work->choice = 0;
    }
    if (vmu_menu_pad_pressed(BTN_RIGHT)) {
        work->choice = 1;
    }
    if (work->choice != old) {
        snd_play_side_se(0, SE_MENU_CHANGE);
    }
    if (vmu_menu_pad_pressed(BTN_A)) {
        snd_play_side_se(0, SE_MENU_CONFIRM);
        return work->choice;
    } else if (vmu_menu_pad_pressed(BTN_B)) {
        snd_play_side_se(0, SE_MENU_CANCEL);
        return 1;
    }
    return -1;
}

/* Yes/no choice that starts an exit delay after an answer */
char vmu_menu_poll_yes_no_delayed(VmuMenu *work)
{
    short old = work->choice;

    if (vmu_menu_pad_pressed(BTN_LEFT)) {
        work->choice = 0;
    }
    if (vmu_menu_pad_pressed(BTN_RIGHT)) {
        work->choice = 1;
    }
    if (work->choice != old) {
        snd_play_side_se(0, SE_MENU_CHANGE);
    }
    if (vmu_menu_pad_pressed(BTN_A)) {
        snd_play_side_se(0, SE_MENU_CONFIRM);
        if (work->choice == 1) {
            work->close_delay = 45;
        }
        return work->choice;
    } else if (vmu_menu_pad_pressed(BTN_B)) {
        snd_play_side_se(0, SE_MENU_CANCEL);
        work->close_delay = 30;
        return 1;
    }
    return -1;
}

char vmu_menu_poll_confirm_cancel(int confirm, int cancel)
{
    if (vmu_menu_pad_pressed(confirm)) {
        snd_play_side_se(0, SE_MENU_CONFIRM);
        return 1;
    }
    if (vmu_menu_pad_pressed(cancel)) {
        snd_play_side_se(0, SE_MENU_CANCEL);
        return 1;
    }
    return 0;
}

/* Slot selection of the save flow */
void vmu_menu_step_save_slot_select(VmuMenu *menu)
{
    switch (menu->st[3]) {
    case 0:
        menu->st[3]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(VMU_MSG_CHOOSE_SLOT);
        menu->cur_x = menu->cur_y = 0;
        vmu_menu_spawn_slot_grid(0);
    case 1:
        if (vmu_menu_scan_port_masks(menu)) {
            return;
        }
        vmu_menu_move_slot_cursor(menu);
        if (vmu_menu_pad_pressed(BTN_B)) {
            vmu_menu_update_objs();
            snd_play_side_se(0, SE_MENU_CANCEL);
            menu->st[0] = menu->screen_back;
        } else if (vmu_menu_pad_pressed(BTN_A)) {
            if (menu->ready & (1 << (menu->cur_x * 2 + menu->cur_y))) {
                menu->st[3] = 2;
                menu->flow = VMU_FLOW_CHECK;
                vmu_menu_select_port(menu->cur_x, menu->cur_y);
                snd_play_side_se(0, SE_MENU_CONFIRM);
            } else {
                snd_play_side_se(0, SE_MENU_CANCEL);
            }
        }
        break;
    case 2:
        vmu_menu_save_flow_dispatch(menu);
        break;
    }
}

/* Slot selection of the mini-game save flow */
void vmu_menu_step_vmgame_slot_select(VmuMenu *menu)
{
    switch (menu->st[3]) {
    case 0:
        menu->st[3]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(VMU_MSG_CHOOSE_SLOT);
        menu->cur_x = menu->cur_y = 0;
        vmu_menu_spawn_slot_grid(0);
    case 1:
        if (vmu_menu_scan_port_masks(menu)) {
            return;
        }
        vmu_menu_move_slot_cursor(menu);
        if (vmu_menu_pad_pressed(BTN_B)) {
            vmu_menu_update_objs();
            menu->st[0] = g_vmu_menu_work.screen_back;
            snd_play_side_se(0, SE_MENU_CANCEL);
        } else if (vmu_menu_pad_pressed(BTN_A)) {
            if (menu->ready & (1 << (menu->cur_x * 2 + menu->cur_y))) {
                menu->st[3] = 2;
                menu->flow = VMU_FLOW_CHECK;
                vmu_menu_select_port(menu->cur_x, menu->cur_y);
                snd_play_side_se(0, SE_MENU_CONFIRM);
            } else {
                snd_play_side_se(0, SE_MENU_CANCEL);
            }
        }
        break;
    case 2:
        vmu_menu_vmgame_save_flow_dispatch(menu);
        break;
    }
}

/* Slot selection of the load flow */
void vmu_menu_step_load_slot_select(VmuMenu *menu)
{
    switch (menu->st[3]) {
    case 0:
        menu->st[3]++;
        vmu_menu_update_objs();
        vmu_menu_spawn_message(VMU_MSG_CHOOSE_SLOT);
        menu->cur_x = menu->cur_y = 0;
        vmu_menu_spawn_slot_grid(1);
    case 1:
        if (vmu_menu_scan_port_masks(menu)) {
            return;
        }
        vmu_menu_move_slot_cursor(menu);
        if (vmu_menu_pad_pressed(BTN_B)) {
            vmu_menu_update_objs();
            menu->st[0] = g_vmu_menu_work.screen_back;
            snd_play_side_se(0, SE_MENU_CANCEL);
        } else if (vmu_menu_pad_pressed(BTN_A)) {
            if (menu->ready & (1 << (menu->cur_x * 2 + menu->cur_y))) {
                menu->st[3] = 2;
                menu->flow = VMU_FLOW_CHECK;
                vmu_menu_select_port(menu->cur_x, menu->cur_y);
                snd_play_side_se(0, SE_MENU_CONFIRM);
            } else {
                snd_play_side_se(0, SE_MENU_CANCEL);
            }
        }
        break;
    case 2:
        vmu_menu_load_flow_dispatch(menu);
        break;
    }
}
