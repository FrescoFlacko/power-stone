/* @unit 0c0be5a4-0c0be698 */
#define OWN_game_should_end_effects
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct Q {
    char pad0[16];
    int i16;
    int i20;
    int i24;
    float scale_x;
    float scale_y;
    float scale_z;
    char pad40[24];
    float alpha;
} Q;
typedef Fighter *P;
int game_should_end_effects(P);

/* Fades the aura in over five frames, then spins and shrinks it away. It never hits anything and
   ends when the owner leaves the special-move state. */
void fx_update_state11_aura(P aura)
{
    float unused_t;
    char *hit_on;
    Q *scale;
    if (game_should_end_effects(aura) == 1)
        aura->state = -1;
    if (aura->opponent->state_id != PL_STATE_SPECIAL)
        aura->state = -1;
    hit_on = (char *)&aura->hit_on[0];
    hit_on[0] = hit_on[1] = hit_on[2] = 2;
    switch (aura->state) {
    case 0:
        if ((((Q *)aura->held_prev)->alpha = (float)aura->count_a / 5.0f) >= 1.0f)
            ((Q *)aura->held_prev)->alpha = 1.0f;
        aura->count_a++;
        ((Q *)aura->held_prev)->i16 += 0x1000;
        ((Q *)aura->held_prev)->i20 += 0x1000;
        ((Q *)aura->held_prev)->i24 += 0x1000;
        if (((Q *)aura->held_prev)->scale_x > 0.0f) {
            ((Q *)aura->held_prev)->scale_x -= 0.03333333f;
            ((Q *)aura->held_prev)->scale_y -= 0.03333333f;
            ((Q *)aura->held_prev)->scale_z -= 0.03333333f;
        } else {
            scale = (Q *)aura->held_prev;
            scale->scale_x = scale->scale_y = scale->scale_z = 0.0f;
            aura->state++;
        }
        break;
    default:
        obj_destroy((GameObject *)aura);
    }
}
