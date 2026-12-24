/* @unit 0c0e1b40-0c0e1b80 @fill EE */
/* Rotate the current matrix about an axis: normalise a copy of the axis, then nlRotateAxe. */
typedef struct {
    float x, y, z;
} Vec3;
extern void math_vec3_normalize_fast(Vec3 *v);
extern void nlRotateAxe(Vec3 *axis, int angle);

void nlRotate(const Vec3 *axis, int angle)
{
    struct {
        int angle;
        Vec3 copy;
    } local;

    local.angle = angle;
    local.copy.x = axis->x;
    local.copy.y = axis->y;
    local.copy.z = axis->z;
    math_vec3_normalize_fast(&local.copy);
    /* the copy re-addressed from the frame base keeps the frame in r15 (no r14 frame pointer) */
    nlRotateAxe((Vec3 *)((char *)&local + 4), local.angle);
}
