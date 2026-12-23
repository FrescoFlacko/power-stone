/* @unit 0c07eaa4-0c080804 -macsave=1 -extra=a=400 */
/* Ayame: action mode dispatch, power-drive state 11 (six moves, each a small step machine), states 21, 22 and 31,
   the special throws and the scripted moves of their victims. */
#include "game/game.h"

typedef struct {
    Joint bone[20];
} Form;
typedef struct {
    char w[20];
} Command;
typedef struct {
    int frame, bone;
} HitKey;
typedef struct {
    unsigned char frame, bone;
    signed char hit;
} HitKey3;
typedef struct FighterView FighterView;
struct FighterView {
    signed char active;
    signed char visible; /* 0x0001 */
    signed char cls;
    signed char id; /* 0x0003 */
    signed char kind; /* 0x0004 */
    char p0005[0x0A - 5];
    signed char step; /* 0x000A */
    signed char step2; /* 0x000B */
    signed char step3; /* 0x000C */
    char p000d[0x1C - 0x0D];
    FighterView *target; /* 0x001C */
    Vec3 pos; /* 0x0020 */
    Rot3 rot; /* 0x002C */
    Vec3 vel; /* 0x0038 */
    Vec3 acc; /* 0x0044 */
    char p0050[0xEC - 0x50];
    short timer; /* 0x00EC */
    short count; /* 0x00EE */
    short count2; /* 0x00F0 */
    short count3; /* 0x00F2 */
    char p00f4[0x108 - 0xF4];
    signed char f108; /* 0x0108 */
    char p0109[0x2D4 - 0x109];
    float ground; /* 0x02D4 */
    char p02d8[0x300 - 0x2D8];
    Form forms[2]; /* 0x0300 */
    char p1e80[0x38E0 - 0x1E80];
    signed char f38e0; /* 0x38E0 */
    char p38e1[0x710A - 0x38E1];
    signed char f710a; /* 0x710A */
    char p710b[0x719E - 0x710B];
    unsigned short frame; /* 0x719E */
    char p71a0[0x71A8 - 0x71A0];
    signed char f71a8; /* 0x71A8 */
    signed char f71a9; /* 0x71A9 */
    signed char motion_done; /* 0x71AA */
    char p71ab[0x71BC - 0x71AB];
    signed char f71bc; /* 0x71BC */
    char p71bd[0x71E4 - 0x71BD];
    float gravity; /* 0x71E4 */
    char p71e8[0x71F1 - 0x71E8];
    signed char form; /* 0x71F1 */
    char p71f2[0x71F4 - 0x71F2];
    short gauge; /* 0x71F4 */
    char p71f6[0x7209 - 0x71F6];
    signed char special; /* 0x7209 */
    signed char f720a; /* 0x720A */
    char p720b[0x721F - 0x720B];
    signed char mode; /* 0x721F */
    char p7220[0x7223 - 0x7220];
    signed char move; /* 0x7223 */
    char p7224[0x7238 - 0x7224];
    signed char f7238; /* 0x7238 */
    char p7239[0x7243 - 0x7239];
    signed char f7243; /* 0x7243 */
    char p7244[0x7254 - 0x7244];
    float hit_y; /* 0x7254 */
    char p7258[0x72D0 - 0x7258];
};
extern ResModel g_spr_bank_player_fx[4];
extern void (*g_ayame_move_update_tab[])(FighterView *p);
extern Vec3 k_ayame_move2_step2_vel;
extern Vec3 k_ayame_petal_trail_from;
extern Vec3 k_ayame_petal_trail_to;
extern Command k_ayame_get_state28_action_commands[3];
extern int k_ayame_throw1_hit_frames[4];
extern int k_ayame_throw2_start_frame[];
extern HitKey k_ayame_throw2_hits[7];
extern HitKey3 k_ayame_throw3_hits[9];
extern int k_ayame_throw3_trail_cues[9][3];
extern float k_ayame_throw3_trail_heights[9];
extern int k_ayame_throw3_cam_frames[6];
extern signed char k_ayame_throw3_cam_shots_by_stage[16][6];
extern Vec3 k_ayame_throw3_trail_from;
extern Vec3 g_ayame_throw3_trail_to;
extern signed char g_stage_id;
extern FighterView g_players[2];
extern void pl_end_action_choose_state(Fighter *);
extern int pl_angle_to_opponent(Fighter *);
extern void pl_start_motion(FighterView *p, char bank, int motion);
extern signed char pl_step_motion(Fighter *);
extern void pl_apply_motion_translation(Fighter *);
extern void pl_apply_velocity(Fighter *);
extern void pl_apply_acceleration(Fighter *);
extern void pl_start_hit_freeze(void *, int);
extern void pl_enter_state_27_28(Fighter *, int);
extern char pl_get_hit_count_of_opponent(void *);
extern void pl_timer_arm_forever(Fighter *);
extern signed char hit_probe_step_max(Fighter *, float, float *);
extern signed char pl_is_attack_button_pressed(FighterView *p, int mask);
extern int game_should_end_effects(void);
extern void fx_spawn_ayame_spin_burst(FighterView *p);
extern void fx_spawn_ayame_state22_petals(GameObject *);
extern void fx_spawn_on_player_model_part(char id, int a, int b, ResModel *bank, int c, int d, int e, Vec3 *f,
                         Vec3 *g);
extern void fx_spawn_ayame_blade_step(FighterView *p, int kind);
extern void fx_spawn_state11_pulse(GameObject *, signed char, signed char);
extern void fx_spawn_ayame_move2_petal_spin(Vec3 *, char);
extern void fx_spawn_22(GameObject *);
extern void fx_spawn_ayame_chain(GameObject *);
extern void fx_spawn_ayame_state22_glint(Fighter *);
extern void fx_spawn_ayame_atk_flash(Fighter *);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern char pl_detect_special_input(void *, void *);
extern void pl_special_a_dispatch(Fighter *);
extern void pl_start_motion_owner(Fighter *, int, int);
extern void pl_step_motion_owner(Fighter *);
extern signed char pl_landed(Fighter *, float);
extern void obj_place_linked_ahead(Fighter *, int, float);
extern void obj_set_owner_hit_record(Fighter *, int);
extern void obj_force_owner_state27(Fighter *, int);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern void fx_spawn_hit_effect(Vec3 *pos, Rot3 *rot, int id, int kind);
extern void fx_spawn_ayame_throw3_flash(GameObject *, Vec3 *);
extern void fx_spawn_ayame_throw3_spin_pair(Vec3 *pos, char id);
extern void fx_spawn_ayame_throw3_sparks_default(Vec3 *pos, Rot3 *rot, signed char id);
extern void snd_play_side_se(char side, int id);
extern void cam_request_mode_03(int a, int id);
extern void cam_force_mode(int a, int id, int c);
extern void pl_mode01_03_update(Fighter *);
extern void pl_mode04_update(Fighter *);
extern void pl_mode05_update(Fighter *);
extern void pl_mode06_update(Fighter *);
extern void pl_mode07_update(Fighter *);
extern void pl_mode08_update(Fighter *);
extern void pl_mode09_update(Fighter *);
extern void pl_mode10_update(Fighter *);
extern void pl_mode11_update(Fighter *);
extern void pl_mode12_update(Fighter *);
extern void pl_mode13_update(Fighter *);
extern void pl_mode14_update(void *);
extern void pl_mode15_update(Fighter *);

#define DEG(d) ((int)((float)(d)*65536.0f / 360.0f + 0.5f) & 0xFFFF)
#define MOTION_FLAGS(p) (p)->f71a8 = (p)->f71a9 = 1
#define USE_GAUGE(p, n)          \
    if (((p)->gauge -= (n)) < 0) \
    (p)->gauge = 0
#define SPAWN_AURA(p)                                                                       \
    fx_spawn_on_player_model_part(id, 0, 7, &g_spr_bank_player_fx[id = (p)->id], 22, 30, 82, &k_ayame_petal_trail_from, \
                 &k_ayame_petal_trail_to)

#define RIVAL(p) (&g_players[1 - (p)->id])
#define BONE_POS(f, n, v) thunk_math_mat_get_translate(&(q = (f))->forms[q->form].bone[n], v)

static void ayame_move1(FighterView *p);
static void ayame_move1_step0(FighterView *p);
static void ayame_move1_step1(FighterView *p);
static void ayame_move1_step2(FighterView *p);
static void ayame_move1_step3(FighterView *p);
static void ayame_move1_step4(FighterView *p);
static void ayame_move1_step5(FighterView *p);
static void ayame_move2(FighterView *p);
static void ayame_move2_step0(FighterView *p);
static void ayame_move2_step1(FighterView *p);
static void ayame_move2_step2(FighterView *p);
static void ayame_move2_step3(FighterView *p);
static void ayame_move2_step4(FighterView *p);
static void ayame_move2_step5(FighterView *p);
static void ayame_move3(FighterView *p);
static void ayame_move3_step0(FighterView *p);
static void ayame_move3_step1(FighterView *p);
static void ayame_move3_step2(FighterView *p);
static void ayame_move3_step3(FighterView *p);
static void ayame_move3_step4(FighterView *p);
static void ayame_move3_step5(FighterView *p);
static void ayame_move5(FighterView *p);
static void ayame_move5_step0(FighterView *p);
static void ayame_move5_step1(FighterView *p);
static void ayame_move5_step2(FighterView *p);
static void ayame_move5_step3(FighterView *p);
static void ayame_move5_step4(FighterView *p);
static void ayame_move5_step5(FighterView *p);
static void ayame_move6(FighterView *p);
static void ayame_move6_step0(FighterView *p);
static void ayame_move6_step1(FighterView *p);
static void ayame_move6_step2(FighterView *p);
static void ayame_move6_step3(FighterView *p);
static void ayame_move6_step4(FighterView *p);
static void ayame_move6_step5(FighterView *p);
static void ayame_move7(FighterView *p);
static void ayame_move7_step0(FighterView *p);
static void ayame_move7_step1(FighterView *p);
static void ayame_move7_step2(FighterView *p);
static void ayame_move7_step3(FighterView *p);
static void ayame_move7_step4(FighterView *p);
static void ayame_move7_step5(FighterView *p);
static void ayame_throw1(FighterView *p);
static void ayame_throw1_step0(FighterView *p);
static void ayame_throw1_step1(FighterView *p);
static void ayame_throw2(FighterView *p);
static void ayame_throw2_step0(FighterView *p);
static void ayame_throw2_step1(FighterView *p);
static void ayame_throw2_step2(FighterView *p);
static void ayame_throw2_step3(FighterView *p);
static void ayame_throw2_step4(FighterView *p);
static void ayame_throw3(FighterView *p);
static void ayame_throw3_step0(FighterView *p);
static void ayame_throw3_step1(FighterView *p);
static void ayame_victim2(FighterView *p);
static void ayame_victim3(FighterView *p);

void pl_ayame_attack_update(FighterView *p)
{
    switch (p->mode) {
    case 0:
    case 2:
        g_ayame_move_update_tab[p->f7238](p);
        break;
    case 1:
    case 3:
        pl_mode01_03_update((Fighter *)p);
        break;
    case 4:
        pl_mode04_update((Fighter *)p);
        break;
    case 5:
        pl_mode05_update((Fighter *)p);
        break;
    case 6:
        pl_mode06_update((Fighter *)p);
        break;
    case 7:
        pl_mode07_update((Fighter *)p);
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
        pl_mode13_update((Fighter *)p);
        break;
    case 14:
        pl_mode14_update(p);
        break;
    case 15:
        pl_mode15_update((Fighter *)p);
        break;
    default:
        pl_end_action_choose_state((Fighter *)p);
        break;
    }
}

void pl_ayame_state11_update(FighterView *p)
{
    switch (p->move) {
    case 1:
        ayame_move1(p);
        break;
    case 3:
        ayame_move3(p);
        break;
    case 2:
    case 4:
        ayame_move2(p);
        break;
    case 5:
        ayame_move5(p);
        break;
    case 7:
        ayame_move7(p);
        break;
    case 6:
    case 8:
        ayame_move6(p);
        break;
    default:
        pl_end_action_choose_state((Fighter *)p);
        break;
    }
}

static void ayame_move1(FighterView *p)
{
    switch (p->step) {
    case 0:
        ayame_move1_step0(p);
        break;
    case 1:
        ayame_move1_step1(p);
        break;
    case 2:
        ayame_move1_step2(p);
        break;
    case 3:
        ayame_move1_step3(p);
        break;
    case 4:
        ayame_move1_step4(p);
        break;
    case 5:
        ayame_move1_step5(p);
        break;
    }
}

static void ayame_move1_step0(FighterView *p)
{
    char id;

    p->rot.y = pl_angle_to_opponent((Fighter *)p);
    pl_start_motion(p, 1, 99);
    MOTION_FLAGS(p);
    p->step++;
    p->step2 = 0;
    p->timer = 0;
    USE_GAUGE(p, 288.0f);
    SPAWN_AURA(p);
}

static void ayame_move1_step1(FighterView *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    p->timer++;
    if (p->frame > 30 && p->gauge > 0) {
        if (pl_is_attack_button_pressed(p, 0x400)) {
            p->step++;
            return;
        }
    }
    switch (p->step2) {
    case 0:
        if (p->timer >= 3) {
            p->step2++;
            p->timer = 0;
            p->f38e0 = 0;
            fx_spawn_ayame_blade_step(p, 11);
        }
        break;
    case 1:
        if (p->timer >= 10) {
            p->step2++;
            p->timer = 0;
            p->count = 0;
            p->rot.y = pl_angle_to_opponent((Fighter *)p);
            fx_spawn_state11_pulse((GameObject *)p, p->count, 0);
        }
        break;
    case 2:
        if (p->timer >= 5) {
            p->timer = 0;
            p->count++;
            p->rot.y = pl_angle_to_opponent((Fighter *)p);
            fx_spawn_state11_pulse((GameObject *)p, p->count, 0);
            if (p->count >= 2) {
                p->f38e0 = 1;
                p->step2++;
                p->timer = 0;
            }
        }
        break;
    default:
        if (p->motion_done) {
            pl_end_action_choose_state((Fighter *)p);
        }
        break;
    }
}

static void ayame_move1_step2(FighterView *p)
{
    char id;

    p->rot.y = pl_angle_to_opponent((Fighter *)p);
    pl_start_motion(p, 1, 99);
    MOTION_FLAGS(p);
    p->step++;
    p->step2 = 0;
    p->timer = 0;
    USE_GAUGE(p, 288.0f);
    SPAWN_AURA(p);
}

static void ayame_move1_step3(FighterView *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    p->timer++;
    switch (p->step2) {
    case 0:
        if (p->timer >= 3) {
            p->step2++;
            p->timer = 0;
            p->f38e0 = 0;
            fx_spawn_ayame_blade_step(p, 11);
        }
        break;
    case 1:
        if (p->timer >= 10) {
            p->step2++;
            p->timer = 0;
            p->count = 0;
            p->rot.y = pl_angle_to_opponent((Fighter *)p);
            fx_spawn_state11_pulse((GameObject *)p, p->count, 0);
        }
        break;
    case 2:
        if (p->timer >= 5) {
            p->timer = 0;
            p->count++;
            p->rot.y = pl_angle_to_opponent((Fighter *)p);
            fx_spawn_state11_pulse((GameObject *)p, p->count, 1);
            if (p->count >= 2) {
                p->f38e0 = 1;
                p->step2++;
                p->timer = 0;
            }
        }
        break;
    default:
        if (p->motion_done) {
            pl_end_action_choose_state((Fighter *)p);
        }
        break;
    }
}

static void ayame_move1_step4(FighterView *p)
{
}

static void ayame_move1_step5(FighterView *p)
{
}

static void ayame_move2(FighterView *p)
{
    switch (p->step) {
    case 0:
        ayame_move2_step0(p);
        break;
    case 1:
        ayame_move2_step1(p);
        break;
    case 2:
        ayame_move2_step2(p);
        break;
    case 3:
        ayame_move2_step3(p);
        break;
    case 4:
        ayame_move2_step4(p);
        break;
    case 5:
        ayame_move2_step5(p);
        break;
    }
}

static void ayame_move2_step0(FighterView *p)
{
    pl_start_motion(p, 1, 97);
    MOTION_FLAGS(p);
    p->step++;
    USE_GAUGE(p, 240.0f);
    fx_spawn_ayame_spin_burst(p);
}

static void ayame_move2_step1(FighterView *p)
{
    if (pl_step_motion((Fighter *)p)) {
        p->step++;
        p->timer = 0;
        p->acc.x = (float)p->rot.y;
    }
}

static void ayame_move2_step2(FighterView *p)
{
    int i;

    p->rot.y = (int)p->acc.x + DEG(p->timer * p->timer) * 4;
    if (p->timer++ >= 10) {
        for (i = 0; i < 6; i++) {
            fx_spawn_ayame_move2_petal_spin(&p->pos, p->id);
        }
        p->visible = 0;
        p->timer = 0;
        p->step++;
        p->vel = k_ayame_move2_step2_vel;
        p->acc = k_ayame_move2_step2_vel;
    }
}

static void ayame_move2_step3(FighterView *p)
{
    if (p->timer++ >= 15) {
        p->visible = 1;
        p->timer = 10;
        p->step++;
        if (p->f71bc == 0) {
            p->pos.y += 250.0f;
            p->f71bc = 2;
        } else {
            p->pos.y = p->ground + -1.0f;
            p->f71bc = 0;
        }
    }
}

static void ayame_move2_step4(FighterView *p)
{
    p->rot.y = (int)p->acc.x - DEG(p->timer * p->timer) * 4;
    if (--p->timer < 0) {
        pl_end_action_choose_state((Fighter *)p);
    }
}

static void ayame_move2_step5(FighterView *p)
{
    if (pl_step_motion((Fighter *)p)) {
        pl_end_action_choose_state((Fighter *)p);
    }
}

static void ayame_move3(FighterView *p)
{
    switch (p->step) {
    case 0:
        ayame_move3_step0(p);
        break;
    case 1:
        ayame_move3_step1(p);
        break;
    case 2:
        ayame_move3_step2(p);
        break;
    case 3:
        ayame_move3_step3(p);
        break;
    case 4:
        ayame_move3_step4(p);
        break;
    case 5:
        ayame_move3_step5(p);
        break;
    }
}

static void ayame_move3_step0(FighterView *p)
{
    char id;

    pl_start_motion(p, 1, 101);
    MOTION_FLAGS(p);
    p->step++;
    p->step2 = 0;
    p->timer = 0;
    USE_GAUGE(p, 288.0f);
    SPAWN_AURA(p);
}

static void ayame_move3_step1(FighterView *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    p->timer++;
    if (p->frame > 30 && p->gauge > 0) {
        if (pl_is_attack_button_pressed(p, 0x400)) {
            p->step++;
            return;
        }
    }
    switch (p->step2) {
    case 0:
        if (p->timer >= 3) {
            p->step2++;
            p->timer = 0;
            p->f38e0 = 0;
            fx_spawn_ayame_blade_step(p, 15);
        }
        break;
    case 1:
        if (p->timer >= 14) {
            p->step2++;
            p->timer = 0;
            p->count = 0;
            p->rot.y = pl_angle_to_opponent((Fighter *)p);
            fx_spawn_state11_pulse((GameObject *)p, p->count, 0);
        }
        break;
    case 2:
        if (p->timer >= 5) {
            p->timer = 0;
            p->count++;
            p->rot.y = pl_angle_to_opponent((Fighter *)p);
            fx_spawn_state11_pulse((GameObject *)p, p->count, 0);
            if (p->count >= 2) {
                p->f38e0 = 1;
                p->step2++;
                p->timer = 0;
            }
        }
        break;
    default:
        if (p->motion_done) {
            p->vel.y = 0.0f;
            pl_end_action_choose_state((Fighter *)p);
        }
        break;
    }
}

static void ayame_move3_step2(FighterView *p)
{
    char id;

    p->rot.y = pl_angle_to_opponent((Fighter *)p);
    pl_start_motion(p, 1, 101);
    MOTION_FLAGS(p);
    p->step++;
    p->step2 = 0;
    p->timer = 0;
    USE_GAUGE(p, 288.0f);
    SPAWN_AURA(p);
}

static void ayame_move3_step3(FighterView *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    p->timer++;
    switch (p->step2) {
    case 0:
        if (p->timer >= 3) {
            p->step2++;
            p->timer = 0;
            p->f38e0 = 0;
            fx_spawn_ayame_blade_step(p, 15);
        }
        break;
    case 1:
        if (p->timer >= 10) {
            p->step2++;
            p->timer = 0;
            p->count = 0;
            p->rot.y = pl_angle_to_opponent((Fighter *)p);
            fx_spawn_state11_pulse((GameObject *)p, p->count, 0);
        }
        break;
    case 2:
        if (p->timer >= 5) {
            p->timer = 0;
            p->count++;
            p->rot.y = pl_angle_to_opponent((Fighter *)p);
            fx_spawn_state11_pulse((GameObject *)p, p->count, 1);
            if (p->count >= 2) {
                p->f38e0 = 1;
                p->step2++;
                p->timer = 0;
            }
        }
        break;
    default:
        if (p->motion_done) {
            p->vel.y = 0.0f;
            pl_end_action_choose_state((Fighter *)p);
        }
        break;
    }
}

static void ayame_move3_step4(FighterView *p)
{
}

static void ayame_move3_step5(FighterView *p)
{
}

static void ayame_move5(FighterView *p)
{
    switch (p->step) {
    case 0:
        ayame_move5_step0(p);
        break;
    case 1:
        ayame_move5_step1(p);
        break;
    case 2:
        ayame_move5_step2(p);
        break;
    case 3:
        ayame_move5_step3(p);
        break;
    case 4:
        ayame_move5_step4(p);
        break;
    case 5:
        ayame_move5_step5(p);
        break;
    }
}

static void ayame_move5_step0(FighterView *p)
{
    char id;

    pl_start_motion(p, 1, 103);
    MOTION_FLAGS(p);
    p->step++;
    p->timer = p->step2 = 0;
    p->rot.y = pl_angle_to_opponent((Fighter *)p);
    SPAWN_AURA(p);
    pl_start_hit_freeze(p, 0);
}

static void ayame_move5_step1(FighterView *p)
{
    p->timer++;
    switch (p->step2) {
    case 0:
        if (p->timer >= 3) {
            p->step2++;
            p->timer = 0;
            p->f38e0 = 0;
            fx_spawn_ayame_blade_step(p, 29);
        }
        break;
    case 1:
        if (p->timer == 28) {
            fx_spawn_22((GameObject *)p);
        }
        break;
    }
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->timer >= 90) {
        pl_end_action_choose_state((Fighter *)p);
    }
}

static void ayame_move5_step2(FighterView *p)
{
}

static void ayame_move5_step3(FighterView *p)
{
}

static void ayame_move5_step4(FighterView *p)
{
}

static void ayame_move5_step5(FighterView *p)
{
}

static void ayame_move6(FighterView *p)
{
    switch (p->step) {
    case 0:
        ayame_move6_step0(p);
        break;
    case 1:
        ayame_move6_step1(p);
        break;
    case 2:
        ayame_move6_step2(p);
        break;
    case 3:
        ayame_move6_step3(p);
        break;
    case 4:
        ayame_move6_step4(p);
        break;
    case 5:
        ayame_move6_step5(p);
        break;
    }
}

static void ayame_move6_step0(FighterView *p)
{
    p->rot.y = pl_angle_to_opponent((Fighter *)p);
    pl_start_motion(p, 1, 105);
    MOTION_FLAGS(p);
    p->step++;
    p->timer = p->step2 = 0;
    p->vel.x = math_cos_angle16(-p->rot.y + 0x14000) * 30.0f;
    p->vel.y = 0.0f;
    p->vel.z = math_sin_angle16(-p->rot.y + 0x14000) * 30.0f;
    p->acc.x = p->vel.x / 30.0f;
    p->acc.y = 0.0f;
    p->acc.z = p->vel.z / 30.0f;
    p->f7243 = 4;
    fx_spawn_ayame_chain((GameObject *)p);
    pl_start_hit_freeze(p, 0);
}

static void ayame_move6_step1(FighterView *p)
{
    p->timer++;
    switch (p->step2) {
    case 0:
        pl_step_motion((Fighter *)p);
        if (!game_should_end_effects() && p->target->kind != 10 && p->f108 &&
            pl_get_hit_count_of_opponent(p)) {
            p->step++;
            return;
        }
        if (hit_probe_step_max((Fighter *)p, 60.0f, &p->hit_y) == 2) {
            if (--p->f7243 == 0) {
                p->pos.y += p->hit_y;
                p->f7243 = 4;
            }
        } else {
            p->f7243 = 4;
        }
        if (p->timer >= 20) {
            p->step2++;
            pl_start_motion(p, 0, 26);
            p->acc.x = -p->vel.x / 40.0f;
            p->acc.y = p->gravity;
            p->acc.z = -p->vel.z / 40.0f;
        }
        break;
    default:
        pl_apply_acceleration((Fighter *)p);
        if (pl_step_motion((Fighter *)p)) {
            pl_end_action_choose_state((Fighter *)p);
        }
        break;
    }
    pl_apply_velocity((Fighter *)p);
}

static void ayame_move6_step2(FighterView *p)
{
    p->f720a = 0;
    pl_enter_state_27_28((Fighter *)p, 3);
}

static void ayame_move6_step3(FighterView *p)
{
}

static void ayame_move6_step4(FighterView *p)
{
}

static void ayame_move6_step5(FighterView *p)
{
}

static void ayame_move7(FighterView *p)
{
    switch (p->step) {
    case 0:
        ayame_move7_step0(p);
        break;
    case 1:
        ayame_move7_step1(p);
        break;
    case 2:
        ayame_move7_step2(p);
        break;
    case 3:
        ayame_move7_step3(p);
        break;
    case 4:
        ayame_move7_step4(p);
        break;
    case 5:
        ayame_move7_step5(p);
        break;
    }
}

static void ayame_move7_step0(FighterView *p)
{
    char id;

    pl_start_motion(p, 1, 104);
    MOTION_FLAGS(p);
    p->step++;
    p->timer = p->step2 = 0;
    p->rot.y = pl_angle_to_opponent((Fighter *)p);
    SPAWN_AURA(p);
    pl_start_hit_freeze(p, 0);
}

static void ayame_move7_step1(FighterView *p)
{
    p->timer++;
    switch (p->step2) {
    case 0:
        if (p->timer >= 3) {
            p->step2++;
            p->timer = 0;
            p->f38e0 = 0;
            fx_spawn_ayame_blade_step(p, 28);
        }
        break;
    case 1:
        if (p->timer == 27) {
            fx_spawn_22((GameObject *)p);
        }
        break;
    }
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->timer >= 90) {
        p->vel.y = 0.0f;
        pl_end_action_choose_state((Fighter *)p);
    }
}

static void ayame_move7_step2(FighterView *p)
{
}

static void ayame_move7_step3(FighterView *p)
{
}

static void ayame_move7_step4(FighterView *p)
{
}

static void ayame_move7_step5(FighterView *p)
{
}

void pl_ayame_state21_update(FighterView *p)
{
    switch (p->step) {
    case 0:
        switch (p->step2) {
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
        MOTION_FLAGS(p);
        p->step++;
        break;
    case 1:
        pl_step_motion((Fighter *)p);
        break;
    }
}

void pl_ayame_state22_phase0(FighterView *p)
{
    if (p->step2) {
        fx_spawn_ayame_state22_petals((GameObject *)p);
        pl_start_motion(p, 3, 0);
    } else {
        fx_spawn_ayame_state22_glint((Fighter *)p);
        pl_start_motion(p, 3, 1);
    }
    MOTION_FLAGS(p);
    p->step++;
}

void pl_ayame_state22_phase1(FighterView *p)
{
    if (pl_step_motion((Fighter *)p)) {
        pl_end_action_choose_state((Fighter *)p);
    }
}

void pl_ayame_state22_update(FighterView *p)
{
    switch (p->step) {
    case 0:
        pl_ayame_state22_phase0(p);
        break;
    case 1:
        pl_ayame_state22_phase1(p);
        break;
    }
}

void pl_ayame_state31_phase0(FighterView *p)
{
    pl_timer_arm_forever((Fighter *)p);
    pl_start_motion(p, 3, 7);
    fx_spawn_ayame_atk_flash((Fighter *)p);
    MOTION_FLAGS(p);
    p->step2++;
}

void pl_ayame_state31_phase1(FighterView *p)
{
    if (pl_step_motion((Fighter *)p)) {
        p->step++;
    }
}

void pl_ayame_state31_update(FighterView *p)
{
    switch (p->step2) {
    case 0:
        pl_ayame_state31_phase0(p);
        break;
    case 1:
        pl_ayame_state31_phase1(p);
        break;
    }
}

int pl_ayame_get_state28_action(FighterView *p)
{
    if (pl_detect_special_input(p, &k_ayame_get_state28_action_commands[1])) {
        return 1;
    }
    if (pl_detect_special_input(p, &k_ayame_get_state28_action_commands[0])) {
        return 0;
    }
    if (pl_detect_special_input(p, &k_ayame_get_state28_action_commands[2])) {
        return 2;
    }
    return 99;
}

void pl_ayame_special_move_dispatch(FighterView *p)
{
    switch (p->special) {
    case 0:
        ayame_throw1(p);
        break;
    case 1:
        pl_special_a_dispatch((Fighter *)p);
        break;
    case 2:
        ayame_throw2(p);
        break;
    case 3:
        ayame_throw3(p);
        break;
    }
}

static void ayame_throw1(FighterView *p)
{
    switch (p->step) {
    case 0:
        ayame_throw1_step0(p);
        break;
    case 1:
        ayame_throw1_step1(p);
        break;
    }
}

static void ayame_throw1_step0(FighterView *p)
{
    pl_start_motion(p, 4, 1);
    MOTION_FLAGS(p);
    pl_start_motion_owner((Fighter *)p->target, 4, 49);
    MOTION_FLAGS(p->target);
    if (!p->target->form) {
        p->target->f710a = 1;
    }
    obj_place_linked_ahead((Fighter *)p, 0, 150.0f);
    p->target->step = 1;
    p->timer = 0;
    p->count = 0;
    p->count2 = 0;
    p->step++;
}

static void ayame_throw1_step1(FighterView *p)
{
    Vec3 v;
    FighterView *q;

    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->count2 == 0) {
        pl_step_motion_owner((Fighter *)p->target);
        pl_apply_motion_translation((Fighter *)p->target);
    }
    p->timer++;
    if (p->count < 4 && p->timer == k_ayame_throw1_hit_frames[p->count]) {
        p->count++;
        BONE_POS(RIVAL(p), 0, &v);
        fx_spawn_hit_effect(&v, &p->rot, p->id, 1);
        obj_set_owner_hit_record((Fighter *)p, 49);
        snd_play_side_se(1 - p->id, 3);
    }
    if (p->timer == k_ayame_throw2_start_frame[0] && p->count2 == 0) {
        p->count2 = 1;
        obj_set_owner_hit_record((Fighter *)p, 48);
        obj_force_owner_state27((Fighter *)p, 48);
    }
    if (p->motion_done) {
        pl_end_action_choose_state((Fighter *)p);
        MOTION_FLAGS(p);
    }
}

static void ayame_throw2(FighterView *p)
{
    switch (p->step) {
    case 0:
        ayame_throw2_step0(p);
        break;
    case 1:
        ayame_throw2_step1(p);
        break;
    case 2:
        ayame_throw2_step2(p);
        break;
    case 3:
        ayame_throw2_step3(p);
        break;
    case 4:
        ayame_throw2_step4(p);
        break;
    }
}

static void ayame_throw2_step0(FighterView *p)
{
    obj_place_linked_ahead((Fighter *)p, 0, 0.0f);
    p->target->pos.y = p->pos.y;
    pl_start_motion(p, 4, 3);
    MOTION_FLAGS(p);
    if (!p->target->form) {
        p->target->f710a = 1;
    }
    p->step++;
    p->timer = 0;
    p->count = 0;
    p->count3 = 0;
    p->target->step = 0;
    p->target->step2 = 2;
    p->target->step3 = 0;
    p->target->timer = 0;
    p->target->count = 0;
}

static void ayame_throw2_step1(FighterView *p)
{
    Vec3 v;
    FighterView *q;

    p->timer++;
    if (p->count < 6 && p->timer == k_ayame_throw2_hits[p->count].frame) {
        p->count++;
        BONE_POS(RIVAL(p), k_ayame_throw2_hits[p->count].bone, &v);
        fx_spawn_hit_effect(&v, &p->rot, p->id, 1);
        if (p->count != 0) {
            if (p->count == 6) {
                obj_set_owner_hit_record((Fighter *)p, 52);
                p->count3 = 1;
            } else {
                obj_set_owner_hit_record((Fighter *)p, 50);
            }
        }
        snd_play_side_se(1 - p->id, 3);
    }
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->motion_done) {
        p->step++;
    }
}

static void ayame_throw2_step2(FighterView *p)
{
    p->step++;
    pl_start_motion(p, 4, 4);
    MOTION_FLAGS(p);
    p->vel = k_ayame_move2_step2_vel;
    p->vel.y = -7.0f;
    p->acc = k_ayame_move2_step2_vel;
    p->acc.y = -1.0f;
}

static void ayame_throw2_step3(FighterView *p)
{
    pl_step_motion((Fighter *)p);
    if (pl_landed((Fighter *)p, 0.0f)) {
        p->step++;
        pl_start_motion(p, 1, 146);
        MOTION_FLAGS(p);
        return;
    }
    p->vel.y += p->acc.y;
    p->pos.y += p->vel.y;
}

static void ayame_throw2_step4(FighterView *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->motion_done) {
        pl_end_action_choose_state((Fighter *)p);
    }
}

static void ayame_throw3(FighterView *p)
{
    switch (p->step) {
    case 0:
        ayame_throw3_step0(p);
        break;
    case 1:
        ayame_throw3_step1(p);
        break;
    }
}

static void ayame_throw3_step0(FighterView *p)
{
    obj_place_linked_ahead((Fighter *)p, 0, 142.0f);
    p->target->pos.y = p->pos.y;
    pl_start_motion(p, 1, 112);
    MOTION_FLAGS(p);
    if (!p->target->form) {
        p->target->f710a = 1;
    }
    p->step++;
    p->target->step = 0;
    p->target->step2 = 3;
    p->target->step3 = 0;
    p->timer = 0;
    p->count = 0;
    p->count2 = 0;
    p->count3 = 0;
}

static void ayame_throw3_step1(FighterView *p)
{
    Vec3 v;
    FighterView *q;
    int *k;
    char id;

    if (p->count < 9 && p->timer == k_ayame_throw3_hits[p->count].frame) {
        BONE_POS(RIVAL(p), k_ayame_throw3_hits[p->count].bone, &v);
        fx_spawn_hit_effect(&v, &p->rot, p->id, 3);
        if (p->count < 6) {
            snd_play_side_se(1 - p->id, 3);
        } else {
            snd_play_side_se(1 - p->id, 20);
        }
        obj_set_owner_hit_record((Fighter *)p, k_ayame_throw3_hits[p->count].hit);
        p->count++;
    }
    if (p->count2 < 6 && p->timer == k_ayame_throw3_cam_frames[p->count2]) {
        cam_request_mode_03(k_ayame_throw3_cam_shots_by_stage[g_stage_id][p->count2], p->id);
        p->count2++;
    }
    if (p->count3 < 7) {
        if (p->count3 > 0) {
            if (p->timer == k_ayame_throw3_trail_cues[p->count3][0] - 1) {
                BONE_POS(&g_players[p->id], 0, &v);
                fx_spawn_ayame_throw3_flash((GameObject *)p, &v);
            }
        }
    }
    if (p->count3 < 9 && p->timer == k_ayame_throw3_trail_cues[p->count3][0]) {
        g_ayame_throw3_trail_to.y = k_ayame_throw3_trail_heights[p->count3];
        fx_spawn_on_player_model_part(id, 0, k[1], &g_spr_bank_player_fx[id = p->id], 22,
                     (signed char)(k = k_ayame_throw3_trail_cues[p->count3])[2], 82, &k_ayame_throw3_trail_from,
                     &g_ayame_throw3_trail_to);
        p->count3++;
    }
    if (p->timer == 196) {
        BONE_POS(&g_players[p->id], 8, &v);
        fx_spawn_ayame_throw3_spin_pair(&v, p->id);
    }
    if (p->timer == 195) {
        fx_spawn_ayame_throw3_sparks_default(&p->pos, &p->rot, p->id);
    }
    if (p->timer == 205) {
        fx_spawn_ayame_throw3_sparks_default(&p->pos, &p->rot, p->id);
    }
    p->timer++;
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->motion_done) {
        p->vel = k_ayame_move2_step2_vel;
        p->acc = k_ayame_move2_step2_vel;
        pl_end_action_choose_state((Fighter *)p);
        MOTION_FLAGS(p);
        cam_force_mode(0, p->id, 64);
    }
}

void pl_ayame_victim_dispatch(FighterView *p)
{
    switch (p->step2) {
    case 0:
    case 1:
    case 2:
        ayame_victim2(p);
        break;
    case 3:
        ayame_victim3(p);
        break;
    }
}

static void ayame_victim2(FighterView *p)
{
    if (++p->timer > 102) {
        p->vel.y += p->acc.y;
        p->pos.y += p->vel.y;
    }
    if (p->target->count3 && pl_landed((Fighter *)p, 0.0f)) {
        obj_force_owner_state27((Fighter *)p->target, 50);
        return;
    }
    switch (p->step3) {
    case 0:
        pl_start_motion_owner((Fighter *)p, 4, 55);
        MOTION_FLAGS(p);
        p->vel.y = -15.0f;
        p->acc.y = -2.0f;
        p->step3++;
        break;
    case 1:
        pl_step_motion_owner((Fighter *)p);
        pl_apply_motion_translation((Fighter *)p);
        if (p->motion_done) {
            p->step3++;
        }
        break;
    case 2:
        pl_start_motion_owner((Fighter *)p, 4, 56);
        p->step3++;
        break;
    case 3:
        pl_step_motion_owner((Fighter *)p);
        break;
    }
}

static void ayame_victim3(FighterView *p)
{
    switch (p->step3) {
    case 0:
        pl_start_motion_owner((Fighter *)p, 1, 113);
        MOTION_FLAGS(p);
        p->step3++;
        break;
    case 1:
        pl_step_motion_owner((Fighter *)p);
        pl_apply_motion_translation((Fighter *)p);
        if (p->motion_done) {
            p->step3++;
            p->vel = k_ayame_move2_step2_vel;
            p->acc = k_ayame_move2_step2_vel;
            p->vel.y = -20.0f;
        }
        break;
    case 2:
        pl_apply_velocity((Fighter *)p);
        if (pl_landed((Fighter *)p, 0.0f)) {
            obj_force_owner_state27((Fighter *)p->target, 124);
        }
        break;
    default:
        pl_step_motion((Fighter *)p);
        pl_apply_motion_translation((Fighter *)p);
        if (p->motion_done) {
            pl_end_action_choose_state((Fighter *)p);
        }
        break;
    }
}
