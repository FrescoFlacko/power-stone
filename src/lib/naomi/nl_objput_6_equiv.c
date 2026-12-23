/* same module (model projection matrices) (0c0dd2d0-0c0dd310) */

int nlMultiMatrix(int);
int nl_matrix_multiply_by_previous_entry(void);
int nlPushMatrix(int);

int nlMakeModelViewProjectMatrix_objput(void)
{
    nlPushMatrix(0xC7FCF80);
    nlMultiMatrix((*(int *)0xC7FCCD4));
    return nl_matrix_multiply_by_previous_entry();
}
