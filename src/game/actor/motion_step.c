/* @unit 0c09a808-0c09b0f8 -extra=a=400 -macsave=1 */
/* Playing motions. A motion is a number in one of the banks of the character file: a list of keys with their
   frames, and next to it a list of attack entries that say which hit spheres and which attack record are active up
   to which frame. */
#define OWN_pl_start_motion
#define OWN_pl_start_motion_owner
#define OWN_pl_step_motion
#define OWN_pl_step_motion_owner
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    unsigned int offset; /* 0x00 */
    unsigned char flags; /* 0x04 */
    unsigned char frames; /* 0x05 */
    char p6[2];
} MotionKey;
typedef struct {
    signed char hit_b;
    signed char hit_a;
    signed char record_id;
    signed char end_frame;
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
    signed char chara; /* 0x0004 */
    char p5[0x1C - 5];
    Pl *opponent; /* 0x001C */
    char p20[0xF4 - 0x20];
    char *attack_rec; /* 0x00F4 */
    char pf8[0x100 - 0xF8];
    signed char record_id;
    signed char hit_a;
    signed char hit_b;
    char p103[0x108 - 0x103];
    signed char hit_count;
    char p109[0x11C - 0x109];
    int hits[10]; /* 0x011C */
    signed char nhits; /* 0x0144 */
    char p145[0x718C - 0x145];
    short *key_data; /* 0x718C */
    short *key_data_prev; /* 0x7190 */
    short *key_data_older; /* 0x7194 */
    unsigned short motion_base; /* 0x7198 */
    unsigned short motion_next; /* 0x719A */
    unsigned char key_index; /* 0x719C */
    unsigned char key_index_prev; /* 0x719D */
    unsigned short motion_frame; /* 0x719E */
    unsigned short key_start; /* 0x71A0 */
    unsigned char attack_key; /* 0x71A2 */
    unsigned char attack_key_end; /* 0x71A3 */
    signed char motion_bank; /* 0x71A4 */
    signed char motion_id; /* 0x71A5 */
    signed char key_frames_left; /* 0x71A6 */
    signed char key_length; /* 0x71A7 */
    signed char motion_dirty_a; /* 0x71A8 */
    signed char motion_dirty_b; /* 0x71A9 */
    unsigned char key_flags; /* 0x71AA */
    char p71ab[0x71B4 - 0x71AB];
    signed char use_owner_motion; /* 0x71B4 */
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

/* Starts a motion of the fighter. */
void pl_start_motion(Pl *fighter, char bank, char motion)
{
    pl_start_motion_impl(fighter, fighter, bank, motion);
}

/* Starts a motion from the file of the opponent: the victim of a throw plays the part that belongs to the
   thrower's motion. */
void pl_start_motion_owner(Pl *fighter, char bank, char motion)
{
    pl_start_motion_impl(fighter, fighter->opponent, bank, motion);
}

/* Starts motion `motion` of `bank` from the file of `source`, blended over 4 frames. */
void pl_start_motion_impl(Pl *fighter, Pl *source, signed char bank, unsigned char motion)
{
    unsigned short first_key;
    unsigned short attack_start;

    fighter->motion_bank = bank;
    fighter->motion_id = motion;
    fighter->motion_next = fighter->motion_base;
    fighter->key_index_prev = fighter->key_index;
    first_key = g_pl_motion_data[source->slot].frame_tab[bank][motion];
    first_key = SWAP16(first_key);
    fighter->motion_base = first_key;
    fighter->key_index = 0;
    attack_start = g_pl_motion_data[source->slot].atk_tab[bank][motion];
    fighter->key_start = ((attack_start & 0xFF00) >> 8) | ((attack_start & 0xFF) << 8);
    fighter->attack_key = 0;
    pl_load_motion_attack_record(fighter, source);
    fighter->key_length = fighter->key_frames_left = 1;
    fighter->motion_dirty_b = 4;
    fighter->motion_dirty_a = 0;
    fighter->motion_frame = 0;
    pl_load_motion_key(fighter, source);
    fighter->key_index++;
}

/* Plays one frame. Returns 0, 0x40 at the end of the motion, or -128 when it loops. */
int pl_step_motion(Pl *fighter)
{
    return pl_step_motion_impl(fighter, fighter);
}

/* The same for a motion from the opponent's file. */
int pl_step_motion_owner(Pl *fighter)
{
    fighter->use_owner_motion = 1;
    return pl_step_motion_impl(fighter, fighter->opponent);
}

/* Plays one frame. When a key is over the next one is loaded: flag 0x80 jumps back to the key that its offset
   names, and 0x40 marks the last key, on which it stays. The attack entry follows the frame number. */
int pl_step_motion_impl(Pl *fighter, Pl *source)
{
    int ret;
    int i;
    int old_frame;

    ret = 0;
    fighter->motion_frame++;
    fighter->key_frames_left--;
    if (fighter->key_frames_left == 0) {
        if (g_pl_motion_data[source->slot]
                .list[fighter->motion_bank][fighter->motion_base + fighter->key_index]
                .flags &
            -128) {
            fighter->motion_next = fighter->motion_base;
            fighter->key_index_prev = fighter->key_index;
            fighter->key_index =
                (g_pl_motion_data[source->slot]
                     .list[fighter->motion_bank][fighter->motion_base + fighter->key_index]
                     .offset &
                 0xFF000000) >>
                24;
            pl_load_motion_key(fighter, source);
            fighter->key_frames_left =
                g_pl_motion_data[source->slot]
                    .list[fighter->motion_bank][fighter->motion_base + fighter->key_index]
                    .frames;
            fighter->key_length = fighter->key_frames_left;
            fighter->attack_key = 0;
            fighter->motion_frame = 0;
            for (i = 0; i < fighter->key_index; i++)
                fighter->motion_frame += g_pl_motion_data[source->slot]
                                             .list[fighter->motion_bank][fighter->motion_base + i]
                                             .frames;
            old_frame = fighter->motion_frame;
            while ((unsigned char)(g_pl_motion_data[source->slot].atk +
                                   fighter->key_start)[fighter->attack_key]
                           .end_frame +
                       1 <
                   old_frame)
                fighter->attack_key++;
            fighter->attack_key_end =
                (g_pl_motion_data[source->slot].atk + fighter->key_start)[fighter->attack_key]
                    .end_frame +
                1;
            fighter->key_index++;
            ret = -128;
        } else if (fighter->key_index != 0 &&
                   g_pl_motion_data[source->slot]
                           .list[fighter->motion_bank]
                                [fighter->motion_base + fighter->key_index - 1]
                           .flags &
                       0x40) {
            pl_load_motion_prev_key(fighter, source);
            fighter->motion_frame--;
            ret = 0x40;
        } else if (fighter->key_index == 0 &&
                   g_pl_motion_data[source->slot]
                           .list[fighter->motion_bank][fighter->motion_base + fighter->key_index]
                           .flags &
                       0x40) {
            pl_load_motion_key(fighter, source);
            fighter->key_flags ^= 0x40;
            fighter->motion_next = fighter->motion_base;
            fighter->key_index_prev = fighter->key_index;
            fighter->key_index++;
            fighter->motion_frame--;
            ret = 0x40;
        } else {
            pl_load_motion_key(fighter, source);
            fighter->motion_next = fighter->motion_base;
            fighter->key_index_prev = fighter->key_index;
            fighter->key_index++;
            if (fighter->key_flags & 0x40)
                fighter->key_flags ^= 0x40;
        }
    }
    if (fighter->motion_frame > fighter->attack_key_end) {
        fighter->attack_key++;
        pl_load_motion_attack_record(fighter, source);
    }
    return ret;
}

/* Loads the current key and keeps the last one for blending. */
void pl_load_motion_key(Pl *fighter, Pl *source)
{
    unsigned int ofs;

    fighter->key_data = g_pl_motion_data[source->slot].base[fighter->motion_bank];
    ofs = g_pl_motion_data[source->slot]
              .list[fighter->motion_bank][fighter->motion_base + fighter->key_index]
              .offset;
    ofs = SWAP32(ofs);
    fighter->key_data += ofs;
    fighter->key_flags = g_pl_motion_data[source->slot]
                             .list[fighter->motion_bank][fighter->motion_base + fighter->key_index]
                             .flags;
    fighter->key_frames_left =
        g_pl_motion_data[source->slot]
            .list[fighter->motion_bank][fighter->motion_base + fighter->key_index]
            .frames;
    fighter->key_length = fighter->key_frames_left;
    fighter->key_data_older = fighter->key_data_prev;
    fighter->key_data_prev = fighter->key_data;
}

/* Loads the key before the current one again, at the end of a motion. */
void pl_load_motion_prev_key(Pl *fighter, Pl *source)
{
    unsigned int ofs;

    fighter->key_data = g_pl_motion_data[source->slot].base[fighter->motion_bank];
    ofs = g_pl_motion_data[source->slot]
              .list[fighter->motion_bank][fighter->motion_base + fighter->key_index - 1]
              .offset;
    ofs = SWAP32(ofs);
    fighter->key_data += ofs;
    fighter->key_flags =
        g_pl_motion_data[source->slot]
            .list[fighter->motion_bank][fighter->motion_base + fighter->key_index - 1]
            .flags;
    fighter->key_frames_left =
        g_pl_motion_data[source->slot]
            .list[fighter->motion_bank][fighter->motion_base + fighter->key_index - 1]
            .frames;
    fighter->key_length = fighter->key_frames_left;
    fighter->key_data_older = fighter->key_data_prev;
    fighter->key_data_prev = fighter->key_data;
}

/* Loads the attack entry: hit spheres, body and record. A new record can hit again; 255 ends it, 0 keeps the last
   one. */
void pl_load_motion_attack_record(Pl *fighter, Pl *source)
{
    int i;

    fighter->hit_b =
        (g_pl_motion_data[source->slot].atk + fighter->key_start)[fighter->attack_key].hit_b;
    fighter->hit_a =
        (g_pl_motion_data[source->slot].atk + fighter->key_start)[fighter->attack_key].hit_a;
    fighter->attack_key_end =
        (g_pl_motion_data[source->slot].atk + fighter->key_start)[fighter->attack_key].end_frame;
    if ((g_pl_motion_data[source->slot].atk + fighter->key_start)[fighter->attack_key].record_id) {
        if ((unsigned char)(g_pl_motion_data[source->slot].atk +
                            fighter->key_start)[fighter->attack_key]
                .record_id == 255) {
            fighter->record_id = 0;
        } else {
            fighter->record_id =
                (g_pl_motion_data[source->slot].atk + fighter->key_start)[fighter->attack_key]
                    .record_id;
            fighter->attack_rec = g_attack_record_tab[fighter->chara] + fighter->record_id * 20;
            fighter->hit_count = 0;
            for (i = 0; i < 10; i++)
                fighter->hits[i] = 0;
            fighter->nhits = 0;
        }
    }
}

/* Starts from the first key again without hit spheres. */
void pl_reset_motion_blend_state(Pl *fighter)
{
    fighter->hit_a = 0;
    fighter->hit_b = 0;
    fighter->key_index = 0;
    fighter->key_length = fighter->key_frames_left = 1;
    fighter->motion_dirty_b = 4;
    fighter->motion_dirty_a = 0;
}

/* Number of frames of the running motion. */
int pl_motion_length(Pl *fighter)
{
    int total = 0;
    int i = 0;

    do {
        total += g_pl_motion_data[fighter->slot]
                     .list[fighter->motion_bank][fighter->motion_base + i]
                     .frames;
        i++;
    } while (!(g_pl_motion_data[fighter->slot]
                   .list[fighter->motion_bank][fighter->motion_base + i - 1]
                   .flags &
               0x40));
    return total;
}
