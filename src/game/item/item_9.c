/* @unit 0c05cd68-0c05d254 -extra=a=400 */
/* Power stones on the stage. The byte at 0x0D is the spawn spot, -1 for a stone that was knocked out of a fighter;
   0x0E is its colour. */

#include "game/globals.h"
#include "../include/ps1_constants.h"

extern float math_sin_angle16(int);
extern void math_vec3_accumulate(Vec3 *, Vec3 *);
extern int game_should_end_effects(GameObject *);
extern void obj_destroy(GameObject *);
extern void item_director_queue_kind(int);
extern void fx_spawn_item_grow_shrink(Vec3 *, signed char);
extern void obj_set_mode_owner(GameObject *, int, int);
extern float math_vec3_distance(Vec3 *, Vec3 *);

void obj_power_stone_tick_free(GameObject *o);
void obj_power_stone_fly(GameObject *o);
void obj_power_stone_idle(GameObject *o);
void obj_power_stone_vanish(GameObject *o);
void obj_power_stone_noop(GameObject *o);
signed char obj_power_stone_is_near_fighter(GameObject *o);

/* Update of a power stone: runs the handler of its mode and keeps its spawn spot marked as taken. */
void obj_tick_power_stone_burst(GameObject *obj)
{
    if (game_should_end_effects(obj)) {
        obj_destroy(obj);
        return;
    }
    switch (obj->mode) {
    case ITEM_MODE_FREE:
        obj_power_stone_tick_free(obj);
        break;
    case ITEM_MODE_GONE:
        obj_power_stone_noop(obj);
        break;
    }
    if (obj->work_b != -1) {
        g_item_player_flags[obj->work_b] = 1;
    }
}

static void case0(GameObject *o);
static void case1(GameObject *o);

/* Free power stone: dispatches its steps */
void obj_power_stone_tick_free(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        case0(obj);
        break;
    case 1:
        case1(obj);
        break;
    case 2:
        obj_power_stone_vanish(obj);
        break;
    }
}

/* Waits: a stone from the item director appears after 120 frames, a knocked out one at once. */
static void case0(GameObject *obj)
{
    if (obj->work_b == -1 || ++obj->timer > 120) {
        obj->state++;
        obj->timer = 0;
        obj->count_a = 0;
        obj->visible = 1;
    }
}

/* On the stage. It can be picked up after 10 frames, or 40 when it was knocked out. With no fighter near for 900
   frames it blinks, then it vanishes and its colour goes back into the spawn queue. */
static void case1(GameObject *obj)
{
    obj->timer++;
    if (obj->work_b == -1) {
        if (obj->timer >= 40) {
            obj->work_a = 1;
        }
    } else {
        if (obj->timer >= 10) {
            obj->work_a = 1;
        }
    }
    if (obj_power_stone_is_near_fighter(obj)) {
        obj->part[0]->active = 1;
        obj->count_a = 0;
    } else {
        if (++obj->count_a >= 900) {
            if (++obj->count_a >= 1080) {
                obj->work_b = -1;
                item_director_queue_kind(obj->work_c);
                obj->hit_on[2] = 1;
                obj->visible = 0;
                obj_set_mode_owner(obj, ITEM_MODE_GONE, SLOT_NONE);
                return;
            }
            obj->part[0]->active = obj->timer % 2;
        }
    }
    switch (obj->sub) {
    case 0:
        obj_power_stone_fly(obj);
        break;
    case 1:
        obj_power_stone_idle(obj);
        break;
    }
    math_vec3_accumulate(&obj->pos, &obj->vel);
    math_vec3_accumulate(&obj->vel, &obj->acc);
}

/* Free power stone: flight until it lands */
void obj_power_stone_fly(GameObject *obj)
{
    if (obj->timer >= 40) {
        obj->part[0]->scale = k_obj_power_stone_fly_scale;
    } else {
        obj->part[0]->scale.x += 0.0249999985f;
        if (obj->part[0]->scale.x > 1.0f) {
            obj->part[0]->scale.x = 1.0f;
        }
        obj->part[0]->scale.y = obj->part[0]->scale.x;
        obj->part[0]->scale.z = obj->part[0]->scale.x;
    }
    if (obj->ground_contact > 0.0f) {
        obj->sub++;
        obj->step = 1;
        obj->part[1]->active = 1;
        obj->part[2]->active = 1;
        obj->part[3]->active = 1;
        obj->part[0]->scale = k_obj_power_stone_fly_scale;
    }
    if (obj->nwalls) {
        if (obj->contact_x != 0.0f) {
            obj->vel.x *= -0.5f;
        }
        if (obj->contact_z != 0.0f) {
            obj->vel.z *= -0.5f;
        }
    }
}

/* Free power stone: waits on the ground */
void obj_power_stone_idle(GameObject *obj)
{
    float scale;

    obj->part[0]->pos.y =
        math_sin_angle16((int)(obj->timer * 6 * ANGLE_TURN / DEGREES_TURN + 0.5f) & ANGLE_MASK) *
        10.0f;
    obj->part[1]->pos = obj->part[0]->pos;
    obj->part[2]->pos = obj->part[0]->pos;
    obj->part[1]->rot.x += ANGLE_1;
    obj->part[1]->rot.y += ANGLE_2;
    obj->part[2]->active = g_game_work.frame % 2;
    scale = (g_game_work.frame % 7 + 1) * 0.099999994f;
    obj->part[3]->scale.x = scale;
    obj->part[3]->scale.y = scale;
    obj->part[3]->scale.z = scale;
    if (obj->ground_contact > 0.0f) {
        obj->vel = k_obj_power_stone_idle_vel;
    }
}

/* Free power stone: disappears */
void obj_power_stone_vanish(GameObject *obj)
{
    float scale;

    switch (obj->sub) {
    case 0:
        obj->sub++;
        obj->timer = 0;
        obj->hit_on[2] = 1;
        obj->part[0]->active = 1;
        obj->part[1]->active = 0;
        obj->part[2]->active = 0;
        obj->part[3]->active = 0;
        obj->step = 1;
        fx_spawn_item_grow_shrink(&obj->pos, obj->work_c);
        break;
    case 1:
        obj->part[0]->pos.y += 2.0f;
        obj->part[0]->rot.y += 0xEAAC;
        scale = obj->part[0]->scale.x * 1.03999996f;
        obj->part[0]->scale.x = scale;
        obj->part[0]->scale.y = scale;
        obj->part[0]->scale.z = scale;
        if (++obj->timer == 20) {
            obj->visible = 0;
            obj->work_b = -1;
            obj_set_mode_owner(obj, ITEM_MODE_GONE, SLOT_NONE);
        }
        break;
    }
}

/* Free power stone: empty step */
void obj_power_stone_noop(GameObject *obj)
{
}

/* Tests if a power stone can be picked up */
int obj_power_stone_is_available(GameObject *obj)
{
    if (!obj->mode && obj->state < 2) {
        return 1;
    }
    return 0;
}

/* Tests if a power stone is near a fighter */
signed char obj_power_stone_is_near_fighter(GameObject *obj)
{
    float dist_a, dist_b;

    dist_a = math_vec3_distance(&obj->pos, &g_players[0].pos);
    dist_b = math_vec3_distance(&obj->pos, &g_players[1].pos);
    if (dist_a < 300.0f || dist_b < 300.0f) {
        return 1;
    }
    return 0;
}
