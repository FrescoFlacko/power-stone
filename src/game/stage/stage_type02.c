/* @unit 0c0ae1b4-0c0ae77c -macsave=1 -extra=a=400 */
/* Stage objects of type 2: poles and trees that can be climbed and, by strong characters, torn out as a weapon. */
#include "game/globals.h"
#include "../include/ps1_constants.h"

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

/* The same as obj_update_distance_cull. */
void obj_update_distance_cull_b(GameObject *obj)
{
    View *view = (View *)(&((Cam *)g_cam_records)[0].view);
    Vec3 *eye = &view->eye;
    float dx, dz, dist;

    dx = eye->x - obj->pos.x;
    dz = eye->z - obj->pos.z;
    dist = math_signed_sqrt(dx * dx + dz * dz);
    if (dist < 200.0f) {
        obj->visible = 0;
    } else {
        dist -= 200.0f;
        if (dist < 300.0f) {
            obj->flags |= DRAW_ALPHA;
            obj->alpha = dist / 300.0f;
        } else {
            obj->flags &= DRAW_ALPHA_OFF;
        }
        obj->visible = 1;
    }
}

/* Stage object type 2: starts the free mode */
void stage_type02_free_init(GameObject *obj)
{
    obj->slot = SLOT_NONE;
    obj->state++;
    obj->vel = k_stage_type02_free_vel;
    obj->acc = k_stage_type02_free_vel;
    obj->attach_mtx = 0;
    obj->hit_on[2] = 0;
}

/* Stage object type 2: empty free step */
void stage_type02_free_noop(GameObject *obj)
{
}

/* Stage object type 2: free mode dispatcher */
void stage_type02_mode_00_free(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        stage_type02_free_init(obj);
        break;
    case 1:
        stage_type02_free_noop(obj);
        break;
    }
}

/* Stage object type 2: starts the held mode */
void stage_type02_held_init(GameObject *obj)
{
    obj->state++;
    obj->hit_on[2] = 1;
}

/* Stage object type 2: empty held step */
void stage_type02_held_noop(GameObject *obj)
{
}

/* Stage object type 2: is climbed or grabbed; free again when the fighter lets go. */
void stage_type02_mode_05_held(GameObject *obj)
{
    Fighter *fighter = (Fighter *)obj->owner;

    if (!fighter->held_kind) {
        obj_set_mode_owner(obj, OBJ_MODE_FREE, SLOT_NONE);
        return;
    }
    switch (obj->state) {
    case 0:
        stage_type02_held_init(obj);
        break;
    case 1:
        stage_type02_held_noop(obj);
        break;
    }
    fighter->held_obj = obj;
}

/* Stage object type 2: breaks off and becomes a weapon in the hand of the owner. */
void stage_type02_break_step(GameObject *obj)
{
    Fighter *fighter = (Fighter *)obj->owner;
    Vec3 pos;

    obj->state++;
    stage_obj_on_break(obj);
    pos = obj->pos;
    pos.y += 50.0f;
    fx_spawn_with_params(&pos, 1.0f, 1.0f, 1.0f, 2.0f);
    obj_part_set_model(obj->part[0], g_res_stage_b, obj->rec->variant);
    obj->attach_mtx = (void *)(&fighter->body[fighter->power_form][8]);
    obj->pos = k_stage_type02_break_step_pos;
    obj->rot = k_stage_type02_break_step_rot;
}

/* Stage object type 2: empty step of mode 18 */
void stage_type02_mode_18_noop(GameObject *obj)
{
}

/* Stage object type 2: used as a weapon until it is dropped. */
void stage_type02_mode_18_held(GameObject *obj)
{
    Fighter *fighter = (Fighter *)obj->owner;

    if (!fighter->held_kind) {
        obj_set_mode_owner(obj, OBJ_MODE_DROPPED, fighter->slot);
        return;
    }
    switch (obj->state) {
    case 0:
        stage_type02_break_step(obj);
        break;
    case 1:
        stage_type02_mode_18_noop(obj);
        break;
    }
    fighter->held_obj = obj;
}

/* Stage object type 2: starts shaking after a hit */
void stage_type02_shake_init(GameObject *obj)
{
    obj->state++;
}

/* Stage object type 2: shakes for 15 frames */
void stage_type02_shake_step(GameObject *obj)
{
    if (obj->timer / 2 % 2)
        obj->part[0]->pos.x = 3.0f;
    else
        obj->part[0]->pos.x = -3.0f;
    if (obj->timer == 15) {
        obj->state++;
        obj->part[0]->pos.x = 0.0f;
    }
    obj->timer++;
}

/* Stage object type 2: returns to the free mode */
void stage_type02_shake_end(GameObject *obj)
{
    obj_set_mode_owner(obj, OBJ_MODE_FREE, SLOT_NONE);
}

/* Stage object type 2: shake mode dispatcher */
void stage_type02_mode_01_shake(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        stage_type02_shake_init(obj);
        break;
    case 1:
        stage_type02_shake_step(obj);
        break;
    case 2:
        stage_type02_shake_end(obj);
        break;
    }
}

/* Stage object type 2: starts breaking */
void stage_type02_break_init(GameObject *obj)
{
    obj->state++;
    obj->hit_on[2] = 1;
}

/* Stage object type 2: break effects, then waits for the respawn */
void stage_type02_break_finish(GameObject *obj)
{
    stage_obj_on_break(obj);
    obj_set_mode_owner(obj, OBJ_MODE_GONE, SLOT_NONE);
}

/* Stage object type 2: break mode dispatcher */
void stage_type02_mode_02_break(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        stage_type02_break_init(obj);
        break;
    case 1:
        stage_type02_break_finish(obj);
        break;
    }
}

/* Stage object type 2: hides at its layout position */
void stage_type02_respawn_init(GameObject *obj)
{
    obj->state++;
    obj->visible = 0;
    obj->slot = SLOT_NONE;
    obj_part_set_model(obj->part[0], g_res_stage_b, obj->rec->model);
    stage_obj_load_layout_pos(obj);
}

/* Stage object type 2: waits, blinks and returns */
void stage_type02_respawn_wait(GameObject *obj)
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

/* Stage object type 2: gone until it comes back; stays away when the round is over. */
void stage_type02_mode_03(GameObject *obj)
{
    if (game_should_end_effects()) {
        obj->visible = 0;
        return;
    }
    switch (obj->state) {
    case 0:
        stage_type02_respawn_init(obj);
        break;
    case 1:
        stage_type02_respawn_wait(obj);
        break;
    }
}

/* Stage object type 2: flies off behind the owner. */
void stage_type02_start_thrown(GameObject *obj)
{
    Fighter *fighter = (Fighter *)obj->owner;

    obj->slot = SLOT_NONE;
    obj->state++;
    obj->timer = 0;
    obj->pos = fighter->pos;
    obj->pos.y += 200.0f;
    obj->vel.x = -(math_cos_angle16(-fighter->rot.y + HEADING_BASE) * 5.0f);
    obj->vel.y = 10.0f;
    obj->vel.z = -(math_sin_angle16(-fighter->rot.y + HEADING_BASE) * 5.0f);
    obj->acc.x = -obj->vel.x / 180.0f;
    obj->acc.y = -2.0f;
    obj->acc.z = -obj->vel.z / 180.0f;
    obj->attach_mtx = 0;
}

/* Stage object type 2: flies away for 120 frames */
void stage_type02_dropped_fly(GameObject *obj)
{
    if (++obj->timer >= 120) {
        obj_set_mode_owner(obj, OBJ_MODE_GONE, SLOT_NONE);
        return;
    }
    math_vec3_accumulate(&obj->pos, &obj->vel);
    math_vec3_accumulate(&obj->vel, &obj->acc);
    obj->rot.x += ANGLE_1;
    obj->rot.y += ANGLE_2;
    obj->rot.z += ANGLE_3;
}

/* Stage object type 2: dropped mode dispatcher */
void stage_type02_mode_04_dropped(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        stage_type02_start_thrown(obj);
        break;
    case 1:
        stage_type02_dropped_fly(obj);
        break;
    }
}

/* Stage object type 2: mode dispatcher. */
void stage_type02_update(GameObject *obj)
{
    switch (obj->mode) {
    case OBJ_MODE_FREE:
        stage_type02_mode_00_free(obj);
        break;
    case OBJ_MODE_SHAKE:
        stage_type02_mode_01_shake(obj);
        break;
    case OBJ_MODE_BREAK:
        stage_type02_mode_02_break(obj);
        break;
    case OBJ_MODE_GONE:
        stage_type02_mode_03(obj);
        break;
    case OBJ_MODE_HELD:
        stage_type02_mode_05_held(obj);
        break;
    case OBJ_MODE_SWUNG:
        stage_type02_mode_18_held(obj);
        break;
    case OBJ_MODE_DROPPED:
        stage_type02_mode_04_dropped(obj);
        break;
    }
}
