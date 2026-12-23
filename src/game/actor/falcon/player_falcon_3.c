/* @unit 0c067a68-0c067bcc */
#include "game/globals.h"
#include "game/protos.h"

typedef void (*FN)(Fighter *);
void pl_falcon_state_update(Fighter *p)
{
    switch (p->move_class) {
    case 0:
    case 2:
        g_pl_falcon_update_action_tbl[p->move_slot](p);
        break;
    case 1:
    case 3:
        pl_mode01_03_update(p);
        break;
    case 4:
        pl_mode04_update(p);
        break;
    case 5:
        pl_mode05_update(p);
        break;
    case 6:
        pl_mode06_update(p);
        break;
    case 7:
        pl_mode07_update(p);
        break;
    case 8:
        pl_mode08_update(p);
        break;
    case 9:
        pl_mode09_update(p);
        break;
    case 10:
        pl_mode10_update(p);
        break;
    case 11:
        pl_mode11_update(p);
        break;
    case 12:
        pl_mode12_update(p);
        break;
    case 13:
        pl_mode13_update(p);
        break;
    case 14:
        pl_mode14_update(p);
        break;
    case 15:
        pl_mode15_update(p);
        break;
    }
}
void pl_falcon_update_action_default(Fighter *p)
{
    int r = pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (p->key_flags)
        pl_end_action_choose_state(p);
}
void pl_falcon_update_action_7(Fighter *p)
{
    if ((char)pl_step_motion(p)) {
        pl_end_action_choose_state(p);
        return;
    }
    if (p->motion_frame == 34)
        pl_spawn_hit_effect_with_se(p);
    pl_apply_motion_translation(p);
}
