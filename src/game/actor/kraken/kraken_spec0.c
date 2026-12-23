/* @unit 0c08669c-0c086a04 -macsave=1 -extra=a=400 */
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
#define OWN_snd_play_char_voice
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"

extern void pl_start_motion(Fighter *, int, int);
extern signed char pl_step_motion(Fighter *);
extern void pl_start_motion_owner(Fighter *, int, int);
extern void obj_place_linked_ahead(Fighter *, int, float);
extern char pl_detect_special_input(void *, void *);

extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern void pl_step_motion_owner(Fighter *);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern void fx_spawn_hit_effect(Vec3 *, Rot3 *, int, int);
extern void snd_play_hit_se(char, int);
extern void obj_set_owner_hit_record(Fighter *, int);
extern void obj_force_owner_state27(Fighter *, int);
extern void snd_play_char_voice(Fighter *, int);

typedef void (*PlFunc)(Fighter *);

int pl_kraken_get_state28_action(Fighter *p)
{
    if (pl_detect_special_input(p, k_kraken_get_state28_action_commands[1])) {
        return 1;
    }
    if (pl_detect_special_input(p, k_kraken_get_state28_action_commands[0])) {
        return 0;
    }
    if (pl_detect_special_input(p, k_kraken_get_state28_action_commands[2])) {
        return 2;
    }
    return 99;
}

void pl_kraken_special_move_dispatch(Fighter *p)
{
    k_kraken_special_move_dispatch_handlers[p->special_index](p);
}

void pl_kraken_special_id0_phase0(Fighter *p)
{
    pl_start_motion(p, 4, 0);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    pl_start_motion_owner(p->opponent, 4, 48);
    p->opponent->motion_dirty_a = p->opponent->motion_dirty_b = 1;
    p->opponent->effect_flag_b = 1;
    p->opponent->effect_flag_c = 1;
    if (!p->opponent->power_form) {
        p->opponent->effect_flag_a = 1;
    }
    obj_place_linked_ahead(p, 0, 180.0f);
    p->opponent->step = 1;
    p->timer = 0;
    p->step++;
}

void pl_kraken_special_id0_phase1(Fighter *p)
{
    Vec3 pos;

    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (!p->timer) {
        pl_step_motion_owner(p->opponent);
        pl_apply_motion_translation(p->opponent);
    }
    if (p->opponent->key_flags && !p->timer) {
        p->timer = 1;
        obj_set_owner_hit_record(p, 48);
        obj_force_owner_state27(p, 48);
    }
    switch (p->motion_frame) {
    case 1:
        thunk_math_mat_get_translate(&PLAYER(p->slot)->body[PLAYER(p->slot)->power_form][8], &pos);
        fx_spawn_hit_effect(&pos, &p->rot, p->slot, 1);
        snd_play_hit_se(-p->slot + 1, 0);
        break;
    case 24:
    case 52:
        snd_play_char_voice(p->opponent, 10);
    case 35:
    case 42:
    case 72:
    case 82:
        obj_set_owner_hit_record(p, 55);
        thunk_math_mat_get_translate(
            &PLAYER(p->opponent->slot)->body[PLAYER(p->opponent->slot)->power_form][4], &pos);
        fx_spawn_hit_effect(&pos, &p->rot, p->slot, 1);
        snd_play_hit_se(-p->slot + 1, 0);
        break;
    case 62:
        snd_play_char_voice(p->opponent, 11);
        obj_set_owner_hit_record(p, 55);
        thunk_math_mat_get_translate(
            &PLAYER(p->opponent->slot)->body[PLAYER(p->opponent->slot)->power_form][4], &pos);
        fx_spawn_hit_effect(&pos, &p->rot, p->slot, 1);
        snd_play_hit_se(-p->slot + 1, 0);
        break;
    case 93:
        snd_play_char_voice(p->opponent, 10);
        obj_set_owner_hit_record(p, 55);
        thunk_math_mat_get_translate(
            &PLAYER(p->opponent->slot)->body[PLAYER(p->opponent->slot)->power_form][4], &pos);
        fx_spawn_hit_effect(&pos, &p->rot, p->slot, 1);
        snd_play_hit_se(-p->slot + 1, 0);
        break;
    case 113:
        thunk_math_mat_get_translate(&PLAYER(p->slot)->body[PLAYER(p->slot)->power_form][15], &pos);
        fx_spawn_hit_effect(&pos, &p->rot, p->slot, 1);
        snd_play_hit_se(-p->slot + 1, 3);
        break;
    }
    if (p->key_flags) {
        pl_end_action_choose_state(p);
        p->motion_dirty_a = p->motion_dirty_b = 1;
    }
}

void pl_kraken_special_id0(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_kraken_special_id0_phase0(p);
        break;
    case 1:
        pl_kraken_special_id0_phase1(p);
        break;
    }
}
