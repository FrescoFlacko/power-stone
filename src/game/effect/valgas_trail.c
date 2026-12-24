/* @unit 0c0c8acc-0c0c964c -extra=a=400 -macsave=1 */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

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
    int mtx_ptr; /* 0x90 */
    char p94[0x9C - 0x94];
    int f9c; /* 0x9C */
} ObjPartView;
typedef struct {
    float len; /* 0x00 */
    signed char step; /* 0x04 */
    signed char timer; /* 0x05 */
    signed char streak_kind[1]; /* 0x06 */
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
    signed char streak_kind; /* 0x06 */
} TrailRec_2;
typedef struct Seg Seg;
struct Seg {
    char p00[0x0C];
    signed char regrow_wait; /* 0x00C */
    signed char hit_hold;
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
    short count_a; /* 0x0EE */
    short length, ff2; /* 0x0F0 */
    char pf4[0x108 - 0xF4];
    signed char hit_count; /* 0x108 */
    char p109[0x2D8 - 0x109];
    signed char nwalls; /* 0x2D8 */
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

/* Creates one of Valgas's beams: three models that share the beam's length and a hidden flash for
   its end. kind picks the tilt, size, voice and hit records from tables. */
void fx_spawn_trail_chain(GameObject *source, unsigned char kind)
{
    GameObject *obj;
    ObjPartView *part;
    TrailRec *rec;
    int link;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 4, 0)) == 0) {
        return;
    }
    obj->active = 1;
    obj->slot = source->slot;
    obj->kind = source->kind;
    obj->visible = 1;
    obj->flags = DRAW_POS_ROT_SCALE;
    obj->prio = LIGHTS_DEFAULT;
    obj->update = fx_update_trail_chain;
    obj->pos = source->pos;
    obj->rot = source->rot;
    obj->rot.x += k_valgas_ground_flash_rot[kind];
    obj->scale.z = obj->scale.x = obj->scale.y = 1.0f;
    rec = (TrailRec *)((signed char *)&obj->rec);
    memset(rec, 0, 20);
    rec->streak_kind[0] = k_valgas_trail_flags[kind];
    link = 0;
    ((ObjPartView **)obj->part)[0]->active = 1;
    ((ObjPartView **)obj->part)[0]->flags = DRAW_POS_ROT_SCALE;
    obj_part_set_model((ObjPart *)(((ObjPartView **)obj->part)[0]),
                       ((char *)g_spr_bank_player_fx) + (signed char)(source->slot * SPR_BANK_SIZE),
                       21);
    ((ObjPartView **)obj->part)[0]->scale.z = 0.0f;
    ((ObjPartView **)obj->part)[0]->mtx_ptr = link;
    link = (int)((ObjPartView **)obj->part)[0]->mtx;
    link = 0;
    ((ObjPartView **)obj->part)[1]->active = 1;
    ((ObjPartView **)obj->part)[1]->flags = DRAW_POS_ROT_SCALE;
    obj_part_set_model((ObjPart *)(((ObjPartView **)obj->part)[1]),
                       ((char *)g_spr_bank_player_fx) + (signed char)(source->slot * SPR_BANK_SIZE),
                       22);
    ((ObjPartView **)obj->part)[1]->scale.z = 0.0f;
    ((ObjPartView **)obj->part)[1]->mtx_ptr = link;
    link = (int)((ObjPartView **)obj->part)[1]->mtx;
    link = 0;
    ((ObjPartView **)obj->part)[2]->active = 1;
    ((ObjPartView **)obj->part)[2]->flags = DRAW_POS_ROT_SCALE;
    obj_part_set_model((ObjPart *)(((ObjPartView **)obj->part)[2]),
                       ((char *)g_spr_bank_player_fx) + (signed char)(source->slot * SPR_BANK_SIZE),
                       23);
    ((ObjPartView **)obj->part)[2]->scale.z = 0.0f;
    ((ObjPartView **)obj->part)[2]->mtx_ptr = link;
    link = (int)((ObjPartView **)obj->part)[2]->mtx;
    part = ((ObjPartView **)obj->part)[3];
    obj_part_set_model((ObjPart *)part, g_res_kyoutsuu, 106);
    part->active = 0;
    part->flags = DRAW_POS_ROT_SCALE | DRAW_TINT;
    part->scale.x = part->scale.y = part->scale.z = 0.125f;
    part->scale.x = part->scale.y = 1.0f;
    part->scale.z = 1.0f / obj->scale.z;
    part->r = part->g = part->b = 1.0f;
    obj->owner = source;
    obj->timer = 4;
    obj->count_a = kind;
}

void fx_trail_set_part_lengths(GameObject *obj, float len, int start, int end)
{
    int i;

    for (i = start; i < end; i++) {
        if (len >= 4000.0f) {
            ((ObjPartView **)obj->part)[i]->active = 1;
            ((ObjPartView **)obj->part)[i]->scale.z = 1.0f;
        } else if (len > 0.0f) {
            ((ObjPartView **)obj->part)[i]->active = 1;
            ((ObjPartView **)obj->part)[i]->scale.z = len / 4000.0f;
        } else {
            ((ObjPartView **)obj->part)[i]->active = 0;
            ((ObjPartView **)obj->part)[i]->scale.z = 0.0f;
        }
        len -= 4000.0f;
    }
}

#define TRAIL_OFS(o) \
    ((Vec3 *)((char *)k_valgas_ground_flash_pos + (signed char)((o)->count_a * 12)))
#define TRAIL_LEN(o) (*(float *)&(o)->count_b)

/* Runs the beam: it stays on Valgas's hand (table offset, turned with him) and grows 100 units a
   frame until one of its segments hits something. The parts, the segment objects and the end flash
   are updated to the new length. When his count_a is set the segments are destroyed and the beam
   narrows away. */
void fx_update_trail_chain(GameObject *obj)
{
    TrailRec *rec;
    GameObject *seg;
    int i;
    float len;
    float gap;

    if (((PlState *)obj->owner)->state_id != PL_STATE_SPECIAL)
        obj->state = 3;
    /* never runs: steers SHC's register and scheduling choices (README.md) */
    if (0U) {
        obj->work_b = 3;
    }
    if (game_should_end_effects())
        obj->state = 3;
    rec = (TrailRec *)((signed char *)&obj->rec);
    obj->rot.y = obj->owner->rot.y;
    obj->pos.x = obj->owner->pos.x;
    obj->pos.z = obj->owner->pos.z;
    obj->pos.y = obj->owner->pos.y + TRAIL_OFS(obj)->y;
    obj->pos.x += math_sin_angle16(obj->rot.y) * TRAIL_OFS(obj)->z +
                  math_cos_angle16(obj->rot.y) * TRAIL_OFS(obj)->x;
    obj->pos.z += math_cos_angle16(obj->rot.y) * TRAIL_OFS(obj)->z -
                  math_sin_angle16(obj->rot.y) * TRAIL_OFS(obj)->x;
    if (obj->timer) {
        if (--obj->timer == 0)
            fx_spawn_valgas_trail_afterglow(obj);
    }
    switch (obj->state) {
    case 0:
        obj->state++;
        for (i = 1; i < 1; i++)
            ((ObjPartView **)obj->part)[i]->pos.z = 4000.0f;
        ((ObjPartView **)obj->part)[0]->scale.x = ((ObjPartView **)obj->part)[0]->scale.y = 0.0f;
        for (i = 2; i < 2; i++)
            ((ObjPartView **)obj->part)[i]->pos.z = 4000.0f;
        ((ObjPartView **)obj->part)[1]->scale.x = ((ObjPartView **)obj->part)[1]->scale.y = 0.0f;
        for (i = 3; i < 3; i++)
            ((ObjPartView **)obj->part)[i]->pos.z = 4000.0f;
        ((ObjPartView **)obj->part)[2]->scale.x = ((ObjPartView **)obj->part)[2]->scale.y = 0.0f;
        obj->count_b = 0;
        obj->work_d = 0;
        obj->work_c = 0;
        obj->work_b = 0;
        obj->work_a = 0;
        obj->step2 = 0;
        obj->step = 0;
        snd_play_char_voice((Fighter *)obj->owner, k_valgas_trail_voices[obj->count_a]);
    case 1:
        if (obj->step2)
            obj->step2--;
        if (obj->work_a)
            obj->work_a--;
        if (obj->work_b) {
            obj->work_b--;
            obj->step2 = 1;
        }
        if (!obj->work_b) {
            len = TRAIL_LEN(obj);
            fx_trail_find_hit_segment((Seg *)obj);
            if (!obj->work_d) {
                if (!obj->owner->hitstop)
                    TRAIL_LEN(obj) += 100.0f;
            } else if (obj->step2) {
                gap = TRAIL_LEN(obj) - len + 100.0f;
                if (gap > 0.0f && gap < 200.0f)
                    TRAIL_LEN(obj) = len;
            }
        }
        gap = TRAIL_LEN(obj) + 100.0f * k_valgas_trail_lengths[obj->count_a];
        rec->len = gap;
        fx_trail_set_part_lengths(obj, gap, 0, 1);
        fx_trail_set_part_lengths(obj, gap, 1, 2);
        fx_trail_set_part_lengths(obj, gap, 2, 3);
        fx_trail_resize_chain(obj);
        fx_trail_update_flash((Seg *)obj);
        if (((ObjPartView **)obj->part)[0]->scale.x <= k_valgas_trail_lengths[obj->count_a]) {
            ((ObjPartView **)obj->part)[0]->scale.x += 0.099999994f;
            ((ObjPartView **)obj->part)[0]->scale.y += 0.099999994f;
        }
        if (((ObjPartView **)obj->part)[1]->scale.x <= k_valgas_trail_lengths[obj->count_a]) {
            ((ObjPartView **)obj->part)[1]->scale.x += 0.099999994f;
            ((ObjPartView **)obj->part)[1]->scale.y += 0.099999994f;
        }
        if (((ObjPartView **)obj->part)[2]->scale.x <= k_valgas_trail_lengths[obj->count_a]) {
            ((ObjPartView **)obj->part)[2]->scale.x += 0.099999994f;
            ((ObjPartView **)obj->part)[2]->scale.y += 0.099999994f;
        }
        if (!obj->step) {
            if (obj->owner->timer < 15)
                obj->step = 1;
        }
        if (obj->owner->count_a) {
            obj->state++;
            for (i = 0, seg = obj->next; i < obj->work_c; i++, seg = seg->next) {
                /* never runs: steers SHC's register and scheduling choices (README.md) */
                if (0U) {
                    seg++;
                }
                if (seg->update == fx_update_trail_segment)
                    obj_destroy(seg);
            }
            ((ObjPartView **)obj->part)[3]->active = 0;
        }
        break;
    case 2:
        ((ObjPartView **)obj->part)[0]->scale.x -= 0.099999994f;
        ((ObjPartView **)obj->part)[0]->scale.y -= 0.099999994f;
        ((ObjPartView **)obj->part)[1]->scale.x -= 0.099999994f;
        ((ObjPartView **)obj->part)[1]->scale.y -= 0.099999994f;
        ((ObjPartView **)obj->part)[2]->scale.x -= 0.099999994f;
        ((ObjPartView **)obj->part)[2]->scale.y -= 0.099999994f;
        if (((ObjPartView **)obj->part)[0]->scale.x <= 0.0f)
            obj->state++;
        break;
    case 3:
        obj_destroy(obj);
        break;
    }
}

void fx_trail_resize_chain(GameObject *obj)
{
    float len;
    float step;
    int wanted;
    int count;
    int grow;
    int i;
    GameObject *seg;

    len = TRAIL_LEN(obj);
    if (obj->work_b && !obj->work_a)
        len += 100.0f;
    count = obj->work_c;
    if (len > 4000.0f)
        len = 4000.0f;
    if (obj->count_a < 3)
        step = 45.0f;
    else
        step = 90.0f;
    wanted = (int)math_round_away_float(len / step);
    if (wanted > obj->work_c) {
        grow = wanted - count;
        for (i = 0; i < grow; i++) {
            if (fx_trail_spawn_segment(obj))
                obj->work_c++;
        }
        wanted = obj->work_c;
    } else if (wanted < obj->work_c) {
        for (i = 0, seg = obj->next; i < wanted; i++, seg = seg->next)
            ;
        for (; i < count; i++, seg = seg->next) {
            if (seg->update == fx_update_trail_segment) {
                obj_destroy(seg);
                obj->work_c--;
            }
        }
        wanted = obj->work_c;
    }
    for (i = 0, seg = obj->next; i < wanted; i++, seg = seg->next) {
        seg->rot = obj->rot;
        seg->pos = obj->pos;
        seg->pos.y += -(math_cos_angle16(HEADING_BASE - seg->rot.x) * (i + 1) * step);
        seg->pos.x += math_cos_angle16(HEADING_BASE - seg->rot.y) * (i + 1) * step *
                      math_sin_angle16(HEADING_BASE - seg->rot.x);
        seg->pos.z += math_sin_angle16(HEADING_BASE - seg->rot.y) * (i + 1) * step *
                      math_sin_angle16(HEADING_BASE - seg->rot.x);
    }
    obj->work_c = wanted;
}

void fx_trail_find_hit_segment(Seg *segment)
{
    Vec3 to_segment;
    TrailRec_2 *rec;
    Seg *cur;
    int i;
    int nsegments;

    rec = &segment->rec;
    segment->hit = 0;
    cur = segment->next;
    nsegments = segment->count;
    for (i = 0; i < nsegments; i++) {
        if (cur->nwalls || cur->hit_count) {
            segment->hit = 1;
            to_segment = cur->pos;
            math_vec3_sub(&to_segment, &to_segment, &segment->pos);
            *(float *)&segment->length = math_vec3_length(&to_segment);
            segment->hit_hold = 5;
            segment->regrow_wait = 4;
            to_segment = cur->pos;
            to_segment.x += math_sin_angle16(segment->rot.y) *
                            k_valgas_trail_lengths[segment->count_a] *
                            math_cos_angle16(segment->rot.x) * 120.0f;
            to_segment.z += math_cos_angle16(segment->rot.y) *
                            k_valgas_trail_lengths[segment->count_a] *
                            math_cos_angle16(segment->rot.x) * 120.0f;
            to_segment.y += -(math_sin_angle16(segment->rot.x) *
                              k_valgas_trail_lengths[segment->count_a] * 120.0f);
            fx_spawn_aimed_growing_streaks(&to_segment, &cur->rot, rec->streak_kind);
            rec->timer = 8;
            break;
        }
        cur = cur->next;
    }
    if (segment->hit) {
        Seg *rest;

        for (rest = cur->next; i < nsegments - 1; i++, rest = rest->next) {
            if (rest->update == fx_update_trail_segment) {
                obj_destroy((GameObject *)rest);
                segment->count--;
            }
        }
    }
}

/* Trail chain: animates the flash at its end */
void fx_trail_update_flash(Seg *segment)
{
    Vec3 from_eye;
    ObjPart_2 *part;
    TrailRec_2 *rec;

    rec = &segment->rec;
    part = segment->part[3];
    if (rec->timer)
        rec->timer--;
    if (rec->timer) {
        part->active = 1;
        part->pos.z = rec->len / segment->scale.z;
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
        part->scale.z = part->scale.z / segment->scale.z;
        math_vec3_sub(&from_eye, (Vec3 *)&((Cams *)g_cam_records)->rec[1] + 1, &part->pos);
        if (math_vec3_length(&from_eye) <= 400.0f)
            part->active = 0;
    } else {
        part->active = 0;
        rec->step = 0;
    }
}
