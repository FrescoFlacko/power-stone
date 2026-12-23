/* @unit 0c0e23b0-0c0e2590 @fill 00 -align16 */
typedef struct { float x, y, z; } Vec3;
extern void math_vec3_cross(Vec3 *,Vec3 *,Vec3 *);
extern float math_vec3_dot(Vec3 *,Vec3 *);
extern float math_rsqrt_float(float);
/* pass both edge vectors on the stack and return an integer normalization flag. */
int math_vec3_triangle_normal(Vec3 *a, Vec3 *b, Vec3 *c, Vec3 *normal)
{
    Vec3 first, second;
    float length, scale;
    first.x = b->x - a->x;
    first.y = b->y - a->y;
    first.z = b->z - a->z;
    second.x = c->x - b->x;
    second.y = c->y - b->y;
    second.z = c->z - b->z;
    math_vec3_cross(&first, &second, normal);
    length = math_vec3_dot(normal, normal);
    if (length == 0.0f)
        return 0;
    scale = math_rsqrt_float(length);
    normal->x *= scale;
    normal->y *= scale;
    normal->z *= scale;
    return 1;
}

/* reversed cross-product argument order reverses the normal, with the same r0 flag. */
int math_vec3_triangle_normal_reverse(Vec3 *a, Vec3 *b, Vec3 *c, Vec3 *normal)
{
    Vec3 first, second;
    float length, scale;
    first.x = b->x - a->x;
    first.y = b->y - a->y;
    first.z = b->z - a->z;
    second.x = c->x - b->x;
    second.y = c->y - b->y;
    second.z = c->z - b->z;
    math_vec3_cross(&second, &first, normal);
    length = math_vec3_dot(normal, normal);
    if (length == 0.0f)
        return 0;
    scale = math_rsqrt_float(length);
    normal->x *= scale;
    normal->y *= scale;
    normal->z *= scale;
    return 1;
}

#pragma inline_asm(normalize_to)
static float normalize_to(float *point, float *out)
{
    FMOV.S @R4+,FR4
    FMOV.S @R4+,FR5
    FMOV.S @R4+,FR6
    FLDI0 FR7
    ADD #12,R5
    FIPR FV4,FV4
    FMOV FR7,FR0
    FSQRT FR0
    .DATA.W H'F77D
    FMUL FR7,FR6
    FMUL FR7,FR5
    FMUL FR7,FR4
    FMOV.S FR6,@-R5
    FMOV.S FR5,@-R5
    FMOV.S FR4,@-R5
}

float math_vec3_normalize_fast(float *point)
{
    return normalize_to(point, point);
}

float math_vec3_normalize_to(float *point, float *out)
{
    return normalize_to(point, out);
}

#pragma inline_asm(normalize_only)
static void normalize_only(float *point)
{
    FMOV.S @R4+,FR4
    FMOV.S @R4+,FR5
    FMOV.S @R4+,FR6
    FLDI0 FR7
    FIPR FV4,FV4
    .DATA.W H'F77D
    FMUL FR7,FR6
    FMUL FR7,FR5
    FMUL FR7,FR4
    FMOV.S FR6,@-R4
    FMOV.S FR5,@-R4
    FMOV.S FR4,@-R4
}

void math_vec3_normalize_in_place(float *point)
{
    normalize_only(point);
}
