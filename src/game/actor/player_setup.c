/* @unit 0c098c48-0c098fbe -extra=a=400 */
#include "game/globals.h"

extern void pl_start_motion(Fighter *p, int a, int b);
extern signed char pl_step_motion(Fighter *);
extern void pl_apply_velocity(Fighter *p);
extern void pl_apply_acceleration(Fighter *p);
extern char pl_landed(Fighter *p);
extern void pl_mash_reduce_counter(Fighter *, unsigned char *);
extern void pl_change_state(Fighter *p, int a, int b);
extern void cam_request_mode_25(char, char);
extern void ui_draw_mash_prompt(int slot);

GameObject *pl_find_contact_obj_kind14(Fighter *p)
{
    char i;

    for (i = 0; i < p->ncontacts; i++) {
        if (((GameObject **)p->contacts)[i] == 0)
            continue;
        if ((((GameObject **)p->contacts)[i])->kind == 14)
            return ((GameObject **)p->contacts)[i];
    }
    return 0;
}

int pl_setup_return_zero(void)
{
    return 0;
}

int pl_hitreact_check_obj_kind14(Fighter *p)
{
    GameObject *o;

    if ((o = pl_find_contact_obj_kind14(p)) != 0) {
        o->f2db = 1;
        if (o->f30e == 38) {
            p->hit_reaction_id = 12;
            p->step2 = 4;
            p->f0c = 0;
        }
        if (o->f30e == 1) {
            p->hit_reaction_id = 12;
            p->step2 = 1;
            p->f0c = 0;
        }
        if (o->f30e == 2) {
            p->hit_reaction_id = 12;
            p->step2 = 2;
            p->f0c = 0;
        }
        if (o->f30e == 3) {
            p->hit_reaction_id = 12;
            p->step2 = 3;
            p->f0c = 0;
        }
        if (o->f30e) {
            p->hit_reaction_id = 12;
            p->step2 = 4;
            p->f0c = 0;
        }
        return 1;
    }
    return 0;
}

void pl_hitreact_12_sub01_update(Fighter *p)
{
    switch (p->f0c) {
    case 0:
        p->f0c = 1;
        pl_start_motion(p, 2, 152);
        p->vel.x = 0.0f;
        p->vel.y = 0.0f;
        p->vel.z = 0.0f;
        p->acc.y = -1.08799994f;
        p->count_b = 40;
        break;
    case 1:
        if (!(p->vel.y < 0.0f && pl_landed(p))) {
            pl_step_motion(p);
            pl_apply_velocity(p);
            pl_apply_acceleration(p);
            pl_mash_reduce_counter(p, (unsigned char *)&p->count_b);
            ui_draw_mash_prompt(p->slot);
        } else {
            p->f0c = 2;
            pl_start_motion(p, 2, 145);
            p->count_c = 240;
        }
        break;
    case 2:
        if (p->count_c)
            p->count_c--;
        if (p->count_b && p->count_c) {
            pl_step_motion(p);
            pl_mash_reduce_counter(p, (unsigned char *)&p->count_b);
            ui_draw_mash_prompt(p->slot);
        } else {
            p->f0c = 3;
        }
        break;
    case 3:
        pl_change_state(p, 15, 1);
        break;
    }
}

void pl_hitreact_12_sub2_update(Fighter *p)
{
    switch (p->f0c) {
    case 0:
        p->f0c = 1;
        cam_request_mode_25(p->slot, 3);
        pl_start_motion(p, 2, 152);
        p->vel.x = 0.0f;
        p->vel.y = 0.0f;
        p->vel.z = -20.0f;
        p->count_b = 20;
        p->count_c = 20;
        break;
    case 1:
        p->hit_on[2] = 1;
        if (--p->count_c == 0) {
            p->f0c = 2;
            p->count_c = 20;
        } else {
            pl_step_motion(p);
            pl_apply_velocity(p);
            pl_mash_reduce_counter(p, (unsigned char *)&p->count_b);
            ui_draw_mash_prompt(p->slot);
        }
        break;
    case 2:
        p->hit_on[2] = 1;
        if (--p->count_c == 0) {
            p->f0c = 3;
            pl_start_motion(p, 2, 145);
            p->vel.z = 20.0f;
            p->count_c = 20;
        } else {
            pl_mash_reduce_counter(p, (unsigned char *)&p->count_b);
            ui_draw_mash_prompt(p->slot);
        }
        break;
    case 3:
        p->hit_on[2] = 1;
        if (--p->count_c != 0) {
            pl_step_motion(p);
            pl_apply_velocity(p);
            pl_mash_reduce_counter(p, (unsigned char *)&p->count_b);
            ui_draw_mash_prompt(p->slot);
        } else {
            p->f0c = 4;
            p->vel.y = -0.099999994f;
            p->vel.z = 20.0f;
            p->acc.y = -1.08799994f;
        }
        break;
    case 4:
        p->hit_on[2] = 0;
        if (!(p->vel.y < 0.0f && pl_landed(p))) {
            pl_step_motion(p);
            pl_apply_velocity(p);
            pl_apply_acceleration(p);
            pl_mash_reduce_counter(p, (unsigned char *)&p->count_b);
            ui_draw_mash_prompt(p->slot);
        } else {
            p->f0c = 5;
        }
        break;
    case 5:
        p->hit_on[2] = 0;
        pl_change_state(p, 15, 1);
        break;
    }
}
