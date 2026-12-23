/* player object setup: list search, tint, scale, spawn positions, model nodes (0c098c48-0c099c08) */

typedef struct {
    int a, b, c;
} vec12;
extern void pl_sway_reset(char *);
extern void pl_reset_model_parts_noop_hook(char *);
extern void pl_clear_tint_flag(char *);
extern void pl_init_part_visibility(char *);
extern void pl_reset_scale(char *);
extern void fxslot_start_player_light(int);

void pl_reset_model_parts(char *player)
{
    int side;

    pl_sway_reset(player);
    pl_reset_model_parts_noop_hook(player);
    pl_clear_tint_flag(player);
    pl_init_part_visibility(player);
    pl_reset_scale(player);
    fxslot_start_player_light(player[3]);
    side = *(signed char *)(player + 0x71F1);
    *(vec12 *)(player + 0x614 + (short)(side * 3520)) =
        *(vec12 *)(player + 0x614 + (short)((1 - side) * 3520));
}
