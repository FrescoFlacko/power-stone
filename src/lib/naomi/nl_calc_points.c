/* @unit 0c0e0930-0c0e0970 @fill 00:NOP -align16 */
typedef struct {
    float x, y, z;
} Vec3;
extern void nlCalcPoint(const Vec3 *, Vec3 *);

/* Transform count points through the current matrix, one nlCalcPoint call each. */
void nlCalcPoints(const Vec3 *src, Vec3 *dst, int count)
{
    struct {
        const Vec3 *src;
        Vec3 *dst;
        int count;
    } args;
    (void)&args;
    args.src = src;
    args.dst = dst;
    args.count = count;
    goto test;
again:
    nlCalcPoint(args.src++, args.dst++);
test:
    if (--args.count >= 0)
        goto again;
}
