/* @unit 0c0e16c0-0c0e1960 @fill 00:0009 @shc 5.1r13 -align16 */
typedef struct { float m[4][4]; } Matrix;
typedef struct { float x, y, z; } Vec3;
typedef struct { Vec3 point, normal; } Plane;
typedef struct { short depth, capacity; float *base; float *next; } MatrixStack;
extern MatrixStack nl_matrix_stacks[];
extern MatrixStack g_cccc[];
extern void nlMultiMatrix(const Matrix *m);
extern void nlMultiMatrix8(const float *m);
extern void nlMultiMatrixRevOrder(const float *m);
extern int nlPushMatrix(const float *m);
extern void nlTranslateV(const Vec3 *v);
extern float math_vec3_dot(const Vec3 *a, const Vec3 *b);

void nl_matrix_multiply_by_previous_entry(void)
{
    nlMultiMatrix8(nl_matrix_stacks[0].next - 16);
}
void nl_matrix_premultiply_by_next_entry(void)
{
    nlMultiMatrixRevOrder(g_cccc[0].next);
}
void nl_matrix_push_aux_stack_compose(void)
{
    nlPushMatrix(g_cccc[0].next);
    nl_matrix_multiply_by_previous_entry();
}
void nl_matrix_push_aux_next_entry(void)
{
    nlPushMatrix(g_cccc[0].next);
}

void nl_matrix_project_onto_plane(const Plane *p)
{
    Matrix m;
    float d;
    m.m[0][0] = 1.0f - p->normal.x * p->normal.x;
    m.m[1][1] = 1.0f - p->normal.y * p->normal.y;
    m.m[2][2] = 1.0f - p->normal.z * p->normal.z;
    m.m[0][1] = m.m[1][0] = -(p->normal.x * p->normal.y);
    m.m[0][2] = m.m[2][0] = -(p->normal.x * p->normal.z);
    m.m[1][2] = m.m[2][1] = -(p->normal.y * p->normal.z);
    d = math_vec3_dot(&p->point, &p->normal);
    m.m[3][0] = d * p->normal.x;
    m.m[3][1] = d * p->normal.y;
    m.m[3][2] = d * p->normal.z;
    m.m[0][3] = 0.0f;
    m.m[1][3] = 0.0f;
    m.m[2][3] = 0.0f;
    m.m[3][3] = 1.0f;
    nlMultiMatrix(&m);
}

void nl_matrix_project_plane_along_ray(const Plane *p, const Vec3 *from, const Vec3 *to)
{
    Matrix m;
    Vec3 ray;
    float inv, f, d;
    ray.x = to->x - from->x;
    ray.y = to->y - from->y;
    ray.z = to->z - from->z;
    inv = 1.0f / (p->normal.x * ray.x + p->normal.y * ray.y + p->normal.z * ray.z);
    f = p->normal.x * inv;
    m.m[0][0] = 1.0f - ray.x * f;
    m.m[0][1] = -(ray.y * f);
    m.m[0][2] = -(ray.z * f);
    f = p->normal.y * inv;
    m.m[1][0] = -(ray.x * f);
    m.m[1][1] = 1.0f - ray.y * f;
    m.m[1][2] = -(ray.z * f);
    f = p->normal.z * inv;
    m.m[2][0] = -(ray.x * f);
    m.m[2][1] = -(ray.y * f);
    m.m[2][2] = 1.0f - ray.z * f;
    d = math_vec3_dot(&p->point, &p->normal) * inv;
    m.m[3][0] = ray.x * d;
    m.m[3][1] = ray.y * d;
    m.m[3][2] = ray.z * d;
    m.m[0][3] = 0.0f;
    m.m[1][3] = 0.0f;
    m.m[2][3] = 0.0f;
    m.m[3][3] = 1.0f;
    nlMultiMatrix(&m);
    nlTranslateV(from);
}

/* Drop `n` matrices (one when `n` is not positive) without loading the new top.
   Returns 1 when the stack held that many. */
#pragma inline_asm(discard_matrices)
static int discard_matrices(int n, MatrixStack *stack)
{
    CMP/PL R4
    MOV.W @R5+,R6
    BT L1
    MOV #1,R4
L1: MOV.W @R5,R2
    ADD #-2,R5
    CMP/GE R4,R6
    SUB R4,R6
    BT L2
    MOV #0,R6
L2: MOVT R0
    MOV.L @(4,R5),R7
    MOV R6,R4
    SHLL8 R4
    CMP/GE R2,R6
    SHLR2 R4
    MOV.W R6,@R5
    ADD R4,R7
    BT L3
    MOV.L R7,@(8,R5)
L3:
}

int nl_matrix_stack_drop(int n)
{
    return discard_matrices(n, nl_matrix_stacks);
}
