/* @unit 0c0f9460-0c0faee0 @data 0c15aa30-0c15aaa0 @fill 00:00:0900 @poolalign 32 -extra=a=800 -speed */
/* Kamui vertex buffers and system configuration (kmvtxbuf.c). */
#define TRUE (1)
typedef unsigned int KMSTATUS;
typedef int KMINT32;
typedef int KMBOOLEAN;
typedef unsigned int KMUINT32;
typedef unsigned long KMDWORD;
typedef KMDWORD *PKMDWORD;
typedef float KMFLOAT;
#define KMSTATUS_SUCCESS 0
#define KMSTATUS_NOT_ENOUGH_MEMORY 3
#define KMSTATUS_LAST_LIST_UNDER_DMA 13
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
#define KM_OPAQUE_POLYGON 0
#define KM_OPAQUE_MODIFIER 1
#define KM_TRANS_POLYGON 2
#define KM_TRANS_MODIFIER 3
#define KM_PUNCHTHROUGH_POLYGON 4
#define KM_NOFOG 2
#define KM_MIPMAP_D_ADJUST_1_00 0x00000004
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
typedef enum {
    KM_DSPBPP_RGB565 = 0,
    KM_DSPBPP_RGB555 = 1,
    KM_DSPBPP_ARGB1555 = 3,
    KM_DSPBPP_RGB888 = 4,
    KM_DSPBPP_ARGB8888 = 5
} KMBPPMODE;
typedef struct tagKMVERTEX1 {
    KMDWORD ParamControlWord;
    KMFLOAT fX;
    KMFLOAT fY;
    union {
        KMFLOAT fZ;
        KMFLOAT fInvW;
    } u;
    KMFLOAT fBaseAlpha;
    KMFLOAT fBaseRed;
    KMFLOAT fBaseGreen;
    KMFLOAT fBaseBlue;
} KMVERTEX1, *PKMVERTEX1;
typedef enum { KM_LATENCYMODEL_3V = 0, KM_LATENCYMODEL_2V = 1 } KMLATENCYMODEL;
typedef enum {
    KM_VERTEXBUFMODEL_NORMAL = 0x00,
    KM_VERTEXBUFMODEL_NOBUF_OPAQUE = 0x20,
    KM_VERTEXBUFMODEL_NOBUF_OPAQUE_MODIFIER = 0x21,
    KM_VERTEXBUFMODEL_NOBUF_TRANS = 0x22,
    KM_VERTEXBUFMODEL_NOBUF_TRANS_MODIFIER = 0x23,
    KM_VERTEXBUFMODEL_NOBUF_PUNCH_THROUGH = 0x24
} KMVERTEXBUFMODEL;
#define KM_CONFIGFLAG_ENABLE_CLEAR_FRAMEBUFFER 0x00000001
#define KM_CONFIGFLAG_ENABLE_STRIPBUFFER 0x00000002
#define KM_CONFIGFLAG_ENABLE_2V_LATENCY 0x00000010
#define KM_CONFIGFLAG_NOWAITVSYNC 0x00000020
#define KM_CONFIGFLAG_USEDIRECTMODE 0x00010000
#define KM_CONFIGFLAG_NOWAIT_FINISH_TEXTUREDMA 0x00100000
typedef struct _tagKMSYSTEMCONFIGSTRUCT {
    KMDWORD dwSize;
    KMDWORD flags;
    PKMSURFACEDESC *ppSurfaceDescArray;
    KMUINT32 nNumOfFrameBuffer;
    KMUINT32 nWidth;
    KMUINT32 nHeight;
    KMBPPMODE nBpp;
    KMUINT32 nTextureMemorySize;
    PKMVERTEXBUFFDESC pBufferDesc;
    PKMDWORD pVertexBuffer;
    KMUINT32 nVertexBufferSize;
    KMFLOAT fBufferSize[5];
    KMDWORD reserved01;
    KMDWORD reserved02;
    KMDWORD reserved03;
    KMDWORD reserved04;
    KMDWORD reserved05;
    KMDWORD reserved06;
    KMDWORD reserved07;
    KMVERTEXBUFMODEL nVbufModel;
} KMSYSTEMCONFIGSTRUCT, *PKMSYSTEMCONFIGSTRUCT;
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
#define KMI_CAP_TWO_ENTRIES 0x20
#define KMI_CAP_DUMMY_OPAQUE 0x40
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
#define RUN_WAIT_VSYNC()                                                        g_kamui_device.callback[WAIT_VSYNC_CALLBACK].function(                  g_kamui_device.callback[WAIT_VSYNC_CALLBACK].argument)
#define DMA_QUEUE_FULL 0x100
#define DMA_SOURCE_UP 0x10
#define KMI_CONFIG_VERTEX_BUFFER 0x100
#define KMI_CONFIG_ALL 0xb00
#define KMI_CONFIGURED 0x80000000
struct kmi_frame_request {
    PKMSURFACEDESC surface;
    KMINT32 width;
    KMINT32 height;
    KMBOOLEAN clear;
};
#define KMI_BUFFERS_MADE 0
#define KMI_BUFFERS_VERTEX 1
#define KMI_BUFFERS_TA 2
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
#define OPB_DOWNWARD_SHIFT 16
#define OPB_DOWNWARD (1UL << OPB_DOWNWARD_SHIFT)
#define OPB_SHIFT(list) (17 + (2 * (list)))
struct kmi_global_parameter {
    KMDWORD control;
    KMDWORD isp;
    KMDWORD tsp;
    KMDWORD texture;
    KMDWORD data[12];
};
struct list_header {
    KMDWORD control;
    KMDWORD isp;
    KMDWORD tsp;
    KMDWORD texture;
    KMDWORD data[4];
};
#define LIST_HEADER_WORDS (sizeof(struct list_header) / sizeof(KMDWORD))
struct dummy_polygon {
    struct list_header header;
    KMVERTEX1 vertex[3];
};
#define TA_INPUT 0x10000000UL
#define SOFT_RESET 0x008
#define TA_OL_BASE 0x124
#define TA_ISP_BASE 0x128
#define TA_OL_LIMIT 0x12c
#define TA_ISP_LIMIT 0x130
#define TA_LIST_INIT 0x144
#define TA_NEXT_OPB_INIT 0x164
#define LIST_BIT(list) (1 << (list))
#define PCW_POLYGON 0x80000000
#define PCW_LIST_SHIFT 24
#define HEADER_TSP                                                              (((KMDWORD)KM_NOFOG << 22) | ((KMDWORD)KM_MIPMAP_D_ADJUST_1_00 << 8))
#define DUMMY_OPAQUE_WORDS (sizeof(struct dummy_polygon) / sizeof(KMDWORD))
#define LIST_SPARE_WORDS 16
#define DUMMY_OPAQUE_SHARE                                                      (LIST_HEADER_WORDS + DUMMY_OPAQUE_WORDS + LIST_SPARE_WORDS)
#define OPB_NONE 0
#define OPB_8 1
#define OPB_16 2
#define OPB_32 3
#define OPB_FIELD(code, list)                                                   (((code) << OPB_SHIFT(list)) & (3UL << OPB_SHIFT(list)))
#define OPB_CODE(options, list) (((options) >> OPB_SHIFT(list)) & 3)

extern volatile struct kmi_device_extension g_kamui_device;
extern struct kmi_system_config g_kamui_config;
extern struct kmi_global_parameter k_kamui_global_param;
extern KMCURRENTLISTSTATE g_kamui_current_list_state;
extern PKMDWORD *g_kamui_list_base_ptr;
extern PKMDWORD *g_kamui_list_write_ptrs;
extern PKMDWORD *g_kamui_list_write_ptr;
extern PKMDWORD *g_kamui_vertex_buffer_ptrs[2];
extern PKMDWORD g_kamui_vertex_list_ptrs[2][5];
extern PKMDWORD g_kamui_list_base_ptrs[5];
extern PKMDWORD g_kamui_list_start_ptrs[5];
extern KMDWORD g_kamui_list_type;
extern PKMDWORD g_kamui_ta_buffers[2];
extern KMDWORD g_kamui_list_offsets[5];
extern KMDWORD g_kamui_sysconfig_flags;
extern KMDWORD g_kamui_ta_direct_mode;

KMDWORD kmGetCurrentVertexOffset(KMINT32 ListType);
KMSTATUS kmChangeVertexOffset(KMINT32 ListType, KMDWORD VertexOffset);
KMSTATUS kmChangeVertexPCW(KMINT32 ListType, KMDWORD VertexPCW, KMDWORD IncPtr);
KMSTATUS kmFlushVertexBuffer(KMINT32 ListType);
KMSTATUS kmQueryFinishFlushVertexBuffer(void);
extern PKMDWORD kmiMemCopy8(PKMDWORD dstPtr, PKMDWORD SrcAdr, KMDWORD Size);
KMSTATUS kmSetSystemConfiguration(PKMSYSTEMCONFIGSTRUCT pSystemConfigStruct);
extern KMSTATUS kmCreateFrameBufferSurface(PKMSURFACEDESC pSurfaceDesc, KMINT32 nWidth, KMINT32 nHeight, KMBOOLEAN fStripBuffer, KMBOOLEAN fBufferClear);
extern KMSTATUS kmActivateFrameBuffer(PKMSURFACEDESC pPrimarySurfaceDesc, PKMSURFACEDESC pBackBufferSurfaceDesc, KMBOOLEAN fStripBuffer, KMBOOLEAN fWaitVSync);
KMSTATUS kmCreateVertexBuffer(PKMVERTEXBUFFDESC pBufferDesc, KMINT32 OpaquePolygonBuffer, KMINT32 OpaqueModifierBuffer, KMINT32 TransPolygonBuffer, KMINT32 TransModifierBuffer);
KMSTATUS kmCreateTABuffer(PKMVERTEXBUFFDESC pBufferDesc, KMINT32 TABuffer);
KMSTATUS kmDiscardVertexBuffer(PKMVERTEXBUFFDESC pBufferDesc);
KMSTATUS kmChangeLatencyModel(KMLATENCYMODEL LatencyModel, KMVERTEXBUFMODEL VbufModel);
extern KMINT32 kmiWriteRegister(KMDWORD reg, KMDWORD value);
extern KMDWORD kmiReadRegister(KMDWORD reg);
extern void kmiMemCopy4(void *dst, void *src, KMDWORD size);
extern KMINT32 kmiGetProfileInt(const char *section, const char *key, KMINT32 fallback);
void kmiDiscardRenderPipeline(void);
extern KMSTATUS kmiDMAtoTARequest(KMDWORD target, const KMDWORD *source, KMDWORD length, KMDWORD flags, KMDWORD **handle);
extern KMBOOLEAN kmiQueryFinishDMA(KMDWORD handle);
KMDWORD kmiAddSysConfigFlag(KMDWORD flag);
KMDWORD kmiSetSysConfigFlag(KMDWORD flag);
KMDWORD kmiGetSysConfigFlag(void);
KMSTATUS kmiAllocSysConfig(KMDWORD buffer_mode);
extern void gfx_set_frame_buffer_size(KMDWORD bpp, KMDWORD strip_buffer, KMDWORD height);
extern KMSTATUS kmi_init_vram_layout(void);
extern void kmi_set_system_config(KMDWORD region_array, KMDWORD object_list, KMDWORD isp_params, KMDWORD tsp_params, KMDWORD options, KMDWORD unk);
void kmiFlipVertexBuffer(KMDWORD bank);
KMDWORD kmiChkActiveListType(KMDWORD opaque, KMDWORD opaque_modifier, KMDWORD translucent, KMDWORD translucent_modifier, KMDWORD punchthrough);
KMDWORD kmiGetPackOBPParam(KMDWORD opaque, KMDWORD opaque_modifier, KMDWORD translucent, KMDWORD translucent_modifier, KMDWORD punchthrough, KMDWORD direct);
void kmiCopyDummyGlobalData(KMDWORD bank_count);
void kmiGetNativeRegOBPSize(KMDWORD options);
KMSTATUS kmiGetVertexBasePointer(KMDWORD opaque, KMDWORD opaque_modifier, KMDWORD translucent, KMDWORD translucent_modifier, KMDWORD punchthrough, KMDWORD words, KMDWORD bank_count);
PKMDWORD *kmiGetDstVertexBuffer(void);

PKMDWORD *kmiGetDstVertexBuffer(void)
{
    return &g_kamui_list_write_ptrs[g_kamui_list_type];
}

KMSTATUS kmCreateVertexBuffer(PKMVERTEXBUFFDESC pBufferDesc,
                              KMINT32 OpaquePolygonBuffer,
                              KMINT32 OpaqueModifierBuffer,
                              KMINT32 TransPolygonBuffer,
                              KMINT32 TransModifierBuffer)
{
    KMSTATUS status = KMSTATUS_SUCCESS;
    KMDWORD sizes[4];

    KMDWORD opb_words[4] = {0, 8, 16, 32};
    KMDWORD i;
    KMDWORD bank_count = 2;
    KMDWORD lists;
    KMDWORD words;
    KMDWORD options;
    KMDWORD available;
    KMDWORD total;

    g_kamui_config.buffer_mode = KMI_BUFFERS_VERTEX;
    if (g_kamui_device.capabilities & KMI_CAP_DUMMY_OPAQUE) {
        OpaquePolygonBuffer += DUMMY_OPAQUE_WORDS;
    }
    g_kamui_config.buffer = pBufferDesc;
    g_kamui_config.opaque = OpaquePolygonBuffer;
    g_kamui_config.opaque_modifier = OpaqueModifierBuffer;
    g_kamui_config.translucent = TransPolygonBuffer;
    g_kamui_config.translucent_modifier = TransModifierBuffer;
    if (kmiGetSysConfigFlag() == KMI_CONFIGURED) {
        lists =
            kmiChkActiveListType(OpaquePolygonBuffer, OpaqueModifierBuffer,
                                 TransPolygonBuffer, TransModifierBuffer, 0);
        pBufferDesc->fActiveList = g_kamui_device.lists_used;
        g_kamui_ta_direct_mode = 0;
        for (i = 0; i < 4; i++) {
            g_kamui_list_offsets[i] = 0;
        }
        options =
            kmiGetPackOBPParam(OpaquePolygonBuffer, OpaqueModifierBuffer,
                               TransPolygonBuffer, TransModifierBuffer, 0, 0);
        kmiGetNativeRegOBPSize(options);
        total = OpaquePolygonBuffer + OpaqueModifierBuffer +
                TransPolygonBuffer + TransModifierBuffer;
        words = total + (lists * 8) + 160;
        sizes[0] = OpaquePolygonBuffer;
        sizes[1] = OpaqueModifierBuffer;
        sizes[2] = TransPolygonBuffer;
        sizes[3] = TransModifierBuffer;
        if (sizes[0]) {
            sizes[0] -= LIST_SPARE_WORDS;
        }
        for (i = 1; i < 4; i++) {
            if (sizes[i]) {
                sizes[i] -= LIST_SPARE_WORDS;
            }
        }
        g_kamui_config.opaque = sizes[0];
        g_kamui_config.opaque_modifier = sizes[1];
        g_kamui_config.translucent = sizes[2];
        g_kamui_config.translucent_modifier = sizes[3];
        OpaquePolygonBuffer = sizes[0];
        OpaqueModifierBuffer = sizes[1];
        TransPolygonBuffer = sizes[2];
        TransModifierBuffer = sizes[3];
        if (g_kamui_device.latency_model == KM_LATENCYMODEL_2V) {
            bank_count = 1;
        }
        status = kmiGetVertexBasePointer(
            OpaquePolygonBuffer, OpaqueModifierBuffer, TransPolygonBuffer,
            TransModifierBuffer, 0, words, bank_count);
        if (status) {
            return status;
        }
        gfx_set_frame_buffer_size(DISPLAY_BPP, g_kamui_config.strip_buffer,
                          g_kamui_config.request[0].height);
        if (total < 0x10000) {
            total = 0x10000;
        }
        g_kamui_config.ta_buffer_size =
            (total * 4) + g_kamui_config.region_opb_size;
        available = 0x200000 - g_kamui_config.frame_buffer_size;
        if (g_kamui_config.ta_buffer_size > available) {
            g_kamui_config.ta_buffer_size = available;
        }
        status = kmiTAallocEx(g_kamui_config.ta_buffer_size, &g_kamui_ta_buffers[0],
                              &g_kamui_ta_buffers[1]);
        if (status) {
            return status;
        }
        g_kamui_device.ta_buffer_size = g_kamui_config.ta_buffer_size;
        kmi_set_system_config(g_kamui_device.ta_layout[0].region_array >> 7,
                            g_kamui_device.ta_layout[0].object_list >> 7,
                            g_kamui_device.ta_layout[0].isp_params >> 7,
                            g_kamui_device.ta_layout[0].tsp_params >> 7,
                            options & ~g_kamui_config.strip_buffer, 0);
        g_kamui_list_base_ptrs[0] = g_kamui_vertex_list_ptrs[0][0];
        g_kamui_list_base_ptrs[1] = g_kamui_vertex_list_ptrs[0][1];
        g_kamui_list_base_ptrs[2] = g_kamui_vertex_list_ptrs[0][2];
        g_kamui_list_base_ptrs[3] = g_kamui_vertex_list_ptrs[0][3];
        for (i = 0; i < 4; i++) {
            g_kamui_list_start_ptrs[i] = g_kamui_list_base_ptrs[i];
        }
        g_kamui_current_list_state.ListType = 0;
        g_kamui_current_list_state.GlobalParamSize = 0;
        g_kamui_current_list_state.Reserved0 = 0;
        g_kamui_current_list_state.VertexBank = 0;

        g_kamui_list_base_ptr = *g_kamui_vertex_list_ptrs;
        g_kamui_list_write_ptrs = g_kamui_list_base_ptrs;
        for (i = 0; i < bank_count; i++) {
            g_kamui_vertex_buffer_ptrs[i] = g_kamui_vertex_list_ptrs[i];
        }
        kmiCopyDummyGlobalData(bank_count);
        for (i = 0; i < 4; i++) {
            g_kamui_list_write_ptrs[i] += g_kamui_list_offsets[i];
        }
        pBufferDesc->pCurrentPtr = g_kamui_list_base_ptrs;
        pBufferDesc->pGlobalParam = &k_kamui_global_param.control;
        pBufferDesc->pCurrentListState = &g_kamui_current_list_state;
        pBufferDesc->ppBuffer = g_kamui_vertex_buffer_ptrs;
    } else if (kmiAddSysConfigFlag(KMI_CONFIG_VERTEX_BUFFER) ==
               KMI_CONFIG_ALL) {
        kmiSetSysConfigFlag(KMI_CONFIGURED);
        status = kmiAllocSysConfig(g_kamui_config.buffer_mode);
    }
    return status;
}

void kmiFlipVertexBuffer(KMDWORD bank)
{
    KMDWORD i;

    if (g_kamui_device.latency_model != KM_LATENCYMODEL_2V) {
        g_kamui_list_base_ptr = g_kamui_vertex_list_ptrs[bank];
    } else {
        g_kamui_list_base_ptr = g_kamui_vertex_list_ptrs[0];
    }
    g_kamui_list_write_ptrs[0] = g_kamui_list_base_ptr[0];
    g_kamui_list_write_ptrs[1] = g_kamui_list_base_ptr[1];
    g_kamui_list_write_ptrs[2] = g_kamui_list_base_ptr[2];
    g_kamui_list_write_ptrs[3] = g_kamui_list_base_ptr[3];
    g_kamui_list_write_ptrs[4] = g_kamui_list_base_ptr[4];
    for (i = 0; i < 5; i++) {
        g_kamui_list_start_ptrs[i] = g_kamui_list_write_ptrs[i];
    }
    g_kamui_current_list_state.VertexBank = bank & 1;
    for (i = 0; i < 5; i++) {
        g_kamui_list_write_ptrs[i] += g_kamui_list_offsets[i];
    }
}

KMSTATUS kmFlushVertexBuffer(KMINT32 ListType)
{
    KMDWORD *handle;
    KMDWORD bytes =
        (g_kamui_list_write_ptrs[ListType] - g_kamui_list_start_ptrs[ListType]) * 4;

    while (kmiDMAtoTARequest(TA_INPUT, g_kamui_list_start_ptrs[ListType], bytes,
                             DMA_SOURCE_UP, &handle) == DMA_QUEUE_FULL) {
    }
    g_kamui_list_write_ptrs[ListType] =
        g_kamui_list_start_ptrs[ListType] + g_kamui_list_offsets[ListType];

    g_kamui_device.flush_dma = *handle;
    return KMSTATUS_SUCCESS;
}

KMSTATUS kmQueryFinishFlushVertexBuffer(void)
{
    if (kmiQueryFinishDMA(g_kamui_device.flush_dma) != TRUE) {
        return KMSTATUS_LAST_LIST_UNDER_DMA;
    }
    return KMSTATUS_SUCCESS;
}

KMSTATUS kmCreateTABuffer(PKMVERTEXBUFFDESC pBufferDesc, KMINT32 TABuffer)
{
    KMDWORD lists[4];
    KMDWORD options;
    KMDWORD available;
    KMSTATUS status;

    g_kamui_config.buffer_mode = KMI_BUFFERS_TA;
    g_kamui_config.buffer = pBufferDesc;
    g_kamui_config.ta_buffer_size = TABuffer;
    if (kmiGetSysConfigFlag() == KMI_CONFIGURED) {
        g_kamui_ta_direct_mode = 1;
        g_kamui_device.ta_slot = g_kamui_device.write_slot;
        g_kamui_device.slot_state[g_kamui_device.write_slot] =
            SLOT_IN_TA;

        *(volatile long *)&g_kamui_device.ta_busy = 0;
        g_kamui_device.flip_pending = 1;
        lists[0] = pBufferDesc->fActiveList & LIST_BIT(KM_OPAQUE_POLYGON);
        lists[1] = pBufferDesc->fActiveList & LIST_BIT(KM_OPAQUE_MODIFIER);
        lists[2] = pBufferDesc->fActiveList & LIST_BIT(KM_TRANS_POLYGON);
        lists[3] = pBufferDesc->fActiveList & LIST_BIT(KM_TRANS_MODIFIER);
        kmiChkActiveListType(lists[0], lists[1], lists[2], lists[3], 0);
        options =
            kmiGetPackOBPParam(lists[0], lists[1], lists[2], lists[3], 0, 1);
        kmiGetNativeRegOBPSize(options);

        g_kamui_config.ta_buffer_size = g_kamui_config.ta_buffer_size >> 1;
        gfx_set_frame_buffer_size(DISPLAY_BPP, g_kamui_config.strip_buffer,
                          g_kamui_config.request[0].height);
        available = 0x200000 - g_kamui_config.frame_buffer_size;
        if (g_kamui_config.ta_buffer_size > available) {
            g_kamui_config.ta_buffer_size = available;
        }
        status = kmiTAallocEx(g_kamui_config.ta_buffer_size, &g_kamui_ta_buffers[0],
                              &g_kamui_ta_buffers[1]);
        if (status) {
            return status;
        }
        g_kamui_device.ta_buffer_size = g_kamui_config.ta_buffer_size;
        kmi_set_system_config(g_kamui_device.ta_layout[0].region_array >> 7,
                            g_kamui_device.ta_layout[0].object_list >> 7,
                            g_kamui_device.ta_layout[0].isp_params >> 7,
                            g_kamui_device.ta_layout[0].tsp_params >> 7,
                            options & ~g_kamui_config.strip_buffer, 0);
        g_kamui_device.ta_busy = 1;
    } else {

        if (kmiAddSysConfigFlag(KMI_CONFIG_VERTEX_BUFFER) == KMI_CONFIG_ALL) {
            kmiSetSysConfigFlag(KMI_CONFIGURED);
            status = kmiAllocSysConfig(g_kamui_config.buffer_mode);
        }
    }

    return status;
}

KMSTATUS kmDiscardVertexBuffer(PKMVERTEXBUFFDESC pBufferDesc)
{
    KMSTATUS status;
    int i;

    status = kmiFBfreeEx(g_kamui_ta_buffers[0], g_kamui_ta_buffers[1]);
    if (status) {
        return status;
    }
    for (i = 0; i < 5; i++) {
        g_kamui_list_offsets[i] = 0;
    }
    return KMSTATUS_SUCCESS;
}

KMSTATUS kmChangeLatencyModel(KMLATENCYMODEL LatencyModel,
                              KMVERTEXBUFMODEL VbufModel)
{
    g_kamui_device.vsync_count = 0;
    while (g_kamui_device.ta_busy) {
        RUN_WAIT_VSYNC();
        if (g_kamui_device.vsync_count > 10) {
            break;
        }
    }
    g_kamui_device.latency_model = LatencyModel;
    g_kamui_device.vertex_buffer_model = VbufModel;
    g_kamui_device.vertex_buffer_list = VbufModel & 15;
    g_kamui_device.slot_state[0] = SLOT_FILLING;
    g_kamui_device.slot_state[1] = SLOT_FREE;
    g_kamui_device.slot_state[2] = SLOT_FREE;
    g_kamui_device.slot_state[3] = SLOT_FREE;
    g_kamui_device.write_slot = 0;
    g_kamui_device.render_slot = 0;
    g_kamui_device.ta_slot = 0;
    return KMSTATUS_SUCCESS;
}

KMDWORD kmGetCurrentVertexOffset(KMINT32 ListType)
{
    return g_kamui_list_write_ptrs[ListType] - g_kamui_list_start_ptrs[ListType];
}

KMSTATUS kmChangeVertexOffset(KMINT32 ListType, KMDWORD VertexOffset)
{
    g_kamui_list_write_ptrs[ListType] = g_kamui_list_start_ptrs[ListType] + VertexOffset;
    return KMSTATUS_SUCCESS;
}

KMSTATUS kmChangeVertexPCW(KMINT32 ListType, KMDWORD VertexPCW, KMDWORD IncPtr)
{
    g_kamui_list_write_ptr = &g_kamui_list_write_ptrs[ListType];
    kmiMemCopy8(*g_kamui_list_write_ptr, &VertexPCW, 4);
    *g_kamui_list_write_ptr += IncPtr;
    return KMSTATUS_SUCCESS;
}

KMSTATUS kmSetSystemConfiguration(PKMSYSTEMCONFIGSTRUCT pSystemConfigStruct)
{
    KMFLOAT shares[5];
    KMFLOAT sum = 0;
    KMDWORD bank_count = 2;
    KMDWORD clear;
    KMDWORD strip_buffer;
    KMDWORD wait_vsync;
    KMDWORD available;
    KMDWORD ta_size;
    KMDWORD i;
    KMDWORD total;
    KMDWORD largest_index;
    KMDWORD sizes[5];
    PKMDWORD buffers[2];
    KMDWORD direct_lists[5];
    KMDWORD options;
    KMDWORD *opaque_modifier;
    KMDWORD *translucent;
    KMDWORD *translucent_modifier;
    long largest;
    KMDWORD excess;
    KMDWORD *size;
    KMDWORD *out;
    KMSTATUS status;

    if (0) {
        if (pSystemConfigStruct->nNumOfFrameBuffer) {
        }
    }
    kmi_init_vram_layout();
    kmiDiscardRenderPipeline();
    g_kamui_config.buffer_mode = KMI_BUFFERS_MADE;
    if (pSystemConfigStruct->flags & KM_CONFIGFLAG_ENABLE_CLEAR_FRAMEBUFFER) {
        clear = 1;
    } else {
        clear = 0;
    }
    if (pSystemConfigStruct->flags & KM_CONFIGFLAG_NOWAITVSYNC) {
        wait_vsync = 0;
    } else {
        wait_vsync = 1;
    }
    if (pSystemConfigStruct->flags & KM_CONFIGFLAG_ENABLE_STRIPBUFFER) {
        strip_buffer = 1;
    } else {
        strip_buffer = 0;
    }
    if (pSystemConfigStruct->flags & KM_CONFIGFLAG_NOWAIT_FINISH_TEXTUREDMA) {
        g_kamui_device.frame_dma_wait = 0;
    } else {
        g_kamui_device.frame_dma_wait = 1;
    }
    gfx_set_frame_buffer_size(DISPLAY_BPP, strip_buffer, pSystemConfigStruct->nHeight);
    if (!(pSystemConfigStruct->flags & KM_CONFIGFLAG_USEDIRECTMODE)) {
        g_kamui_ta_direct_mode = 0;
        if (pSystemConfigStruct->flags & KM_CONFIGFLAG_ENABLE_2V_LATENCY) {
            g_kamui_device.latency_model = KM_LATENCYMODEL_2V;
            g_kamui_device.frame_dma_wait = 1;
        } else {
            g_kamui_device.latency_model = KM_LATENCYMODEL_3V;
        }
        kmChangeLatencyModel(g_kamui_device.latency_model,
                             pSystemConfigStruct->nVbufModel);
        available = pSystemConfigStruct->nVertexBufferSize;
        g_kamui_device.vertex_base =
            (KMDWORD)pSystemConfigStruct->pVertexBuffer;

        if (*(KMDWORD *)&g_kamui_device.vertex_base & 31) {
            available -=
                32 - (*(KMDWORD *)&g_kamui_device.vertex_base & 31);
            g_kamui_device.vertex_base =
                (*(KMDWORD *)&g_kamui_device.vertex_base + 31) & ~31UL;
        }
        if (g_kamui_device.latency_model == KM_LATENCYMODEL_3V) {
            available >>= 1;
        }
        for (i = 0; i < 5; i++) {
            sizes[i] = 0;
        }
        for (i = 0; i < 5; i++) {
            sum += pSystemConfigStruct->fBufferSize[i];
        }
        if (sum > 100.0F) {

            for (i = 0; i < 5; i = i + 1) {
                shares[i] = pSystemConfigStruct->fBufferSize[i] * 100.0F / sum;
            }
        } else {
            for (i = 0; i < 5; i++) {
                shares[i] = pSystemConfigStruct->fBufferSize[i];
            }
        }

        for (i = 0; i < 5; i = i + 1) {
            sizes[i] = (KMDWORD)(shares[i] * available / 100.0F) & ~7UL;
        }
        if (g_kamui_device.capabilities & KMI_CAP_DUMMY_OPAQUE) {
            if (sizes[0] < DUMMY_OPAQUE_SHARE) {
                sizes[0] += DUMMY_OPAQUE_SHARE;
            }
        }
        total = 0;
        largest = -1;
        for (i = 0; i < 5; i++) {

            size = &sizes[i];
            total += *size;
            if (*(long *)size > largest) {
                largest_index = i;
                largest = sizes[i];
            }
        }
        if (total > available) {

            excess = total - available;
            sizes[largest_index] -= excess;
            sizes[largest_index] &= ~31UL;
        }
        if (sizes[0]) {
            sizes[0] -= LIST_SPARE_WORDS;
        }

        for (i = 1, out = size = &sizes[1]; i < 5; i++, out++, size++) {
            if (*size) {
                *out -= LIST_SPARE_WORDS;
            }
        }
        g_kamui_config.buffer = pSystemConfigStruct->pBufferDesc;
        g_kamui_config.opaque = sizes[0];
        g_kamui_config.opaque_modifier = sizes[1];
        g_kamui_config.translucent = sizes[2];
        g_kamui_config.translucent_modifier = sizes[3];
        g_kamui_config.punchthrough = sizes[4];

        opaque_modifier = &sizes[1];
        translucent = &sizes[2];
        translucent_modifier = &sizes[3];
        kmiChkActiveListType(sizes[0], *opaque_modifier, *translucent, *translucent_modifier, sizes[4]);
        pSystemConfigStruct->pBufferDesc->fActiveList =
            g_kamui_device.lists_used;
        for (i = 0; i < 5; i++) {
            g_kamui_list_offsets[i] = 0;
        }
        options = kmiGetPackOBPParam(sizes[0], sizes[1], sizes[2], sizes[3],
                                     sizes[4], 0);
        kmiGetNativeRegOBPSize(options);
        if (g_kamui_device.latency_model == KM_LATENCYMODEL_2V) {
            bank_count = 1;
        }
        kmiGetVertexBasePointer(sizes[0], sizes[1], sizes[2], sizes[3],
                                sizes[4], 0, bank_count);
        g_kamui_list_base_ptrs[0] = g_kamui_vertex_list_ptrs[0][0];
        g_kamui_list_base_ptrs[1] = g_kamui_vertex_list_ptrs[0][1];
        g_kamui_list_base_ptrs[2] = g_kamui_vertex_list_ptrs[0][2];
        g_kamui_list_base_ptrs[3] = g_kamui_vertex_list_ptrs[0][3];
        g_kamui_list_base_ptrs[4] = g_kamui_vertex_list_ptrs[0][4];
        for (i = 0; i < 5; i++) {
            g_kamui_list_start_ptrs[i] = g_kamui_list_base_ptrs[i];
        }
        g_kamui_current_list_state.ListType = 0;
        g_kamui_current_list_state.GlobalParamSize = 0;
        g_kamui_current_list_state.Reserved0 = 0;
        g_kamui_current_list_state.VertexBank = 0;

        g_kamui_list_base_ptr = *g_kamui_vertex_list_ptrs;
        g_kamui_list_write_ptrs = g_kamui_list_base_ptrs;
        for (i = 0; i < bank_count; i++) {
            g_kamui_vertex_buffer_ptrs[i] = g_kamui_vertex_list_ptrs[i];
        }
        kmiCopyDummyGlobalData(bank_count);
        for (i = 0; i < 5; i++) {
            g_kamui_list_write_ptrs[i] += g_kamui_list_offsets[i];
        }
    } else {
        g_kamui_device.frame_dma_wait = 1;
        g_kamui_ta_direct_mode = 1;
        g_kamui_device.ta_slot = g_kamui_device.write_slot;
        g_kamui_device.slot_state[g_kamui_device.write_slot] =
            SLOT_IN_TA;
        g_kamui_device.ta_busy = 0;
        g_kamui_device.flip_pending = 1;
        direct_lists[0] = pSystemConfigStruct->pBufferDesc->fActiveList &
                          LIST_BIT(KM_OPAQUE_POLYGON);
        direct_lists[1] = pSystemConfigStruct->pBufferDesc->fActiveList &
                          LIST_BIT(KM_OPAQUE_MODIFIER);

        
        direct_lists[2] = pSystemConfigStruct->pBufferDesc->fActiveList &
                       LIST_BIT(KM_TRANS_POLYGON);
        direct_lists[3] = pSystemConfigStruct->pBufferDesc->fActiveList &
                          LIST_BIT(KM_TRANS_MODIFIER);
        translucent = &direct_lists[2];
        translucent_modifier = &direct_lists[3];
        direct_lists[4] =
            (direct_lists[4] = pSystemConfigStruct->pBufferDesc->fActiveList &
                               LIST_BIT(KM_PUNCHTHROUGH_POLYGON),
             direct_lists[4]);
        kmiChkActiveListType(direct_lists[0], direct_lists[1], *translucent,
                             *translucent_modifier, direct_lists[4]);
        options =
            kmiGetPackOBPParam(direct_lists[0], direct_lists[1], direct_lists[2],
                               direct_lists[3], direct_lists[4], 1);
        kmiGetNativeRegOBPSize(options);
    }
    g_kamui_config.texture_size = pSystemConfigStruct->nTextureMemorySize;
    if (g_kamui_config.texture_size & 7) {

        g_kamui_config.texture_size += 7;
        g_kamui_config.texture_size &= ~7UL;
    }
    g_kamui_config.ta_buffer_size = (g_kamui_device.texture_memory_size -
                                      (g_kamui_config.texture_size * 4) -
                                      (g_kamui_config.frame_buffer_size * 2)) /
                                     2;
    if (kmiGetProfileInt("HARDWARE\0\0\0", "EnableTexture16MB\0\0", 0) == 1) {
        if (g_kamui_config.ta_buffer_size > 0x400000) {
            g_kamui_config.ta_buffer_size = 0x400000;
        }
    } else {
        if (g_kamui_config.ta_buffer_size > 0x200000) {
            g_kamui_config.ta_buffer_size = 0x200000;
        }
    }
    ta_size = g_kamui_config.ta_buffer_size;
    if (ta_size < g_kamui_config.region_opb_size) {
        return KMSTATUS_NOT_ENOUGH_MEMORY;
    }
    status = kmiTAallocEx(ta_size, &buffers[0], &buffers[1]);
    if (0) {
        ta_size++;
        available = ta_size;
        if (available) {
        }
    }
    if (status) {
        return status;
    }
    g_kamui_device.ta_buffer_size = g_kamui_config.ta_buffer_size;
    kmi_set_system_config(g_kamui_device.ta_layout[0].region_array >> 7,
                        g_kamui_device.ta_layout[0].object_list >> 7,
                        g_kamui_device.ta_layout[0].isp_params >> 7,
                        g_kamui_device.ta_layout[0].tsp_params >> 7,
                        options & ~strip_buffer, 0);
    if (pSystemConfigStruct->flags & KM_CONFIGFLAG_USEDIRECTMODE) {
        g_kamui_device.ta_busy = 1;
    }
    pSystemConfigStruct->pBufferDesc->pCurrentPtr = g_kamui_list_base_ptrs;
    pSystemConfigStruct->pBufferDesc->pGlobalParam = &k_kamui_global_param.control;
    pSystemConfigStruct->pBufferDesc->pCurrentListState = &g_kamui_current_list_state;
    pSystemConfigStruct->pBufferDesc->ppBuffer = g_kamui_vertex_buffer_ptrs;
    g_kamui_config.strip_buffer = strip_buffer;
    g_kamui_device.strip_buffer = strip_buffer;
    g_kamui_config.request[0].surface =
        pSystemConfigStruct->ppSurfaceDescArray[0];
    g_kamui_config.request[0].width = pSystemConfigStruct->nWidth;
    g_kamui_config.request[0].height = pSystemConfigStruct->nHeight;
    g_kamui_config.request[0].clear = clear;
    g_kamui_config.request[1].surface =
        pSystemConfigStruct->ppSurfaceDescArray[1];
    g_kamui_config.request[1].width = pSystemConfigStruct->nWidth;
    g_kamui_config.request[1].height = pSystemConfigStruct->nHeight;
    g_kamui_config.request[1].clear = clear;
    g_kamui_config.front = pSystemConfigStruct->ppSurfaceDescArray[0];
    g_kamui_config.back = pSystemConfigStruct->ppSurfaceDescArray[1];
    g_kamui_config.wait_vsync = wait_vsync;

    if (0) {
        if (clear) {
        }
    }
    kmiSetSysConfigFlag(KMI_CONFIGURED);
    status = kmiAllocSysConfig(g_kamui_config.buffer_mode);
    return status;
}

KMDWORD kmiChkActiveListType(KMDWORD opaque, KMDWORD opaque_modifier,
                             KMDWORD translucent, KMDWORD translucent_modifier,
                             KMDWORD punchthrough)
{
    KMDWORD unbuffered[5];
    KMDWORD i;
    KMDWORD count = 0;

    for (i = 0; i < 5; i++) {
        unbuffered[i] = 0;
    }
    if (g_kamui_device.latency_model == KM_LATENCYMODEL_2V) {
        if (g_kamui_device.vertex_buffer_model ==
            KM_VERTEXBUFMODEL_NOBUF_OPAQUE) {
            unbuffered[KM_OPAQUE_POLYGON] = 1;
        }
        if (g_kamui_device.vertex_buffer_model ==
            KM_VERTEXBUFMODEL_NOBUF_OPAQUE_MODIFIER) {
            unbuffered[KM_OPAQUE_MODIFIER] = 1;
        }
        if (g_kamui_device.vertex_buffer_model ==
            KM_VERTEXBUFMODEL_NOBUF_TRANS) {
            unbuffered[KM_TRANS_POLYGON] = 1;
        }
        if (g_kamui_device.vertex_buffer_model ==
            KM_VERTEXBUFMODEL_NOBUF_TRANS_MODIFIER) {
            unbuffered[KM_TRANS_MODIFIER] = 1;
        }
        if (g_kamui_device.vertex_buffer_model ==
            KM_VERTEXBUFMODEL_NOBUF_PUNCH_THROUGH) {
            unbuffered[KM_PUNCHTHROUGH_POLYGON] = 1;
        }
    }
    opaque += unbuffered[KM_OPAQUE_POLYGON];
    opaque_modifier += unbuffered[KM_OPAQUE_MODIFIER];
    translucent += unbuffered[KM_TRANS_POLYGON];
    translucent_modifier += unbuffered[KM_TRANS_MODIFIER];
    punchthrough += unbuffered[KM_PUNCHTHROUGH_POLYGON];
    g_kamui_device.lists_used = 0;
    if (opaque) {
        g_kamui_device.lists_used |= LIST_BIT(KM_OPAQUE_POLYGON);
        count++;
    }
    if (opaque_modifier) {
        g_kamui_device.lists_used |= LIST_BIT(KM_OPAQUE_MODIFIER);
        count++;
    }
    if (translucent) {
        g_kamui_device.lists_used |= LIST_BIT(KM_TRANS_POLYGON);
        count++;
    }
    if (translucent_modifier) {
        g_kamui_device.lists_used |= LIST_BIT(KM_TRANS_MODIFIER);
        count++;
    }
    if (punchthrough) {
        g_kamui_device.lists_used |= LIST_BIT(KM_PUNCHTHROUGH_POLYGON);
        count++;
    }
    return count;
}

KMDWORD kmiGetPackOBPParam(KMDWORD opaque, KMDWORD opaque_modifier,
                           KMDWORD translucent, KMDWORD translucent_modifier,
                           KMDWORD punchthrough, KMDWORD direct)
{

    KMDWORD opb_words[4] = {0, 8, 16, 32};
    KMDWORD options = g_kamui_device.ta_options & 0xff;
    KMDWORD opaque_opb;
    KMDWORD opaque_modifier_opb;
    KMDWORD translucent_opb;
    KMDWORD translucent_modifier_opb;
    KMDWORD punchthrough_opb;

    opaque_opb = opaque_modifier_opb = translucent_opb =
        translucent_modifier_opb = punchthrough_opb = OPB_NONE;
    if (opaque_modifier) {
        opaque_modifier_opb = OPB_8;
    }
    if (translucent_modifier) {
        translucent_modifier_opb = OPB_8;
    }
    if (punchthrough) {
        punchthrough_opb = OPB_16;
    }
    if (direct == 1) {
        if (opaque) {
            opaque_opb = OPB_16;
        }
        if (translucent) {
            translucent_opb = OPB_16;
        }
    } else {
        if (opaque) {
            opaque_opb = OPB_32;
        }
        if (translucent) {
            translucent_opb = OPB_32;
        }
        if (opaque && translucent) {
            if (opaque < translucent) {
                opaque_opb = OPB_16;
            } else {
                translucent_opb = OPB_16;
            }
        }
    }
    if (g_kamui_device.latency_model == KM_LATENCYMODEL_2V) {
        if (g_kamui_device.vertex_buffer_model ==
            KM_VERTEXBUFMODEL_NOBUF_OPAQUE) {
            opaque_opb = OPB_32;
        }
        if (g_kamui_device.vertex_buffer_model ==
            KM_VERTEXBUFMODEL_NOBUF_OPAQUE_MODIFIER) {
            opaque_modifier_opb = OPB_16;
        }
        if (g_kamui_device.vertex_buffer_model ==
            KM_VERTEXBUFMODEL_NOBUF_TRANS) {
            translucent_opb = OPB_32;
        }
        if (g_kamui_device.vertex_buffer_model ==
            KM_VERTEXBUFMODEL_NOBUF_TRANS_MODIFIER) {
            translucent_modifier_opb = OPB_16;
        }
        if (g_kamui_device.vertex_buffer_model ==
            KM_VERTEXBUFMODEL_NOBUF_PUNCH_THROUGH) {
            punchthrough_opb = OPB_32;
        }
    }
    options |= OPB_FIELD(opaque_opb, KM_OPAQUE_POLYGON) |
               OPB_FIELD(opaque_modifier_opb, KM_OPAQUE_MODIFIER) |
               OPB_FIELD(translucent_opb, KM_TRANS_POLYGON) |
               OPB_FIELD(translucent_modifier_opb, KM_TRANS_MODIFIER) |
               OPB_FIELD(punchthrough_opb, KM_PUNCHTHROUGH_POLYGON) |
               OPB_DOWNWARD;
    if (g_kamui_device.capabilities & KMI_CAP_TWO_ENTRIES) {
        g_kamui_device.dummy_translucent =
            opaque_modifier_opb && translucent_opb && punchthrough_opb;
    }
    return options;
}

void kmiCopyDummyGlobalData(KMDWORD bank_count)
{
    static const struct list_header initial = {
        PCW_POLYGON | (KM_OPAQUE_POLYGON << PCW_LIST_SHIFT),
        0,
        HEADER_TSP,
        0,
        {0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff}};
    struct list_header empty;

    struct list_header *header;
    struct list_header *destination = &empty;
    KMDWORD i;

    header = destination;
    empty = initial;
    if (g_kamui_device.lists_used & LIST_BIT(KM_OPAQUE_POLYGON)) {
        if (g_kamui_device.latency_model == KM_LATENCYMODEL_3V ||
            g_kamui_device.vertex_buffer_model !=
                KM_VERTEXBUFMODEL_NOBUF_OPAQUE) {
            for (i = 0; i < bank_count; i++) {
                kmiMemCopy4(g_kamui_vertex_list_ptrs[i][KM_OPAQUE_POLYGON], header,
                            sizeof(struct list_header));
            }
            g_kamui_list_offsets[KM_OPAQUE_POLYGON] = LIST_HEADER_WORDS;
        }
    }
    if (g_kamui_device.lists_used & LIST_BIT(KM_OPAQUE_MODIFIER)) {
        header->control = PCW_POLYGON | (KM_OPAQUE_MODIFIER << PCW_LIST_SHIFT);
        if (g_kamui_device.latency_model == KM_LATENCYMODEL_3V ||
            g_kamui_device.vertex_buffer_model !=
                KM_VERTEXBUFMODEL_NOBUF_OPAQUE_MODIFIER) {
            for (i = 0; i < bank_count; i++) {
                kmiMemCopy4(g_kamui_vertex_list_ptrs[i][KM_OPAQUE_MODIFIER], header,
                            sizeof(struct list_header));
            }
            g_kamui_list_offsets[KM_OPAQUE_MODIFIER] = LIST_HEADER_WORDS;
        }
    }
    if (g_kamui_device.lists_used & LIST_BIT(KM_TRANS_POLYGON)) {
        header->control = PCW_POLYGON | (KM_TRANS_POLYGON << PCW_LIST_SHIFT);
        if (g_kamui_device.latency_model == KM_LATENCYMODEL_3V ||
            g_kamui_device.vertex_buffer_model !=
                KM_VERTEXBUFMODEL_NOBUF_TRANS) {
            for (i = 0; i < bank_count; i++) {
                kmiMemCopy4(g_kamui_vertex_list_ptrs[i][KM_TRANS_POLYGON], header,
                            sizeof(struct list_header));
            }
            g_kamui_list_offsets[KM_TRANS_POLYGON] = LIST_HEADER_WORDS;
        }
    }
    if (g_kamui_device.lists_used & LIST_BIT(KM_TRANS_MODIFIER)) {
        header->control = PCW_POLYGON | (KM_TRANS_MODIFIER << PCW_LIST_SHIFT);
        if (g_kamui_device.latency_model == KM_LATENCYMODEL_3V ||
            g_kamui_device.vertex_buffer_model !=
                KM_VERTEXBUFMODEL_NOBUF_TRANS_MODIFIER) {
            for (i = 0; i < bank_count; i++) {
                kmiMemCopy4(g_kamui_vertex_list_ptrs[i][KM_TRANS_MODIFIER], header,
                            sizeof(struct list_header));
            }
            g_kamui_list_offsets[KM_TRANS_MODIFIER] = LIST_HEADER_WORDS;
        }
    }
    if (g_kamui_device.lists_used & LIST_BIT(KM_PUNCHTHROUGH_POLYGON)) {
        header->control =
            PCW_POLYGON | (KM_PUNCHTHROUGH_POLYGON << PCW_LIST_SHIFT);
        if (g_kamui_device.latency_model == KM_LATENCYMODEL_3V ||
            g_kamui_device.vertex_buffer_model !=
                KM_VERTEXBUFMODEL_NOBUF_PUNCH_THROUGH) {
            for (i = 0; i < bank_count; i++) {
                kmiMemCopy4(g_kamui_vertex_list_ptrs[i][KM_PUNCHTHROUGH_POLYGON], header,
                            sizeof(struct list_header));
            }
            g_kamui_list_offsets[KM_PUNCHTHROUGH_POLYGON] = LIST_HEADER_WORDS;
        }
    }
}

void kmiGetNativeRegOBPSize(KMDWORD options)
{
    KMDWORD opaque_opb;
    KMDWORD opaque_modifier_opb;
    KMDWORD translucent_opb;
    KMDWORD translucent_modifier_opb;
    KMDWORD punchthrough_opb;
    KMDWORD tiles;
    KMDWORD opb_words[4] = {0, 8, 16, 32};

    opaque_opb = OPB_CODE(options, KM_OPAQUE_POLYGON);
    opaque_modifier_opb = OPB_CODE(options, KM_OPAQUE_MODIFIER);
    translucent_opb = OPB_CODE(options, KM_TRANS_POLYGON);
    translucent_modifier_opb = OPB_CODE(options, KM_TRANS_MODIFIER);
    punchthrough_opb = OPB_CODE(options, KM_PUNCHTHROUGH_POLYGON);
    tiles = g_kamui_device.tiles_x * g_kamui_device.tiles_y;
    if (g_kamui_device.capabilities & KMI_CAP_TWO_ENTRIES) {
        if (g_kamui_device.dummy_translucent) {
            tiles *= 4;
        } else {
            tiles *= 2;
        }
    }
    g_kamui_config.region_opb_size =
        (((opb_words[opaque_opb] + opb_words[opaque_modifier_opb] +
           opb_words[translucent_opb] + opb_words[translucent_modifier_opb] +
           opb_words[punchthrough_opb]) *
          4) +
         24) *
        tiles;
}

KMSTATUS kmiGetVertexBasePointer(KMDWORD opaque, KMDWORD opaque_modifier,
                                 KMDWORD translucent,
                                 KMDWORD translucent_modifier,
                                 KMDWORD punchthrough, KMDWORD words,
                                 KMDWORD bank_count)
{
    long base[2];
    long used = 0;
    KMDWORD bank;

    g_kamui_device.list_limit[KM_OPAQUE_POLYGON] = opaque * 4;
    g_kamui_device.list_limit[KM_OPAQUE_MODIFIER] = opaque_modifier * 4;
    g_kamui_device.list_limit[KM_TRANS_POLYGON] = translucent * 4;
    g_kamui_device.list_limit[KM_TRANS_MODIFIER] = translucent_modifier * 4;
    g_kamui_device.list_limit[KM_PUNCHTHROUGH_POLYGON] = punchthrough * 4;
    base[0] = g_kamui_device.vertex_base;
    for (bank = 0; bank < bank_count; bank++) {

        do {
            if (base[bank] & 31) {
                base[bank] = (base[bank] + 31) & ~31UL;
            }

            if (g_kamui_device.latency_model == KM_LATENCYMODEL_2V &&
                g_kamui_device.vertex_buffer_model ==
                    KM_VERTEXBUFMODEL_NOBUF_OPAQUE) {
                *g_kamui_vertex_list_ptrs[bank] = (PKMDWORD)TA_INPUT;
            } else if (opaque > 0) {
                *g_kamui_vertex_list_ptrs[bank] = (PKMDWORD)base[bank] + used;
                used += opaque;
                used += LIST_SPARE_WORDS + 7;
                used &= ~7UL;
            } else {
                *g_kamui_vertex_list_ptrs[bank] = 0;
            }
            if (g_kamui_device.latency_model == KM_LATENCYMODEL_2V &&
                g_kamui_device.vertex_buffer_model ==
                    KM_VERTEXBUFMODEL_NOBUF_OPAQUE_MODIFIER) {
                g_kamui_vertex_list_ptrs[bank][KM_OPAQUE_MODIFIER] = (PKMDWORD)TA_INPUT;
            } else if (opaque_modifier > 0) {
                g_kamui_vertex_list_ptrs[bank][KM_OPAQUE_MODIFIER] =
                    (PKMDWORD)base[bank] + used;
                used += opaque_modifier;
                used += LIST_SPARE_WORDS + 7;
                used &= ~7UL;
            } else {
                g_kamui_vertex_list_ptrs[bank][KM_OPAQUE_MODIFIER] = 0;
            }
            if (g_kamui_device.latency_model == KM_LATENCYMODEL_2V &&
                g_kamui_device.vertex_buffer_model ==
                    KM_VERTEXBUFMODEL_NOBUF_TRANS) {
                g_kamui_vertex_list_ptrs[bank][KM_TRANS_POLYGON] = (PKMDWORD)TA_INPUT;
            } else if (translucent > 0) {
                g_kamui_vertex_list_ptrs[bank][KM_TRANS_POLYGON] =
                    (PKMDWORD)base[bank] + used;
                used += translucent;
                used += LIST_SPARE_WORDS + 7;
                used &= ~7UL;
            } else {
                g_kamui_vertex_list_ptrs[bank][KM_TRANS_POLYGON] = 0;
            }
            if (g_kamui_device.latency_model == KM_LATENCYMODEL_2V &&
                g_kamui_device.vertex_buffer_model ==
                    KM_VERTEXBUFMODEL_NOBUF_TRANS_MODIFIER) {
                g_kamui_vertex_list_ptrs[bank][KM_TRANS_MODIFIER] = (PKMDWORD)TA_INPUT;
            } else if (translucent_modifier > 0) {
                g_kamui_vertex_list_ptrs[bank][KM_TRANS_MODIFIER] =
                    (PKMDWORD)base[bank] + used;
                used += translucent_modifier;
                used += LIST_SPARE_WORDS + 7;
                used &= ~7UL;
            } else {
                g_kamui_vertex_list_ptrs[bank][KM_TRANS_MODIFIER] = 0;
            }
            if (g_kamui_device.latency_model == KM_LATENCYMODEL_2V &&
                g_kamui_device.vertex_buffer_model ==
                    KM_VERTEXBUFMODEL_NOBUF_PUNCH_THROUGH) {
                g_kamui_vertex_list_ptrs[bank][KM_PUNCHTHROUGH_POLYGON] =
                    (PKMDWORD)TA_INPUT;
            } else if (punchthrough > 0) {
                g_kamui_vertex_list_ptrs[bank][KM_PUNCHTHROUGH_POLYGON] =
                    (PKMDWORD)base[bank] + used;
                used += punchthrough;
                used += LIST_SPARE_WORDS + 7;
                used &= ~7UL;
            } else {
                g_kamui_vertex_list_ptrs[bank][KM_PUNCHTHROUGH_POLYGON] = 0;
            }

            base[1] = base[0] + (used * 4);
            used = 0;
        } while (0);
    }
    return KMSTATUS_SUCCESS;
}

KMSTATUS kmiAllocSysConfig(KMDWORD buffer_mode)
{
    KMSTATUS status;
    KMDWORD i;
    KMDWORD count = 2;
    KMDWORD bank;

    if (buffer_mode == KMI_BUFFERS_VERTEX) {
        status = kmCreateVertexBuffer(
            g_kamui_config.buffer, g_kamui_config.opaque,
            g_kamui_config.opaque_modifier, g_kamui_config.translucent,
            g_kamui_config.translucent_modifier);
        if (status) {
            return status;
        }
    }
    if (buffer_mode == KMI_BUFFERS_TA) {
        status = kmCreateTABuffer(g_kamui_config.buffer,
                                  g_kamui_config.ta_buffer_size);
        if (status) {
            return status;
        }
    }
    if (g_kamui_config.request[0].surface ==
        g_kamui_config.request[1].surface) {
        count = 1;
    }
    for (i = 0; i < count; i++) {

        do {
            status = kmCreateFrameBufferSurface(
                g_kamui_config.request[i].surface,
                g_kamui_config.request[i].width,
                g_kamui_config.request[i].height, g_kamui_config.strip_buffer,
                g_kamui_config.request[i].clear);
            if (status) {
                return status;
            }
        } while (0);
    }
    status = kmActivateFrameBuffer(g_kamui_config.front, g_kamui_config.back,
                                   g_kamui_config.strip_buffer,
                                   g_kamui_config.wait_vsync);
    if (status) {
        return status;
    }
    if (g_kamui_device.latency_model == KM_LATENCYMODEL_2V ||
        g_kamui_ta_direct_mode == 1) {
        g_kamui_device.ta_slot = g_kamui_device.write_slot;
        g_kamui_device.slot_state[g_kamui_device.write_slot] =
            SLOT_FILLING;
        g_kamui_device.flip_pending = 1;
        bank = g_kamui_device.write_slot & 1;
        kmiWriteRegister(SOFT_RESET, 1);
        kmiWriteRegister(SOFT_RESET, 0);
        kmiWriteRegister(TA_OL_BASE, g_kamui_device.ta_bank[bank].ol_base);
        kmiWriteRegister(TA_OL_LIMIT,
                         g_kamui_device.ta_bank[bank].ol_limit);
        kmiWriteRegister(TA_ISP_BASE,
                         g_kamui_device.ta_bank[bank].isp_base);
        kmiWriteRegister(TA_ISP_LIMIT,
                         g_kamui_device.ta_bank[bank].isp_limit);
        kmiWriteRegister(TA_NEXT_OPB_INIT,
                         g_kamui_device.ta_bank[bank].next_opb_init);
        kmiWriteRegister(TA_LIST_INIT, 0x80000000);
        kmiReadRegister(TA_LIST_INIT);
        g_kamui_device.lists_done = 0;
        g_kamui_device.lists_sent = g_kamui_device.lists_used;
    }
    return status;
}

KMDWORD kmiAddSysConfigFlag(KMDWORD flag)
{
    g_kamui_sysconfig_flags |= flag;
    return g_kamui_sysconfig_flags;
}

KMDWORD kmiSetSysConfigFlag(KMDWORD flag)
{
    g_kamui_sysconfig_flags = flag;
    return g_kamui_sysconfig_flags;
}

KMDWORD kmiGetSysConfigFlag(void)
{
    return g_kamui_sysconfig_flags;
}

void kmiDiscardRenderPipeline(void)
{
    g_kamui_device.slot_state[0] = SLOT_FILLING;
    g_kamui_device.slot_state[1] = SLOT_FREE;
    g_kamui_device.slot_state[2] = SLOT_FREE;
    g_kamui_device.slot_state[3] = SLOT_FREE;
    g_kamui_device.write_slot = 0;
    g_kamui_device.render_slot = 0;
    g_kamui_device.ta_slot = 0;
    g_kamui_device.vsync_count = 0;
    while (g_kamui_device.render_busy) {
        RUN_WAIT_VSYNC();
        if (g_kamui_device.vsync_count > 10) {
            break;
        }
    }
    if (g_kamui_device.latency_model == KM_LATENCYMODEL_3V) {
        g_kamui_device.vsync_count = 0;
        while (g_kamui_device.ta_busy) {
            RUN_WAIT_VSYNC();
            if (g_kamui_device.vsync_count > 10) {
                break;
            }
        }
    }
    g_kamui_device.ta_busy = 0;
    g_kamui_device.render_busy = 0;
}
