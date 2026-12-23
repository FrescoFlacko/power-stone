/* @unit 0c0203d0-0c025958 @fill 00 -extra=a=400 -macsave=1 */
#include "game/game.h"

typedef struct {
    float x, y, z;
} Vec3View;
typedef struct {
    Vec3View pos;
    float r;
    float h;
} HitCyl;
typedef struct {
    Vec3View pos;
    float r;
} HitSph;
typedef struct {
    Vec3View c;
    float r;
} Sphere;
typedef struct {
    Vec3View centre;
    float radius;
} SphereVolume;
typedef struct {
    Vec3View centre;
    float radius, height;
} CylinderVolume;
typedef struct {
    Vec3View centre;
    Vec3View half;
} BoxVolume2634;
typedef struct {
    Vec3View c;
    float r;
    float h;
    float d;
} HitBox2228;
typedef struct {
    float x, y, z;
    float w, h, d;
} HitBox3680;
typedef struct {
    Vec3View pos;
    float sx;
    float sy;
    float sz;
} HitBox;
typedef struct {
    short f0;
    short idx;
} HitEntry;
typedef struct {
    signed char part;
    signed char type;
    short index;
} HitRef;
typedef struct {
    Vec3View p0, p1;
    float radius;
} CapsuleVolume;
typedef struct {
    Vec3View p0, p1, p2, p3, p4, p5, p6, p7;
} BoxVolume;
typedef struct {
    float v[6];
} BoxShape;
typedef struct {
    short v[4];
} Entry8;
typedef struct {
    short v[5];
} Entry10;
typedef struct {
    short v[6];
} Entry12;
typedef struct {
    short v[7];
} Entry14;
typedef struct {
    short v[24];
} Entry48;
typedef struct {
    float m[16];
    char pad[0xB0 - 0x40];
} Mat;
typedef struct {
    float f00, f04, f08, f0c, f10, f14, f18, f1c;
    float f20, f24, f28, f2c, f30, f34, f38, f3c;
    float f40, f44, f48, f4c, f50, f54, f58, f5c;
} BoxF;
typedef struct {
    short f00, f02, f04, f06, f08, f0a, f0c, f0e;
    short f10, f12, f14, f16, f18, f1a, f1c, f1e;
    short f20, f22, f24, f26, f28, f2a, f2c, f2e;
} BoxS;
typedef struct Obj Obj;
struct Obj {
    unsigned char active, visible;
    signed char cls; /* 0x002 */
    signed char id; /* 0x003 */
    char p04[0x14 - 0x04];
    Obj *prev; /* 0x014 */
    Obj *next; /* 0x018 */
    Obj *owner; /* 0x01C */
    Vec3View pos; /* 0x020 */
    char p2c[0x50 - 0x2C];
    Vec3View scale; /* 0x050 */
    char p5c[0x6C - 0x5C];
    float mtx[16]; /* 0x06C */
    char pac[0xFC - 0xAC];
    Obj *hit_by; /* 0x0FC */
    char p100;
    signed char f101, f102; /* 0x101 */
    char p103[2];
    signed char f105, f106; /* 0x105 */
    signed char f107; /* 0x107 */
    char p108[2];
    signed char f10a; /* 0x10A */
    char p10b;
    Vec3View hit_pos; /* 0x10C */
    char p118[0x11C - 0x118];
    Obj *hits[10]; /* 0x11C */
    signed char nhits; /* 0x144 */
    char p145[3];
    HitSph sph[4]; /* 0x148 */
    HitSph body[8]; /* 0x188 */
    char p208[0x248 - 0x208];
    signed char f248; /* 0x248 */
    char p249[3];
    float f24c[6]; /* 0x24C */
    short f264[6]; /* 0x264 */
    Vec3View delta; /* 0x270 */
    signed char f27c; /* 0x27C */
    char p27d[3];
    int f280[5]; /* 0x280 */
    int f294[5]; /* 0x294 */
    signed char f2a8; /* 0x2A8 */
    signed char f2a9[5]; /* 0x2A9 */
    signed char f2ae[5]; /* 0x2AE */
    signed char f2b3[5]; /* 0x2B3 */
    signed char f2b8[5]; /* 0x2B8 */
    char p2bd[3];
    int f2c0[5]; /* 0x2C0 */
    float ground; /* 0x2D4 */
    signed char f2d8; /* 0x2D8 */
    char f2d9; /* 0x2D9 */
    char f2da; /* 0x2DA */
    char p2db[0x300 - 0x2DB];
    Mat mats[8][20]; /* 0x300 */
    char p7100[0x71F1 - 0x7100];
    signed char form; /* 0x71F1 */
    char p71f2[0x72D0 - 0x71F2];
};
#define SQ(x) ((x) * (x))
#define DIST(a, b)                                                           \
    math_signed_sqrt(SQ((a).pos.x - (b).pos.x) + SQ((a).pos.y - (b).pos.y) + \
                     SQ((a).pos.z - (b).pos.z))
#define ABS(x) (0.0f > (x) ? -(x) : (x))
#define MIN(x, y) (((x) < (y)) ? (x) : (y))
#define MAX(x, y) (((x) > (y)) ? (x) : (y))
#define ABSDIFF(a, b) (0.0f > (a) - (b) ? (b) - (a) : (a) - (b))
#define PUSH_X                                                        \
    if (a->f2d9) {                                                    \
        b->pos.x += (p->pos.x > q->pos.x ? -d.x : d.x);               \
    } else if (b->f2d9) {                                             \
        a->pos.x += (p->pos.x < q->pos.x ? -d.x : d.x);               \
    } else {                                                          \
        a->pos.x += (p->pos.x < q->pos.x ? -d.x / 2.0f : d.x / 2.0f); \
        b->pos.x += (p->pos.x > q->pos.x ? -d.x / 2.0f : d.x / 2.0f); \
    }
#define PUSH_Z                                                        \
    if (a->f2d9) {                                                    \
        b->pos.z += (p->pos.z > q->pos.z ? -d.z : d.z);               \
    } else if (b->f2d9) {                                             \
        a->pos.z += (p->pos.z < q->pos.z ? -d.z : d.z);               \
    } else {                                                          \
        a->pos.z += (p->pos.z < q->pos.z ? -d.z / 2.0f : d.z / 2.0f); \
        b->pos.z += (p->pos.z > q->pos.z ? -d.z / 2.0f : d.z / 2.0f); \
    }
#define PUSH_DIR(v)                        \
    if (a->f2d9) {                         \
        b->pos.x += -(dir.x * (v));        \
        b->pos.z += -(dir.z * (v));        \
    } else if (b->f2d9) {                  \
        a->pos.x += dir.x * (v);           \
        a->pos.z += dir.z * (v);           \
    } else {                               \
        a->pos.x += dir.x * (v) / 2.0f;    \
        a->pos.z += dir.z * (v) / 2.0f;    \
        b->pos.x += -(dir.x * (v)) / 2.0f; \
        b->pos.z += -(dir.z * (v)) / 2.0f; \
    }
#define PUSH_BOX_DIR_X                                                \
    if (a->f2d9) {                                                    \
        b->pos.x += dir.x * d.x;                                      \
        b->pos.z += dir.z * d.x;                                      \
    } else if (b->f2d9) {                                             \
        a->pos.x += (p->pos.x < q->pos.x ? -d.x : d.x);               \
    } else {                                                          \
        a->pos.x += (p->pos.x < q->pos.x ? -d.x / 2.0f : d.x / 2.0f); \
        b->pos.x += dir.x * d.x / 2.0f;                               \
        b->pos.z += dir.z * d.x / 2.0f;                               \
    }
#define PUSH_BOX_DIR_Z                                                \
    if (a->f2d9) {                                                    \
        b->pos.x += dir.x * d.z;                                      \
        b->pos.z += dir.z * d.z;                                      \
    } else if (b->f2d9) {                                             \
        a->pos.z += (p->pos.z < q->pos.z ? -d.z : d.z);               \
    } else {                                                          \
        a->pos.z += (p->pos.z < q->pos.z ? -d.z / 2.0f : d.z / 2.0f); \
        b->pos.x += dir.x * d.z / 2.0f;                               \
        b->pos.z += dir.z * d.z / 2.0f;                               \
    }
#undef ABS
#define ABS(x) ((x) < 0.0f ? -(x) : (x))
typedef struct {
    Vec3View centre;
    Vec3View half;
} BoxVolume_2;
typedef struct {
    Vec3View pos;
    Vec3View half; /* 0x0C */
} HitBox_3;
typedef struct {
    char p00[0x20];
    Vec3View pos; /* 0x020 */
    char p2c[0x2D4 - 0x2C];
    float ground; /* 0x2D4 */
} Obj_3;
/* Top of the box, read from memory again rather than reused. */
#define HIT_TOP_LIVE(b) (((volatile HitBox_3 *)(b))->pos.y + ((volatile HitBox_3 *)(b))->half.y)
typedef struct {
    Vec3View c;
    float r, h;
} Cyl;
typedef struct {
    Vec3View c;
    Vec3View half;
} Box;
typedef struct {
    int head; /* 0x00 */
    Vec3View pos; /* 0x04 */
    float sx, sy; /* 0x10 */
    char p18[0x28 - 0x18];
    int f28; /* 0x28 */
    float f2c; /* 0x2C */
    int f30;
    int f34; /* 0x34 */
} Sprite;
typedef struct {
    char p00[0x25];
    signed char stage; /* 0x25 */
} GameStateView;
typedef struct {
    signed char ncyl, nbox, nsph;
} StageHitCount;
#define ABSL(x) ((x) < 0.0f ? -(x) : (x))
#define ABSR(x) (0.0f > (x) ? -(x) : (x))
typedef struct {
    signed char part, type;
} StageRef;
extern Obj g_players[2];
extern Obj *g_obj_class_head[8];
extern signed char k_hit_part_counts_by_class[][2];
extern int *g_hit_table_desc[][8];
extern void hit_load_object_table(void);
extern void hit_world_reset(void);
extern void hit_stage_shapes_step(void);
extern void hit_objects_push_step(void);
extern void hit_players_overlap_step(void);
extern void hit_world_calc_displacement(void);
extern void nlPushMatrix(float *);
extern void nlSetTranslate(Vec3View *);
extern void nlStoreMatrix(float *);
extern void nlPopMatrix(int);
extern void math_mat_get_translate(void *, Vec3View *);
extern void math_mat_transform_vector(Vec3View *, void *);
extern void hit_apply_to_player(Obj *, Obj *);
extern void hit_apply_hitstop_only(Obj *, Obj *);
extern void hit_apply_to_object(Obj *, Obj *);
extern float math_signed_sqrt(float);
extern void math_vec3_normalize_fast(Vec3View *v);
extern void math_mat_transform_point(Vec3View *pt, float *mtx);
void hit_build_all_spheres(void);
void hit_list_check_attacks(Obj *o);
void hit_list_apply_hits(Obj *o);
void hit_load_part_cylinder_world(Obj *obj, HitCyl *dst, HitEntry *e);
void vec3f_to_vec3s(float *s, short *d);
void vec3s_to_vec3f(short *s, float *d);
int hit_any_part_pair_overlap(Obj *a, Obj *b);
HitEntry *hit_find_part_entry(Obj *obj, signed char set, unsigned char part, int index);
void hit_get_attack_sphere_entry(Obj *obj, unsigned short index, void *out);
void hit_get_capsule_entry(Obj *obj, unsigned short index, void *out);
void hit_get_corner_box_entry(Obj *obj, unsigned short index, void *out);
Entry8 *hit_get_sphere_entry(Obj *obj, unsigned short index, void *out);
Entry10 *hit_get_cylinder_entry(Obj *obj, unsigned short index, void *out);
Entry12 *hit_get_box_entry(Obj *obj, unsigned short index, void *out);
void hit_offset_point_by_owner(Obj *obj, void *vec, signed char part);
void hit_scale_sphere_by_owner(Obj *obj, void *vol, signed char part);
extern float math_interval_overlap(float a, float b, float c, float d);
extern GameStateView g_game_state;
extern StageHitCount k_stage_volume_counts[];
extern Box *k_stage_box_volumes[];
extern Cyl *k_stage_cylinder_volumes[];
extern Sphere *k_stage_sphere_volumes[];
extern short k_debug_point_marker_sprite;
extern char g_res_cockpit[];
extern char k_debug_box_model[], k_debug_cylinder_model[], k_debug_sphere_model[], k_debug_shape_tex_ids[];
extern void ui_sprite_queue_add(Sprite *, void *, int, int, int, int);
extern void nl_model_bind_textures(void *, void *);
extern void nlUnitMatrix(void);
extern void nlTranslateV(void *);
extern void nlScaleV(void *);
extern void nlScale(float, float, float);
extern void nlSetLightColor(float, float, float);
extern void nlObjPutUseViewMatrix(void *);
void hit_debug_draw_cylinder(Vec3View *c, float h, float r, float cr, float cg, float cb);
void hit_debug_draw_sphere(Vec3View *c, float r, float cr, float cg, float cb);
void hit_debug_draw_box(Vec3View *c, Vec3View *half, float cr, float cg, float cb);
void hit_debug_draw_object_list(Obj *o);
void hit_list_load_body_volumes(Obj *o);
extern StageRef *k_stage_cylinder_refs[], *k_stage_box_refs[], *k_stage_sphere_refs[];

void thunk_hit_load_object_table(void)
{
    hit_load_object_table();
}

void hit_world_step(void)
{
    hit_world_reset();
    hit_stage_shapes_step();
    hit_objects_push_step();
    hit_players_overlap_step();
    hit_world_calc_displacement();
}

void hit_attack_step(void)
{
    hit_build_all_spheres();
    hit_list_check_attacks(&g_players[0]);
    hit_list_check_attacks(g_obj_class_head[1]);
    hit_list_check_attacks(g_obj_class_head[2]);
    hit_list_apply_hits(&g_players[0]);
    hit_list_apply_hits(g_obj_class_head[1]);
    hit_list_apply_hits(g_obj_class_head[2]);
}

void vec3f_to_vec3s(float *s, short *d)
{
    d[0] = (short)s[0];
    d[1] = (short)s[1];
    d[2] = (short)s[2];
}

void vec3s_to_vec3f(short *s, float *d)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

void hit_store_obj_translation(Obj *o)
{
    nlPushMatrix(o->mtx);
    nlSetTranslate(&o->pos);
    nlStoreMatrix(o->mtx);
    nlPopMatrix(1);
}

void hit_transform_point_s16(Obj *o, short *v, signed char idx)
{
    Vec3View b;
    Vec3View a;

    vec3s_to_vec3f(v, (float *)&a);
    if (o->cls == 0 && idx != -1) {
        math_mat_get_translate(&o->mats[o->form][idx], &b);
        math_mat_transform_vector(&a, &o->mats[o->form][idx]);
    } else {
        math_mat_get_translate(o->mtx, &b);
        math_mat_transform_vector(&a, o->mtx);
    }
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
    vec3f_to_vec3s((float *)&a, v);
}

void hit_rotate_vector_s16(Obj *o, short *v, signed char idx)
{
    Vec3View a;

    vec3s_to_vec3f(v, (float *)&a);
    if (o->cls == 0 && idx != -1) {
        math_mat_transform_vector(&a, &o->mats[o->form][idx]);
    } else {
        math_mat_transform_vector(&a, o->mtx);
    }
    vec3f_to_vec3s((float *)&a, v);
}

Vec3View vec3s_midpoint_to_vec3f(short *a, short *b)
{
    Vec3View mid;

    mid.x = (a[0] + b[0]) / 2;
    mid.y = (a[1] + b[1]) / 2;
    mid.z = (a[2] + b[2]) / 2;
    return mid;
}

void vec3f_midpoint(Vec3View *a, Vec3View *b, Vec3View *out)
{
    out->x = (a->x + b->x) / 2.0f;
    out->y = (a->y + b->y) / 2.0f;
    out->z = (a->z + b->z) / 2.0f;
}

void hit_list_build_spheres(Obj *o)
{
    HitSph tmp;
    HitEntry *e;
    int i;

    for (; o != 0; o = o->next) {
        hit_find_part_entry(o, 1, o->f102, 0);
        for (i = 0; i < k_hit_part_counts_by_class[o->cls][0]; i++) {
            e = hit_find_part_entry(o, 0, o->f101, i);
            hit_get_attack_sphere_entry(o, e->idx, &tmp);
            hit_offset_point_by_owner(o, &tmp, ((HitRef *)e)->part);
            hit_scale_sphere_by_owner(o, &tmp, ((HitRef *)e)->part);
            o->sph[i] = tmp;
        }
        for (i = 1; i < k_hit_part_counts_by_class[o->cls][1]; i++) {
            e = hit_find_part_entry(o, 1, o->f102, i);
            hit_get_attack_sphere_entry(o, e->idx, &tmp);
            hit_offset_point_by_owner(o, &tmp, ((HitRef *)e)->part);
            hit_scale_sphere_by_owner(o, &tmp, ((HitRef *)e)->part);
            o->body[i] = tmp;
        }
    }
}

void hit_build_all_spheres(void)
{
    hit_list_build_spheres(g_players);
    hit_list_build_spheres(g_obj_class_head[1]);
    hit_list_build_spheres(g_obj_class_head[2]);
}

int hit_is_new_target(Obj *a, Obj *b)
{
    int i;

    for (i = 0; i < a->nhits; i++) {
        if (a->hits[i] == b) {
            return 0;
        }
    }
    return 1;
}

void hit_check_attacker_vs_list(Obj *a, Obj *b)
{
    for (; b != 0; b = b->next) {
        if (a != b && !b->hit_by && !b->f106 &&
            (a->id == 2 || b->id == 2 || a->id == 3 || b->id == 3 || a->id != b->id) &&
            hit_is_new_target(a, b) && hit_any_part_pair_overlap(a, b)) {
            if (a->nhits < 10) {
                b->hit_by = a;
                a->hits[a->nhits++] = b;
            }
        }
    }
}

void hit_list_check_attacks(Obj *o)
{
    for (; o != 0; o = o->next) {
        if (o->f101 && !o->f105) {
            hit_check_attacker_vs_list(o, &g_players[0]);
            hit_check_attacker_vs_list(o, g_obj_class_head[1]);
            hit_check_attacker_vs_list(o, g_obj_class_head[2]);
        }
    }
}

void hit_apply_pair(Obj *a, Obj *b)
{
    switch (b->cls) {
    case 0:
        switch (a->cls) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            hit_apply_to_player(a, b);
            break;
        }
        break;
    case 1:
        switch (a->cls) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            hit_apply_hitstop_only(a, b);
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
        switch (a->cls) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            hit_apply_hitstop_only(a, b);
            hit_apply_to_object(a, b);
            break;
        }
        break;
    }
}

void hit_list_apply_hits(Obj *o)
{
    for (; o != 0; o = o->next) {
        if (o->hit_by) {
            hit_apply_pair(o->hit_by, o);
        }
    }
}

int hit_is_within_range_of_owner(float r, Obj *o)
{
    HitCyl a;
    HitCyl b;
    HitEntry *e;
    HitEntry *f;
    Obj *p = o;
    Obj *q = o->owner;
    float d;

    e = hit_find_part_entry(p, 1, p->f102, 0);
    f = hit_find_part_entry(q, 1, q->f102, 0);
    hit_load_part_cylinder_world(p, &a, e);
    hit_load_part_cylinder_world(q, &b, f);
    d = r + b.r - DIST(a, b);
    if (d > 0.0f) {
        return 1;
    }
    return 0;
}

float pl_opponent_dist_to_body_sphere(float r, Obj *o)
{
    HitCyl a;
    HitCyl b;
    HitEntry *e;
    HitEntry *f;
    Obj *p = o;
    Obj *q = o->owner;
    float d;

    e = hit_find_part_entry(p, 1, p->f102, 0);
    f = hit_find_part_entry(q, 1, q->f102, 0);
    hit_load_part_cylinder_world(p, &a, e);
    hit_load_part_cylinder_world(q, &b, f);
    d = ABS(r + b.r - DIST(a, b));
    return d;
}

void hit_list_save_positions(Obj *o)
{
    for (; o != 0; o = o->next) {
        o->hit_by = 0;
        o->f10a = 0;
        o->ground = -500.0f;
        o->delta.x = o->pos.x;
        o->delta.y = o->pos.y;
        o->delta.z = o->pos.z;
        o->f2a8 = 0;
        o->f2a9[0] = o->f2a9[1] = o->f2a9[2] = o->f2a9[3] = o->f2a9[4] = 0;
        o->f280[0] = o->f280[1] = o->f280[2] = o->f280[3] = o->f280[4] = 0;
        o->f294[0] = o->f294[1] = o->f294[2] = o->f294[3] = o->f294[4] = 0;
        o->f2d8 = 0;
        o->f2ae[0] = o->f2ae[1] = o->f2ae[2] = o->f2ae[3] = o->f2ae[4] = 0;
        o->f2b8[0] = o->f2b8[1] = o->f2b8[2] = o->f2b8[3] = o->f2b8[4] = 0;
        o->f2c0[0] = o->f2c0[1] = o->f2c0[2] = o->f2c0[3] = o->f2c0[4] = 0;
    }
}

void hit_list_calc_displacement(Obj *o)
{
    for (; o != 0; o = o->next) {
        o->delta.x = o->pos.x - o->delta.x;
        o->delta.y = o->pos.y - o->delta.y;
        o->delta.z = o->pos.z - o->delta.z;
    }
}

void conv_s16x6_to_f32(float *d, short *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    d[4] = s[4];
    d[5] = s[5];
}

void conv_s16x24_to_f32(BoxF *out, BoxS *in)
{
    out->f00 = in->f00;
    out->f04 = in->f02;
    out->f08 = in->f04;
    out->f0c = in->f06;
    out->f10 = in->f08;
    out->f14 = in->f0a;
    out->f18 = in->f0c;
    out->f1c = in->f0e;
    out->f20 = in->f10;
    out->f24 = in->f12;
    out->f28 = in->f14;
    out->f2c = in->f16;
    out->f30 = in->f18;
    out->f34 = in->f1a;
    out->f38 = in->f1c;
    out->f3c = in->f1e;
    out->f40 = in->f20;
    out->f44 = in->f22;
    out->f48 = in->f24;
    out->f4c = in->f26;
    out->f50 = in->f28;
    out->f54 = in->f2a;
    out->f58 = in->f2c;
    out->f5c = in->f2e;
}

void conv_s16x5_to_f32(float *d, short *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[4] = s[4];
    d[3] = s[3];
}

void conv_s16x4_to_f32(float *d, short *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

void conv_s16x4_to_f32_b(float *d, short *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

void conv_s16x7_to_f32(float *d, short *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    d[4] = s[4];
    d[5] = s[5];
    d[6] = s[6];
}

void hit_load_box_world_dup(Obj *obj, HitBox *dst, HitBox *src)
{
    math_mat_transform_point(&src->pos, obj->mtx);
    dst->pos = src->pos;
    dst->sx = src->sx * obj->scale.x;
    dst->sy = src->sy * obj->scale.y;
    dst->sz = src->sz * obj->scale.z;
}

void hit_load_cylinder_world_dup(Obj *obj, HitCyl *dst, HitCyl *src)
{
    math_mat_transform_point(&src->pos, obj->mtx);
    dst->pos = src->pos;
    dst->r = src->r * obj->scale.x;
    dst->h = src->h * obj->scale.y;
}

void hit_load_sphere_world_dup(Obj *obj, HitSph *dst, HitSph *src)
{
    math_mat_transform_point(&src->pos, obj->mtx);
    dst->pos = src->pos;
    dst->r = src->r * obj->scale.x;
}

void hit_load_box_world(Obj *obj, HitBox *dst, HitBox *src)
{
    math_mat_transform_point(&src->pos, obj->mtx);
    dst->pos = src->pos;
    dst->sx = src->sx * obj->scale.x;
    dst->sy = src->sy * obj->scale.y;
    dst->sz = src->sz * obj->scale.z;
}

void hit_load_cylinder_world(Obj *obj, HitCyl *dst, HitCyl *src)
{
    math_mat_transform_point(&src->pos, obj->mtx);
    dst->pos = src->pos;
    dst->r = src->r * obj->scale.x;
    dst->h = src->h * obj->scale.y;
}

void hit_load_sphere_world(Obj *obj, HitSph *dst, HitSph *src)
{
    math_mat_transform_point(&src->pos, obj->mtx);
    dst->pos = src->pos;
    dst->r = src->r * obj->scale.x;
}

void hit_load_part_box_world(Obj *obj, HitBox *dst, HitEntry *e)
{
    HitBox tmp;

    hit_get_box_entry(obj, e->idx, &tmp);
    hit_load_box_world(obj, dst, &tmp);
}

void hit_load_part_cylinder_world(Obj *obj, HitCyl *dst, HitEntry *e)
{
    HitCyl tmp;

    hit_get_cylinder_entry(obj, e->idx, &tmp);
    hit_load_cylinder_world(obj, dst, &tmp);
}

void hit_load_part_sphere_world(Obj *obj, HitSph *dst, HitEntry *e)
{
    HitSph tmp;

    hit_get_sphere_entry(obj, e->idx, &tmp);
    hit_load_sphere_world(obj, dst, &tmp);
}

void math_dir_xz_normalized(float ax, float az, float bx, float bz, Vec3View *d)
{
    d->x = bx - ax;
    d->y = 0.0f;
    d->z = bz - az;
    if (d->x == 0.0f && d->z == 0.0f) {
        d->x = d->z = 9.9999994e-5f;
    }
    math_vec3_normalize_fast(d);
}

void math_dir_xyz_normalized(Vec3View *d, Vec3View a, Vec3View b)
{
    d->x = b.x - a.x;
    d->y = b.y - a.y;
    d->z = b.z - a.z;
    if (d->x == 0.0f && d->z == 0.0f && d->y == 0.0f) {
        d->x = d->z = d->y = 9.9999994e-5f;
    }
    math_vec3_normalize_fast(d);
}

float math_interval_overlap(float a, float b, float c, float d)
{
    float r;
    if (a > c && d > b) {
        float t1 = a - c;
        float t2 = d - b;
        r = MIN(t1, t2) + c - d;
    } else if (a < c && b > d) {
        float t1 = c - a;
        float t2 = b - d;
        r = MIN(t1, t2) + a - b;
    } else {
        float mx = (a >= c) ? a : c;
        float mn = (d >= b) ? b : d;
        r = a - b + c - d - mx + mn;
    }
    return r;
}

int hit_push_apart_box_box(Obj *a, Obj *b, HitBox *p, HitBox *q)
{
    Vec3View d;

    d.x = p->sx + q->sx - ABSDIFF(p->pos.x, q->pos.x);
    d.y = p->sy + q->sy - ABSDIFF(p->pos.y, q->pos.y);
    d.z = p->sz + q->sz - ABSDIFF(p->pos.z, q->pos.z);
    if (d.x >= 0.0f && d.z >= 0.0f && d.y >= 0.0f) {
        if (a->f2d9 == 2 || b->f2d9 == 2 || (a->f2d9 == 1 && b->f2d9 == 1)) {
            return 1;
        }
        if (d.x <= d.y && d.x <= d.z) {
            PUSH_X
        } else if (d.z < d.x && d.z < d.y) {
            PUSH_Z
        } else if (d.y <= d.x && d.y <= d.z) {
            if (p->pos.y > q->pos.y) {
                if (b->f2da) {
                    if (d.z > d.x) {
                        if (d.x > 5.0f) {
                            d.x = 5.0f;
                        }
                        PUSH_X
                    } else {
                        if (d.z > 5.0f) {
                            d.z = 5.0f;
                        }
                        PUSH_Z
                    }
                } else if (a->f2d9) {
                    b->pos.y -= d.y;
                } else {
                    a->pos.y += d.y;
                }
            } else {
                if (a->f2da) {
                    if (d.z > d.x) {
                        if (d.x > 5.0f) {
                            d.x = 5.0f;
                        }
                        PUSH_X
                    } else {
                        if (d.z > 5.0f) {
                            d.z = 5.0f;
                        }
                        PUSH_Z
                    }
                } else if (b->f2d9) {
                    a->pos.y -= d.y;
                } else {
                    b->pos.y += d.y;
                }
            }
        }
        return 1;
    }
    return 0;
}

int hit_push_apart_cylinder_cylinder(Obj *a, Obj *b, HitCyl *ca, HitCyl *cb)
{
    Vec3View dir;
    float pen, pen_y;
    float dx, dz;
    float ah, ay, bh, by;

    pen = ca->r + cb->r -
          math_signed_sqrt((dx = ca->pos.x - cb->pos.x) * dx + (dz = ca->pos.z - cb->pos.z) * dz);
    pen_y = math_interval_overlap(ah + ay, (ay = ca->pos.y) - (ah = ca->h), bh + by,
                                  (by = cb->pos.y) - (bh = cb->h));
    if (pen >= 0.0f && pen_y >= 0.0f) {
        if (a->f2d9 == 2 || b->f2d9 == 2 || (a->f2d9 && b->f2d9)) {
            return 1;
        }
        if (pen_y > pen) {
            math_dir_xz_normalized(cb->pos.x, cb->pos.z, ca->pos.x, ca->pos.z, &dir);
            PUSH_DIR(pen)
        } else if (ca->pos.y > cb->pos.y) {
            if (b->f2da) {
                math_dir_xz_normalized(cb->pos.x, cb->pos.z, ca->pos.x, ca->pos.z, &dir);
                if (pen > 5.0f) {
                    pen = 5.0f;
                }
                PUSH_DIR(pen)
            } else if (a->f2d9) {
                b->pos.y -= pen_y;
            } else {
                a->pos.y += pen_y;
            }
        } else {
            if (a->f2da) {
                math_dir_xz_normalized(cb->pos.x, cb->pos.z, ca->pos.x, ca->pos.z, &dir);
                if (pen > 5.0f) {
                    pen = 5.0f;
                }
                PUSH_DIR(pen)
            } else if (b->f2d9) {
                a->pos.y -= pen_y;
            } else {
                b->pos.y += pen_y;
            }
        }
        return 1;
    }
    return 0;
}

int hit_push_apart_box_cylinder(Obj *a, Obj *b, HitBox *p, HitCyl *q)
{
    Vec3View d;
    Vec3View dir;
    float ah, ay, bh, by;

    d.x = p->sx + q->r - ABSDIFF(p->pos.x, q->pos.x);
    d.z = p->sz + q->r - ABSDIFF(p->pos.z, q->pos.z);
    d.y = math_interval_overlap(ah + ay, (ay = p->pos.y) - (ah = p->sy), bh + by,
                                (by = q->pos.y) - (bh = q->h));
    if (d.x >= 0.0f && d.z >= 0.0f && d.y >= 0.0f) {
        if (a->f2d9 == 2 || b->f2d9 == 2 || (a->f2d9 && b->f2d9)) {
            return 1;
        }
        math_dir_xz_normalized(p->pos.x, p->pos.z, q->pos.x, q->pos.z, &dir);
        if (d.x <= d.y && d.x <= d.z) {
            PUSH_X
        } else if (d.z < d.x && d.z < d.y) {
            PUSH_Z
        } else if (d.y <= d.x && d.y <= d.z) {
            if (p->pos.y > q->pos.y) {
                if (b->f2da) {
                    if (d.z > d.x) {
                        if (d.x > 5.0f) {
                            d.x = 5.0f;
                        }
                        PUSH_BOX_DIR_X
                    } else {
                        if (d.z > 5.0f) {
                            d.z = 5.0f;
                        }
                        PUSH_BOX_DIR_Z
                    }
                } else if (a->f2d9) {
                    b->pos.y -= d.y;
                } else {
                    a->pos.y += d.y;
                }
            } else {
                if (a->f2da) {
                    if (d.z > d.x) {
                        if (d.x > 5.0f) {
                            d.x = 5.0f;
                        }
                        PUSH_BOX_DIR_X
                    } else {
                        if (d.z > 5.0f) {
                            d.z = 5.0f;
                        }
                        PUSH_BOX_DIR_Z
                    }
                } else if (b->f2d9) {
                    a->pos.y -= d.y;
                } else {
                    b->pos.y += d.y;
                }
            }
        }
        return 1;
    }
    return 0;
}

int hit_push_apart_spheres(Obj *a, Obj *b, HitSph *sa, HitSph *sb)
{
    Vec3View dir;
    float pen;
    float dx, dy, dz;

    pen = sa->r + sb->r -
          math_signed_sqrt((dx = sa->pos.x - sb->pos.x) * dx + (dy = sa->pos.y - sb->pos.y) * dy +
                           (dz = sa->pos.z - sb->pos.z) * dz);
    if (pen >= 0.0f) {
        if (a->f2d9 == 2 || b->f2d9 == 2 || (a->f2d9 && b->f2d9)) {
            return 1;
        }
        math_dir_xyz_normalized(&dir, sb->pos, sa->pos);
        PUSH_DIR(pen)
        return 1;
    }
    return 0;
}

int hit_push_apart_box_sphere(Obj *a, Obj *b, HitBox *p, HitSph *q)
{
    Vec3View d;
    Vec3View dir;

    d.x = p->sx + q->r - ABSDIFF(p->pos.x, q->pos.x);
    d.z = p->sz + q->r - ABSDIFF(p->pos.z, q->pos.z);
    d.y = p->sy + q->r - ABSDIFF(p->pos.y, q->pos.y);
    if (d.x >= 0.0f && d.z >= 0.0f && d.y >= 0.0f) {
        if (a->f2d9 == 2 || b->f2d9 == 2 || (a->f2d9 && b->f2d9)) {
            return 1;
        }
        math_dir_xz_normalized(p->pos.x, p->pos.z, q->pos.x, q->pos.z, &dir);
        if (d.x <= d.y && d.x <= d.z) {
            PUSH_BOX_DIR_X
        } else if (d.z < d.x && d.z < d.y) {
            PUSH_BOX_DIR_Z
        } else if (d.y <= d.x && d.y <= d.z) {
            if (p->pos.y > q->pos.y) {
                if (a->f2d9) {
                    b->pos.y -= d.y;
                } else if (b->f2d9) {
                    a->pos.x += -(dir.x * MIN(d.x, d.z));
                    a->pos.z += -(dir.z * MIN(d.x, d.z));
                } else {
                    a->pos.x += -(dir.x * MIN(d.x, d.z)) / 2.0f;
                    a->pos.z += -(dir.z * MIN(d.x, d.z)) / 2.0f;
                    b->pos.x += dir.x * MIN(d.x, d.z) / 2.0f;
                    b->pos.z += dir.z * MIN(d.x, d.z) / 2.0f;
                }
            } else {
                if (b->f2d9) {
                    a->pos.y -= d.y;
                } else if (a->f2da) {
                    if (d.z > d.x) {
                        if (d.x > 5.0f) {
                            d.x = 5.0f;
                        }
                        PUSH_BOX_DIR_X
                    } else {
                        if (d.z > 5.0f) {
                            d.z = 5.0f;
                        }
                        PUSH_BOX_DIR_Z
                    }
                } else {
                    b->pos.y += d.y;
                }
            }
        }
        return 1;
    }
    return 0;
}

int hit_push_apart_boxes(Obj *a, Obj *b, HitBox2228 *ba, HitBox2228 *bb)
{
    Vec3View dir;
    Sphere s;
    float pen, pen_y, cap;
    float dx, dz;
    float bh, ar, ay, by;
    float ux, uz, uy;
    float wx, wy, wz;

    pen = ba->r + bb->r -
          math_signed_sqrt((dx = ba->c.x - bb->c.x) * dx + (dz = ba->c.z - bb->c.z) * dz);
    pen_y = math_interval_overlap(ar + ay, (ay = ba->c.y) - (ar = ba->r), by + bh,
                                  (by = bb->c.y) - (bh = bb->h));
    if (pen >= 0.0f && pen_y >= 0.0f) {
        if (a->f2d9 == 2 || b->f2d9 == 2 || (a->f2d9 && b->f2d9)) {
            return 1;
        }
        math_dir_xyz_normalized(&dir, bb->c, ba->c);
        if (pen_y > pen) {
            if (a->f2d9) {
                b->pos.x += -(dir.x * pen);
                b->pos.z += -(dir.z * pen);
            } else if (b->f2d9) {
                a->pos.x += dir.x * pen;
                a->pos.z += dir.z * pen;
            } else {
                a->pos.x += dir.x * pen / 2.0f;
                a->pos.z += dir.z * pen / 2.0f;
                b->pos.x += -(dir.x * pen) / 2.0f;
                b->pos.z += -(dir.z * pen) / 2.0f;
            }
        } else if (ba->c.y > bb->c.y) {
            s.c.x = bb->c.x;
            s.c.y = bb->c.y + bb->h - bb->r;
            s.c.z = bb->c.z;
            s.r = bb->r;
            cap = s.r + bb->r -
                  math_signed_sqrt((ux = s.c.x - bb->c.x) * ux + (uy = s.c.y - bb->c.y) * uy +
                                   (uz = s.c.z - bb->c.z) * uz);
            if (a->f2d9) {
                b->pos.y -= pen_y;
            } else if (b->f2da) {
                if (a->f2d9) {
                    b->pos.x += -(dir.x * cap);
                    b->pos.z += -(dir.z * cap);
                } else if (b->f2d9) {
                    a->pos.x += dir.x * cap;
                    a->pos.z += dir.z * cap;
                } else {
                    a->pos.x += dir.x * cap / 2.0f;
                    a->pos.z += dir.z * cap / 2.0f;
                    b->pos.x += -(dir.x * cap) / 2.0f;
                    b->pos.z += -(dir.z * cap) / 2.0f;
                }
            } else {
                a->pos.y += pen_y;
            }
        } else {
            s.c.x = bb->c.x;
            s.c.y = bb->c.y - bb->h + bb->r;
            s.c.z = bb->c.z;
            s.r = bb->r;
            cap = s.r + bb->r -
                  math_signed_sqrt((wx = s.c.x - bb->c.x) * wx + (wy = s.c.y - bb->c.y) * wy +
                                   (wz = s.c.z - bb->c.z) * wz);
            if (b->f2d9) {
                a->pos.y -= pen_y;
            } else if (a->f2d9) {
                b->pos.x += -(dir.x * cap);
                b->pos.z += -(dir.z * cap);
            } else {
                a->pos.x += dir.x * cap / 2.0f;
                a->pos.z += dir.z * cap / 2.0f;
                b->pos.x += -(dir.x * cap) / 2.0f;
                b->pos.z += -(dir.z * cap) / 2.0f;
            }
        }
        return 1;
    }
    return 0;
}

int hit_boxes_overlap(Obj *a, Obj *b, HitBox2228 *ba, HitBox2228 *bb)
{
    Vec3View v;

    v.x = ba->r + bb->r - (ba->c.x - bb->c.x < 0.0f ? bb->c.x - ba->c.x : ba->c.x - bb->c.x);
    v.y = ba->h + bb->h - (ba->c.y - bb->c.y < 0.0f ? bb->c.y - ba->c.y : ba->c.y - bb->c.y);
    v.z = ba->d + bb->d - (ba->c.z - bb->c.z < 0.0f ? bb->c.z - ba->c.z : ba->c.z - bb->c.z);
    return !(v.x < 0.0f) && !(v.z < 0.0f) && !(v.y < 0.0f);
}

int hit_cylinders_overlap(int unused1, int unused2, CylinderVolume *a, CylinderVolume *b)
{
    float depth, height;

    depth = a->radius + b->radius -
            math_signed_sqrt((a->centre.x - b->centre.x) * (a->centre.x - b->centre.x) +
                             (a->centre.z - b->centre.z) * (a->centre.z - b->centre.z));
    height = math_interval_overlap(a->centre.y + a->height, a->centre.y - a->height,
                                   b->centre.y + b->height, b->centre.y - b->height);
    if (!(depth < 0.0f || height < 0.0f)) {
        return 1;
    }
    return 0;
}

int hit_box_cylinder_overlap(int unused1, int unused2, BoxVolume2634 *a, CylinderVolume *b)
{
    Vec3View overlap;

    overlap.x = a->half.x + b->radius - ABS(a->centre.x - b->centre.x);
    overlap.z = a->half.z + b->radius - ABS(a->centre.z - b->centre.z);
    overlap.y = math_interval_overlap(a->centre.y + a->half.y, a->centre.y - a->half.y,
                                      b->centre.y + b->height, b->centre.y - b->height);
    if (!(overlap.x < 0.0f) && !(overlap.z < 0.0f) && !(overlap.y < 0.0f)) {
        return 1;
    }
    return 0;
}

int hit_spheres_overlap(int unused1, int unused2, SphereVolume *a, SphereVolume *b)
{
    float depth;

    depth = a->radius + b->radius -
            math_signed_sqrt((a->centre.x - b->centre.x) * (a->centre.x - b->centre.x) +
                             (a->centre.y - b->centre.y) * (a->centre.y - b->centre.y) +
                             (a->centre.z - b->centre.z) * (a->centre.z - b->centre.z));
    if (!(0.0f > depth)) {
        return 1;
    }
    return 0;
}

int hit_box_sphere_overlap(int unused1, int unused2, BoxVolume2634 *a, SphereVolume *b)
{
    Vec3View overlap;

    overlap.x = a->half.x + b->radius - ABS(a->centre.x - b->centre.x);
    overlap.z = a->half.z + b->radius - ABS(a->centre.z - b->centre.z);
    overlap.y = a->half.y + b->radius - ABS(a->centre.y - b->centre.y);
    if (!(overlap.x < 0.0f) && !(overlap.z < 0.0f) && !(overlap.y < 0.0f)) {
        return 1;
    }
    return 0;
}

int hit_sphere_cylinder_overlap(int unused1, int unused2, SphereVolume *a, CylinderVolume *b)
{
    float depth, height;

    depth = a->radius + b->radius -
            math_signed_sqrt((a->centre.x - b->centre.x) * (a->centre.x - b->centre.x) +
                             (a->centre.z - b->centre.z) * (a->centre.z - b->centre.z));
    height = math_interval_overlap(a->centre.y + a->radius, a->centre.y - a->radius,
                                   b->centre.y + b->height, b->centre.y - b->height);
    if (!(depth < 0.0f || height < 0.0f)) {
        return 1;
    }
    return 0;
}

HitEntry *hit_find_part_entry(Obj *obj, signed char set, unsigned char part, int index)
{
    int table = 0;

    switch (obj->cls) {
    case 0:
        table = (obj->id >= 2 ? obj->id - 2 : obj->id) * 2;
        break;
    case 1:
        table = (obj->id >= 2 ? obj->id - 2 : obj->id) * 2 + 1;
        break;
    case 2:
    case 3:
    case 4:
        table = 4;
        break;
    }
    return (HitEntry *)(g_hit_table_desc[table][set] + part * k_hit_part_counts_by_class[obj->cls][set] + index);
}

void hit_get_attack_sphere_entry(Obj *obj, unsigned short index, void *out)
{
    Entry8 entry;
    int table = 0;

    switch (obj->cls) {
    case 0:
        table = (obj->id >= 2 ? obj->id - 2 : obj->id) * 2;
        break;
    case 1:
        table = (obj->id >= 2 ? obj->id - 2 : obj->id) * 2 + 1;
        break;
    case 2:
    case 3:
    case 4:
        table = 4;
        break;
    }
    entry = ((Entry8 *)g_hit_table_desc[table][2])[index];
    conv_s16x4_to_f32_b((float *)out, entry.v);
}

void hit_get_capsule_entry(Obj *obj, unsigned short index, void *out)
{
    Entry14 entry;
    int table = 0;

    switch (obj->cls) {
    case 0:
        table = (obj->id >= 2 ? obj->id - 2 : obj->id) * 2;
        break;
    case 1:
        table = (obj->id >= 2 ? obj->id - 2 : obj->id) * 2 + 1;
        break;
    case 2:
    case 3:
    case 4:
        table = 4;
        break;
    }
    entry = ((Entry14 *)g_hit_table_desc[table][3])[index];
    conv_s16x7_to_f32((float *)out, entry.v);
}

void hit_get_corner_box_entry(Obj *obj, unsigned short index, void *out)
{
    Entry48 entry;
    int table = 0;

    switch (obj->cls) {
    case 0:
        table = (obj->id >= 2 ? obj->id - 2 : obj->id) * 2;
        break;
    case 1:
        table = (obj->id >= 2 ? obj->id - 2 : obj->id) * 2 + 1;
        break;
    case 2:
    case 3:
    case 4:
        table = 4;
        break;
    }
    entry = ((Entry48 *)g_hit_table_desc[table][4])[index];
    conv_s16x24_to_f32((BoxF *)out, (BoxS *)&entry);
}

Entry8 *hit_get_sphere_entry(Obj *obj, unsigned short index, void *out)
{
    Entry8 entry;
    Entry8 *ptr;
    int table = 0;

    switch (obj->cls) {
    case 0:
        table = (obj->id >= 2 ? obj->id - 2 : obj->id) * 2;
        break;
    case 1:
        table = (obj->id >= 2 ? obj->id - 2 : obj->id) * 2 + 1;
        break;
    case 2:
    case 3:
    case 4:
        table = 4;
        break;
    }
    ptr = &((Entry8 *)g_hit_table_desc[table][3])[index];
    entry = *ptr;
    conv_s16x4_to_f32((float *)out, entry.v);
    return ptr;
}

Entry10 *hit_get_cylinder_entry(Obj *obj, unsigned short index, void *out)
{
    Entry10 entry;
    Entry10 *ptr;
    int table = 0;

    switch (obj->cls) {
    case 0:
        table = (obj->id >= 2 ? obj->id - 2 : obj->id) * 2;
        break;
    case 1:
        table = (obj->id >= 2 ? obj->id - 2 : obj->id) * 2 + 1;
        break;
    case 2:
    case 3:
    case 4:
        table = 4;
        break;
    }
    ptr = &((Entry10 *)g_hit_table_desc[table][4])[index];
    entry = *ptr;
    conv_s16x5_to_f32((float *)out, entry.v);
    return ptr;
}

Entry12 *hit_get_box_entry(Obj *obj, unsigned short index, void *out)
{
    Entry12 entry;
    Entry12 *ptr;
    int table = 0;

    switch (obj->cls) {
    case 0:
        table = (obj->id >= 2 ? obj->id - 2 : obj->id) * 2;
        break;
    case 1:
        table = (obj->id >= 2 ? obj->id - 2 : obj->id) * 2 + 1;
        break;
    case 2:
    case 3:
    case 4:
        table = 4;
        break;
    }
    ptr = &((Entry12 *)g_hit_table_desc[table][5])[index];
    entry = *ptr;
    conv_s16x6_to_f32((float *)out, entry.v);
    return ptr;
}

void hit_offset_point_by_owner(Obj *obj, void *vec, signed char part)
{
    Vec3View offset;

    if (obj->cls == 0 && part != -1) {
        math_mat_get_translate(&obj->mats[obj->form][part], &offset);
        math_mat_transform_vector(vec, &obj->mats[obj->form][part]);
    } else {
        math_mat_get_translate(obj->mtx, &offset);
        math_mat_transform_vector(vec, obj->mtx);
    }
    ((Vec3View *)vec)->x += offset.x;
    ((Vec3View *)vec)->y += offset.y;
    ((Vec3View *)vec)->z += offset.z;
}

float hit_get_part_scale(Obj *obj, signed char part)
{
    float scale;

    if (obj->cls == 0) {
        scale = math_signed_sqrt(obj->mats[obj->form][part].m[0] * obj->mats[obj->form][part].m[0] +
                                 obj->mats[obj->form][part].m[1] * obj->mats[obj->form][part].m[1] +
                                 obj->mats[obj->form][part].m[2] * obj->mats[obj->form][part].m[2]);
    } else {
        scale = 1.0f;
    }
    return scale;
}

void hit_scale_sphere_by_owner(Obj *obj, void *vol, signed char part)
{
    if (obj->cls == 0) {
        if (part != -1) {
            ((SphereVolume *)vol)->radius *= hit_get_part_scale(obj, part);
        }
    } else {
        ((SphereVolume *)vol)->radius *= obj->scale.x;
    }
}

int hit_calc_sphere_contact_point(Obj *a, Obj *b, HitRef *ha, HitRef *hb, Vec3View *out)
{
    SphereVolume sa;
    SphereVolume sb;
    Vec3View n;
    float dx, dy, dz;
    float depth;

    hit_get_attack_sphere_entry(a, ha->index, &sa);
    hit_get_attack_sphere_entry(b, hb->index, &sb);
    hit_offset_point_by_owner(a, &sa.centre, ha->part);
    hit_offset_point_by_owner(b, &sb.centre, hb->part);
    hit_scale_sphere_by_owner(a, &sa, ha->part);
    hit_scale_sphere_by_owner(b, &sb, hb->part);
    if (sa.radius != 0.0f && sb.radius != 0.0f) {
        depth = sa.radius + sb.radius -
                math_signed_sqrt((dx = sa.centre.x - sb.centre.x) * dx +
                                 (dy = sa.centre.y - sb.centre.y) * dy +
                                 (dz = sa.centre.z - sb.centre.z) * dz);
        if (depth > 0.0f) {
            n.x = sb.centre.x - sa.centre.x;
            n.y = sb.centre.y - sa.centre.y;
            n.z = sb.centre.z - sa.centre.z;
            if (n.x == 0.0f && n.z == 0.0f) {
                n.x = n.z = 0.0001f;
            }
            math_vec3_normalize_fast(&n);
            out->x = sa.centre.x + (sa.radius - depth / 2.0f) * n.x;
            out->y = sa.centre.y + (sa.radius - depth / 2.0f) * n.y;
            out->z = sa.centre.z + (sa.radius - depth / 2.0f) * n.z;
            return 1;
        }
    }
    return 0;
}

int hit_test_sphere_corner_box_unused(Obj *a, Obj *b, HitRef *ha, HitRef *hb)
{
    SphereVolume sphere;
    BoxVolume box;

    hit_get_attack_sphere_entry(a, ha->index, &sphere);
    hit_get_corner_box_entry(b, hb->index, &box);
    hit_offset_point_by_owner(a, &sphere.centre, ha->part);
    hit_offset_point_by_owner(b, &box.p0, hb->part);
    hit_offset_point_by_owner(b, &box.p1, hb->part);
    hit_offset_point_by_owner(b, &box.p2, hb->part);
    hit_offset_point_by_owner(b, &box.p3, hb->part);
    hit_offset_point_by_owner(b, &box.p4, hb->part);
    hit_offset_point_by_owner(b, &box.p5, hb->part);
    hit_offset_point_by_owner(b, &box.p6, hb->part);
    hit_offset_point_by_owner(b, &box.p7, hb->part);
    return 0;
}

int hit_test_sphere_capsule_unused(Obj *a, Obj *b, HitRef *ha, HitRef *hb)
{
    SphereVolume sphere;
    CapsuleVolume capsule;

    hit_get_attack_sphere_entry(a, ha->index, &sphere);
    hit_get_capsule_entry(b, hb->index, &capsule);
    hit_offset_point_by_owner(a, &sphere.centre, ha->part);
    hit_offset_point_by_owner(b, &capsule.p0, hb->part);
    hit_offset_point_by_owner(b, &capsule.p1, hb->part);
    return 0;
}

int hit_test_corner_boxes_unused(Obj *a, Obj *b, HitRef *ha, HitRef *hb)
{
    BoxVolume ba;
    BoxVolume bb;

    hit_get_corner_box_entry(a, ha->index, &ba);
    hit_get_corner_box_entry(b, hb->index, &bb);
    hit_offset_point_by_owner(a, &ba.p0, ha->part);
    hit_offset_point_by_owner(a, &ba.p1, ha->part);
    hit_offset_point_by_owner(a, &ba.p2, ha->part);
    hit_offset_point_by_owner(a, &ba.p3, ha->part);
    hit_offset_point_by_owner(a, &ba.p4, ha->part);
    hit_offset_point_by_owner(a, &ba.p5, ha->part);
    hit_offset_point_by_owner(a, &ba.p6, ha->part);
    hit_offset_point_by_owner(a, &ba.p7, ha->part);
    hit_offset_point_by_owner(b, &bb.p0, hb->part);
    hit_offset_point_by_owner(b, &bb.p1, hb->part);
    hit_offset_point_by_owner(b, &bb.p2, hb->part);
    hit_offset_point_by_owner(b, &bb.p3, hb->part);
    hit_offset_point_by_owner(b, &bb.p4, hb->part);
    hit_offset_point_by_owner(b, &bb.p5, hb->part);
    hit_offset_point_by_owner(b, &bb.p6, hb->part);
    hit_offset_point_by_owner(b, &bb.p7, hb->part);
    return 0;
}

int hit_test_corner_box_capsule_unused(Obj *a, Obj *b, HitRef *ha, HitRef *hb)
{
    BoxVolume box;
    CapsuleVolume capsule;

    hit_get_corner_box_entry(a, ha->index, &box);
    hit_get_capsule_entry(b, hb->index, &capsule);
    hit_offset_point_by_owner(a, &box.p0, ha->part);
    hit_offset_point_by_owner(a, &box.p1, ha->part);
    hit_offset_point_by_owner(a, &box.p2, ha->part);
    hit_offset_point_by_owner(a, &box.p3, ha->part);
    hit_offset_point_by_owner(a, &box.p4, ha->part);
    hit_offset_point_by_owner(a, &box.p5, ha->part);
    hit_offset_point_by_owner(a, &box.p6, ha->part);
    hit_offset_point_by_owner(a, &box.p7, ha->part);
    hit_offset_point_by_owner(b, &capsule.p0, hb->part);
    hit_offset_point_by_owner(b, &capsule.p1, hb->part);
    return 0;
}

int hit_test_capsules_unused(Obj *a, Obj *b, HitRef *ha, HitRef *hb)
{
    CapsuleVolume ca;
    CapsuleVolume cb;

    hit_get_capsule_entry(a, ha->index, &ca);
    hit_get_capsule_entry(b, hb->index, &cb);
    hit_offset_point_by_owner(a, &ca.p0, ha->part);
    hit_offset_point_by_owner(a, &ca.p1, ha->part);
    hit_offset_point_by_owner(b, &cb.p0, hb->part);
    hit_offset_point_by_owner(b, &cb.p1, hb->part);
    return 0;
}

int hit_part_pair_overlap(SphereVolume *a, SphereVolume *b, Vec3View *out)
{
    Vec3View n;
    float dx, dy, dz;
    float depth;

    if (a->radius != 0.0f && b->radius != 0.0f) {
        depth = a->radius + b->radius -
                math_signed_sqrt((dx = a->centre.x - b->centre.x) * dx +
                                 (dy = a->centre.y - b->centre.y) * dy +
                                 (dz = a->centre.z - b->centre.z) * dz);
        if (depth > 0.0f) {
            n.x = b->centre.x - a->centre.x;
            n.y = b->centre.y - a->centre.y;
            n.z = b->centre.z - a->centre.z;
            if (n.x == 0.0f && n.z == 0.0f) {
                n.x = n.z = 0.0001f;
            }
            math_vec3_normalize_fast(&n);
            out->x = a->centre.x + (a->radius - depth / 2.0f) * n.x;
            out->y = a->centre.y + (a->radius - depth / 2.0f) * n.y;
            out->z = a->centre.z + (a->radius - depth / 2.0f) * n.z;
            return 1;
        }
    }
    return 0;
}

int hit_any_part_pair_overlap(Obj *a, Obj *b)
{
    int i, j;
    float unused[8];

    for (i = 0; i < k_hit_part_counts_by_class[a->cls][0]; i++) {
        for (j = 1; j < k_hit_part_counts_by_class[b->cls][1]; j++) {
            if (hit_part_pair_overlap((SphereVolume *)&a->sph[i], (SphereVolume *)&b->body[j],
                                      &b->hit_pos))
                return 1;
        }
    }
    return 0;
}

void hit_get_body_cylinder_world(Obj *obj, void *arg)
{
    hit_load_part_cylinder_world(obj, (HitCyl *)arg, hit_find_part_entry(obj, 1, obj->f102, 0));
}

void hit_get_body_cylinder_world_direct(Obj *obj, void *out)
{
    HitRef *ref;

    ref = (HitRef *)hit_find_part_entry(obj, 1, obj->f102, 0);
    hit_get_cylinder_entry(obj, ref->index, out);
    hit_load_cylinder_world_dup(obj, (HitCyl *)out, (HitCyl *)out);
}

signed char hit_build_part_shape(Obj *obj, void *arg)
{
    SphereVolume sphere;
    BoxShape box;
    CylinderVolume cylinder;
    HitRef *ref;

    ref = (HitRef *)hit_find_part_entry(obj, 1, obj->f102, 0);
    switch (ref->type & 15) {
    case 0:
        hit_get_sphere_entry(obj, ref->index, &sphere);
        hit_load_sphere_world(obj, (HitSph *)arg, (HitSph *)&sphere);
        break;
    case 1:
        hit_get_cylinder_entry(obj, ref->index, &cylinder);
        hit_load_cylinder_world(obj, (HitCyl *)arg, (HitCyl *)&cylinder);
        break;
    case 2:
        hit_get_box_entry(obj, ref->index, &box);
        hit_load_box_world(obj, (HitBox *)arg, (HitBox *)&box);
        break;
    }
    return ref->type & 15;
}

int hit_side_sphere_sphere(void)
{
    return 8;
}

int hit_side_sphere_cylinder(SphereVolume *a, CylinderVolume *b)
{
    float dx, dz;
    float depth;
    float h;
    int result;

    depth = a->radius + b->radius -
            math_signed_sqrt((dx = a->centre.x - b->centre.x) * dx +
                             (dz = a->centre.z - b->centre.z) * dz);
    h = math_interval_overlap(a->centre.y + a->radius, a->centre.y - a->radius,
                              b->centre.y + b->height, b->centre.y - b->height);
    if (h > depth) {
        result = 8;
    } else {
        result = a->centre.y < b->centre.y ? 3 : 2;
    }
    return result;
}

int hit_side_sphere_box(HitBox3680 *a, HitBox3680 *b)
{
    Vec3View v;
    int r;

    v.x = a->w + b->w - ABS(a->x - b->x);
    v.z = a->w + b->d - ABS(a->z - b->z);
    v.y = a->w + b->h - ABS(a->y - b->y);
    if (v.x <= v.y && v.x <= v.z) {
        r = a->x < b->x ? 5 : 7;
    } else if (v.x > v.z && v.y > v.z) {
        r = a->z < b->z ? 4 : 6;
    } else {
        r = a->y < b->y ? 3 : 2;
    }
    return r;
}

int hit_side_cylinder_sphere(CylinderVolume *a, SphereVolume *b)
{
    float dx, dz;
    float depth;
    float h;
    int result;

    depth = a->radius + b->radius -
            math_signed_sqrt((dx = a->centre.x - b->centre.x) * dx +
                             (dz = a->centre.z - b->centre.z) * dz);
    h = math_interval_overlap(b->centre.y + b->radius, b->centre.y - b->radius,
                              a->centre.y + a->height, a->centre.y - a->height);
    if (h > depth) {
        result = 8;
    } else {
        result = a->centre.y < b->centre.y ? 3 : 2;
    }
    return result;
}

int hit_side_cylinder_cylinder(CylinderVolume *a, CylinderVolume *b)
{
    float depth, height;
    int res;

    depth = a->radius + b->radius -
            math_signed_sqrt((a->centre.x - b->centre.x) * (a->centre.x - b->centre.x) +
                             (a->centre.z - b->centre.z) * (a->centre.z - b->centre.z));
    height = math_interval_overlap(a->centre.y + a->height, a->centre.y - a->height,
                                   b->centre.y + b->height, b->centre.y - b->height);
    if (height > depth) {
        res = 8;
    } else {
        res = (a->centre.y < b->centre.y) ? 3 : 2;
    }
    return res;
}

int hit_side_cylinder_box(CylinderVolume *a, BoxVolume_2 *b)
{
    Vec3View overlap;
    int res;

    overlap.x = b->half.x + a->radius - ABS(a->centre.x - b->centre.x);
    overlap.z = b->half.z + a->radius - ABS(a->centre.z - b->centre.z);
    overlap.y = math_interval_overlap(b->centre.y + b->half.y, b->centre.y - b->half.y,
                                      a->centre.y + a->height, a->centre.y - a->height);
    if (overlap.x <= overlap.y && overlap.x <= overlap.z) {
        res = (a->centre.x < b->centre.x) ? 5 : 7;
    } else if (overlap.z < overlap.x && overlap.z < overlap.y) {
        res = (a->centre.z < b->centre.z) ? 4 : 6;
    } else {
        res = (a->centre.y < b->centre.y) ? 3 : 2;
    }
    return res;
}

int hit_side_box_sphere(BoxVolume_2 *a, SphereVolume *b)
{
    Vec3View overlap;
    int res;

    overlap.x = a->half.x + b->radius - ABS(a->centre.x - b->centre.x);
    overlap.z = a->half.z + b->radius - ABS(a->centre.z - b->centre.z);
    overlap.y = a->half.y + b->radius - ABS(a->centre.y - b->centre.y);
    if (overlap.y <= overlap.x && overlap.y <= overlap.z) {
        res = (a->centre.y < b->centre.y) ? 3 : 2;
    } else {
        res = 8;
    }
    return res;
}

int hit_side_box_cylinder(BoxVolume_2 *a, CylinderVolume *b)
{
    Vec3View overlap;
    int res;

    overlap.x = a->half.x + b->radius - ABS(a->centre.x - b->centre.x);
    overlap.z = a->half.z + b->radius - ABS(a->centre.z - b->centre.z);
    overlap.y = math_interval_overlap(a->centre.y + a->half.y, a->centre.y - a->half.y,
                                      b->centre.y + b->height, b->centre.y - b->height);
    if (overlap.y <= overlap.x && overlap.y <= overlap.z) {
        res = (a->centre.y < b->centre.y) ? 3 : 2;
    } else {
        res = 8;
    }
    return res;
}

int hit_side_box_box(BoxVolume_2 *a, BoxVolume_2 *b)
{
    Vec3View overlap;
    int res;

    overlap.x = a->half.x + b->half.x - ABS(a->centre.x - b->centre.x);
    overlap.y = a->half.y + b->half.y - ABS(a->centre.y - b->centre.y);
    overlap.z = a->half.z + b->half.z - ABS(a->centre.z - b->centre.z);
    if (overlap.x <= overlap.y && overlap.x <= overlap.z) {
        res = (a->centre.x < b->centre.x) ? 5 : 7;
    } else if (overlap.z < overlap.x && overlap.z < overlap.y) {
        res = (a->centre.z < b->centre.z) ? 4 : 6;
    } else {
        res = (a->centre.y < b->centre.y) ? 3 : 2;
    }
    return res;
}

int hit_update_ground_from_box(Obj_3 *o, HitBox_3 *b)
{
    if (b->pos.x - b->half.x > o->pos.x || o->pos.x > b->pos.x + b->half.x ||
        b->pos.z - b->half.z > o->pos.z || o->pos.z > b->pos.z + b->half.z)
        return 0;
    if (!(b->pos.y + b->half.y > o->pos.y + 1.0f) && HIT_TOP_LIVE(b) > o->ground) {
        o->ground = b->pos.y + b->half.y;
        return 1;
    }
    return 0;
}

int hit_update_ground_from_cylinder(Obj_3 *o, HitBox_3 *b)
{
    float dx, dz, d;

    d = b->half.x -
        math_signed_sqrt((dx = b->pos.x - o->pos.x) * dx + (dz = b->pos.z - o->pos.z) * dz);
    if (!(d < 0.0f) && !(b->pos.y + b->half.y > o->pos.y + 1.0f) && HIT_TOP_LIVE(b) > o->ground) {
        o->ground = b->pos.y + b->half.y;
        return 1;
    }
    return 0;
}

int hit_update_ground_from_sphere(Obj *o, Sphere *s)
{
    float d;

    d = s->r - math_signed_sqrt((s->c.x - o->pos.x) * (s->c.x - o->pos.x) +
                                (s->c.z - o->pos.z) * (s->c.z - o->pos.z));
    if (!(d < 0.0f) && !(s->c.y + s->r > o->pos.y + 1.0f) && s->c.y + s->r > o->ground) {
        o->ground = s->c.y + s->r;
        return 1;
    }
    return 0;
}

void hit_debug_draw_stage_shapes(void)
{
    Sphere sph;
    Box box;
    Cyl cyl;
    int i;

    for (i = 0; i < k_stage_volume_counts[g_game_state.stage].nbox; i++) {
        box = k_stage_box_volumes[g_game_state.stage][i];
        hit_debug_draw_box(&box.c, &box.half, 1.0f, 0.0f, 1.0f);
    }
    for (i = 0; i < k_stage_volume_counts[g_game_state.stage].ncyl; i++) {
        cyl = k_stage_cylinder_volumes[g_game_state.stage][i];
        hit_debug_draw_cylinder(&cyl.c, cyl.h, cyl.r, 1.0f, 0.0f, 1.0f);
    }
    for (i = 0; i < k_stage_volume_counts[g_game_state.stage].nsph; i++) {
        sph = k_stage_sphere_volumes[g_game_state.stage][i];
        hit_debug_draw_sphere(&sph.c, sph.r, 1.0f, 0.0f, 1.0f);
    }
}

void hit_debug_draw_point_marker(Vec3View *pos)
{
    Sprite s;

    s.f28 = 0;
    s.f34 = 10;
    s.f2c = 1.0f;
    s.head = k_debug_point_marker_sprite;
    s.sx = 10.0f;
    s.sy = 10.0f;
    s.pos = *pos;
    ui_sprite_queue_add(&s, g_res_cockpit, 3, 0, 0, 2);
}

void hit_debug_draw_object_parts(Obj *o)
{
    Sphere sph;
    Box box;
    Cyl cyl;
    Sphere s;
    HitRef *part;
    int i;

    hit_debug_draw_point_marker(&o->pos);
    if (o->f105 == 0) {
        for (i = 0; i < k_hit_part_counts_by_class[o->cls][0]; i++) {
            part = (HitRef *)hit_find_part_entry(o, 0, o->f101, i);
            switch (part->type) {
            case 0:
                hit_get_attack_sphere_entry(o, part->index, &s);
                hit_offset_point_by_owner(o, &s, part->part);
                hit_scale_sphere_by_owner(o, &s, part->part);
                hit_debug_draw_sphere(&s.c, s.r, 1.0f, 0.0f, 0.0f);
                break;
            case 1:
                break;
            case 2:
                break;
            }
        }
    }
    for (i = 0; i < k_hit_part_counts_by_class[o->cls][1]; i++) {
        part = (HitRef *)hit_find_part_entry(o, 1, o->f102, i);
        if (i == 0) {
            if (o->f107 == 0) {
                switch (part->type & 15) {
                case 0:
                    hit_load_part_sphere_world(o, (HitSph *)&sph, (HitEntry *)part);
                    hit_debug_draw_sphere(&sph.c, sph.r, 0.0f, 0.0f, 1.0f);
                    break;
                case 1:
                    hit_load_part_cylinder_world(o, (HitCyl *)&cyl, (HitEntry *)part);
                    hit_debug_draw_cylinder(&cyl.c, cyl.h, cyl.r, 0.0f, 0.0f, 1.0f);
                    break;
                case 2:
                    hit_load_part_box_world(o, (HitBox *)&box, (HitEntry *)part);
                    hit_debug_draw_box(&box.c, &box.half, 0.0f, 0.0f, 1.0f);
                    break;
                }
            }
        } else if (o->f106 == 0) {
            switch (part->type) {
            case 0:
                hit_get_attack_sphere_entry(o, part->index, &s);
                hit_offset_point_by_owner(o, &s, part->part);
                hit_scale_sphere_by_owner(o, &s, part->part);
                hit_debug_draw_sphere(&s.c, s.r, 0.0f, 1.0f, 0.0f);
                break;
            case 1:
                break;
            case 2:
                break;
            }
        }
    }
}

void hit_debug_draw_part_sets(Obj *o, char a, char b)
{
    Sphere sph;
    Box box;
    Cyl cyl;
    Sphere s;
    HitRef *part;
    int i;

    hit_debug_draw_point_marker(&o->pos);
    for (i = 0; i < k_hit_part_counts_by_class[o->cls][0]; i++) {
        part = (HitRef *)hit_find_part_entry(o, 0, a, i);
        switch (part->type) {
        case 0:
            hit_get_attack_sphere_entry(o, part->index, &s);
            hit_offset_point_by_owner(o, &s, part->part);
            hit_scale_sphere_by_owner(o, &s, part->part);
            hit_debug_draw_sphere(&s.c, s.r, 1.0f, 0.0f, 0.0f);
            break;
        case 1:
            break;
        case 2:
            break;
        }
    }
    for (i = 0; i < k_hit_part_counts_by_class[o->cls][1]; i++) {
        part = (HitRef *)hit_find_part_entry(o, 1, b, i);
        if (i == 0) {
            switch (part->type & 15) {
            case 0:
                hit_load_part_sphere_world(o, (HitSph *)&sph, (HitEntry *)part);
                hit_debug_draw_sphere(&sph.c, sph.r, 0.0f, 0.0f, 1.0f);
                break;
            case 1:
                hit_load_part_cylinder_world(o, (HitCyl *)&cyl, (HitEntry *)part);
                hit_debug_draw_cylinder(&cyl.c, cyl.h, cyl.r, 0.0f, 0.0f, 1.0f);
                break;
            case 2:
                hit_load_part_box_world(o, (HitBox *)&box, (HitEntry *)part);
                hit_debug_draw_box(&box.c, &box.half, 0.0f, 0.0f, 1.0f);
                break;
            }
        } else {
            switch (part->type) {
            case 0:
                hit_get_attack_sphere_entry(o, part->index, &s);
                hit_offset_point_by_owner(o, &s, part->part);
                hit_scale_sphere_by_owner(o, &s, part->part);
                hit_debug_draw_sphere(&s.c, s.r, 0.0f, 1.0f, 0.0f);
                break;
            case 1:
                break;
            case 2:
                break;
            }
        }
    }
}

void hit_debug_bind_shape_textures(void)
{
    nl_model_bind_textures(k_debug_box_model, k_debug_shape_tex_ids);
    nl_model_bind_textures(k_debug_cylinder_model, k_debug_shape_tex_ids);
    nl_model_bind_textures(k_debug_sphere_model, k_debug_shape_tex_ids);
}

void hit_debug_draw_cylinder(Vec3View *c, float h, float r, float cr, float cg, float cb)
{
    nlPushMatrix(0);
    nlUnitMatrix();
    nlTranslateV(c);
    nlScale(r, h, r);
    nlSetLightColor(cr, cg, cb);
    nlObjPutUseViewMatrix(k_debug_cylinder_model);
    nlSetLightColor(1.0f, 1.0f, 1.0f);
    nlPopMatrix(1);
}

void hit_debug_draw_sphere(Vec3View *c, float r, float cr, float cg, float cb)
{
    nlPushMatrix(0);
    nlUnitMatrix();
    nlTranslateV(c);
    nlScale(r, r, r);
    nlSetLightColor(cr, cg, cb);
    nlObjPutUseViewMatrix(k_debug_sphere_model);
    nlSetLightColor(1.0f, 1.0f, 1.0f);
    nlPopMatrix(1);
}

void hit_debug_draw_box(Vec3View *c, Vec3View *half, float cr, float cg, float cb)
{
    nlPushMatrix(0);
    nlUnitMatrix();
    nlTranslateV(c);
    nlScaleV(half);
    nlSetLightColor(cr, cg, cb);
    nlObjPutUseViewMatrix(k_debug_box_model);
    nlSetLightColor(1.0f, 1.0f, 1.0f);
    nlPopMatrix(1);
}

void hit_debug_draw_object_list(Obj *o)
{
    while (o != 0) {
        hit_debug_draw_object_parts(o);
        o = o->next;
    }
}

void hit_debug_draw_all_objects(void)
{
    hit_debug_draw_object_list(&g_players[0]);
    hit_debug_draw_object_list(g_obj_class_head[1]);
    hit_debug_draw_object_list(g_obj_class_head[2]);
    hit_debug_draw_object_list(g_obj_class_head[3]);
    hit_debug_draw_object_list(g_obj_class_head[4]);
}

void hit_list_load_body_volumes(Obj *o)
{
    Sphere sph;
    Box box;
    Cyl cyl;
    HitRef *part;

    while (o != 0) {
        part = (HitRef *)hit_find_part_entry(o, 1, o->f102, 0);
        switch (part->type & 15) {
        case 0:
            hit_get_sphere_entry(o, part->index, &sph);
            o->f264[0] = sph.c.x;
            o->f264[1] = sph.c.y;
            o->f264[2] = sph.c.z;
            o->f264[3] = sph.r;
            hit_load_sphere_world(o, (HitSph *)&sph, (HitSph *)&sph);
            o->f24c[0] = sph.c.x;
            o->f24c[1] = sph.c.y;
            o->f24c[2] = sph.c.z;
            o->f24c[3] = sph.r;
            break;
        case 1:
            hit_get_cylinder_entry(o, part->index, &cyl);
            o->f264[0] = cyl.c.x;
            o->f264[1] = cyl.c.y;
            o->f264[2] = cyl.c.z;
            o->f264[3] = cyl.r;
            o->f264[4] = cyl.h;
            hit_load_cylinder_world(o, (HitCyl *)&cyl, (HitCyl *)&cyl);
            o->f24c[0] = cyl.c.x;
            o->f24c[1] = cyl.c.y;
            o->f24c[2] = cyl.c.z;
            o->f24c[3] = cyl.r;
            o->f24c[4] = cyl.h;
            break;
        case 2:
            hit_get_box_entry(o, part->index, &box);
            o->f264[0] = box.c.x;
            o->f264[1] = box.c.y;
            o->f264[2] = box.c.z;
            o->f264[3] = box.half.x;
            o->f264[4] = box.half.y;
            o->f264[5] = box.half.z;
            hit_load_box_world(o, (HitBox *)&box, (HitBox *)&box);
            o->f24c[0] = box.c.x;
            o->f24c[1] = box.c.y;
            o->f24c[2] = box.c.z;
            o->f24c[3] = box.half.x;
            o->f24c[4] = box.half.y;
            o->f24c[5] = box.half.z;
            break;
        }
        o->f248 = part->type & 15;
        o = o->next;
    }
}

void hit_list_reset(Obj *o)
{
    hit_list_save_positions(o);
    hit_list_load_body_volumes(o);
}

void hit_world_reset(void)
{
    g_players[0].prev = 0;
    g_players[0].next = &g_players[1];
    g_players[1].prev = &g_players[0];
    g_players[1].next = 0;
    g_players[0].f27c = 0;
    g_players[1].f27c = 0;
    hit_list_reset(&g_players[0]);
    hit_list_reset(g_obj_class_head[1]);
    hit_list_reset(g_obj_class_head[2]);
    hit_list_reset(g_obj_class_head[3]);
    hit_list_reset(g_obj_class_head[4]);
}

void hit_refresh_body_volume(Obj *o)
{
    Sphere sph;
    Box box;
    Cyl cyl;

    switch (o->f248) {
    case 0:
        conv_s16x4_to_f32((float *)&sph, o->f264);
        hit_load_sphere_world(o, (HitSph *)o->f24c, (HitSph *)&sph);
        break;
    case 1:
        conv_s16x5_to_f32((float *)&cyl, o->f264);
        hit_load_cylinder_world(o, (HitCyl *)o->f24c, (HitCyl *)&cyl);
        break;
    case 2:
        conv_s16x6_to_f32((float *)&box, o->f264);
        hit_load_box_world(o, (HitBox *)o->f24c, (HitBox *)&box);
        break;
    }
}

void hit_record_stage_contact(Obj *o, HitRef *part, char c, int d)
{
    hit_refresh_body_volume(o);
    if (o->f2d8 < 5) {
        o->f2ae[o->f2d8] = part->part;
        o->f2b3[o->f2d8] = part->type;
        o->f2b8[o->f2d8] = c;
        o->f2c0[o->f2d8++] = d;
    }
}

void hit_set_ground_type(Obj *o, char v)
{
    o->f27c = v;
}

int hit_box_vs_box_side(Box *a, Obj *o, Box *b)
{
    Vec3View ov;
    float y, d, e;

    ov.x = a->half.x + b->half.x - ABSL(a->c.x - b->c.x);
    ov.y = a->half.y + b->half.y - ABSL(a->c.y - b->c.y);
    ov.z = a->half.z + b->half.z - ABSL(a->c.z - b->c.z);
    if (!(ov.x < 0.0f) && !(ov.z < 0.0f) && !(ov.y < 0.0f)) {
        if (o->f2d9 == 0) {
            if (ov.x <= ov.y && ov.x <= ov.z) {
                o->pos.x = a->c.x > b->c.x ? a->c.x - a->half.x - b->half.x - b->c.x + o->pos.x
                                           : a->c.x + a->half.x + b->half.x - b->c.x + o->pos.x;
                if (a->c.x > b->c.x) {
                    return 5;
                }
                return 7;
            }
            if (ov.z <= ov.x && ov.z <= ov.y) {
                o->pos.z = a->c.z > b->c.z ? a->c.z - a->half.z - b->half.z - b->c.z + o->pos.z
                                           : a->c.z + a->half.z + b->half.z - b->c.z + o->pos.z;
                if (a->c.z > b->c.z) {
                    return 4;
                }
                return 6;
            }
            if (ov.y <= ov.x && ov.y <= ov.z) {
                o->pos.y = a->c.y > b->c.y ? a->c.y - a->half.y - b->half.y - b->c.y + o->pos.y
                                           : a->c.y + a->half.y + b->half.y - b->c.y + o->pos.y;
                if (a->c.y > b->c.y) {
                    return 3;
                }
                return 2;
            }
        }
        return 1;
    }
    return 0;
}

int hit_box_vs_cylinder_side(Box *a, Obj *o, Cyl *b)
{
    Vec3View ov;
    float ah, ay, bh, by;

    ov.x = a->half.x + b->r - ABSL(a->c.x - b->c.x);
    ov.z = a->half.z + b->r - ABSL(a->c.z - b->c.z);
    ov.y = math_interval_overlap(ay + ah, (ay = a->c.y) - (ah = a->half.y), by + bh,
                                 (by = b->c.y) - (bh = b->h));
    if (!(ov.x < 0.0f) && !(ov.z < 0.0f) && !(ov.y < 0.0f)) {
        if (o->f2d9 == 0) {
            if (ov.x <= ov.y && ov.x <= ov.z) {
                o->pos.x = a->c.x > b->c.x ? a->c.x - a->half.x - b->r - b->c.x + o->pos.x
                                           : a->c.x + a->half.x + b->r - b->c.x + o->pos.x;
                if (a->c.x > b->c.x) {
                    return 5;
                }
                return 7;
            }
            if (ov.z < ov.x && ov.z < ov.y) {
                o->pos.z = a->c.z > b->c.z ? a->c.z - a->half.z - b->r - b->c.z + o->pos.z
                                           : a->c.z + a->half.z + b->r - b->c.z + o->pos.z;
                if (a->c.z > b->c.z) {
                    return 4;
                }
                return 6;
            }
            if (ov.y <= ov.x && ov.y <= ov.z) {
                o->pos.y = a->c.y > b->c.y ? a->c.y - a->half.y - b->h - b->c.y + o->pos.y
                                           : a->c.y + a->half.y + b->h - b->c.y + o->pos.y;
                if (a->c.y > b->c.y) {
                    return 3;
                }
                return 2;
            }
        }
        return 1;
    }
    return 0;
}

int hit_box_vs_sphere_side(Box *a, Obj *o, Sphere *b)
{
    Vec3View ov;

    ov.x = a->half.x + b->r - ABSL(a->c.x - b->c.x);
    ov.z = a->half.z + b->r - ABSL(a->c.z - b->c.z);
    ov.y = a->half.y + b->r - ABSL(a->c.y - b->c.y);
    if (!(ov.x < 0.0f) && !(ov.z < 0.0f) && !(ov.y < 0.0f)) {
        if (o->f2d9 == 0) {
            if (ov.x <= ov.y && ov.x <= ov.z) {
                o->pos.x = a->c.x > b->c.x ? a->c.x - a->half.x - b->r - b->c.x + o->pos.x
                                           : a->c.x + a->half.x + b->r - b->c.x + o->pos.x;
                if (a->c.x > b->c.x) {
                    return 5;
                }
                return 7;
            }
            if (ov.z < ov.x && ov.z < ov.y) {
                o->pos.z = a->c.z > b->c.z ? a->c.z - a->half.z - b->r - b->c.z + o->pos.z
                                           : a->c.z + a->half.z + b->r - b->c.z + o->pos.z;
                if (a->c.z > b->c.z) {
                    return 4;
                }
                return 6;
            }
            if (ov.y <= ov.x && ov.y <= ov.z) {
                o->pos.y = a->c.y > b->c.y ? a->c.y - a->half.y - b->r - b->c.y + o->pos.y
                                           : a->c.y + a->half.y + b->r - b->c.y + o->pos.y;
                if (a->c.y > b->c.y) {
                    return 3;
                }
                return 2;
            }
        }
        return 1;
    }
    return 0;
}

int hit_box_vs_box_push(Cyl *a, Obj *o, Box *b)
{
    Vec3View ov;
    Vec3View dir;
    float ah, ay, bh, by;

    ov.x = b->half.x + a->r - ABSL(a->c.x - b->c.x);
    ov.z = b->half.z + a->r - ABSL(a->c.z - b->c.z);
    ov.y = math_interval_overlap(ay + ah, (ay = b->c.y) - (ah = b->half.y), by + bh,
                                 (by = a->c.y) - (bh = a->h));
    if (!(ov.x < 0.0f) && !(ov.z < 0.0f) && !(ov.y < 0.0f)) {
        if (o->f2d9 == 0) {
            math_dir_xz_normalized(a->c.x, a->c.z, b->c.x, b->c.z, &dir);
            if (ov.x <= ov.y && ov.x <= ov.z) {
                o->pos.x += dir.x * ov.x;
                o->pos.z += dir.z * ov.x;
                return 8;
            }
            if (ov.z < ov.x && ov.z < ov.y) {
                o->pos.x += dir.x * ov.z;
                o->pos.z += dir.z * ov.z;
                return 8;
            }
            if (ov.y <= ov.x && ov.y <= ov.z) {
                o->pos.y = a->c.y > b->c.y ? a->c.y - a->h - b->half.y - b->c.y + o->pos.y
                                           : a->c.y + a->h + b->half.y - b->c.y + o->pos.y;
                if (a->c.y > b->c.y) {
                    return 3;
                }
                return 2;
            }
        }
        return 1;
    }
    return 0;
}

int hit_cylinder_vs_cylinder_push(Cyl *a, Obj *o, Cyl *b)
{
    Vec3View dir;
    float pen_r;
    float pen_y;

    pen_r = (a->r + b->r) - math_signed_sqrt((a->c.x - b->c.x) * (a->c.x - b->c.x) +
                                             (a->c.z - b->c.z) * (a->c.z - b->c.z));
    pen_y = math_interval_overlap(a->c.y + a->h, a->c.y - a->h, b->c.y + b->h, b->c.y - b->h);
    if (pen_r >= 0.0f && pen_y >= 0.0f) {
        if (o->f2d9 != 0) {
            return 1;
        }
        if (pen_y > pen_r) {
            math_dir_xz_normalized(b->c.x, b->c.z, a->c.x, a->c.z, &dir);
            o->pos.x += -(dir.x * pen_r);
            o->pos.z += -(dir.z * pen_r);
            return 8;
        } else {
            o->pos.y = (a->c.y > b->c.y ? a->c.y - a->h - b->h - b->c.y + o->pos.y
                                        : a->c.y + a->h + b->h - b->c.y + o->pos.y);
            if (a->c.y > b->c.y) {
                return 3;
            }
            return 2;
        }
    }
    return 0;
}

int hit_cylinder_vs_sphere_push(Cyl *a, Obj *o, Sphere *b)
{
    Vec3View dir;
    float pen_r;
    float pen_y;

    pen_r = (a->r + b->r) - math_signed_sqrt((a->c.x - b->c.x) * (a->c.x - b->c.x) +
                                             (a->c.z - b->c.z) * (a->c.z - b->c.z));
    pen_y = math_interval_overlap(b->c.y + b->r, b->c.y - b->r, a->c.y + a->h, a->c.y - a->h);
    if (pen_r >= 0.0f && pen_y >= 0.0f) {
        if (o->f2d9 != 0) {
            return 1;
        }
        math_dir_xz_normalized(b->c.x, b->c.z, a->c.x, a->c.z, &dir);
        if (pen_y > pen_r) {
            o->pos.x += -(dir.x * pen_r);
            o->pos.z += -(dir.z * pen_r);
            return 8;
        } else {
            o->pos.y = (a->c.y > b->c.y ? a->c.y - a->h - b->r - b->c.y + o->pos.y
                                        : a->c.y + a->h + b->r - b->c.y + o->pos.y);
            if (a->c.y > b->c.y) {
                return 3;
            }
            return 2;
        }
    }
    return 0;
}

int hit_sphere_vs_box_push(Sphere *a, Obj *o, Box *b)
{
    Vec3View pen;
    Vec3View dir;

    pen.x = (b->half.x + a->r) - ((b->c.x - a->c.x) < 0.0f ? (a->c.x - b->c.x) : (b->c.x - a->c.x));
    pen.z = (b->half.z + a->r) - ((b->c.z - a->c.z) < 0.0f ? (a->c.z - b->c.z) : (b->c.z - a->c.z));
    pen.y = (b->half.y + a->r) - ((b->c.y - a->c.y) < 0.0f ? (a->c.y - b->c.y) : (b->c.y - a->c.y));
    if (pen.x >= 0.0f && pen.z >= 0.0f && pen.y >= 0.0f) {
        if (o->f2d9 != 0) {
            return 1;
        }
        math_dir_xz_normalized(a->c.x, a->c.z, b->c.x, b->c.z, &dir);
        if (pen.x <= pen.y && pen.x <= pen.z) {
            o->pos.x = (a->c.x > b->c.x ? a->c.x - a->r - b->half.x - b->c.x + o->pos.x
                                        : a->c.x + a->r + b->half.x - b->c.x + o->pos.x);
            if (a->c.x > b->c.x) {
                return 5;
            }
            return 7;
        }
        if (pen.z < pen.x && pen.z < pen.y) {
            o->pos.z = (a->c.z > b->c.z ? a->c.z - a->r - b->half.z - b->c.z + o->pos.z
                                        : a->c.z + a->r + b->half.z - b->c.z + o->pos.z);
            if (a->c.z > b->c.z) {
                return 4;
            }
            return 6;
        }
        if (pen.y <= pen.x && pen.y <= pen.z) {
            if (a->c.y > b->c.y) {
                o->pos.y = (a->c.y - a->r - b->half.y - b->c.y) + o->pos.y;
                return 2;
            }
            o->pos.x += dir.x * (pen.z > pen.x ? pen.x : pen.z);
            o->pos.z += dir.z * (pen.z > pen.x ? pen.x : pen.z);
            return 8;
        }
        return 1;
    }
    return 0;
}

int hit_sphere_vs_cylinder_push(Sphere *a, Obj *o, Cyl *b)
{
    Vec3View dir;
    float pen_r, pen_y;
    float dx, dz;
    float ah, ay, bh, by;

    pen_r =
        a->r + b->r - math_signed_sqrt((dx = a->c.x - b->c.x) * dx + (dz = a->c.z - b->c.z) * dz);
    pen_y = math_interval_overlap(ay + ah, (ay = a->c.y) - (ah = a->r), by + bh,
                                  (by = b->c.y) - (bh = b->h));
    if (pen_r >= 0.0f && pen_y >= 0.0f) {
        if (o->f2d9) {
            return 1;
        }
        math_dir_xz_normalized(a->c.x, a->c.z, b->c.x, b->c.z, &dir);
        if (pen_y <= pen_r && a->c.y > b->c.y) {
            o->pos.y = a->c.y - a->r - b->h - b->c.y + o->pos.y;
            return 3;
        }
        o->pos.x += -(dir.x * pen_r);
        o->pos.z += -(dir.z * pen_r);
        return 8;
    }
    return 0;
}

int hit_sphere_vs_sphere_push(Sphere *a, Obj *o, Sphere *b)
{
    Vec3View dir;
    float pen;
    float dx, dz;

    pen = a->r + b->r - math_signed_sqrt((dx = a->c.x - b->c.x) * dx + (dz = a->c.z - b->c.z) * dz);
    if (pen >= 0.0f) {
        if (o->f2d9) {
            return 1;
        }
        math_dir_xz_normalized(a->c.x, a->c.z, b->c.x, b->c.z, &dir);
        o->pos.x += -(dir.x * pen);
        o->pos.z += -(dir.z * pen);
        return 8;
    }
    return 0;
}

void hit_update_object_list(StageRef *ref, Box *v, Obj *o)
{
    int res;

    for (; o != 0; o = o->next) {
        if (o->f107 == 0) {
            switch (o->f248) {
            case 2:
                if (res = hit_box_vs_box_side(v, o, (Box *)o->f24c)) {
                    hit_store_obj_translation(o);
                    hit_record_stage_contact(o, (HitRef *)ref, 2, (int)v);
                }
                break;
            case 1:
                if (res = hit_box_vs_cylinder_side(v, o, (Cyl *)o->f24c)) {
                    hit_store_obj_translation(o);
                    hit_record_stage_contact(o, (HitRef *)ref, 2, (int)v);
                }
                break;
            case 0:
                if (res = hit_box_vs_sphere_side(v, o, (Sphere *)o->f24c)) {
                    hit_store_obj_translation(o);
                    hit_record_stage_contact(o, (HitRef *)ref, 2, (int)v);
                }
                break;
            }
            hit_update_ground_from_box((Obj_3 *)o, (HitBox_3 *)v);
            if (res == 2) {
                hit_set_ground_type(o, ref->type);
            }
        }
    }
}

void hit_stage_cylinder_vs_list(StageRef *ref, Cyl *v, Obj *o)
{
    int res;

    for (; o != 0; o = o->next) {
        if (o->f107 == 0) {
            switch (o->f248) {
            case 2:
                if (res = hit_box_vs_box_push(v, o, (Box *)o->f24c)) {
                    hit_store_obj_translation(o);
                    hit_record_stage_contact(o, (HitRef *)ref, 1, (int)v);
                }
                break;
            case 1:
                if (res = hit_cylinder_vs_cylinder_push(v, o, (Cyl *)o->f24c)) {
                    hit_store_obj_translation(o);
                    hit_record_stage_contact(o, (HitRef *)ref, 1, (int)v);
                }
                break;
            case 0:
                if (res = hit_cylinder_vs_sphere_push(v, o, (Sphere *)o->f24c)) {
                    hit_store_obj_translation(o);
                    hit_record_stage_contact(o, (HitRef *)ref, 1, (int)v);
                }
                break;
            }
            hit_update_ground_from_cylinder((Obj_3 *)o, (HitBox_3 *)v);
            if (res == 2) {
                hit_set_ground_type(o, ref->type);
            }
        }
    }
}

void hit_stage_sphere_vs_list(StageRef *ref, Sphere *v, Obj *o)
{
    int res;

    for (; o != 0; o = o->next) {
        if (o->f107 == 0) {
            switch (o->f248) {
            case 2:
                if (res = hit_sphere_vs_box_push(v, o, (Box *)o->f24c)) {
                    hit_store_obj_translation(o);
                    hit_record_stage_contact(o, (HitRef *)ref, 0, (int)v);
                }
                break;
            case 1:
                if (res = hit_sphere_vs_cylinder_push(v, o, (Cyl *)o->f24c)) {
                    hit_store_obj_translation(o);
                    hit_record_stage_contact(o, (HitRef *)ref, 0, (int)v);
                }
                break;
            case 0:
                if (res = hit_sphere_vs_sphere_push(v, o, (Sphere *)o->f24c)) {
                    hit_store_obj_translation(o);
                    hit_record_stage_contact(o, (HitRef *)ref, 0, (int)v);
                }
                break;
            }
            hit_update_ground_from_sphere(o, v);
            if (res == 2) {
                hit_set_ground_type(o, ref->type);
            }
        }
    }
}

void hit_stage_shapes_step(void)
{
    int i;
    StageRef *ref;
    void *v;

    for (i = 0; i < k_stage_volume_counts[g_game_state.stage].nbox; i++) {
        v = &k_stage_box_volumes[g_game_state.stage][i];
        ref = &k_stage_box_refs[g_game_state.stage][i];
        hit_update_object_list(ref, v, g_obj_class_head[3]);
        hit_update_object_list(ref, v, g_obj_class_head[2]);
        hit_update_object_list(ref, v, g_obj_class_head[1]);
        hit_update_object_list(ref, v, &g_players[0]);
    }
    for (i = 0; i < k_stage_volume_counts[g_game_state.stage].ncyl; i++) {
        v = &k_stage_cylinder_volumes[g_game_state.stage][i];
        ref = &k_stage_cylinder_refs[g_game_state.stage][i];
        hit_stage_cylinder_vs_list(ref, v, g_obj_class_head[3]);
        hit_stage_cylinder_vs_list(ref, v, g_obj_class_head[2]);
        hit_stage_cylinder_vs_list(ref, v, g_obj_class_head[1]);
        hit_stage_cylinder_vs_list(ref, v, &g_players[0]);
    }
    for (i = 0; i < k_stage_volume_counts[g_game_state.stage].nsph; i++) {
        v = &k_stage_sphere_volumes[g_game_state.stage][i];
        ref = &k_stage_sphere_refs[g_game_state.stage][i];
        hit_stage_sphere_vs_list(ref, v, g_obj_class_head[3]);
        hit_stage_sphere_vs_list(ref, v, g_obj_class_head[2]);
        hit_stage_sphere_vs_list(ref, v, g_obj_class_head[1]);
        hit_stage_sphere_vs_list(ref, v, &g_players[0]);
    }
}

int hit_boxes_overlap_raw(Box *a, Box *b)
{
    Vec3View ov;

    ov.x = a->half.x + b->half.x - ABSL(a->c.x - b->c.x);
    ov.y = a->half.y + b->half.y - ABSL(a->c.y - b->c.y);
    ov.z = a->half.z + b->half.z - ABSL(a->c.z - b->c.z);
    return !(ov.x < 0.0f) && !(ov.z < 0.0f) && !(ov.y < 0.0f);
}
