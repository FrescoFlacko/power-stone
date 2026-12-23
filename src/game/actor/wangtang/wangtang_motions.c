/* @unit 0c06e18c-0c06e2c0 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    short count;
    signed char used;
} Work;
extern void pl_set_velocity_forward(Fighter *p, int frames, float speed);

void pl_wangtang_start_motion_28(Fighter *p)
{
    pl_start_motion(p, 1, 28);
}

void pl_wangtang_start_motion_0(Fighter *p)
{
    pl_start_motion(p, 1, 0);
}

void pl_wangtang_start_motion_1(Fighter *p)
{
    pl_start_motion(p, 1, 1);
}

void pl_wangtang_start_motion_21(Fighter *p)
{
    pl_start_motion(p, 1, 21);
}

void pl_wangtang_start_motion_3(Fighter *p)
{
    pl_start_motion(p, 1, 3);
}

void pl_wangtang_start_motion_19_b(Fighter *p)
{
    pl_start_motion(p, 1, 19);
}

void pl_wangtang_start_motion_27_fx(Fighter *p)
{
    pl_start_motion(p, 1, 27);
    fx_spawn_on_player_part(p->slot, 0, 14, 0, 24, 67, &k_wangtang_start_motion_27_fx_from, &k_wangtang_start_motion_27_fx_to);
}

void pl_wangtang_start_motion_2(Fighter *p)
{
    pl_start_motion(p, 1, 2);
}

void pl_wangtang_start_motion_fx_17(Fighter *p)
{
    pl_start_motion(p, 1, 30);
    fx_spawn_on_player_part(p->slot, 0, 14, 0, 48, 67, &k_wangtang_start_motion_27_fx_from, &k_wangtang_start_motion_27_fx_to);
    fx_spawn_on_player_part(p->slot, 0, 17, 0, 48, 67, &k_wangtang_start_motion_27_fx_from, &k_wangtang_start_motion_27_fx_to);
    pl_set_velocity_forward(p, 40, 10.0f);
}

void pl_wangtang_start_motion_0_b(Fighter *p)
{
    pl_start_motion(p, 1, 0);
}

void pl_wangtang_start_motion_28_b(Fighter *p)
{
    pl_start_motion(p, 1, 28);
}

void pl_wangtang_start_motion_0_c(Fighter *p)
{
    pl_start_motion(p, 1, 0);
}

void pl_wangtang_start_motion_1_b(Fighter *p)
{
    pl_start_motion(p, 1, 1);
}

void pl_wangtang_start_motion_2_b(Fighter *p)
{
    pl_start_motion(p, 1, 2);
}

void pl_wangtang_start_motion_3_b(Fighter *p)
{
    pl_start_motion(p, 1, 3);
}

void pl_wangtang_start_motion_5(Fighter *p)
{
    pl_start_motion(p, 1, 5);
}

void pl_wangtang_start_motion_14(Fighter *p)
{
    pl_start_motion(p, 1, 14);
}

void pl_wangtang_start_motion_48(Fighter *p)
{
    pl_start_motion(p, 1, 48);
}

void pl_wangtang_start_motion_49(Fighter *p)
{
    pl_start_motion(p, 1, 49);
}
