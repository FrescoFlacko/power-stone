/* @unit 0c04f044-0c04fa64 -macsave=1 -extra=a=400 */
#define OWN_g_ai_slots
#include "game/globals.h"
#include "game/protos.h"

extern AiSlot g_ai_slots[2];
extern signed char pl_can_use_item(GameObject *o, GameObject *item);
extern signed char obj_power_stone_is_available(GameObject *item);
#define RAND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))
#define SLOT g_ai_slots[g_ai_cur_slot]
#define DIST(a, b)                                                           \
    math_signed_sqrt(((a)->pos.x - (b)->pos.x) * ((a)->pos.x - (b)->pos.x) + \
                     ((a)->pos.z - (b)->pos.z) * ((a)->pos.z - (b)->pos.z))

void ai_op25_get_random(void)
{
    SLOT.reg = RAND(*g_ai_pc++);
    SLOT.pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op26_clear_reg(void)
{
    SLOT.reg = 0;
}

void ai_op27_clear_reg(void)
{
    SLOT.reg = 0;
}

void ai_op28_clear_reg(void)
{
    SLOT.reg = 0;
}

void ai_op44_pick_item(GameObject *o)
{
    unsigned short n, i, j;
    float dist[64];
    GameObject *items[64];
    GameObject *p, *next, *q;
    float t;
    short found;

    n = 0;
    p = g_obj_class_head[2];
    for (; p != 0; p = next) {
        next = p->next;
        if (((signed char)p->active)) {
            if (p->kind == 1 || p->kind == 18) {
                if (pl_can_use_item(o, p)) {
                    items[n] = p;
                    n++;
                }
            }
        }
    }
    for (i = 0; i < n; i++) {
        dist[i] = DIST(items[i], o) * 2.0f - DIST(items[i], o->owner);
    }
    for (i = 0; i < n; i++) {
        for (j = i; j < n; j++) {
            if (dist[j] < dist[i]) {
                t = dist[j];
                dist[j] = dist[i];
                dist[i] = t;
                q = items[j];
                items[j] = items[i];
                items[i] = q;
            }
        }
    }
    if (n) {
        p = items[0];
        found = 1;
    } else {
        p = (GameObject *)SLOT.goal_obj;
        found = 0;
    }
    SLOT.goal_obj = (Fighter *)p;
    SLOT.goal_pos.x = ((GameObject *)SLOT.goal_obj)->pos.x;
    SLOT.goal_pos.y = ((GameObject *)SLOT.goal_obj)->pos.y;
    SLOT.goal_pos.z = ((GameObject *)SLOT.goal_obj)->pos.z;
    SLOT.reg = found;
    SLOT.pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op71_pick_obj2_kind7(GameObject *o)
{
    unsigned short n, i, j;
    float dist[16];
    GameObject *items[16];
    GameObject *p, *next, *q;
    float t;
    short found;

    p = g_obj_class_head[2];
    n = 0;
    for (; p != 0; p = next) {
        next = p->next;
        if (((signed char)p->active) && p->kind == 7 && p->mode == 0) {
            items[n] = p;
            n++;
        }
    }
    for (i = 0; i < n; i++) {
        dist[i] = DIST(items[i], o) * 2.0f - DIST(items[i], o->owner);
    }
    for (i = 0; i < n; i++) {
        for (j = i; j < n; j++) {
            if (dist[j] < dist[i]) {
                t = dist[j];
                dist[j] = dist[i];
                dist[i] = t;
                q = items[j];
                items[j] = items[i];
                items[i] = q;
            }
        }
    }
    if (n) {
        p = items[0];
        found = 1;
    } else {
        p = (GameObject *)SLOT.goal_obj;
        found = 0;
    }
    SLOT.goal_obj = (Fighter *)p;
    SLOT.goal_pos.x = ((GameObject *)SLOT.goal_obj)->pos.x;
    SLOT.goal_pos.y = ((GameObject *)SLOT.goal_obj)->pos.y;
    SLOT.goal_pos.z = ((GameObject *)SLOT.goal_obj)->pos.z;
    SLOT.reg = found;
    SLOT.pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op70_pick_obj3_kind6(GameObject *o)
{
    unsigned short n, i, j;
    float dist[16];
    GameObject *items[16];
    GameObject *p, *next, *q;
    float t;
    short found;

    p = g_obj_class_head[3];
    n = 0;
    for (; p != 0; p = next) {
        next = p->next;
        if (((signed char)p->active) && p->kind == 6 && p->mode == 0) {
            items[n] = p;
            n++;
        }
    }
    for (i = 0; i < n; i++) {
        dist[i] = DIST(items[i], o) * 2.0f - DIST(items[i], o->owner);
    }
    for (i = 0; i < n; i++) {
        for (j = i; j < n; j++) {
            if (dist[j] < dist[i]) {
                t = dist[j];
                dist[j] = dist[i];
                dist[i] = t;
                q = items[j];
                items[j] = items[i];
                items[i] = q;
            }
        }
    }
    if (n) {
        p = items[0];
        found = 1;
    } else {
        p = (GameObject *)SLOT.goal_obj;
        found = 0;
    }
    SLOT.goal_obj = (Fighter *)p;
    SLOT.goal_pos.x = ((GameObject *)SLOT.goal_obj)->pos.x;
    SLOT.goal_pos.y = ((GameObject *)SLOT.goal_obj)->pos.y;
    SLOT.goal_pos.z = ((GameObject *)SLOT.goal_obj)->pos.z;
    SLOT.reg = found;
    SLOT.pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op62_pick_obj3_kind5(GameObject *o)
{
    unsigned short n, i, j;
    float dist[16];
    GameObject *items[16];
    GameObject *p, *next, *q;
    float t;
    short found;

    p = g_obj_class_head[3];
    n = 0;
    for (; p != 0; p = next) {
        next = p->next;
        if (((signed char)p->active) && p->kind == 5) {
            if (o->owner->pos.y - o->pos.y + 500.0f < 1000.0f) {
                if (obj_power_stone_is_available(p)) {
                    items[n] = p;
                    n++;
                }
            }
        }
    }
    for (i = 0; i < n; i++) {
        dist[i] = DIST(items[i], o) * 2.0f - DIST(items[i], o->owner);
    }
    for (i = 0; i < n; i++) {
        for (j = i; j < n; j++) {
            if (dist[j] < dist[i]) {
                t = dist[j];
                dist[j] = dist[i];
                dist[i] = t;
                q = items[j];
                items[j] = items[i];
                items[i] = q;
            }
        }
    }
    if (n) {
        p = items[0];
        found = 1;
    } else {
        p = (GameObject *)SLOT.goal_obj;
        found = 0;
    }
    SLOT.goal_obj = (Fighter *)p;
    SLOT.goal_pos.x = ((GameObject *)SLOT.goal_obj)->pos.x;
    SLOT.goal_pos.y = ((GameObject *)SLOT.goal_obj)->pos.y;
    SLOT.goal_pos.z = ((GameObject *)SLOT.goal_obj)->pos.z;
    SLOT.reg = found;
    SLOT.pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}
