/* @unit 0c046798-0c046830 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct P {
    char b[16];
    int k;
} P;
extern GameObject *fx_spawn_model_effect(int a, int b, int c, int d, int e, short f, char g, int h,
                                         int i);
/* Spawns a weapon trail (fx_spawn_model_effect) that lives only as long as owner. It stores the owner's
   serial value so that a reused object slot is not mistaken for the original. */
void fx_spawn_linked_effect(int side, int mtx, P *owner, int table, int model, short lifetime,
                            char grow_mode, int pos, int part_pos)
{
    GameObject *obj = fx_spawn_model_effect(side, mtx, table, model, (int)&g_14a788, lifetime,
                                            grow_mode, pos, part_pos);
    if (obj) {
        obj->update = fx_tick_linked_effect;
        obj->owner = (GameObject *)owner;
        obj->rec = (StageRec *)owner->k;
    }
}
/* Runs the trail while the linked object is still the same live object, and destroys it otherwise.
   */
void fx_tick_linked_effect(GameObject *obj)
{
    P *owner = (P *)obj->owner;
    if (!(owner->b[0] && ((int)obj->rec) == owner->k)) {
        obj_destroy(obj);
        return;
    }
    switch (obj->sub) {
    case 0:
        obj->sub = obj->sub + 1;
        break;
    case 1:
        fx_tick_model_effect(obj);
        break;
    }
}
