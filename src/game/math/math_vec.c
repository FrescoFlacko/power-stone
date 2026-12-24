/* @unit 0c062050-0c0620a4 */
/* Componentwise operations on float vectors */
#include "game/globals.h"
#include "game/protos.h"

void math_vec3_add(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}
void math_vec3_sub(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}
void math_vec3_mul_xyz(Vec3 *vec, float x, float y, float z)
{
    vec->x *= x;
    vec->y *= y;
    vec->z *= z;
}
