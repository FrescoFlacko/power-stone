/* @unit 0c10d0c0-0c10e180 @fill 00:00:0900 @poolalign 32 -extra=a=800 -speed */
/* Kamui interrupt handler: hand each frame from the tile accelerator to the renderer and the display (interupt.c).
   The structure follows the Sonic Adventure decompilation, checked against this ROM. */
typedef unsigned int KMSTATUS;
typedef int KMINT32;
typedef int KMBOOLEAN;
typedef unsigned long KMDWORD;
typedef KMDWORD *PKMDWORD;
typedef void (*PKMCALLBACKFUNC)(void *pArgs);
#define KM_OPAQUE_POLYGON 0
#define KM_OPAQUE_MODIFIER 1
#define KM_TRANS_POLYGON 2
#define KM_TRANS_MODIFIER 3
#define KM_PUNCHTHROUGH_POLYGON 4
typedef enum { KM_NTSC = 0, KM_VGA = 1, KM_PAL = 2 } KMVIDEOMODE;
#define KM_DSPMODE_INTERLACE 0x04
#define KM_DSPMODE_PSEUDONONINTERLACE 0x08
#define KM_DSPMODE_WIDTH_640 0x010
#define KM_DSPMODE_HEIGHT_480 0x020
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

    SLOT_OVERFLOW = -3,
    SLOT_FREE = -1,
    SLOT_FILLING,
    SLOT_READY,
    SLOT_IN_TA,
    SLOT_TA_DONE,
    SLOT_RENDERING,
    SLOT_RENDERED,
    SLOT_SHOWN = 7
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
#define KMI_CAP_ISP_CURRENT 0x01
#define KMI_CAP_SYNC_STATUS 0x02
#define KMI_CAP_RESET_BEFORE_RENDER 0x10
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
#define FLICKER_FREE                                                            ((g_kamui_device.display_mode & KM_VGA) == KM_VGA ? 0                   : (g_kamui_device.display_mode &                                       (KM_DSPMODE_INTERLACE | KM_DSPMODE_PSEUDONONINTERLACE |                 KM_DSPMODE_HEIGHT_480)) == KM_DSPMODE_HEIGHT_480                       ? 1                                                                    : 0)
#define DMA_QUEUE_FULL 0x100
#define DMA_SOURCE_UP 0x10
struct kmi_interrupt_statistics {

    KMDWORD render_wait;
    KMDWORD ta_wait;

    KMDWORD render_timeouts;
    KMDWORD ta_timeouts;

    KMDWORD ol_overflow_wait;
    KMDWORD isp_overflow_wait;

    KMDWORD hold_wait;

    KMDWORD ol_overflows;
    KMDWORD isp_overflows;

    KMDWORD isp_current[2];

    KMDWORD list_max[5];

    KMDWORD render_start;
    KMDWORD render_time;
    KMDWORD ta_start;
    KMDWORD ta_time;
};
#define KMI_FATAL_DMA_QUEUE_FULL 1
#define KMI_FATAL_NO_ROOM 3
#define OPTION_BY_COLUMNS 1
#define INT_STATUS (*(volatile KMDWORD *)0xa05f6900)
#define INT_RENDER_END 0x07
#define INT_RENDER_END_TSP 0x04
#define INT_VBLANK_IN 0x08
#define INT_HBLANK_IN 0x20
#define INT_YUV_END 0x40
#define INT_OPAQUE_END 0x80
#define INT_OPAQUE_MODIFIER_END 0x100
#define INT_TRANS_END 0x200
#define INT_TRANS_MODIFIER_END 0x400
#define INT_DMA2_END 0x80000
#define INT_PUNCHTHROUGH_END 0x200000
#define INT_STATUS_ERROR (*(volatile KMDWORD *)0xa05f6908)
#define INT_STRIP_OVERRUN 0x02
#define INT_ISP_OVERFLOW 0x04
#define INT_OL_OVERFLOW 0x08
#define SOFT_RESET (*(volatile KMDWORD *)0xa05f8008)
#define START_RENDER (*(volatile KMDWORD *)0xa05f8014)
#define PARAM_BASE (*(volatile KMDWORD *)0xa05f8020)
#define REGION_BASE (*(volatile KMDWORD *)0xa05f802c)
#define FB_READ_CONTROL (*(volatile KMDWORD *)0xa05f8044)
#define FB_WRITE_CONTROL (*(volatile KMDWORD *)0xa05f8048)
#define FB_WRITE_STRIDE (*(volatile KMDWORD *)0xa05f804c)
#define FB_READ_START1 (*(volatile KMDWORD *)0xa05f8050)
#define FB_READ_START2 (*(volatile KMDWORD *)0xa05f8054)
#define FB_WRITE_START (*(volatile KMDWORD *)0xa05f8060)
#define FB_CLIP_X (*(volatile KMDWORD *)0xa05f8068)
#define FB_CLIP_Y (*(volatile KMDWORD *)0xa05f806c)
#define BACKGROUND_DEPTH (*(volatile KMDWORD *)0xa05f8088)
#define BACKGROUND_TAG (*(volatile KMDWORD *)0xa05f808c)
#define VIDEO_CONTROL (*(volatile KMDWORD *)0xa05f80e8)
#define SCALER_CONTROL (*(volatile KMDWORD *)0xa05f80f4)
#define SCALER_INTERLACE 0x20000
#define SCALER_FIELD 0x40000
#define SYNC_STATUS (*(volatile KMDWORD *)0xa05f810c)
#define SYNC_FIELD 0x400
#define SYNC_FIELD_SHIFT 10
#define TA_OL_BASE (*(volatile KMDWORD *)0xa05f8124)
#define TA_ISP_BASE (*(volatile KMDWORD *)0xa05f8128)
#define TA_OL_LIMIT (*(volatile KMDWORD *)0xa05f812c)
#define TA_ISP_LIMIT (*(volatile KMDWORD *)0xa05f8130)
#define TA_ISP_CURRENT (*(volatile KMDWORD *)0xa05f8138)
#define TA_LIST_INIT (*(volatile KMDWORD *)0xa05f8144)
#define TA_NEXT_OPB_INIT (*(volatile KMDWORD *)0xa05f8164)
#define RESET_TA 1
#define RESET_RENDERER 2
#define RESET_SDRAM 4
#define FB_READ_ON 1
#define TCNT0 (*(volatile KMDWORD *)0xffd8000c)
#define CHCR2 (*(volatile KMDWORD *)0xffa0002c)
#define CHCR_ENABLE 0x1
#define CHCR_TRANSFER_END 0x2
#define TEXTURE_MEMORY 0xa5000000UL
#define TA_INPUT 0x10000000UL
#define END_OF_LIST 32
#define LIST_TYPE(type) ((KMDWORD)(type) << 24)
#define LIST_TYPE_MASK 0x0f000000
#define LIST_BIT(type) (1 << (type))
#define REGION_ORDER (~g_kamui_device.ta_options & OPTION_BY_COLUMNS)
#define RUN_END_RENDER (1 << END_RENDER_CALLBACK)
#define RUN_VSYNC (1 << VSYNC_CALLBACK)
#define RUN_HSYNC (1 << HSYNC_CALLBACK)
#define RUN_STRIP_OVERRUN (1 << STRIP_OVERRUN_CALLBACK)
#define RUN_END_VERTEX (1 << END_VERTEX_CALLBACK)
#define RUN_END_YUV (1 << END_YUV_CALLBACK)
#define SLOTS 4
#define LISTS 5
#define LIST_SIZE(type, slot)                                                   (((volatile KMDWORD *)g_kamui_device.list_size[type])[slot])
#define LIST_START(type, slot)                                                  (((PKMDWORD volatile *)g_kamui_device.list_start.row[type])[slot])
#define TEXTURE_TIMEOUT 16
#define PACKET_WORDS 48
#define TAG_SKIP 0xff000000
#define TAG_OFFSET(bytes) ((bytes) << 1 & 0x00fffff8)
#define ISP_PARAMS 0
#define OBJECT_LISTS 1
#define ISP_STEP 0x2000
#define OL_STEP 0x800
#define OL_FLOOR 0x140
#define OL_OVERFLOW_LIMIT 10
#define LIMIT_GAP (PACKET_WORDS * 4)

extern volatile struct kmi_device_extension g_kamui_device;
extern struct kmi_interrupt_statistics g_kamui_statistics;
extern KMDWORD g_kamui_vsync_wait_count;
extern KMDWORD g_kamui_render_timeout_count;
extern KMINT32 g_kamui_render_active;
extern KMDWORD g_kamui_display_page;
extern KMDWORD g_kamui_render_page;

extern KMSTATUS kmiDMAtoTARequest(KMDWORD target, const KMDWORD *source, KMDWORD length, KMDWORD flags, KMDWORD **handle);
extern KMINT32 kmiDMAHazardReset(void);
extern KMBOOLEAN kmiExecuteDMAChain(void);
void kmi_dispatch_callback(KMINT32 event);
extern void kmiExCallBackFunc(PKMCALLBACKFUNC function, void *argument);
extern void kmiCreateRegionArray(KMDWORD width, KMDWORD height, KMDWORD index, KMINT32 unused, KMINT32 bank, KMDWORD order);
extern void kmiFatalErrorEntry(KMDWORD code);
void kmiInitInterrupt(void);
KMINT32 kmiInterruptHandlerSH(void);
void kmi_show_rendered_frame(void);
int kmi_start_ta_transfer(void);
void kmi_start_render(void);
static int count_down(void);
static int time_out_slots(void);
int kmi_vsync_interrupt(void);
void kmi_ta_done_interrupt(void);
int kmi_grow_overflowed_area(int area);
int kmi_isp_overflow_interrupt(void);
int kmi_ol_overflow_interrupt(void);
int kmi_strip_overrun_interrupt(void);

void kmiInitInterrupt(void)
{
    KMDWORD i;

    kmiRegisterPhIntHandler(kmiInterruptHandlerSH);
    g_kamui_device.reserved_1ec = 0;
    g_kamui_device.callback_pending = 0;
    g_kamui_device.texture_render = 0;
    g_kamui_device.slots_held = 0;
    g_kamui_statistics.render_wait = 0;
    g_kamui_statistics.ta_wait = 0;
    g_kamui_statistics.render_timeouts = 0;
    g_kamui_statistics.ta_timeouts = 0;
    g_kamui_statistics.ol_overflow_wait = 0;
    g_kamui_statistics.isp_overflow_wait = 0;
    g_kamui_statistics.hold_wait = 0;
    g_kamui_statistics.ol_overflows = 0;
    g_kamui_statistics.isp_overflows = 0;
    g_kamui_render_timeout_count = 0;
    g_kamui_vsync_wait_count = 0;
    for (i = 0; i < LISTS; i++) {
        g_kamui_statistics.list_max[i] = 0;
    }
}

void kmi_show_rendered_frame(void)
{
    int i;

    for (i = 0; i < SLOTS; i++) {
        if (g_kamui_device.slot_state[i] == SLOT_RENDERED ||
            g_kamui_device.slot_state[i] == SLOT_OVERFLOW) {
            g_kamui_device.slot_state[i] = SLOT_SHOWN;
            if (FLICKER_FREE) {
                FB_READ_START1 = g_kamui_device.fb_start[0] +
                                 g_kamui_device.field_offset[0];
                FB_READ_START2 = g_kamui_device.fb_start[1] +
                                 g_kamui_device.field_offset[1];
            } else if (g_kamui_device.strip_buffer != 1) {
                FB_READ_START1 = g_kamui_device.fb_start[i & 1] +
                                 g_kamui_device.field_offset[0];
                FB_READ_START2 = g_kamui_device.fb_start[i & 1] +
                                 g_kamui_device.field_offset[1];
            }

            if (g_kamui_device.slot_state[i] != SLOT_OVERFLOW &&
                g_kamui_device.display_changed == 1) {
                VIDEO_CONTROL = g_kamui_device.video_control;
                FB_READ_CONTROL = g_kamui_device.fb_read_control;
                g_kamui_device.display_changed = 0;
            }
            break;
        }
    }
}

int kmi_start_ta_transfer(void)
{
    int i;
    int bank;
    KMSTATUS result;
    KMDWORD *handle;

    for (i = 0; i < SLOTS; i++) {
        if (g_kamui_device.slot_state[i] == SLOT_READY &&
            g_kamui_device.ta_busy == 0) {
            g_kamui_device.ta_busy = 1;
            g_kamui_device.slot_state[i] = SLOT_IN_TA;
            g_kamui_device.ta_slot = i;
            bank = i & 1;

            g_kamui_statistics.ta_start = (unsigned int)TCNT0;
            SOFT_RESET = RESET_TA;
            SOFT_RESET = 0;
            TA_OL_BASE = g_kamui_device.ta_bank[bank].ol_base;
            TA_OL_LIMIT = g_kamui_device.ta_bank[bank].ol_limit;
            TA_ISP_BASE = g_kamui_device.ta_bank[bank].isp_base;
            TA_ISP_LIMIT = g_kamui_device.ta_bank[bank].isp_limit;
            TA_NEXT_OPB_INIT = g_kamui_device.ta_bank[bank].next_opb_init;
            TA_LIST_INIT = 0x80000000;
            (void)TA_LIST_INIT;
            g_kamui_device.lists_sent = 0;
            g_kamui_device.lists_done = 0;
            g_kamui_statistics.ta_wait = 0;
            if (LIST_SIZE(KM_OPAQUE_POLYGON, i)) {
                g_kamui_device.lists_sent |= LIST_BIT(KM_OPAQUE_POLYGON);
                result = kmiDMAtoTARequest(
                    TA_INPUT, LIST_START(KM_OPAQUE_POLYGON, i),
                    LIST_SIZE(KM_OPAQUE_POLYGON, i) + END_OF_LIST,
                    DMA_SOURCE_UP, &handle);
                if (result == DMA_QUEUE_FULL) {
                    return 0;
                }
            }
            if (LIST_SIZE(KM_OPAQUE_MODIFIER, i)) {
                g_kamui_device.lists_sent |= LIST_BIT(KM_OPAQUE_MODIFIER);
                if (g_kamui_device.common_modifier == 1) {
                    *g_kamui_device.common_modifier_data =
                        (*g_kamui_device.common_modifier_data &
                         ~LIST_TYPE_MASK) |
                        LIST_TYPE(KM_OPAQUE_MODIFIER);
                    result = kmiDMAtoTARequest(
                        TA_INPUT, g_kamui_device.common_modifier_data,
                        g_kamui_device.common_modifier_size, DMA_SOURCE_UP,
                        &handle);
                    if (result == DMA_QUEUE_FULL) {
                        return 0;
                    }
                }
                result = kmiDMAtoTARequest(
                    TA_INPUT, LIST_START(KM_OPAQUE_MODIFIER, i),
                    LIST_SIZE(KM_OPAQUE_MODIFIER, i) + END_OF_LIST,
                    DMA_SOURCE_UP, &handle);
                if (result == DMA_QUEUE_FULL) {
                    return 0;
                }
            }
            if (LIST_SIZE(KM_TRANS_POLYGON, i)) {
                g_kamui_device.lists_sent |= LIST_BIT(KM_TRANS_POLYGON);
                result = kmiDMAtoTARequest(
                    TA_INPUT, LIST_START(KM_TRANS_POLYGON, i),
                    LIST_SIZE(KM_TRANS_POLYGON, i) + END_OF_LIST, DMA_SOURCE_UP,
                    &handle);
                if (result == DMA_QUEUE_FULL) {
                    return 0;
                }
            }
            if (LIST_SIZE(KM_TRANS_MODIFIER, i)) {
                g_kamui_device.lists_sent |= LIST_BIT(KM_TRANS_MODIFIER);
                if (g_kamui_device.common_modifier == 1) {
                    *g_kamui_device.common_modifier_data =
                        (*g_kamui_device.common_modifier_data &
                         ~LIST_TYPE_MASK) |
                        LIST_TYPE(KM_TRANS_MODIFIER);
                    result = kmiDMAtoTARequest(
                        TA_INPUT, g_kamui_device.common_modifier_data,
                        g_kamui_device.common_modifier_size, DMA_SOURCE_UP,
                        &handle);
                    if (result == DMA_QUEUE_FULL) {
                        return 0;
                    }
                }
                result = kmiDMAtoTARequest(
                    TA_INPUT, LIST_START(KM_TRANS_MODIFIER, i),
                    LIST_SIZE(KM_TRANS_MODIFIER, i) + END_OF_LIST,
                    DMA_SOURCE_UP, &handle);
                if (result == DMA_QUEUE_FULL) {
                    return 0;
                }
            }
            if (LIST_SIZE(KM_PUNCHTHROUGH_POLYGON, i)) {
                g_kamui_device.lists_sent |=
                    LIST_BIT(KM_PUNCHTHROUGH_POLYGON);
                result = kmiDMAtoTARequest(
                    TA_INPUT, LIST_START(KM_PUNCHTHROUGH_POLYGON, i),
                    LIST_SIZE(KM_PUNCHTHROUGH_POLYGON, i) + END_OF_LIST,
                    DMA_SOURCE_UP, &handle);
                if (result == DMA_QUEUE_FULL) {
                    return 0;
                }
            }
            return 1;
        }
    }
    return 1;
}

void kmi_start_render(void)
{
    int i;
    int bank;

    for (i = 0; i < SLOTS; i++) {
        if (g_kamui_device.slot_state[i] == SLOT_TA_DONE &&
            g_kamui_device.render_busy == 0) {
            bank = i & 1;
            if (g_kamui_device.regions_stale & (bank + 1)) {
                kmiCreateRegionArray(g_kamui_device.tiles_x,
                                     g_kamui_device.tiles_y, 0, 1, bank,
                                     REGION_ORDER);
                g_kamui_device.regions_stale =
                    g_kamui_device.regions_stale & ~(bank + 1) & 3;
            }
            g_kamui_device.render_busy = 1;
            g_kamui_device.slot_state[i] = SLOT_RENDERING;
            if (g_kamui_device.capabilities & KMI_CAP_RESET_BEFORE_RENDER) {
                SOFT_RESET = RESET_RENDERER;
                SOFT_RESET = 0;
            }
            REGION_BASE = g_kamui_device.ta_bank[bank].region_base;
            PARAM_BASE = g_kamui_device.ta_bank[bank].isp_base;
            if (g_kamui_device.strip_buffer != 1) {
                if (FLICKER_FREE) {
                    FB_WRITE_START = g_kamui_device.fb_start[g_kamui_display_page];
                } else {
                    FB_WRITE_START = g_kamui_device.fb_start[bank];
                }
            }
            BACKGROUND_TAG = g_kamui_device.background_tag;
            BACKGROUND_DEPTH = g_kamui_device.background_depth & ~15;
            FB_CLIP_X = g_kamui_device.fb_clip_x;
            FB_CLIP_Y = g_kamui_device.fb_clip_y;
            FB_WRITE_STRIDE = g_kamui_device.fb_write_stride;
            FB_WRITE_CONTROL = g_kamui_device.fb_write_control;
            g_kamui_statistics.render_wait = 0;
            if ((g_kamui_device.display_mode &
                 ~(KM_PAL | KM_DSPMODE_WIDTH_640)) == KM_DSPMODE_HEIGHT_480) {
                if (g_kamui_display_page == 0) {
                    SCALER_CONTROL =
                        g_kamui_device.scaler_control | SCALER_INTERLACE;
                } else {
                    SCALER_CONTROL = g_kamui_device.scaler_control |
                                     SCALER_INTERLACE | SCALER_FIELD;
                }
            }

            g_kamui_statistics.render_start = (unsigned int)TCNT0;
            g_kamui_device.render_slot = i;
            g_kamui_render_active = 1;
            START_RENDER = 0xffffffff;
            break;
        }
    }
}

#pragma inline(count_down, time_out_slots)
static int count_down(void)
{
    int wait;

    if ((g_kamui_device.display_mode & KM_DSPMODE_INTERLACE) ==
        KM_DSPMODE_INTERLACE) {

        if (g_kamui_display_page == 1) {

            wait = 1;
            return wait;
        }
    }
    g_kamui_device.vsync_remaining--;
    if (g_kamui_device.vsync_remaining >= 0) {
        if (g_kamui_vsync_wait_count != 0) {
            wait = 0;
            g_kamui_vsync_wait_count = 0;
        } else {
            wait = 1;
        }
    } else {
        g_kamui_device.vsync_remaining = g_kamui_device.vsync_wait;
        wait = 0;
    }
    return wait;
}

static int time_out_slots(void)
{
    int i;
    int busy;

    busy = 0;
    if (g_kamui_device.slots_held != 0) {
        return 1;
    }
    if (g_kamui_device.texture_render != 0) {
        g_kamui_statistics.hold_wait++;
        if (g_kamui_statistics.hold_wait > TEXTURE_TIMEOUT) {
            FB_WRITE_CONTROL = g_kamui_device.fb_write_control;
            FB_WRITE_STRIDE = g_kamui_device.fb_write_stride;
            FB_CLIP_X = g_kamui_device.fb_clip_x;
            FB_CLIP_Y = g_kamui_device.fb_clip_y;
            g_kamui_device.render_busy = 0;
            g_kamui_statistics.hold_wait = 0;
        }

        busy = 1;
        return busy;
    }
    for (i = 0; i < SLOTS; i++) {

        if (g_kamui_device.slot_state[i] < 0) {
            continue;
        } else if (!(g_kamui_device.slot_state[i] & 1)) {
            if (g_kamui_device.render_timeout == 0) {
                if (g_kamui_device.slot_state[i] == SLOT_RENDERING) {
                    g_kamui_device.slot_state[i] = SLOT_RENDERED;
                    if (g_kamui_device.render_busy != 0) {
                        g_kamui_statistics.render_timeouts++;
                    }
                    g_kamui_device.render_busy = 0;
                    SOFT_RESET = RESET_RENDERER;
                    SOFT_RESET = 0;
                } else {
                    g_kamui_vsync_wait_count = 1;
                    busy = 1;
                    if (g_kamui_device.slot_state[i] == SLOT_IN_TA) {
                        g_kamui_statistics.ta_wait++;

                        if (g_kamui_statistics.ta_wait >
                            (KMDWORD)g_kamui_device.vertex_timeout) {
                            g_kamui_statistics.ta_timeouts++;
                            kmiDMAHazardReset();
                            g_kamui_device.slot_state[i] = SLOT_FREE;
                            g_kamui_device.ta_busy = 0;
                            g_kamui_statistics.ta_wait = 0;
                        }
                    }
                }
            } else {
                g_kamui_vsync_wait_count = 1;
                busy = 1;
                if (g_kamui_device.slot_state[i] == SLOT_RENDERING) {
                    g_kamui_statistics.render_wait++;

                    if (g_kamui_statistics.render_wait >
                        (KMDWORD)g_kamui_device.render_timeout) {
                        g_kamui_statistics.render_timeouts++;
                        FB_READ_CONTROL =
                            g_kamui_device.fb_read_control & ~FB_READ_ON;
                        SOFT_RESET = RESET_RENDERER | RESET_SDRAM;
                        SOFT_RESET = 0;
                        FB_READ_CONTROL = g_kamui_device.fb_read_control;
                        kmiCreateRegionArray(g_kamui_device.tiles_x,
                                             g_kamui_device.tiles_y, 0, 1,
                                             0, REGION_ORDER);
                        kmiCreateRegionArray(g_kamui_device.tiles_x,
                                             g_kamui_device.tiles_y, 0, 1,
                                             1, REGION_ORDER);
                        g_kamui_device.slot_state[i] = SLOT_RENDERED;
                        g_kamui_device.render_busy = 0;
                        g_kamui_render_timeout_count++;
                        g_kamui_statistics.render_wait = 0;
                    }
                }
                if (g_kamui_device.slot_state[i] == SLOT_IN_TA) {
                    g_kamui_statistics.ta_wait++;

                    if (g_kamui_statistics.ta_wait >
                        (KMDWORD)g_kamui_device.vertex_timeout) {
                        g_kamui_statistics.ta_timeouts++;
                        kmiDMAHazardReset();
                        g_kamui_device.slot_state[i] = SLOT_FREE;
                        g_kamui_device.ta_busy = 0;
                        g_kamui_statistics.ta_wait = 0;
                    }
                }
            }
        }
    }
    busy |= g_kamui_device.render_busy;
    return busy;
}

int kmi_vsync_interrupt(void)
{
    INT_STATUS = INT_VBLANK_IN;
    g_kamui_device.callback_pending |= RUN_VSYNC;
    g_kamui_device.vsync_count++;
    if (g_kamui_device.capabilities & KMI_CAP_SYNC_STATUS) {
        g_kamui_display_page = (SYNC_STATUS & SYNC_FIELD) >> SYNC_FIELD_SHIFT;
    } else {
        g_kamui_render_page = (g_kamui_render_page + 1) & 1;
        g_kamui_display_page = g_kamui_render_page;
    }
    if (count_down() == 0) {
        if (time_out_slots() == 0) {
            kmi_show_rendered_frame();
            if (kmi_start_ta_transfer() == 0) {
                return KMI_FATAL_DMA_QUEUE_FULL;
            }
            kmi_start_render();
            g_kamui_device.flip_pending = 0;
        }
    }
    return 0;
}

void kmi_ta_done_interrupt(void)
{

    KMDWORD *destination;
    volatile KMDWORD *source;
    int n;

    if (g_kamui_device.slot_state[g_kamui_device.ta_slot] !=
        SLOT_FREE) {
        if (g_kamui_device.texture_render == 0) {
            g_kamui_device.callback_pending |= RUN_END_VERTEX;
            g_kamui_device.slot_state[g_kamui_device.ta_slot] =
                SLOT_TA_DONE;
        }
        if (g_kamui_device.capabilities & KMI_CAP_ISP_CURRENT) {
            destination = (KMDWORD *)TA_ISP_CURRENT;
        } else {
            destination = (KMDWORD *)g_kamui_device
                              .ta_bank[g_kamui_device.ta_slot & 1]
                              .isp_limit;
        }
        g_kamui_statistics.isp_current[g_kamui_device.ta_slot & 1] =
            TA_ISP_CURRENT;
        g_kamui_device.background_tag =
            (g_kamui_device.background_skip & TAG_SKIP) |
            TAG_OFFSET(
                (KMDWORD)destination -
                g_kamui_device.ta_bank[g_kamui_device.ta_slot & 1]
                    .isp_base);
        source = g_kamui_device.background_packet;
        destination = (KMDWORD *)((KMDWORD)destination + TEXTURE_MEMORY);
        for (n = 0; n < PACKET_WORDS; n++) {

            *destination++ = (KMDWORD)*source++;
        }
    }
    g_kamui_device.ta_busy = 0;
    g_kamui_statistics.ta_time = g_kamui_statistics.ta_start - TCNT0;
}

int kmi_grow_overflowed_area(int area)
{
    int bank;

    switch (area) {
    case ISP_PARAMS:
        for (bank = 0; bank < 2; bank++) {
            if (g_kamui_device.ta_bank[bank].isp_limit + ISP_STEP <
                g_kamui_device.ta_bank[bank].ol_base - LIMIT_GAP) {
                g_kamui_device.ta_bank[bank].isp_limit += ISP_STEP;
                g_kamui_device.ta_bank[bank].ol_limit =
                    g_kamui_device.ta_bank[bank].isp_limit + LIMIT_GAP;
                g_kamui_statistics.isp_overflow_wait = 0;
            } else if (g_kamui_statistics.isp_overflow_wait > 0) {
                kmiFatalErrorEntry(KMI_FATAL_NO_ROOM);
            }
        }
        break;
    case OBJECT_LISTS:
        for (bank = 0; bank < 2; bank++) {
            if (g_kamui_device.ta_bank[bank].ol_limit - OL_STEP >
                g_kamui_device.ta_bank[bank].isp_base + OL_FLOOR) {
                if (g_kamui_statistics.isp_current[bank] <
                    g_kamui_device.ta_bank[bank].ol_limit - OL_STEP) {
                    g_kamui_device.ta_bank[bank].ol_limit -= OL_STEP;
                    g_kamui_device.ta_bank[bank].isp_limit =
                        g_kamui_device.ta_bank[bank].ol_limit - LIMIT_GAP;
                }
                g_kamui_statistics.ol_overflow_wait = 0;
            } else if (g_kamui_statistics.ol_overflow_wait >
                       OL_OVERFLOW_LIMIT) {
                kmiFatalErrorEntry(KMI_FATAL_NO_ROOM);
            }
        }
        break;
    }
    return 0;
}

int kmi_isp_overflow_interrupt(void)
{
    INT_STATUS_ERROR = INT_ISP_OVERFLOW;
    g_kamui_statistics.isp_overflows++;
    g_kamui_device.slot_state[g_kamui_device.ta_slot] = SLOT_OVERFLOW;
    if (g_kamui_device.opb_downward == 1) {
        g_kamui_statistics.isp_overflow_wait++;
        kmi_grow_overflowed_area(ISP_PARAMS);
    }
    return 0;
}

int kmi_ol_overflow_interrupt(void)
{
    INT_STATUS_ERROR = INT_OL_OVERFLOW;
    g_kamui_statistics.ol_overflows++;
    if (g_kamui_device.opb_downward == 1) {
        g_kamui_statistics.ol_overflow_wait++;
        kmi_grow_overflowed_area(OBJECT_LISTS);
    }
    return 0;
}

int kmi_strip_overrun_interrupt(void)
{
    INT_STATUS_ERROR = INT_STRIP_OVERRUN;
    if (g_kamui_render_active == 0) {
        g_kamui_device.callback_pending |= RUN_STRIP_OVERRUN;
    }
    g_kamui_render_active = 0;
    return 0;
}

KMINT32 kmiInterruptHandlerSH(void)
{
    KMDWORD status;
    int i;
    KMDWORD error;
    KMDWORD control;

    status = INT_STATUS;
    if (status & INT_VBLANK_IN) {

        for (;;) {
            error = kmi_vsync_interrupt();

            if (!error) {
                break;
            }
            kmiFatalErrorEntry(error);
            break;
        }
    }
    if (status & INT_HBLANK_IN) {
        INT_STATUS = INT_HBLANK_IN;
        g_kamui_device.callback_pending |= RUN_HSYNC;
    }
    if (status & INT_RENDER_END_TSP) {
        INT_STATUS = INT_RENDER_END;
        g_kamui_device.render_busy = 0;
        g_kamui_statistics.render_wait = 0;

        g_kamui_statistics.render_time =
            g_kamui_statistics.render_start - (unsigned int)TCNT0;
        if (g_kamui_device.texture_render != 0) {
            g_kamui_device.texture_render = 0;
            g_kamui_statistics.hold_wait = 0;
            FB_WRITE_CONTROL = g_kamui_device.fb_write_control;
            FB_WRITE_STRIDE = g_kamui_device.fb_write_stride;
            FB_CLIP_X = g_kamui_device.fb_clip_x;
            FB_CLIP_Y = g_kamui_device.fb_clip_y;
        } else {
            g_kamui_device.slot_state[g_kamui_device.render_slot] =
                SLOT_RENDERED;
        }
        g_kamui_device.callback_pending |= RUN_END_RENDER;
        g_kamui_render_timeout_count = 0;
    }

    if (0) {
    }
    if (status & INT_DMA2_END) {
        control = CHCR2 & ~(CHCR_ENABLE | CHCR_TRANSFER_END);
        CHCR2 = control;
        INT_STATUS = INT_DMA2_END;

        if (0) {
            kmiFatalErrorEntry(control);
        } else {

        }
        kmiExecuteDMAChain();
    }
    if (status & INT_YUV_END) {
        INT_STATUS = INT_YUV_END;
        g_kamui_device.callback_pending |= RUN_END_YUV;
    }
    if (status & INT_OPAQUE_END) {
        INT_STATUS = INT_OPAQUE_END;
        g_kamui_device.lists_done |= LIST_BIT(KM_OPAQUE_POLYGON);
        if (g_kamui_device.lists_sent == g_kamui_device.lists_done) {
            kmi_ta_done_interrupt();
        }
    }
    if (status & INT_OPAQUE_MODIFIER_END) {
        INT_STATUS = INT_OPAQUE_MODIFIER_END;
        g_kamui_device.lists_done |= LIST_BIT(KM_OPAQUE_MODIFIER);
        if (g_kamui_device.lists_sent == g_kamui_device.lists_done) {
            kmi_ta_done_interrupt();
        }
    }
    if (status & INT_TRANS_END) {
        INT_STATUS = INT_TRANS_END;
        g_kamui_device.lists_done |= LIST_BIT(KM_TRANS_POLYGON);
        if (g_kamui_device.lists_sent == g_kamui_device.lists_done) {
            kmi_ta_done_interrupt();
        }
    }
    if (status & INT_TRANS_MODIFIER_END) {
        INT_STATUS = INT_TRANS_MODIFIER_END;
        g_kamui_device.lists_done |= LIST_BIT(KM_TRANS_MODIFIER);
        if (g_kamui_device.lists_sent == g_kamui_device.lists_done) {
            kmi_ta_done_interrupt();
        }
    }
    if (status & INT_PUNCHTHROUGH_END) {
        INT_STATUS = INT_PUNCHTHROUGH_END;
        g_kamui_device.lists_done |= LIST_BIT(KM_PUNCHTHROUGH_POLYGON);
        if (g_kamui_device.lists_sent == g_kamui_device.lists_done) {
            kmi_ta_done_interrupt();
        }
    }
    status = INT_STATUS_ERROR;
    if (status & INT_ISP_OVERFLOW) {
        error = kmi_isp_overflow_interrupt();

        for (;;) {

            if (!error) {
                break;
            }
            kmiFatalErrorEntry(error);
            break;
        }
    }
    if (status & INT_OL_OVERFLOW) {

        for (;;) {
            error = kmi_ol_overflow_interrupt();

            if (!error) {
                break;
            }
            kmiFatalErrorEntry(error);
            break;
        }
    }
    if (status & INT_STRIP_OVERRUN) {

        for (;;) {
            error = kmi_strip_overrun_interrupt();

            if (!error) {
                break;
            }
            kmiFatalErrorEntry(error);
            break;
        }
    }
    for (i = 0; i < CALLBACKS; i++) {
        if (g_kamui_device.callback_pending & (1 << i)) {
            g_kamui_device.callback_pending &= ~(1 << i);
            kmiExCallBackFunc(g_kamui_device.callback[i].function,
                              g_kamui_device.callback[i].argument);
        }
    }
    return 0;
}

void kmi_dispatch_callback(KMINT32 event)
{
    g_kamui_device.callback[event].function(
        g_kamui_device.callback[event].argument);
}
