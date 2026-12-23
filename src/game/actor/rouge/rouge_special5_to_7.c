/* @unit 0c0835dc-0c08376c -macsave=1 */

#define OWN_g_players
#define OWN_pl_start_motion
#include "game/globals.h"
#include "game/protos.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern void pl_start_motion(Fighter *p, int a, signed char b);

void pl_rouge_special_id5(Fighter *p)
{
    Vec3 pos;

    pl_step_motion(p);
    if (++p->timer >= 67) {
        p->opponent->vel.y = -10.0f;
        p->opponent->acc.y = -6.3999996f;
        p->opponent->vel.x = p->opponent->vel.z = 0.0f;
        p->opponent->acc.x = p->opponent->acc.z = 0.0f;
        p->step++;
        p->opponent->f0c++;
    }
    p->count_a--;
    if (p->timer == 1) {
        thunk_math_mat_get_translate(
            &PLAYER(p->opponent->slot)->body[PLAYER(p->opponent->slot)->power_form][4], &pos);
        fx_spawn_hit_effect(&pos, &p->opponent->rot, p->opponent->slot, 1);
        snd_play_hit_se(1 - p->slot, 0);
    }
}

void pl_rouge_special_id6(Fighter *p)
{
    pl_step_motion(p);
    if (p->count_a-- <= 0) {
        p->vel.y = -1.0f;
        p->acc.y = -1.1999999f;
        p->vel.x = p->opponent->vel.z = 0.0f;
        p->acc.x = p->opponent->acc.z = 0.0f;
        p->step++;
    }
}

void pl_rouge_special_id7(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (pl_landed(p, 0.0f)) {
        pl_start_motion(p, 1, 146);
        p->step++;
    }
}
