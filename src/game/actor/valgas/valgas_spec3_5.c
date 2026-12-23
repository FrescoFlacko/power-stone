/* @unit 0c089de8-0c08a06c -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern void obj_place_linked_ahead(Fighter *p, int a, float d);
extern void pl_start_motion(Fighter *p, int a, int b);
extern void pl_start_motion_owner(Fighter *p, int a, int b);
extern signed char pl_step_motion(Fighter *p);
extern void pl_step_motion_owner(Fighter *p);
extern void pl_apply_motion_translation(Fighter *p);
extern void pl_apply_velocity(Fighter *p);
extern void pl_apply_acceleration(Fighter *p);
extern signed char pl_landed(Fighter *p, float h);
extern void pl_end_action_choose_state(Fighter *p);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern void fx_spawn_hit_effect(Vec3 *pos, Rot3 *rot, int id, int k);
extern void fx_spawn_double_ring(int id, Vec3 *pos);
extern void snd_play_hit_se(char side, int k);
extern void snd_play_floor_impact_se(char side, int k);
extern void obj_set_owner_hit_record(Fighter *p, int n);
extern void obj_force_owner_state27(Fighter *p, int n);

void pl_valgas_special_id3(Fighter *p)
{
    Vec3 v;

    obj_place_linked_ahead(p, 0, 0.0f);
    pl_start_motion(p, 4, 2);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    pl_start_motion_owner(p->opponent, 4, 55);
    p->opponent->motion_dirty_a = p->opponent->motion_dirty_b = 1;
    p->opponent->step2 = 2;
    p->timer = 20;
    p->step++;
    p->opponent->f0c = 0;
    thunk_math_mat_get_translate(&PLAYER(p->slot)->body[PLAYER(p->slot)->power_form][12], &v);
    fx_spawn_hit_effect(&v, &p->rot, p->slot, 1);
    snd_play_hit_se(-p->slot + 1, 0);
}

void pl_valgas_special_id5(Fighter *p);

void pl_valgas_special_id4(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (p->timer) {
        p->timer--;
    } else {
        p->vel.x = p->vel.z = 0.0f;
        p->acc.x = p->acc.z = 0.0f;
        p->vel.y = 22.0f;
        p->acc.y = -1.19999993f;
        p->step++;
        pl_valgas_special_id5(p);
    }
}

void pl_valgas_special_id5(Fighter *p)
{
    Vec3 v;

    if (p->motion_frame < 60) {
        pl_step_motion(p);
        pl_apply_motion_translation(p);
    }
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    p->opponent->pos.y = p->pos.y;
    if (pl_landed(p, 0.0f)) {
        p->step++;
        pl_step_motion(p);
        pl_step_motion_owner(p->opponent);
        obj_set_owner_hit_record(p, 50);
        obj_force_owner_state27(p, 50);
        v = p->opponent->pos;
        v.y += 16.0f;
        fx_spawn_double_ring(p->opponent->slot, &v);
        snd_play_floor_impact_se(-p->slot + 1, p->surface_type);
    }
}

void pl_valgas_special_id2_phase3(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (p->key_flags) {
        p->step++;
        pl_start_motion(p, 0, 9);
        p->motion_dirty_a = p->motion_dirty_b = 1;
    }
}

void pl_valgas_special_id2_phase4(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (p->key_flags)
        pl_end_action_choose_state(p);
}
