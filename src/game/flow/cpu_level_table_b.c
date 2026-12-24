/* @unit 0c059934-0c0599fc @fill 00 -macsave=1 -extra=a=400 */
/* Difficulty of the CPU: lowers its level after a lost match. */
#include "game/globals.h"
#include "game/protos.h"

extern signed char g_2f11;
extern unsigned char t1_e138[];

#define RECORD(i)                                 \
    ((WinRecord *)((char *)g_player_win_records + \
                   (unsigned char)((unsigned char)(i) * sizeof(WinRecord))))
#define TBL(t, k) ((t) + (signed char)(g_2f11 * 9))[RECORD((k)-1)->level]

/* Lowers the CPU level within its limit */
void game_clamp_cpu_level_lower(void)
{
    int kind;
    int k;
    k = kind = g_game_state.vs_mode;
    (void)&kind;
    if (k == 3)
        return;
    if (kind == 0)
        k = 1;
    if (0U) /* no effect: steers SHC's registers */
        k = g_game_state.cpu[0];
    if (g_game_state.cpu[0] > TBL(t1_e138, k))
        g_game_state.cpu[0] = TBL(t1_e138, k);
    if (g_game_state.cpu[0] < TBL(((unsigned char *)k_cpu_level_min_by_stage), k))
        g_game_state.cpu[0] = TBL(((unsigned char *)k_cpu_level_min_by_stage), k);
    if (0U) { /* no effect: steers SHC's registers */
        g_game_state.cpu[1] = 0;
        g_game_state.cpu[1] = 0;
    }
    g_game_state.cpu[1] = g_game_state.cpu[0] * 8;
}
