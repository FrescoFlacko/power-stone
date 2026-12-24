/* @unit 0c04f044-0c04fa64 -macsave=1 -extra=a=400 */
/* AI ops that roll a number or pick an object as the goal. The four picks work the same way: collect the usable
   objects, sort them by twice the own distance minus that of the opponent, take the first. The register says if
   there was one; the goal stays when there was none. */
#define OWN_g_ai_slots
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern AiSlot g_ai_slots[2];
extern signed char pl_can_use_item(GameObject *o, GameObject *item);
extern signed char obj_power_stone_is_available(GameObject *item);
#define RAND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))
#define SLOT g_ai_slots[g_ai_cur_slot]
#define DIST(a, b)                                                           \
    math_signed_sqrt(((a)->pos.x - (b)->pos.x) * ((a)->pos.x - (b)->pos.x) + \
                     ((a)->pos.z - (b)->pos.z) * ((a)->pos.z - (b)->pos.z))

/* Op 25: a random number below `arg`. */
void ai_op25_get_random(void)
{
    SLOT.reg = RAND(*g_ai_pc++);
    SLOT.pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

/* Ops 26 to 28 clear the register and, like op 23, do not store the script position. */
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

/* Op 44: picks a stage object that can be carried (kinds 1 and 18). */
void ai_op44_pick_item(GameObject *obj)
{
    unsigned short count, i, j;
    float dist[64];
    GameObject *items[64];
    GameObject *candidate, *next, *swap_item;
    float swap_dist;
    short found;

    count = 0;
    candidate = g_obj_class_head[OBJ_CLASS_STAGE];
    for (; candidate != 0; candidate = next) {
        next = candidate->next;
        if (((signed char)candidate->active)) {
            if (candidate->kind == OBJ_KIND_CARRY || candidate->kind == 18) {
                if (pl_can_use_item(obj, candidate)) {
                    items[count] = candidate;
                    count++;
                }
            }
        }
    }
    for (i = 0; i < count; i++) {
        dist[i] = DIST(items[i], obj) * 2.0f - DIST(items[i], obj->owner);
    }
    for (i = 0; i < count; i++) {
        for (j = i; j < count; j++) {
            if (dist[j] < dist[i]) {
                swap_dist = dist[j];
                dist[j] = dist[i];
                dist[i] = swap_dist;
                swap_item = items[j];
                items[j] = items[i];
                items[i] = swap_item;
            }
        }
    }
    if (count) {
        candidate = items[0];
        found = 1;
    } else {
        candidate = (GameObject *)SLOT.goal_obj;
        found = 0;
    }
    SLOT.goal_obj = (Fighter *)candidate;
    SLOT.goal_pos.x = ((GameObject *)SLOT.goal_obj)->pos.x;
    SLOT.goal_pos.y = ((GameObject *)SLOT.goal_obj)->pos.y;
    SLOT.goal_pos.z = ((GameObject *)SLOT.goal_obj)->pos.z;
    SLOT.reg = found;
    SLOT.pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

/* Op 71: picks an intact object of kind 7. */
void ai_op71_pick_obj2_kind7(GameObject *obj)
{
    unsigned short count, i, j;
    float dist[16];
    GameObject *items[16];
    GameObject *candidate, *next, *swap_item;
    float swap_dist;
    short found;

    candidate = g_obj_class_head[OBJ_CLASS_STAGE];
    count = 0;
    for (; candidate != 0; candidate = next) {
        next = candidate->next;
        if (((signed char)candidate->active) && candidate->kind == 7 && candidate->mode == 0) {
            items[count] = candidate;
            count++;
        }
    }
    for (i = 0; i < count; i++) {
        dist[i] = DIST(items[i], obj) * 2.0f - DIST(items[i], obj->owner);
    }
    for (i = 0; i < count; i++) {
        for (j = i; j < count; j++) {
            if (dist[j] < dist[i]) {
                swap_dist = dist[j];
                dist[j] = dist[i];
                dist[i] = swap_dist;
                swap_item = items[j];
                items[j] = items[i];
                items[i] = swap_item;
            }
        }
    }
    if (count) {
        candidate = items[0];
        found = 1;
    } else {
        candidate = (GameObject *)SLOT.goal_obj;
        found = 0;
    }
    SLOT.goal_obj = (Fighter *)candidate;
    SLOT.goal_pos.x = ((GameObject *)SLOT.goal_obj)->pos.x;
    SLOT.goal_pos.y = ((GameObject *)SLOT.goal_obj)->pos.y;
    SLOT.goal_pos.z = ((GameObject *)SLOT.goal_obj)->pos.z;
    SLOT.reg = found;
    SLOT.pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

/* Op 70: picks an item that lies on the stage. */
void ai_op70_pick_obj3_kind6(GameObject *obj)
{
    unsigned short count, i, j;
    float dist[16];
    GameObject *items[16];
    GameObject *candidate, *next, *swap_item;
    float swap_dist;
    short found;

    candidate = g_obj_class_head[OBJ_CLASS_SHOT];
    count = 0;
    for (; candidate != 0; candidate = next) {
        next = candidate->next;
        if (((signed char)candidate->active) && candidate->kind == OBJ_KIND_ITEM &&
            candidate->mode == ITEM_MODE_FREE) {
            items[count] = candidate;
            count++;
        }
    }
    for (i = 0; i < count; i++) {
        dist[i] = DIST(items[i], obj) * 2.0f - DIST(items[i], obj->owner);
    }
    for (i = 0; i < count; i++) {
        for (j = i; j < count; j++) {
            if (dist[j] < dist[i]) {
                swap_dist = dist[j];
                dist[j] = dist[i];
                dist[i] = swap_dist;
                swap_item = items[j];
                items[j] = items[i];
                items[i] = swap_item;
            }
        }
    }
    if (count) {
        candidate = items[0];
        found = 1;
    } else {
        candidate = (GameObject *)SLOT.goal_obj;
        found = 0;
    }
    SLOT.goal_obj = (Fighter *)candidate;
    SLOT.goal_pos.x = ((GameObject *)SLOT.goal_obj)->pos.x;
    SLOT.goal_pos.y = ((GameObject *)SLOT.goal_obj)->pos.y;
    SLOT.goal_pos.z = ((GameObject *)SLOT.goal_obj)->pos.z;
    SLOT.reg = found;
    SLOT.pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

/* Op 62: picks a free power stone within 500 units of the opponent's height. */
void ai_op62_pick_obj3_kind5(GameObject *obj)
{
    unsigned short count, i, j;
    float dist[16];
    GameObject *items[16];
    GameObject *candidate, *next, *swap_item;
    float swap_dist;
    short found;

    candidate = g_obj_class_head[OBJ_CLASS_SHOT];
    count = 0;
    for (; candidate != 0; candidate = next) {
        next = candidate->next;
        if (((signed char)candidate->active) && candidate->kind == 5) {
            if (obj->owner->pos.y - obj->pos.y + 500.0f < 1000.0f) {
                if (obj_power_stone_is_available(candidate)) {
                    items[count] = candidate;
                    count++;
                }
            }
        }
    }
    for (i = 0; i < count; i++) {
        dist[i] = DIST(items[i], obj) * 2.0f - DIST(items[i], obj->owner);
    }
    for (i = 0; i < count; i++) {
        for (j = i; j < count; j++) {
            if (dist[j] < dist[i]) {
                swap_dist = dist[j];
                dist[j] = dist[i];
                dist[i] = swap_dist;
                swap_item = items[j];
                items[j] = items[i];
                items[i] = swap_item;
            }
        }
    }
    if (count) {
        candidate = items[0];
        found = 1;
    } else {
        candidate = (GameObject *)SLOT.goal_obj;
        found = 0;
    }
    SLOT.goal_obj = (Fighter *)candidate;
    SLOT.goal_pos.x = ((GameObject *)SLOT.goal_obj)->pos.x;
    SLOT.goal_pos.y = ((GameObject *)SLOT.goal_obj)->pos.y;
    SLOT.goal_pos.z = ((GameObject *)SLOT.goal_obj)->pos.z;
    SLOT.reg = found;
    SLOT.pc = g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}
