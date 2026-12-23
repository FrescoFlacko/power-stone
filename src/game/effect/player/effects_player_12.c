/* @unit 0c0b9ee0-0c0ba090 -macsave=1 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "game/protos.h"

struct EE {
    char p[768];
    char r[1];
    char q[28400];
    signed char sc;
};
struct F {
    char b0;
    char pad[1];
    short w2;
    char p2[16];
    int u20;
    char p3[4];
    float f28, f32, f36;
};
struct N {
    char b0;
    char b1;
    char p0;
    char b3;
    char p1;
    char b5;
    short w6;
    char p2[8];
    void *p16;
    char p3[8];
    void *p28;
    char p4[4];
    float f36;
    char p5[4];
    int i44, i48, i52;
    char p6[24];
    float f80, f84, f88;
    char p7[150];
    short w242;
    char p8[13];
    char b257, b258;
    char p9[477];
    struct F *p736, *p740, *p744;
};
extern char g_players[];
extern char g_spr_bank_player_fx[];
void fx_spawn_16(GameObject *o, char c)
{
    struct N *e;
    if ((e = (struct N *)obj_create(1, 1, 3, 0))) {
        e->b0 = 1;
        e->b1 = 0;
        e->b3 = o->slot;
        e->p16 = fx_update_16;
        e->p28 = o;
        e->w6 = 31;
        e->b5 = 25;
#define ENT ((struct EE *)(g_players + (unsigned short)(o->slot * 29392)))
        thunk_math_mat_get_translate((Joint *)(ENT->r + (short)(ENT->sc * 3520) + 704),
                                     (Vec3 *)((char *)e + 32));
        e->f36 += 50.0f;
        e->i44 = o->rot.x;
        e->i48 = o->rot.y;
        e->i52 = o->rot.z;
        e->f80 = 0.0f;
        e->f84 = 0.0f;
        e->f88 = 0.0f;
        e->w242 = (unsigned char)c;
        e->b257 = 2;
        e->b258 = 2;
        obj_set_record_char((GameObject *)e, 115);
        obj_part_set_model((ObjPart *)e->p736, g_spr_bank_player_fx + (signed char)(o->slot * 24),
                           7);
        e->p736->b0 = 1;
        e->p736->w2 = 15;
        obj_part_set_model((ObjPart *)e->p740, g_spr_bank_player_fx + (signed char)(o->slot * 24),
                           10);
        e->p740->b0 = 1;
        e->p740->w2 = 63;
        e->p740->f28 = 0.0f;
        e->p740->f32 = 0.0f;
        e->p740->f36 = 0.0f;
        e->p740->u20 = 16384;
        obj_part_set_model((ObjPart *)e->p744, g_spr_bank_player_fx + (signed char)(o->slot * 24),
                           8);
        e->p744->b0 = 1;
        e->p744->w2 = 63;
        e->p744->f28 = 0.0f;
        e->p744->f32 = 0.0f;
        e->p744->f36 = 0.0f;
        e->p744->u20 = 16384;
    }
}
