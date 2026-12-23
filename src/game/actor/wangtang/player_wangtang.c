/* @unit 0c06dff0-0c06e18c */
#include "game/globals.h"
#include "game/protos.h"

extern int pl_wangtang_motion_sfx(void);
int pl_wangtang_frame_hook(void)
{
    pl_wangtang_motion_sfx();
    return 0;
}
extern void pl_mode10_alt_enter(Fighter *);
void pl_wangtang_attack_init(Fighter *p)
{
    switch (p->move_class) {
    case 0:
    case 2:
        p->count_b = 0;
        g_pl_wangtang_start_action_tbl[p->move_slot](p);
        break;
    case 1:
    case 3:
        pl_mode01_03_enter(p);
        break;
    case 4:
        pl_mode04_enter(p);
        break;
    case 5:
        pl_mode05_enter(p);
        break;
    case 6:
        pl_mode06_enter(p);
        break;
    case 7:
        pl_mode07_enter(p);
        break;
    case 8:
        pl_mode08_enter(p);
        break;
    case 9:
        pl_mode09_enter(p);
        break;
    case 10:
        if (!p->power_form) {
            pl_mode10_enter(p);
        } else {
            pl_mode10_alt_enter(p);
        }
        break;
    case 11:
        pl_mode11_enter(p);
        break;
    case 12:
        pl_mode12_enter(p);
        break;
    case 13:
        pl_mode13_enter(p);
        break;
    case 14:
        pl_mode14_enter(p);
        break;
    case 15:
        pl_mode15_enter(p);
        break;
    }
    p->motion_dirty_a = p->motion_dirty_b = 1;
}

void pl_wangtang_start_motion_16(void *p)
{
    pl_start_motion(p, 1, 16);
}
void pl_wangtang_start_motion_24(void *p)
{
    pl_start_motion(p, 1, 24);
}
void pl_wangtang_start_motion_17(void *p)
{
    pl_start_motion(p, 1, 17);
}
void pl_wangtang_start_motion_25(void *p)
{
    pl_start_motion(p, 1, 25);
}
void pl_wangtang_start_motion_18(void *p)
{
    pl_start_motion(p, 1, 18);
}
void pl_wangtang_start_motion_29(void *p)
{
    pl_start_motion(p, 1, 29);
}
void pl_wangtang_start_motion_20(void *p)
{
    pl_start_motion(p, 1, 20);
}
void pl_wangtang_start_motion_26(void *p)
{
    pl_start_motion(p, 1, 26);
}
void pl_wangtang_start_motion_19(void *p)
{
    pl_start_motion(p, 1, 19);
}
