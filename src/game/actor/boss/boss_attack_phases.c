/* @unit 0c08b7d6-0c08bf90 @fill 00 -macsave=1 */
/* Final boss: the two grabs, power attacks 9 and 10, one for each hand. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern void pl_put_opponent_in_state29(void *, int);

typedef struct Player {
    char pad0[3];
    signed char slot;
    char chara;
    char pad05[10 - 5];
    signed char step;
    signed char step2;
    char pad0c[0x1c - 0x0c];
    struct Player *opponent;
    Vec3 pos;
    Rot3 rot;
    char pad38[0x108 - 0x38];
    char hit_count;
    char pad109[0x300 - 0x109];
    char mats[8][20][0xB0];
    char pad7100[0x719e - 0x7100];
    unsigned short motion_frame;
    char pad71a0[8];
    char motion_dirty_a;
    char motion_dirty_b;
    char key_flags;
    char pad71ab[0x71f1 - 0x71ab];
    signed char power_form;
    char pad71f2[0x720a - 0x71f2];
    char throw_kind;
    char pad720b[0x7223 - 0x720b];
    char attack_kind;
} Player;

/* Boss grab (kind 9): puts the opponent in the hand */
void pl_boss_attack9_hold_opponent(Player *fighter)
{
    fighter->opponent->pos.x = -70.0f;
    fighter->opponent->pos.y = 0.0f;
    fighter->opponent->pos.z = 0.0f;
    fighter->opponent->rot = fighter->rot;
    fighter->opponent->rot.y = (unsigned short)(fighter->rot.y + ANGLE_180);
    math_mat_transform_point(&fighter->opponent->pos, (Joint *)(((char *)fighter + 0x880)));
}

/* Boss grab (kind 9), phase 0: starts the reach */
void pl_boss_attack9_phase0(Player *fighter)
{
    fighter->step++;
    pl_start_motion((Fighter *)fighter, MOT_BANK_POWER, 2);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
}

/* Boss grab (kind 9), phase 1: tests for a caught opponent */
void pl_boss_attack9_phase1(Player *fighter)
{
    if (fighter->hit_count && pl_get_hit_count_of_opponent(fighter) == 1 &&
        fighter->opponent->chara != CHARA_VALGAS_BOSS) {
        fighter->step = 3;
        pl_start_motion_owner((Fighter *)fighter->opponent, MOT_BANK_POWER, 50);
        fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
        fighter->throw_kind = THROW_KIND_MOVE;
        pl_put_opponent_in_state29(fighter, 0);
        fighter->opponent->step2 = 0;
        pl_boss_attack9_hold_opponent(fighter);
    }
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->key_flags) {
        fighter->step++;
    }
}

/* Boss grab (kind 9), phase 2: ends after a miss */
void pl_boss_attack9_phase2_miss(Player *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_reset((Fighter *)fighter);
}

/* Boss grab (kind 9), phase 3: lifts the opponent */
void pl_boss_attack9_phase3(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    pl_step_motion_owner((Fighter *)fighter->opponent);
    pl_apply_motion_translation((Fighter *)fighter->opponent);
    pl_boss_attack9_hold_opponent(fighter);
    if (fighter->motion_frame >= 62) {
        fighter->step++;
        pl_start_motion((Fighter *)fighter, MOT_BANK_POWER, 0);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        pl_start_motion_owner((Fighter *)fighter->opponent, MOT_BANK_POWER, 48);
        fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
        obj_place_linked_ahead((Fighter *)fighter, 0, 150.0f);
    }
}

/* Boss grab (kind 9): hit effect in the hand */
void pl_boss_attack9_spawn_hit_fx(Player *fighter)
{
    Vec3 pos;

    pos.x = 0.0f;
    pos.y = -50.0f;
    pos.z = 70.0f;
    math_mat_transform_point(&pos, (Joint *)fighter->mats[fighter->power_form][4]);
    fx_spawn_hit_effect(&pos, &fighter->rot, fighter->slot, 6);
}

/* Boss grab (kind 9), phase 4: squeezes with repeated damage */
void pl_boss_attack9_phase4(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    pl_step_motion_owner((Fighter *)fighter->opponent);
    pl_apply_motion_translation((Fighter *)fighter->opponent);
    switch (fighter->motion_frame) {
    case 16:
        snd_play_side_se(fighter->opponent->slot, SE_THROW);
        break;
    case 51:
    case 82:
    case 166:
        snd_play_side_se(fighter->opponent->slot, 20);
        snd_play_char_voice((Fighter *)fighter->opponent, 10);
        obj_set_owner_hit_record((Fighter *)fighter, 50);
        break;
    case 54:
    case 85:
    case 167:
        pl_boss_attack9_spawn_hit_fx(fighter);
        break;
    }
    if (fighter->key_flags) {
        fighter->step++;
        pl_start_motion((Fighter *)fighter, MOT_BANK_POWER, 4);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        pl_start_motion_owner((Fighter *)fighter->opponent, MOT_BANK_POWER, 51);
        fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    }
}

/* Boss grab (kind 9), phase 5: last hit and release */
void pl_boss_attack9_phase5(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    pl_step_motion_owner((Fighter *)fighter->opponent);
    pl_apply_motion_translation((Fighter *)fighter->opponent);
    if (fighter->motion_frame == 16) {
        snd_play_side_se(fighter->opponent->slot, 20);
        snd_play_char_voice((Fighter *)fighter->opponent, 10);
        obj_set_owner_hit_record((Fighter *)fighter, 50);
        pl_boss_attack9_spawn_hit_fx(fighter);
    }
    if (fighter->motion_frame == 104) {
        obj_set_owner_hit_record((Fighter *)fighter, 48);
        obj_force_owner_state27((Fighter *)fighter, 48);
        fighter->step++;
    }
}

/* Boss grab (kind 9), phase 6: waits for the end of the motion */
void pl_boss_attack9_phase6(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->key_flags)
        fighter->step++;
}

/* Boss grab (kind 9), phase 7: ends the action */
void pl_boss_attack9_phase7(Player *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_reset((Fighter *)fighter);
}

/* Boss grab (kind 9): phase dispatcher */
void pl_boss_attack9(Player *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_boss_attack9_phase0(fighter);
        break;
    case 1:
        pl_boss_attack9_phase1(fighter);
        break;
    case 2:
        pl_boss_attack9_phase2_miss(fighter);
        break;
    case 3:
        pl_boss_attack9_phase3(fighter);
        break;
    case 4:
        pl_boss_attack9_phase4(fighter);
        break;
    case 5:
        pl_boss_attack9_phase5(fighter);
        break;
    case 6:
        pl_boss_attack9_phase6(fighter);
        break;
    case 7:
        pl_boss_attack9_phase7(fighter);
        break;
    }
}

/* Boss grab (kind 10): puts the opponent in the other hand */
void pl_boss_attack10_hold_opponent(Player *fighter)
{
    fighter->opponent->pos.x = 70.0f;
    fighter->opponent->pos.y = 0.0f;
    fighter->opponent->pos.z = 0.0f;
    fighter->opponent->rot = fighter->rot;
    fighter->opponent->rot.y = (unsigned short)(fighter->rot.y + ANGLE_180);
    math_mat_transform_point(&fighter->opponent->pos, (Joint *)(((char *)fighter + 0xB40)));
}

/* Boss grab (kind 10), phase 0: starts the reach */
void pl_boss_attack10_phase0(Player *fighter)
{
    fighter->step++;
    pl_start_motion((Fighter *)fighter, MOT_BANK_POWER, 3);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
}

/* Boss grab (kind 10), phase 1: tests for a caught opponent */
void pl_boss_attack10_phase1(Player *fighter)
{
    if (fighter->hit_count && pl_get_hit_count_of_opponent(fighter) == 1 &&
        fighter->opponent->chara != CHARA_VALGAS_BOSS) {
        fighter->step = 3;
        pl_start_motion_owner((Fighter *)fighter->opponent, MOT_BANK_POWER, 50);
        fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
        fighter->throw_kind = THROW_KIND_MOVE;
        pl_put_opponent_in_state29(fighter, 0);
        fighter->opponent->step2 = 1;
        pl_boss_attack10_hold_opponent(fighter);
    }
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->key_flags)
        fighter->step++;
}

/* Boss grab (kind 10), phase 2: ends after a miss */
void pl_boss_attack10_phase2_miss(Player *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_reset((Fighter *)fighter);
}

/* Boss grab (kind 10), phase 3: lifts the opponent */
void pl_boss_attack10_phase3(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    pl_step_motion_owner((Fighter *)fighter->opponent);
    pl_apply_motion_translation((Fighter *)fighter->opponent);
    pl_boss_attack10_hold_opponent(fighter);
    if (fighter->motion_frame >= 62) {
        fighter->step++;
        pl_start_motion((Fighter *)fighter, MOT_BANK_POWER, 1);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        pl_start_motion_owner((Fighter *)fighter->opponent, MOT_BANK_POWER, 49);
        fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
        obj_place_linked_ahead((Fighter *)fighter, 0, 150.0f);
    }
}

/* Boss grab (kind 10): ground slam sound and dust */
void pl_boss_attack10_spawn_slam_fx(Player *fighter)
{
    Vec3 pos;

    snd_play_floor_impact_se(fighter->opponent->slot, 2);
    snd_play_char_voice((Fighter *)fighter->opponent, 11);
    snd_play_hit_se(fighter->opponent->slot, 3);
    pos.x = 0.0f;
    pos.y = 50.0f;
    pos.z = 0.0f;
    math_mat_transform_point(&pos, (Joint *)fighter->mats[fighter->power_form][12]);
    pos.y = 0.0f;
    fx_spawn_ground_burst(&pos, 2);
}

/* Boss grab (kind 10), phase 4: slams the opponent twice */
void pl_boss_attack10_phase4(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    pl_step_motion_owner((Fighter *)fighter->opponent);
    pl_apply_motion_translation((Fighter *)fighter->opponent);
    switch (fighter->motion_frame) {
    case 66:
    case 123:
        obj_set_owner_hit_record((Fighter *)fighter, 51);
        pl_boss_attack10_spawn_slam_fx(fighter);
        break;
    }
    if (fighter->key_flags) {
        fighter->step++;
        pl_start_motion((Fighter *)fighter, MOT_BANK_POWER, 5);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        pl_start_motion_owner((Fighter *)fighter->opponent, MOT_BANK_POWER, 52);
        fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    }
}

/* Boss grab (kind 10), phase 5: last slam and release */
void pl_boss_attack10_phase5(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    pl_step_motion_owner((Fighter *)fighter->opponent);
    pl_apply_motion_translation((Fighter *)fighter->opponent);
    switch (fighter->motion_frame) {
    case 26:
        obj_set_owner_hit_record((Fighter *)fighter, 51);
        pl_boss_attack10_spawn_slam_fx(fighter);
        break;
    }
    if (fighter->motion_frame == 107) {
        obj_set_owner_hit_record((Fighter *)fighter, 49);
        obj_force_owner_state27((Fighter *)fighter, 49);
        fighter->step++;
    }
}

/* Boss grab (kind 10), phase 6: waits for the end of the motion */
void pl_boss_attack10_phase6(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->key_flags)
        fighter->step++;
}

/* Boss grab (kind 10), phase 7: ends the action */
void pl_boss_attack10_phase7(Player *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_reset((Fighter *)fighter);
}

/* Boss grab (kind 10): phase dispatcher */
void pl_boss_attack10(Player *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_boss_attack10_phase0(fighter);
        break;
    case 1:
        pl_boss_attack10_phase1(fighter);
        break;
    case 2:
        pl_boss_attack10_phase2_miss(fighter);
        break;
    case 3:
        pl_boss_attack10_phase3(fighter);
        break;
    case 4:
        pl_boss_attack10_phase4(fighter);
        break;
    case 5:
        pl_boss_attack10_phase5(fighter);
        break;
    case 6:
        pl_boss_attack10_phase6(fighter);
        break;
    case 7:
        pl_boss_attack10_phase7(fighter);
        break;
    }
}
