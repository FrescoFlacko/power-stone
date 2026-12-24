/* @unit 0c067bcc-0c068d3a -extra=a=400 -macsave=1 */
/* Falcon: normal attack effects and the power attacks of state 11. Kinds 1 and 3 are one attack on the ground and
   in the air, and so are 2 and 4 (the whirl), 5 and 7 (the shots) and 6 and 8 (the homing flight). */
#define OWN_snd_play_floor_land_se
#define OWN_fx_spawn_effect_at_point
#define OWN_fx_spawn_on_player_part
#define OWN_g_cam_yaw16
#define OWN_g_frame_counter
#define OWN_g_players
#define OWN_hit_find_contact_direction
#define OWN_math_cos_angle16
#define OWN_math_sin_angle16
#define OWN_obj_set_record_char
#define OWN_pl_get_hit_count_of_opponent
#define OWN_pl_landed
#define OWN_pl_start_hit_freeze
#define OWN_pl_start_motion
#define OWN_pl_step_motion
#define OWN_snd_play_char_voice
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    signed char v[22];
} FxTable;
typedef struct {
    short frame;
    short limit;
} SpinStep;
typedef struct {
    SpinStep v[6];
} SpinTable;
typedef struct {
    char mat0[0x2C0];
    char mat11[0xDC0 - 0x2C0];
} Form;
typedef struct Player Player;
struct Player {
    char p0[3];
    signed char slot; /* 0x003 */
    signed char chara; /* 0x004 */
    char p5[0xA - 0x5];
    signed char step; /* 0x00A */
    signed char step2; /* 0x00B */
    char pc[0xF - 0xC];
    signed char f0f; /* 0x00F */
    char p10[0x1C - 0x10];
    Player *opponent; /* 0x01C */
    Vec3 pos; /* 0x020 */
    Rot3 rot; /* 0x02C */
    Vec3 vel; /* 0x038 */
    Vec3 acc; /* 0x044 */
    char p50[0xEC - 0x50];
    short timer; /* 0x0EC */
    short count_a; /* 0x0EE */
    short count_b; /* 0x0F0 */
    short count_c; /* 0x0F2 */
    char pf4[0x101 - 0xF4];
    signed char hit_a; /* 0x101 */
    char p102[0x274 - 0x102];
    float ground_contact; /* 0x274 */
    char p278[0x27C - 0x278];
    signed char surface_type; /* 0x27C */
    char p27d[0x2D4 - 0x27D];
    float ground_height; /* 0x2D4 */
    char p2d8[0x2DC - 0x2D8];
    int held; /* 0x2DC */
    char p2e0[0x300 - 0x2E0];
    Form forms[2]; /* 0x300 */
    char p1e80[0x710B - 0x1E80];
    signed char effect_flag_b; /* 0x710B */
    signed char effect_flag_c; /* 0x710C */
    char p710d[0x719E - 0x710D];
    unsigned short motion_frame; /* 0x719E */
    char p71a0[0x71A5 - 0x71A0];
    unsigned char motion_id; /* 0x71A5 */
    char p71a6[0x71A8 - 0x71A6];
    signed char motion_dirty_a; /* 0x71A8 */
    signed char motion_dirty_b; /* 0x71A9 */
    signed char key_flags; /* 0x71AA */
    char p71ab[0x71BC - 0x71AB];
    signed char ground_mode; /* 0x71BC */
    char p71bd[0x71F1 - 0x71BD];
    signed char power_form; /* 0x71F1 */
    char p71f2[0x71F4 - 0x71F2];
    short power_gauge; /* 0x71F4 */
    char p71f6[0x7223 - 0x71F6];
    signed char attack_kind; /* 0x7223 */
    char p7224[0x7238 - 0x7224];
    signed char move_slot; /* 0x7238 */
    char p7239[0x7248 - 0x7239];
    int target_yaw; /* 0x7248 */
    char p724c[0x72D0 - 0x724C];
};

extern Fighter g_players[2];
extern short g_cam_yaw16;
extern int g_frame_counter;
extern FxTable g14ee60;
extern FxTable g14ee76;
extern FxTable g14ee8c;
extern SpinTable k_falcon_attack24_spin_steps;

extern void fx_spawn_on_player_part(int, int, int, int, int, int, Vec3 *, Vec3 *);
extern void fx_spawn_effect_at_point(int id, Vec3 *pos);
extern signed char pl_try_cancel_into_special(Fighter *, int);
extern void pl_start_motion(Player *p, char bank, int id);
extern signed char pl_step_motion(Fighter *);
extern void snd_play_char_voice(Fighter *, int);
extern void fx_spawn_falcon_atk57(Player *p, int k);
extern signed char pl_is_attack_button_pressed(Player *p, int mask);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern signed char hit_find_contact_direction(Fighter *);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern void pl_start_hit_freeze(void *, int);
extern void obj_set_record_char(GameObject *, int);
extern char pl_get_hit_count_of_opponent(void *);
extern void fx_spawn_falcon_attack68_burst(Player *p, int k);
extern signed char pl_landed(Fighter *, float);
extern void snd_play_floor_land_se(int side, int k);

void pl_falcon_attack_kind24(Player *p);
void pl_falcon_attack_kind13(Player *p);
void pl_falcon_attack_kind57(Player *p);
void pl_falcon_attack_kind68(Player *p);

/* Update of a normal attack: spawns a trail on one of four joints at the frame the move slot gives (three tables:
   frame, argument, joint), then plays the motion to its end. */
void pl_falcon_spawn_timed_fx(Player *fighter)
{
    signed char frame[22];
    signed char arg[22];
    signed char kind[22];
    signed char *frames;
    signed char *args;
    signed char *kinds;

    frames = frame;
    *(FxTable *)&frame = g14ee60;
    args = arg;
    *(FxTable *)&arg = g14ee76;
    kinds = kind;
    *(FxTable *)&kind = g14ee8c;

    if (frames[fighter->move_slot] > 0)
        if (++fighter->count_b == frames[fighter->move_slot]) {
            switch (kinds[fighter->move_slot]) {
            case 0:
                fx_spawn_on_player_part((int)fighter->slot, 0, 8, 0, args[fighter->move_slot],
                                        (fighter, 67), &g3368f8, &g336904);
                break;
            case 1:
                fx_spawn_on_player_part((int)fighter->slot, 0, 14, 0, args[fighter->move_slot],
                                        (fighter, 67), &g336910, &g33691c);
                break;
            case 2:
                fx_spawn_on_player_part((int)fighter->slot, 0, 12, 0, args[fighter->move_slot],
                                        (fighter, 67), &g3368f8, &g336904);
                break;
            case 3:
                fx_spawn_on_player_part((int)fighter->slot, 0, 17, 0, args[fighter->move_slot],
                                        (fighter, 67), &g3368f8, &g336904);
                break;
            }
        }
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->key_flags) {
        pl_end_action_choose_state((Fighter *)fighter);
    }
}

/* State 11: runs the power attack of attack_kind. */
void pl_falcon_attack_dispatch(Player *fighter)
{
    switch (fighter->attack_kind) {
    case POWER_ATTACK_GROUND_X:
    case POWER_ATTACK_AIR_X:
        pl_falcon_attack_kind13(fighter);
        break;
    case POWER_ATTACK_GROUND_Y:
    case POWER_ATTACK_AIR_Y:
        pl_falcon_attack_kind24(fighter);
        break;
    case POWER_CHORD_GROUND_X:
    case POWER_CHORD_AIR_X:
        pl_falcon_attack_kind57(fighter);
        break;
    case POWER_CHORD_GROUND_Y:
    case POWER_CHORD_AIR_Y:
        pl_falcon_attack_kind68(fighter);
        break;
    }
}

/* Raises dust under the whirl, 100 to 300 units away, on seven frames out of eight. */
void pl_falcon_attack_kind24_phase0(Player *fighter)
{
    Vec3 pos;
    float radius;

    if (g_frame_counter & 7) {
        radius = (float)((unsigned int)(math_rand_float() * RAND_SPAN) % 200) + 100.0f;
        pos.x = fighter->pos.x + math_cos_angle16(-fighter->rot.y + HEADING_BASE) * radius;
        pos.z = fighter->pos.z + math_sin_angle16(-fighter->rot.y + HEADING_BASE) * radius;
        pos.y = fighter->ground_height;
        fx_spawn_effect_at_point(fighter->slot, &pos);
    }
}

/* Falcon power attacks 2 and 4: spends gauge and starts the whirl */
void pl_falcon_attack_kind24_start(Player *fighter)
{
    if ((fighter->power_gauge -= 240.0f) < 0) {
        fighter->power_gauge = 0;
    }
    pl_start_motion(fighter, MOT_BANK_ATTACK, 96);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    if (fighter->attack_kind == 0) {
        fighter->vel.x = math_cos_angle16(-fighter->rot.y + HEADING_BASE) * 15.0f;
        fighter->vel.z = math_sin_angle16(-fighter->rot.y + HEADING_BASE) * 15.0f;
        fighter->acc.x = -(math_cos_angle16(-fighter->rot.y + HEADING_BASE) * 1.5f);
        fighter->acc.z = -(math_sin_angle16(-fighter->rot.y + HEADING_BASE) * 1.5f);
    } else {
        fighter->vel.x = fighter->vel.z = fighter->acc.x = fighter->acc.z = 0.0f;
    }
    fighter->vel.y = fighter->acc.y = 0.0f;
    fighter->target_yaw = ANGLE_20;
    fx_spawn_falcon_whirl((GameObject *)fighter, 0);
    fx_spawn_falcon_whirl((GameObject *)fighter, 1);
    fighter->rot.y = pl_angle_to_opponent((Fighter *)fighter);
    snd_play_char_voice((Fighter *)fighter, 24);
    snd_play_char_voice((Fighter *)fighter, 49);
    fighter->step++;
}

/* Slides toward the opponent during the start motion, then takes off with two whirl effects. */
void pl_falcon_attack_kind24_phase1(Player *fighter)
{
    fighter->rot.y = pl_angle_to_opponent((Fighter *)fighter);
    fighter->pos.x += fighter->vel.x;
    fighter->pos.z += fighter->vel.z;
    fighter->vel.x += fighter->acc.x;
    fighter->vel.z += fighter->acc.z;
    if (pl_step_motion((Fighter *)fighter)) {
        fighter->vel.y = 7.0f;
        fighter->acc.y = -1.0f;
        fighter->vel.x = fighter->vel.z = fighter->acc.x = fighter->acc.z = 0.0f;
        fighter->timer = 0;
        fighter->count_a = 0;
        fighter->count_b = 0;
        fighter->ground_mode = GROUND_AIR;
        fx_spawn_falcon_whirl((GameObject *)fighter, 2);
        fx_spawn_falcon_whirl((GameObject *)fighter, 2);
        fighter->step++;
    }
}

/* Rises and spins 5 degrees per frame faster every 10 frames. The number of Y presses (counted in timer by the
   frame hook) decides how many turns follow, 240 gauge for the long version. Ends with the final hit record. */
void pl_falcon_attack_kind24_phase2(Player *fighter)
{
    short step_table[12];
    short *steps = step_table;
    short i;

    *(SpinTable *)&step_table = k_falcon_attack24_spin_steps;
    pl_apply_velocity((Fighter *)fighter);
    fighter->rot.y = (fighter->rot.y + *(short *)&fighter->target_yaw) & ANGLE_MASK;
    pl_falcon_attack_kind24_phase0(fighter);
    if (++fighter->count_a >= 10) {
        fighter->count_a = 0;
        fighter->count_b++;
        fighter->target_yaw += ANGLE_5;
        if (fighter->count_b <= 2) {
            obj_set_record_char((GameObject *)fighter, 114);
        } else {
            for (i = 0; i < 5; i++) {
                if (steps[i * 2] > fighter->timer) {
                    break;
                }
            }
            if (fighter->count_b <= steps[i * 2 + 1]) {
                obj_set_record_char((GameObject *)fighter, 114);
                if (i == 2) {
                    if ((fighter->power_gauge -= 240.0f) < 0) {
                        fighter->power_gauge = 0;
                    }
                }
            } else {
                obj_set_record_char((GameObject *)fighter, 120);
                fighter->acc.y = -1.19999993f;
                fighter->timer = 0;
                fighter->step++;
            }
        }
    }
}

/* Spins slower while falling, turns to the opponent on landing. A throw command can cancel it. */
void pl_falcon_attack_kind24_phase3(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    fighter->hit_a = 0;
    fighter->rot.y = (fighter->rot.y + *(short *)&fighter->target_yaw) & ANGLE_MASK;
    if (!(fighter->target_yaw & ANGLE_180)) {
        fighter->target_yaw -= ANGLE_2;
    }
    if (fighter->vel.y < 0.0f && pl_landed((Fighter *)fighter, 0.0f)) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 97);
        fighter->rot.y = pl_angle_to_opponent((Fighter *)fighter);
        fighter->step++;
        return;
    }
    fighter->pos.y += fighter->vel.y;
    fighter->vel.y += fighter->acc.y;
    if (pl_try_cancel_into_special((Fighter *)fighter, 1)) {
    }
}

/* Shared last step: waits for the motion. */
void pl_falcon_wait_anim_end(Player *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        pl_end_action_choose_state((Fighter *)fighter);
    }
}

/* Power attack 2 and 4: the rising whirl. */
void pl_falcon_attack_kind24(Player *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_falcon_attack_kind24_start(fighter);
        break;
    case 1:
        pl_falcon_attack_kind24_phase1(fighter);
        break;
    case 2:
        pl_falcon_attack_kind24_phase2(fighter);
        break;
    case 3:
        pl_falcon_attack_kind24_phase3(fighter);
        break;
    case 4:
        pl_falcon_wait_anim_end(fighter);
        break;
    }
}

/* Falcon power attacks 1 and 3, phase 0: spends gauge and starts */
void pl_falcon_attack_kind13_phase0(Player *fighter)
{
    if ((fighter->power_gauge -= 240.0f) < 0) {
        fighter->power_gauge = 0;
    }
    if (fighter->attack_kind != POWER_ATTACK_AIR_X) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 98);
    } else {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 99);
    }
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    if (fighter->held & BTN_DIRS) {
        fighter->timer = 18;
        fighter->count_a = 0;
        fighter->step = 2;
    } else {
        fighter->timer = 18;
        fighter->step++;
    }
}

/* First shot, when the timer runs out. */
void pl_falcon_attack_kind13_phase1(Player *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        pl_end_action_choose_state((Fighter *)fighter);
        return;
    }
    if (--fighter->timer == 0) {
        snd_play_char_voice((Fighter *)fighter, 25);
        snd_play_char_voice((Fighter *)fighter, 50);
        fx_spawn_falcon_atk57(fighter, 3);
        if (fighter->attack_kind != POWER_ATTACK_AIR_X) {
            fx_spawn_falcon_shot((GameObject *)fighter, 2);
        } else {
            fx_spawn_falcon_shot((GameObject *)fighter, 3);
        }
    }
}

/* Next shot. The stick turns Falcon by up to 2 degrees per frame. */
void pl_falcon_attack_kind13_phase2(Player *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        pl_end_action_choose_state((Fighter *)fighter);
        return;
    }
    if (fighter->held & BTN_DIRS) {
        fighter->target_yaw =
            (pl_stick_dir_angle((Fighter *)fighter) + g_cam_yaw16 - fighter->rot.y) & ANGLE_MASK;
        if (fighter->target_yaw & ANGLE_SIGN) {
            fighter->target_yaw |= ANGLE_SIGN_EXT;
        }
        if (fighter->target_yaw > ANGLE_2 || fighter->target_yaw < -ANGLE_2) {
            if (fighter->target_yaw > 0) {
                fighter->target_yaw = ANGLE_2;
            } else {
                fighter->target_yaw = -ANGLE_2;
            }
            fighter->rot.y = (fighter->rot.y + *(short *)&fighter->target_yaw) & ANGLE_MASK;
        }
    }
    if (--fighter->timer == 0) {
        snd_play_char_voice((Fighter *)fighter, 25);
        snd_play_char_voice((Fighter *)fighter, 50);
        fx_spawn_falcon_atk57(fighter, 3);
        fx_spawn_falcon_shot((GameObject *)fighter,
                             fighter->attack_kind == POWER_ATTACK_AIR_X ? 1 : 0);
        if (fighter->count_a) {
            if ((fighter->power_gauge -= 240.0f) < 0) {
                fighter->power_gauge = 0;
            }
        }
        fighter->count_a++;
    } else if (fighter->timer < 0 && fighter->count_a < 3) {
        if (fighter->power_gauge > 0 && pl_is_attack_button_pressed(fighter, BTN_X)) {
            if (fighter->attack_kind != POWER_ATTACK_AIR_X) {
                pl_start_motion(fighter, MOT_BANK_ATTACK, 98);
            } else {
                pl_start_motion(fighter, MOT_BANK_ATTACK, 99);
            }
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            fighter->timer = 18;
        }
    }
}

/* Power attack 1 and 3. */
void pl_falcon_attack_kind13(Player *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_falcon_attack_kind13_phase0(fighter);
        break;
    case 1:
        pl_falcon_attack_kind13_phase1(fighter);
        break;
    case 2:
        pl_falcon_attack_kind13_phase2(fighter);
        break;
    }
}

/* Falcon power attacks 6 and 8: tests if the target was passed */
signed char pl_falcon_attack_kind68_check_passed_target(Player *fighter)
{
    Vec3 to_opponent;
    Vec3 heading;
    float dist;
    float dot;

    math_vec3_sub(&to_opponent, &fighter->opponent->pos, &fighter->pos);
    dist = 350.0f;
    if (fighter->timer <= 0) {
        dist = 700.0f;
    }
    if (math_vec3_length(&to_opponent) < dist) {
        return 0;
    }
    math_vec3_normalize_fast(&to_opponent);
    heading.x = math_sin_angle16(fighter->rot.y) * math_cos_angle16(fighter->rot.x);
    heading.z = math_cos_angle16(fighter->rot.y) * math_cos_angle16(fighter->rot.x);
    heading.y = -math_sin_angle16(fighter->rot.x);
    math_vec3_normalize_fast(&heading);
    dot = math_vec3_dot(&heading, &to_opponent);
    if (dot <= 0.0f) {
        return 1;
    }
    return 0;
}

/* Turns Falcon away from a touched wall or floor */
signed char pl_falcon_bounce_off_contact(Player *fighter)
{
    signed char dir;

    if ((dir = hit_find_contact_direction((Fighter *)fighter)) != 0) {
        if (dir != 8) {
            fighter->rot.y = (dir - 4) * ANGLE_90;
        }
        return 1;
    }
    if (fighter->ground_contact) {
        fighter->rot.x = ~fighter->rot.x;
    }
    return 0;
}

/* Points the flight at a joint of the opponent, at 40 units per frame, in yaw and pitch. After a hit on the last
   boss (f0f) it turns away first. */
void pl_falcon_aim_at_target(Player *fighter)
{
    Vec3 rel;
    Player *owner;
    int angle;

    fighter->rot.y = pl_angle_to_opponent((Fighter *)fighter);
    if (fighter->opponent->chara == CHARA_VALGAS_BOSS) {
        thunk_math_mat_get_translate((Joint *)((owner = (Player *)(&g_players[1 - fighter->slot]))
                                                   ->forms[owner->power_form]
                                                   .mat11),
                                     &rel);
    } else {
        thunk_math_mat_get_translate((Joint *)((owner = (Player *)(&g_players[1 - fighter->slot]))
                                                   ->forms[owner->power_form]
                                                   .mat0),
                                     &rel);
    }
    if (fighter->f0f) {
        fighter->rot.y = (fighter->rot.y + ANGLE_180) & ANGLE_MASK;
    }
    fighter->f0f = 0;
    rel.x -= fighter->pos.x;
    rel.y -= fighter->pos.y;
    rel.z -= fighter->pos.z;
    if (!rel.y) {
        rel.y = 9.99999975e-06f;
    }
    angle = math_atan_angle16(math_signed_sqrt(rel.x * rel.x + rel.z * rel.z) / rel.y);
    if (rel.y < 0.0f) {
        angle += ANGLE_180;
    }
    fighter->rot.x = angle - ANGLE_90;
    fighter->vel.x = math_cos_angle16(HEADING_BASE - fighter->rot.y) * 40.0f;
    fighter->vel.z = math_sin_angle16(HEADING_BASE - fighter->rot.y) * 40.0f;
    fighter->vel.y = -(math_cos_angle16(HEADING_BASE - fighter->rot.x) * 40.0f);
}

void pl_falcon_attack_kind68_phase0(Player *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 101);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->step++;
}

/* At frame 30 of the start motion: freeze, voice, and the flight begins with 120 frames to live. */
void pl_falcon_attack_kind68_phase1(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    if (fighter->motion_frame == 29) {
        pl_start_hit_freeze(fighter, 0);
    }
    if (fighter->motion_frame >= 30) {
        fx_spawn_falcon_atk68_ring((Fighter *)fighter, 0);
        snd_play_char_voice((Fighter *)fighter, 27);
        snd_play_char_voice((Fighter *)fighter, 48);
        pl_start_motion(fighter, MOT_BANK_ATTACK, 100);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->f0f = 0;
        pl_falcon_aim_at_target(fighter);
        fighter->timer = 120;
        fighter->count_a = 10;
        fighter->count_b = 0;
        fighter->step++;
        obj_set_record_char((GameObject *)fighter, 117);
        fighter->count_c = 3600;
    }
}

/* Flies in a straight line. Every hit takes the next, stronger record, up to four. When it touches something or
   passes the opponent it either bounces off and aims again, or gives up and hops back once the time or the round
   is over. */
void pl_falcon_attack_kind68_phase2(Player *fighter)
{
    Player *target;
    signed char hit;

    pl_step_motion((Fighter *)fighter);
    fighter->count_a--;
    fighter->timer--;
    if (pl_get_hit_count_of_opponent(fighter)) {
        if (++fighter->count_b > 4) {
            fighter->count_b = 4;
        } else {
            obj_set_record_char((GameObject *)fighter,
                                k_falcon_attack68_record_chars[fighter->count_b]);
        }
    }
    if ((target = (Player *)pl_find_opponent_in_target_list((Fighter *)fighter)) != 0) {
        fighter->f0f = 0;
        if (target->chara == CHARA_VALGAS_BOSS) {
            fighter->f0f = 1;
        }
    }
    if ((signed char)(hit_find_contact_direction((Fighter *)fighter) && fighter->count_a <= 0) ||
        ((hit = pl_falcon_attack_kind68_check_passed_target(fighter)) && fighter->count_a <= 0) ||
        (fighter->count_b == 4 && fighter->f0f)) {
        if (fighter->timer > 0 && game_is_battle_active()) {
            fx_spawn_falcon_attack68_burst(fighter, 0);
            fighter->count_a = 10;
            pl_start_motion(fighter, MOT_BANK_ATTACK, 159);
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            fighter->pos.y -= 75.0f;
            fighter->step++;
            return;
        } else {
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_WALL_BUMP);
            fighter->timer = 9;
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            fighter->vel.x = -(math_cos_angle16(-fighter->rot.y + HEADING_BASE) * 6.0f);
            fighter->vel.z = -(math_sin_angle16(-fighter->rot.y + HEADING_BASE) * 6.0f);
            fighter->vel.y = 15.0f;
            fighter->acc.y = -1.2249999f;
            fighter->acc.x = fighter->acc.z = 0.0f;
            fighter->rot.x = 0;
            fighter->step = 4;
        }
    }
    pl_apply_velocity((Fighter *)fighter);
}

/* After the bounce motion: aims again and returns to phase 2. */
void pl_falcon_attack_kind68_phase3(Player *fighter)
{
    fighter->timer--;
    if (pl_step_motion((Fighter *)fighter)) {
        pl_falcon_aim_at_target(fighter);
        pl_apply_velocity((Fighter *)fighter);
        fighter->step = 2;
        fighter->count_b = 0;
        obj_set_record_char((GameObject *)fighter, 117);
        snd_play_char_voice((Fighter *)fighter, 48);
        pl_start_motion(fighter, MOT_BANK_ATTACK, 100);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    }
}

/* Hop back: waits for the motion, at most 9 frames. */
void pl_falcon_attack_kind68_phase4(Player *fighter)
{
    if (pl_step_motion((Fighter *)fighter) || --fighter->timer == 0) {
        fighter->step++;
        fighter->timer = 20;
    }
}

/* Falls until it lands, at most 20 frames. */
void pl_falcon_attack_kind68_phase5(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    if ((fighter->vel.y < 0.0f && pl_landed((Fighter *)fighter, 0.0f)) || --fighter->timer == 0) {
        pl_end_action_choose_state((Fighter *)fighter);
        return;
    }
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
}

/* Power drive 6 and 8: flies at the opponent again and again. */
void pl_falcon_attack_kind68(Player *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_falcon_attack_kind68_phase0(fighter);
        break;
    case 1:
        pl_falcon_attack_kind68_phase1(fighter);
        break;
    case 2:
        pl_falcon_attack_kind68_phase2(fighter);
        break;
    case 3:
        pl_falcon_attack_kind68_phase3(fighter);
        break;
    case 4:
        pl_falcon_attack_kind68_phase4(fighter);
        break;
    case 5:
        pl_falcon_attack_kind68_phase5(fighter);
        break;
    }
}

/* Starts the motion and two start effects. */
void pl_falcon_attack_kind57_phase0(Player *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 101);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    snd_play_char_voice((Fighter *)fighter, 26);
    fx_spawn_08((GameObject *)fighter, 0);
    fx_spawn_falcon_atk57(fighter, 0);
    fx_spawn_falcon_atk57(fighter, 1);
    snd_play_char_voice((Fighter *)fighter, 51);
    fighter->step++;
}

/* Freezes the game at frame 65 and fires at frame 75. */
void pl_falcon_attack_kind57_phase1(Player *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        pl_end_action_choose_state((Fighter *)fighter);
        return;
    }
    if (fighter->motion_frame == 65) {
        pl_start_hit_freeze(fighter, 0);
    }
    if (fighter->motion_frame == 75) {
        fighter->timer = 50;
        fighter->count_a = 0;
        if (fighter->attack_kind != POWER_CHORD_AIR_Y) {
            fx_spawn_08((GameObject *)fighter, 1);
        } else {
            fx_spawn_08((GameObject *)fighter, 2);
        }
        snd_play_char_voice((Fighter *)fighter, 50);
    }
}

/* Power drive 5 and 7: one salvo. */
void pl_falcon_attack_kind57(Player *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_falcon_attack_kind57_phase0(fighter);
        break;
    case 1:
        pl_falcon_attack_kind57_phase1(fighter);
        break;
    }
}

/* Result pose: starts one of four motions of bank 3 by step2 and holds it. (It is state 21; the function name is
   older than the state numbers.) */
void pl_falcon_state11_update(Player *fighter)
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
        pl_step_motion((Fighter *)fighter);
        break;
    }
}

/* Entrance: step2 chooses the motion. */
void pl_falcon_state12_phase0(Player *fighter)
{
    if (fighter->step2) {
        pl_start_motion(fighter, MOT_BANK_SCENE, MOT_ENTRANCE_A);
        fighter->effect_flag_b = 2;
        fighter->effect_flag_c = 2;
    } else {
        pl_start_motion(fighter, MOT_BANK_SCENE, MOT_ENTRANCE_B);
    }
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->step++;
}

/* Entrance: waits for the end; version 1 has three footsteps. */
void pl_falcon_state12_phase1(Player *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        pl_end_action_choose_state((Fighter *)fighter);
    }
    if (fighter->motion_id == 1) {
        switch (fighter->motion_frame) {
        case 42:
        case 74:
        case 108:
            snd_play_floor_land_se(fighter->slot, fighter->surface_type);
            break;
        }
    }
}

/* Entrance. (It is state 22, not 12.) */
void pl_falcon_state12_update(Player *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_falcon_state12_phase0(fighter);
        break;
    case 1:
        pl_falcon_state12_phase1(fighter);
        break;
    }
}
