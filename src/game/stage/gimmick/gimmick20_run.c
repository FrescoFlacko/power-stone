/* @unit 0c0b13c8-0c0b1b34 -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"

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

#define RAND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))

void stage_gimmick_20_update_zone(ObjPart *p, Bird *b)
{
    goto L0;
L0:
    b->prev_zone = b->zone;
    b->zone = 0;
    if (p->pos.x >= -250.0f) {
        b->zone += 1;
    }
    if (p->pos.x >= 250.0f) {
        b->zone += 1;
    }
    if (p->pos.z > -230.0f) {
        b->zone += 3;
    }
    if (p->pos.z > 300.0f) {
        b->zone += 3;
    }
    if (p->pos.x <= -500.0f) {
        b->zone = 9;
    }
    if (p->pos.x >= 600.0f) {
        b->zone = 10;
    }
    if (p->pos.z <= -500.0f) {
        b->zone = 11;
    }
    if (p->pos.z >= 500.0f) {
        b->zone = 12;
    }
}

signed char stage_gimmick_20_is_turn_negative(int a, int b)
{
    if ((unsigned short)(a - b) >= 0x8000) {
        return 1;
    }
    return 0;
}

void stage_gimmick_20_turn_to_target(ObjPart *p, Bird *b, int deg)
{
    if (b->turn_dir != 0xFF) {
        if (b->turn_dir) {
            p->rot.y -= (int)((float)deg * 65536.0f / 360.0f);
        } else {
            p->rot.y += (int)((float)deg * 65536.0f / 360.0f);
        }
        if (b->turn_dir != stage_gimmick_20_is_turn_negative(b->target_angle, p->rot.y)) {
            b->turn_dir = 0xFF;
        }
    }
}

void stage_gimmick_20_turn_step(ObjPart *p, Bird *b, int deg)
{
    if (b->turn_dir) {
        p->rot.y -= (int)((float)deg * 65536.0f / 360.0f);
    } else {
        p->rot.y += (int)((float)deg * 65536.0f / 360.0f);
    }
}

void stage_gimmick_20_set_target_angle(ObjPart *p, Bird *b)
{
    Vec3 v;

    v.x = b->target.x;
    v.y = 22.0f;
    v.z = b->target.z;
    math_vec3_sub(&v, &v, &p->pos);
    b->target_angle = math_atan_angle16(v.x / v.z);
    if (v.z < 0.0f) {
        b->target_angle += 0x8000;
    }
    b->turn_dir = stage_gimmick_20_is_turn_negative(b->target_angle, p->rot.y);
}

void stage_gimmick_20_pick_random_point(ObjPart *p, Bird *b)
{
    signed char idx;
    float r;
    int angle;

    idx = k_stage_gimmick_20_next_points[b->zone][RAND(2)];
    r = k_stage_gimmick_20_points[idx].r;
    angle = RAND(32) << 11;
    b->target.x = k_stage_gimmick_20_points[idx].x + r * math_sin_angle16(angle);
    b->target.z = k_stage_gimmick_20_points[idx].z + r * math_cos_angle16(angle);
}

float stage_gimmick_20_target_distance(ObjPart *p, Bird *b)
{
    Vec3 a;
    Vec3 c;

    a = b->target;
    a.y = 0.0f;
    c = p->pos;
    c.y = 0.0f;
    math_vec3_sub(&a, &a, &c);
    return math_vec3_length(&a);
}

void stage_gimmick_20_run(ObjPart *p, Bird *b)
{
    int i;
    Vec3 v;
    float dist;

    if (b->state == 1 || b->state == 2) {
        for (i = 0; i < 2; i++) {
            math_vec3_sub(&v, &g_players[i].pos, &p->pos);
            dist = math_vec3_length(&v);
            if (dist <= 100.0f) {
                b->state = 3;
                b->sub = 0;
                break;
            }
        }
    }
    switch (b->state) {
    case 0:
        b->state = 1;
        b->sub = 0;
        b->zone = -1;
    case 1:
        switch (b->sub) {
        case 0:
            b->sub++;
            b->timer = (RAND(2) + 1) * 60;
            b->wing = 0;
            stage_gimmick_20_update_zone(p, b);
            if (b->prev_zone != b->zone) {
                stage_gimmick_20_pick_random_point(p, b);
            }
        case 1:
            if (--b->timer == 0) {
                b->state = k_stage_gimmick_20_run_states[RAND(16)];
                b->sub = 0;
            }
            break;
        }
        break;
    case 2:
        switch (b->sub) {
        case 0:
            b->sub++;
            b->timer = 6;
            b->target.y = -0.5f;
            stage_gimmick_20_set_target_angle(p, b);
        case 1:
            stage_gimmick_20_turn_to_target(p, b, 2);
            p->pos.x += math_sin_angle16(p->rot.y) * 0.79999995f;
            p->pos.z += math_cos_angle16(p->rot.y) * 0.79999995f;
            p->pos.y += b->target.y;
            b->target.y += 0.08f;
            if (p->pos.y >= 22.0f && b->target.y >= 0.0f) {
                p->pos.y = 22.0f;
                b->target.y = -0.5f;
                if (--b->timer == 0) {
                    b->state = 1;
                    b->sub = 0;
                }
            }
            break;
        }
        break;
    case 3:
        switch (b->sub) {
        case 0:
            b->sub++;
            b->timer = 4;
            b->flag = 0;
            b->wing = 1;
            b->target.y = 8.0f;
            stage_gimmick_20_pick_random_point(p, b);
            stage_gimmick_20_set_target_angle(p, b);
            break;
        case 1:
            dist = stage_gimmick_20_target_distance(p, b);
            if (!b->flag) {
                stage_gimmick_20_turn_to_target(p, b, 4);
            } else {
                stage_gimmick_20_turn_step(p, b, 10);
            }
            p->pos.x += math_sin_angle16(p->rot.y) * 8.0f;
            p->pos.z += math_cos_angle16(p->rot.y) * 8.0f;
            p->pos.y += b->target.y;
            b->target.y += -0.39999998f;
            if (b->turn_dir == 0xFF && b->flag == 0 && stage_gimmick_20_target_distance(p, b) > dist) {
                b->flag = 1;
                stage_gimmick_20_set_target_angle(p, b);
            }
            if (p->pos.y <= 22.0f) {
                p->pos.y = 22.0f;
                stage_gimmick_20_update_zone(p, b);
                if (b->zone == 4 || b->zone >= 9) {
                    b->sub = 0;
                } else {
                    b->state = 1;
                    b->sub = 0;
                    b->wing = 0;
                }
            } else if (--b->timer == 0) {
                b->timer = 4;
                if (++b->wing == 3) {
                    b->wing = 1;
                }
            }
            break;
        }
        break;
    }
}

void stage_gimmick_20_update(GameObject *o)
{
    int i;
    ObjPart *p;
    Bird *b;

    for (i = 0; i < 3; i++) {
        p = o->part[i * 3];
        b = &(*(Bird *)&p->vel);
        stage_gimmick_20_run(p, b);
        p = o->part[i * 3 + 1];
        p->pos = k_gimmick_20_pos_b[0][b->wing];
        p->rot = k_gimmick_20_rot_b[0][b->wing];
        p = o->part[i * 3 + 2];
        p->pos = k_gimmick_20_pos_b[1][b->wing];
        p->rot = k_gimmick_20_rot_b[1][b->wing];
    }
}
