/* @unit 0c098c48-0c098fbe -extra=a=400 */
/* Hit reaction 12: caught by a stage object of kind 14. */
#include "game/globals.h"
#include "../include/ps1_constants.h"

extern void pl_start_motion(Fighter *p, int a, int b);
extern signed char pl_step_motion(Fighter *);
extern void pl_apply_velocity(Fighter *p);
extern void pl_apply_acceleration(Fighter *p);
extern char pl_landed(Fighter *p);
extern void pl_mash_reduce_counter(Fighter *, unsigned char *);
extern void pl_change_state(Fighter *p, int a, int b);
extern void cam_request_mode_25(char, char);
extern void ui_draw_mash_prompt(int slot);

/* Finds a touched object of kind 14 */
GameObject *pl_find_contact_obj_kind14(Fighter *fighter)
{
    char i;

    for (i = 0; i < fighter->ncontacts; i++) {
        if (((GameObject **)fighter->contacts)[i] == 0)
            continue;
        if ((((GameObject **)fighter->contacts)[i])->kind == 14)
            return ((GameObject **)fighter->contacts)[i];
    }
    return 0;
}

/* Always returns 0. */
int pl_setup_return_zero(void)
{
    return 0;
}

/* Starts hit reaction 12 when a launched fighter touches an object of kind 14 */
int pl_hitreact_check_obj_kind14(Fighter *fighter)
{
    GameObject *obj;

    if ((obj = pl_find_contact_obj_kind14(fighter)) != 0) {
        obj->f2db = 1;
        if (obj->variant == 38) {
            fighter->hit_reaction_id = HITREACT_OBJECT_HOLD;
            fighter->step2 = 4;
            fighter->step3 = 0;
        }
        if (obj->variant == 1) {
            fighter->hit_reaction_id = HITREACT_OBJECT_HOLD;
            fighter->step2 = 1;
            fighter->step3 = 0;
        }
        if (obj->variant == 2) {
            fighter->hit_reaction_id = HITREACT_OBJECT_HOLD;
            fighter->step2 = 2;
            fighter->step3 = 0;
        }
        if (obj->variant == 3) {
            fighter->hit_reaction_id = HITREACT_OBJECT_HOLD;
            fighter->step2 = 3;
            fighter->step3 = 0;
        }
        if (obj->variant) {
            fighter->hit_reaction_id = HITREACT_OBJECT_HOLD;
            fighter->step2 = 4;
            fighter->step3 = 0;
        }
        return 1;
    }
    return 0;
}

/* Hit reaction 12, subs 0 and 1: falls and is held until mashed free */
void pl_hitreact_12_sub01_update(Fighter *fighter)
{
    switch (fighter->step3) {
    case 0:
        fighter->step3 = 1;
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_KNOCKBACK);
        fighter->vel.x = 0.0f;
        fighter->vel.y = 0.0f;
        fighter->vel.z = 0.0f;
        fighter->acc.y = -1.08799994f;
        fighter->count_b = 40;
        break;
    case 1:
        if (!(fighter->vel.y < 0.0f && pl_landed(fighter))) {
            pl_step_motion(fighter);
            pl_apply_velocity(fighter);
            pl_apply_acceleration(fighter);
            pl_mash_reduce_counter(fighter, (unsigned char *)&fighter->count_b);
            ui_draw_mash_prompt(fighter->slot);
        } else {
            fighter->step3 = 2;
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_DOWN_FRONT);
            fighter->count_c = 240;
        }
        break;
    case 2:
        if (fighter->count_c)
            fighter->count_c--;
        if (fighter->count_b && fighter->count_c) {
            pl_step_motion(fighter);
            pl_mash_reduce_counter(fighter, (unsigned char *)&fighter->count_b);
            ui_draw_mash_prompt(fighter->slot);
        } else {
            fighter->step3 = 3;
        }
        break;
    case 3:
        pl_change_state(fighter, PL_STATE_DOWN, 1);
        break;
    }
}

/* Hit reaction 12, sub 2: carried away and back along Z, then falls */
void pl_hitreact_12_sub2_update(Fighter *fighter)
{
    switch (fighter->step3) {
    case 0:
        fighter->step3 = 1;
        cam_request_mode_25(fighter->slot, 3);
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_KNOCKBACK);
        fighter->vel.x = 0.0f;
        fighter->vel.y = 0.0f;
        fighter->vel.z = -20.0f;
        fighter->count_b = 20;
        fighter->count_c = 20;
        break;
    case 1:
        fighter->hit_on[2] = 1;
        if (--fighter->count_c == 0) {
            fighter->step3 = 2;
            fighter->count_c = 20;
        } else {
            pl_step_motion(fighter);
            pl_apply_velocity(fighter);
            pl_mash_reduce_counter(fighter, (unsigned char *)&fighter->count_b);
            ui_draw_mash_prompt(fighter->slot);
        }
        break;
    case 2:
        fighter->hit_on[2] = 1;
        if (--fighter->count_c == 0) {
            fighter->step3 = 3;
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_DOWN_FRONT);
            fighter->vel.z = 20.0f;
            fighter->count_c = 20;
        } else {
            pl_mash_reduce_counter(fighter, (unsigned char *)&fighter->count_b);
            ui_draw_mash_prompt(fighter->slot);
        }
        break;
    case 3:
        fighter->hit_on[2] = 1;
        if (--fighter->count_c != 0) {
            pl_step_motion(fighter);
            pl_apply_velocity(fighter);
            pl_mash_reduce_counter(fighter, (unsigned char *)&fighter->count_b);
            ui_draw_mash_prompt(fighter->slot);
        } else {
            fighter->step3 = 4;
            fighter->vel.y = -0.099999994f;
            fighter->vel.z = 20.0f;
            fighter->acc.y = -1.08799994f;
        }
        break;
    case 4:
        fighter->hit_on[2] = 0;
        if (!(fighter->vel.y < 0.0f && pl_landed(fighter))) {
            pl_step_motion(fighter);
            pl_apply_velocity(fighter);
            pl_apply_acceleration(fighter);
            pl_mash_reduce_counter(fighter, (unsigned char *)&fighter->count_b);
            ui_draw_mash_prompt(fighter->slot);
        } else {
            fighter->step3 = 5;
        }
        break;
    case 5:
        fighter->hit_on[2] = 0;
        pl_change_state(fighter, PL_STATE_DOWN, 1);
        break;
    }
}
