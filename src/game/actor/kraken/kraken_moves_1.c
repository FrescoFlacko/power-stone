/* @unit 0c084168-0c084304 */
#define OWN_pl_start_motion
#include "game/globals.h"
#include "game/protos.h"

void pl_kraken_play_motion_sounds(void);
void pl_start_motion(int a, int b, int c);

int pl_kraken_frame_hook(void)
{
    pl_kraken_play_motion_sounds();
    return 0;
}

void pl_kraken_attack_init(Fighter *p)
{
    switch (p->move_class) {
    case 0:
    case 2:
    default:
        g_kraken_move_init_tab[p->move_slot](p);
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
        pl_mode10_enter(p);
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
void pl_kraken_move00_init(int a)
{
    pl_start_motion(a, 1, 16);
}
void pl_kraken_move01_init(int a)
{
    pl_start_motion(a, 1, 19);
}
void pl_kraken_move02_init(int a)
{
    pl_start_motion(a, 1, 18);
}
void pl_kraken_move03_init(int a)
{
    pl_start_motion(a, 1, 21);
}
void pl_kraken_move04_init(int a)
{
    pl_start_motion(a, 1, 13);
}
void pl_kraken_move05_init(int a)
{
    pl_start_motion(a, 1, 2);
}
void pl_kraken_move06_init(int a)
{
    pl_start_motion(a, 1, 23);
}
void pl_kraken_move07_init(int a)
{
    pl_start_motion(a, 1, 24);
}
void pl_kraken_move08_init(int a)
{
    pl_start_motion(a, 1, 31);
}
void pl_kraken_move09_init(int a)
{
    pl_start_motion(a, 1, 28);
}
void pl_kraken_move10_init(int a)
{
    pl_start_motion(a, 1, 30);
}
void pl_kraken_move11_init(int a)
{
    pl_start_motion(a, 1, 25);
}
void pl_kraken_move12_init(int a)
{
    pl_start_motion(a, 1, 27);
}
