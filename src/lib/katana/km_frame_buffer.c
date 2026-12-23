/* @unit 0c0f7b60-0c0f7e80 @data 0c15a9e0-0c15aa10 @fill 00:00:0900 @poolalign 32 -extra=a=800 -speed */
/* Kamui frame buffers: allocate and clear one, and work out the size of a frame (kmframe.c). */
struct depth_table {
    int bits[6];
};
extern const struct depth_table k_section_rodata_kamui_depth;
extern const struct depth_table k_kamui_surface_depths;
#define TRUE (1)
typedef unsigned int KMSTATUS;
typedef int KMINT32;
typedef int KMBOOLEAN;
typedef unsigned long KMDWORD;
typedef KMDWORD *PKMDWORD;
#define KMSTATUS_SUCCESS 0
typedef void (*PKMCALLBACKFUNC)(void *pArgs);
typedef struct tagKMSURFACEDESC {
    KMDWORD SurfaceType;
    KMDWORD BitDepth;
    KMDWORD PixelFormat;
    union {
        KMDWORD USize;
        KMDWORD Width;
    } u0;
    union {
        KMDWORD VSize;
        KMDWORD Height;
    } u1;
    union {
        KMDWORD dwTextureSize;
        KMDWORD dwFrameBufferSize;
    } uSize;
    KMDWORD fSurfaceFlags;

    PKMDWORD pSurface;
    PKMDWORD pVirtual;
    PKMDWORD pPhysical;
} KMSURFACEDESC, *PKMSURFACEDESC;
#define KMI_BITDEPTH_16 1
#define KMI_BITDEPTH_24 2
#define KMI_BITDEPTH_32 3
#define KM_SURFACETYPE_FRAMEBUFFER 1
typedef struct _tagKMCURRENTLISTSTATE {
    KMDWORD ListType;
    KMDWORD GlobalParamSize;
    KMDWORD Reserved0;
    KMDWORD VertexBank;
} KMCURRENTLISTSTATE, *PKMCURRENTLISTSTATE;
typedef struct _tagKMVERTEXBUFFDESC {
    PKMDWORD *pCurrentPtr;
    PKMDWORD pGlobalParam;
    PKMCURRENTLISTSTATE pCurrentListState;
    PKMDWORD **ppBuffer;
    KMDWORD fActiveList;
    KMDWORD Reserved1;
    KMDWORD Reserved2;
    KMDWORD Reserved3;
} KMVERTEXBUFFDESC, *PKMVERTEXBUFFDESC;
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
#define KMI_CONFIG_FRAME_BUFFER 0x200
#define KMI_CONFIGURED 0x80000000
struct kmi_frame_request {
    PKMSURFACEDESC surface;
    KMINT32 width;
    KMINT32 height;
    KMBOOLEAN clear;
};
struct kmi_system_config {
    PKMVERTEXBUFFDESC buffer;

    KMDWORD opaque;
    KMDWORD opaque_modifier;
    KMDWORD translucent;
    KMDWORD translucent_modifier;
    KMDWORD punchthrough;
    KMBOOLEAN strip_buffer;
    struct kmi_frame_request request[2];
    PKMSURFACEDESC front;
    PKMSURFACEDESC back;
    KMBOOLEAN wait_vsync;
    KMINT32 width;
    KMINT32 height;
    KMINT32 bytes_per_pixel;

    KMINT32 buffer_mode;

    KMDWORD ta_buffer_size;
    KMDWORD texture_size;
    KMDWORD frame_buffer_size;

    KMDWORD region_opb_size;
};
#define DISPLAY_BPP 0xff

extern volatile struct kmi_device_extension g_kamui_device;
extern struct kmi_system_config g_kamui_config;
extern KMINT32 g_kamui_frame_request_count;

KMSTATUS kmCreateFrameBufferSurface(PKMSURFACEDESC pSurfaceDesc, KMINT32 nWidth, KMINT32 nHeight, KMBOOLEAN fStripBuffer, KMBOOLEAN fBufferClear);
extern KMINT32 kmiCopyToPVRMemory(void *dst, void *src, KMDWORD size);
extern KMDWORD kmiAddSysConfigFlag(KMDWORD flag);
extern KMDWORD kmiGetSysConfigFlag(void);
void gfx_set_frame_buffer_size(KMDWORD bpp, KMDWORD strip_buffer, KMDWORD height);
extern KMSTATUS kmiFBalloc(KMINT32 size, KMSURFACEDESC *surface);

KMSTATUS kmCreateFrameBufferSurface(PKMSURFACEDESC pSurfaceDesc, KMINT32 nWidth,
                                    KMINT32 nHeight, KMBOOLEAN fStripBuffer,
                                    KMBOOLEAN fBufferClear)
{
    KMDWORD zero[640];
    KMDWORD bit_depth[6] = {KMI_BITDEPTH_16, KMI_BITDEPTH_16, KMI_BITDEPTH_16,
                            KMI_BITDEPTH_16, KMI_BITDEPTH_24, KMI_BITDEPTH_32};
    KMSTATUS status;
    KMDWORD i;

    g_kamui_config.request[g_kamui_frame_request_count].surface = pSurfaceDesc;
    g_kamui_config.request[g_kamui_frame_request_count].width = nWidth;
    g_kamui_config.request[g_kamui_frame_request_count].height = nHeight;
    g_kamui_config.strip_buffer = fStripBuffer;
    g_kamui_config.request[g_kamui_frame_request_count].clear = fBufferClear;
    g_kamui_frame_request_count = (g_kamui_frame_request_count + 1) & 1;
    g_kamui_device.strip_buffer = fStripBuffer;
    if (g_kamui_config.buffer_mode) {
        gfx_set_frame_buffer_size(DISPLAY_BPP, fStripBuffer, nHeight);
    }
    if (kmiGetSysConfigFlag() == KMI_CONFIGURED) {
        status = kmiFBalloc(g_kamui_config.frame_buffer_size, pSurfaceDesc);
        if (status) {
            return status;
        }
        pSurfaceDesc->SurfaceType = KM_SURFACETYPE_FRAMEBUFFER;
        pSurfaceDesc->BitDepth = bit_depth[g_kamui_device.bpp];
        pSurfaceDesc->PixelFormat = g_kamui_device.bpp;
        pSurfaceDesc->u0.Width = g_kamui_config.width;
        pSurfaceDesc->u1.Height = g_kamui_config.height;
        if (fStripBuffer == TRUE) {
            pSurfaceDesc->fSurfaceFlags = 1;
        } else {
            pSurfaceDesc->fSurfaceFlags = 0;
        }
        if (fBufferClear == TRUE) {

            for (i = 0; i < 640; i = i + 1) {
                zero[i] = 0;
            }
            for (i = 0; i < pSurfaceDesc->uSize.dwFrameBufferSize;
                 i += sizeof(zero)) {

                do {

                    kmiCopyToPVRMemory((char *)pSurfaceDesc->pSurface + i,
                                       &zero[0], sizeof(zero));
                } while (0);
            }
        }
    } else {
        kmiAddSysConfigFlag(KMI_CONFIG_FRAME_BUFFER);
    }
    return KMSTATUS_SUCCESS;
}

void gfx_set_frame_buffer_size(KMDWORD bpp, KMDWORD strip_buffer, KMDWORD height)
{
    KMDWORD pixel_bits[6] = {16, 16, 16, 16, 24, 32};
    KMINT32 width;

    if (g_kamui_device.video_mode == KM_VGA ||
        (g_kamui_device.display_mode & KM_DSPMODE_WIDTH_640)) {
        width = 640;
    } else {
        width = 320;
    }
    if (strip_buffer == TRUE) {
        height = (height + 31) & ~31;
        g_kamui_device.fb_read_control =
            (g_kamui_device.fb_read_control & 0xffa0ffff) |
            (strip_buffer << 22) | (((height >> 5) & 0x1f) << 16);
    } else if (g_kamui_device.video_mode == KM_VGA) {
        height = 480;
    } else if (FLICKER_FREE) {
        height = 240;
    } else if (g_kamui_device.display_mode & KM_DSPMODE_HEIGHT_480) {
        height = 480;
    } else {
        height = 240;
    }
    g_kamui_config.width = width;
    g_kamui_config.height = height;
    if (bpp != DISPLAY_BPP) {
        g_kamui_config.bytes_per_pixel = pixel_bits[bpp] >> 3;
    } else {
        g_kamui_config.bytes_per_pixel =
            pixel_bits[g_kamui_device.bpp] >> 3;
    }
    g_kamui_config.frame_buffer_size = g_kamui_config.width *
                                        g_kamui_config.height *
                                        g_kamui_config.bytes_per_pixel;
}
