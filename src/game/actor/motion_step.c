/* @unit 0c09a808-0c09b0f8 -extra=a=400 -macsave=1 */
#define OWN_pl_start_motion
#define OWN_pl_start_motion_owner
#define OWN_pl_step_motion
#define OWN_pl_step_motion_owner
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    unsigned int offset; /* 0x00 */
    unsigned char f4; /* 0x04 */
    unsigned char f5; /* 0x05 */
    char p6[2];
} MotionKey;
typedef struct {
    signed char f0;
    signed char f1;
    signed char f2;
    signed char f3;
    char p4[4];
} MotionAtk;
typedef struct {
    short *base[0x100]; /* 0x00000 */
    char p400[0xA1234 - 0x400];
    MotionKey *list[(0xAAE88 - 0xA1234) / 4]; /* 0xA1234 */
    short frame_tab[5][0x100]; /* 0xAAE88 */
    short atk_tab[5][0x100]; /* 0xAB888 */
    MotionAtk atk[5000]; /* 0xAC288 */
} MotionData;
typedef struct Pl Pl;
struct Pl {
    char p0[3];
    signed char slot; /* 0x0003 */
    signed char kind; /* 0x0004 */
    char p5[0x1C - 5];
    Pl *owner; /* 0x001C */
    char p20[0xF4 - 0x20];
    char *ff4; /* 0x00F4 */
    char pf8[0x100 - 0xF8];
    signed char f100;
    signed char f101;
    signed char f102;
    char p103[0x108 - 0x103];
    signed char f108;
    char p109[0x11C - 0x109];
    int f11c[10]; /* 0x011C */
    signed char f144; /* 0x0144 */
    char p145[0x718C - 0x145];
    short *f718c; /* 0x718C */
    short *f7190; /* 0x7190 */
    short *f7194; /* 0x7194 */
    unsigned short f7198; /* 0x7198 */
    unsigned short f719a; /* 0x719A */
    unsigned char f719c; /* 0x719C */
    unsigned char f719d; /* 0x719D */
    unsigned short f719e; /* 0x719E */
    unsigned short f71a0; /* 0x71A0 */
    unsigned char f71a2; /* 0x71A2 */
    unsigned char f71a3; /* 0x71A3 */
    signed char f71a4; /* 0x71A4 */
    signed char f71a5; /* 0x71A5 */
    signed char f71a6; /* 0x71A6 */
    signed char f71a7; /* 0x71A7 */
    signed char f71a8; /* 0x71A8 */
    signed char f71a9; /* 0x71A9 */
    unsigned char f71aa; /* 0x71AA */
    char p71ab[0x71B4 - 0x71AB];
    signed char f71b4; /* 0x71B4 */
};
extern MotionData g_pl_motion_data[];
extern char *g_attack_record_tab[];
#define SWAP32(v) \
    ((((v)&0xFF000000) >> 24) | (((v)&0xFF0000) >> 8) | (((v)&0xFF00) << 8) | (((v)&0xFF) << 24))
#define SWAP16(v) ((((v)&0xFF00) >> 8) | (((v)&0xFF) << 8))
void pl_start_motion_impl(Pl *p, Pl *src, signed char bank, unsigned char no);
int pl_step_motion_impl(Pl *p, Pl *src);
void pl_load_motion_key(Pl *p, Pl *src);
void pl_load_motion_prev_key(Pl *p, Pl *src);
void pl_load_motion_attack_record(Pl *pl, Pl *m);

void pl_start_motion(Pl *p, char bank, char no)
{
    pl_start_motion_impl(p, p, bank, no);
}

void pl_start_motion_owner(Pl *p, char bank, char no)
{
    pl_start_motion_impl(p, p->owner, bank, no);
}

void pl_start_motion_impl(Pl *p, Pl *src, signed char bank, unsigned char no)
{
    unsigned short v;
    unsigned short w;

    p->f71a4 = bank;
    p->f71a5 = no;
    p->f719a = p->f7198;
    p->f719d = p->f719c;
    v = g_pl_motion_data[src->slot].frame_tab[bank][no];
    v = SWAP16(v);
    p->f7198 = v;
    p->f719c = 0;
    w = g_pl_motion_data[src->slot].atk_tab[bank][no];
    p->f71a0 = ((w & 0xFF00) >> 8) | ((w & 0xFF) << 8);
    p->f71a2 = 0;
    pl_load_motion_attack_record(p, src);
    p->f71a7 = p->f71a6 = 1;
    p->f71a9 = 4;
    p->f71a8 = 0;
    p->f719e = 0;
    pl_load_motion_key(p, src);
    p->f719c++;
}

int pl_step_motion(Pl *p)
{
    return pl_step_motion_impl(p, p);
}

int pl_step_motion_owner(Pl *p)
{
    p->f71b4 = 1;
    return pl_step_motion_impl(p, p->owner);
}

int pl_step_motion_impl(Pl *p, Pl *src)
{
    int ret;
    int i;
    int n;

    ret = 0;
    p->f719e++;
    p->f71a6--;
    if (p->f71a6 == 0) {
        if (g_pl_motion_data[src->slot].list[p->f71a4][p->f7198 + p->f719c].f4 & -128) {
            p->f719a = p->f7198;
            p->f719d = p->f719c;
            p->f719c = (g_pl_motion_data[src->slot].list[p->f71a4][p->f7198 + p->f719c].offset &
                        0xFF000000) >>
                       24;
            pl_load_motion_key(p, src);
            p->f71a6 = g_pl_motion_data[src->slot].list[p->f71a4][p->f7198 + p->f719c].f5;
            p->f71a7 = p->f71a6;
            p->f71a2 = 0;
            p->f719e = 0;
            for (i = 0; i < p->f719c; i++)
                p->f719e += g_pl_motion_data[src->slot].list[p->f71a4][p->f7198 + i].f5;
            n = p->f719e;
            while ((unsigned char)(g_pl_motion_data[src->slot].atk + p->f71a0)[p->f71a2].f3 + 1 < n)
                p->f71a2++;
            p->f71a3 = (g_pl_motion_data[src->slot].atk + p->f71a0)[p->f71a2].f3 + 1;
            p->f719c++;
            ret = -128;
        } else if (p->f719c != 0 &&
                   g_pl_motion_data[src->slot].list[p->f71a4][p->f7198 + p->f719c - 1].f4 & 0x40) {
            pl_load_motion_prev_key(p, src);
            p->f719e--;
            ret = 0x40;
        } else if (p->f719c == 0 &&
                   g_pl_motion_data[src->slot].list[p->f71a4][p->f7198 + p->f719c].f4 & 0x40) {
            pl_load_motion_key(p, src);
            p->f71aa ^= 0x40;
            p->f719a = p->f7198;
            p->f719d = p->f719c;
            p->f719c++;
            p->f719e--;
            ret = 0x40;
        } else {
            pl_load_motion_key(p, src);
            p->f719a = p->f7198;
            p->f719d = p->f719c;
            p->f719c++;
            if (p->f71aa & 0x40)
                p->f71aa ^= 0x40;
        }
    }
    if (p->f719e > p->f71a3) {
        p->f71a2++;
        pl_load_motion_attack_record(p, src);
    }
    return ret;
}

void pl_load_motion_key(Pl *p, Pl *src)
{
    unsigned int ofs;

    p->f718c = g_pl_motion_data[src->slot].base[p->f71a4];
    ofs = g_pl_motion_data[src->slot].list[p->f71a4][p->f7198 + p->f719c].offset;
    ofs = SWAP32(ofs);
    p->f718c += ofs;
    p->f71aa = g_pl_motion_data[src->slot].list[p->f71a4][p->f7198 + p->f719c].f4;
    p->f71a6 = g_pl_motion_data[src->slot].list[p->f71a4][p->f7198 + p->f719c].f5;
    p->f71a7 = p->f71a6;
    p->f7194 = p->f7190;
    p->f7190 = p->f718c;
}

void pl_load_motion_prev_key(Pl *p, Pl *src)
{
    unsigned int ofs;

    p->f718c = g_pl_motion_data[src->slot].base[p->f71a4];
    ofs = g_pl_motion_data[src->slot].list[p->f71a4][p->f7198 + p->f719c - 1].offset;
    ofs = SWAP32(ofs);
    p->f718c += ofs;
    p->f71aa = g_pl_motion_data[src->slot].list[p->f71a4][p->f7198 + p->f719c - 1].f4;
    p->f71a6 = g_pl_motion_data[src->slot].list[p->f71a4][p->f7198 + p->f719c - 1].f5;
    p->f71a7 = p->f71a6;
    p->f7194 = p->f7190;
    p->f7190 = p->f718c;
}

void pl_load_motion_attack_record(Pl *pl, Pl *m)
{
    int i;

    pl->f102 = (g_pl_motion_data[m->slot].atk + pl->f71a0)[pl->f71a2].f0;
    pl->f101 = (g_pl_motion_data[m->slot].atk + pl->f71a0)[pl->f71a2].f1;
    pl->f71a3 = (g_pl_motion_data[m->slot].atk + pl->f71a0)[pl->f71a2].f3;
    if ((g_pl_motion_data[m->slot].atk + pl->f71a0)[pl->f71a2].f2) {
        if ((unsigned char)(g_pl_motion_data[m->slot].atk + pl->f71a0)[pl->f71a2].f2 == 255) {
            pl->f100 = 0;
        } else {
            pl->f100 = (g_pl_motion_data[m->slot].atk + pl->f71a0)[pl->f71a2].f2;
            pl->ff4 = g_attack_record_tab[pl->kind] + pl->f100 * 20;
            pl->f108 = 0;
            for (i = 0; i < 10; i++)
                pl->f11c[i] = 0;
            pl->f144 = 0;
        }
    }
}

void pl_reset_motion_blend_state(Pl *pl)
{
    pl->f101 = 0;
    pl->f102 = 0;
    pl->f719c = 0;
    pl->f71a7 = pl->f71a6 = 1;
    pl->f71a9 = 4;
    pl->f71a8 = 0;
}

int pl_motion_length(Pl *p)
{
    int total = 0;
    int i = 0;

    do {
        total += g_pl_motion_data[p->slot].list[p->f71a4][p->f7198 + i].f5;
        i++;
    } while (!(g_pl_motion_data[p->slot].list[p->f71a4][p->f7198 + i - 1].f4 & 0x40));
    return total;
}
