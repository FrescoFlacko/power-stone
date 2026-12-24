/* @unit 0c0c10f0-0c0c1360 @fill 00 -macsave=1 */

#define OWN_g_frame_counter
#define OWN_g_players
#include "game/globals.h"

typedef struct {
    char pad[0xdc0];
} MatGroup;

typedef struct {
    char pad0[3];
    char slot;
    char pad4[0x300 - 4];
    MatGroup mats[2];
    char pad1e80[0x71f1 - 0x1e80];
    char power_form;
    char pad71f2[0x72d0 - 0x71f2];
} Player;

extern Player g_players[2];
extern unsigned int g_frame_counter;

extern int game_should_end_effects(void);
extern void obj_destroy(GameObject *o);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern void math_vec3_normalize_fast(Vec3 *v);
extern int math_atan2_angle16(float a, float b);
extern void obj_set_record_char(GameObject *o, int id);
extern void math_vec3_accumulate(Vec3 *pos, Vec3 *vel);
extern float _builtin_sqrtf(float x);

/* Returns 1 when the object has left the arena. Stage 10 is wider and lower than the others. */
char fx23_outside_arena_bounds(GameObject *obj)
{
    if (g_stage_id == 10) {
        if (obj->pos.x < -1600.0f || obj->pos.x > 1600.0f || obj->pos.y < -100.0f ||
            obj->pos.y > 1000.0f || obj->pos.z < -1600.0f || obj->pos.z > 1600.0f) {
            return 1;
        }
    } else {
        if (obj->pos.x < -950.0f || obj->pos.x > 950.0f || obj->pos.y < -100.0f ||
            obj->pos.y > 2000.0f || obj->pos.z < -950.0f || obj->pos.z > 950.0f) {
            return 1;
        }
    }
    return 0;
}

/* Flies the small blade for up to 180 frames. Each time it leaves the arena it turns back towards
   the opponent, up to three times, unless the owner's sub is 3. The attack record is set again
   every 30 frames so it can hit more than once. */
void fx_update_23(GameObject *obj)
{
    Vec3 target;

    if (game_should_end_effects()) {
        obj_destroy(obj);
        return;
    }
    switch (obj->state) {
    case 0:
        if (fx23_outside_arena_bounds(obj)) {
            if (obj->owner->sub == 3) {
                obj->state++;
                return;
            }
            if (++obj->count_a > 3) {
                obj->state++;
                return;
            }
            thunk_math_mat_get_translate((Joint *)&g_players[obj->owner->owner->slot]
                                             .mats[g_players[obj->owner->owner->slot].power_form],
                                         &target);
            obj->vel.x = target.x - obj->pos.x;
            obj->vel.y = target.y - obj->pos.y;
            obj->vel.z = target.z - obj->pos.z;
            math_vec3_normalize_fast(&obj->vel);
            if (obj->vel.z == 0.0f) {
                obj->vel.z = 0.00001f;
            }
            obj->rot.x = math_atan2_angle16(
                -obj->vel.y, _builtin_sqrtf(obj->vel.x * obj->vel.x + obj->vel.z * obj->vel.z));
            obj->rot.y = math_atan2_angle16(obj->vel.x, obj->vel.z);
            obj->vel.x *= 40.0f;
            obj->vel.y *= 40.0f;
            obj->vel.z *= 40.0f;
        }
        if (g_frame_counter % 30 == 0) {
            obj_set_record_char(obj, 0x72);
        }
        if (++obj->timer >= 180) {
            obj->state++;
        }
        math_vec3_accumulate(&obj->pos, &obj->vel);
        obj->part[0]->rot.x += 0x1555;
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
