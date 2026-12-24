/* @unit 0c0b9ee0-0c0ba090 -macsave=1 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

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
    float scale_x, scale_y, scale_z;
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
    float pos_y;
    char p5[4];
    int i44, i48, i52;
    char p6[24];
    float scale_x, scale_y, scale_z;
    char p7[150];
    short w242;
    char p8[13];
    char b257, b258;
    char p9[477];
    struct F *p736, *p740, *p744;
};
extern char g_players[];
extern char g_spr_bank_player_fx[];
/* Spawns shot 16 at the owner's body with attack record 115 and three parts, two of which start at
   zero size. Here variant is stored for fx_update_16. The struct fields are named by offset or width
   because this file's types are still generic. */
void fx_spawn_16(GameObject *obj, char variant)
{
    struct N *effect;
    if ((effect = (struct N *)obj_create(OBJ_CLASS_FIGHTER_FX, 1, 3, 0))) {
        effect->b0 = 1;
        effect->b1 = 0;
        effect->b3 = obj->slot;
        effect->p16 = fx_update_16;
        effect->p28 = obj;
        effect->w6 = 31;
        effect->b5 = 25;
#define ENT ((struct EE *)(g_players + (unsigned short)(obj->slot * 29392)))
        thunk_math_mat_get_translate((Joint *)(ENT->r + (short)(ENT->sc * 3520) + 704),
                                     (Vec3 *)((char *)effect + 32));
        effect->pos_y += 50.0f;
        effect->i44 = obj->rot.x;
        effect->i48 = obj->rot.y;
        effect->i52 = obj->rot.z;
        effect->scale_x = 0.0f;
        effect->scale_y = 0.0f;
        effect->scale_z = 0.0f;
        effect->w242 = (unsigned char)variant;
        effect->b257 = 2;
        effect->b258 = 2;
        obj_set_record_char((GameObject *)effect, 115);
        obj_part_set_model((ObjPart *)effect->p736,
                           g_spr_bank_player_fx + (signed char)(obj->slot * SPR_BANK_SIZE), 7);
        effect->p736->b0 = 1;
        effect->p736->w2 = 15;
        obj_part_set_model((ObjPart *)effect->p740,
                           g_spr_bank_player_fx + (signed char)(obj->slot * SPR_BANK_SIZE), 10);
        effect->p740->b0 = 1;
        effect->p740->w2 = 63;
        effect->p740->scale_x = 0.0f;
        effect->p740->scale_y = 0.0f;
        effect->p740->scale_z = 0.0f;
        effect->p740->u20 = 16384;
        obj_part_set_model((ObjPart *)effect->p744,
                           g_spr_bank_player_fx + (signed char)(obj->slot * SPR_BANK_SIZE), 8);
        effect->p744->b0 = 1;
        effect->p744->w2 = 63;
        effect->p744->scale_x = 0.0f;
        effect->p744->scale_y = 0.0f;
        effect->p744->scale_z = 0.0f;
        effect->p744->u20 = 16384;
    }
}
