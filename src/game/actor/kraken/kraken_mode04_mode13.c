/* @unit 0c084310-0c084b1c @fill 00 -macsave=1 */
#define OWN_pl_set_jump_to_opponent
#define OWN_g_players
#define OWN_math_cos_angle16
#define OWN_math_sin_angle16
#define OWN_obj_set_record_char
#define OWN_pl_get_hit_count_of_opponent
#define OWN_pl_landed
#define OWN_pl_mode10_update
#define OWN_pl_mode15_update
#define OWN_pl_start_motion
#define OWN_pl_step_motion
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    char pad0[0x840];
    char f840[0xdc0 - 0x840];
} Form;
typedef struct {
    char pad0[0x268];
    int f268;
    char pad26c[0x6e0 - 0x26c];
} Sub5580;
typedef struct Player {
    char pad0[0x3 - 0x0];
    char slot;
    char pad4[0xa - 0x4];
    char step;
    char padb[0x1c - 0xb];
    struct Player *partner;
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
    char padf2[0x101 - 0xf2];
    char f101;
    char pad102[0x108 - 0x102];
    char f108;
    char pad109[0x274 - 0x109];
    float f274;
    char pad278[0x2d9 - 0x278];
    char f2d9;
    char pad2da[0x300 - 0x2da];
    Form forms[2];
    char pad1e80[0x5580 - 0x1e80];
    Sub5580 f5580[2];
    char pad6340[0x710b - 0x6340];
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
    char pad71f2[0x721e - 0x71f2];
    char f721e;
    char f721f;
    char pad7220[0x7238 - 0x7220];
    char f7238;
    char pad7239[0x72d0 - 0x7239];
} Player;
typedef void (*PlFunc)(Player *);
extern Fighter g_players[2];
extern PlFunc g_kraken_move_update_tab[];
extern void pl_mode10_update(Fighter *);
extern void pl_mode15_update(Fighter *);
extern signed char pl_step_motion(Fighter *);
extern void pl_start_motion(Fighter *, int, int);
extern signed char pl_landed(Fighter *, float);
extern char pl_get_hit_count_of_opponent(void *);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern void pl_set_jump_to_opponent(void *, float, float);
extern void obj_set_record_char(GameObject *, int);

void pl_kraken_mode13_update_v1(Player *p);
void pl_kraken_mode04_update(Player *p);
void pl_kraken_mode07_update(Player *p);

void pl_kraken_attack_update(Player *p)
{
    switch (p->f721f) {
    case 0:
    default:
        g_kraken_move_update_tab[p->f7238](p);
        break;
    case 1:
    case 3:
        pl_mode01_03_update((Fighter *)p);
        break;
    case 4:
        pl_kraken_mode04_update(p);
        break;
    case 5:
        pl_mode05_update((Fighter *)p);
        break;
    case 6:
        pl_mode06_update((Fighter *)p);
        break;
    case 7:
        pl_kraken_mode07_update(p);
        break;
    case 8:
        pl_mode08_update((Fighter *)p);
        break;
    case 9:
        pl_mode09_update((Fighter *)p);
        break;
    case 10:
        pl_mode10_update((Fighter *)p);
        break;
    case 11:
        pl_mode11_update((Fighter *)p);
        break;
    case 12:
        pl_mode12_update((Fighter *)p);
        break;
    case 13:
        switch (p->f721e) {
        case 0:
            pl_mode13_update((Fighter *)p);
            break;
        case 1:
            pl_kraken_mode13_update_v1(p);
            break;
        }
        break;
    case 14:
        pl_mode14_update(p);
        break;
    case 15:
        pl_mode15_update((Fighter *)p);
        break;
    }
}

void pl_kraken_move_update_default(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->f71aa) {
        pl_end_action_choose_state((Fighter *)p);
    }
}

void pl_kraken_mode13_update_v1(Player *p)
{
    Player *q;
    Vec3 v;

    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->f719e == 14) {
        thunk_math_mat_get_translate(
            (Joint *)((q = (Player *)&g_players[p->slot])->forms[q->f71f1].f840), &v);
        v.x += math_sin_angle16(p->angle) * 40.0f;
        v.z += math_cos_angle16(p->angle) * 40.0f;
        v.y += 30.0f;
        fx_spawn_table_burst(&v, 0, 2.0f);
    }
    if (p->f71aa) {
        pl_end_action_choose_state((Fighter *)p);
    }
}

void pl_kraken_mode04_phase0(Player *p)
{
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
    if (pl_step_motion((Fighter *)p)) {
        p->vel.x = p->vel.z = p->acc.x = p->acc.z = 0.0f;
        p->vel.y = -15.0f;
        p->acc.y = -1.0f;
        pl_start_motion((Fighter *)p, 1, 54);
        p->f71a8 = p->f71a9 = 1;
        p->step++;
    }
}

void pl_kraken_mode04_phase1(Player *p)
{
    pl_step_motion((Fighter *)p);
    if (p->partner->f71bc != 2 && p->pos.y > p->partner->pos.y && g_fighter_distance < 200.0f) {
        p->pos.x += (p->partner->pos.x - p->pos.x) / 6.0f;
        p->pos.z += (p->partner->pos.z - p->pos.z) / 6.0f;
    }
    if (p->f108 && pl_get_hit_count_of_opponent(p)) {
        pl_start_motion((Fighter *)p, 1, 55);
        p->step++;
        return;
    }
    if (pl_landed((Fighter *)p, 0.0f)) {
        pl_start_motion((Fighter *)p, 1, 146);
        p->f71a8 = p->f71a9 = 1;
        p->f710c = p->f710b = (p->f71a8, 1);
        pl_spawn_hit_effect_with_se((Fighter *)p);
        p->step = 4;
        return;
    }
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
}

void pl_kraken_mode04_phase2(Player *p)
{
    if (p->partner->f71bc != 2 && p->pos.y > p->partner->pos.y && g_fighter_distance < 200.0f) {
        p->pos.x += (p->partner->pos.x - p->pos.x) / 6.0f;
        p->pos.z += (p->partner->pos.z - p->pos.z) / 6.0f;
    }
    if (pl_step_motion((Fighter *)p)) {
        if (p->f108 && pl_get_hit_count_of_opponent(p)) {
            p->f71bc = 2;
            p->vel.x = math_cos_angle16(0x14000 - p->angle) * 1.0f;
            p->vel.z = math_sin_angle16(0x14000 - p->angle) * 1.0f;
            p->acc.x = p->acc.z = 0.0f;
            p->vel.y = 20.0f;
            p->acc.y = -1.5f;
            pl_start_motion((Fighter *)p, 1, 56);
            p->f71a8 = p->f71a9 = 1;
            p->f710c = p->f710b = (p->f71a8, 1);
            p->step++;
            return;
        }
        p->step = 4;
        p->f101 = 0;
        return;
    }
    pl_apply_motion_translation((Fighter *)p);
}

void pl_kraken_mode04_phase3(Player *p)
{
    pl_step_motion((Fighter *)p);
    if (p->vel.y < 0.0f && pl_landed((Fighter *)p, 0.0f)) {
        pl_start_motion((Fighter *)p, 1, 146);
        p->f71a8 = p->f71a9 = 1;
        pl_spawn_hit_effect_with_se((Fighter *)p);
        p->step++;
        return;
    }
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
}

void pl_kraken_mode04_phase4(Player *p)
{
    if (pl_step_motion((Fighter *)p)) {
        pl_end_action_choose_state((Fighter *)p);
    }
}

void pl_kraken_mode04_update(Player *p)
{
    switch (p->step) {
    case 0:
        pl_kraken_mode04_phase0(p);
        break;
    case 1:
        pl_kraken_mode04_phase1(p);
        break;
    case 2:
        pl_kraken_mode04_phase2(p);
        break;
    case 3:
        pl_kraken_mode04_phase3(p);
        break;
    case 4:
        pl_kraken_mode04_phase4(p);
        break;
    }
}

void pl_kraken_mode07_phase0(Player *p)
{
    p->f2d9 = 2;
    pl_step_motion((Fighter *)p);
    if (--p->fec <= 0) {
        p->f71bc = 2;
        p->angle = pl_angle_to_opponent((Fighter *)p);
        pl_set_jump_to_opponent(p, 8.0f, -0.75f);
        pl_start_motion((Fighter *)p, 1, 151);
        p->f71a8 = p->f71a9 = 1;
        p->fec = 8;
        p->fee = 3;
        p->ff0 = 2;
        obj_set_record_char((GameObject *)p, 66);
        p->step++;
    }
}

void pl_kraken_mode07_phase1(Player *p)
{
    if (--p->fec > 0) {
        p->f2d9 = 2;
    }
    pl_step_motion((Fighter *)p);
    if (p->f274 < 0.0f) {
        p->vel.y /= 2.0f;
    }
    if (p->vel.y < 0.0f && pl_landed((Fighter *)p, 0.0f)) {
        p->rot_x = 0;
        p->f710b = 0;
        pl_spawn_hit_effect_with_se((Fighter *)p);
        pl_start_motion((Fighter *)p, 1, 152);
        p->f71a8 = p->f71a9 = 1;
        p->step++;
        return;
    }
    if (p->f719e >= 3) {
        p->f710b = 3;
        p->f5580[p->f71f1].f268 += 0x2000;
    }
    if (p->f108) {
        if (--p->ff0 == 0 && p->fee) {
            obj_set_record_char((GameObject *)p, 82);
            p->fee--;
            p->ff0 = 2;
        }
    }
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
    p->rot_x = math_atan2_angle16(
        -p->vel.y, _builtin_sqrtf(math_pow_float(p->vel.x, 2.0f) + math_pow_float(p->vel.z, 2.0f)));
}

void pl_kraken_mode07_phase2(Player *p)
{
    if (pl_step_motion((Fighter *)p)) {
        pl_end_action_choose_state((Fighter *)p);
        return;
    }
    pl_apply_motion_translation((Fighter *)p);
}

void pl_kraken_mode07_update(Player *p)
{
    switch (p->step) {
    case 0:
        pl_kraken_mode07_phase0(p);
        break;
    case 1:
        pl_kraken_mode07_phase1(p);
        break;
    case 2:
        pl_kraken_mode07_phase2(p);
        break;
    }
}
