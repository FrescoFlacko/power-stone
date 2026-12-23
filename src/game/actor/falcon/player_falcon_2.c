/* @unit 0c067944-0c067a68 */
#include "game/globals.h"
#include "game/protos.h"

void pl_falcon_state_enter(Fighter *o)
{
    switch (o->move_class) {
    case 0:
    case 2:
        o->count_b = 0;
        g_pl_falcon_start_action_tbl[o->move_slot](o);
        break;
    case 1:
    case 3:
        pl_mode01_03_enter(o);
        break;
    case 4:
        pl_mode04_enter(o);
        break;
    case 5:
        pl_mode05_enter(o);
        break;
    case 6:
        pl_mode06_enter(o);
        break;
    case 7:
        pl_mode07_enter(o);
        break;
    case 8:
        pl_mode08_enter(o);
        break;
    case 9:
        pl_mode09_enter(o);
        break;
    case 10:
        pl_mode10_enter(o);
        break;
    case 11:
        pl_mode11_enter(o);
        break;
    case 12:
        pl_mode12_enter(o);
        break;
    case 13:
        pl_mode13_enter(o);
        break;
    case 14:
        pl_mode14_enter(o);
        break;
    case 15:
        pl_mode15_enter(o);
        break;
    }
    o->motion_dirty_a = o->motion_dirty_b = 1;
}
