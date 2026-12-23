/* @unit 0c086a04-0c086d98 -extra=a=400 -macsave=1 */

#define OWN_pl_spawn_floor_impact
#define OWN_snd_play_hit_se
#define OWN_fx_spawn_hit_effect
#define OWN_g_players
#define OWN_obj_force_owner_state27
#define OWN_obj_place_linked_ahead
#define OWN_obj_set_owner_hit_record
#define OWN_pl_landed
#define OWN_pl_start_motion
#define OWN_pl_start_motion_owner
#define OWN_pl_step_motion
#define OWN_pl_step_motion_owner
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"

extern Fighter g_players[2];

extern void pl_start_motion(Fighter *p, int bank, int motion);
extern void pl_start_motion_owner(Fighter *p, int bank, int motion);
extern void obj_place_linked_ahead(Fighter *p, int flag, float dist);
extern signed char pl_step_motion(Fighter *p);
extern void pl_step_motion_owner(Fighter *);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern void fx_spawn_hit_effect(Vec3 *pos, Rot3 *rot, int id, int kind);
extern void snd_play_hit_se(char id, int kind);
extern signed char pl_landed(Fighter *p, float y);
extern void obj_set_owner_hit_record(Fighter *p, int id);
extern void pl_spawn_floor_impact(void *);
extern void obj_force_owner_state27(Fighter *p, int id);

void pl_kraken_special_id2_phase0(Fighter *p)
{
    pl_start_motion(p, 4, 2);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    switch (p->opponent->chara) {
    case 4:
    case 5:
    case 8:
    case 9:
        pl_start_motion_owner(p->opponent, 4, 54);
        break;
    default:
        pl_start_motion_owner(p->opponent, 4, 53);
        break;
    }
    p->opponent->motion_dirty_a = p->opponent->motion_dirty_b = 1;
    p->opponent->effect_flag_b = 1;
    p->opponent->effect_flag_c = 1;
    if (!p->opponent->power_form) {
        p->opponent->effect_flag_a = 1;
    }
    obj_place_linked_ahead(p, 0, 70.0f);
    p->opponent->step = 1;
    p->vel.x = p->vel.y = p->vel.z = p->acc.x = p->acc.y = p->acc.z = 0.0f;
    p->timer = 0;
    p->count_a = 0;
    p->step++;
}

void pl_kraken_special_id2_phase1(Fighter *p)
{
    Vec3 pos;

    pl_step_motion(p);
    pl_apply_motion_translation(p);
    pl_step_motion_owner(p->opponent);
    pl_apply_motion_translation(p->opponent);
    if (p->motion_frame == 20) {
        p->vel.y = 0.0f;
        p->acc.y = -1.5f;
        p->step++;
        return;
    }
    if (!p->count_a) {
        p->count_a++;
        thunk_math_mat_get_translate(
            &g_players[p->opponent->slot].body[g_players[p->opponent->slot].power_form][1], &pos);
        fx_spawn_hit_effect(&pos, &p->rot, p->slot, 1);
        snd_play_hit_se(-p->slot + 1, 0);
    }
}

void pl_kraken_special_id2_phase2(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    pl_step_motion_owner(p->opponent);
    pl_apply_motion_translation(p->opponent);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    obj_place_linked_ahead(p, 0, 70.0f);
    p->opponent->pos.y = p->pos.y;
    if (pl_landed(p, 0.0f)) {
        pl_start_motion(p, 4, 6);
        pl_start_motion_owner(p->opponent, 4, 52);
        p->step++;
    }
}

void pl_kraken_special_id2_phase3(Fighter *p)
{
    Vec3 pos;

    pl_step_motion(p);
    pl_apply_motion_translation(p);
    pl_step_motion_owner(p->opponent);
    pl_apply_motion_translation(p->opponent);
    if (p->motion_frame == 4) {
        obj_set_owner_hit_record(p, 50);
        pl_spawn_floor_impact(p);
        fx_spawn_falling_sprite_kind85(&p->pos, p->rot.y);
        fx_spawn_falling_sprite_kind85(&p->opponent->pos, p->opponent->rot.y);
        thunk_math_mat_get_translate(
            &g_players[p->opponent->slot].body[g_players[p->opponent->slot].power_form][1], &pos);
        fx_spawn_hit_effect(&pos, &p->rot, p->slot, 1);
        snd_play_hit_se(-p->slot + 1, 3);
    }
    if (p->motion_frame == 10) {
        obj_force_owner_state27(p, 50);
        p->step++;
    }
}

void pl_kraken_special_id2_phase4(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (p->key_flags) {
        pl_end_action_choose_state(p);
        p->motion_dirty_a = p->motion_dirty_b = 1;
    }
}

void pl_kraken_special_id2(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_kraken_special_id2_phase0(p);
        break;
    case 1:
        pl_kraken_special_id2_phase1(p);
        break;
    case 2:
        pl_kraken_special_id2_phase2(p);
        break;
    case 3:
        pl_kraken_special_id2_phase3(p);
        break;
    case 4:
        pl_kraken_special_id2_phase4(p);
        break;
    }
}
