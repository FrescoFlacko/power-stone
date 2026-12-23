/* @unit 0c0c8acc-0c0c964c -extra=a=400 -macsave=1 */
#include "game/globals.h"

typedef struct {
    unsigned char active; /* 0x00 */
    unsigned char f1;
    short flags; /* 0x02 */
    Vec3 pos; /* 0x04 */
    Rot3 rot; /* 0x10 */
    Vec3 scale; /* 0x1C */
    Vec3 f28; /* 0x28 */
    Vec3 f34; /* 0x34 */
    float a, r, g, b; /* 0x40 */
    float mtx[16]; /* 0x50 */
    int f90; /* 0x90 */
    char p94[0x9C - 0x94];
    int f9c; /* 0x9C */
} ObjPartView;
typedef struct {
    float len; /* 0x00 */
    signed char step; /* 0x04 */
    signed char timer; /* 0x05 */
    signed char f6[1]; /* 0x06 */
    char p7[0x14 - 7];
} TrailRec;
typedef struct {
    unsigned char active; /* 0x00 */
    unsigned char f1;
    short flags; /* 0x02 */
    Vec3 pos; /* 0x04 */
    Rot3 rot; /* 0x10 */
    Vec3 scale; /* 0x1C */
} ObjPart_2;
typedef struct {
    float len; /* 0x00 */
    signed char step; /* 0x04 */
    signed char timer; /* 0x05 */
    signed char f6; /* 0x06 */
} TrailRec_2;
typedef struct Seg Seg;
struct Seg {
    char p00[0x0C];
    signed char fc; /* 0x00C */
    signed char fd;
    signed char count; /* 0x00E */
    signed char hit; /* 0x00F */
    void (*update)(Seg *); /* 0x010 */
    char p14[4];
    Seg *next; /* 0x018 */
    char p1c[4];
    Vec3 pos; /* 0x020 */
    Rot3 rot; /* 0x02C */
    char p38[0x50 - 0x38];
    Vec3 scale; /* 0x050 */
    char p5c[0xEE - 0x5C];
    short fee; /* 0x0EE */
    short ff0, ff2; /* 0x0F0 */
    char pf4[0x108 - 0xF4];
    signed char f108; /* 0x108 */
    char p109[0x2D8 - 0x109];
    signed char f2d8; /* 0x2D8 */
    char p2d9[0x2E0 - 0x2D9];
    ObjPart_2 *part[10]; /* 0x2E0 */
    TrailRec_2 rec; /* 0x308 */
};
typedef struct {
    char p0[0x0C];
    Vec3 pos; /* 0x0C */
    char p18[0xB0 - 0x18];
} Cam;
typedef struct {
    Cam rec[2];
} Cams;
extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void *memset(void *dst, int c, unsigned int n);
extern void fx_update_trail_chain(GameObject *o);
extern float math_sin_angle16(int a);
extern float math_cos_angle16(int a);
extern void math_vec3_sub(Vec3 *out, Vec3 *a, Vec3 *b);
extern float math_vec3_length(Vec3 *v);
extern void fx_spawn_aimed_growing_streaks(Vec3 *, Rot3 *, signed char);
extern void fx_update_trail_segment(Seg *o);
typedef struct {
    char p0[0x71BA];
    signed char state_id; /* 0x71BA */
} PlState;
extern int game_should_end_effects(void);
extern void fx_spawn_valgas_trail_afterglow(GameObject *o);
extern void snd_play_char_voice(Fighter *, int);
extern int fx_trail_spawn_segment(GameObject *o);
extern float math_round_away_float(float x);
void fx_trail_resize_chain(GameObject *o);
void fx_trail_find_hit_segment(Seg *o);
void fx_trail_update_flash(Seg *o);

void fx_spawn_trail_chain(GameObject *src, unsigned char n)
{
    GameObject *o;
    ObjPartView *part;
    TrailRec *rec;
    int link;

    if ((o = obj_create(1, 1, 4, 0)) == 0) {
        return;
    }
    o->active = 1;
    o->slot = src->slot;
    o->kind = src->kind;
    o->visible = 1;
    o->flags = 31;
    o->prio = 25;
    o->update = fx_update_trail_chain;
    o->pos = src->pos;
    o->rot = src->rot;
    o->rot.x += k_valgas_ground_flash_rot[n];
    o->scale.z = o->scale.x = o->scale.y = 1.0f;
    rec = (TrailRec *)((signed char *)&o->rec);
    memset(rec, 0, 20);
    rec->f6[0] = k_valgas_trail_flags[n];
    link = 0;
    ((ObjPartView **)o->part)[0]->active = 1;
    ((ObjPartView **)o->part)[0]->flags = 31;
    obj_part_set_model((ObjPart *)(((ObjPartView **)o->part)[0]),
                       ((char *)g_spr_bank_player_fx) + (signed char)(src->slot * 24), 21);
    ((ObjPartView **)o->part)[0]->scale.z = 0.0f;
    ((ObjPartView **)o->part)[0]->f90 = link;
    link = (int)((ObjPartView **)o->part)[0]->mtx;
    link = 0;
    ((ObjPartView **)o->part)[1]->active = 1;
    ((ObjPartView **)o->part)[1]->flags = 31;
    obj_part_set_model((ObjPart *)(((ObjPartView **)o->part)[1]),
                       ((char *)g_spr_bank_player_fx) + (signed char)(src->slot * 24), 22);
    ((ObjPartView **)o->part)[1]->scale.z = 0.0f;
    ((ObjPartView **)o->part)[1]->f90 = link;
    link = (int)((ObjPartView **)o->part)[1]->mtx;
    link = 0;
    ((ObjPartView **)o->part)[2]->active = 1;
    ((ObjPartView **)o->part)[2]->flags = 31;
    obj_part_set_model((ObjPart *)(((ObjPartView **)o->part)[2]),
                       ((char *)g_spr_bank_player_fx) + (signed char)(src->slot * 24), 23);
    ((ObjPartView **)o->part)[2]->scale.z = 0.0f;
    ((ObjPartView **)o->part)[2]->f90 = link;
    link = (int)((ObjPartView **)o->part)[2]->mtx;
    part = ((ObjPartView **)o->part)[3];
    obj_part_set_model((ObjPart *)part, g_res_kyoutsuu, 106);
    part->active = 0;
    part->flags = 543;
    part->scale.x = part->scale.y = part->scale.z = 0.125f;
    part->scale.x = part->scale.y = 1.0f;
    part->scale.z = 1.0f / o->scale.z;
    part->r = part->g = part->b = 1.0f;
    o->owner = src;
    o->timer = 4;
    o->count_a = n;
}

void fx_trail_set_part_lengths(GameObject *o, float len, int start, int end)
{
    int i;

    for (i = start; i < end; i++) {
        if (len >= 4000.0f) {
            ((ObjPartView **)o->part)[i]->active = 1;
            ((ObjPartView **)o->part)[i]->scale.z = 1.0f;
        } else if (len > 0.0f) {
            ((ObjPartView **)o->part)[i]->active = 1;
            ((ObjPartView **)o->part)[i]->scale.z = len / 4000.0f;
        } else {
            ((ObjPartView **)o->part)[i]->active = 0;
            ((ObjPartView **)o->part)[i]->scale.z = 0.0f;
        }
        len -= 4000.0f;
    }
}

#define TRAIL_OFS(o) ((Vec3 *)((char *)k_valgas_ground_flash_pos + (signed char)((o)->count_a * 12)))
#define TRAIL_LEN(o) (*(float *)&(o)->count_b)

void fx_update_trail_chain(GameObject *o)
{
    TrailRec *rec;
    GameObject *seg;
    int i;
    float len;
    float d;

    if (((PlState *)o->owner)->state_id != 11)
        o->state = 3;
    if (0U) {
        o->f0d = 3;
    }
    if (game_should_end_effects())
        o->state = 3;
    rec = (TrailRec *)((signed char *)&o->rec);
    o->rot.y = o->owner->rot.y;
    o->pos.x = o->owner->pos.x;
    o->pos.z = o->owner->pos.z;
    o->pos.y = o->owner->pos.y + TRAIL_OFS(o)->y;
    o->pos.x +=
        math_sin_angle16(o->rot.y) * TRAIL_OFS(o)->z + math_cos_angle16(o->rot.y) * TRAIL_OFS(o)->x;
    o->pos.z +=
        math_cos_angle16(o->rot.y) * TRAIL_OFS(o)->z - math_sin_angle16(o->rot.y) * TRAIL_OFS(o)->x;
    if (o->timer) {
        if (--o->timer == 0)
            fx_spawn_valgas_trail_afterglow(o);
    }
    switch (o->state) {
    case 0:
        o->state++;
        for (i = 1; i < 1; i++)
            ((ObjPartView **)o->part)[i]->pos.z = 4000.0f;
        ((ObjPartView **)o->part)[0]->scale.x = ((ObjPartView **)o->part)[0]->scale.y = 0.0f;
        for (i = 2; i < 2; i++)
            ((ObjPartView **)o->part)[i]->pos.z = 4000.0f;
        ((ObjPartView **)o->part)[1]->scale.x = ((ObjPartView **)o->part)[1]->scale.y = 0.0f;
        for (i = 3; i < 3; i++)
            ((ObjPartView **)o->part)[i]->pos.z = 4000.0f;
        ((ObjPartView **)o->part)[2]->scale.x = ((ObjPartView **)o->part)[2]->scale.y = 0.0f;
        o->count_b = 0;
        o->f0f = 0;
        o->f0e = 0;
        o->f0d = 0;
        o->f0c = 0;
        o->step2 = 0;
        o->step = 0;
        snd_play_char_voice((Fighter *)o->owner, k_valgas_trail_voices[o->count_a]);
    case 1:
        if (o->step2)
            o->step2--;
        if (o->f0c)
            o->f0c--;
        if (o->f0d) {
            o->f0d--;
            o->step2 = 1;
        }
        if (!o->f0d) {
            len = TRAIL_LEN(o);
            fx_trail_find_hit_segment((Seg *)o);
            if (!o->f0f) {
                if (!o->owner->hitstop)
                    TRAIL_LEN(o) += 100.0f;
            } else if (o->step2) {
                d = TRAIL_LEN(o) - len + 100.0f;
                if (d > 0.0f && d < 200.0f)
                    TRAIL_LEN(o) = len;
            }
        }
        d = TRAIL_LEN(o) + 100.0f * k_valgas_trail_lengths[o->count_a];
        rec->len = d;
        fx_trail_set_part_lengths(o, d, 0, 1);
        fx_trail_set_part_lengths(o, d, 1, 2);
        fx_trail_set_part_lengths(o, d, 2, 3);
        fx_trail_resize_chain(o);
        fx_trail_update_flash((Seg *)o);
        if (((ObjPartView **)o->part)[0]->scale.x <= k_valgas_trail_lengths[o->count_a]) {
            ((ObjPartView **)o->part)[0]->scale.x += 0.099999994f;
            ((ObjPartView **)o->part)[0]->scale.y += 0.099999994f;
        }
        if (((ObjPartView **)o->part)[1]->scale.x <= k_valgas_trail_lengths[o->count_a]) {
            ((ObjPartView **)o->part)[1]->scale.x += 0.099999994f;
            ((ObjPartView **)o->part)[1]->scale.y += 0.099999994f;
        }
        if (((ObjPartView **)o->part)[2]->scale.x <= k_valgas_trail_lengths[o->count_a]) {
            ((ObjPartView **)o->part)[2]->scale.x += 0.099999994f;
            ((ObjPartView **)o->part)[2]->scale.y += 0.099999994f;
        }
        if (!o->step) {
            if (o->owner->timer < 15)
                o->step = 1;
        }
        if (o->owner->count_a) {
            o->state++;
            for (i = 0, seg = o->next; i < o->f0e; i++, seg = seg->next) {
                if (0U) {
                    seg++;
                }
                if (seg->update == fx_update_trail_segment)
                    obj_destroy(seg);
            }
            ((ObjPartView **)o->part)[3]->active = 0;
        }
        break;
    case 2:
        ((ObjPartView **)o->part)[0]->scale.x -= 0.099999994f;
        ((ObjPartView **)o->part)[0]->scale.y -= 0.099999994f;
        ((ObjPartView **)o->part)[1]->scale.x -= 0.099999994f;
        ((ObjPartView **)o->part)[1]->scale.y -= 0.099999994f;
        ((ObjPartView **)o->part)[2]->scale.x -= 0.099999994f;
        ((ObjPartView **)o->part)[2]->scale.y -= 0.099999994f;
        if (((ObjPartView **)o->part)[0]->scale.x <= 0.0f)
            o->state++;
        break;
    case 3:
        obj_destroy(o);
        break;
    }
}

void fx_trail_resize_chain(GameObject *o)
{
    float len;
    float step;
    int cnt;
    int n;
    int d;
    int i;
    GameObject *seg;

    len = TRAIL_LEN(o);
    if (o->f0d && !o->f0c)
        len += 100.0f;
    n = o->f0e;
    if (len > 4000.0f)
        len = 4000.0f;
    if (o->count_a < 3)
        step = 45.0f;
    else
        step = 90.0f;
    cnt = (int)math_round_away_float(len / step);
    if (cnt > o->f0e) {
        d = cnt - n;
        for (i = 0; i < d; i++) {
            if (fx_trail_spawn_segment(o))
                o->f0e++;
        }
        cnt = o->f0e;
    } else if (cnt < o->f0e) {
        for (i = 0, seg = o->next; i < cnt; i++, seg = seg->next)
            ;
        for (; i < n; i++, seg = seg->next) {
            if (seg->update == fx_update_trail_segment) {
                obj_destroy(seg);
                o->f0e--;
            }
        }
        cnt = o->f0e;
    }
    for (i = 0, seg = o->next; i < cnt; i++, seg = seg->next) {
        seg->rot = o->rot;
        seg->pos = o->pos;
        seg->pos.y += -(math_cos_angle16(0x14000 - seg->rot.x) * (i + 1) * step);
        seg->pos.x += math_cos_angle16(0x14000 - seg->rot.y) * (i + 1) * step *
                      math_sin_angle16(0x14000 - seg->rot.x);
        seg->pos.z += math_sin_angle16(0x14000 - seg->rot.y) * (i + 1) * step *
                      math_sin_angle16(0x14000 - seg->rot.x);
    }
    o->f0e = cnt;
}

void fx_trail_find_hit_segment(Seg *o)
{
    Vec3 v;
    TrailRec_2 *rec;
    Seg *cur;
    int i;
    int n;

    rec = &o->rec;
    o->hit = 0;
    cur = o->next;
    n = o->count;
    for (i = 0; i < n; i++) {
        if (cur->f2d8 || cur->f108) {
            o->hit = 1;
            v = cur->pos;
            math_vec3_sub(&v, &v, &o->pos);
            *(float *)&o->ff0 = math_vec3_length(&v);
            o->fd = 5;
            o->fc = 4;
            v = cur->pos;
            v.x += math_sin_angle16(o->rot.y) * k_valgas_trail_lengths[o->fee] * math_cos_angle16(o->rot.x) *
                   120.0f;
            v.z += math_cos_angle16(o->rot.y) * k_valgas_trail_lengths[o->fee] * math_cos_angle16(o->rot.x) *
                   120.0f;
            v.y += -(math_sin_angle16(o->rot.x) * k_valgas_trail_lengths[o->fee] * 120.0f);
            fx_spawn_aimed_growing_streaks(&v, &cur->rot, rec->f6);
            rec->timer = 8;
            break;
        }
        cur = cur->next;
    }
    if (o->hit) {
        Seg *p;

        for (p = cur->next; i < n - 1; i++, p = p->next) {
            if (p->update == fx_update_trail_segment) {
                obj_destroy((GameObject *)p);
                o->count--;
            }
        }
    }
}

void fx_trail_update_flash(Seg *o)
{
    Vec3 v;
    ObjPart_2 *part;
    TrailRec_2 *rec;

    rec = &o->rec;
    part = o->part[3];
    if (rec->timer)
        rec->timer--;
    if (rec->timer) {
        part->active = 1;
        part->pos.z = rec->len / o->scale.z;
        switch (rec->step) {
        case 0:
            rec->step++;
            part->scale.x = 0.125f;
            break;
        case 1:
            part->scale.x += 0.25f;
            if (part->scale.x >= 1.0f) {
                rec->step++;
                part->scale.x = 1.0f;
            }
            break;
        case 2:
            part->scale.x -= 0.125f;
            if (part->scale.x <= 0.25f)
                rec->step++;
            break;
        case 3:
            part->scale.x += 0.125f;
            if (part->scale.x >= 0.5f)
                rec->step--;
            break;
        }
        part->scale.y = part->scale.z = part->scale.x;
        part->scale.z = part->scale.z / o->scale.z;
        math_vec3_sub(&v, (Vec3 *)&((Cams *)g_cam_records)->rec[1] + 1, &part->pos);
        if (math_vec3_length(&v) <= 400.0f)
            part->active = 0;
    } else {
        part->active = 0;
        rec->step = 0;
    }
}
