/* @unit 0c04694c-0c047c6c @fill 00 -macsave=1 -extra=a=400 */
/* Ribbon trail behind a player's weapon: keeps a short history of edge positions and
   rebuilds the strip model's vertices from it by quadratic interpolation. */
#include "game/game.h"
#include "../include/ps1_constants.h"

typedef struct {
    unsigned char active;
    unsigned char f01;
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
#define SHIFT_TRAIL()                                                    \
    for (idx[0] = 5; idx[0] > 0; idx[0]--) {                             \
        part->trail[idx[0] * 2] = part->trail[(idx[0] - 1) * 2];         \
        part->trail[idx[0] * 2 + 1] = part->trail[(idx[0] - 1) * 2 + 1]; \
    }
#define PUSH_TRAIL()          \
    part->trail[0] = vecs[0]; \
    part->trail[1] = vecs[1]
#define READ_EDGE()                   \
    nlCalcPoint(&obj->pos, &vecs[0]); \
    nlCalcPoint(&part->pos, &vecs[1])
#define SQUEEZE_BEGIN()                                                              \
    math_vec3_add(&vecs[0], &part->trail[idx[0] * 2], &part->trail[idx[0] * 2 + 1]); \
    SCALE(&vecs[0], 0.5f);                                                           \
    math_vec3_sub(&vecs[1], &part->trail[idx[0] * 2], &vecs[0])
#define SQUEEZE_END()                                            \
    math_vec3_add(&part->trail[idx[0] * 2], &vecs[0], &vecs[1]); \
    SCALE(&vecs[1], -1.0f);                                      \
    math_vec3_add(&part->trail[idx[0] * 2 + 1], &vecs[0], &vecs[1])

/* Ends an effect bound to a fighter part when the attack or motion changes */
void fx_tick_on_player_part(register GameObject *obj)
{
    if (g_players[obj->slot].ctrl != PL_CTRL_SELF &&
        g_players[obj->slot].ctrl != PL_CTRL_THROWING) {
        obj->visible = 0;
        obj_destroy(obj);
        return;
    }
    if (g_players[obj->slot].ctrl != PL_CTRL_THROWING) {
        if (g_players[obj->slot].state_id != PL_STATE_ATTACK &&
            g_players[obj->slot].state_id != PL_STATE_SPECIAL &&
            g_players[obj->slot].state_id != 12 &&
            g_players[obj->slot].state_id != PL_STATE_ENTRANCE &&
            g_players[obj->slot].state_id != PL_STATE_RESULT_POSE) {
            obj->visible = 0;
            obj_destroy(obj);
            return;
        }
    }
    if (obj->count_b != ((short)g_players[obj->slot].motion_base)) {
        if (obj->count_a > 8) {
            obj->count_a = 8;
            obj->count_b = ((short)g_players[obj->slot].motion_base);
        }
    }
    fx_tick_model_effect(obj);
}

/* Draws the ribbon behind a moving weapon. It keeps the last six edge lines (pairs of points) in
   part->trail and adds the current one every frame. Bits 4 to 6 of step choose how the older lines
   grow, shrink or fade, and the low bits how strongly. It then rebuilds the 48 vertices with a
   curve through those lines and updates the bounding radius. The ribbon fades over its last eight
   frames. The dead blocks that read and write address 1 never run. */
void fx_tick_model_effect(register GameObject *obj)
{
    signed char idx[3];
    Vec3 vecs[4];
    Vec3 max, min;
    register ObjPartView *part;
    float grow, fade;
    float *coord;

    part = ((ObjPartView **)obj->part)[0];
    switch (obj->state) {
    case 0:
        switch (obj->sub) {
        case 0:
            obj->visible = 0;
            nlSelectMatrixStack(1);
            nlLoadMatrix(part->matrix);
            READ_EDGE();
            PUSH_TRAIL();
            TAG(vecs[0].x);
            TAG(vecs[1].x);
            obj->sub++;
            break;
        default:
            nlSelectMatrixStack(1);
            nlLoadMatrix(part->matrix);
            READ_EDGE();
            vecs[2] = part->trail[0];
            vecs[3] = part->trail[1];
            PUSH_TRAIL();
            math_vec3_sub(&vecs[2], &vecs[2], &vecs[0]);
            math_vec3_sub(&vecs[3], &vecs[3], &vecs[1]);
            SCALE(&vecs[2], 0.199999988f);
            SCALE(&vecs[3], 0.199999988f);
            for (idx[0] = 1; idx[0] < 6; idx[0]++) {
                part->trail[idx[0] * 2] = part->trail[(idx[0] - 1) * 2];
                part->trail[idx[0] * 2 + 1] = part->trail[(idx[0] - 1) * 2 + 1];
                math_vec3_add(&part->trail[idx[0] * 2], &part->trail[idx[0] * 2], &vecs[2]);
                math_vec3_add(&part->trail[idx[0] * 2 + 1], &part->trail[idx[0] * 2 + 1], &vecs[3]);
            }
            READ_EDGE();
            vecs[2] = part->trail[0];
            vecs[3] = part->trail[1];
            math_vec3_sub(&vecs[2], &vecs[2], &vecs[0]);
            math_vec3_sub(&vecs[3], &vecs[3], &vecs[1]);
            SCALE(&vecs[2], 0.043478258f);
            SCALE(&vecs[3], 0.043478258f);
            TAG(vecs[0].x);
            TAG(vecs[1].x);
            VTX(0) = vecs[0];
            VTX(1) = vecs[1];
            for (idx[0] = 1; idx[0] < 24; idx[0]++) {
                VTX(idx[0] * 2) = VTX((idx[0] - 1) * 2);
                VTX(idx[0] * 2 + 1) = VTX((idx[0] - 1) * 2 + 1);
                math_vec3_add(&VTX(idx[0] * 2), &VTX(idx[0] * 2), &vecs[2]);
                math_vec3_add(&VTX(idx[0] * 2 + 1), &VTX(idx[0] * 2 + 1), &vecs[3]);
                *(int *)&VTX(idx[0] * 2) |= 1;
                *(int *)&VTX(idx[0] * 2 + 1) |= 1;
            }
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U) {
                int z = ((signed char)obj->visible);
                obj->state = z;
                obj->sub = z;
                obj->step = z;
            }
            obj->visible = 1;
            obj->sub = 0;
            obj->state++;
            break;
        }
        break;
    case 1:
        nlSelectMatrixStack(1);
        nlLoadMatrix(part->matrix);
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U) {
            int z = ((signed char)obj->visible);
            int state = obj->state;
            obj->sub = z;
            obj->step = state;
        }
        READ_EDGE();
        if (vecs[0].x == part->trail[0].x && vecs[0].y == part->trail[0].y &&
            vecs[0].z == part->trail[0].z && vecs[1].x == part->trail[1].x &&
            vecs[1].y == part->trail[1].y && vecs[1].z == part->trail[1].z)
            return;
        switch (obj->step & 0x70) {
        case 0x00:
            SHIFT_TRAIL();
            PUSH_TRAIL();
            break;
        case 0x10:
            SHIFT_TRAIL();
            PUSH_TRAIL();
            grow = k_fx_model_effect_grow_a[obj->step & 15];
            for (idx[0] = 5; idx[0] > 0; idx[0]--) {
                SQUEEZE_BEGIN();
                SCALE(&vecs[1], grow);
                SQUEEZE_END();
            }
            break;
        case 0x20:
            SHIFT_TRAIL();
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U) {
                int z = part->active;
                part->f01 = z;
                part->flags = z;
            }
            PUSH_TRAIL();
            grow = k_fx_model_effect_shrink_a[obj->step & 15];
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U) {
                int z = ((signed char)obj->visible);
                obj->state = z;
                obj->sub = z;
                obj->step = z;
            }
            for (idx[0] = 5; idx[0] > 0; idx[0]--) {
                SQUEEZE_BEGIN();
                SCALE(&vecs[1], grow);
                SQUEEZE_END();
            }
            break;
        case 0x30:
            SHIFT_TRAIL();
            PUSH_TRAIL();
            grow = k_fx_model_effect_grow_b[obj->step & 15];
            fade = k_fx_model_effect_fade_a[obj->step & 15];
            for (idx[0] = 5; idx[0] >= 0; idx[0]--) {
                SQUEEZE_BEGIN();
                if (idx[0] > 1)
                    SCALE(&vecs[1], fade);
                else
                    SCALE(&vecs[1], grow);
                SQUEEZE_END();
            }
            break;
        case 0x40:
            SHIFT_TRAIL();
            PUSH_TRAIL();
            grow = k_fx_model_effect_shrink_b[obj->step & 15];
            for (idx[0] = 5; idx[0] > 0; idx[0]--) {
                /* never runs: steers SHC's register and scheduling choices (README.md) */
                if (0U) {
                    int saved0 = *(volatile int *)1;
                    int saved1 = *(volatile int *)1;
                    *(volatile int *)1 = saved0;
                    *(volatile int *)1 = saved1;
                    *(volatile int *)1 = saved0;
                }
                math_vec3_sub(&vecs[0], &part->trail[idx[0] * 2], &part->trail[idx[0] * 2 + 1]);
                SCALE(&vecs[0], grow);
                math_vec3_add(&part->trail[idx[0] * 2], &part->trail[idx[0] * 2 + 1], &vecs[0]);
            }
            break;
        case 0x50:
            SHIFT_TRAIL();
            PUSH_TRAIL();
            grow = k_fx_model_effect_shrink_c[obj->step & 15];
            fade = k_fx_model_effect_fade_b[obj->step & 15];
            for (idx[0] = 5; idx[0] > 0; idx[0]--) {
                /* never runs: steers SHC's register and scheduling choices (README.md) */
                if (0U) {
                    int saved0 = *(volatile int *)1;
                    *(volatile int *)1 = saved0;
                }
                math_vec3_sub(&vecs[0], &part->trail[idx[0] * 2], &part->trail[idx[0] * 2 + 1]);
                vecs[1] = vecs[0];
                SCALE(&vecs[0], grow);
                SCALE(&vecs[1], fade);
                math_vec3_add(&part->trail[idx[0] * 2], &part->trail[idx[0] * 2 + 1], &vecs[0]);
                math_vec3_add(&part->trail[idx[0] * 2 + 1], &part->trail[idx[0] * 2 + 1], &vecs[1]);
            }
            break;
        case 0x60:
            if (obj->count_a % (obj->step & 15) == 0) {
                SHIFT_TRAIL();
            }
            PUSH_TRAIL();
            break;
        case 0x70:
            if (obj->count_a % (obj->step & 15) == 0) {
                grow = k_fx_model_effect_shrink_a[0];
                SHIFT_TRAIL();
                PUSH_TRAIL();
                for (idx[0] = 5; idx[0] > 0; idx[0]--) {
                    /* never runs: steers SHC's register and scheduling choices (README.md) */
                    if (0U) {
                        int z = ((signed char)obj->visible);
                        obj->state = z;
                        obj->sub = z;
                    }
                    SQUEEZE_BEGIN();
                    SCALE(&vecs[1], grow);
                    SQUEEZE_END();
                }
            } else {
                PUSH_TRAIL();
            }
            break;
        }
        max.x = max.y = max.z = -99999.0f;
        min.x = min.y = min.z = 99999.0f;
        for (idx[0] = 0; idx[0] < 4; idx[0]++) {
            for (idx[1] = 0; idx[1] < 2; idx[1]++) {
                if (idx[0]) {
                    math_vec3_add(&vecs[0], &part->trail[idx[0] * 2 + idx[1]],
                                  &part->trail[(idx[0] + 1) * 2 + idx[1]]);
                    SCALE(&vecs[0], 0.5f);
                } else {
                    vecs[0] = part->trail[idx[1]];
                }
                vecs[1] = part->trail[(idx[0] + 1) * 2 + idx[1]];
                math_vec3_add(&vecs[2], &part->trail[(idx[0] + 1) * 2 + idx[1]],
                              &part->trail[(idx[0] + 2) * 2 + idx[1]]);
                SCALE(&vecs[2], 0.5f);
                for (idx[2] = 0; idx[2] < 6; idx[2]++) {
                    coord = &VTX(idx[1] - idx[0] * 12 - idx[2] * 2 + 46).x;
                    *coord = vecs[0].x * k_fx_model_effect_basis[idx[2]][0] +
                             vecs[1].x * k_fx_model_effect_basis[idx[2]][1] +
                             vecs[2].x * k_fx_model_effect_basis[idx[2]][2];
                    if (max.x < *coord)
                        max.x = *coord;
                    if (min.x > *coord)
                        min.x = *coord;
                    *(int *)coord |= 1;
                    coord++;
                    *coord = vecs[0].y * k_fx_model_effect_basis[idx[2]][0] +
                             vecs[1].y * k_fx_model_effect_basis[idx[2]][1] +
                             vecs[2].y * k_fx_model_effect_basis[idx[2]][2];
                    if (max.y < *coord)
                        max.y = *coord;
                    if (min.y > *coord)
                        min.y = *coord;
                    coord++;
                    *coord = vecs[0].z * k_fx_model_effect_basis[idx[2]][0] +
                             vecs[1].z * k_fx_model_effect_basis[idx[2]][1] +
                             vecs[2].z * k_fx_model_effect_basis[idx[2]][2];
                    if (max.z < *coord)
                        max.z = *coord;
                    if (min.z > *coord)
                        min.z = *coord;
                }
            }
        }
        grow = math_vec3_length(&max);
        fade = math_vec3_length(&min);
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U) {
            int z = ((signed char)obj->visible);
            obj->state = z;
            obj->sub = z;
            obj->step = z;
        }
        if (grow > fade) {
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U) {
                float z = max.x;
                min.x = z;
            }
            *(float *)&part->model[5] = grow;
            *(float *)&part->model[13] = grow;
        } else {
            *(float *)&part->model[5] = fade;
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U) {
                float z = max.x;
                min.x = z;
            }
            *(float *)&part->model[13] = fade;
        }
        if (--obj->count_a <= 0)
            obj->state++;
        if (obj->count_a < 8) {
            grow = (float)(obj->count_a << 4) / 255.0f;
            obj->alpha = (float)(obj->count_a << 5) / 255.0f;
            obj->tint.x -= grow;
            if (obj->tint.x < 0.0f)
                obj->tint.x = 0.0f;
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U) {
                part->active = 0;
            }
            obj->tint.y -= grow;
            if (obj->tint.y < 0.0f)
                obj->tint.y = 0.0f;
            obj->tint.z -= grow;
            if (obj->tint.z < 0.0f)
                obj->tint.z = 0.0f;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
