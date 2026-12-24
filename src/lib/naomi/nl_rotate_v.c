/* @unit 0c0e1eb0-0c0e2020 @fill 00:0009 @shc 5.1r13 -align16 */
typedef struct {
    float x, y, z;
} Vec3;
extern float math_cos_float(float);
extern float math_sin_float(float);
extern void nlRotateXSC(float, float);
void nlRotateRX(register float angle)
{
    nlRotateXSC(math_sin_float(angle), math_cos_float(angle));
}

extern void nl_matrix_rotate_yz_by_sincos(float, float);
void nlRotateRX_L(register float angle)
{
    nl_matrix_rotate_yz_by_sincos(math_sin_float(angle), math_cos_float(angle));
}

extern void nlRotateYSC(float, float);
void nlRotateRY(register float angle)
{
    nlRotateYSC(math_sin_float(angle), math_cos_float(angle));
}

extern void nl_matrix_rotate_xz_by_sincos(float, float);
void nlRotateRY_L(register float angle)
{
    nl_matrix_rotate_xz_by_sincos(math_sin_float(angle), math_cos_float(angle));
}

extern void nl_matrix_rotate_xy_by_sincos(float, float);
void nlRotateRZ(register float angle)
{
    nl_matrix_rotate_xy_by_sincos(math_sin_float(angle), math_cos_float(angle));
}

extern void nlRotateZSC_L(float, float);
void nlRotateRZ_L(register float angle)
{
    nlRotateZSC_L(math_sin_float(angle), math_cos_float(angle));
}

/* Apply the rotation that turns direction `from` onto direction `to`: the axis is their cross product (normalized,
   its length is the sine) and the cosine is their dot product. Opposite directions turn half a circle about the
   permuted axis (y, z, x); identical directions need no rotation. */
void math_vec3_cross(Vec3 *a, Vec3 *b, Vec3 *out);
float math_vec3_normalize_fast(Vec3 *v);
float math_vec3_dot(Vec3 *a, Vec3 *b);
void nlRotateAxeSC(Vec3 *axis, float s, float c);

void nlRotateV(Vec3 *from, Vec3 *to)
{
    Vec3 axis;
    float s, c;

    math_vec3_cross(from, to, &axis);
    s = math_vec3_normalize_fast(&axis);
    c = math_vec3_dot(from, to);
    if (s != 0.0f) {
        nlRotateAxeSC(&axis, s, c);
    } else if (c < 0.0f) {
        axis.x = from->y;
        axis.y = from->z;
        axis.z = from->x;
        nlRotateAxeSC(&axis, 0.0f, -1.0f);
    }
}
