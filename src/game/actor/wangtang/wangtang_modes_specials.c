/* @unit 0c06e2c0-0c06f4f0  */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    char p00[6];
    unsigned char f6; /* 0x06 */
} Hit;
typedef struct {
    char p00[2];
    signed char script; /* 0x02 */
    signed char mode[5]; /* 0x03 */
    signed char count[5]; /* 0x08 */
} ScaleScript;
typedef struct {
    char pad0[2];
    signed char f2;
    char pad3[20 - 3];
} MoveRec;
extern void pl_mode10_alt_update(Fighter *);
extern MoveRec *k_pl_throw_hit_records[];
extern void pl_set_velocity_forward(Fighter *f, int frames, float speed);

void pl_wangtang_attack_update(Fighter *p)
{
    switch (p->move_class) {
    case 0:
    case 2:
        k_wangtang_attack_handlers[p->move_slot](p);
        break;
    case 1:
    case 3:
        pl_mode01_03_update(p);
        break;
    case 4:
        pl_wangtang_mode04_update((Fighter *)p);
        break;
    case 5:
        pl_mode05_update(p);
        break;
    case 6:
        pl_mode06_update(p);
        break;
    case 7:
        pl_wangtang_mode07_update((Fighter *)p);
        break;
    case 8:
        pl_mode08_update(p);
        break;
    case 9:
        pl_mode09_update(p);
        break;
    case 10:
        if (!p->power_form) {
            pl_wangtang_mode10_update((Fighter *)p);
        } else {
            pl_mode10_alt_update(p);
        }
        break;
    case 11:
        pl_wangtang_mode11_update((Fighter *)p);
        break;
    case 12:
        pl_wangtang_mode12_update((Fighter *)p);
        break;
    case 13:
        pl_mode13_update(p);
        break;
    case 14:
        pl_mode14_update(p);
        break;
    case 15:
        pl_mode15_update(p);
        break;
    }
}

void pl_wangtang_update_action_default(Fighter *p)
{
    if (p->power_form && ++p->timer == 10) {
        pl_wangtang_action_default_noop_hook(p->slot);
    }
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (p->key_flags) {
        pl_end_action_choose_state(p);
    }
}

void pl_wangtang_update_action_22(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (p->key_flags) {
        pl_end_action_choose_state(p);
    }
}

void pl_wangtang_mode04_phase0(Fighter *pl)
{
    if (pl_step_motion(pl)) {
        pl->vel.x = pl->vel.z = pl->acc.x = pl->acc.z = 0.0f;
        pl->vel.y = -8.0f;
        pl->acc.y = -1.5f;
        pl_start_motion(pl, 1, 54);
        pl->motion_dirty_a = pl->motion_dirty_b = 1;
        pl->timer = 20;
        pl->step++;
    }
}

void pl_wangtang_mode04_phase1(Fighter *pl)
{
    if (pl_landed(pl, 0.0f)) {
        pl_change_state(pl, 6, 0);
        return;
    }
    if (pl->timer) {
        pl_step_motion(pl);
        pl->timer--;
    }
    if (g_fighter_distance < 200.0f) {
        pl->pos.x += (pl->opponent->pos.x - pl->pos.x) / 8.0f;
        pl->pos.z += (pl->opponent->pos.z - pl->pos.z) / 8.0f;
    }
    pl_apply_velocity(pl);
    pl_apply_acceleration(pl);
    if (pl->hit_count && pl_get_hit_count_of_opponent(pl) == 1) {
        pl->hit_count = 0;
        pl->vel.y = 0.0f;
        pl_start_motion(pl, 1, 55);
        pl->motion_dirty_a = pl->motion_dirty_b = 1;
        pl->step++;
    }
}

void pl_wangtang_mode04_phase2(Fighter *pl)
{
    if (pl_landed(pl, 0.0f)) {
        pl_change_state(pl, 6, 0);
        return;
    }
    pl_step_motion(pl);
    pl_apply_motion_translation(pl);
    pl_apply_velocity(pl);
    pl_apply_acceleration(pl);
    if (g_fighter_distance < 200.0f) {
        pl->pos.x += (pl->opponent->pos.x - pl->pos.x) / 8.0f;
        pl->pos.z += (pl->opponent->pos.z - pl->pos.z) / 8.0f;
    }
    if (pl->hit_count && pl_get_hit_count_of_opponent(pl) == 1) {
        pl->hit_count = 0;
        pl->vel.y = 25.0f;
        pl->acc.y = -1.0f;
        pl_start_motion(pl, 1, 56);
        pl->motion_dirty_a = pl->motion_dirty_b = 1;
        pl->timer = 24;
        pl->step++;
    }
}

void pl_wangtang_mode04_phase3(Fighter *pl)
{
    pl_step_motion(pl);
    pl_apply_motion_translation(pl);
    pl_apply_velocity(pl);
    pl_apply_acceleration(pl);
    if (--pl->timer == 0) {
        pl->vel.x = pl->vel.z = pl->acc.x = pl->acc.z = 0.0f;
        pl_start_motion(pl, 1, 54);
        pl->motion_dirty_a = pl->motion_dirty_b = 1;
        pl->timer = 20;
        pl->step++;
    }
}

void pl_wangtang_mode04_phase4(Fighter *pl)
{
    if (pl_landed(pl, 0.0f)) {
        pl_change_state(pl, 6, 0);
        return;
    }
    if (pl->timer) {
        pl_step_motion(pl);
        pl->timer--;
    }
    if (g_fighter_distance < 200.0f) {
        pl->pos.x += (pl->opponent->pos.x - pl->pos.x) / 8.0f;
        pl->pos.z += (pl->opponent->pos.z - pl->pos.z) / 8.0f;
    }
    pl_apply_velocity(pl);
    pl_apply_acceleration(pl);
    if (pl->hit_count && pl_get_hit_count_of_opponent(pl) == 1) {
        pl->hit_count = 0;
        pl->vel.y = 0.0f;
        pl_start_motion(pl, 1, 55);
        pl->motion_dirty_a = pl->motion_dirty_b = 1;
        obj_set_record_char((GameObject *)pl, 88);
        pl->step++;
    }
}

void pl_wangtang_mode04_phase5(Fighter *pl)
{
    if (pl_landed(pl, 0.0f)) {
        pl_change_state(pl, 6, 0);
        return;
    }
    pl_step_motion(pl);
    pl_apply_motion_translation(pl);
    pl_apply_velocity(pl);
    pl_apply_acceleration(pl);
    if (g_fighter_distance < 200.0f) {
        pl->pos.x += (pl->opponent->pos.x - pl->pos.x) / 8.0f;
        pl->pos.z += (pl->opponent->pos.z - pl->pos.z) / 8.0f;
    }
    if (pl->hit_count && pl_get_hit_count_of_opponent(pl) == 1) {
        pl->hit_count = 0;
        pl->vel.x = math_cos_angle16(0x14000 - pl->rot.y) * 6.0f;
        pl->vel.z = math_sin_angle16(0x14000 - pl->rot.y) * 6.0f;
        pl->acc.x = pl->acc.z = 0.0f;
        pl->vel.y = 20.0f;
        pl->acc.y = -1.0f;
        pl_start_motion(pl, 1, 56);
        pl->motion_dirty_a = pl->motion_dirty_b = 1;
        pl->step++;
    }
}

void pl_wangtang_mode04_phase6(Fighter *pl)
{
    pl_step_motion(pl);
    pl_apply_velocity(pl);
    pl_apply_acceleration(pl);
    if (pl_landed(pl, 0.0f)) {
        pl_change_state(pl, 6, 0);
    }
}

void pl_wangtang_mode04_update(Fighter *pl)
{
    switch (pl->step) {
    case 0:
        pl_wangtang_mode04_phase0(pl);
        break;
    case 1:
        pl_wangtang_mode04_phase1(pl);
        break;
    case 2:
        pl_wangtang_mode04_phase2(pl);
        break;
    case 3:
        pl_wangtang_mode04_phase3(pl);
        break;
    case 4:
        pl_wangtang_mode04_phase4(pl);
        break;
    case 5:
        pl_wangtang_mode04_phase5(pl);
        break;
    case 6:
        pl_wangtang_mode04_phase6(pl);
        break;
    }
}

void pl_wangtang_mode12_phase0(Fighter *p)
{
    if (pl_step_motion(p)) {
        p->ground_mode = 2;
        pl_start_motion(p, 1, -96);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->rot.y = pl_angle_to_opponent(p);
        pl_set_jump_to_opponent(p, 35.0f, -3.5f);
        p->step = 1;
    }
}

void pl_wangtang_mode12_phase1(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (p->hit_count && pl_get_hit_count_of_opponent(p) == 1) {
        p->hit_count = 0;
        pl_start_motion(p, 1, -89);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->vel.x /= 2.0f;
        p->acc.x = 0.0f;
        p->vel.y = -4.0f;
        p->acc.y = 0.5f;
        p->vel.z /= 2.0f;
        p->acc.z = 0.0f;
        p->step = 2;
        return;
    }
    if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
        pl_start_motion(p, 1, -95);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->step = 3;
    }
}

void pl_wangtang_mode12_phase2(Fighter *p)
{
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
    }
}

void pl_wangtang_wait_anim_end(Fighter *p)
{
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
    }
}

void pl_wangtang_mode12_update(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_wangtang_mode12_phase0(p);
        break;
    case 1:
        pl_wangtang_mode12_phase1(p);
        break;
    case 2:
        pl_wangtang_mode12_phase2(p);
        break;
    case 3:
        pl_wangtang_wait_anim_end(p);
        break;
    }
}

void pl_wangtang_mode07_phase0(Fighter *p)
{
    p->special_flag = 2;
    if (pl_step_motion(p)) {
        p->ground_mode = 2;
        pl_start_motion(p, 1, -105);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->rot.y = pl_angle_to_opponent(p);
        pl_set_jump_to_opponent(p, 35.0f, -3.5f);
        p->step++;
    }
}

void pl_wangtang_mode07_phase1(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (p->hit_count && p->opponent->chara != 10 && pl_get_hit_count_of_opponent(p) == 1) {
        p->hit_count = 0;
        pl_enter_state_27_28(p, 3);
        p->opponent->hit_b = 12;
        return;
    }
    if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
        pl_start_motion(p, 1, -104);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->step++;
    }
}

void pl_wangtang_mode07_phase2(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (p->key_flags)
        pl_end_action_choose_state(p);
}

void pl_wangtang_mode07_update(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_wangtang_mode07_phase0(p);
        break;
    case 1:
        pl_wangtang_mode07_phase1(p);
        break;
    case 2:
        pl_wangtang_mode07_phase2(p);
        break;
    }
}

void pl_wangtang_special3_phase0(Fighter *p)
{
    pl_start_motion(p, 1, -91);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    pl_start_motion_owner(p->opponent, 1, -90);
    p->opponent->motion_dirty_a = p->opponent->motion_dirty_b = 1;
    p->hit_b = 12;
    p->opponent->hit_b = 12;
    obj_place_linked_ahead(p, 0, 100.0f);
    p->pos.y = p->opponent->pos.y;
    p->vel.x = math_cos_angle16(-p->rot.y + 0x14000) * 5.0f;
    p->vel.y = 0.0f;
    p->vel.z = math_sin_angle16(-p->rot.y + 0x14000) * 5.0f;
    p->acc.x = 0.0f;
    p->acc.y = 0.0f;
    p->acc.z = 0.0f;
    p->opponent->vel.x = p->vel.x;
    p->opponent->vel.y = p->vel.y;
    p->opponent->vel.z = p->vel.z;
    p->opponent->acc.x = p->acc.x;
    p->opponent->acc.y = p->acc.y;
    p->opponent->acc.z = p->acc.z;
    p->opponent->step2 = 0;
    p->step++;
}

void pl_wangtang_special3_phase1(Fighter *p)
{
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    pl_apply_velocity(p->opponent);
    pl_apply_acceleration(p->opponent);
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    pl_step_motion_owner(p->opponent);
    pl_apply_motion_translation(p->opponent);
    p->hit_b = 12;
    p->opponent->hit_b = 12;
    if (p->opponent->key_flags) {
        obj_set_owner_hit_record(p, 52);
        obj_force_owner_state27(p, 52);
        p->step++;
    }
}

void pl_wangtang_special3_phase2(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (p->key_flags)
        pl_end_action_choose_state(p);
}

void pl_wangtang_special3_dispatch(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_wangtang_special3_phase0(p);
        break;
    case 1:
        pl_wangtang_special3_phase1(p);
        break;
    case 2:
        pl_wangtang_special3_phase2(p);
        break;
    }
}

void pl_wangtang_mode11_phase0(Fighter *p)
{
    if (pl_step_motion(p)) {
        pl_start_motion(p, 1, -99);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->effect_flag_b = (p->effect_flag_b, 1);
        p->effect_flag_c = (p->effect_flag_c, 1);
        p->rot.y = (unsigned short)(p->rot.y + 0x8000);
        pl_turn_to_opponent(p, 0x1555);
        p->rot.y = pl_angle_to_opponent(p);
        p->f7250 = p->f722c;
        if (p->f7250 <= 100.0f)
            p->f7250 = 100.0f;
        if (p->f7250 >= 500.0f)
            p->f7250 = 500.0f;
        p->f7250 = p->f7250 - (200.0f - p->f7250) / 4.0f;
        p->f7250 = p->f7250 / 20.0f;
        p->vel.x = math_cos_angle16(-p->rot.y + 0x14000) * p->f7250;
        p->vel.z = math_sin_angle16(-p->rot.y + 0x14000) * p->f7250;
        p->vel.y = 10.0f;
        p->acc.y = -3.0f;
        p->acc.x = p->acc.z = 0.0f;
        p->step++;
    }
    p->ground_mode = 2;
    pl_apply_motion_translation(p);
}

void pl_wangtang_mode11_phase1(Fighter *p)
{
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (pl_step_motion(p) || pl_landed(p, 0.0f)) {
        p->rot.y = (unsigned short)(p->rot.y + 0x8000);
        pl_start_motion(p, 1, -98);
        p->step++;
    }
}

void pl_wangtang_wait_anim_end_b(Fighter *p)
{
    if (pl_step_motion(p))
        pl_end_action_choose_state(p);
}

void pl_wangtang_mode11_update(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_wangtang_mode11_phase0(p);
        break;
    case 1:
        pl_wangtang_mode11_phase1(p);
        break;
    case 2:
        pl_wangtang_wait_anim_end_b(p);
        break;
    }
}

void pl_wangtang_mode10_phase0(Fighter *f)
{
    int diff;

    f->special_flag = 2;
    if (f->timer) {
        diff = pl_angle_to_opponent(f) - f->rot.y;
        if (diff & 0x8000) {
            diff |= 0xFFFF0000;
        }
        diff /= f->timer;
        f->rot.y = (unsigned short)(f->rot.y + diff);
        f->timer--;
    }
    if (pl_step_motion(f)) {
        f->ground_mode = 0;
        f->rot.y = pl_angle_to_opponent(f);
        pl_set_velocity_forward(f, 30, 30.0f);
        pl_start_motion(f, 1, -108);
        f->motion_dirty_a = f->motion_dirty_b = 1;
        f->effect_flag_c = (f->effect_flag_b = (f->power_form, 1), 1);
        f->timer = 12;
        f->step++;
    }
}

void pl_wangtang_mode10_phase1(Fighter *f)
{
    pl_apply_motion_translation(f);
    pl_apply_velocity(f);
    if (f->hit_count) {
        if (pl_get_hit_count_of_opponent(f) == 1) {
            f->hit_count = 0;
            pl_start_motion(f, 1, -88);
            f->motion_dirty_a = f->motion_dirty_b = 1;
            f->step++;
        }
    }
    if (--f->timer < 0) {
        f->vel.x -= f->vel.x / 6.0f;
        f->vel.z -= f->vel.z / 6.0f;
    }
    if (pl_step_motion(f)) {
        {
            char one = 1;
            f->effect_flag_c = f->effect_flag_b = one;
        }
        pl_end_action_choose_state(f);
    }
}

void pl_wangtang_mode10_phase2(Fighter *f)
{
    pl_apply_motion_translation(f);
    if (pl_step_motion(f)) {
        f->ground_mode = 2;
        pl_start_motion(f, 1, -87);
        f->motion_dirty_a = f->motion_dirty_b = 1;
        pl_set_velocity_forward(f, 30, -10.0f);
        f->vel.y = 15.0f;
        f->acc.y = -1.0f;
        f->step++;
    }
}

void pl_wangtang_mode10_phase3(Fighter *f)
{
    pl_apply_motion_translation(f);
    pl_apply_velocity(f);
    pl_apply_acceleration(f);
    if (pl_step_motion(f)) {
        pl_end_action_choose_state(f);
    }
}

void pl_wangtang_mode10_update(Fighter *f)
{
    switch (f->step) {
    case 0:
        pl_wangtang_mode10_phase0(f);
        break;
    case 1:
        pl_wangtang_mode10_phase1(f);
        break;
    case 2:
        pl_wangtang_mode10_phase2(f);
        break;
    case 3:
        pl_wangtang_mode10_phase3(f);
        break;
    }
}

void pl_wangtang_attack_state_update(Fighter *f)
{
    switch (f->attack_kind) {
    case 1:
    case 3:
        pl_wangtang_attack_kind13(f);
        break;
    case 2:
    case 4:
        pl_wangtang_attack_kind24(f);
        break;
    case 5:
    case 7:
        pl_wangtang_attack_kind57(f);
        break;
    case 6:
    case 8:
        pl_wangtang_attack_kind68(f);
        break;
    }
}

void pl_wangtang_enter_state27_hit(Fighter *f, char id)
{
    f->ctrl = 1;
    f->step = 0;
    f->step2 = f->f0c = f->f0d = 0;
    f->state_prev = f->state_id;
    f->state_id = 27;
    f->recv_attack_id = id;
    f->recv_rec = (HitRecord *)(&k_pl_throw_hit_records[0][f->recv_attack_id]);
    f->hitstop = ((MoveRec *)f->recv_rec)->f2;
}

void pl_wangtang_dash_punch_start(Fighter *f)
{
    f->ground_mode = 0;
    f->vel.x = f->vel.y = f->vel.z = 0.0f;
    f->acc.x = f->acc.z = 0.0f;
    pl_start_motion(f, 1, 96);
    f->motion_dirty_a = f->motion_dirty_b = 1;
    f->timer = 0;
    f->step2++;
}

void pl_wangtang_dash_punch_charge(Fighter *f)
{
    f->timer++;
    pl_run_attack_steer(f);
    pl_step_motion(f);
    if ((((unsigned int)f->held) & 0x400) != 0x400) {
        pl_start_motion(f, 1, 98);
        f->motion_dirty_a = f->motion_dirty_b = 1;
        if (f->timer < 30) {
            f->timer = 20;
        } else if (f->timer < 90) {
            f->timer = 40;
        } else {
            f->timer = 60;
        }
        f->step2++;
    }
}

void pl_wangtang_dash_punch_run(Fighter *f)
{
    pl_run_attack_steer(f);
    pl_set_run_velocity(f);
    f->vel.x = f->vel.x * 1.5f;
    f->vel.y = f->vel.y * 1.5f;
    f->vel.z = f->vel.z * 1.5f;
    pl_apply_velocity(f);
    pl_step_motion(f);
    if (f->hit_count) {
        pl_start_motion(f, 1, 100);
        f->motion_dirty_a = f->motion_dirty_b = 1;
        f->step2++;
        return;
    }
    if (--f->timer == 0) {
        pl_start_motion(f, 1, 99);
        f->motion_dirty_a = f->motion_dirty_b = 1;
        f->step2++;
        f->step2++;
    }
}
