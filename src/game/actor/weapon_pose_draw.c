/* @unit 0c059c44-0c05a6e8 -macsave=1 -extra=a=400 */
/* Models that bend: the vertices of some parts are copied, joined with those of their neighbours and written back
   each frame. */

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

/* Finds the neighbour vertices of a deformed model part */
void pl_deform_find_neighbors(int *model, Pose *pose)
{
    float unused[4];
    Vec3 diff;
    short vtx;
    short other;
    float best;
    float dist;

    for (vtx = 0; vtx < pose->n; vtx++) {
        best = 9999.0f;
        for (other = 0; other < pose->n; other++) {
            if (vtx != other) {
                if (pose->len[vtx] > pose->len[other]) {
                    math_vec3_sub(&diff, &pose->out[other], &pose->out[vtx]);
                    dist = math_vec3_length(&diff);
                    if (best > dist) {
                        pose->link[vtx] = other;
                        pose->near[vtx] = dist;
                        best = dist;
                    }
                }
            }
        }
    }
}

/* Copies the vertices of a model part to the deform buffer */
int pl_deform_extract_vertices(Vec3 *out, int *idx, int *stream)
{
    int *base = stream;
    int count = 0;
    int i;
    int strip_count;

    stream += 6;
    while (*stream != 0) {
        if (*stream < 0) {
            stream += 20;
        }
        if (*stream++ & 16) {
            strip_count = *stream++;
        } else {
            strip_count = *stream++ * 3;
        }
        for (i = 0; i < strip_count; i++) {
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

/* Sets up the deform buffers of a fighter */
void pl_deform_init_player(Fighter *fighter)
{
    Vec3 vertex;
    Vec3 origin;
    int i;
    int count;
    int first;
    int second;
    short swap;
    PoseDef *def;
    Joint *part;
    Pose *pose;

    for (i = 0; i < 2; i++) {
        def = k_deform_defs_by_form[fighter->chara][i];
        if (def == 0) {
            g_deform_pose_count_by_side[fighter->slot][i] = 0;
        } else {
            g_deform_pose_by_side[fighter->slot][i] = &g_deform_poses[g_deform_pose_used];
            count = 0;
            while (def->f0 >= 0) {
                switch (def->f0) {
                case 0:
                    part = &fighter->body[i][def->f1];
                    break;
                case 1:
                    part = &fighter->face[i][def->f1];
                    break;
                case 2:
                    part = &fighter->hand_r[i][def->f1];
                    break;
                case 3:
                    part = &fighter->hand_l[i][def->f1];
                    break;
                case 4:
                    part = &fighter->extra[i][def->f1];
                    break;
                }
                if (((int *)part->node) == 0) {
                    def++;
                    continue;
                }
                pose = &g_deform_poses[g_deform_pose_used];
                pose->out = &g_deform_vtx_out[g_deform_vtx_used];
                pose->idx = &g_deform_vtx_index[g_deform_vtx_used];
                pose->cur = &g_deform_vtx_cur[g_deform_vtx_used];
                pose->link = &g_deform_vtx_link[g_deform_vtx_used];
                pose->order = &g_deform_vtx_order[g_deform_vtx_used];
                pose->len = &g_deform_vtx_len[g_deform_vtx_used];
                pose->near = &g_deform_vtx_near_len[g_deform_vtx_used];
                pose->f0 = def->f0;
                pose->f1 = def->f1;
                pose->f2 = def->f2;
                pose->f3 = def->f3;
                pose->pos = def->pos;
                pose->f10 = def->f10;
                pose->f18 = def->f14;
                pose->f1c = def->f18;
                pose->f14 = def->f1c;
                pose->n = pl_deform_extract_vertices(pose->out, pose->idx, ((int *)part->node));
                for (first = 0; first < pose->n; first++) {
                    vertex = g_deform_vtx_out[g_deform_vtx_used];
                    switch (pose->f2) {
                    case 0:
                        g_deform_vtx_near_len[g_deform_vtx_used] =
                            g_deform_vtx_len[g_deform_vtx_used] = math_vec3_length(&vertex);
                        break;
                    case 1:
                        origin = part->pos;
                        math_vec3_mul_xyz(&origin, -1.0f, -1.0f, -1.0f);
                        math_vec3_sub(&vertex, &vertex, &origin);
                        g_deform_vtx_near_len[g_deform_vtx_used] =
                            g_deform_vtx_len[g_deform_vtx_used] = math_vec3_length(&vertex);
                        break;
                    case 2:
                        origin = pose->pos;
                        math_vec3_sub(&vertex, &vertex, &origin);
                        g_deform_vtx_near_len[g_deform_vtx_used] =
                            g_deform_vtx_len[g_deform_vtx_used] = math_vec3_length(&vertex);
                        break;
                    }
                    g_deform_vtx_link[g_deform_vtx_used] = -1;
                    pose->order[first] = first;
                    g_deform_vtx_used++;
                }
                pl_deform_find_neighbors(((int *)part->node), pose);
                for (first = 0; first < pose->n - 1; first++) {
                    for (second = first + 1; second < pose->n; second++) {
                        if (pose->len[pose->order[first]] > pose->len[pose->order[second]]) {
                            swap = pose->order[first];
                            pose->order[first] = pose->order[second];
                            pose->order[second] = swap;
                        }
                    }
                }
                def++;
                g_deform_pose_used++;
                count++;
            }
            g_deform_pose_count_by_side[fighter->slot][i] = count;
        }
    }
}

/* Sets up the deform buffers of both fighters */
void pl_deform_init_all(void)
{
    int i;
    Fighter *fighter = g_players;

    g_deform_vtx_used = 0;
    g_deform_pose_used = 0;
    for (i = 2; i > 0; i--) {
        pl_deform_init_player(fighter);
        fighter++;
    }
}

/* Left empty. */
void pl_deform_noop_hook(void)
{
}

/* Writes the deformed vertices back to the model */
void pl_deform_apply(Fighter *fighter)
{
    float mat[16];
    Vec3 vec;
    Vec3 origin;
    int count;
    int *model;
    Pose *poses;
    Pose *pose;
    Pose *next_pose;
    int i;
    int j;
    int k;
    signed char side;
    int slot;
    int angle;
    Joint *part;
    Vec3 *cur;
    float *parent_mtx;
    Vec3 *dst;
    Vec3 *src;
    float length;
    float ratio;
    float sway;

    side = fighter->slot;
    poses = g_deform_pose_by_side[side][slot = fighter->power_form];
    if (0U) { /* no effect: steers SHC's registers */
        slot = 0;
    }
    count = g_deform_pose_count_by_side[side][slot];
    angle = g_frame_counter << 10;
    if (((signed char)fighter->visible) == 0 || fighter->state == 0) {
        if (0U) { /* no effect: steers SHC's registers */
            fighter = 0;
        }
        return;
    }
    nlSelectMatrixStack(1);
    for (i = 0, next_pose = poses; i < count; i++, next_pose++) {
        if (0U) { /* no effect: steers SHC's registers */
            count = i;
        }
        pose = next_pose;
        if (0U) { /* no effect: steers SHC's registers */
            next_pose = pose;
        }
        switch (pose->f0) {
        case 0:
            part = &fighter->body[fighter->power_form][pose->f1];
            break;
        case 1:
            part = &fighter->face[fighter->power_form][pose->f1];
            break;
        case 2:
            part = &fighter->hand_r[fighter->power_form][pose->f1];
            break;
        case 3:
            part = &fighter->hand_l[fighter->power_form][pose->f1];
            break;
        case 4:
            part = &fighter->extra[fighter->power_form][pose->f1];
            break;
        }
        if (((int *)part->node) == 0)
            continue;
        if (fighter->world_freeze || g_pl_pose_adjust_off_a || g_pl_pose_adjust_off_b)
            continue;
        if (0U) { /* no effect: steers SHC's registers */
        }
        model = (int *)part->node;
        parent_mtx = (float *)pl_get_part_by_type(fighter, part->parent_set, part->parent_index);
        nlLoadMatrix(part->m);
        nlInvertMatrix(0);
        nlStoreMatrix(mat);
        switch (pose->f2) {
        case 0:
            break;
        case 1:
            math_mat_get_translate(parent_mtx, &vec);
            nlCalcPoint(&vec, &origin);
            break;
        case 2:
            origin = pose->pos;
            break;
        }
        nlLoadMatrix(part->m);
        for (j = 0; j < pose->n; j++) {
            k = pose->order[j];
            switch (pose->f3) {
            case 1:
                if (pose->out[k].y < pose->f10) {
                    continue;
                }
                break;
            case 2:
                if (pose->out[k].y > pose->f10) {
                    continue;
                }
                break;
            case 3:
                if (pose->f10 > pose->len[k]) {
                    continue;
                }
                break;
            case 4:
                if (pose->len[k] > pose->f10) {
                    continue;
                }
                break;
            case 5:
                if (pose->out[k].z > pose->f10) {
                    continue;
                }
                break;
            case 6:
                if (pose->out[k].z < pose->f10) {
                    continue;
                }
                break;
            case 7:
                if (pose->f10 > pose->out[k].y - pose->pos.y) {
                    continue;
                }
                break;
            case 8:
                if (pose->out[k].y - pose->pos.y > pose->f10) {
                    continue;
                }
                break;
            case 9:
                if (pose->f10 > pose->len[k] || pose->out[k].y > 1.0f) {
                    continue;
                }
                break;
            }
            cur = &pose->cur[k];
            dst = (Vec3 *)&model[pose->idx[k]];
            src = (Vec3 *)&model[pose->idx[pose->link[k]]];
            nlCalcPoint(&pose->out[k], &vec);
            if (fighter->power_form != fighter->model_form) {
                *cur = vec;
            }
            math_vec3_sub(&vec, &vec, cur);
            length = pose->len[k];
            if (length != 0.0f) {
                ratio = 2.0f / (length * pose->f18);
            } else {
                ratio = 1.0f;
            }
            if (ratio > 1.0f) {
                ratio = 1.0f;
            } else if (pose->f14 > ratio) {
                ratio = pose->f14;
            }
            math_vec3_mul_xyz(&vec, ratio, ratio, ratio);
            math_vec3_add(cur, cur, &vec);
            sway = pose->f1c;
            cur->x += math_sin_angle16(angle) * sway * 0.29999998f;
            cur->y += math_sin_angle16(angle * 2) * sway * 0.29999998f;
            cur->z += math_sin_angle16(angle * 3) * sway * 0.29999998f;
            angle += 4004;
            nlPushMatrix(mat);
            nlCalcPoint(cur, dst);
            nlPopMatrix(1);
            if (!pose->f2) {
                if (pose->link[k] < 0) {
                    vec = *dst;
                } else {
                    math_vec3_sub(&vec, dst, src);
                }
            } else {
                if (pose->link[k] < 0) {
                    math_vec3_sub(&vec, dst, &origin);
                } else {
                    math_vec3_sub(&vec, dst, src);
                }
            }
            ratio = math_vec3_length(&vec);
            if (ratio == 0.0f) {
                ratio = 9.9999999e-07f;
            }
            ratio = pose->near[k] / ratio;
            math_vec3_mul_xyz(&vec, ratio, ratio, ratio);
            if (!pose->f2) {
                if (pose->link[k] < 0) {
                    *dst = vec;
                } else {
                    math_vec3_add(dst, src, &vec);
                }
            } else {
                if (pose->link[k] < 0) {
                    math_vec3_add(dst, &origin, &vec);
                } else {
                    math_vec3_add(dst, src, &vec);
                }
            }
            nlCalcPoint(dst, cur);
            *(int *)dst = *(int *)dst | 1;
        }
    }
}
