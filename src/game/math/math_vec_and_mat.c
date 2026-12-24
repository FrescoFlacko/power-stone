/* @unit 0c0620a4-0c06231c @fill 00 */
/* Vector lengths and angles, and points and vectors through a 4x4 matrix */
#include "game/globals.h"

typedef struct {
    float m[16];
} Matrix;

extern float math_signed_sqrt(float);
extern void nlCalcPoint(Vec3 *, Vec3 *);
extern void nlCalcVector(Vec3 *, Vec3 *);
extern void nlPopMatrix(int);
extern void nlPushMatrix(void *);
extern void nlGetTranslate(Vec3 *);
float math_mat_row_length(Matrix *mat, int col);

/* Length of a vector */
float math_vec3_length(Vec3 *vec)
{
    float length = math_signed_sqrt(vec->x * vec->x + vec->y * vec->y + vec->z * vec->z);
    return length;
}

/* Scales a vector to length 1 */
void math_vec3_normalize(Vec3 *vec)
{
    float len = math_vec3_length(vec);
    if (len == 0.0f) {
        return;
    }
    vec->x /= len;
    vec->y /= len;
    vec->z /= len;
}

float math_vec2_cos_between(register float ax, register float ay, float bx, float by)
{
    float len = math_signed_sqrt(ax * ax + ay * ay) * math_signed_sqrt(bx * bx + by * by);
    if (len == 0.0f) {
        len = 9.9999994e-08f;
    }
    return (ax * bx + ay * by) / len;
}

float math_vec3_cos_between(Vec3 *a, Vec3 *b)
{
    float len;
    if ((len = math_vec3_length(a) * math_vec3_length(b)) == 0.0f) {
        len = 9.9999994e-08f;
    }
    return (a->x * b->x + a->y * b->y + a->z * b->z) / len;
}

/* Cross product */
void vec3_cross_product(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

/* Rotates a vector by a matrix (no translation) */
void math_mat_transform_vector(Vec3 *vec, void *mtx)
{
    Vec3 temporary;
    nlPushMatrix(mtx);
    temporary = *vec;
    nlCalcVector(&temporary, vec);
    nlPopMatrix(1);
}

/* Transforms a point by a matrix */
void math_mat_transform_point(Vec3 *point, void *mtx)
{
    Vec3 temporary;
    nlPushMatrix(mtx);
    temporary = *point;
    nlCalcPoint(&temporary, point);
    nlPopMatrix(1);
}

/* Reads the translation row of a matrix */
void math_mat_get_translate(void *mtx, Vec3 *out)
{
    nlPushMatrix(mtx);
    nlGetTranslate(out);
    nlPopMatrix(1);
}

float math_mat_row_length(Matrix *mat, int col)
{
    int idx = col * 4;
    float length = math_signed_sqrt(mat->m[idx] * mat->m[idx] + mat->m[idx + 1] * mat->m[idx + 1] +
                                    mat->m[idx + 2] * mat->m[idx + 2]);
    return length;
}

float math_mat_row0_length(Matrix *mat)
{
    float length = math_mat_row_length(mat, 0);
    return length;
}

float math_mat_row1_length(Matrix *mat)
{
    float length = math_mat_row_length(mat, 1);
    return length;
}

float math_mat_row2_length(Matrix *mat)
{
    float length = math_mat_row_length(mat, 2);
    return length;
}

void math_vec3i_add(unsigned int *out, unsigned int *a, unsigned int *b)
{
    out[0] = a[0] + b[0];
    out[1] = a[1] + b[1];
    out[2] = a[2] + b[2];
}

void math_vec3i_sub(unsigned int *out, unsigned int *a, unsigned int *b)
{
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}
