/* @unit 0c06d140-0c06d3d4 -macsave=1 */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))

void pl_ryoma_special2_phase3(Fighter *p)
{
    Vec3 v;

    float len;

    pl_step_motion(p);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    v.x = p->pos.x - p->opponent->pos.x;
    v.z = p->pos.z - p->opponent->pos.z;
    v.y = 0.0f;
    len = math_signed_sqrt(v.x * v.x + v.z * v.z);
    if (len == 0.0f)
        len = 9.99999997e-07f;
    v.x = p->opponent->pos.x + v.x / len * 80.0f;
    v.z = p->opponent->pos.z + v.z / len * 80.0f;
    p->pos.x += (v.x - p->pos.x) / 8.0f;
    p->pos.z += (v.z - p->pos.z) / 8.0f;
    if (++p->count_b == 34) {
        if (!p->power_form)
            fx_spawn_on_player_part(p->slot, 1, 5, 1, 100, 66, &k_ryoma_part5_trail_from, &k_ryoma_part5_trail_to);
        else
            fx_spawn_on_player_part(p->slot, 1, 5, 1, 100, 66, &k_ryoma_power_part5_trail_from, &k_ryoma_power_part5_trail_to);
    }
    if (pl_landed(p, 0.0f) || (p->vel.y < 0.0f && p->pos.y < p->opponent->pos.y)) {
        pl_start_motion(p, 4, 4);
        if (!p->power_form)
            fx_spawn_on_player_part(p->slot, 1, 5, 1, 20, 66, &k_ryoma_part5_trail_from, &k_ryoma_part5_trail_to);
        else
            fx_spawn_on_player_part(p->slot, 1, 5, 1, 20, 66, &k_ryoma_power_part5_trail_from, &k_ryoma_power_part5_trail_to);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        snd_play_hit_se(1 - p->slot, 10);
        snd_play_side_se(p->slot, 10);
        obj_set_owner_hit_record(p, 49);
        obj_force_owner_state27(p, 49);
        thunk_math_mat_get_translate(
            &PLAYER(p->opponent->slot)->body[PLAYER(p->opponent->slot)->power_form][0], &v);
        fx_spawn_hit_effect(&v, &p->rot, p->opponent->slot, 5);
        pl_start_motion(p->opponent, 2, 131);
        p->opponent->motion_dirty_a = p->opponent->motion_dirty_b = 1;
        p->vel.y = p->vel.x = p->vel.z = 0.0f;
        p->acc.x = p->acc.z = 0.0f;
        p->acc.y = -1.0f;
        p->step++;
    }
}
