/* @unit 0c07c8f0-0c07cba8 @fill 00 -macsave=1 */
#define OWN_pl_spawn_floor_impact
#define OWN_fx_spawn_hit_effect
#define OWN_g_players
#define OWN_obj_force_owner_state27
#define OWN_obj_set_owner_hit_record
#define OWN_pl_landed
#define OWN_pl_start_motion
#define OWN_pl_start_motion_owner
#define OWN_pl_step_motion
#define OWN_snd_play_char_voice
#define OWN_snd_play_side_se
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
    char padf0[0x300 - 0xf0];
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
extern signed char pl_step_motion(Fighter *);
extern void pl_start_motion(Fighter *, int, int);
extern void pl_start_motion_owner(Fighter *, int, int);
extern signed char pl_landed(Fighter *, float);
extern void snd_play_side_se(int, int);
extern void snd_play_char_voice(Fighter *, int);
extern void pl_spawn_floor_impact(void *);
extern void obj_set_owner_hit_record(Fighter *, int);
extern void obj_force_owner_state27(Fighter *, int);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern void fx_spawn_hit_effect(Vec3 *, Rot3 *, int, int);

void pl_garuda_special_id2_phase0(Player *p)
{
    Player *q;
    Vec3 v;

    p->partner->pos = p->pos;
    p->partner->angle = (p->angle + 0x8000) & 0xffff;
    pl_start_motion((Fighter *)p, 4, 2);
    p->f71a8 = p->f71a9 = 1;
    pl_start_motion_owner((Fighter *)p->partner, 4, 50);
    p->partner->f71a8 = p->partner->f71a9 = 1;
    p->partner->f710b = 1;
    p->partner->f710c = 1;
    if (!p->partner->f71f1) {
        p->partner->f710a = 1;
    }
    thunk_math_mat_get_translate(
        (Joint *)((q = (Player *)&g_players[p->slot])->forms[q->f71f1].f580), &v);
    fx_spawn_hit_effect(&v, (Rot3 *)&p->rx, p->slot, 1);
    p->vel.x = p->vel.y = p->vel.z = 0.0f;
    p->acc.x = p->acc.y = p->acc.z = 0.0f;
    p->fec = 65;
    p->step++;
    p->partner->phase = 2;
    p->partner->sub = 0;
}

void pl_garuda_special_id2_phase1(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->fec-- <= 0) {
        p->vel.y = -10.0f;
        p->acc.y = -6.3999996f;
        p->vel.x = p->vel.z = 0.0f;
        p->acc.x = p->acc.z = 0.0f;
        p->step++;
        p->partner->sub++;
    }
    p->fee--;
}

void pl_garuda_special_id2_phase2(Player *p)
{
    Vec3 v;

    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
    p->partner->pos = p->pos;
    if (pl_landed((Fighter *)p, 0.0f)) {
        obj_set_owner_hit_record((Fighter *)p, 50);
        obj_force_owner_state27((Fighter *)p, 50);
        v = p->pos;
        v.y += 30.0f;
        pl_spawn_floor_impact(p);
        snd_play_char_voice((Fighter *)p, 7);
        cam_set_shake_ramp(20, 20);
        pl_start_motion((Fighter *)p, 0, 9);
        snd_play_side_se(p->partner->slot, 16);
        snd_play_char_voice((Fighter *)p->partner, 12);
        p->step++;
        p->partner->sub++;
    }
}

void pl_garuda_special_id2_phase3(Player *p)
{
    pl_apply_motion_translation((Fighter *)p);
    if (pl_step_motion((Fighter *)p)) {
        pl_end_action_choose_state((Fighter *)p);
    }
}

void pl_garuda_special_id2(Player *p)
{
    switch (p->step) {
    case 0:
        pl_garuda_special_id2_phase0(p);
        break;
    case 1:
        pl_garuda_special_id2_phase1(p);
        break;
    case 2:
        pl_garuda_special_id2_phase2(p);
        break;
    case 3:
        pl_garuda_special_id2_phase3(p);
        break;
    }
}
