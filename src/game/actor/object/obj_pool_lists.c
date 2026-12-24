/* @unit 0c058ef4-0c059718 -extra=a=400 -macsave=1 */
/* Game objects: a pool of 100 objects, one list for each of the ten classes, and three pools of model parts. The
   class lists fix the update order of the frame. */
#include "game/globals.h"
#include "../include/ps1_constants.h"

typedef struct {
    char m[0xA4];
} Part0;
typedef struct {
    char m[0x9B8];
} Part1;
typedef struct {
    char m[0xC0];
} Part2;
extern Part0 g_part0_pool[300], *g_part0_free_stack[300];
extern Part1 g_part1_pool[15], *g_part1_free_stack[15];
extern Part2 g_part2_pool[30], *g_part2_free_stack[30];
extern void *memset(void *p, int c, unsigned int n);
extern void mdl_setup_part_matrices(GameObject *o);
extern void game_update_fighters(void);
extern void item_director_tick(void);
void obj_system_init(void);
void obj_destroy(GameObject *o);
void part_pool0_init(void);
Part0 *part_alloc0(void);
void part_free0(Part0 *p);
void part_pool1_init(void);
Part1 *part_alloc1(void);
void part_free1(Part1 *p);
void part_pool2_init(void);
Part2 *part_alloc2(void);
void part_free2(Part2 *p);

#define MASK (unsigned short)0x80

/* Clears both fighters and links them to each other. */
void pl_reset_pair(void)
{
    Fighter *first, *second;

    memset(first = g_players, 0, sizeof(Fighter));
    memset(second = first + 1, 0, sizeof(Fighter));
    first->prev = 0;
    first->next = second;
    second->prev = first;
    second->next = 0;
    first->slot = 0;
    second->slot = 1;
    first->opponent = second;
    second->opponent = first;
}

/* Clears the state of the item director. */
void item_clear_state(void)
{
    memset(((char *)&g_item_state), 0, 0x334);
}

/* Clears a 96 byte block (0c7f2998) that nothing else in the program refers to */
void game_clear_unread_work_block(void)
{
    memset(g_unread_work_block, 0, 0x60);
}

/* Clean start of a match: items, fighters, objects. */
void game_reset_objects(void)
{
    item_clear_state();
    game_clear_unread_work_block();
    pl_reset_pair();
    obj_system_init();
}

/* Takes an object from the free list, 0 if all 100 are in use. */
GameObject *obj_pool_pop(void)
{
    register GameObject *obj;

    obj = g_obj_free_list;
    if (obj == 0)
        return 0;
    g_obj_free_list = obj->prev;
    return obj;
}

/* Clears an object and puts it back on the free list. next survives, so that a caller can still walk its list. */
void obj_release(GameObject *obj)
{
    GameObject *next = obj->next;

    memset(obj, 0, sizeof(GameObject));
    obj->next = next;
    obj->prev = g_obj_free_list;
    g_obj_free_list = obj;
}

/* Empties the pools and the class lists. The free list is linked through prev. */
void obj_system_init(void)
{
    register int i;

    part_pool0_init();
    part_pool1_init();
    part_pool2_init();
    g_obj_free_list = g_obj_pool;
    for (i = 0; i < 100; i++) {
        memset(&g_obj_pool[i], 0, sizeof(GameObject));
        if (i + 1 != 100)
            g_obj_pool[i].prev = &g_obj_pool[i + 1];
    }
    for (i = 0; i < 10; i++) {
        g_obj_class_head[i] = 0;
        g_obj_class_tail[i] = 0;
    }
}

/* Releases every object of every class. The parts are not given back here. */
void obj_release_all(void)
{
    register GameObject *obj, *next;
    register short i;

    for (i = 0; i < 10; i++) {
        for (obj = g_obj_class_head[i]; obj != 0; obj = next) {
            next = obj->next;
            obj_release(obj);
        }
        g_obj_class_head[i] = 0;
        g_obj_class_tail[i] = 0;
    }
}

/* Releases every object of a class. */
void obj_release_class(int list)
{
    register GameObject *obj, *next;

    for (obj = g_obj_class_head[list]; obj != 0; obj = next) {
        next = obj->next;
        obj_release(obj);
    }
    g_obj_class_head[list] = 0;
    g_obj_class_tail[list] = 0;
}

/* Releases the objects of all other classes. */
void obj_release_all_but_class(int list)
{
    register GameObject *obj, *next;
    register short i;

    for (i = 0; i < 10; i++) {
        if (i != list) {
            for (obj = g_obj_class_head[i]; obj != 0; obj = next) {
                next = obj->next;
                obj_release(obj);
            }
            g_obj_class_head[i] = 0;
            g_obj_class_tail[i] = 0;
        }
    }
}

/* Takes an object from the pool, puts it into the list of its class (where: 0 = in front, 1 = at the end) and
   gives it count parts of a kind: 0, 1 or 2 for the three part pools. Returns 0 if objects or parts run out. */
GameObject *obj_create(int list, int where, int count, int type)
{
    register GameObject *obj, *old;
    register int i;

    if ((obj = obj_pool_pop()) == 0)
        return 0;
    obj->cls = list;
    switch (where) {
    case 0:
        old = g_obj_class_head[list];
        obj->next = old;
        g_obj_class_head[list] = obj;
        obj->prev = 0;
        if (old == 0)
            g_obj_class_tail[list] = obj;
        else
            old->prev = obj;
        break;
    case 1:
        old = g_obj_class_tail[list];
        obj->prev = old;
        g_obj_class_tail[list] = obj;
        obj->next = 0;
        if (old == 0)
            g_obj_class_head[list] = obj;
        else
            old->next = obj;
    }
    obj->part_kind = type;
    for (i = 0; i < count; i++) {
        switch (obj->part_kind) {
        case 0:
            ((void **)obj->part)[i] = part_alloc0();
            break;
        case 1:
            ((void **)obj->part)[i] = part_alloc1();
            break;
        case 2:
            ((void **)obj->part)[i] = part_alloc2();
            break;
        }
        if (((void **)obj->part)[i] == 0) {
            obj_destroy(obj);
            return 0;
        }
        obj->nparts++;
    }
    return obj;
}

/* Same as obj_create, but the place in the list is right before (0) or right after (1) another object. */
GameObject *obj_create_beside(int list, GameObject *ref, int where, int count, int type)
{
    register GameObject *obj, *old;
    register int i;

    if ((obj = obj_pool_pop()) == 0)
        return 0;
    obj->cls = list;
    switch (where) {
    case 0:
        old = ref->prev;
        if (old == 0)
            g_obj_class_head[list] = obj;
        else
            old->next = obj;
        obj->prev = old;
        obj->next = ref;
        ref->prev = obj;
        break;
    case 1:
        old = ref->next;
        if (old == 0)
            g_obj_class_tail[list] = obj;
        else
            old->prev = obj;
        obj->next = old;
        obj->prev = ref;
        ref->next = obj;
    }
    obj->part_kind = type;
    for (i = 0; i < count; i++) {
        switch (obj->part_kind) {
        case 0:
            ((void **)obj->part)[i] = part_alloc0();
            break;
        case 1:
            ((void **)obj->part)[i] = part_alloc1();
            break;
        case 2:
            ((void **)obj->part)[i] = part_alloc2();
            break;
        }
        if (((void **)obj->part)[i] == 0) {
            obj_destroy(obj);
            return 0;
        }
        obj->nparts++;
    }
    return obj;
}

/* Gives back the parts, takes the object out of its class list and releases it. */
void obj_destroy(register GameObject *obj)
{
    register int i;
    register GameObject *other;

    for (i = 0; i < obj->nparts; i++) {
        switch (obj->part_kind) {
        case 0:
            part_free0(((void **)obj->part)[i]);
            break;
        case 1:
            part_free1(((void **)obj->part)[i]);
            break;
        case 2:
            part_free2(((void **)obj->part)[i]);
            break;
        }
    }
    if (obj->prev == 0) {
        other = obj->next;
        g_obj_class_head[((signed char)obj->cls)] = other;
        if (other == 0)
            g_obj_class_tail[((signed char)obj->cls)] = 0;
        else
            other->prev = 0;
    } else if (obj->next == 0) {
        other = obj->prev;
        g_obj_class_tail[((signed char)obj->cls)] = other;
        other->next = 0;
    } else {
        other = obj->prev;
        other->next = obj->next;
        other = obj->next;
        other->prev = obj->prev;
    }
    obj_release(obj);
}

/* Rebuilds the matrices of all objects of a class */
void obj_update_matrices_class(int list)
{
    register GameObject *obj, *next;
    void (*setup_matrices)(GameObject *);
    register int mask;

    for (obj = g_obj_class_head[list], setup_matrices = mdl_setup_part_matrices, mask = 0x80;
         obj != 0; obj = next) {
        next = obj->next;
        if (((char)obj->active))
            if ((((unsigned short)obj->flags) & mask) == 0)
                setup_matrices(obj);
    }
}

/* Rebuilds the matrices of objects pushed during this frame */
void obj_update_matrices_displaced(int list)
{
    register GameObject *obj, *next;
    void (*setup_matrices)(GameObject *);
    register int mask;

    for (obj = g_obj_class_head[list], setup_matrices = mdl_setup_part_matrices, mask = 0x80;
         obj != 0; obj = next) {
        next = obj->next;
        if (((char)obj->active)) {
            if (obj->contact_x || obj->ground_contact || obj->contact_z) {
                if ((((unsigned short)obj->flags) & mask) == 0)
                    setup_matrices(obj);
            }
        }
    }
}

/* Calls the update function of every active object of a class. */
void obj_tick_class(int list)
{
    register GameObject *obj;

    for (obj = g_obj_class_head[list]; obj != 0; obj = obj->next) {
        if (((char)obj->active) != 0)
            obj->update(obj);
    }
}

/* One frame of the game world: the fighters and the item director first, then the classes in a fixed order. */
void obj_tick_all(void)
{
    game_update_fighters();
    item_director_tick();
    obj_tick_class(OBJ_CLASS_STAGE);
    obj_tick_class(OBJ_CLASS_SHOT);
    obj_tick_class(OBJ_CLASS_GIMMICK);
    obj_tick_class(OBJ_CLASS_FIGHTER);
    obj_tick_class(OBJ_CLASS_FIGHTER_FX);
    obj_tick_class(OBJ_CLASS_FX);
    obj_tick_class(OBJ_CLASS_DELAYED);
    obj_tick_class(OBJ_CLASS_FX_LATE);
}

/* Part pool 0: 300 parts, all free. */
void part_pool0_init(void)
{
    register int i;

    for (i = 0; i < 300; i++) {
        memset(&g_part0_pool[i], 0, sizeof(Part0));
        g_part0_free_stack[i] = &g_part0_pool[i];
    }
    g_part0_free_count = 300;
}

/* Takes a part of pool 0, or 0 if none is left. */
Part0 *part_alloc0(void)
{
    if (g_part0_free_count != 0)
        return g_part0_free_stack[--g_part0_free_count];
    return 0;
}

/* Clears a part and gives it back. */
void part_free0(Part0 *part)
{
    memset(part, 0, sizeof(Part0));
    g_part0_free_stack[g_part0_free_count++] = part;
}

/* Part pool 1: 15 parts, all free. */
void part_pool1_init(void)
{
    register int i;

    for (i = 0; i < 15; i++) {
        memset(&g_part1_pool[i], 0, sizeof(Part1));
        g_part1_free_stack[i] = &g_part1_pool[i];
    }
    g_part1_free_count = 15;
}

/* Takes a part of pool 1, or 0 if none is left. */
Part1 *part_alloc1(void)
{
    if (g_part1_free_count != 0)
        return g_part1_free_stack[--g_part1_free_count];
    return 0;
}

/* Clears a part and gives it back. */
void part_free1(Part1 *part)
{
    memset(part, 0, sizeof(Part1));
    g_part1_free_stack[g_part1_free_count++] = part;
}

/* Part pool 2: 30 parts, all free. */
void part_pool2_init(void)
{
    register int i;

    for (i = 0; i < 30; i++) {
        memset(&g_part2_pool[i], 0, sizeof(Part2));
        g_part2_free_stack[i] = &g_part2_pool[i];
    }
    g_part2_free_count = 30;
}

/* Takes a part of pool 2, or 0 if none is left. */
Part2 *part_alloc2(void)
{
    if (g_part2_free_count != 0)
        return g_part2_free_stack[--g_part2_free_count];
    return 0;
}

/* Clears a part and gives it back. */
void part_free2(Part2 *part)
{
    memset(part, 0, sizeof(Part2));
    g_part2_free_stack[g_part2_free_count++] = part;
}
