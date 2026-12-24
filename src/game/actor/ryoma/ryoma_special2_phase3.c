/* @unit 0c06d140-0c06d3d4 -macsave=1 */
/* Ryoma: throw 2, the final slash. */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))

/* Falls toward a point 80 units from the opponent and lands with the last slash: damage, sounds and the impact
   motion of the opponent. */
void pl_ryoma_special2_phase3(Fighter *fighter)
{
    Vec3 away;

    float len;

    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    away.x = fighter->pos.x - fighter->opponent->pos.x;
    away.z = fighter->pos.z - fighter->opponent->pos.z;
    away.y = 0.0f;
    len = math_signed_sqrt(away.x * away.x + away.z * away.z);
    if (len == 0.0f)
        len = 9.99999997e-07f;
    away.x = fighter->opponent->pos.x + away.x / len * 80.0f;
    away.z = fighter->opponent->pos.z + away.z / len * 80.0f;
    fighter->pos.x += (away.x - fighter->pos.x) / 8.0f;
    fighter->pos.z += (away.z - fighter->pos.z) / 8.0f;
    if (++fighter->count_b == 34) {
        if (!fighter->power_form)
            fx_spawn_on_player_part(fighter->slot, 1, 5, 1, 100, 66, &k_ryoma_part5_trail_from,
                                    &k_ryoma_part5_trail_to);
        else
            fx_spawn_on_player_part(fighter->slot, 1, 5, 1, 100, 66,
                                    &k_ryoma_power_part5_trail_from, &k_ryoma_power_part5_trail_to);
    }
    if (pl_landed(fighter, 0.0f) ||
        (fighter->vel.y < 0.0f && fighter->pos.y < fighter->opponent->pos.y)) {
        pl_start_motion(fighter, MOT_BANK_POWER, 4);
        if (!fighter->power_form)
            fx_spawn_on_player_part(fighter->slot, 1, 5, 1, 20, 66, &k_ryoma_part5_trail_from,
                                    &k_ryoma_part5_trail_to);
        else
            fx_spawn_on_player_part(fighter->slot, 1, 5, 1, 20, 66, &k_ryoma_power_part5_trail_from,
                                    &k_ryoma_power_part5_trail_to);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        snd_play_hit_se(1 - fighter->slot, 10);
        snd_play_side_se(fighter->slot, 10);
        obj_set_owner_hit_record(fighter, 49);
        obj_force_owner_state27(fighter, 49);
        thunk_math_mat_get_translate(
            &PLAYER(fighter->opponent->slot)->body[PLAYER(fighter->opponent->slot)->power_form][0],
            &away);
        fx_spawn_hit_effect(&away, &fighter->rot, fighter->opponent->slot, 5);
        pl_start_motion(fighter->opponent, MOT_BANK_COMMON, MOT_BOUNCE_FRONT);
        fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
        fighter->vel.y = fighter->vel.x = fighter->vel.z = 0.0f;
        fighter->acc.x = fighter->acc.z = 0.0f;
        fighter->acc.y = -1.0f;
        fighter->step++;
    }
}
