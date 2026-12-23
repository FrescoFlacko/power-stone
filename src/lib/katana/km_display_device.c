/* @unit 0c0fb4e0-0c0fbc20 @fill 00:00:0900 @poolalign 32 -extra=a=800 -speed */
/* Kamui display setup: the device, display mode, filters, blanking and picture position (kmdevice.c).
   The structure follows the Sonic Adventure decompilation, checked against this ROM. */
extern const char k_txt_kamui[];
extern const char k_txt_videomode[];
extern const char k_txt_displaymode[];
extern const char k_txt_antialias[];
extern const char k_txt_dither[];
struct depth_table {
    int bits[6];
};
extern const struct depth_table k_kamui_display_filter_depths;
#define FALSE (0)
#define TRUE (1)
typedef unsigned int KMSTATUS;
typedef int KMINT32;
typedef int KMBOOLEAN;
typedef unsigned long KMDWORD;
typedef KMDWORD *PKMDWORD;
#define KMSTATUS_SUCCESS 0
#define KMSTATUS_INVALID_DISPLAY_MODE 1
#define KMSTATUS_INVALID_VIDEO_MODE 2
typedef void (*PKMCALLBACKFUNC)(void *pArgs);
typedef enum {
    KM_DSPBPP_RGB565 = 0,
    KM_DSPBPP_RGB555 = 1,
    KM_DSPBPP_ARGB1555 = 3,
    KM_DSPBPP_RGB888 = 4,
    KM_DSPBPP_ARGB8888 = 5
} KMBPPMODE;
typedef enum { KM_NTSC = 0, KM_VGA = 1, KM_PAL = 2 } KMVIDEOMODE;
#define KM_DSPMODE_INTERLACE 0x04
#define KM_DSPMODE_PSEUDONONINTERLACE 0x08
#define KM_DSPMODE_WIDTH_640 0x010
#define KM_DSPMODE_HEIGHT_480 0x020
typedef enum { KM_DSPMODE_VGA = KM_VGA } KMDISPLAYMODE;
struct kmi_ta_layout {
    KMDWORD region_array;
    KMDWORD object_list;
    KMDWORD isp_params;
    KMDWORD tsp_params;
};
struct kmi_version_info {
    KMDWORD major, minor, revision, build;

    char *copyright;
};
struct kmi_callback {
    PKMCALLBACKFUNC function;
    void *argument;
};
struct kmi_ta_bank {

    KMDWORD start;
    KMDWORD region_base;
    KMDWORD pad_08;
    KMDWORD ol_base;
    KMDWORD ol_limit;
    KMDWORD next_opb_init;
    KMDWORD isp_base;
    KMDWORD isp_limit;
};
enum {
    END_RENDER_CALLBACK,
    VSYNC_CALLBACK,
    HSYNC_CALLBACK,
    TEXTURE_OVERFLOW_CALLBACK,
    STRIP_OVERRUN_CALLBACK,
    END_VERTEX_CALLBACK,
    END_YUV_CALLBACK,
    WAIT_VSYNC_CALLBACK,
    FATAL_ERROR_CALLBACK,
    CALLBACKS
};
#define READ_LINES 0x3ff
#define READ_LINES_SHIFT 10
struct kmi_device_extension {
    struct kmi_version_info *version;
    KMDWORD core;

    KMDWORD capabilities;
    unsigned char pad_00c[8];
    KMDWORD memory_alignment;
    KMDWORD texture_memory_size;
    KMDWORD vram_size;
    KMINT32 video_mode;
    KMINT32 display_mode;
    KMINT32 bpp;
    KMBOOLEAN dither;
    KMBOOLEAN anti_alias;

    KMBOOLEAN strip_buffer;
    KMINT32 level_adjust;
    KMINT32 skip_lines;
    KMDWORD fb_width;
    KMDWORD fb_lines;
    KMDWORD display_width;
    KMDWORD display_height;

    KMINT32 offset_x;
    KMINT32 offset_y;
    KMINT32 origin_x;
    KMINT32 origin_y1;
    KMINT32 origin_y2;
    KMDWORD polling_ta;

    KMDWORD ta_options;
    struct kmi_ta_layout ta_layout[2];
    KMDWORD bank_limit[2];
    KMDWORD isp_size;
    KMDWORD tsp_size;
    KMINT32 palette_mode;
    KMINT32 alpha_threshold;

    KMDWORD background_packet[62];
    KMDWORD background_size;
    KMDWORD background_isp;
    KMDWORD background_tsp;
    KMDWORD background_texture;
    KMDWORD background_skip;
    KMDWORD background_depth;

    KMDWORD background_tag;
    KMDWORD background_base_color;
    KMDWORD background_offset_color;

    KMINT32 regions_stale;

    KMBOOLEAN presort;
    KMBOOLEAN global_clip;
    KMDWORD global_clip_width;
    KMDWORD global_clip_height;

    KMBOOLEAN another_modifier;
    KMINT32 another_modifier_list;

    KMDWORD strip_length;

    KMINT32 vsync_remaining;

    KMINT32 vsync_wait;

    KMBOOLEAN wait_vsync;
    KMDWORD reserved_1ec;
    unsigned char pad_1f0[0x18];

    KMDWORD render_busy;
    KMDWORD ta_busy;
    unsigned char pad_210[8];

    KMINT32 field_offset[2];
    unsigned char pad_220[4];
    KMDWORD render_timeout;
    KMDWORD vertex_timeout;
    KMDWORD vsync_timeout;

    struct kmi_callback callback[CALLBACKS];
    unsigned char pad_278[4];

    KMDWORD stack_pointer;
    unsigned char pad_280[0x20];
    KMBOOLEAN display_changed;
    KMDWORD reserved_2a4;

    KMDWORD callback_pending;

    KMDWORD fb_clip_x;
    KMDWORD fb_clip_y;
    KMDWORD pad_2b4;
    KMDWORD fb_read_size;
    KMDWORD fb_write_stride;
    KMDWORD fb_read_control;
    KMDWORD fb_write_control;
    KMDWORD fb_read_start1;
    KMDWORD fb_read_start2;
    unsigned char pad_2d0[8];
    KMDWORD sync_control;
    KMDWORD hblank_interrupt;
    KMDWORD vblank_interrupt;
    KMDWORD hblank;
    KMDWORD sync_load;
    KMDWORD vblank;
    KMDWORD sync_width;
    KMDWORD y_coefficients;
    KMDWORD scaler_control;
    KMDWORD video_control;
    KMDWORD video_start_x;
    KMDWORD video_start_y;
    unsigned char pad_308[4];
    KMDWORD feed_config;

    KMDWORD picture_end;
    KMDWORD picture_start;
    KMDWORD picture_lines;
    unsigned char pad_31c[0x10];

    KMDWORD fb_start[2];
    KMDWORD fb_start_offset[2];
    KMDWORD latency_model;
    unsigned char pad_340[4];

    KMINT32 slot_state[4];

    KMINT32 write_slot;

    KMINT32 render_slot;

    KMINT32 ta_slot;

    KMDWORD lists_sent;

    KMDWORD lists_done;
    KMDWORD vsync_count;

    KMINT32 flip_pending;

    KMDWORD texture_render;

    KMDWORD slots_held;

    union {
        PKMDWORD row[5][4];
        PKMDWORD word[20];
    } list_start;

    KMDWORD list_size[5][4];
    KMDWORD vertex_buffer_model;
    KMDWORD vertex_buffer_list;
    KMDWORD flush_dma;

    KMINT32 frame_dma;
    KMINT32 frame_dma_wait;

    KMBOOLEAN common_modifier;
    PKMDWORD common_modifier_data;
    KMDWORD common_modifier_size;
    KMDWORD vertex_base;
    KMDWORD vertex_size;
    KMDWORD vram_bytes;

    KMDWORD isp_bytes;
    KMDWORD ta_memory_top;
    KMDWORD ta_memory_next;

    KMDWORD ta_buffer_size;

    KMDWORD tiles_x;
    KMDWORD tiles_y;

    KMDWORD dummy_translucent;
    KMDWORD lists_used;
    struct kmi_ta_bank ta_bank[2];

    KMDWORD opb_downward;

    KMDWORD opaque_opb;
    KMDWORD opaque_modifier_opb;
    KMDWORD translucent_opb;
    KMDWORD translucent_modifier_opb;
    KMDWORD punchthrough_opb;
    KMDWORD list_limit[5];
};
#define FB_READ_CONTROL 0x044
#define FB_WRITE_CONTROL 0x048
#define FB_WRITE_STRIDE 0x04c
#define FB_READ_SIZE 0x05c
#define FB_CLIP_X 0x068
#define FB_CLIP_Y 0x06c
#define VIDEO_CONTROL 0x0e8
#define VIDEO_START_X 0x0ec
#define VIDEO_START_Y 0x0f0
#define SCALER_CONTROL 0x0f4
#define Y_COEFFICIENTS 0x118
#define FB_READ_ON 1
#define VIDEO_BLANK 8
#define VIDEO_OUTPUT 3
#define TWO_FIELD_MODES                                                         (KM_DSPMODE_INTERLACE | KM_DSPMODE_PSEUDONONINTERLACE |                     KM_DSPMODE_HEIGHT_480)

extern volatile struct kmi_device_extension g_kamui_device;

KMSTATUS kmInitDevice(KMVIDEOMODE nVideoMode);
KMSTATUS kmi_set_display_mode(KMDISPLAYMODE nDisplayMode, KMBPPMODE nBpp, KMBOOLEAN fDither, KMBOOLEAN fAntiAlias);
KMSTATUS kmStopDisplayFrameBuffer(void);
KMSTATUS kmAdjustDisplayCenter(long nXAdjust, long nYAdjust);
extern KMINT32 kmiWriteRegister(KMDWORD reg, KMDWORD value);
extern KMINT32 kmiGetProfileInt(const char *section, const char *key, KMINT32 fallback);
extern void kmiResetBoard(void);
extern void kmiDiscardRenderPipeline(void);
extern void kmiInitPAL(void);
extern void kmiInitNTSC(void);
extern void kmiInitVGA(void);
extern KMINT32 kmiFBControl(KMINT32 width, KMINT32 height, KMBPPMODE bpp, KMINT32 interlace, KMBOOLEAN dither, KMBOOLEAN anti_alias);
extern void kmiInitializeDriver(void);
extern void kmiInitializeHardware(void);
extern void kmi_set_system_config(KMDWORD region_array, KMDWORD object_list, KMDWORD isp_params, KMDWORD tsp_params, KMDWORD options, KMDWORD unk);
void kmi_display_registers_commit(void);
void kmiWaitVlank(void);
KMSTATUS kmBlankScreen(KMBOOLEAN bBlanking);
KMSTATUS kmChangeDisplayFilterMode(KMBOOLEAN fDither, KMBOOLEAN fAntiAlias);

void kmi_display_registers_commit(void)
{
    kmiWriteRegister(FB_CLIP_X, g_kamui_device.fb_clip_x);
    kmiWriteRegister(FB_CLIP_Y, g_kamui_device.fb_clip_y);
    kmiWriteRegister(FB_READ_SIZE, g_kamui_device.fb_read_size);
    kmiWriteRegister(FB_WRITE_STRIDE, g_kamui_device.fb_write_stride);
    kmiWriteRegister(Y_COEFFICIENTS, g_kamui_device.y_coefficients);
    kmiWriteRegister(SCALER_CONTROL, g_kamui_device.scaler_control);
    kmiWriteRegister(FB_WRITE_CONTROL, g_kamui_device.fb_write_control);
    kmiWriteRegister(FB_READ_CONTROL,
                     g_kamui_device.fb_read_control & ~FB_READ_ON);
    kmiWriteRegister(VIDEO_CONTROL,
                     g_kamui_device.video_control | VIDEO_BLANK);
}

void kmiWaitVlank(void)
{
    KMDWORD count;

    count = g_kamui_device.vsync_count;
    while (count == g_kamui_device.vsync_count) {
    }
}

KMSTATUS kmInitDevice(KMVIDEOMODE nVideoMode)
{
    kmiInitializeDriver();
    if (nVideoMode > KM_PAL || nVideoMode < KM_NTSC) {
        return KMSTATUS_INVALID_VIDEO_MODE;
    }
    g_kamui_device.video_mode =
        kmiGetProfileInt(k_txt_kamui, k_txt_videomode, nVideoMode & VIDEO_OUTPUT);
    kmiInitializeHardware();
    return KMSTATUS_SUCCESS;
}

KMSTATUS kmi_set_display_mode(KMDISPLAYMODE nDisplayMode, KMBPPMODE nBpp,
                          KMBOOLEAN fDither, KMBOOLEAN fAntiAlias)
{
    KMSTATUS status = KMSTATUS_SUCCESS;
    KMBOOLEAN anti_alias;
    KMBOOLEAN dither;
    KMBOOLEAN interlace;

    KMDWORD width;
    KMDWORD height;

    kmiDiscardRenderPipeline();
    nDisplayMode = kmiGetProfileInt(k_txt_kamui, k_txt_displaymode, nDisplayMode);
    fAntiAlias = kmiGetProfileInt(k_txt_kamui, k_txt_antialias, fAntiAlias);
    fDither = kmiGetProfileInt(k_txt_kamui, k_txt_dither, fDither);
    g_kamui_device.video_mode = nDisplayMode & VIDEO_OUTPUT;
    switch (nBpp) {
    case KM_DSPBPP_RGB565:
    case KM_DSPBPP_RGB555:
    case KM_DSPBPP_ARGB1555:
    case KM_DSPBPP_RGB888:
    case KM_DSPBPP_ARGB8888:
        break;
    default:
        status = KMSTATUS_INVALID_DISPLAY_MODE;
        break;
    }
    if (fAntiAlias) {
        anti_alias = TRUE;
    } else {
        anti_alias = FALSE;
    }
    if (fDither) {
        dither = TRUE;
    } else {
        dither = FALSE;
    }
    if (status == KMSTATUS_SUCCESS) {
        g_kamui_device.display_mode = nDisplayMode;
        g_kamui_device.bpp = nBpp;
        g_kamui_device.dither = dither;
        g_kamui_device.anti_alias = anti_alias;
        if (g_kamui_device.display_mode == KM_DSPMODE_VGA) {
            width = 640;
            height = 480;
            interlace = FALSE;
            g_kamui_device.picture_lines = height;
        } else {

            if ((g_kamui_device.display_mode & KM_VGA) != KM_VGA &&
                (g_kamui_device.display_mode & TWO_FIELD_MODES) && 1) {
                interlace = TRUE;
            } else {
                interlace = FALSE;
            }
            if (g_kamui_device.display_mode & KM_DSPMODE_WIDTH_640) {
                width = 640;
            } else {
                width = 320;
            }
            if (g_kamui_device.display_mode & KM_DSPMODE_HEIGHT_480) {
                height = 480;
            } else {
                height = 240;
            }
            g_kamui_device.picture_lines = 240;
        }
        switch (g_kamui_device.video_mode) {
        case KM_VGA:
            status = KMSTATUS_SUCCESS;
            kmiInitVGA();
            break;
        case KM_NTSC:
            status = KMSTATUS_SUCCESS;
            kmiInitNTSC();
            break;
        case KM_PAL:
            status = KMSTATUS_SUCCESS;
            kmiInitPAL();
            break;
        default:
            status = KMSTATUS_INVALID_DISPLAY_MODE;
            break;
        }
        kmiFBControl(width, height, nBpp, interlace, dither, anti_alias);
        kmi_display_registers_commit();
    }
    return status;
}

KMSTATUS kmBlankScreen(KMBOOLEAN bBlanking)
{
    if (bBlanking == TRUE) {
        kmiWriteRegister(FB_READ_CONTROL,
                         g_kamui_device.fb_read_control & ~FB_READ_ON);
        kmiWriteRegister(VIDEO_CONTROL,
                         g_kamui_device.video_control | VIDEO_BLANK);
    } else {
        kmiWriteRegister(FB_READ_CONTROL,
                         g_kamui_device.fb_read_control & ~FB_READ_ON);
        kmiWriteRegister(VIDEO_CONTROL, g_kamui_device.video_control);
    }
    kmiWriteRegister(FB_READ_CONTROL, g_kamui_device.fb_read_control);
    return KMSTATUS_SUCCESS;
}

KMSTATUS kmChangeDisplayFilterMode(KMBOOLEAN fDither, KMBOOLEAN fAntiAlias)
{

    struct depth_table depth;
    KMBOOLEAN anti_alias;
    KMBOOLEAN dither;
    KMBOOLEAN interlace;
    KMINT32 width;
    KMINT32 height;

    depth = k_kamui_display_filter_depths;
    kmiDiscardRenderPipeline();
    if (fAntiAlias) {
        anti_alias = TRUE;
    } else {
        anti_alias = FALSE;
    }
    if (fDither) {
        dither = TRUE;
    } else {
        dither = FALSE;
    }
    g_kamui_device.dither = dither;
    g_kamui_device.anti_alias = anti_alias;
    if (g_kamui_device.display_mode == KM_DSPMODE_VGA) {
        width = 640;
        height = 480;
        interlace = FALSE;
    } else {

        if ((g_kamui_device.display_mode & KM_VGA) != KM_VGA &&
            (g_kamui_device.display_mode & TWO_FIELD_MODES) && 1) {
            interlace = TRUE;
        } else {
            interlace = FALSE;
        }
        if (g_kamui_device.display_mode & KM_DSPMODE_WIDTH_640) {
            width = 640;
        } else {
            width = 320;
        }
        if (g_kamui_device.display_mode & KM_DSPMODE_HEIGHT_480) {
            height = 480;
        } else {
            height = 240;
        }
    }
    kmiWaitVlank();
    kmiFBControl(width, height, g_kamui_device.bpp, interlace, dither,
                 anti_alias);
    kmi_display_registers_commit();
    kmiWriteRegister(FB_READ_CONTROL,
                     g_kamui_device.fb_read_control & ~FB_READ_ON);
    kmiWriteRegister(VIDEO_CONTROL, g_kamui_device.video_control);
    kmiWriteRegister(FB_READ_CONTROL, g_kamui_device.fb_read_control);
    kmiResetBoard();
    kmi_set_system_config(g_kamui_device.ta_layout[0].region_array >> 7,
                        g_kamui_device.ta_layout[0].object_list >> 7,
                        g_kamui_device.ta_layout[0].isp_params >> 7,
                        g_kamui_device.ta_layout[0].tsp_params >> 7,
                        g_kamui_device.ta_options, 0);
    g_kamui_device.display_changed = TRUE;
    kmiWaitVlank();
    return KMSTATUS_SUCCESS;
}

KMSTATUS kmStopDisplayFrameBuffer(void)
{
    kmiWriteRegister(FB_READ_CONTROL,
                     g_kamui_device.fb_read_control & ~FB_READ_ON);
    kmiWriteRegister(VIDEO_CONTROL,
                     g_kamui_device.video_control | VIDEO_BLANK);
    kmiDiscardRenderPipeline();
    kmiResetBoard();
    kmiWriteRegister(FB_READ_CONTROL,
                     g_kamui_device.fb_read_control & ~FB_READ_ON);
    kmiWriteRegister(VIDEO_CONTROL,
                     g_kamui_device.video_control | VIDEO_BLANK);
    kmiWaitVlank();
    g_kamui_device.display_changed = TRUE;
    return KMSTATUS_SUCCESS;
}

KMSTATUS kmAdjustDisplayCenter(long nXAdjust, long nYAdjust)
{
    KMSTATUS status = KMSTATUS_SUCCESS;
    KMDWORD size;
    KMDWORD lines;

    if (g_kamui_device.origin_x + nXAdjust > 10) {
        if (g_kamui_device.offset_x != nXAdjust) {
            g_kamui_device.offset_x = nXAdjust;
            g_kamui_device.video_start_x =
                g_kamui_device.origin_x + g_kamui_device.offset_x;
            kmiWriteRegister(VIDEO_START_X, g_kamui_device.video_start_x);
        }
    } else {

        status = KMSTATUS_SUCCESS;
    }
    if (g_kamui_device.origin_y1 + nYAdjust > 0 ||
        g_kamui_device.origin_y2 + nYAdjust > 0) {
        if (g_kamui_device.offset_y != nYAdjust) {
            g_kamui_device.offset_y = nYAdjust;
            g_kamui_device.video_start_y =
                (g_kamui_device.origin_y1 + g_kamui_device.offset_y) |
                ((g_kamui_device.origin_y2 + g_kamui_device.offset_y)
                 << 16);
            kmiWriteRegister(VIDEO_START_Y, g_kamui_device.video_start_y);
            if (nYAdjust > 0) {
                size = g_kamui_device.fb_read_size &
                       ~(READ_LINES << READ_LINES_SHIFT);
                lines = g_kamui_device.fb_lines;
                if (g_kamui_device.skip_lines <
                    g_kamui_device.offset_y) {
                    lines -= g_kamui_device.offset_y;
                } else {
                    lines -= g_kamui_device.skip_lines;
                }
                if (g_kamui_device.offset_y + lines >
                    g_kamui_device.fb_lines) {
                    lines = g_kamui_device.fb_lines -
                            g_kamui_device.skip_lines;
                }
                if (g_kamui_device.fb_lines < lines) {
                    g_kamui_device.fb_lines = lines;
                }
                g_kamui_device.fb_read_size =
                    ((lines & READ_LINES) << READ_LINES_SHIFT) | size;

                kmiWriteRegister(FB_READ_CONTROL,
                                 g_kamui_device.fb_read_control &
                                     ~FB_READ_ON);
                kmiWriteRegister(FB_READ_SIZE, g_kamui_device.fb_read_size);
                kmiWriteRegister(FB_READ_CONTROL,
                                 g_kamui_device.fb_read_control);
            }
        }
    } else {

        status = KMSTATUS_SUCCESS;
    }
    return status;
}
