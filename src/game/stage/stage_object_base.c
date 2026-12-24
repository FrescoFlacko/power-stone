/* @unit 0c0abd20-0c0abe44 -macsave=1 */
/* Part transforms of an object: back to zero. */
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
    signed char stage;
};
struct Ent *E(short);
extern struct G g_game_state;
extern struct V g_vec3_zero_339c90, g_vec3_zero_339ca8, g_vec3_one_339c9c;
void stage_obj_load_layout_pos(GameObject *obj)
{
    (*(struct V *)&obj->pos) =
        ((struct Ent *)((char *)g_stage_obj_pos_tbl + (short)(g_game_state.stage * 52)))
            ->p24[((struct EE *)obj->rec)->k];
    (*(struct V *)&obj->rot) =
        ((struct Ent *)((char *)g_stage_obj_pos_tbl + (short)(g_game_state.stage * 52)))
            ->p28[((struct EE *)obj->rec)->k];
}
/* Resets position, rotation and scale of all object parts */
void obj_reset_part_transforms(GameObject *obj)
{
    int i;
    for (i = 0; i < obj->nparts; i++) {
        *(struct V *)((char *)((GameObject **)obj->part)[i] + 4) = g_vec3_zero_339c90;
        *(struct V *)((char *)((GameObject **)obj->part)[i] + 16) = g_vec3_zero_339ca8;
        *(struct V *)((char *)((GameObject **)obj->part)[i] + 28) = g_vec3_one_339c9c;
    }
}
/* Resets position and rotation of all object parts */
void obj_reset_part_pos_rot(GameObject *obj)
{
    int i;
    for (i = 0; i < obj->nparts; i++) {
        *(struct V *)((char *)((GameObject **)obj->part)[i] + 4) = g_vec3_zero_339c90;
        *(struct V *)((char *)((GameObject **)obj->part)[i] + 16) = g_vec3_zero_339ca8;
    }
}
