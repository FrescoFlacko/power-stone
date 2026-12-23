/* @unit 0c0e0cf0-0c0e0da0 @fill 00:NOP -align16 */
/* The NAOMI library's matrix stacks: set one up on a 32-byte aligned buffer, and set up all four. */
typedef struct {
    short depth, limit;
    float *base, *current;
} MatrixStack;
/* matrix_stacks */
extern MatrixStack nl_matrix_stacks[4];
/* stack 2 and 3 buffers */
extern char g_nl_proj_matrix_stack_buf[], g_nl_work_matrix_stack_buf[];
/* matrix stacks initialised */
extern signed char g_nl_matrix_stack_ready;
void nlUnitMatrix(void);
float *nlStoreMatrix(float *);

float *nlInitMatrixStack(MatrixStack *s, void *a5, int a6)
{
    float *aligned = (float *)(((unsigned long)a5 + 31) & -32);
    if (a5 != aligned)
        a6--;
    if (a6 > 32767)
        a6 = 32767;
    s->limit = a6;
    s->depth = 0;
    s->current = aligned;
    s->base = aligned;
    nlUnitMatrix();
    nlStoreMatrix(s->current);
    return s->base;
}

float *nlInitMatrix(void *a4, int a5)
{
    float *result;
    MatrixStack *stack;
    nlInitMatrixStack(&nl_matrix_stacks[2], g_nl_proj_matrix_stack_buf, 3);
    nlInitMatrixStack(&nl_matrix_stacks[3], g_nl_work_matrix_stack_buf, 3);
    result = nlInitMatrixStack(stack = &nl_matrix_stacks[1], a4, a5 + 1);
    g_nl_matrix_stack_ready = 1;
    nl_matrix_stacks[0] = *stack;
    return result;
}
