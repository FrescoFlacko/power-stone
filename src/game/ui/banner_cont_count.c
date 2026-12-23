/* @unit 0c057e28-0c05821c -macsave=1 -extra=a=400 */
#include "game/game.h"

typedef struct {
    float x, y, z;
} Vec3View;
typedef struct {
    int x, y, z;
} Rot3View;
typedef struct {
    unsigned char active; /* 0x00 */
    unsigned char f1;
    short flags; /* 0x02 */
    Vec3View pos; /* 0x04 */
    Rot3View rot; /* 0x10 */
    Vec3View scale; /* 0x1C */
    Vec3View f28; /* 0x28 */
    int f34; /* 0x34 */
    float f38, f3c;
    float a, r, g, b; /* 0x40 */
    float mtx[16]; /* 0x50 */
    int f90; /* 0x90 */
    char p94[0x9C - 0x94];
    void *f9c; /* 0x9C */
} ObjPartView;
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
    signed char fb; /* 0x00B */
    signed char fc;
    signed char fd;
    signed char fe; /* 0x00E */
    signed char ff; /* 0x00F */
    void (*update)(Obj *); /* 0x010 */
    char p14[0x1C - 0x14];
    Obj *owner; /* 0x01C */
    Vec3View pos; /* 0x020 */
    Rot3View rot; /* 0x02C */
    Vec3View vel; /* 0x038 */
    Vec3View acc; /* 0x044 */
    Vec3View scale; /* 0x050 */
    float alpha; /* 0x05C */
    Vec3View tint; /* 0x060 */
    char p6c[0xEC - 0x6C];
    short timer; /* 0x0EC */
    short fee;
    short ff0;
    short ff2;
    char pf4[0x101 - 0xF4];
    signed char f101, f102, f103, f104, f105, f106, f107, f108, f109, f10a;
    char p10b[0x118 - 0x10B];
    int f118; /* 0x118 */
    char p11c[0x274 - 0x11C];
    float f274; /* 0x274 */
    char p278[0x2A8 - 0x278];
    signed char f2a8; /* 0x2A8 */
    char p2a9[0x2D8 - 0x2A9];
    signed char f2d8; /* 0x2D8 */
    signed char f2d9, f2da, f2db;
    signed char nparts; /* 0x2DC */
    char p2dd[0x2E0 - 0x2DD];
    ObjPartView *part[10]; /* 0x2E0 */
    signed char f308[20]; /* 0x308 */
};
extern Obj *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(Obj *o);
extern void obj_part_set_model(ObjPartView *part, void *res, char id);
typedef struct {
    Vec3View pos;
    Vec3View scale; /* 0x0C */
    signed char model; /* 0x18 */
} FontRec;
typedef struct {
    float a, r, g, b;
} ColorView;
extern FontRec k_banner_continue_count_parts[1];
extern ColorView k_banner_continue_count_colors[];
extern Vec3View k_banner_continue_count_scale;
extern char g_res_font[];
extern signed char g_cam_mode10_arg[];
#define g_cam_mode10_arg g_cam_mode10_arg[0]
extern signed char g_game_state[];
#define g_game_state g_game_state[0]
extern int game_play_is_state_07(void);
extern void fx_tick_banner_continue_count(Obj *o);

void fx_tick_banner_continue_count(Obj *o)
{
    int i;

    if (game_play_is_state_07()) {
        o->state = 2;
    }
    switch (o->state) {
    case 0:
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        for (i = 0; i < 2; i++) {
            obj_part_set_model(o->part[i], g_res_font,
                               k_banner_continue_count_parts[o->kind].model + o->fee * 2 + i);
            o->part[i]->active = 0;
            o->part[i]->pos = k_banner_continue_count_parts[o->kind].pos;
            o->part[i]->scale = k_banner_continue_count_parts[o->kind].scale;
            o->part[i]->flags = 287;
            continue;
        }
        o->timer = 1;
        o->fee = g_cam_mode10_arg;
        o->state++;
    case 1:
        if (g_game_state != 7) {
            o->state++;
        }
        if (o->fee > 9) {
            o->visible = 0;
        } else {
            o->visible = 1;
        }
        if (o->fee != g_cam_mode10_arg) {
            o->fee = g_cam_mode10_arg;
            for (i = 0; i < 2; i++) {
                obj_part_set_model(o->part[i], g_res_font,
                                   k_banner_continue_count_parts[o->kind].model + o->fee * 2 + i);
                o->part[i]->active = 0;
                o->part[i]->pos = k_banner_continue_count_parts[o->kind].pos;
                o->part[i]->scale = k_banner_continue_count_parts[o->kind].scale;
                if (i == 0) {
                    o->part[i]->flags = 0x71F;
                    o->part[i]->a = k_banner_continue_count_colors[o->fee].a;
                } else {
                    o->part[i]->flags = 0x31F;
                }
                o->part[i]->r = k_banner_continue_count_colors[o->fee].r;
                o->part[i]->g = k_banner_continue_count_colors[o->fee].g;
                o->part[i]->b = k_banner_continue_count_colors[o->fee].b;
            }
            o->timer = 1;
            o->sub = 0;
        }
        switch (o->sub) {
        case 0:
            if (--o->timer == 0) {
                o->timer = 1;
                o->sub++;
            }
            break;
        case 1:
            if (--o->timer == 0) {
                o->part[0]->active = 1;
                o->part[1]->active = 1;
                o->part[0]->pos.z = 0.0f;
                o->part[1]->pos.z = 0.0f;
                o->part[0]->scale.z = 1.0f;
                o->part[1]->scale.z = 1.0f;
                o->sub++;
            }
            break;
        case 2:
            o->part[0]->pos.z -= 0.19999999f;
            o->part[1]->pos.z -= 0.19999999f;
            if (o->part[1]->pos.z <= -5.0f) {
                o->sub++;
            }
            break;
        case 3:
            o->part[0]->scale.z -= 0.04f;
            o->part[1]->scale.z -= 0.04f;
            if (o->part[1]->scale.z < 0.0f) {
                o->timer = 60;
                o->sub++;
            }
            break;
        case 4:
            if (--o->timer == 0) {
                o->state++;
            }
            break;
        }
        return;
    default:
        obj_destroy(o);
        break;
    }
}

void fx_spawn_banner_continue_count(void)
{
    Obj *o;
    Vec3View v;

    v = k_banner_continue_count_scale;
    if ((o = obj_create(6, 1, 2, 0)) != 0) {
        o->active = 1;
        o->kind = 0;
        o->update = fx_tick_banner_continue_count;
        o->scale = v;
    }
}
