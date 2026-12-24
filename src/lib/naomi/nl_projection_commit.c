/* @unit 0c0e3510-0c0e3564 @fill 00 */
/* Load the projection matrix: store the eight arguments, combine with the screen matrix, save the
   context and light matrices, then reload the projection. */
int nlStoreMatrix8(int);
int nlLoadMatrix8(int);
void nlMultiMatrix8(int);
void matrix_load_projected_basis_rows_nl(int);
/* projection matrix */
extern float g_nl_light_basis_matrix[16];
/* screen matrix */
extern float g_nl_proj_screen_matrix[4][4];
extern unsigned char g_cf80[];
/* light column matrix */
extern float nl_light_column_matrix[16];

int nl_projection_commit_matrix(float f4, float f5, float f6, float f7, float f8, float f9,
                                float f10, float f11)
{
    int matrix = (int)g_nl_light_basis_matrix;
    ((int (*)(int, float, float, float, float, float, float, float, float))nlStoreMatrix8)(
        matrix, f4, f5, f6, f7, f8, f9, f10, f11);
    matrix_load_projected_basis_rows_nl((int)g_nl_proj_screen_matrix);
    nlMultiMatrix8(matrix);
    nlStoreMatrix8((int)g_cf80);
    nlStoreMatrix8((int)nl_light_column_matrix);
    return nlLoadMatrix8(matrix);
}
