/* @unit 0c0620a4-0c06231c @fill 00 */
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

float math_vec3_length(Vec3 *v)
{
    float r = math_signed_sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
    return r;
}

void math_vec3_normalize(Vec3 *v)
{
    float len = math_vec3_length(v);
    if (len == 0.0f) {
        return;
    }
    v->x /= len;
    v->y /= len;
    v->z /= len;
}

float math_vec2_cos_between(register float x1, register float y1, float x2, float y2)
{
    float len = math_signed_sqrt(x1 * x1 + y1 * y1) * math_signed_sqrt(x2 * x2 + y2 * y2);
    if (len == 0.0f) {
        len = 9.9999994e-08f;
    }
    return (x1 * x2 + y1 * y2) / len;
}

float math_vec3_cos_between(Vec3 *a, Vec3 *b)
{
    float len;
    if ((len = math_vec3_length(a) * math_vec3_length(b)) == 0.0f) {
        len = 9.9999994e-08f;
    }
    return (a->x * b->x + a->y * b->y + a->z * b->z) / len;
}

void vec3_cross_product(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

void math_mat_transform_vector(Vec3 *v, void *m)
{
    Vec3 temporary;
    nlPushMatrix(m);
    temporary = *v;
    nlCalcVector(&temporary, v);
    nlPopMatrix(1);
}

void math_mat_transform_point(Vec3 *v, void *m)
{
    Vec3 temporary;
    nlPushMatrix(m);
    temporary = *v;
    nlCalcPoint(&temporary, v);
    nlPopMatrix(1);
}

void math_mat_get_translate(void *m, Vec3 *v)
{
    nlPushMatrix(m);
    nlGetTranslate(v);
    nlPopMatrix(1);
}

float math_mat_row_length(Matrix *mat, int col)
{
    int idx = col * 4;
    float r = math_signed_sqrt(mat->m[idx] * mat->m[idx] + mat->m[idx + 1] * mat->m[idx + 1] +
                               mat->m[idx + 2] * mat->m[idx + 2]);
    return r;
}

float math_mat_row0_length(Matrix *mat)
{
    float r = math_mat_row_length(mat, 0);
    return r;
}

float math_mat_row1_length(Matrix *mat)
{
    float r = math_mat_row_length(mat, 1);
    return r;
}

float math_mat_row2_length(Matrix *mat)
{
    float r = math_mat_row_length(mat, 2);
    return r;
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
