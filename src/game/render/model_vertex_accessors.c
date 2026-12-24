/* @unit 0c062a7e-0c062b1c @fill 00 */
/* Reads and writes the position, normal and UV of a model's vertex */
#define OWN_mdl_vtx_get_pos
#define OWN_mdl_vtx_get_uv
#define OWN_mdl_vtx_set_pos
#define OWN_mdl_vtx_set_uv
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    Vec3 pos;
    Vec3 nrm;
    float uv[2];
} Vtx;
typedef struct {
    int flag;
    int pad[6];
    int vflag;
} VtxBits;


int mdl_vtx_get_pos(Vec3 *dest)
{
    *dest = (*(Vtx **)&g_mdl_vtx_src_cursor)->pos;
    return 0;
}

int mdl_vtx_get_normal(Vec3 *dest)
{
    *dest = (*(Vtx **)&g_mdl_vtx_src_cursor)->nrm;
    return 0;
}

int mdl_vtx_get_uv(float *tex_u, float *tex_v)
{
    *tex_u = *(float *)((char *)(*(Vtx **)&g_mdl_vtx_src_cursor) + 24);
    *tex_v = *(float *)((char *)(*(Vtx **)&g_mdl_vtx_src_cursor) + 28);
    return 0;
}

int mdl_vtx_set_pos(Vec3 *source)
{
    (*(Vtx **)&g_mdl_vtx_dst_cursor)->pos = *source;
    ((VtxBits *)(*(Vtx **)&g_mdl_vtx_dst_cursor))->flag |= 1;
    return 0;
}

int mdl_vtx_set_normal(Vec3 *source)
{
    (*(Vtx **)&g_mdl_vtx_dst_cursor)->nrm = *source;
    return 0;
}

int mdl_vtx_set_uv(float *tex_u, float *tex_v)
{
    *(float *)((char *)(*(Vtx **)&g_mdl_vtx_dst_cursor) + 24) = *tex_u;
    *(float *)((char *)(*(Vtx **)&g_mdl_vtx_dst_cursor) + 28) = *tex_v;
    ((VtxBits *)(*(Vtx **)&g_mdl_vtx_dst_cursor))->vflag |= 1;
    return 0;
}
