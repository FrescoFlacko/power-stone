/* @unit 0c0766f0-0c076978 -macsave=1 */

#define OWN_snd_play_hit_se
#define OWN_fx_spawn_hit_effect
#define OWN_g_players
#define OWN_obj_force_owner_state27
#define OWN_obj_place_linked_ahead
#define OWN_obj_set_owner_hit_record
#define OWN_pl_detect_special_input
#define OWN_pl_start_motion
#define OWN_pl_start_motion_owner
#define OWN_pl_step_motion
#define OWN_pl_step_motion_owner
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"

extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern void pl_step_motion_owner(Fighter *);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern void fx_spawn_hit_effect(Vec3 *, Rot3 *, int, int);
extern void snd_play_hit_se(char, int);
extern void obj_set_owner_hit_record(Fighter *, int);
extern void obj_force_owner_state27(Fighter *, int);

extern signed char pl_step_motion(Fighter *);
extern void pl_start_motion(Fighter *, int, int);
extern void pl_start_motion_owner(Fighter *, int, int);
extern void obj_place_linked_ahead(Fighter *, int, float);
extern char pl_detect_special_input(void *, void *);

typedef void (*PlFunc)(Fighter *);

void pl_jack_state31_phase0(Fighter *p)
{
    pl_start_motion(p, 3, 7);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->step2++;
}

void pl_jack_state31_phase1(Fighter *p)
{
    if (pl_step_motion(p)) {
        p->step++;
    }
}

void pl_jack_state31_update(Fighter *p)
{
    switch (p->step2) {
    case 0:
        pl_jack_state31_phase0(p);
        break;
    case 1:
        pl_jack_state31_phase1(p);
        break;
    }
}

int pl_jack_check_special_input(Fighter *p)
{
    if (pl_detect_special_input(p, k_jack_check_special_input_commands[1])) {
        return 1;
    }
    if (pl_detect_special_input(p, k_jack_check_special_input_commands[0])) {
        return 0;
    }
    if (pl_detect_special_input(p, k_jack_check_special_input_commands[2])) {
        return 2;
    }
    return 99;
}

void pl_jack_special_move_dispatch(Fighter *p)
{
    g_pl_jack_special_tbl[p->special_index](p);
}

void pl_jack_special0_start(Fighter *p)
{
    pl_start_motion(p, 4, 0);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    pl_start_motion_owner(p->opponent, 4, 52);
    p->opponent->motion_dirty_a = p->opponent->motion_dirty_b = 1;
    p->opponent->effect_flag_b = 1;
    p->opponent->effect_flag_c = 1;
    p->f720b = 10;
    obj_place_linked_ahead(p, 0, 150.0f);
    p->timer = p->opponent->step2 = 0;
    p->count_a = 14;
    p->step++;
}

void pl_jack_special0_update(Fighter *p)
{
    Vec3 pos;

    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (!p->timer) {
        pl_step_motion_owner(p->opponent);
        pl_apply_motion_translation(p->opponent);
    }
    if (--p->count_a == 0) {
        if (!p->opponent->power_form) {
            p->opponent->effect_flag_a = 1;
        }
    }
    if (p->opponent->key_flags && !p->timer) {
        thunk_math_mat_get_translate(
            PLAYER(p->opponent->slot)->body[PLAYER(p->opponent->slot)->power_form], &pos);
        fx_spawn_hit_effect(&pos, &p->rot, p->slot, 1);
        snd_play_hit_se(-p->slot + 1, 0);
        p->timer = 1;
        obj_set_owner_hit_record(p, 48);
        obj_force_owner_state27(p, 48);
    }
    if (p->key_flags) {
        pl_end_action_choose_state(p);
        p->motion_dirty_a = p->motion_dirty_b = 1;
    }
}

void pl_jack_special0_dispatch(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_jack_special0_start(p);
        break;
    case 1:
        pl_jack_special0_update(p);
        break;
    }
}
