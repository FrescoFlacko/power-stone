/* @unit 0c0abd20-0c0abe44 -macsave=1 */
/* _quick_odd_mvn */
#define OWN_g_game_state
#include "game/globals.h"
#include "game/protos.h"

struct V {
    int a, b, c;
};
struct Ent {
    char p[24];
    struct V *p24;
    struct V *p28;
    char q[20];
};
struct EE {
    char p[2];
    signed char k;
};
struct G {
    char p[37];
    signed char i;
};
struct Ent *E(short);
extern struct G g_game_state;
extern struct V g_vec3_zero_339c90, g_vec3_zero_339ca8, g_vec3_one_339c9c;
void stage_obj_load_layout_pos(GameObject *o)
{
    (*(struct V *)&o->pos) =
        ((struct Ent *)((char *)g_stage_obj_pos_tbl + (short)(g_game_state.i * 52)))
            ->p24[((struct EE *)o->rec)->k];
    (*(struct V *)&o->rot) =
        ((struct Ent *)((char *)g_stage_obj_pos_tbl + (short)(g_game_state.i * 52)))
            ->p28[((struct EE *)o->rec)->k];
}
void obj_reset_part_transforms(GameObject *o)
{
    int i;
    for (i = 0; i < o->nparts; i++) {
        *(struct V *)((char *)((GameObject **)o->part)[i] + 4) = g_vec3_zero_339c90;
        *(struct V *)((char *)((GameObject **)o->part)[i] + 16) = g_vec3_zero_339ca8;
        *(struct V *)((char *)((GameObject **)o->part)[i] + 28) = g_vec3_one_339c9c;
    }
}
void obj_reset_part_pos_rot(GameObject *o)
{
    int i;
    for (i = 0; i < o->nparts; i++) {
        *(struct V *)((char *)((GameObject **)o->part)[i] + 4) = g_vec3_zero_339c90;
        *(struct V *)((char *)((GameObject **)o->part)[i] + 16) = g_vec3_zero_339ca8;
    }
}
