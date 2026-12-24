/* @unit 0c099c08-0c09a808 @data 0c150b60-0c150c5c -extra=a=400 -macsave=1 */
/* Matrices of a fighter model and the head that follows the opponent. */

#include "game/globals.h"
#include "../include/ps1_constants.h"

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

/* Moves the current matrix to `pos` and turns it by Z, Y and X. */
void draw_set_euler_rotation(Rot3 *rot, Vec3 *pos)
{
    nlTranslateV(pos);
    nlRotateAZ(rot->z);
    nlRotateAY(rot->y);
    nlRotateAX(rot->x);
}

/* Applies translation, rotation and scale to the current matrix */
void draw_apply_transform(Rot3 *rot, Vec3 *pos, Vec3 *scale)
{
    nlTranslateV(pos);
    nlRotateAZ(rot->z);
    nlRotateAY(rot->y);
    nlRotateAX(rot->x);
    nlScaleV(scale);
}

/* Builds the matrices of all parts, group by group: body, right hand, left hand, extra part, face. A part starts
   from the matrix of its parent, which is always built before it. Of hands and extra only the model that is shown
   (effect_flag_a, b and c) is built. The head turns to the opponent unless the aim timer is on. While a motion of
   the thrower is played (use_owner_motion) the position is scaled to the size of that model. Jack's power form stretches
   single limbs, so each part first takes the scale of its parent out again. */
void pl_build_model_matrix(register Fighter *fighter)
{
    static const int grp_order[5] = {0, 2, 3, 4, 1};
    Matrix base_mat;
    int idx[3];
    Vec3 tmp_pos;
    Vec3 in_vec;
    Vec3 out_vec;
    int count;
    Joint *node;
    int group;

    nlSelectMatrixStack(1);
    nlUnitMatrix();
    draw_set_euler_rotation(&fighter->rot, &fighter->pos);
    nlScale(fighter->scale.x, fighter->scale.y, fighter->scale.z);
    nlStoreMatrix((Matrix *)fighter->mtx);
    nlTranslateV(&fighter->pose_offset);
    if (fighter->use_owner_motion != 0) {
        float scale_ratio;
        tmp_pos = fighter->root_pos;
        scale_ratio = g_model_scale_tab[fighter->opponent->chara][fighter->opponent->power_form];
        scale_ratio /= g_model_scale_tab[fighter->chara][fighter->power_form];
        math_vec3_mul_xyz(&tmp_pos, scale_ratio, scale_ratio, scale_ratio);
        draw_set_euler_rotation(&fighter->root_rot, &tmp_pos);
    } else {
        draw_set_euler_rotation(&fighter->root_rot, &fighter->root_pos);
    }
    nlStoreMatrix(&base_mat);

    for (idx[0] = 0; idx[0] < 5; idx[0]++) {
        group = grp_order[idx[0]];
        switch (group) {
        case 0:
            node = &fighter->body[fighter->power_form][0];
            count = fighter->nbody[fighter->power_form];
            break;
        case 1:
            node = &fighter->face[fighter->power_form][0];
            count = fighter->nface[fighter->power_form];
            break;
        case 2:
            node = &fighter->hand_r[fighter->power_form][fighter->effect_flag_a];
            count = 1;
            break;
        case 3:
            node = &fighter->hand_l[fighter->power_form][fighter->effect_flag_b];
            count = 1;
            break;
        case 4:
            node = &fighter->extra[fighter->power_form][fighter->effect_flag_c];
            count = 1;
            break;
        }
        for (idx[1] = 0; idx[1] < count; node++, idx[1]++) {
            if (group == 0 && idx[1] == 4) {
                if (!fighter->aim_timer_on) {
                    pl_aim_joint_at_target(fighter);
                } else {
                    if (node->hidden == 0) {
                        switch (node->parent_set) {
                        case 0:
                            nlLoadMatrix(&fighter->body[fighter->power_form][node->parent_index]);
                            break;
                        case 1:
                            nlLoadMatrix(&fighter->face[fighter->power_form][node->parent_index]);
                            break;
                        case 2:
                            nlLoadMatrix(&fighter->hand_r[fighter->power_form][node->parent_index]);
                            break;
                        case 3:
                            nlLoadMatrix(&fighter->hand_l[fighter->power_form][node->parent_index]);
                            break;
                        case 4:
                            nlLoadMatrix(&fighter->extra[fighter->power_form][node->parent_index]);
                            break;
                        default:
                            nlLoadMatrix(&base_mat);
                            break;
                        }
                        draw_apply_transform(&node->rot, &node->pos, &node->scale);
                        nlStoreMatrix(node);
                    }
                    if (fighter->aim_timer > 0) {
                        fighter->aim_timer--;
                        if (fighter->aim_timer <= 0) {
                            fighter->aim_timer_on = 0;
                        }
                    }
                }
            } else {
                if (node->hidden == 0) {
                    switch (node->parent_set) {
                    case 0:
                        nlLoadMatrix(&fighter->body[fighter->power_form][node->parent_index]);
                        break;
                    case 1:
                        nlLoadMatrix(&fighter->face[fighter->power_form][node->parent_index]);
                        break;
                    case 2:
                        nlLoadMatrix(&fighter->hand_r[fighter->power_form][node->parent_index]);
                        break;
                    case 3:
                        nlLoadMatrix(&fighter->hand_l[fighter->power_form][node->parent_index]);
                        break;
                    case 4:
                        nlLoadMatrix(&fighter->extra[fighter->power_form][node->parent_index]);
                        break;
                    default:
                        nlLoadMatrix(&base_mat);
                        break;
                    }
                    if (fighter->chara == CHARA_JACK && fighter->power_form) {
                        float root_scale = g_model_scale_tab[3][fighter->power_form];
                        float scale_x, scale_y, scale_z;
                        nlTranslateV(&node->pos);
                        in_vec.x = 1.0f;
                        in_vec.y = 0.0f;
                        in_vec.z = 0.0f;
                        nlCalcVector(&in_vec, &out_vec);
                        scale_x = math_vec3_length(&out_vec);
                        if (scale_x == 0.0f)
                            scale_x = 0.000001f;
                        scale_x = root_scale / scale_x;
                        in_vec.x = 0.0f;
                        in_vec.y = 1.0f;
                        in_vec.z = 0.0f;
                        nlCalcVector(&in_vec, &out_vec);
                        scale_y = math_vec3_length(&out_vec);
                        if (scale_y == 0.0f)
                            scale_y = 0.000001f;
                        scale_y = root_scale / scale_y;
                        in_vec.x = 0.0f;
                        in_vec.y = 0.0f;
                        in_vec.z = 1.0f;
                        nlCalcVector(&in_vec, &out_vec);
                        scale_z = math_vec3_length(&out_vec);
                        if (scale_z == 0.0f)
                            scale_z = 0.000001f;
                        scale_z = root_scale / scale_z;
                        nlScale(scale_x, scale_y, scale_z);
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

/* Turns the head toward the chest of the opponent. It works in the space of the chest: takes the direction in
   which the head looks and the one to the target, moves by at most 6 degrees a frame, and stops at the limits for
   the neck (left, right, down, up; one row per character). During a power change and in the debug modes the head
   only keeps its angle. */
void pl_aim_joint_at_target(register Fighter *fighter)
{
    Fighter *target = fighter->opponent;
    Vec3 tgt_vec = {0.0f, 0.0f, 0.0f};
    Vec3 aim_vec = {0.0f, 0.0f, 100.0f};
    Vec3 tmp_vec;
    Matrix mat_b;
    Matrix mat_a;
    Rot3 cam_ang;
    Rot3 tgt_ang;
    Joint *chest = &fighter->body[fighter->power_form][3];
    register Joint *head = &fighter->body[fighter->power_form][4];
    int limit_tbl[13][4] = {
        {12743, 52792, 4551, 51882}, {12743, 52792, 4551, 51882}, {16384, 52792, 4551, 51882},
        {12743, 52792, 4551, 51882}, {12743, 52792, 4551, 51882}, {12743, 52792, 4551, 51882},
        {12743, 52792, 4551, 51882}, {12743, 52792, 4551, 51882}, {12743, 52792, 4551, 51882},
        {12743, 52792, 4551, 51882}, {12743, 52792, 4551, 51882}, {12743, 52792, 4551, 51882},
        {12743, 52792, 4551, 51882}};

    g_pl_aimed_head_rot[fighter->slot] = head->rot;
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
    if (!fighter->world_freeze && !g_pl_pose_adjust_off_a && !g_pl_pose_adjust_off_b &&
        !g_pl_head_aim_off) {
        nlInvertMatrix(0);
        nlStoreMatrix(&mat_b);
        aim_vec.y = 0.0f;
        aim_vec.x = 0.0f;
        aim_vec.z = 100.0f;
        math_mat_transform_point(&aim_vec, head);
        math_mat_transform_point(&aim_vec, (Joint *)&mat_b);
        math_vec3_normalize(&aim_vec);
        cam_ang.y = -math_atan2_angle16(-aim_vec.x, aim_vec.z) + ANGLE_360;
        cam_ang.x = math_atan2_angle16(
            -aim_vec.y, math_signed_sqrt(aim_vec.x * aim_vec.x + aim_vec.z * aim_vec.z));
        if (cam_ang.x & ANGLE_SIGN) {
            cam_ang.x |= ANGLE_SIGN_EXT;
        } else {
            cam_ang.x &= 0x7FFF;
        }
        if (cam_ang.y & ANGLE_SIGN) {
            cam_ang.y |= ANGLE_SIGN_EXT;
        } else {
            cam_ang.y &= 0x7FFF;
        }
        math_mat_get_translate(&target->body[target->model_form][3], &tgt_vec);
        tgt_vec.y -= 20.0f;
        math_mat_transform_point(&tgt_vec, (Joint *)&mat_b);
        math_vec3_normalize(&tgt_vec);
        tgt_ang.y = -math_atan2_angle16(-tgt_vec.x, tgt_vec.z) + ANGLE_360;
        tgt_ang.x = math_atan2_angle16(
            -tgt_vec.y, math_signed_sqrt(tgt_vec.x * tgt_vec.x + tgt_vec.z * tgt_vec.z));
        if (tgt_ang.x & ANGLE_SIGN) {
            tgt_ang.x |= ANGLE_SIGN_EXT;
        } else {
            tgt_ang.x &= 0x7FFF;
        }
        if (tgt_ang.y & ANGLE_SIGN) {
            tgt_ang.y |= ANGLE_SIGN_EXT;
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
            if (head->rot.y > limit_tbl[fighter->chara][0] && head->rot.y < ANGLE_180) {
                head->rot.y = limit_tbl[fighter->chara][0];
            } else if (head->rot.y < limit_tbl[fighter->chara][1] && head->rot.y > ANGLE_180) {
                head->rot.y = limit_tbl[fighter->chara][1];
            }
        } else {
            if (head->rot.y < limit_tbl[fighter->chara][1] && head->rot.y > ANGLE_180) {
                head->rot.y = limit_tbl[fighter->chara][1];
            } else if (head->rot.y > limit_tbl[fighter->chara][0] && head->rot.y < ANGLE_180) {
                head->rot.y = limit_tbl[fighter->chara][0];
            }
        }
        if (tgt_ang.x >= 0) {
            if (head->rot.x > limit_tbl[fighter->chara][2] && head->rot.x < ANGLE_180) {
                head->rot.x = limit_tbl[fighter->chara][2];
            } else if (head->rot.x < limit_tbl[fighter->chara][3] && head->rot.x > ANGLE_180) {
                head->rot.x = limit_tbl[fighter->chara][3];
            }
        } else {
            if (head->rot.x < limit_tbl[fighter->chara][3] && head->rot.x > ANGLE_180) {
                head->rot.x = limit_tbl[fighter->chara][3];
            } else if (head->rot.x > limit_tbl[fighter->chara][2] && head->rot.x < ANGLE_180) {
                head->rot.x = limit_tbl[fighter->chara][2];
            }
        }
    }
    nlLoadMatrix(&mat_a);
    nlRotateAY(head->rot.y);
    nlRotateAX(head->rot.x);
    nlStoreMatrix(head);
}

/* Lets the head follow the opponent. */
void pl_timer_disable(Fighter *fighter)
{
    fighter->aim_timer_on = 0;
}

/* The motion moves the head, until something else is set. */
void pl_timer_arm_forever(Fighter *fighter)
{
    fighter->aim_timer_on = 1;
    fighter->aim_timer = -1;
}

/* The motion moves the head until `offset` frames before its end. */
void pl_timer_arm_motion_end(Fighter *fighter, short offset)
{
    int length;

    fighter->aim_timer_on = 1;
    length = pl_motion_length((GameObject *)fighter);
    fighter->aim_timer = length - offset;
}
