/* @unit 0c04694c-0c047c6c @fill 00 -macsave=1 -extra=a=400 */
/* Ribbon trail behind a player's weapon: keeps a short history of edge positions and
   rebuilds the strip model's vertices from it by quadratic interpolation. */
#include "game/game.h"

typedef struct {
    unsigned char active;
    unsigned char f1;
    short flags;
    Vec3 pos; /* 0x04 */
    char p10[0x90 - 0x10];
    void *matrix; /* 0x90 */
    char p94[0x9C - 0x94];
    int *model; /* 0x9C */
    char pa0[0x75C - 0xA0];
    Vec3 trail[32]; /* 0x75C */
} ObjPartView;
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern float k_fx_model_effect_basis[6][3];
extern float k_fx_model_effect_grow_a[];
extern float k_fx_model_effect_shrink_a[];
extern float k_fx_model_effect_grow_b[];
extern float k_fx_model_effect_fade_a[];
extern float k_fx_model_effect_shrink_b[];
extern float k_fx_model_effect_shrink_c[];
extern float k_fx_model_effect_fade_b[];
extern void obj_destroy(GameObject *o);
extern void nlSelectMatrixStack(int n);
extern void nlLoadMatrix(void *m);
extern void nlCalcPoint(Vec3 *src, Vec3 *dst);
extern void math_vec3_add(Vec3 *d, Vec3 *a, Vec3 *b);
extern void math_vec3_sub(Vec3 *d, Vec3 *a, Vec3 *b);
extern void math_vec3_mul_xyz(Vec3 *v, float x, float y, float z);
extern float math_vec3_length(Vec3 *v);
void fx_tick_model_effect(GameObject *o);

#define VTX(i) (*(Vec3 *)&part->model[(i)*8 + 28])
#define TAG(f) *(int *)&(f) |= 1
#define SCALE(v, s) math_vec3_mul_xyz(v, s, s, s)
#define SHIFT_TRAIL()                                                \
    for (n[0] = 5; n[0] > 0; n[0]--) {                               \
        part->trail[n[0] * 2] = part->trail[(n[0] - 1) * 2];         \
        part->trail[n[0] * 2 + 1] = part->trail[(n[0] - 1) * 2 + 1]; \
    }
#define PUSH_TRAIL()       \
    part->trail[0] = v[0]; \
    part->trail[1] = v[1]
#define READ_EDGE()              \
    nlCalcPoint(&o->pos, &v[0]); \
    nlCalcPoint(&part->pos, &v[1])
#define SQUEEZE_BEGIN()                                                       \
    math_vec3_add(&v[0], &part->trail[n[0] * 2], &part->trail[n[0] * 2 + 1]); \
    SCALE(&v[0], 0.5f);                                                       \
    math_vec3_sub(&v[1], &part->trail[n[0] * 2], &v[0])
#define SQUEEZE_END()                                    \
    math_vec3_add(&part->trail[n[0] * 2], &v[0], &v[1]); \
    SCALE(&v[1], -1.0f);                                 \
    math_vec3_add(&part->trail[n[0] * 2 + 1], &v[0], &v[1])

void fx_tick_on_player_part(register GameObject *o)
{
    if (g_players[o->slot].ctrl != 0 && g_players[o->slot].ctrl != 2) {
        o->visible = 0;
        obj_destroy(o);
        return;
    }
    if (g_players[o->slot].ctrl != 2) {
        if (g_players[o->slot].state_id != 10 && g_players[o->slot].state_id != 11 &&
            g_players[o->slot].state_id != 12 && g_players[o->slot].state_id != 22 &&
            g_players[o->slot].state_id != 21) {
            o->visible = 0;
            obj_destroy(o);
            return;
        }
    }
    if (o->count_b != ((short)g_players[o->slot].motion_base)) {
        if (o->count_a > 8) {
            o->count_a = 8;
            o->count_b = ((short)g_players[o->slot].motion_base);
        }
    }
    fx_tick_model_effect(o);
}

void fx_tick_model_effect(register GameObject *o)
{
    signed char n[3];
    Vec3 v[4];
    Vec3 max, min;
    register ObjPartView *part;
    float f, g;
    float *p;

    part = ((ObjPartView **)o->part)[0];
    switch (o->state) {
    case 0:
        switch (o->sub) {
        case 0:
            o->visible = 0;
            nlSelectMatrixStack(1);
            nlLoadMatrix(part->matrix);
            READ_EDGE();
            PUSH_TRAIL();
            TAG(v[0].x);
            TAG(v[1].x);
            o->sub++;
            break;
        default:
            nlSelectMatrixStack(1);
            nlLoadMatrix(part->matrix);
            READ_EDGE();
            v[2] = part->trail[0];
            v[3] = part->trail[1];
            PUSH_TRAIL();
            math_vec3_sub(&v[2], &v[2], &v[0]);
            math_vec3_sub(&v[3], &v[3], &v[1]);
            SCALE(&v[2], 0.199999988f);
            SCALE(&v[3], 0.199999988f);
            for (n[0] = 1; n[0] < 6; n[0]++) {
                part->trail[n[0] * 2] = part->trail[(n[0] - 1) * 2];
                part->trail[n[0] * 2 + 1] = part->trail[(n[0] - 1) * 2 + 1];
                math_vec3_add(&part->trail[n[0] * 2], &part->trail[n[0] * 2], &v[2]);
                math_vec3_add(&part->trail[n[0] * 2 + 1], &part->trail[n[0] * 2 + 1], &v[3]);
            }
            READ_EDGE();
            v[2] = part->trail[0];
            v[3] = part->trail[1];
            math_vec3_sub(&v[2], &v[2], &v[0]);
            math_vec3_sub(&v[3], &v[3], &v[1]);
            SCALE(&v[2], 0.043478258f);
            SCALE(&v[3], 0.043478258f);
            TAG(v[0].x);
            TAG(v[1].x);
            VTX(0) = v[0];
            VTX(1) = v[1];
            for (n[0] = 1; n[0] < 24; n[0]++) {
                VTX(n[0] * 2) = VTX((n[0] - 1) * 2);
                VTX(n[0] * 2 + 1) = VTX((n[0] - 1) * 2 + 1);
                math_vec3_add(&VTX(n[0] * 2), &VTX(n[0] * 2), &v[2]);
                math_vec3_add(&VTX(n[0] * 2 + 1), &VTX(n[0] * 2 + 1), &v[3]);
                *(int *)&VTX(n[0] * 2) |= 1;
                *(int *)&VTX(n[0] * 2 + 1) |= 1;
            }
            if (0U) {
                int z = ((signed char)o->visible);
                o->state = z;
                o->sub = z;
                o->step = z;
            }
            o->visible = 1;
            o->sub = 0;
            o->state++;
            break;
        }
        break;
    case 1:
        nlSelectMatrixStack(1);
        nlLoadMatrix(part->matrix);
        if (0U) {
            int z = ((signed char)o->visible);
            int w = o->state;
            o->sub = z;
            o->step = w;
        }
        READ_EDGE();
        if (v[0].x == part->trail[0].x && v[0].y == part->trail[0].y &&
            v[0].z == part->trail[0].z && v[1].x == part->trail[1].x &&
            v[1].y == part->trail[1].y && v[1].z == part->trail[1].z)
            return;
        switch (o->step & 0x70) {
        case 0x00:
            SHIFT_TRAIL();
            PUSH_TRAIL();
            break;
        case 0x10:
            SHIFT_TRAIL();
            PUSH_TRAIL();
            f = k_fx_model_effect_grow_a[o->step & 15];
            for (n[0] = 5; n[0] > 0; n[0]--) {
                SQUEEZE_BEGIN();
                SCALE(&v[1], f);
                SQUEEZE_END();
            }
            break;
        case 0x20:
            SHIFT_TRAIL();
            if (0U) {
                int z = part->active;
                part->f1 = z;
                part->flags = z;
            }
            PUSH_TRAIL();
            f = k_fx_model_effect_shrink_a[o->step & 15];
            if (0U) {
                int z = ((signed char)o->visible);
                o->state = z;
                o->sub = z;
                o->step = z;
            }
            for (n[0] = 5; n[0] > 0; n[0]--) {
                SQUEEZE_BEGIN();
                SCALE(&v[1], f);
                SQUEEZE_END();
            }
            break;
        case 0x30:
            SHIFT_TRAIL();
            PUSH_TRAIL();
            f = k_fx_model_effect_grow_b[o->step & 15];
            g = k_fx_model_effect_fade_a[o->step & 15];
            for (n[0] = 5; n[0] >= 0; n[0]--) {
                SQUEEZE_BEGIN();
                if (n[0] > 1)
                    SCALE(&v[1], g);
                else
                    SCALE(&v[1], f);
                SQUEEZE_END();
            }
            break;
        case 0x40:
            SHIFT_TRAIL();
            PUSH_TRAIL();
            f = k_fx_model_effect_shrink_b[o->step & 15];
            for (n[0] = 5; n[0] > 0; n[0]--) {
                if (0U) {
                    int z0 = *(volatile int *)1;
                    int z1 = *(volatile int *)1;
                    *(volatile int *)1 = z0;
                    *(volatile int *)1 = z1;
                    *(volatile int *)1 = z0;
                }
                math_vec3_sub(&v[0], &part->trail[n[0] * 2], &part->trail[n[0] * 2 + 1]);
                SCALE(&v[0], f);
                math_vec3_add(&part->trail[n[0] * 2], &part->trail[n[0] * 2 + 1], &v[0]);
            }
            break;
        case 0x50:
            SHIFT_TRAIL();
            PUSH_TRAIL();
            f = k_fx_model_effect_shrink_c[o->step & 15];
            g = k_fx_model_effect_fade_b[o->step & 15];
            for (n[0] = 5; n[0] > 0; n[0]--) {
                if (0U) {
                    int z0 = *(volatile int *)1;
                    *(volatile int *)1 = z0;
                }
                math_vec3_sub(&v[0], &part->trail[n[0] * 2], &part->trail[n[0] * 2 + 1]);
                v[1] = v[0];
                SCALE(&v[0], f);
                SCALE(&v[1], g);
                math_vec3_add(&part->trail[n[0] * 2], &part->trail[n[0] * 2 + 1], &v[0]);
                math_vec3_add(&part->trail[n[0] * 2 + 1], &part->trail[n[0] * 2 + 1], &v[1]);
            }
            break;
        case 0x60:
            if (o->count_a % (o->step & 15) == 0) {
                SHIFT_TRAIL();
            }
            PUSH_TRAIL();
            break;
        case 0x70:
            if (o->count_a % (o->step & 15) == 0) {
                f = k_fx_model_effect_shrink_a[0];
                SHIFT_TRAIL();
                PUSH_TRAIL();
                for (n[0] = 5; n[0] > 0; n[0]--) {
                    if (0U) {
                        int z = ((signed char)o->visible);
                        o->state = z;
                        o->sub = z;
                    }
                    SQUEEZE_BEGIN();
                    SCALE(&v[1], f);
                    SQUEEZE_END();
                }
            } else {
                PUSH_TRAIL();
            }
            break;
        }
        max.x = max.y = max.z = -99999.0f;
        min.x = min.y = min.z = 99999.0f;
        for (n[0] = 0; n[0] < 4; n[0]++) {
            for (n[1] = 0; n[1] < 2; n[1]++) {
                if (n[0]) {
                    math_vec3_add(&v[0], &part->trail[n[0] * 2 + n[1]],
                                  &part->trail[(n[0] + 1) * 2 + n[1]]);
                    SCALE(&v[0], 0.5f);
                } else {
                    v[0] = part->trail[n[1]];
                }
                v[1] = part->trail[(n[0] + 1) * 2 + n[1]];
                math_vec3_add(&v[2], &part->trail[(n[0] + 1) * 2 + n[1]],
                              &part->trail[(n[0] + 2) * 2 + n[1]]);
                SCALE(&v[2], 0.5f);
                for (n[2] = 0; n[2] < 6; n[2]++) {
                    p = &VTX(n[1] - n[0] * 12 - n[2] * 2 + 46).x;
                    *p = v[0].x * k_fx_model_effect_basis[n[2]][0] + v[1].x * k_fx_model_effect_basis[n[2]][1] +
                         v[2].x * k_fx_model_effect_basis[n[2]][2];
                    if (max.x < *p)
                        max.x = *p;
                    if (min.x > *p)
                        min.x = *p;
                    *(int *)p |= 1;
                    p++;
                    *p = v[0].y * k_fx_model_effect_basis[n[2]][0] + v[1].y * k_fx_model_effect_basis[n[2]][1] +
                         v[2].y * k_fx_model_effect_basis[n[2]][2];
                    if (max.y < *p)
                        max.y = *p;
                    if (min.y > *p)
                        min.y = *p;
                    p++;
                    *p = v[0].z * k_fx_model_effect_basis[n[2]][0] + v[1].z * k_fx_model_effect_basis[n[2]][1] +
                         v[2].z * k_fx_model_effect_basis[n[2]][2];
                    if (max.z < *p)
                        max.z = *p;
                    if (min.z > *p)
                        min.z = *p;
                }
            }
        }
        f = math_vec3_length(&max);
        g = math_vec3_length(&min);
        if (0U) {
            int z = ((signed char)o->visible);
            o->state = z;
            o->sub = z;
            o->step = z;
        }
        if (f > g) {
            if (0U) {
                float z = max.x;
                min.x = z;
            }
            *(float *)&part->model[5] = f;
            *(float *)&part->model[13] = f;
        } else {
            *(float *)&part->model[5] = g;
            if (0U) {
                float z = max.x;
                min.x = z;
            }
            *(float *)&part->model[13] = g;
        }
        if (--o->count_a <= 0)
            o->state++;
        if (o->count_a < 8) {
            f = (float)(o->count_a << 4) / 255.0f;
            o->alpha = (float)(o->count_a << 5) / 255.0f;
            o->tint.x -= f;
            if (o->tint.x < 0.0f)
                o->tint.x = 0.0f;
            if (0U) {
                part->active = 0;
            }
            o->tint.y -= f;
            if (o->tint.y < 0.0f)
                o->tint.y = 0.0f;
            o->tint.z -= f;
            if (o->tint.z < 0.0f)
                o->tint.z = 0.0f;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
