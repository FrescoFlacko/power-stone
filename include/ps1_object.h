/* ps1_object.h: the common game object.

   Everything that lives in the world (effects, items, stage pieces, the two fighters) starts with this 0x31C-byte record.
   obj_create(cls, where, nparts, part_kind) takes one from the pool, links it into the list of its class (where: 0 head, 1 tail) and
   allocates its parts;
   from then on `update` runs once per frame and usually switches on `state`. */
#ifndef PS1_OBJECT_H
#define PS1_OBJECT_H

#include "../include/ps1_types.h"

typedef struct GameObject GameObject;

/* A drawable part of an object: a model or a sprite with its own transform. */
typedef struct ObjPart ObjPart;
struct ObjPart {
    unsigned char active; /* 0x000 */
    unsigned char f01; /* 0x001 */
    short flags; /* 0x002 */
    Vec3 pos; /* 0x004 */
    Rot3 rot; /* 0x010 */
    Vec3 scale; /* 0x01C */
    Vec3 vel; /* 0x028 */
    Rot3 rvel; /* 0x034 */
    Color color; /* 0x040 */
    float mtx[16]; /* 0x050 */
    void *mtx_ptr; /* 0x090 */
    float frame; /* 0x094 */
    float size; /* 0x098 */
    int model; /* 0x09C nlObj address set by obj_part_set_model */
};

/* Placement record of a stage object (tables in the stage data). */
typedef struct StageRec StageRec;
struct StageRec {
    signed char type; /* 0x000 1, 2, 3, 4, 8, 11, 12, 13, 15 */
    signed char f1; /* 0x001 */
    signed char model; /* 0x002 */
    signed char f3; /* 0x003 */
    signed char hit_a; /* 0x004 */
    signed char hit_b; /* 0x005 */
    signed char rec_index; /* 0x006 */
    signed char gimmick; /* 0x007 index into the gimmick spawner table */
    signed char f8; /* 0x008 */
    signed char f9; /* 0x009 */
};

struct GameObject {
    unsigned char active; /* 0x000 0 = free slot */
    unsigned char visible; /* 0x001 */
    unsigned char cls; /* 0x002 list index 0..9 (obj_create's first argument) */
    signed char slot; /* 0x003 owner's player slot 0/1; 2 = none */
    signed char kind; /* 0x004 kind or subtype */
    unsigned char prio; /* 0x005 draw priority, usually 0x19 */
    short flags; /* 0x006 draw/update mask, 0x80 = skipped by the draw pass */
    signed char state; /* 0x008 every update function switches on it */
    signed char sub; /* 0x009 */
    signed char step; /* 0x00A */
    signed char step2; /* 0x00B */
    signed char f0c; /* 0x00C */
    signed char f0d; /* 0x00D */
    signed char f0e; /* 0x00E */
    signed char f0f; /* 0x00F */
    void (*update)(GameObject *); /* 0x010 */
    GameObject *prev; /* 0x014 links of the class list */
    GameObject *next; /* 0x018 */
    GameObject *owner; /* 0x01C the fighter (or object) that spawned it */
    Vec3 pos; /* 0x020 */
    Rot3 rot; /* 0x02C 0x10000 = 360 degrees */
    Vec3 vel; /* 0x038 */
    Vec3 acc; /* 0x044 acc.y = gravity */
    Vec3 scale; /* 0x050 */
    float alpha; /* 0x05C */
    Vec3 tint; /* 0x060 */
    float mtx[16]; /* 0x06C */
    char _pad0AC[0xEC - 0xAC];
    short timer; /* 0x0EC countdown of nearly every state */
    short count_a; /* 0x0EE */
    short count_b; /* 0x0F0 */
    short count_c; /* 0x0F2 */
    void *attack_rec; /* 0x0F4 own move record */
    void *recv_rec; /* 0x0F8 record of the attack received */
    char _pad0FC[0x100 - 0xFC];
    signed char record_id; /* 0x100 obj_set_record */
    signed char hit_a; /* 0x101 */
    signed char hit_b; /* 0x102 */
    signed char f103; /* 0x103 */
    signed char f104; /* 0x104 */
    signed char hit_on[3]; /* 0x105 hit box enables */
    signed char hit_count; /* 0x108 */
    signed char f109; /* 0x109 */
    signed char hit_effect_on; /* 0x10A */
    signed char hitstop; /* 0x10B frames of hit stop */
    Vec3 hit_pos; /* 0x10C */
    void *attach_mtx; /* 0x118 joint matrix it is attached to */
    GameObject *hits[10]; /* 0x11C victims of the current attack */
    signed char nhits; /* 0x144 */
    char _pad145[0x248 - 0x145];
    signed char shape; /* 0x248 */
    char _pad249[0x24C - 0x249];
    float volume[6]; /* 0x24C */
    char _pad264[0x270 - 0x264];
    float f270; /* 0x270 */
    float ground_contact; /* 0x274 > 0 on the ground */
    float f278; /* 0x278 */
    signed char surface_type; /* 0x27C */
    char _pad27D[0x280 - 0x27D];
    void *contact_vol[5]; /* 0x280 */
    GameObject *contacts[5]; /* 0x294 */
    signed char ncontacts; /* 0x2A8 */
    signed char contact_shape[5]; /* 0x2A9 */
    signed char wall_type[10]; /* 0x2AE */
    signed char wall_shape[8]; /* 0x2B8 */
    void *wall_vol[5]; /* 0x2C0 */
    float ground_height; /* 0x2D4 */
    signed char nwalls; /* 0x2D8 */
    signed char special_flag; /* 0x2D9 */
    signed char f2da; /* 0x2DA */
    signed char f2db; /* 0x2DB */
    signed char nparts; /* 0x2DC obj_create */
    signed char part_kind; /* 0x2DD */
    char _pad2DE[0x2E0 - 0x2DE];
    ObjPart *part[10]; /* 0x2E0 sprite/model children */
    StageRec *rec; /* 0x308 placement record (stage objects) */
    signed char item_kind; /* 0x30C */
    signed char mode; /* 0x30D items and stage objects */
    signed char f30e; /* 0x30E */
    signed char f30f; /* 0x30F */
    signed char touched[2]; /* 0x310 by player slot */
    signed char f312; /* 0x312 */
    signed char f313; /* 0x313 */
    signed char rec_index; /* 0x314 */
    signed char f315; /* 0x315 */
    char _pad316[0x31C - 0x316];
};

GAME_CHECK(check_objpart_size, sizeof(ObjPart) == 0xA0);
GAME_CHECK(check_gameobject_size, sizeof(GameObject) == 0x31C);

#endif
