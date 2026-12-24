/* @unit 0c025958-0c026c7c -extra=a=400 */
/* Collisions between objects: pushing them apart, the list of contacts, on which side a contact lies, and queries
   on bodies and stage volumes. A side is 0 for no contact, 1 for an overlap without a push, 2 for a stand on top,
   3 for a bump from below, 4 to 7 for the walls and 8 for a push along the line between the centres. Shapes are 0
   sphere, 1 upright cylinder, 2 box. */
#define OWN_hit_get_body_top_or_bottom
#define OWN_hit_get_body_height
#define OWN_hit_has_any_contact
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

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
    signed char slot; /* 0x003 */
    char p4[0x18 - 4];
    Obj *next; /* 0x018 */
    char p1c[0x102 - 0x1C];
    signed char hit_b; /* 0x102 */
    char p103[4];
    signed char no_hit; /* 0x107 */
    char p108[0x248 - 0x108];
    signed char shape; /* 0x248 */
    char p249[3];
    BoxVolume volume; /* 0x24C */
    char p264[0x280 - 0x264];
    void *contact_vol[5]; /* 0x280 */
    Obj *contacts[5]; /* 0x294 */
    signed char ncontacts; /* 0x2A8 */
    signed char hit_shape[0x2B8 - 0x2A9]; /* 0x2A9 */
    signed char wall_shape[8]; /* 0x2B8 */
    void *stage_volume[6]; /* 0x2C0 */
    signed char nwalls; /* 0x2D8 */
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
#define hit_push_apart_box_box_CALL \
    ((int (*)(Obj *, Obj *, void *, void *)) & hit_push_apart_box_box)
#define hit_push_apart_box_cylinder_CALL \
    ((int (*)(Obj *, Obj *, void *, void *)) & hit_push_apart_box_cylinder)
#define hit_push_apart_box_sphere_CALL \
    ((int (*)(Obj *, Obj *, void *, void *)) & hit_push_apart_box_sphere)
#define hit_push_apart_cylinder_cylinder_CALL \
    ((int (*)(Obj *, Obj *, void *, void *)) & hit_push_apart_cylinder_cylinder)
#define hit_push_apart_boxes_CALL ((int (*)(Obj *, Obj *, void *, void *)) & hit_push_apart_boxes)
#define hit_push_apart_spheres_CALL \
    ((int (*)(Obj *, Obj *, void *, void *)) & hit_push_apart_spheres)
#define hit_boxes_overlap_CALL ((int (*)(Obj *, Obj *, void *, void *)) & hit_boxes_overlap)
#define hit_box_cylinder_overlap_CALL \
    ((int (*)(Obj *, Obj *, void *, void *)) & hit_box_cylinder_overlap)
#define hit_box_sphere_overlap_CALL \
    ((int (*)(Obj *, Obj *, void *, void *)) & hit_box_sphere_overlap)
#define hit_cylinders_overlap_CALL ((int (*)(Obj *, Obj *, void *, void *)) & hit_cylinders_overlap)
#define hit_sphere_cylinder_overlap_CALL \
    ((int (*)(Obj *, Obj *, void *, void *)) & hit_sphere_cylinder_overlap)
#define hit_spheres_overlap_CALL ((int (*)(Obj *, Obj *, void *, void *)) & hit_spheres_overlap)
#define hit_update_ground_from_box_CALL ((void (*)(Obj *, void *)) & hit_update_ground_from_box)
#define hit_update_ground_from_cylinder_CALL \
    ((void (*)(Obj *, void *)) & hit_update_ground_from_cylinder)
#define hit_update_ground_from_sphere_CALL \
    ((void (*)(Obj *, void *)) & hit_update_ground_from_sphere)
#define hit_list_calc_displacement_CALL ((void (*)(Obj *)) & hit_list_calc_displacement)

/* Refreshes both body volumes and records the contact on both objects */
void hit_record_object_contact(Obj *obj_a, Obj *obj_b)
{
    hit_refresh_body_volume_CALL(obj_a);
    hit_refresh_body_volume_CALL(obj_b);
    if (obj_a->ncontacts < 5) {
        obj_a->hit_shape[obj_a->ncontacts] = obj_b->shape;
        obj_a->contact_vol[obj_a->ncontacts] = obj_b->p264;
        obj_a->contacts[obj_a->ncontacts++] = obj_b;
    }
    if (obj_b->ncontacts < 5) {
        obj_b->hit_shape[obj_b->ncontacts] = obj_a->shape;
        obj_b->contact_vol[obj_b->ncontacts] = obj_a->p264;
        obj_b->contacts[obj_b->ncontacts++] = obj_a;
    }
}

/* Tests that an object is not yet in the contact list */
int hit_is_new_contact(Obj *obj_a, Obj *obj_b)
{
    int i;

    for (i = 0; i < 5; i++) {
        if (obj_a->contacts[i] == obj_b) {
            return 0;
        }
    }
    return 1;
}

/* Pushes the overlapping objects of two lists apart */
void hit_lists_push_apart(Obj *obj_a, Obj *list)
{
    Obj *obj_b;

    for (; obj_a; obj_a = obj_a->next) {
        for (obj_b = list; obj_b; obj_b = obj_b->next) {
            if (obj_a == obj_b || obj_a->no_hit || obj_b->no_hit) {
                continue;
            }
            if (obj_a->slot != SLOT_NONE) {
                if (obj_b->slot != SLOT_NONE) {
                    if (obj_a->slot != 3) {
                        if (obj_b->slot != 3) {
                            if (obj_a->slot == obj_b->slot) {
                                continue;
                            }
                        }
                    }
                }
            }
            if (!hit_is_new_contact(obj_a, obj_b)) {
                continue;
            }
            switch (obj_a->shape) {
            case SHAPE_BOX:
                switch (obj_b->shape) {
                case SHAPE_BOX:
                    if (hit_push_apart_box_box_CALL(obj_a, obj_b, &obj_a->volume, &obj_b->volume)) {
                        hit_store_obj_translation_CALL(obj_a);
                        hit_store_obj_translation_CALL(obj_b);
                        hit_record_object_contact(obj_a, obj_b);
                    }
                    if (obj_b->cls != OBJ_CLASS_FIGHTER) {
                        hit_update_ground_from_box_CALL(obj_a, &obj_b->volume);
                    }
                    break;
                case SHAPE_CYLINDER:
                    if (hit_push_apart_box_cylinder_CALL(obj_a, obj_b, &obj_a->volume,
                                                         &obj_b->volume)) {
                        hit_store_obj_translation_CALL(obj_a);
                        hit_store_obj_translation_CALL(obj_b);
                        hit_record_object_contact(obj_a, obj_b);
                    }
                    if (obj_b->cls != OBJ_CLASS_FIGHTER) {
                        hit_update_ground_from_cylinder_CALL(obj_a, &obj_b->volume);
                    }
                    break;
                case SHAPE_SPHERE:
                    if (hit_push_apart_box_sphere_CALL(obj_a, obj_b, &obj_a->volume,
                                                       &obj_b->volume)) {
                        hit_store_obj_translation_CALL(obj_a);
                        hit_store_obj_translation_CALL(obj_b);
                        hit_record_object_contact(obj_a, obj_b);
                    }
                    if (obj_b->cls != OBJ_CLASS_FIGHTER) {
                        hit_update_ground_from_sphere_CALL(obj_a, &obj_b->volume);
                    }
                    break;
                }
                break;
            case SHAPE_CYLINDER:
                switch (obj_b->shape) {
                case SHAPE_BOX:
                    if (hit_push_apart_box_cylinder_CALL(obj_b, obj_a, &obj_b->volume,
                                                         &obj_a->volume)) {
                        hit_store_obj_translation_CALL(obj_a);
                        hit_store_obj_translation_CALL(obj_b);
                        hit_record_object_contact(obj_a, obj_b);
                    }
                    if (obj_b->cls != OBJ_CLASS_FIGHTER) {
                        hit_update_ground_from_box_CALL(obj_a, &obj_b->volume);
                    }
                    break;
                case SHAPE_CYLINDER:
                    if (hit_push_apart_cylinder_cylinder_CALL(obj_a, obj_b, &obj_a->volume,
                                                              &obj_b->volume)) {
                        hit_store_obj_translation_CALL(obj_a);
                        hit_store_obj_translation_CALL(obj_b);
                        hit_record_object_contact(obj_a, obj_b);
                    }
                    if (obj_b->cls != OBJ_CLASS_FIGHTER) {
                        hit_update_ground_from_cylinder_CALL(obj_a, &obj_b->volume);
                    }
                    break;
                case SHAPE_SPHERE:
                    if (hit_push_apart_boxes_CALL(obj_b, obj_a, &obj_b->volume, &obj_a->volume)) {
                        hit_store_obj_translation_CALL(obj_a);
                        hit_store_obj_translation_CALL(obj_b);
                        hit_record_object_contact(obj_a, obj_b);
                    }
                    if (obj_b->cls != OBJ_CLASS_FIGHTER) {
                        if (0U) { /* no effect: steers SHC's registers */
                            obj_a = 0;
                        }
                        hit_update_ground_from_sphere_CALL(obj_a, &obj_b->volume);
                    }
                    break;
                }
                break;
            case SHAPE_SPHERE:
                switch (obj_b->shape) {
                case SHAPE_BOX:
                    if (hit_push_apart_box_sphere_CALL(obj_b, obj_a, &obj_b->volume,
                                                       &obj_a->volume)) {
                        hit_store_obj_translation_CALL(obj_a);
                        hit_store_obj_translation_CALL(obj_b);
                        hit_record_object_contact(obj_a, obj_b);
                    }
                    if (obj_b->cls != OBJ_CLASS_FIGHTER) {
                        hit_update_ground_from_box_CALL(obj_a, &obj_b->volume);
                    }
                    break;
                case SHAPE_CYLINDER:
                    if (hit_push_apart_boxes_CALL(obj_a, obj_b, &obj_a->volume, &obj_b->volume)) {
                        hit_store_obj_translation_CALL(obj_a);
                        hit_store_obj_translation_CALL(obj_b);
                        hit_record_object_contact(obj_a, obj_b);
                    }
                    if (obj_b->cls != OBJ_CLASS_FIGHTER) {
                        hit_update_ground_from_cylinder_CALL(obj_a, &obj_b->volume);
                    }
                    break;
                case SHAPE_SPHERE:
                    if (hit_push_apart_spheres_CALL(obj_a, obj_b, &obj_a->volume, &obj_b->volume)) {
                        hit_store_obj_translation_CALL(obj_a);
                        hit_store_obj_translation_CALL(obj_b);
                        hit_record_object_contact(obj_a, obj_b);
                    }
                    if (obj_b->cls != OBJ_CLASS_FIGHTER) {
                        hit_update_ground_from_sphere_CALL(obj_a, &obj_b->volume);
                    }
                    break;
                }
                break;
            }
        }
    }
}

/* Runs the push-apart test for every pair of object lists */
void hit_objects_push_step(void)
{
    hit_lists_push_apart((Obj *)g_obj_class_head[OBJ_CLASS_FIGHTER_FX],
                         (Obj *)g_obj_class_head[OBJ_CLASS_FIGHTER_FX]);
    hit_lists_push_apart((Obj *)g_obj_class_head[OBJ_CLASS_FIGHTER_FX],
                         (Obj *)g_obj_class_head[OBJ_CLASS_STAGE]);
    hit_lists_push_apart((Obj *)g_obj_class_head[OBJ_CLASS_FIGHTER_FX], (Obj *)g_players);
    hit_lists_push_apart((Obj *)g_obj_class_head[OBJ_CLASS_SHOT],
                         (Obj *)g_obj_class_head[OBJ_CLASS_SHOT]);
    hit_lists_push_apart((Obj *)g_obj_class_head[OBJ_CLASS_STAGE],
                         (Obj *)g_obj_class_head[OBJ_CLASS_SHOT]);
    hit_lists_push_apart((Obj *)g_obj_class_head[OBJ_CLASS_STAGE],
                         (Obj *)g_obj_class_head[OBJ_CLASS_STAGE]);
    hit_lists_push_apart((Obj *)g_players, (Obj *)g_obj_class_head[OBJ_CLASS_STAGE]);
    hit_lists_push_apart((Obj *)g_players, (Obj *)g_players);
}

/* Records the overlapping objects of two lists without pushing */
void hit_lists_record_overlap(Obj *obj_a, Obj *list)
{
    Obj *obj_b;

    for (; obj_a; obj_a = obj_a->next) {
        for (obj_b = list; obj_b; obj_b = obj_b->next) {
            if (obj_a == obj_b || obj_a->no_hit || obj_b->no_hit) {
                continue;
            }
            if (obj_a->slot != SLOT_NONE) {
                if (obj_b->slot != SLOT_NONE) {
                    if (obj_a->slot != 3) {
                        if (obj_b->slot != 3) {
                            if (obj_a->slot == obj_b->slot) {
                                continue;
                            }
                        }
                    }
                }
            }
            switch (obj_a->shape) {
            case SHAPE_BOX:
                switch (obj_b->shape) {
                case SHAPE_BOX:
                    if (hit_boxes_overlap_CALL(obj_a, obj_b, &obj_a->volume, &obj_b->volume)) {
                        hit_record_object_contact(obj_a, obj_b);
                    }
                    break;
                case SHAPE_CYLINDER:
                    if (hit_box_cylinder_overlap_CALL(obj_a, obj_b, &obj_a->volume,
                                                      &obj_b->volume)) {
                        hit_record_object_contact(obj_a, obj_b);
                    }
                    break;
                case SHAPE_SPHERE:
                    if (hit_box_sphere_overlap_CALL(obj_a, obj_b, &obj_a->volume, &obj_b->volume)) {
                        hit_record_object_contact(obj_a, obj_b);
                    }
                }
                break;
            case SHAPE_CYLINDER:
                switch (obj_b->shape) {
                case SHAPE_BOX:
                    if (hit_box_cylinder_overlap_CALL(obj_b, obj_a, &obj_b->volume,
                                                      &obj_a->volume)) {
                        hit_record_object_contact(obj_a, obj_b);
                    }
                    break;
                case SHAPE_CYLINDER:
                    if (hit_cylinders_overlap_CALL(obj_a, obj_b, &obj_a->volume, &obj_b->volume)) {
                        hit_record_object_contact(obj_a, obj_b);
                    }
                    break;
                case SHAPE_SPHERE:
                    if (hit_sphere_cylinder_overlap_CALL(obj_b, obj_a, &obj_b->volume,
                                                         &obj_a->volume)) {
                        hit_record_object_contact(obj_a, obj_b);
                    }
                    break;
                }
                break;
            case SHAPE_SPHERE:
                switch (obj_b->shape) {
                case SHAPE_BOX:
                    if (hit_box_sphere_overlap_CALL(obj_b, obj_a, &obj_b->volume, &obj_a->volume)) {
                        if (0U) { /* no effect: steers SHC's registers */
                            obj_a = 0;
                        }
                        hit_record_object_contact(obj_a, obj_b);
                    }
                    break;
                case SHAPE_CYLINDER:
                    if (hit_sphere_cylinder_overlap_CALL(obj_a, obj_b, &obj_a->volume,
                                                         &obj_b->volume)) {
                        hit_record_object_contact(obj_a, obj_b);
                    }
                    break;
                case SHAPE_SPHERE:
                    if (hit_spheres_overlap_CALL(obj_a, obj_b, &obj_a->volume, &obj_b->volume)) {
                        hit_record_object_contact(obj_a, obj_b);
                    }
                    break;
                }
                break;
            }
        }
    }
}

/* Records overlaps of the fighters with object classes 3 and 4 */
void hit_players_overlap_step(void)
{
    Obj *players;

    hit_lists_record_overlap(players = (Obj *)g_players, (Obj *)g_obj_class_head[OBJ_CLASS_SHOT]);
    hit_lists_record_overlap(players, (Obj *)g_obj_class_head[OBJ_CLASS_GIMMICK]);
}

/* Works out how far each object really moved in this frame, for every list. */
void hit_world_calc_displacement(void)
{
    Obj *obj;

    obj = (Obj *)g_players;
    hit_list_calc_displacement_CALL(obj);
    obj = (Obj *)g_obj_class_head[OBJ_CLASS_FIGHTER_FX];
    hit_list_calc_displacement_CALL(obj);
    obj = (Obj *)g_obj_class_head[OBJ_CLASS_STAGE];
    hit_list_calc_displacement_CALL(obj);
    obj = (Obj *)g_obj_class_head[OBJ_CLASS_SHOT];
    hit_list_calc_displacement_CALL(obj);
    obj = (Obj *)g_obj_class_head[OBJ_CLASS_GIMMICK];
    hit_list_calc_displacement_CALL(obj);
}

/* Picks the side test for two shapes that are already in the world. */
int hit_dispatch_shape_pair(char kind_a, char kind_b, void *vol_a, void *vol_b)
{
    int side;

    switch (kind_a & 15) {
    case SHAPE_SPHERE:
        switch (kind_b & 15) {
        case SHAPE_SPHERE:
            side = hit_side_sphere_sphere(vol_a, vol_b);
            break;
        case SHAPE_CYLINDER:
            side = hit_side_sphere_cylinder(vol_a, vol_b);
            break;
        case SHAPE_BOX:
            side = hit_side_sphere_box(vol_a, vol_b);
            break;
        }
        break;
    case SHAPE_CYLINDER:
        switch (kind_b & 15) {
        case SHAPE_SPHERE:
            side = hit_side_cylinder_sphere(vol_a, vol_b);
            break;
        case SHAPE_CYLINDER:
            side = hit_side_cylinder_cylinder(vol_a, vol_b);
            break;
        case SHAPE_BOX:
            side = hit_side_cylinder_box(vol_a, vol_b);
            break;
        }
        break;
    case SHAPE_BOX:
        switch (kind_b & 15) {
        case SHAPE_SPHERE:
            side = hit_side_box_sphere(vol_a, vol_b);
            break;
        case SHAPE_CYLINDER:
            side = hit_side_box_cylinder(vol_a, vol_b);
            break;
        case SHAPE_BOX:
            side = hit_side_box_box(vol_a, vol_b);
            break;
        }
        break;
    }
    return side;
}

/* Side on which a world shape touches a contact. The second shape is still the packed 16-bit volume of `obj_b` in
   its own space, so it is unpacked and moved into the world first. */
int hit_test_part_vs_slot(char kind_a, char kind_b, void *shape_a, short *raw_b, Obj *obj_b)
{
    SphereVolume sphere;
    BoxVolume box;
    CylinderVolume cylinder;
    void *vol_a;
    int side;
    short *raw;

    switch (kind_b & 15) {
    case SHAPE_SPHERE:
        raw = raw_b;
        conv_s16x4_to_f32(&sphere, raw);
        hit_load_sphere_world(obj_b, &sphere, &sphere);
        break;
    case SHAPE_CYLINDER:
        raw = raw_b;
        conv_s16x5_to_f32(&cylinder, raw);
        hit_load_cylinder_world(obj_b, &cylinder, &cylinder);
        break;
    case SHAPE_BOX:
        raw = raw_b;
        conv_s16x6_to_f32(&box, raw);
        hit_load_box_world(obj_b, &box, &box);
        break;
    }
    switch (kind_a & 15) {
    case SHAPE_SPHERE:
        vol_a = shape_a;
        switch (kind_b & 15) {
        case SHAPE_SPHERE:
            side = hit_side_sphere_sphere(vol_a, &sphere);
            break;
        case SHAPE_CYLINDER:
            side = hit_side_sphere_cylinder(vol_a, &cylinder);
            break;
        case SHAPE_BOX:
            side = hit_side_sphere_box(vol_a, &box);
            break;
        }
        break;
    case SHAPE_CYLINDER:
        vol_a = shape_a;
        switch (kind_b & 15) {
        case SHAPE_SPHERE:
            side = hit_side_cylinder_sphere(vol_a, &sphere);
            break;
        case SHAPE_CYLINDER:
            side = hit_side_cylinder_cylinder(vol_a, &cylinder);
            break;
        case SHAPE_BOX:
            side = hit_side_cylinder_box(vol_a, &box);
            break;
        }
        break;
    case SHAPE_BOX:
        vol_a = shape_a;
        switch (kind_b & 15) {
        case SHAPE_SPHERE:
            side = hit_side_box_sphere(vol_a, &sphere);
            break;
        case SHAPE_CYLINDER:
            side = hit_side_box_cylinder(vol_a, &cylinder);
            break;
        case SHAPE_BOX:
            side = hit_side_box_box(vol_a, &box);
            break;
        }
        break;
    }
    return side;
}

/* Returns the contact side of two objects */
int hit_get_object_contact_side(Obj *obj_a, Obj *obj_b)
{
    return hit_dispatch_shape_pair(obj_a->shape, obj_b->shape, &obj_a->volume, &obj_b->volume);
}

/* Returns the top height of a 16-bit body volume in the world */
float hit_get_raw_volume_top(char kind, short *raw, Obj *obj)
{
    SphereVolume sphere;
    BoxVolume box;
    CylinderVolume cylinder;

    switch (kind & 15) {
    case SHAPE_SPHERE:
        conv_s16x4_to_f32(&sphere, raw);
        hit_load_sphere_world(obj, &sphere, &sphere);
        return sphere.centre.y + sphere.radius;
        break;
    case SHAPE_CYLINDER:
        conv_s16x5_to_f32(&cylinder, raw);
        hit_load_cylinder_world(obj, &cylinder, &cylinder);
        return cylinder.centre.y + cylinder.height;
        break;
    case SHAPE_BOX:
        conv_s16x6_to_f32(&box, raw);
        hit_load_box_world(obj, &box, &box);
        return box.centre.y + box.half.y;
        break;
    }
}

/* Returns the top height of a volume */
float hit_get_volume_top(char kind, void *volume)
{
    SphereVolume sphere;
    BoxVolume box;
    CylinderVolume cylinder;

    switch (kind & 15) {
    case SHAPE_SPHERE:
        sphere = *(SphereVolume *)volume;
        return sphere.centre.y + sphere.radius;
    case SHAPE_CYLINDER:
        cylinder = *(CylinderVolume *)volume;
        return cylinder.centre.y + cylinder.height;
    case SHAPE_BOX:
        box = *(BoxVolume *)volume;
        return box.centre.y + box.half.y;
    }
}

/* Returns the radius of a 16-bit cylinder */
float hit_get_raw_cylinder_radius(short *raw)
{
    float cylinder[5];

    conv_s16x5_to_f32(cylinder, raw);
    return cylinder[3];
}

/* Returns the bottom height of a 16-bit body volume in the world */
float hit_get_raw_volume_bottom(char kind, short *raw, Obj *obj)
{
    SphereVolume sphere;
    BoxVolume box;
    CylinderVolume cylinder;

    switch (kind & 15) {
    case SHAPE_SPHERE:
        conv_s16x4_to_f32(&sphere, raw);
        hit_load_sphere_world(obj, &sphere, &sphere);
        return sphere.centre.y - sphere.radius;
        break;
    case SHAPE_CYLINDER:
        conv_s16x5_to_f32(&cylinder, raw);
        hit_load_cylinder_world(obj, &cylinder, &cylinder);
        return cylinder.centre.y - cylinder.height;
        break;
    case SHAPE_BOX:
        conv_s16x6_to_f32(&box, raw);
        hit_load_box_world(obj, &box, &box);
        return box.centre.y - box.half.y;
        break;
    }
}

/* Returns the bottom height of a volume */
float hit_get_volume_bottom(char kind, void *volume)
{
    SphereVolume sphere;
    BoxVolume box;
    CylinderVolume cylinder;

    switch (kind & 15) {
    case SHAPE_SPHERE:
        sphere = *(SphereVolume *)volume;
        return sphere.centre.y - sphere.radius;
    case SHAPE_CYLINDER:
        cylinder = *(CylinderVolume *)volume;
        return cylinder.centre.y - cylinder.height;
    case SHAPE_BOX:
        box = *(BoxVolume *)volume;
        return box.centre.y - box.half.y;
    }
}

/* Returns the raw body volume of an object and its kind with flags */
int hit_get_body_entry_and_kind(void **out, Obj *obj)
{
    SphereVolume sphere;
    BoxVolume box;
    CylinderVolume cylinder;
    PartEntry *entry;

    entry = hit_find_part_entry(obj, 1, obj->hit_b, 0);
    switch (entry->kind & 15) {
    case SHAPE_BOX:
        *out = hit_get_box_entry(obj, entry->index, &box);
        break;
    case SHAPE_CYLINDER:
        *out = hit_get_cylinder_entry(obj, entry->index, &cylinder);
        break;
    case SHAPE_SPHERE:
        *out = hit_get_sphere_entry(obj, entry->index, &sphere);
        break;
    }
    return entry->kind;
}

/* Returns the world top or bottom of the body of an object */
float hit_get_body_top_or_bottom(Obj *obj, char bottom)
{
    SphereVolume sphere;
    BoxVolume box;
    CylinderVolume cylinder;
    PartEntry *entry;
    short *raw;

    entry = hit_find_part_entry(obj, 1, obj->hit_b, 0);
    switch (entry->kind & 15) {
    case SHAPE_BOX:
        raw = hit_get_box_entry(obj, entry->index, &box);
        break;
    case SHAPE_CYLINDER:
        raw = hit_get_cylinder_entry(obj, entry->index, &cylinder);
        break;
    case SHAPE_SPHERE:
        raw = hit_get_sphere_entry(obj, entry->index, &sphere);
        break;
    }
    if (!bottom) {
        return hit_get_raw_volume_top(entry->kind, raw, obj);
    } else {
        return hit_get_raw_volume_bottom(entry->kind, raw, obj);
    }
}

/* Returns the body height of an object */
float hit_get_body_height(Obj *obj)
{
    return hit_get_body_top_or_bottom(obj, 0) - hit_get_body_top_or_bottom(obj, 1);
}

/* Tests whether an object has an object or stage contact */
int hit_has_any_contact(Obj *obj)
{
    if (obj->ncontacts || obj->nwalls) {
        return 1;
    }
    return 0;
}

/* Returns the raw body volume of an object and its shape */
char hit_get_body_entry_and_shape(Obj *obj, void **out)
{
    SphereVolume sphere;
    BoxVolume box;
    CylinderVolume cylinder;
    PartEntry *entry;

    entry = hit_find_part_entry(obj, 1, obj->hit_b, 0);
    switch (entry->kind & 15) {
    case SHAPE_BOX:
        *out = hit_get_box_entry(obj, entry->index, &box);
        break;
    case SHAPE_CYLINDER:
        *out = hit_get_cylinder_entry(obj, entry->index, &cylinder);
        break;
    case SHAPE_SPHERE:
        *out = hit_get_sphere_entry(obj, entry->index, &sphere);
        break;
    }
    return (entry->kind & 15);
}

/* Returns the first side contact of an object with objects or the stage */
int hit_get_wall_contact_side(Obj *obj)
{
    SphereVolume sphere;
    BoxVolume box;
    CylinderVolume cylinder;
    PartEntry *entry;
    void *volume;
    int i;
    int side;

    entry = hit_find_part_entry(obj, 1, obj->hit_b, 0);
    switch (entry->kind & 15) {
    case SHAPE_BOX:
        hit_get_box_entry(obj, entry->index, &box);
        hit_load_box_world(obj, &box, &box);
        volume = &box;
        break;
    case SHAPE_CYLINDER:
        hit_get_cylinder_entry(obj, entry->index, &cylinder);
        hit_load_cylinder_world(obj, &cylinder, &cylinder);
        volume = &cylinder;
        break;
    case SHAPE_SPHERE:
        hit_get_sphere_entry(obj, entry->index, &sphere);
        hit_load_sphere_world(obj, &sphere, &sphere);
        volume = &sphere;
        break;
    }
    for (i = 0; i < obj->ncontacts; i++) {
        if ((signed char)(side = hit_test_part_vs_slot(entry->kind, obj->hit_shape[i], volume,
                                                       obj->contact_vol[i], obj->contacts[i])) >=
            4) {
            return side;
        }
    }
    for (i = 0; i < obj->nwalls; i++) {
        if ((signed char)(side = hit_dispatch_shape_pair(entry->kind, obj->wall_shape[i], volume,
                                                         obj->stage_volume[i])) >= 4) {
            return side;
        }
    }
    return 0;
}

/* Returns the first wall side (4 or more) that the body of the object touches, among its contacts with fighters
   and stage objects and then with the stage; 0 when it is free. */
int hit_probe_object_vs_slots(Obj *obj)
{
    SphereVolume sphere;
    BoxVolume box;
    CylinderVolume cylinder;
    PartEntry *entry;
    void *volume;
    int i;
    int side;

    entry = hit_find_part_entry(obj, 1, obj->hit_b, 0);
    switch (entry->kind & 15) {
    case SHAPE_BOX:
        hit_get_box_entry(obj, entry->index, &box);
        hit_load_box_world(obj, &box, &box);
        volume = &box;
        break;
    case SHAPE_CYLINDER:
        hit_get_cylinder_entry(obj, entry->index, &cylinder);
        hit_load_cylinder_world(obj, &cylinder, &cylinder);
        volume = &cylinder;
        break;
    case SHAPE_SPHERE:
        hit_get_sphere_entry(obj, entry->index, &sphere);
        hit_load_sphere_world(obj, &sphere, &sphere);
        volume = &sphere;
        break;
    }
    for (i = 0; i < obj->ncontacts; i++) {
        if (obj->contacts[i]->cls == OBJ_CLASS_FIGHTER ||
            obj->contacts[i]->cls == OBJ_CLASS_FIGHTER_FX ||
            obj->contacts[i]->cls == OBJ_CLASS_STAGE) {
            if ((signed char)(side = hit_test_part_vs_slot(entry->kind, obj->hit_shape[i], volume,
                                                           obj->contact_vol[i],
                                                           obj->contacts[i])) >= 4) {
                return side;
            }
        }
    }
    for (i = 0; i < obj->nwalls; i++) {
        if ((signed char)(side = hit_dispatch_shape_pair(entry->kind, obj->wall_shape[i], volume,
                                                         obj->stage_volume[i])) >= 4) {
            return side;
        }
    }
    return 0;
}

/* Like hit_get_wall_contact_side but only counts object classes 1 and 2 */
int hit_get_solid_wall_contact_side(Obj *obj)
{
    SphereVolume sphere;
    BoxVolume box;
    CylinderVolume cylinder;
    PartEntry *entry;
    void *volume;
    int i;
    int side;

    entry = hit_find_part_entry(obj, 1, obj->hit_b, 0);
    switch (entry->kind & 15) {
    case SHAPE_BOX:
        hit_get_box_entry(obj, entry->index, &box);
        hit_load_box_world(obj, &box, &box);
        volume = &box;
        break;
    case SHAPE_CYLINDER:
        hit_get_cylinder_entry(obj, entry->index, &cylinder);
        hit_load_cylinder_world(obj, &cylinder, &cylinder);
        volume = &cylinder;
        break;
    case SHAPE_SPHERE:
        hit_get_sphere_entry(obj, entry->index, &sphere);
        hit_load_sphere_world(obj, &sphere, &sphere);
        volume = &sphere;
        break;
    }
    for (i = 0; i < obj->ncontacts; i++) {
        if (obj->contacts[i]->cls == OBJ_CLASS_FIGHTER_FX ||
            obj->contacts[i]->cls == OBJ_CLASS_STAGE) {
            if ((signed char)(side = hit_test_part_vs_slot(entry->kind, obj->hit_shape[i], volume,
                                                           obj->contact_vol[i],
                                                           obj->contacts[i])) >= 4) {
                return side;
            }
        }
    }
    for (i = 0; i < obj->nwalls; i++) {
        if ((signed char)(side = hit_dispatch_shape_pair(entry->kind, obj->wall_shape[i], volume,
                                                         obj->stage_volume[i])) >= 4) {
            return side;
        }
    }
    return 0;
}

/* Tests a point against a stage box. */
int stage_point_in_box(Vec3 *point, BoxVolume *box)
{
    if (!(box->centre.x - box->half.x > point->x) && !(point->x > box->centre.x + box->half.x) &&
        !(box->centre.z - box->half.z > point->z) && !(point->z > box->centre.z + box->half.z) &&
        !(box->centre.y - box->half.y > point->y) && !(point->y > box->centre.y + box->half.y)) {
        return 1;
    }
    return 0;
}

/* Tests a point against a stage cylinder. */
int stage_point_in_cylinder(Vec3 *point, CylinderVolume *cylinder)
{
    float dx, dz, depth;

    depth = cylinder->radius - math_signed_sqrt((dx = cylinder->centre.x - point->x) * dx +
                                                (dz = cylinder->centre.z - point->z) * dz);
    if (!(depth < 0.0f) && !(cylinder->centre.y - cylinder->height > point->y) &&
        !(point->y > cylinder->centre.y + cylinder->height)) {
        return 1;
    }
    return 0;
}

/* Tests a point against a stage sphere. */
int stage_point_in_sphere(Vec3 *point, SphereVolume *sphere)
{
    float dx, dz, dy, depth;

    depth = sphere->radius - math_signed_sqrt((dx = sphere->centre.x - point->x) * dx +
                                              (dy = sphere->centre.y - point->y) * dy +
                                              (dz = sphere->centre.z - point->z) * dz);
    if (!(depth < 0.0f)) {
        return 1;
    }
    return 0;
}

/* Tests whether a point, lowered by 1, lies in a stage volume of type `id`. */
int stage_point_in_volume_id(Vec3 *point, char id)
{
    Vec3 probe;
    int i;
    BoxVolume *box;
    CylinderVolume *cylinder;
    SphereVolume *sphere;
    signed char *entry;

    probe = *point;
    probe.y -= 1.0f;
    for (i = 0; i < k_stage_volume_counts[g_game_state.stage].boxes; i++) {
        box = &k_stage_box_volumes[g_game_state.stage][i];
        entry = k_stage_box_refs[g_game_state.stage][i];
        if (stage_point_in_box(&probe, box) && entry[1] == id) {
            return 1;
        }
    }
    for (i = 0; i < k_stage_volume_counts[g_game_state.stage].cylinders; i++) {
        cylinder = &k_stage_cylinder_volumes[g_game_state.stage][i];
        entry = k_stage_cylinder_refs[g_game_state.stage][i];
        if (stage_point_in_cylinder(&probe, cylinder) && entry[1] == id) {
            return 1;
        }
    }
    for (i = 0; i < k_stage_volume_counts[g_game_state.stage].spheres; i++) {
        sphere = &k_stage_sphere_volumes[g_game_state.stage][i];
        entry = k_stage_sphere_refs[g_game_state.stage][i];
        if (stage_point_in_sphere(&probe, sphere) && entry[1] == id) {
            return 1;
        }
    }
    return 0;
}
