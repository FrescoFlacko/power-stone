/* @unit 0c0c99c0-0c0ca124 -extra=a=400 -macsave=1 */
#include "game/game.h"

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
    short fee; /* 0x00EE */
    char pf0[0x10B - 0xF0];
    signed char f10b; /* 0x010B */
    char p10c[0x47C0 - 0x10C];
    char mat[0xB0]; /* 0x47C0 */
    char p4870[0x71BA - 0x4870];
    signed char state_id; /* 0x71BA */
    char p71bb[0x7244 - 0x71BB];
    int f7244; /* 0x7244 */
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
    signed char fb; /* 0x00B */
    signed char fc;
    signed char fd;
    signed char fe; /* 0x00E */
    signed char ff; /* 0x00F */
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
    short fee;
    short ff0;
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
#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*24))
typedef struct {
    unsigned char active; /* 0x00 */
    unsigned char f1;
    short flags; /* 0x02 */
    Vec3View pos; /* 0x04 */
    Rot3View rot; /* 0x10 */
    Vec3View scale; /* 0x1C */
    Vec3View f28; /* 0x28 */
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
    signed char fc;
    signed char fd;
    signed char fe; /* 0x00E */
    signed char ff; /* 0x00F */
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
    short ff0;
    short ff2;
    char pf4[0x108 - 0xF4];
    signed char f108; /* 0x108 */
    char p109[0x118 - 0x109];
    int f118; /* 0x118 */
    char p11c[0x274 - 0x11C];
    float f274; /* 0x274 */
    char p278[0x2D8 - 0x278];
    signed char f2d8; /* 0x2D8 */
    char p2d9[0x2E0 - 0x2D9];
    ObjPart_3 *part[12]; /* 0x2E0 */
};
typedef struct {
    Vec3View pos; /* 0x00 */
    char fc;
    signed char fd;
    signed char fe;
    signed char ff;
    signed char f10;
    signed char f11;
} ShellWork;
#define WORK(o) ((ShellWork *)((char *)(o) + 0x308))
#define NEXT(o) (*(Obj_3 **)&(o)->p14[4])
#define DIST(o) (*(float *)&(o)->ff0)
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

void fx_boss_beam_set_length(Obj *o, int start, int end, float len)
{
    int i;

    for (i = start; i < end; i++) {
        if (len >= 4000.0f) {
            o->part[i]->active = 1;
            o->part[i]->scale.z = 1.0f;
        } else if (len > 0.0f) {
            o->part[i]->active = 1;
            o->part[i]->scale.z = len / 4000.0f;
        } else {
            o->part[i]->active = 0;
            o->part[i]->scale.z = 0.0f;
        }
        len -= 4000.0f;
    }
}

void fx_boss_beam_follow_owner(Obj *o, Pl *p)
{
    Vec3View d;
    int ang;

    o->pos = k_boss_beam_offsets[0];
    math_mat_transform_point(&o->pos, p->mat);
    o->pos.y = p->pos.y + 200.0f;
    math_vec3_sub(&d, &o->pos, &p->pos);
    if (d.z == 0.0f) {
        d.z = 0.00001f;
    }
    ang = math_atan_angle16(d.x / d.z);
    if (d.z < 0.0f) {
        ang += 0x8000;
    }
    o->rot = p->rot;
    o->rot.x += p->f7244;
    o->rot.y = ang;
}

void fx_update_boss_beam(Obj_2 *o)
{
    Pl *pl;
    Obj_2 *p;
    int i;
    float old;
    float d;

    pl = (Pl *)o->owner;
    if (pl->state_id != 11) {
        o->state = 3;
    }
    if (game_should_end_effects()) {
        o->state = 3;
    }
    fx_boss_beam_follow_owner(o, pl);
    switch (o->state) {
    case 0:
        o->state++;
        for (i = 1; i < 1; i++) {
            o->part[i]->pos.z = 4000.0f;
        }
        o->part[0]->scale.x = o->part[0]->scale.y = 1.0f;
        DIST(o) = 0.0f;
        o->ff = 0;
        o->fe = 0;
        o->fd = 0;
        o->fc = 0;
        o->fb = 0;
        /* fall through */
    case 1:
        if (o->fb) {
            o->fb--;
        }
        if (o->fc) {
            o->fc--;
        }
        if (o->fd) {
            o->fd--;
            o->fb = 1;
        }
        if (!o->fd) {
            old = DIST(o);
            fx_boss_beam_check_hits(o);
            if (!o->ff) {
                if (!((Pl *)o->owner)->f10b) {
                    DIST(o) += 100.0f;
                }
            } else if (o->fb) {
                d = DIST(o) - old + 100.0f;
                if (d > 0.0f && d < 200.0f) {
                    DIST(o) = old;
                }
            }
        }
        fx_boss_beam_set_length(o, 0, 1, DIST(o));
        fx_trail_resize_list(o);
        fx_boss_beam_move_pulse(o);
        if (o->part[0]->scale.x <= k_boss_beam_max_scales[o->fee]) {
            o->part[0]->scale.x += 0.099999994f;
            o->part[0]->scale.y += 0.099999994f;
        }
        if (pl->fee) {
            o->state++;
            for (i = 0, p = o->next; i < o->fe; i++) {
                if (p->update == fx_boss_beam_update_segment) {
                    obj_destroy(p);
                }
                p = p->next;
            }
            o->part[1]->active = 0;
        }
        break;
    case 2:
        o->part[0]->scale.x -= 0.099999994f;
        o->part[0]->scale.y -= 0.099999994f;
        if (o->part[0]->scale.x <= 0.0f) {
            o->state++;
        }
        break;
    case 3:
        obj_destroy(o);
        break;
    }
}

void fx_trail_resize_list(Obj_2 *o)
{
    float len = *(float *)&o->ff0;
    int old, n, i, grow;
    float six;
    Obj_2 *p;

    if (o->fd && o->fc == 0) {
        len += 100.0f;
    }
    old = o->fe;
    if (len > 4000.0f) {
        len = 4000.0f;
    }
    six = 60.0f;
    n = math_round_away_float(len / six);
    if (n > o->fe) {
        grow = n - old;
        for (i = 0; i < grow; i++) {
            if (fx_boss_beam_spawn_segment(o)) {
                o->fe++;
            }
        }
        n = o->fe;
    } else if (n < o->fe) {
        for (i = 0, p = o->next; i < n; i++) {
            p = p->next;
        }
        for (; i < old; i++) {
            if (p->update == fx_boss_beam_update_segment) {
                obj_destroy(p);
                o->fe--;
            }
            p = p->next;
        }
        n = o->fe;
    }
    for (i = 0, p = o->next; i < n; i++) {
        p->rot = o->rot;
        p->pos = o->pos;
        p->pos.y += -(math_cos_angle16(-p->rot.x + 0x14000) * i * six);
        p->pos.x += (math_cos_angle16(-p->rot.y + 0x14000) * i * six) *
                    math_sin_angle16(-p->rot.x + 0x14000);
        p->pos.z += (math_sin_angle16(-p->rot.y + 0x14000) * i * six) *
                    math_sin_angle16(-p->rot.x + 0x14000);
        p = p->next;
    }
    o->fe = n;
}

void fx_boss_beam_check_hits(Obj_3 *o)
{
    ShellWork *w;
    Obj_3 *p;
    int i;
    int n;
    int m;
    char one;
    Vec3View v;

    w = WORK(o);
    p = NEXT(o);
    n = o->fe;
    for (i = 0; i < n; i++) {
        if (p->f108 != 0) {
            fx_spawn_aimed_growing_streaks(&p->pos, &p->rot, 1);
        }
        p = NEXT(p);
    }
    o->ff = 0;
    n = o->fe;
    p = NEXT(o);
    for (i = 0, one = 1; i < n; i++) {
        if (p->f2d8 || p->f108) {
            o->ff = one;
            v = p->pos;
            math_vec3_sub(&v, &v, &o->pos);
            DIST(o) = math_vec3_length(&v);
            o->fd = 5;
            o->fc = 4;
            if (p->f2d8 != 0 && p->f274) {
                fx_spawn_boss_random_shards(o->id, w->fe, &p->pos);
                if (o->owner->ff0 != 0) {
                    w->f11 ^= 1;
                    fx_spawn_boss_blast(o->id, o->rot.y, &p->pos, w->f11);
                } else {
                    fx_spawn_boss_blast(o->id, o->rot.y, &p->pos, w->f11 ^ 1);
                    w->f11 = (o->id, 1);
                }
                w->fe ^= 1;
                w->pos = p->pos;
                w->fd = 8;
            } else {
                fx_spawn_aimed_growing_streaks(&p->pos, &p->rot, 1);
            }
            break;
        }
        p = NEXT(p);
    }
    if (o->ff) {
        for (p = NEXT(p); i < n - 1; i++) {
            if (p->update == fx_boss_beam_update_segment) {
                obj_destroy(p);
                o->fe--;
            }
            p = NEXT(p);
        }
    }
}

void fx_boss_beam_move_pulse(Obj_3 *o)
{
    register ShellWork *w;
    ObjPart_3 *p;
    register ObjPart_3 *t;
    ObjPart_3 **q;
    int n;

    w = WORK(o);
    if (--w->f10 == 0) {
        w->f10 = 4;
        n = w->ff;
        n++;
        t = o->part[n];
        if (t->active) {
            w->f10 = 1;
        } else {
            t->active = 1;
            t->pos = k_fx_boss_beam_move_pulse_pos;
            t->r = 0.0f;
            t->f28.x = 0.0f;
            t->f28.y = 100.0f;
            w->ff = 0;
        }
    }
    q = o->part;
    p = q[1];
    if (p->active != 0) {
        if (p->r < 1.0f) {
            p->r += 0.099999994f;
        }
        p->pos.z = p->f28.x;
        if (p->pos.z * o->scale.z >= DIST(o)) {
            p->active = 0;
        } else {
            p->f28.x += p->f28.y;
        }
    }
}
