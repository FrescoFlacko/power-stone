/* @unit 0c0c99c0-0c0ca124 -extra=a=400 -macsave=1 */
#include "game/game.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    float x, y, z;
} Vec3View;
typedef struct {
    int x, y, z;
} Rot3View;
typedef struct {
    unsigned char active; /* 0x00 */
    unsigned char f1;
    short flags; /* 0x02 */
    Vec3View pos; /* 0x04 */
    Rot3View rot; /* 0x10 */
    Vec3View scale; /* 0x1C */
} ObjPartView;
typedef struct Obj Obj;
struct Obj {
    char p000[0x20];
    Vec3View pos; /* 0x020 */
    Rot3View rot; /* 0x02C */
    char p038[0x2E0 - 0x38];
    ObjPartView *part[10]; /* 0x2E0 */
};
typedef struct {
    char p000[0x20];
    Vec3View pos; /* 0x020 */
    Rot3View rot; /* 0x02C */
    char p038[0xEE - 0x38];
    short count_a; /* 0x00EE */
    char pf0[0x10B - 0xF0];
    signed char hitstop; /* 0x010B */
    char p10c[0x47C0 - 0x10C];
    char mat[0xB0]; /* 0x47C0 */
    char p4870[0x71BA - 0x4870];
    signed char state_id; /* 0x71BA */
    char p71bb[0x7244 - 0x71BB];
    int aim_pitch; /* 0x7244 */
} Pl;
typedef struct {
    unsigned char active; /* 0x00 */
    unsigned char f1;
    short flags; /* 0x02 */
    Vec3View pos; /* 0x04 */
    Rot3View rot; /* 0x10 */
    Vec3View scale; /* 0x1C */
    Vec3View f28; /* 0x28 */
    Rot3View f34; /* 0x34 */
    float a, r, g, b; /* 0x40 */
    float mtx[16]; /* 0x50 */
    void *f90; /* 0x90 */
    char p94[0x9C - 0x94];
    void *f9c; /* 0x9C */
} ObjPart_2;
typedef struct Obj_2 Obj_2;
struct Obj_2 {
    unsigned char active; /* 0x000 */
    unsigned char visible; /* 0x001 */
    unsigned char cls;
    signed char id; /* 0x003 */
    signed char kind; /* 0x004 */
    unsigned char prio; /* 0x005 */
    short flags; /* 0x006 */
    signed char state; /* 0x008 */
    signed char sub; /* 0x009 */
    signed char step; /* 0x00A */
    signed char step2; /* 0x00B */
    signed char regrow_wait;
    signed char hit_hold;
    signed char nsegments; /* 0x00E */
    signed char blocked; /* 0x00F */
    void (*update)(Obj_2 *); /* 0x010 */
    char p14[4];
    Obj_2 *next; /* 0x018 */
    Obj_2 *owner; /* 0x01C */
    Vec3View pos; /* 0x020 */
    Rot3View rot; /* 0x02C */
    Vec3View vel; /* 0x038 */
    Vec3View acc; /* 0x044 */
    Vec3View scale; /* 0x050 */
    float alpha; /* 0x05C */
    Vec3View tint; /* 0x060 */
    char p6c[0xEC - 0x6C];
    short timer; /* 0x0EC */
    short count_a;
    short count_b;
    short ff2;
    char pf4[0x101 - 0xF4];
    signed char f101, f102, f103, f104, f105, f106, f107, f108, f109, f10a;
    char p10b[0x118 - 0x10B];
    void *f118; /* 0x118 */
    char p11c[0x270 - 0x11C];
    float f270, f274, f278; /* 0x270 */
    char p27c[0x2A8 - 0x27C];
    signed char f2a8; /* 0x2A8 */
    char p2a9[0x2D4 - 0x2A9];
    float ground; /* 0x2D4 */
    signed char f2d8; /* 0x2D8 */
    signed char f2d9, f2da, f2db;
    signed char nparts; /* 0x2DC */
    char p2dd[0x2E0 - 0x2DD];
    ObjPart_2 *part[10]; /* 0x2E0 */
    signed char f308[20]; /* 0x308 */
};
#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*SPR_BANK_SIZE))
typedef struct {
    unsigned char active; /* 0x00 */
    unsigned char f1;
    short flags; /* 0x02 */
    Vec3View pos; /* 0x04 */
    Rot3View rot; /* 0x10 */
    Vec3View scale; /* 0x1C */
    Vec3View vel; /* 0x28 */
    Vec3View f34; /* 0x34 */
    float r, g, b, a; /* 0x40 */
    float mtx[16]; /* 0x50 */
    int f90; /* 0x90 */
    char p94[0x9C - 0x94];
    int f9c; /* 0x9C */
} ObjPart_3;
typedef struct Obj_3 Obj_3;
struct Obj_3 {
    unsigned char active; /* 0x000 */
    unsigned char visible; /* 0x001 */
    unsigned char cls;
    signed char id; /* 0x003 */
    signed char kind; /* 0x004 */
    unsigned char prio; /* 0x005 */
    short flags; /* 0x006 */
    signed char state; /* 0x008 */
    signed char sub; /* 0x009 */
    signed char step; /* 0x00A */
    signed char fb; /* 0x00B */
    signed char regrow_wait;
    signed char hit_hold;
    signed char nsegments; /* 0x00E */
    signed char blocked; /* 0x00F */
    void (*update)(Obj_3 *); /* 0x010 */
    char p14[0x1C - 0x14];
    Obj_3 *owner; /* 0x01C */
    Vec3View pos; /* 0x020 */
    Rot3View rot; /* 0x02C */
    Vec3View vel; /* 0x038 */
    Vec3View acc; /* 0x044 */
    Vec3View scale; /* 0x050 */
    float alpha; /* 0x05C */
    Vec3View tint; /* 0x060 */
    char p6c[0xEC - 0x6C];
    short timer; /* 0x0EC */
    short fee;
    short count_b;
    short ff2;
    char pf4[0x108 - 0xF4];
    signed char hit_count; /* 0x108 */
    char p109[0x118 - 0x109];
    int f118; /* 0x118 */
    char p11c[0x274 - 0x11C];
    float ground_contact; /* 0x274 */
    char p278[0x2D8 - 0x278];
    signed char nwalls; /* 0x2D8 */
    char p2d9[0x2E0 - 0x2D9];
    ObjPart_3 *part[12]; /* 0x2E0 */
};
typedef struct {
    Vec3View pos; /* 0x00 */
    char fc;
    signed char flash_timer;
    signed char shard_side;
    signed char pulse_part;
    signed char pulse_timer;
    signed char blast_side;
} ShellWork;
#define WORK(o) ((ShellWork *)((char *)(o) + 0x308))
#define NEXT(o) (*(Obj_3 **)&(o)->p14[4])
#define DIST(o) (*(float *)&(o)->count_b)
extern Vec3View k_boss_beam_offsets[];
extern void math_mat_transform_point(Vec3View *v, void *mat);
extern void math_vec3_sub(void *, void *, void *);
extern int math_atan_angle16(float x);
extern Obj_2 *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(void *);
extern void obj_part_set_model(void *, void *, char);
extern char g_spr_bank_player_fx[];
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern float math_round_away_float(float);
extern int fx_boss_beam_spawn_segment(Obj_2 *o);
extern void fx_boss_beam_update_segment(void *);
extern void fx_spawn_aimed_growing_streaks(Vec3View *pos, Rot3View *rot, int n);
extern void fx_spawn_boss_random_shards(int id, int n, Vec3View *pos);
extern void fx_spawn_boss_blast(int id, int ang, Vec3View *pos, char n);
extern float math_vec3_length(Vec3View *v);
extern Vec3View k_fx_boss_beam_move_pulse_pos;
extern int game_should_end_effects();
extern float k_boss_beam_max_scales[];
void fx_boss_beam_check_hits(Obj_3 *o);
void fx_boss_beam_move_pulse(Obj_3 *o);
void fx_trail_resize_list(Obj_2 *o);

/* Boss beam: spreads its length over the beam parts */
void fx_boss_beam_set_length(Obj *obj, int start, int end, float len)
{
    int i;

    for (i = start; i < end; i++) {
        if (len >= 4000.0f) {
            obj->part[i]->active = 1;
            obj->part[i]->scale.z = 1.0f;
        } else if (len > 0.0f) {
            obj->part[i]->active = 1;
            obj->part[i]->scale.z = len / 4000.0f;
        } else {
            obj->part[i]->active = 0;
            obj->part[i]->scale.z = 0.0f;
        }
        len -= 4000.0f;
    }
}

/* Boss beam: takes position and direction from the boss */
void fx_boss_beam_follow_owner(Obj *obj, Pl *fighter)
{
    Vec3View from_owner;
    int ang;

    obj->pos = k_boss_beam_offsets[0];
    math_mat_transform_point(&obj->pos, fighter->mat);
    obj->pos.y = fighter->pos.y + 200.0f;
    math_vec3_sub(&from_owner, &obj->pos, &fighter->pos);
    if (from_owner.z == 0.0f) {
        from_owner.z = 0.00001f;
    }
    ang = math_atan_angle16(from_owner.x / from_owner.z);
    if (from_owner.z < 0.0f) {
        ang += ANGLE_180;
    }
    obj->rot = fighter->rot;
    obj->rot.x += fighter->aim_pitch;
    obj->rot.y = ang;
}

/* Boss beam: grows, tests hits and ends */
void fx_update_boss_beam(Obj_2 *obj)
{
    Pl *fighter;
    Obj_2 *segment;
    int i;
    float old;
    float gap;

    fighter = (Pl *)obj->owner;
    if (fighter->state_id != PL_STATE_SPECIAL) {
        obj->state = 3;
    }
    if (game_should_end_effects()) {
        obj->state = 3;
    }
    fx_boss_beam_follow_owner(obj, fighter);
    switch (obj->state) {
    case 0:
        obj->state++;
        for (i = 1; i < 1; i++) {
            obj->part[i]->pos.z = 4000.0f;
        }
        obj->part[0]->scale.x = obj->part[0]->scale.y = 1.0f;
        DIST(obj) = 0.0f;
        obj->blocked = 0;
        obj->nsegments = 0;
        obj->hit_hold = 0;
        obj->regrow_wait = 0;
        obj->step2 = 0;
        /* fall through */
    case 1:
        if (obj->step2) {
            obj->step2--;
        }
        if (obj->regrow_wait) {
            obj->regrow_wait--;
        }
        if (obj->hit_hold) {
            obj->hit_hold--;
            obj->step2 = 1;
        }
        if (!obj->hit_hold) {
            old = DIST(obj);
            fx_boss_beam_check_hits(obj);
            if (!obj->blocked) {
                if (!((Pl *)obj->owner)->hitstop) {
                    DIST(obj) += 100.0f;
                }
            } else if (obj->step2) {
                gap = DIST(obj) - old + 100.0f;
                if (gap > 0.0f && gap < 200.0f) {
                    DIST(obj) = old;
                }
            }
        }
        fx_boss_beam_set_length(obj, 0, 1, DIST(obj));
        fx_trail_resize_list(obj);
        fx_boss_beam_move_pulse(obj);
        if (obj->part[0]->scale.x <= k_boss_beam_max_scales[obj->count_a]) {
            obj->part[0]->scale.x += 0.099999994f;
            obj->part[0]->scale.y += 0.099999994f;
        }
        if (fighter->count_a) {
            obj->state++;
            for (i = 0, segment = obj->next; i < obj->nsegments; i++) {
                if (segment->update == fx_boss_beam_update_segment) {
                    obj_destroy(segment);
                }
                segment = segment->next;
            }
            obj->part[1]->active = 0;
        }
        break;
    case 2:
        obj->part[0]->scale.x -= 0.099999994f;
        obj->part[0]->scale.y -= 0.099999994f;
        if (obj->part[0]->scale.x <= 0.0f) {
            obj->state++;
        }
        break;
    case 3:
        obj_destroy(obj);
        break;
    }
}

void fx_trail_resize_list(Obj_2 *obj)
{
    float len = *(float *)&obj->count_b;
    int old, wanted, i, grow;
    float six;
    Obj_2 *segment;

    if (obj->hit_hold && obj->regrow_wait == 0) {
        len += 100.0f;
    }
    old = obj->nsegments;
    if (len > 4000.0f) {
        len = 4000.0f;
    }
    six = 60.0f;
    wanted = math_round_away_float(len / six);
    if (wanted > obj->nsegments) {
        grow = wanted - old;
        for (i = 0; i < grow; i++) {
            if (fx_boss_beam_spawn_segment(obj)) {
                obj->nsegments++;
            }
        }
        wanted = obj->nsegments;
    } else if (wanted < obj->nsegments) {
        for (i = 0, segment = obj->next; i < wanted; i++) {
            segment = segment->next;
        }
        for (; i < old; i++) {
            if (segment->update == fx_boss_beam_update_segment) {
                obj_destroy(segment);
                obj->nsegments--;
            }
            segment = segment->next;
        }
        wanted = obj->nsegments;
    }
    for (i = 0, segment = obj->next; i < wanted; i++) {
        segment->rot = obj->rot;
        segment->pos = obj->pos;
        segment->pos.y += -(math_cos_angle16(-segment->rot.x + HEADING_BASE) * i * six);
        segment->pos.x += (math_cos_angle16(-segment->rot.y + HEADING_BASE) * i * six) *
                          math_sin_angle16(-segment->rot.x + HEADING_BASE);
        segment->pos.z += (math_sin_angle16(-segment->rot.y + HEADING_BASE) * i * six) *
                          math_sin_angle16(-segment->rot.x + HEADING_BASE);
        segment = segment->next;
    }
    obj->nsegments = wanted;
}

/* Boss beam: shortens at a hit and spawns the impact effects */
void fx_boss_beam_check_hits(Obj_3 *obj)
{
    ShellWork *work;
    Obj_3 *segment;
    int i;
    int count;
    int unused_m;
    char one;
    Vec3View to_segment;

    work = WORK(obj);
    segment = NEXT(obj);
    count = obj->nsegments;
    for (i = 0; i < count; i++) {
        if (segment->hit_count != 0) {
            fx_spawn_aimed_growing_streaks(&segment->pos, &segment->rot, 1);
        }
        segment = NEXT(segment);
    }
    obj->blocked = 0;
    count = obj->nsegments;
    segment = NEXT(obj);
    for (i = 0, one = 1; i < count; i++) {
        if (segment->nwalls || segment->hit_count) {
            obj->blocked = one;
            to_segment = segment->pos;
            math_vec3_sub(&to_segment, &to_segment, &obj->pos);
            DIST(obj) = math_vec3_length(&to_segment);
            obj->hit_hold = 5;
            obj->regrow_wait = 4;
            if (segment->nwalls != 0 && segment->ground_contact) {
                fx_spawn_boss_random_shards(obj->id, work->shard_side, &segment->pos);
                if (obj->owner->count_b != 0) {
                    work->blast_side ^= 1;
                    fx_spawn_boss_blast(obj->id, obj->rot.y, &segment->pos, work->blast_side);
                } else {
                    fx_spawn_boss_blast(obj->id, obj->rot.y, &segment->pos, work->blast_side ^ 1);
                    work->blast_side = (obj->id, 1);
                }
                work->shard_side ^= 1;
                work->pos = segment->pos;
                work->flash_timer = 8;
            } else {
                fx_spawn_aimed_growing_streaks(&segment->pos, &segment->rot, 1);
            }
            break;
        }
        segment = NEXT(segment);
    }
    if (obj->blocked) {
        for (segment = NEXT(segment); i < count - 1; i++) {
            if (segment->update == fx_boss_beam_update_segment) {
                obj_destroy(segment);
                obj->nsegments--;
            }
            segment = NEXT(segment);
        }
    }
}

/* Boss beam: moves the light pulse along the beam */
void fx_boss_beam_move_pulse(Obj_3 *obj)
{
    register ShellWork *work;
    ObjPart_3 *part;
    register ObjPart_3 *pulse;
    ObjPart_3 **parts;
    int index;

    work = WORK(obj);
    if (--work->pulse_timer == 0) {
        work->pulse_timer = 4;
        index = work->pulse_part;
        index++;
        pulse = obj->part[index];
        if (pulse->active) {
            work->pulse_timer = 1;
        } else {
            pulse->active = 1;
            pulse->pos = k_fx_boss_beam_move_pulse_pos;
            pulse->r = 0.0f;
            pulse->vel.x = 0.0f;
            pulse->vel.y = 100.0f;
            work->pulse_part = 0;
        }
    }
    parts = obj->part;
    part = parts[1];
    if (part->active != 0) {
        if (part->r < 1.0f) {
            part->r += 0.099999994f;
        }
        part->pos.z = part->vel.x;
        if (part->pos.z * obj->scale.z >= DIST(obj)) {
            part->active = 0;
        } else {
            part->vel.x += part->vel.y;
        }
    }
}
