/* @unit 0c08a6c0-0c08a7d4 @fill 00 */

#include "game/globals.h"
#include "game/protos.h"

extern void pl_boss_spawn_hit_bodies(Fighter *);

void pl_boss_reset(Fighter *p)
{
    if (p->cpu_controlled != 0)
        ai_reset_slot(p);
    pl_boss_spawn_hit_bodies(p);
    fx_spawn_player_part_glow((GameObject *)p);
}

int pl_boss_update_limits(Fighter *p)
{
    p->special_flag = 1;
    p->pos.y = 0.0f;
    if (-950.0f > p->pos.x)
        p->pos.x = -950.0f;
    if (p->pos.x > 950.0f)
        p->pos.x = 950.0f;
    if (-950.0f > p->pos.z)
        p->pos.z = -950.0f;
    if (p->pos.z > 950.0f)
        p->pos.z = 950.0f;
    pl_boss_play_motion_sounds(p);
    if (0U)
        p->pressed = 4;
    if (p->state_id == 11) {
        if (p->attack_kind == 6 && !p->count_b && p->step == 2 && !p->count_a) {
            if ((4 & p->pressed) != 0 && (p->held & 0x400) != 0) {
                p->step = 3;
                p->count_b = 1;
            }
        } else if (p->state_id == 11 && p->attack_kind == 4 && !p->count_b && p->timer &&
                   p->step == 1) {
            if ((4 & p->pressed) != 0)
                p->count_b = 1;
        }
    }
    return 0;
}
