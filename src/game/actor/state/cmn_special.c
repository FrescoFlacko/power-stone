/* @unit 0c06734c-0c067870 -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"

#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern char g_players[];
extern void pl_start_motion(Fighter *p, int a, int b);
extern void pl_start_motion_owner(Fighter *p, int a, int b);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern void fx_spawn_hit_effect(Vec3 *pos, Rot3 *rot, int id, int kind);
extern void obj_place_linked_ahead(Fighter *p, int a, float dist);
extern signed char pl_step_motion(Fighter *p);
extern void pl_end_action_choose_state(Fighter *p);
extern void pl_apply_motion_translation(Fighter *p);
extern void pl_step_motion_owner(Fighter *p);
extern void obj_set_owner_hit_record(Fighter *p, int id);
extern void obj_force_owner_state27(Fighter *p, int id);

void pl_special_a_start(Fighter *p)
{
    Vec3 pos;

    pl_start_motion(p, 4, 7);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    pl_start_motion_owner(p->opponent, 4, 66);
    p->opponent->motion_dirty_a = p->opponent->motion_dirty_b = 1;
    p->opponent->effect_flag_b = 1;
    p->opponent->effect_flag_c = 1;
    thunk_math_mat_get_translate(&PLAYER(p->slot)->body[PLAYER(p->slot)->power_form][12], &pos);
    fx_spawn_hit_effect(&pos, &p->rot, p->slot, 1);
    obj_place_linked_ahead(p, 1, 150.0f);
    p->opponent->step = 1;
    p->count_a = 10;
    p->f7243 = 0;
    p->step++;
}

void pl_special_a_update(Fighter *p)
{
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
        return;
    }
    pl_apply_motion_translation(p);
    if (p->motion_frame < 76) {
        pl_step_motion_owner(p->opponent);
        pl_apply_motion_translation(p->opponent);
    }
    if (p->motion_frame == 76) {
        obj_set_owner_hit_record(p, 51);
        obj_force_owner_state27(p, 51);
    }
    if (--p->count_a == 0 && !p->opponent->power_form) {
        p->opponent->effect_flag_a = 1;
    }
}

void pl_special_a_dispatch(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_special_a_start(p);
        break;
    case 1:
        pl_special_a_update(p);
        break;
    }
}

void pl_special_b_start(Fighter *p)
{
    Vec3 pos;

    pl_start_motion(p, 4, 7);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    pl_start_motion_owner(p->opponent, 4, 66);
    p->opponent->motion_dirty_a = p->opponent->motion_dirty_b = 1;
    p->opponent->effect_flag_b = 1;
    p->opponent->effect_flag_c = 1;
    thunk_math_mat_get_translate(&PLAYER(p->slot)->body[PLAYER(p->slot)->power_form][12], &pos);
    fx_spawn_hit_effect(&pos, &p->rot, p->slot, 1);
    obj_place_linked_ahead(p, 1, 150.0f);
    p->opponent->step = 1;
    p->count_a = 10;
    p->f7243 = 0;
    p->step++;
}

void pl_special_b_update(Fighter *p)
{
    if (pl_step_motion(p)) {
        p->rot.y = (p->rot.y + 0x8000) & 0xFFFF;
        pl_end_action_choose_state(p);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        return;
    }
    pl_apply_motion_translation(p);
    if (p->motion_frame < 32) {
        pl_step_motion_owner(p->opponent);
        pl_apply_motion_translation(p->opponent);
    }
    if (p->motion_frame == 32) {
        obj_set_owner_hit_record(p, 51);
        obj_force_owner_state27(p, 51);
    }
    if (--p->count_a == 0 && !p->opponent->power_form) {
        p->opponent->effect_flag_a = 1;
    }
}

void pl_special_b_dispatch(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_special_b_start(p);
        break;
    case 1:
        pl_special_b_update(p);
        break;
    }
}

void pl_special_c_start(Fighter *p)
{
    Vec3 pos;

    pl_start_motion(p, 4, 7);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    if (p->opponent->chara == 3 || p->opponent->chara == 4 || p->opponent->chara == 5) {
        pl_start_motion_owner(p->opponent, 4, 66);
        obj_place_linked_ahead(p, 1, 170.0f);
    } else {
        pl_start_motion_owner(p->opponent, 4, 67);
        obj_place_linked_ahead(p, 1, 192.0f);
    }
    p->opponent->motion_dirty_a = p->opponent->motion_dirty_b = 1;
    p->opponent->effect_flag_b = 1;
    p->opponent->effect_flag_c = 1;
    thunk_math_mat_get_translate(&PLAYER(p->slot)->body[PLAYER(p->slot)->power_form][12], &pos);
    fx_spawn_hit_effect(&pos, &p->rot, p->slot, 1);
    p->opponent->step = 1;
    p->count_a = 10;
    p->f7243 = 0;
    p->step++;
}

void pl_special_c_update(Fighter *p)
{
    if (pl_step_motion(p)) {
        p->rot.y = (p->rot.y + 0x8000) & 0xFFFF;
        pl_end_action_choose_state(p);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        return;
    }
    pl_apply_motion_translation(p);
    if (p->motion_frame >= 7 && p->motion_frame <= 40) {
        pl_step_motion_owner(p->opponent);
        pl_apply_motion_translation(p->opponent);
    }
    if (p->motion_frame == 40) {
        obj_set_owner_hit_record(p, 51);
        obj_force_owner_state27(p, 51);
    }
    if (--p->count_a == 0 && !p->opponent->power_form) {
        p->opponent->effect_flag_a = 1;
    }
}

void pl_special_c_dispatch(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_special_c_start(p);
        break;
    case 1:
        pl_special_c_update(p);
        break;
    }
}
