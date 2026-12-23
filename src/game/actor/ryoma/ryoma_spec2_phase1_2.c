/* @unit 0c06cf4c-0c06d140 -macsave=1 */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))

void pl_ryoma_special2_phase1(Fighter *p)
{
    Vec3 v;

    pl_step_motion(p);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (++p->count_b >= 26) {
        p->vel.y = 0.0f;
        p->acc.y = 0.0f;
        p->step++;
        p->count_b = 2;
        thunk_math_mat_get_translate(&PLAYER(p->slot)->body[PLAYER(p->slot)->power_form][15], &v);
        fx_spawn_hit_effect(&v, &p->rot, p->slot, 2);
        snd_play_hit_se(1 - p->slot, 5);
        obj_set_owner_hit_record(p, 48);
        snd_play_char_voice(p->opponent, 10);
    }
    if (p->count_b == 10) {
        if (!p->power_form)
            fx_spawn_on_player_part(p->slot, 0, 17, 5, 30, 83, &k_ryoma_action_spark_from, &k_ryoma_action_spark_to);
        else
            fx_spawn_on_player_part(p->slot, 0, 17, 6, 30, 83, &k_ryoma_action_spark_from, &k_ryoma_action_spark_to);
    }
    if (p->count_b == 24)
        snd_play_side_se(p->slot, 9);
    if (p->count_b == 1) {
        thunk_math_mat_get_translate(&PLAYER(p->slot)->body[PLAYER(p->slot)->power_form][12], &v);
        fx_spawn_hit_effect(&v, &p->rot, p->slot, 1);
        snd_play_hit_se(1 - p->slot, 0);
    }
}

void pl_ryoma_special2_phase2(Fighter *p)
{
    p->count_b--;
    if (p->count_b == 0) {
        p->vel.y = 20.0f;
        p->acc.y = -1.0f;
        p->step++;
        p->count_b = 0;
    }
}
