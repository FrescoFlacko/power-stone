/* @unit 0c086d98-0c08759a -macsave=1 */
/* Kraken: throw 3, which swallows the opponent (it follows power attack 5), the victim side, the result pose
   (state 21) and the entrance (state 22). */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))

typedef struct {
    short frame;
    short kind;
    float dist;
    float y;
} Key;
typedef struct {
    void *motion;
    Key *keys;
} KrakenWork;
extern Key k_kraken_special3_move_keys[];
extern void pl_kraken_step_joint_keyframes(Fighter *);
#define WORK(p) ((KrakenWork *)&(p)->work[0])

/* Runs the script of the victim's body in throw 3. Each key names a frame and a change: some shrink parts of the opponent to nothing, one after the other, so that he seems to disappear into the weapon. The keys also place the opponent in front of Kraken: distance and height. */
void pl_kraken_play_attached_keyframes(Fighter *fighter)
{
    KrakenWork *work = WORK(fighter);
    Fighter *target = fighter->opponent;
    Key *k = work->keys;
    Key *prev;
    float offset;

    while (fighter->motion_frame > k->frame)
        k++;
    switch (k->kind) {
    case 1:
        target->body[target->power_form][3].scale.x = target->body[target->power_form][3].scale.y =
            target->body[target->power_form][3].scale.z = 0.0f;
        target->body[target->power_form][10].scale.x =
            target->body[target->power_form][10].scale.y =
                target->body[target->power_form][10].scale.z = 0.0f;
        target->body[target->power_form][6].scale.x = target->body[target->power_form][6].scale.y =
            target->body[target->power_form][6].scale.z = 0.0f;
        break;
    case 2:
        target->body[target->power_form][1].scale.x = target->body[target->power_form][1].scale.y =
            target->body[target->power_form][1].scale.z = 0.0f;
        break;
    case 3:
        target->body[target->power_form][0].scale.x = target->body[target->power_form][0].scale.y =
            target->body[target->power_form][0].scale.z = 0.0f;
        break;
    }
    if (fighter->motion_frame == k->frame) {
        target->pos.x = fighter->pos.x + math_sin_angle16(fighter->rot.y) * k->dist;
        target->pos.y = fighter->pos.y + k->y;
        target->pos.z = fighter->pos.z + math_cos_angle16(fighter->rot.y) * k->dist;
    } else {
        offset = k->dist + (k->dist - (prev = k - 1)->dist) / (k->frame - prev->frame);
        target->pos.x = fighter->pos.x + offset * math_sin_angle16(fighter->rot.y);
        target->pos.z = fighter->pos.z + offset * math_cos_angle16(fighter->rot.y);
        offset = k->y + (k->y - prev->y) / (k->frame - prev->frame);
        target->pos.y = fighter->pos.y + offset;
    }
}

/* Starts both motions and the script that moves the weapon. */
void pl_kraken_special_id3_phase0(Fighter *fighter)
{
    KrakenWork *work = WORK(fighter);

    pl_start_motion(fighter, MOT_BANK_POWER, 3);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    pl_start_motion_owner(fighter->opponent, MOT_BANK_POWER, 51);
    fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    fighter->opponent->effect_flag_b = 1;
    fighter->opponent->effect_flag_c = 1;
    work->motion = k_kraken_special3_motion_keys;
    pl_kraken_step_joint_keyframes(fighter);
    fighter->opponent->step2 = 3;
    fighter->opponent->step3 = 0;
    fighter->timer = 14;
    fighter->step++;
}

/* After 14 frames turns the opponent around and starts the script that makes him disappear. */
void pl_kraken_special_id3_phase1(Fighter *fighter)
{
    KrakenWork *work = WORK(fighter);
    Vec3 pos;

    pl_step_motion(fighter);
    pl_kraken_step_joint_keyframes(fighter);
    pl_apply_motion_translation(fighter);
    if (--fighter->timer == 0) {
        fighter->step++;
        fighter->opponent->step3 = 2;
        fighter->timer = 82;
        pl_start_motion_owner(fighter->opponent, MOT_BANK_POWER, 51);
        fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
        work->motion = k_kraken_special3_motion_keys;
        pl_kraken_step_joint_keyframes(fighter);
        fighter->opponent->rot.y = (unsigned short)(fighter->rot.y + ANGLE_180);
        work->keys = k_kraken_special3_move_keys;
        pl_kraken_play_attached_keyframes(fighter);
        snd_play_char_voice(fighter, 53);
    }
}

/* The opponent is inside: hits at 58, 30 and 0 frames before the end (hit records 53, 52 and 54), each with a
   voice and an effect in front of the weapon. Then the weapon spits him out. */
void pl_kraken_special_id3_phase2(Fighter *fighter)
{
    KrakenWork *work = WORK(fighter);
    Vec3 pos;

    pl_step_motion(fighter);
    pl_kraken_step_joint_keyframes(fighter);
    pl_kraken_play_attached_keyframes(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->timer == 30) {
        thunk_math_mat_get_translate(
            &PLAYER(fighter->slot)->body[PLAYER(fighter->slot)->power_form][4], &pos);
        pos.x += 30.0f * math_sin_angle16(fighter->rot.y);
        pos.y -= 60.0f;
        pos.z += 30.0f * math_cos_angle16(fighter->rot.y);
        fx_spawn_hit_effect(&pos, &fighter->rot, fighter->slot, 6);
        snd_play_hit_se(1 - fighter->slot, 0);
        snd_play_char_voice(fighter, 53);
        obj_set_owner_hit_record(fighter, 52);
    }
    if (fighter->timer == 58) {
        thunk_math_mat_get_translate(
            &PLAYER(fighter->slot)->body[PLAYER(fighter->slot)->power_form][4], &pos);
        pos.x += 30.0f * math_sin_angle16(fighter->rot.y);
        pos.y -= 60.0f;
        pos.z += 30.0f * math_cos_angle16(fighter->rot.y);
        fx_spawn_hit_effect(&pos, &fighter->rot, fighter->slot, 7);
        snd_play_hit_se(1 - fighter->slot, 0);
        snd_play_char_voice(fighter, 53);
        obj_set_owner_hit_record(fighter, 53);
    }
    if (--fighter->timer == 0) {
        fighter->step++;
        fighter->timer = 28;
        pl_start_motion(fighter, MOT_BANK_POWER, 4);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        work->motion = k_kraken_dive_end_keys;
        pl_kraken_step_joint_keyframes(fighter);
        thunk_math_mat_get_translate(
            &PLAYER(fighter->slot)->body[PLAYER(fighter->slot)->power_form][4], &pos);
        pos.x += 30.0f * math_sin_angle16(fighter->rot.y);
        pos.y -= 60.0f;
        pos.z += 30.0f * math_cos_angle16(fighter->rot.y);
        fx_spawn_hit_effect(&pos, &fighter->rot, fighter->slot, 8);
        snd_play_hit_se(1 - fighter->slot, 0);
        snd_play_char_voice(fighter, 53);
        obj_set_owner_hit_record(fighter, 54);
    }
    if (0U) { /* no effect: steers SHC's registers */
        snd_play_hit_se(0, 0x2C0);
        snd_play_hit_se(0, 0x2C0);
        snd_play_hit_se(0, 0);
        obj_set_owner_hit_record(0, 0);
        obj_set_owner_hit_record(0, 0);
        obj_set_owner_hit_record(0, 0);
        snd_play_char_voice(0, 0);
        snd_play_char_voice(0, 0);
        snd_play_char_voice(0, 0);
        thunk_math_mat_get_translate((Joint *)g_players, 0);
        *(float *)0 = 60.0f;
        *(float *)0 = 60.0f;
        *(float *)0 = 30.0f;
    }
}

/* The last damage after 28 frames; it ends the throw for the opponent. */
void pl_kraken_special_id3_phase3(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_kraken_step_joint_keyframes(fighter);
    pl_apply_motion_translation(fighter);
    if (--fighter->timer == 0) {
        fighter->step++;
        obj_set_owner_hit_record(fighter, 49);
        obj_force_owner_state27(fighter, 49);
    }
}

/* The weapon shrinks back to its normal size. */
void pl_kraken_special_id3_phase4(Fighter *fighter)
{
    Joint *part = &fighter->body[1][4];
    float scale;

    scale = part->scale.x;
    scale -= 0.28571427f;
    if (scale < 1.0f) {
        scale = 1.0f;
    }
    part->scale.x = part->scale.y = part->scale.z = scale;
    pl_step_motion(fighter);
    pl_kraken_step_joint_keyframes(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags) {
        fighter->step++;
        part = &fighter->body[1][4];
        part->scale.x = part->scale.y = part->scale.z = 1.0f;
    }
}

/* Kraken throw 3, phase 5: ends the action */
void pl_kraken_special_id3_phase5(Fighter *fighter)
{
    pl_end_action_choose_state(fighter);
}

/* Throw 3: phase dispatcher. */
void pl_kraken_special_id3(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_kraken_special_id3_phase0(fighter);
        break;
    case 1:
        pl_kraken_special_id3_phase1(fighter);
        break;
    case 2:
        pl_kraken_special_id3_phase2(fighter);
        break;
    case 3:
        pl_kraken_special_id3_phase3(fighter);
        break;
    case 4:
        pl_kraken_special_id3_phase4(fighter);
        break;
    case 5:
        pl_kraken_special_id3_phase5(fighter);
        break;
    }
}

/* Kraken throw victim, phase 3: motion, then hides the model */
void pl_kraken_victim_phase3(Fighter *fighter)
{
    Joint *part;

    fighter->hit_on[2] = 1;
    switch (fighter->step3) {
    case 0:
        fighter->step3++;
        break;
        if (0U) { /* no effect: steers SHC's registers */
        }
    case 1:
        break;
    case 2:
        pl_step_motion_owner(fighter);
        pl_apply_motion_translation(fighter);
        if (fighter->key_flags) {
            part = fighter->body[fighter->power_form];
            part->scale.x = part->scale.y = part->scale.z = 0.0f;
            fighter->visible = 0;
            fighter->step3++;
        }
        break;
    }
}

/* Runs the victim side of the throw that step2 names. Only throw 3 has its own here. */
void pl_kraken_victim_dispatch(Fighter *fighter)
{
    switch (fighter->step2) {
    case 3:
        pl_kraken_victim_phase3(fighter);
        break;
    }
}

/* Result pose: starts one of four motions of bank 3 by step2 and holds it. */
void pl_kraken_state21_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        switch (fighter->step2) {
        case 0:
            pl_start_motion(fighter, MOT_BANK_SCENE, MOT_RESULT_A);
            break;
        case 1:
            pl_start_motion(fighter, MOT_BANK_SCENE, MOT_RESULT_B);
            break;
        case 2:
            pl_start_motion(fighter, MOT_BANK_SCENE, MOT_RESULT_A_NEXT);
            break;
        case 3:
            pl_start_motion(fighter, MOT_BANK_SCENE, MOT_RESULT_B_NEXT);
            break;
        }
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step++;
        break;
    case 1:
        pl_step_motion(fighter);
        break;
    }
}

/* Starts the entrance motion, 1 for the first and 0 for the second kind. */
void pl_kraken_state22_phase0(Fighter *fighter)
{
    pl_start_motion(fighter, 3, fighter->step2 == 0 ? 1 : 0);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->step++;
}

/* Waits for the end of the motion. */
void pl_kraken_state22_phase1(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
        pl_timer_arm_forever(fighter);
    }
}

/* Entrance. */
void pl_kraken_state22_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_kraken_state22_phase0(fighter);
        break;
    case 1:
        pl_kraken_state22_phase1(fighter);
        break;
    }
}
