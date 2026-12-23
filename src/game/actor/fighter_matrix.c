/* @unit 0c099c08-0c09a808 @data 0c150b60-0c150c5c -extra=a=400 -macsave=1 */

#include "game/globals.h"

typedef struct {
    float m[16];
} Matrix;


extern void nlSelectMatrixStack(int);
extern void nlUnitMatrix(void);
extern void nlTranslateV(Vec3 *);
extern void nlRotateAX(int);
extern void nlRotateAY(int);
extern void nlRotateAZ(int);
extern void nlScale(float, float, float);
extern void nlScaleV(Vec3 *);
extern void nlStoreMatrix(void *);
extern void nlLoadMatrix(void *);
extern void nlCalcVector(Vec3 *, Vec3 *);
extern void nlCalcPoint(Vec3 *, Vec3 *);
extern void nlInvertMatrix(void *);
extern void math_vec3_mul_xyz(Vec3 *, float, float, float);
extern float math_vec3_length(Vec3 *);
extern void math_vec3_sub(Vec3 *, Vec3 *, Vec3 *);
extern void math_mat_transform_point(Vec3 *, Joint *);
extern void math_vec3_normalize(Vec3 *);
extern void math_mat_get_translate(void *, Vec3 *);
extern float math_signed_sqrt(float);
extern int math_atan2_angle16(float, float);
extern int pl_motion_length(GameObject *);

void draw_set_euler_rotation(Rot3 *rot, Vec3 *pos);
void draw_apply_transform(Rot3 *rot, Vec3 *pos, Vec3 *scale);
void pl_aim_joint_at_target(Fighter *p);

void draw_set_euler_rotation(Rot3 *rot, Vec3 *pos)
{
    nlTranslateV(pos);
    nlRotateAZ(rot->z);
    nlRotateAY(rot->y);
    nlRotateAX(rot->x);
}

void draw_apply_transform(Rot3 *rot, Vec3 *pos, Vec3 *scale)
{
    nlTranslateV(pos);
    nlRotateAZ(rot->z);
    nlRotateAY(rot->y);
    nlRotateAX(rot->x);
    nlScaleV(scale);
}

void pl_build_model_matrix(register Fighter *p)
{
    static const int grp_order[5] = {0, 2, 3, 4, 1};
    Matrix base_mat;
    int idx[3];
    Vec3 tmp_pos;
    Vec3 in_vec;
    Vec3 out_vec;
    int count;
    Joint *node;
    int grp;

    nlSelectMatrixStack(1);
    nlUnitMatrix();
    draw_set_euler_rotation(&p->rot, &p->pos);
    nlScale(p->scale.x, p->scale.y, p->scale.z);
    nlStoreMatrix((Matrix *)p->mtx);
    nlTranslateV(&p->pose_offset);
    if (p->f71b4 != 0) {
        float r;
        tmp_pos = p->root_pos;
        r = g_model_scale_tab[p->opponent->chara][p->opponent->power_form];
        r /= g_model_scale_tab[p->chara][p->power_form];
        math_vec3_mul_xyz(&tmp_pos, r, r, r);
        draw_set_euler_rotation(&p->root_rot, &tmp_pos);
    } else {
        draw_set_euler_rotation(&p->root_rot, &p->root_pos);
    }
    nlStoreMatrix(&base_mat);

    for (idx[0] = 0; idx[0] < 5; idx[0]++) {
        grp = grp_order[idx[0]];
        switch (grp) {
        case 0:
            node = &p->body[p->power_form][0];
            count = p->nbody[p->power_form];
            break;
        case 1:
            node = &p->face[p->power_form][0];
            count = p->nface[p->power_form];
            break;
        case 2:
            node = &p->hand_r[p->power_form][p->effect_flag_a];
            count = 1;
            break;
        case 3:
            node = &p->hand_l[p->power_form][p->effect_flag_b];
            count = 1;
            break;
        case 4:
            node = &p->extra[p->power_form][p->effect_flag_c];
            count = 1;
            break;
        }
        for (idx[1] = 0; idx[1] < count; node++, idx[1]++) {
            if (grp == 0 && idx[1] == 4) {
                if (!p->aim_timer_on) {
                    pl_aim_joint_at_target(p);
                } else {
                    if (node->hidden == 0) {
                        switch (node->parent_set) {
                        case 0:
                            nlLoadMatrix(&p->body[p->power_form][node->parent_index]);
                            break;
                        case 1:
                            nlLoadMatrix(&p->face[p->power_form][node->parent_index]);
                            break;
                        case 2:
                            nlLoadMatrix(&p->hand_r[p->power_form][node->parent_index]);
                            break;
                        case 3:
                            nlLoadMatrix(&p->hand_l[p->power_form][node->parent_index]);
                            break;
                        case 4:
                            nlLoadMatrix(&p->extra[p->power_form][node->parent_index]);
                            break;
                        default:
                            nlLoadMatrix(&base_mat);
                            break;
                        }
                        draw_apply_transform(&node->rot, &node->pos, &node->scale);
                        nlStoreMatrix(node);
                    }
                    if (p->aim_timer > 0) {
                        p->aim_timer--;
                        if (p->aim_timer <= 0) {
                            p->aim_timer_on = 0;
                        }
                    }
                }
            } else {
                if (node->hidden == 0) {
                    switch (node->parent_set) {
                    case 0:
                        nlLoadMatrix(&p->body[p->power_form][node->parent_index]);
                        break;
                    case 1:
                        nlLoadMatrix(&p->face[p->power_form][node->parent_index]);
                        break;
                    case 2:
                        nlLoadMatrix(&p->hand_r[p->power_form][node->parent_index]);
                        break;
                    case 3:
                        nlLoadMatrix(&p->hand_l[p->power_form][node->parent_index]);
                        break;
                    case 4:
                        nlLoadMatrix(&p->extra[p->power_form][node->parent_index]);
                        break;
                    default:
                        nlLoadMatrix(&base_mat);
                        break;
                    }
                    if (p->chara == 3 && p->power_form) {
                        float sv = g_model_scale_tab[3][p->power_form];
                        float sx, sy, sz;
                        nlTranslateV(&node->pos);
                        in_vec.x = 1.0f;
                        in_vec.y = 0.0f;
                        in_vec.z = 0.0f;
                        nlCalcVector(&in_vec, &out_vec);
                        sx = math_vec3_length(&out_vec);
                        if (sx == 0.0f)
                            sx = 0.000001f;
                        sx = sv / sx;
                        in_vec.x = 0.0f;
                        in_vec.y = 1.0f;
                        in_vec.z = 0.0f;
                        nlCalcVector(&in_vec, &out_vec);
                        sy = math_vec3_length(&out_vec);
                        if (sy == 0.0f)
                            sy = 0.000001f;
                        sy = sv / sy;
                        in_vec.x = 0.0f;
                        in_vec.y = 0.0f;
                        in_vec.z = 1.0f;
                        nlCalcVector(&in_vec, &out_vec);
                        sz = math_vec3_length(&out_vec);
                        if (sz == 0.0f)
                            sz = 0.000001f;
                        sz = sv / sz;
                        nlScale(sx, sy, sz);
                        nlRotateAZ(node->rot.z);
                        nlRotateAY(node->rot.y);
                        nlRotateAX(node->rot.x);
                        nlScaleV(&node->scale);
                    } else {
                        draw_apply_transform(&node->rot, &node->pos, &node->scale);
                    }
                    nlStoreMatrix(node);
                }
            }
        }
    }
}

void pl_aim_joint_at_target(register Fighter *p)
{
    Fighter *target = p->opponent;
    Vec3 tgt_vec = {0.0f, 0.0f, 0.0f};
    Vec3 aim_vec = {0.0f, 0.0f, 100.0f};
    Vec3 tmp_vec;
    Matrix mat_b;
    Matrix mat_a;
    Rot3 cam_ang;
    Rot3 tgt_ang;
    Joint *chest = &p->body[p->power_form][3];
    register Joint *head = &p->body[p->power_form][4];
    int limit_tbl[13][4] = {
        {12743, 52792, 4551, 51882}, {12743, 52792, 4551, 51882}, {16384, 52792, 4551, 51882},
        {12743, 52792, 4551, 51882}, {12743, 52792, 4551, 51882}, {12743, 52792, 4551, 51882},
        {12743, 52792, 4551, 51882}, {12743, 52792, 4551, 51882}, {12743, 52792, 4551, 51882},
        {12743, 52792, 4551, 51882}, {12743, 52792, 4551, 51882}, {12743, 52792, 4551, 51882},
        {12743, 52792, 4551, 51882}};

    g_pl_aimed_head_rot[p->slot] = head->rot;
    nlLoadMatrix(chest);
    tmp_vec.x = 0.0f;
    tmp_vec.y = 0.0f;
    tmp_vec.z = 0.0f;
    nlCalcPoint(&tmp_vec, &tgt_vec);
    tmp_vec.x = 0.0f;
    tmp_vec.y = 0.0f;
    tmp_vec.z = 100.0f;
    nlCalcPoint(&tmp_vec, &aim_vec);
    math_vec3_sub(&tmp_vec, &aim_vec, &tgt_vec);
    cam_ang.x = math_atan2_angle16(tmp_vec.y,
                                   math_signed_sqrt(tmp_vec.x * tmp_vec.x + tmp_vec.z * tmp_vec.z));
    nlLoadMatrix(chest);
    nlTranslateV(&head->pos);
    nlRotateAX(cam_ang.x);
    nlScaleV(&head->scale);
    nlStoreMatrix(&mat_a);
    if (!p->f7232 && !g_pl_pose_adjust_off_a && !g_pl_pose_adjust_off_b && !g_pl_head_aim_off) {
        nlInvertMatrix(0);
        nlStoreMatrix(&mat_b);
        aim_vec.y = 0.0f;
        aim_vec.x = 0.0f;
        aim_vec.z = 100.0f;
        math_mat_transform_point(&aim_vec, head);
        math_mat_transform_point(&aim_vec, (Joint *)&mat_b);
        math_vec3_normalize(&aim_vec);
        cam_ang.y = -math_atan2_angle16(-aim_vec.x, aim_vec.z) + 0x10000;
        cam_ang.x = math_atan2_angle16(
            -aim_vec.y, math_signed_sqrt(aim_vec.x * aim_vec.x + aim_vec.z * aim_vec.z));
        if (cam_ang.x & 0x8000) {
            cam_ang.x |= 0xFFFF0000;
        } else {
            cam_ang.x &= 0x7FFF;
        }
        if (cam_ang.y & 0x8000) {
            cam_ang.y |= 0xFFFF0000;
        } else {
            cam_ang.y &= 0x7FFF;
        }
        math_mat_get_translate(&target->body[target->f71f2][3], &tgt_vec);
        tgt_vec.y -= 20.0f;
        math_mat_transform_point(&tgt_vec, (Joint *)&mat_b);
        math_vec3_normalize(&tgt_vec);
        tgt_ang.y = -math_atan2_angle16(-tgt_vec.x, tgt_vec.z) + 0x10000;
        tgt_ang.x = math_atan2_angle16(
            -tgt_vec.y, math_signed_sqrt(tgt_vec.x * tgt_vec.x + tgt_vec.z * tgt_vec.z));
        if (tgt_ang.x & 0x8000) {
            tgt_ang.x |= 0xFFFF0000;
        } else {
            tgt_ang.x &= 0x7FFF;
        }
        if (tgt_ang.y & 0x8000) {
            tgt_ang.y |= 0xFFFF0000;
        } else {
            tgt_ang.y &= 0x7FFF;
        }
        tgt_ang.x -= cam_ang.x;
        tgt_ang.y -= cam_ang.y;
        if (tgt_ang.x < -1092) {
            tgt_ang.x = -1092;
        } else if (tgt_ang.x > 1092) {
            tgt_ang.x = 1092;
        }
        if (tgt_ang.y < -1092) {
            tgt_ang.y = -1092;
        } else if (tgt_ang.y > 1092) {
            tgt_ang.y = 1092;
        }
        head->rot.y = (unsigned short)(cam_ang.y + tgt_ang.y);
        head->rot.x = (unsigned short)(cam_ang.x + tgt_ang.x);
        head->rot.z = 0;
        if (tgt_ang.y >= 0) {
            if (head->rot.y > limit_tbl[p->chara][0] && head->rot.y < 0x8000) {
                head->rot.y = limit_tbl[p->chara][0];
            } else if (head->rot.y < limit_tbl[p->chara][1] && head->rot.y > 0x8000) {
                head->rot.y = limit_tbl[p->chara][1];
            }
        } else {
            if (head->rot.y < limit_tbl[p->chara][1] && head->rot.y > 0x8000) {
                head->rot.y = limit_tbl[p->chara][1];
            } else if (head->rot.y > limit_tbl[p->chara][0] && head->rot.y < 0x8000) {
                head->rot.y = limit_tbl[p->chara][0];
            }
        }
        if (tgt_ang.x >= 0) {
            if (head->rot.x > limit_tbl[p->chara][2] && head->rot.x < 0x8000) {
                head->rot.x = limit_tbl[p->chara][2];
            } else if (head->rot.x < limit_tbl[p->chara][3] && head->rot.x > 0x8000) {
                head->rot.x = limit_tbl[p->chara][3];
            }
        } else {
            if (head->rot.x < limit_tbl[p->chara][3] && head->rot.x > 0x8000) {
                head->rot.x = limit_tbl[p->chara][3];
            } else if (head->rot.x > limit_tbl[p->chara][2] && head->rot.x < 0x8000) {
                head->rot.x = limit_tbl[p->chara][2];
            }
        }
    }
    nlLoadMatrix(&mat_a);
    nlRotateAY(head->rot.y);
    nlRotateAX(head->rot.x);
    nlStoreMatrix(head);
}

void pl_timer_disable(Fighter *p)
{
    p->aim_timer_on = 0;
}

void pl_timer_arm_forever(Fighter *p)
{
    p->aim_timer_on = 1;
    p->aim_timer = -1;
}

void pl_timer_arm_motion_end(Fighter *p, short offset)
{
    int n;

    p->aim_timer_on = 1;
    n = pl_motion_length((GameObject *)p);
    p->aim_timer = n - offset;
}
