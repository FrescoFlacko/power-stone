/* @unit 0c0e0c00-0c0e0ce0 @fill 00 @shc 5.1r13 -align16 */
typedef float Matrix[4][4];
typedef struct {
    float r[4][4];
} M;
typedef struct {
    float row0[4], row1[4], row2[4], row3[4];
} M4;
extern Matrix *nlStoreMatrix(Matrix *);
extern void nlLoadMatrix(Matrix *);
extern void nlLoadMatrix8(Matrix *);
extern void nl_matrix_copy(Matrix *, Matrix *);
extern void math_vec3_cross(float *, float *, float *);
extern struct {
    short depth, capacity;
    Matrix *base, *next;
} nl_matrix_stacks[];

void nlGetNormalCalcMatrix(Matrix *matrix)
{
    M4 temp;
    void *original;
    M *source = (M *)matrix;
    if ((original = (void *)source) == 0) {
        source = (M *)nlStoreMatrix(0);
        nlStoreMatrix((Matrix *)&temp);
    } else {
        nl_matrix_copy((Matrix *)&temp, (Matrix *)source);
    }
    math_vec3_cross(&source->r[1][0], &source->r[2][0], &temp.row0[0]);
    math_vec3_cross(&source->r[2][0], &source->r[0][0], &temp.row1[0]);
    math_vec3_cross(&source->r[0][0], &source->r[1][0], &temp.row2[0]);
    if (original == 0)
        nlLoadMatrix((Matrix *)&temp);
    else
        nl_matrix_copy((Matrix *)source, (Matrix *)&temp);
}

void nlGetPushedMatrix(Matrix *out)
{
    Matrix *source = nl_matrix_stacks[0].next - 1;
    if (out == 0)
        nlLoadMatrix8(source);
    else
        nl_matrix_copy(out, source);
}
