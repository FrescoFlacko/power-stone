
void game_reset_state_block(void)
{
    struct St *g = (struct St *)0xC7F302C;
    struct Pos *dst = (struct Pos *)0xC7F31BC;
    int *tbl = (int *)0xC14AB90;
    g->b358 = 0;
    g->b76 = 0;
    g->w360 = 0;
    dst->a = *(int *)((char *)tbl + (unsigned char)(g->sel * 12));
    dst->b = *(int *)((char *)tbl + (unsigned char)(g->sel * 12) + 4);
    dst->c = *(int *)((char *)tbl + (unsigned char)(g->sel * 12) + 8);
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
    g->b363 = 0;
    if (*(signed char *)0xC7E40C8 == 10)
        pl_boss_reset();
    if (*(signed char *)0xC7EB398 == 10)
        pl_boss_reset();
}
