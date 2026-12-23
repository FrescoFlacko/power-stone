/* @unit 0c08a7d4-0c08b7d6 -extra=a=400 -macsave=1 */
#define OWN_pl_start_motion
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    char p0[0x6C];
    Vec3 v;
    char p78[0x108 - 0x78];
} Bone;
typedef struct Pl Pl;
struct Pl {
    char p0[3];
    signed char id;
    char p4[0xA - 4];
    signed char fa;
    char pb[0x1C - 0xB];
    Pl *link;
    Vec3 pos;
    char p2c[4];
    int ang;
    char p34[0xEC - 0x34];
    short fec;
    short fee;
    short ff0;
    short ff2;
    char pf4[0x300 - 0xF4];
    Joint mats[2][20];
    Bone bones[2][20];
    Joint m47c0;
    char p4870[0x719E - 0x4870];
    unsigned short f719e;
    char p71a0[0x71A8 - 0x71A0];
    signed char f71a8;
    signed char f71a9;
    signed char f71aa;
    char p71ab[0x71F1 - 0x71AB];
    signed char f71f1;
    char p71f2[0x7223 - 0x71F2];
    signed char f7223;
    char p7224[0x7244 - 0x7224];
    int f7244;
};
int pl_boss_calc_opponent_side(Pl *pl);
extern void pl_start_motion(Pl *p, int kind, unsigned char id);
extern void fx_spawn_boss_shot(Pl *p, int n);
extern void pl_boss_attack9(Pl *p);
extern void pl_boss_attack10(Pl *p);
void pl_boss_lunge_phase0(Pl *p);
void pl_boss_lunge_phase1(Pl *p);
void pl_boss_lunge_phase2(Pl *p);
void pl_boss_lunge(Pl *p);
void pl_boss_shot_barrage_phase0(Pl *p);
void pl_boss_shot_barrage_phase1(Pl *p);
void pl_boss_shot_barrage_phase2(Pl *p);
void pl_boss_shot_barrage_phase3(Pl *p);
void pl_boss_shot_barrage_phase4(Pl *p);
void pl_boss_shot_barrage(Pl *p);
void pl_boss_ground_slam_phase0(Pl *p);
void pl_boss_ground_slam_phase1(Pl *p);
void pl_boss_ground_slam_phase2(Pl *p);
void pl_boss_ground_slam_phase3(Pl *p);
void pl_boss_ground_slam(Pl *p);
void pl_boss_swing_a_phase0(Pl *p);
void pl_boss_swing_a_phase1(Pl *p);
void pl_boss_swing_a_phase2(Pl *p);
void pl_boss_swing_a_phase3(Pl *p);
void pl_boss_swing_a(Pl *p);
void pl_boss_swing_b_phase0(Pl *p);
void pl_boss_swing_b_phase1(Pl *p);
void pl_boss_swing_b_phase2(Pl *p);
void pl_boss_swing_b_phase3(Pl *p);
void pl_boss_swing_b(Pl *p);
void pl_boss_target_beam_phase0(Pl *p);
void pl_boss_target_beam_phase1(Pl *p);
void pl_boss_target_beam_phase2(Pl *p);
void pl_boss_target_beam_phase3(Pl *p);
void pl_boss_target_beam_phase4(Pl *p);
void pl_boss_target_beam_phase5(Pl *p);
void pl_boss_target_beam(Pl *p);
void pl_boss_six_shots_phase0(Pl *p);
void pl_boss_six_shots_phase1(Pl *p);
void pl_boss_six_shots_phase2(Pl *p);
void pl_boss_six_shots(Pl *p);
void pl_boss_slant_beam_phase0(Pl *p);
void pl_boss_slant_beam_phase1(Pl *p);
void pl_boss_slant_beam_phase2(Pl *p);
void pl_boss_slant_beam(Pl *p);

void pl_boss_spawn_footstep_fx(Pl *pl, signed char flag)
{
    Vec3 v;
    int idx;

    idx = 8;
    if (flag)
        idx = 12;
    snd_play_floor_impact_se(pl->id, 2);
    v.x = 0.0f;
    v.y = 50.0f;
    v.z = 0.0f;
    math_mat_transform_point(&v, &pl->mats[pl->f71f1][idx]);
    v.y = 0.0f;
    fx_spawn_ground_burst(&v, 2);
}

int pl_boss_get_grab_side(Pl *pl)
{
    return pl_boss_calc_opponent_side(pl);
}

int pl_boss_calc_opponent_side(Pl *pl)
{
    Vec3 d;
    int ang;

    math_vec3_sub(&d, &pl->link->pos, &pl->pos);
    if (d.z == 0.0f)
        d.z = 0.0001f;
    ang = math_atan_angle16(d.x / d.z);
    if (d.z < 0.0f)
        ang += 0x8000;
    ang = (unsigned short)(ang - pl->ang);
    if (ang >= 0x8000)
        return 0;
    return 1;
}

int pl_rel_angle_to_linked(Pl *pl)
{
    Vec3 d;
    int ang;

    math_vec3_sub(&d, &pl->link->pos, &pl->pos);
    if (d.z == 0.0f)
        d.z = 0.0001f;
    ang = math_atan_angle16(d.x / d.z);
    if (d.z < 0.0f)
        ang += 0x8000;
    ang = (unsigned short)(ang - pl->ang);
    return ang;
}

int pl_boss_is_opponent_close_ahead(Pl *pl)
{
    Vec3 d;
    int ang;

    math_vec3_sub(&d, &pl->link->pos, &pl->pos);
    d.y = 0.0f;
    if (math_vec3_length(&d) < 500.0f) {
        if (d.z == 0.0f)
            d.z = 0.00001f;
        ang = math_atan_angle16(d.x / d.z);
        if (d.z < 0.0f)
            ang += 0x8000;
        ang = (unsigned short)(ang - pl->ang);
        ang += 0x2000;
        ang = (unsigned short)ang;
        if (ang <= 0x4000)
            return 1;
    }
    return 0;
}

void pl_boss_attack_dispatch(Pl *p)
{
    switch (p->f7223) {
    case 1:
        pl_boss_lunge(p);
        break;
    case 2:
        pl_boss_shot_barrage(p);
        break;
    case 3:
        pl_boss_ground_slam(p);
        break;
    case 4:
        pl_boss_swing_a(p);
        break;
    case 5:
        pl_boss_swing_b(p);
        break;
    case 7:
        pl_boss_six_shots(p);
        break;
    case 8:
        pl_boss_slant_beam(p);
        break;
    case 9:
        pl_boss_attack9(p);
        break;
    case 10:
        pl_boss_attack10(p);
        break;
    case 6:
    case 11:
        pl_boss_target_beam(p);
        break;
    }
}

void pl_boss_lunge_phase0(Pl *p)
{
    signed char m;

    m = 0;
    if (p->pos.y + 50.0f <= p->link->pos.y) {
        m = 14;
    }
    if (pl_boss_calc_opponent_side(p)) {
        m++;
    }
    p->fa++;
    pl_start_motion(p, 1, m);
    p->f71a8 = p->f71a9 = 1;
}

void pl_boss_lunge_phase1(Pl *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->f71aa) {
        p->fa++;
    }
}

void pl_boss_lunge_phase2(Pl *p)
{
    p->f7223 = 0;
    pl_end_action_reset((Fighter *)p);
}

void pl_boss_lunge(Pl *p)
{
    switch (p->fa) {
    case 0:
        pl_boss_lunge_phase0(p);
        break;
    case 1:
        pl_boss_lunge_phase1(p);
        break;
    case 2:
        pl_boss_lunge_phase2(p);
        break;
    }
}

void pl_boss_shot_barrage_phase0(Pl *p)
{
    p->fa++;
    p->fec = 30;
    p->ff0 = 54;
    p->ff2 = 88;
    pl_start_motion(p, 1, 97);
    p->f71a8 = p->f71a9 = 1;
}

void pl_boss_shot_barrage_phase1(Pl *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->f719e == 10) {
        snd_play_char_voice((Fighter *)p, 9);
    }
    if (--p->fec == 0) {
        p->fa++;
        p->fec = ((unsigned int)(math_rand_float() * 255.0f) % 3 + 1) * 30;
        p->fee = 1;
        pl_start_motion(p, 1, 98);
        p->f71a8 = p->f71a9 = 1;
    }
    if (p->ff0) {
        if (--p->ff0 == 0) {
            snd_play_char_voice((Fighter *)p, 51);
        }
    }
    if (p->ff2) {
        if (--p->ff2 == 0) {
            snd_play_char_voice((Fighter *)p, 52);
        }
    }
}

void pl_boss_shot_barrage_phase2(Pl *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (--p->fee == 0) {
        p->fee = 30;
        fx_spawn_boss_shot(p, (unsigned int)(math_rand_float() * 255.0f) % 6);
    }
    if (--p->fec == 0) {
        p->fa++;
        pl_start_motion(p, 1, 104);
        p->f71a8 = p->f71a9 = 1;
    }
    if (p->ff0) {
        if (--p->ff0 == 0) {
            snd_play_char_voice((Fighter *)p, 51);
        }
    }
    if (p->ff2) {
        if (--p->ff2 == 0) {
            snd_play_char_voice((Fighter *)p, 52);
        }
    }
}

void pl_boss_shot_barrage_phase3(Pl *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->f71aa) {
        p->fa++;
    }
    if (p->ff0) {
        if (--p->ff0 == 0) {
            snd_play_char_voice((Fighter *)p, 51);
        }
    }
    if (p->ff2) {
        if (--p->ff2 == 0) {
            snd_play_char_voice((Fighter *)p, 52);
        }
    }
}

void pl_boss_shot_barrage_phase4(Pl *p)
{
    p->f7223 = 0;
    pl_end_action_reset((Fighter *)p);
}

void pl_boss_shot_barrage(Pl *p)
{
    switch (p->fa) {
    case 0:
        pl_boss_shot_barrage_phase0(p);
        break;
    case 1:
        pl_boss_shot_barrage_phase1(p);
        break;
    case 2:
        pl_boss_shot_barrage_phase2(p);
        break;
    case 3:
        pl_boss_shot_barrage_phase3(p);
        break;
    case 4:
        pl_boss_shot_barrage_phase4(p);
        break;
    }
}

void pl_boss_ground_slam_phase0(Pl *p)
{
    signed char m;

    m = 6;
    p->fa++;
    p->fec = 0;
    if (pl_boss_calc_opponent_side(p)) {
        p->fec = 1;
        m = 10;
    }
    pl_start_motion(p, 1, m);
    p->f71a8 = p->f71a9 = 1;
}

void pl_boss_ground_slam_phase1(Pl *p)
{
    signed char m;
    int a;

    pl_step_motion((Fighter *)p);
    if (p->f71aa) {
        p->fa++;
        a = pl_rel_angle_to_linked(p);
        m = 9;
        if (p->fec) {
            m = 13;
        }
        if ((unsigned short)(a + 2275) > 4096) {
            a += 4096;
            a = (unsigned short)a;
            m--;
            if (a < 8192) {
                m--;
            }
        }
        pl_start_motion(p, 1, m);
        p->f71a8 = p->f71a9 = 1;
    }
}

void pl_boss_ground_slam_phase2(Pl *p)
{
    Vec3 v;
    int idx;

    pl_step_motion((Fighter *)p);
    if (p->f719e == 7) {
        snd_play_floor_impact_se(p->id, 2);
        v.x = 0.0f;
        v.y = 50.0f;
        v.z = 0.0f;
        idx = 8;
        if (p->fec) {
            idx = 12;
        }
        math_mat_transform_point(&v, &p->mats[p->f71f1][idx]);
        v.y = 0.0f;
        fx_spawn_ground_burst(&v, 2);
    }
    if (p->f71aa) {
        p->fa++;
    }
}

void pl_boss_ground_slam_phase3(Pl *p)
{
    p->f7223 = 0;
    pl_end_action_reset((Fighter *)p);
}

void pl_boss_ground_slam(Pl *p)
{
    switch (p->fa) {
    case 0:
        pl_boss_ground_slam_phase0(p);
        break;
    case 1:
        pl_boss_ground_slam_phase1(p);
        break;
    case 2:
        pl_boss_ground_slam_phase2(p);
        break;
    case 3:
        pl_boss_ground_slam_phase3(p);
        break;
    }
}

void pl_boss_swing_a_phase0(Pl *p)
{
    signed char m;

    m = 2;
    p->fa++;
    if (p->fee = pl_boss_calc_opponent_side(p)) {
        m = 3;
    }
    pl_start_motion(p, 1, m);
    p->f71a8 = p->f71a9 = 1;
    if (!p->fee) {
        p->fec = 40;
    } else {
        p->fec = 45;
    }
    p->ff0 = 0;
}

void pl_boss_swing_a_phase1(Pl *p)
{
    signed char m;

    pl_step_motion((Fighter *)p);
    if (p->fee == 0) {
        if (p->f719e == 23) {
            snd_play_char_voice((Fighter *)p, 5);
        }
    } else if (p->f719e == 16) {
        snd_play_char_voice((Fighter *)p, 5);
    }
    if (--p->fec == 0 && p->ff0) {
        p->fa++;
        m = 16;
        if (p->fee) {
            m = 17;
        }
        pl_start_motion(p, 1, m);
        p->f71a8 = p->f71a9 = 1;
        return;
    }
    if (p->f71aa) {
        p->fa = 3;
    }
}

void pl_boss_swing_a_phase2(Pl *p)
{
    pl_step_motion((Fighter *)p);
    if (p->fee && p->f719e == 9) {
        snd_play_char_voice((Fighter *)p, 3);
    }
    if (p->f71aa) {
        p->fa++;
    }
}

void pl_boss_swing_a_phase3(Pl *p)
{
    p->f7223 = 0;
    pl_end_action_reset((Fighter *)p);
}

void pl_boss_swing_a(Pl *p)
{
    switch (p->fa) {
    case 0:
        pl_boss_swing_a_phase0(p);
        break;
    case 1:
        pl_boss_swing_a_phase1(p);
        break;
    case 2:
        pl_boss_swing_a_phase2(p);
        break;
    case 3:
        pl_boss_swing_a_phase3(p);
        break;
    }
}

void pl_boss_swing_b_phase0(Pl *p)
{
    signed char m;

    m = 4;
    p->fa++;
    if (p->fee = pl_boss_calc_opponent_side(p)) {
        m = 5;
    }
    pl_start_motion(p, 1, m);
    p->f71a8 = p->f71a9 = 1;
}

void pl_boss_swing_b_phase1(Pl *p)
{
    signed char m;

    pl_step_motion((Fighter *)p);
    if (p->fee == 0) {
        if (p->f719e == 2) {
            snd_play_char_voice((Fighter *)p, 5);
        }
    } else if (p->f719e == 9) {
        snd_play_char_voice((Fighter *)p, 5);
    }
    if (p->f71aa) {
        p->fa++;
        m = 16;
        if (p->fee) {
            m = 17;
        }
        pl_start_motion(p, 1, m);
        p->f71a8 = p->f71a9 = 1;
    }
}

void pl_boss_swing_b_phase2(Pl *p)
{
    pl_step_motion((Fighter *)p);
    if (p->f71aa) {
        p->fa++;
    }
}

void pl_boss_swing_b_phase3(Pl *p)
{
    p->f7223 = 0;
    pl_end_action_reset((Fighter *)p);
}

void pl_boss_swing_b(Pl *p)
{
    switch (p->fa) {
    case 0:
        pl_boss_swing_b_phase0(p);
        break;
    case 1:
        pl_boss_swing_b_phase1(p);
        break;
    case 2:
        pl_boss_swing_b_phase2(p);
        break;
    case 3:
        pl_boss_swing_b_phase3(p);
        break;
    }
}

void pl_boss_target_beam_phase0(Pl *p)
{
    p->fa++;
    pl_start_motion(p, 1, 99);
    p->f71a8 = p->f71a9 = 1;
    fx_spawn_boss_target_beam((Fighter *)p);
}

void pl_boss_target_beam_phase1(Pl *p)
{
    float x;
    float z;
    Vec3 b;
    Vec3 a;
    float d;
    int ang;

    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->f71aa) {
        p->fa++;
        pl_start_motion(p, 1, 100);
        p->f71a8 = p->f71a9 = 1;
        p->fec = 46;
        p->fee = 0;
        p->ff0 = 0;
        if (p->f7223 == 11) {
            fx_spawn_boss_beam((GameObject *)p, 1);
            p->f7244 = 1820;
        } else {
            fx_spawn_boss_beam((GameObject *)p, 0);
            ang = pl_rel_angle_to_linked(p);
            ang += 0x4000;
            ang = (unsigned short)ang;
            if (ang > 0x8000) {
                p->f7244 = 5461;
            } else {
                a = k_boss_beam_offsets[0];
                math_mat_transform_point(&a, &p->m47c0);
                a.y = p->pos.y + 200.0f;
                b = p->link->pos;
                b.y = 0.0f;
                math_vec3_sub(&a, &b, &a);
                d = math_signed_sqrt((x = a.x) * x + (z = a.z) * z);
                if (d == 0.0f) {
                    d = 0.00001f;
                }
                ang = (0x10000 - math_atan_angle16(a.y / d)) & 0xFFFF;
                if (ang > 10922) {
                    ang = 10922;
                }
                if (ang < 1820) {
                    ang = 1820;
                }
                p->f7244 = ang;
            }
        }
        snd_play_char_voice((Fighter *)p, 49);
    }
}

void pl_boss_target_beam_phase2(Pl *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (--p->fec == 0 && p->fee == 0) {
        p->fee = 1;
    }
    if (p->f71aa) {
        p->fa = 5;
    }
}

void pl_boss_target_beam_phase3(Pl *p)
{
    signed char m;
    int a;

    p->fec = 46;
    p->fa = 2;
    a = pl_rel_angle_to_linked(p);
    a += 1820;
    a = (unsigned short)a;
    if (a <= 3640) {
        if (p->f7244 >= 5461) {
            p->fa = 4;
        }
        m = 100;
    } else if (pl_boss_calc_opponent_side(p)) {
        m = 101;
    } else {
        m = 103;
    }
    pl_start_motion(p, 1, m);
    p->f71a8 = p->f71a9 = 1;
}

void pl_boss_target_beam_phase4(Pl *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (--p->fec == 0 && p->fee == 0) {
        p->fee = 1;
    }
    if (p->fee == 0) {
        p->f7244 -= 79.1304321f;
    }
    if (p->f71aa) {
        p->fa = 5;
    }
}

void pl_boss_target_beam_phase5(Pl *p)
{
    p->f7223 = 0;
    pl_end_action_reset((Fighter *)p);
}

void pl_boss_target_beam(Pl *p)
{
    switch (p->fa) {
    case 0:
        pl_boss_target_beam_phase0(p);
        break;
    case 1:
        pl_boss_target_beam_phase1(p);
        break;
    case 2:
        pl_boss_target_beam_phase2(p);
        break;
    case 3:
        pl_boss_target_beam_phase3(p);
        break;
    case 4:
        pl_boss_target_beam_phase4(p);
        break;
    case 5:
        pl_boss_target_beam_phase5(p);
        break;
    }
}

void pl_boss_six_shots_phase0(Pl *p)
{
    p->fa++;
    pl_start_motion(p, 1, 102);
    p->f71a8 = p->f71a9 = 1;
    p->fec = 12;
}

void pl_boss_six_shots_phase1(Pl *p)
{
    int i;

    if (--p->fec == 0) {
        for (i = 0; i < 6; i++) {
            fx_spawn_boss_shot(p, i);
        }
        snd_play_char_voice((Fighter *)p, 10);
    }
    if (p->f719e >= 1 && p->f719e <= 21) {
        p->bones[p->f71f1][4].v.x -= 0.0499999970f;
        p->bones[p->f71f1][4].v.y -= 0.0499999970f;
        p->bones[p->f71f1][4].v.z -= 0.0499999970f;
    }
    if (p->f719e >= 98 && p->f719e <= 108) {
        p->bones[p->f71f1][4].v.x += 0.0999999940f;
        p->bones[p->f71f1][4].v.y += 0.0999999940f;
        p->bones[p->f71f1][4].v.z += 0.0999999940f;
    }
    pl_step_motion((Fighter *)p);
    if (p->f71aa) {
        p->fa++;
    }
}

void pl_boss_six_shots_phase2(Pl *p)
{
    p->f7223 = 0;
    pl_end_action_reset((Fighter *)p);
}

void pl_boss_six_shots(Pl *p)
{
    switch (p->fa) {
    case 0:
        pl_boss_six_shots_phase0(p);
        break;
    case 1:
        pl_boss_six_shots_phase1(p);
        break;
    case 2:
        pl_boss_six_shots_phase2(p);
        break;
    }
}

void pl_boss_slant_beam_phase0(Pl *p)
{
    p->fa++;
    pl_start_motion(p, 1, 96);
    p->f71a8 = p->f71a9 = 1;
    p->ff0 = 0;
}

void pl_boss_slant_beam_phase1(Pl *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    switch (p->f719e) {
    case 30:
        fx_spawn_state11_accent((GameObject *)p, 0);
        break;
    case 42:
        fx_spawn_boss_slant_beam((GameObject *)p, 0);
        break;
    case 43:
        fx_spawn_state11_accent((GameObject *)p, 1);
        fx_spawn_state11_accent((GameObject *)p, 3);
        break;
    case 53:
        fx_spawn_state11_accent((GameObject *)p, 2);
    case 59:
    case 61:
        fx_spawn_boss_shockwave((GameObject *)p, p->ff0);
        p->ff0++;
        break;
    }
    if (p->f71aa) {
        p->fa++;
    }
}

void pl_boss_slant_beam_phase2(Pl *p)
{
    p->f7223 = 0;
    pl_end_action_reset((Fighter *)p);
}

void pl_boss_slant_beam(Pl *p)
{
    switch (p->fa) {
    case 0:
        pl_boss_slant_beam_phase0(p);
        break;
    case 1:
        pl_boss_slant_beam_phase1(p);
        break;
    case 2:
        pl_boss_slant_beam_phase2(p);
        break;
    }
}
