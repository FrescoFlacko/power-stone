/* @unit 0c09b0f8-0c09b7a4 -extra=a=400 -macsave=1 */
#include "game/globals.h"

extern void math_vec3i_add(Rot3 *d, Rot3 *a, Rot3 *b);
extern void math_vec3_add(Vec3 *d, Vec3 *a, Vec3 *b);
extern void math_vec3_sub(Vec3 *d, Vec3 *a, Vec3 *b);
void mot_read_vec3_scaled(int *out, short **src);
void mot_read_vec3_float(float *out, short **src);
void math_angle3_delta_scaled(Rot3 *out, Rot3 *a, Rot3 *b, float s);
void math_vec3_sub_scaled(float *d, float *b, float *c, float s);

void pl_blend_motion_pose(register Fighter *p)
{
    Vec3 posa, posb;
    Rot3 rota, rotb, drot;
    Vec3 dpos;
    Rot3 d[32];
    short *b;
    short *a;
    signed char *q;
    register signed char i;
    float t;

    if (!g_pl_motion_blend_off[0]) {
        t = ((unsigned char)p->key_length);
        if (t <= 0.0f)
            t = 1.0f;
        t = (((unsigned char)p->key_length) - ((unsigned char)p->key_frames_left) + 1) / t;
        if (((unsigned char)p->key_length) == 1)
            t = 1.0f;
        a = (short *)p->key_data;
        a += 3;
        b = (short *)p->key_data_older;
        b += 3;
        mot_read_vec3_scaled((int *)&rota, &a);
        mot_read_vec3_scaled((int *)&rotb, &b);
        math_angle3_delta_scaled(&drot, &rota, &rotb, t);
        math_vec3i_add(&drot, &drot, &rotb);
        mot_read_vec3_float((float *)&posa, &a);
        mot_read_vec3_float((float *)&posb, &b);
        posa.y *= k_pl_motion_height_scales[p->chara][p->power_form];
        posb.y *= k_pl_motion_height_scales[p->chara][p->power_form];
        math_vec3_sub_scaled((float *)&dpos, (float *)&posb, (float *)&posa, t);
        math_vec3_add(&dpos, &dpos, &posb);
        for (i = 0; i < 19; i++) {
            mot_read_vec3_scaled((int *)&rota, &a);
            mot_read_vec3_scaled((int *)&rotb, &b);
            math_angle3_delta_scaled(&d[i], &rota, &rotb, t);
            math_vec3i_add(&d[i], &d[i], &rotb);
        }
        if (p->motion_dirty_a < p->motion_dirty_b)
            p->motion_dirty_a++;
        t = p->motion_dirty_b;
        if (t == 0.0f)
            t = 1.0f;
        t = p->motion_dirty_a / t;
        p->root_rot.x &= 0xFFFF;
        p->root_rot.y &= 0xFFFF;
        p->root_rot.z &= 0xFFFF;
        math_angle3_delta_scaled(&drot, &drot, &p->root_rot, t);
        math_vec3i_add(&p->root_rot, &p->root_rot, &drot);
        math_vec3_sub(&dpos, &dpos, &p->root_pos);
        dpos.x *= t;
        dpos.y *= t;
        dpos.z *= t;
        math_vec3_add(&p->root_pos, &p->root_pos, &dpos);
        for (i = 0; i < 19; i++) {
            p->body[p->power_form][k_pl_rot_wrap_part_ids[i]].rot.x &= 0xFFFF;
            p->body[p->power_form][k_pl_rot_wrap_part_ids[i]].rot.y &= 0xFFFF;
            p->body[p->power_form][k_pl_rot_wrap_part_ids[i]].rot.z &= 0xFFFF;
            math_angle3_delta_scaled(&d[i], &d[i], &p->body[p->power_form][k_pl_rot_wrap_part_ids[i]].rot,
                                     t);
            math_vec3i_add(&p->body[p->power_form][k_pl_rot_wrap_part_ids[i]].rot,
                           &p->body[p->power_form][k_pl_rot_wrap_part_ids[i]].rot, &d[i]);
            p->body[p->power_form][k_pl_rot_wrap_part_ids[i]].rot.x &= 0xFFFF;
            p->body[p->power_form][k_pl_rot_wrap_part_ids[i]].rot.y &= 0xFFFF;
            p->body[p->power_form][k_pl_rot_wrap_part_ids[i]].rot.z &= 0xFFFF;
        }
    } else {
        a = (short *)p->key_data;
        a += 3;
        mot_read_vec3_scaled((int *)&p->root_rot, &a);
        mot_read_vec3_float((float *)&p->root_pos, &a);
        p->root_pos.y *= g_model_scale_tab[p->chara][p->power_form] * p->scale.y;
        for (i = 0; i < 19; i++) {
            mot_read_vec3_scaled((int *)&p->body[p->power_form][k_pl_rot_wrap_part_ids[i]].rot, &a);
        }
    }
}

void mot_read_vec3_scaled(int *out, short **src)
{
    register short v;
    register int t;

    v = *(*src)++;
    t = ((v & 0xFF00) >> 8) | ((v & 0xFF) << 8);
    out[0] = (short)t * 65536.0f / 91.0189972f / 360.0f;
    v = *(*src)++;
    t = ((v & 0xFF00) >> 8) | ((v & 0xFF) << 8);
    out[1] = (short)t * 65536.0f / 91.0189972f / 360.0f;
    v = *(*src)++;
    t = ((v & 0xFF00) >> 8) | ((v & 0xFF) << 8);
    out[2] = (short)t * 65536.0f / 91.0189972f / 360.0f;
}

void mot_read_vec3_float(float *out, short **src)
{
    register short v;
    register int t;

    v = *(*src)++;
    t = ((v & 0xFF00) >> 8) | ((v & 0xFF) << 8);
    out[0] = (short)t / 16.0f;
    v = *(*src)++;
    t = ((v & 0xFF00) >> 8) | ((v & 0xFF) << 8);
    out[1] = (short)t / 16.0f;
    v = *(*src)++;
    t = ((v & 0xFF00) >> 8) | ((v & 0xFF) << 8);
    out[2] = (short)t / 16.0f;
}

void math_angle3_delta(Rot3 *out, Rot3 *a, Rot3 *b);

void math_angle3_delta_scaled(Rot3 *out, Rot3 *a, Rot3 *b, float s)
{
    math_angle3_delta(out, a, b);
    out->x = out->x * s;
    out->y = out->y * s;
    out->z = out->z * s;
}

void math_vec3_sub_scaled(float *d, float *b, float *c, float s)
{
    d[0] = (c[0] - b[0]) * s;
    d[1] = (c[1] - b[1]) * s;
    d[2] = (c[2] - b[2]) * s;
}

int math_angle_delta16(int a, int b)
{
    int d = (unsigned short)a - (unsigned short)b;

    if (d >= 0) {
        if (d & 0x8000) {
            d -= 0x10000;
        }
    } else {
        if (!(d & 0x8000)) {
            d += 0x10000;
        }
    }
    return d;
}

void math_angle3_delta(Rot3 *out, Rot3 *a, Rot3 *b)
{
    out->x = math_angle_delta16(a->x, b->x);
    out->y = math_angle_delta16(a->y, b->y);
    out->z = math_angle_delta16(a->z, b->z);
}

void pl_motion_keys_noop()
{
}

void math_angle3_noop(int *a, int *b, int *c)
{
    pl_motion_keys_noop(a, b, c);
    pl_motion_keys_noop(a + 1, b, c);
    pl_motion_keys_noop(a + 2, b, c);
}

float mot_get_root_height(Fighter *p)
{
    int rot[3];
    struct {
        float x, y, z;
    } v;
    short *src;

    src = (short *)p->key_data;
    src += 3;
    mot_read_vec3_scaled(rot, &src);
    mot_read_vec3_float((float *)&v, &src);
    v.y *= g_model_scale_tab[p->chara][p->power_form] * p->scale.y;
    return v.y;
}
