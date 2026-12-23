/* @unit 0c0e0da0-0c0e0ff0 @fill 00:0009 -align16 -nosize */
typedef struct { float m[4][4]; } Matrix;
extern Matrix *nlStoreMatrix(Matrix *m);
extern float nlLUDecompose(Matrix *m, signed char *idx);
extern void nl_matrix_copy(Matrix *dst, Matrix *src);
extern void nlLoadMatrix(Matrix *m);

float nlInvertMatrix(Matrix *m)
{
    signed char idx[4];
    Matrix inv;
    Matrix *orig;
    float det, sum;
    signed char col, i, j, row;

    orig = m;
    if (m == 0)
        m = nlStoreMatrix(0);
    det = nlLUDecompose(m, idx);
    if (det == 0.0f)
        return det;
    for (col = 0; col < 4; col++) {
        for (i = 0; i < 4; i++) {
            row = idx[i];
            sum = (float)(row == col);
            for (j = 0; j < i; j++)
                sum -= m->m[row][j] * inv.m[j][col];
            inv.m[i][col] = sum;
        }
        for (i = 3; i >= 0; i--) {
            sum = inv.m[i][col];
            row = idx[i];
            for (j = i + 1; j < 4; j++)
                sum -= m->m[row][j] * inv.m[j][col];
            inv.m[i][col] = sum / m->m[row][i];
        }
    }
    nl_matrix_copy(m, &inv);
    if (orig == 0)
        nlLoadMatrix(m);
    return det;
}

#pragma inline_asm(load_bank_3x3)
static void load_bank_3x3(const float *m)
{
    FRCHG
    FMOV.S @R4+,FR0
    FMOV.S @R4+,FR1
    FMOV.S @R4+,FR2
    FMOV.S @R4+,FR4
    FMOV.S @R4+,FR5
    FMOV.S @R4+,FR6
    FMOV.S @R4+,FR8
    FMOV.S @R4+,FR9
    FMOV.S @R4+,FR10
    FLDI0 FR3
    FLDI0 FR7
    FLDI0 FR11
    FRCHG
}

void nl_matrix_load_3x3(const float *m)
{
    if (m == 0)
        return;
    load_bank_3x3(m);
}

/* Same bank load from a 4x4 source: the fourth float of each row is skipped. */
#pragma inline_asm(load_bank_padded_3x3)
static void load_bank_padded_3x3(const float *m)
{
    FRCHG
    FMOV.S @R4+,FR0
    FMOV.S @R4+,FR1
    FMOV.S @R4,FR2
    ADD #8,R4
    FMOV.S @R4+,FR4
    FMOV.S @R4+,FR5
    FMOV.S @R4,FR6
    ADD #8,R4
    FMOV.S @R4+,FR8
    FMOV.S @R4+,FR9
    FMOV.S @R4,FR10
    FLDI0 FR3
    FLDI0 FR7
    FLDI0 FR11
    FRCHG
}

void nl_matrix_load_padded_3x3(const float *m)
{
    if (m == 0)
        return;
    load_bank_padded_3x3(m);
}

/* A packed 4x3 affine matrix; the last column becomes 0, 0, 0, 1. */
#pragma inline_asm(load_bank_affine_4x3)
static void load_bank_affine_4x3(const float *m)
{
    FRCHG
    FMOV.S @R4+,FR0
    FMOV.S @R4+,FR1
    FMOV.S @R4+,FR2
    FMOV.S @R4+,FR4
    FMOV.S @R4+,FR5
    FMOV.S @R4+,FR6
    FMOV.S @R4+,FR8
    FMOV.S @R4+,FR9
    FMOV.S @R4+,FR10
    FMOV.S @R4+,FR12
    FMOV.S @R4+,FR13
    FMOV.S @R4+,FR14
    FLDI0 FR3
    FLDI0 FR7
    FLDI0 FR11
    FLDI1 FR15
    FRCHG
}

void nl_matrix_load_affine_4x3(const float *m)
{
    if (m == 0)
        return;
    load_bank_affine_4x3(m);
}
