/* @unit 0c0be5a4-0c0be698 */
#define OWN_game_should_end_effects
#include "game/globals.h"
#include "game/protos.h"

typedef struct Q {
    char pad0[16];
    int i16;
    int i20;
    int i24;
    float f28;
    float f32;
    float f36;
    char pad40[24];
    float f64;
} Q;
typedef Fighter *P;
int game_should_end_effects(P);

void fx_update_state11_aura(P p)
{
    float t;
    char *s;
    Q *q;
    if (game_should_end_effects(p) == 1)
        p->state = -1;
    if (p->opponent->state_id != 11)
        p->state = -1;
    s = (char *)&p->hit_on[0];
    s[0] = s[1] = s[2] = 2;
    switch (p->state) {
    case 0:
        if ((((Q *)p->held_prev)->f64 = (float)p->count_a / 5.0f) >= 1.0f)
            ((Q *)p->held_prev)->f64 = 1.0f;
        p->count_a++;
        ((Q *)p->held_prev)->i16 += 0x1000;
        ((Q *)p->held_prev)->i20 += 0x1000;
        ((Q *)p->held_prev)->i24 += 0x1000;
        if (((Q *)p->held_prev)->f28 > 0.0f) {
            ((Q *)p->held_prev)->f28 -= 0.03333333f;
            ((Q *)p->held_prev)->f32 -= 0.03333333f;
            ((Q *)p->held_prev)->f36 -= 0.03333333f;
        } else {
            q = (Q *)p->held_prev;
            q->f28 = q->f32 = q->f36 = 0.0f;
            p->state++;
        }
        break;
    default:
        obj_destroy((GameObject *)p);
    }
}
