/* @unit 0c085df8-0c08669c -macsave=1 -extra=a=400 */
#define OWN_g_cam_yaw16
#define OWN_g_players
#define OWN_hit_probe_step_by_velocity
#define OWN_math_cos_angle16
#define OWN_math_sin_angle16
#define OWN_pl_angle_to_target_pos
#define OWN_pl_start_hit_freeze
#define OWN_pl_start_motion
#define OWN_pl_step_motion
#define OWN_snd_play_char_voice
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"


typedef struct {
    Joint part[20];
} PlForm;

typedef struct {
    char pad0[0x20];
    Vec3 pos;
    char pad2c[0x308 - 0x2c];
    char f308;
} FxObj;

typedef struct {
    int f0;
    int f4;
    FxObj *obj;
} PlWork;


typedef struct Player {
    char pad0[0x3 - 0x0];
    char slot;
    char pad4[0xb - 0x4];
    char phase;
    char padc[0x20 - 0xc];
    Vec3 pos;
    int rot_x;
    int angle;
    int rot_z;
    Vec3 vel;
    Vec3 acc;
    char pad50[0xec - 0x50];
    short fec;
    short fee;
    short ff0;
    short ff2;
    char padf4[0x2dc - 0xf4];
    int f2dc;
    char pad2e0[0x300 - 0x2e0];
    PlForm form[2];
    Joint parts[91];
    char pad5d10[0x710b - 0x5d10];
    char f710b;
    char f710c;
    char pad710d[0x719e - 0x710d];
    unsigned short f719e;
    char pad71a0[0x71a8 - 0x71a0];
    char f71a8;
    char f71a9;
    char f71aa;
    char pad71ab[0x71bc - 0x71ab];
    char f71bc;
    char pad71bd[0x71f1 - 0x71bd];
    char f71f1;
    char pad71f2[0x71f4 - 0x71f2];
    short f71f4;
    char pad71f6[0x721d - 0x71f6];
    char f721d;
    char pad721e[0x7223 - 0x721e];
    char f7223;
    char pad7224[0x7243 - 0x7224];
    char f7243;
    char pad7244[0x7248 - 0x7244];
    int f7248;
    char pad724c[0x7254 - 0x724c];
    float f7254;
    char pad7258[0x72bc - 0x7258];
    PlWork f72bc;
    char pad72c8[0x72d0 - 0x72c8];
} Player;

extern signed char pl_step_motion(Fighter *);
extern void pl_start_motion(Fighter *, int, int);
extern void pl_start_hit_freeze(void *, int);
extern void snd_play_char_voice(Fighter *, int);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern int pl_angle_to_target_pos(void *);
extern short g_cam_yaw16;
extern void pl_kraken_step_shot_salvo(void *, int);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern char hit_probe_step_by_velocity(void *, float, void *);
extern void *fx_spawn_kraken_hook(void *, int);
extern void fx_spawn_kraken_spin_rings(void *, char);

void pl_kraken_attack_kind4_phase1(Player *p);
void pl_kraken_attack_kind78_phase1(Player *p);

extern Fighter g_players[2];

void pl_kraken_attack_kind4_phase0(Player *p)
{
    p->phase++;
    p->vel.x = p->vel.y = p->vel.z = 0.0f;
    p->acc.x = p->acc.y = p->acc.z = 0.0f;
    p->f71bc = 2;
    pl_start_motion((Fighter *)p, 1, 99);
    p->f71a8 = p->f71a9 = 1;
    if (p->f2dc & 0xf0) {
        p->f7248 = (unsigned short)(pl_stick_dir_angle((Fighter *)p) + g_cam_yaw16);
    } else {
        p->f7248 = (unsigned short)pl_angle_to_target_pos(p);
    }
    if ((p->f71f4 -= 120.0f) < 0) {
        p->f71f4 = 0;
    }
    p->ff0 = 13;
    pl_kraken_attack_kind4_phase1(p);
}

void pl_kraken_attack_kind4_phase1(Player *p)
{
    PlWork *work = &p->f72bc;
    int diff;

    if (p->f719e == 11) {
        p->parts[34].rot.x -= 0x4000;
        p->parts[35].rot.x += 0x4000;
    }
    if (p->f719e == 13) {
        if ((work->obj = fx_spawn_kraken_hook(p, 1)) != 0) {
            fx_spawn_kraken_spin_rings(p, 0);
            p->parts[34].rot.x = 0;
            p->parts[35].rot.x = 0;
            p->parts[34].active = 0;
            p->parts[35].active = 0;
            p->parts[90].active = 0;
            snd_play_char_voice((Fighter *)p, 50);
            p->phase++;
            p->fec = 180;
        } else {
            p->f7223 = 0;
            pl_end_action_choose_state((Fighter *)p);
        }
    }
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (--p->ff0 == 0) {
        p->ff0 = 1;
    }
    diff = (unsigned short)(p->f7248 - p->angle);
    if (diff & 0x8000) {
        diff |= 0xffff0000;
    }
    p->angle = (unsigned short)(p->angle + diff / p->ff0);
}

void pl_kraken_attack_kind4_phase2(Player *p)
{
    PlWork *work = &p->f72bc;
    FxObj *obj = work->obj;
    char *state = &obj->f308;

    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (*state == 2) {
        p->fec = 30;
        pl_start_motion((Fighter *)p, 1, 97);
        p->f71a8 = p->f71a9 = 1;
        p->phase++;
        p->f7243 = 4;
    } else if (--p->fec == 0 || *state == 3) {
        p->fec = 30;
        p->phase = 6;
    }
}

void pl_kraken_attack_kind4_phase3(Player *p)
{
    Player *q;
    char *hit;
    Vec3 v;
    PlWork *l;
    FxObj *w;
    float dist;
    float len;
    int ang;

    l = &p->f72bc;
    w = l->obj;
    hit = &w->f308;
    pl_step_motion((Fighter *)p);
    thunk_math_mat_get_translate(&((q = (Player *)&g_players[p->slot])->form[q->f71f1].part[8]),
                                 &v);
    v.x = w->pos.x - v.x;
    v.y = w->pos.y - v.y;
    v.z = w->pos.z - v.z;
    dist = _builtin_sqrtf(math_pow_float(v.x, 2.0f) + math_pow_float(v.z, 2.0f));
    len = _builtin_sqrtf(math_pow_float(v.y, 2.0f) + math_pow_float(dist, 2.0f));
    if (dist <= 30.0f) {
        p->pos.x += len * math_sin_angle16(ang);
        p->pos.z += len * math_cos_angle16(ang);
        p->vel.x = p->vel.y = p->vel.z = 0.0f;
        p->parts[34].active = 1;
        p->parts[35].active = 1;
        p->parts[90].active = 1;
        pl_start_motion((Fighter *)p, 1, 109);
        p->f71a8 = p->f71a9 = 1;
        p->phase++;
    } else {
        ang = math_atan2_angle16(v.x, v.z);
        math_atan2_angle16(v.y, dist);
        p->vel.x = math_sin_angle16(ang) * 30.0f;
        p->vel.z = math_cos_angle16(ang) * 30.0f;
        pl_apply_velocity((Fighter *)p);
        switch (hit_probe_step_by_velocity(p, 60.0f, &p->f7254)) {
        case 1:
            p->fec = 30;
            p->phase = 6;
            *hit = 9;
            break;
        case 2:
            if (--p->f7243) {
                break;
            }
            p->pos.y += p->f7254;
        default:
            p->f7243 = 4;
            if (--p->fec == 0) {
                p->vel.x = p->vel.y = p->vel.z = 0.0f;
                p->parts[34].active = 1;
                p->parts[35].active = 1;
                p->parts[90].active = 1;
                pl_start_motion((Fighter *)p, 1, 109);
                p->f71a8 = p->f71a9 = 1;
                p->phase++;
            }
            break;
        }
    }
}

void pl_kraken_attack_kind4_phase4(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->f71aa) {
        p->phase++;
    }
}

void pl_kraken_attack_kind4_phase5(Player *p)
{
    p->f7223 = 0;
    pl_end_action_choose_state((Fighter *)p);
}

void pl_kraken_attack_kind4_phase6(Player *p)
{
    char *hit;
    PlWork *l = &p->f72bc;
    FxObj *w = l->obj;

    hit = &w->f308;

    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (--p->fec == 0 || *hit == 0) {
        p->vel.x = p->vel.y = p->vel.z = 0.0f;
        p->parts[34].active = 1;
        p->parts[35].active = 1;
        p->parts[90].active = 1;
        pl_start_motion((Fighter *)p, 1, 109);
        p->f71a8 = p->f71a9 = 1;
        p->phase = 4;
    }
}

void pl_kraken_attack_kind4(Player *p)
{
    switch (p->phase) {
    case 0:
        pl_kraken_attack_kind4_phase0(p);
        break;
    case 1:
        pl_kraken_attack_kind4_phase1(p);
        break;
    case 2:
        pl_kraken_attack_kind4_phase2(p);
        break;
    case 3:
        pl_kraken_attack_kind4_phase3(p);
        break;
    case 4:
        pl_kraken_attack_kind4_phase4(p);
        break;
    case 5:
        pl_kraken_attack_kind4_phase5(p);
        break;
    case 6:
        pl_kraken_attack_kind4_phase6(p);
        break;
    }
}

void pl_kraken_attack_kind78_phase0(Player *p)
{
    p->phase++;
    p->vel.x = p->vel.y = p->vel.z = 0.0f;
    p->acc.x = p->acc.y = p->acc.z = 0.0f;
    p->f7248 = p->angle;
    p->f710b = 0;
    p->f710c = 0;
    p->f71bc = 2;
    pl_start_motion((Fighter *)p, 1, 110);
    p->f71a8 = p->f71a9 = 1;
    p->fec = 15;
    if (p->f2dc & 0xF0) {
        p->f7248 = (unsigned short)(pl_stick_dir_angle((Fighter *)p) + g_cam_yaw16);
    } else {
        p->f7248 = (unsigned short)pl_angle_to_target_pos(p);
    }
    pl_kraken_attack_kind78_phase1(p);
}

void pl_kraken_attack_kind78_phase1(Player *p)
{
    int d;

    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->f71aa) {
        p->phase++;
        p->fec = k_kraken_salvo_start_delays[p->f721d];
        pl_start_motion((Fighter *)p, 1, 111);
        p->f71a8 = p->f71a9 = 1;
        pl_start_hit_freeze(p, 0);
        return;
    }
    if (0U) {
    }
    if (--p->fec == 0) {
        p->fec = 1;
    }
    d = (unsigned short)((short)p->f7248 - p->angle);
    if (d & 0x8000) {
        d |= 0xFFFF0000;
    }
    p->angle = (unsigned short)(p->angle + d / p->fec);
}

void pl_kraken_attack_kind78_phase2(Player *p)
{
    pl_step_motion((Fighter *)p);
    if (--p->fec == 0) {
        p->phase++;
        p->fec = 10;
        pl_start_motion((Fighter *)p, 1, 112);
        p->f71a8 = p->f71a9 = 1;
    }
}

void pl_kraken_attack_kind78_phase3(Player *p)
{
    pl_step_motion((Fighter *)p);
    if (--p->fec == 0) {
        p->phase++;
        p->fec = k_kraken_salvo_end_delays[p->f721d];
        p->fee = 0;
        p->ff0 = 0;
        p->ff2 = 60;
        snd_play_char_voice((Fighter *)p, 48);
    }
}

void pl_kraken_attack_kind78_phase4(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->f71aa) {
        p->phase++;
        pl_start_motion((Fighter *)p, 1, 113);
        p->f71a8 = p->f71a9 = 1;
    }
    pl_kraken_step_shot_salvo(p, 16);
    p->fec--;
}

void pl_kraken_attack_kind78_phase5(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    pl_kraken_step_shot_salvo(p, 16);
    if (--p->fec == 0) {
        p->phase++;
        pl_start_motion((Fighter *)p, 1, 114);
        p->f71a8 = p->f71a9 = 1;
    }
}

void pl_kraken_attack_kind78_phase6(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->f71aa) {
        p->phase++;
    }
}

void pl_kraken_attack_kind78_phase7(Player *p)
{
    p->f7223 = 0;
    pl_end_action_choose_state((Fighter *)p);
}

void pl_kraken_attack_kind78(Player *p)
{
    switch (p->phase) {
    case 0:
        pl_kraken_attack_kind78_phase0(p);
        break;
    case 1:
        pl_kraken_attack_kind78_phase1(p);
        break;
    case 2:
        pl_kraken_attack_kind78_phase2(p);
        break;
    case 3:
        pl_kraken_attack_kind78_phase3(p);
        break;
    case 4:
        pl_kraken_attack_kind78_phase4(p);
        break;
    case 5:
        pl_kraken_attack_kind78_phase5(p);
        break;
    case 6:
        pl_kraken_attack_kind78_phase6(p);
        break;
    case 7:
        pl_kraken_attack_kind78_phase7(p);
        break;
    }
}
