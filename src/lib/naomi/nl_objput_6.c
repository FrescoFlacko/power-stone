/* @unit 0c0dd2d0-0c0dd310 */
typedef struct {
    int a, b, c;
} S;
extern S g_cccc[];
extern char g_cf80[];
extern void nlPushMatrix(void *);
extern void nlMultiMatrixRevOrder8(void *);
extern void nlMultiMatrix(int);
extern void nl_matrix_multiply_by_previous_entry(void);
void nlMakeModelProjectMatrix_objput(void)
{
    nlPushMatrix(0);
    nlMultiMatrixRevOrder8(g_cf80);
}
void nlMakeModelViewProjectMatrix_objput(void)
{
    nlPushMatrix(g_cf80);
    nlMultiMatrix(g_cccc->c);
    nl_matrix_multiply_by_previous_entry();
}
