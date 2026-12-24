/* @unit 0c0dce80-0c0dd0d0 @fill 00:0009 -align16 */
typedef struct {
    float x, y, z;
} Vec3;
typedef struct {
    int a, b, c, d;
} Quad;
typedef struct {
    float pad[9];
    float near_z;
    float far_z;
} ViewClip;
typedef struct {
    int type;
    int val;
    int pad[17];
    int size;
} Mesh;
extern Quad *g_kamui_list_write_ptrs;
extern Quad g_nl_list_counter_snapshot;
extern float g_d648;
extern void *g_cf80;
extern float g_cca4;
extern float g_cf68;
extern float g_6ac4;
extern float g_6ac8;
extern ViewClip g_cc80;
extern void nl_objasm_draw_obj_spd_ofst(void);
extern int nl_objasm_draw_obj_spd(void);
extern void *g_nl_vtxcol_draw_func;
extern void nlPushMatrix(void *);
extern void nlMultiMatrixRevOrder8(void *);
extern void nlCalcPoint(const void *, Vec3 *);
extern void nlPopMatrix(int);

void nl_select_vtxcol_draw_mode(int mode)
{
    if (mode == 0)
        g_nl_vtxcol_draw_func = 0;
    else if (mode == 1)
        g_nl_vtxcol_draw_func = (void *)((char *)nl_objasm_draw_obj_spd +
                                         10); /* 0c0e94ca: the entry after ten bytes of lead-in */
    else if (mode == 2)
        g_nl_vtxcol_draw_func = (void *)nl_objasm_draw_obj_spd_ofst;
}

void nl_vertex_usage_begin(void)
{
    g_nl_list_counter_snapshot.a = g_kamui_list_write_ptrs->a;
    g_nl_list_counter_snapshot.b = g_kamui_list_write_ptrs->b;
    g_nl_list_counter_snapshot.c = g_kamui_list_write_ptrs->c;
    g_nl_list_counter_snapshot.d = g_kamui_list_write_ptrs->d;
}

void nl_vertex_usage_get(int *p0, int *p1, int *p2, int *p3)
{
    *p0 = g_kamui_list_write_ptrs->a - g_nl_list_counter_snapshot.a;
    *p1 = g_kamui_list_write_ptrs->b - g_nl_list_counter_snapshot.b;
    *p2 = g_kamui_list_write_ptrs->c - g_nl_list_counter_snapshot.c;
    *p3 = g_kamui_list_write_ptrs->d - g_nl_list_counter_snapshot.d;
}

int nl_model_is_visible(void *obj)
{
    Vec3 pt;
    register float k, x, z;
    float r;
    r = *(float *)((char *)obj + 20) * g_d648;
    nlPushMatrix(0);
    nlMultiMatrixRevOrder8(&g_cf80);
    nlCalcPoint((char *)obj + 8, &pt);
    nlPopMatrix(1);
    x = pt.x;
    if (x + r < g_cca4)
        return 0;
    k = r * g_cf68;
    if (pt.y <= -k)
        return 0;
    z = pt.z;
    if (z <= -(r * g_cf68))
        return 0;
    if (g_6ac4 * x + r * g_cf68 <= pt.y)
        return 0;
    if (g_6ac8 * x + r * g_cf68 <= z)
        return 0;
    return 1;
}

int nl_model_is_visible_near_far(void *obj)
{
    Vec3 pt;
    register float k, x, z;
    float r;
    r = *(float *)((char *)obj + 20) * g_d648;
    nlPushMatrix(0);
    nlMultiMatrixRevOrder8(&g_cf80);
    nlCalcPoint((char *)obj + 8, &pt);
    nlPopMatrix(1);
    x = pt.x;
    if (x + r < g_cc80.near_z)
        return 0;
    if (x - r > g_cc80.far_z)
        return 0;
    k = r * g_cf68;
    if (pt.y <= -k)
        return 0;
    z = pt.z;
    if (z <= -(r * g_cf68))
        return 0;
    if (g_6ac4 * x + r * g_cf68 <= pt.y)
        return 0;
    if (g_6ac8 * x + r * g_cf68 <= z)
        return 0;
    return 1;
}

int nl_model_get_trailer_value(int *p)
{
    int t;
    if (*p < 0 || p[6] == 0)
        return 0;
    p += 6;
    for (;;) {
        Mesh *q = (Mesh *)p;
        p = (int *)((char *)p + 80);
        p = (int *)((char *)p + q->size);
        t = *p;
        if (t == 0)
            break;
    }
    return p[1];
}
