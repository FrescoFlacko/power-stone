/* @unit 0c0b13c8-0c0b1b34 -macsave=1 -extra=a=400 */
/* Gimmick 20: three birds that hop about and fly up when a fighter comes near. The stage is divided into zones
   with places to land. */
#define OWN_g_players
#include "game/globals.h"
#include "../include/ps1_constants.h"

typedef struct {
    signed char state; /* 0x00 */
    signed char sub; /* 0x01 */
    char p2[2];
    Vec3 target; /* 0x04 (y is vy) */
    int target_angle; /* 0x10 */
    short timer; /* 0x14 */
    short flag; /* 0x16 */
    signed char wing; /* 0x18 */
    signed char zone; /* 0x19 */
    signed char prev_zone; /* 0x1A */
    unsigned char turn_dir; /* 0x1B */
} Bird;
typedef struct {
    float x;
    float z;
    float r;
} ZonePt;

extern Fighter g_players[2];
extern ZonePt k_stage_gimmick_20_points[9];

extern void math_vec3_sub(Vec3 *, Vec3 *, Vec3 *);
extern float math_vec3_length(Vec3 *);
extern int math_atan_angle16(float);
extern float math_rand_float(void);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);

#define RAND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))

/* Gimmick 20 (bird): finds the zone of a bird */
void stage_gimmick_20_update_zone(ObjPart *part, Bird *bird)
{
    goto L0;
L0:
    bird->prev_zone = bird->zone;
    bird->zone = 0;
    if (part->pos.x >= -250.0f) {
        bird->zone += 1;
    }
    if (part->pos.x >= 250.0f) {
        bird->zone += 1;
    }
    if (part->pos.z > -230.0f) {
        bird->zone += 3;
    }
    if (part->pos.z > 300.0f) {
        bird->zone += 3;
    }
    if (part->pos.x <= -500.0f) {
        bird->zone = 9;
    }
    if (part->pos.x >= 600.0f) {
        bird->zone = 10;
    }
    if (part->pos.z <= -500.0f) {
        bird->zone = 11;
    }
    if (part->pos.z >= 500.0f) {
        bird->zone = 12;
    }
}

/* Gimmick 20 (bird): tests the turn direction between two angles */
signed char stage_gimmick_20_is_turn_negative(int from, int to)
{
    if ((unsigned short)(from - to) >= ANGLE_180) {
        return 1;
    }
    return 0;
}

/* Gimmick 20 (bird): turns to the target angle and stops there */
void stage_gimmick_20_turn_to_target(ObjPart *part, Bird *bird, int deg)
{
    if (bird->turn_dir != 0xFF) {
        if (bird->turn_dir) {
            part->rot.y -= (int)((float)deg * ANGLE_TURN / DEGREES_TURN);
        } else {
            part->rot.y += (int)((float)deg * ANGLE_TURN / DEGREES_TURN);
        }
        if (bird->turn_dir != stage_gimmick_20_is_turn_negative(bird->target_angle, part->rot.y)) {
            bird->turn_dir = 0xFF;
        }
    }
}

/* Gimmick 20 (bird): turns by some degrees */
void stage_gimmick_20_turn_step(ObjPart *part, Bird *bird, int deg)
{
    if (bird->turn_dir) {
        part->rot.y -= (int)((float)deg * ANGLE_TURN / DEGREES_TURN);
    } else {
        part->rot.y += (int)((float)deg * ANGLE_TURN / DEGREES_TURN);
    }
}

/* Gimmick 20 (bird): computes the angle to the target point */
void stage_gimmick_20_set_target_angle(ObjPart *part, Bird *bird)
{
    Vec3 target;

    target.x = bird->target.x;
    target.y = 22.0f;
    target.z = bird->target.z;
    math_vec3_sub(&target, &target, &part->pos);
    bird->target_angle = math_atan_angle16(target.x / target.z);
    if (target.z < 0.0f) {
        bird->target_angle += ANGLE_180;
    }
    bird->turn_dir = stage_gimmick_20_is_turn_negative(bird->target_angle, part->rot.y);
}

/* Gimmick 20 (bird): picks a point on the edge of a neighbouring place. */
void stage_gimmick_20_pick_random_point(ObjPart *part, Bird *bird)
{
    signed char idx;
    float radius;
    int angle;

    idx = k_stage_gimmick_20_next_points[bird->zone][RAND(2)];
    radius = k_stage_gimmick_20_points[idx].r;
    angle = RAND(32) << 11;
    bird->target.x = k_stage_gimmick_20_points[idx].x + radius * math_sin_angle16(angle);
    bird->target.z = k_stage_gimmick_20_points[idx].z + radius * math_cos_angle16(angle);
}

/* Gimmick 20 (bird): distance to the target point */
float stage_gimmick_20_target_distance(ObjPart *part, Bird *bird)
{
    Vec3 target_pos;
    Vec3 own_pos;

    target_pos = bird->target;
    target_pos.y = 0.0f;
    own_pos = part->pos;
    own_pos.y = 0.0f;
    math_vec3_sub(&target_pos, &target_pos, &own_pos);
    return math_vec3_length(&target_pos);
}

/* Gimmick 20 (bird): one bird. State 1 stands for one or two seconds, then draws the next state by chance. State 2
   makes six hops toward a point. State 3, also when a fighter comes within 100 units, flies to another place with
   beating wings; if that zone is no good for landing it flies on. */
void stage_gimmick_20_run(ObjPart *part, Bird *bird)
{
    int i;
    Vec3 diff;
    float dist;

    if (bird->state == 1 || bird->state == 2) {
        for (i = 0; i < 2; i++) {
            math_vec3_sub(&diff, &g_players[i].pos, &part->pos);
            dist = math_vec3_length(&diff);
            if (dist <= 100.0f) {
                bird->state = 3;
                bird->sub = 0;
                break;
            }
        }
    }
    switch (bird->state) {
    case 0:
        bird->state = 1;
        bird->sub = 0;
        bird->zone = -1;
    case 1:
        switch (bird->sub) {
        case 0:
            bird->sub++;
            bird->timer = (RAND(2) + 1) * 60;
            bird->wing = 0;
            stage_gimmick_20_update_zone(part, bird);
            if (bird->prev_zone != bird->zone) {
                stage_gimmick_20_pick_random_point(part, bird);
            }
        case 1:
            if (--bird->timer == 0) {
                bird->state = k_stage_gimmick_20_run_states[RAND(16)];
                bird->sub = 0;
            }
            break;
        }
        break;
    case 2:
        switch (bird->sub) {
        case 0:
            bird->sub++;
            bird->timer = 6;
            bird->target.y = -0.5f;
            stage_gimmick_20_set_target_angle(part, bird);
        case 1:
            stage_gimmick_20_turn_to_target(part, bird, 2);
            part->pos.x += math_sin_angle16(part->rot.y) * 0.79999995f;
            part->pos.z += math_cos_angle16(part->rot.y) * 0.79999995f;
            part->pos.y += bird->target.y;
            bird->target.y += 0.08f;
            if (part->pos.y >= 22.0f && bird->target.y >= 0.0f) {
                part->pos.y = 22.0f;
                bird->target.y = -0.5f;
                if (--bird->timer == 0) {
                    bird->state = 1;
                    bird->sub = 0;
                }
            }
            break;
        }
        break;
    case 3:
        switch (bird->sub) {
        case 0:
            bird->sub++;
            bird->timer = 4;
            bird->flag = 0;
            bird->wing = 1;
            bird->target.y = 8.0f;
            stage_gimmick_20_pick_random_point(part, bird);
            stage_gimmick_20_set_target_angle(part, bird);
            break;
        case 1:
            dist = stage_gimmick_20_target_distance(part, bird);
            if (!bird->flag) {
                stage_gimmick_20_turn_to_target(part, bird, 4);
            } else {
                stage_gimmick_20_turn_step(part, bird, 10);
            }
            part->pos.x += math_sin_angle16(part->rot.y) * 8.0f;
            part->pos.z += math_cos_angle16(part->rot.y) * 8.0f;
            part->pos.y += bird->target.y;
            bird->target.y += -0.39999998f;
            if (bird->turn_dir == 0xFF && bird->flag == 0 &&
                stage_gimmick_20_target_distance(part, bird) > dist) {
                bird->flag = 1;
                stage_gimmick_20_set_target_angle(part, bird);
            }
            if (part->pos.y <= 22.0f) {
                part->pos.y = 22.0f;
                stage_gimmick_20_update_zone(part, bird);
                if (bird->zone == 4 || bird->zone >= 9) {
                    bird->sub = 0;
                } else {
                    bird->state = 1;
                    bird->sub = 0;
                    bird->wing = 0;
                }
            } else if (--bird->timer == 0) {
                bird->timer = 4;
                if (++bird->wing == 3) {
                    bird->wing = 1;
                }
            }
            break;
        }
        break;
    }
}

/* Gimmick 20 (bird): runs the three birds and sets the wings for the frame. */
void stage_gimmick_20_update(GameObject *obj)
{
    int i;
    ObjPart *part;
    Bird *bird;

    for (i = 0; i < 3; i++) {
        part = obj->part[i * 3];
        bird = &(*(Bird *)&part->vel);
        stage_gimmick_20_run(part, bird);
        part = obj->part[i * 3 + 1];
        part->pos = k_gimmick_20_pos_b[0][bird->wing];
        part->rot = k_gimmick_20_rot_b[0][bird->wing];
        part = obj->part[i * 3 + 2];
        part->pos = k_gimmick_20_pos_b[1][bird->wing];
        part->rot = k_gimmick_20_rot_b[1][bird->wing];
    }
}
