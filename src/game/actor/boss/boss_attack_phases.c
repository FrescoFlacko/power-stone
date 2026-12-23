/* @unit 0c08b7d6-0c08bf90 @fill 00 -macsave=1 */
#include "game/globals.h"
#include "game/protos.h"

extern void pl_put_opponent_in_state29(void *, int);

typedef struct Player {
    char pad0[3];
    signed char id;
    char f04;
    char pad05[10 - 5];
    signed char phase;
    signed char f0b;
    char pad0c[0x1c - 0x0c];
    struct Player *partner;
    Vec3 pos;
    Rot3 rot;
    char pad38[0x108 - 0x38];
    char f108;
    char pad109[0x300 - 0x109];
    char mats[8][20][0xB0];
    char pad7100[0x719e - 0x7100];
    unsigned short f719e;
    char pad71a0[8];
    char f71a8;
    char f71a9;
    char f71aa;
    char pad71ab[0x71f1 - 0x71ab];
    signed char f71f1;
    char pad71f2[0x720a - 0x71f2];
    char f720a;
    char pad720b[0x7223 - 0x720b];
    char f7223;
} Player;

void pl_boss_attack9_hold_opponent(Player *p)
{
    p->partner->pos.x = -70.0f;
    p->partner->pos.y = 0.0f;
    p->partner->pos.z = 0.0f;
    p->partner->rot = p->rot;
    p->partner->rot.y = (unsigned short)(p->rot.y + 0x8000);
    math_mat_transform_point(&p->partner->pos, (Joint *)(((char *)p + 0x880)));
}

void pl_boss_attack9_phase0(Player *p)
{
    p->phase++;
    pl_start_motion((Fighter *)p, 4, 2);
    p->f71a8 = p->f71a9 = 1;
}

void pl_boss_attack9_phase1(Player *p)
{
    if (p->f108 && pl_get_hit_count_of_opponent(p) == 1 && p->partner->f04 != 10) {
        p->phase = 3;
        pl_start_motion_owner((Fighter *)p->partner, 4, 50);
        p->partner->f71a8 = p->partner->f71a9 = 1;
        p->f720a = 0;
        pl_put_opponent_in_state29(p, 0);
        p->partner->f0b = 0;
        pl_boss_attack9_hold_opponent(p);
    }
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->f71aa) {
        p->phase++;
    }
}

void pl_boss_attack9_phase2_miss(Player *p)
{
    p->f7223 = 0;
    pl_end_action_reset((Fighter *)p);
}

void pl_boss_attack9_phase3(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    pl_step_motion_owner((Fighter *)p->partner);
    pl_apply_motion_translation((Fighter *)p->partner);
    pl_boss_attack9_hold_opponent(p);
    if (p->f719e >= 62) {
        p->phase++;
        pl_start_motion((Fighter *)p, 4, 0);
        p->f71a8 = p->f71a9 = 1;
        pl_start_motion_owner((Fighter *)p->partner, 4, 48);
        p->partner->f71a8 = p->partner->f71a9 = 1;
        obj_place_linked_ahead((Fighter *)p, 0, 150.0f);
    }
}

void pl_boss_attack9_spawn_hit_fx(Player *p)
{
    Vec3 v;

    v.x = 0.0f;
    v.y = -50.0f;
    v.z = 70.0f;
    math_mat_transform_point(&v, (Joint *)p->mats[p->f71f1][4]);
    fx_spawn_hit_effect(&v, &p->rot, p->id, 6);
}

void pl_boss_attack9_phase4(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    pl_step_motion_owner((Fighter *)p->partner);
    pl_apply_motion_translation((Fighter *)p->partner);
    switch (p->f719e) {
    case 16:
        snd_play_side_se(p->partner->id, 24);
        break;
    case 51:
    case 82:
    case 166:
        snd_play_side_se(p->partner->id, 20);
        snd_play_char_voice((Fighter *)p->partner, 10);
        obj_set_owner_hit_record((Fighter *)p, 50);
        break;
    case 54:
    case 85:
    case 167:
        pl_boss_attack9_spawn_hit_fx(p);
        break;
    }
    if (p->f71aa) {
        p->phase++;
        pl_start_motion((Fighter *)p, 4, 4);
        p->f71a8 = p->f71a9 = 1;
        pl_start_motion_owner((Fighter *)p->partner, 4, 51);
        p->partner->f71a8 = p->partner->f71a9 = 1;
    }
}

void pl_boss_attack9_phase5(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    pl_step_motion_owner((Fighter *)p->partner);
    pl_apply_motion_translation((Fighter *)p->partner);
    if (p->f719e == 16) {
        snd_play_side_se(p->partner->id, 20);
        snd_play_char_voice((Fighter *)p->partner, 10);
        obj_set_owner_hit_record((Fighter *)p, 50);
        pl_boss_attack9_spawn_hit_fx(p);
    }
    if (p->f719e == 104) {
        obj_set_owner_hit_record((Fighter *)p, 48);
        obj_force_owner_state27((Fighter *)p, 48);
        p->phase++;
    }
}

void pl_boss_attack9_phase6(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->f71aa)
        p->phase++;
}

void pl_boss_attack9_phase7(Player *p)
{
    p->f7223 = 0;
    pl_end_action_reset((Fighter *)p);
}

void pl_boss_attack9(Player *p)
{
    switch (p->phase) {
    case 0:
        pl_boss_attack9_phase0(p);
        break;
    case 1:
        pl_boss_attack9_phase1(p);
        break;
    case 2:
        pl_boss_attack9_phase2_miss(p);
        break;
    case 3:
        pl_boss_attack9_phase3(p);
        break;
    case 4:
        pl_boss_attack9_phase4(p);
        break;
    case 5:
        pl_boss_attack9_phase5(p);
        break;
    case 6:
        pl_boss_attack9_phase6(p);
        break;
    case 7:
        pl_boss_attack9_phase7(p);
        break;
    }
}

void pl_boss_attack10_hold_opponent(Player *p)
{
    p->partner->pos.x = 70.0f;
    p->partner->pos.y = 0.0f;
    p->partner->pos.z = 0.0f;
    p->partner->rot = p->rot;
    p->partner->rot.y = (unsigned short)(p->rot.y + 0x8000);
    math_mat_transform_point(&p->partner->pos, (Joint *)(((char *)p + 0xB40)));
}

void pl_boss_attack10_phase0(Player *p)
{
    p->phase++;
    pl_start_motion((Fighter *)p, 4, 3);
    p->f71a8 = p->f71a9 = 1;
}

void pl_boss_attack10_phase1(Player *p)
{
    if (p->f108 && pl_get_hit_count_of_opponent(p) == 1 && p->partner->f04 != 10) {
        p->phase = 3;
        pl_start_motion_owner((Fighter *)p->partner, 4, 50);
        p->partner->f71a8 = p->partner->f71a9 = 1;
        p->f720a = 0;
        pl_put_opponent_in_state29(p, 0);
        p->partner->f0b = 1;
        pl_boss_attack10_hold_opponent(p);
    }
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->f71aa)
        p->phase++;
}

void pl_boss_attack10_phase2_miss(Player *p)
{
    p->f7223 = 0;
    pl_end_action_reset((Fighter *)p);
}

void pl_boss_attack10_phase3(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    pl_step_motion_owner((Fighter *)p->partner);
    pl_apply_motion_translation((Fighter *)p->partner);
    pl_boss_attack10_hold_opponent(p);
    if (p->f719e >= 62) {
        p->phase++;
        pl_start_motion((Fighter *)p, 4, 1);
        p->f71a8 = p->f71a9 = 1;
        pl_start_motion_owner((Fighter *)p->partner, 4, 49);
        p->partner->f71a8 = p->partner->f71a9 = 1;
        obj_place_linked_ahead((Fighter *)p, 0, 150.0f);
    }
}

void pl_boss_attack10_spawn_slam_fx(Player *p)
{
    Vec3 v;

    snd_play_floor_impact_se(p->partner->id, 2);
    snd_play_char_voice((Fighter *)p->partner, 11);
    snd_play_hit_se(p->partner->id, 3);
    v.x = 0.0f;
    v.y = 50.0f;
    v.z = 0.0f;
    math_mat_transform_point(&v, (Joint *)p->mats[p->f71f1][12]);
    v.y = 0.0f;
    fx_spawn_ground_burst(&v, 2);
}

void pl_boss_attack10_phase4(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    pl_step_motion_owner((Fighter *)p->partner);
    pl_apply_motion_translation((Fighter *)p->partner);
    switch (p->f719e) {
    case 66:
    case 123:
        obj_set_owner_hit_record((Fighter *)p, 51);
        pl_boss_attack10_spawn_slam_fx(p);
        break;
    }
    if (p->f71aa) {
        p->phase++;
        pl_start_motion((Fighter *)p, 4, 5);
        p->f71a8 = p->f71a9 = 1;
        pl_start_motion_owner((Fighter *)p->partner, 4, 52);
        p->partner->f71a8 = p->partner->f71a9 = 1;
    }
}

void pl_boss_attack10_phase5(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    pl_step_motion_owner((Fighter *)p->partner);
    pl_apply_motion_translation((Fighter *)p->partner);
    switch (p->f719e) {
    case 26:
        obj_set_owner_hit_record((Fighter *)p, 51);
        pl_boss_attack10_spawn_slam_fx(p);
        break;
    }
    if (p->f719e == 107) {
        obj_set_owner_hit_record((Fighter *)p, 49);
        obj_force_owner_state27((Fighter *)p, 49);
        p->phase++;
    }
}

void pl_boss_attack10_phase6(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->f71aa)
        p->phase++;
}

void pl_boss_attack10_phase7(Player *p)
{
    p->f7223 = 0;
    pl_end_action_reset((Fighter *)p);
}

void pl_boss_attack10(Player *p)
{
    switch (p->phase) {
    case 0:
        pl_boss_attack10_phase0(p);
        break;
    case 1:
        pl_boss_attack10_phase1(p);
        break;
    case 2:
        pl_boss_attack10_phase2_miss(p);
        break;
    case 3:
        pl_boss_attack10_phase3(p);
        break;
    case 4:
        pl_boss_attack10_phase4(p);
        break;
    case 5:
        pl_boss_attack10_phase5(p);
        break;
    case 6:
        pl_boss_attack10_phase6(p);
        break;
    case 7:
        pl_boss_attack10_phase7(p);
        break;
    }
}
