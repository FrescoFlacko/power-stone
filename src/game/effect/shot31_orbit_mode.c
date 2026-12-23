/* @unit 0c0c3544-0c0c5108 -macsave=1 -extra=a=400 */
/* Kids that follow their owner (fx31): idle/attack/guard/pose modes, the thrown giant, and the shots it fires (fx32/33). */
#define OWN_g_players
#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    signed char f0, f1, f2;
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

void fx31_orbit_idle(GameObject *p)
{
    Vec3 t;
    Fighter *q = (Fighter *)p->owner;

    thunk_math_mat_get_translate(&PLAYER(q->slot)->body[PLAYER(q->slot)->power_form][4], &t);
    p->rot = q->rot;
    t.x -= math_sin_angle16(p->rot.y) * 50.0f;
    t.z -= math_cos_angle16(p->rot.y) * 50.0f;
    t.y += math_sin_angle16(p->count_a) * 80.0f + 50.0f;
    p->count_a += 0x400;
    p->pos.x += (t.x - p->pos.x) / 20.0f;
    p->pos.y += (t.y - p->pos.y) / 20.0f;
    p->pos.z += (t.z - p->pos.z) / 20.0f;
}

void fx31_orbit_attack(GameObject *p)
{
    Vec3 t;
    Fighter *q = (Fighter *)p->owner;

    thunk_math_mat_get_translate(&PLAYER(q->slot)->body[PLAYER(q->slot)->power_form][4], &t);
    p->rot = q->rot;
    t.x -= math_sin_angle16(p->rot.y) * 50.0f;
    t.z -= math_cos_angle16(p->rot.y) * 50.0f;
    t.y += math_sin_angle16(p->count_a) * 80.0f + 50.0f;
    p->count_a += 0x400;
    p->pos.x += (t.x - p->pos.x) / 20.0f;
    p->pos.y += (t.y - p->pos.y) / 20.0f;
    p->pos.z += (t.z - p->pos.z) / 20.0f;
}

void fx31_follow_phase_a(GameObject *p)
{
    Vec3 t;
    Fighter *q = (Fighter *)p->owner;

    thunk_math_mat_get_translate(&PLAYER(q->slot)->body[PLAYER(q->slot)->power_form][4], &t);
    t.y += 50.0f;
    p->rot.y += 0x400;
    p->rot.y &= 0xFFFF;
    t.x += math_sin_angle16(p->rot.y) * 120.0f;
    t.z += math_cos_angle16(p->rot.y) * 120.0f;
    p->pos.x += (t.x - p->pos.x) / 20.0f;
    p->pos.y += (t.y - p->pos.y) / 20.0f;
    p->pos.z += (t.z - p->pos.z) / 20.0f;
}

void fx31_follow_circle(GameObject *p)
{
    Vec3 t;
    Fighter *q = (Fighter *)p->owner;

    thunk_math_mat_get_translate(&PLAYER(q->slot)->body[PLAYER(q->slot)->power_form][4], &t);
    p->rot.y += 0x400;
    p->rot.y &= 0xFFFF;
    t.x += math_sin_angle16(p->rot.y) * 100.0f;
    t.z += math_cos_angle16(p->rot.y) * 100.0f;
    p->pos.x += (t.x - p->pos.x) / 20.0f;
    p->pos.y += (t.y - p->pos.y) / 20.0f;
    p->pos.z += (t.z - p->pos.z) / 20.0f;
}

void fx31_follow_phase_b(GameObject *p)
{
    Vec3 t;
    Fighter *q = (Fighter *)p->owner;

    thunk_math_mat_get_translate(&PLAYER(q->slot)->body[PLAYER(q->slot)->power_form][12], &t);
    t.y += 50.0f;
    p->rot.y += 0x800;
    p->rot.y &= 0xFFFF;
    t.x += math_sin_angle16(p->rot.y) * 10.0f;
    t.z += math_cos_angle16(p->rot.y) * 10.0f;
    p->pos.x += (t.x - p->pos.x) / 4.0f;
    p->pos.y += (t.y - p->pos.y) / 4.0f;
    p->pos.z += (t.z - p->pos.z) / 4.0f;
}

int fx31_pick_mode1_from_owner(GameObject *p)
{
    Fighter *q = (Fighter *)p->owner;
    FxMode *s = &(*(FxMode *)&p->rec);

    if (q->state_id == 11) {
        if (!s->f2)
            s->f2 = q->attack_kind;
    } else if (q->state_id == 28) {
        if (!s->f2)
            s->f2 = 99;
    } else {
        s->f2 = 0;
    }
    return s->f2;
}

int fx31_is_attack_changed(GameObject *p)
{
    Fighter *q = (Fighter *)p->owner;
    FxMode *s = &(*(FxMode *)&p->rec);
    int v;

    if (q->state_id == 11)
        v = q->attack_kind;
    else if (q->state_id == 28)
        v = 99;
    if (s->f2 != v) {
        s->f2 = 0;
        return 1;
    }
    return 0;
}

int fx31_pick_mode2_from_owner(GameObject *p)
{
    Fighter *q = (Fighter *)p->owner;

    if (q->hit_effect_on)
        return q->f7213;
    return 0;
}

int fx31_pick_mode3_from_owner(GameObject *p)
{
    Fighter *q = (Fighter *)p->owner;

    if (q->state_id == 21) {
        if (q->step2 <= 1)
            return 1;
        return 2;
    }
    if (q->state_id == 33)
        return 3;
    return 0;
}

void fx31_mode_idle(GameObject *p)
{
    int m;

    p->hit_on[0] = p->hit_on[1] = 1;
    p->hit_on[2] = 0;
    if (p->scale.x < 1.0999999f && p->scale.x > 0.9f)
        p->scale.x = 1.0f;
    if (p->scale.y < 1.0999999f && p->scale.y > 0.9f)
        p->scale.y = 1.0f;
    if (p->scale.z < 1.0999999f && p->scale.z > 0.9f)
        p->scale.z = 1.0f;
    if (p->scale.x != 1.0f) {
        if (p->scale.x > 1.0f)
            p->scale.x -= 0.099999994f;
        else if (p->scale.x < 1.0f)
            p->scale.x += 0.099999994f;
    }
    if (p->scale.y != 1.0f) {
        if (p->scale.y > 1.0f)
            p->scale.y -= 0.099999994f;
        else if (p->scale.y < 1.0f)
            p->scale.y += 0.099999994f;
    }
    if (p->scale.z != 1.0f) {
        if (p->scale.z > 1.0f)
            p->scale.z -= 0.099999994f;
        else if (p->scale.z < 1.0f)
            p->scale.z += 0.099999994f;
    }
    if ((m = fx31_pick_mode1_from_owner(p)) != 0) {
        p->sub = 1;
        p->step = 0;
        p->step2 = m;
    } else if ((m = fx31_pick_mode2_from_owner(p)) != 0) {
        p->sub = 2;
        p->step = 0;
        p->step2 = m;
    } else if ((m = fx31_pick_mode3_from_owner(p)) != 0) {
        p->sub = 3;
        p->step = 0;
        p->step2 = m;
    }
    fx31_orbit_idle(p);
}

void fx31_attack_throw_out(GameObject *o)
{
    Fighter *q = (Fighter *)o->owner;

    switch (o->f0c) {
    case 0:
        o->f0c++;
        o->count_c = 0;
    case 1:
        if (++o->count_c == 19) {
            o->f0c++;
            o->count_c = 60;
            o->acc.x = math_sin_angle16(o->rot.y) * 20.0f;
            o->acc.z = math_cos_angle16(o->rot.y) * 20.0f;
            o->acc.y = 0.0f;
        }
        thunk_math_mat_get_translate(&PLAYER(q->slot)->body[PLAYER(q->slot)->power_form][12],
                                     &o->vel);
        o->pos.x += (o->vel.x - o->pos.x) / 5.0f;
        o->pos.y += (o->vel.y - o->pos.y) / 5.0f;
        o->pos.z += (o->vel.z - o->pos.z) / 5.0f;
        break;
    case 2:
        o->vel.x += o->acc.x;
        o->vel.y += o->acc.y;
        o->vel.z += o->acc.z;
        if (!(o->count_c % 8))
            fx_spawn_26(o, 0);
        if (!--o->count_c)
            o->f0c++;
        o->pos.x += (o->vel.x - o->pos.x) / 10.0f;
        o->pos.y += (o->vel.y - o->pos.y) / 10.0f;
        o->pos.z += (o->vel.z - o->pos.z) / 10.0f;
        break;
    default:
        o->step++;
        break;
    }
}

void fx31_attack_slam_down(GameObject *o)
{
    Fighter *own;
    Fighter *pl;
    Vec3 v;

    own = (Fighter *)o->owner;
    switch (o->f0c) {
    case 0:
        o->f0c++;
        o->count_c = 0;
        obj_set_record_char(o, 124);
    case 1:
        o->count_c++;
        o->scale.x += 0.099999994f;
        if (o->scale.x > 2.0f)
            o->scale.x = 2.0f;
        if (o->count_c == 31) {
            o->f0c++;
            o->vel.x = o->vel.z = 0.0f;
            o->acc.x = o->acc.z = 0.0f;
            o->vel.y = -10.0f;
            o->acc.y = -5.0f;
            cam_set_shake_ramp(60, 60);
            o->hit_on[0] = 0;
            o->scale.x += 4.0f;
        }
        o->scale.y = o->scale.z = o->scale.x;
        if (o->count_c < 16) {
            thunk_math_mat_get_translate(&(pl = PLAYER(own->slot))->body[pl->power_form][12], &v);
            o->vel = own->pos;
            o->vel.y = v.y + 20.0f;
            o->pos.x += (o->vel.x - o->pos.x) / 5.0f;
            o->pos.y += (o->vel.y - o->pos.y) / 5.0f;
            o->pos.z += (o->vel.z - o->pos.z) / 5.0f;
        } else {
            thunk_math_mat_get_translate(&(pl = PLAYER(own->slot))->body[pl->power_form][12], &v);
            o->pos = own->pos;
            o->pos.y = v.y + 20.0f;
        }
        break;
    case 2:
        if ((o->scale.x += 0.099999994f) > 1.0f)
            o->scale.x = 1.0f;
        o->scale.y = o->scale.z = o->scale.x;
        if (o->nwalls) {
            o->f0c++;
        } else {
            o->vel.y += o->acc.y;
            o->pos.y += o->vel.y;
        }
        break;
    default:
        o->hit_on[0] = 1;
        break;
    }
}

void fx31_popup_update(GameObject *o)
{
    Fighter *own;
    Fighter *pl;
    Vec3 v;

    own = (Fighter *)o->owner;
    switch (o->f0c) {
    case 0:
        o->f0c++;
        o->count_c = 0;
        obj_set_record_char(o, 124);
    case 1:
        o->count_c++;
        if (o->count_c == 32) {
            o->f0c++;
            o->vel.x = o->vel.z = 0.0f;
            o->acc.x = o->acc.z = 0.0f;
            o->vel.y = -10.0f;
            o->acc.y = -5.0f;
        }
        o->scale.x += 0.099999994f;
        if (o->scale.x > 2.0f)
            o->scale.x = 2.0f;
        o->scale.y = o->scale.z = o->scale.x;
        if (o->count_c < 16) {
            thunk_math_mat_get_translate(&(pl = PLAYER(own->slot))->body[pl->power_form][12], &v);
            o->vel = own->pos;
            o->vel.y = v.y + 20.0f;
            o->pos.x += (o->vel.x - o->pos.x) / 5.0f;
            o->pos.y += (o->vel.y - o->pos.y) / 5.0f;
            o->pos.z += (o->vel.z - o->pos.z) / 5.0f;
        } else {
            thunk_math_mat_get_translate(&(pl = PLAYER(own->slot))->body[pl->power_form][12], &v);
            o->pos = own->pos;
            o->pos.y = v.y + 20.0f;
        }
        break;
    case 2:
        o->scale.x += 0.099999994f;
        if (o->scale.x > 2.0f)
            o->scale.x = 2.0f;
        if (o->nwalls) {
            o->f0c++;
            fx29_spawn_burst8(o, 0);
            snd_play_char_voice(own, 54);
            cam_set_shake_ramp(60, 60);
            o->hit_on[0] = 0;
            o->scale.x += 4.0f;
        } else {
            o->vel.y += o->acc.y;
            o->pos.y += o->vel.y;
        }
        o->scale.y = o->scale.z = o->scale.x;
        break;
    default:
        o->scale.x += 0.099999994f;
        if (o->scale.x > 1.0f)
            o->scale.x = 1.0f;
        o->scale.y = o->scale.z = o->scale.x;
        o->hit_on[0] = 1;
        break;
    }
}

void fx31_steer_toward_target(GameObject *o, int deg)
{
    Vec3 v;
    Fighter *pl;
    int a;
    int step;

    thunk_math_mat_get_translate(&(pl = PLAYER(1 - o->slot))->body[pl->power_form][4], &v);
    v.x += math_sin_angle16(PLAYER(1 - o->slot)->rot.y) * 50.0f;
    v.z += math_cos_angle16(PLAYER(1 - o->slot)->rot.y) * 50.0f;
    v.x -= o->pos.x;
    v.y -= o->pos.y;
    v.z -= o->pos.z;
    if (v.x == 0.0f)
        v.x = 9.99999997e-07f;
    a = math_atan_angle16(-v.z / v.x) & 0xFFFF;
    if (v.x < 0.0f)
        a += 0x8000;
    a = (a + 0x4000) & 0xFFFF;
    a = (a - o->rot.y) & 0xFFFF;
    if (a & 0x8000)
        a |= 0xFFFF0000;
    step = (float)deg * 65536.0f / 360.0f;
    a = a > 0 ? step : -step;
    o->rot.y = (o->rot.y + a) & 0xFFFF;
    a = math_atan_angle16(-math_signed_sqrt(v.x * v.x + v.z * v.z) / v.y);
    if (v.y < 0.0f)
        a += 0x8000;
    a = (a + 0x4000) & 0xFFFF;
    a = -a;
    a = (a - o->rot.x) & 0xFFFF;
    if (a & 0x8000)
        a |= 0xFFFF0000;
    a = a > 0 ? step : -step;
    o->rot.x = (o->rot.x + a) & 0xFFFF;
}

void fx31_thrown_update(GameObject *o)
{
    Vec3 v;
    Vec3 t;
    Vec3 s;
    Fighter *own = (Fighter *)o->owner;
    Fighter *pl;

    switch (o->f0c) {
    case 0:
        o->f0c++;
        o->f0d = 0;
        o->count_c = 0;
    case 1:
        thunk_math_mat_get_translate(&(pl = PLAYER(own->slot))->body[pl->power_form][12], &v);
        o->vel = own->pos;
        o->vel.y = v.y + 100.0f;
        switch (o->f0d) {
        case 0:
            o->scale.z -= 0.099999994f;
            if (o->scale.z < 0.099999994f) {
                o->scale.z = 0.099999994f;
                o->f0d++;
                o->f0e = 0;
                fx31_set_kind(o, 1);
                o->count_c = 0;
            }
            o->scale.x = o->scale.y = o->scale.z;
            break;
        case 1:
            o->rot.y += 0x71C;
            o->rot.y &= 0xFFFF;
            o->scale.z += 0.099999994f;
            o->count_c++;
            cam_set_shake_ramp(5, 5);
            if (o->scale.z > 3.0f) {
                o->scale.z = 3.0f;
                o->rot.y = pl_angle_to_opponent(own);
                o->rot.z = 0;
                o->rot.x = 0;
                o->f0d++;
                o->f0e = 0;
                o->count_c = 0;
            }
            o->scale.x = o->scale.y = o->scale.z;
            s.x = s.y = s.z = o->scale.x * 0.049999997f;
            fx_spawn_33(o, 1, &o->pos, &s);
            break;
        case 2:
            switch (o->f0e) {
            case 0:
                o->f0e++;
                o->count_c = 0;
            case 1:
                fx31_steer_toward_target(o, 3);
                if (++o->count_c == 30) {
                    o->f0e++;
                    o->count_c = 0;
                }
                if (o->count_c % 3 == 0) {
                    s.x = s.y = s.z = o->scale.x * 0.049999997f;
                    fx_spawn_33(o, 1, &o->pos, &s);
                }
                break;
            case 2:
                o->count_c++;
                if (o->count_c % 3 == 0) {
                    s.x = s.y = s.z = 0.19999999f;
                    fx_spawn_33(o, 1, &o->pos, &s);
                }
                o->part[1]->rot.x += 546;
                if (o->part[1]->rot.x >= 5461) {
                    o->part[1]->rot.x = 5461;
                    o->f0e++;
                    o->count_c = 0;
                }
                break;
            default:
                o->f0d++;
                o->f0e = 0;
                break;
            }
            break;
        case 3:
            switch (o->f0e) {
            case 0:
                o->f0e++;
                o->count_b = 5;
                o->count_c = 20;
            }
            fx31_steer_toward_target(o, 3);
            if (--o->count_c == 0) {
                o->count_c = 20;
                if (--o->count_b == 0) {
                    o->f0d++;
                    o->f0e = 0;
                }
                o->pos.x -= math_sin_angle16(o->rot.y) * 100.0f;
                o->pos.z -= math_cos_angle16(o->rot.y) * 100.0f;
                fx_spawn_32(o, 0);
                snd_play_char_voice(own, 55);
            }
            if (o->count_c % 6 == 0) {
                s.x = s.y = s.z = 0.19999999f;
                if (0U) {
                    o++;
                }
                fx_spawn_33(o, 1, &o->pos, &s);
            }
            break;
        case 4:
            o->part[1]->rot.x -= 546;
            if (o->part[1]->rot.x < 0) {
                o->f0d++;
                o->f0e = 0;
                o->part[1]->rot.x = 0;
            }
            break;
        case 5:
            o->scale.z -= 0.099999994f;
            if (o->scale.z < 0.099999994f) {
                o->scale.z = 0.099999994f;
                o->f0d++;
                o->f0e = 0;
                fx31_set_kind(o, 0);
            }
            o->scale.x = o->scale.y = o->scale.z;
            break;
        default:
            o->f0c++;
            o->f0d = 0;
            o->f0e = 0;
            break;
        }
        APPROACH(o, 5.0f);
        break;
    }
}

void fx31_shrink_follow_owner(GameObject *o)
{
    Fighter *own = (Fighter *)o->owner;
    Fighter *pl;

    switch (o->f0c) {
    case 0:
        o->f0c++;
        o->count_c = 60;
    case 1:
        if (--o->count_c == 0)
            o->f0c++;
        thunk_math_mat_get_translate(&(pl = PLAYER(own->slot))->body[pl->power_form][12], &o->vel);
        o->scale.x -= 0.099999994f;
        if (o->scale.x < 0.5f)
            o->scale.x = 0.5f;
        o->scale.y = o->scale.z = o->scale.x;
        APPROACH(o, 5.0f);
        break;
    default:
        o->step++;
        break;
    }
}

void fx31_mode_attack(GameObject *o)
{
    switch (o->step) {
    case 0:
        o->step++;
        o->f0c = 0;
        o->count_b = 300;
        o->hit_on[0] = o->hit_on[1] = 1;
        o->hit_on[2] = 0;
        fx31_set_kind(o, 0);
    case 1:
        if (fx31_is_attack_changed(o)) {
            o->step++;
            return;
        }
        switch (o->step2) {
        case 3:
            SPIN(o);
            fx31_attack_throw_out(o);
            break;
        case 5:
            SPIN(o);
            fx31_attack_slam_down(o);
            return;
        case 7:
            if (0U) {
            }
            SPIN(o);
            fx31_popup_update(o);
            return;
        case 8:
            fx31_thrown_update(o);
            return;
        case 1:
            SPIN(o);
            fx31_shrink_follow_owner(o);
            break;
        case 2:
        case 4:
        case 6:
        default:
            SPIN(o);
            o->scale.z -= 0.099999994f;
            if (o->scale.z < 0.19999999f)
                o->scale.z = 0.19999999f;
            o->scale.x = o->scale.y = o->scale.z;
            fx31_orbit_attack(o);
            break;
        }
        break;
    default:
        o->sub = o->step = 0;
        fx31_set_kind(o, 0);
        fx31_orbit_attack(o);
        break;
    }
}

void fx31_mode_two(GameObject *o)
{
    switch (o->step) {
    case 0:
        o->step++;
        o->count_b = 10;
        o->hit_on[0] = o->hit_on[1] = o->hit_on[2] = 1;
        fx31_set_kind(o, 0);
    case 1:
        if (--o->count_b <= 0)
            o->step++;
        o->scale.z -= 0.099999994f;
        if (o->scale.z < 0.5f)
            o->scale.z = 0.5f;
        o->scale.x = o->scale.y = o->scale.z;
        break;
    default:
        o->sub = o->step = 0;
        fx31_set_kind(o, 0);
        break;
    }
}

void fx31_mode_three(GameObject *o)
{
    switch (o->step) {
    case 0:
        o->step++;
        o->count_b = 0;
        fx31_set_kind(o, 0);
    case 1:
        if (!fx31_pick_mode3_from_owner(o))
            o->step++;
        switch (o->step2) {
        case 1:
            o->scale.x = o->scale.y = o->scale.z = 0.5f;
            fx31_follow_phase_a(o);
            break;
        case 2:
            o->scale.x = o->scale.y = o->scale.z = 0.5f;
            fx31_follow_circle(o);
            break;
        case 3:
        default:
            o->hit_on[2] = 1;
            o->scale.x = o->scale.y = o->scale.z = 0.5f;
            fx31_follow_phase_b(o);
            break;
        }
        break;
    default:
        o->sub = o->step = 0;
        fx31_set_kind(o, 0);
        break;
    }
}

void fx_update_31(GameObject *o)
{
    Fighter *own = (Fighter *)o->owner;

    if (own == 0) {
        obj_destroy(o);
        return;
    }
    o->visible = own->visible;
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 60;
    case 1:
        if (own->power_form == 0)
            o->state++;
        switch (o->sub) {
        case 1:
            fx31_mode_attack(o);
            if (0U)
                fx31_sync_inner_scale((GameObject *)own);
            break;
        case 2:
            SPIN(o);
            fx31_mode_two(o);
            break;
        case 3:
            SPIN(o);
            fx31_mode_three(o);
            break;
        case 0:
        default:
            SPIN(o);
            fx31_mode_idle(o);
            break;
        }
        fx31_sync_inner_scale(o);
        break;
    case 2:
    default:
        obj_destroy(o);
        break;
    }
}

void fx_spawn_32(GameObject *src, char kind)
{
    GameObject *o;

    if ((o = obj_create(1, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = src->slot;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        o->update = fx_update_32;
        o->owner = (GameObject *)((Fighter *)src);
        o->kind = kind;
        o->rot = src->rot;
        o->scale.x = o->scale.y = o->scale.z = 0.19999999f;
        o->part[0]->active = 1;
        o->part[0]->flags = 31;
        obj_part_set_model(o->part[0], ((char *)g_spr_bank_player_fx) + (signed char)(o->slot * 24),
                           49);
        o->pos = src->pos;
        o->pos.y -= 50.0f;
        o->part[0]->scale.x = o->part[0]->scale.y = o->part[0]->scale.z = 1.0f;
        o->hit_a = 6;
        o->hit_b = 6;
        obj_set_record_char(o, 121);
        o->hit_on[1] = 1;
    }
}

void fx_update_32(GameObject *o)
{
    Vec3 unused;
    float s;
    Vec3 scale;

    o->visible = ((Fighter *)o->owner)->visible;
    o->part[0]->rot.x += 0x1555;
    o->part[0]->rot.x &= 0xFFFF;
    o->part[0]->rot.y += 0x71C;
    o->part[0]->rot.y &= 0xFFFF;
    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->count_a = 0;
        s = 50.0f;
        o->vel.x = math_sin_angle16(o->rot.y) * math_cos_angle16(o->rot.x) * s;
        o->vel.z = math_cos_angle16(o->rot.y) * math_cos_angle16(o->rot.x) * s;
        o->vel.y = -(math_sin_angle16(o->rot.x) * s);
    case 1:
        o->count_a++;
        if (o->count_a <= 5)
            o->hit_on[2] = 1;
        else
            o->hit_on[2] = 0;
        if (o->timer % 4 == 0) {
            scale.x = scale.y = scale.z = 0.19999999f;
            fx_spawn_33(o, 0, &o->pos, &scale);
        }
        if (o->ncontacts || o->nwalls) {
            o->state++;
            fx_spawn_03(&o->pos, o->slot, 87, 0.39999998f);
        } else if (--o->timer == 0) {
            o->state++;
        }
        o->pos.x += o->vel.x;
        o->pos.z += o->vel.z;
        o->pos.y += o->vel.y;
        break;
    case 2:
    default:
        obj_destroy(o);
        break;
    }
}

void fx_spawn_33(GameObject *src, char kind, Vec3 *pos, Vec3 *scale)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = src->slot;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        o->update = fx_update_33;
        o->owner = (GameObject *)((Fighter *)src);
        o->scale = *scale;
        o->kind = kind;
        o->rot = src->rot;
        o->pos = *pos;
        o->count_b = 4;
        o->count_c = (unsigned int)(math_rand_float() * 255.0f) % 16;
        o->part[0]->active = 1;
        o->part[0]->flags = 575;
        obj_part_set_model(o->part[0], ((char *)g_spr_bank_player_fx) + (signed char)(o->slot * 24),
                           o->count_c + 10);
        o->part[0]->scale.x = o->scale.x;
        o->part[0]->scale.y = o->scale.y;
        o->part[0]->scale.z = o->scale.z;
        o->part[0]->color.a = 1.0f;
        o->part[0]->color.r = 1.0f;
        o->part[0]->color.g = 1.0f;
        o->part[0]->color.b = 1.0f;
    }
}
