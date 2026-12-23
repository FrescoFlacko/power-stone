/* Draft: proven in a copy without the runtime-helper renames, but the call arguments differ from the original once
   _divls/_modls/_quick_*mvn/_slow_mvn run for real. Cases: partial/cases/fx_game_reset_state_block.json (synthetic). */
/* Scene setup: clears three state fields, copies a 12-byte descriptor chosen by byte 37 into the record at 0xC7F31BC, runs the init calls and, if either slot holds mode 10, pl_boss_reset. */
extern void obj_system_init(void);
extern void pl_place_start_positions(void);
extern void fx_spawn_stage_corner_frame(int a);
extern void ui_init_hud(void);
extern void ui_disable_hud(void);
extern void ui_hud_hide_wins(void);
extern void cmd_input_reset_all(void);
extern void ai_init_slots(void);
extern void item_director_init(void);
extern void fxslot_stop_dim(void);
extern void pl_boss_reset(void);
void game_reset_state_block(void)
{
    char *g = (char *)0xC7F302C;
    int *o = (int *)0xC7F31BC;
    int *e;
    g[0x166] = 0;
    g[76] = 0;
    *(short *)(g + 0x168) = 0;
    e = (int *)(0xC14AB90 + (unsigned char)(g[37] * 12));
    o[0] = e[0];
    o[1] = e[1];
    o[2] = e[2];
    obj_system_init();
    pl_place_start_positions();
    fx_spawn_stage_corner_frame(0);
    fx_spawn_stage_corner_frame(1);
    ui_init_hud();
    ui_disable_hud();
    ui_hud_hide_wins();
    cmd_input_reset_all();
    ai_init_slots();
    item_director_init();
    fxslot_stop_dim();
    g[0x16b] = 0;
    if (((char *)0xC7E40C4)[4] == 10)
        pl_boss_reset();
    if (((char *)0xC7EB394)[4] == 10)
        pl_boss_reset();
}
