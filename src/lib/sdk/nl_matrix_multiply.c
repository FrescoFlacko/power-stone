/* @unit 0c0e12e0-0c0e1600 @fill 00:0009 @shc 5.1r01 -align16 */
typedef struct { float m[4][4]; } Matrix;
typedef struct { float x, y, z; } Vec3;
typedef struct { Vec3 point, normal; } Plane;
typedef struct { short depth, capacity; float *base; float *next; } MatrixStack;
extern Matrix *nlStoreMatrix(Matrix *m);
extern void nlLoadMatrix(const void *m);
extern float math_vec3_dot(const Vec3 *a, const Vec3 *b);
extern signed char g_nl_matrix_stack_ready;
extern MatrixStack nl_matrix_stacks[];
void nlMultiMatrix(const Matrix *m);

/* Factor a matrix in place into lower and upper triangles, with scaled partial
   pivoting. `order` receives the row permutation; the determinant is returned.
   A null matrix works on the current one and loads the result back. */
float nlLUDecompose(Matrix *m, signed char *order)
{
    Matrix *supplied = m;
    float scale[4];
    float det, largest, v, pivot, f;
    int i, j, k, n, r;

    if (!m)
        m = nlStoreMatrix(0);
    det = 0.0f;
    for (j = 0; j < 4; j++) {
        order[j] = j;
        largest = 0.0f;
        for (n = 0; n < 4; n++) {
            v = _builtin_fabsf(m->m[j][n]);
            if (v > largest)
                largest = v;
        }
        if (largest == 0.0f)
            goto end;
        scale[j] = 1.0f / largest;
    }
    det = 1.0f;
    for (j = 0; j < 4; j++) {
        largest = -1.0f;
        for (i = j; i < 4; i++) {
            r = order[i];
            v = _builtin_fabsf(m->m[r][j]) * scale[r];
            if (v > largest) {
                largest = v;
                n = i;
            }
        }
        k = order[n];
        if (n != j) {
            order[n] = order[j];
            order[j] = k;
            det = -det;
        }
        pivot = m->m[k][j];
        det *= pivot;
        if (pivot == 0.0f)
            goto end;
        for (i = j + 1; i < 4; i++) {
            r = order[i];
            f = m->m[r][j] /= pivot;
            for (n = j + 1; n < 4; n++)
                m->m[r][n] -= f * m->m[k][n];
        }
    }
    if (!supplied)
        nlLoadMatrix(m);
end:
    return det;
}

/* Multiply the current matrix by the reflection in a plane. */
void nl_matrix_mirror_about_plane(const Plane *p)
{
    Matrix m;
    float d;
    m.m[0][0] = 1.0f - p->normal.x * p->normal.x * 2.0f;
    m.m[1][1] = 1.0f - p->normal.y * p->normal.y * 2.0f;
    m.m[2][2] = 1.0f - p->normal.z * p->normal.z * 2.0f;
    m.m[0][1] = m.m[1][0] = -(p->normal.x * p->normal.y * 2.0f);
    m.m[0][2] = m.m[2][0] = -(p->normal.x * p->normal.z * 2.0f);
    m.m[1][2] = m.m[2][1] = -(p->normal.y * p->normal.z * 2.0f);
    d = math_vec3_dot(&p->point, &p->normal);
    d += d;
    m.m[3][0] = d * p->normal.x;
    m.m[3][1] = d * p->normal.y;
    m.m[3][2] = d * p->normal.z;
    m.m[0][3] = 0.0f;
    m.m[1][3] = 0.0f;
    m.m[2][3] = 0.0f;
    m.m[3][3] = 1.0f;
    nlMultiMatrix(&m);
}

/* Swap the current matrix stack for stack `n`; stack 0 is the working copy. */
void nlSelectMatrixStack(int n)
{
    nlStoreMatrix(0);
    *(MatrixStack *)((char *)nl_matrix_stacks + (signed char)(g_nl_matrix_stack_ready * 12)) = nl_matrix_stacks[0];
    g_nl_matrix_stack_ready = n;
    nl_matrix_stacks[0] = *(MatrixStack *)((int)nl_matrix_stacks + (signed char)(g_nl_matrix_stack_ready * 12));
    nlLoadMatrix(nl_matrix_stacks[0].next);
}

/* Transform the four rows by XMTRX and make the product the current matrix.
   The sizes keep the literal pool of this file behind the assembly. The second
   half goes on with R4 and the FPU registers of the first and returns. */
#pragma inline_asm(transform_rows(size=36), finish_rows(size=24))
static void transform_rows(const Matrix *m)
{
    FMOV.S FR15,@-R15
    FMOV.S FR14,@-R15
    FMOV.S FR13,@-R15
    FLDS FR12,FPUL
    FMOV.S @R4+,FR0
    FMOV.S @R4+,FR1
    FMOV.S @R4+,FR2
    FMOV.S @R4+,FR3
    FMOV.S @R4+,FR4
    FMOV.S @R4+,FR5
    FMOV.S @R4+,FR6
    FTRV XMTRX,FV0
    FMOV.S @R4+,FR7
    FMOV.S @R4+,FR8
    FMOV.S @R4+,FR9
    FMOV.S @R4+,FR10
    FTRV XMTRX,FV4
    FMOV.S @R4+,FR11
}
static void finish_rows(void)
{
    FMOV.S @R4+,FR12
    FMOV.S @R4+,FR13
    FMOV.S @R4+,FR14
    FTRV XMTRX,FV8
    FMOV.S @R4+,FR15
    FTRV XMTRX,FV12
    FRCHG
    FSTS FPUL,FR12
    FMOV.S @R15+,FR13
    FMOV.S @R15+,FR14
    RTS
    FMOV.S @R15+,FR15
}

void nlMultiMatrix(const Matrix *m)
{
    transform_rows(m);
    finish_rows();
}
