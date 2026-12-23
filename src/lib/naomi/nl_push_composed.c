/* @unit 0c0e3470-0c0e34d0 @fill 00:NOP -align16 */
/* Compose the render matrices (screen, then the two setup matrices) and set the cull radius scale. */
extern void nlPushMatrix(void *);
extern void nlMultiMatrix(int);
extern void nl_matrix_multiply_by_previous_entry(void);
extern int nl_matrix_stack_drop(int);
/* screen matrix */
extern unsigned char g_nl_proj_screen_matrix[];
typedef struct {
    unsigned int reserved[2];
    float (*matrix)[4][4];
} MatrixSetup;
/* first matrix setup */
extern MatrixSetup g_nl_proj_matrix_stack[];
/* second matrix setup */
extern MatrixSetup g_cccc[];
/* cull radius scale */
extern float g_d648;

int nl_push_composed_matrices(void)
{
    nlPushMatrix(g_nl_proj_screen_matrix);
    nlMultiMatrix((int)g_nl_proj_matrix_stack[0].matrix);
    nlMultiMatrix((int)g_cccc[0].matrix);
    nl_matrix_multiply_by_previous_entry();
    return nl_matrix_stack_drop(1);
}

void nl_set_cull_radius_scale(float value)
{
    g_d648 = value;
}
