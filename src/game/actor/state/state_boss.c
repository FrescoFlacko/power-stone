/* @unit 0c09788c-0c097bb0 -macsave=1 -extra=a=400 */
#define OWN_pl_start_motion
#include "game/globals.h"
#include "game/protos.h"

typedef struct Pl Pl;
struct Pl {
    signed char f00;
    signed char f01;
    signed char f02;
    signed char id; /* 0x003 */
    signed char kind; /* 0x004 */
    char p5[8 - 5];
    signed char f08;
    signed char f09;
    signed char phase; /* 0x00A */
    signed char f0b;
    signed char f0c;
    char p0d[0x1C - 0xD];
    Pl *link; /* 0x01C */
    Vec3 pos; /* 0x020 */
    Rot3 rot; /* 0x02C */
    Vec3 vel; /* 0x038 */
    Vec3 acc; /* 0x044 */
    char p50[0xEC - 0x50];
    short fec;
    short fee;
    short ff0;
    short ff2;
    char pf4[0x102 - 0xF4];
    signed char f102;
    char p103[2];
    signed char f105;
    signed char f106;
    signed char f107;
    signed char f108;
    char p109[2];
    signed char f10b;
    char p10c[0x27C - 0x10C];
    signed char f27c;
    char p27d[0x2D4 - 0x27D];
    float f2d4;
    signed char f2d8;
    signed char f2d9;
    char p2da[0x2DC - 0x2DA];
    int f2dc;
    int f2e0;
    int f2e4;
    char p2e8[0x300 - 0x2E8];
    Joint mats[8][20]; /* 0x300 */
    char p7100[0x710A - 0x300 - 8 * 20 * 0xB0];
    signed char f710a;
    signed char f710b;
    signed char f710c;
    char p710d[0x718C - 0x710D];
    int f718c;
    int f7190;
    int f7194;
    char p7198[0x719E - 0x7198];
    unsigned short f719e;
    char p71a0[4];
    signed char f71a4;
    signed char f71a5;
    char p71a6[2];
    signed char f71a8;
    signed char f71a9;
    signed char f71aa;
    char p71ab[0x71B5 - 0x71AB];
    signed char f71b5;
    signed char f71b6;
    char p71b7;
    unsigned short f71b8;
    signed char state; /* 0x71BA */
    char p71bb;
    signed char f71bc;
    char p71bd[0x71CC - 0x71BD];
    int f71cc;
    char p71d0[0x71DF - 0x71D0];
    signed char f71df;
    char p71e0[0x71F0 - 0x71E0];
    signed char f71f0;
    signed char f71f1;
    char p71f2[2];
    short f71f4;
    char p71f6[2];
    int f71f8;
    int f71fc;
    char p7200[5];
    signed char f7205;
    char p7206[3];
    signed char f7209;
    signed char f720a;
    signed char f720b;
    short f720c;
    char p720e[0x7214 - 0x720E];
    signed char f7214;
    unsigned char f7215;
    char p7216[0x7222 - 0x7216];
    signed char f7222;
    signed char f7223;
    char p7224[2];
    signed char f7226;
    char p7227;
    short f7228;
    char p722a[2];
    float f722c;
    char p7230[0x723E - 0x7230];
    signed char f723e[3];
    signed char f7241;
    char p7242;
    signed char f7243;
    char p7244[0x7250 - 0x7244];
    float f7250;
    float f7254;
    float f7258;
    char p725c[0x7264 - 0x725C];
    Vec3 f7264;
    char p7270[0x727C - 0x7270];
    Vec3 f727c;
    char p7288[0x72B0 - 0x7288];
    signed char f72b0;
    char p72b1[0x72BC - 0x72B1];
    char work[0x72D0 - 0x72BC]; /* 0x72BC */
};
#define PLAYER(n) ((Pl *)(g_players + (unsigned short)((n)*0x72D0)))
extern void pl_start_motion(Pl *, char, char);

extern void (*k_boss_update_state_handlers[])(Pl *);
extern signed char pl_step_extra_pushback(Pl *);
void pl_boss_frame_init(Pl *pl);
void pl_boss_frame_tick(Pl *pl);
void pl_boss_update_state(Pl *pl);

void pl_boss_update_frame(Pl *pl)
{
    switch (pl->f08) {
    case 0:
        pl_boss_frame_init(pl);
        break;
    case 1:
        pl_boss_frame_tick(pl);
        break;
    }
}

void pl_boss_frame_init(Pl *pl)
{
    pl->f08++;
    pl->state = 0;
    pl->f71bc = 0;
    pl_start_motion(pl, 0, 0);
    pl->f7194 = pl->f718c;
    pl->f7190 = pl->f718c;
    pl->f7214 = k_pl_stun_limit_by_char[pl->kind];
    pl_boss_frame_tick(pl);
}

void pl_boss_frame_tick(Pl *pl)
{
    if (!g_boss_timers_frozen) {
        if (pl->f720c)
            pl->f720c--;
        if (pl->f7215) {
            if (--pl->f7215 == 0)
                pl->f7214 = k_pl_stun_limit_by_char[pl->kind];
        }
    }
    if (pl->f7228 || pl->f7226) {
        switch (pl->f7226) {
        case 32:
            pl_set_tint_magenta((Fighter *)pl);
            pl_mash_reduce_counter((Fighter *)pl, (unsigned char *)&pl->f723e[2]);
            if (pl->f723e[2] == 0 && pl->f7228 > 0) {
                pl->f723e[2] = 20;
                if ((pl->f7228 -= 30) <= 0)
                    pl->f7228 = 0;
            }
            break;
        case 64:
            pl_set_tint_orange((Fighter *)pl);
            break;
        case 96:
            pl_set_tint_cycle((Fighter *)pl);
            break;
        case 128:
            pl_set_tint_cyan((Fighter *)pl);
            break;
        }
        if (--pl->f7228 <= 0) {
            pl->f7226 = 0;
            pl->f7228 = 0;
        }
    } else {
        pl_clear_tint_flag((Fighter *)pl);
    }
    pl_update_camera_side_flag((Fighter *)pl);
    pl->f7264 = pl->pos;
    if (pl->f105 != 0)
        pl->f105--;
    if (pl->f106)
        pl->f106--;
    if (pl->f107 != 0)
        pl->f107--;
    if (pl->f7241)
        pl->f7241--;
    pl->f2d9 = 0;
    pl_boss_update_limits((Fighter *)pl);
    switch (pl->f09) {
    case 0:
        pl_boss_update_state(pl);
        break;
    case 1:
        pl_boss_update_action_f721e((GameObject *)pl);
        break;
    case 2:
        pl_state_dispatch_720a((Fighter *)pl);
        break;
    case 3:
        pl_state29_update((Fighter *)pl);
        break;
    }
    pl->f71fc = pl->f71f8;
    pl->f71f8 = pl->f2e4;
    pl->f71cc = 0;
    pl_update_pos_delta((Fighter *)pl);
    if (pl->f71a4 == pl->f71b5 && pl->f71a5 == pl->f71b6 && pl->f719e == pl->f71b8)
        pl->f72b0 = 1;
    else
        pl->f72b0 = 0;
    pl->f71b5 = pl->f71a4;
    pl->f71b6 = pl->f71a5;
    pl->f71b8 = pl->f719e;
}

void pl_boss_update_state(Pl *pl)
{
    int s;

    if (pl->f71f0 && !pl->f10b)
        pl->f71f0--;
    s = pl->state;
    if (s != 10)
        if (s != 11)
            if (pl_tick_hitstop((GameObject *)pl))
                return;
    if (pl->f71f1 && pl->state != 11 && pl_step_extra_pushback(pl))
        return;
    k_boss_update_state_handlers[pl->state](pl);
}
