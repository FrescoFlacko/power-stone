/* @unit 0c0ad15c-0c0ae09e @fill 00 -extra=a=400 -macsave=1 */
/* Stage objects of type 1: things to pick up, throw, kick or push, such as boxes and barrels. The mode tells what
   happens to one: 0 lies there, 1 shakes from a hit, 2 breaks, 3 is gone until it comes back, 4 was dropped, 5 is
   carried, 6 to 9 fly after a throw, 10 to 12 were set moving by an attack. */

#include "game/globals.h"
#include "../include/ps1_constants.h"

typedef struct {
    char p0[4];
    signed char f4, f5;
    char p6[2];
    signed char f8;
} Cfg;

typedef struct {
    signed char type, f1, model, f3, hit_a, hit_b, rec_index, gimmick, f8, f9;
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
    signed char slot;
    signed char chara;
    char p5[0x1C - 5];
    struct Pl *opponent;
    Vec3 pos;
    Rot3 rot;
    char p38[0x300 - 0x38];
    PlPart part[2];
    char p1e80[0x71A4 - 0x300 - 2 * 3520];
    char motion_bank;
    char motion_id;
    char p71a6[0x71CC - 0x71A6];
    GameObject *held_obj;
    char p71d0[0x71F1 - 0x71D0];
    signed char power_form;
    char p71f2[0x7236 - 0x71F2];
    signed char held_kind;
    char p7237[0x7298 - 0x7237];
    float body_scale;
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

/* Hides an object that is less than 200 units from the camera and fades it up to 500. */
void obj_update_distance_cull(GameObject *obj)
{
    View *view = (View *)(&((Cam *)g_cam_records)[0].view);
    Vec3 *eye = &view->eye;
    float dx, dz, dist;

    dx = eye->x - obj->pos.x;
    dz = eye->z - obj->pos.z;
    dist = _builtin_sqrtf(dx * dx + dz * dz);
    if (dist < 200.0f) {
        obj->visible = 0;
        return;
    }
    dist -= 200.0f;
    if (dist < 300.0f) {
        obj->flags |= DRAW_ALPHA;
        obj->alpha = dist / 300.0f;
    } else {
        obj->flags &= DRAW_ALPHA_OFF;
    }
    obj->visible = 1;
}

/* Leaves a dust trail under a sliding object. */
void stage_type01_spawn_ground_fx(GameObject *obj)
{
    Vec3 pos;

    pos = obj->pos;
    pos.y = hit_get_body_top_or_bottom((Fighter *)obj, 1);
    fx_spawn_periodic_trail(&pos, &obj->vel, obj->timer, obj->slot);
    obj->timer++;
}

/* Stage object type 1: starts the free mode */
void stage_type01_free_init(GameObject *obj)
{
    obj->slot = SLOT_NONE;
    obj->state++;
    obj->rot.x = 0;
    obj->rot.z = 0;
    obj->vel = g_vec3_zero_339f90;
    obj->acc = g_vec3_gravity_339fa8;
    obj->attach_mtx = 0;
    obj->special_flag = PUSH_NORMAL;
    obj->hit_a = ((Cfg *)obj->rec)->f4;
    obj->hit_b = ((Cfg *)obj->rec)->f5;
    obj->hit_on[0] = 0;
    obj->hit_on[1] = 0;
    obj->hit_on[2] = 0;
}

/* Stage object type 1: tests if it stands on a stage volume */
char stage_type01_is_on_volume(GameObject *obj)
{
    Shape shape;
    Shape *probe = &shape;
    int i;
    char side;

    hit_build_part_shape((Fighter *)obj, probe);
    for (i = 0; i < obj->nwalls; i++) {
        side = hit_dispatch_shape_pair(1, obj->wall_shape[i], probe, obj->wall_vol[i]);
        if (side == 2)
            return 1;
    }
    return 0;
}

/* Stage object type 1: falls until it rests */
void stage_type01_free_fall(GameObject *obj)
{
    if (obj->ground_contact > 0.0f) {
        if (((Cfg *)obj->rec)->f8 == 1) {
            if (stage_type01_is_on_volume(obj))
                obj->special_flag = ((Cfg *)obj->rec)->f8;
        }
        obj->vel.y = 0.0f;
    }
    if (obj->special_flag == PUSH_NORMAL) {
        math_vec3_accumulate(&obj->pos, &obj->vel);
        math_vec3_accumulate(&obj->vel, &obj->acc);
    }
}

/* Stage object type 1: free mode dispatcher */
void stage_type01_mode_00_free(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        stage_type01_free_init(obj);
        break;
    case 1:
        stage_type01_free_fall(obj);
        break;
    }
}

/* Places the object in the hands of its owner, scaled with the body. */
void stage_type01_calc_throw_vec(GameObject *obj)
{
    Pl *fighter = (Pl *)obj->owner;
    Vec3 *vec;

    vec = &k_stage_type01_throw_vecs[g_proj_def_tbl[obj->rec_index].f8];
    obj->pos.x = vec->x * fighter->body_scale;
    obj->pos.y = vec->y * fighter->body_scale;
    obj->pos.z = vec->z * fighter->body_scale;
    obj->rot = k_stage_type01_calc_throw_vec_rot[g_proj_def_tbl[obj->rec_index].f8];
}

/* Stage object type 1: is lifted by a fighter */
void stage_type01_held_init(GameObject *obj)
{
    Pl *fighter = (Pl *)obj->owner;

    obj->state++;
    obj->slot = fighter->slot;
    obj->hit_on[0] = 1;
    obj->hit_on[1] = 1;
    obj->hit_on[2] = 1;
    stage_type01_calc_throw_vec(obj);
    obj->attach_mtx = (void *)(&fighter->part[fighter->power_form].f580);
    obj->visible = 1;
    obj->flags &= DRAW_ALPHA_OFF;
    snd_play_side_se(obj->slot, SE_GRAB);
}

/* Stage object type 1: empty held step */
void stage_type01_held_noop(GameObject *obj)
{
}

/* Stage object type 1: carried. When the owner lets go it is dropped. */
void stage_type01_mode_05_held(GameObject *obj)
{
    Pl *fighter = (Pl *)obj->owner;

    if (!fighter->held_kind) {
        obj_set_mode_owner(obj, OBJ_MODE_DROPPED, obj->slot);
        return;
    }
    switch (obj->state) {
    case 0:
        stage_type01_held_init(obj);
        break;
    case 1:
        stage_type01_held_noop(obj);
        break;
    }
    fighter->held_obj = obj;
}

/* Stage object type 1: leaves the hands 50 units in front of the owner; its hit gets the thrower's side. */
void stage_type01_init_thrown_from_owner(GameObject *obj)
{
    Pl *owner = (Pl *)obj->owner;
    ProjDef *def;

    obj->state++;
    obj->slot = owner->slot;
    obj->attach_mtx = 0;
    def = &g_proj_def_tbl[obj->rec_index];
    obj->hit_a = def->f1;
    obj->hit_b = def->model;
    obj_set_record(obj, def->type);
    obj->hit_on[0] = 0;
    obj->hit_on[1] = 0;
    obj->hit_on[2] = 0;
    obj->pos = owner->pos;
    obj->pos.x += math_cos_angle16(HEADING_BASE - owner->rot.y) * owner->body_scale * 50.0f;
    obj->pos.z += math_sin_angle16(HEADING_BASE - owner->rot.y) * owner->body_scale * 50.0f;
    if (obj->mode == OBJ_MODE_THROWN_AIR_X || obj->mode == OBJ_MODE_THROWN_AIR_Y) {
        obj->pos.y += owner->body_scale * 80.0f;
    } else {
        obj->pos.y += owner->body_scale * 120.0f;
    }
    obj->rot = owner->rot;
    obj->acc = g_vec3_zero_339f90;
    if (def->gimmick) {
        math_calc_velocity_to_point(&obj->vel, g_proj_char_offset_tbl[owner->chara][1], &owner->pos,
                                    &owner->opponent->pos, owner->rot.y);
        return;
    } else {
        math_calc_velocity_to_point(&obj->vel, g_proj_char_offset_tbl[owner->chara][0], &owner->pos,
                                    &owner->opponent->pos, owner->rot.y);
    }
}

/* Stage object type 1: thrown flight and breaking */
void stage_type01_thrown_flight(GameObject *obj)
{
    Pl *hit;

    if (obj->hit_count) {
        if (*((unsigned char *)obj->attack_rec) == 10) {
            hit = (Pl *)pl_find_opponent_in_hit_list((Fighter *)obj);
            if (hit != 0) {
                if ((hit->motion_bank << 8) + (unsigned char)hit->motion_id ==
                    MOTION(MOT_BANK_COMMON, MOT_MASH_HOLD)) {
                    obj_set_mode_owner(obj, OBJ_MODE_GONE, obj->slot);
                    return;
                }
            }
        }
        obj_set_mode_owner(obj, OBJ_MODE_BREAK, obj->slot);
        return;
    }
    if (obj->nwalls) {
        obj_set_mode_owner(obj, OBJ_MODE_BREAK, obj->slot);
    }
    if (obj->ncontacts && !obj_find_contact_player(obj) && !obj_is_touching_kind2(obj)) {
        obj_set_mode_owner(obj, OBJ_MODE_BREAK, obj->slot);
        return;
    }
    obj->rot.z += ANGLE_10;
    if (++obj->timer % 2) {
        fx_spawn_stage_model_fade(obj, obj->part[0]->model);
    }
    math_vec3_accumulate(&obj->pos, &obj->vel);
    math_vec3_accumulate(&obj->vel, &obj->acc);
}

/* Stage object type 1: thrown mode dispatcher */
void stage_type01_thrown_dispatch(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        stage_type01_init_thrown_from_owner(obj);
        break;
    case 1:
        stage_type01_thrown_flight(obj);
        break;
    }
}

/* Stage object type 1: mode 6, thrown */
void stage_type01_mode_06_thrown(GameObject *obj)
{
    stage_type01_thrown_dispatch(obj);
}

/* Stage object type 1: mode 7, thrown */
void stage_type01_mode_07_thrown(GameObject *obj)
{
    stage_type01_thrown_dispatch(obj);
}

/* Stage object type 1: thrown mode dispatcher used by modes 8 and 9 */
void stage_type01_thrown_dispatch_b(GameObject *obj)
{
    stage_type01_thrown_dispatch(obj);
}

/* Stage object type 1: mode 8, thrown */
void stage_type01_mode_08_thrown(GameObject *obj)
{
    stage_type01_thrown_dispatch_b(obj);
}

/* Stage object type 1: mode 9, thrown */
void stage_type01_mode_09_thrown(GameObject *obj)
{
    stage_type01_thrown_dispatch_b(obj);
}

/* Stage object type 1: climbs steps or breaks when blocked */
char stage_type01_check_blocked(GameObject *obj)
{
    float step;

    if (hit_probe_object_vs_slots(obj)) {
        if (++obj->count_a < 10) {
            if (hit_probe_step_max(obj, &step, 60.0f) == 2) {
                obj->pos.y += step;
                return 0;
            }
        }
        if (obj->count_b) {
            obj_set_mode_owner(obj, OBJ_MODE_BREAK, obj->slot);
            return 1;
        } else {
            obj->count_b = 1;
        }
    } else {
        obj->count_b = 0;
    }
    return 0;
}

/* Stage object type 1, mode 12: starts to slide along the heading of the owner. */
void stage_type01_init_move_vector(GameObject *obj)
{
    ProjDef *def;
    float speed;

    obj->state++;
    obj->slot = obj->owner->slot;
    obj->timer = 0;
    obj->count_a = 0;
    obj->count_b = 0;
    obj->special_flag = PUSH_NORMAL;
    def = &g_proj_def_tbl[obj->rec_index];
    obj->hit_a = def->hit_a;
    obj->hit_b = def->hit_b;
    obj_set_record(obj, def->f3);
    obj->hit_on[0] = 0;
    obj->hit_on[1] = 0;
    obj->hit_on[2] = 0;
    if (def->gimmick) {
        speed = g_proj_char_offset_tbl[obj->owner->kind][5];
    } else {
        speed = g_proj_char_offset_tbl[obj->owner->kind][4];
    }
    obj->vel.x = math_cos_angle16(HEADING_BASE - obj->owner->rot.y) * speed;
    obj->vel.y = 0.0f;
    obj->vel.z = math_sin_angle16(HEADING_BASE - obj->owner->rot.y) * speed;
    obj->acc = g_vec3_gravity_339fa8;
    stage_type01_spawn_ground_fx(obj);
}

/* Stage object type 1: moves in mode 12 */
void stage_type01_mode_12_move(GameObject *obj)
{
    if (obj->hit_count && pl_get_hit_count_of_opponent(obj)) {
        obj_set_mode_owner(obj, OBJ_MODE_BREAK, obj->slot);
        return;
    }
    if (!stage_type01_check_blocked(obj)) {
        if (obj->ground_contact > 0.0f) {
            obj->vel.y = 0.0f;
            stage_type01_spawn_ground_fx(obj);
        }
        math_vec3_accumulate(&obj->pos, &obj->vel);
        math_vec3_accumulate(&obj->vel, &obj->acc);
    }
}

/* Stage object type 1: mode 12 dispatcher */
void stage_type01_mode_12(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        stage_type01_init_move_vector(obj);
        break;
    case 1:
        stage_type01_mode_12_move(obj);
        break;
    }
}

/* Stage object type 1, mode 10: the same with the other speed column, and it turns with the owner. */
void stage_type01_init_kind_row(GameObject *obj)
{
    ProjDef *def;
    float speed;

    obj->state++;
    obj->slot = obj->owner->slot;
    obj->timer = 0;
    obj->count_a = 0;
    obj->count_b = 0;
    obj->special_flag = PUSH_NORMAL;
    def = &g_proj_def_tbl[obj->rec_index];
    obj->hit_a = def->hit_a;
    obj->hit_b = def->hit_b;
    obj_set_record(obj, def->f3);
    obj->hit_on[0] = 0;
    obj->hit_on[1] = 0;
    obj->hit_on[2] = 0;
    obj->rot = obj->owner->rot;
    if (def->gimmick) {
        speed = g_proj_char_offset_tbl[obj->owner->kind][3];
    } else {
        speed = g_proj_char_offset_tbl[obj->owner->kind][2];
    }
    obj->vel.x = math_cos_angle16(HEADING_BASE - obj->rot.y) * speed;
    obj->vel.y = 0.0f;
    obj->vel.z = math_sin_angle16(HEADING_BASE - obj->rot.y) * speed;
    obj->acc = g_vec3_gravity_339fa8;
    stage_type01_spawn_ground_fx(obj);
}

/* Stage object type 1: moves in mode 10 */
void stage_type01_mode_10_move(GameObject *obj)
{
    if (obj->hit_count && pl_get_hit_count_of_opponent(obj)) {
        obj_set_mode_owner(obj, OBJ_MODE_BREAK, obj->slot);
        return;
    }
    if (!stage_type01_check_blocked(obj)) {
        if (obj->ground_contact > 0.0f) {
            obj->vel.y = 0.0f;
            stage_type01_spawn_ground_fx(obj);
        }
        math_vec3_accumulate(&obj->pos, &obj->vel);
        math_vec3_accumulate(&obj->vel, &obj->acc);
    }
}

/* Stage object type 1: mode 10 dispatcher */
void stage_type01_mode_10(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        stage_type01_init_kind_row(obj);
        break;
    case 1:
        stage_type01_mode_10_move(obj);
        break;
    }
}

/* Stage object type 1, mode 11: like mode 10, but backwards. */
void stage_type01_reset_anim_from_kind(GameObject *obj)
{
    ProjDef *def;
    float speed;

    obj->state++;
    obj->slot = obj->owner->slot;
    obj->timer = 0;
    obj->count_a = 0;
    obj->count_b = 0;
    obj->special_flag = PUSH_NORMAL;
    def = &g_proj_def_tbl[obj->rec_index];
    obj->hit_a = def->hit_a;
    obj->hit_b = def->hit_b;
    obj_set_record(obj, def->f3);
    obj->rot = obj->owner->rot;
    if (def->gimmick) {
        speed = g_proj_char_offset_tbl[obj->owner->kind][3];
    } else {
        speed = g_proj_char_offset_tbl[obj->owner->kind][2];
    }
    obj->vel.x = -(math_cos_angle16(HEADING_BASE - obj->rot.y) * speed);
    obj->vel.y = 0.0f;
    obj->vel.z = -(math_sin_angle16(HEADING_BASE - obj->rot.y) * speed);
    obj->acc = g_vec3_gravity_339fa8;
    stage_type01_spawn_ground_fx(obj);
}

/* Stage object type 1: moves in mode 11 */
void stage_type01_mode_11_move(GameObject *obj)
{
    if (obj->hit_count && pl_get_hit_count_of_opponent(obj)) {
        obj_set_mode_owner(obj, OBJ_MODE_BREAK, obj->slot);
        return;
    }
    if (!stage_type01_check_blocked(obj)) {
        if (obj->ground_contact > 0.0f) {
            obj->vel.y = 0.0f;
            stage_type01_spawn_ground_fx(obj);
        }
        math_vec3_accumulate(&obj->pos, &obj->vel);
        math_vec3_accumulate(&obj->vel, &obj->acc);
    }
}

/* Stage object type 1: mode 11 dispatcher */
void stage_type01_mode_11(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        stage_type01_reset_anim_from_kind(obj);
        break;
    case 1:
        stage_type01_mode_11_move(obj);
        break;
    }
}

/* Stage object type 1: starts shaking after a hit */
void stage_type01_shake_init(GameObject *obj)
{
    obj->slot = SLOT_NONE;
    obj->timer = 0;
    obj->state++;
}

/* Stage object type 1: shakes for 15 frames */
void stage_type01_shake_step(GameObject *obj)
{
    if ((obj->timer / 2) % 2) {
        obj->rot.x = ANGLE_5;
    } else {
        obj->rot.x = 0xfc73;
    }
    obj->rot.y += ANGLE_2;
    if (++obj->timer == 15) {
        obj->state++;
    }
}

/* Stage object type 1: returns to the free mode */
void stage_type01_shake_end(GameObject *obj)
{
    obj_set_mode_owner(obj, OBJ_MODE_FREE, SLOT_NONE);
}

/* Stage object type 1: shake mode dispatcher */
void stage_type01_mode_01_shake(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        stage_type01_shake_init(obj);
        break;
    case 1:
        stage_type01_shake_step(obj);
        break;
    case 2:
        stage_type01_shake_end(obj);
        break;
    }
}

/* Stage object type 1: breaks and waits for its return. */
void stage_type01_mode_02(GameObject *obj)
{
    obj->visible = 0;
    obj->slot = SLOT_NONE;
    stage_obj_on_break(obj);
    obj->hit_on[0] = 1;
    obj->hit_on[1] = 1;
    obj->hit_on[2] = 1;
    obj_set_mode_owner(obj, OBJ_MODE_GONE, SLOT_NONE);
}

/* Stage object type 1: hides at its layout position */
void stage_type01_respawn_init(GameObject *obj)
{
    obj->state++;
    obj->visible = 0;
    obj->slot = SLOT_NONE;
    stage_obj_load_layout_pos(obj);
    obj->hit_on[0] = 1;
    obj->hit_on[1] = 1;
    obj->hit_on[2] = 1;
}

/* Stage object type 1: waits, blinks and returns */
void stage_type01_respawn_wait(GameObject *obj)
{
    switch (obj->sub) {
    case 0:
        if (++obj->timer >= 900) {
            obj->sub++;
            obj->timer = 0;
        }
        break;
    case 1:
        obj->visible = obj->timer % 2;
        if (++obj->timer >= 90) {
            obj->state++;
            obj->visible = 1;
            obj_set_mode_owner(obj, OBJ_MODE_FREE, SLOT_NONE);
        }
        break;
    }
}

/* Stage object type 1: gone until it comes back; stays away when the round is over. */
void stage_type01_mode_03(GameObject *obj)
{
    if (game_should_end_effects()) {
        obj->visible = 0;
        return;
    }
    switch (obj->state) {
    case 0:
        stage_type01_respawn_init(obj);
        break;
    case 1:
        stage_type01_respawn_wait(obj);
        break;
    }
}

/* Stage object type 1: falls behind the owner who lost it. */
void stage_type01_start_thrown_item(GameObject *obj)
{
    GameObject *owner;

    obj->slot = SLOT_NONE;
    obj->state++;
    obj->visible = 1;
    owner = obj->owner;
    obj->pos = owner->pos;
    obj->pos.y += 180.0f;
    math_rand_next();
    obj->vel.x = -(math_cos_angle16(-owner->rot.y + HEADING_BASE) * 5.0f);
    obj->vel.y = 10.0f;
    obj->vel.z = -(math_sin_angle16(-owner->rot.y + HEADING_BASE) * 5.0f);
    obj->acc.x = -obj->vel.x / 180.0f;
    obj->acc.y = -2.0f;
    obj->acc.z = -obj->vel.z / 180.0f;
    obj->attach_mtx = 0;
    obj->special_flag = PUSH_NORMAL;
    obj->hit_a = ((Cfg *)obj->rec)->f4;
    obj->hit_b = ((Cfg *)obj->rec)->f5;
    obj->hit_on[0] = 0;
    obj->hit_on[1] = 0;
    obj->hit_on[2] = 0;
}

/* Stage object type 1: dropped, bounces and rests */
void stage_type01_dropped_fall(GameObject *obj)
{
    if (obj->ground_contact > 0.0f) {
        if (++obj->timer == 2) {
            obj_set_mode_owner(obj, OBJ_MODE_FREE, obj->slot);
            return;
        }
        obj->vel.y *= -0.5f;
    }
    math_vec3_accumulate(&obj->pos, &obj->vel);
    math_vec3_accumulate(&obj->vel, &obj->acc);
    obj->rot.x += 0xB6;
    obj->rot.y += 0x16C;
    obj->rot.z += 0x222;
}

/* Stage object type 1: dropped mode dispatcher */
void stage_type01_mode_04_dropped(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        stage_type01_start_thrown_item(obj);
        break;
    case 1:
        stage_type01_dropped_fall(obj);
        break;
    }
}

/* Stage object type 1: mode dispatcher. */
void stage_type01_update(GameObject *obj)
{
    switch (obj->mode) {
    case OBJ_MODE_FREE:
        stage_type01_mode_00_free(obj);
        break;
    case OBJ_MODE_SHAKE:
        stage_type01_mode_01_shake(obj);
        break;
    case OBJ_MODE_BREAK:
        stage_type01_mode_02(obj);
        break;
    case OBJ_MODE_GONE:
        stage_type01_mode_03(obj);
        break;
    case OBJ_MODE_DROPPED:
        stage_type01_mode_04_dropped(obj);
        break;
    case OBJ_MODE_HELD:
        stage_type01_mode_05_held(obj);
        break;
    case OBJ_MODE_THROWN_GROUND_X:
        stage_type01_mode_06_thrown(obj);
        break;
    case OBJ_MODE_THROWN_GROUND_Y:
        stage_type01_mode_07_thrown(obj);
        break;
    case OBJ_MODE_THROWN_AIR_X:
        stage_type01_mode_08_thrown(obj);
        break;
    case OBJ_MODE_THROWN_AIR_Y:
        stage_type01_mode_09_thrown(obj);
        break;
    case OBJ_MODE_KICKED:
        stage_type01_mode_10(obj);
        break;
    case OBJ_MODE_KICKED_BACK:
        stage_type01_mode_11(obj);
        break;
    case OBJ_MODE_SLIDING:
        stage_type01_mode_12(obj);
        break;
    }
}
