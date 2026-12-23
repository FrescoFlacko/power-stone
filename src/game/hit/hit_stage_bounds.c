/* @unit 0c025958-0c026c7c -extra=a=400 */
#define OWN_hit_get_body_top_or_bottom
#define OWN_hit_get_body_height
#define OWN_hit_has_any_contact
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    Vec3 centre;
    float radius;
} SphereVolume;
typedef struct {
    Vec3 centre;
    float radius, height;
} CylinderVolume;
typedef struct {
    Vec3 centre;
    Vec3 half;
} BoxVolume;
typedef struct {
    signed char f0;
    signed char kind; /* 0x01: low nibble picks sphere, cylinder or box */
    short index; /* 0x02 */
} PartEntry;
typedef struct Obj Obj;
struct Obj {
    unsigned char active;
    unsigned char visible;
    signed char cls; /* 0x002 */
    signed char id; /* 0x003 */
    char p4[0x18 - 4];
    Obj *next; /* 0x018 */
    char p1c[0x102 - 0x1C];
    signed char part_set; /* 0x102 */
    char p103[4];
    signed char no_hit; /* 0x107 */
    char p108[0x248 - 0x108];
    signed char shape; /* 0x248 */
    char p249[3];
    BoxVolume volume; /* 0x24C */
    char p264[0x280 - 0x264];
    void *hit_volume[5]; /* 0x280 */
    Obj *hit_obj[5]; /* 0x294 */
    signed char hit_count; /* 0x2A8 */
    signed char hit_shape[0x2B8 - 0x2A9]; /* 0x2A9 */
    signed char stage_shape[8]; /* 0x2B8 */
    void *stage_volume[6]; /* 0x2C0 */
    signed char stage_count; /* 0x2D8 */
};
typedef struct {
    signed char cylinders, boxes, spheres;
} StageVolumeCounts;

extern CylinderVolume *k_stage_cylinder_volumes[];
extern BoxVolume *k_stage_box_volumes[];
extern SphereVolume *k_stage_sphere_volumes[];
extern StageVolumeCounts k_stage_volume_counts[];

extern int hit_refresh_body_volume;
extern int hit_store_obj_translation;
extern int hit_push_apart_box_box;
extern int hit_push_apart_box_cylinder;
extern int hit_push_apart_box_sphere;
extern int hit_push_apart_cylinder_cylinder;
extern int hit_push_apart_boxes;
extern int hit_push_apart_spheres;
extern int hit_boxes_overlap;
extern int hit_box_cylinder_overlap;
extern int hit_box_sphere_overlap;
extern int hit_cylinders_overlap;
extern int hit_sphere_cylinder_overlap;
extern int hit_spheres_overlap;
extern int hit_update_ground_from_box;
extern int hit_update_ground_from_cylinder;
extern int hit_update_ground_from_sphere;
extern int hit_list_calc_displacement;
extern void hit_load_sphere_world(Obj *o, void *in, void *out);
extern void hit_load_cylinder_world(Obj *o, void *in, void *out);
extern void hit_load_box_world(Obj *o, void *in, void *out);
extern PartEntry *hit_find_part_entry(Obj *o, int kind, int set, int index);
extern void *hit_get_sphere_entry(Obj *o, int index, void *out);
extern void *hit_get_cylinder_entry(Obj *o, int index, void *out);
extern void *hit_get_box_entry(Obj *o, int index, void *out);

#define hit_refresh_body_volume_CALL ((void (*)(Obj *)) & hit_refresh_body_volume)
#define hit_store_obj_translation_CALL ((void (*)(Obj *)) & hit_store_obj_translation)
#define hit_push_apart_box_box_CALL ((int (*)(Obj *, Obj *, void *, void *)) & hit_push_apart_box_box)
#define hit_push_apart_box_cylinder_CALL ((int (*)(Obj *, Obj *, void *, void *)) & hit_push_apart_box_cylinder)
#define hit_push_apart_box_sphere_CALL ((int (*)(Obj *, Obj *, void *, void *)) & hit_push_apart_box_sphere)
#define hit_push_apart_cylinder_cylinder_CALL ((int (*)(Obj *, Obj *, void *, void *)) & hit_push_apart_cylinder_cylinder)
#define hit_push_apart_boxes_CALL ((int (*)(Obj *, Obj *, void *, void *)) & hit_push_apart_boxes)
#define hit_push_apart_spheres_CALL \
    ((int (*)(Obj *, Obj *, void *, void *)) & hit_push_apart_spheres)
#define hit_boxes_overlap_CALL ((int (*)(Obj *, Obj *, void *, void *)) & hit_boxes_overlap)
#define hit_box_cylinder_overlap_CALL ((int (*)(Obj *, Obj *, void *, void *)) & hit_box_cylinder_overlap)
#define hit_box_sphere_overlap_CALL ((int (*)(Obj *, Obj *, void *, void *)) & hit_box_sphere_overlap)
#define hit_cylinders_overlap_CALL ((int (*)(Obj *, Obj *, void *, void *)) & hit_cylinders_overlap)
#define hit_sphere_cylinder_overlap_CALL ((int (*)(Obj *, Obj *, void *, void *)) & hit_sphere_cylinder_overlap)
#define hit_spheres_overlap_CALL ((int (*)(Obj *, Obj *, void *, void *)) & hit_spheres_overlap)
#define hit_update_ground_from_box_CALL ((void (*)(Obj *, void *)) & hit_update_ground_from_box)
#define hit_update_ground_from_cylinder_CALL ((void (*)(Obj *, void *)) & hit_update_ground_from_cylinder)
#define hit_update_ground_from_sphere_CALL ((void (*)(Obj *, void *)) & hit_update_ground_from_sphere)
#define hit_list_calc_displacement_CALL ((void (*)(Obj *)) & hit_list_calc_displacement)

void hit_record_object_contact(Obj *a, Obj *b)
{
    hit_refresh_body_volume_CALL(a);
    hit_refresh_body_volume_CALL(b);
    if (a->hit_count < 5) {
        a->hit_shape[a->hit_count] = b->shape;
        a->hit_volume[a->hit_count] = b->p264;
        a->hit_obj[a->hit_count++] = b;
    }
    if (b->hit_count < 5) {
        b->hit_shape[b->hit_count] = a->shape;
        b->hit_volume[b->hit_count] = a->p264;
        b->hit_obj[b->hit_count++] = a;
    }
}

int hit_is_new_contact(Obj *a, Obj *b)
{
    int i;

    for (i = 0; i < 5; i++) {
        if (a->hit_obj[i] == b) {
            return 0;
        }
    }
    return 1;
}

void hit_lists_push_apart(Obj *a, Obj *list)
{
    Obj *b;

    for (; a; a = a->next) {
        for (b = list; b; b = b->next) {
            if (a == b || a->no_hit || b->no_hit) {
                continue;
            }
            if (a->id != 2) {
                if (b->id != 2) {
                    if (a->id != 3) {
                        if (b->id != 3) {
                            if (a->id == b->id) {
                                continue;
                            }
                        }
                    }
                }
            }
            if (!hit_is_new_contact(a, b)) {
                continue;
            }
            switch (a->shape) {
            case 2:
                switch (b->shape) {
                case 2:
                    if (hit_push_apart_box_box_CALL(a, b, &a->volume, &b->volume)) {
                        hit_store_obj_translation_CALL(a);
                        hit_store_obj_translation_CALL(b);
                        hit_record_object_contact(a, b);
                    }
                    if (b->cls != 0) {
                        hit_update_ground_from_box_CALL(a, &b->volume);
                    }
                    break;
                case 1:
                    if (hit_push_apart_box_cylinder_CALL(a, b, &a->volume, &b->volume)) {
                        hit_store_obj_translation_CALL(a);
                        hit_store_obj_translation_CALL(b);
                        hit_record_object_contact(a, b);
                    }
                    if (b->cls != 0) {
                        hit_update_ground_from_cylinder_CALL(a, &b->volume);
                    }
                    break;
                case 0:
                    if (hit_push_apart_box_sphere_CALL(a, b, &a->volume, &b->volume)) {
                        hit_store_obj_translation_CALL(a);
                        hit_store_obj_translation_CALL(b);
                        hit_record_object_contact(a, b);
                    }
                    if (b->cls != 0) {
                        hit_update_ground_from_sphere_CALL(a, &b->volume);
                    }
                    break;
                }
                break;
            case 1:
                switch (b->shape) {
                case 2:
                    if (hit_push_apart_box_cylinder_CALL(b, a, &b->volume, &a->volume)) {
                        hit_store_obj_translation_CALL(a);
                        hit_store_obj_translation_CALL(b);
                        hit_record_object_contact(a, b);
                    }
                    if (b->cls != 0) {
                        hit_update_ground_from_box_CALL(a, &b->volume);
                    }
                    break;
                case 1:
                    if (hit_push_apart_cylinder_cylinder_CALL(a, b, &a->volume, &b->volume)) {
                        hit_store_obj_translation_CALL(a);
                        hit_store_obj_translation_CALL(b);
                        hit_record_object_contact(a, b);
                    }
                    if (b->cls != 0) {
                        hit_update_ground_from_cylinder_CALL(a, &b->volume);
                    }
                    break;
                case 0:
                    if (hit_push_apart_boxes_CALL(b, a, &b->volume, &a->volume)) {
                        hit_store_obj_translation_CALL(a);
                        hit_store_obj_translation_CALL(b);
                        hit_record_object_contact(a, b);
                    }
                    if (b->cls != 0) {
                        if (0U) {
                            a = 0;
                        }
                        hit_update_ground_from_sphere_CALL(a, &b->volume);
                    }
                    break;
                }
                break;
            case 0:
                switch (b->shape) {
                case 2:
                    if (hit_push_apart_box_sphere_CALL(b, a, &b->volume, &a->volume)) {
                        hit_store_obj_translation_CALL(a);
                        hit_store_obj_translation_CALL(b);
                        hit_record_object_contact(a, b);
                    }
                    if (b->cls != 0) {
                        hit_update_ground_from_box_CALL(a, &b->volume);
                    }
                    break;
                case 1:
                    if (hit_push_apart_boxes_CALL(a, b, &a->volume, &b->volume)) {
                        hit_store_obj_translation_CALL(a);
                        hit_store_obj_translation_CALL(b);
                        hit_record_object_contact(a, b);
                    }
                    if (b->cls != 0) {
                        hit_update_ground_from_cylinder_CALL(a, &b->volume);
                    }
                    break;
                case 0:
                    if (hit_push_apart_spheres_CALL(a, b, &a->volume, &b->volume)) {
                        hit_store_obj_translation_CALL(a);
                        hit_store_obj_translation_CALL(b);
                        hit_record_object_contact(a, b);
                    }
                    if (b->cls != 0) {
                        hit_update_ground_from_sphere_CALL(a, &b->volume);
                    }
                    break;
                }
                break;
            }
        }
    }
}

void hit_objects_push_step(void)
{
    hit_lists_push_apart((Obj *)g_obj_class_head[1], (Obj *)g_obj_class_head[1]);
    hit_lists_push_apart((Obj *)g_obj_class_head[1], (Obj *)g_obj_class_head[2]);
    hit_lists_push_apart((Obj *)g_obj_class_head[1], (Obj *)g_players);
    hit_lists_push_apart((Obj *)g_obj_class_head[3], (Obj *)g_obj_class_head[3]);
    hit_lists_push_apart((Obj *)g_obj_class_head[2], (Obj *)g_obj_class_head[3]);
    hit_lists_push_apart((Obj *)g_obj_class_head[2], (Obj *)g_obj_class_head[2]);
    hit_lists_push_apart((Obj *)g_players, (Obj *)g_obj_class_head[2]);
    hit_lists_push_apart((Obj *)g_players, (Obj *)g_players);
}

void hit_lists_record_overlap(Obj *a, Obj *list)
{
    Obj *b;

    for (; a; a = a->next) {
        for (b = list; b; b = b->next) {
            if (a == b || a->no_hit || b->no_hit) {
                continue;
            }
            if (a->id != 2) {
                if (b->id != 2) {
                    if (a->id != 3) {
                        if (b->id != 3) {
                            if (a->id == b->id) {
                                continue;
                            }
                        }
                    }
                }
            }
            switch (a->shape) {
            case 2:
                switch (b->shape) {
                case 2:
                    if (hit_boxes_overlap_CALL(a, b, &a->volume, &b->volume)) {
                        hit_record_object_contact(a, b);
                    }
                    break;
                case 1:
                    if (hit_box_cylinder_overlap_CALL(a, b, &a->volume, &b->volume)) {
                        hit_record_object_contact(a, b);
                    }
                    break;
                case 0:
                    if (hit_box_sphere_overlap_CALL(a, b, &a->volume, &b->volume)) {
                        hit_record_object_contact(a, b);
                    }
                }
                break;
            case 1:
                switch (b->shape) {
                case 2:
                    if (hit_box_cylinder_overlap_CALL(b, a, &b->volume, &a->volume)) {
                        hit_record_object_contact(a, b);
                    }
                    break;
                case 1:
                    if (hit_cylinders_overlap_CALL(a, b, &a->volume, &b->volume)) {
                        hit_record_object_contact(a, b);
                    }
                    break;
                case 0:
                    if (hit_sphere_cylinder_overlap_CALL(b, a, &b->volume, &a->volume)) {
                        hit_record_object_contact(a, b);
                    }
                    break;
                }
                break;
            case 0:
                switch (b->shape) {
                case 2:
                    if (hit_box_sphere_overlap_CALL(b, a, &b->volume, &a->volume)) {
                        if (0U) {
                            a = 0;
                        }
                        hit_record_object_contact(a, b);
                    }
                    break;
                case 1:
                    if (hit_sphere_cylinder_overlap_CALL(a, b, &a->volume, &b->volume)) {
                        hit_record_object_contact(a, b);
                    }
                    break;
                case 0:
                    if (hit_spheres_overlap_CALL(a, b, &a->volume, &b->volume)) {
                        hit_record_object_contact(a, b);
                    }
                    break;
                }
                break;
            }
        }
    }
}

void hit_players_overlap_step(void)
{
    Obj *players;

    hit_lists_record_overlap(players = (Obj *)g_players, (Obj *)g_obj_class_head[3]);
    hit_lists_record_overlap(players, (Obj *)g_obj_class_head[4]);
}

void hit_world_calc_displacement(void)
{
    Obj *p;

    p = (Obj *)g_players;
    hit_list_calc_displacement_CALL(p);
    p = (Obj *)g_obj_class_head[1];
    hit_list_calc_displacement_CALL(p);
    p = (Obj *)g_obj_class_head[2];
    hit_list_calc_displacement_CALL(p);
    p = (Obj *)g_obj_class_head[3];
    hit_list_calc_displacement_CALL(p);
    p = (Obj *)g_obj_class_head[4];
    hit_list_calc_displacement_CALL(p);
}

int hit_dispatch_shape_pair(char kind_a, char kind_b, void *a, void *b)
{
    int r;

    switch (kind_a & 15) {
    case 0:
        switch (kind_b & 15) {
        case 0:
            r = hit_side_sphere_sphere(a, b);
            break;
        case 1:
            r = hit_side_sphere_cylinder(a, b);
            break;
        case 2:
            r = hit_side_sphere_box(a, b);
            break;
        }
        break;
    case 1:
        switch (kind_b & 15) {
        case 0:
            r = hit_side_cylinder_sphere(a, b);
            break;
        case 1:
            r = hit_side_cylinder_cylinder(a, b);
            break;
        case 2:
            r = hit_side_cylinder_box(a, b);
            break;
        }
        break;
    case 2:
        switch (kind_b & 15) {
        case 0:
            r = hit_side_box_sphere(a, b);
            break;
        case 1:
            r = hit_side_box_cylinder(a, b);
            break;
        case 2:
            r = hit_side_box_box(a, b);
            break;
        }
        break;
    }
    return r;
}

int hit_test_part_vs_slot(char kind_a, char kind_b, void *a, short *raw_b, Obj *b)
{
    SphereVolume sphere;
    BoxVolume box;
    CylinderVolume cylinder;
    void *v;
    int r;
    short *raw;

    switch (kind_b & 15) {
    case 0:
        raw = raw_b;
        conv_s16x4_to_f32(&sphere, raw);
        hit_load_sphere_world(b, &sphere, &sphere);
        break;
    case 1:
        raw = raw_b;
        conv_s16x5_to_f32(&cylinder, raw);
        hit_load_cylinder_world(b, &cylinder, &cylinder);
        break;
    case 2:
        raw = raw_b;
        conv_s16x6_to_f32(&box, raw);
        hit_load_box_world(b, &box, &box);
        break;
    }
    switch (kind_a & 15) {
    case 0:
        v = a;
        switch (kind_b & 15) {
        case 0:
            r = hit_side_sphere_sphere(v, &sphere);
            break;
        case 1:
            r = hit_side_sphere_cylinder(v, &cylinder);
            break;
        case 2:
            r = hit_side_sphere_box(v, &box);
            break;
        }
        break;
    case 1:
        v = a;
        switch (kind_b & 15) {
        case 0:
            r = hit_side_cylinder_sphere(v, &sphere);
            break;
        case 1:
            r = hit_side_cylinder_cylinder(v, &cylinder);
            break;
        case 2:
            r = hit_side_cylinder_box(v, &box);
            break;
        }
        break;
    case 2:
        v = a;
        switch (kind_b & 15) {
        case 0:
            r = hit_side_box_sphere(v, &sphere);
            break;
        case 1:
            r = hit_side_box_cylinder(v, &cylinder);
            break;
        case 2:
            r = hit_side_box_box(v, &box);
            break;
        }
        break;
    }
    return r;
}

int hit_get_object_contact_side(Obj *a, Obj *b)
{
    return hit_dispatch_shape_pair(a->shape, b->shape, &a->volume, &b->volume);
}

float hit_get_raw_volume_top(char kind, short *raw, Obj *o)
{
    SphereVolume sphere;
    BoxVolume box;
    CylinderVolume cylinder;

    switch (kind & 15) {
    case 0:
        conv_s16x4_to_f32(&sphere, raw);
        hit_load_sphere_world(o, &sphere, &sphere);
        return sphere.centre.y + sphere.radius;
        break;
    case 1:
        conv_s16x5_to_f32(&cylinder, raw);
        hit_load_cylinder_world(o, &cylinder, &cylinder);
        return cylinder.centre.y + cylinder.height;
        break;
    case 2:
        conv_s16x6_to_f32(&box, raw);
        hit_load_box_world(o, &box, &box);
        return box.centre.y + box.half.y;
        break;
    }
}

float hit_get_volume_top(char kind, void *volume)
{
    SphereVolume sphere;
    BoxVolume box;
    CylinderVolume cylinder;

    switch (kind & 15) {
    case 0:
        sphere = *(SphereVolume *)volume;
        return sphere.centre.y + sphere.radius;
    case 1:
        cylinder = *(CylinderVolume *)volume;
        return cylinder.centre.y + cylinder.height;
    case 2:
        box = *(BoxVolume *)volume;
        return box.centre.y + box.half.y;
    }
}

float hit_get_raw_cylinder_radius(short *raw)
{
    float cylinder[5];

    conv_s16x5_to_f32(cylinder, raw);
    return cylinder[3];
}

float hit_get_raw_volume_bottom(char kind, short *raw, Obj *o)
{
    SphereVolume sphere;
    BoxVolume box;
    CylinderVolume cylinder;

    switch (kind & 15) {
    case 0:
        conv_s16x4_to_f32(&sphere, raw);
        hit_load_sphere_world(o, &sphere, &sphere);
        return sphere.centre.y - sphere.radius;
        break;
    case 1:
        conv_s16x5_to_f32(&cylinder, raw);
        hit_load_cylinder_world(o, &cylinder, &cylinder);
        return cylinder.centre.y - cylinder.height;
        break;
    case 2:
        conv_s16x6_to_f32(&box, raw);
        hit_load_box_world(o, &box, &box);
        return box.centre.y - box.half.y;
        break;
    }
}

float hit_get_volume_bottom(char kind, void *volume)
{
    SphereVolume sphere;
    BoxVolume box;
    CylinderVolume cylinder;

    switch (kind & 15) {
    case 0:
        sphere = *(SphereVolume *)volume;
        return sphere.centre.y - sphere.radius;
    case 1:
        cylinder = *(CylinderVolume *)volume;
        return cylinder.centre.y - cylinder.height;
    case 2:
        box = *(BoxVolume *)volume;
        return box.centre.y - box.half.y;
    }
}

int hit_get_body_entry_and_kind(void **out, Obj *o)
{
    SphereVolume sphere;
    BoxVolume box;
    CylinderVolume cylinder;
    PartEntry *entry;

    entry = hit_find_part_entry(o, 1, o->part_set, 0);
    switch (entry->kind & 15) {
    case 2:
        *out = hit_get_box_entry(o, entry->index, &box);
        break;
    case 1:
        *out = hit_get_cylinder_entry(o, entry->index, &cylinder);
        break;
    case 0:
        *out = hit_get_sphere_entry(o, entry->index, &sphere);
        break;
    }
    return entry->kind;
}

float hit_get_body_top_or_bottom(Obj *o, char bottom)
{
    SphereVolume sphere;
    BoxVolume box;
    CylinderVolume cylinder;
    PartEntry *entry;
    short *raw;

    entry = hit_find_part_entry(o, 1, o->part_set, 0);
    switch (entry->kind & 15) {
    case 2:
        raw = hit_get_box_entry(o, entry->index, &box);
        break;
    case 1:
        raw = hit_get_cylinder_entry(o, entry->index, &cylinder);
        break;
    case 0:
        raw = hit_get_sphere_entry(o, entry->index, &sphere);
        break;
    }
    if (!bottom) {
        return hit_get_raw_volume_top(entry->kind, raw, o);
    } else {
        return hit_get_raw_volume_bottom(entry->kind, raw, o);
    }
}

float hit_get_body_height(Obj *o)
{
    return hit_get_body_top_or_bottom(o, 0) - hit_get_body_top_or_bottom(o, 1);
}

int hit_has_any_contact(Obj *o)
{
    if (o->hit_count || o->stage_count) {
        return 1;
    }
    return 0;
}

char hit_get_body_entry_and_shape(Obj *o, void **out)
{
    SphereVolume sphere;
    BoxVolume box;
    CylinderVolume cylinder;
    PartEntry *entry;

    entry = hit_find_part_entry(o, 1, o->part_set, 0);
    switch (entry->kind & 15) {
    case 2:
        *out = hit_get_box_entry(o, entry->index, &box);
        break;
    case 1:
        *out = hit_get_cylinder_entry(o, entry->index, &cylinder);
        break;
    case 0:
        *out = hit_get_sphere_entry(o, entry->index, &sphere);
        break;
    }
    return (entry->kind & 15);
}

int hit_get_wall_contact_side(Obj *o)
{
    SphereVolume sphere;
    BoxVolume box;
    CylinderVolume cylinder;
    PartEntry *entry;
    void *volume;
    int i;
    int r;

    entry = hit_find_part_entry(o, 1, o->part_set, 0);
    switch (entry->kind & 15) {
    case 2:
        hit_get_box_entry(o, entry->index, &box);
        hit_load_box_world(o, &box, &box);
        volume = &box;
        break;
    case 1:
        hit_get_cylinder_entry(o, entry->index, &cylinder);
        hit_load_cylinder_world(o, &cylinder, &cylinder);
        volume = &cylinder;
        break;
    case 0:
        hit_get_sphere_entry(o, entry->index, &sphere);
        hit_load_sphere_world(o, &sphere, &sphere);
        volume = &sphere;
        break;
    }
    for (i = 0; i < o->hit_count; i++) {
        if ((signed char)(r = hit_test_part_vs_slot(entry->kind, o->hit_shape[i], volume,
                                                    o->hit_volume[i], o->hit_obj[i])) >= 4) {
            return r;
        }
    }
    for (i = 0; i < o->stage_count; i++) {
        if ((signed char)(r = hit_dispatch_shape_pair(entry->kind, o->stage_shape[i], volume,
                                                      o->stage_volume[i])) >= 4) {
            return r;
        }
    }
    return 0;
}

int hit_probe_object_vs_slots(Obj *o)
{
    SphereVolume sphere;
    BoxVolume box;
    CylinderVolume cylinder;
    PartEntry *entry;
    void *volume;
    int i;
    int r;

    entry = hit_find_part_entry(o, 1, o->part_set, 0);
    switch (entry->kind & 15) {
    case 2:
        hit_get_box_entry(o, entry->index, &box);
        hit_load_box_world(o, &box, &box);
        volume = &box;
        break;
    case 1:
        hit_get_cylinder_entry(o, entry->index, &cylinder);
        hit_load_cylinder_world(o, &cylinder, &cylinder);
        volume = &cylinder;
        break;
    case 0:
        hit_get_sphere_entry(o, entry->index, &sphere);
        hit_load_sphere_world(o, &sphere, &sphere);
        volume = &sphere;
        break;
    }
    for (i = 0; i < o->hit_count; i++) {
        if (o->hit_obj[i]->cls == 0 || o->hit_obj[i]->cls == 1 || o->hit_obj[i]->cls == 2) {
            if ((signed char)(r = hit_test_part_vs_slot(entry->kind, o->hit_shape[i], volume,
                                                        o->hit_volume[i], o->hit_obj[i])) >= 4) {
                return r;
            }
        }
    }
    for (i = 0; i < o->stage_count; i++) {
        if ((signed char)(r = hit_dispatch_shape_pair(entry->kind, o->stage_shape[i], volume,
                                                      o->stage_volume[i])) >= 4) {
            return r;
        }
    }
    return 0;
}

int hit_get_solid_wall_contact_side(Obj *o)
{
    SphereVolume sphere;
    BoxVolume box;
    CylinderVolume cylinder;
    PartEntry *entry;
    void *volume;
    int i;
    int r;

    entry = hit_find_part_entry(o, 1, o->part_set, 0);
    switch (entry->kind & 15) {
    case 2:
        hit_get_box_entry(o, entry->index, &box);
        hit_load_box_world(o, &box, &box);
        volume = &box;
        break;
    case 1:
        hit_get_cylinder_entry(o, entry->index, &cylinder);
        hit_load_cylinder_world(o, &cylinder, &cylinder);
        volume = &cylinder;
        break;
    case 0:
        hit_get_sphere_entry(o, entry->index, &sphere);
        hit_load_sphere_world(o, &sphere, &sphere);
        volume = &sphere;
        break;
    }
    for (i = 0; i < o->hit_count; i++) {
        if (o->hit_obj[i]->cls == 1 || o->hit_obj[i]->cls == 2) {
            if ((signed char)(r = hit_test_part_vs_slot(entry->kind, o->hit_shape[i], volume,
                                                        o->hit_volume[i], o->hit_obj[i])) >= 4) {
                return r;
            }
        }
    }
    for (i = 0; i < o->stage_count; i++) {
        if ((signed char)(r = hit_dispatch_shape_pair(entry->kind, o->stage_shape[i], volume,
                                                      o->stage_volume[i])) >= 4) {
            return r;
        }
    }
    return 0;
}

int stage_point_in_box(Vec3 *p, BoxVolume *box)
{
    if (!(box->centre.x - box->half.x > p->x) && !(p->x > box->centre.x + box->half.x) &&
        !(box->centre.z - box->half.z > p->z) && !(p->z > box->centre.z + box->half.z) &&
        !(box->centre.y - box->half.y > p->y) && !(p->y > box->centre.y + box->half.y)) {
        return 1;
    }
    return 0;
}

int stage_point_in_cylinder(Vec3 *p, CylinderVolume *cylinder)
{
    float dx, dz, depth;

    depth = cylinder->radius - math_signed_sqrt((dx = cylinder->centre.x - p->x) * dx +
                                                (dz = cylinder->centre.z - p->z) * dz);
    if (!(depth < 0.0f) && !(cylinder->centre.y - cylinder->height > p->y) &&
        !(p->y > cylinder->centre.y + cylinder->height)) {
        return 1;
    }
    return 0;
}

int stage_point_in_sphere(Vec3 *p, SphereVolume *sphere)
{
    float dx, dz, dy, depth;

    depth = sphere->radius - math_signed_sqrt((dx = sphere->centre.x - p->x) * dx +
                                              (dy = sphere->centre.y - p->y) * dy +
                                              (dz = sphere->centre.z - p->z) * dz);
    if (!(depth < 0.0f)) {
        return 1;
    }
    return 0;
}

int stage_point_in_volume_id(Vec3 *point, char id)
{
    Vec3 p;
    int i;
    BoxVolume *box;
    CylinderVolume *cylinder;
    SphereVolume *sphere;
    signed char *entry;

    p = *point;
    p.y -= 1.0f;
    for (i = 0; i < k_stage_volume_counts[g_game_state.stage].boxes; i++) {
        box = &k_stage_box_volumes[g_game_state.stage][i];
        entry = k_stage_box_refs[g_game_state.stage][i];
        if (stage_point_in_box(&p, box) && entry[1] == id) {
            return 1;
        }
    }
    for (i = 0; i < k_stage_volume_counts[g_game_state.stage].cylinders; i++) {
        cylinder = &k_stage_cylinder_volumes[g_game_state.stage][i];
        entry = k_stage_cylinder_refs[g_game_state.stage][i];
        if (stage_point_in_cylinder(&p, cylinder) && entry[1] == id) {
            return 1;
        }
    }
    for (i = 0; i < k_stage_volume_counts[g_game_state.stage].spheres; i++) {
        sphere = &k_stage_sphere_volumes[g_game_state.stage][i];
        entry = k_stage_sphere_refs[g_game_state.stage][i];
        if (stage_point_in_sphere(&p, sphere) && entry[1] == id) {
            return 1;
        }
    }
    return 0;
}
