/* @unit 0c084b1c-0c085df8 @fill 00 -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    char pad0[0x308];
    char f308;
} FxObj_0;
typedef struct {
    char f0;
    int f4;
    FxObj_0 *obj;
} PlWork_0;
typedef struct {
    Joint parts[40];
} PlPartsBlock_0;
typedef struct Player_0 {
    char pad0[0xb - 0x0];
    char phase;
    char padc[0x30 - 0xc];
    int angle;
    char pad34[0x38 - 0x34];
    Vec3 vel;
    Vec3 acc;
    char pad50[0xec - 0x50];
    short fec;
    short fee;
    short ff0;
    char padf2[0x2dc - 0xf2];
    unsigned int buttons;
    char pad2e0[0x1e80 - 0x2e0];
    PlPartsBlock_0 pb;
    char pad3a00[0x5ca0 - 0x3a00];
    char f5ca0;
    char pad5ca1[0x719e - 0x5ca1];
    unsigned short f719e;
    char pad71a0[0x71a8 - 0x71a0];
    char f71a8;
    char f71a9;
    char f71aa;
    char pad71ab[0x71bc - 0x71ab];
    char f71bc;
    char pad71bd[0x71f4 - 0x71bd];
    short f71f4;
    char pad71f6[0x7223 - 0x71f6];
    char f7223;
    char pad7224[0x7243 - 0x7224];
    char f7243;
    char pad7244[0x7248 - 0x7244];
    int f7248;
    char pad724c[0x72bc - 0x724c];
    PlWork_0 f72bc;
} Player_0;
typedef struct {
    char pad0[0x580];
    float f580[16];
    char pad5c0[3520 - 0x5c0];
} PlForm_1;
typedef struct {
    char pad0[0x20];
    Vec3 pos;
    char pad2c[0x308 - 0x2c];
    char f308;
} FxObj_1;
typedef struct {
    char f0;
    int f4;
    FxObj_1 *obj;
} PlWork_1;
typedef struct Player_1 {
    char pad0[0x3 - 0x0];
    char slot;
    char pad4[0xb - 0x4];
    char phase;
    char padc[0x20 - 0xc];
    Vec3 pos;
    char pad2c[0x38 - 0x2c];
    Vec3 vel;
    char pad44[0xec - 0x44];
    short fec;
    char padee[0x300 - 0xee];
    PlForm_1 form[2];
    char pad1e80[0x3620 - 0x1e80];
    char f3620;
    char pad3621[0x36d0 - 0x3621];
    char f36d0;
    char pad36d1[0x5ca0 - 0x36d1];
    char f5ca0;
    char pad5ca1[0x71a8 - 0x5ca1];
    char f71a8;
    char f71a9;
    char f71aa;
    char pad71ab[0x71f1 - 0x71ab];
    char f71f1;
    char pad71f2[0x7223 - 0x71f2];
    char f7223;
    char pad7224[0x7243 - 0x7224];
    char f7243;
    char pad7244[0x7254 - 0x7244];
    Vec3 f7254;
    char pad7260[0x72bc - 0x7260];
    PlWork_1 f72bc;
    char pad72c8[0x72d0 - 0x72c8];
} Player_1;
typedef struct Player_2 {
    char p0[0xB];
    signed char phase;
    char p0c[0x30 - 0xC];
    int angle;
    char p34[4];
    Vec3 vel;
    Vec3 acc;
    char p50[0xEC - 0x50];
    short fec;
    short fee;
    short ff0;
    short ff2;
    char pf4[0x2DC - 0xF4];
    int held;
    char p2e0[0x710B - 0x2E0];
    signed char f710b;
    signed char f710c;
    char p710d[0x71A8 - 0x710D];
    signed char f71a8;
    signed char f71a9;
    signed char f71aa;
    char p71ab[0x71BC - 0x71AB];
    signed char f71bc;
    char p71bd[0x721D - 0x71BD];
    signed char f721d;
    char p721e[0x7223 - 0x721E];
    signed char f7223;
    char p7224[0x7248 - 0x7224];
    int f7248;
} Player_2;
typedef struct {
    short frame;
    short pad;
    int x, y, z;
} KeyFrame_3;
typedef struct {
    KeyFrame_3 *kf;
} PlWork_3;
typedef struct Player_3 Player_3;
struct Player_3 {
    char pad0[0x4];
    signed char chara;
    char pad5[0xb - 0x5];
    signed char phase;
    char padc[0x1c - 0xc];
    Player_3 *partner;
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
    char padf4[0x294 - 0xf4];
    Player_3 *contact[5];
    signed char f2a8;
    char pad2a9[0x2dc - 0x2a9];
    unsigned int buttons;
    char pad2e0[0x300 - 0x2e0];
    Joint parts0[25];
    char pad1430[0x1e80 - (0x300 + 25 * 0xb0)];
    Joint parts1[31];
    char pad33d0[0x710b - (0x1e80 + 31 * 0xb0)];
    signed char f710b;
    signed char f710c;
    char pad710d[0x719e - 0x710d];
    unsigned short f719e;
    char pad71a0[0x71a8 - 0x71a0];
    signed char f71a8;
    signed char f71a9;
    signed char f71aa;
    char pad71ab[0x71bc - 0x71ab];
    signed char f71bc;
    char pad71bd[0x71f4 - 0x71bd];
    short f71f4;
    char pad71f6[0x720a - 0x71f6];
    signed char f720a;
    char pad720b[0x7223 - 0x720b];
    signed char f7223;
    char pad7224[0x7248 - 0x7224];
    int f7248;
    char pad724c[0x72bc - 0x724c];
    PlWork_3 f72bc;
};
extern void *fx_spawn_kraken_hook(void *, int);
extern void fx_spawn_kraken_spin_rings(void *, char);
void pl_kraken_attack_kind3();
void pl_kraken_attack_kind4();
void pl_kraken_attack_kind5();
void pl_kraken_attack_kind78();
void pl_kraken_attack_kind1(Player_0 *p);
void pl_kraken_attack_kind2();
void pl_kraken_attack_kind6();
void pl_kraken_attack_kind1_phase1(Player_0 *p);
void pl_kraken_attack_kind2_phase1(Player_0 *p);
extern Player_1 g_players[2];
void pl_kraken_attack_kind6_phase1(Player_2 *p);
extern KeyFrame_3 k_kraken_attack5_start_keys[];
extern KeyFrame_3 k_kraken_attack5_loop_keys[];
void pl_kraken_attack_kind5_phase1(Player_3 *p);
void pl_kraken_attack_kind3_phase1(Player_3 *p);

void pl_kraken_attack_dispatch(Player_0 *p)
{
    switch (p->f7223) {
    case 1:
        pl_kraken_attack_kind1(p);
        break;
    case 2:
        pl_kraken_attack_kind2(p);
        break;
    case 3:
        pl_kraken_attack_kind3(p);
        break;
    case 4:
        pl_kraken_attack_kind4(p);
        break;
    case 5:
        pl_kraken_attack_kind5(p);
        break;
    case 6:
        pl_kraken_attack_kind6(p);
        break;
    case 7:
    case 8:
        pl_kraken_attack_kind78(p);
        break;
    }
}

void pl_kraken_attack_kind1_phase0(Player_0 *p)
{
    p->phase++;
    p->vel.z = 0.0f;
    p->vel.y = 0.0f;
    p->vel.x = 0.0f;
    p->acc.z = 0.0f;
    p->acc.y = 0.0f;
    p->acc.x = 0.0f;
    p->f71bc = 0;
    pl_start_motion((Fighter *)p, 1, 100);
    p->f71a8 = p->f71a9 = 1;
    if (p->buttons & 0xf0) {
        p->f7248 = (pl_stick_dir_angle((Fighter *)p) + g_cam_yaw16) & 0xffff;
    } else {
        p->f7248 = pl_angle_to_target_pos(p) & 0xffff;
    }
    if ((p->f71f4 -= 288.0f) < 0) {
        p->f71f4 = 0;
    }
    p->fec = 21;
    pl_kraken_attack_kind1_phase1(p);
}

void pl_kraken_attack_kind1_phase1(Player_0 *p)
{
    int diff;

    if (--p->fec == 0) {
        p->phase++;
        snd_play_char_voice((Fighter *)p, 54);
        fx_spawn_kraken_bomb((GameObject *)p, 0);
    } else {
        diff = (p->f7248 - p->angle) & 0xffff;
        if (diff & 0x8000) {
            diff |= 0xffff0000;
        }
        p->angle = (p->angle + diff / p->fec) & 0xffff;
    }
    pl_step_motion((Fighter *)p);
}

void pl_kraken_attack_kind1_phase2(Player_0 *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->f71aa) {
        p->phase++;
    }
}

void pl_kraken_attack_kind1_phase3(Player_0 *p)
{
    p->f7223 = 0;
    pl_end_action_choose_state((Fighter *)p);
}

void pl_kraken_attack_kind1(Player_0 *p)
{
    switch (p->phase) {
    case 0:
        pl_kraken_attack_kind1_phase0(p);
        break;
    case 1:
        pl_kraken_attack_kind1_phase1(p);
        break;
    case 2:
        pl_kraken_attack_kind1_phase2(p);
        break;
    case 3:
        pl_kraken_attack_kind1_phase3(p);
        break;
    }
}

void pl_kraken_attack_kind2_phase0(Player_0 *p)
{
    int ang;

    p->phase++;
    p->vel.z = 0.0f;
    p->vel.y = 0.0f;
    p->vel.x = 0.0f;
    p->acc.z = 0.0f;
    p->acc.y = 0.0f;
    p->acc.x = 0.0f;
    p->f71bc = 0;
    pl_start_motion((Fighter *)p, 1, 96);
    p->f71a8 = p->f71a9 = 1;
    if (p->buttons & 0xf0) {
        p->f7248 = (pl_stick_dir_angle((Fighter *)p) + g_cam_yaw16) & 0xffff;
    } else {
        p->f7248 = pl_angle_to_target_pos(p) & 0xffff;
    }
    if ((p->f71f4 -= 120.0f) < 0) {
        p->f71f4 = 0;
    }
    p->ff0 = 13;
    pl_kraken_attack_kind2_phase1(p);
}

void pl_kraken_attack_kind2_phase1(Player_0 *p)
{
    PlWork_0 *work = &p->f72bc;
    int diff;

    if (p->f719e == 11) {
        p->pb.parts[34].rot.x -= 0x4000;
        p->pb.parts[35].rot.x += 0x4000;
    }
    if (p->f719e == 13) {
        if ((work->obj = fx_spawn_kraken_hook(p, 0)) != 0) {
            fx_spawn_kraken_spin_rings(p, 0);
            p->pb.parts[34].rot.x = 0;
            p->pb.parts[35].rot.x = 0;
            p->pb.parts[34].active = 0;
            p->pb.parts[35].active = 0;
            p->f5ca0 = 0;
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
    diff = (p->f7248 - p->angle) & 0xffff;
    if (diff & 0x8000) {
        diff |= 0xffff0000;
    }
    p->angle = (p->angle + diff / p->ff0) & 0xffff;
}

void pl_kraken_attack_kind2_phase2(Player_0 *p)
{
    PlWork_0 *work = &p->f72bc;
    FxObj_0 *obj = work->obj;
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

void pl_kraken_attack_kind2_phase3(Player_1 *p)
{
    PlWork_1 *work = &p->f72bc;
    FxObj_1 *obj = work->obj;
    char *state = &obj->f308;
    Vec3 diff;
    float dist;
    float len;
    int angle;

    pl_step_motion((Fighter *)p);
    thunk_math_mat_get_translate((Joint *)g_players[p->slot].form[g_players[p->slot].f71f1].f580,
                                 &diff);
    diff.x = obj->pos.x - diff.x;
    diff.y = obj->pos.y - diff.y;
    diff.z = obj->pos.z - diff.z;
    dist = _builtin_sqrtf(math_pow_float(diff.x, 2.0f) + math_pow_float(diff.z, 2.0f));
    len = _builtin_sqrtf(math_pow_float(diff.y, 2.0f) + math_pow_float(dist, 2.0f));
    if (dist <= 30.0f) {
        p->pos.x += len * math_sin_angle16(angle);
        p->pos.z += len * math_cos_angle16(angle);
        p->vel.x = p->vel.y = p->vel.z = 0.0f;
        p->f3620 = 1;
        p->f36d0 = 1;
        p->f5ca0 = 1;
        pl_start_motion((Fighter *)p, 1, 98);
        p->f71a8 = p->f71a9 = 1;
        p->phase++;
    } else {
        angle = math_atan2_angle16(diff.x, diff.z);
        math_atan2_angle16(diff.y, dist);
        p->vel.x = math_sin_angle16(angle) * 30.0f;
        p->vel.z = math_cos_angle16(angle) * 30.0f;
        pl_apply_velocity((Fighter *)p);
        switch (hit_probe_step_by_velocity(p, 60.0f, &p->f7254)) {
        case 1:
            p->fec = 30;
            p->phase = 6;
            *state = 9;
            break;
        case 2:
            if (--p->f7243) {
                break;
            }
            p->pos.y += p->f7254.x;
        default:
            p->f7243 = 4;
            if (--p->fec == 0) {
                p->vel.x = p->vel.y = p->vel.z = 0.0f;
                p->f3620 = 1;
                p->f36d0 = 1;
                p->f5ca0 = 1;
                pl_start_motion((Fighter *)p, 1, 98);
                p->f71a8 = p->f71a9 = 1;
                p->phase++;
            }
            break;
        }
    }
}

void pl_kraken_attack_kind2_phase4(Player_1 *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->f71aa) {
        p->phase++;
    }
}

void pl_kraken_attack_kind2_phase5(Player_1 *p)
{
    p->f7223 = 0;
    pl_end_action_choose_state((Fighter *)p);
}

void pl_kraken_attack_kind2_phase6(Player_1 *p)
{
    PlWork_1 *work = &p->f72bc;
    FxObj_1 *obj = work->obj;
    char *state = &obj->f308;

    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (--p->fec == 0 || *state == 0) {
        p->vel.x = p->vel.y = p->vel.z = 0.0f;
        p->f3620 = 1;
        p->f36d0 = 1;
        p->f5ca0 = 1;
        pl_start_motion((Fighter *)p, 1, 98);
        p->f71a8 = p->f71a9 = 1;
        p->phase = 4;
    }
}

void pl_kraken_attack_kind2(Player_1 *p)
{
    switch (p->phase) {
    case 0:
        pl_kraken_attack_kind2_phase0((Player_0 *)p);
        break;
    case 1:
        pl_kraken_attack_kind2_phase1((Player_0 *)p);
        break;
    case 2:
        pl_kraken_attack_kind2_phase2((Player_0 *)p);
        break;
    case 3:
        pl_kraken_attack_kind2_phase3(p);
        break;
    case 4:
        pl_kraken_attack_kind2_phase4(p);
        break;
    case 5:
        pl_kraken_attack_kind2_phase5(p);
        break;
    case 6:
        pl_kraken_attack_kind2_phase6(p);
        break;
    }
}

void pl_kraken_step_shot_salvo(Player_2 *p, short add)
{
    if (p->ff0 < 5) {
        if (p->fee == 0) {
            fx_spawn_34((GameObject *)p, p->ff0 + add);
            p->fee = k_kraken_salvo_shot_counts[p->ff0];
            p->ff0++;
        } else {
            p->fee--;
        }
    }
    if (p->ff2) {
        p->ff2--;
    }
}

void pl_kraken_attack_kind6_phase0(Player_2 *p)
{
    p->phase++;
    p->vel.x = p->vel.y = p->vel.z = 0.0f;
    p->acc.x = p->acc.y = p->acc.z = 0.0f;
    p->f7248 = p->angle;
    p->f710b = 0;
    p->f710c = 0;
    p->f71bc = 0;
    pl_start_motion((Fighter *)p, 1, 102);
    p->f71a8 = p->f71a9 = 1;
    p->fec = 15;
    if (p->held & 0xf0) {
        p->f7248 = (pl_stick_dir_angle((Fighter *)p) + g_cam_yaw16) & 0xFFFF;
    } else {
        p->f7248 = pl_angle_to_target_pos(p) & 0xFFFF;
    }
    pl_kraken_attack_kind6_phase1(p);
}

void pl_kraken_attack_kind6_phase1(Player_2 *p)
{
    int d;

    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->f71aa) {
        p->phase++;
        p->fec = k_kraken_salvo_start_delays[p->f721d];
        pl_start_motion((Fighter *)p, 1, 103);
        p->f71a8 = p->f71a9 = 1;
        pl_start_hit_freeze(p, 0);
    } else {
        if (--p->fec == 0) {
            p->fec = 1;
        }
        d = ((short)p->f7248 - p->angle) & 0xFFFF;
        if (d & 0x8000) {
            d |= 0xFFFF0000;
        }
        p->angle = (p->angle + d / p->fec) & 0xFFFF;
    }
}

void pl_kraken_attack_kind6_phase2(Player_2 *p)
{
    pl_step_motion((Fighter *)p);
    if (--p->fec == 0) {
        p->phase++;
        p->fec = 10;
        pl_start_motion((Fighter *)p, 1, 104);
        p->f71a8 = p->f71a9 = 1;
    }
}

void pl_kraken_attack_kind6_phase3(Player_2 *p)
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

void pl_kraken_attack_kind6_phase4(Player_2 *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->f71aa) {
        p->phase++;
        pl_start_motion((Fighter *)p, 1, 105);
        p->f71a8 = p->f71a9 = 1;
    }
    pl_kraken_step_shot_salvo(p, 0);
    p->fec--;
}

void pl_kraken_attack_kind6_phase5(Player_2 *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    pl_kraken_step_shot_salvo(p, 0);
    if (--p->fec == 0) {
        p->phase++;
        pl_start_motion((Fighter *)p, 1, 106);
        p->f71a8 = p->f71a9 = 1;
    }
}

void pl_kraken_attack_kind6_phase6(Player_2 *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->f71aa) {
        p->phase++;
    }
}

void pl_kraken_attack_kind6_phase7(Player_2 *p)
{
    p->f7223 = 0;
    pl_end_action_choose_state((Fighter *)p);
}

void pl_kraken_attack_kind6(Player_2 *p)
{
    switch (p->phase) {
    case 0:
        pl_kraken_attack_kind6_phase0(p);
        break;
    case 1:
        pl_kraken_attack_kind6_phase1(p);
        break;
    case 2:
        pl_kraken_attack_kind6_phase2(p);
        break;
    case 3:
        pl_kraken_attack_kind6_phase3(p);
        break;
    case 4:
        pl_kraken_attack_kind6_phase4(p);
        break;
    case 5:
        pl_kraken_attack_kind6_phase5(p);
        break;
    case 6:
        pl_kraken_attack_kind6_phase6(p);
        break;
    case 7:
        pl_kraken_attack_kind6_phase7(p);
        break;
    }
}

void pl_kraken_step_joint_keyframes(Player_3 *p)
{
    Joint *part = &p->parts1[30];
    PlWork_3 *work = &p->f72bc;
    KeyFrame_3 *kf;

    kf = work->kf;
    while (p->f719e > kf->frame) {
        kf++;
    }
    if (p->f719e == kf->frame) {
        part->rot.x = kf->x;
        part->rot.y = kf->y;
        part->rot.z = kf->z;
    } else {
        Rot3 d;
        short tmp;

        tmp = kf->x - (kf - 1)->x;
        tmp = tmp / (kf->frame - (kf - 1)->frame);
        d.x = tmp;
        if (d.x & 0x8000) {
            d.x |= 0xFFFF0000;
        }
        part->rot.x += d.x;

        tmp = kf->y - (kf - 1)->y;
        tmp = tmp / (kf->frame - (kf - 1)->frame);
        d.y = tmp;
        if (d.y & 0x8000) {
            d.y |= 0xFFFF0000;
        }
        part->rot.y += d.y;

        tmp = kf->z - (kf - 1)->z;
        tmp = tmp / (kf->frame - (kf - 1)->frame);
        d.z = tmp;
        if (d.z & 0x8000) {
            d.z |= 0xFFFF0000;
        }
        part->rot.z += d.z;
    }
}

void pl_kraken_spawn_random_fx(Player_3 *p)
{
    if ((unsigned int)(math_rand_float() * 255.0f) % 32 == 0 && p->fee > 0) {
        fx_spawn_kraken_splash((GameObject *)p, k_kraken_salvo_shot_kinds[p->ff0][--p->fee]);
    } else {
        fx_spawn_kraken_splash((GameObject *)p, (unsigned int)(math_rand_float() * 255.0f) % 3);
    }
}

void pl_kraken_drag_opponent(Player_3 *p)
{
    int i;
    float dx, dy, dz;
    int ang;
    int diff;
    int ang2;

    for (i = 0; i < p->f2a8; i++) {
        if (p->contact[i] == p->partner) {
            return;
        }
    }
    dx = p->partner->pos.x - p->pos.x;
    dy = p->partner->pos.y - p->pos.y;
    dz = p->partner->pos.z - p->pos.z;
    if (dx == 0.0f) {
        dx = 0.000001f;
    }
    if (dy == 0.0f) {
        dy = 0.000001f;
    }
    if (dz == 0.0f) {
        dz = 0.000001f;
    }
    ang = math_atan_angle16(-dz / dx);
    if (dx < 0.0f) {
        ang += 0x8000;
    }
    diff = (p->angle - ang + 0xE000) & 0xFFFF;
    if (diff < 0x4000) {
        ang += 0x4000;
        ang2 = ang & 0xFFFF;
        p->partner->pos.x -= math_sin_angle16(ang2) * 5.0f;
        p->partner->pos.z -= math_cos_angle16(ang2) * 5.0f;
    }
}

void pl_kraken_turn_to_opponent_slow(Player_3 *p)
{
    int diff;

    diff = (pl_angle_to_target_pos(p) - p->angle) & 0xFFFF;
    if (diff & 0x8000) {
        diff |= 0xFFFF0000;
    }
    if (diff >= 0) {
        if (diff > 546) {
            p->angle += 546;
        } else {
            p->angle += diff;
        }
    } else {
        if (diff >= -546) {
            p->angle += diff;
        } else {
            p->angle += -546;
        }
    }
    p->angle &= 0xFFFF;
}

void pl_kraken_attack_kind5_phase0(Player_3 *p)
{
    PlWork_3 *work = &p->f72bc;

    p->phase++;
    p->vel.z = 0.0f;
    p->vel.y = 0.0f;
    p->vel.x = 0.0f;
    p->acc.z = 0.0f;
    p->acc.y = 0.0f;
    p->acc.x = 0.0f;
    p->f710b = 0;
    p->f710c = 0;
    p->f71bc = 0;
    pl_start_motion((Fighter *)p, 1, 107);
    p->f71a8 = p->f71a9 = 1;
    p->fee = 4;
    p->ff0 = (unsigned int)(math_rand_float() * 255.0f) % 8;
    p->f7248 = pl_angle_to_target_pos(p) & 0xFFFF;
    p->fec = 13;
    work->kf = k_kraken_attack5_start_keys;
    pl_kraken_step_joint_keyframes(p);
    pl_kraken_attack_kind5_phase1(p);
}

void pl_kraken_attack_kind5_phase1(Player_3 *p)
{
    PlWork_3 *work = &p->f72bc;
    Joint *part;
    float s;
    int diff;

    part = &p->parts0[24];
    s = part->scale.x;
    s += 0.16666666f;
    if (s > 3.0f) {
        s = 3.0f;
    }
    part->scale.x = part->scale.y = part->scale.z = s;
    diff = ((short)p->f7248 - p->angle) & 0xFFFF;
    if (diff & 0x8000) {
        diff |= 0xFFFF0000;
    }
    p->angle = (p->angle + diff / p->fec) & 0xFFFF;
    if (--p->fec == 0) {
        p->fec = 1;
    }
    pl_step_motion((Fighter *)p);
    pl_kraken_step_joint_keyframes(p);
    if (p->f71aa) {
        p->phase++;
        p->fec = 120;
        pl_start_motion((Fighter *)p, 1, 108);
        p->f71a8 = p->f71a9 = 1;
        part = &p->parts0[24];
        part->scale.x = part->scale.y = part->scale.z = 3.0f;
        work->kf = k_kraken_attack5_loop_keys;
        pl_kraken_step_joint_keyframes(p);
        snd_play_char_voice((Fighter *)p, 52);
        obj_set_record_char((GameObject *)p, 116);
        pl_start_hit_freeze(p, 0);
    }
}

void pl_kraken_attack_kind5_phase2(Player_3 *p)
{
    PlWork_3 *work = &p->f72bc;

    if (pl_get_hit_count_of_opponent(p) && p->partner->chara != 10 && game_is_battle_active()) {
        p->f720a = 0;
        pl_enter_state_27_28((Fighter *)p, 3);
        return;
    }
    pl_kraken_turn_to_opponent_slow(p);
    pl_kraken_spawn_random_fx(p);
    pl_kraken_drag_opponent(p);
    pl_step_motion((Fighter *)p);
    pl_kraken_step_joint_keyframes(p);
    pl_apply_motion_translation((Fighter *)p);
    if (--p->fec == 0 || !game_is_battle_active()) {
        p->phase++;
        pl_start_motion((Fighter *)p, 1, 106);
        p->f71a8 = p->f71a9 = 1;
        work->kf = (KeyFrame_3 *)k_kraken_dive_end_keys;
        pl_kraken_step_joint_keyframes(p);
    }
}

void pl_kraken_attack_kind5_phase3(Player_3 *p)
{
    Joint *part;
    float s;

    part = &p->parts0[24];
    s = part->scale.x;
    s += -0.10526315f;
    if (s < 1.0f) {
        s = 1.0f;
    }
    part->scale.x = part->scale.y = part->scale.z = s;
    pl_step_motion((Fighter *)p);
    pl_kraken_step_joint_keyframes(p);
    if (p->f71aa) {
        p->phase++;
        part = &p->parts0[24];
        part->scale.x = part->scale.y = part->scale.z = 1.0f;
    }
}

void pl_kraken_attack_kind5_phase4(Player_3 *p)
{
    p->f7223 = 0;
    pl_end_action_choose_state((Fighter *)p);
}

void pl_kraken_attack_kind5(Player_3 *p)
{
    switch (p->phase) {
    case 0:
        pl_kraken_attack_kind5_phase0(p);
        break;
    case 1:
        pl_kraken_attack_kind5_phase1(p);
        break;
    case 2:
        pl_kraken_attack_kind5_phase2(p);
        break;
    case 3:
        pl_kraken_attack_kind5_phase3(p);
        break;
    case 4:
        pl_kraken_attack_kind5_phase4(p);
        break;
    }
}

void pl_kraken_attack_kind3_phase0(Player_3 *p)
{
    p->phase++;
    p->vel.z = 0.0f;
    p->vel.y = 0.0f;
    p->vel.x = 0.0f;
    p->acc.z = 0.0f;
    p->acc.y = 0.0f;
    p->acc.x = 0.0f;
    p->f71bc = 2;
    pl_start_motion((Fighter *)p, 1, 101);
    p->f71a8 = p->f71a9 = 1;
    if (p->buttons & 0xf0) {
        p->f7248 = (pl_stick_dir_angle((Fighter *)p) + g_cam_yaw16) & 0xffff;
    } else {
        p->f7248 = pl_angle_to_target_pos(p) & 0xffff;
    }
    if ((p->f71f4 -= 288.0f) < 0) {
        p->f71f4 = 0;
    }
    p->fec = 21;
    pl_kraken_attack_kind3_phase1(p);
}

void pl_kraken_attack_kind3_phase1(Player_3 *p)
{
    int diff;

    if (--p->fec == 0) {
        p->phase++;
        snd_play_char_voice((Fighter *)p, 54);
        fx_spawn_kraken_bomb((GameObject *)p, 1);
    } else {
        diff = ((short)p->f7248 - p->angle) & 0xFFFF;
        if (diff & 0x8000) {
            diff |= 0xFFFF0000;
        }
        p->angle = (p->angle + diff / p->fec) & 0xFFFF;
    }
    pl_step_motion((Fighter *)p);
}

void pl_kraken_attack_kind3_phase2(Player_3 *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->f71aa) {
        p->phase++;
    }
}

void pl_kraken_attack_kind3_phase3(Player_3 *p)
{
    p->f7223 = 0;
    pl_end_action_choose_state((Fighter *)p);
}

void pl_kraken_attack_kind3(Player_3 *p)
{
    switch (p->phase) {
    case 0:
        pl_kraken_attack_kind3_phase0(p);
        break;
    case 1:
        pl_kraken_attack_kind3_phase1(p);
        break;
    case 2:
        pl_kraken_attack_kind3_phase2(p);
        break;
    case 3:
        pl_kraken_attack_kind3_phase3(p);
        break;
    }
}
