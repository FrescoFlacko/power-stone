/* @unit 0c0ae1b4-0c0ae77c -macsave=1 -extra=a=400 */
#include "game/globals.h"

typedef struct {
    char p0[0xB0];
    struct {
        Vec3 at;
        Vec3 eye;
    } view;
} Cam;
typedef struct {
    Vec3 at;
    Vec3 eye;
} View;
extern float math_signed_sqrt(float);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void math_vec3_accumulate(Vec3 *a, Vec3 *b);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_set_mode_owner(GameObject *, int, int);
extern void stage_obj_load_layout_pos(GameObject *);
extern void stage_obj_on_break(GameObject *);
extern void fx_spawn_with_params(Vec3 *, float, float, float, float);
extern int game_should_end_effects(void);

void obj_update_distance_cull_b(GameObject *o)
{
    View *w = (View *)(&((Cam *)g_cam_records)[0].view);
    Vec3 *eye = &w->eye;
    float dx, dz, d;

    dx = eye->x - o->pos.x;
    dz = eye->z - o->pos.z;
    d = math_signed_sqrt(dx * dx + dz * dz);
    if (d < 200.0f) {
        o->visible = 0;
    } else {
        d -= 200.0f;
        if (d < 300.0f) {
            o->flags |= 0x400;
            o->alpha = d / 300.0f;
        } else {
            o->flags &= 0xFBFF;
        }
        o->visible = 1;
    }
}

void stage_type02_free_init(GameObject *o)
{
    o->slot = 2;
    o->state++;
    o->vel = k_stage_type02_free_vel;
    o->acc = k_stage_type02_free_vel;
    o->attach_mtx = 0;
    o->hit_on[2] = 0;
}

void stage_type02_free_noop(GameObject *o)
{
}

void stage_type02_mode_00_free(GameObject *o)
{
    switch (o->state) {
    case 0:
        stage_type02_free_init(o);
        break;
    case 1:
        stage_type02_free_noop(o);
        break;
    }
}

void stage_type02_held_init(GameObject *o)
{
    o->state++;
    o->hit_on[2] = 1;
}

void stage_type02_held_noop(GameObject *o)
{
}

void stage_type02_mode_05_held(GameObject *o)
{
    Fighter *pl = (Fighter *)o->owner;

    if (!pl->held_kind) {
        obj_set_mode_owner(o, 0, 2);
        return;
    }
    switch (o->state) {
    case 0:
        stage_type02_held_init(o);
        break;
    case 1:
        stage_type02_held_noop(o);
        break;
    }
    pl->held_obj = o;
}

void stage_type02_break_step(GameObject *o)
{
    Fighter *pl = (Fighter *)o->owner;
    Vec3 v;

    o->state++;
    stage_obj_on_break(o);
    v = o->pos;
    v.y += 50.0f;
    fx_spawn_with_params(&v, 1.0f, 1.0f, 1.0f, 2.0f);
    obj_part_set_model(o->part[0], g_res_stage_b, o->rec->f1);
    o->attach_mtx = (void *)(&pl->body[pl->power_form][8]);
    o->pos = k_stage_type02_break_step_pos;
    o->rot = k_stage_type02_break_step_rot;
}

void stage_type02_mode_18_noop(GameObject *o)
{
}

void stage_type02_mode_18_held(GameObject *o)
{
    Fighter *pl = (Fighter *)o->owner;

    if (!pl->held_kind) {
        obj_set_mode_owner(o, 4, pl->slot);
        return;
    }
    switch (o->state) {
    case 0:
        stage_type02_break_step(o);
        break;
    case 1:
        stage_type02_mode_18_noop(o);
        break;
    }
    pl->held_obj = o;
}

void stage_type02_shake_init(GameObject *o)
{
    o->state++;
}

void stage_type02_shake_step(GameObject *o)
{
    if (o->timer / 2 % 2)
        o->part[0]->pos.x = 3.0f;
    else
        o->part[0]->pos.x = -3.0f;
    if (o->timer == 15) {
        o->state++;
        o->part[0]->pos.x = 0.0f;
    }
    o->timer++;
}

void stage_type02_shake_end(GameObject *o)
{
    obj_set_mode_owner(o, 0, 2);
}

void stage_type02_mode_01_shake(GameObject *o)
{
    switch (o->state) {
    case 0:
        stage_type02_shake_init(o);
        break;
    case 1:
        stage_type02_shake_step(o);
        break;
    case 2:
        stage_type02_shake_end(o);
        break;
    }
}

void stage_type02_break_init(GameObject *o)
{
    o->state++;
    o->hit_on[2] = 1;
}

void stage_type02_break_finish(GameObject *o)
{
    stage_obj_on_break(o);
    obj_set_mode_owner(o, 3, 2);
}

void stage_type02_mode_02_break(GameObject *o)
{
    switch (o->state) {
    case 0:
        stage_type02_break_init(o);
        break;
    case 1:
        stage_type02_break_finish(o);
        break;
    }
}

void stage_type02_respawn_init(GameObject *o)
{
    o->state++;
    o->visible = 0;
    o->slot = 2;
    obj_part_set_model(o->part[0], g_res_stage_b, o->rec->model);
    stage_obj_load_layout_pos(o);
}

void stage_type02_respawn_wait(GameObject *o)
{
    switch (o->sub) {
    case 0:
        if (++o->timer >= 900) {
            o->sub++;
            o->timer = 0;
        }
        break;
    case 1:
        o->visible = o->timer % 2;
        if (++o->timer >= 90) {
            o->state++;
            o->visible = 1;
            obj_set_mode_owner(o, 0, 2);
        }
        break;
    }
}

void stage_type02_mode_03(GameObject *o)
{
    if (game_should_end_effects()) {
        o->visible = 0;
        return;
    }
    switch (o->state) {
    case 0:
        stage_type02_respawn_init(o);
        break;
    case 1:
        stage_type02_respawn_wait(o);
        break;
    }
}

void stage_type02_start_thrown(GameObject *o)
{
    Fighter *pl = (Fighter *)o->owner;

    o->slot = 2;
    o->state++;
    o->timer = 0;
    o->pos = pl->pos;
    o->pos.y += 200.0f;
    o->vel.x = -(math_cos_angle16(-pl->rot.y + 0x14000) * 5.0f);
    o->vel.y = 10.0f;
    o->vel.z = -(math_sin_angle16(-pl->rot.y + 0x14000) * 5.0f);
    o->acc.x = -o->vel.x / 180.0f;
    o->acc.y = -2.0f;
    o->acc.z = -o->vel.z / 180.0f;
    o->attach_mtx = 0;
}

void stage_type02_dropped_fly(GameObject *o)
{
    if (++o->timer >= 120) {
        obj_set_mode_owner(o, 3, 2);
        return;
    }
    math_vec3_accumulate(&o->pos, &o->vel);
    math_vec3_accumulate(&o->vel, &o->acc);
    o->rot.x += 182;
    o->rot.y += 364;
    o->rot.z += 546;
}

void stage_type02_mode_04_dropped(GameObject *o)
{
    switch (o->state) {
    case 0:
        stage_type02_start_thrown(o);
        break;
    case 1:
        stage_type02_dropped_fly(o);
        break;
    }
}

void stage_type02_update(GameObject *o)
{
    switch (o->mode) {
    case 0:
        stage_type02_mode_00_free(o);
        break;
    case 1:
        stage_type02_mode_01_shake(o);
        break;
    case 2:
        stage_type02_mode_02_break(o);
        break;
    case 3:
        stage_type02_mode_03(o);
        break;
    case 5:
        stage_type02_mode_05_held(o);
        break;
    case 18:
        stage_type02_mode_18_held(o);
        break;
    case 4:
        stage_type02_mode_04_dropped(o);
        break;
    }
}
