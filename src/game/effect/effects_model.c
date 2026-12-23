/* @unit 0c046798-0c046830 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct P {
    char b[16];
    int k;
} P;
extern GameObject *fx_spawn_model_effect(int a, int b, int c, int d, int e, short f, char g, int h,
                                         int i);
void fx_spawn_linked_effect(int a, int b, P *c, int d, int e, short f, char g, int h, int i)
{
    GameObject *o = fx_spawn_model_effect(a, b, d, e, (int)&g_14a788, f, g, h, i);
    if (o) {
        o->update = fx_tick_linked_effect;
        o->owner = (GameObject *)c;
        o->rec = (StageRec *)c->k;
    }
}
void fx_tick_linked_effect(GameObject *o)
{
    P *p = (P *)o->owner;
    if (!(p->b[0] && ((int)o->rec) == p->k)) {
        obj_destroy(o);
        return;
    }
    switch (o->sub) {
    case 0:
        o->sub = o->sub + 1;
        break;
    case 1:
        fx_tick_model_effect(o);
        break;
    }
}
