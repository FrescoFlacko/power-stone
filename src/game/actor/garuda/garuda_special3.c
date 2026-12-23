/* @unit 0c07cba8-0c07cf8e -macsave=1 */
#define OWN_snd_play_floor_impact_se
#define OWN_fx_spawn_hit_effect
#define OWN_g_players
#define OWN_obj_force_owner_state27
#define OWN_obj_place_linked_ahead
#define OWN_obj_set_owner_hit_record
#define OWN_pl_landed
#define OWN_pl_start_motion
#define OWN_pl_start_motion_owner
#define OWN_pl_step_motion
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    char pad0[0x580];
    char f580[0xdc0 - 0x580];
} Form;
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
    char pad34[0x38 - 0x34];
    Vec3 vel;
    Vec3 acc;
    char pad50[0xec - 0x50];
    short fec;
    short fee;
    char padf0[0x27c - 0xf0];
    char f27c;
    char pad27d[0x300 - 0x27d];
    Form forms[2];
    char pad1e80[0x710a - 0x1e80];
    char f710a;
    char f710b;
    char f710c;
    char pad710d[0x71a8 - 0x710d];
    char f71a8;
    char f71a9;
    char pad71aa[0x71f1 - 0x71aa];
    char f71f1;
    char pad71f2[0x72d0 - 0x71f2];
} Player;

extern Fighter g_players[2];
extern void obj_place_linked_ahead(Fighter *, int, float);
extern signed char pl_step_motion(Fighter *);
extern void pl_start_motion(Fighter *, int, int);
extern void pl_start_motion_owner(Fighter *, int, int);
extern signed char pl_landed(Fighter *, float);
extern void obj_set_owner_hit_record(Fighter *, int);
extern void obj_force_owner_state27(Fighter *, int);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern void fx_spawn_hit_effect(Vec3 *, Rot3 *, int, int);
extern void fx_spawn_garuda_throw_fx(void *, int);
extern void snd_play_floor_impact_se(int, int);

void pl_garuda_special_id3_phase0(Player *p)
{
    Player *q;
    Vec3 v;

    obj_place_linked_ahead((Fighter *)p, 0, 150.0f);
    pl_start_motion((Fighter *)p, 4, 17);
    p->f71a8 = p->f71a9 = 1;
    pl_start_motion_owner((Fighter *)p->partner, 4, 57);
    p->partner->f71a8 = p->partner->f71a9 = 1;
    p->partner->f710b = 1;
    p->partner->f710c = 1;
    thunk_math_mat_get_translate(
        (Joint *)((q = (Player *)&g_players[p->slot])->forms[q->f71f1].f580), &v);
    fx_spawn_hit_effect(&v, (Rot3 *)&p->rx, p->slot, 1);
    p->step++;
    p->partner->phase = 3;
    p->partner->sub = 0;
}

void pl_garuda_special_id3_start_lift(Player *p)
{
    pl_apply_motion_translation((Fighter *)p);
    if (pl_step_motion((Fighter *)p)) {
        pl_start_motion((Fighter *)p, 4, 21);
        pl_start_motion_owner((Fighter *)p->partner, 4, 65);
        p->fec = 38;
        p->step++;
    }
}

void pl_garuda_special_id3_start_blast(Player *p)
{
    p->partner->pos = p->pos;
    pl_apply_motion_translation((Fighter *)p);
    if (pl_step_motion((Fighter *)p)) {
        pl_start_motion((Fighter *)p, 4, 23);
        pl_start_motion_owner((Fighter *)p->partner, 4, 64);
        p->fec = 25;
        p->fee = 64;
        p->step++;
        p->partner->sub++;
    }
}

void pl_garuda_special_id3_blast(Player *p)
{
    if (--p->fec == 0) {
        obj_set_owner_hit_record((Fighter *)p, 54);
        fx_spawn_garuda_throw_fx(p, 4);
        fx_spawn_garuda_throw_fx(p, 5);
        fx_spawn_garuda_throw_fx(p, 6);
        cam_set_shake_ramp(30, 30);
        snd_play_floor_impact_se(p->slot, p->f27c);
    }
    if (--p->fee == 0) {
        obj_force_owner_state27((Fighter *)p, 54);
    }
    pl_apply_motion_translation((Fighter *)p);
    if (pl_step_motion((Fighter *)p)) {
        pl_end_action_choose_state((Fighter *)p);
    }
}

void pl_garuda_special_id3(Player *p)
{
    switch (p->step) {
    case 0:
        pl_garuda_special_id3_phase0(p);
        break;
    case 1:
        pl_garuda_special_id3_start_lift(p);
        break;
    case 2:
        pl_garuda_special_id3_start_blast(p);
        break;
    case 3:
        pl_garuda_special_id3_blast(p);
        break;
    }
}

void pl_garuda_special_id4_phase0(Player *p)
{
    Player *q;
    Vec3 v;

    p->partner->pos = p->pos;
    p->partner->angle = (p->angle + 0x8000) & 0xffff;
    pl_start_motion((Fighter *)p, 4, 8);
    p->f71a8 = p->f71a9 = 1;
    pl_start_motion_owner((Fighter *)p->partner, 4, 55);
    p->partner->f71a8 = p->partner->f71a9 = 1;
    p->partner->f710b = 1;
    p->partner->f710c = 1;
    thunk_math_mat_get_translate(
        (Joint *)((q = (Player *)&g_players[p->slot])->forms[q->f71f1].f580), &v);
    fx_spawn_hit_effect(&v, (Rot3 *)&p->rx, p->slot, 1);
    p->step++;
    p->partner->phase = 4;
    p->partner->sub = 0;
}

void pl_garuda_special_id4_phase1(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
    p->partner->pos = p->pos;
    if (pl_landed((Fighter *)p, 0.0f)) {
        pl_start_motion((Fighter *)p, 4, 9);
        pl_start_motion_owner((Fighter *)p->partner, 4, 56);
        cam_set_shake_ramp(30, 20);
        p->fec = 40;
        p->step++;
    }
}

void pl_garuda_special_id4(Player *p)
{
    switch (p->step) {
    case 0:
        pl_garuda_special_id4_phase0(p);
        break;
    case 1:
        pl_garuda_special_id4_phase1(p);
        break;
    case 2:
        pl_garuda_special_id3_start_lift(p);
        break;
    case 3:
        pl_garuda_special_id3_start_blast(p);
        break;
    case 4:
        pl_garuda_special_id3_blast(p);
        break;
    }
}
