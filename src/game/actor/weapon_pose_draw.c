/* @unit 0c059c44-0c05a6e8 -macsave=1 -extra=a=400 */

#include "game/globals.h"

typedef struct {
    signed char f0;
    signed char f1;
    signed char f2;
    signed char f3;
    Vec3 pos;
    float f10;
    float f14;
    float f18;
    float f1c;
} PoseDef;

typedef struct {
    signed char f0;
    signed char f1;
    signed char f2;
    signed char f3;
    Vec3 pos;
    float f10;
    float f14;
    float f18;
    float f1c;
    short *link;
    short *order;
    int n;
    Vec3 *out;
    int *idx;
    Vec3 *cur;
    float *len;
    float *near;
} Pose;

extern Pose g_deform_poses[24];
extern Pose *g_deform_pose_by_side[2][2];
extern PoseDef *k_deform_defs_by_form[][2];

extern void math_vec3_sub(Vec3 *, Vec3 *, Vec3 *);
extern void math_vec3_add(Vec3 *, Vec3 *, Vec3 *);
extern float math_vec3_length(Vec3 *);
extern void math_vec3_mul_xyz(Vec3 *, float, float, float);
extern float math_sin_angle16(int);
extern void math_mat_get_translate(void *, Vec3 *);
extern void nlSelectMatrixStack(int);
extern void nlLoadMatrix(void *);
extern void nlInvertMatrix(void *);
extern void nlStoreMatrix(void *);
extern void nlPushMatrix(float *);
extern void nlPopMatrix(int);
extern void nlCalcPoint(Vec3 *, Vec3 *);
extern Joint *pl_get_part_by_type(Fighter *, int, int);

void pl_deform_find_neighbors(int *model, Pose *p)
{
    float w[4];
    Vec3 v;
    short a;
    short b;
    float best;
    float d;

    for (a = 0; a < p->n; a++) {
        best = 9999.0f;
        for (b = 0; b < p->n; b++) {
            if (a != b) {
                if (p->len[a] > p->len[b]) {
                    math_vec3_sub(&v, &p->out[b], &p->out[a]);
                    d = math_vec3_length(&v);
                    if (best > d) {
                        p->link[a] = b;
                        p->near[a] = d;
                        best = d;
                    }
                }
            }
        }
    }
}

int pl_deform_extract_vertices(Vec3 *out, int *idx, int *stream)
{
    int *base = stream;
    int count = 0;
    int i;
    int n;

    stream += 6;
    while (*stream != 0) {
        if (*stream < 0) {
            stream += 20;
        }
        if (*stream++ & 16) {
            n = *stream++;
        } else {
            n = *stream++ * 3;
        }
        for (i = 0; i < n; i++) {
            if (*stream & 1) {
                idx[count] = stream - base;
                out[count] = *(Vec3 *)stream;
                count++;
                stream += 8;
            } else {
                stream += 2;
            }
        }
    }
    return count;
}

void pl_deform_init_player(Fighter *pl)
{
    Vec3 v;
    Vec3 t;
    int i;
    int n;
    int a;
    int b;
    short s;
    PoseDef *def;
    Joint *part;
    Pose *p;

    for (i = 0; i < 2; i++) {
        def = k_deform_defs_by_form[pl->chara][i];
        if (def == 0) {
            g_deform_pose_count_by_side[pl->slot][i] = 0;
        } else {
            g_deform_pose_by_side[pl->slot][i] = &g_deform_poses[g_deform_pose_used];
            n = 0;
            while (def->f0 >= 0) {
                switch (def->f0) {
                case 0:
                    part = &pl->body[i][def->f1];
                    break;
                case 1:
                    part = &pl->face[i][def->f1];
                    break;
                case 2:
                    part = &pl->hand_r[i][def->f1];
                    break;
                case 3:
                    part = &pl->hand_l[i][def->f1];
                    break;
                case 4:
                    part = &pl->extra[i][def->f1];
                    break;
                }
                if (((int *)part->node) == 0) {
                    def++;
                    continue;
                }
                p = &g_deform_poses[g_deform_pose_used];
                p->out = &g_deform_vtx_out[g_deform_vtx_used];
                p->idx = &g_deform_vtx_index[g_deform_vtx_used];
                p->cur = &g_deform_vtx_cur[g_deform_vtx_used];
                p->link = &g_deform_vtx_link[g_deform_vtx_used];
                p->order = &g_deform_vtx_order[g_deform_vtx_used];
                p->len = &g_deform_vtx_len[g_deform_vtx_used];
                p->near = &g_deform_vtx_near_len[g_deform_vtx_used];
                p->f0 = def->f0;
                p->f1 = def->f1;
                p->f2 = def->f2;
                p->f3 = def->f3;
                p->pos = def->pos;
                p->f10 = def->f10;
                p->f18 = def->f14;
                p->f1c = def->f18;
                p->f14 = def->f1c;
                p->n = pl_deform_extract_vertices(p->out, p->idx, ((int *)part->node));
                for (a = 0; a < p->n; a++) {
                    v = g_deform_vtx_out[g_deform_vtx_used];
                    switch (p->f2) {
                    case 0:
                        g_deform_vtx_near_len[g_deform_vtx_used] = g_deform_vtx_len[g_deform_vtx_used] =
                            math_vec3_length(&v);
                        break;
                    case 1:
                        t = part->pos;
                        math_vec3_mul_xyz(&t, -1.0f, -1.0f, -1.0f);
                        math_vec3_sub(&v, &v, &t);
                        g_deform_vtx_near_len[g_deform_vtx_used] = g_deform_vtx_len[g_deform_vtx_used] =
                            math_vec3_length(&v);
                        break;
                    case 2:
                        t = p->pos;
                        math_vec3_sub(&v, &v, &t);
                        g_deform_vtx_near_len[g_deform_vtx_used] = g_deform_vtx_len[g_deform_vtx_used] =
                            math_vec3_length(&v);
                        break;
                    }
                    g_deform_vtx_link[g_deform_vtx_used] = -1;
                    p->order[a] = a;
                    g_deform_vtx_used++;
                }
                pl_deform_find_neighbors(((int *)part->node), p);
                for (a = 0; a < p->n - 1; a++) {
                    for (b = a + 1; b < p->n; b++) {
                        if (p->len[p->order[a]] > p->len[p->order[b]]) {
                            s = p->order[a];
                            p->order[a] = p->order[b];
                            p->order[b] = s;
                        }
                    }
                }
                def++;
                g_deform_pose_used++;
                n++;
            }
            g_deform_pose_count_by_side[pl->slot][i] = n;
        }
    }
}

void pl_deform_init_all(void)
{
    int i;
    Fighter *pl = g_players;

    g_deform_vtx_used = 0;
    g_deform_pose_used = 0;
    for (i = 2; i > 0; i--) {
        pl_deform_init_player(pl);
        pl++;
    }
}

void pl_deform_noop_hook(void)
{
}

void pl_deform_apply(Fighter *pl)
{
    float mat[16];
    Vec3 v;
    Vec3 w;
    int n;
    int *model;
    Pose *q;
    Pose *p;
    Pose *pp;
    int i;
    int j;
    int k;
    signed char side;
    int slot;
    int ang;
    Joint *part;
    Vec3 *cur;
    float *m;
    Vec3 *dst;
    Vec3 *src;
    float l;
    float s;
    float d;

    side = pl->slot;
    q = g_deform_pose_by_side[side][slot = pl->power_form];
    if (0U) {
        slot = 0;
    }
    n = g_deform_pose_count_by_side[side][slot];
    ang = g_frame_counter << 10;
    if (((signed char)pl->visible) == 0 || pl->state == 0) {
        if (0U) {
            pl = 0;
        }
        return;
    }
    nlSelectMatrixStack(1);
    for (i = 0, pp = q; i < n; i++, pp++) {
        if (0U) {
            n = i;
        }
        p = pp;
        if (0U) {
            pp = p;
        }
        switch (p->f0) {
        case 0:
            part = &pl->body[pl->power_form][p->f1];
            break;
        case 1:
            part = &pl->face[pl->power_form][p->f1];
            break;
        case 2:
            part = &pl->hand_r[pl->power_form][p->f1];
            break;
        case 3:
            part = &pl->hand_l[pl->power_form][p->f1];
            break;
        case 4:
            part = &pl->extra[pl->power_form][p->f1];
            break;
        }
        if (((int *)part->node) == 0)
            continue;
        if (pl->f7232 || g_pl_pose_adjust_off_a || g_pl_pose_adjust_off_b)
            continue;
        if (0U) {
        }
        model = (int *)part->node;
        m = (float *)pl_get_part_by_type(pl, part->parent_set, part->parent_index);
        nlLoadMatrix(part->m);
        nlInvertMatrix(0);
        nlStoreMatrix(mat);
        switch (p->f2) {
        case 0:
            break;
        case 1:
            math_mat_get_translate(m, &v);
            nlCalcPoint(&v, &w);
            break;
        case 2:
            w = p->pos;
            break;
        }
        nlLoadMatrix(part->m);
        for (j = 0; j < p->n; j++) {
            k = p->order[j];
            switch (p->f3) {
            case 1:
                if (p->out[k].y < p->f10) {
                    continue;
                }
                break;
            case 2:
                if (p->out[k].y > p->f10) {
                    continue;
                }
                break;
            case 3:
                if (p->f10 > p->len[k]) {
                    continue;
                }
                break;
            case 4:
                if (p->len[k] > p->f10) {
                    continue;
                }
                break;
            case 5:
                if (p->out[k].z > p->f10) {
                    continue;
                }
                break;
            case 6:
                if (p->out[k].z < p->f10) {
                    continue;
                }
                break;
            case 7:
                if (p->f10 > p->out[k].y - p->pos.y) {
                    continue;
                }
                break;
            case 8:
                if (p->out[k].y - p->pos.y > p->f10) {
                    continue;
                }
                break;
            case 9:
                if (p->f10 > p->len[k] || p->out[k].y > 1.0f) {
                    continue;
                }
                break;
            }
            cur = &p->cur[k];
            dst = (Vec3 *)&model[p->idx[k]];
            src = (Vec3 *)&model[p->idx[p->link[k]]];
            nlCalcPoint(&p->out[k], &v);
            if (pl->power_form != pl->f71f2) {
                *cur = v;
            }
            math_vec3_sub(&v, &v, cur);
            l = p->len[k];
            if (l != 0.0f) {
                s = 2.0f / (l * p->f18);
            } else {
                s = 1.0f;
            }
            if (s > 1.0f) {
                s = 1.0f;
            } else if (p->f14 > s) {
                s = p->f14;
            }
            math_vec3_mul_xyz(&v, s, s, s);
            math_vec3_add(cur, cur, &v);
            d = p->f1c;
            cur->x += math_sin_angle16(ang) * d * 0.29999998f;
            cur->y += math_sin_angle16(ang * 2) * d * 0.29999998f;
            cur->z += math_sin_angle16(ang * 3) * d * 0.29999998f;
            ang += 4004;
            nlPushMatrix(mat);
            nlCalcPoint(cur, dst);
            nlPopMatrix(1);
            if (!p->f2) {
                if (p->link[k] < 0) {
                    v = *dst;
                } else {
                    math_vec3_sub(&v, dst, src);
                }
            } else {
                if (p->link[k] < 0) {
                    math_vec3_sub(&v, dst, &w);
                } else {
                    math_vec3_sub(&v, dst, src);
                }
            }
            s = math_vec3_length(&v);
            if (s == 0.0f) {
                s = 9.9999999e-07f;
            }
            s = p->near[k] / s;
            math_vec3_mul_xyz(&v, s, s, s);
            if (!p->f2) {
                if (p->link[k] < 0) {
                    *dst = v;
                } else {
                    math_vec3_add(dst, src, &v);
                }
            } else {
                if (p->link[k] < 0) {
                    math_vec3_add(dst, &w, &v);
                } else {
                    math_vec3_add(dst, src, &v);
                }
            }
            nlCalcPoint(dst, cur);
            *(int *)dst = *(int *)dst | 1;
        }
    }
}
