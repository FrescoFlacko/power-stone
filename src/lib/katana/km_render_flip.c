/* @unit 0c0f5960-0c0f7a60 @fill 00:0900:0900 @poolalign 32 -extra=a=800 -speed */
/* Kamui frame buffer activation and flips, and a frame's lists rendered to the
   screen or into a texture. The structure follows the Sonic Adventure
   decompilation's kmsurfac_kamui_lib.c, checked against this ROM. */
typedef unsigned long U32;
typedef unsigned short U16;

/* store queue address control, and timer 0's count */
#define QACR0 (*(volatile U32 *)0xff000038)
#define QACR1 (*(volatile U32 *)0xff00003c)
#define QACR_AREA(address) ((address) >> 24)
#define SQ_ADDRESS 0x03ffffffUL
#define SQ_BASE 0xe0000000UL
#define SQ_BYTES 32
#define TCNT0 (*(volatile unsigned int *)0xffd8000c)
#define prefetch(address) _builtin_prefetch(address)

/* video chip registers */
#define SOFT_RESET 0x008
#define START_RENDER 0x014
#define PARAM_BASE 0x020
#define REGION_BASE 0x02c
#define FB_WRITE_CONTROL 0x048
#define FB_WRITE_STRIDE 0x04c
#define FB_READ_START1 0x050
#define FB_READ_START2 0x054
#define FB_WRITE_START1 0x060
#define FB_WRITE_START2 0x064
#define FB_CLIP_X 0x068
#define FB_CLIP_Y 0x06c
#define BACKGROUND_DEPTH 0x088
#define BACKGROUND_TAG 0x08c
#define TA_OL_BASE 0x124
#define TA_ISP_BASE 0x128
#define TA_OL_LIMIT 0x12c
#define TA_ISP_LIMIT 0x130
#define TA_LIST_INIT 0x144
#define TA_NEXT_OPB_INIT 0x164
#define RESET_TA 1
#define RESET_RENDERER 2
#define FB_PACK 7
#define FB_PACK_RGB565 1
#define FB_PACK_ARGB4444 2
#define FB_PACK_ARGB1555 3
#define FB_WRITE_TEXTURE 0x01000000
#define NOBUF 0x20
#define TA_INPUT 0x10000000UL
#define END_OF_LIST 32
#define LISTS 5
#define SLOTS 4
#define FLIP_RETRY_TIMEOUT 20
#define NO_LIST 0xff
#define LIST_TYPE(type) ((type) << 24)
#define LIST_TYPE_MASK 0x0f000000UL
#define LIST_TYPE_BITS 7
#define LIST_BIT(type) (1 << (type))

#define KM_SUCCESS 0
#define KM_INVALID_TEXTURE_TYPE 4
#define KM_INVALID_SURFACE 14
#define KM_INVALID_SURFACE_TYPE 15
#define KM_INVALID_SURFACE_SIZE 16
#define KM_VGA 1
#define KM_DSPMODE_WIDTH_640 0x10
#define KM_DSPMODE_HEIGHT_480 0x20
#define KM_SURFACE_TWIDDLED 4
#define KM_SURFACE_STRIDE 0x10
#define KMI_BITDEPTH_16 1
#define KM_SURFACETYPE_TEXTURE 2
#define TEX_FORMAT 0x38000000
#define KM_ARGB1555 0x00000000
#define KM_RGB565 0x08000000
#define KM_ARGB4444 0x10000000
#define KMI_CAP_RESET_BEFORE_RENDER 0x10
#define KMI_CAP_DUMMY_OPAQUE 0x40
#define KMI_CONFIG_ACTIVATE 0x800
#define KMI_CONFIG_ALL 0xb00
#define KMI_CONFIGURED 0x80000000
#define KMI_FATAL_LIST_LIMIT 2
#define KMI_FATAL_FLIP_TIMEOUT 4
#define DMA_QUEUE_FULL 0x100
#define DMA_SOURCE_UP 0x10

enum {
    OPAQUE,
    OPAQUE_MODIFIER,
    TRANS,
    TRANS_MODIFIER,
    PUNCHTHROUGH
};
enum {
    MODEL_3V,
    MODEL_2V
};
enum {
    SLOT_FILLING,
    SLOT_READY,
    SLOT_IN_TA
};
enum {
    DSP_RGB565 = 0,
    DSP_RGB555 = 1,
    DSP_ARGB1555 = 3,
    DSP_RGB888 = 4,
    DSP_ARGB8888 = 5
};

typedef struct {
    U32 type;
    U32 bit_depth;
    U32 pixel_format;
    U32 width;
    U32 height;
    U32 size;
    U32 flags;
    U32 *pixels;
} KmSurface;

typedef struct {
    void (*function)(void *argument);
    void *argument;
} KmCallback;

/* the register values of one of the tile accelerator's two banks */
typedef struct {
    U32 start;
    U32 region_base;
    U32 pad_08;
    U32 ol_base;
    U32 ol_limit;
    U32 next_opb_init;
    U32 isp_base;
    U32 isp_limit;
} KmBank;

/* the part of Kamui's device record this file uses */
typedef struct {
    U32 pad_000[2];
    U32 capabilities;
    U32 pad_00c[5];
    int video_mode;
    int display_mode;
    int bpp;
    U32 pad_02c[2];
    int strip_buffer;
    U32 pad_038[4];
    U32 display_width;
    U32 display_height;
    U32 pad_050[88];
    U32 background_depth;
    U32 background_tag;
    U32 pad_1b8[3];
    int presort;
    U32 pad_1c8[8];
    int wait_vsync;
    U32 reserved_1ec[7];
    U32 render_busy;
    U32 ta_busy;
    U32 pad_210[2];
    int field_offset[2];
    U32 pad_220;
    U32 render_timeout;
    U32 vertex_timeout;
    U32 pad_22c;
    KmCallback callback[9];
    U32 pad_278;
    U32 stack_pointer;
    U32 pad_280[8];
    int display_changed;
    U32 reserved_2a4[2];
    U32 fb_clip_x;
    U32 fb_clip_y;
    U32 pad_2b4[2];
    U32 fb_write_stride;
    U32 pad_2c0;
    U32 fb_write_control;
    U32 fb_read_start1;
    U32 fb_read_start2;
    U32 pad_2d0[23];
    U32 fb_start[2];
    U32 fb_start_offset[2];
    U32 latency_model;
    U32 pad_340;
    int slot_state[4];
    int write_slot;
    U32 pad_358;
    int ta_slot;
    U32 lists_sent;
    U32 lists_done;
    U32 vsync_count;
    int flip_pending;
    U32 texture_render;
    U32 slots_held;
    U32 *list_start[5][4];
    U32 list_size[5][4];
    U32 vertex_buffer_model;
    U32 vertex_buffer_list;
    U32 pad_420[3];
    int common_modifier;
    U32 *common_modifier_data;
    U32 common_modifier_size;
    U32 pad_438[10];
    U32 lists_used;
    KmBank ta_bank[2];
    U32 pad_4a4;
    U32 opaque_opb;
    U32 pad_4ac;
    U32 translucent_opb;
    U32 pad_4b4[2];
    U32 list_limit[5];
} KmDevice;

typedef struct {
    U32 pad_00[6];
    int strip_buffer;
    U32 pad_1c[8];
    KmSurface *front;
    KmSurface *back;
    int wait_vsync;
    U32 pad_48[3];
    int buffer_mode;
} KmConfig;

typedef struct {
    U32 pad_00;
    U32 ta_wait;
    U32 pad_08[9];
    U32 list_max[5];
    U32 pad_40[2];
    U32 ta_start;
} KmStatistics;

/* frame buffer write registers for a render into a texture */
typedef struct {
    U32 control;
    U32 stride;
    U32 address;
    U32 clip_x;
    U32 clip_y;
} RenderTarget;

/* a polygon header, as a list's first parameter */
typedef struct {
    U32 control;
    U32 isp;
    U32 tsp;
    U32 texture;
    U32 data[4];
} ListHeader;

/* the device record's lists by slot, and a bank's list bases */
typedef struct {
    U32 *opaque[SLOTS];
    U32 *opaque_modifier[SLOTS];
    U32 *translucent[SLOTS];
    U32 *translucent_modifier[SLOTS];
    U32 *punchthrough[SLOTS];
} StartRows;

typedef struct {
    U32 opaque[SLOTS];
    U32 opaque_modifier[SLOTS];
    U32 translucent[SLOTS];
    U32 translucent_modifier[SLOTS];
    U32 punchthrough[SLOTS];
} SizeRows;

typedef struct {
    U32 *opaque;
    U32 *opaque_modifier;
    U32 *translucent;
    U32 *translucent_modifier;
    U32 *punchthrough;
} ListBases;

extern const U32 k_kamui_ta_end_of_list; /* end-of-list word */
extern const ListHeader k_kamui_dummy_list_header; /* empty polygon header */
extern const U32 k_kamui_ta_end_of_list_tex; /* end-of-list word for texture renders */
extern U32 g_kamui_vertex_buffer_index; /* vertex buffer bank */
extern int g_kamui_first_flip_state; /* direct rendering */
extern U32 k_kamui_opaque_dummy[32]; /* dummy opaque triangle */
extern RenderTarget g_kamui_render_target;
extern KmConfig g_kamui_config;
extern U32 **g_kamui_list_base_ptr; /* the current bank's list bases */
extern U32 **g_kamui_list_write_ptrs; /* list write pointers */
extern volatile KmDevice g_kamui_device;
extern KmStatistics g_kamui_statistics;

#define DEVICE g_kamui_device
#define DEVICE_BYTES ((volatile unsigned char *)&DEVICE)
#define START_CURSOR(slot)                                                         \
    (DEVICE_BYTES + ((volatile unsigned char *)DEVICE.list_start - DEVICE_BYTES) + \
     ((slot) * sizeof(U32 *)))
#define SIZE_CURSOR(slot)                                                         \
    (DEVICE_BYTES + ((volatile unsigned char *)DEVICE.list_size - DEVICE_BYTES) + \
     ((slot) * sizeof(U32)))
#define START_AT(cursor) (*(U32 **)(cursor))
#define SIZE_AT(cursor) (*(U32 *)(cursor))
#define STARTS (*(volatile StartRows *)&DEVICE.list_start)
#define SIZES (*(volatile SizeRows *)&DEVICE.list_size)
#define LIST_BASES ((ListBases *)g_kamui_list_base_ptr)
#define WAIT_VSYNC 7
#define RUN_WAIT_VSYNC() DEVICE.callback[WAIT_VSYNC].function(DEVICE.callback[WAIT_VSYNC].argument)

extern int kmiWriteRegister(U32 reg, U32 value);
extern U32 kmiReadRegister(U32 reg);
extern void kmiFlipVertexBuffer(U32 bank);
extern int kmQueryFinishFlushVertexBuffer(void);
extern int kmiAllocSysConfig(int request);
extern U32 kmiAddSysConfigFlag(U32 flag);
extern U32 kmiSetSysConfigFlag(U32 flag);
extern U32 kmiGetSysConfigFlag(void);
extern int kmSetPixelClipping(int x_min, int y_min, int x_max, int y_max);
extern U32 *kmiMemCopy8(U32 *dst, U32 *src, U32 size);
extern void kmiMemCopy4(void *dst, void *src, U32 size);
extern void kmiFatalErrorEntry(U32 code);
extern int kmiDMAtoTARequest(U32 target, const U32 *source, U32 size, U32 flags, U32 **handle);

/* write the dummy opaque triangle through the store queues */
void kmiSetOpaqueDummy(void)
{
    U32 address = (U32)g_kamui_list_write_ptrs[OPAQUE];
    unsigned char *block = (unsigned char *)&k_kamui_opaque_dummy;
    U32 queue;
    int n;

    QACR0 = QACR_AREA(address);
    QACR1 = QACR_AREA(address);
    queue = (address & SQ_ADDRESS) | SQ_BASE;
    for (n = 0; n < (int)(sizeof(k_kamui_opaque_dummy) / SQ_BYTES); n++) {
        kmiMemCopy8((U32 *)queue, (U32 *)block, SQ_BYTES);
        prefetch((void *)queue);
        queue += SQ_BYTES;
        block += SQ_BYTES;
    }
    g_kamui_list_write_ptrs[OPAQUE] += sizeof(k_kamui_opaque_dummy) / 4;
}

/* show primary and draw into the back buffer */
int kmActivateFrameBuffer(KmSurface *primary, KmSurface *back_buffer, int strip_buffer,
                          int wait_vsync)
{
    KmSurface *front;
    KmSurface *back;
    int strip;
    U32 zero;
    int status;

    back = back_buffer;
    strip = strip_buffer;
    front = primary;
    status = zero = 0;

    /* never runs; settles which register holds front */
    if (0) {
        front = primary;
    }
    if (front == 0 || back == 0) {
        return KM_INVALID_SURFACE;
    }
    g_kamui_config.front = front;
    g_kamui_config.back = back;
    g_kamui_config.wait_vsync = wait_vsync;
    g_kamui_config.strip_buffer = strip;
    DEVICE.strip_buffer = strip;
    if (kmiGetSysConfigFlag() == KMI_CONFIGURED) {
        if (front->flags != back->flags) {
            return KM_INVALID_SURFACE_TYPE;
        }
        if (front->size != back->size) {
            return KM_INVALID_SURFACE_SIZE;
        }
        DEVICE.fb_start[0] = (U32)front->pixels;
        DEVICE.fb_start_offset[0] = 0;
        DEVICE.fb_start[1] = (U32)back->pixels;
        DEVICE.fb_start_offset[1] = 0;
        kmiWriteRegister(FB_READ_START1, DEVICE.fb_read_start1);
        kmiWriteRegister(FB_READ_START2, DEVICE.fb_read_start1);
        kmiWriteRegister(FB_WRITE_START1, DEVICE.fb_start[0]);
        kmiWriteRegister(FB_WRITE_START2, DEVICE.fb_start[1]);
        DEVICE.fb_read_start1 = DEVICE.fb_start[0];
        DEVICE.fb_read_start2 = DEVICE.fb_start[1];
        if (strip == 1) {
            *(volatile U32 *)&DEVICE.field_offset[0] = zero;
            *(volatile U32 *)&DEVICE.field_offset[1] = zero;
            kmiWriteRegister(FB_READ_START1, DEVICE.fb_read_start1);
            kmiWriteRegister(FB_READ_START2, DEVICE.fb_read_start2);
        } else {
            kmiWriteRegister(FB_READ_START1, DEVICE.fb_read_start1);
            kmiWriteRegister(FB_READ_START2, DEVICE.fb_read_start1);
        }
        DEVICE.display_changed = 1;
        DEVICE.wait_vsync = wait_vsync;
    } else if (kmiAddSysConfigFlag(KMI_CONFIG_ACTIVATE) == KMI_CONFIG_ALL) {
        kmiSetSysConfigFlag(KMI_CONFIGURED);
        status = kmiAllocSysConfig(g_kamui_config.buffer_mode);
    }
    return status;
}

/* send the write slot's lists to the tile accelerator, except list skip */
void kmiReqRestOfDMA(U32 skip)
{
    U32 *handle;
    U32 slot = DEVICE.write_slot;
    volatile unsigned char *start;
    volatile unsigned char *size;
    U32 list;

    start = START_CURSOR(slot);
    size = SIZE_CURSOR(slot);
    for (list = 0; list < LISTS; list++) {
        if (SIZE_AT(size) != 0 && skip != list) {
            if (DEVICE.common_modifier == 1 &&
                (list == OPAQUE_MODIFIER || list == TRANS_MODIFIER)) {
                *DEVICE.common_modifier_data =
                    (*DEVICE.common_modifier_data & ~LIST_TYPE_MASK) | LIST_TYPE(list);
                while (kmiDMAtoTARequest(TA_INPUT, DEVICE.common_modifier_data,
                                         DEVICE.common_modifier_size, DMA_SOURCE_UP,
                                         &handle) == DMA_QUEUE_FULL) {
                }
            }
            while (kmiDMAtoTARequest(TA_INPUT, START_AT(start), SIZE_AT(size) + END_OF_LIST,
                                     DMA_SOURCE_UP, &handle) == DMA_QUEUE_FULL) {
            }
        }
        size += sizeof DEVICE.list_size[0];
        start += sizeof DEVICE.list_start[0];
    }
}

/* hand the write slot's lists on, wait for the flip and take the next slot */
int kmFlipFrameBuffer(void)
{
    U32 *handle;
    volatile unsigned char *start;
    volatile unsigned char *size;
    U32 slot;
    int timeout;
    U32 bank;

    if (g_kamui_first_flip_state == 0) {
        if (DEVICE.latency_model == MODEL_3V) {
            DEVICE.slot_state[DEVICE.write_slot] = SLOT_READY;
            DEVICE.flip_pending = 1;
        } else {
            g_kamui_statistics.ta_start = TCNT0;
            slot = DEVICE.write_slot;
            DEVICE.ta_slot = slot;
            DEVICE.ta_busy = 1;
            DEVICE.lists_done = 0;
            DEVICE.lists_sent = DEVICE.lists_used;
            DEVICE.flip_pending = 1;
            g_kamui_statistics.ta_wait = 0;
            DEVICE.slot_state[slot] = SLOT_IN_TA;
            if (DEVICE.vertex_buffer_model & NOBUF) {
                QACR0 = QACR_AREA(TA_INPUT);
                QACR1 = QACR_AREA(TA_INPUT);
                kmiMemCopy4((void *)SQ_BASE, (void *)&k_kamui_ta_end_of_list, 4);
                prefetch((void *)SQ_BASE);
                kmiReqRestOfDMA(DEVICE.vertex_buffer_list);
            } else {
                start = START_CURSOR(DEVICE.write_slot);
                size = SIZE_CURSOR(DEVICE.write_slot);
                size += DEVICE.vertex_buffer_list * sizeof DEVICE.list_size[0];
                start += DEVICE.vertex_buffer_list * sizeof DEVICE.list_start[0];
                while (kmiDMAtoTARequest(TA_INPUT, START_AT(start), SIZE_AT(size) + END_OF_LIST,
                                         DMA_SOURCE_UP, &handle) == DMA_QUEUE_FULL) {
                }
                kmiReqRestOfDMA(DEVICE.vertex_buffer_list);
            }
        }
    }
    DEVICE.vsync_count = 0;
    timeout = 0;
    while (DEVICE.flip_pending != 0) {
        RUN_WAIT_VSYNC();
        if (DEVICE.vsync_count > DEVICE.vertex_timeout + DEVICE.render_timeout + 1) {
            timeout = 1;
            break;
        }
    }
    if (timeout) {
        DEVICE.vsync_count = DEVICE.render_busy = 0;
        timeout = 0;

        if (DEVICE.flip_pending != 0) {
            do {
                RUN_WAIT_VSYNC();
                if (DEVICE.vsync_count > FLIP_RETRY_TIMEOUT) {
                    timeout = 1;
                    break;
                }
            } while (DEVICE.flip_pending != 0);
        }
        if (timeout) {
            kmiFatalErrorEntry(KMI_FATAL_FLIP_TIMEOUT);
        }
    }
    DEVICE.write_slot++;
    DEVICE.write_slot &= SLOTS - 1;
    DEVICE.slot_state[DEVICE.write_slot] = SLOT_FILLING;
    if (DEVICE.latency_model == MODEL_2V || g_kamui_first_flip_state == 1) {
        bank = DEVICE.write_slot & 1;
        kmiWriteRegister(SOFT_RESET, RESET_TA);
        kmiWriteRegister(SOFT_RESET, 0);
        kmiWriteRegister(TA_OL_BASE, DEVICE.ta_bank[bank].ol_base);
        kmiWriteRegister(TA_OL_LIMIT, DEVICE.ta_bank[bank].ol_limit);
        kmiWriteRegister(TA_ISP_BASE, DEVICE.ta_bank[bank].isp_base);
        kmiWriteRegister(TA_ISP_LIMIT, DEVICE.ta_bank[bank].isp_limit);
        kmiWriteRegister(TA_NEXT_OPB_INIT, DEVICE.ta_bank[bank].next_opb_init);
        kmiWriteRegister(TA_LIST_INIT, 0x80000000);
        kmiReadRegister(TA_LIST_INIT);
        DEVICE.lists_done = 0;
        DEVICE.lists_sent = DEVICE.lists_used;
        if (g_kamui_first_flip_state != 0) {
            DEVICE.ta_slot = DEVICE.write_slot;
            DEVICE.slot_state[DEVICE.write_slot] = SLOT_IN_TA;
            DEVICE.ta_busy = 1;
            DEVICE.slots_held = 1;
        }
    }
    return KM_SUCCESS;
}

/* render the tile accelerator slot's bank into target */
void kmiStartRenderTextureEntry(RenderTarget *target)
{
    int bank;
    int offset;
    int timeout;

    DEVICE.render_busy = 1;
    bank = DEVICE.ta_slot & 1;
    if (DEVICE.capabilities & KMI_CAP_RESET_BEFORE_RENDER) {
        kmiWriteRegister(SOFT_RESET, RESET_RENDERER);
        kmiWriteRegister(SOFT_RESET, 0);
    }

    offset = bank;
    kmiWriteRegister(REGION_BASE, DEVICE.ta_bank[offset].region_base);
    kmiWriteRegister(PARAM_BASE, DEVICE.ta_bank[offset].isp_base);
    kmiWriteRegister(FB_WRITE_START1, target->address);
    kmiWriteRegister(FB_WRITE_CONTROL, target->control);
    kmiWriteRegister(FB_WRITE_STRIDE, target->stride);
    kmiWriteRegister(FB_CLIP_X, target->clip_x);
    kmiWriteRegister(FB_CLIP_Y, target->clip_y);
    DEVICE.vsync_count = 0;
    timeout = 0;
    while (DEVICE.ta_busy != 0) {
        RUN_WAIT_VSYNC();

        if (DEVICE.vsync_count > *(&DEVICE.vertex_timeout)) {
            timeout = 1;
            break;
        }
    }
    if (timeout) {
        kmiWriteRegister(FB_WRITE_CONTROL, DEVICE.fb_write_control);
        kmiWriteRegister(FB_WRITE_STRIDE, DEVICE.fb_write_stride);
        kmiWriteRegister(FB_CLIP_X, DEVICE.fb_clip_x);
        kmiWriteRegister(FB_CLIP_Y, DEVICE.fb_clip_y);
        DEVICE.ta_busy = 0;
        DEVICE.texture_render = 0;
        kmiFlipVertexBuffer(g_kamui_vertex_buffer_index);
        return;
    }
    kmiWriteRegister(BACKGROUND_TAG, DEVICE.background_tag);
    kmiWriteRegister(BACKGROUND_DEPTH, DEVICE.background_depth & ~15);
    kmiWriteRegister(START_RENDER, 0xffffffff);
}

/* set the write control for a render into surface */
int kmi_set_texture_render_format(KmSurface *surface)
{
    if ((surface->flags & KM_SURFACE_TWIDDLED) || surface->bit_depth != KMI_BITDEPTH_16) {
        return KM_INVALID_TEXTURE_TYPE;
    }

    switch (surface->pixel_format & TEX_FORMAT) {
    case KM_ARGB1555:
        surface = (KmSurface *)FB_PACK_ARGB1555;
        break;
    case KM_RGB565:
        surface = (KmSurface *)FB_PACK_RGB565;
        break;
    case KM_ARGB4444:
        surface = (KmSurface *)FB_PACK_ARGB4444;
        break;
    }
    g_kamui_render_target.control = (DEVICE.fb_write_control & ~FB_PACK) | (U32)surface;
    return KM_SUCCESS;
}

/* does nothing */
void kmiInitRenderer(void)
{
}

/* end the lists of the write slot, check their sizes and switch vertex banks */
unsigned int kmRender(void)
{
    U32 *volatile *start[LISTS];
    U32 *volatile **opaque;
    U32 *volatile **row;
    volatile U32 *size[LISTS];
    ListHeader header;
    U32 *control;
    U32 slot;
    U32 *queue;
    int i;
    int j;
    /* never runs; makes SHC form the address of start afresh at each use */
    if (0) {
        i = (int)&start;
    }
    header = k_kamui_dummy_list_header;
    if ((DEVICE.capabilities & KMI_CAP_DUMMY_OPAQUE) && DEVICE.opaque_opb &&
        DEVICE.translucent_opb && DEVICE.presort) {
        kmiSetOpaqueDummy();
    }
    slot = DEVICE.write_slot;
    start[OPAQUE] = &STARTS.opaque[slot];

    start[OPAQUE_MODIFIER] =
        (start[OPAQUE_MODIFIER] = &STARTS.opaque_modifier[slot], start[OPAQUE_MODIFIER]);
    start[TRANS] = &STARTS.translucent[slot];
    start[TRANS_MODIFIER] =
        (start[TRANS_MODIFIER] =
             (start[TRANS_MODIFIER] = &STARTS.translucent_modifier[slot], start[TRANS_MODIFIER]),
         start[TRANS_MODIFIER]);
    start[PUNCHTHROUGH] = &STARTS.punchthrough[slot];

    opaque = (size[OPAQUE] = &SIZES.opaque[slot], &start[OPAQUE]);
    size[OPAQUE_MODIFIER] = &SIZES.opaque_modifier[slot];
    size[TRANS] = &SIZES.translucent[slot];
    size[TRANS_MODIFIER] = &SIZES.translucent_modifier[slot];
    size[PUNCHTHROUGH] = &SIZES.punchthrough[slot];
    **opaque = LIST_BASES->opaque;
    *start[OPAQUE_MODIFIER] = LIST_BASES->opaque_modifier;
    *start[TRANS] = LIST_BASES->translucent;
    *start[TRANS_MODIFIER] = LIST_BASES->translucent_modifier;

    *(U32 **)start[PUNCHTHROUGH] = LIST_BASES->punchthrough;
    if (DEVICE.latency_model == MODEL_3V) {
        for (i = 0; i < LISTS; i++) {
            if (LIST_BIT(i) & DEVICE.lists_used) {
                *(U32 *)size[i] = (g_kamui_list_write_ptrs[i] - *start[i]) * 4;
                kmiMemCopy4(g_kamui_list_write_ptrs[i], (void *)&k_kamui_ta_end_of_list, 4);
                g_kamui_list_write_ptrs[i] += END_OF_LIST / 4;
            }
        }
        for (i = 0; i < LISTS; i++) {
            if (!(LIST_BIT(i) & DEVICE.lists_used)) {
                *size[i] = 0;
            }
        }
        for (i = 0, control = &header.control; i < LISTS; i++) {
            if (LIST_BIT(i) & DEVICE.lists_used) {
                if (*(U32 *)size[i] > g_kamui_statistics.list_max[i]) {
                    g_kamui_statistics.list_max[i] = *(U32 *)size[i];
                }
                if (*(U32 *)size[i] > DEVICE.list_limit[i]) {
                    /* never runs; settles the stack slots of the loop below */
                    if (0) {
                        kmQueryFinishFlushVertexBuffer();
                    }
                    for (j = 0; j < LISTS; j++) {
                        if (LIST_BIT(j) & DEVICE.lists_used) {
                            *control = (*control & ~LIST_TYPE_MASK) | LIST_TYPE(j);
                            kmiMemCopy4(*start[j], &header, sizeof(header));
                            kmiMemCopy4(*start[j] + (sizeof(header) / 4),
                                        (void *)&k_kamui_ta_end_of_list, 4);
                            *size[j] = sizeof(header);
                        }
                    }
                    kmiFatalErrorEntry(KMI_FATAL_LIST_LIMIT);
                    break;
                }
            }
        }
    } else if (DEVICE.vertex_buffer_model & NOBUF) {
        for (i = 0, control = &header.control; i < LISTS; i++) {
            if ((U32)i != DEVICE.vertex_buffer_list) {
                if (LIST_BIT(i) & DEVICE.lists_used) {
                    *(U32 *)size[i] = (g_kamui_list_write_ptrs[i] - *start[i]) * 4;
                    kmiMemCopy4(g_kamui_list_write_ptrs[i], (void *)&k_kamui_ta_end_of_list, 4);
                    g_kamui_list_write_ptrs[i] += END_OF_LIST / 4;

                    if (*(U32 *)size[i] > g_kamui_statistics.list_max[i]) {
                        g_kamui_statistics.list_max[i] = *size[i];
                    }
                    if (*(U32 *)size[i] > DEVICE.list_limit[i]) {
                        /* five passes, spelled as four bodies and a tail; bodies 1 and 3
                           go through row to keep their stack slots */
                        for (j = 0; j < 1;) {
                            if ((U32)j != DEVICE.vertex_buffer_list &&
                                (LIST_BIT(j) & DEVICE.lists_used)) {
                                *control = (*control & ~LIST_TYPE_MASK) | LIST_TYPE(j);
                                row = (kmiMemCopy4(*start[j], &header, sizeof(header)), &start[j]);
                                kmiMemCopy4(**row + (sizeof(header) / 4),
                                            (void *)&k_kamui_ta_end_of_list, 4);
                                *size[j] = sizeof(header);
                            } else {
                                *size[j] = 0;
                            }
                            j++;
                            if ((U32)j != DEVICE.vertex_buffer_list &&
                                (LIST_BIT(j) & DEVICE.lists_used)) {
                                *control = (*control & ~LIST_TYPE_MASK) | LIST_TYPE(j);
                                kmiMemCopy4(*start[j], &header, sizeof(header));
                                kmiMemCopy4(*start[j] + (sizeof(header) / 4),
                                            (void *)&k_kamui_ta_end_of_list, 4);
                                *size[j] = sizeof(header);
                            } else {
                                *size[j] = 0;
                            }
                            j++;
                            if ((U32)j != DEVICE.vertex_buffer_list &&
                                (LIST_BIT(j) & DEVICE.lists_used)) {
                                *control = (*control & ~LIST_TYPE_MASK) | LIST_TYPE(j);
                                row = (kmiMemCopy4(*start[j], &header, sizeof(header)), &start[j]);
                                kmiMemCopy4(**row + (sizeof(header) / 4),
                                            (void *)&k_kamui_ta_end_of_list, 4);
                                *size[j] = sizeof(header);
                            } else {
                                *size[j] = 0;
                            }
                            j++;
                            if ((U32)j != DEVICE.vertex_buffer_list &&
                                (LIST_BIT(j) & DEVICE.lists_used)) {
                                *control = (*control & ~LIST_TYPE_MASK) | LIST_TYPE(j);
                                kmiMemCopy4(*start[j], &header, sizeof(header));
                                kmiMemCopy4(*start[j] + (sizeof(header) / 4),
                                            (void *)&k_kamui_ta_end_of_list, 4);
                                *size[j] = sizeof(header);
                            } else {
                                *size[j] = 0;
                            }
                            j++;
                        }
                        for (; j < LISTS; j++) {
                            if ((U32)j != DEVICE.vertex_buffer_list &&
                                (LIST_BIT(j) & DEVICE.lists_used)) {
                                *control = (*control & ~LIST_TYPE_MASK) | LIST_TYPE(j);
                                kmiMemCopy4(*start[j], &header, sizeof(header));
                                kmiMemCopy4(*start[j] + (sizeof(header) / 4),
                                            (void *)&k_kamui_ta_end_of_list, 4);
                                *size[j] = sizeof(header);
                            } else {
                                *size[j] = 0;
                            }
                        }
                        kmiFatalErrorEntry(KMI_FATAL_LIST_LIMIT);
                        break;
                    }
                } else {
                    *size[i] = 0;
                }
            }
        }
        if (g_kamui_list_write_ptrs[DEVICE.vertex_buffer_list] ==
            *start[DEVICE.vertex_buffer_list]) {
            QACR0 = QACR_AREA(TA_INPUT);
            QACR1 = QACR_AREA(TA_INPUT);
            control = &header.control;
            *control = (*control & ~LIST_TYPE_MASK) |
                       LIST_TYPE(DEVICE.vertex_buffer_list & LIST_TYPE_BITS);
            queue = (U32 *)(((U32)g_kamui_list_write_ptrs[DEVICE.vertex_buffer_list] & SQ_ADDRESS) |
                            SQ_BASE);
            kmiMemCopy4(queue, &header, sizeof(header));
            prefetch(queue);
        }
    } else {
        kmQueryFinishFlushVertexBuffer();
        for (i = 0, control = &header.control; i < LISTS; i++) {
            *(U32 *)size[i] = (g_kamui_list_write_ptrs[i] - *start[i]) * 4;
            kmiMemCopy4(g_kamui_list_write_ptrs[i], (void *)&k_kamui_ta_end_of_list, 4);
            g_kamui_list_write_ptrs[i] += END_OF_LIST / 4;
            if (!(LIST_BIT(i) & DEVICE.lists_used)) {
                *size[i] = 0;
            }
            if (LIST_BIT(i) & DEVICE.lists_used) {
                if (*(U32 *)size[i] > g_kamui_statistics.list_max[i]) {
                    g_kamui_statistics.list_max[i] = *size[i];
                }
                if (*size[i] > DEVICE.list_limit[i]) {
                    for (j = 0; j < LISTS; j++) {
                        if (LIST_BIT(j) & DEVICE.lists_used) {
                            *control = (*control & ~LIST_TYPE_MASK) | LIST_TYPE(j);
                            kmiMemCopy4(*start[j], &header, sizeof(header));
                            kmiMemCopy4(*start[j] + (sizeof(header) / 4),
                                        (void *)&k_kamui_ta_end_of_list, 4);
                            *size[j] = sizeof(header);
                        } else {
                            *size[j] = 0;
                        }
                    }
                    kmiFatalErrorEntry(KMI_FATAL_LIST_LIMIT);
                    break;
                }
            }
        }
    }
    g_kamui_first_flip_state = 0;
    g_kamui_vertex_buffer_index = (g_kamui_vertex_buffer_index + 1) & 1;
    kmiFlipVertexBuffer(g_kamui_vertex_buffer_index);
    return KM_SUCCESS;
}

/* direct rendering from now on; the result is an address, not a status */
int kmi_set_direct_rendering(void)
{
    DEVICE.flip_pending = 1;
    DEVICE.slots_held = 0;
    g_kamui_first_flip_state = 1;
    return (int)&g_kamui_first_flip_state;
}

/* render the lists into a texture */
unsigned int kmRenderTexture(KmSurface *surface)
{
    U32 saved_clip_y;
    U32 saved_clip_x;
    U32 saved_tag;
    U32 *queue;

    register U32 slot;
    U32 bank;
    volatile unsigned char *start;
    volatile unsigned char *size;
    unsigned int list;
    int status;
    int timeout;

    unsigned char unused[32];
    U32 stack;

    status = kmi_set_texture_render_format(surface);
    if (status != KM_SUCCESS) {
        kmiFlipVertexBuffer(g_kamui_vertex_buffer_index);
        return status;
    }
    g_kamui_render_target.stride = surface->width << 4 >> 6;
    g_kamui_render_target.address = (U32)surface->pixels | FB_WRITE_TEXTURE;
    slot = DEVICE.write_slot;
    bank = slot & 1;
    start = START_CURSOR(slot);
    size = SIZE_CURSOR(slot);
    if (DEVICE.latency_model == MODEL_3V) {
        DEVICE.vsync_count = 0;
        timeout = 0;
        while (DEVICE.ta_busy != 0) {
            RUN_WAIT_VSYNC();

            if (DEVICE.vsync_count > *(&DEVICE.vertex_timeout)) {
                timeout = 1;
                break;
            }
        }
        if (timeout) {
            DEVICE.texture_render = 0;
            DEVICE.ta_busy = 0;
            kmiFlipVertexBuffer(g_kamui_vertex_buffer_index);
            return (int)-1;
        }
    }
    STARTS.opaque[slot] = g_kamui_list_base_ptr[OPAQUE];
    STARTS.opaque_modifier[slot] = g_kamui_list_base_ptr[OPAQUE_MODIFIER];
    STARTS.translucent[slot] = g_kamui_list_base_ptr[TRANS];
    STARTS.translucent_modifier[slot] = g_kamui_list_base_ptr[TRANS_MODIFIER];
    STARTS.punchthrough[slot] = g_kamui_list_base_ptr[PUNCHTHROUGH];
    for (list = 0; list < LISTS; list++) {
        SIZE_AT(size) = (g_kamui_list_write_ptrs[list] - START_AT(start)) * 4;
        if (DEVICE.latency_model == MODEL_3V || list != DEVICE.vertex_buffer_list) {
            if (LIST_BIT(list) & DEVICE.lists_used) {
                kmiMemCopy4(g_kamui_list_write_ptrs[list], (void *)&k_kamui_ta_end_of_list_tex, 4);
                g_kamui_list_write_ptrs[list] += END_OF_LIST / 4;
                if (SIZE_AT(size) > DEVICE.list_limit[list]) {
                    kmiFatalErrorEntry(KMI_FATAL_LIST_LIMIT);
                }
            }
        }
        size += sizeof DEVICE.list_size[0];
        start += sizeof DEVICE.list_start[0];
    }
    saved_tag = DEVICE.background_tag;
    DEVICE.vsync_count = 0;
    timeout = 0;
    while (DEVICE.render_busy != 0) {
        RUN_WAIT_VSYNC();
        if (DEVICE.vsync_count > *(&DEVICE.render_timeout)) {
            timeout = 1;
            break;
        }
    }
    if (timeout) {
        DEVICE.ta_busy = 0;
        kmiFlipVertexBuffer(g_kamui_vertex_buffer_index);
        return -1;
    }
    DEVICE.texture_render = 1;
    DEVICE.ta_busy = 1;
    if (DEVICE.latency_model == MODEL_3V) {
        kmiWriteRegister(SOFT_RESET, RESET_TA);
        kmiWriteRegister(SOFT_RESET, 0);
        kmiWriteRegister(TA_OL_BASE, DEVICE.ta_bank[bank].ol_base);
        kmiWriteRegister(TA_OL_LIMIT, DEVICE.ta_bank[bank].ol_limit);
        kmiWriteRegister(TA_ISP_BASE, DEVICE.ta_bank[bank].isp_base);
        kmiWriteRegister(TA_ISP_LIMIT, DEVICE.ta_bank[bank].isp_limit);
        kmiWriteRegister(TA_NEXT_OPB_INIT, DEVICE.ta_bank[bank].next_opb_init);
        kmiWriteRegister(TA_LIST_INIT, 0x80000000);
        kmiReadRegister(TA_LIST_INIT);
    }
    DEVICE.vsync_count = 0;
    timeout = 0;
    while (DEVICE.render_busy != 0) {
        RUN_WAIT_VSYNC();

        if (DEVICE.vsync_count > *(&DEVICE.render_timeout)) {
            timeout = 1;
            break;
        }
    }
    if (timeout) {
        DEVICE.texture_render = 0;
        kmiFlipVertexBuffer(g_kamui_vertex_buffer_index);
        return (int)-2;
    }
    DEVICE.ta_slot = slot;
    DEVICE.lists_sent = DEVICE.lists_used;
    DEVICE.lists_done = 0;
    if (DEVICE.latency_model == MODEL_3V) {
        kmiReqRestOfDMA(NO_LIST);
    } else {
        QACR0 = QACR_AREA(TA_INPUT);
        QACR1 = QACR_AREA(TA_INPUT);
        queue = (U32 *)(((U32)g_kamui_list_write_ptrs[DEVICE.vertex_buffer_list] & SQ_ADDRESS) |
                        SQ_BASE);
        kmiMemCopy4(queue, (void *)&k_kamui_ta_end_of_list_tex, 4);
        prefetch(queue);
        kmiReqRestOfDMA(DEVICE.vertex_buffer_list);
    }
    saved_clip_x = DEVICE.fb_clip_x;
    saved_clip_y = DEVICE.fb_clip_y;
    kmSetPixelClipping(
        0, 0, surface->width > DEVICE.display_width ? DEVICE.display_width : surface->width,
        surface->height > DEVICE.display_height ? DEVICE.display_height : surface->height);
    g_kamui_render_target.clip_x = DEVICE.fb_clip_x;
    g_kamui_render_target.clip_y = DEVICE.fb_clip_y;
    DEVICE.fb_clip_x = saved_clip_x;
    DEVICE.fb_clip_y = saved_clip_y;
    kmiStartRenderTextureEntry(&g_kamui_render_target);
    DEVICE.background_tag = saved_tag;
    kmiFlipVertexBuffer(g_kamui_vertex_buffer_index);
    if (DEVICE.latency_model == MODEL_2V) {
        DEVICE.vsync_count = 0;
        timeout = 0;
        while (DEVICE.render_busy != 0) {
            RUN_WAIT_VSYNC();

            if (DEVICE.vsync_count > *(&DEVICE.render_timeout)) {
                timeout = 1;
                break;
            }
        }
        if (timeout) {
            DEVICE.texture_render = 0;
            return (int)-3;
        }
        kmiWriteRegister(SOFT_RESET, RESET_TA);
        kmiWriteRegister(SOFT_RESET, 0);
        kmiWriteRegister(TA_OL_BASE, DEVICE.ta_bank[bank].ol_base);
        kmiWriteRegister(TA_OL_LIMIT, DEVICE.ta_bank[bank].ol_limit);
        kmiWriteRegister(TA_ISP_BASE, DEVICE.ta_bank[bank].isp_base);
        kmiWriteRegister(TA_ISP_LIMIT, DEVICE.ta_bank[bank].isp_limit);
        kmiWriteRegister(TA_NEXT_OPB_INIT, DEVICE.ta_bank[bank].next_opb_init);
        kmiWriteRegister(TA_LIST_INIT, 0x80000000);
        kmiReadRegister(TA_LIST_INIT);
    }
    g_kamui_first_flip_state = 0;

    DEVICE.stack_pointer = stack;
    return KM_SUCCESS;
}

/* render the slot in the tile accelerator into a texture; a timeout returns no value */
int kmRenderTextureDirect(KmSurface *surface)
{
    U32 saved_clip_y;
    U32 saved_clip_x;

    register U32 slot;
    int status;
    int timeout;

    status = kmi_set_texture_render_format(surface);
    if (status != KM_SUCCESS) {
        kmiFlipVertexBuffer(g_kamui_vertex_buffer_index);
        return status;
    }
    g_kamui_render_target.stride = surface->width << 4 >> 6;
    g_kamui_render_target.address = (U32)surface->pixels | FB_WRITE_TEXTURE;
    slot = DEVICE.write_slot;
    DEVICE.vsync_count = 0;
    timeout = 0;
    while (DEVICE.ta_busy != 0) {
        RUN_WAIT_VSYNC();

        if (DEVICE.vsync_count > *(&DEVICE.vertex_timeout)) {
            timeout = 1;
            break;
        }
    }
    if (timeout) {
        return;
    }
    DEVICE.vsync_count = 0;
    timeout = 0;
    while (DEVICE.render_busy != 0) {
        RUN_WAIT_VSYNC();

        if (DEVICE.vsync_count > *(&DEVICE.render_timeout)) {
            timeout = 1;
            break;
        }
    }
    if (timeout) {
        DEVICE.render_busy = 0;

        return;
    }
    DEVICE.texture_render = 1;
    saved_clip_x = DEVICE.fb_clip_x;
    saved_clip_y = DEVICE.fb_clip_y;
    kmSetPixelClipping(
        0, 0, surface->width > DEVICE.display_width ? DEVICE.display_width : surface->width,
        surface->height > DEVICE.display_height ? DEVICE.display_height : surface->height);
    g_kamui_render_target.clip_x = DEVICE.fb_clip_x;
    g_kamui_render_target.clip_y = DEVICE.fb_clip_y;
    DEVICE.fb_clip_x = saved_clip_x;
    DEVICE.fb_clip_y = saved_clip_y;
    kmiStartRenderTextureEntry(&g_kamui_render_target);

    timeout = DEVICE.vsync_count = 0;
    while (DEVICE.render_busy != 0) {
        RUN_WAIT_VSYNC();

        if (DEVICE.vsync_count > *(&DEVICE.render_timeout)) {
            timeout = 1;
            break;
        }
    }
    if (timeout) {
        DEVICE.texture_render = 0;

        return;
    }
    slot &= 1;
    kmiWriteRegister(SOFT_RESET, RESET_TA);
    kmiWriteRegister(SOFT_RESET, 0);
    kmiWriteRegister(TA_OL_BASE, DEVICE.ta_bank[slot].ol_base);
    kmiWriteRegister(TA_OL_LIMIT, DEVICE.ta_bank[slot].ol_limit);
    kmiWriteRegister(TA_ISP_BASE, DEVICE.ta_bank[slot].isp_base);
    kmiWriteRegister(TA_ISP_LIMIT, DEVICE.ta_bank[slot].isp_limit);
    kmiWriteRegister(TA_NEXT_OPB_INIT, DEVICE.ta_bank[slot].next_opb_init);
    kmiWriteRegister(TA_LIST_INIT, 0x80000000);
    kmiReadRegister(TA_LIST_INIT);
    DEVICE.lists_done = 0;
    DEVICE.lists_sent = DEVICE.lists_used;
    DEVICE.ta_slot = DEVICE.write_slot;

    DEVICE.slots_held = DEVICE.ta_busy = 1;
    DEVICE.slot_state[DEVICE.write_slot] = SLOT_IN_TA;
    return KM_SUCCESS;
}

/* describe the frame buffer as a stride texture */
int kmi_describe_frame_buffer(KmSurface *surface)
{
    int width;
    int height;

    if (DEVICE.video_mode == KM_VGA) {
        width = 640;
        height = 480;
    } else {
        if (DEVICE.display_mode & KM_DSPMODE_WIDTH_640) {
            width = 640;
        } else {
            width = 320;
        }
        if (DEVICE.display_mode & KM_DSPMODE_HEIGHT_480) {
            height = 480;
        } else {
            height = 240;
        }
    }
    switch (DEVICE.bpp) {
    case DSP_ARGB1555:
        surface->bit_depth = KMI_BITDEPTH_16;
        surface->pixel_format = KM_ARGB1555;
        break;
    case DSP_RGB565:
        surface->bit_depth = KMI_BITDEPTH_16;
        surface->pixel_format = KM_RGB565;
        break;
    case DSP_RGB555:
        surface->bit_depth = KMI_BITDEPTH_16;
        surface->pixel_format = KM_ARGB1555;
        break;

    case DSP_RGB888:
    case DSP_ARGB8888:
    default:
        return KM_INVALID_TEXTURE_TYPE;

        break;
    }
    surface->type = KM_SURFACETYPE_TEXTURE;
    surface->width = 1024;
    surface->height = 1024;
    surface->size = width * height * 2;
    surface->flags = KM_SURFACE_STRIDE;
    surface->pixels = (U32 *)(DEVICE.fb_start[g_kamui_vertex_buffer_index] << 3);
    return KM_SUCCESS;
}
