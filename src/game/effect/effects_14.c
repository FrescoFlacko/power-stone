/* @unit 0c034dd0-0c034eb0 */
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

struct R {
    char b0;
    char b1;
    char b2;
    char b3;
};
struct W {
    short pad;
    short s2;
};
struct O {
    char b0, b1, b2, b3, b4, b5;
    short s6;
    char c8[8];
    void (*fn)(void);
    char c20[8];
    void *p28;
    char c32[48];
    float scale_x, scale_y, scale_z, alpha;
    char c96[140];
    short s236;
    short s238;
    char c240[496];
    struct {
        char b0;
        char x;
        short s2;
    } * p736;
    struct {
        char b0;
        char x;
        short s2;
    } * p740;
};
extern void fx_tick_ryoma_owner_flash(void);
extern char g_spr_bank_player_fx[];
/* Spawns a two-part flash that belongs to owner for timer frames (at least one). It starts hidden;
   fx_tick_ryoma_owner_flash shows it. */
void fx_spawn_ryoma_owner_flash(struct O *owner, int timer)
{
    struct O *obj;
    if (!(obj = (struct O *)obj_create(OBJ_CLASS_FX, 1, 2, 0)))
        return;
    obj->b0 = 1;
    obj->b3 = owner->b3;
    obj->b1 = 0;
    obj->s6 = 1039;
    obj->b5 = 25;
    obj->fn = fx_tick_ryoma_owner_flash;
    obj->scale_z = 1.0f;
    obj->scale_y = 1.0f;
    obj->scale_x = 1.0f;
    obj->alpha = 1.0f;
    obj->p28 = owner;
    obj->s236 = obj->s238 = timer;
    if (!obj->s238)
        obj->s238 = 1;
    obj->p736->b0 = 1;
    obj->p736->s2 = 57;
    obj_part_set_model((ObjPart *)obj->p736, &g_spr_bank_player_fx[(char)(obj->b3 * SPR_BANK_SIZE)],
                       13);
    obj->p740->b0 = 1;
    obj->p740->s2 = 31;
    obj_part_set_model((ObjPart *)obj->p740, &g_spr_bank_player_fx[(char)(obj->b3 * SPR_BANK_SIZE)],
                       14);
}
