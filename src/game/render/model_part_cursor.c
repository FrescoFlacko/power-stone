/* @unit 0c06231c-0c062a7e -macsave=1 -extra=a=400 */
#include "game/globals.h"

typedef struct {
    char p0[2];
    short count; /* 0x02 */
    int f4;
    void **list; /* 0x08 */
    int fc;
    Vec3 *f10; /* 0x10 */
    Vec3 *f14; /* 0x14 */
} Table;
typedef struct {
    void *cur; /* 0x00 */
    char p4[4];
    Table *table; /* 0x08 */
} Slot;
typedef struct {
    char p0[2];
    short id; /* 0x02 */
    char p4[4];
    void *table; /* 0x08 */
} Link;
typedef struct {
    signed char a;
    signed char b;
} Pair;
typedef struct {
    char p00[0x28];
    Vec3 *f28; /* 0x28 */
    Vec3 *f2c; /* 0x2C */
    Vec3 *f30; /* 0x30 */
    int f34; /* 0x34 */
    Pair *f38; /* 0x38 */
} Info;
typedef struct {
    char p0[8];
    void **list; /* 0x08 */
    char pc[12];
} TexEntry;
typedef struct {
    TexEntry e0[2];
    TexEntry e1[2];
    TexEntry e2[2];
    TexEntry e3[2];
    TexEntry e4[2];
} PlTex;

extern PlTex g_res_pl_textures[];
extern Joint *pl_get_part_by_type(Fighter *p, int kind, int idx);


void mdl_slot_set_model(Slot *s, Table *t, unsigned char i);
int obj_part_set_model_only(ObjPart *p, Table *t, unsigned char i);

int obj_part_change_model(ObjPart *p, Table *t, unsigned char i)
{
    mdl_slot_set_model((Slot *)&p->model, t, i);
    if (!(*(Slot *)&p->model).cur) {
        return 1;
    }
    return 0;
}

int obj_part_set_model(ObjPart *p, Table *t, unsigned char i)
{
    mdl_slot_set_model((Slot *)&p->model, t, i);
    if (!(*(Slot *)&p->model).cur) {
        return 1;
    }
    p->pos = k_obj_part_set_model_pos;
    p->scale = k_obj_part_set_model_scale;
    p->vel = k_obj_part_set_model_pos;
    (*(Vec3 *)&p->rot) = k_obj_part_zero_rot;
    (*(Vec3 *)&p->rvel) = k_obj_part_zero_rot;
    p->mtx_ptr = 0;
    return 0;
}

int obj_part_set_model_with_pose(ObjPart *p, Table *t, unsigned char i)
{
    mdl_slot_set_model((Slot *)&p->model, t, i);
    if (!(*(Slot *)&p->model).cur) {
        return 1;
    }
    if (t->f10) {
        p->pos = t->f10[i];
    }
    if (t->f14) {
        (*(Vec3 *)&p->rot) = t->f14[i];
    }
    p->scale = k_obj_part_set_model_scale;
    p->vel = k_obj_part_set_model_pos;
    (*(Vec3 *)&p->rvel) = k_obj_part_zero_rot;
    p->mtx_ptr = 0;
    return 0;
}

int obj_part_set_model_only(ObjPart *p, Table *t, unsigned char i)
{
    mdl_slot_set_model((Slot *)&p->model, t, i);
    return 0;
}

int obj_part_set_model_reset_pose(ObjPart *p, Table *t, unsigned char i)
{
    if (obj_part_set_model_only(p, t, i)) {
        return 1;
    }
    p->pos = k_obj_part_set_model_pos;
    p->scale = k_obj_part_set_model_scale;
    p->vel = k_obj_part_set_model_pos;
    (*(Vec3 *)&p->rot) = k_obj_part_zero_rot;
    (*(Vec3 *)&p->rvel) = k_obj_part_zero_rot;
    p->mtx_ptr = 0;
    return 0;
}

void mdl_slot_set_model(Slot *s, Table *t, unsigned char i)
{
    if (i < t->count)
        s->cur = t->list[i];
    else
        s->cur = 0;
}

void mdl_part_link_set(Link *l, void *t, int id)
{
    l->table = t;
    l->id = id;
}

#define PLTEX(p, a) \
    ((PlTex *)((char *)g_res_pl_textures + (short)((p)->slot * 240) + (signed char)((a)*24)))

void pl_init_model_parts(Fighter *p, Info *c0, Info *c1)
{
    int a;
    int i;
    register Joint *j;
    Joint *par;
    Info *info;

    p->nbody[0] = p->nbody[1] = 19;
    p->nhand_r[0] = p->nhand_r[1] = 2;
    p->nhand_l[0] = p->nhand_l[1] = 4;
    p->nextra[0] = p->nextra[1] = 4;

    info = c0;
    for (a = 0; a < 2; a++) {
        for (i = 0; i < 19; i++) {
            int k;
            int parent;
            j = &p->body[a][i];
            if (p->chara != 10) {
                parent = k_pl_joint_parents[i];
            } else {
                parent = k_pl_power_joint_parents[i];
            }
            if (parent == 128) {
                k = -1;
                parent = -1;
            } else {
                k = 0;
            }
            j->f44 = j->parent_set = k;
            j->f45 = j->parent_index = parent;
            j->node = PLTEX(p, a)->e0[0].list[i];
            j->rest_pos = j->pos = info->f28[i];
            j->rest_scale = (*(Vec3 *)&j->rot) = k_pl_joint_zero_scale;
        }
        p->nface[a] = info->f34;
        for (i = 0; i < info->f34; i++) {
            j = &p->face[a][i];
            j->f44 = j->parent_set = info->f38[i].a;
            j->f45 = j->parent_index = info->f38[i].b;
            j->node = PLTEX(p, a)->e1[0].list[i];
            j->rest_pos = j->pos = info->f2c[i];
            j->rest_scale = (*(Vec3 *)&j->rot) = info->f30[i];
        }
        for (i = 0; i < 2; i++) {
            j = &p->hand_r[a][i];
            j->f44 = j->parent_set = 0;
            j->f45 = j->parent_index = 4;
            j->node = PLTEX(p, a)->e2[0].list[i];
            j->rest_pos = j->pos = k_pl_joint_zero_pos;
            j->rest_scale = (*(Vec3 *)&j->rot) = k_pl_joint_zero_scale;
        }
        for (i = 0; i < 4; i++) {
            j = &p->hand_l[a][i];
            j->f44 = j->parent_set = 0;
            j->f45 = j->parent_index = 8;
            j->node = PLTEX(p, a)->e3[0].list[i];
            j->rest_pos = j->pos = k_pl_joint_zero_pos;
            j->rest_scale = (*(Vec3 *)&j->rot) = k_pl_joint_zero_scale;
        }
        for (i = 0; i < 4; i++) {
            j = &p->extra[a][i];
            j->f44 = j->parent_set = 0;
            j->f45 = j->parent_index = 12;
            j->node = PLTEX(p, a)->e4[0].list[i];
            j->rest_pos = j->pos = k_pl_joint_zero_pos;
            j->rest_scale = (*(Vec3 *)&j->rot) = k_pl_joint_zero_scale;
        }
        info = c1;
    }

    for (a = 0; a < 2; a++) {
        p->power_form = a;
        j = p->face[a];
        for (i = 0; i < p->nface[a]; i++, j++) {
            par = j;
            while (1) {
                if (par->parent_set == -1) {
                    j->kind = -1;
                    j->sub = -1;
                    break;
                }
                if (par->parent_set == 2) {
                    j->kind = 2;
                    j->sub = par->parent_index;
                    break;
                }
                if (par->parent_set == 3) {
                    j->kind = 3;
                    j->sub = par->parent_index;
                    break;
                }
                if (par->parent_set == 4) {
                    j->kind = 4;
                    j->sub = par->parent_index;
                    break;
                }
                par = pl_get_part_by_type(p, par->parent_set, par->parent_index);
            }
        }
    }
    p->power_form = 0;
}

int mdl_vtx_iter_begin(int *src, int *dst)
{
    g_mdl_vtx_src_cursor = src;
    g_mdl_vtx_src_cursor += 6;
    g_mdl_vtx_dst_cursor = dst;
    g_mdl_vtx_dst_cursor += 6;
    g_mdl_vtx_src_save = g_mdl_vtx_src_cursor;
    g_mdl_vtx_dst_save = g_mdl_vtx_dst_cursor;
    g_mdl_vtx_in_strip = 0;
    return 0;
}

int mdl_vtx_iter_next(void)
{
    g_mdl_vtx_src_cursor = g_mdl_vtx_src_save;
    g_mdl_vtx_dst_cursor = g_mdl_vtx_dst_save;
    while (1) {
        if (!g_mdl_vtx_in_strip) {
            if (*g_mdl_vtx_src_cursor == 0) {
                return -1;
            }
            if (*g_mdl_vtx_src_cursor < 0) {
                g_mdl_vtx_src_cursor += 20;
                g_mdl_vtx_dst_cursor += 20;
            }
            if (*g_mdl_vtx_src_cursor++ & 0x10) {
                g_mdl_vtx_limit = *g_mdl_vtx_src_cursor;
                g_mdl_vtx_src_cursor++;
            } else {
                g_mdl_vtx_limit = *g_mdl_vtx_src_cursor * 3;
                g_mdl_vtx_src_cursor++;
            }
            g_mdl_vtx_dst_cursor += 2;
            g_mdl_vtx_in_strip = 1;
            g_mdl_vtx_count = 0;
        }
        if (*g_mdl_vtx_src_cursor & 1) {
            g_mdl_vtx_src_save = g_mdl_vtx_src_cursor;
            g_mdl_vtx_dst_save = g_mdl_vtx_dst_cursor;
            g_mdl_vtx_src_save += 8;
            g_mdl_vtx_dst_save += 8;
            g_mdl_vtx_count += 1;
            if (g_mdl_vtx_count >= g_mdl_vtx_limit) {
                g_mdl_vtx_in_strip = 0;
            }
            return 0;
        } else {
            g_mdl_vtx_src_cursor += 2;
            g_mdl_vtx_dst_cursor += 2;
            g_mdl_vtx_src_save = g_mdl_vtx_src_cursor;
            g_mdl_vtx_dst_save = g_mdl_vtx_dst_cursor;
            g_mdl_vtx_count += 1;
            if (g_mdl_vtx_count >= g_mdl_vtx_limit) {
                g_mdl_vtx_in_strip = 0;
            }
        }
    }
}
