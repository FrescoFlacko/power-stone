/* @unit 0c110320-0c110f04 @fill 00:0900:0900 -extra=a=800 -speed */
/* Kamui tile accelerator setup: object pointers, region arrays and registers (tactrl.c). */
#define TRUE (1)
typedef int KMINT32;
typedef int KMBOOLEAN;
typedef unsigned long KMDWORD;
typedef KMDWORD *PKMDWORD;
typedef float KMFLOAT;
typedef void (*PKMCALLBACKFUNC)(void *pArgs);
#define KM_OPAQUE_POLYGON 0
#define KM_OPAQUE_MODIFIER 1
#define KM_TRANS_POLYGON 2
#define KM_TRANS_MODIFIER 3
#define KM_PUNCHTHROUGH_POLYGON 4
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
#define KMI_CAP_TWO_ENTRIES 0x20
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
#define BY_COLUMNS 0
#define BY_ROWS 1
#define OPTION_BY_COLUMNS 1
#define OPB_DOWNWARD_SHIFT 16
#define OPB_DOWNWARD (1UL << OPB_DOWNWARD_SHIFT)
#define OPB_SHIFT(list) (17 + (2 * (list)))
#define TEXTURE_MEMORY 0xa5000000UL
#define SOFT_RESET 0x008
#define TA_OL_BASE 0x124
#define TA_ISP_BASE 0x128
#define TA_OL_LIMIT 0x12c
#define TA_ISP_LIMIT 0x130
#define TA_GLOB_TILE_CLIP 0x13c
#define TA_ALLOC_CTRL 0x140
#define TA_LIST_INIT 0x144
#define RESET_TA 1
#define INIT_LISTS 0x80000000
#define ALLOC_SHIFT(list) (4 * (list))
#define ALLOC_DOWNWARD_SHIFT_CORE6 20
#define ALLOC_DOWNWARD_SHIFT 16
#define OPB_CODE(options, list)                                                 (((options) & (3UL << OPB_SHIFT(list))) >> OPB_SHIFT(list))
#define REGION_X(x) (((x) & 63) << 2)
#define REGION_Y(y) (((y) & 63) << 8)
#define REGION_LAST_TILE_SHIFT 31
#define REGION_LAST_TILE (1UL << REGION_LAST_TILE_SHIFT)
#define REGION_KEEP_Z 0x40000000
#define REGION_PRESORT_SHIFT 29
#define REGION_PRESORT (1UL << REGION_PRESORT_SHIFT)
#define REGION_NO_FLUSH 0x10000000
#define LIST_EMPTY 0x80000000
struct region_tile {
    KMDWORD control;
    KMDWORD opaque;
    KMDWORD opaque_modifier;
    KMDWORD translucent;
    KMDWORD translucent_modifier;
    KMDWORD punchthrough;
};
struct dummy_triangle {
    KMDWORD isp;
    KMDWORD tsp;
    KMDWORD texture;
    struct {
        KMFLOAT x;
        KMFLOAT y;
        KMFLOAT z;
        KMDWORD color;
    } vertex[3];
};
#define DUMMY_ISP 0x00800000
#define DUMMY_TSP 0x24900000
struct dummy_object {
    KMDWORD list[2];
    struct dummy_triangle triangle;
};
#define OL_ONE_TRIANGLE 0x80200000
#define OL_END 0xf0000000

extern volatile struct kmi_device_extension g_kamui_device;
extern KMDWORD k_kamui_opb_sizes[4];
extern KMBOOLEAN k_kamui_region_array_flag;

extern KMINT32 kmiWriteRegister(KMDWORD reg, KMDWORD value);
extern KMINT32 kmiCopyToPVRMemory(void *dst, void *src, KMDWORD size);
extern void kmiInitializeDMA(void);
void kmiCreateRegionArray(KMDWORD width, KMDWORD height, KMDWORD index, KMINT32 unused, KMINT32 bank, KMDWORD order);
void kmiInitializeTA(void);
void kmiResetTA(void);
void kmi_set_system_config(KMDWORD region_array, KMDWORD object_list, KMDWORD isp_params, KMDWORD tsp_params, KMDWORD options, KMDWORD unk);
KMDWORD kmi_get_opb_size(KMDWORD tiles);
void kmi_set_ta_registers(KMDWORD width, KMDWORD height, KMDWORD bank);
KMDWORD kmiCreateDummyTranslucentObject(KMDWORD offset, KMDWORD base);
void kmiFastTA(void);
void kmiFastTADirect(void);
void kmiVertexTransferTADirect(void);

KMDWORD kmi_get_opb_size(KMDWORD tiles)
{
    KMDWORD bytes;

    bytes = (k_kamui_opb_sizes[g_kamui_device.opaque_opb] +
             k_kamui_opb_sizes[g_kamui_device.opaque_modifier_opb] +
             k_kamui_opb_sizes[g_kamui_device.translucent_opb] +
             k_kamui_opb_sizes[g_kamui_device.translucent_modifier_opb] +
             k_kamui_opb_sizes[g_kamui_device.punchthrough_opb]) *
            tiles * 4;
    return bytes;
}

void kmi_set_ta_registers(KMDWORD width, KMDWORD height, KMDWORD bank)
{
    KMDWORD sizes;

    kmiWriteRegister(TA_OL_BASE, g_kamui_device.ta_bank[bank].ol_base);
    kmiWriteRegister(TA_OL_LIMIT, g_kamui_device.ta_bank[bank].ol_limit);
    kmiWriteRegister(TA_ISP_BASE, g_kamui_device.ta_bank[bank].isp_base);
    kmiWriteRegister(TA_ISP_LIMIT, g_kamui_device.ta_bank[bank].isp_limit);
    kmiWriteRegister(TA_GLOB_TILE_CLIP, ((height - 1) << 16) + width - 1);
    sizes = ((g_kamui_device.opaque_opb & 3)
             << ALLOC_SHIFT(KM_OPAQUE_POLYGON)) |
            ((g_kamui_device.opaque_modifier_opb & 3)
             << ALLOC_SHIFT(KM_OPAQUE_MODIFIER)) |
            ((g_kamui_device.translucent_opb & 3)
             << ALLOC_SHIFT(KM_TRANS_POLYGON)) |
            ((g_kamui_device.translucent_modifier_opb & 3)
             << ALLOC_SHIFT(KM_TRANS_MODIFIER));

    if (g_kamui_device.core == 6) {
        sizes |= (g_kamui_device.opb_downward & 1)
                 << ALLOC_DOWNWARD_SHIFT_CORE6;
        sizes |= (g_kamui_device.punchthrough_opb & 3)
                 << ALLOC_SHIFT(KM_PUNCHTHROUGH_POLYGON);
    } else {
        sizes |= (g_kamui_device.opb_downward & 1) << ALLOC_DOWNWARD_SHIFT;
    }
    kmiWriteRegister(TA_ALLOC_CTRL, sizes);
    kmiWriteRegister(TA_LIST_INIT, INIT_LISTS);
}

KMDWORD kmiCreateDummyTranslucentObject(KMDWORD offset, KMDWORD base)
{

    union {
        KMDWORD list[2];
        struct dummy_triangle triangle;
    } *at = (void *)(TEXTURE_MEMORY | offset);

    at->list[0] = (((offset - base) >> 2) + 2) | OL_ONE_TRIANGLE;
    at->list[1] = OL_END;
    at = (void *)((KMDWORD *)at + 2);
    at->triangle.isp = DUMMY_ISP;
    at->triangle.tsp = DUMMY_TSP;
    at->triangle.texture = 0;
    at->triangle.vertex[0].x = 0.0F;
    at->triangle.vertex[0].y = 0.0F;
    at->triangle.vertex[0].z = 9.9999994e-11F;
    at->triangle.vertex[0].color = 0x80ff0000;
    at->triangle.vertex[1].x = 0.0F;
    at->triangle.vertex[1].y = 1280.0F;
    at->triangle.vertex[1].z = 9.9999994e-11F;
    at->triangle.vertex[1].color = 0x8000ff00;
    at->triangle.vertex[2].x = 2560.0F;
    at->triangle.vertex[2].y = 0.0F;
    at->triangle.vertex[2].z = 9.9999994e-11F;
    at->triangle.vertex[2].color = 0x800000ff;
    return offset;
}

void kmiCreateRegionArray(KMDWORD width, KMDWORD height, KMDWORD index,
                          KMINT32 unused, KMINT32 bank, KMDWORD order)
{
    struct region_tile first;
    struct region_tile second;
    struct region_tile third;
    struct region_tile fourth;
    KMDWORD tiles;
    KMDWORD array_bytes;
    char *destination;
    char *cursor;
    KMDWORD dummy_list;
    KMDWORD opaque_dummy = 0;
    KMDWORD presort;
    KMDWORD i;

    int x;
    int y;
    KMDWORD last;
    KMDWORD presort_bit;
    KMDWORD opaque_start;
    KMDWORD opaque_modifier_start;
    KMDWORD translucent_start;
    KMDWORD translucent_modifier_start;
    KMDWORD punchthrough_start;
    KMDWORD opaque_stride;
    KMDWORD opaque_modifier_stride;
    KMDWORD translucent_stride;
    KMDWORD translucent_modifier_stride;
    KMDWORD punchthrough_stride;
    KMDWORD opaque_empty;
    KMDWORD opaque_modifier_empty;
    KMDWORD translucent_empty;
    KMDWORD translucent_modifier_empty;
    KMDWORD punchthrough_empty;
    KMDWORD tile;
    KMDWORD clipped;

    if (g_kamui_device.presort == TRUE) {
        presort = 1;
    } else {
        presort = 0;
    }
    if (!g_kamui_device.ta_busy) {
        kmi_set_ta_registers(width, height, bank);
    }
    tiles = width * height;
    array_bytes = tiles * sizeof(struct region_tile);
    destination = (char *)g_kamui_device.ta_bank[bank].region_base +
                  (index * array_bytes);

    if (1) {
        if ((g_kamui_device.capabilities & KMI_CAP_TWO_ENTRIES) &&
            g_kamui_device.dummy_translucent) {
            dummy_list = kmiCreateDummyTranslucentObject(
                g_kamui_device.ta_bank[bank].region_base +
                    (array_bytes * 4),
                g_kamui_device.ta_bank[bank].start);
            opaque_dummy = g_kamui_device.opaque_opb == 0 &&
                           g_kamui_device.translucent_opb != 0 && presort;
        }
    }
    if (g_kamui_device.opaque_opb == 0) {
        opaque_empty = LIST_EMPTY;
    } else {
        opaque_empty = 0;
    }
    if (g_kamui_device.opaque_modifier_opb == 0) {
        opaque_modifier_empty = LIST_EMPTY;
    } else {
        opaque_modifier_empty = 0;
    }
    if (g_kamui_device.translucent_opb == 0) {
        translucent_empty = LIST_EMPTY;
    } else {
        translucent_empty = 0;
    }
    if (g_kamui_device.translucent_modifier_opb == 0) {
        translucent_modifier_empty = LIST_EMPTY;
    } else {
        translucent_modifier_empty = 0;
    }
    if (g_kamui_device.punchthrough_opb == 0) {
        punchthrough_empty = LIST_EMPTY;
    } else {
        punchthrough_empty = 0;
    }
    opaque_stride = k_kamui_opb_sizes[g_kamui_device.opaque_opb] * 4;
    opaque_modifier_stride =
        k_kamui_opb_sizes[g_kamui_device.opaque_modifier_opb] * 4;
    translucent_stride = k_kamui_opb_sizes[g_kamui_device.translucent_opb] * 4;
    translucent_modifier_stride =
        k_kamui_opb_sizes[g_kamui_device.translucent_modifier_opb] * 4;
    punchthrough_stride = k_kamui_opb_sizes[g_kamui_device.punchthrough_opb] * 4;

    opaque_start = g_kamui_device.ta_bank[bank].ol_base;
    opaque_modifier_start =
        opaque_start + (k_kamui_opb_sizes[g_kamui_device.opaque_opb] * tiles * 4);
    translucent_start =
        opaque_modifier_start +
        (k_kamui_opb_sizes[g_kamui_device.opaque_modifier_opb] * tiles * 4);
    translucent_modifier_start =
        translucent_start +
        (k_kamui_opb_sizes[g_kamui_device.translucent_opb] * tiles * 4);
    punchthrough_start =
        translucent_modifier_start +
        (k_kamui_opb_sizes[g_kamui_device.translucent_modifier_opb] * tiles * 4);
    i = 0;
    last = tiles - 1;
    presort_bit = (presort & 1) << REGION_PRESORT_SHIFT;

    if ((1.0F ? 0 : 0) >= tiles) {
        return;
    }
    do {
        clipped = 0;
        switch (order) {
        case BY_COLUMNS:
            x = i / g_kamui_device.tiles_y;
            y = i % g_kamui_device.tiles_y;
            break;
        case BY_ROWS:
            x = i % g_kamui_device.tiles_x;
            y = i / g_kamui_device.tiles_x;
            break;
        }
        if (g_kamui_device.global_clip == TRUE &&
            (g_kamui_device.global_clip_width < (KMDWORD)x ||
             g_kamui_device.global_clip_height < (KMDWORD)y)) {
            clipped = LIST_EMPTY;
        }
        tile = (y * g_kamui_device.tiles_x) + x;
        first.control = ((KMDWORD)(i == last) << REGION_LAST_TILE_SHIFT) |
                        REGION_Y(y) | REGION_X(x) | presort_bit;
        first.opaque =
            ((opaque_stride * tile) + opaque_start) | opaque_empty | clipped;
        first.opaque_modifier =
            ((opaque_modifier_stride * tile) + opaque_modifier_start) |
            opaque_modifier_empty | clipped;
        first.translucent = ((translucent_stride * tile) + translucent_start) |
                            translucent_empty | clipped;
        first.translucent_modifier = ((translucent_modifier_stride * tile) +
                                      translucent_modifier_start) |
                                     translucent_modifier_empty | clipped;
        if (k_kamui_region_array_flag) {
            first.punchthrough = first.translucent;
        } else {
            first.punchthrough =
                ((punchthrough_stride * tile) + punchthrough_start) |
                punchthrough_empty | clipped;
        }
        if (g_kamui_device.another_modifier) {
            if (g_kamui_device.another_modifier_list == 1) {
                first.translucent_modifier = first.opaque_modifier;
            } else {
                first.opaque_modifier = first.translucent_modifier;
            }
        }
        if (g_kamui_device.capabilities & KMI_CAP_TWO_ENTRIES) {
            if (g_kamui_device.dummy_translucent) {

                fourth.control = third.control = second.control = first.control;
                first.control &= ~REGION_LAST_TILE;
                second.control &= ~REGION_LAST_TILE;
                third.control &= ~REGION_LAST_TILE;
                first.control &= ~REGION_KEEP_Z;
                second.control |= REGION_KEEP_Z;
                third.control |= REGION_KEEP_Z;
                fourth.control |= REGION_KEEP_Z;
                first.control |= REGION_NO_FLUSH;
                second.control |= REGION_NO_FLUSH;
                third.control |= REGION_NO_FLUSH;
                fourth.control &= ~REGION_NO_FLUSH;
                second.control &= ~REGION_PRESORT;
                if (opaque_dummy) {
                    first.opaque = dummy_list;
                }

                second.opaque_modifier = second.opaque = LIST_EMPTY;
                second.translucent = dummy_list;
                second.translucent_modifier = LIST_EMPTY;
                second.punchthrough = LIST_EMPTY;
                third.opaque = LIST_EMPTY;
                third.opaque_modifier = LIST_EMPTY;
                third.translucent = first.translucent;
                third.translucent_modifier = first.translucent_modifier;
                third.punchthrough = LIST_EMPTY;
                first.translucent = LIST_EMPTY;
                first.translucent_modifier = LIST_EMPTY;
                fourth.opaque = LIST_EMPTY;
                fourth.opaque_modifier = LIST_EMPTY;
                fourth.translucent = LIST_EMPTY;
                fourth.translucent_modifier = LIST_EMPTY;
                fourth.punchthrough = LIST_EMPTY;
                cursor = destination + (i * sizeof(struct region_tile) * 4);
                kmiCopyToPVRMemory(cursor, &first, sizeof first);
                kmiCopyToPVRMemory(cursor + sizeof first, &second,
                                   sizeof second);
                kmiCopyToPVRMemory(cursor + (sizeof first * 2), &third,
                                   sizeof third);
                kmiCopyToPVRMemory(cursor + (sizeof first * 3), &fourth,
                                   sizeof fourth);
            } else {

                second.control = first.control;
                first.control &= ~REGION_LAST_TILE;
                first.control &= ~REGION_KEEP_Z;
                first.control |= REGION_NO_FLUSH;
                second.control |= REGION_KEEP_Z;
                second.control &= ~REGION_NO_FLUSH;
                second.opaque = LIST_EMPTY;
                second.opaque_modifier = LIST_EMPTY;
                second.translucent = LIST_EMPTY;
                second.translucent_modifier = LIST_EMPTY;
                second.punchthrough = LIST_EMPTY;
                cursor = destination + (i * sizeof(struct region_tile) * 2);
                kmiCopyToPVRMemory(cursor, &first, sizeof first);
                kmiCopyToPVRMemory(cursor + sizeof first, &second,
                                   sizeof second);
            }
        } else {
            cursor = destination + (i * sizeof(struct region_tile));
            kmiCopyToPVRMemory(cursor, &first, sizeof first);
        }
    } while (++i < tiles);

    if (0) {
        if (destination) {
        }
    }
}

void kmiInitializeTA(void)
{
    kmiWriteRegister(SOFT_RESET, RESET_TA);
    kmiWriteRegister(SOFT_RESET, 0);
    kmiInitializeDMA();
    g_kamui_device.vram_bytes = 0x00800000;
    g_kamui_device.ta_memory_top = 0x00600000;
    g_kamui_device.ta_memory_next = g_kamui_device.ta_memory_top;
    g_kamui_device.ta_bank[0].start = g_kamui_device.vram_bytes >> 1;
    g_kamui_device.ta_bank[1].start = 0;
    g_kamui_device.opb_downward = 1;
}

void kmi_set_system_config(KMDWORD region_array, KMDWORD object_list,
                         KMDWORD isp_params, KMDWORD tsp_params,
                         KMDWORD options, KMDWORD unk)
{
    KMDWORD order;
    KMDWORD bytes;
    int bank;

    g_kamui_device.ta_options = options;
    if (options & OPTION_BY_COLUMNS) {
        order = BY_COLUMNS;
    } else {
        order = BY_ROWS;
    }
    g_kamui_device.opb_downward =
        (options & OPB_DOWNWARD) >> OPB_DOWNWARD_SHIFT;
    g_kamui_device.opaque_opb = OPB_CODE(options, KM_OPAQUE_POLYGON);
    g_kamui_device.opaque_modifier_opb =
        OPB_CODE(options, KM_OPAQUE_MODIFIER);
    g_kamui_device.translucent_opb = OPB_CODE(options, KM_TRANS_POLYGON);
    g_kamui_device.translucent_modifier_opb =
        OPB_CODE(options, KM_TRANS_MODIFIER);
    g_kamui_device.punchthrough_opb =
        OPB_CODE(options, KM_PUNCHTHROUGH_POLYGON);
    g_kamui_device.isp_bytes = (g_kamui_device.ta_buffer_size >> 2) * 3;
    bytes = kmi_get_opb_size(g_kamui_device.tiles_x * g_kamui_device.tiles_y);
    for (bank = 0; bank < 2; bank++) {

        g_kamui_device.ta_bank[bank].region_base =
            g_kamui_device.ta_bank[bank].start +
            g_kamui_device.ta_buffer_size;
        if (g_kamui_device.capabilities & KMI_CAP_TWO_ENTRIES) {
            if (g_kamui_device.dummy_translucent) {
                g_kamui_device.ta_bank[bank].region_base -=
                    sizeof(struct dummy_object);
                g_kamui_device.ta_bank[bank].region_base -=
                    g_kamui_device.tiles_x * g_kamui_device.tiles_y *
                    sizeof(struct region_tile) * 4;
            } else {
                g_kamui_device.ta_bank[bank].region_base -=
                    g_kamui_device.tiles_x * g_kamui_device.tiles_y *
                    sizeof(struct region_tile) * 2;
            }
        } else {
            g_kamui_device.ta_bank[bank].region_base -=
                g_kamui_device.tiles_x * g_kamui_device.tiles_y *
                sizeof(struct region_tile);
        }

        if (!g_kamui_device.opb_downward) {
            g_kamui_device.ta_bank[bank].ol_base =
                (g_kamui_device.ta_bank[bank].start +
                 g_kamui_device.isp_bytes) &
                ~31UL;
            g_kamui_device.ta_bank[bank].ol_limit =
                (g_kamui_device.ta_bank[bank].region_base - bytes) & ~127UL;
            g_kamui_device.ta_bank[bank].next_opb_init =
                g_kamui_device.ta_bank[bank].ol_base + bytes;
        } else {
            g_kamui_device.ta_bank[bank].ol_base =
                (g_kamui_device.ta_bank[bank].region_base - bytes) & ~127UL;
            g_kamui_device.ta_bank[bank].ol_limit =
                (g_kamui_device.ta_bank[bank].start +
                 g_kamui_device.isp_bytes) &
                ~31UL;
            g_kamui_device.ta_bank[bank].next_opb_init =
                g_kamui_device.ta_bank[bank].ol_base;
        }
        g_kamui_device.ta_bank[bank].isp_base =
            g_kamui_device.ta_bank[bank].start;
        g_kamui_device.ta_bank[bank].isp_limit =
            g_kamui_device.ta_bank[bank].start +
            g_kamui_device.isp_bytes - 256;
    }
    kmiCreateRegionArray(g_kamui_device.tiles_x, g_kamui_device.tiles_y,
                         0, 1, 0, order);
    kmiCreateRegionArray(g_kamui_device.tiles_x, g_kamui_device.tiles_y,
                         0, 1, 1, order);
}

void kmiResetTA(void)
{
    kmiWriteRegister(SOFT_RESET, RESET_TA);
    kmiWriteRegister(SOFT_RESET, 0);
}

void kmiFastTA(void)
{
}

void kmiFastTADirect(void)
{
}

void kmiVertexTransferTADirect(void)
{
}
