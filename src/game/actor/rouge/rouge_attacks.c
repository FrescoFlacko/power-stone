/* @unit 0c081130-0c0818c4 -macsave=1 -extra=a=400 */

#define OWN_g_players
#define OWN_pl_start_motion
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    int start;
    int end;
    int part;
    int step;
    int kind;
    float base;
    float inc;
} FxEntry;

typedef struct {
    signed char v[19];
} S19;

typedef struct {
    char pad0[0x840];
    float f840[16];
    char pad880[3520 - 0x880];
} PlForm;

typedef struct Player {
    char pad0[0x3 - 0x0];
    char slot;
    char pad4[0xa - 0x4];
    char step;
    char padb[0x30 - 0xb];
    int angle;
    char pad34[0x38 - 0x34];
    Vec3 vel;
    char pad44[0xec - 0x44];
    short fec;
    short fee;
    short ff0;
    char padf2[0x108 - 0xf2];
    char f108;
    char pad109[0x274 - 0x109];
    float f274;
    char pad278[0x2d9 - 0x278];
    char f2d9;
    char pad2da[0x300 - 0x2da];
    union {
        Joint part[2][20];
        PlForm form[2];
    } u;
    char pad1e80[0x71a8 - 0x1e80];
    char f71a8;
    char f71a9;
    char f71aa;
    char pad71ab[0x71bc - 0x71ab];
    char f71bc;
    char pad71bd[0x71f1 - 0x71bd];
    char f71f1;
    char pad71f2[0x721f - 0x71f2];
    char f721f;
    char pad7220[0x7238 - 0x7220];
    char f7238;
    char pad7239[0x72d0 - 0x7239];
} Player;

extern Player g_players[2];
extern FxEntry k_rouge_move_trail_windows[6][2];
extern S19 k_rouge_move_part_starts;
extern S19 k_rouge_move_part_models;
extern S19 k_rouge_move_part_ids;
extern void fx_spawn_rouge_sparks(Fighter *, Vec3 *, int, int, float);
extern void pl_start_motion(void *, char, char);
extern void (*g_rouge_move_update_tab[])(Player *);

void pl_rouge_mode07_update(Player *p);

void pl_rouge_move10_init(Player *p)
{
    pl_start_motion(p, 1, 2);
    p->fec = 1;
    p->fee = 0;
    p->ff0 = 0;
}

void pl_rouge_move11_init(Player *p)
{
    pl_start_motion(p, 1, 5);
    p->fec = 2;
    p->fee = 0;
    p->ff0 = 0;
}

void pl_rouge_move12_init(Player *p)
{
    pl_start_motion(p, 1, 0);
    p->fec = 3;
    p->fee = 0;
    p->ff0 = 0;
}

void pl_rouge_move13_init(Player *p)
{
    pl_start_motion(p, 1, 14);
    p->fec = 4;
    p->fee = 0;
    p->ff0 = 0;
}

void pl_rouge_move14_init(Player *p)
{
    pl_start_motion(p, 1, 1);
    p->fec = 5;
    p->fee = 0;
    p->ff0 = 0;
}

void pl_rouge_move15_init(Player *p)
{
    pl_start_motion(p, 1, 1);
}

void pl_rouge_move16_init(Player *p)
{
    pl_start_motion(p, 1, 2);
}

void pl_rouge_move17_init(Player *p)
{
    pl_start_motion(p, 1, 3);
}

void pl_rouge_move18_init(Player *p)
{
    pl_start_motion(p, 1, 5);
}

void pl_rouge_attack_update(Player *p)
{
    switch (p->f721f) {
    case 0:
    case 2:
        g_rouge_move_update_tab[p->f7238](p);
        break;
    case 7:
        pl_rouge_mode07_update(p);
        break;
    default:
        pl_falcon_state_update((Fighter *)p);
        break;
    }
}

void pl_rouge_attack_motion_update(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->f71aa) {
        pl_end_action_choose_state((Fighter *)p);
    }
}

void pl_rouge_move_update_trail_fx(Player *p)
{
    Player *q;
    Vec3 v;

    p->fee++;
    if (k_rouge_move_trail_windows[p->fec][0].start) {
        if (k_rouge_move_trail_windows[p->fec][0].start <= p->fee && k_rouge_move_trail_windows[p->fec][0].end >= p->fee) {
            thunk_math_mat_get_translate(
                &(q = &g_players[p->slot])->u.part[q->f71f1][k_rouge_move_trail_windows[p->fec][0].part], &v);
            if (p->fee % k_rouge_move_trail_windows[p->fec][0].step == 0) {
                fx_spawn_rouge_sparks((Fighter *)p, &v, k_rouge_move_trail_windows[p->fec][0].kind, 2,
                                k_rouge_move_trail_windows[p->fec][0].base +
                                    p->ff0 * k_rouge_move_trail_windows[p->fec][0].inc);
                p->ff0++;
            }
        }
    }
    if (k_rouge_move_trail_windows[p->fec][1].start) {
        if (k_rouge_move_trail_windows[p->fec][1].start <= p->fee && k_rouge_move_trail_windows[p->fec][1].end >= p->fee) {
            thunk_math_mat_get_translate(
                &(q = &g_players[p->slot])->u.part[q->f71f1][k_rouge_move_trail_windows[p->fec][1].part], &v);
            if (p->fee % k_rouge_move_trail_windows[p->fec][1].step == 0) {
                fx_spawn_rouge_sparks((Fighter *)p, &v, k_rouge_move_trail_windows[p->fec][1].kind, 2,
                                k_rouge_move_trail_windows[p->fec][1].base +
                                    p->ff0 * k_rouge_move_trail_windows[p->fec][1].inc);
                p->ff0++;
            }
        }
    }
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->f71aa) {
        pl_end_action_choose_state((Fighter *)p);
    }
}

void pl_rouge_move_update_part_fx(Player *p)
{
    signed char t0[19];
    signed char t1[19];
    signed char t2[19];
    signed char *a0;
    signed char *a1;
    signed char *a2;

    a0 = t0;
    *(S19 *)&t0 = k_rouge_move_part_starts;
    a1 = t1;
    *(S19 *)&t1 = k_rouge_move_part_models;
    a2 = t2;
    *(S19 *)&t2 = k_rouge_move_part_ids;

    if (a0[p->f7238] > 0) {
        if (++p->ff0 == a0[p->f7238]) {
            switch (a2[p->f7238]) {
            case 0:
                fx_spawn_on_player_part(p->slot, 0, 8, 0, a1[p->f7238], 67, &k_rouge_move_update_part_fx_from_a,
                                        &k_rouge_move_update_part_fx_to_a);
                break;
            case 1:
                fx_spawn_on_player_part(p->slot, 0, 14, 0, a1[p->f7238], 67, &k_rouge_move_update_part_fx_from_b,
                                        &k_rouge_move_update_part_fx_to_b);
                break;
            case 2:
                fx_spawn_on_player_part(p->slot, 0, 12, 0, a1[p->f7238], 67, &k_rouge_move_update_part_fx_from_a,
                                        &k_rouge_move_update_part_fx_to_a);
                break;
            case 3:
                fx_spawn_on_player_part(p->slot, 0, 17, 0, a1[p->f7238], 67, &k_rouge_move_update_part_fx_from_a,
                                        &k_rouge_move_update_part_fx_to_a);
                break;
            case 4:
                fx_spawn_on_player_part(p->slot, 0, 8, 0, a1[p->f7238], 67, &k_rouge_move_update_part_fx_from_a,
                                        &k_rouge_move_update_part_fx_to_a);
                fx_spawn_on_player_part(p->slot, 0, 12, 0, a1[p->f7238], 67, &k_rouge_move_update_part_fx_from_a,
                                        &k_rouge_move_update_part_fx_to_a);
                break;
            case 5:
                fx_spawn_on_player_part(p->slot, 0, 14, 0, a1[p->f7238], 67, &k_rouge_move_update_part_fx_from_b,
                                        &k_rouge_move_update_part_fx_to_b);
                fx_spawn_on_player_part(p->slot, 0, 17, 0, a1[p->f7238], 67, &k_rouge_move_update_part_fx_from_a,
                                        &k_rouge_move_update_part_fx_to_a);
                break;
            }
        }
    }
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->f71aa) {
        pl_end_action_choose_state((Fighter *)p);
    }
}

void pl_rouge_mode07_phase0(Player *p)
{
    p->f2d9 = 2;
    pl_step_motion((Fighter *)p);
    if (--p->fec <= 0) {
        p->f71bc = 2;
        p->angle = pl_angle_to_opponent((Fighter *)p);
        pl_set_jump_to_opponent(p, 35.0f, -3.5f);
        pl_start_motion(p, 1, 151);
        p->f71a8 = p->f71a9 = 1;
        p->fec = 2;
        p->step++;
    }
}

void pl_rouge_mode07_phase1(Player *p)
{
    if (--p->fec > 0) {
        p->f2d9 = 2;
    }
    if (p->f274 < 0.0f) {
        p->vel.y /= 2.0f;
    }
    pl_step_motion((Fighter *)p);
    if (p->vel.y < 0.0f && pl_landed((Fighter *)p, 0.0f)) {
        if (p->f108 && pl_get_hit_count_of_opponent(p)) {
            p->angle = pl_angle_to_opponent((Fighter *)p);
            p->fec = 20;
            p->fee = 0;
            pl_start_motion(p, 1, 152);
            p->f71a8 = p->f71a9 = 1;
            p->step++;
        } else {
            pl_change_state((Fighter *)p, 6, 0);
        }
        return;
    }
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
}

void pl_rouge_mode07_phase2(Player *p)
{
    Vec3 pos;

    if (p->fec) {
        p->fec--;
        thunk_math_mat_get_translate(
            (Joint *)g_players[p->slot].u.form[g_players[p->slot].f71f1].f840, &pos);
        if (p->fec % 3 == 0) {
            fx_spawn_rouge_sparks((Fighter *)p, &pos, 15, 0, 0.049999997f + 0.02f * p->fee);
            p->fee++;
        }
    }
    if (pl_step_motion((Fighter *)p)) {
        pl_end_action_choose_state((Fighter *)p);
        return;
    }
    pl_apply_motion_translation((Fighter *)p);
}

void pl_rouge_mode07_update(Player *p)
{
    switch (p->step) {
    case 0:
        pl_rouge_mode07_phase0(p);
        break;
    case 1:
        pl_rouge_mode07_phase1(p);
        break;
    case 2:
        pl_rouge_mode07_phase2(p);
        break;
    }
}
