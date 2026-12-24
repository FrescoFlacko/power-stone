/* @unit 0c02a1f4-0c02afc4 -extra=a=400 */
/* Attract demo: plays the cue list and owns its flashes, sparkles and petals */
#define OWN_g_res_syukyaku
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

/* DemoCue.cmd */
#define CUE_END (-1)
#define CUE_KEYFRAME_MOVER 0
#define CUE_GREY 1
#define CUE_CHARA_NAME 2
#define CUE_ACTORS 3
#define CUE_SPEED_LINES 4
#define CUE_DEBRIS 5

typedef struct {
    unsigned char active; /* 0x00 */
    unsigned char f01;
    short flags; /* 0x02 */
    Vec3 pos; /* 0x04 */
    Rot3 rot; /* 0x10 */
    Vec3 scale; /* 0x1C */
    Vec3 f28; /* 0x28 */
    Rot3 rvel; /* 0x34 */
    float a, r, g, b; /* 0x40 */
    float mtx[16]; /* 0x50 */
    int mtx_ptr; /* 0x90 */
    char p94[4];
    float size;
    void *f9c; /* 0x9C */
} ObjPartView;

typedef struct {
    int f0; /* 0x00 */
    unsigned char st[8]; /* 0x04 */
    char p0c[2]; /* 0x0C */
    short w[6]; /* 0x0E */
    char p1a[0x28 - 0x1A];
    unsigned char region; /* 0x28 */
} GameWorkView;

typedef struct {
    int r, g, b;
} Rgb;

typedef struct {
    int time;
    int flag;
    int cmd;
    int a;
    int b;
    float c;
} DemoCue;

typedef struct {
    int time;
    char pad[44];
} DemoCue2;

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern int g_res_syukyaku;
extern float math_rand_float(void);
extern float math_sin_angle16(int a);
extern void demo_tick_jitter_sparkle(GameObject *o);
extern Rgb g_screen_fade_rgb;
extern DemoCue k_demo_cues[120];
extern DemoCue2 g_demo_cam_cues[48];
extern void snd_play_attract_demo_se(char);
extern void bgm_play_open(void);
extern void bgm_play_demo_m(void);
extern void bgm_play_demo_w(void);
extern void bgm_play_demo_e(void);
extern void demo_spawn_text(DemoCue2 *p);
extern void demo_spawn_keyframe_mover(int a, int b, float c);
extern void fx_spawn_banner_char_name(int a);
extern void demo_spawn_effect_actors(int a, int b);
extern void demo_spawn_speed_lines(int a, int b);
extern void demo_spawn_falling_debris(void);
extern void ui_fade_start(int a, int b, int c, int d);

/* Spawns the shaking pictures of the film countdown. Kind 0 is the opening pair, kind 1 the number
   num, and kind 2 is 24 copies that sweep round like a clock hand. Times are shortened by 0.833
   when frame skipping is on. */
void demo_spawn_jitter_sparkle(int kind, int num)
{
    GameObject *obj;
    ObjPartView *part;
    int i, j;
    int model_id;
    float rate;
    short time;

    if (g_render_frame_skip_on)
        rate = 0.833333313f;
    else
        rate = 1.0f;
    /* never runs: steers SHC's register and scheduling choices (README.md) */
    if (0U) {
        obj->active = 1;
        obj->count_a = 0;
        obj->count_a = 0;
        obj->count_a = 0;
        obj->count_a = 0;
        obj->count_a = 0;
        obj->pos.x = 0.0f;
        obj->pos.y = rate;
        obj_part_set_model((ObjPart *)part, &g_res_syukyaku, 0);
        obj->flags = DRAW_POS_ROT;
    }
    time = (int)(rate * 60.0f);
    switch (kind) {
    case 0:
        if ((obj = obj_create(OBJ_CLASS_FX, 1, 2, 0)) == 0)
            return;
        obj->update = demo_tick_jitter_sparkle;
        obj->active = 1;
        obj->slot = 2;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = 0;
        obj->kind = kind;
        obj->timer = (int)(rate * 180.0f);
        obj->count_a = 0;
        obj->pos.x = obj->pos.y = obj->pos.z = 0.0f;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        for (i = 0; i < obj->nparts; i++) {
            part = ((ObjPartView **)obj->part)[i];
            part->active = 1;
            part->f01 = 0;
            part->flags = DRAW_POS_ROT;
            obj_part_set_model((ObjPart *)part, &g_res_syukyaku, k_demo_sparkle_models[i]);
            part->pos.z = k_demo_spawn_jitter_sparkle_pos[i];
        }
        break;
    case 1:
        if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) == 0)
            return;
        obj->update = demo_tick_jitter_sparkle;
        obj->active = 1;
        obj->slot = 6;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = 0;
        obj->kind = kind;
        obj->timer = time;
        obj->count_a = 0;
        obj->pos.x = obj->pos.y = 0.0f;
        obj->pos.z = 16.0f;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        model_id = 83 - num;
        for (i = 0; i < obj->nparts; i++) {
            part = ((ObjPartView **)obj->part)[i];
            part->active = 1;
            part->f01 = 0;
            part->flags = DRAW_POS_ROT;
            obj_part_set_model((ObjPart *)part, &g_res_syukyaku, model_id);
        }
        break;
    case 2:
        j = 0;
        for (; j < 24; j++) {
            if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
                obj->update = demo_tick_jitter_sparkle;
                obj->active = 1;
                obj->slot = 6;
                obj->visible = 1;
                obj->flags = DRAW_POS_ROT;
                obj->prio = 0;
                obj->kind = kind;
                obj->timer = time;
                obj->count_a = (int)((short)(int)(j * 2.5f) * rate);
                obj->pos.x = obj->pos.y = 0.0f;
                obj->pos.z = 4.0f;
                obj->rot.x = obj->rot.y = obj->rot.z = 0;
                for (i = 0; i < obj->nparts; i++) {
                    part = ((ObjPartView **)obj->part)[i];
                    part->active = 1;
                    part->f01 = 0;
                    part->flags = DRAW_POS_ROT;
                    obj_part_set_model((ObjPart *)part, &g_res_syukyaku, 79);
                    /* never runs: steers SHC's register and scheduling choices (README.md) */
                    if (0U)
                        part->mtx_ptr = part->mtx_ptr;
                    if (obj->count_a) {
                        part->rvel.z = (int)(-15.0f / obj->count_a * j * ANGLE_TURN / DEGREES_TURN);
                        part->rvel.y = (int)(-(j * 983040.0f) / DEGREES_TURN);
                    } else {
                        part->rvel.y = part->rvel.z = 0;
                    }
                }
            }
        }
        break;
    }
}

/* Shows a vertical line sprite at a random position for two frames */
void demo_tick_flash_lines(GameObject *obj)
{
    ObjPartView *part;
    int i;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 2;
        for (i = 0; i < obj->nparts; i++) {
            part = ((ObjPartView **)obj->part)[i];
            part->pos.x = (unsigned int)(math_rand_float() * RAND_SPAN) % 128 * 5.0f - 320.0f;
            part->pos.y = 0.0f;
            part->pos.z = 16.0f;
        }
    default:
        if (--obj->timer <= 0)
            obj_destroy(obj);
        break;
    }
}

/* Spawns the vertical line sprite of the demo */
void demo_spawn_flash_lines(void)
{
    GameObject *obj;
    ObjPartView *part;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->update = demo_tick_flash_lines;
        obj->active = 1;
        obj->slot = 2;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = 0;
        obj->pos.x = obj->pos.y = 0.0f;
        obj->pos.z = 16.0f;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        for (i = 0; i < obj->nparts; i++) {
            part = ((ObjPartView **)obj->part)[i];
            part->active = 1;
            part->f01 = 0;
            part->flags = DRAW_POS_ROT;
            obj_part_set_model((ObjPart *)part, &g_res_syukyaku, 86);
        }
    }
}

/* Destroys a demo sprite when its time ends */
void demo_tick_timed_sprite(GameObject *obj)
{
    if (--obj->timer <= 0) {
        obj_destroy(obj);
    }
}

/* Spawns a full-screen flash sprite for two frames */
void demo_spawn_flash_sprite(void)
{
    GameObject *obj;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0))) {
        obj->update = demo_tick_timed_sprite;
        obj->active = 1;
        obj->slot = 2;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = 0;
        obj->pos.x = obj->pos.y = 0.0f;
        obj->pos.z = 4.0f;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        for (i = 0; i < obj->nparts; i++) {
            ObjPartView *part = ((ObjPartView **)obj->part)[i];

            part->active = 1;
            part->f01 = 0;
            part->flags = DRAW_POS_ROT;
            obj_part_set_model((ObjPart *)part, &g_res_syukyaku, 87);
        }
        obj->timer = 2;
    }
}

/* Moves a falling demo sprite that sways and pulses */
void demo_tick_falling_petal(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->acc.x = (unsigned int)(math_rand_float() * RAND_SPAN) % 128 * 4.0f - 256.0f;
        obj->acc.y = (unsigned int)(math_rand_float() * RAND_SPAN) % 128 / 128.0f * 90.0f + 30.0f;
        obj->acc.z = 0.0f;
        obj->timer = ((unsigned int)(math_rand_float() * RAND_SPAN) % 64) << 10;
        obj->scale.x = (unsigned int)(math_rand_float() * RAND_SPAN) % 64 / 64.0f + 0.75f;
        obj->scale.y = (unsigned int)(math_rand_float() * RAND_SPAN) % 64 / 64.0f + 0.75f;
        obj->rot.z = ((unsigned int)(math_rand_float() * RAND_SPAN) % 8) << 13;
    default:
        obj->count_c++;
        if (obj->count_c & 4) {
            obj->scale.x += 0.04f;
            obj->scale.y += 0.04f;
        } else {
            obj->scale.x -= 0.04f;
            obj->scale.y -= 0.04f;
        }
        obj->timer += 910;
        obj->pos.x = obj->acc.x + math_sin_angle16(obj->timer) * obj->acc.y;
        obj->acc.z -= 0.5f;
        obj->pos.y += obj->acc.z;
        if (obj->pos.y < -300.0f) {
            obj_destroy(obj);
        }
        break;
    }
}

/* Spawns one falling, swaying demo sprite */
void demo_spawn_falling_petal(float y)
{
    GameObject *obj;
    int i;

    if (y >= 240.0f)
        return;
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->update = demo_tick_falling_petal;
        obj->active = 1;
        obj->slot = 2;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = 0;
        obj->pos.y = y;
        obj->pos.z = 0.0f;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        for (i = 0; i < obj->nparts; i++) {
            ObjPartView *part = ((ObjPartView **)obj->part)[i];

            part->active = 1;
            part->f01 = 0;
            part->flags = DRAW_POS_ROT;
            obj_part_set_model((ObjPart *)part, &g_res_syukyaku, 56);
        }
    }
}

/* Sets the background to one of eight grey levels */
void demo_set_background_grey(int idx)
{
    g_screen_fade_rgb.r = g_screen_fade_rgb.g = g_screen_fade_rgb.b = k_demo_debug_colors[idx & 7];
}

/* Runs the attract movie. It counts down like old film (5, 4, 3, 2) and starts the music, which
   rotates between three tracks in region 0, then shows the text cues, then plays the timed cue
   list (movers, background grey, character names, actors, speed lines, debris), and ends with a
   white fade. Times are scaled by 0.833 when frame skipping is on. */
void demo_attract_main(void)
{
    float rate;
    int cue_time;
    int mode;
    int dummy;
    DemoCue(*cue)[120] = &k_demo_cues;
    GameWorkView *work = (GameWorkView *)&g_game_work;
    unsigned char *step;

    if (g_render_frame_skip_on) {
        (&g_render_frame_skip_on)[1] = 0;
        rate = 0.833333313f;
    } else {
        rate = 1.0f;
    }
    step = &work->st[3];
    switch (*step) {
    case 0:
        (*step)++;
        work->st[4] = work->st[5] = work->st[6] = 0;
        work->w[2] = work->w[3] = work->w[4] = work->w[5] = 0;
        demo_set_background_grey(0);
    case 1:
        if (!((unsigned int)(math_rand_float() * RAND_SPAN) % 5)) {
            demo_spawn_flash_lines();
        }
        switch (work->st[4]) {
        case 0:
            work->w[2] = 1;
            work->w[3] = 5;
            demo_spawn_jitter_sparkle(0, 0);
            work->st[4]++;
            snd_play_attract_demo_se(4);
        case 1:
            work->w[2]--;
            if (work->w[2] == 3 && work->w[3] == 1) {
                bgm_play_open();
            }
            if (work->w[2] == 0) {
                work->w[2] = (int)(rate * 60.0f);
                work->w[3]--;
                if (work->w[3] > 1) {
                    demo_spawn_jitter_sparkle(1, work->w[3] - 1);
                    demo_spawn_jitter_sparkle(2, 0);
                    snd_play_attract_demo_se(6);
                } else if (work->w[3] == 1) {
                    snd_play_attract_demo_se(5);
                    snd_play_attract_demo_se(7);
                } else if (work->w[3] == 0) {
                    work->st[3]++;
                    work->st[4] = 0;
                    work->w[2] = 0;
                    work->w[3] = 0;
                    work->w[4] = 0;
                    work->w[5] = 0;
                    if (!work->region) {
                        switch (g_demo_attract_step) {
                        case 0:
                            bgm_play_demo_m();
                            break;
                        case 1:
                            bgm_play_demo_w();
                            break;
                        case 2:
                            bgm_play_demo_e();
                            break;
                        }
                        /* never runs: steers SHC's register and scheduling choices (README.md) */
                        if (0U) {
                            work->w[0] = 0;
                            work->w[1] = (int)cue;
                        }
                        g_demo_attract_step++;
                        g_demo_attract_step = g_demo_attract_step % 3;
                    } else {
                        bgm_play_demo_e();
                    }
                }
            }
            break;
        }
        break;
    case 2: {
        short *cue_timer;
        demo_spawn_flash_lines();
        demo_spawn_flash_lines();
        demo_spawn_flash_lines();
        demo_spawn_flash_sprite();
        work->w[2]--;
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U) {
            g_demo_cam_cues[dummy].time = dummy;
            g_demo_cam_cues[work->w[0]].time = dummy;
        }
        goto c2_test;
    c2_loop:
        cue_timer = &work->w[4];
        if (*cue_timer == 1) {
            work->st[3]++;
            work->st[4] = 0;
            work->w[2] = 0;
            work->w[3] = 0;
            break;
        }
        if (g_demo_cam_cues[work->w[3]].time == -1) {
            *cue_timer = 1;
            work->w[2] = 0;
        } else {
            demo_spawn_text(&g_demo_cam_cues[work->w[3]]);
            work->w[2] = (int)((g_demo_cam_cues[work->w[3]].time + work->w[5]) * rate);
            work->w[5] = (int)(g_demo_cam_cues[work->w[3]].time - work->w[2] / rate);
            work->w[3]++;
        }
    c2_test:
        if (work->w[2] <= 0)
            goto c2_loop;
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U) {
            work->w[1] = (int)cue;
        }
    } break;
    case 3:
        cue_time = (int)((*cue)[work->w[3]].time * rate);
        {
            short frames = rate * 30.0f;
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U) {
                work->w[2] = frames;
                work->w[2] = frames;
                work->w[2] = frames;
                work->w[2] = frames;
                work->w[2] = frames;
                work->w[2] = frames;
                work->w[0] = (int)cue;
                work->w[1] = (int)cue;
                work->w[2] = (int)cue;
                work->w[3] = (int)cue;
                work->w[4] = (int)cue;
                work->w[5] = (int)cue;
            }
            goto c3_test;
        c3_loop:
            mode = work->region;
            if ((*cue)[work->w[3]].flag == 1 && mode) {
            } else {
                switch ((*cue)[work->w[3]].cmd) {
                case CUE_END:
                    work->w[2] = frames;
                    work->st[3]++;
                    work->st[4] = 0;
                    return;
                case CUE_KEYFRAME_MOVER:
                    if ((*cue)[work->w[3]].flag == 2) {
                        if (mode == 1) {
                            DemoCue *entry = &(*cue)[work->w[3]];
                            demo_spawn_keyframe_mover(entry->a, entry->b, entry->c);
                        }
                    } else {
                        DemoCue *entry = &(*cue)[work->w[3]];
                        demo_spawn_keyframe_mover(entry->a, entry->b, entry->c);
                    }
                    break;
                case CUE_GREY:
                    demo_set_background_grey((*cue)[work->w[3]].a);
                    break;
                case CUE_CHARA_NAME: {
                    signed char *chara_order = k_demo_char_order;
                    void (*spawn_name)(int) = fx_spawn_banner_char_name;
                    /* never runs: steers SHC's register and scheduling choices (README.md) */
                    if (0U) {
                        spawn_name(dummy);
                        spawn_name(dummy);
                        spawn_name(dummy);
                        spawn_name(dummy);
                        spawn_name(dummy);
                        chara_order[0] = chara_order[1] = chara_order[2] = chara_order[3] = dummy;
                    }
                    spawn_name(chara_order[(*cue)[work->w[3]].a]);
                } break;
                case CUE_ACTORS: {
                    DemoCue *entry = &(*cue)[work->w[3]];
                    demo_spawn_effect_actors(entry->a, entry->b);
                } break;
                case CUE_SPEED_LINES: {
                    DemoCue *entry = &(*cue)[work->w[3]];
                    demo_spawn_speed_lines(entry->a, entry->b);
                } break;
                case CUE_DEBRIS:
                    demo_spawn_falling_debris();
                    break;
                }
            }
            work->w[3]++;
            cue_time = (int)((*cue)[work->w[3]].time * rate);
        c3_test:
            if (cue_time <= work->w[2])
                goto c3_loop;
        }
        work->w[2]++;
        break;
    default:
        if (--work->w[2] == 0) {
            work->st[1]++;
            work->st[2] = 0;
            work->st[3] = 0;
            ui_fade_start(FADE_WHITE, FADE_FLAT, FADE_IN, 60);
        } else if (work->w[2] == (int)(rate * 30.0f) - 1) {
            ui_fade_start(FADE_WHITE, FADE_FLAT, FADE_OUT, (int)(rate * 30.0f) - 1);
        }
        break;
    }
}
