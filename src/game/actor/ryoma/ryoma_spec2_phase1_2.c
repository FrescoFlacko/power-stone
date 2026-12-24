/* @unit 0c06cf4c-0c06d140 -macsave=1 */
/* Ryoma: throw 2, the way up. */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))

/* Rises for 26 frames, then kicks the opponent down to the ground (hit record 48). */
void pl_ryoma_special2_phase1(Fighter *fighter)
{
    Vec3 pos;

    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (++fighter->count_b >= 26) {
        fighter->vel.y = 0.0f;
        fighter->acc.y = 0.0f;
        fighter->step++;
        fighter->count_b = 2;
        thunk_math_mat_get_translate(
            &PLAYER(fighter->slot)->body[PLAYER(fighter->slot)->power_form][15], &pos);
        fx_spawn_hit_effect(&pos, &fighter->rot, fighter->slot, 2);
        snd_play_hit_se(1 - fighter->slot, 5);
        obj_set_owner_hit_record(fighter, 48);
        snd_play_char_voice(fighter->opponent, 10);
    }
    if (fighter->count_b == 10) {
        if (!fighter->power_form)
            fx_spawn_on_player_part(fighter->slot, 0, 17, 5, 30, 83, &k_ryoma_action_spark_from,
                                    &k_ryoma_action_spark_to);
        else
            fx_spawn_on_player_part(fighter->slot, 0, 17, 6, 30, 83, &k_ryoma_action_spark_from,
                                    &k_ryoma_action_spark_to);
    }
    if (fighter->count_b == 24)
        snd_play_side_se(fighter->slot, 9);
    if (fighter->count_b == 1) {
        thunk_math_mat_get_translate(
            &PLAYER(fighter->slot)->body[PLAYER(fighter->slot)->power_form][12], &pos);
        fx_spawn_hit_effect(&pos, &fighter->rot, fighter->slot, 1);
        snd_play_hit_se(1 - fighter->slot, 0);
    }
}

/* Two frames later he jumps up again. */
void pl_ryoma_special2_phase2(Fighter *fighter)
{
    fighter->count_b--;
    if (fighter->count_b == 0) {
        fighter->vel.y = 20.0f;
        fighter->acc.y = -1.0f;
        fighter->step++;
        fighter->count_b = 0;
    }
}
