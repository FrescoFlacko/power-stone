/* @unit 0c087c34-0c087d60 -extra=a=400 */
/* Valgas: the hook that runs once per frame, and the steering of the big beam. */
#include "game/globals.h"
#include "../include/ps1_constants.h"

typedef struct {
    short count;
    signed char used;
} Work;
extern signed char pl_step_motion(Fighter *p);
extern void pl_start_motion(Fighter *p, int bank, int motion);
extern void pl_apply_velocity(Fighter *p);
extern void pl_apply_acceleration(Fighter *p);
extern void pl_apply_motion_translation(Fighter *p);
extern void pl_end_action_choose_state(Fighter *p);
extern signed char pl_landed(Fighter *p, float h);
extern char pl_get_hit_count_of_opponent(void *);
extern void pl_change_state(Fighter *p, int state, int arg);
extern int pl_angle_to_opponent(Fighter *p);
extern void snd_play_char_voice(Fighter *p, int id);
extern void snd_play_side_se(int side, int id);
extern void cam_set_shake_ramp(int a, int b);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern void pl_valgas_play_motion_sounds(Fighter *p);
extern int game_is_battle_active(void);
extern int pl_stick_dir_angle(Fighter *p);

/* Runs once per frame in every state. During the homing shells (power attack 2) it also watches the window for the
   next button press: X or Y inside it spends 240 gauge and makes the attack go on. */
int pl_valgas_frame_hook(Fighter *fighter)
{
    Work *work = &(*(Work *)fighter->work);
    Vec3 pos;

    pl_valgas_play_motion_sounds(fighter);
    if (fighter->state_id == PL_STATE_SPECIAL && fighter->attack_kind == POWER_ATTACK_GROUND_Y &&
        fighter->power_gauge && game_is_battle_active()) {
        if (fighter->step2 == 3 || fighter->step2 == 4) {
            if (work->count) {
                if (!work->used) {
                    work->count--;
                    if (fighter->pressed & BTN_XY) {
                        work->used = 1;
                        if ((fighter->power_gauge -= 240.0f) < 0) {
                            fighter->power_gauge = 0;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

/* Turns Valgas to the stick direction by one degree per frame */
void pl_valgas_steer_by_stick(Fighter *fighter)
{
    if (fighter->held & BTN_DIRS) {
        fighter->target_yaw =
            (pl_stick_dir_angle(fighter) + g_cam_yaw16 - fighter->rot.y) & ANGLE_MASK;
        if (fighter->target_yaw & ANGLE_SIGN) {
            fighter->target_yaw |= ANGLE_SIGN_EXT;
        }
        if (fighter->target_yaw >= ANGLE_1) {
            fighter->rot.y += ANGLE_1;
        } else if (fighter->target_yaw <= -ANGLE_1) {
            fighter->rot.y -= ANGLE_1;
        } else {
            fighter->rot.y = (fighter->rot.y + (short)fighter->target_yaw) & ANGLE_MASK;
        }
    }
}
