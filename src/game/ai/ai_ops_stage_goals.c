/* @unit 0c04fc3c-0c04fed8 -macsave=1 -extra=a=400 */
/* AI ops 53, 73 and 85: goals that depend on the stage. */
#define OWN_g_ai_slots
#define OWN_g_stage_id
#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern AiSlot g_ai_slots[2];
extern signed char g_stage_id;
#define RAND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))

/* AI op 53: sets the goal to the stage centre */
void ai_op53_set_goal_center(void)
{
    g_ai_slots[g_ai_cur_slot].goal_pos.x = 0.0f;
    g_ai_slots[g_ai_cur_slot].goal_pos.y = 0.0f;
    g_ai_slots[g_ai_cur_slot].goal_pos.z = 0.0f;
    g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

/* Op 73: a way point next to an L-shaped obstacle. The diagonal x = -z - 100 decides along which arm to walk, the
   height 400 whether to stay above or below. */
void ai_op73_set_goal_by_side(GameObject *obj)
{
    if (obj->pos.y < 400.0f) {
        if (obj->pos.x > -obj->pos.z + -100.0f) {
            g_ai_slots[g_ai_cur_slot].goal_pos.x = obj->pos.x;
            g_ai_slots[g_ai_cur_slot].goal_pos.y = 0.0f;
            g_ai_slots[g_ai_cur_slot].goal_pos.z = 300.0f;
        } else {
            g_ai_slots[g_ai_cur_slot].goal_pos.x = -550.0f;
            g_ai_slots[g_ai_cur_slot].goal_pos.y = 0.0f;
            g_ai_slots[g_ai_cur_slot].goal_pos.z = obj->pos.z;
        }
    } else {
        if (obj->pos.x > -obj->pos.z + -100.0f) {
            g_ai_slots[g_ai_cur_slot].goal_pos.x = obj->pos.x;
            g_ai_slots[g_ai_cur_slot].goal_pos.y = 0.0f;
            g_ai_slots[g_ai_cur_slot].goal_pos.z = -100.0f;
        } else {
            g_ai_slots[g_ai_cur_slot].goal_pos.x = 50.0f;
            g_ai_slots[g_ai_cur_slot].goal_pos.y = 0.0f;
            g_ai_slots[g_ai_cur_slot].goal_pos.z = obj->pos.z;
        }
    }
    g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}

/* Op 85: one of four points of the stage, by chance. */
void ai_op85_set_goal_stage_table(void)
{
    Vec3 *goals = g_ai_stage_pos_tbl[g_stage_id];
    int i = RAND(4);

    g_ai_slots[g_ai_cur_slot].goal_pos.x = goals[i].x;
    g_ai_slots[g_ai_cur_slot].goal_pos.y = goals[i].y;
    g_ai_slots[g_ai_cur_slot].goal_pos.z = goals[i].z;
    g_ai_slots[g_ai_cur_slot].pc = (unsigned short *)g_ai_pc;
    ai_clear_op_state();
    g_ai_run_flag = 1;
}
