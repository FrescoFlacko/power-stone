/* @unit 0c080ff4-0c081130 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    signed char on;
    char p1;
    short timer;
} Trail;
extern void fx_spawn_31(Fighter *p, int n);

int pl_rouge_frame_hook(Fighter *p)
{
    Trail *t = &(*(Trail *)p->work);

    pl_rouge_play_motion_sounds(p);
    if (p->f71f3 && !t->on) {
        t->on = 1;
        fx_spawn_31(p, 0);
    }
    if (!p->f71f3)
        t->on = 0;
    if (p->held & 0x400) {
        t->timer++;
        if (t->timer >= 255)
            t->timer = 255;
    } else {
        t->timer = 0;
    }
    return 0;
}

void pl_rouge_attack_init(Fighter *p)
{
    if (p->move_class == 0 || p->move_class == 2) {
        p->count_b = 0;
        g_rouge_move_init_tab[p->move_slot](p);
        p->motion_dirty_a = p->motion_dirty_b = 1;
    } else {
        pl_falcon_state_enter(p);
    }
}

void pl_rouge_move00_init(Fighter *p)
{
    pl_start_motion(p, 1, 24);
}

void pl_rouge_move01_init(Fighter *p)
{
    pl_start_motion(p, 1, 16);
}

void pl_rouge_move02_init(Fighter *p)
{
    pl_start_motion(p, 1, 25);
}

void pl_rouge_move03_init(Fighter *p)
{
    pl_start_motion(p, 1, 17);
}

void pl_rouge_move04_init(Fighter *p)
{
    pl_start_motion(p, 1, 3);
}

void pl_rouge_move05_init(Fighter *p)
{
    pl_start_motion(p, 1, 26);
}

void pl_rouge_move06_init(Fighter *p)
{
    pl_start_motion(p, 1, 18);
}

void pl_rouge_move07_init(Fighter *p)
{
    pl_start_motion(p, 1, 28);
}

void pl_rouge_move08_init(Fighter *p)
{
    pl_start_motion(p, 1, 19);
}

void pl_rouge_move09_init(Fighter *p)
{
    pl_start_motion(p, 1, 27);
    p->timer = 0;
    p->count_a = 0;
}
