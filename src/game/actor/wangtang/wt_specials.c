/* @unit 0c07179a-0c071b2c @fill 00 -extra=a=400 -macsave=1 */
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

typedef struct {
    char f0[0xdc0];
} Form;
typedef struct Player {
    char pad0[0x3 - 0x0];
    char slot;
    char pad4[0xa - 0x4];
    char step;
    char phase;
    char padc[0x1c - 0xc];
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
    char pad710d[0x719e - 0x710d];
    unsigned short f719e;
    char pad71a0[0x71a8 - 0x71a0];
    char f71a8;
    char f71a9;
    char f71aa;
    char pad71ab[0x71f1 - 0x71ab];
    char f71f1;
    char pad71f2[0x7209 - 0x71f2];
    char f7209;
    char pad720a[0x720b - 0x720a];
    char f720b;
    char pad720c[0x72d0 - 0x720c];
} Player;
typedef void (*PlFunc)(Player *);
extern Fighter g_players[2];
extern PlFunc g_pl_wangtang_special_tbl[];
extern PlFunc k_wangtang_special2_dispatch_handlers[];
extern signed char pl_step_motion(Fighter *);
extern void pl_step_motion_owner(Fighter *);
extern void pl_start_motion(Fighter *, int, int);
extern void pl_start_motion_owner(Fighter *, int, int);
extern void snd_play_char_voice(Fighter *, int);
extern void snd_play_hit_se(char, int);
extern void obj_set_owner_hit_record(Fighter *, int);
extern void obj_force_owner_state27(Fighter *, int);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern void fx_spawn_hit_effect(Vec3 *, Rot3 *, int, int);
extern void obj_place_linked_ahead(Fighter *, int, float);

void pl_wangtang_special_move_dispatch(Player *p)
{
    g_pl_wangtang_special_tbl[p->f7209](p);
}

void pl_wangtang_special0_start(Player *p)
{
    pl_start_motion((Fighter *)p, 4, 0);
    p->f71a8 = p->f71a9 = 1;
    pl_start_motion_owner((Fighter *)p->partner, 4, 48);
    p->partner->f71a8 = p->partner->f71a9 = 1;
    p->partner->f710b = 1;
    p->partner->f710c = 1;
    p->f720b = 10;
    obj_place_linked_ahead((Fighter *)p, 0, 150.0f);
    p->fec = p->partner->phase = 0;
    p->fee = 14;
    p->step++;
}

void pl_wangtang_special0_update(Player *p)
{
    Player *q;
    Vec3 v;

    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (p->f71aa) {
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
    if (p->f719e == 33 || p->f719e == 46 || p->f719e == 58 || p->f719e == 70 || p->f719e == 82 ||
        p->f719e == 94) {
        thunk_math_mat_get_translate(
            (Joint *)(&(q = (Player *)&g_players[p->partner->slot])->forms[q->f71f1]), &v);
        fx_spawn_hit_effect(&v, (Rot3 *)&p->rx, p->slot, 1);
        snd_play_hit_se(1 - p->slot, 0);
        if (p->f719e == 33 || p->f719e == 58) {
            snd_play_char_voice((Fighter *)p->partner, 10);
        }
        if (p->f719e == 82) {
            snd_play_char_voice((Fighter *)p->partner, 11);
        }
        obj_set_owner_hit_record((Fighter *)p, 49);
    }
    if (p->f719e == 121) {
        thunk_math_mat_get_translate(
            (Joint *)(&(q = (Player *)&g_players[p->partner->slot])->forms[q->f71f1]), &v);
        fx_spawn_hit_effect(&v, (Rot3 *)&p->rx, p->slot, 1);
        snd_play_hit_se(1 - p->slot, 3);
        snd_play_char_voice((Fighter *)p->partner, 12);
    }
}

void pl_wangtang_special0_dispatch(Player *p)
{
    switch (p->step) {
    case 0:
        pl_wangtang_special0_start(p);
        break;
    case 1:
        pl_wangtang_special0_update(p);
        break;
    }
}

void pl_wangtang_special2_dispatch(Player *p)
{
    k_wangtang_special2_dispatch_handlers[p->step](p);
}

void pl_wangtang_special2_phase0(Player *p)
{
    p->partner->angle = (p->angle + 0x8000) & 0xffff;
    p->partner->pos = p->pos;
    obj_place_linked_ahead((Fighter *)p, 0, 100.0f);
    p->vel.x = p->vel.z = 0.0f;
    p->acc.x = p->acc.z = 0.0f;
    p->vel.y = 0.0f;
    if (p->acc.y > -2.0f) {
        p->acc.y = -2.0f;
    }
    pl_start_motion((Fighter *)p, 4, 3);
    p->f71a8 = p->f71a9 = 1;
    pl_start_motion_owner((Fighter *)p->partner, 4, 57);
    p->partner->f71a8 = p->partner->f71a9 = 1;
    p->partner->step = 1;
    p->fec = 20;
    p->fee = 14;
    p->step++;
}
