/* @unit 0c0ac7f0-0c0ac8dc */
/* Builds the objects of a stage from its layout table. */
#define OWN_g_game_state
#include "game/globals.h"
#include "game/protos.h"

struct R {
    char t;
    char pad[12];
};
struct T {
    struct R *p;
    int n;
};
struct G {
    char pad[37];
    char stage;
};
extern struct G g_game_state;
extern struct T g_stage_layout_tbl[];
extern void stage_spawn_type03(struct R *r);
extern void stage_spawn_type12(struct R *r);
extern void stage_spawn_type08(struct R *r);
extern void stage_spawn_gimmick_by_kind(struct R *r);
/* Creates every entry of the layout by its object type. */
void stage_spawn_layout_objects(void)
{
    register struct R *rec;
    char i;
    rec = g_stage_layout_tbl[g_game_state.stage].p;
    for (i = 0; i < g_stage_layout_tbl[g_game_state.stage].n; rec++, i++) {
        switch (rec->t) {
        case 1:
            stage_spawn_type01((StageRec *)rec);
            break;
        case 2:
            stage_spawn_type02((StageRec *)rec);
            break;
        case 3:
            stage_spawn_type03(rec);
            break;
        case 4:
            stage_spawn_type04((StageRec *)rec);
            break;
        case 11:
            stage_spawn_type11((StageRec *)rec);
            break;
        case 12:
            stage_spawn_type12(rec);
            break;
        case 8:
            stage_spawn_type08(rec);
            break;
        case 13:
            stage_spawn_gimmick_by_kind(rec);
            break;
        case 15:
            stage_spawn_gimmick_by_kind(rec);
            break;
        }
    }
}
