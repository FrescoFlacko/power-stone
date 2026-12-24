/* @unit 0c07438c-0c07660c -macsave=1 -extra=a=400 */
/* Jack: the power attacks of state 11. Kinds 1 to 4 are the stretching arms and legs, 5 and 7 the spin, 6 and 8
   the blades he throws. The model does the stretching: the joints of a limb grow along y and shrink again. */

#include "game/globals.h"
#include "../include/ps1_constants.h"


extern int math_atan_angle16(float);
extern float math_signed_sqrt(float);
extern void pl_start_motion(Fighter *, int, int);
extern signed char pl_step_motion(Fighter *);
extern void pl_apply_velocity(Fighter *);
extern void pl_apply_acceleration(Fighter *);
extern void pl_apply_motion_translation(Fighter *);
extern int pl_angle_to_opponent(Fighter *);
extern void pl_start_hit_freeze(void *, int);
extern void pl_end_action_choose_state(Fighter *);
extern void obj_set_record_char(GameObject *, int);
extern void fx_spawn_jack_blade_glint(GameObject *, unsigned char);
extern void fx_spawn_jack_model_row(Fighter *, int);
extern void fx_spawn_jack_short_flash(Fighter *, unsigned char);
extern void fx_spawn_on_player_part(int, int, int, int, int, int, Vec3 *, Vec3 *);
extern void fx_spawn_jack_projectile(Fighter *, unsigned char);
extern void fx_spawn_jack_projectile_alt(Fighter *, unsigned char);

static void jack_sp1_dispatch(Fighter *p);
static void jack_sp2_dispatch(Fighter *p);
static void jack_sp3_dispatch(Fighter *p);
static void jack_sp4_dispatch(Fighter *p);
static void jack_sp6_dispatch(Fighter *p);
static void jack_sp8_dispatch(Fighter *p);
static void jack_sp5_dispatch(Fighter *p);

/* State 11: runs the power attack of attack_kind. */
void pl_jack_attack_state_update(Fighter *fighter)
{
    switch (fighter->attack_kind) {
    case POWER_ATTACK_GROUND_X:
        jack_sp1_dispatch(fighter);
        break;
    case POWER_ATTACK_GROUND_Y:
        jack_sp2_dispatch(fighter);
        break;
    case POWER_ATTACK_AIR_X:
        jack_sp3_dispatch(fighter);
        break;
    case POWER_ATTACK_AIR_Y:
        jack_sp4_dispatch(fighter);
        break;
    case POWER_CHORD_GROUND_Y:
        jack_sp6_dispatch(fighter);
        break;
    case POWER_CHORD_GROUND_X:
    case POWER_CHORD_AIR_X:
        jack_sp5_dispatch(fighter);
        break;
    case POWER_CHORD_AIR_Y:
        jack_sp8_dispatch(fighter);
        break;
    }
}

/* Kind 1: pays 240 gauge and turns to the opponent. The height angle chooses arm A for one on the same level or
   below, arm B for one above. */
static void jack_sp1_p0(Fighter *fighter)
{
    float dx, dy, dz;
    int angle;

    if ((fighter->power_gauge -= 240.0f) < 0)
        fighter->power_gauge = 0;
    fighter->vel.x = fighter->vel.y = fighter->vel.z = 0.0f;
    fighter->acc.x = fighter->acc.y = fighter->acc.z = 0.0f;
    dx = fighter->opponent->pos.x - fighter->pos.x;
    dy = fighter->opponent->pos.y - fighter->pos.y;
    dz = fighter->opponent->pos.z - fighter->pos.z;
    if (dx == 0.0f)
        dx = 1.0e-6f;
    if (dy == 0.0f)
        dy = 1.0e-6f;
    if (dz == 0.0f)
        dz = 1.0e-6f;
    angle = math_atan_angle16(-dz / dx);
    if (dx < 0.0f)
        angle += ANGLE_180;
    fighter->rot.y = (unsigned short)(angle + ANGLE_90);
    angle = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
    if (dy < 0.0f)
        angle += ANGLE_180;
    angle += ANGLE_90;
    angle = (unsigned short)angle;
    if (angle > ANGLE_180 || angle < 0xaaa) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 96);
        fx_spawn_jack_blade_glint((GameObject *)fighter, 0);
        fighter->count_a = 0;
    } else {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 100);
        fx_spawn_jack_blade_glint((GameObject *)fighter, 1);
        fighter->count_a = 1;
    }
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->timer = 0;
    fighter->step2++;
}

static void jack_sp1_p1(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (fighter->timer++ == 10) {
        fighter->step2++;
    }
}

/* Stretches the arm for 10 frames while the blade turns. */
static void jack_sp1_p2(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (!fighter->count_a) {
        fighter->body[fighter->power_form][6].scale.y += 1.0f;
        fighter->face[fighter->power_form][0].scale.y += 1.0f;
        fighter->face[fighter->power_form][1].scale.y += 1.0f;
        fighter->face[fighter->power_form][2].scale.y += 1.0f;
        fighter->hand_l[fighter->power_form][0].scale.y += 0.099999994f;
        fighter->hand_l[fighter->power_form][0].scale.z += 0.099999994f;
        fighter->hand_l[fighter->power_form][0].rot.x -= 4187;
    } else {
        fighter->body[fighter->power_form][10].scale.y += 1.0f;
        fighter->face[fighter->power_form][5].scale.y += 1.0f;
        fighter->face[fighter->power_form][6].scale.y += 1.0f;
        fighter->face[fighter->power_form][7].scale.y += 1.0f;
        fighter->extra[fighter->power_form][0].scale.y += 0.099999994f;
        fighter->extra[fighter->power_form][0].scale.z += 0.099999994f;
        fighter->extra[fighter->power_form][0].rot.x -= 4187;
    }
    if (fighter->timer++ == 20) {
        fighter->step2++;
    }
}

/* Holds it for 20 frames. */
static void jack_sp1_p3(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (!fighter->count_a) {
        fighter->hand_l[fighter->power_form][0].rot.x -= 4187;
    } else {
        fighter->extra[fighter->power_form][0].rot.x -= 4187;
    }
    if (fighter->timer++ == 40) {
        fighter->step2++;
    }
}

/* Pulls it back for 10 frames. */
static void jack_sp1_p4(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (!fighter->count_a) {
        fighter->body[fighter->power_form][6].scale.y -= 1.0f;
        fighter->face[fighter->power_form][0].scale.y -= 1.0f;
        fighter->face[fighter->power_form][1].scale.y -= 1.0f;
        fighter->face[fighter->power_form][2].scale.y -= 1.0f;
        fighter->hand_l[fighter->power_form][0].scale.y -= 0.099999994f;
        fighter->hand_l[fighter->power_form][0].scale.z -= 0.099999994f;
        fighter->hand_l[fighter->power_form][0].rot.x -= 4187;
    } else {
        fighter->body[fighter->power_form][10].scale.y -= 1.0f;
        fighter->face[fighter->power_form][5].scale.y -= 1.0f;
        fighter->face[fighter->power_form][6].scale.y -= 1.0f;
        fighter->face[fighter->power_form][7].scale.y -= 1.0f;
        fighter->extra[fighter->power_form][0].scale.y -= 0.099999994f;
        fighter->extra[fighter->power_form][0].scale.z -= 0.099999994f;
        fighter->extra[fighter->power_form][0].rot.x -= 4187;
    }
    if (fighter->timer++ == 50) {
        fighter->step2++;
    }
}

static void jack_sp1_p5(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (fighter->key_flags) {
        fighter->step2++;
    }
}

static void jack_sp1_p6(Fighter *fighter)
{
    pl_end_action_choose_state(fighter);
}

/* Kind 1: stretched arm, on the ground. */
static void jack_sp1_dispatch(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        jack_sp1_p0(fighter);
        break;
    case 1:
        jack_sp1_p1(fighter);
        break;
    case 2:
        jack_sp1_p2(fighter);
        break;
    case 3:
        jack_sp1_p3(fighter);
        break;
    case 4:
        jack_sp1_p4(fighter);
        break;
    case 5:
        jack_sp1_p5(fighter);
        break;
    case 6:
        jack_sp1_p6(fighter);
        break;
    }
}

/* Kind 2: pays 240 gauge, turns to the opponent and chooses the low or the high kick. */
static void jack_sp2_p0(Fighter *fighter)
{
    float dx, dy, dz;
    int angle;

    if ((fighter->power_gauge -= 240.0f) < 0)
        fighter->power_gauge = 0;
    fighter->vel.x = fighter->vel.y = fighter->vel.z = 0.0f;
    fighter->acc.x = fighter->acc.y = fighter->acc.z = 0.0f;
    dx = fighter->opponent->pos.x - fighter->pos.x;
    dy = fighter->opponent->pos.y - fighter->pos.y;
    dz = fighter->opponent->pos.z - fighter->pos.z;
    if (dx == 0.0f)
        dx = 1.0e-6f;
    if (dy == 0.0f)
        dy = 1.0e-6f;
    if (dz == 0.0f)
        dz = 1.0e-6f;
    angle = math_atan_angle16(-dz / dx);
    if (dx < 0.0f)
        angle += ANGLE_180;
    angle += ANGLE_90;
    angle = (unsigned short)angle;
    fighter->rot.y = angle;
    angle = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
    if (dy < 0.0f)
        angle += ANGLE_180;
    angle += ANGLE_90;
    angle = (unsigned short)angle;
    if (angle > ANGLE_180 || angle < 0x1555) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 98);
        fighter->count_a = 0;
    } else {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 101);
        fighter->count_a = 1;
    }
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->timer = 0;
    fighter->step2++;
}

/* Waits for the start of the kick, then spawns its trail. */
static void jack_sp2_p1(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (!fighter->count_a) {
        if (fighter->timer++ == 7)
            goto spawn;
    } else {
        if (fighter->timer++ == 6) {
        spawn:
            fx_spawn_on_player_part(fighter->slot, 0, 13, 0, 60, 0, &k_jack_sp2_p1_fx_from,
                                    &k_jack_sp2_p1_fx_to);
            fx_spawn_jack_short_flash(fighter, 0);
            fighter->step2++;
        }
    }
}

/* Stretches the leg. */
static void jack_sp2_p2(Fighter *fighter)
{
    pl_step_motion(fighter);
    fighter->body[fighter->power_form][13].scale.y += 1.0f;
    fighter->face[fighter->power_form][19].scale.y += 1.0f;
    if (!fighter->count_a) {
        if (fighter->timer++ == 17)
            fighter->step2++;
    } else {
        if (fighter->timer++ == 12)
            fighter->step2++;
    }
}

/* Pulls it back. */
static void jack_sp2_p3(Fighter *fighter)
{
    pl_step_motion(fighter);
    fighter->body[fighter->power_form][13].scale.y -= 1.0f;
    fighter->face[fighter->power_form][19].scale.y -= 1.0f;
    if (!fighter->count_a) {
        if (fighter->timer++ == 27)
            fighter->step2++;
    } else {
        if (fighter->timer++ == 18)
            fighter->step2++;
    }
}

static void jack_sp2_p4(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (fighter->key_flags) {
        fighter->step2++;
    }
}

static void jack_sp2_p5(Fighter *fighter)
{
    pl_end_action_choose_state(fighter);
}

/* Kind 2: stretched leg, on the ground. */
static void jack_sp2_dispatch(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        jack_sp2_p0(fighter);
        break;
    case 1:
        jack_sp2_p1(fighter);
        break;
    case 2:
        jack_sp2_p2(fighter);
        break;
    case 3:
        jack_sp2_p3(fighter);
        break;
    case 4:
        jack_sp2_p4(fighter);
        break;
    case 5:
        jack_sp2_p5(fighter);
        break;
    }
}

/* Kind 3: like kind 1 in the air, always with arm B; the angle only chooses the motion. */
static void jack_sp3_p0(Fighter *fighter)
{
    float dx, dy, dz;
    int angle;

    if ((fighter->power_gauge -= 240.0f) < 0)
        fighter->power_gauge = 0;
    fighter->vel.x = fighter->vel.y = fighter->vel.z = 0.0f;
    fighter->acc.x = fighter->acc.y = fighter->acc.z = 0.0f;
    dx = fighter->opponent->pos.x - fighter->pos.x;
    dy = fighter->opponent->pos.y - fighter->pos.y;
    dz = fighter->opponent->pos.z - fighter->pos.z;
    if (dx == 0.0f)
        dx = 1.0e-6f;
    if (dy == 0.0f)
        dy = 1.0e-6f;
    if (dz == 0.0f)
        dz = 1.0e-6f;
    angle = math_atan_angle16(-dz / dx);
    if (dx < 0.0f)
        angle += ANGLE_180;
    fighter->rot.y = (unsigned short)(angle + ANGLE_90);
    angle = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
    if (dy < 0.0f)
        angle += ANGLE_180;
    angle += ANGLE_90;
    angle = (unsigned short)angle;
    if (angle < ANGLE_180 || angle > 0xf555) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 97);
        fx_spawn_jack_blade_glint((GameObject *)fighter, 1);
    } else {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 102);
        fx_spawn_jack_blade_glint((GameObject *)fighter, 1);
    }
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->timer = 0;
    fighter->step2++;
}

static void jack_sp3_p1(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (fighter->timer++ == 10) {
        fighter->step2++;
    }
}

/* Stretches arm B for 10 frames. */
static void jack_sp3_p2(Fighter *fighter)
{
    pl_step_motion(fighter);
    fighter->body[fighter->power_form][10].scale.y += 1.0f;
    fighter->face[fighter->power_form][5].scale.y += 1.0f;
    fighter->face[fighter->power_form][6].scale.y += 1.0f;
    fighter->face[fighter->power_form][7].scale.y += 1.0f;
    fighter->extra[fighter->power_form][0].scale.y += 0.099999994f;
    fighter->extra[fighter->power_form][0].scale.z += 0.099999994f;
    fighter->extra[fighter->power_form][0].rot.x -= 4187;
    if (fighter->timer++ == 20) {
        fighter->step2++;
    }
}

/* Holds it for 20 frames. */
static void jack_sp3_p3(Fighter *fighter)
{
    pl_step_motion(fighter);
    fighter->extra[fighter->power_form][0].rot.x += 4187;
    if (fighter->timer++ == 40) {
        fighter->step2++;
    }
}

/* Pulls it back for 10 frames. */
static void jack_sp3_p4(Fighter *fighter)
{
    pl_step_motion(fighter);
    fighter->body[fighter->power_form][10].scale.y -= 1.0f;
    fighter->face[fighter->power_form][5].scale.y -= 1.0f;
    fighter->face[fighter->power_form][6].scale.y -= 1.0f;
    fighter->face[fighter->power_form][7].scale.y -= 1.0f;
    fighter->extra[fighter->power_form][0].scale.y -= 0.099999994f;
    fighter->extra[fighter->power_form][0].scale.z -= 0.099999994f;
    fighter->extra[fighter->power_form][0].rot.x -= 4187;
    if (fighter->timer++ == 50) {
        fighter->step2++;
    }
}

static void jack_sp3_p5(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (fighter->key_flags) {
        fighter->step2++;
    }
}

static void jack_sp3_p6(Fighter *fighter)
{
    pl_end_action_choose_state(fighter);
}

/* Kind 3: stretched arm, in the air. */
static void jack_sp3_dispatch(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        jack_sp3_p0(fighter);
        break;
    case 1:
        jack_sp3_p1(fighter);
        break;
    case 2:
        jack_sp3_p2(fighter);
        break;
    case 3:
        jack_sp3_p3(fighter);
        break;
    case 4:
        jack_sp3_p4(fighter);
        break;
    case 5:
        jack_sp3_p5(fighter);
        break;
    case 6:
        jack_sp3_p6(fighter);
        break;
    }
}

/* Kind 4: like kind 2 in the air. */
static void jack_sp4_p0(Fighter *fighter)
{
    float dx, dy, dz;
    int angle;

    if ((fighter->power_gauge -= 240.0f) < 0)
        fighter->power_gauge = 0;
    fighter->vel.x = fighter->vel.y = fighter->vel.z = 0.0f;
    fighter->acc.x = fighter->acc.y = fighter->acc.z = 0.0f;
    dx = fighter->opponent->pos.x - fighter->pos.x;
    dy = fighter->opponent->pos.y - fighter->pos.y;
    dz = fighter->opponent->pos.z - fighter->pos.z;
    if (dx == 0.0f)
        dx = 1.0e-6f;
    if (dy == 0.0f)
        dy = 1.0e-6f;
    if (dz == 0.0f)
        dz = 1.0e-6f;
    angle = math_atan_angle16(-dz / dx);
    if (dx < 0.0f)
        angle += ANGLE_180;
    fighter->rot.y = (unsigned short)(angle + ANGLE_90);
    angle = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
    if (dy < 0.0f)
        angle += ANGLE_180;
    angle += ANGLE_90;
    angle = (unsigned short)angle;
    if (angle < ANGLE_180 || angle > 0xf555) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 99);
    } else {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 103);
    }
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->timer = 0;
    fighter->step2++;
}

static void jack_sp4_p1(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (fighter->timer++ == 14) {
        fx_spawn_on_player_part(fighter->slot, 0, 16, 0, 60, 0, &k_jack_sp4_p1_fx_from,
                                &k_jack_sp4_p1_fx_to);
        fx_spawn_jack_short_flash(fighter, 1);
        fighter->step2++;
    }
}

/* Stretches the leg for 8 frames. */
static void jack_sp4_p2(Fighter *fighter)
{
    pl_step_motion(fighter);
    fighter->body[fighter->power_form][16].scale.y += 1.0f;
    fighter->face[fighter->power_form][21].scale.y += 1.0f;
    if (fighter->timer++ == 22) {
        fighter->step2++;
    }
}

/* Pulls it back for 8 frames. */
static void jack_sp4_p3(Fighter *fighter)
{
    pl_step_motion(fighter);
    fighter->body[fighter->power_form][16].scale.y -= 1.0f;
    fighter->face[fighter->power_form][21].scale.y -= 1.0f;
    if (fighter->timer++ == 30) {
        fighter->step2++;
    }
}

static void jack_sp4_p4(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (fighter->key_flags) {
        fighter->step2++;
    }
}

static void jack_sp4_p5(Fighter *fighter)
{
    pl_end_action_choose_state(fighter);
}

/* Kind 4: stretched leg, in the air. */
static void jack_sp4_dispatch(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        jack_sp4_p0(fighter);
        break;
    case 1:
        jack_sp4_p1(fighter);
        break;
    case 2:
        jack_sp4_p2(fighter);
        break;
    case 3:
        jack_sp4_p3(fighter);
        break;
    case 4:
        jack_sp4_p4(fighter);
        break;
    case 5:
        jack_sp4_p5(fighter);
        break;
    }
}

/* jack_dead1_p0 to p7: an older version of the spin with fixed waits. Nothing calls it. */
void jack_dead1_p0(Fighter *fighter)
{
    fighter->vel.x = fighter->vel.y = fighter->vel.z = 0.0f;
    fighter->acc.x = fighter->acc.y = fighter->acc.z = 0.0f;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 105);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    pl_start_hit_freeze(fighter, 0);
    fx_spawn_jack_model_row(fighter, 0);
    fighter->timer = 40;
    fighter->step2++;
}

void jack_dead1_p1(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (--fighter->timer == 0) {
        fighter->body[fighter->power_form][6].scale.y = 3.0f;
        fighter->body[fighter->power_form][7].scale.y = 3.0f;
        fighter->face[fighter->power_form][0].scale.y = 3.0f;
        fighter->face[fighter->power_form][1].scale.y = 3.0f;
        fighter->face[fighter->power_form][2].scale.y = 3.0f;
        fighter->body[fighter->power_form][10].scale.y = 3.0f;
        fighter->body[fighter->power_form][11].scale.y = 3.0f;
        fighter->face[fighter->power_form][5].scale.y = 3.0f;
        fighter->face[fighter->power_form][6].scale.y = 3.0f;
        fighter->face[fighter->power_form][7].scale.y = 3.0f;
        fx_spawn_on_player_part(fighter->slot, 0, 7, 1, 300, 100, &k_jack_dead1_p1_fx_from,
                                &k_jack_dead1_p1_fx_to);
        fx_spawn_on_player_part(fighter->slot, 0, 11, 1, 300, 100, &k_jack_dead1_p1_fx_from,
                                &k_jack_dead1_p1_fx_to);
        fighter->timer = 12;
        fighter->step2++;
    }
}

void jack_dead1_p2(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (--fighter->timer == 0) {
        fighter->timer = 12;
        fighter->step2++;
    }
}

void jack_dead1_p3(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (--fighter->timer == 0) {
        fighter->timer = 12;
        fighter->step2++;
    }
}

void jack_dead1_p4(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (--fighter->timer == 0) {
        fighter->timer = 12;
        fighter->step2++;
    }
}

void jack_dead1_p5(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (--fighter->timer == 0) {
        fighter->timer = 12;
        fighter->step2++;
    }
}

void jack_dead1_p6(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags) {
        fighter->step2++;
    }
}

void jack_dead1_p7(Fighter *fighter)
{
    pl_end_action_choose_state(fighter);
}

/* Kind 6: starts the throw motion. */
static void jack_sp6_p0(Fighter *fighter)
{
    fighter->vel.x = fighter->vel.y = fighter->vel.z = 0.0f;
    fighter->acc.x = fighter->acc.y = fighter->acc.z = 0.0f;
    if (((unsigned int)fighter->held) & BTN_DIRS) {
    }
    pl_start_motion(fighter, MOT_BANK_ATTACK, 104);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->timer = 0;
    fighter->step2++;
}

/* Freezes the game at frame 20, then throws two blades every 6 frames from 54 to 96, always turned to the
   opponent. */
static void jack_sp6_p1(Fighter *fighter)
{
    fighter->rot.y = pl_angle_to_opponent(fighter);
    fighter->timer++;
    if (fighter->timer == 20) {
        pl_start_hit_freeze(fighter, 0);
    }
    if (fighter->timer == 54 || fighter->timer == 60 || fighter->timer == 66 ||
        fighter->timer == 72 || fighter->timer == 78 || fighter->timer == 84 ||
        fighter->timer == 90 || fighter->timer == 96) {
        fx_spawn_jack_projectile(fighter, (fighter->timer - 54) / 3);
        fx_spawn_jack_projectile(fighter, (fighter->timer - 54) / 3 + 1);
    }
    pl_step_motion(fighter);
    if (fighter->key_flags) {
        fighter->step2++;
    }
}

static void jack_sp6_p2(Fighter *fighter)
{
    pl_end_action_choose_state(fighter);
}

/* Kind 6: blade volley, on the ground. */
static void jack_sp6_dispatch(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        jack_sp6_p0(fighter);
        break;
    case 1:
        jack_sp6_p1(fighter);
        break;
    case 2:
        jack_sp6_p2(fighter);
        break;
    }
}

/* jack_dead2_p0 to p7: a combo in which arms and legs pulse, 10 frames longer and 10 shorter, through three
   motions. Nothing calls it. */
void jack_dead2_p0(Fighter *fighter)
{
    pl_start_hit_freeze(fighter, 0);
    fighter->vel.x = fighter->vel.y = fighter->vel.z = 0.0f;
    fighter->acc.x = fighter->acc.y = fighter->acc.z = 0.0f;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 14);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->timer = 10;
    fighter->step2++;
}

void jack_dead2_p1(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    fighter->body[fighter->power_form][6].scale.y += 0.5f;
    fighter->body[fighter->power_form][7].scale.y += 0.5f;
    fighter->body[fighter->power_form][10].scale.y += 0.5f;
    fighter->body[fighter->power_form][11].scale.y += 0.5f;
    fighter->body[fighter->power_form][13].scale.y += 0.5f;
    fighter->body[fighter->power_form][14].scale.y += 0.5f;
    fighter->body[fighter->power_form][16].scale.y += 0.5f;
    fighter->body[fighter->power_form][17].scale.y += 0.5f;
    if (--fighter->timer == 0) {
        fighter->timer = 10;
        fighter->step2++;
    }
}

void jack_dead2_p2(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    fighter->body[fighter->power_form][6].scale.y -= 0.5f;
    fighter->body[fighter->power_form][7].scale.y -= 0.5f;
    fighter->body[fighter->power_form][10].scale.y -= 0.5f;
    fighter->body[fighter->power_form][11].scale.y -= 0.5f;
    fighter->body[fighter->power_form][13].scale.y -= 0.5f;
    fighter->body[fighter->power_form][14].scale.y -= 0.5f;
    fighter->body[fighter->power_form][16].scale.y -= 0.5f;
    fighter->body[fighter->power_form][17].scale.y -= 0.5f;
    if (--fighter->timer == 0) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 54);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->timer = 10;
        fighter->step2++;
    }
}

void jack_dead2_p3(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    fighter->body[fighter->power_form][6].scale.y += 0.5f;
    fighter->body[fighter->power_form][7].scale.y += 0.5f;
    fighter->body[fighter->power_form][10].scale.y += 0.5f;
    fighter->body[fighter->power_form][11].scale.y += 0.5f;
    fighter->body[fighter->power_form][13].scale.y += 0.5f;
    fighter->body[fighter->power_form][14].scale.y += 0.5f;
    fighter->body[fighter->power_form][16].scale.y += 0.5f;
    fighter->body[fighter->power_form][17].scale.y += 0.5f;
    if (--fighter->timer == 0) {
        fighter->timer = 10;
        fighter->step2++;
    }
}

void jack_dead2_p4(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    fighter->body[fighter->power_form][6].scale.y -= 0.5f;
    fighter->body[fighter->power_form][7].scale.y -= 0.5f;
    fighter->body[fighter->power_form][10].scale.y -= 0.5f;
    fighter->body[fighter->power_form][11].scale.y -= 0.5f;
    fighter->body[fighter->power_form][13].scale.y -= 0.5f;
    fighter->body[fighter->power_form][14].scale.y -= 0.5f;
    fighter->body[fighter->power_form][16].scale.y -= 0.5f;
    fighter->body[fighter->power_form][17].scale.y -= 0.5f;
    if (--fighter->timer == 0) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 49);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->timer = 10;
        fighter->step2++;
    }
}

void jack_dead2_p5(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    fighter->body[fighter->power_form][6].scale.y += 0.5f;
    fighter->body[fighter->power_form][7].scale.y += 0.5f;
    fighter->body[fighter->power_form][10].scale.y += 0.5f;
    fighter->body[fighter->power_form][11].scale.y += 0.5f;
    fighter->body[fighter->power_form][13].scale.y += 0.5f;
    fighter->body[fighter->power_form][14].scale.y += 0.5f;
    fighter->body[fighter->power_form][16].scale.y += 0.5f;
    fighter->body[fighter->power_form][17].scale.y += 0.5f;
    if (--fighter->timer == 0) {
        fighter->timer = 10;
        fighter->step2++;
    }
}

void jack_dead2_p6(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    fighter->body[fighter->power_form][6].scale.y -= 0.5f;
    fighter->body[fighter->power_form][7].scale.y -= 0.5f;
    fighter->body[fighter->power_form][10].scale.y -= 0.5f;
    fighter->body[fighter->power_form][11].scale.y -= 0.5f;
    fighter->body[fighter->power_form][13].scale.y -= 0.5f;
    fighter->body[fighter->power_form][14].scale.y -= 0.5f;
    fighter->body[fighter->power_form][16].scale.y -= 0.5f;
    fighter->body[fighter->power_form][17].scale.y -= 0.5f;
    if (--fighter->timer == 0) {
        fighter->timer = 10;
        fighter->step2++;
    }
}

void jack_dead2_p7(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (fighter->key_flags) {
        pl_end_action_choose_state(fighter);
    }
}

/* Kind 8: freezes the game and starts the throw motion. */
static void jack_sp8_p0(Fighter *fighter)
{
    pl_start_hit_freeze(fighter, 0);
    fighter->vel.x = fighter->vel.y = fighter->vel.z = 0.0f;
    fighter->acc.x = fighter->acc.y = fighter->acc.z = 0.0f;
    if (((unsigned int)fighter->held) & BTN_DIRS) {
    }
    pl_start_motion(fighter, MOT_BANK_ATTACK, 109);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->timer = 0;
    fighter->step2++;
}

/* The volley of kind 6 with the projectiles for the air. */
static void jack_sp8_p1(Fighter *fighter)
{
    fighter->rot.y = pl_angle_to_opponent(fighter);
    fighter->timer++;
    if (fighter->timer == 54 || fighter->timer == 60 || fighter->timer == 66 ||
        fighter->timer == 72 || fighter->timer == 78 || fighter->timer == 84 ||
        fighter->timer == 90 || fighter->timer == 96) {
        fx_spawn_jack_projectile_alt(fighter, (fighter->timer - 54) / 3);
        fx_spawn_jack_projectile_alt(fighter, (fighter->timer - 54) / 3 + 1);
    }
    pl_step_motion(fighter);
    if (fighter->key_flags) {
        fighter->step2++;
    }
}

static void jack_sp8_p2(Fighter *fighter)
{
    pl_end_action_choose_state(fighter);
}

/* Kind 8: blade volley, in the air. */
static void jack_sp8_dispatch(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        jack_sp8_p0(fighter);
        break;
    case 1:
        jack_sp8_p1(fighter);
        break;
    case 2:
        jack_sp8_p2(fighter);
        break;
    }
}

/* Kinds 5 and 7: starts the wind-up. */
static void jack_sp5_p0(Fighter *fighter)
{
    fighter->vel.x = fighter->vel.y = fighter->vel.z = 0.0f;
    fighter->acc.x = fighter->acc.y = fighter->acc.z = 0.0f;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 106);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fx_spawn_jack_model_row(fighter, 0);
    fighter->timer = 0;
    fighter->step2++;
}

/* After the wind-up: triples the length of both arms and begins to rise. The game freezes at frame 4. */
static void jack_sp5_p1(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 107);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->body[fighter->power_form][6].scale.y = 3.0f;
        fighter->body[fighter->power_form][7].scale.y = 3.0f;
        fighter->face[fighter->power_form][0].scale.y = 3.0f;
        fighter->face[fighter->power_form][1].scale.y = 3.0f;
        fighter->face[fighter->power_form][2].scale.y = 3.0f;
        fighter->body[fighter->power_form][10].scale.y = 3.0f;
        fighter->body[fighter->power_form][11].scale.y = 3.0f;
        fighter->face[fighter->power_form][5].scale.y = 3.0f;
        fighter->face[fighter->power_form][6].scale.y = 3.0f;
        fighter->face[fighter->power_form][7].scale.y = 3.0f;
        fx_spawn_on_player_part(fighter->slot, 0, 7, 1, 300, 98, &k_jack_sp5_p1_fx_from,
                                &k_jack_sp5_p1_fx_to);
        fx_spawn_on_player_part(fighter->slot, 0, 11, 1, 300, 98, &k_jack_sp5_p1_fx_from,
                                &k_jack_sp5_p1_fx_to);
        fighter->vel.y = 0.0f;
        fighter->acc.y = 0.099999994f;
        fighter->timer = 120;
        fighter->count_a = 0;
        fighter->step2++;
    }
    if (++fighter->timer == 4) {
        pl_start_hit_freeze(fighter, 0);
    }
}

/* Spins for 120 frames, one degree per frame faster up to 37, and can hit again every 8 frames. The last hit uses
   record 122. */
static void jack_sp5_p2(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (++fighter->count_a > 37) {
        fighter->count_a = 37;
    }
    fighter->rot.y += (int)((float)fighter->count_a * ANGLE_TURN / DEGREES_TURN);
    if (fighter->timer % 8 == 0) {
        obj_set_record_char((GameObject *)fighter, 121);
    }
    if (--fighter->timer == 0) {
        obj_set_record_char((GameObject *)fighter, 122);
        fighter->body[fighter->power_form][6].scale.y = 1.0f;
        fighter->body[fighter->power_form][7].scale.y = 1.0f;
        fighter->face[fighter->power_form][0].scale.y = 1.0f;
        fighter->face[fighter->power_form][1].scale.y = 1.0f;
        fighter->face[fighter->power_form][2].scale.y = 1.0f;
        fighter->body[fighter->power_form][10].scale.y = 1.0f;
        fighter->body[fighter->power_form][11].scale.y = 1.0f;
        fighter->face[fighter->power_form][5].scale.y = 1.0f;
        fighter->face[fighter->power_form][6].scale.y = 1.0f;
        fighter->face[fighter->power_form][7].scale.y = 1.0f;
        fighter->vel.y = 0.0f;
        fighter->acc.y = -1.5f;
        fighter->timer = 37;
        fighter->count_b = 17;
        fighter->step2++;
    }
}

/* Falls while the spin slows down; from frame 18 on he cannot be hit. */
static void jack_sp5_p3(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (--fighter->count_b < 0) {
        fighter->hit_on[0] = 1;
    }
    if (--fighter->count_a < 0) {
        fighter->count_a = 0;
    }
    fighter->rot.y += (int)((float)fighter->count_a * ANGLE_TURN / DEGREES_TURN);
    if (--fighter->timer == 0) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 108);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step2++;
        fighter->step2++;
    }
}

/* Waits for the end of the landing motion. (Never entered: phase 3 adds 2 to the step.) */
static void jack_sp5_p4(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags) {
        fighter->step2++;
    }
}

static void jack_sp5_p5(Fighter *fighter)
{
    pl_end_action_choose_state(fighter);
}

/* Kinds 5 and 7: the spin. */
static void jack_sp5_dispatch(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        jack_sp5_p0(fighter);
        break;
    case 1:
        jack_sp5_p1(fighter);
        break;
    case 2:
        jack_sp5_p2(fighter);
        break;
    case 3:
        jack_sp5_p3(fighter);
        break;
    case 4:
        jack_sp5_p4(fighter);
        break;
    case 5:
        jack_sp5_p5(fighter);
        break;
    }
}
