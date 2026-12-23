/* @unit 0c067bcc-0c068d3a -extra=a=400 -macsave=1 */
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
    signed char id; /* 0x003 */
    signed char kind; /* 0x004 */
    char p5[0xA - 0x5];
    signed char phase; /* 0x00A */
    signed char sub; /* 0x00B */
    char pc[0xF - 0xC];
    signed char f0f; /* 0x00F */
    char p10[0x1C - 0x10];
    Player *target; /* 0x01C */
    Vec3 pos; /* 0x020 */
    Rot3 rot; /* 0x02C */
    Vec3 vel; /* 0x038 */
    Vec3 acc; /* 0x044 */
    char p50[0xEC - 0x50];
    short fec; /* 0x0EC */
    short fee; /* 0x0EE */
    short ff0; /* 0x0F0 */
    short ff2; /* 0x0F2 */
    char pf4[0x101 - 0xF4];
    signed char f101; /* 0x101 */
    char p102[0x274 - 0x102];
    float f274; /* 0x274 */
    char p278[0x27C - 0x278];
    signed char f27c; /* 0x27C */
    char p27d[0x2D4 - 0x27D];
    float f2d4; /* 0x2D4 */
    char p2d8[0x2DC - 0x2D8];
    int f2dc; /* 0x2DC */
    char p2e0[0x300 - 0x2E0];
    Form forms[2]; /* 0x300 */
    char p1e80[0x710B - 0x1E80];
    signed char f710b; /* 0x710B */
    signed char f710c; /* 0x710C */
    char p710d[0x719E - 0x710D];
    unsigned short frame; /* 0x719E */
    char p71a0[0x71A5 - 0x71A0];
    unsigned char f71a5; /* 0x71A5 */
    char p71a6[0x71A8 - 0x71A6];
    signed char f71a8; /* 0x71A8 */
    signed char f71a9; /* 0x71A9 */
    signed char f71aa; /* 0x71AA */
    char p71ab[0x71BC - 0x71AB];
    signed char f71bc; /* 0x71BC */
    char p71bd[0x71F1 - 0x71BD];
    signed char f71f1; /* 0x71F1 */
    char p71f2[0x71F4 - 0x71F2];
    short f71f4; /* 0x71F4 */
    char p71f6[0x7223 - 0x71F6];
    signed char f7223; /* 0x7223 */
    char p7224[0x7238 - 0x7224];
    signed char f7238; /* 0x7238 */
    char p7239[0x7248 - 0x7239];
    int f7248; /* 0x7248 */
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

void pl_falcon_spawn_timed_fx(Player *p)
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

    if (frames[p->f7238] > 0)
        if (++p->ff0 == frames[p->f7238]) {
            switch (kinds[p->f7238]) {
            case 0:
                fx_spawn_on_player_part((int)p->id, 0, 8, 0, args[p->f7238], (p, 67), &g3368f8,
                                        &g336904);
                break;
            case 1:
                fx_spawn_on_player_part((int)p->id, 0, 14, 0, args[p->f7238], (p, 67), &g336910,
                                        &g33691c);
                break;
            case 2:
                fx_spawn_on_player_part((int)p->id, 0, 12, 0, args[p->f7238], (p, 67), &g3368f8,
                                        &g336904);
                break;
            case 3:
                fx_spawn_on_player_part((int)p->id, 0, 17, 0, args[p->f7238], (p, 67), &g3368f8,
                                        &g336904);
                break;
            }
        }
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->f71aa) {
        pl_end_action_choose_state((Fighter *)p);
    }
}

void pl_falcon_attack_dispatch(Player *p)
{
    switch (p->f7223) {
    case 1:
    case 3:
        pl_falcon_attack_kind13(p);
        break;
    case 2:
    case 4:
        pl_falcon_attack_kind24(p);
        break;
    case 5:
    case 7:
        pl_falcon_attack_kind57(p);
        break;
    case 6:
    case 8:
        pl_falcon_attack_kind68(p);
        break;
    }
}

void pl_falcon_attack_kind24_phase0(Player *p)
{
    Vec3 pos;
    float r;

    if (g_frame_counter & 7) {
        r = (float)((unsigned int)(math_rand_float() * 255.0f) % 200) + 100.0f;
        pos.x = p->pos.x + math_cos_angle16(-p->rot.y + 0x14000) * r;
        pos.z = p->pos.z + math_sin_angle16(-p->rot.y + 0x14000) * r;
        pos.y = p->f2d4;
        fx_spawn_effect_at_point(p->id, &pos);
    }
}

void pl_falcon_attack_kind24_start(Player *p)
{
    if ((p->f71f4 -= 240.0f) < 0) {
        p->f71f4 = 0;
    }
    pl_start_motion(p, 1, 96);
    p->f71a8 = p->f71a9 = 1;
    if (p->f7223 == 0) {
        p->vel.x = math_cos_angle16(-p->rot.y + 0x14000) * 15.0f;
        p->vel.z = math_sin_angle16(-p->rot.y + 0x14000) * 15.0f;
        p->acc.x = -(math_cos_angle16(-p->rot.y + 0x14000) * 1.5f);
        p->acc.z = -(math_sin_angle16(-p->rot.y + 0x14000) * 1.5f);
    } else {
        p->vel.x = p->vel.z = p->acc.x = p->acc.z = 0.0f;
    }
    p->vel.y = p->acc.y = 0.0f;
    p->f7248 = 3640;
    fx_spawn_falcon_whirl((GameObject *)p, 0);
    fx_spawn_falcon_whirl((GameObject *)p, 1);
    p->rot.y = pl_angle_to_opponent((Fighter *)p);
    snd_play_char_voice((Fighter *)p, 24);
    snd_play_char_voice((Fighter *)p, 49);
    p->phase++;
}

void pl_falcon_attack_kind24_phase1(Player *p)
{
    p->rot.y = pl_angle_to_opponent((Fighter *)p);
    p->pos.x += p->vel.x;
    p->pos.z += p->vel.z;
    p->vel.x += p->acc.x;
    p->vel.z += p->acc.z;
    if (pl_step_motion((Fighter *)p)) {
        p->vel.y = 7.0f;
        p->acc.y = -1.0f;
        p->vel.x = p->vel.z = p->acc.x = p->acc.z = 0.0f;
        p->fec = 0;
        p->fee = 0;
        p->ff0 = 0;
        p->f71bc = 2;
        fx_spawn_falcon_whirl((GameObject *)p, 2);
        fx_spawn_falcon_whirl((GameObject *)p, 2);
        p->phase++;
    }
}

void pl_falcon_attack_kind24_phase2(Player *p)
{
    short t[12];
    short *steps = t;
    short i;

    *(SpinTable *)&t = k_falcon_attack24_spin_steps;
    pl_apply_velocity((Fighter *)p);
    p->rot.y = (p->rot.y + *(short *)&p->f7248) & 0xFFFF;
    pl_falcon_attack_kind24_phase0(p);
    if (++p->fee >= 10) {
        p->fee = 0;
        p->ff0++;
        p->f7248 += 910;
        if (p->ff0 <= 2) {
            obj_set_record_char((GameObject *)p, 114);
        } else {
            for (i = 0; i < 5; i++) {
                if (steps[i * 2] > p->fec) {
                    break;
                }
            }
            if (p->ff0 <= steps[i * 2 + 1]) {
                obj_set_record_char((GameObject *)p, 114);
                if (i == 2) {
                    if ((p->f71f4 -= 240.0f) < 0) {
                        p->f71f4 = 0;
                    }
                }
            } else {
                obj_set_record_char((GameObject *)p, 120);
                p->acc.y = -1.19999993f;
                p->fec = 0;
                p->phase++;
            }
        }
    }
}

void pl_falcon_attack_kind24_phase3(Player *p)
{
    pl_step_motion((Fighter *)p);
    p->f101 = 0;
    p->rot.y = (p->rot.y + *(short *)&p->f7248) & 0xFFFF;
    if (!(p->f7248 & 0x8000)) {
        p->f7248 -= 364;
    }
    if (p->vel.y < 0.0f && pl_landed((Fighter *)p, 0.0f)) {
        pl_start_motion(p, 1, 97);
        p->rot.y = pl_angle_to_opponent((Fighter *)p);
        p->phase++;
        return;
    }
    p->pos.y += p->vel.y;
    p->vel.y += p->acc.y;
    if (pl_try_cancel_into_special((Fighter *)p, 1)) {
    }
}

void pl_falcon_wait_anim_end(Player *p)
{
    if (pl_step_motion((Fighter *)p)) {
        pl_end_action_choose_state((Fighter *)p);
    }
}

void pl_falcon_attack_kind24(Player *p)
{
    switch (p->phase) {
    case 0:
        pl_falcon_attack_kind24_start(p);
        break;
    case 1:
        pl_falcon_attack_kind24_phase1(p);
        break;
    case 2:
        pl_falcon_attack_kind24_phase2(p);
        break;
    case 3:
        pl_falcon_attack_kind24_phase3(p);
        break;
    case 4:
        pl_falcon_wait_anim_end(p);
        break;
    }
}

void pl_falcon_attack_kind13_phase0(Player *p)
{
    if ((p->f71f4 -= 240.0f) < 0) {
        p->f71f4 = 0;
    }
    if (p->f7223 != 3) {
        pl_start_motion(p, 1, 98);
    } else {
        pl_start_motion(p, 1, 99);
    }
    p->f71a8 = p->f71a9 = 1;
    if (p->f2dc & 0xF0) {
        p->fec = 18;
        p->fee = 0;
        p->phase = 2;
    } else {
        p->fec = 18;
        p->phase++;
    }
}

void pl_falcon_attack_kind13_phase1(Player *p)
{
    if (pl_step_motion((Fighter *)p)) {
        pl_end_action_choose_state((Fighter *)p);
        return;
    }
    if (--p->fec == 0) {
        snd_play_char_voice((Fighter *)p, 25);
        snd_play_char_voice((Fighter *)p, 50);
        fx_spawn_falcon_atk57(p, 3);
        if (p->f7223 != 3) {
            fx_spawn_falcon_shot((GameObject *)p, 2);
        } else {
            fx_spawn_falcon_shot((GameObject *)p, 3);
        }
    }
}

void pl_falcon_attack_kind13_phase2(Player *p)
{
    if (pl_step_motion((Fighter *)p)) {
        pl_end_action_choose_state((Fighter *)p);
        return;
    }
    if (p->f2dc & 0xF0) {
        p->f7248 = (pl_stick_dir_angle((Fighter *)p) + g_cam_yaw16 - p->rot.y) & 0xFFFF;
        if (p->f7248 & 0x8000) {
            p->f7248 |= 0xFFFF0000;
        }
        if (p->f7248 > 364 || p->f7248 < -364) {
            if (p->f7248 > 0) {
                p->f7248 = 364;
            } else {
                p->f7248 = -364;
            }
            p->rot.y = (p->rot.y + *(short *)&p->f7248) & 0xFFFF;
        }
    }
    if (--p->fec == 0) {
        snd_play_char_voice((Fighter *)p, 25);
        snd_play_char_voice((Fighter *)p, 50);
        fx_spawn_falcon_atk57(p, 3);
        fx_spawn_falcon_shot((GameObject *)p, p->f7223 == 3 ? 1 : 0);
        if (p->fee) {
            if ((p->f71f4 -= 240.0f) < 0) {
                p->f71f4 = 0;
            }
        }
        p->fee++;
    } else if (p->fec < 0 && p->fee < 3) {
        if (p->f71f4 > 0 && pl_is_attack_button_pressed(p, 0x400)) {
            if (p->f7223 != 3) {
                pl_start_motion(p, 1, 98);
            } else {
                pl_start_motion(p, 1, 99);
            }
            p->f71a8 = p->f71a9 = 1;
            p->fec = 18;
        }
    }
}

void pl_falcon_attack_kind13(Player *p)
{
    switch (p->phase) {
    case 0:
        pl_falcon_attack_kind13_phase0(p);
        break;
    case 1:
        pl_falcon_attack_kind13_phase1(p);
        break;
    case 2:
        pl_falcon_attack_kind13_phase2(p);
        break;
    }
}

signed char pl_falcon_attack_kind68_check_passed_target(Player *p)
{
    Vec3 d;
    Vec3 v;
    float dist;
    float dot;

    math_vec3_sub(&d, &p->target->pos, &p->pos);
    dist = 350.0f;
    if (p->fec <= 0) {
        dist = 700.0f;
    }
    if (math_vec3_length(&d) < dist) {
        return 0;
    }
    math_vec3_normalize_fast(&d);
    v.x = math_sin_angle16(p->rot.y) * math_cos_angle16(p->rot.x);
    v.z = math_cos_angle16(p->rot.y) * math_cos_angle16(p->rot.x);
    v.y = -math_sin_angle16(p->rot.x);
    math_vec3_normalize_fast(&v);
    dot = math_vec3_dot(&v, &d);
    if (dot <= 0.0f) {
        return 1;
    }
    return 0;
}

signed char pl_falcon_bounce_off_contact(Player *p)
{
    signed char dir;

    if ((dir = hit_find_contact_direction((Fighter *)p)) != 0) {
        if (dir != 8) {
            p->rot.y = (dir - 4) * 0x4000;
        }
        return 1;
    }
    if (p->f274) {
        p->rot.x = ~p->rot.x;
    }
    return 0;
}

void pl_falcon_aim_at_target(Player *p)
{
    Vec3 rel;
    Player *q;
    int ang;

    p->rot.y = pl_angle_to_opponent((Fighter *)p);
    if (p->target->kind == 10) {
        thunk_math_mat_get_translate(
            (Joint *)((q = (Player *)(&g_players[1 - p->id]))->forms[q->f71f1].mat11), &rel);
    } else {
        thunk_math_mat_get_translate(
            (Joint *)((q = (Player *)(&g_players[1 - p->id]))->forms[q->f71f1].mat0), &rel);
    }
    if (p->f0f) {
        p->rot.y = (p->rot.y + 0x8000) & 0xFFFF;
    }
    p->f0f = 0;
    rel.x -= p->pos.x;
    rel.y -= p->pos.y;
    rel.z -= p->pos.z;
    if (!rel.y) {
        rel.y = 9.99999975e-06f;
    }
    ang = math_atan_angle16(math_signed_sqrt(rel.x * rel.x + rel.z * rel.z) / rel.y);
    if (rel.y < 0.0f) {
        ang += 0x8000;
    }
    p->rot.x = ang - 0x4000;
    p->vel.x = math_cos_angle16(0x14000 - p->rot.y) * 40.0f;
    p->vel.z = math_sin_angle16(0x14000 - p->rot.y) * 40.0f;
    p->vel.y = -(math_cos_angle16(0x14000 - p->rot.x) * 40.0f);
}

void pl_falcon_attack_kind68_phase0(Player *p)
{
    pl_start_motion(p, 1, 101);
    p->f71a8 = p->f71a9 = 1;
    p->phase++;
}

void pl_falcon_attack_kind68_phase1(Player *p)
{
    pl_step_motion((Fighter *)p);
    if (p->frame == 29) {
        pl_start_hit_freeze(p, 0);
    }
    if (p->frame >= 30) {
        fx_spawn_falcon_atk68_ring((Fighter *)p, 0);
        snd_play_char_voice((Fighter *)p, 27);
        snd_play_char_voice((Fighter *)p, 48);
        pl_start_motion(p, 1, 100);
        p->f71a8 = p->f71a9 = 1;
        p->f0f = 0;
        pl_falcon_aim_at_target(p);
        p->fec = 120;
        p->fee = 10;
        p->ff0 = 0;
        p->phase++;
        obj_set_record_char((GameObject *)p, 117);
        p->ff2 = 3600;
    }
}

void pl_falcon_attack_kind68_phase2(Player *p)
{
    Player *q;
    signed char hit;

    pl_step_motion((Fighter *)p);
    p->fee--;
    p->fec--;
    if (pl_get_hit_count_of_opponent(p)) {
        if (++p->ff0 > 4) {
            p->ff0 = 4;
        } else {
            obj_set_record_char((GameObject *)p, k_falcon_attack68_record_chars[p->ff0]);
        }
    }
    if ((q = (Player *)pl_find_opponent_in_target_list((Fighter *)p)) != 0) {
        p->f0f = 0;
        if (q->kind == 10) {
            p->f0f = 1;
        }
    }
    if ((signed char)(hit_find_contact_direction((Fighter *)p) && p->fee <= 0) ||
        ((hit = pl_falcon_attack_kind68_check_passed_target(p)) && p->fee <= 0) || (p->ff0 == 4 && p->f0f)) {
        if (p->fec > 0 && game_is_battle_active()) {
            fx_spawn_falcon_attack68_burst(p, 0);
            p->fee = 10;
            pl_start_motion(p, 1, 159);
            p->f71a8 = p->f71a9 = 1;
            p->pos.y -= 75.0f;
            p->phase++;
            return;
        } else {
            pl_start_motion(p, 2, 205);
            p->fec = 9;
            p->f71a8 = p->f71a9 = 1;
            p->vel.x = -(math_cos_angle16(-p->rot.y + 0x14000) * 6.0f);
            p->vel.z = -(math_sin_angle16(-p->rot.y + 0x14000) * 6.0f);
            p->vel.y = 15.0f;
            p->acc.y = -1.2249999f;
            p->acc.x = p->acc.z = 0.0f;
            p->rot.x = 0;
            p->phase = 4;
        }
    }
    pl_apply_velocity((Fighter *)p);
}

void pl_falcon_attack_kind68_phase3(Player *p)
{
    p->fec--;
    if (pl_step_motion((Fighter *)p)) {
        pl_falcon_aim_at_target(p);
        pl_apply_velocity((Fighter *)p);
        p->phase = 2;
        p->ff0 = 0;
        obj_set_record_char((GameObject *)p, 117);
        snd_play_char_voice((Fighter *)p, 48);
        pl_start_motion(p, 1, 100);
        p->f71a8 = p->f71a9 = 1;
    }
}

void pl_falcon_attack_kind68_phase4(Player *p)
{
    if (pl_step_motion((Fighter *)p) || --p->fec == 0) {
        p->phase++;
        p->fec = 20;
    }
}

void pl_falcon_attack_kind68_phase5(Player *p)
{
    pl_step_motion((Fighter *)p);
    if ((p->vel.y < 0.0f && pl_landed((Fighter *)p, 0.0f)) || --p->fec == 0) {
        pl_end_action_choose_state((Fighter *)p);
        return;
    }
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
}

void pl_falcon_attack_kind68(Player *p)
{
    switch (p->phase) {
    case 0:
        pl_falcon_attack_kind68_phase0(p);
        break;
    case 1:
        pl_falcon_attack_kind68_phase1(p);
        break;
    case 2:
        pl_falcon_attack_kind68_phase2(p);
        break;
    case 3:
        pl_falcon_attack_kind68_phase3(p);
        break;
    case 4:
        pl_falcon_attack_kind68_phase4(p);
        break;
    case 5:
        pl_falcon_attack_kind68_phase5(p);
        break;
    }
}

void pl_falcon_attack_kind57_phase0(Player *p)
{
    pl_start_motion(p, 1, 101);
    p->f71a8 = p->f71a9 = 1;
    snd_play_char_voice((Fighter *)p, 26);
    fx_spawn_08((GameObject *)p, 0);
    fx_spawn_falcon_atk57(p, 0);
    fx_spawn_falcon_atk57(p, 1);
    snd_play_char_voice((Fighter *)p, 51);
    p->phase++;
}

void pl_falcon_attack_kind57_phase1(Player *p)
{
    if (pl_step_motion((Fighter *)p)) {
        pl_end_action_choose_state((Fighter *)p);
        return;
    }
    if (p->frame == 65) {
        pl_start_hit_freeze(p, 0);
    }
    if (p->frame == 75) {
        p->fec = 50;
        p->fee = 0;
        if (p->f7223 != 8) {
            fx_spawn_08((GameObject *)p, 1);
        } else {
            fx_spawn_08((GameObject *)p, 2);
        }
        snd_play_char_voice((Fighter *)p, 50);
    }
}

void pl_falcon_attack_kind57(Player *p)
{
    switch (p->phase) {
    case 0:
        pl_falcon_attack_kind57_phase0(p);
        break;
    case 1:
        pl_falcon_attack_kind57_phase1(p);
        break;
    }
}

void pl_falcon_state11_update(Player *p)
{
    switch (p->phase) {
    case 0:
        switch (p->sub) {
        case 0:
            pl_start_motion(p, 3, 2);
            break;
        case 1:
            pl_start_motion(p, 3, 3);
            break;
        case 2:
            pl_start_motion(p, 3, 5);
            break;
        case 3:
            pl_start_motion(p, 3, 6);
            break;
        }
        p->f71a8 = p->f71a9 = 1;
        p->phase++;
        break;
    case 1:
        pl_step_motion((Fighter *)p);
        break;
    }
}

void pl_falcon_state12_phase0(Player *p)
{
    if (p->sub) {
        pl_start_motion(p, 3, 0);
        p->f710b = 2;
        p->f710c = 2;
    } else {
        pl_start_motion(p, 3, 1);
    }
    p->f71a8 = p->f71a9 = 1;
    p->phase++;
}

void pl_falcon_state12_phase1(Player *p)
{
    if (pl_step_motion((Fighter *)p)) {
        pl_end_action_choose_state((Fighter *)p);
    }
    if (p->f71a5 == 1) {
        switch (p->frame) {
        case 42:
        case 74:
        case 108:
            snd_play_floor_land_se(p->id, p->f27c);
            break;
        }
    }
}

void pl_falcon_state12_update(Player *p)
{
    switch (p->phase) {
    case 0:
        pl_falcon_state12_phase0(p);
        break;
    case 1:
        pl_falcon_state12_phase1(p);
        break;
    }
}
