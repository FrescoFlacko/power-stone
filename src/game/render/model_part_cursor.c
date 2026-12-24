/* @unit 0c06231c-0c062a7e -macsave=1 -extra=a=400 */
/* Assigns models to object parts and walks a model's vertices */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    char p0[2];
    short count; /* 0x02 */
    int f4;
    void **list; /* 0x08 */
    int fc;
    Vec3 *pos; /* 0x10 */
    Vec3 *rot; /* 0x14 */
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
    Vec3 *body_pos; /* 0x28 */
    Vec3 *face_pos; /* 0x2C */
    Vec3 *face_rot; /* 0x30 */
    int nface; /* 0x34 */
    Pair *face_parents; /* 0x38 */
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

/* Changes the model of an object part */
int obj_part_change_model(ObjPart *part, Table *table, unsigned char i)
{
    mdl_slot_set_model((Slot *)&part->model, table, i);
    if (!(*(Slot *)&part->model).cur) {
        return 1;
    }
    return 0;
}

int obj_part_set_model(ObjPart *part, Table *table, unsigned char i)
{
    mdl_slot_set_model((Slot *)&part->model, table, i);
    if (!(*(Slot *)&part->model).cur) {
        return 1;
    }
    part->pos = k_obj_part_set_model_pos;
    part->scale = k_obj_part_set_model_scale;
    part->vel = k_obj_part_set_model_pos;
    (*(Vec3 *)&part->rot) = k_obj_part_zero_rot;
    (*(Vec3 *)&part->rvel) = k_obj_part_zero_rot;
    part->mtx_ptr = 0;
    return 0;
}

/* Sets the model of an object part and keeps its pose */
int obj_part_set_model_with_pose(ObjPart *part, Table *table, unsigned char i)
{
    mdl_slot_set_model((Slot *)&part->model, table, i);
    if (!(*(Slot *)&part->model).cur) {
        return 1;
    }
    if (table->pos) {
        part->pos = table->pos[i];
    }
    if (table->rot) {
        (*(Vec3 *)&part->rot) = table->rot[i];
    }
    part->scale = k_obj_part_set_model_scale;
    part->vel = k_obj_part_set_model_pos;
    (*(Vec3 *)&part->rvel) = k_obj_part_zero_rot;
    part->mtx_ptr = 0;
    return 0;
}

/* Sets only the model pointer of an object part */
int obj_part_set_model_only(ObjPart *part, Table *table, unsigned char i)
{
    mdl_slot_set_model((Slot *)&part->model, table, i);
    return 0;
}

/* Sets the model of an object part and resets its pose */
int obj_part_set_model_reset_pose(ObjPart *part, Table *table, unsigned char i)
{
    if (obj_part_set_model_only(part, table, i)) {
        return 1;
    }
    part->pos = k_obj_part_set_model_pos;
    part->scale = k_obj_part_set_model_scale;
    part->vel = k_obj_part_set_model_pos;
    (*(Vec3 *)&part->rot) = k_obj_part_zero_rot;
    (*(Vec3 *)&part->rvel) = k_obj_part_zero_rot;
    part->mtx_ptr = 0;
    return 0;
}

/* Sets the model of a model slot */
void mdl_slot_set_model(Slot *slot, Table *table, unsigned char i)
{
    if (i < table->count)
        slot->cur = table->list[i];
    else
        slot->cur = 0;
}

void mdl_part_link_set(Link *link, void *table, int model_id)
{
    link->table = table;
    link->id = model_id;
}

#define PLTEX(p, a) \
    ((PlTex *)((char *)g_res_pl_textures + (short)((p)->slot * 240) + (signed char)((a)*24)))

/* Initialises the model parts of a fighter */
void pl_init_model_parts(Fighter *fighter, Info *info0, Info *info1)
{
    int form;
    int i;
    register Joint *j;
    Joint *par;
    Info *info;

    fighter->nbody[0] = fighter->nbody[1] = 19;
    fighter->nhand_r[0] = fighter->nhand_r[1] = 2;
    fighter->nhand_l[0] = fighter->nhand_l[1] = 4;
    fighter->nextra[0] = fighter->nextra[1] = 4;

    info = info0;
    for (form = 0; form < 2; form++) {
        for (i = 0; i < 19; i++) {
            int k;
            int parent;
            j = &fighter->body[form][i];
            if (fighter->chara != CHARA_VALGAS_BOSS) {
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
            j->rest_parent_set = j->parent_set = k;
            j->rest_parent_index = j->parent_index = parent;
            j->node = PLTEX(fighter, form)->e0[0].list[i];
            j->rest_pos = j->pos = info->body_pos[i];
            j->rest_scale = (*(Vec3 *)&j->rot) = k_pl_joint_zero_scale;
        }
        fighter->nface[form] = info->nface;
        for (i = 0; i < info->nface; i++) {
            j = &fighter->face[form][i];
            j->rest_parent_set = j->parent_set = info->face_parents[i].a;
            j->rest_parent_index = j->parent_index = info->face_parents[i].b;
            j->node = PLTEX(fighter, form)->e1[0].list[i];
            j->rest_pos = j->pos = info->face_pos[i];
            j->rest_scale = (*(Vec3 *)&j->rot) = info->face_rot[i];
        }
        for (i = 0; i < 2; i++) {
            j = &fighter->hand_r[form][i];
            j->rest_parent_set = j->parent_set = 0;
            j->rest_parent_index = j->parent_index = 4;
            j->node = PLTEX(fighter, form)->e2[0].list[i];
            j->rest_pos = j->pos = k_pl_joint_zero_pos;
            j->rest_scale = (*(Vec3 *)&j->rot) = k_pl_joint_zero_scale;
        }
        for (i = 0; i < 4; i++) {
            j = &fighter->hand_l[form][i];
            j->rest_parent_set = j->parent_set = 0;
            j->rest_parent_index = j->parent_index = 8;
            j->node = PLTEX(fighter, form)->e3[0].list[i];
            j->rest_pos = j->pos = k_pl_joint_zero_pos;
            j->rest_scale = (*(Vec3 *)&j->rot) = k_pl_joint_zero_scale;
        }
        for (i = 0; i < 4; i++) {
            j = &fighter->extra[form][i];
            j->rest_parent_set = j->parent_set = 0;
            j->rest_parent_index = j->parent_index = 12;
            j->node = PLTEX(fighter, form)->e4[0].list[i];
            j->rest_pos = j->pos = k_pl_joint_zero_pos;
            j->rest_scale = (*(Vec3 *)&j->rot) = k_pl_joint_zero_scale;
        }
        info = info1;
    }

    for (form = 0; form < 2; form++) {
        fighter->power_form = form;
        j = fighter->face[form];
        for (i = 0; i < fighter->nface[form]; i++, j++) {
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
                par = pl_get_part_by_type(fighter, par->parent_set, par->parent_index);
            }
        }
    }
    fighter->power_form = 0;
}

int mdl_vtx_iter_begin(int *source, int *dest)
{
    g_mdl_vtx_src_cursor = source;
    g_mdl_vtx_src_cursor += 6;
    g_mdl_vtx_dst_cursor = dest;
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
