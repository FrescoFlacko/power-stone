/* @unit 0c062050-0c0620a4 */
#include "game/globals.h"
#include "game/protos.h"

void math_vec3_add(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}
void math_vec3_sub(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}
void math_vec3_mul_xyz(Vec3 *d, float x, float y, float z)
{
    d->x *= x;
    d->y *= y;
    d->z *= z;
}
