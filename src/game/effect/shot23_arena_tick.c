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
    char f71f1;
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

char fx23_outside_arena_bounds(GameObject *o)
{
    if (g_stage_id == 10) {
        if (o->pos.x < -1600.0f || o->pos.x > 1600.0f || o->pos.y < -100.0f || o->pos.y > 1000.0f ||
            o->pos.z < -1600.0f || o->pos.z > 1600.0f) {
            return 1;
        }
    } else {
        if (o->pos.x < -950.0f || o->pos.x > 950.0f || o->pos.y < -100.0f || o->pos.y > 2000.0f ||
            o->pos.z < -950.0f || o->pos.z > 950.0f) {
            return 1;
        }
    }
    return 0;
}

void fx_update_23(GameObject *o)
{
    Vec3 tgt;

    if (game_should_end_effects()) {
        obj_destroy(o);
        return;
    }
    switch (o->state) {
    case 0:
        if (fx23_outside_arena_bounds(o)) {
            if (o->owner->sub == 3) {
                o->state++;
                return;
            }
            if (++o->count_a > 3) {
                o->state++;
                return;
            }
            thunk_math_mat_get_translate((Joint *)&g_players[o->owner->owner->slot]
                                             .mats[g_players[o->owner->owner->slot].f71f1],
                                         &tgt);
            o->vel.x = tgt.x - o->pos.x;
            o->vel.y = tgt.y - o->pos.y;
            o->vel.z = tgt.z - o->pos.z;
            math_vec3_normalize_fast(&o->vel);
            if (o->vel.z == 0.0f) {
                o->vel.z = 0.00001f;
            }
            o->rot.x = math_atan2_angle16(
                -o->vel.y, _builtin_sqrtf(o->vel.x * o->vel.x + o->vel.z * o->vel.z));
            o->rot.y = math_atan2_angle16(o->vel.x, o->vel.z);
            o->vel.x *= 40.0f;
            o->vel.y *= 40.0f;
            o->vel.z *= 40.0f;
        }
        if (g_frame_counter % 30 == 0) {
            obj_set_record_char(o, 0x72);
        }
        if (++o->timer >= 180) {
            o->state++;
        }
        math_vec3_accumulate(&o->pos, &o->vel);
        o->part[0]->rot.x += 0x1555;
        break;
    default:
        obj_destroy(o);
        break;
    }
}
