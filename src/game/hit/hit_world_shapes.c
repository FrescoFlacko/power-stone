/* @unit 0c0203d0-0c025958 @fill 00 -extra=a=400 -macsave=1 */
/* Collision shapes and attacks. Each frame hit_world_step pushes the objects out of the stage and of each other,
   and hit_attack_step finds the attack spheres that touch a body. The shapes of an object come from the hit tables
   of its model file; after them follow the tests for every pair of shapes and the debug drawing of all shapes. */
#include "game/game.h"
#include "../include/ps1_constants.h"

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
    signed char slot; /* 0x003 */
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
    signed char hit_a, hit_b; /* 0x101 */
    char p103[2];
    signed char hit_on0, hit_on1; /* 0x105 */
    signed char hit_on2; /* 0x107 */
    char p108[2];
    signed char hit_effect_on; /* 0x10A */
    char p10b;
    Vec3View hit_pos; /* 0x10C */
    char p118[0x11C - 0x118];
    Obj *hits[10]; /* 0x11C */
    signed char nhits; /* 0x144 */
    char p145[3];
    HitSph sph[4]; /* 0x148 */
    HitSph body[8]; /* 0x188 */
    char p208[0x248 - 0x208];
    signed char shape; /* 0x248 */
    char p249[3];
    float volume[6]; /* 0x24C */
    short local_volume[6]; /* 0x264 */
    Vec3View delta; /* 0x270 */
    signed char surface_type; /* 0x27C */
    char p27d[3];
    int contact_vol[5]; /* 0x280 */
    int contacts[5]; /* 0x294 */
    signed char ncontacts; /* 0x2A8 */
    signed char contact_shape[5]; /* 0x2A9 */
    signed char wall_type[5]; /* 0x2AE */
    signed char wall_part_type[5]; /* 0x2B3 */
    signed char wall_shape[5]; /* 0x2B8 */
    char p2bd[3];
    int wall_vol[5]; /* 0x2C0 */
    float ground_height; /* 0x2D4 */
    signed char nwalls; /* 0x2D8 */
    char special_flag; /* 0x2D9 */
    char slide_off; /* 0x2DA */
    char p2db[0x300 - 0x2DB];
    Mat mats[8][20]; /* 0x300 */
    char p7100[0x71F1 - 0x7100];
    signed char power_form; /* 0x71F1 */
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
#define PUSH_X(shape_a, shape_b)                                                          \
    if (obj_a->special_flag) {                                                            \
        obj_b->pos.x += ((shape_a)->pos.x > (shape_b)->pos.x ? -overlap.x : overlap.x);   \
    } else if (obj_b->special_flag) {                                                     \
        obj_a->pos.x += ((shape_a)->pos.x < (shape_b)->pos.x ? -overlap.x : overlap.x);   \
    } else {                                                                              \
        obj_a->pos.x +=                                                                   \
            ((shape_a)->pos.x < (shape_b)->pos.x ? -overlap.x / 2.0f : overlap.x / 2.0f); \
        obj_b->pos.x +=                                                                   \
            ((shape_a)->pos.x > (shape_b)->pos.x ? -overlap.x / 2.0f : overlap.x / 2.0f); \
    }
#define PUSH_Z(shape_a, shape_b)                                                          \
    if (obj_a->special_flag) {                                                            \
        obj_b->pos.z += ((shape_a)->pos.z > (shape_b)->pos.z ? -overlap.z : overlap.z);   \
    } else if (obj_b->special_flag) {                                                     \
        obj_a->pos.z += ((shape_a)->pos.z < (shape_b)->pos.z ? -overlap.z : overlap.z);   \
    } else {                                                                              \
        obj_a->pos.z +=                                                                   \
            ((shape_a)->pos.z < (shape_b)->pos.z ? -overlap.z / 2.0f : overlap.z / 2.0f); \
        obj_b->pos.z +=                                                                   \
            ((shape_a)->pos.z > (shape_b)->pos.z ? -overlap.z / 2.0f : overlap.z / 2.0f); \
    }
#define PUSH_DIR(v)                            \
    if (obj_a->special_flag) {                 \
        obj_b->pos.x += -(dir.x * (v));        \
        obj_b->pos.z += -(dir.z * (v));        \
    } else if (obj_b->special_flag) {          \
        obj_a->pos.x += dir.x * (v);           \
        obj_a->pos.z += dir.z * (v);           \
    } else {                                   \
        obj_a->pos.x += dir.x * (v) / 2.0f;    \
        obj_a->pos.z += dir.z * (v) / 2.0f;    \
        obj_b->pos.x += -(dir.x * (v)) / 2.0f; \
        obj_b->pos.z += -(dir.z * (v)) / 2.0f; \
    }
#define PUSH_BOX_DIR_X(shape_a, shape_b)                                                  \
    if (obj_a->special_flag) {                                                            \
        obj_b->pos.x += dir.x * overlap.x;                                                \
        obj_b->pos.z += dir.z * overlap.x;                                                \
    } else if (obj_b->special_flag) {                                                     \
        obj_a->pos.x += ((shape_a)->pos.x < (shape_b)->pos.x ? -overlap.x : overlap.x);   \
    } else {                                                                              \
        obj_a->pos.x +=                                                                   \
            ((shape_a)->pos.x < (shape_b)->pos.x ? -overlap.x / 2.0f : overlap.x / 2.0f); \
        obj_b->pos.x += dir.x * overlap.x / 2.0f;                                         \
        obj_b->pos.z += dir.z * overlap.x / 2.0f;                                         \
    }
#define PUSH_BOX_DIR_Z(shape_a, shape_b)                                                  \
    if (obj_a->special_flag) {                                                            \
        obj_b->pos.x += dir.x * overlap.z;                                                \
        obj_b->pos.z += dir.z * overlap.z;                                                \
    } else if (obj_b->special_flag) {                                                     \
        obj_a->pos.z += ((shape_a)->pos.z < (shape_b)->pos.z ? -overlap.z : overlap.z);   \
    } else {                                                                              \
        obj_a->pos.z +=                                                                   \
            ((shape_a)->pos.z < (shape_b)->pos.z ? -overlap.z / 2.0f : overlap.z / 2.0f); \
        obj_b->pos.x += dir.x * overlap.z / 2.0f;                                         \
        obj_b->pos.z += dir.z * overlap.z / 2.0f;                                         \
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
extern char k_debug_box_model[], k_debug_cylinder_model[], k_debug_sphere_model[],
    k_debug_shape_tex_ids[];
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

/* Jump thunk to `hit_load_object_table` */
void thunk_hit_load_object_table(void)
{
    hit_load_object_table();
}

/* Body collisions of one frame: collect the volumes, push out of the stage, push the objects apart, note the
   overlaps, then work out how far each object moved. */
void hit_world_step(void)
{
    hit_world_reset();
    hit_stage_shapes_step();
    hit_objects_push_step();
    hit_players_overlap_step();
    hit_world_calc_displacement();
}

/* Builds the hit spheres of all fighters and objects, tests attacks and applies the hits */
void hit_attack_step(void)
{
    hit_build_all_spheres();
    hit_list_check_attacks(&g_players[0]);
    hit_list_check_attacks(g_obj_class_head[OBJ_CLASS_FIGHTER_FX]);
    hit_list_check_attacks(g_obj_class_head[OBJ_CLASS_STAGE]);
    hit_list_apply_hits(&g_players[0]);
    hit_list_apply_hits(g_obj_class_head[OBJ_CLASS_FIGHTER_FX]);
    hit_list_apply_hits(g_obj_class_head[OBJ_CLASS_STAGE]);
}

/* Packs a vector into 16-bit integers. */
void vec3f_to_vec3s(float *src, short *dst)
{
    dst[0] = (short)src[0];
    dst[1] = (short)src[1];
    dst[2] = (short)src[2];
}

/* Unpacks a 16-bit vector. */
void vec3s_to_vec3f(short *src, float *dst)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

/* Writes the object position into its matrix */
void hit_store_obj_translation(Obj *obj)
{
    nlPushMatrix(obj->mtx);
    nlSetTranslate(&obj->pos);
    nlStoreMatrix(obj->mtx);
    nlPopMatrix(1);
}

/* Transforms a 16-bit point by the matrix of an object or model part */
void hit_transform_point_s16(Obj *obj, short *vec, signed char idx)
{
    Vec3View origin;
    Vec3View pos;

    vec3s_to_vec3f(vec, (float *)&pos);
    if (obj->cls == OBJ_CLASS_FIGHTER && idx != -1) {
        math_mat_get_translate(&obj->mats[obj->power_form][idx], &origin);
        math_mat_transform_vector(&pos, &obj->mats[obj->power_form][idx]);
    } else {
        math_mat_get_translate(obj->mtx, &origin);
        math_mat_transform_vector(&pos, obj->mtx);
    }
    pos.x += origin.x;
    pos.y += origin.y;
    pos.z += origin.z;
    vec3f_to_vec3s((float *)&pos, vec);
}

/* Rotates a 16-bit vector by the matrix of an object or model part */
void hit_rotate_vector_s16(Obj *obj, short *vec, signed char idx)
{
    Vec3View pos;

    vec3s_to_vec3f(vec, (float *)&pos);
    if (obj->cls == OBJ_CLASS_FIGHTER && idx != -1) {
        math_mat_transform_vector(&pos, &obj->mats[obj->power_form][idx]);
    } else {
        math_mat_transform_vector(&pos, obj->mtx);
    }
    vec3f_to_vec3s((float *)&pos, vec);
}

/* Middle between two 16-bit points. */
Vec3View vec3s_midpoint_to_vec3f(short *pos_a, short *pos_b)
{
    Vec3View mid;

    mid.x = (pos_a[0] + pos_b[0]) / 2;
    mid.y = (pos_a[1] + pos_b[1]) / 2;
    mid.z = (pos_a[2] + pos_b[2]) / 2;
    return mid;
}

/* Middle between two points. */
void vec3f_midpoint(Vec3View *pos_a, Vec3View *pos_b, Vec3View *out)
{
    out->x = (pos_a->x + pos_b->x) / 2.0f;
    out->y = (pos_a->y + pos_b->y) / 2.0f;
    out->z = (pos_a->z + pos_b->z) / 2.0f;
}

/* Builds the world attack and body spheres of every object in a list */
void hit_list_build_spheres(Obj *obj)
{
    HitSph local;
    HitEntry *part;
    int i;

    for (; obj != 0; obj = obj->next) {
        hit_find_part_entry(obj, 1, obj->hit_b, 0);
        for (i = 0; i < k_hit_part_counts_by_class[obj->cls][0]; i++) {
            part = hit_find_part_entry(obj, 0, obj->hit_a, i);
            hit_get_attack_sphere_entry(obj, part->idx, &local);
            hit_offset_point_by_owner(obj, &local, ((HitRef *)part)->part);
            hit_scale_sphere_by_owner(obj, &local, ((HitRef *)part)->part);
            obj->sph[i] = local;
        }
        for (i = 1; i < k_hit_part_counts_by_class[obj->cls][1]; i++) {
            part = hit_find_part_entry(obj, 1, obj->hit_b, i);
            hit_get_attack_sphere_entry(obj, part->idx, &local);
            hit_offset_point_by_owner(obj, &local, ((HitRef *)part)->part);
            hit_scale_sphere_by_owner(obj, &local, ((HitRef *)part)->part);
            obj->body[i] = local;
        }
    }
}

/* Builds the hit spheres of the fighters and of object classes 1 and 2 */
void hit_build_all_spheres(void)
{
    hit_list_build_spheres(g_players);
    hit_list_build_spheres(g_obj_class_head[OBJ_CLASS_FIGHTER_FX]);
    hit_list_build_spheres(g_obj_class_head[OBJ_CLASS_STAGE]);
}

/* Tests that a target is not yet in the attacker's hit list */
int hit_is_new_target(Obj *obj_a, Obj *obj_b)
{
    int i;

    for (i = 0; i < obj_a->nhits; i++) {
        if (obj_a->hits[i] == obj_b) {
            return 0;
        }
    }
    return 1;
}

/* Tests one attacker against a list and records new hits */
void hit_check_attacker_vs_list(Obj *obj_a, Obj *obj_b)
{
    for (; obj_b != 0; obj_b = obj_b->next) {
        if (obj_a != obj_b && !obj_b->hit_by && !obj_b->hit_on1 &&
            (obj_a->slot == SLOT_NONE || obj_b->slot == SLOT_NONE || obj_a->slot == 3 ||
             obj_b->slot == 3 || obj_a->slot != obj_b->slot) &&
            hit_is_new_target(obj_a, obj_b) && hit_any_part_pair_overlap(obj_a, obj_b)) {
            if (obj_a->nhits < 10) {
                obj_b->hit_by = obj_a;
                obj_a->hits[obj_a->nhits++] = obj_b;
            }
        }
    }
}

/* Tests every attacking object of a list against all targets */
void hit_list_check_attacks(Obj *obj)
{
    for (; obj != 0; obj = obj->next) {
        if (obj->hit_a && !obj->hit_on0) {
            hit_check_attacker_vs_list(obj, &g_players[0]);
            hit_check_attacker_vs_list(obj, g_obj_class_head[OBJ_CLASS_FIGHTER_FX]);
            hit_check_attacker_vs_list(obj, g_obj_class_head[OBJ_CLASS_STAGE]);
        }
    }
}

/* Applies a hit according to the class of the target */
void hit_apply_pair(Obj *obj_a, Obj *obj_b)
{
    switch (obj_b->cls) {
    case OBJ_CLASS_FIGHTER:
        switch (obj_a->cls) {
        case OBJ_CLASS_FIGHTER:
        case OBJ_CLASS_FIGHTER_FX:
        case OBJ_CLASS_STAGE:
        case OBJ_CLASS_SHOT:
        case OBJ_CLASS_GIMMICK:
            hit_apply_to_player(obj_a, obj_b);
            break;
        }
        break;
    case OBJ_CLASS_FIGHTER_FX:
        switch (obj_a->cls) {
        case OBJ_CLASS_FIGHTER:
        case OBJ_CLASS_FIGHTER_FX:
        case OBJ_CLASS_STAGE:
        case OBJ_CLASS_SHOT:
        case OBJ_CLASS_GIMMICK:
            hit_apply_hitstop_only(obj_a, obj_b);
            break;
        }
        break;
    case OBJ_CLASS_STAGE:
    case OBJ_CLASS_SHOT:
    case OBJ_CLASS_GIMMICK:
        switch (obj_a->cls) {
        case OBJ_CLASS_FIGHTER:
        case OBJ_CLASS_FIGHTER_FX:
        case OBJ_CLASS_STAGE:
        case OBJ_CLASS_SHOT:
        case OBJ_CLASS_GIMMICK:
            hit_apply_hitstop_only(obj_a, obj_b);
            hit_apply_to_object(obj_a, obj_b);
            break;
        }
        break;
    }
}

/* Applies the recorded hits of every object in a list */
void hit_list_apply_hits(Obj *obj)
{
    for (; obj != 0; obj = obj->next) {
        if (obj->hit_by) {
            hit_apply_pair(obj->hit_by, obj);
        }
    }
}

/* Tests whether the body cylinders of an object and its owner are closer than a distance */
int hit_is_within_range_of_owner(float range, Obj *obj)
{
    HitCyl own_cyl;
    HitCyl opp_cyl;
    HitEntry *own_entry;
    HitEntry *opp_entry;
    Obj *own = obj;
    Obj *opp = obj->owner;
    float margin;

    own_entry = hit_find_part_entry(own, 1, own->hit_b, 0);
    opp_entry = hit_find_part_entry(opp, 1, opp->hit_b, 0);
    hit_load_part_cylinder_world(own, &own_cyl, own_entry);
    hit_load_part_cylinder_world(opp, &opp_cyl, opp_entry);
    margin = range + opp_cyl.r - DIST(own_cyl, opp_cyl);
    if (margin > 0.0f) {
        return 1;
    }
    return 0;
}

/* How far the distance to the opponent is from `range`, measured from the centre of the own body to the surface of
   the other one. */
float pl_opponent_dist_to_body_sphere(float range, Obj *obj)
{
    HitCyl own_cyl;
    HitCyl opp_cyl;
    HitEntry *own_entry;
    HitEntry *opp_entry;
    Obj *own = obj;
    Obj *opp = obj->owner;
    float dist;

    own_entry = hit_find_part_entry(own, 1, own->hit_b, 0);
    opp_entry = hit_find_part_entry(opp, 1, opp->hit_b, 0);
    hit_load_part_cylinder_world(own, &own_cyl, own_entry);
    hit_load_part_cylinder_world(opp, &opp_cyl, opp_entry);
    dist = ABS(range + opp_cyl.r - DIST(own_cyl, opp_cyl));
    return dist;
}

/* Starts a frame for a list: clears all contacts and keeps the position for hit_list_calc_displacement. */
void hit_list_save_positions(Obj *obj)
{
    for (; obj != 0; obj = obj->next) {
        obj->hit_by = 0;
        obj->hit_effect_on = 0;
        obj->ground_height = -500.0f;
        obj->delta.x = obj->pos.x;
        obj->delta.y = obj->pos.y;
        obj->delta.z = obj->pos.z;
        obj->ncontacts = 0;
        obj->contact_shape[0] = obj->contact_shape[1] = obj->contact_shape[2] =
            obj->contact_shape[3] = obj->contact_shape[4] = 0;
        obj->contact_vol[0] = obj->contact_vol[1] = obj->contact_vol[2] = obj->contact_vol[3] =
            obj->contact_vol[4] = 0;
        obj->contacts[0] = obj->contacts[1] = obj->contacts[2] = obj->contacts[3] =
            obj->contacts[4] = 0;
        obj->nwalls = 0;
        obj->wall_type[0] = obj->wall_type[1] = obj->wall_type[2] = obj->wall_type[3] =
            obj->wall_type[4] = 0;
        obj->wall_shape[0] = obj->wall_shape[1] = obj->wall_shape[2] = obj->wall_shape[3] =
            obj->wall_shape[4] = 0;
        obj->wall_vol[0] = obj->wall_vol[1] = obj->wall_vol[2] = obj->wall_vol[3] =
            obj->wall_vol[4] = 0;
    }
}

/* Turns the kept position into the way moved in this frame. */
void hit_list_calc_displacement(Obj *obj)
{
    for (; obj != 0; obj = obj->next) {
        obj->delta.x = obj->pos.x - obj->delta.x;
        obj->delta.y = obj->pos.y - obj->delta.y;
        obj->delta.z = obj->pos.z - obj->delta.z;
    }
}

/* Unpacks a box: centre and half sizes. */
void conv_s16x6_to_f32(float *dst, short *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
}

/* Converts 24 shorts (an eight-corner box) to floats */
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

/* Unpacks a cylinder: centre, radius and half height. */
void conv_s16x5_to_f32(float *dst, short *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[4] = src[4];
    dst[3] = src[3];
}

/* Unpacks a sphere: centre and radius. */
void conv_s16x4_to_f32(float *dst, short *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

/* The same once more, for the attack spheres. */
void conv_s16x4_to_f32_b(float *dst, short *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

/* Unpacks a capsule: two points and the radius. */
void conv_s16x7_to_f32(float *dst, short *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
}

/* Second copy of hit_load_box_world. */
void hit_load_box_world_dup(Obj *obj, HitBox *world, HitBox *local)
{
    math_mat_transform_point(&local->pos, obj->mtx);
    world->pos = local->pos;
    world->sx = local->sx * obj->scale.x;
    world->sy = local->sy * obj->scale.y;
    world->sz = local->sz * obj->scale.z;
}

/* Second copy of hit_load_cylinder_world. */
void hit_load_cylinder_world_dup(Obj *obj, HitCyl *world, HitCyl *local)
{
    math_mat_transform_point(&local->pos, obj->mtx);
    world->pos = local->pos;
    world->r = local->r * obj->scale.x;
    world->h = local->h * obj->scale.y;
}

/* Second copy of hit_load_sphere_world. */
void hit_load_sphere_world_dup(Obj *obj, HitSph *world, HitSph *local)
{
    math_mat_transform_point(&local->pos, obj->mtx);
    world->pos = local->pos;
    world->r = local->r * obj->scale.x;
}

/* Moves a box into the world with the matrix and the scale of its object. The box itself does not turn. */
void hit_load_box_world(Obj *obj, HitBox *world, HitBox *local)
{
    math_mat_transform_point(&local->pos, obj->mtx);
    world->pos = local->pos;
    world->sx = local->sx * obj->scale.x;
    world->sy = local->sy * obj->scale.y;
    world->sz = local->sz * obj->scale.z;
}

/* The same for a cylinder, which stays upright. */
void hit_load_cylinder_world(Obj *obj, HitCyl *world, HitCyl *local)
{
    math_mat_transform_point(&local->pos, obj->mtx);
    world->pos = local->pos;
    world->r = local->r * obj->scale.x;
    world->h = local->h * obj->scale.y;
}

/* The same for a sphere; the X scale counts. */
void hit_load_sphere_world(Obj *obj, HitSph *world, HitSph *local)
{
    math_mat_transform_point(&local->pos, obj->mtx);
    world->pos = local->pos;
    world->r = local->r * obj->scale.x;
}

/* Loads the world box of a hit part */
void hit_load_part_box_world(Obj *obj, HitBox *world, HitEntry *part)
{
    HitBox local;

    hit_get_box_entry(obj, part->idx, &local);
    hit_load_box_world(obj, world, &local);
}

/* Loads the world cylinder of a hit part */
void hit_load_part_cylinder_world(Obj *obj, HitCyl *world, HitEntry *part)
{
    HitCyl local;

    hit_get_cylinder_entry(obj, part->idx, &local);
    hit_load_cylinder_world(obj, world, &local);
}

/* Loads the world sphere of a hit part */
void hit_load_part_sphere_world(Obj *obj, HitSph *world, HitEntry *part)
{
    HitSph local;

    hit_get_sphere_entry(obj, part->idx, &local);
    hit_load_sphere_world(obj, world, &local);
}

/* Unit direction on the ground from a to b. Two equal points give a diagonal instead of a division by zero. */
void math_dir_xz_normalized(float from_x, float from_z, float to_x, float to_z, Vec3View *out)
{
    out->x = to_x - from_x;
    out->y = 0.0f;
    out->z = to_z - from_z;
    if (out->x == 0.0f && out->z == 0.0f) {
        out->x = out->z = 9.9999994e-5f;
    }
    math_vec3_normalize_fast(out);
}

/* Unit direction from `from` to `to` in space, with the same care for equal points. */
void math_dir_xyz_normalized(Vec3View *out, Vec3View from, Vec3View to)
{
    out->x = to.x - from.x;
    out->y = to.y - from.y;
    out->z = to.z - from.z;
    if (out->x == 0.0f && out->z == 0.0f && out->y == 0.0f) {
        out->x = out->z = out->y = 9.9999994e-5f;
    }
    math_vec3_normalize_fast(out);
}

/* Overlap of two height ranges, negative when there is a gap. If one range lies inside the other, it is the
   shortest way out. */
float math_interval_overlap(float top_a, float bottom_a, float top_b, float bottom_b)
{
    float overlap;
    if (top_a > top_b && bottom_b > bottom_a) {
        float top_diff = top_a - top_b;
        float bottom_diff = bottom_b - bottom_a;
        overlap = MIN(top_diff, bottom_diff) + top_b - bottom_b;
    } else if (top_a < top_b && bottom_a > bottom_b) {
        float top_diff = top_b - top_a;
        float bottom_diff = bottom_a - bottom_b;
        overlap = MIN(top_diff, bottom_diff) + top_a - bottom_a;
    } else {
        float top = (top_a >= top_b) ? top_a : top_b;
        float bottom = (bottom_b >= bottom_a) ? bottom_a : bottom_b;
        overlap = top_a - bottom_a + top_b - bottom_b - top + bottom;
    }
    return overlap;
}

/* Pushes two overlapping boxes apart along the smallest overlap */
int hit_push_apart_box_box(Obj *obj_a, Obj *obj_b, HitBox *box_a, HitBox *box_b)
{
    Vec3View overlap;

    overlap.x = box_a->sx + box_b->sx - ABSDIFF(box_a->pos.x, box_b->pos.x);
    overlap.y = box_a->sy + box_b->sy - ABSDIFF(box_a->pos.y, box_b->pos.y);
    overlap.z = box_a->sz + box_b->sz - ABSDIFF(box_a->pos.z, box_b->pos.z);
    if (overlap.x >= 0.0f && overlap.z >= 0.0f && overlap.y >= 0.0f) {
        if (obj_a->special_flag == PUSH_OFF || obj_b->special_flag == PUSH_OFF ||
            (obj_a->special_flag == PUSH_FIXED && obj_b->special_flag == PUSH_FIXED)) {
            return 1;
        }
        if (overlap.x <= overlap.y && overlap.x <= overlap.z) {
            PUSH_X(box_a, box_b)
        } else if (overlap.z < overlap.x && overlap.z < overlap.y) {
            PUSH_Z(box_a, box_b)
        } else if (overlap.y <= overlap.x && overlap.y <= overlap.z) {
            if (box_a->pos.y > box_b->pos.y) {
                if (obj_b->slide_off) {
                    if (overlap.z > overlap.x) {
                        if (overlap.x > 5.0f) {
                            overlap.x = 5.0f;
                        }
                        PUSH_X(box_a, box_b)
                    } else {
                        if (overlap.z > 5.0f) {
                            overlap.z = 5.0f;
                        }
                        PUSH_Z(box_a, box_b)
                    }
                } else if (obj_a->special_flag) {
                    obj_b->pos.y -= overlap.y;
                } else {
                    obj_a->pos.y += overlap.y;
                }
            } else {
                if (obj_a->slide_off) {
                    if (overlap.z > overlap.x) {
                        if (overlap.x > 5.0f) {
                            overlap.x = 5.0f;
                        }
                        PUSH_X(box_a, box_b)
                    } else {
                        if (overlap.z > 5.0f) {
                            overlap.z = 5.0f;
                        }
                        PUSH_Z(box_a, box_b)
                    }
                } else if (obj_b->special_flag) {
                    obj_a->pos.y -= overlap.y;
                } else {
                    obj_b->pos.y += overlap.y;
                }
            }
        }
        return 1;
    }
    return 0;
}

/* Pushes two overlapping cylinders apart */
int hit_push_apart_cylinder_cylinder(Obj *obj_a, Obj *obj_b, HitCyl *cyl_a, HitCyl *cyl_b)
{
    Vec3View dir;
    float pen, pen_y;
    float dx, dz;
    float half_a, y_a, half_b, y_b;

    pen = cyl_a->r + cyl_b->r -
          math_signed_sqrt((dx = cyl_a->pos.x - cyl_b->pos.x) * dx +
                           (dz = cyl_a->pos.z - cyl_b->pos.z) * dz);
    pen_y = math_interval_overlap(half_a + y_a, (y_a = cyl_a->pos.y) - (half_a = cyl_a->h),
                                  half_b + y_b, (y_b = cyl_b->pos.y) - (half_b = cyl_b->h));
    if (pen >= 0.0f && pen_y >= 0.0f) {
        if (obj_a->special_flag == PUSH_OFF || obj_b->special_flag == PUSH_OFF ||
            (obj_a->special_flag && obj_b->special_flag)) {
            return 1;
        }
        if (pen_y > pen) {
            math_dir_xz_normalized(cyl_b->pos.x, cyl_b->pos.z, cyl_a->pos.x, cyl_a->pos.z, &dir);
            PUSH_DIR(pen)
        } else if (cyl_a->pos.y > cyl_b->pos.y) {
            if (obj_b->slide_off) {
                math_dir_xz_normalized(cyl_b->pos.x, cyl_b->pos.z, cyl_a->pos.x, cyl_a->pos.z,
                                       &dir);
                if (pen > 5.0f) {
                    pen = 5.0f;
                }
                PUSH_DIR(pen)
            } else if (obj_a->special_flag) {
                obj_b->pos.y -= pen_y;
            } else {
                obj_a->pos.y += pen_y;
            }
        } else {
            if (obj_a->slide_off) {
                math_dir_xz_normalized(cyl_b->pos.x, cyl_b->pos.z, cyl_a->pos.x, cyl_a->pos.z,
                                       &dir);
                if (pen > 5.0f) {
                    pen = 5.0f;
                }
                PUSH_DIR(pen)
            } else if (obj_b->special_flag) {
                obj_a->pos.y -= pen_y;
            } else {
                obj_b->pos.y += pen_y;
            }
        }
        return 1;
    }
    return 0;
}

/* Pushes an overlapping box and cylinder apart */
int hit_push_apart_box_cylinder(Obj *obj_a, Obj *obj_b, HitBox *box, HitCyl *cylinder)
{
    Vec3View overlap;
    Vec3View dir;
    float half_a, y_a, half_b, y_b;

    overlap.x = box->sx + cylinder->r - ABSDIFF(box->pos.x, cylinder->pos.x);
    overlap.z = box->sz + cylinder->r - ABSDIFF(box->pos.z, cylinder->pos.z);
    overlap.y =
        math_interval_overlap(half_a + y_a, (y_a = box->pos.y) - (half_a = box->sy), half_b + y_b,
                              (y_b = cylinder->pos.y) - (half_b = cylinder->h));
    if (overlap.x >= 0.0f && overlap.z >= 0.0f && overlap.y >= 0.0f) {
        if (obj_a->special_flag == PUSH_OFF || obj_b->special_flag == PUSH_OFF ||
            (obj_a->special_flag && obj_b->special_flag)) {
            return 1;
        }
        math_dir_xz_normalized(box->pos.x, box->pos.z, cylinder->pos.x, cylinder->pos.z, &dir);
        if (overlap.x <= overlap.y && overlap.x <= overlap.z) {
            PUSH_X(box, cylinder)
        } else if (overlap.z < overlap.x && overlap.z < overlap.y) {
            PUSH_Z(box, cylinder)
        } else if (overlap.y <= overlap.x && overlap.y <= overlap.z) {
            if (box->pos.y > cylinder->pos.y) {
                if (obj_b->slide_off) {
                    if (overlap.z > overlap.x) {
                        if (overlap.x > 5.0f) {
                            overlap.x = 5.0f;
                        }
                        PUSH_BOX_DIR_X(box, cylinder)
                    } else {
                        if (overlap.z > 5.0f) {
                            overlap.z = 5.0f;
                        }
                        PUSH_BOX_DIR_Z(box, cylinder)
                    }
                } else if (obj_a->special_flag) {
                    obj_b->pos.y -= overlap.y;
                } else {
                    obj_a->pos.y += overlap.y;
                }
            } else {
                if (obj_a->slide_off) {
                    if (overlap.z > overlap.x) {
                        if (overlap.x > 5.0f) {
                            overlap.x = 5.0f;
                        }
                        PUSH_BOX_DIR_X(box, cylinder)
                    } else {
                        if (overlap.z > 5.0f) {
                            overlap.z = 5.0f;
                        }
                        PUSH_BOX_DIR_Z(box, cylinder)
                    }
                } else if (obj_b->special_flag) {
                    obj_a->pos.y -= overlap.y;
                } else {
                    obj_b->pos.y += overlap.y;
                }
            }
        }
        return 1;
    }
    return 0;
}

/* Pushes two overlapping spheres apart along the line between their centres. special_flag 1 marks an object that
   cannot be moved, 2 one that never pushes. */
int hit_push_apart_spheres(Obj *obj_a, Obj *obj_b, HitSph *sphere_a, HitSph *sphere_b)
{
    Vec3View dir;
    float pen;
    float dx, dy, dz;

    pen = sphere_a->r + sphere_b->r -
          math_signed_sqrt((dx = sphere_a->pos.x - sphere_b->pos.x) * dx +
                           (dy = sphere_a->pos.y - sphere_b->pos.y) * dy +
                           (dz = sphere_a->pos.z - sphere_b->pos.z) * dz);
    if (pen >= 0.0f) {
        if (obj_a->special_flag == PUSH_OFF || obj_b->special_flag == PUSH_OFF ||
            (obj_a->special_flag && obj_b->special_flag)) {
            return 1;
        }
        math_dir_xyz_normalized(&dir, sphere_b->pos, sphere_a->pos);
        PUSH_DIR(pen)
        return 1;
    }
    return 0;
}

/* Pushes an overlapping box and sphere apart */
int hit_push_apart_box_sphere(Obj *obj_a, Obj *obj_b, HitBox *box, HitSph *sphere)
{
    Vec3View overlap;
    Vec3View dir;

    overlap.x = box->sx + sphere->r - ABSDIFF(box->pos.x, sphere->pos.x);
    overlap.z = box->sz + sphere->r - ABSDIFF(box->pos.z, sphere->pos.z);
    overlap.y = box->sy + sphere->r - ABSDIFF(box->pos.y, sphere->pos.y);
    if (overlap.x >= 0.0f && overlap.z >= 0.0f && overlap.y >= 0.0f) {
        if (obj_a->special_flag == PUSH_OFF || obj_b->special_flag == PUSH_OFF ||
            (obj_a->special_flag && obj_b->special_flag)) {
            return 1;
        }
        math_dir_xz_normalized(box->pos.x, box->pos.z, sphere->pos.x, sphere->pos.z, &dir);
        if (overlap.x <= overlap.y && overlap.x <= overlap.z) {
            PUSH_BOX_DIR_X(box, sphere)
        } else if (overlap.z < overlap.x && overlap.z < overlap.y) {
            PUSH_BOX_DIR_Z(box, sphere)
        } else if (overlap.y <= overlap.x && overlap.y <= overlap.z) {
            if (box->pos.y > sphere->pos.y) {
                if (obj_a->special_flag) {
                    obj_b->pos.y -= overlap.y;
                } else if (obj_b->special_flag) {
                    obj_a->pos.x += -(dir.x * MIN(overlap.x, overlap.z));
                    obj_a->pos.z += -(dir.z * MIN(overlap.x, overlap.z));
                } else {
                    obj_a->pos.x += -(dir.x * MIN(overlap.x, overlap.z)) / 2.0f;
                    obj_a->pos.z += -(dir.z * MIN(overlap.x, overlap.z)) / 2.0f;
                    obj_b->pos.x += dir.x * MIN(overlap.x, overlap.z) / 2.0f;
                    obj_b->pos.z += dir.z * MIN(overlap.x, overlap.z) / 2.0f;
                }
            } else {
                if (obj_b->special_flag) {
                    obj_a->pos.y -= overlap.y;
                } else if (obj_a->slide_off) {
                    if (overlap.z > overlap.x) {
                        if (overlap.x > 5.0f) {
                            overlap.x = 5.0f;
                        }
                        PUSH_BOX_DIR_X(box, sphere)
                    } else {
                        if (overlap.z > 5.0f) {
                            overlap.z = 5.0f;
                        }
                        PUSH_BOX_DIR_Z(box, sphere)
                    }
                } else {
                    obj_b->pos.y += overlap.y;
                }
            }
        }
        return 1;
    }
    return 0;
}

/* Pushes two upright capsules apart (the name says boxes, but only a radius and a height are used). If the overlap
   is smaller on the ground than in height, they part sideways. Otherwise the upper one is lifted onto the lower
   one, or slides off its round end when it must not stand there. Objects with special_flag stay where they are and
   the other one takes the whole push. */
int hit_push_apart_boxes(Obj *obj_a, Obj *obj_b, HitBox2228 *box_a, HitBox2228 *box_b)
{
    Vec3View dir;
    Sphere sphere;
    float pen, pen_y, cap;
    float dx, dz;
    float half_b, half_a, y_a, y_b;
    float cap_dx, cap_dz, cap_dy;
    float push_dx, push_dy, push_dz;

    pen =
        box_a->r + box_b->r -
        math_signed_sqrt((dx = box_a->c.x - box_b->c.x) * dx + (dz = box_a->c.z - box_b->c.z) * dz);
    pen_y = math_interval_overlap(half_a + y_a, (y_a = box_a->c.y) - (half_a = box_a->r),
                                  y_b + half_b, (y_b = box_b->c.y) - (half_b = box_b->h));
    if (pen >= 0.0f && pen_y >= 0.0f) {
        if (obj_a->special_flag == PUSH_OFF || obj_b->special_flag == PUSH_OFF ||
            (obj_a->special_flag && obj_b->special_flag)) {
            return 1;
        }
        math_dir_xyz_normalized(&dir, box_b->c, box_a->c);
        if (pen_y > pen) {
            if (obj_a->special_flag) {
                obj_b->pos.x += -(dir.x * pen);
                obj_b->pos.z += -(dir.z * pen);
            } else if (obj_b->special_flag) {
                obj_a->pos.x += dir.x * pen;
                obj_a->pos.z += dir.z * pen;
            } else {
                obj_a->pos.x += dir.x * pen / 2.0f;
                obj_a->pos.z += dir.z * pen / 2.0f;
                obj_b->pos.x += -(dir.x * pen) / 2.0f;
                obj_b->pos.z += -(dir.z * pen) / 2.0f;
            }
        } else if (box_a->c.y > box_b->c.y) {
            sphere.c.x = box_b->c.x;
            sphere.c.y = box_b->c.y + box_b->h - box_b->r;
            sphere.c.z = box_b->c.z;
            sphere.r = box_b->r;
            cap = sphere.r + box_b->r -
                  math_signed_sqrt((cap_dx = sphere.c.x - box_b->c.x) * cap_dx +
                                   (cap_dy = sphere.c.y - box_b->c.y) * cap_dy +
                                   (cap_dz = sphere.c.z - box_b->c.z) * cap_dz);
            if (obj_a->special_flag) {
                obj_b->pos.y -= pen_y;
            } else if (obj_b->slide_off) {
                if (obj_a->special_flag) {
                    obj_b->pos.x += -(dir.x * cap);
                    obj_b->pos.z += -(dir.z * cap);
                } else if (obj_b->special_flag) {
                    obj_a->pos.x += dir.x * cap;
                    obj_a->pos.z += dir.z * cap;
                } else {
                    obj_a->pos.x += dir.x * cap / 2.0f;
                    obj_a->pos.z += dir.z * cap / 2.0f;
                    obj_b->pos.x += -(dir.x * cap) / 2.0f;
                    obj_b->pos.z += -(dir.z * cap) / 2.0f;
                }
            } else {
                obj_a->pos.y += pen_y;
            }
        } else {
            sphere.c.x = box_b->c.x;
            sphere.c.y = box_b->c.y - box_b->h + box_b->r;
            sphere.c.z = box_b->c.z;
            sphere.r = box_b->r;
            cap = sphere.r + box_b->r -
                  math_signed_sqrt((push_dx = sphere.c.x - box_b->c.x) * push_dx +
                                   (push_dy = sphere.c.y - box_b->c.y) * push_dy +
                                   (push_dz = sphere.c.z - box_b->c.z) * push_dz);
            if (obj_b->special_flag) {
                obj_a->pos.y -= pen_y;
            } else if (obj_a->special_flag) {
                obj_b->pos.x += -(dir.x * cap);
                obj_b->pos.z += -(dir.z * cap);
            } else {
                obj_a->pos.x += dir.x * cap / 2.0f;
                obj_a->pos.z += dir.z * cap / 2.0f;
                obj_b->pos.x += -(dir.x * cap) / 2.0f;
                obj_b->pos.z += -(dir.z * cap) / 2.0f;
            }
        }
        return 1;
    }
    return 0;
}

/* Tests two boxes for overlap */
int hit_boxes_overlap(Obj *obj_a, Obj *obj_b, HitBox2228 *box_a, HitBox2228 *box_b)
{
    Vec3View overlap;

    overlap.x =
        box_a->r + box_b->r -
        (box_a->c.x - box_b->c.x < 0.0f ? box_b->c.x - box_a->c.x : box_a->c.x - box_b->c.x);
    overlap.y =
        box_a->h + box_b->h -
        (box_a->c.y - box_b->c.y < 0.0f ? box_b->c.y - box_a->c.y : box_a->c.y - box_b->c.y);
    overlap.z =
        box_a->d + box_b->d -
        (box_a->c.z - box_b->c.z < 0.0f ? box_b->c.z - box_a->c.z : box_a->c.z - box_b->c.z);
    return !(overlap.x < 0.0f) && !(overlap.z < 0.0f) && !(overlap.y < 0.0f);
}

/* Tests two upright cylinders for overlap. */
int hit_cylinders_overlap(int unused1, int unused2, CylinderVolume *cylinder_a,
                          CylinderVolume *cylinder_b)
{
    float depth, height;

    depth = cylinder_a->radius + cylinder_b->radius -
            math_signed_sqrt((cylinder_a->centre.x - cylinder_b->centre.x) *
                                 (cylinder_a->centre.x - cylinder_b->centre.x) +
                             (cylinder_a->centre.z - cylinder_b->centre.z) *
                                 (cylinder_a->centre.z - cylinder_b->centre.z));
    height = math_interval_overlap(
        cylinder_a->centre.y + cylinder_a->height, cylinder_a->centre.y - cylinder_a->height,
        cylinder_b->centre.y + cylinder_b->height, cylinder_b->centre.y - cylinder_b->height);
    if (!(depth < 0.0f || height < 0.0f)) {
        return 1;
    }
    return 0;
}

/* Tests a box and a cylinder for overlap */
int hit_box_cylinder_overlap(int unused1, int unused2, BoxVolume2634 *box, CylinderVolume *cylinder)
{
    Vec3View overlap;

    overlap.x = box->half.x + cylinder->radius - ABS(box->centre.x - cylinder->centre.x);
    overlap.z = box->half.z + cylinder->radius - ABS(box->centre.z - cylinder->centre.z);
    overlap.y = math_interval_overlap(box->centre.y + box->half.y, box->centre.y - box->half.y,
                                      cylinder->centre.y + cylinder->height,
                                      cylinder->centre.y - cylinder->height);
    if (!(overlap.x < 0.0f) && !(overlap.z < 0.0f) && !(overlap.y < 0.0f)) {
        return 1;
    }
    return 0;
}

/* Tests two spheres for overlap */
int hit_spheres_overlap(int unused1, int unused2, SphereVolume *sphere_a, SphereVolume *sphere_b)
{
    float depth;

    depth =
        sphere_a->radius + sphere_b->radius -
        math_signed_sqrt(
            (sphere_a->centre.x - sphere_b->centre.x) * (sphere_a->centre.x - sphere_b->centre.x) +
            (sphere_a->centre.y - sphere_b->centre.y) * (sphere_a->centre.y - sphere_b->centre.y) +
            (sphere_a->centre.z - sphere_b->centre.z) * (sphere_a->centre.z - sphere_b->centre.z));
    if (!(0.0f > depth)) {
        return 1;
    }
    return 0;
}

/* Tests a box and a sphere for overlap */
int hit_box_sphere_overlap(int unused1, int unused2, BoxVolume2634 *box, SphereVolume *sphere)
{
    Vec3View overlap;

    overlap.x = box->half.x + sphere->radius - ABS(box->centre.x - sphere->centre.x);
    overlap.z = box->half.z + sphere->radius - ABS(box->centre.z - sphere->centre.z);
    overlap.y = box->half.y + sphere->radius - ABS(box->centre.y - sphere->centre.y);
    if (!(overlap.x < 0.0f) && !(overlap.z < 0.0f) && !(overlap.y < 0.0f)) {
        return 1;
    }
    return 0;
}

/* Tests a sphere and a cylinder for overlap */
int hit_sphere_cylinder_overlap(int unused1, int unused2, SphereVolume *sphere,
                                CylinderVolume *cylinder)
{
    float depth, height;

    depth = sphere->radius + cylinder->radius -
            math_signed_sqrt(
                (sphere->centre.x - cylinder->centre.x) * (sphere->centre.x - cylinder->centre.x) +
                (sphere->centre.z - cylinder->centre.z) * (sphere->centre.z - cylinder->centre.z));
    height = math_interval_overlap(
        sphere->centre.y + sphere->radius, sphere->centre.y - sphere->radius,
        cylinder->centre.y + cylinder->height, cylinder->centre.y - cylinder->height);
    if (!(depth < 0.0f || height < 0.0f)) {
        return 1;
    }
    return 0;
}

/* Finds an entry of the hit tables: set 0 holds the attack spheres, set 1 the body. Each fighter and its
   projectiles have their own tables, stage objects share table 4. */
HitEntry *hit_find_part_entry(Obj *obj, signed char set, unsigned char part, int index)
{
    int table = 0;

    switch (obj->cls) {
    case OBJ_CLASS_FIGHTER:
        table = (obj->slot >= 2 ? obj->slot - 2 : obj->slot) * 2;
        break;
    case OBJ_CLASS_FIGHTER_FX:
        table = (obj->slot >= 2 ? obj->slot - 2 : obj->slot) * 2 + 1;
        break;
    case OBJ_CLASS_STAGE:
    case OBJ_CLASS_SHOT:
    case OBJ_CLASS_GIMMICK:
        table = 4;
        break;
    }
    return (HitEntry *)(g_hit_table_desc[table][set] +
                        part * k_hit_part_counts_by_class[obj->cls][set] + index);
}

/* Reads an attack sphere from the hit table of an object */
void hit_get_attack_sphere_entry(Obj *obj, unsigned short index, void *out)
{
    Entry8 entry;
    int table = 0;

    switch (obj->cls) {
    case OBJ_CLASS_FIGHTER:
        table = (obj->slot >= 2 ? obj->slot - 2 : obj->slot) * 2;
        break;
    case OBJ_CLASS_FIGHTER_FX:
        table = (obj->slot >= 2 ? obj->slot - 2 : obj->slot) * 2 + 1;
        break;
    case OBJ_CLASS_STAGE:
    case OBJ_CLASS_SHOT:
    case OBJ_CLASS_GIMMICK:
        table = 4;
        break;
    }
    entry = ((Entry8 *)g_hit_table_desc[table][2])[index];
    conv_s16x4_to_f32_b((float *)out, entry.v);
}

/* Reads a two-point capsule from the hit table of an object */
void hit_get_capsule_entry(Obj *obj, unsigned short index, void *out)
{
    Entry14 entry;
    int table = 0;

    switch (obj->cls) {
    case OBJ_CLASS_FIGHTER:
        table = (obj->slot >= 2 ? obj->slot - 2 : obj->slot) * 2;
        break;
    case OBJ_CLASS_FIGHTER_FX:
        table = (obj->slot >= 2 ? obj->slot - 2 : obj->slot) * 2 + 1;
        break;
    case OBJ_CLASS_STAGE:
    case OBJ_CLASS_SHOT:
    case OBJ_CLASS_GIMMICK:
        table = 4;
        break;
    }
    entry = ((Entry14 *)g_hit_table_desc[table][3])[index];
    conv_s16x7_to_f32((float *)out, entry.v);
}

/* Reads an eight-corner box from the hit table of an object */
void hit_get_corner_box_entry(Obj *obj, unsigned short index, void *out)
{
    Entry48 entry;
    int table = 0;

    switch (obj->cls) {
    case OBJ_CLASS_FIGHTER:
        table = (obj->slot >= 2 ? obj->slot - 2 : obj->slot) * 2;
        break;
    case OBJ_CLASS_FIGHTER_FX:
        table = (obj->slot >= 2 ? obj->slot - 2 : obj->slot) * 2 + 1;
        break;
    case OBJ_CLASS_STAGE:
    case OBJ_CLASS_SHOT:
    case OBJ_CLASS_GIMMICK:
        table = 4;
        break;
    }
    entry = ((Entry48 *)g_hit_table_desc[table][4])[index];
    conv_s16x24_to_f32((BoxF *)out, (BoxS *)&entry);
}

/* Reads a body sphere from the hit table of an object. */
Entry8 *hit_get_sphere_entry(Obj *obj, unsigned short index, void *out)
{
    Entry8 entry;
    Entry8 *source;
    int table = 0;

    switch (obj->cls) {
    case OBJ_CLASS_FIGHTER:
        table = (obj->slot >= 2 ? obj->slot - 2 : obj->slot) * 2;
        break;
    case OBJ_CLASS_FIGHTER_FX:
        table = (obj->slot >= 2 ? obj->slot - 2 : obj->slot) * 2 + 1;
        break;
    case OBJ_CLASS_STAGE:
    case OBJ_CLASS_SHOT:
    case OBJ_CLASS_GIMMICK:
        table = 4;
        break;
    }
    source = &((Entry8 *)g_hit_table_desc[table][3])[index];
    entry = *source;
    conv_s16x4_to_f32((float *)out, entry.v);
    return source;
}

/* Reads a body cylinder. */
Entry10 *hit_get_cylinder_entry(Obj *obj, unsigned short index, void *out)
{
    Entry10 entry;
    Entry10 *source;
    int table = 0;

    switch (obj->cls) {
    case OBJ_CLASS_FIGHTER:
        table = (obj->slot >= 2 ? obj->slot - 2 : obj->slot) * 2;
        break;
    case OBJ_CLASS_FIGHTER_FX:
        table = (obj->slot >= 2 ? obj->slot - 2 : obj->slot) * 2 + 1;
        break;
    case OBJ_CLASS_STAGE:
    case OBJ_CLASS_SHOT:
    case OBJ_CLASS_GIMMICK:
        table = 4;
        break;
    }
    source = &((Entry10 *)g_hit_table_desc[table][4])[index];
    entry = *source;
    conv_s16x5_to_f32((float *)out, entry.v);
    return source;
}

/* Reads a body box. */
Entry12 *hit_get_box_entry(Obj *obj, unsigned short index, void *out)
{
    Entry12 entry;
    Entry12 *source;
    int table = 0;

    switch (obj->cls) {
    case OBJ_CLASS_FIGHTER:
        table = (obj->slot >= 2 ? obj->slot - 2 : obj->slot) * 2;
        break;
    case OBJ_CLASS_FIGHTER_FX:
        table = (obj->slot >= 2 ? obj->slot - 2 : obj->slot) * 2 + 1;
        break;
    case OBJ_CLASS_STAGE:
    case OBJ_CLASS_SHOT:
    case OBJ_CLASS_GIMMICK:
        table = 4;
        break;
    }
    source = &((Entry12 *)g_hit_table_desc[table][5])[index];
    entry = *source;
    conv_s16x6_to_f32((float *)out, entry.v);
    return source;
}

/* Moves a point into the world: with the joint `part` of a fighter, or with the object matrix. */
void hit_offset_point_by_owner(Obj *obj, void *vec, signed char part)
{
    Vec3View offset;

    if (obj->cls == OBJ_CLASS_FIGHTER && part != -1) {
        math_mat_get_translate(&obj->mats[obj->power_form][part], &offset);
        math_mat_transform_vector(vec, &obj->mats[obj->power_form][part]);
    } else {
        math_mat_get_translate(obj->mtx, &offset);
        math_mat_transform_vector(vec, obj->mtx);
    }
    ((Vec3View *)vec)->x += offset.x;
    ((Vec3View *)vec)->y += offset.y;
    ((Vec3View *)vec)->z += offset.z;
}

/* Returns the scale of a fighter model part */
float hit_get_part_scale(Obj *obj, signed char part)
{
    float scale;

    if (obj->cls == OBJ_CLASS_FIGHTER) {
        scale = math_signed_sqrt(
            obj->mats[obj->power_form][part].m[0] * obj->mats[obj->power_form][part].m[0] +
            obj->mats[obj->power_form][part].m[1] * obj->mats[obj->power_form][part].m[1] +
            obj->mats[obj->power_form][part].m[2] * obj->mats[obj->power_form][part].m[2]);
    } else {
        scale = 1.0f;
    }
    return scale;
}

/* Scales a sphere radius by the part or object scale */
void hit_scale_sphere_by_owner(Obj *obj, void *vol, signed char part)
{
    if (obj->cls == OBJ_CLASS_FIGHTER) {
        if (part != -1) {
            ((SphereVolume *)vol)->radius *= hit_get_part_scale(obj, part);
        }
    } else {
        ((SphereVolume *)vol)->radius *= obj->scale.x;
    }
}

/* Tests two part spheres and returns the contact point */
int hit_calc_sphere_contact_point(Obj *obj_a, Obj *obj_b, HitRef *part_a, HitRef *part_b,
                                  Vec3View *out)
{
    SphereVolume sphere_a;
    SphereVolume sphere_b;
    Vec3View dir;
    float dx, dy, dz;
    float depth;

    hit_get_attack_sphere_entry(obj_a, part_a->index, &sphere_a);
    hit_get_attack_sphere_entry(obj_b, part_b->index, &sphere_b);
    hit_offset_point_by_owner(obj_a, &sphere_a.centre, part_a->part);
    hit_offset_point_by_owner(obj_b, &sphere_b.centre, part_b->part);
    hit_scale_sphere_by_owner(obj_a, &sphere_a, part_a->part);
    hit_scale_sphere_by_owner(obj_b, &sphere_b, part_b->part);
    if (sphere_a.radius != 0.0f && sphere_b.radius != 0.0f) {
        depth = sphere_a.radius + sphere_b.radius -
                math_signed_sqrt((dx = sphere_a.centre.x - sphere_b.centre.x) * dx +
                                 (dy = sphere_a.centre.y - sphere_b.centre.y) * dy +
                                 (dz = sphere_a.centre.z - sphere_b.centre.z) * dz);
        if (depth > 0.0f) {
            dir.x = sphere_b.centre.x - sphere_a.centre.x;
            dir.y = sphere_b.centre.y - sphere_a.centre.y;
            dir.z = sphere_b.centre.z - sphere_a.centre.z;
            if (dir.x == 0.0f && dir.z == 0.0f) {
                dir.x = dir.z = 0.0001f;
            }
            math_vec3_normalize_fast(&dir);
            out->x = sphere_a.centre.x + (sphere_a.radius - depth / 2.0f) * dir.x;
            out->y = sphere_a.centre.y + (sphere_a.radius - depth / 2.0f) * dir.y;
            out->z = sphere_a.centre.z + (sphere_a.radius - depth / 2.0f) * dir.z;
            return 1;
        }
    }
    return 0;
}

/* Transforms a sphere and an eight-corner box but always returns no hit */
int hit_test_sphere_corner_box_unused(Obj *obj_a, Obj *obj_b, HitRef *part_a, HitRef *part_b)
{
    SphereVolume sphere;
    BoxVolume box;

    hit_get_attack_sphere_entry(obj_a, part_a->index, &sphere);
    hit_get_corner_box_entry(obj_b, part_b->index, &box);
    hit_offset_point_by_owner(obj_a, &sphere.centre, part_a->part);
    hit_offset_point_by_owner(obj_b, &box.p0, part_b->part);
    hit_offset_point_by_owner(obj_b, &box.p1, part_b->part);
    hit_offset_point_by_owner(obj_b, &box.p2, part_b->part);
    hit_offset_point_by_owner(obj_b, &box.p3, part_b->part);
    hit_offset_point_by_owner(obj_b, &box.p4, part_b->part);
    hit_offset_point_by_owner(obj_b, &box.p5, part_b->part);
    hit_offset_point_by_owner(obj_b, &box.p6, part_b->part);
    hit_offset_point_by_owner(obj_b, &box.p7, part_b->part);
    return 0;
}

/* Transforms a sphere and a capsule but always returns no hit */
int hit_test_sphere_capsule_unused(Obj *obj_a, Obj *obj_b, HitRef *part_a, HitRef *part_b)
{
    SphereVolume sphere;
    CapsuleVolume capsule;

    hit_get_attack_sphere_entry(obj_a, part_a->index, &sphere);
    hit_get_capsule_entry(obj_b, part_b->index, &capsule);
    hit_offset_point_by_owner(obj_a, &sphere.centre, part_a->part);
    hit_offset_point_by_owner(obj_b, &capsule.p0, part_b->part);
    hit_offset_point_by_owner(obj_b, &capsule.p1, part_b->part);
    return 0;
}

/* Transforms two eight-corner boxes but always returns no hit */
int hit_test_corner_boxes_unused(Obj *obj_a, Obj *obj_b, HitRef *part_a, HitRef *part_b)
{
    BoxVolume box_a;
    BoxVolume box_b;

    hit_get_corner_box_entry(obj_a, part_a->index, &box_a);
    hit_get_corner_box_entry(obj_b, part_b->index, &box_b);
    hit_offset_point_by_owner(obj_a, &box_a.p0, part_a->part);
    hit_offset_point_by_owner(obj_a, &box_a.p1, part_a->part);
    hit_offset_point_by_owner(obj_a, &box_a.p2, part_a->part);
    hit_offset_point_by_owner(obj_a, &box_a.p3, part_a->part);
    hit_offset_point_by_owner(obj_a, &box_a.p4, part_a->part);
    hit_offset_point_by_owner(obj_a, &box_a.p5, part_a->part);
    hit_offset_point_by_owner(obj_a, &box_a.p6, part_a->part);
    hit_offset_point_by_owner(obj_a, &box_a.p7, part_a->part);
    hit_offset_point_by_owner(obj_b, &box_b.p0, part_b->part);
    hit_offset_point_by_owner(obj_b, &box_b.p1, part_b->part);
    hit_offset_point_by_owner(obj_b, &box_b.p2, part_b->part);
    hit_offset_point_by_owner(obj_b, &box_b.p3, part_b->part);
    hit_offset_point_by_owner(obj_b, &box_b.p4, part_b->part);
    hit_offset_point_by_owner(obj_b, &box_b.p5, part_b->part);
    hit_offset_point_by_owner(obj_b, &box_b.p6, part_b->part);
    hit_offset_point_by_owner(obj_b, &box_b.p7, part_b->part);
    return 0;
}

/* Transforms an eight-corner box and a capsule but always returns no hit */
int hit_test_corner_box_capsule_unused(Obj *obj_a, Obj *obj_b, HitRef *part_a, HitRef *part_b)
{
    BoxVolume box;
    CapsuleVolume capsule;

    hit_get_corner_box_entry(obj_a, part_a->index, &box);
    hit_get_capsule_entry(obj_b, part_b->index, &capsule);
    hit_offset_point_by_owner(obj_a, &box.p0, part_a->part);
    hit_offset_point_by_owner(obj_a, &box.p1, part_a->part);
    hit_offset_point_by_owner(obj_a, &box.p2, part_a->part);
    hit_offset_point_by_owner(obj_a, &box.p3, part_a->part);
    hit_offset_point_by_owner(obj_a, &box.p4, part_a->part);
    hit_offset_point_by_owner(obj_a, &box.p5, part_a->part);
    hit_offset_point_by_owner(obj_a, &box.p6, part_a->part);
    hit_offset_point_by_owner(obj_a, &box.p7, part_a->part);
    hit_offset_point_by_owner(obj_b, &capsule.p0, part_b->part);
    hit_offset_point_by_owner(obj_b, &capsule.p1, part_b->part);
    return 0;
}

/* Transforms two capsules but always returns no hit */
int hit_test_capsules_unused(Obj *obj_a, Obj *obj_b, HitRef *part_a, HitRef *part_b)
{
    CapsuleVolume capsule_a;
    CapsuleVolume capsule_b;

    hit_get_capsule_entry(obj_a, part_a->index, &capsule_a);
    hit_get_capsule_entry(obj_b, part_b->index, &capsule_b);
    hit_offset_point_by_owner(obj_a, &capsule_a.p0, part_a->part);
    hit_offset_point_by_owner(obj_a, &capsule_a.p1, part_a->part);
    hit_offset_point_by_owner(obj_b, &capsule_b.p0, part_b->part);
    hit_offset_point_by_owner(obj_b, &capsule_b.p1, part_b->part);
    return 0;
}

/* Tests an attack sphere against a body sphere. On a hit, `out` becomes the middle of the overlap. */
int hit_part_pair_overlap(SphereVolume *sphere_a, SphereVolume *sphere_b, Vec3View *out)
{
    Vec3View dir;
    float dx, dy, dz;
    float depth;

    if (sphere_a->radius != 0.0f && sphere_b->radius != 0.0f) {
        depth = sphere_a->radius + sphere_b->radius -
                math_signed_sqrt((dx = sphere_a->centre.x - sphere_b->centre.x) * dx +
                                 (dy = sphere_a->centre.y - sphere_b->centre.y) * dy +
                                 (dz = sphere_a->centre.z - sphere_b->centre.z) * dz);
        if (depth > 0.0f) {
            dir.x = sphere_b->centre.x - sphere_a->centre.x;
            dir.y = sphere_b->centre.y - sphere_a->centre.y;
            dir.z = sphere_b->centre.z - sphere_a->centre.z;
            if (dir.x == 0.0f && dir.z == 0.0f) {
                dir.x = dir.z = 0.0001f;
            }
            math_vec3_normalize_fast(&dir);
            out->x = sphere_a->centre.x + (sphere_a->radius - depth / 2.0f) * dir.x;
            out->y = sphere_a->centre.y + (sphere_a->radius - depth / 2.0f) * dir.y;
            out->z = sphere_a->centre.z + (sphere_a->radius - depth / 2.0f) * dir.z;
            return 1;
        }
    }
    return 0;
}

/* Tests all attack spheres of `obj_a` against the body spheres of `obj_b`, and stores where the first pair touches. Body
   part 0 is the volume for pushing and is left out. */
int hit_any_part_pair_overlap(Obj *obj_a, Obj *obj_b)
{
    int i, j;
    float unused[8];

    for (i = 0; i < k_hit_part_counts_by_class[obj_a->cls][0]; i++) {
        for (j = 1; j < k_hit_part_counts_by_class[obj_b->cls][1]; j++) {
            if (hit_part_pair_overlap((SphereVolume *)&obj_a->sph[i],
                                      (SphereVolume *)&obj_b->body[j], &obj_b->hit_pos))
                return 1;
        }
    }
    return 0;
}

/* Loads the world body cylinder of an object */
void hit_get_body_cylinder_world(Obj *obj, void *arg)
{
    hit_load_part_cylinder_world(obj, (HitCyl *)arg, hit_find_part_entry(obj, 1, obj->hit_b, 0));
}

/* Second version of hit_get_body_cylinder_world that converts in place */
void hit_get_body_cylinder_world_direct(Obj *obj, void *out)
{
    HitRef *ref;

    ref = (HitRef *)hit_find_part_entry(obj, 1, obj->hit_b, 0);
    hit_get_cylinder_entry(obj, ref->index, out);
    hit_load_cylinder_world_dup(obj, (HitCyl *)out, (HitCyl *)out);
}

/* Loads the body volume of an object and returns its shape. */
signed char hit_build_part_shape(Obj *obj, void *arg)
{
    SphereVolume sphere;
    BoxShape box;
    CylinderVolume cylinder;
    HitRef *ref;

    ref = (HitRef *)hit_find_part_entry(obj, 1, obj->hit_b, 0);
    switch (ref->type & 15) {
    case SHAPE_SPHERE:
        hit_get_sphere_entry(obj, ref->index, &sphere);
        hit_load_sphere_world(obj, (HitSph *)arg, (HitSph *)&sphere);
        break;
    case SHAPE_CYLINDER:
        hit_get_cylinder_entry(obj, ref->index, &cylinder);
        hit_load_cylinder_world(obj, (HitCyl *)arg, (HitCyl *)&cylinder);
        break;
    case SHAPE_BOX:
        hit_get_box_entry(obj, ref->index, &box);
        hit_load_box_world(obj, (HitBox *)arg, (HitBox *)&box);
        break;
    }
    return ref->type & 15;
}

/* Contact side of two spheres (always 8, radial) */
int hit_side_sphere_sphere(void)
{
    return 8;
}

/* Contact side of a sphere against a cylinder */
int hit_side_sphere_cylinder(SphereVolume *sphere, CylinderVolume *cylinder)
{
    float dx, dz;
    float depth;
    float overlap_y;
    int result;

    depth = sphere->radius + cylinder->radius -
            math_signed_sqrt((dx = sphere->centre.x - cylinder->centre.x) * dx +
                             (dz = sphere->centre.z - cylinder->centre.z) * dz);
    overlap_y = math_interval_overlap(
        sphere->centre.y + sphere->radius, sphere->centre.y - sphere->radius,
        cylinder->centre.y + cylinder->height, cylinder->centre.y - cylinder->height);
    if (overlap_y > depth) {
        result = 8;
    } else {
        result = sphere->centre.y < cylinder->centre.y ? 3 : 2;
    }
    return result;
}

/* Contact side of a sphere against a box */
int hit_side_sphere_box(HitBox3680 *sphere, HitBox3680 *box)
{
    Vec3View overlap;
    int side;

    overlap.x = sphere->w + box->w - ABS(sphere->x - box->x);
    overlap.z = sphere->w + box->d - ABS(sphere->z - box->z);
    overlap.y = sphere->w + box->h - ABS(sphere->y - box->y);
    if (overlap.x <= overlap.y && overlap.x <= overlap.z) {
        side = sphere->x < box->x ? 5 : 7;
    } else if (overlap.x > overlap.z && overlap.y > overlap.z) {
        side = sphere->z < box->z ? 4 : 6;
    } else {
        side = sphere->y < box->y ? 3 : 2;
    }
    return side;
}

/* Contact side of a cylinder against a sphere */
int hit_side_cylinder_sphere(CylinderVolume *cylinder, SphereVolume *sphere)
{
    float dx, dz;
    float depth;
    float overlap_y;
    int result;

    depth = cylinder->radius + sphere->radius -
            math_signed_sqrt((dx = cylinder->centre.x - sphere->centre.x) * dx +
                             (dz = cylinder->centre.z - sphere->centre.z) * dz);
    overlap_y = math_interval_overlap(
        sphere->centre.y + sphere->radius, sphere->centre.y - sphere->radius,
        cylinder->centre.y + cylinder->height, cylinder->centre.y - cylinder->height);
    if (overlap_y > depth) {
        result = 8;
    } else {
        result = cylinder->centre.y < sphere->centre.y ? 3 : 2;
    }
    return result;
}

/* Contact side of two cylinders */
int hit_side_cylinder_cylinder(CylinderVolume *cylinder_a, CylinderVolume *cylinder_b)
{
    float depth, height;
    int res;

    depth = cylinder_a->radius + cylinder_b->radius -
            math_signed_sqrt((cylinder_a->centre.x - cylinder_b->centre.x) *
                                 (cylinder_a->centre.x - cylinder_b->centre.x) +
                             (cylinder_a->centre.z - cylinder_b->centre.z) *
                                 (cylinder_a->centre.z - cylinder_b->centre.z));
    height = math_interval_overlap(
        cylinder_a->centre.y + cylinder_a->height, cylinder_a->centre.y - cylinder_a->height,
        cylinder_b->centre.y + cylinder_b->height, cylinder_b->centre.y - cylinder_b->height);
    if (height > depth) {
        res = 8;
    } else {
        res = (cylinder_a->centre.y < cylinder_b->centre.y) ? 3 : 2;
    }
    return res;
}

/* Contact side of a cylinder against a box */
int hit_side_cylinder_box(CylinderVolume *cylinder, BoxVolume_2 *box)
{
    Vec3View overlap;
    int res;

    overlap.x = box->half.x + cylinder->radius - ABS(cylinder->centre.x - box->centre.x);
    overlap.z = box->half.z + cylinder->radius - ABS(cylinder->centre.z - box->centre.z);
    overlap.y = math_interval_overlap(box->centre.y + box->half.y, box->centre.y - box->half.y,
                                      cylinder->centre.y + cylinder->height,
                                      cylinder->centre.y - cylinder->height);
    if (overlap.x <= overlap.y && overlap.x <= overlap.z) {
        res = (cylinder->centre.x < box->centre.x) ? 5 : 7;
    } else if (overlap.z < overlap.x && overlap.z < overlap.y) {
        res = (cylinder->centre.z < box->centre.z) ? 4 : 6;
    } else {
        res = (cylinder->centre.y < box->centre.y) ? 3 : 2;
    }
    return res;
}

/* Contact side of a box against a sphere */
int hit_side_box_sphere(BoxVolume_2 *box, SphereVolume *sphere)
{
    Vec3View overlap;
    int res;

    overlap.x = box->half.x + sphere->radius - ABS(box->centre.x - sphere->centre.x);
    overlap.z = box->half.z + sphere->radius - ABS(box->centre.z - sphere->centre.z);
    overlap.y = box->half.y + sphere->radius - ABS(box->centre.y - sphere->centre.y);
    if (overlap.y <= overlap.x && overlap.y <= overlap.z) {
        res = (box->centre.y < sphere->centre.y) ? 3 : 2;
    } else {
        res = 8;
    }
    return res;
}

/* Contact side of a box against a cylinder */
int hit_side_box_cylinder(BoxVolume_2 *box, CylinderVolume *cylinder)
{
    Vec3View overlap;
    int res;

    overlap.x = box->half.x + cylinder->radius - ABS(box->centre.x - cylinder->centre.x);
    overlap.z = box->half.z + cylinder->radius - ABS(box->centre.z - cylinder->centre.z);
    overlap.y = math_interval_overlap(box->centre.y + box->half.y, box->centre.y - box->half.y,
                                      cylinder->centre.y + cylinder->height,
                                      cylinder->centre.y - cylinder->height);
    if (overlap.y <= overlap.x && overlap.y <= overlap.z) {
        res = (box->centre.y < cylinder->centre.y) ? 3 : 2;
    } else {
        res = 8;
    }
    return res;
}

/* Contact side of two boxes */
int hit_side_box_box(BoxVolume_2 *box_a, BoxVolume_2 *box_b)
{
    Vec3View overlap;
    int res;

    overlap.x = box_a->half.x + box_b->half.x - ABS(box_a->centre.x - box_b->centre.x);
    overlap.y = box_a->half.y + box_b->half.y - ABS(box_a->centre.y - box_b->centre.y);
    overlap.z = box_a->half.z + box_b->half.z - ABS(box_a->centre.z - box_b->centre.z);
    if (overlap.x <= overlap.y && overlap.x <= overlap.z) {
        res = (box_a->centre.x < box_b->centre.x) ? 5 : 7;
    } else if (overlap.z < overlap.x && overlap.z < overlap.y) {
        res = (box_a->centre.z < box_b->centre.z) ? 4 : 6;
    } else {
        res = (box_a->centre.y < box_b->centre.y) ? 3 : 2;
    }
    return res;
}

/* Raises the ground height of an object to the top of a box below it */
int hit_update_ground_from_box(Obj_3 *obj, HitBox_3 *box)
{
    if (box->pos.x - box->half.x > obj->pos.x || obj->pos.x > box->pos.x + box->half.x ||
        box->pos.z - box->half.z > obj->pos.z || obj->pos.z > box->pos.z + box->half.z)
        return 0;
    if (!(box->pos.y + box->half.y > obj->pos.y + 1.0f) && HIT_TOP_LIVE(box) > obj->ground) {
        obj->ground = box->pos.y + box->half.y;
        return 1;
    }
    return 0;
}

/* Raises the ground height of an object to the top of a cylinder below it */
int hit_update_ground_from_cylinder(Obj_3 *obj, HitBox_3 *cylinder)
{
    float dx, dz, depth;

    depth = cylinder->half.x - math_signed_sqrt((dx = cylinder->pos.x - obj->pos.x) * dx +
                                                (dz = cylinder->pos.z - obj->pos.z) * dz);
    if (!(depth < 0.0f) && !(cylinder->pos.y + cylinder->half.y > obj->pos.y + 1.0f) &&
        HIT_TOP_LIVE(cylinder) > obj->ground) {
        obj->ground = cylinder->pos.y + cylinder->half.y;
        return 1;
    }
    return 0;
}

/* Raises the ground height of an object to the top of a sphere below it */
int hit_update_ground_from_sphere(Obj *obj, Sphere *sphere)
{
    float depth;

    depth = sphere->r - math_signed_sqrt((sphere->c.x - obj->pos.x) * (sphere->c.x - obj->pos.x) +
                                         (sphere->c.z - obj->pos.z) * (sphere->c.z - obj->pos.z));
    if (!(depth < 0.0f) && !(sphere->c.y + sphere->r > obj->pos.y + 1.0f) &&
        sphere->c.y + sphere->r > obj->ground_height) {
        obj->ground_height = sphere->c.y + sphere->r;
        return 1;
    }
    return 0;
}

/* Draws the collision boxes, cylinders and spheres of the stage */
void hit_debug_draw_stage_shapes(void)
{
    Sphere sphere;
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
        sphere = k_stage_sphere_volumes[g_game_state.stage][i];
        hit_debug_draw_sphere(&sphere.c, sphere.r, 1.0f, 0.0f, 1.0f);
    }
}

/* Draws a marker sprite at a position */
void hit_debug_draw_point_marker(Vec3View *pos)
{
    Sprite sprite;

    sprite.f28 = 0;
    sprite.f34 = 10;
    sprite.f2c = 1.0f;
    sprite.head = k_debug_point_marker_sprite;
    sprite.sx = 10.0f;
    sprite.sy = 10.0f;
    sprite.pos = *pos;
    ui_sprite_queue_add(&sprite, g_res_cockpit, 3, 0, 0, 2);
}

/* Draws the active shapes of an object: attack spheres in red, the body volume in blue and the body spheres that
   can be hit. hit_on0 to hit_on2 are switches where 0 means on. */
void hit_debug_draw_object_parts(Obj *obj)
{
    Sphere body;
    Box box;
    Cyl cyl;
    Sphere attack;
    HitRef *part;
    int i;

    hit_debug_draw_point_marker(&obj->pos);
    if (obj->hit_on0 == 0) {
        for (i = 0; i < k_hit_part_counts_by_class[obj->cls][0]; i++) {
            part = (HitRef *)hit_find_part_entry(obj, 0, obj->hit_a, i);
            switch (part->type) {
            case SHAPE_SPHERE:
                hit_get_attack_sphere_entry(obj, part->index, &attack);
                hit_offset_point_by_owner(obj, &attack, part->part);
                hit_scale_sphere_by_owner(obj, &attack, part->part);
                hit_debug_draw_sphere(&attack.c, attack.r, 1.0f, 0.0f, 0.0f);
                break;
            case SHAPE_CYLINDER:
                break;
            case SHAPE_BOX:
                break;
            }
        }
    }
    for (i = 0; i < k_hit_part_counts_by_class[obj->cls][1]; i++) {
        part = (HitRef *)hit_find_part_entry(obj, 1, obj->hit_b, i);
        if (i == 0) {
            if (obj->hit_on2 == 0) {
                switch (part->type & 15) {
                case SHAPE_SPHERE:
                    hit_load_part_sphere_world(obj, (HitSph *)&body, (HitEntry *)part);
                    hit_debug_draw_sphere(&body.c, body.r, 0.0f, 0.0f, 1.0f);
                    break;
                case SHAPE_CYLINDER:
                    hit_load_part_cylinder_world(obj, (HitCyl *)&cyl, (HitEntry *)part);
                    hit_debug_draw_cylinder(&cyl.c, cyl.h, cyl.r, 0.0f, 0.0f, 1.0f);
                    break;
                case SHAPE_BOX:
                    hit_load_part_box_world(obj, (HitBox *)&box, (HitEntry *)part);
                    hit_debug_draw_box(&box.c, &box.half, 0.0f, 0.0f, 1.0f);
                    break;
                }
            }
        } else if (obj->hit_on1 == 0) {
            switch (part->type) {
            case SHAPE_SPHERE:
                hit_get_attack_sphere_entry(obj, part->index, &attack);
                hit_offset_point_by_owner(obj, &attack, part->part);
                hit_scale_sphere_by_owner(obj, &attack, part->part);
                hit_debug_draw_sphere(&attack.c, attack.r, 0.0f, 1.0f, 0.0f);
                break;
            case SHAPE_CYLINDER:
                break;
            case SHAPE_BOX:
                break;
            }
        }
    }
}

/* Draws the hit parts of an object for two given part sets */
void hit_debug_draw_part_sets(Obj *obj, char attack_set, char body_set)
{
    Sphere body;
    Box box;
    Cyl cyl;
    Sphere attack;
    HitRef *part;
    int i;

    hit_debug_draw_point_marker(&obj->pos);
    for (i = 0; i < k_hit_part_counts_by_class[obj->cls][0]; i++) {
        part = (HitRef *)hit_find_part_entry(obj, 0, attack_set, i);
        switch (part->type) {
        case SHAPE_SPHERE:
            hit_get_attack_sphere_entry(obj, part->index, &attack);
            hit_offset_point_by_owner(obj, &attack, part->part);
            hit_scale_sphere_by_owner(obj, &attack, part->part);
            hit_debug_draw_sphere(&attack.c, attack.r, 1.0f, 0.0f, 0.0f);
            break;
        case SHAPE_CYLINDER:
            break;
        case SHAPE_BOX:
            break;
        }
    }
    for (i = 0; i < k_hit_part_counts_by_class[obj->cls][1]; i++) {
        part = (HitRef *)hit_find_part_entry(obj, 1, body_set, i);
        if (i == 0) {
            switch (part->type & 15) {
            case SHAPE_SPHERE:
                hit_load_part_sphere_world(obj, (HitSph *)&body, (HitEntry *)part);
                hit_debug_draw_sphere(&body.c, body.r, 0.0f, 0.0f, 1.0f);
                break;
            case SHAPE_CYLINDER:
                hit_load_part_cylinder_world(obj, (HitCyl *)&cyl, (HitEntry *)part);
                hit_debug_draw_cylinder(&cyl.c, cyl.h, cyl.r, 0.0f, 0.0f, 1.0f);
                break;
            case SHAPE_BOX:
                hit_load_part_box_world(obj, (HitBox *)&box, (HitEntry *)part);
                hit_debug_draw_box(&box.c, &box.half, 0.0f, 0.0f, 1.0f);
                break;
            }
        } else {
            switch (part->type) {
            case SHAPE_SPHERE:
                hit_get_attack_sphere_entry(obj, part->index, &attack);
                hit_offset_point_by_owner(obj, &attack, part->part);
                hit_scale_sphere_by_owner(obj, &attack, part->part);
                hit_debug_draw_sphere(&attack.c, attack.r, 0.0f, 1.0f, 0.0f);
                break;
            case SHAPE_CYLINDER:
                break;
            case SHAPE_BOX:
                break;
            }
        }
    }
}

/* Binds the texture of the three debug shape models */
void hit_debug_bind_shape_textures(void)
{
    nl_model_bind_textures(k_debug_box_model, k_debug_shape_tex_ids);
    nl_model_bind_textures(k_debug_cylinder_model, k_debug_shape_tex_ids);
    nl_model_bind_textures(k_debug_sphere_model, k_debug_shape_tex_ids);
}

/* Draws a coloured debug cylinder */
void hit_debug_draw_cylinder(Vec3View *centre, float height, float radius, float red, float green,
                             float blue)
{
    nlPushMatrix(0);
    nlUnitMatrix();
    nlTranslateV(centre);
    nlScale(radius, height, radius);
    nlSetLightColor(red, green, blue);
    nlObjPutUseViewMatrix(k_debug_cylinder_model);
    nlSetLightColor(1.0f, 1.0f, 1.0f);
    nlPopMatrix(1);
}

/* Draws a coloured debug sphere */
void hit_debug_draw_sphere(Vec3View *centre, float radius, float red, float green, float blue)
{
    nlPushMatrix(0);
    nlUnitMatrix();
    nlTranslateV(centre);
    nlScale(radius, radius, radius);
    nlSetLightColor(red, green, blue);
    nlObjPutUseViewMatrix(k_debug_sphere_model);
    nlSetLightColor(1.0f, 1.0f, 1.0f);
    nlPopMatrix(1);
}

/* Draws a coloured debug box */
void hit_debug_draw_box(Vec3View *centre, Vec3View *half, float red, float green, float blue)
{
    nlPushMatrix(0);
    nlUnitMatrix();
    nlTranslateV(centre);
    nlScaleV(half);
    nlSetLightColor(red, green, blue);
    nlObjPutUseViewMatrix(k_debug_box_model);
    nlSetLightColor(1.0f, 1.0f, 1.0f);
    nlPopMatrix(1);
}

/* Draws the hit parts of every object in a list */
void hit_debug_draw_object_list(Obj *obj)
{
    while (obj != 0) {
        hit_debug_draw_object_parts(obj);
        obj = obj->next;
    }
}

/* Draws the hit parts of the fighters and of object classes 1 to 4 */
void hit_debug_draw_all_objects(void)
{
    hit_debug_draw_object_list(&g_players[0]);
    hit_debug_draw_object_list(g_obj_class_head[OBJ_CLASS_FIGHTER_FX]);
    hit_debug_draw_object_list(g_obj_class_head[OBJ_CLASS_STAGE]);
    hit_debug_draw_object_list(g_obj_class_head[OBJ_CLASS_SHOT]);
    hit_debug_draw_object_list(g_obj_class_head[OBJ_CLASS_GIMMICK]);
}

/* Loads the local and world body volume of every object in a list */
void hit_list_load_body_volumes(Obj *obj)
{
    Sphere sphere;
    Box box;
    Cyl cyl;
    HitRef *part;

    while (obj != 0) {
        part = (HitRef *)hit_find_part_entry(obj, 1, obj->hit_b, 0);
        switch (part->type & 15) {
        case SHAPE_SPHERE:
            hit_get_sphere_entry(obj, part->index, &sphere);
            obj->local_volume[0] = sphere.c.x;
            obj->local_volume[1] = sphere.c.y;
            obj->local_volume[2] = sphere.c.z;
            obj->local_volume[3] = sphere.r;
            hit_load_sphere_world(obj, (HitSph *)&sphere, (HitSph *)&sphere);
            obj->volume[0] = sphere.c.x;
            obj->volume[1] = sphere.c.y;
            obj->volume[2] = sphere.c.z;
            obj->volume[3] = sphere.r;
            break;
        case SHAPE_CYLINDER:
            hit_get_cylinder_entry(obj, part->index, &cyl);
            obj->local_volume[0] = cyl.c.x;
            obj->local_volume[1] = cyl.c.y;
            obj->local_volume[2] = cyl.c.z;
            obj->local_volume[3] = cyl.r;
            obj->local_volume[4] = cyl.h;
            hit_load_cylinder_world(obj, (HitCyl *)&cyl, (HitCyl *)&cyl);
            obj->volume[0] = cyl.c.x;
            obj->volume[1] = cyl.c.y;
            obj->volume[2] = cyl.c.z;
            obj->volume[3] = cyl.r;
            obj->volume[4] = cyl.h;
            break;
        case SHAPE_BOX:
            hit_get_box_entry(obj, part->index, &box);
            obj->local_volume[0] = box.c.x;
            obj->local_volume[1] = box.c.y;
            obj->local_volume[2] = box.c.z;
            obj->local_volume[3] = box.half.x;
            obj->local_volume[4] = box.half.y;
            obj->local_volume[5] = box.half.z;
            hit_load_box_world(obj, (HitBox *)&box, (HitBox *)&box);
            obj->volume[0] = box.c.x;
            obj->volume[1] = box.c.y;
            obj->volume[2] = box.c.z;
            obj->volume[3] = box.half.x;
            obj->volume[4] = box.half.y;
            obj->volume[5] = box.half.z;
            break;
        }
        obj->shape = part->type & 15;
        obj = obj->next;
    }
}

/* Prepares the objects of a list for the frame. */
void hit_list_reset(Obj *obj)
{
    hit_list_save_positions(obj);
    hit_list_load_body_volumes(obj);
}

/* Links both fighters into a list of their own and prepares all lists for the frame. */
void hit_world_reset(void)
{
    g_players[0].prev = 0;
    g_players[0].next = &g_players[1];
    g_players[1].prev = &g_players[0];
    g_players[1].next = 0;
    g_players[0].surface_type = 0;
    g_players[1].surface_type = 0;
    hit_list_reset(&g_players[0]);
    hit_list_reset(g_obj_class_head[OBJ_CLASS_FIGHTER_FX]);
    hit_list_reset(g_obj_class_head[OBJ_CLASS_STAGE]);
    hit_list_reset(g_obj_class_head[OBJ_CLASS_SHOT]);
    hit_list_reset(g_obj_class_head[OBJ_CLASS_GIMMICK]);
}

/* Recomputes the world body volume from the local volume */
void hit_refresh_body_volume(Obj *obj)
{
    Sphere sphere;
    Box box;
    Cyl cyl;

    switch (obj->shape) {
    case SHAPE_SPHERE:
        conv_s16x4_to_f32((float *)&sphere, obj->local_volume);
        hit_load_sphere_world(obj, (HitSph *)obj->volume, (HitSph *)&sphere);
        break;
    case SHAPE_CYLINDER:
        conv_s16x5_to_f32((float *)&cyl, obj->local_volume);
        hit_load_cylinder_world(obj, (HitCyl *)obj->volume, (HitCyl *)&cyl);
        break;
    case SHAPE_BOX:
        conv_s16x6_to_f32((float *)&box, obj->local_volume);
        hit_load_box_world(obj, (HitBox *)obj->volume, (HitBox *)&box);
        break;
    }
}

/* Recomputes the body volume and records a contact with a stage shape */
void hit_record_stage_contact(Obj *obj, HitRef *part, char shape, int volume)
{
    hit_refresh_body_volume(obj);
    if (obj->nwalls < 5) {
        obj->wall_type[obj->nwalls] = part->part;
        obj->wall_part_type[obj->nwalls] = part->type;
        obj->wall_shape[obj->nwalls] = shape;
        obj->wall_vol[obj->nwalls++] = volume;
    }
}

/* Stores the ground type under an object */
void hit_set_ground_type(Obj *obj, char type)
{
    obj->surface_type = type;
}

/* Pushes the box `box_b` of object `obj` out of the stage box `box_a` over the shortest way, and returns the side. */
int hit_box_vs_box_side(Box *box_a, Obj *obj, Box *box_b)
{
    Vec3View overlap;
    float y, unused_a, unused_b;

    overlap.x = box_a->half.x + box_b->half.x - ABSL(box_a->c.x - box_b->c.x);
    overlap.y = box_a->half.y + box_b->half.y - ABSL(box_a->c.y - box_b->c.y);
    overlap.z = box_a->half.z + box_b->half.z - ABSL(box_a->c.z - box_b->c.z);
    if (!(overlap.x < 0.0f) && !(overlap.z < 0.0f) && !(overlap.y < 0.0f)) {
        if (obj->special_flag == PUSH_NORMAL) {
            if (overlap.x <= overlap.y && overlap.x <= overlap.z) {
                obj->pos.x =
                    box_a->c.x > box_b->c.x
                        ? box_a->c.x - box_a->half.x - box_b->half.x - box_b->c.x + obj->pos.x
                        : box_a->c.x + box_a->half.x + box_b->half.x - box_b->c.x + obj->pos.x;
                if (box_a->c.x > box_b->c.x) {
                    return 5;
                }
                return 7;
            }
            if (overlap.z <= overlap.x && overlap.z <= overlap.y) {
                obj->pos.z =
                    box_a->c.z > box_b->c.z
                        ? box_a->c.z - box_a->half.z - box_b->half.z - box_b->c.z + obj->pos.z
                        : box_a->c.z + box_a->half.z + box_b->half.z - box_b->c.z + obj->pos.z;
                if (box_a->c.z > box_b->c.z) {
                    return 4;
                }
                return 6;
            }
            if (overlap.y <= overlap.x && overlap.y <= overlap.z) {
                obj->pos.y =
                    box_a->c.y > box_b->c.y
                        ? box_a->c.y - box_a->half.y - box_b->half.y - box_b->c.y + obj->pos.y
                        : box_a->c.y + box_a->half.y + box_b->half.y - box_b->c.y + obj->pos.y;
                if (box_a->c.y > box_b->c.y) {
                    return 3;
                }
                return 2;
            }
        }
        return 1;
    }
    return 0;
}

/* Pushes an object cylinder out of a stage box and returns the side */
int hit_box_vs_cylinder_side(Box *box, Obj *obj, Cyl *cylinder)
{
    Vec3View overlap;
    float half_a, y_a, half_b, y_b;

    overlap.x = box->half.x + cylinder->r - ABSL(box->c.x - cylinder->c.x);
    overlap.z = box->half.z + cylinder->r - ABSL(box->c.z - cylinder->c.z);
    overlap.y = math_interval_overlap(y_a + half_a, (y_a = box->c.y) - (half_a = box->half.y),
                                      y_b + half_b, (y_b = cylinder->c.y) - (half_b = cylinder->h));
    if (!(overlap.x < 0.0f) && !(overlap.z < 0.0f) && !(overlap.y < 0.0f)) {
        if (obj->special_flag == PUSH_NORMAL) {
            if (overlap.x <= overlap.y && overlap.x <= overlap.z) {
                obj->pos.x =
                    box->c.x > cylinder->c.x
                        ? box->c.x - box->half.x - cylinder->r - cylinder->c.x + obj->pos.x
                        : box->c.x + box->half.x + cylinder->r - cylinder->c.x + obj->pos.x;
                if (box->c.x > cylinder->c.x) {
                    return 5;
                }
                return 7;
            }
            if (overlap.z < overlap.x && overlap.z < overlap.y) {
                obj->pos.z =
                    box->c.z > cylinder->c.z
                        ? box->c.z - box->half.z - cylinder->r - cylinder->c.z + obj->pos.z
                        : box->c.z + box->half.z + cylinder->r - cylinder->c.z + obj->pos.z;
                if (box->c.z > cylinder->c.z) {
                    return 4;
                }
                return 6;
            }
            if (overlap.y <= overlap.x && overlap.y <= overlap.z) {
                obj->pos.y =
                    box->c.y > cylinder->c.y
                        ? box->c.y - box->half.y - cylinder->h - cylinder->c.y + obj->pos.y
                        : box->c.y + box->half.y + cylinder->h - cylinder->c.y + obj->pos.y;
                if (box->c.y > cylinder->c.y) {
                    return 3;
                }
                return 2;
            }
        }
        return 1;
    }
    return 0;
}

/* Pushes an object sphere out of a stage box and returns the side */
int hit_box_vs_sphere_side(Box *box, Obj *obj, Sphere *sphere)
{
    Vec3View overlap;

    overlap.x = box->half.x + sphere->r - ABSL(box->c.x - sphere->c.x);
    overlap.z = box->half.z + sphere->r - ABSL(box->c.z - sphere->c.z);
    overlap.y = box->half.y + sphere->r - ABSL(box->c.y - sphere->c.y);
    if (!(overlap.x < 0.0f) && !(overlap.z < 0.0f) && !(overlap.y < 0.0f)) {
        if (obj->special_flag == PUSH_NORMAL) {
            if (overlap.x <= overlap.y && overlap.x <= overlap.z) {
                obj->pos.x = box->c.x > sphere->c.x
                                 ? box->c.x - box->half.x - sphere->r - sphere->c.x + obj->pos.x
                                 : box->c.x + box->half.x + sphere->r - sphere->c.x + obj->pos.x;
                if (box->c.x > sphere->c.x) {
                    return 5;
                }
                return 7;
            }
            if (overlap.z < overlap.x && overlap.z < overlap.y) {
                obj->pos.z = box->c.z > sphere->c.z
                                 ? box->c.z - box->half.z - sphere->r - sphere->c.z + obj->pos.z
                                 : box->c.z + box->half.z + sphere->r - sphere->c.z + obj->pos.z;
                if (box->c.z > sphere->c.z) {
                    return 4;
                }
                return 6;
            }
            if (overlap.y <= overlap.x && overlap.y <= overlap.z) {
                obj->pos.y = box->c.y > sphere->c.y
                                 ? box->c.y - box->half.y - sphere->r - sphere->c.y + obj->pos.y
                                 : box->c.y + box->half.y + sphere->r - sphere->c.y + obj->pos.y;
                if (box->c.y > sphere->c.y) {
                    return 3;
                }
                return 2;
            }
        }
        return 1;
    }
    return 0;
}

/* Pushes a box out of a stage cylinder. On the ground it moves along the line between the centres. */
int hit_box_vs_box_push(Cyl *cylinder, Obj *obj, Box *box)
{
    Vec3View overlap;
    Vec3View dir;
    float half_a, y_a, half_b, y_b;

    overlap.x = box->half.x + cylinder->r - ABSL(cylinder->c.x - box->c.x);
    overlap.z = box->half.z + cylinder->r - ABSL(cylinder->c.z - box->c.z);
    overlap.y = math_interval_overlap(y_a + half_a, (y_a = box->c.y) - (half_a = box->half.y),
                                      y_b + half_b, (y_b = cylinder->c.y) - (half_b = cylinder->h));
    if (!(overlap.x < 0.0f) && !(overlap.z < 0.0f) && !(overlap.y < 0.0f)) {
        if (obj->special_flag == PUSH_NORMAL) {
            math_dir_xz_normalized(cylinder->c.x, cylinder->c.z, box->c.x, box->c.z, &dir);
            if (overlap.x <= overlap.y && overlap.x <= overlap.z) {
                obj->pos.x += dir.x * overlap.x;
                obj->pos.z += dir.z * overlap.x;
                return 8;
            }
            if (overlap.z < overlap.x && overlap.z < overlap.y) {
                obj->pos.x += dir.x * overlap.z;
                obj->pos.z += dir.z * overlap.z;
                return 8;
            }
            if (overlap.y <= overlap.x && overlap.y <= overlap.z) {
                obj->pos.y =
                    cylinder->c.y > box->c.y
                        ? cylinder->c.y - cylinder->h - box->half.y - box->c.y + obj->pos.y
                        : cylinder->c.y + cylinder->h + box->half.y - box->c.y + obj->pos.y;
                if (cylinder->c.y > box->c.y) {
                    return 3;
                }
                return 2;
            }
        }
        return 1;
    }
    return 0;
}

/* Pushes an object cylinder out of a stage cylinder and returns the side */
int hit_cylinder_vs_cylinder_push(Cyl *cyl_a, Obj *obj, Cyl *cyl_b)
{
    Vec3View dir;
    float pen_r;
    float pen_y;

    pen_r = (cyl_a->r + cyl_b->r) -
            math_signed_sqrt((cyl_a->c.x - cyl_b->c.x) * (cyl_a->c.x - cyl_b->c.x) +
                             (cyl_a->c.z - cyl_b->c.z) * (cyl_a->c.z - cyl_b->c.z));
    pen_y = math_interval_overlap(cyl_a->c.y + cyl_a->h, cyl_a->c.y - cyl_a->h,
                                  cyl_b->c.y + cyl_b->h, cyl_b->c.y - cyl_b->h);
    if (pen_r >= 0.0f && pen_y >= 0.0f) {
        if (obj->special_flag != PUSH_NORMAL) {
            return 1;
        }
        if (pen_y > pen_r) {
            math_dir_xz_normalized(cyl_b->c.x, cyl_b->c.z, cyl_a->c.x, cyl_a->c.z, &dir);
            obj->pos.x += -(dir.x * pen_r);
            obj->pos.z += -(dir.z * pen_r);
            return 8;
        } else {
            obj->pos.y = (cyl_a->c.y > cyl_b->c.y
                              ? cyl_a->c.y - cyl_a->h - cyl_b->h - cyl_b->c.y + obj->pos.y
                              : cyl_a->c.y + cyl_a->h + cyl_b->h - cyl_b->c.y + obj->pos.y);
            if (cyl_a->c.y > cyl_b->c.y) {
                return 3;
            }
            return 2;
        }
    }
    return 0;
}

/* Pushes an object sphere out of a stage cylinder and returns the side */
int hit_cylinder_vs_sphere_push(Cyl *cylinder, Obj *obj, Sphere *sphere)
{
    Vec3View dir;
    float pen_r;
    float pen_y;

    pen_r = (cylinder->r + sphere->r) -
            math_signed_sqrt((cylinder->c.x - sphere->c.x) * (cylinder->c.x - sphere->c.x) +
                             (cylinder->c.z - sphere->c.z) * (cylinder->c.z - sphere->c.z));
    pen_y = math_interval_overlap(sphere->c.y + sphere->r, sphere->c.y - sphere->r,
                                  cylinder->c.y + cylinder->h, cylinder->c.y - cylinder->h);
    if (pen_r >= 0.0f && pen_y >= 0.0f) {
        if (obj->special_flag != PUSH_NORMAL) {
            return 1;
        }
        math_dir_xz_normalized(sphere->c.x, sphere->c.z, cylinder->c.x, cylinder->c.z, &dir);
        if (pen_y > pen_r) {
            obj->pos.x += -(dir.x * pen_r);
            obj->pos.z += -(dir.z * pen_r);
            return 8;
        } else {
            obj->pos.y = (cylinder->c.y > sphere->c.y
                              ? cylinder->c.y - cylinder->h - sphere->r - sphere->c.y + obj->pos.y
                              : cylinder->c.y + cylinder->h + sphere->r - sphere->c.y + obj->pos.y);
            if (cylinder->c.y > sphere->c.y) {
                return 3;
            }
            return 2;
        }
    }
    return 0;
}

/* Pushes an object box out of a stage sphere and returns the side */
int hit_sphere_vs_box_push(Sphere *sphere, Obj *obj, Box *box)
{
    Vec3View pen;
    Vec3View dir;

    pen.x = (box->half.x + sphere->r) -
            ((box->c.x - sphere->c.x) < 0.0f ? (sphere->c.x - box->c.x) : (box->c.x - sphere->c.x));
    pen.z = (box->half.z + sphere->r) -
            ((box->c.z - sphere->c.z) < 0.0f ? (sphere->c.z - box->c.z) : (box->c.z - sphere->c.z));
    pen.y = (box->half.y + sphere->r) -
            ((box->c.y - sphere->c.y) < 0.0f ? (sphere->c.y - box->c.y) : (box->c.y - sphere->c.y));
    if (pen.x >= 0.0f && pen.z >= 0.0f && pen.y >= 0.0f) {
        if (obj->special_flag != PUSH_NORMAL) {
            return 1;
        }
        math_dir_xz_normalized(sphere->c.x, sphere->c.z, box->c.x, box->c.z, &dir);
        if (pen.x <= pen.y && pen.x <= pen.z) {
            obj->pos.x = (sphere->c.x > box->c.x
                              ? sphere->c.x - sphere->r - box->half.x - box->c.x + obj->pos.x
                              : sphere->c.x + sphere->r + box->half.x - box->c.x + obj->pos.x);
            if (sphere->c.x > box->c.x) {
                return 5;
            }
            return 7;
        }
        if (pen.z < pen.x && pen.z < pen.y) {
            obj->pos.z = (sphere->c.z > box->c.z
                              ? sphere->c.z - sphere->r - box->half.z - box->c.z + obj->pos.z
                              : sphere->c.z + sphere->r + box->half.z - box->c.z + obj->pos.z);
            if (sphere->c.z > box->c.z) {
                return 4;
            }
            return 6;
        }
        if (pen.y <= pen.x && pen.y <= pen.z) {
            if (sphere->c.y > box->c.y) {
                obj->pos.y = (sphere->c.y - sphere->r - box->half.y - box->c.y) + obj->pos.y;
                return 2;
            }
            obj->pos.x += dir.x * (pen.z > pen.x ? pen.x : pen.z);
            obj->pos.z += dir.z * (pen.z > pen.x ? pen.x : pen.z);
            return 8;
        }
        return 1;
    }
    return 0;
}

/* Pushes an object cylinder out of a stage sphere and returns the side */
int hit_sphere_vs_cylinder_push(Sphere *sphere, Obj *obj, Cyl *cylinder)
{
    Vec3View dir;
    float pen_r, pen_y;
    float dx, dz;
    float half_a, y_a, half_b, y_b;

    pen_r = sphere->r + cylinder->r -
            math_signed_sqrt((dx = sphere->c.x - cylinder->c.x) * dx +
                             (dz = sphere->c.z - cylinder->c.z) * dz);
    pen_y = math_interval_overlap(y_a + half_a, (y_a = sphere->c.y) - (half_a = sphere->r),
                                  y_b + half_b, (y_b = cylinder->c.y) - (half_b = cylinder->h));
    if (pen_r >= 0.0f && pen_y >= 0.0f) {
        if (obj->special_flag) {
            return 1;
        }
        math_dir_xz_normalized(sphere->c.x, sphere->c.z, cylinder->c.x, cylinder->c.z, &dir);
        if (pen_y <= pen_r && sphere->c.y > cylinder->c.y) {
            obj->pos.y = sphere->c.y - sphere->r - cylinder->h - cylinder->c.y + obj->pos.y;
            return 3;
        }
        obj->pos.x += -(dir.x * pen_r);
        obj->pos.z += -(dir.z * pen_r);
        return 8;
    }
    return 0;
}

/* Pushes an object sphere out of a stage sphere and returns the side */
int hit_sphere_vs_sphere_push(Sphere *sphere_a, Obj *obj, Sphere *sphere_b)
{
    Vec3View dir;
    float pen;
    float dx, dz;

    pen = sphere_a->r + sphere_b->r -
          math_signed_sqrt((dx = sphere_a->c.x - sphere_b->c.x) * dx +
                           (dz = sphere_a->c.z - sphere_b->c.z) * dz);
    if (pen >= 0.0f) {
        if (obj->special_flag) {
            return 1;
        }
        math_dir_xz_normalized(sphere_a->c.x, sphere_a->c.z, sphere_b->c.x, sphere_b->c.z, &dir);
        obj->pos.x += -(dir.x * pen);
        obj->pos.z += -(dir.z * pen);
        return 8;
    }
    return 0;
}

/* Collides one stage box with every object of a list, and notes the ground below them. */
void hit_update_object_list(StageRef *ref, Box *volume, Obj *obj)
{
    int res;

    for (; obj != 0; obj = obj->next) {
        if (obj->hit_on2 == 0) {
            switch (obj->shape) {
            case SHAPE_BOX:
                if (res = hit_box_vs_box_side(volume, obj, (Box *)obj->volume)) {
                    hit_store_obj_translation(obj);
                    hit_record_stage_contact(obj, (HitRef *)ref, 2, (int)volume);
                }
                break;
            case SHAPE_CYLINDER:
                if (res = hit_box_vs_cylinder_side(volume, obj, (Cyl *)obj->volume)) {
                    hit_store_obj_translation(obj);
                    hit_record_stage_contact(obj, (HitRef *)ref, 2, (int)volume);
                }
                break;
            case SHAPE_SPHERE:
                if (res = hit_box_vs_sphere_side(volume, obj, (Sphere *)obj->volume)) {
                    hit_store_obj_translation(obj);
                    hit_record_stage_contact(obj, (HitRef *)ref, 2, (int)volume);
                }
                break;
            }
            hit_update_ground_from_box((Obj_3 *)obj, (HitBox_3 *)volume);
            if (res == 2) {
                hit_set_ground_type(obj, ref->type);
            }
        }
    }
}

/* Collides one stage cylinder with every object in a list */
void hit_stage_cylinder_vs_list(StageRef *ref, Cyl *volume, Obj *obj)
{
    int res;

    for (; obj != 0; obj = obj->next) {
        if (obj->hit_on2 == 0) {
            switch (obj->shape) {
            case SHAPE_BOX:
                if (res = hit_box_vs_box_push(volume, obj, (Box *)obj->volume)) {
                    hit_store_obj_translation(obj);
                    hit_record_stage_contact(obj, (HitRef *)ref, 1, (int)volume);
                }
                break;
            case SHAPE_CYLINDER:
                if (res = hit_cylinder_vs_cylinder_push(volume, obj, (Cyl *)obj->volume)) {
                    hit_store_obj_translation(obj);
                    hit_record_stage_contact(obj, (HitRef *)ref, 1, (int)volume);
                }
                break;
            case SHAPE_SPHERE:
                if (res = hit_cylinder_vs_sphere_push(volume, obj, (Sphere *)obj->volume)) {
                    hit_store_obj_translation(obj);
                    hit_record_stage_contact(obj, (HitRef *)ref, 1, (int)volume);
                }
                break;
            }
            hit_update_ground_from_cylinder((Obj_3 *)obj, (HitBox_3 *)volume);
            if (res == 2) {
                hit_set_ground_type(obj, ref->type);
            }
        }
    }
}

/* Collides one stage sphere with every object in a list */
void hit_stage_sphere_vs_list(StageRef *ref, Sphere *volume, Obj *obj)
{
    int res;

    for (; obj != 0; obj = obj->next) {
        if (obj->hit_on2 == 0) {
            switch (obj->shape) {
            case SHAPE_BOX:
                if (res = hit_sphere_vs_box_push(volume, obj, (Box *)obj->volume)) {
                    hit_store_obj_translation(obj);
                    hit_record_stage_contact(obj, (HitRef *)ref, 0, (int)volume);
                }
                break;
            case SHAPE_CYLINDER:
                if (res = hit_sphere_vs_cylinder_push(volume, obj, (Cyl *)obj->volume)) {
                    hit_store_obj_translation(obj);
                    hit_record_stage_contact(obj, (HitRef *)ref, 0, (int)volume);
                }
                break;
            case SHAPE_SPHERE:
                if (res = hit_sphere_vs_sphere_push(volume, obj, (Sphere *)obj->volume)) {
                    hit_store_obj_translation(obj);
                    hit_record_stage_contact(obj, (HitRef *)ref, 0, (int)volume);
                }
                break;
            }
            hit_update_ground_from_sphere(obj, volume);
            if (res == 2) {
                hit_set_ground_type(obj, ref->type);
            }
        }
    }
}

/* Collides every stage shape with the fighters and object classes 1 to 3 */
void hit_stage_shapes_step(void)
{
    int i;
    StageRef *ref;
    void *volume;

    for (i = 0; i < k_stage_volume_counts[g_game_state.stage].nbox; i++) {
        volume = &k_stage_box_volumes[g_game_state.stage][i];
        ref = &k_stage_box_refs[g_game_state.stage][i];
        hit_update_object_list(ref, volume, g_obj_class_head[OBJ_CLASS_SHOT]);
        hit_update_object_list(ref, volume, g_obj_class_head[OBJ_CLASS_STAGE]);
        hit_update_object_list(ref, volume, g_obj_class_head[OBJ_CLASS_FIGHTER_FX]);
        hit_update_object_list(ref, volume, &g_players[0]);
    }
    for (i = 0; i < k_stage_volume_counts[g_game_state.stage].ncyl; i++) {
        volume = &k_stage_cylinder_volumes[g_game_state.stage][i];
        ref = &k_stage_cylinder_refs[g_game_state.stage][i];
        hit_stage_cylinder_vs_list(ref, volume, g_obj_class_head[OBJ_CLASS_SHOT]);
        hit_stage_cylinder_vs_list(ref, volume, g_obj_class_head[OBJ_CLASS_STAGE]);
        hit_stage_cylinder_vs_list(ref, volume, g_obj_class_head[OBJ_CLASS_FIGHTER_FX]);
        hit_stage_cylinder_vs_list(ref, volume, &g_players[0]);
    }
    for (i = 0; i < k_stage_volume_counts[g_game_state.stage].nsph; i++) {
        volume = &k_stage_sphere_volumes[g_game_state.stage][i];
        ref = &k_stage_sphere_refs[g_game_state.stage][i];
        hit_stage_sphere_vs_list(ref, volume, g_obj_class_head[OBJ_CLASS_SHOT]);
        hit_stage_sphere_vs_list(ref, volume, g_obj_class_head[OBJ_CLASS_STAGE]);
        hit_stage_sphere_vs_list(ref, volume, g_obj_class_head[OBJ_CLASS_FIGHTER_FX]);
        hit_stage_sphere_vs_list(ref, volume, &g_players[0]);
    }
}

/* Tests two boxes given by centre and half size */
int hit_boxes_overlap_raw(Box *box_a, Box *box_b)
{
    Vec3View overlap;

    overlap.x = box_a->half.x + box_b->half.x - ABSL(box_a->c.x - box_b->c.x);
    overlap.y = box_a->half.y + box_b->half.y - ABSL(box_a->c.y - box_b->c.y);
    overlap.z = box_a->half.z + box_b->half.z - ABSL(box_a->c.z - box_b->c.z);
    return !(overlap.x < 0.0f) && !(overlap.z < 0.0f) && !(overlap.y < 0.0f);
}
