/* @unit 0c0ad15c-0c0ae09e @fill 00 -extra=a=400 -macsave=1 */

#include "game/globals.h"

typedef struct {
    char p0[4];
    signed char f4, f5;
    char p6[2];
    signed char f8;
} Cfg;

typedef struct {
    signed char f0, f1, f2, f3, f4, f5, f6, f7, f8, f9;
} ProjDef;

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

typedef struct {
    char p0[0x580];
    char f580;
    char p581[3520 - 0x581];
} PlPart;

typedef struct Pl {
    char p0[3];
    signed char id;
    signed char chara;
    char p5[0x1C - 5];
    struct Pl *opponent;
    Vec3 pos;
    Rot3 rot;
    char p38[0x300 - 0x38];
    PlPart part[2];
    char p1e80[0x71A4 - 0x300 - 2 * 3520];
    char f71a4;
    char f71a5;
    char p71a6[0x71CC - 0x71A6];
    GameObject *item;
    char p71d0[0x71F1 - 0x71D0];
    signed char form;
    char p71f2[0x7236 - 0x71F2];
    signed char holding;
    char p7237[0x7298 - 0x7237];
    float reach;
} Pl;

typedef struct {
    char m[24];
} Shape;

extern ProjDef g_proj_def_tbl[];

extern float hit_get_body_top_or_bottom(Fighter *, int);
extern void fx_spawn_periodic_trail(Vec3 *pos, Vec3 *vel, int t, int id);
extern void hit_build_part_shape(Fighter *, void *);
extern int hit_dispatch_shape_pair(char, char, void *, void *);
extern void snd_play_side_se(int id, int n);
extern void obj_set_mode_owner(GameObject *o, int mode, int id);
extern void math_vec3_accumulate(Vec3 *a, Vec3 *b);
extern void obj_set_record(GameObject *o, int no);
extern void math_calc_velocity_to_point(Vec3 *vel, float speed, Vec3 *from, Vec3 *to, int angle);
extern Fighter *pl_find_opponent_in_hit_list(Fighter *);
extern int obj_find_contact_player(GameObject *o);
extern char obj_is_touching_kind2(GameObject *o);
extern void fx_spawn_stage_model_fade(GameObject *o, int arg);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern char hit_probe_object_vs_slots(GameObject *o);
extern char hit_probe_step_max(GameObject *o, float *step, float max);
extern char pl_get_hit_count_of_opponent(void *);
extern void stage_obj_load_layout_pos(GameObject *o);
extern void stage_obj_on_break(GameObject *o);
extern int game_should_end_effects(void);
extern int math_rand_next(void);

void obj_update_distance_cull(GameObject *o)
{
    View *w = (View *)(&((Cam *)g_cam_records)[0].view);
    Vec3 *eye = &w->eye;
    float dx, dz, d;

    dx = eye->x - o->pos.x;
    dz = eye->z - o->pos.z;
    d = _builtin_sqrtf(dx * dx + dz * dz);
    if (d < 200.0f) {
        o->visible = 0;
        return;
    }
    d -= 200.0f;
    if (d < 300.0f) {
        o->flags |= 0x400;
        o->alpha = d / 300.0f;
    } else {
        o->flags &= 0xFBFF;
    }
    o->visible = 1;
}

void stage_type01_spawn_ground_fx(GameObject *o)
{
    Vec3 p;

    p = o->pos;
    p.y = hit_get_body_top_or_bottom((Fighter *)o, 1);
    fx_spawn_periodic_trail(&p, &o->vel, o->timer, o->slot);
    o->timer++;
}

void stage_type01_free_init(GameObject *o)
{
    o->slot = 2;
    o->state++;
    o->rot.x = 0;
    o->rot.z = 0;
    o->vel = g_vec3_zero_339f90;
    o->acc = g_vec3_gravity_339fa8;
    o->attach_mtx = 0;
    o->special_flag = 0;
    o->hit_a = ((Cfg *)o->rec)->f4;
    o->hit_b = ((Cfg *)o->rec)->f5;
    o->hit_on[0] = 0;
    o->hit_on[1] = 0;
    o->hit_on[2] = 0;
}

char stage_type01_is_on_volume(GameObject *o)
{
    Shape s;
    Shape *q = &s;
    int i;
    char r;

    hit_build_part_shape((Fighter *)o, q);
    for (i = 0; i < o->nwalls; i++) {
        r = hit_dispatch_shape_pair(1, o->wall_shape[i], q, o->wall_vol[i]);
        if (r == 2)
            return 1;
    }
    return 0;
}

void stage_type01_free_fall(GameObject *o)
{
    if (o->ground_contact > 0.0f) {
        if (((Cfg *)o->rec)->f8 == 1) {
            if (stage_type01_is_on_volume(o))
                o->special_flag = ((Cfg *)o->rec)->f8;
        }
        o->vel.y = 0.0f;
    }
    if (o->special_flag == 0) {
        math_vec3_accumulate(&o->pos, &o->vel);
        math_vec3_accumulate(&o->vel, &o->acc);
    }
}

void stage_type01_mode_00_free(GameObject *o)
{
    switch (o->state) {
    case 0:
        stage_type01_free_init(o);
        break;
    case 1:
        stage_type01_free_fall(o);
        break;
    }
}

void stage_type01_calc_throw_vec(GameObject *o)
{
    Pl *pl = (Pl *)o->owner;
    Vec3 *v;

    v = &k_stage_type01_throw_vecs[g_proj_def_tbl[o->rec_index].f8];
    o->pos.x = v->x * pl->reach;
    o->pos.y = v->y * pl->reach;
    o->pos.z = v->z * pl->reach;
    o->rot = k_stage_type01_calc_throw_vec_rot[g_proj_def_tbl[o->rec_index].f8];
}

void stage_type01_held_init(GameObject *o)
{
    Pl *pl = (Pl *)o->owner;

    o->state++;
    o->slot = pl->id;
    o->hit_on[0] = 1;
    o->hit_on[1] = 1;
    o->hit_on[2] = 1;
    stage_type01_calc_throw_vec(o);
    o->attach_mtx = (void *)(&pl->part[pl->form].f580);
    o->visible = 1;
    o->flags &= 0xFBFF;
    snd_play_side_se(o->slot, 14);
}

void stage_type01_held_noop(GameObject *o)
{
}

void stage_type01_mode_05_held(GameObject *o)
{
    Pl *pl = (Pl *)o->owner;

    if (!pl->holding) {
        obj_set_mode_owner(o, 4, o->slot);
        return;
    }
    switch (o->state) {
    case 0:
        stage_type01_held_init(o);
        break;
    case 1:
        stage_type01_held_noop(o);
        break;
    }
    pl->item = o;
}

void stage_type01_init_thrown_from_owner(GameObject *o)
{
    Pl *owner = (Pl *)o->owner;
    ProjDef *def;

    o->state++;
    o->slot = owner->id;
    o->attach_mtx = 0;
    def = &g_proj_def_tbl[o->rec_index];
    o->hit_a = def->f1;
    o->hit_b = def->f2;
    obj_set_record(o, def->f0);
    o->hit_on[0] = 0;
    o->hit_on[1] = 0;
    o->hit_on[2] = 0;
    o->pos = owner->pos;
    o->pos.x += math_cos_angle16(0x14000 - owner->rot.y) * owner->reach * 50.0f;
    o->pos.z += math_sin_angle16(0x14000 - owner->rot.y) * owner->reach * 50.0f;
    if (o->mode == 8 || o->mode == 9) {
        o->pos.y += owner->reach * 80.0f;
    } else {
        o->pos.y += owner->reach * 120.0f;
    }
    o->rot = owner->rot;
    o->acc = g_vec3_zero_339f90;
    if (def->f7) {
        math_calc_velocity_to_point(&o->vel, g_proj_char_offset_tbl[owner->chara][1], &owner->pos,
                     &owner->opponent->pos, owner->rot.y);
        return;
    } else {
        math_calc_velocity_to_point(&o->vel, g_proj_char_offset_tbl[owner->chara][0], &owner->pos,
                     &owner->opponent->pos, owner->rot.y);
    }
}

void stage_type01_thrown_flight(GameObject *o)
{
    Pl *hit;

    if (o->hit_count) {
        if (*((unsigned char *)o->attack_rec) == 10) {
            hit = (Pl *)pl_find_opponent_in_hit_list((Fighter *)o);
            if (hit != 0) {
                if ((hit->f71a4 << 8) + (unsigned char)hit->f71a5 == 0x2ae) {
                    obj_set_mode_owner(o, 3, o->slot);
                    return;
                }
            }
        }
        obj_set_mode_owner(o, 2, o->slot);
        return;
    }
    if (o->nwalls) {
        obj_set_mode_owner(o, 2, o->slot);
    }
    if (o->ncontacts && !obj_find_contact_player(o) && !obj_is_touching_kind2(o)) {
        obj_set_mode_owner(o, 2, o->slot);
        return;
    }
    o->rot.z += 1820;
    if (++o->timer % 2) {
        fx_spawn_stage_model_fade(o, o->part[0]->model);
    }
    math_vec3_accumulate(&o->pos, &o->vel);
    math_vec3_accumulate(&o->vel, &o->acc);
}

void stage_type01_thrown_dispatch(GameObject *o)
{
    switch (o->state) {
    case 0:
        stage_type01_init_thrown_from_owner(o);
        break;
    case 1:
        stage_type01_thrown_flight(o);
        break;
    }
}

void stage_type01_mode_06_thrown(GameObject *o)
{
    stage_type01_thrown_dispatch(o);
}

void stage_type01_mode_07_thrown(GameObject *o)
{
    stage_type01_thrown_dispatch(o);
}

void stage_type01_thrown_dispatch_b(GameObject *o)
{
    stage_type01_thrown_dispatch(o);
}

void stage_type01_mode_08_thrown(GameObject *o)
{
    stage_type01_thrown_dispatch_b(o);
}

void stage_type01_mode_09_thrown(GameObject *o)
{
    stage_type01_thrown_dispatch_b(o);
}

char stage_type01_check_blocked(GameObject *o)
{
    float step;

    if (hit_probe_object_vs_slots(o)) {
        if (++o->count_a < 10) {
            if (hit_probe_step_max(o, &step, 60.0f) == 2) {
                o->pos.y += step;
                return 0;
            }
        }
        if (o->count_b) {
            obj_set_mode_owner(o, 2, o->slot);
            return 1;
        } else {
            o->count_b = 1;
        }
    } else {
        o->count_b = 0;
    }
    return 0;
}

void stage_type01_init_move_vector(GameObject *o)
{
    ProjDef *def;
    float speed;

    o->state++;
    o->slot = o->owner->slot;
    o->timer = 0;
    o->count_a = 0;
    o->count_b = 0;
    o->special_flag = 0;
    def = &g_proj_def_tbl[o->rec_index];
    o->hit_a = def->f4;
    o->hit_b = def->f5;
    obj_set_record(o, def->f3);
    o->hit_on[0] = 0;
    o->hit_on[1] = 0;
    o->hit_on[2] = 0;
    if (def->f7) {
        speed = g_proj_char_offset_tbl[o->owner->kind][5];
    } else {
        speed = g_proj_char_offset_tbl[o->owner->kind][4];
    }
    o->vel.x = math_cos_angle16(0x14000 - o->owner->rot.y) * speed;
    o->vel.y = 0.0f;
    o->vel.z = math_sin_angle16(0x14000 - o->owner->rot.y) * speed;
    o->acc = g_vec3_gravity_339fa8;
    stage_type01_spawn_ground_fx(o);
}

void stage_type01_mode_12_move(GameObject *o)
{
    if (o->hit_count && pl_get_hit_count_of_opponent(o)) {
        obj_set_mode_owner(o, 2, o->slot);
        return;
    }
    if (!stage_type01_check_blocked(o)) {
        if (o->ground_contact > 0.0f) {
            o->vel.y = 0.0f;
            stage_type01_spawn_ground_fx(o);
        }
        math_vec3_accumulate(&o->pos, &o->vel);
        math_vec3_accumulate(&o->vel, &o->acc);
    }
}

void stage_type01_mode_12(GameObject *o)
{
    switch (o->state) {
    case 0:
        stage_type01_init_move_vector(o);
        break;
    case 1:
        stage_type01_mode_12_move(o);
        break;
    }
}

void stage_type01_init_kind_row(GameObject *o)
{
    ProjDef *def;
    float speed;

    o->state++;
    o->slot = o->owner->slot;
    o->timer = 0;
    o->count_a = 0;
    o->count_b = 0;
    o->special_flag = 0;
    def = &g_proj_def_tbl[o->rec_index];
    o->hit_a = def->f4;
    o->hit_b = def->f5;
    obj_set_record(o, def->f3);
    o->hit_on[0] = 0;
    o->hit_on[1] = 0;
    o->hit_on[2] = 0;
    o->rot = o->owner->rot;
    if (def->f7) {
        speed = g_proj_char_offset_tbl[o->owner->kind][3];
    } else {
        speed = g_proj_char_offset_tbl[o->owner->kind][2];
    }
    o->vel.x = math_cos_angle16(0x14000 - o->rot.y) * speed;
    o->vel.y = 0.0f;
    o->vel.z = math_sin_angle16(0x14000 - o->rot.y) * speed;
    o->acc = g_vec3_gravity_339fa8;
    stage_type01_spawn_ground_fx(o);
}

void stage_type01_mode_10_move(GameObject *o)
{
    if (o->hit_count && pl_get_hit_count_of_opponent(o)) {
        obj_set_mode_owner(o, 2, o->slot);
        return;
    }
    if (!stage_type01_check_blocked(o)) {
        if (o->ground_contact > 0.0f) {
            o->vel.y = 0.0f;
            stage_type01_spawn_ground_fx(o);
        }
        math_vec3_accumulate(&o->pos, &o->vel);
        math_vec3_accumulate(&o->vel, &o->acc);
    }
}

void stage_type01_mode_10(GameObject *o)
{
    switch (o->state) {
    case 0:
        stage_type01_init_kind_row(o);
        break;
    case 1:
        stage_type01_mode_10_move(o);
        break;
    }
}

void stage_type01_reset_anim_from_kind(GameObject *o)
{
    ProjDef *def;
    float speed;

    o->state++;
    o->slot = o->owner->slot;
    o->timer = 0;
    o->count_a = 0;
    o->count_b = 0;
    o->special_flag = 0;
    def = &g_proj_def_tbl[o->rec_index];
    o->hit_a = def->f4;
    o->hit_b = def->f5;
    obj_set_record(o, def->f3);
    o->rot = o->owner->rot;
    if (def->f7) {
        speed = g_proj_char_offset_tbl[o->owner->kind][3];
    } else {
        speed = g_proj_char_offset_tbl[o->owner->kind][2];
    }
    o->vel.x = -(math_cos_angle16(0x14000 - o->rot.y) * speed);
    o->vel.y = 0.0f;
    o->vel.z = -(math_sin_angle16(0x14000 - o->rot.y) * speed);
    o->acc = g_vec3_gravity_339fa8;
    stage_type01_spawn_ground_fx(o);
}

void stage_type01_mode_11_move(GameObject *o)
{
    if (o->hit_count && pl_get_hit_count_of_opponent(o)) {
        obj_set_mode_owner(o, 2, o->slot);
        return;
    }
    if (!stage_type01_check_blocked(o)) {
        if (o->ground_contact > 0.0f) {
            o->vel.y = 0.0f;
            stage_type01_spawn_ground_fx(o);
        }
        math_vec3_accumulate(&o->pos, &o->vel);
        math_vec3_accumulate(&o->vel, &o->acc);
    }
}

void stage_type01_mode_11(GameObject *o)
{
    switch (o->state) {
    case 0:
        stage_type01_reset_anim_from_kind(o);
        break;
    case 1:
        stage_type01_mode_11_move(o);
        break;
    }
}

void stage_type01_shake_init(GameObject *o)
{
    o->slot = 2;
    o->timer = 0;
    o->state++;
}

void stage_type01_shake_step(GameObject *o)
{
    if ((o->timer / 2) % 2) {
        o->rot.x = 910;
    } else {
        o->rot.x = 0xfc73;
    }
    o->rot.y += 364;
    if (++o->timer == 15) {
        o->state++;
    }
}

void stage_type01_shake_end(GameObject *o)
{
    obj_set_mode_owner(o, 0, 2);
}

void stage_type01_mode_01_shake(GameObject *o)
{
    switch (o->state) {
    case 0:
        stage_type01_shake_init(o);
        break;
    case 1:
        stage_type01_shake_step(o);
        break;
    case 2:
        stage_type01_shake_end(o);
        break;
    }
}

void stage_type01_mode_02(GameObject *o)
{
    o->visible = 0;
    o->slot = 2;
    stage_obj_on_break(o);
    o->hit_on[0] = 1;
    o->hit_on[1] = 1;
    o->hit_on[2] = 1;
    obj_set_mode_owner(o, 3, 2);
}

void stage_type01_respawn_init(GameObject *o)
{
    o->state++;
    o->visible = 0;
    o->slot = 2;
    stage_obj_load_layout_pos(o);
    o->hit_on[0] = 1;
    o->hit_on[1] = 1;
    o->hit_on[2] = 1;
}

void stage_type01_respawn_wait(GameObject *o)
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

void stage_type01_mode_03(GameObject *o)
{
    if (game_should_end_effects()) {
        o->visible = 0;
        return;
    }
    switch (o->state) {
    case 0:
        stage_type01_respawn_init(o);
        break;
    case 1:
        stage_type01_respawn_wait(o);
        break;
    }
}

void stage_type01_start_thrown_item(GameObject *o)
{
    GameObject *owner;

    o->slot = 2;
    o->state++;
    o->visible = 1;
    owner = o->owner;
    o->pos = owner->pos;
    o->pos.y += 180.0f;
    math_rand_next();
    o->vel.x = -(math_cos_angle16(-owner->rot.y + 0x14000) * 5.0f);
    o->vel.y = 10.0f;
    o->vel.z = -(math_sin_angle16(-owner->rot.y + 0x14000) * 5.0f);
    o->acc.x = -o->vel.x / 180.0f;
    o->acc.y = -2.0f;
    o->acc.z = -o->vel.z / 180.0f;
    o->attach_mtx = 0;
    o->special_flag = 0;
    o->hit_a = ((Cfg *)o->rec)->f4;
    o->hit_b = ((Cfg *)o->rec)->f5;
    o->hit_on[0] = 0;
    o->hit_on[1] = 0;
    o->hit_on[2] = 0;
}

void stage_type01_dropped_fall(GameObject *o)
{
    if (o->ground_contact > 0.0f) {
        if (++o->timer == 2) {
            obj_set_mode_owner(o, 0, o->slot);
            return;
        }
        o->vel.y *= -0.5f;
    }
    math_vec3_accumulate(&o->pos, &o->vel);
    math_vec3_accumulate(&o->vel, &o->acc);
    o->rot.x += 0xB6;
    o->rot.y += 0x16C;
    o->rot.z += 0x222;
}

void stage_type01_mode_04_dropped(GameObject *o)
{
    switch (o->state) {
    case 0:
        stage_type01_start_thrown_item(o);
        break;
    case 1:
        stage_type01_dropped_fall(o);
        break;
    }
}

void stage_type01_update(GameObject *o)
{
    switch (o->mode) {
    case 0:
        stage_type01_mode_00_free(o);
        break;
    case 1:
        stage_type01_mode_01_shake(o);
        break;
    case 2:
        stage_type01_mode_02(o);
        break;
    case 3:
        stage_type01_mode_03(o);
        break;
    case 4:
        stage_type01_mode_04_dropped(o);
        break;
    case 5:
        stage_type01_mode_05_held(o);
        break;
    case 6:
        stage_type01_mode_06_thrown(o);
        break;
    case 7:
        stage_type01_mode_07_thrown(o);
        break;
    case 8:
        stage_type01_mode_08_thrown(o);
        break;
    case 9:
        stage_type01_mode_09_thrown(o);
        break;
    case 10:
        stage_type01_mode_10(o);
        break;
    case 11:
        stage_type01_mode_11(o);
        break;
    case 12:
        stage_type01_mode_12(o);
        break;
    }
}
