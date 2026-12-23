/* @unit 0c07e930-0c07eaa4 */
#include "game/globals.h"
#include "game/protos.h"

extern void fx_spawn_ayame_atk_glint(char *pl, int type);

void pl_ayame_attack_init(char *pl)
{
    switch (pl[0x721F]) {
    case 0:
    case 2:
        g_ayame_move_init_tab[pl[0x7238]](pl);
        break;
    case 1:
    case 3:
        pl_mode01_03_enter((Fighter *)pl);
        break;
    case 4:
        pl_mode04_enter((Fighter *)pl);
        break;
    case 5:
        pl_mode05_enter((Fighter *)pl);
        break;
    case 6:
        pl_mode06_enter((Fighter *)pl);
        break;
    case 7:
        pl_mode07_enter((Fighter *)pl);
        break;
    case 8:
        pl_mode08_enter((Fighter *)pl);
        break;
    case 9:
        pl_mode09_enter((Fighter *)pl);
        break;
    case 10:
        pl_mode10_enter((Fighter *)pl);
        break;
    case 11:
        pl_mode11_enter((Fighter *)pl);
        break;
    case 12:
        pl_mode12_enter((Fighter *)pl);
        break;
    case 13:
        pl_mode13_enter((Fighter *)pl);
        if (pl[0x721E] == 0) {
            fx_spawn_ayame_atk_glint(pl, 26);
        }
        break;
    case 14:
        pl_mode14_enter((Fighter *)pl);
        break;
    case 15:
        pl_mode15_enter((Fighter *)pl);
        break;
    default:
        pl_end_action_choose_state((Fighter *)pl);
        break;
    }
    *(unsigned char *)(pl + 0x71A8) = *(unsigned char *)(pl + 0x71A9) = 1;
}

void pl_ayame_move_update_default(char *pl)
{
    pl_step_motion((Fighter *)pl);
    pl_apply_motion_translation((Fighter *)pl);
    if (pl[0x71AA] != 0) {
        pl_end_action_choose_state((Fighter *)pl);
    }
}
