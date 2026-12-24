/* @unit 0c0c3544-0c0c5108 -macsave=1 -extra=a=400 */
/* Kids that follow their owner (fx31): idle/attack/guard/pose modes, the thrown giant, and the shots it fires (fx32/33). */
#define OWN_g_players
#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    signed char f0, f1, attack;
} FxMode;
extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern void obj_part_set_model(ObjPart *part, void *res, char id);
extern void fx31_sync_inner_scale(GameObject *o);
extern void fx31_set_kind(GameObject *o, int on);
extern int
    fx31_spin_kid_angles; /* same original file, more than 4 KB away: never cached in a register */
#define SPIN(o) ((void (*)(GameObject *)) & fx31_spin_kid_angles)(o)

#define APPROACH(o, d)                             \
    (o)->pos.x += ((o)->vel.x - (o)->pos.x) / (d); \
    (o)->pos.y += ((o)->vel.y - (o)->pos.y) / (d); \
    (o)->pos.z += ((o)->vel.z - (o)->pos.z) / (d)

void fx31_orbit_idle(GameObject *obj)
{
    Vec3 joint_pos;
    Fighter *owner = (Fighter *)obj->owner;

    thunk_math_mat_get_translate(&PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form][4],
                                 &joint_pos);
    obj->rot = owner->rot;
    joint_pos.x -= math_sin_angle16(obj->rot.y) * 50.0f;
    joint_pos.z -= math_cos_angle16(obj->rot.y) * 50.0f;
    joint_pos.y += math_sin_angle16(obj->count_a) * 80.0f + 50.0f;
    obj->count_a += 0x400;
    obj->pos.x += (joint_pos.x - obj->pos.x) / 20.0f;
    obj->pos.y += (joint_pos.y - obj->pos.y) / 20.0f;
    obj->pos.z += (joint_pos.z - obj->pos.z) / 20.0f;
}

void fx31_orbit_attack(GameObject *obj)
{
    Vec3 joint_pos;
    Fighter *owner = (Fighter *)obj->owner;

    thunk_math_mat_get_translate(&PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form][4],
                                 &joint_pos);
    obj->rot = owner->rot;
    joint_pos.x -= math_sin_angle16(obj->rot.y) * 50.0f;
    joint_pos.z -= math_cos_angle16(obj->rot.y) * 50.0f;
    joint_pos.y += math_sin_angle16(obj->count_a) * 80.0f + 50.0f;
    obj->count_a += 0x400;
    obj->pos.x += (joint_pos.x - obj->pos.x) / 20.0f;
    obj->pos.y += (joint_pos.y - obj->pos.y) / 20.0f;
    obj->pos.z += (joint_pos.z - obj->pos.z) / 20.0f;
}

void fx31_follow_phase_a(GameObject *obj)
{
    Vec3 joint_pos;
    Fighter *owner = (Fighter *)obj->owner;

    thunk_math_mat_get_translate(&PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form][4],
                                 &joint_pos);
    joint_pos.y += 50.0f;
    obj->rot.y += 0x400;
    obj->rot.y &= ANGLE_MASK;
    joint_pos.x += math_sin_angle16(obj->rot.y) * 120.0f;
    joint_pos.z += math_cos_angle16(obj->rot.y) * 120.0f;
    obj->pos.x += (joint_pos.x - obj->pos.x) / 20.0f;
    obj->pos.y += (joint_pos.y - obj->pos.y) / 20.0f;
    obj->pos.z += (joint_pos.z - obj->pos.z) / 20.0f;
}

void fx31_follow_circle(GameObject *obj)
{
    Vec3 joint_pos;
    Fighter *owner = (Fighter *)obj->owner;

    thunk_math_mat_get_translate(&PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form][4],
                                 &joint_pos);
    obj->rot.y += 0x400;
    obj->rot.y &= ANGLE_MASK;
    joint_pos.x += math_sin_angle16(obj->rot.y) * 100.0f;
    joint_pos.z += math_cos_angle16(obj->rot.y) * 100.0f;
    obj->pos.x += (joint_pos.x - obj->pos.x) / 20.0f;
    obj->pos.y += (joint_pos.y - obj->pos.y) / 20.0f;
    obj->pos.z += (joint_pos.z - obj->pos.z) / 20.0f;
}

void fx31_follow_phase_b(GameObject *obj)
{
    Vec3 joint_pos;
    Fighter *owner = (Fighter *)obj->owner;

    thunk_math_mat_get_translate(&PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form][12],
                                 &joint_pos);
    joint_pos.y += 50.0f;
    obj->rot.y += 0x800;
    obj->rot.y &= ANGLE_MASK;
    joint_pos.x += math_sin_angle16(obj->rot.y) * 10.0f;
    joint_pos.z += math_cos_angle16(obj->rot.y) * 10.0f;
    obj->pos.x += (joint_pos.x - obj->pos.x) / 4.0f;
    obj->pos.y += (joint_pos.y - obj->pos.y) / 4.0f;
    obj->pos.z += (joint_pos.z - obj->pos.z) / 4.0f;
}

int fx31_pick_mode1_from_owner(GameObject *obj)
{
    Fighter *owner = (Fighter *)obj->owner;
    FxMode *work = &(*(FxMode *)&obj->rec);

    if (owner->state_id == PL_STATE_SPECIAL) {
        if (!work->attack)
            work->attack = owner->attack_kind;
    } else if (owner->state_id == PL_STATE_THROW) {
        if (!work->attack)
            work->attack = 99;
    } else {
        work->attack = 0;
    }
    return work->attack;
}

/* Effect 31: tests if the owner's attack changed. v is unset in every other state; the
   Dreamcast port fills it in and looks for `int v;` and p (tools/dc_gcc_prepare.py). */
int fx31_is_attack_changed(GameObject *p)
{
    Fighter *owner = (Fighter *)p->owner;
    FxMode *work = &(*(FxMode *)&p->rec);
    int v;

    if (owner->state_id == PL_STATE_SPECIAL)
        v = owner->attack_kind;
    else if (owner->state_id == PL_STATE_THROW)
        v = 99;
    if (work->attack != v) {
        work->attack = 0;
        return 1;
    }
    return 0;
}

int fx31_pick_mode2_from_owner(GameObject *obj)
{
    Fighter *owner = (Fighter *)obj->owner;

    if (owner->hit_effect_on)
        return owner->push_strength;
    return 0;
}

int fx31_pick_mode3_from_owner(GameObject *obj)
{
    Fighter *owner = (Fighter *)obj->owner;

    if (owner->state_id == PL_STATE_RESULT_POSE) {
        if (owner->step2 <= 1)
            return 1;
        return 2;
    }
    if (owner->state_id == PL_STATE_CHAR_ACTION)
        return 3;
    return 0;
}

void fx31_mode_idle(GameObject *obj)
{
    int mode;

    obj->hit_on[0] = obj->hit_on[1] = 1;
    obj->hit_on[2] = 0;
    if (obj->scale.x < 1.0999999f && obj->scale.x > 0.9f)
        obj->scale.x = 1.0f;
    if (obj->scale.y < 1.0999999f && obj->scale.y > 0.9f)
        obj->scale.y = 1.0f;
    if (obj->scale.z < 1.0999999f && obj->scale.z > 0.9f)
        obj->scale.z = 1.0f;
    if (obj->scale.x != 1.0f) {
        if (obj->scale.x > 1.0f)
            obj->scale.x -= 0.099999994f;
        else if (obj->scale.x < 1.0f)
            obj->scale.x += 0.099999994f;
    }
    if (obj->scale.y != 1.0f) {
        if (obj->scale.y > 1.0f)
            obj->scale.y -= 0.099999994f;
        else if (obj->scale.y < 1.0f)
            obj->scale.y += 0.099999994f;
    }
    if (obj->scale.z != 1.0f) {
        if (obj->scale.z > 1.0f)
            obj->scale.z -= 0.099999994f;
        else if (obj->scale.z < 1.0f)
            obj->scale.z += 0.099999994f;
    }
    if ((mode = fx31_pick_mode1_from_owner(obj)) != 0) {
        obj->sub = 1;
        obj->step = 0;
        obj->step2 = mode;
    } else if ((mode = fx31_pick_mode2_from_owner(obj)) != 0) {
        obj->sub = 2;
        obj->step = 0;
        obj->step2 = mode;
    } else if ((mode = fx31_pick_mode3_from_owner(obj)) != 0) {
        obj->sub = 3;
        obj->step = 0;
        obj->step2 = mode;
    }
    fx31_orbit_idle(obj);
}

/* Effect 31: attack that flies out from the hand */
void fx31_attack_throw_out(GameObject *obj)
{
    Fighter *owner = (Fighter *)obj->owner;

    switch (obj->work_a) {
    case 0:
        obj->work_a++;
        obj->count_c = 0;
    case 1:
        if (++obj->count_c == 19) {
            obj->work_a++;
            obj->count_c = 60;
            obj->acc.x = math_sin_angle16(obj->rot.y) * 20.0f;
            obj->acc.z = math_cos_angle16(obj->rot.y) * 20.0f;
            obj->acc.y = 0.0f;
        }
        thunk_math_mat_get_translate(
            &PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form][12], &obj->vel);
        obj->pos.x += (obj->vel.x - obj->pos.x) / 5.0f;
        obj->pos.y += (obj->vel.y - obj->pos.y) / 5.0f;
        obj->pos.z += (obj->vel.z - obj->pos.z) / 5.0f;
        break;
    case 2:
        obj->vel.x += obj->acc.x;
        obj->vel.y += obj->acc.y;
        obj->vel.z += obj->acc.z;
        if (!(obj->count_c % 8))
            fx_spawn_26(obj, 0);
        if (!--obj->count_c)
            obj->work_a++;
        obj->pos.x += (obj->vel.x - obj->pos.x) / 10.0f;
        obj->pos.y += (obj->vel.y - obj->pos.y) / 10.0f;
        obj->pos.z += (obj->vel.z - obj->pos.z) / 10.0f;
        break;
    default:
        obj->step++;
        break;
    }
}

/* Effect 31: attack that grows and slams down */
void fx31_attack_slam_down(GameObject *obj)
{
    Fighter *own;
    Fighter *fighter;
    Vec3 joint_pos;

    own = (Fighter *)obj->owner;
    switch (obj->work_a) {
    case 0:
        obj->work_a++;
        obj->count_c = 0;
        obj_set_record_char(obj, 124);
    case 1:
        obj->count_c++;
        obj->scale.x += 0.099999994f;
        if (obj->scale.x > 2.0f)
            obj->scale.x = 2.0f;
        if (obj->count_c == 31) {
            obj->work_a++;
            obj->vel.x = obj->vel.z = 0.0f;
            obj->acc.x = obj->acc.z = 0.0f;
            obj->vel.y = -10.0f;
            obj->acc.y = -5.0f;
            cam_set_shake_ramp(60, 60);
            obj->hit_on[0] = 0;
            obj->scale.x += 4.0f;
        }
        obj->scale.y = obj->scale.z = obj->scale.x;
        if (obj->count_c < 16) {
            thunk_math_mat_get_translate(
                &(fighter = PLAYER(own->slot))->body[fighter->power_form][12], &joint_pos);
            obj->vel = own->pos;
            obj->vel.y = joint_pos.y + 20.0f;
            obj->pos.x += (obj->vel.x - obj->pos.x) / 5.0f;
            obj->pos.y += (obj->vel.y - obj->pos.y) / 5.0f;
            obj->pos.z += (obj->vel.z - obj->pos.z) / 5.0f;
        } else {
            thunk_math_mat_get_translate(
                &(fighter = PLAYER(own->slot))->body[fighter->power_form][12], &joint_pos);
            obj->pos = own->pos;
            obj->pos.y = joint_pos.y + 20.0f;
        }
        break;
    case 2:
        if ((obj->scale.x += 0.099999994f) > 1.0f)
            obj->scale.x = 1.0f;
        obj->scale.y = obj->scale.z = obj->scale.x;
        if (obj->nwalls) {
            obj->work_a++;
        } else {
            obj->vel.y += obj->acc.y;
            obj->pos.y += obj->vel.y;
        }
        break;
    default:
        obj->hit_on[0] = 1;
        break;
    }
}

/* Runs the fireball Rouge slams down: it gathers above her for 32 frames while it grows, then
   drops. On the ground it spawns a ring of flame pillars (shot 29), shakes the camera and hits for
   one frame. */
void fx31_popup_update(GameObject *obj)
{
    Fighter *own;
    Fighter *fighter;
    Vec3 joint_pos;

    own = (Fighter *)obj->owner;
    switch (obj->work_a) {
    case 0:
        obj->work_a++;
        obj->count_c = 0;
        obj_set_record_char(obj, 124);
    case 1:
        obj->count_c++;
        if (obj->count_c == 32) {
            obj->work_a++;
            obj->vel.x = obj->vel.z = 0.0f;
            obj->acc.x = obj->acc.z = 0.0f;
            obj->vel.y = -10.0f;
            obj->acc.y = -5.0f;
        }
        obj->scale.x += 0.099999994f;
        if (obj->scale.x > 2.0f)
            obj->scale.x = 2.0f;
        obj->scale.y = obj->scale.z = obj->scale.x;
        if (obj->count_c < 16) {
            thunk_math_mat_get_translate(
                &(fighter = PLAYER(own->slot))->body[fighter->power_form][12], &joint_pos);
            obj->vel = own->pos;
            obj->vel.y = joint_pos.y + 20.0f;
            obj->pos.x += (obj->vel.x - obj->pos.x) / 5.0f;
            obj->pos.y += (obj->vel.y - obj->pos.y) / 5.0f;
            obj->pos.z += (obj->vel.z - obj->pos.z) / 5.0f;
        } else {
            thunk_math_mat_get_translate(
                &(fighter = PLAYER(own->slot))->body[fighter->power_form][12], &joint_pos);
            obj->pos = own->pos;
            obj->pos.y = joint_pos.y + 20.0f;
        }
        break;
    case 2:
        obj->scale.x += 0.099999994f;
        if (obj->scale.x > 2.0f)
            obj->scale.x = 2.0f;
        if (obj->nwalls) {
            obj->work_a++;
            fx29_spawn_burst8(obj, 0);
            snd_play_char_voice(own, 54);
            cam_set_shake_ramp(60, 60);
            obj->hit_on[0] = 0;
            obj->scale.x += 4.0f;
        } else {
            obj->vel.y += obj->acc.y;
            obj->pos.y += obj->vel.y;
        }
        obj->scale.y = obj->scale.z = obj->scale.x;
        break;
    default:
        obj->scale.x += 0.099999994f;
        if (obj->scale.x > 1.0f)
            obj->scale.x = 1.0f;
        obj->scale.y = obj->scale.z = obj->scale.x;
        obj->hit_on[0] = 1;
        break;
    }
}

void fx31_steer_toward_target(GameObject *obj, int deg)
{
    Vec3 to_target;
    Fighter *fighter;
    int angle;
    int step;

    thunk_math_mat_get_translate(&(fighter = PLAYER(1 - obj->slot))->body[fighter->power_form][4],
                                 &to_target);
    to_target.x += math_sin_angle16(PLAYER(1 - obj->slot)->rot.y) * 50.0f;
    to_target.z += math_cos_angle16(PLAYER(1 - obj->slot)->rot.y) * 50.0f;
    to_target.x -= obj->pos.x;
    to_target.y -= obj->pos.y;
    to_target.z -= obj->pos.z;
    if (to_target.x == 0.0f)
        to_target.x = 9.99999997e-07f;
    angle = math_atan_angle16(-to_target.z / to_target.x) & ANGLE_MASK;
    if (to_target.x < 0.0f)
        angle += ANGLE_180;
    angle = (angle + ANGLE_90) & ANGLE_MASK;
    angle = (angle - obj->rot.y) & ANGLE_MASK;
    if (angle & ANGLE_SIGN)
        angle |= ANGLE_SIGN_EXT;
    step = (float)deg * ANGLE_TURN / DEGREES_TURN;
    angle = angle > 0 ? step : -step;
    obj->rot.y = (obj->rot.y + angle) & ANGLE_MASK;
    angle = math_atan_angle16(
        -math_signed_sqrt(to_target.x * to_target.x + to_target.z * to_target.z) / to_target.y);
    if (to_target.y < 0.0f)
        angle += ANGLE_180;
    angle = (angle + ANGLE_90) & ANGLE_MASK;
    angle = -angle;
    angle = (angle - obj->rot.x) & ANGLE_MASK;
    if (angle & ANGLE_SIGN)
        angle |= ANGLE_SIGN_EXT;
    angle = angle > 0 ? step : -step;
    obj->rot.x = (obj->rot.x + angle) & ANGLE_MASK;
}

/* Runs the fire creature Rouge summons: the ball shrinks and changes model, grows above her while
   the camera shakes, steers towards the opponent, opens up, spits five shots (shot 32) 20 frames
   apart with a kick back each time, then closes, shrinks and turns back into the ball. Sparks
   (shot 33) surround it throughout. */
void fx31_thrown_update(GameObject *obj)
{
    Vec3 joint_pos;
    Vec3 unused_v;
    Vec3 scale;
    Fighter *own = (Fighter *)obj->owner;
    Fighter *fighter;

    switch (obj->work_a) {
    case 0:
        obj->work_a++;
        obj->work_b = 0;
        obj->count_c = 0;
    case 1:
        thunk_math_mat_get_translate(&(fighter = PLAYER(own->slot))->body[fighter->power_form][12],
                                     &joint_pos);
        obj->vel = own->pos;
        obj->vel.y = joint_pos.y + 100.0f;
        switch (obj->work_b) {
        case 0:
            obj->scale.z -= 0.099999994f;
            if (obj->scale.z < 0.099999994f) {
                obj->scale.z = 0.099999994f;
                obj->work_b++;
                obj->work_c = 0;
                fx31_set_kind(obj, 1);
                obj->count_c = 0;
            }
            obj->scale.x = obj->scale.y = obj->scale.z;
            break;
        case 1:
            obj->rot.y += 0x71C;
            obj->rot.y &= ANGLE_MASK;
            obj->scale.z += 0.099999994f;
            obj->count_c++;
            cam_set_shake_ramp(5, 5);
            if (obj->scale.z > 3.0f) {
                obj->scale.z = 3.0f;
                obj->rot.y = pl_angle_to_opponent(own);
                obj->rot.z = 0;
                obj->rot.x = 0;
                obj->work_b++;
                obj->work_c = 0;
                obj->count_c = 0;
            }
            obj->scale.x = obj->scale.y = obj->scale.z;
            scale.x = scale.y = scale.z = obj->scale.x * 0.049999997f;
            fx_spawn_33(obj, 1, &obj->pos, &scale);
            break;
        case 2:
            switch (obj->work_c) {
            case 0:
                obj->work_c++;
                obj->count_c = 0;
            case 1:
                fx31_steer_toward_target(obj, 3);
                if (++obj->count_c == 30) {
                    obj->work_c++;
                    obj->count_c = 0;
                }
                if (obj->count_c % 3 == 0) {
                    scale.x = scale.y = scale.z = obj->scale.x * 0.049999997f;
                    fx_spawn_33(obj, 1, &obj->pos, &scale);
                }
                break;
            case 2:
                obj->count_c++;
                if (obj->count_c % 3 == 0) {
                    scale.x = scale.y = scale.z = 0.19999999f;
                    fx_spawn_33(obj, 1, &obj->pos, &scale);
                }
                obj->part[1]->rot.x += 546;
                if (obj->part[1]->rot.x >= 5461) {
                    obj->part[1]->rot.x = 5461;
                    obj->work_c++;
                    obj->count_c = 0;
                }
                break;
            default:
                obj->work_b++;
                obj->work_c = 0;
                break;
            }
            break;
        case 3:
            switch (obj->work_c) {
            case 0:
                obj->work_c++;
                obj->count_b = 5;
                obj->count_c = 20;
            }
            fx31_steer_toward_target(obj, 3);
            if (--obj->count_c == 0) {
                obj->count_c = 20;
                if (--obj->count_b == 0) {
                    obj->work_b++;
                    obj->work_c = 0;
                }
                obj->pos.x -= math_sin_angle16(obj->rot.y) * 100.0f;
                obj->pos.z -= math_cos_angle16(obj->rot.y) * 100.0f;
                fx_spawn_32(obj, 0);
                snd_play_char_voice(own, 55);
            }
            if (obj->count_c % 6 == 0) {
                scale.x = scale.y = scale.z = 0.19999999f;
                /* never runs: steers SHC's register and scheduling choices (README.md) */
                if (0U) {
                    obj++;
                }
                fx_spawn_33(obj, 1, &obj->pos, &scale);
            }
            break;
        case 4:
            obj->part[1]->rot.x -= 546;
            if (obj->part[1]->rot.x < 0) {
                obj->work_b++;
                obj->work_c = 0;
                obj->part[1]->rot.x = 0;
            }
            break;
        case 5:
            obj->scale.z -= 0.099999994f;
            if (obj->scale.z < 0.099999994f) {
                obj->scale.z = 0.099999994f;
                obj->work_b++;
                obj->work_c = 0;
                fx31_set_kind(obj, 0);
            }
            obj->scale.x = obj->scale.y = obj->scale.z;
            break;
        default:
            obj->work_a++;
            obj->work_b = 0;
            obj->work_c = 0;
            break;
        }
        APPROACH(obj, 5.0f);
        break;
    }
}

void fx31_shrink_follow_owner(GameObject *obj)
{
    Fighter *own = (Fighter *)obj->owner;
    Fighter *fighter;

    switch (obj->work_a) {
    case 0:
        obj->work_a++;
        obj->count_c = 60;
    case 1:
        if (--obj->count_c == 0)
            obj->work_a++;
        thunk_math_mat_get_translate(&(fighter = PLAYER(own->slot))->body[fighter->power_form][12],
                                     &obj->vel);
        obj->scale.x -= 0.099999994f;
        if (obj->scale.x < 0.5f)
            obj->scale.x = 0.5f;
        obj->scale.y = obj->scale.z = obj->scale.x;
        APPROACH(obj, 5.0f);
        break;
    default:
        obj->step++;
        break;
    }
}

void fx31_mode_attack(GameObject *obj)
{
    switch (obj->step) {
    case 0:
        obj->step++;
        obj->work_a = 0;
        obj->count_b = 300;
        obj->hit_on[0] = obj->hit_on[1] = 1;
        obj->hit_on[2] = 0;
        fx31_set_kind(obj, 0);
    case 1:
        if (fx31_is_attack_changed(obj)) {
            obj->step++;
            return;
        }
        switch (obj->step2) {
        case 3:
            SPIN(obj);
            fx31_attack_throw_out(obj);
            break;
        case 5:
            SPIN(obj);
            fx31_attack_slam_down(obj);
            return;
        case 7:
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U) {
            }
            SPIN(obj);
            fx31_popup_update(obj);
            return;
        case 8:
            fx31_thrown_update(obj);
            return;
        case 1:
            SPIN(obj);
            fx31_shrink_follow_owner(obj);
            break;
        case 2:
        case 4:
        case 6:
        default:
            SPIN(obj);
            obj->scale.z -= 0.099999994f;
            if (obj->scale.z < 0.19999999f)
                obj->scale.z = 0.19999999f;
            obj->scale.x = obj->scale.y = obj->scale.z;
            fx31_orbit_attack(obj);
            break;
        }
        break;
    default:
        obj->sub = obj->step = 0;
        fx31_set_kind(obj, 0);
        fx31_orbit_attack(obj);
        break;
    }
}

void fx31_mode_two(GameObject *obj)
{
    switch (obj->step) {
    case 0:
        obj->step++;
        obj->count_b = 10;
        obj->hit_on[0] = obj->hit_on[1] = obj->hit_on[2] = 1;
        fx31_set_kind(obj, 0);
    case 1:
        if (--obj->count_b <= 0)
            obj->step++;
        obj->scale.z -= 0.099999994f;
        if (obj->scale.z < 0.5f)
            obj->scale.z = 0.5f;
        obj->scale.x = obj->scale.y = obj->scale.z;
        break;
    default:
        obj->sub = obj->step = 0;
        fx31_set_kind(obj, 0);
        break;
    }
}

void fx31_mode_three(GameObject *obj)
{
    switch (obj->step) {
    case 0:
        obj->step++;
        obj->count_b = 0;
        fx31_set_kind(obj, 0);
    case 1:
        if (!fx31_pick_mode3_from_owner(obj))
            obj->step++;
        switch (obj->step2) {
        case 1:
            obj->scale.x = obj->scale.y = obj->scale.z = 0.5f;
            fx31_follow_phase_a(obj);
            break;
        case 2:
            obj->scale.x = obj->scale.y = obj->scale.z = 0.5f;
            fx31_follow_circle(obj);
            break;
        case 3:
        default:
            obj->hit_on[2] = 1;
            obj->scale.x = obj->scale.y = obj->scale.z = 0.5f;
            fx31_follow_phase_b(obj);
            break;
        }
        break;
    default:
        obj->sub = obj->step = 0;
        fx31_set_kind(obj, 0);
        break;
    }
}

void fx_update_31(GameObject *obj)
{
    Fighter *own = (Fighter *)obj->owner;

    if (own == 0) {
        obj_destroy(obj);
        return;
    }
    obj->visible = own->visible;
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 60;
    case 1:
        if (own->power_form == 0)
            obj->state++;
        switch (obj->sub) {
        case 1:
            fx31_mode_attack(obj);
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U)
                fx31_sync_inner_scale((GameObject *)own);
            break;
        case 2:
            SPIN(obj);
            fx31_mode_two(obj);
            break;
        case 3:
            SPIN(obj);
            fx31_mode_three(obj);
            break;
        case 0:
        default:
            SPIN(obj);
            fx31_mode_idle(obj);
            break;
        }
        fx31_sync_inner_scale(obj);
        break;
    case 2:
    default:
        obj_destroy(obj);
        break;
    }
}

void fx_spawn_32(GameObject *source, char kind)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = source->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_update_32;
        obj->owner = (GameObject *)((Fighter *)source);
        obj->kind = kind;
        obj->rot = source->rot;
        obj->scale.x = obj->scale.y = obj->scale.z = 0.19999999f;
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE;
        obj_part_set_model(
            obj->part[0], ((char *)g_spr_bank_player_fx) + (signed char)(obj->slot * SPR_BANK_SIZE),
            49);
        obj->pos = source->pos;
        obj->pos.y -= 50.0f;
        obj->part[0]->scale.x = obj->part[0]->scale.y = obj->part[0]->scale.z = 1.0f;
        obj->hit_a = 6;
        obj->hit_b = 6;
        obj_set_record_char(obj, 121);
        obj->hit_on[1] = 1;
    }
}

void fx_update_32(GameObject *obj)
{
    Vec3 unused;
    float speed;
    Vec3 scale;

    obj->visible = ((Fighter *)obj->owner)->visible;
    obj->part[0]->rot.x += 0x1555;
    obj->part[0]->rot.x &= ANGLE_MASK;
    obj->part[0]->rot.y += 0x71C;
    obj->part[0]->rot.y &= ANGLE_MASK;
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->sub = 0;
        obj->count_a = 0;
        speed = 50.0f;
        obj->vel.x = math_sin_angle16(obj->rot.y) * math_cos_angle16(obj->rot.x) * speed;
        obj->vel.z = math_cos_angle16(obj->rot.y) * math_cos_angle16(obj->rot.x) * speed;
        obj->vel.y = -(math_sin_angle16(obj->rot.x) * speed);
    case 1:
        obj->count_a++;
        if (obj->count_a <= 5)
            obj->hit_on[2] = 1;
        else
            obj->hit_on[2] = 0;
        if (obj->timer % 4 == 0) {
            scale.x = scale.y = scale.z = 0.19999999f;
            fx_spawn_33(obj, 0, &obj->pos, &scale);
        }
        if (obj->ncontacts || obj->nwalls) {
            obj->state++;
            fx_spawn_03(&obj->pos, obj->slot, 87, 0.39999998f);
        } else if (--obj->timer == 0) {
            obj->state++;
        }
        obj->pos.x += obj->vel.x;
        obj->pos.z += obj->vel.z;
        obj->pos.y += obj->vel.y;
        break;
    case 2:
    default:
        obj_destroy(obj);
        break;
    }
}

void fx_spawn_33(GameObject *source, char kind, Vec3 *pos, Vec3 *scale)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = source->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_update_33;
        obj->owner = (GameObject *)((Fighter *)source);
        obj->scale = *scale;
        obj->kind = kind;
        obj->rot = source->rot;
        obj->pos = *pos;
        obj->count_b = 4;
        obj->count_c = (unsigned int)(math_rand_float() * RAND_SPAN) % 16;
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_BILLBOARD | DRAW_TINT;
        obj_part_set_model(
            obj->part[0], ((char *)g_spr_bank_player_fx) + (signed char)(obj->slot * SPR_BANK_SIZE),
            obj->count_c + 10);
        obj->part[0]->scale.x = obj->scale.x;
        obj->part[0]->scale.y = obj->scale.y;
        obj->part[0]->scale.z = obj->scale.z;
        obj->part[0]->color.a = 1.0f;
        obj->part[0]->color.r = 1.0f;
        obj->part[0]->color.g = 1.0f;
        obj->part[0]->color.b = 1.0f;
    }
}
