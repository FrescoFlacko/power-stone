/* @unit 0c058ef4-0c059718 -extra=a=400 -macsave=1 */
#include "game/globals.h"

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

void pl_reset_pair(void)
{
    Fighter *a, *b;

    memset(a = g_players, 0, sizeof(Fighter));
    memset(b = a + 1, 0, sizeof(Fighter));
    a->prev = 0;
    a->next = b;
    b->prev = a;
    b->next = 0;
    a->slot = 0;
    b->slot = 1;
    a->opponent = b;
    b->opponent = a;
}

void item_clear_state(void)
{
    memset(((char *)&g_item_state), 0, 0x334);
}

void game_clear_unread_work_block(void)
{
    memset(g_unread_work_block, 0, 0x60);
}

void game_reset_objects(void)
{
    item_clear_state();
    game_clear_unread_work_block();
    pl_reset_pair();
    obj_system_init();
}

GameObject *obj_pool_pop(void)
{
    register GameObject *o;

    o = g_obj_free_list;
    if (o == 0)
        return 0;
    g_obj_free_list = o->prev;
    return o;
}

void obj_release(GameObject *o)
{
    GameObject *next = o->next;

    memset(o, 0, sizeof(GameObject));
    o->next = next;
    o->prev = g_obj_free_list;
    g_obj_free_list = o;
}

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

void obj_release_all(void)
{
    register GameObject *o, *next;
    register short i;

    for (i = 0; i < 10; i++) {
        for (o = g_obj_class_head[i]; o != 0; o = next) {
            next = o->next;
            obj_release(o);
        }
        g_obj_class_head[i] = 0;
        g_obj_class_tail[i] = 0;
    }
}

void obj_release_class(int cls)
{
    register GameObject *o, *next;

    for (o = g_obj_class_head[cls]; o != 0; o = next) {
        next = o->next;
        obj_release(o);
    }
    g_obj_class_head[cls] = 0;
    g_obj_class_tail[cls] = 0;
}

void obj_release_all_but_class(int cls)
{
    register GameObject *o, *next;
    register short i;

    for (i = 0; i < 10; i++) {
        if (i != cls) {
            for (o = g_obj_class_head[i]; o != 0; o = next) {
                next = o->next;
                obj_release(o);
            }
            g_obj_class_head[i] = 0;
            g_obj_class_tail[i] = 0;
        }
    }
}

GameObject *obj_create(int cls, int where, int count, int type)
{
    register GameObject *o, *old;
    register int i;

    if ((o = obj_pool_pop()) == 0)
        return 0;
    o->cls = cls;
    switch (where) {
    case 0:
        old = g_obj_class_head[cls];
        o->next = old;
        g_obj_class_head[cls] = o;
        o->prev = 0;
        if (old == 0)
            g_obj_class_tail[cls] = o;
        else
            old->prev = o;
        break;
    case 1:
        old = g_obj_class_tail[cls];
        o->prev = old;
        g_obj_class_tail[cls] = o;
        o->next = 0;
        if (old == 0)
            g_obj_class_head[cls] = o;
        else
            old->next = o;
    }
    o->part_kind = type;
    for (i = 0; i < count; i++) {
        switch (o->part_kind) {
        case 0:
            ((void **)o->part)[i] = part_alloc0();
            break;
        case 1:
            ((void **)o->part)[i] = part_alloc1();
            break;
        case 2:
            ((void **)o->part)[i] = part_alloc2();
            break;
        }
        if (((void **)o->part)[i] == 0) {
            obj_destroy(o);
            return 0;
        }
        o->nparts++;
    }
    return o;
}

GameObject *obj_create_beside(int cls, GameObject *ref, int where, int count, int type)
{
    register GameObject *o, *old;
    register int i;

    if ((o = obj_pool_pop()) == 0)
        return 0;
    o->cls = cls;
    switch (where) {
    case 0:
        old = ref->prev;
        if (old == 0)
            g_obj_class_head[cls] = o;
        else
            old->next = o;
        o->prev = old;
        o->next = ref;
        ref->prev = o;
        break;
    case 1:
        old = ref->next;
        if (old == 0)
            g_obj_class_tail[cls] = o;
        else
            old->prev = o;
        o->next = old;
        o->prev = ref;
        ref->next = o;
    }
    o->part_kind = type;
    for (i = 0; i < count; i++) {
        switch (o->part_kind) {
        case 0:
            ((void **)o->part)[i] = part_alloc0();
            break;
        case 1:
            ((void **)o->part)[i] = part_alloc1();
            break;
        case 2:
            ((void **)o->part)[i] = part_alloc2();
            break;
        }
        if (((void **)o->part)[i] == 0) {
            obj_destroy(o);
            return 0;
        }
        o->nparts++;
    }
    return o;
}

void obj_destroy(register GameObject *o)
{
    register int i;
    register GameObject *p;

    for (i = 0; i < o->nparts; i++) {
        switch (o->part_kind) {
        case 0:
            part_free0(((void **)o->part)[i]);
            break;
        case 1:
            part_free1(((void **)o->part)[i]);
            break;
        case 2:
            part_free2(((void **)o->part)[i]);
            break;
        }
    }
    if (o->prev == 0) {
        p = o->next;
        g_obj_class_head[((signed char)o->cls)] = p;
        if (p == 0)
            g_obj_class_tail[((signed char)o->cls)] = 0;
        else
            p->prev = 0;
    } else if (o->next == 0) {
        p = o->prev;
        g_obj_class_tail[((signed char)o->cls)] = p;
        p->next = 0;
    } else {
        p = o->prev;
        p->next = o->next;
        p = o->next;
        p->prev = o->prev;
    }
    obj_release(o);
}

void obj_update_matrices_class(int cls)
{
    register GameObject *o, *next;
    void (*fn)(GameObject *);
    register int mask;

    for (o = g_obj_class_head[cls], fn = mdl_setup_part_matrices, mask = 0x80; o != 0; o = next) {
        next = o->next;
        if (((char)o->active))
            if ((((unsigned short)o->flags) & mask) == 0)
                fn(o);
    }
}

void obj_update_matrices_displaced(int cls)
{
    register GameObject *o, *next;
    void (*fn)(GameObject *);
    register int mask;

    for (o = g_obj_class_head[cls], fn = mdl_setup_part_matrices, mask = 0x80; o != 0; o = next) {
        next = o->next;
        if (((char)o->active)) {
            if (o->f270 || o->ground_contact || o->f278) {
                if ((((unsigned short)o->flags) & mask) == 0)
                    fn(o);
            }
        }
    }
}

void obj_tick_class(int cls)
{
    register GameObject *o;

    for (o = g_obj_class_head[cls]; o != 0; o = o->next) {
        if (((char)o->active) != 0)
            o->update(o);
    }
}

void obj_tick_all(void)
{
    game_update_fighters();
    item_director_tick();
    obj_tick_class(2);
    obj_tick_class(3);
    obj_tick_class(4);
    obj_tick_class(0);
    obj_tick_class(1);
    obj_tick_class(5);
    obj_tick_class(6);
    obj_tick_class(7);
}

void part_pool0_init(void)
{
    register int i;

    for (i = 0; i < 300; i++) {
        memset(&g_part0_pool[i], 0, sizeof(Part0));
        g_part0_free_stack[i] = &g_part0_pool[i];
    }
    g_part0_free_count = 300;
}

Part0 *part_alloc0(void)
{
    if (g_part0_free_count != 0)
        return g_part0_free_stack[--g_part0_free_count];
    return 0;
}

void part_free0(Part0 *p)
{
    memset(p, 0, sizeof(Part0));
    g_part0_free_stack[g_part0_free_count++] = p;
}

void part_pool1_init(void)
{
    register int i;

    for (i = 0; i < 15; i++) {
        memset(&g_part1_pool[i], 0, sizeof(Part1));
        g_part1_free_stack[i] = &g_part1_pool[i];
    }
    g_part1_free_count = 15;
}

Part1 *part_alloc1(void)
{
    if (g_part1_free_count != 0)
        return g_part1_free_stack[--g_part1_free_count];
    return 0;
}

void part_free1(Part1 *p)
{
    memset(p, 0, sizeof(Part1));
    g_part1_free_stack[g_part1_free_count++] = p;
}

void part_pool2_init(void)
{
    register int i;

    for (i = 0; i < 30; i++) {
        memset(&g_part2_pool[i], 0, sizeof(Part2));
        g_part2_free_stack[i] = &g_part2_pool[i];
    }
    g_part2_free_count = 30;
}

Part2 *part_alloc2(void)
{
    if (g_part2_free_count != 0)
        return g_part2_free_stack[--g_part2_free_count];
    return 0;
}

void part_free2(Part2 *p)
{
    memset(p, 0, sizeof(Part2));
    g_part2_free_stack[g_part2_free_count++] = p;
}
