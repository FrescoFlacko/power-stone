/* @unit 0c07438c-0c07660c -macsave=1 -extra=a=400 */

#include "game/globals.h"


extern int math_atan_angle16(float);
extern float math_signed_sqrt(float);
extern void pl_start_motion(Fighter *, int, int);
extern signed char pl_step_motion(Fighter *);
extern void pl_apply_velocity(Fighter *);
extern void pl_apply_acceleration(Fighter *);
extern void pl_apply_motion_translation(Fighter *);
extern int pl_angle_to_opponent(Fighter *);
extern void pl_start_hit_freeze(void *, int);
extern void pl_end_action_choose_state(Fighter *);
extern void obj_set_record_char(GameObject *, int);
extern void fx_spawn_jack_blade_glint(GameObject *, unsigned char);
extern void fx_spawn_jack_model_row(Fighter *, int);
extern void fx_spawn_jack_short_flash(Fighter *, unsigned char);
extern void fx_spawn_on_player_part(int, int, int, int, int, int, Vec3 *, Vec3 *);
extern void fx_spawn_jack_projectile(Fighter *, unsigned char);
extern void fx_spawn_jack_projectile_alt(Fighter *, unsigned char);

static void jack_sp1_dispatch(Fighter *p);
static void jack_sp2_dispatch(Fighter *p);
static void jack_sp3_dispatch(Fighter *p);
static void jack_sp4_dispatch(Fighter *p);
static void jack_sp6_dispatch(Fighter *p);
static void jack_sp8_dispatch(Fighter *p);
static void jack_sp5_dispatch(Fighter *p);

void pl_jack_attack_state_update(Fighter *p)
{
    switch (p->attack_kind) {
    case 1:
        jack_sp1_dispatch(p);
        break;
    case 2:
        jack_sp2_dispatch(p);
        break;
    case 3:
        jack_sp3_dispatch(p);
        break;
    case 4:
        jack_sp4_dispatch(p);
        break;
    case 6:
        jack_sp6_dispatch(p);
        break;
    case 5:
    case 7:
        jack_sp5_dispatch(p);
        break;
    case 8:
        jack_sp8_dispatch(p);
        break;
    }
}

static void jack_sp1_p0(Fighter *p)
{
    float dx, dy, dz;
    int ang;

    if ((p->power_gauge -= 240.0f) < 0)
        p->power_gauge = 0;
    p->vel.x = p->vel.y = p->vel.z = 0.0f;
    p->acc.x = p->acc.y = p->acc.z = 0.0f;
    dx = p->opponent->pos.x - p->pos.x;
    dy = p->opponent->pos.y - p->pos.y;
    dz = p->opponent->pos.z - p->pos.z;
    if (dx == 0.0f)
        dx = 1.0e-6f;
    if (dy == 0.0f)
        dy = 1.0e-6f;
    if (dz == 0.0f)
        dz = 1.0e-6f;
    ang = math_atan_angle16(-dz / dx);
    if (dx < 0.0f)
        ang += 0x8000;
    p->rot.y = (unsigned short)(ang + 0x4000);
    ang = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
    if (dy < 0.0f)
        ang += 0x8000;
    ang += 0x4000;
    ang = (unsigned short)ang;
    if (ang > 0x8000 || ang < 0xaaa) {
        pl_start_motion(p, 1, 96);
        fx_spawn_jack_blade_glint((GameObject *)p, 0);
        p->count_a = 0;
    } else {
        pl_start_motion(p, 1, 100);
        fx_spawn_jack_blade_glint((GameObject *)p, 1);
        p->count_a = 1;
    }
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->timer = 0;
    p->step2++;
}

static void jack_sp1_p1(Fighter *p)
{
    pl_step_motion(p);
    if (p->timer++ == 10) {
        p->step2++;
    }
}

static void jack_sp1_p2(Fighter *p)
{
    pl_step_motion(p);
    if (!p->count_a) {
        p->body[p->power_form][6].scale.y += 1.0f;
        p->face[p->power_form][0].scale.y += 1.0f;
        p->face[p->power_form][1].scale.y += 1.0f;
        p->face[p->power_form][2].scale.y += 1.0f;
        p->hand_l[p->power_form][0].scale.y += 0.099999994f;
        p->hand_l[p->power_form][0].scale.z += 0.099999994f;
        p->hand_l[p->power_form][0].rot.x -= 4187;
    } else {
        p->body[p->power_form][10].scale.y += 1.0f;
        p->face[p->power_form][5].scale.y += 1.0f;
        p->face[p->power_form][6].scale.y += 1.0f;
        p->face[p->power_form][7].scale.y += 1.0f;
        p->extra[p->power_form][0].scale.y += 0.099999994f;
        p->extra[p->power_form][0].scale.z += 0.099999994f;
        p->extra[p->power_form][0].rot.x -= 4187;
    }
    if (p->timer++ == 20) {
        p->step2++;
    }
}

static void jack_sp1_p3(Fighter *p)
{
    pl_step_motion(p);
    if (!p->count_a) {
        p->hand_l[p->power_form][0].rot.x -= 4187;
    } else {
        p->extra[p->power_form][0].rot.x -= 4187;
    }
    if (p->timer++ == 40) {
        p->step2++;
    }
}

static void jack_sp1_p4(Fighter *p)
{
    pl_step_motion(p);
    if (!p->count_a) {
        p->body[p->power_form][6].scale.y -= 1.0f;
        p->face[p->power_form][0].scale.y -= 1.0f;
        p->face[p->power_form][1].scale.y -= 1.0f;
        p->face[p->power_form][2].scale.y -= 1.0f;
        p->hand_l[p->power_form][0].scale.y -= 0.099999994f;
        p->hand_l[p->power_form][0].scale.z -= 0.099999994f;
        p->hand_l[p->power_form][0].rot.x -= 4187;
    } else {
        p->body[p->power_form][10].scale.y -= 1.0f;
        p->face[p->power_form][5].scale.y -= 1.0f;
        p->face[p->power_form][6].scale.y -= 1.0f;
        p->face[p->power_form][7].scale.y -= 1.0f;
        p->extra[p->power_form][0].scale.y -= 0.099999994f;
        p->extra[p->power_form][0].scale.z -= 0.099999994f;
        p->extra[p->power_form][0].rot.x -= 4187;
    }
    if (p->timer++ == 50) {
        p->step2++;
    }
}

static void jack_sp1_p5(Fighter *p)
{
    pl_step_motion(p);
    if (p->key_flags) {
        p->step2++;
    }
}

static void jack_sp1_p6(Fighter *p)
{
    pl_end_action_choose_state(p);
}

static void jack_sp1_dispatch(Fighter *p)
{
    switch (p->step2) {
    case 0:
        jack_sp1_p0(p);
        break;
    case 1:
        jack_sp1_p1(p);
        break;
    case 2:
        jack_sp1_p2(p);
        break;
    case 3:
        jack_sp1_p3(p);
        break;
    case 4:
        jack_sp1_p4(p);
        break;
    case 5:
        jack_sp1_p5(p);
        break;
    case 6:
        jack_sp1_p6(p);
        break;
    }
}

static void jack_sp2_p0(Fighter *p)
{
    float dx, dy, dz;
    int ang;

    if ((p->power_gauge -= 240.0f) < 0)
        p->power_gauge = 0;
    p->vel.x = p->vel.y = p->vel.z = 0.0f;
    p->acc.x = p->acc.y = p->acc.z = 0.0f;
    dx = p->opponent->pos.x - p->pos.x;
    dy = p->opponent->pos.y - p->pos.y;
    dz = p->opponent->pos.z - p->pos.z;
    if (dx == 0.0f)
        dx = 1.0e-6f;
    if (dy == 0.0f)
        dy = 1.0e-6f;
    if (dz == 0.0f)
        dz = 1.0e-6f;
    ang = math_atan_angle16(-dz / dx);
    if (dx < 0.0f)
        ang += 0x8000;
    ang += 0x4000;
    ang = (unsigned short)ang;
    p->rot.y = ang;
    ang = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
    if (dy < 0.0f)
        ang += 0x8000;
    ang += 0x4000;
    ang = (unsigned short)ang;
    if (ang > 0x8000 || ang < 0x1555) {
        pl_start_motion(p, 1, 98);
        p->count_a = 0;
    } else {
        pl_start_motion(p, 1, 101);
        p->count_a = 1;
    }
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->timer = 0;
    p->step2++;
}

static void jack_sp2_p1(Fighter *p)
{
    pl_step_motion(p);
    if (!p->count_a) {
        if (p->timer++ == 7)
            goto spawn;
    } else {
        if (p->timer++ == 6) {
        spawn:
            fx_spawn_on_player_part(p->slot, 0, 13, 0, 60, 0, &k_jack_sp2_p1_fx_from, &k_jack_sp2_p1_fx_to);
            fx_spawn_jack_short_flash(p, 0);
            p->step2++;
        }
    }
}

static void jack_sp2_p2(Fighter *p)
{
    pl_step_motion(p);
    p->body[p->power_form][13].scale.y += 1.0f;
    p->face[p->power_form][19].scale.y += 1.0f;
    if (!p->count_a) {
        if (p->timer++ == 17)
            p->step2++;
    } else {
        if (p->timer++ == 12)
            p->step2++;
    }
}

static void jack_sp2_p3(Fighter *p)
{
    pl_step_motion(p);
    p->body[p->power_form][13].scale.y -= 1.0f;
    p->face[p->power_form][19].scale.y -= 1.0f;
    if (!p->count_a) {
        if (p->timer++ == 27)
            p->step2++;
    } else {
        if (p->timer++ == 18)
            p->step2++;
    }
}

static void jack_sp2_p4(Fighter *p)
{
    pl_step_motion(p);
    if (p->key_flags) {
        p->step2++;
    }
}

static void jack_sp2_p5(Fighter *p)
{
    pl_end_action_choose_state(p);
}

static void jack_sp2_dispatch(Fighter *p)
{
    switch (p->step2) {
    case 0:
        jack_sp2_p0(p);
        break;
    case 1:
        jack_sp2_p1(p);
        break;
    case 2:
        jack_sp2_p2(p);
        break;
    case 3:
        jack_sp2_p3(p);
        break;
    case 4:
        jack_sp2_p4(p);
        break;
    case 5:
        jack_sp2_p5(p);
        break;
    }
}

static void jack_sp3_p0(Fighter *p)
{
    float dx, dy, dz;
    int ang;

    if ((p->power_gauge -= 240.0f) < 0)
        p->power_gauge = 0;
    p->vel.x = p->vel.y = p->vel.z = 0.0f;
    p->acc.x = p->acc.y = p->acc.z = 0.0f;
    dx = p->opponent->pos.x - p->pos.x;
    dy = p->opponent->pos.y - p->pos.y;
    dz = p->opponent->pos.z - p->pos.z;
    if (dx == 0.0f)
        dx = 1.0e-6f;
    if (dy == 0.0f)
        dy = 1.0e-6f;
    if (dz == 0.0f)
        dz = 1.0e-6f;
    ang = math_atan_angle16(-dz / dx);
    if (dx < 0.0f)
        ang += 0x8000;
    p->rot.y = (unsigned short)(ang + 0x4000);
    ang = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
    if (dy < 0.0f)
        ang += 0x8000;
    ang += 0x4000;
    ang = (unsigned short)ang;
    if (ang < 0x8000 || ang > 0xf555) {
        pl_start_motion(p, 1, 97);
        fx_spawn_jack_blade_glint((GameObject *)p, 1);
    } else {
        pl_start_motion(p, 1, 102);
        fx_spawn_jack_blade_glint((GameObject *)p, 1);
    }
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->timer = 0;
    p->step2++;
}

static void jack_sp3_p1(Fighter *p)
{
    pl_step_motion(p);
    if (p->timer++ == 10) {
        p->step2++;
    }
}

static void jack_sp3_p2(Fighter *p)
{
    pl_step_motion(p);
    p->body[p->power_form][10].scale.y += 1.0f;
    p->face[p->power_form][5].scale.y += 1.0f;
    p->face[p->power_form][6].scale.y += 1.0f;
    p->face[p->power_form][7].scale.y += 1.0f;
    p->extra[p->power_form][0].scale.y += 0.099999994f;
    p->extra[p->power_form][0].scale.z += 0.099999994f;
    p->extra[p->power_form][0].rot.x -= 4187;
    if (p->timer++ == 20) {
        p->step2++;
    }
}

static void jack_sp3_p3(Fighter *p)
{
    pl_step_motion(p);
    p->extra[p->power_form][0].rot.x += 4187;
    if (p->timer++ == 40) {
        p->step2++;
    }
}

static void jack_sp3_p4(Fighter *p)
{
    pl_step_motion(p);
    p->body[p->power_form][10].scale.y -= 1.0f;
    p->face[p->power_form][5].scale.y -= 1.0f;
    p->face[p->power_form][6].scale.y -= 1.0f;
    p->face[p->power_form][7].scale.y -= 1.0f;
    p->extra[p->power_form][0].scale.y -= 0.099999994f;
    p->extra[p->power_form][0].scale.z -= 0.099999994f;
    p->extra[p->power_form][0].rot.x -= 4187;
    if (p->timer++ == 50) {
        p->step2++;
    }
}

static void jack_sp3_p5(Fighter *p)
{
    pl_step_motion(p);
    if (p->key_flags) {
        p->step2++;
    }
}

static void jack_sp3_p6(Fighter *p)
{
    pl_end_action_choose_state(p);
}

static void jack_sp3_dispatch(Fighter *p)
{
    switch (p->step2) {
    case 0:
        jack_sp3_p0(p);
        break;
    case 1:
        jack_sp3_p1(p);
        break;
    case 2:
        jack_sp3_p2(p);
        break;
    case 3:
        jack_sp3_p3(p);
        break;
    case 4:
        jack_sp3_p4(p);
        break;
    case 5:
        jack_sp3_p5(p);
        break;
    case 6:
        jack_sp3_p6(p);
        break;
    }
}

static void jack_sp4_p0(Fighter *p)
{
    float dx, dy, dz;
    int ang;

    if ((p->power_gauge -= 240.0f) < 0)
        p->power_gauge = 0;
    p->vel.x = p->vel.y = p->vel.z = 0.0f;
    p->acc.x = p->acc.y = p->acc.z = 0.0f;
    dx = p->opponent->pos.x - p->pos.x;
    dy = p->opponent->pos.y - p->pos.y;
    dz = p->opponent->pos.z - p->pos.z;
    if (dx == 0.0f)
        dx = 1.0e-6f;
    if (dy == 0.0f)
        dy = 1.0e-6f;
    if (dz == 0.0f)
        dz = 1.0e-6f;
    ang = math_atan_angle16(-dz / dx);
    if (dx < 0.0f)
        ang += 0x8000;
    p->rot.y = (unsigned short)(ang + 0x4000);
    ang = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
    if (dy < 0.0f)
        ang += 0x8000;
    ang += 0x4000;
    ang = (unsigned short)ang;
    if (ang < 0x8000 || ang > 0xf555) {
        pl_start_motion(p, 1, 99);
    } else {
        pl_start_motion(p, 1, 103);
    }
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->timer = 0;
    p->step2++;
}

static void jack_sp4_p1(Fighter *p)
{
    pl_step_motion(p);
    if (p->timer++ == 14) {
        fx_spawn_on_player_part(p->slot, 0, 16, 0, 60, 0, &k_jack_sp4_p1_fx_from, &k_jack_sp4_p1_fx_to);
        fx_spawn_jack_short_flash(p, 1);
        p->step2++;
    }
}

static void jack_sp4_p2(Fighter *p)
{
    pl_step_motion(p);
    p->body[p->power_form][16].scale.y += 1.0f;
    p->face[p->power_form][21].scale.y += 1.0f;
    if (p->timer++ == 22) {
        p->step2++;
    }
}

static void jack_sp4_p3(Fighter *p)
{
    pl_step_motion(p);
    p->body[p->power_form][16].scale.y -= 1.0f;
    p->face[p->power_form][21].scale.y -= 1.0f;
    if (p->timer++ == 30) {
        p->step2++;
    }
}

static void jack_sp4_p4(Fighter *p)
{
    pl_step_motion(p);
    if (p->key_flags) {
        p->step2++;
    }
}

static void jack_sp4_p5(Fighter *p)
{
    pl_end_action_choose_state(p);
}

static void jack_sp4_dispatch(Fighter *p)
{
    switch (p->step2) {
    case 0:
        jack_sp4_p0(p);
        break;
    case 1:
        jack_sp4_p1(p);
        break;
    case 2:
        jack_sp4_p2(p);
        break;
    case 3:
        jack_sp4_p3(p);
        break;
    case 4:
        jack_sp4_p4(p);
        break;
    case 5:
        jack_sp4_p5(p);
        break;
    }
}

void jack_dead1_p0(Fighter *p)
{
    p->vel.x = p->vel.y = p->vel.z = 0.0f;
    p->acc.x = p->acc.y = p->acc.z = 0.0f;
    pl_start_motion(p, 1, 105);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    pl_start_hit_freeze(p, 0);
    fx_spawn_jack_model_row(p, 0);
    p->timer = 40;
    p->step2++;
}

void jack_dead1_p1(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (--p->timer == 0) {
        p->body[p->power_form][6].scale.y = 3.0f;
        p->body[p->power_form][7].scale.y = 3.0f;
        p->face[p->power_form][0].scale.y = 3.0f;
        p->face[p->power_form][1].scale.y = 3.0f;
        p->face[p->power_form][2].scale.y = 3.0f;
        p->body[p->power_form][10].scale.y = 3.0f;
        p->body[p->power_form][11].scale.y = 3.0f;
        p->face[p->power_form][5].scale.y = 3.0f;
        p->face[p->power_form][6].scale.y = 3.0f;
        p->face[p->power_form][7].scale.y = 3.0f;
        fx_spawn_on_player_part(p->slot, 0, 7, 1, 300, 100, &k_jack_dead1_p1_fx_from, &k_jack_dead1_p1_fx_to);
        fx_spawn_on_player_part(p->slot, 0, 11, 1, 300, 100, &k_jack_dead1_p1_fx_from, &k_jack_dead1_p1_fx_to);
        p->timer = 12;
        p->step2++;
    }
}

void jack_dead1_p2(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (--p->timer == 0) {
        p->timer = 12;
        p->step2++;
    }
}

void jack_dead1_p3(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (--p->timer == 0) {
        p->timer = 12;
        p->step2++;
    }
}

void jack_dead1_p4(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (--p->timer == 0) {
        p->timer = 12;
        p->step2++;
    }
}

void jack_dead1_p5(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (--p->timer == 0) {
        p->timer = 12;
        p->step2++;
    }
}

void jack_dead1_p6(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (p->key_flags) {
        p->step2++;
    }
}

void jack_dead1_p7(Fighter *p)
{
    pl_end_action_choose_state(p);
}

static void jack_sp6_p0(Fighter *p)
{
    p->vel.x = p->vel.y = p->vel.z = 0.0f;
    p->acc.x = p->acc.y = p->acc.z = 0.0f;
    if (((unsigned int)p->held) & 0xf0) {
    }
    pl_start_motion(p, 1, 104);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->timer = 0;
    p->step2++;
}

static void jack_sp6_p1(Fighter *p)
{
    p->rot.y = pl_angle_to_opponent(p);
    p->timer++;
    if (p->timer == 20) {
        pl_start_hit_freeze(p, 0);
    }
    if (p->timer == 54 || p->timer == 60 || p->timer == 66 || p->timer == 72 || p->timer == 78 ||
        p->timer == 84 || p->timer == 90 || p->timer == 96) {
        fx_spawn_jack_projectile(p, (p->timer - 54) / 3);
        fx_spawn_jack_projectile(p, (p->timer - 54) / 3 + 1);
    }
    pl_step_motion(p);
    if (p->key_flags) {
        p->step2++;
    }
}

static void jack_sp6_p2(Fighter *p)
{
    pl_end_action_choose_state(p);
}

static void jack_sp6_dispatch(Fighter *p)
{
    switch (p->step2) {
    case 0:
        jack_sp6_p0(p);
        break;
    case 1:
        jack_sp6_p1(p);
        break;
    case 2:
        jack_sp6_p2(p);
        break;
    }
}

void jack_dead2_p0(Fighter *p)
{
    pl_start_hit_freeze(p, 0);
    p->vel.x = p->vel.y = p->vel.z = 0.0f;
    p->acc.x = p->acc.y = p->acc.z = 0.0f;
    pl_start_motion(p, 1, 14);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->timer = 10;
    p->step2++;
}

void jack_dead2_p1(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    p->body[p->power_form][6].scale.y += 0.5f;
    p->body[p->power_form][7].scale.y += 0.5f;
    p->body[p->power_form][10].scale.y += 0.5f;
    p->body[p->power_form][11].scale.y += 0.5f;
    p->body[p->power_form][13].scale.y += 0.5f;
    p->body[p->power_form][14].scale.y += 0.5f;
    p->body[p->power_form][16].scale.y += 0.5f;
    p->body[p->power_form][17].scale.y += 0.5f;
    if (--p->timer == 0) {
        p->timer = 10;
        p->step2++;
    }
}

void jack_dead2_p2(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    p->body[p->power_form][6].scale.y -= 0.5f;
    p->body[p->power_form][7].scale.y -= 0.5f;
    p->body[p->power_form][10].scale.y -= 0.5f;
    p->body[p->power_form][11].scale.y -= 0.5f;
    p->body[p->power_form][13].scale.y -= 0.5f;
    p->body[p->power_form][14].scale.y -= 0.5f;
    p->body[p->power_form][16].scale.y -= 0.5f;
    p->body[p->power_form][17].scale.y -= 0.5f;
    if (--p->timer == 0) {
        pl_start_motion(p, 1, 54);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->timer = 10;
        p->step2++;
    }
}

void jack_dead2_p3(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    p->body[p->power_form][6].scale.y += 0.5f;
    p->body[p->power_form][7].scale.y += 0.5f;
    p->body[p->power_form][10].scale.y += 0.5f;
    p->body[p->power_form][11].scale.y += 0.5f;
    p->body[p->power_form][13].scale.y += 0.5f;
    p->body[p->power_form][14].scale.y += 0.5f;
    p->body[p->power_form][16].scale.y += 0.5f;
    p->body[p->power_form][17].scale.y += 0.5f;
    if (--p->timer == 0) {
        p->timer = 10;
        p->step2++;
    }
}

void jack_dead2_p4(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    p->body[p->power_form][6].scale.y -= 0.5f;
    p->body[p->power_form][7].scale.y -= 0.5f;
    p->body[p->power_form][10].scale.y -= 0.5f;
    p->body[p->power_form][11].scale.y -= 0.5f;
    p->body[p->power_form][13].scale.y -= 0.5f;
    p->body[p->power_form][14].scale.y -= 0.5f;
    p->body[p->power_form][16].scale.y -= 0.5f;
    p->body[p->power_form][17].scale.y -= 0.5f;
    if (--p->timer == 0) {
        pl_start_motion(p, 1, 49);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->timer = 10;
        p->step2++;
    }
}

void jack_dead2_p5(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    p->body[p->power_form][6].scale.y += 0.5f;
    p->body[p->power_form][7].scale.y += 0.5f;
    p->body[p->power_form][10].scale.y += 0.5f;
    p->body[p->power_form][11].scale.y += 0.5f;
    p->body[p->power_form][13].scale.y += 0.5f;
    p->body[p->power_form][14].scale.y += 0.5f;
    p->body[p->power_form][16].scale.y += 0.5f;
    p->body[p->power_form][17].scale.y += 0.5f;
    if (--p->timer == 0) {
        p->timer = 10;
        p->step2++;
    }
}

void jack_dead2_p6(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    p->body[p->power_form][6].scale.y -= 0.5f;
    p->body[p->power_form][7].scale.y -= 0.5f;
    p->body[p->power_form][10].scale.y -= 0.5f;
    p->body[p->power_form][11].scale.y -= 0.5f;
    p->body[p->power_form][13].scale.y -= 0.5f;
    p->body[p->power_form][14].scale.y -= 0.5f;
    p->body[p->power_form][16].scale.y -= 0.5f;
    p->body[p->power_form][17].scale.y -= 0.5f;
    if (--p->timer == 0) {
        p->timer = 10;
        p->step2++;
    }
}

void jack_dead2_p7(Fighter *p)
{
    pl_step_motion(p);
    if (p->key_flags) {
        pl_end_action_choose_state(p);
    }
}

static void jack_sp8_p0(Fighter *p)
{
    pl_start_hit_freeze(p, 0);
    p->vel.x = p->vel.y = p->vel.z = 0.0f;
    p->acc.x = p->acc.y = p->acc.z = 0.0f;
    if (((unsigned int)p->held) & 0xf0) {
    }
    pl_start_motion(p, 1, 109);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->timer = 0;
    p->step2++;
}

static void jack_sp8_p1(Fighter *p)
{
    p->rot.y = pl_angle_to_opponent(p);
    p->timer++;
    if (p->timer == 54 || p->timer == 60 || p->timer == 66 || p->timer == 72 || p->timer == 78 ||
        p->timer == 84 || p->timer == 90 || p->timer == 96) {
        fx_spawn_jack_projectile_alt(p, (p->timer - 54) / 3);
        fx_spawn_jack_projectile_alt(p, (p->timer - 54) / 3 + 1);
    }
    pl_step_motion(p);
    if (p->key_flags) {
        p->step2++;
    }
}

static void jack_sp8_p2(Fighter *p)
{
    pl_end_action_choose_state(p);
}

static void jack_sp8_dispatch(Fighter *p)
{
    switch (p->step2) {
    case 0:
        jack_sp8_p0(p);
        break;
    case 1:
        jack_sp8_p1(p);
        break;
    case 2:
        jack_sp8_p2(p);
        break;
    }
}

static void jack_sp5_p0(Fighter *p)
{
    p->vel.x = p->vel.y = p->vel.z = 0.0f;
    p->acc.x = p->acc.y = p->acc.z = 0.0f;
    pl_start_motion(p, 1, 106);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    fx_spawn_jack_model_row(p, 0);
    p->timer = 0;
    p->step2++;
}

static void jack_sp5_p1(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (p->key_flags) {
        pl_start_motion(p, 1, 107);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->body[p->power_form][6].scale.y = 3.0f;
        p->body[p->power_form][7].scale.y = 3.0f;
        p->face[p->power_form][0].scale.y = 3.0f;
        p->face[p->power_form][1].scale.y = 3.0f;
        p->face[p->power_form][2].scale.y = 3.0f;
        p->body[p->power_form][10].scale.y = 3.0f;
        p->body[p->power_form][11].scale.y = 3.0f;
        p->face[p->power_form][5].scale.y = 3.0f;
        p->face[p->power_form][6].scale.y = 3.0f;
        p->face[p->power_form][7].scale.y = 3.0f;
        fx_spawn_on_player_part(p->slot, 0, 7, 1, 300, 98, &k_jack_sp5_p1_fx_from, &k_jack_sp5_p1_fx_to);
        fx_spawn_on_player_part(p->slot, 0, 11, 1, 300, 98, &k_jack_sp5_p1_fx_from, &k_jack_sp5_p1_fx_to);
        p->vel.y = 0.0f;
        p->acc.y = 0.099999994f;
        p->timer = 120;
        p->count_a = 0;
        p->step2++;
    }
    if (++p->timer == 4) {
        pl_start_hit_freeze(p, 0);
    }
}

static void jack_sp5_p2(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (++p->count_a > 37) {
        p->count_a = 37;
    }
    p->rot.y += (int)((float)p->count_a * 65536.0f / 360.0f);
    if (p->timer % 8 == 0) {
        obj_set_record_char((GameObject *)p, 121);
    }
    if (--p->timer == 0) {
        obj_set_record_char((GameObject *)p, 122);
        p->body[p->power_form][6].scale.y = 1.0f;
        p->body[p->power_form][7].scale.y = 1.0f;
        p->face[p->power_form][0].scale.y = 1.0f;
        p->face[p->power_form][1].scale.y = 1.0f;
        p->face[p->power_form][2].scale.y = 1.0f;
        p->body[p->power_form][10].scale.y = 1.0f;
        p->body[p->power_form][11].scale.y = 1.0f;
        p->face[p->power_form][5].scale.y = 1.0f;
        p->face[p->power_form][6].scale.y = 1.0f;
        p->face[p->power_form][7].scale.y = 1.0f;
        p->vel.y = 0.0f;
        p->acc.y = -1.5f;
        p->timer = 37;
        p->count_b = 17;
        p->step2++;
    }
}

static void jack_sp5_p3(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (--p->count_b < 0) {
        p->hit_on[0] = 1;
    }
    if (--p->count_a < 0) {
        p->count_a = 0;
    }
    p->rot.y += (int)((float)p->count_a * 65536.0f / 360.0f);
    if (--p->timer == 0) {
        pl_start_motion(p, 1, 108);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->step2++;
        p->step2++;
    }
}

static void jack_sp5_p4(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (p->key_flags) {
        p->step2++;
    }
}

static void jack_sp5_p5(Fighter *p)
{
    pl_end_action_choose_state(p);
}

static void jack_sp5_dispatch(Fighter *p)
{
    switch (p->step2) {
    case 0:
        jack_sp5_p0(p);
        break;
    case 1:
        jack_sp5_p1(p);
        break;
    case 2:
        jack_sp5_p2(p);
        break;
    case 3:
        jack_sp5_p3(p);
        break;
    case 4:
        jack_sp5_p4(p);
        break;
    case 5:
        jack_sp5_p5(p);
        break;
    }
}
