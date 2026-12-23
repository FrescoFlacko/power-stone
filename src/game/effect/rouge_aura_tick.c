/* @unit 0c03cc48-0c03cf50 -macsave=1 */
#define OWN_g_players
#define OWN_mdl_vtx_iter_begin
#include "game/globals.h"
#include "game/protos.h"

typedef struct Obj Obj;
struct Obj {
    unsigned char active; /* 0x000 */
    unsigned char visible; /* 0x001 */
    unsigned char cls;
    signed char id; /* 0x003 */
    signed char kind; /* 0x004 */
    unsigned char prio; /* 0x005 */
    short flags; /* 0x006 */
    signed char state; /* 0x008 */
    signed char sub; /* 0x009 */
    signed char step; /* 0x00A */
    char p0b[0x10 - 0x0B];
    void (*update)(Obj *); /* 0x010 */
    char p14[0x1C - 0x14];
    Fighter *owner; /* 0x01C */
    Vec3 pos; /* 0x020 */
    Rot3 rot; /* 0x02C */
    Vec3 vel; /* 0x038 */
    Vec3 acc; /* 0x044 */
    Vec3 scale; /* 0x050 */
    float alpha; /* 0x05C */
    Vec3 tint; /* 0x060 */
    char p6c[0xEC - 0x6C];
    short timer; /* 0x0EC */
    short fee;
    short ff0;
    short ff2;
    char pf4[0x2DC - 0xF4];
    signed char nparts; /* 0x2DC */
    char p2dd[3];
    ObjPart *part[10]; /* 0x2E0 */
    struct Wave {
        int f0;
        int odd; /* 0x30C */
        int base; /* 0x310 */
        int angle; /* 0x314 */
    } wave; /* 0x308 */
};
extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern void mdl_vtx_iter_begin(int *model, int arg);

void fx_wave_model_rouge_aura(Obj *o)
{
    Vec3 v;
    ObjPart *part;
    struct Wave *w;

    w = &o->wave;
    part = o->part[0];
    w->base += 0xE38;
    w->angle = w->base;
    w->odd = 0;
    mdl_vtx_iter_begin(*(*(int ***)&g_spr_bank_player_fx_loaded[o->id].loaded), part->model);
    while (!mdl_vtx_iter_next()) {
        mdl_vtx_get_pos(&v);
        v.y += math_sin_angle16(w->angle) * 30.0f;
        mdl_vtx_set_pos(&v);
        if (w->odd) {
            w->angle += 0x2AAA;
        }
        w->odd = 1 - w->odd;
    }
}

void fx_tick_rouge_aura(Obj *o)
{
    Fighter *owner;

    owner = o->owner;
    if (owner == 0) {
        obj_destroy((GameObject *)o);
        return;
    }
    o->visible = owner->visible;
    switch (o->state) {
    case 0:
        o->state++;
        switch (o->kind) {
        case 0:
        case 1:
            o->timer = 0;
            break;
        case 2:
            o->timer = 70;
            break;
        case 3:
            o->timer = 600;
            break;
        }
    case 1:
        fx_wave_model_rouge_aura(o);
        switch (o->kind) {
        case 0:
        case 1:
            o->rot = owner->rot;
            o->pos = owner->pos;
            o->timer++;
            if (owner->state_id == 11) {
                if (owner->step < 2) {
                    return;
                }
            }
            o->state++;
            break;
        case 2:
            o->rot = owner->rot;
            thunk_math_mat_get_translate(
                &PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form][2], &o->pos);
            o->pos.y -= 28.0f;
            o->pos.x += math_sin_angle16(o->rot.y + 0x4000) * 30.0f;
            o->pos.z += math_cos_angle16(o->rot.y + 0x4000) * 30.0f;
            if (--o->timer != 0) {
                if (owner->state_id == 22) {
                    return;
                }
            }
            o->state++;
            break;
        case 3:
            o->rot = owner->rot;
            thunk_math_mat_get_translate(
                &PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form][2], &o->pos);
            o->pos.y -= 35.0f;
            if (owner->state_id != 21) {
                o->state++;
            }
            break;
        }
        break;
    default:
        obj_destroy((GameObject *)o);
        break;
    }
}
