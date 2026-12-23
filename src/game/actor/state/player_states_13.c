/* @unit 0c0976fc-0c09788c */
#include "game/globals.h"
#include "game/protos.h"

extern void pl_valgas_transform_update();
void pl_state41_phase_launch(Fighter *p)
{
    char c;
    Fighter *q;
    if (pl_step_motion(p) && p->count_a == 0) {
        pl_start_motion(p, 2, 208);
        p->count_a++;
    }
    if ((c = hit_find_interactable_contact(p, 11))) {
        q = p->contacts[c - 1];
        p->pos.x = q->pos.x;
        p->pos.z = q->pos.z;
        p->pos.y = q->pos.y - hit_get_body_height(p);
    }
    if (--p->timer == 0) {
        p->vel.x = math_cos_angle16(0x14000 - p->rot.y) * 5.0f;
        p->vel.z = math_sin_angle16(0x14000 - p->rot.y) * 5.0f;
        p->acc.x = p->acc.z = 0.0f;
        p->vel.y = 18.0f;
        p->acc.y = -1.5f;
        pl_start_motion(p, 0, 8);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->step++;
    }
}
void pl_state41_phase_air(Fighter *p)
{
    pl_step_motion(p);
    if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
        pl_spawn_hit_effect_with_se(p);
        pl_change_state(p, 6, 0);
        return;
    }
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
}
void pl_state41_update(Fighter *p)
{
    switch (p->step) {
    case 1:
        pl_state41_phase_air(p);
        break;
    case 0:
    case 2:
        pl_state41_phase_launch(p);
        break;
    }
}
void pl_state42_update()
{
    pl_valgas_transform_update();
}
