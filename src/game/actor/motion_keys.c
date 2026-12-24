/* @unit 0c09b0f8-0c09b7a4 -extra=a=400 -macsave=1 */
/* Poses from motion keys. A key holds the root and 19 joints as big-endian 16-bit numbers: angles in the same
   units as elsewhere, positions in 1/16. */
#include "game/globals.h"
#include "../include/ps1_constants.h"

extern void math_vec3i_add(Rot3 *d, Rot3 *a, Rot3 *b);
extern void math_vec3_add(Vec3 *d, Vec3 *a, Vec3 *b);
extern void math_vec3_sub(Vec3 *d, Vec3 *a, Vec3 *b);
void mot_read_vec3_scaled(int *out, short **src);
void mot_read_vec3_float(float *out, short **src);
void math_angle3_delta_scaled(Rot3 *out, Rot3 *a, Rot3 *b, float s);
void math_vec3_sub_scaled(float *d, float *b, float *c, float s);

/* Sets the pose of the frame. First it goes from the last key to the current one by the frames that have passed.
   Then it blends from the pose on the screen to that result, motion_dirty_a of motion_dirty_b steps, so that a new
   motion does not jump. With blending off the key is taken as it is. */
void pl_blend_motion_pose(register Fighter *fighter)
{
    Vec3 posa, posb;
    Rot3 rota, rotb, drot;
    Vec3 dpos;
    Rot3 part_rot[32];
    short *old_key;
    short *new_key;
    signed char *q;
    register signed char i;
    float ratio;

    if (!g_pl_motion_blend_off[0]) {
        ratio = ((unsigned char)fighter->key_length);
        if (ratio <= 0.0f)
            ratio = 1.0f;
        ratio =
            (((unsigned char)fighter->key_length) - ((unsigned char)fighter->key_frames_left) + 1) /
            ratio;
        if (((unsigned char)fighter->key_length) == 1)
            ratio = 1.0f;
        new_key = (short *)fighter->key_data;
        new_key += 3;
        old_key = (short *)fighter->key_data_older;
        old_key += 3;
        mot_read_vec3_scaled((int *)&rota, &new_key);
        mot_read_vec3_scaled((int *)&rotb, &old_key);
        math_angle3_delta_scaled(&drot, &rota, &rotb, ratio);
        math_vec3i_add(&drot, &drot, &rotb);
        mot_read_vec3_float((float *)&posa, &new_key);
        mot_read_vec3_float((float *)&posb, &old_key);
        posa.y *= k_pl_motion_height_scales[fighter->chara][fighter->power_form];
        posb.y *= k_pl_motion_height_scales[fighter->chara][fighter->power_form];
        math_vec3_sub_scaled((float *)&dpos, (float *)&posb, (float *)&posa, ratio);
        math_vec3_add(&dpos, &dpos, &posb);
        for (i = 0; i < 19; i++) {
            mot_read_vec3_scaled((int *)&rota, &new_key);
            mot_read_vec3_scaled((int *)&rotb, &old_key);
            math_angle3_delta_scaled(&part_rot[i], &rota, &rotb, ratio);
            math_vec3i_add(&part_rot[i], &part_rot[i], &rotb);
        }
        if (fighter->motion_dirty_a < fighter->motion_dirty_b)
            fighter->motion_dirty_a++;
        ratio = fighter->motion_dirty_b;
        if (ratio == 0.0f)
            ratio = 1.0f;
        ratio = fighter->motion_dirty_a / ratio;
        fighter->root_rot.x &= ANGLE_MASK;
        fighter->root_rot.y &= ANGLE_MASK;
        fighter->root_rot.z &= ANGLE_MASK;
        math_angle3_delta_scaled(&drot, &drot, &fighter->root_rot, ratio);
        math_vec3i_add(&fighter->root_rot, &fighter->root_rot, &drot);
        math_vec3_sub(&dpos, &dpos, &fighter->root_pos);
        dpos.x *= ratio;
        dpos.y *= ratio;
        dpos.z *= ratio;
        math_vec3_add(&fighter->root_pos, &fighter->root_pos, &dpos);
        for (i = 0; i < 19; i++) {
            fighter->body[fighter->power_form][k_pl_rot_wrap_part_ids[i]].rot.x &= ANGLE_MASK;
            fighter->body[fighter->power_form][k_pl_rot_wrap_part_ids[i]].rot.y &= ANGLE_MASK;
            fighter->body[fighter->power_form][k_pl_rot_wrap_part_ids[i]].rot.z &= ANGLE_MASK;
            math_angle3_delta_scaled(
                &part_rot[i], &part_rot[i],
                &fighter->body[fighter->power_form][k_pl_rot_wrap_part_ids[i]].rot, ratio);
            math_vec3i_add(&fighter->body[fighter->power_form][k_pl_rot_wrap_part_ids[i]].rot,
                           &fighter->body[fighter->power_form][k_pl_rot_wrap_part_ids[i]].rot,
                           &part_rot[i]);
            fighter->body[fighter->power_form][k_pl_rot_wrap_part_ids[i]].rot.x &= ANGLE_MASK;
            fighter->body[fighter->power_form][k_pl_rot_wrap_part_ids[i]].rot.y &= ANGLE_MASK;
            fighter->body[fighter->power_form][k_pl_rot_wrap_part_ids[i]].rot.z &= ANGLE_MASK;
        }
    } else {
        new_key = (short *)fighter->key_data;
        new_key += 3;
        mot_read_vec3_scaled((int *)&fighter->root_rot, &new_key);
        mot_read_vec3_float((float *)&fighter->root_pos, &new_key);
        fighter->root_pos.y *=
            g_model_scale_tab[fighter->chara][fighter->power_form] * fighter->scale.y;
        for (i = 0; i < 19; i++) {
            mot_read_vec3_scaled(
                (int *)&fighter->body[fighter->power_form][k_pl_rot_wrap_part_ids[i]].rot,
                &new_key);
        }
    }
}

/* Reads three angles and moves the pointer on. */
void mot_read_vec3_scaled(int *out, short **src)
{
    register short raw;
    register int swapped;

    raw = *(*src)++;
    swapped = ((raw & 0xFF00) >> 8) | ((raw & 0xFF) << 8);
    out[0] = (short)swapped * ANGLE_TURN / 91.0189972f / DEGREES_TURN;
    raw = *(*src)++;
    swapped = ((raw & 0xFF00) >> 8) | ((raw & 0xFF) << 8);
    out[1] = (short)swapped * ANGLE_TURN / 91.0189972f / DEGREES_TURN;
    raw = *(*src)++;
    swapped = ((raw & 0xFF00) >> 8) | ((raw & 0xFF) << 8);
    out[2] = (short)swapped * ANGLE_TURN / 91.0189972f / DEGREES_TURN;
}

/* Reads a position and moves the pointer on. */
void mot_read_vec3_float(float *out, short **src)
{
    register short raw;
    register int swapped;

    raw = *(*src)++;
    swapped = ((raw & 0xFF00) >> 8) | ((raw & 0xFF) << 8);
    out[0] = (short)swapped / 16.0f;
    raw = *(*src)++;
    swapped = ((raw & 0xFF00) >> 8) | ((raw & 0xFF) << 8);
    out[1] = (short)swapped / 16.0f;
    raw = *(*src)++;
    swapped = ((raw & 0xFF00) >> 8) | ((raw & 0xFF) << 8);
    out[2] = (short)swapped / 16.0f;
}

void math_angle3_delta(Rot3 *out, Rot3 *a, Rot3 *b);

/* Part `scale` of the way from angles `from` to `to`. */
void math_angle3_delta_scaled(Rot3 *out, Rot3 *to, Rot3 *from, float scale)
{
    math_angle3_delta(out, to, from);
    out->x = out->x * scale;
    out->y = out->y * scale;
    out->z = out->z * scale;
}

/* Part `scale` of the way from `from` to `to`. */
void math_vec3_sub_scaled(float *out, float *from, float *to, float scale)
{
    out[0] = (to[0] - from[0]) * scale;
    out[1] = (to[1] - from[1]) * scale;
    out[2] = (to[2] - from[2]) * scale;
}

/* Shortest turn from angle `from` to `to`. */
int math_angle_delta16(int to, int from)
{
    int diff = (unsigned short)to - (unsigned short)from;

    if (diff >= 0) {
        if (diff & ANGLE_SIGN) {
            diff -= ANGLE_360;
        }
    } else {
        if (!(diff & ANGLE_SIGN)) {
            diff += ANGLE_360;
        }
    }
    return diff;
}

/* The same for three angles. */
void math_angle3_delta(Rot3 *out, Rot3 *to, Rot3 *from)
{
    out->x = math_angle_delta16(to->x, from->x);
    out->y = math_angle_delta16(to->y, from->y);
    out->z = math_angle_delta16(to->z, from->z);
}

/* Left empty. */
void pl_motion_keys_noop()
{
}

/* Calls the empty angle hook for three angles */
void math_angle3_noop(int *arg_a, int *arg_b, int *arg_c)
{
    pl_motion_keys_noop(arg_a, arg_b, arg_c);
    pl_motion_keys_noop(arg_a + 1, arg_b, arg_c);
    pl_motion_keys_noop(arg_a + 2, arg_b, arg_c);
}

/* Reads the root height of the current motion key */
float mot_get_root_height(Fighter *fighter)
{
    int rot[3];
    struct {
        float x, y, z;
    } v;
    short *src;

    src = (short *)fighter->key_data;
    src += 3;
    mot_read_vec3_scaled(rot, &src);
    mot_read_vec3_float((float *)&v, &src);
    v.y *= g_model_scale_tab[fighter->chara][fighter->power_form] * fighter->scale.y;
    return v.y;
}
