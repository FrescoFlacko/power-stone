/* @unit 0c0e0990-0c0e0a80 @fill 00:0009 -align16 */
typedef struct {
    float x, y, z;
} Vec3;
extern void nlCalcVector(const Vec3 *, Vec3 *);
typedef struct {
    float m[16];
} Matrix;
typedef struct {
    short depth;
    short pad;
    Matrix *top;
    Matrix *current;
} MatrixStack;
extern MatrixStack nl_matrix_stacks;
extern void nlStoreMatrix(Matrix *dst);
extern void nlLoadMatrix(Matrix *src);
extern float nlLUDecompose(Matrix *m, char *pivot);
void nlClearMatrix(void);
void nl_matrix_copy(Matrix *dst, Matrix *src);
void nl_matrix_copy_and_invert(Matrix *src);


void nlCalcVectors(const Vec3 *src, Vec3 *dst, int count)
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
    nlCalcVector(args.src++, args.dst++);
test:
    if (--args.count >= 0)
        goto again;
}

void nlClearMatrix(void)
{
    nlStoreMatrix(0);
    nl_matrix_stacks.current = nl_matrix_stacks.top;
    nl_matrix_stacks.depth = 0;
    nlLoadMatrix(0);
}

void nl_matrix_copy(Matrix *dst, Matrix *src)
{
    int i;
    float *d;
    float *s;
    if (dst == 0) {
        if (src != 0)
            nlLoadMatrix(src);
        return;
    }
    if (src == 0) {
        nlStoreMatrix(dst);
        return;
    }
    d = dst->m;
    s = src->m;
    i = 16;
    do {
        *(d++) = *(s++);
    } while (--i != 0);
}

void nl_matrix_copy_and_invert(Matrix *src)
{
    char pivot[4];
    Matrix m;
    nl_matrix_copy(&m, src);
    nlLUDecompose(&m, pivot);
}
