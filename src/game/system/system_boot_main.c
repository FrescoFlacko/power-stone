/* @unit 0c061434-0c062050 -extra=a=400 */
/* Boot, the main loop and its choice of scene, the vertical-blank handler and the soft reset */
#define OWN_g_game_work
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

/* game_request_exit: any other value opens the memory card screen */
#define EXIT_TO_ATTRACT 0
#define EXIT_TO_MENU 1

typedef struct {
    signed char scene[4];
    char p04[0x1F];
    signed char attract_active;
    signed char menu_active;
    signed char boot_active;
    signed char card_screen_active;
    char p27[0x1];
    signed char region;
    char p29[0x2];
    signed char freeplay;
    signed char demo_sound;
    signed char continue_on;
    signed char sound_mode;
    signed char f2f;
    signed char f30;
    signed char difficulty;
    signed char damage_level;
    signed char f33;
    signed char rounds_1p;
    signed char rounds_vs;
    signed char f36;
    signed char f37;
    char p38[0xF3];
    signed char debug_pause;
    signed char pause_latched;
    signed char slow_rate;
    char p12e[0xF];
    signed char card_check_done;
    char p13e[0x1];
    signed char title_waiting;
    int boot_state;
    int running;
} GameWorkView;
extern GameWorkView g_game_work;
extern void sys_set_interrupt_handler(int n, int (*fn)(void));
extern int sys_vsync_handler(void);
extern void gfx_init_display_mode(int a, int b, int c);
extern void bgm_stop_all(void);
extern void gfx_set_background_color(int r, int g, int b);
extern void gfx_flip_frame_buffer(void);
extern void vib_stop_all(void);
extern int gdFsReqDrvStat(void);
extern int gdFsGetSysHn(void);
extern int gdFsGetStat(int h);
extern int gdFsGetDrvStat(void);
extern int sys_get_video_standard(void);
extern unsigned int g_vmu_ctl;
extern void _builtin_set_imask(int mask);
extern void sys_set_exception_area(void *p);
extern void syHwInit(void);
extern void syHwInit2(void);
extern void syMallocInit(int p, int size);
extern void sys_reset_interrupt_handlers(void);
extern void snd_check_adx_errors(void);
extern void ADXT_ExecServer(void);
extern void pdExecPeripheralServer(void);
extern void syRtcExecServer(void);
extern void pad_poll_all(void);
extern void game_pad_update(void);
extern void vmu_unmount_current(void);
extern void vmu_check_task(void);
extern void boot_screens_update(void);
extern void vmu_autosave_scene_update(void);
extern void attract_mode_update(void);
extern void menu_option_scene_update(void);
extern void game_play_step(void);
extern void pdInitPeripheral(int logic, void *a, void *b);
extern void pad_state_clear(void);
extern int gdFsInit(int n, int work, int m, int work2);
extern void pdExitPeripheral(void);
extern void syMallocFinish(void);
extern void gfx_discard_vertex_buffer(void);
extern void sys_exit_to_bios(void);
extern int gdFsCreateDirhn(int p, int n);
extern void syRtcInit(void);
extern void syRtcSetServerMode(int m);
extern void syRtcFinish(void);
extern void syCfgInit(int p);
extern void syCfgGetSoundMode(int *mode);
extern void syCfgExit(void);
extern void ADXT_Init(void);
extern void ADXT_Finish(void);
extern void gdFsFinish(void);
extern void gdFsEntryErrFuncAll(void (*fn)(int, int), int arg);
extern void gfx_set_buffer_size(int n);
extern void gfx_init_renderer(void);
extern void gfx_set_display_mode(int m);
extern void gfx_set_vertex_buffer(int a);
extern void gfx_set_list_buffers(int a, int b, int c, int d);
extern void dbg_text_init(void);
extern void dbg_text_enable_wrap(void);
extern void nl_texture_tables_init(void *p, int a, int b);
extern void nl_sprite_tables_init(void *p, int a, int b);
extern void nlInitMatrix(void *p, int n);
extern void gfx_set_border_color(int c);
extern void thunk_kmSetFogTable(float *p);
extern void gfx_set_fog_color(int c);
extern void gfx_set_fog_density(int d);
extern void nlSelectMatrixStack(int n);
extern void nlUnitMatrix(void);
extern void nlPerspective(int ang, float aspect, float n, float f);
extern void nl_texture_state_reset(void);
extern void nlObjPutInit(void);
extern void fxslot_init_all(void);
extern void hit_debug_bind_shape_textures(void);
extern void stage_bind_light_texture(void);
extern void ui_fade_init(void);
extern void ui_fade_reset(void);
extern void snd_init_adx(void);
extern void snd_set_output_mode(unsigned char);
extern void vmu_init(void);
extern void thunk_buExit(void);
extern void gfx_fog_disable(void);
void sys_main_loop_step(void);
void sys_init_all(void);
void sys_shutdown_all(void);
void game_request_exit(int mode);
#ifdef PS1_DC_PORT
extern void dc_port_frame(void); /* dc/port/dc_port.c */
extern void dc_port_draw(void);
#endif

/* Installs the vertical-blank handler */
void sys_vsync_handler_install(void)
{
    sys_set_interrupt_handler(1, sys_vsync_handler);
}

/* Removes the vertical-blank handler */
void sys_vsync_handler_remove(void)
{
    sys_set_interrupt_handler(1, 0);
}

/* Initialises the display */
void sys_init_display(int arg)
{
    gfx_init_display_mode(arg, 128, 1);
}

/* Shows a black screen */
void sys_blank_screen_black(void)
{
    bgm_stop_all();
    gfx_set_background_color(0, 0, 0);
    gfx_flip_frame_buffer();
    gfx_flip_frame_buffer();
    vib_stop_all();
}

/* Shows a white screen */
void sys_blank_screen_white(void)
{
    gfx_set_background_color(-1, -1, -1);
    gfx_flip_frame_buffer();
    gfx_flip_frame_buffer();
}

/* Checks the disc tray and restarts when it opens */
int sys_poll_disc_tray(void)
{
    register int result;
    g_gdfs_tray_poll_count++;
    if (g_gdfs_tray_poll_count > 0) {
        g_gdfs_tray_poll_count = 0;
        if (g_gdfs_tray_state == 0) {
            result = gdFsReqDrvStat();
            if (result == 0)
                g_gdfs_tray_state = 1;
        } else {
            g_gdfs_sys_hn = gdFsGetSysHn();
            result = gdFsGetStat(g_gdfs_sys_hn);
            if (result != 4)
                g_gdfs_tray_state = 0;
            result = gdFsGetDrvStat();
            if (result == 6 || result == 7) {
                g_disc_load_failed = 1;
                return 1;
            }
        }
    }
    return 0;
}

/* Error callback of the disc file system */
void sys_gd_error_callback(int context, int result)
{
    if (result == -23)
        g_disc_load_failed = 1;
    ++g_gdfs_error_count;
}

/* Picks the display mode for the video standard */
void sys_set_boot_state(void)
{
    switch (sys_get_video_standard()) {
    case 1:
        g_game_work.boot_state = 0;
        g_render_frame_skip_on = 0;
        break;
    case 2:
        g_game_work.boot_state = 19;
        g_render_frame_skip_on = 1;
        break;
    case 0:
        g_game_work.boot_state = 9;
        g_render_frame_skip_on = 0;
        break;
    default:
        g_game_work.boot_state = 9;
        g_render_frame_skip_on = 0;
        break;
    }
}

#define ALIGN32(p) (((int)(p) & -32) + 32)
#define PAD_RESET(i)                                                       \
    ((g_pad_state[i].trig & BTN_START) && (g_pad_state[i].held & BTN_A) && \
     (g_pad_state[i].held & BTN_B) && (g_pad_state[i].held & BTN_X) &&     \
     (g_pad_state[i].held & BTN_Y))
#define RESET_REQUEST() \
    (!g_vmu_ctl && (sys_poll_disc_tray() || g_disc_load_failed || PAD_RESET(0) || PAD_RESET(1)))
#define CLEAR_STEPS(g) ((g)->scene[0] = (g)->scene[1] = (g)->scene[2] = (g)->scene[3] = 0)

/* Starts the hardware, then runs the game until something clears `running`. A late frame runs
 * two steps */
void sys_main_loop(void)
{
    void *int_stack;
    int heap_base;
    int heap_size;
    g_game_work.running = 1;
    _builtin_set_imask(14);
    int_stack = ((char *)vmu_lcd_unpack_buffer) + 0x3000;
    sys_set_exception_area(int_stack);
    syHwInit();
    sys_set_boot_state();
    sys_init_display(g_tv_mode);
    heap_base = ALIGN32(g_sys_heap_buf);
    heap_size = 0x80000;
    syMallocInit(heap_base, heap_size);
    _builtin_set_imask(14);
    syHwInit2();
    sys_reset_interrupt_handlers();
    sys_vsync_handler_remove();
    _builtin_set_imask(0);
    sys_init_all();
    do {
        _builtin_set_imask(0);
        g_sys_vsync_count++;
        if (g_render_frame_skip_on)
            g_render_vsync_missed = 1;
        g_render_frame_wait = -1;
        if (g_render_vsync_missed)
            if (g_sys_vsync_count > 4)
                g_render_frame_wait = 0;
        sys_main_loop_step();
        if (g_render_vsync_missed)
            if (g_sys_vsync_count > 4) {
                g_sys_vsync_count = 0;
                g_render_frame_wait = -1;
                sys_main_loop_step();
            }
#ifdef PS1_DC_PORT
        dc_port_draw();
#endif
        gfx_flip_frame_buffer();
        _builtin_set_imask(0);
        snd_check_adx_errors();
    } while (g_game_work.running);
    sys_shutdown_all();
}

/* Vertical blank: counts it and feeds the music streams */
int sys_vsync_handler(void)
{
    g_sys_vblank_tick++;
    ADXT_ExecServer();
    return 0;
}

/* One step of the game: reads the pads, then runs the scene the flags in g_game_work choose */
void sys_main_loop_step(void)
{
    GameWorkView *work = &g_game_work;

    pdExecPeripheralServer();
    syRtcExecServer();
    pad_poll_all();
#ifdef PS1_DC_PORT
    dc_port_frame();
#endif
    game_pad_update();
    vmu_unmount_current();
    _builtin_set_imask(0);
    if (!work->card_check_done) {
        vmu_check_task();
        if (work->card_check_done)
            CLEAR_STEPS(work);
        if (RESET_REQUEST()) {
            sys_blank_screen_black();
            work->running = 0;
        }
    } else if (work->boot_active) {
        boot_screens_update();
        if (!work->boot_active) {
            CLEAR_STEPS(work);
            work->pause_latched = 0;
            work->debug_pause = 0;
            work->slow_rate = 0;
            work->attract_active = 1;
        }
    } else if (work->card_screen_active) {
        vmu_autosave_scene_update();
        if (!work->card_screen_active) {
            CLEAR_STEPS(work);
            work->attract_active = 1;
        }
        if (RESET_REQUEST()) {
            sys_blank_screen_black();
            work->running = 0;
        }
    } else if (work->attract_active) {
        attract_mode_update();
        if (!work->attract_active) {
            CLEAR_STEPS(work);
            work->menu_active = 1;
            work->title_waiting = 0;
            sys_blank_screen_white();
        } else if (RESET_REQUEST()) {
            sys_blank_screen_black();
            work->running = 0;
        }
    } else if (work->menu_active) {
        if (work->title_waiting) {
            if (RESET_REQUEST()) {
                sys_blank_screen_black();
                work->running = 0;
            }
        } else {
            if (RESET_REQUEST()) {
                game_request_exit(EXIT_TO_MENU);
                bgm_stop_all();
                sys_blank_screen_white();
            }
        }
        work->title_waiting = 0;
        menu_option_scene_update();
        if (!work->menu_active)
            CLEAR_STEPS(work);
    } else {
        game_play_step();
        if (work->attract_active) {
            CLEAR_STEPS(work);
            sys_blank_screen_black();
        } else if (work->menu_active) {
            work->title_waiting = 0;
            sys_blank_screen_black();
        } else if (RESET_REQUEST()) {
            game_request_exit(EXIT_TO_MENU);
            bgm_stop_all();
            sys_blank_screen_white();
        }
    }
}

/* Starts the machine: pads, the GD drive (returning to the BIOS when it does not answer), clock,
   sound mode, renderer, textures, fog and matrices, then the default game settings, music and
   memory cards. Interrupts are masked until the drive is ready. */
void sys_init_all(void)
{
    int mode;
    int count = 0;
    int work;
    int work2;
    int dir_work;
    int cfg_work;
    int i;

    sys_vsync_handler_remove();
    _builtin_set_imask(14);
    pdInitPeripheral(0, g_pd_recv_work, g_pd_send_work);
    pad_state_clear();
    work = ALIGN32(g_gdfs_init_work);
    work2 = ALIGN32(g_gdfs_dirrec_work);
    g_gdfs_init_result = gdFsInit(8, work, 1024, work2);
    while (g_gdfs_init_result != 0) {
        count++;
        if (g_gdfs_init_result == -23 || g_gdfs_init_result == -33 || count > 256) {
            _builtin_set_imask(0);
            pdExitPeripheral();
            syMallocFinish();
            gfx_discard_vertex_buffer();
            sys_exit_to_bios();
            for (;;)
                ;
        }
        g_gdfs_init_result = gdFsInit(8, work, 1024, work2);
    }
    dir_work = ALIGN32(g_gdfs_dirhn_work);
    g_gdfs_dirhn = gdFsCreateDirhn(dir_work, 1024);
    g_gdfs_tray_state = 0;
    g_gdfs_tray_poll_count = 0;
    g_gdfs_error_count = 0;
    g_disc_load_failed = 0;
    syRtcInit();
    syRtcSetServerMode(1);
    cfg_work = ALIGN32(g_sys_cfg_work);
    syCfgInit(cfg_work);
    syCfgGetSoundMode(&mode);
    if (mode == 0)
        g_game_work.sound_mode = 1;
    else
        g_game_work.sound_mode = 0;
    _builtin_set_imask(0);
    ADXT_Init();
    gdFsEntryErrFuncAll(sys_gd_error_callback, 0);
    gfx_set_buffer_size(0x100000);
    gfx_init_renderer();
    gfx_set_display_mode(0);
    gfx_set_vertex_buffer(0x0CE00000);
    gfx_set_list_buffers(0, 0, 0x70000, 0);
    dbg_text_init();
    dbg_text_enable_wrap();
    nl_texture_tables_init(g_nl_tex_slots_buf, 2048, 4096);
    nl_sprite_tables_init(g_nl_sprite_slots_buf, 2048, 4096);
    nlInitMatrix(g_nl_matrix_stack_buf, 63);
    gfx_set_border_color(0);
    gfx_set_background_color(0, 0, 0);
    for (i = 0; i < 129; i++)
        g_fog_table_none[i] = 0.0f;
    thunk_kmSetFogTable(g_fog_table_none);
    gfx_set_fog_color(0x101010);
    gfx_set_fog_density(0xFF09);
    nlSelectMatrixStack(3);
    nlUnitMatrix();
    nlPerspective(VIEW_FOV, VIEW_ASPECT, VIEW_NEAR, VIEW_FAR);
    nlSelectMatrixStack(1);
    nl_texture_state_reset();
    nlObjPutInit();
    fxslot_init_all();
    g_game_work.boot_active = 1;
    g_game_work.attract_active = 1;
    g_game_work.menu_active = 0;
    g_game_work.title_waiting = 0;
    g_game_work.freeplay = 1;
    g_game_state.f189 = 0;
    g_game_work.continue_on = 1;
    g_game_work.demo_sound = 1;
    g_game_work.f2f = 0;
    g_game_work.f30 = 0;
    g_game_work.region = 4;
    g_game_work.difficulty = 3;
    g_game_work.damage_level = 1;
    g_game_work.f33 = 1;
    g_game_work.rounds_1p = 1;
    g_game_work.rounds_vs = 1;
    g_game_work.f36 = 0;
    g_game_work.f37 = 1;
    hit_debug_bind_shape_textures();
    stage_bind_light_texture();
    ui_fade_init();
    snd_init_adx();
    bgm_stop_all();
    snd_set_output_mode(g_game_work.sound_mode);
    sys_vsync_handler_remove();
    vmu_init();
    sys_vsync_handler_install();
}

void sys_shutdown_all(void)
{
    sys_vsync_handler_remove();
    pdExitPeripheral();
    ADXT_Finish();
    gdFsFinish();
    syCfgExit();
    thunk_buExit();
    syRtcFinish();
    syMallocFinish();
    gfx_discard_vertex_buffer();
    sys_exit_to_bios();
}

/* Requests the exit from the running game mode */
void game_request_exit(int mode)
{
    GameWorkView *work = &g_game_work;

    switch (mode) {
    case EXIT_TO_ATTRACT:
        work->attract_active = 1;
        break;
    case EXIT_TO_MENU:
        work->menu_active = 1;
        work->title_waiting = 0;
        break;
    default:
        work->card_screen_active = 1;
        break;
    }
    CLEAR_STEPS(work);
    g_game_state.f172 = 0;
    g_game_state.f171 = 0;
    bgm_stop_all();
    gfx_set_background_color(0, 0, 0);
    gfx_fog_disable();
    ui_fade_reset();
}
