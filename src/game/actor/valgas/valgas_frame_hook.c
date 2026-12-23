/* @unit 0c087c34-0c087d60 -extra=a=400 */
#include "game/globals.h"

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

int pl_valgas_frame_hook(Fighter *p)
{
    Work *w = &(*(Work *)p->work);
    Vec3 pos;

    pl_valgas_play_motion_sounds(p);
    if (p->state_id == 11 && p->attack_kind == 2 && p->power_gauge && game_is_battle_active()) {
        if (p->step2 == 3 || p->step2 == 4) {
            if (w->count) {
                if (!w->used) {
                    w->count--;
                    if (p->pressed & 0x600) {
                        w->used = 1;
                        if ((p->power_gauge -= 240.0f) < 0) {
                            p->power_gauge = 0;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

void pl_valgas_steer_by_stick(Fighter *p)
{
    if (p->held & 240) {
        p->target_yaw = (pl_stick_dir_angle(p) + g_cam_yaw16 - p->rot.y) & 0xFFFF;
        if (p->target_yaw & 0x8000) {
            p->target_yaw |= 0xFFFF0000;
        }
        if (p->target_yaw >= 182) {
            p->rot.y += 182;
        } else if (p->target_yaw <= -182) {
            p->rot.y -= 182;
        } else {
            p->rot.y = (p->rot.y + (short)p->target_yaw) & 0xFFFF;
        }
    }
}
