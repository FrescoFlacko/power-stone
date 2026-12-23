/* @unit 0c0abf64-0c0ac7f0 -extra=a=400 -macsave=1 */

#define OWN_g_game_state
#define OWN_g_players
#include "game/globals.h"

typedef struct {
    float m[16];
} Mat;
typedef struct {
    Mat mat[55];
} Form;

typedef struct ObjShort {
    char p00[2];
    signed char cls; /* 0x002 */
    signed char slot; /* 0x003 */
    signed char kind; /* 0x004 */
    char p05[4];
    signed char f09; /* 0x009 */
    char p0a[0x18 - 0x0a];
    struct ObjShort *next; /* 0x018 */
    void *owner_ptr; /* 0x01c */
    Vec3 pos; /* 0x020 */
    int rx; /* 0x02c */
    int ry; /* 0x030 */
    char p34[0x294 - 0x34];
    struct ObjShort *f294[5]; /* 0x294 */
    signed char f2a8; /* 0x2a8 */
    char p2a9[0x2d9 - 0x2a9];
    signed char f2d9; /* 0x2d9 */
    signed char f2da; /* 0x2da */
    char p2db[0x308 - 0x2db];
    struct {
        char p[11];
        signed char f0b;
    } * f308;
    char p30c;
    signed char mode; /* 0x30d */
    char p30e[2];
    signed char contact[2]; /* 0x310 */
    char p312[2];
    signed char f314; /* 0x314 */
} Obj;

typedef struct {
    char p00[2];
    signed char cls; /* 0x002 */
    signed char slot; /* 0x003 */
    signed char kind; /* 0x004 */
    char p05[4];
    signed char f09; /* 0x009 */
    char p0a[0x18 - 0x0a];
    Obj *next; /* 0x018 */
    void *owner_ptr; /* 0x01c */
    Vec3 pos; /* 0x020 */
    int rx; /* 0x02c */
    int ry; /* 0x030 */
    char p34[0x300 - 0x34];
    Form forms[2]; /* 0x300 */
    char p1e80[0x71ba - 0x1e80];
    signed char f71ba; /* 0x71ba */
    char p71bb;
    signed char f71bc; /* 0x71bc */
    char p71bd[0x71c8 - 0x71bd];
    Obj *f71c8; /* 0x71c8 */
    char p71cc[0x71dd - 0x71cc];
    signed char f71dd; /* 0x71dd */
    char p71de[0x71f1 - 0x71de];
    signed char f71f1; /* 0x71f1 */
    char p71f2[0x72d0 - 0x71f2];
} Pl;

typedef struct {
    char pad0[6];
    unsigned char f6;
    char pad7[3];
} ProjDef;

extern Fighter g_players[2];
extern ProjDef g_proj_def_tbl[];
extern GameState g_game_state;

extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern float hit_get_body_top_or_bottom(Fighter *, int);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern float math_vec3_length_fpu(Vec3 *);
extern float _builtin_sqrtf(float);
extern float _builtin_fabsf(float);
extern void obj_update_distance_cull(GameObject *);
extern void obj_update_distance_cull_b(GameObject *);
extern void item_chest_fade_near_camera(GameObject *);

void obj_collect_slot_contacts(Pl *o)
{
    Vec3 v;
    Vec3 hand;
    float pad[5];
    Obj *n;
    Obj *best;
    float bd;
    float d;
    float r;
    Pl *pl;

    math_cos_angle16(0x14000 - o->ry);
    math_sin_angle16(0x14000 - o->ry);
    bd = 9999.0f;
    best = 0;
    for (n = (Obj *)g_obj_class_head[2]; n != 0; n = n->next) {
        switch (n->kind) {
        case 1:
            if (o->f71f1 == 0) {
                if (g_proj_def_tbl[n->f314].f6 == 1) {
                    if (o->kind == 3 || o->kind == 6 || o->kind == 7)
                        continue;
                } else if (g_proj_def_tbl[n->f314].f6 == 2) {
                    if (!(o->kind == 4 || o->kind == 5 || o->kind == 9))
                        continue;
                }
            }
            if (n->mode == 12 || n->mode == 10 || n->mode == 11 || n->mode == 6 || n->mode == 7 ||
                n->mode == 8 || n->mode == 9) {
                thunk_math_mat_get_translate(
                    (Joint *)(&(pl = (Pl *)(&g_players[(unsigned short)o->slot]))
                                   ->forms[pl->f71f1]
                                   .mat[11]),
                    &hand);
                v.x = hand.x - n->pos.x;
                v.y = hand.y - n->pos.y;
                v.z = hand.z - n->pos.z;
                d = math_vec3_length_fpu(&v);
                if (d < 300.0f) {
                    if (d < bd) {
                        bd = d;
                        best = n;
                    }
                }
            } else {
                if (n->mode != 0)
                    continue;
                v.y = o->pos.y - hit_get_body_top_or_bottom((Fighter *)n, 1);
                if (_builtin_fabsf(v.y) < 100.0f) {
                    v.x = n->pos.x - o->pos.x;
                    v.z = n->pos.z - o->pos.z;
                    d = _builtin_sqrtf(v.x * v.x + v.z * v.z);
                    if (g_proj_def_tbl[n->f314].f6 == 2)
                        d -= 100.0f;
                    if (d < 200.0f) {
                        if (d < bd) {
                            bd = d;
                            best = n;
                        }
                    }
                }
            }
            break;
        case 2:
            if (n->mode != 0)
                continue;
            if (o->f71bc == 2) {
                r = 150.0f;
            } else {
                if (g_game_state.stage == 8) {
                    if (o->f71f1 != 0)
                        continue;
                    if (o->kind == 4 || o->kind == 5 || o->kind == 9)
                        continue;
                }
                r = 100.0f;
            }
            {
                float y1, y2, y3, y4;
                y1 = hit_get_body_top_or_bottom((Fighter *)n, 1);
                y2 = hit_get_body_top_or_bottom((Fighter *)o, 1) + 100.0f;
                y3 = hit_get_body_top_or_bottom((Fighter *)n, 0);
                y4 = hit_get_body_top_or_bottom((Fighter *)o, 0) + -100.0f;
                if (y1 < y2 && y3 > y4) {
                    v.x = o->pos.x - n->pos.x;
                    v.z = o->pos.z - n->pos.z;
                    d = _builtin_sqrtf(v.x * v.x + v.z * v.z);
                    if (d < r) {
                        if (d < bd) {
                            bd = d;
                            best = n;
                        }
                    }
                }
            }
            break;
        case 3:
            if (o->f71bc != 2)
                continue;
            if (n->mode != 0)
                continue;
            {
                float y1, y2, y3, y4;
                y1 = hit_get_body_top_or_bottom((Fighter *)n, 1);
                y2 = hit_get_body_top_or_bottom((Fighter *)o, 1) + 100.0f;
                y3 = hit_get_body_top_or_bottom((Fighter *)n, 0);
                y4 = hit_get_body_top_or_bottom((Fighter *)o, 0) + -100.0f;
                if (y1 < y2 && y3 > y4) {
                    v.x = o->pos.x - n->pos.x;
                    v.z = o->pos.z - n->pos.z;
                    d = _builtin_sqrtf(v.x * v.x + v.z * v.z);
                    if (o->f71bc == 2) {
                        if (d < 150.0f) {
                            if (d < bd) {
                                bd = d;
                                best = n;
                            }
                        }
                    }
                }
            }
            break;
        case 4:
            if (n->mode != 0)
                continue;
            v.y = o->pos.y - n->pos.y;
            if (_builtin_fabsf(v.y) < 250.0f) {
                v.x = o->pos.x - n->pos.x;
                v.z = o->pos.z - n->pos.z;
                d = _builtin_sqrtf(v.x * v.x + v.z * v.z);
                if (d < 200.0f && d < bd) {
                    bd = d;
                    best = n;
                }
            }
            break;
        }
    }
    for (n = (Obj *)g_obj_class_head[3]; n != 0; n = n->next) {
        if (n->kind != 6)
            continue;
        if (n->mode == 15) {
            thunk_math_mat_get_translate(
                (Joint *)(&(pl = (Pl *)(&g_players[(unsigned short)o->slot]))
                               ->forms[pl->f71f1]
                               .mat[11]),
                &hand);
            v.x = hand.x - n->pos.x;
            v.y = hand.y - n->pos.y;
            v.z = hand.z - n->pos.z;
            d = math_vec3_length_fpu(&v);
            if (d < 400.0f && d < bd) {
                bd = d;
                best = n;
            }
        } else {
            if (n->mode != 0)
                continue;
            v.y = o->pos.y - hit_get_body_top_or_bottom((Fighter *)n, 1);
            if (_builtin_fabsf(v.y) < 100.0f) {
                v.x = n->pos.x - o->pos.x;
                v.z = n->pos.z - o->pos.z;
                d = _builtin_sqrtf(v.x * v.x + v.z * v.z);
                if (d < 200.0f && d < bd) {
                    bd = d;
                    best = n;
                }
            }
        }
    }
    if (best != 0) {
        best->contact[o->slot] = 1;
    }
    o->f71c8 = best;
}

void stage_update_object_culling(void)
{
    Obj *n;
    n = (Obj *)g_obj_class_head[2];
    while (n != 0) {
        if (n->mode == 0) {
            switch (n->kind) {
            case 1:
                obj_update_distance_cull((GameObject *)n);
                break;
            case 2:
            case 3:
                obj_update_distance_cull_b((GameObject *)n);
                break;
            case 4:
                obj_update_distance_cull((GameObject *)n);
                break;
            case 7:
                item_chest_fade_near_camera((GameObject *)n);
                break;
            case 8:
                obj_update_distance_cull((GameObject *)n);
                break;
            case 17:
                obj_update_distance_cull((GameObject *)n);
                break;
            }
        }
        n = n->next;
    }
}

int pl_can_use_item(Pl *p, Obj *o)
{
    if (o->mode != 0)
        return 0;
    if (p->f71f1 != 0)
        return 1;
    switch (g_proj_def_tbl[o->f314].f6) {
    case 1:
        if (p->kind == 3 || p->kind == 6 || p->kind == 7)
            return 0;
    case 2:
        if (p->kind == 4 || p->kind == 5 || p->kind == 9)
            return 1;
        return 0;
    }
    return 1;
}

Obj *obj_find_contact_player(Obj *o)
{
    int i;
    for (i = 0; i < o->f2a8; i++) {
        if (o->f294[i]->cls == 0)
            return o->f294[i];
    }
    return 0;
}

Pl *obj_find_hitting_player(Obj *o)
{
    int i;
    for (i = 0; i < o->f2a8; i++) {
        if (o->f294[i]->cls == 0) {
            Pl *p = (Pl *)o->f294[i];
            if (p->f09 == 1 && p->f71dd == 22)
                return p;
        }
    }
    return 0;
}

int obj_is_touched_by_landing_player(Obj *o)
{
    int i;
    for (i = 0; i < o->f2a8; i++) {
        Pl *p = (Pl *)o->f294[i];
        if (p->cls == 0 && p->f71ba == 6)
            return 1;
    }
    return 0;
}

int obj_is_touching_kind2(Obj *o)
{
    int i;
    for (i = 0; i < o->f2a8; i++) {
        Obj *p = o->f294[i];
        if (p->cls == 2 && p->kind == 2)
            return 1;
    }
    return 0;
}

int obj_touched_by_slot(Obj *o, signed char slot)
{
    if (o->contact[slot] != 0)
        return 1;
    return 0;
}

int obj_can_interact_rule0(Obj *o, signed char slot)
{
    if (o->f2da == 1)
        return 0;
    return 1;
}

int obj_can_interact_rule1(Obj *o, signed char slot)
{
    if (o->contact[slot] != 0 && o->kind == 2)
        return 1;
    return 0;
}

int obj_can_interact_rule2(Obj *o, signed char slot)
{
    if (o->contact[slot] != 0 && o->kind == 3)
        return 1;
    return 0;
}

int obj_can_interact_rule5(Obj *o, signed char slot)
{
    if (o->kind != 1)
        return 0;
    if (o->f308->f0b != 0)
        return 1;
    return 0;
}

int obj_can_interact_rule6(Obj *o, signed char slot)
{
    if (o->kind == 1 || o->kind == 6)
        return 1;
    return 0;
}

int obj_can_interact_rule7(Obj *o, signed char slot)
{
    return (o->kind == 1) ? 1 : 0;
}

int obj_can_interact_rule9(Obj *o, signed char slot)
{
    if (o->f2d9 == 0)
        return 1;
    return 0;
}

int obj_can_interact_rule10(Obj *o, signed char slot)
{
    return 1;
}

int obj_can_interact_rule11(Obj *o, signed char slot)
{
    if (o->contact[slot] != 0 && o->kind == 4)
        return 1;
    return 0;
}

int obj_can_interact(Obj *o, signed char type, signed char slot)
{
    switch (type) {
    case 0:
        return obj_can_interact_rule0(o, slot);
    case 1:
        return obj_can_interact_rule1(o, slot);
    case 2:
        return obj_can_interact_rule2(o, slot);
    case 5:
        return obj_can_interact_rule5(o, slot);
    case 6:
        return obj_can_interact_rule6(o, slot);
    case 7:
        return obj_can_interact_rule7(o, slot);
    case 9:
        return obj_can_interact_rule9(o, slot);
    case 10:
        return obj_can_interact_rule10(o, slot);
    case 11:
        return obj_can_interact_rule11(o, slot);
    }
    return 0;
}
