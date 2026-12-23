/* @unit 0c04fc3c-0c04fed8 -macsave=1 -extra=a=400 */
#define OWN_g_ai_slots
#define OWN_g_stage_id
#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"

extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern AiSlot g_ai_slots[2];
extern signed char g_stage_id;
#define RAND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))

void ai_op53_set_goal_center(void)
{
    g_ai_slots[g_ai_cur_slot].goal_pos.x = 0.0f;
    g_ai_slots[g_ai_cur_slot].goal_pos.y = 0.0f;
    g_ai_slots[g_ai_cur_slot].goal_pos.z = 0.0f;
    g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op73_set_goal_by_side(GameObject *p)
{
    if (p->pos.y < 400.0f) {
        if (p->pos.x > -p->pos.z + -100.0f) {
            g_ai_slots[g_ai_cur_slot].goal_pos.x = p->pos.x;
            g_ai_slots[g_ai_cur_slot].goal_pos.y = 0.0f;
            g_ai_slots[g_ai_cur_slot].goal_pos.z = 300.0f;
        } else {
            g_ai_slots[g_ai_cur_slot].goal_pos.x = -550.0f;
            g_ai_slots[g_ai_cur_slot].goal_pos.y = 0.0f;
            g_ai_slots[g_ai_cur_slot].goal_pos.z = p->pos.z;
        }
    } else {
        if (p->pos.x > -p->pos.z + -100.0f) {
            g_ai_slots[g_ai_cur_slot].goal_pos.x = p->pos.x;
            g_ai_slots[g_ai_cur_slot].goal_pos.y = 0.0f;
            g_ai_slots[g_ai_cur_slot].goal_pos.z = -100.0f;
        } else {
            g_ai_slots[g_ai_cur_slot].goal_pos.x = 50.0f;
            g_ai_slots[g_ai_cur_slot].goal_pos.y = 0.0f;
            g_ai_slots[g_ai_cur_slot].goal_pos.z = p->pos.z;
        }
    }
    g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

void ai_op85_set_goal_stage_table(void)
{
    Vec3 *t = g_ai_stage_pos_tbl[g_stage_id];
    int i = RAND(4);

    g_ai_slots[g_ai_cur_slot].goal_pos.x = t[i].x;
    g_ai_slots[g_ai_cur_slot].goal_pos.y = t[i].y;
    g_ai_slots[g_ai_cur_slot].goal_pos.z = t[i].z;
    g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}
