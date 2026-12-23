/* @unit 0c068e10-0c0691c4 -macsave=1 */

#define OWN_snd_play_hit_se
#define OWN_fx_spawn_hit_effect
#define OWN_g_players
#define OWN_obj_force_owner_state27
#define OWN_obj_place_linked_ahead
#define OWN_obj_set_owner_hit_record
#define OWN_pl_start_motion
#define OWN_pl_start_motion_owner
#define OWN_pl_step_motion
#define OWN_pl_step_motion_owner
#define OWN_snd_play_char_voice
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"

typedef float Mat[16];

typedef struct Player {
    char pad0[0x3 - 0x0];
    char slot;
    char pad4[0xa - 0x4];
    char step;
    char phase;
    char sub;
    char padd[0x1c - 0xd];
    struct Player *partner;
    Vec3 pos;
    int rx;
    int angle;
    char pad34[0xec - 0x34];
    short fec;
    short fee;
    char padf0[0x300 - 0xf0];
    Mat forms[2][55];
    char pad1e80[0x710a - 0x1e80];
    char f710a;
    char f710b;
    char f710c;
    char pad710d[0x719e - 0x710d];
    unsigned short f719e;
    char pad71a0[0x71a8 - 0x71a0];
    char f71a8;
    char f71a9;
    char f71aa;
    char pad71ab[0x71f1 - 0x71ab];
    char f71f1;
    char pad71f2[0x720b - 0x71f2];
    char f720b;
    char pad720c[0x72d0 - 0x720c];
} Player;

extern Fighter g_players[2];
extern void pl_start_motion(Fighter *, int, int);
extern void pl_start_motion_owner(Fighter *, int, int);
extern signed char pl_step_motion(Fighter *);
extern void pl_step_motion_owner(Fighter *);
extern void obj_place_linked_ahead(Fighter *, int, float);
extern void obj_set_owner_hit_record(Fighter *, int);
extern void obj_force_owner_state27(Fighter *, int);
extern void snd_play_char_voice(Fighter *, int);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern void fx_spawn_hit_effect(Vec3 *, Rot3 *, int, int);
extern void snd_play_hit_se(char, int);

void pl_falcon_special0_start(Player *p)
{
    Player *q;
    Vec3 v;

    pl_start_motion((Fighter *)p, 4, 0);
    p->f71a8 = p->f71a9 = 1;
    pl_start_motion_owner((Fighter *)p->partner, 4, 49);
    p->partner->f71a8 = p->partner->f71a9 = 1;
    p->partner->f710b = 1;
    p->partner->f710c = 1;
    thunk_math_mat_get_translate(
        (Joint *)((q = (Player *)&g_players[p->slot])->forms[q->f71f1][33]), &v);
    fx_spawn_hit_effect(&v, (Rot3 *)&p->rx, p->slot, 1);
    p->f720b = 10;
    obj_place_linked_ahead((Fighter *)p, 0, 150.0f);
    p->fec = p->partner->phase = 0;
    p->fee = 14;
    p->step++;
}

void pl_falcon_special0_update(Player *p)
{
    Vec3 v;

    if (pl_step_motion((Fighter *)p)) {
        pl_end_action_choose_state((Fighter *)p);
        p->f71a8 = p->f71a9 = 1;
        return;
    }
    if (p->fec == 0) {
        pl_step_motion_owner((Fighter *)p->partner);
        pl_apply_motion_translation((Fighter *)p->partner);
    }
    if (--p->fee == 0 && !p->partner->f71f1) {
        p->partner->f710a = 1;
    }
    if (p->partner->f71aa && p->fec == 0) {
        p->fec = 1;
        obj_set_owner_hit_record((Fighter *)p, 48);
        obj_force_owner_state27((Fighter *)p, 48);
    }
    pl_apply_motion_translation((Fighter *)p);
    switch (p->f719e) {
    case 14: {
        Player *q;
        snd_play_char_voice((Fighter *)p, 4);
        obj_set_owner_hit_record((Fighter *)p, 49);
        thunk_math_mat_get_translate(
            (Joint *)((q = (Player *)&g_players[p->slot])->forms[q->f71f1][33]), &v);
        fx_spawn_hit_effect(&v, (Rot3 *)&p->rx, p->slot, 1);
        snd_play_hit_se(1 - p->slot, 0);
        break;
    }
    case 41: {
        Player *q;
        snd_play_char_voice((Fighter *)p, 4);
        obj_set_owner_hit_record((Fighter *)p, 49);
        thunk_math_mat_get_translate(
            (Joint *)((q = (Player *)&g_players[p->slot])->forms[q->f71f1][33]), &v);
        fx_spawn_hit_effect(&v, (Rot3 *)&p->rx, p->slot, 1);
        snd_play_hit_se(1 - p->slot, 0);
        break;
    }
    case 71: {
        Player *q;
        snd_play_char_voice((Fighter *)p, 5);
        thunk_math_mat_get_translate(
            (Joint *)((q = (Player *)&g_players[p->slot])->forms[q->f71f1][33]), &v);
        fx_spawn_hit_effect(&v, (Rot3 *)&p->rx, p->slot, 1);
        snd_play_hit_se(1 - p->slot, 3);
        break;
    }
    }
}

void pl_falcon_special0_dispatch(Player *p)
{
    switch (p->step) {
    case 0:
        pl_falcon_special0_start(p);
        break;
    case 1:
        pl_falcon_special0_update(p);
        break;
    }
}

void pl_falcon_special2_phase0(Player *p)
{
    Player *q;
    Vec3 v;

    pl_start_motion((Fighter *)p, 4, 2);
    p->f71a8 = p->f71a9 = 1;
    p->partner->pos = p->pos;
    p->partner->angle = (p->angle + 0x8000) & 0xffff;
    thunk_math_mat_get_translate(
        (Joint *)((q = (Player *)&g_players[p->slot])->forms[q->f71f1][33]), &v);
    fx_spawn_hit_effect(&v, (Rot3 *)&p->rx, p->slot, 1);
    pl_start_motion_owner((Fighter *)p->partner, 4, 55);
    p->partner->f71a8 = p->partner->f71a9 = 1;
    p->partner->f710b = 1;
    p->partner->f710c = 1;
    p->partner->phase = 2;
    p->partner->sub = 0;
    p->fec = 12;
    p->fee = 35;
    p->step++;
}
