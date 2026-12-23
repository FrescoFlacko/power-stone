/* @unit 0c108b60-0c109020 @fill 00:00:0900 @poolalign 32 -extra=a=800 -speed */
/* Kamui driver state, and the hardware's setup and release. The structure follows
   the Sonic Adventure decompilation's internal_kamui_lib.c, checked against this ROM. */
typedef unsigned int KMSTATUS;
typedef int KMINT32;
typedef int KMBOOLEAN;
typedef unsigned long KMDWORD;
typedef KMDWORD *PKMDWORD;
typedef float KMFLOAT;
typedef void (*PKMCALLBACKFUNC)(void *argument);
struct kmi_version_info {
    KMDWORD major, minor, revision, build;
    char *copyright;
};
struct kmi_callback {
    PKMCALLBACKFUNC function;
    void *argument;
};
struct kmi_ta_layout {
    KMDWORD region_array;
    KMDWORD object_list;
    KMDWORD isp_params;
    KMDWORD tsp_params;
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
    struct kmi_callback callback[9];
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
extern volatile struct kmi_device_extension g_kamui_device;
extern volatile struct kmi_device_extension *volatile g_kamui_device_ext;
extern struct kmi_version_info g_kamui_version;
extern char k_txt_r_copyright_c_nec_corporation[];
extern const char k_txt_render[];
extern const char k_txt_vsynccount[];
extern const char k_txt_regionsize[];
extern const char k_txt_objlistsize[];
extern const char k_txt_ispparamsize[];
extern const char k_txt_tspparamsize[];
extern const char k_txt_vertexbuffer[];
extern const char k_txt_bufferbase[];
extern const char k_txt_buffersize[];
extern const char k_txt_poolingtastatus[];
extern const char k_txt_rendertimeout[];
extern const char k_txt_vertextimeout[];
extern const char k_txt_vsynctimeout[];
extern void *memset(void *at, int value, unsigned int size);
extern KMINT32 kmiGetProfileInt(const char *section, const char *key, KMDWORD fallback);
extern void kmiInitCallback(void);
extern void kmiInitRenderer(void);
extern void kmiUnloadDevice(void);
extern KMSTATUS kmiInitializeBackGroundPlane(void);
extern void kmiModuleInitialize(void);
extern void kmi_init_pvr_hw(void);
extern void kmiInitializeTA(void);
extern KMSTATUS kmi_init_vram_layout(void);
extern void kmiInitInterrupt(void);
extern void kmiInitializeFog(void);
extern void kmi_set_system_config(KMDWORD region_array, KMDWORD object_list, KMDWORD isp_params, KMDWORD tsp_params, KMDWORD options, KMDWORD mode);
extern KMINT32 kmiWriteRegister(KMDWORD reg, KMDWORD value);

KMSTATUS kmiInitTimer(void)
{
    return 0;
}
void kmiInitializeDriver(void)
{
    KMDWORD region_size;
    KMDWORD object_size;
    KMDWORD isp_size;
    KMDWORD tsp_size;
    KMDWORD isp_offset;
    KMDWORD tsp_offset;
    KMDWORD object_offset;
    int i;
    void *zero;
    if (!g_kamui_device_ext) {
        g_kamui_device_ext = &g_kamui_device;
        memset((void *)g_kamui_device_ext, 0, sizeof(g_kamui_device));
    } else {
    }
    zero = 0;
    g_kamui_version.major = 3;
    g_kamui_version.minor = 2;
    g_kamui_version.revision = 6;
    g_kamui_version.build = (KMINT32)zero;
    g_kamui_version.copyright = k_txt_r_copyright_c_nec_corporation;
    g_kamui_device.version = &g_kamui_version;
    g_kamui_device.strip_buffer = (KMINT32)zero;
    g_kamui_device.level_adjust = (KMINT32)zero;
    g_kamui_device.skip_lines = (KMINT32)zero;
    g_kamui_device.offset_x = (KMINT32)zero;
    g_kamui_device.offset_y = (KMINT32)zero;
    kmiInitCallback();
    g_kamui_device.render_busy = (KMDWORD)zero;
    g_kamui_device.ta_busy = (KMDWORD)zero;
    g_kamui_device.vsync_wait =
        kmiGetProfileInt(k_txt_render, k_txt_vsynccount, 1) - 1;
    g_kamui_device.vsync_remaining = g_kamui_device.vsync_wait;
    g_kamui_device.memory_alignment = 0x10000;
    g_kamui_device.texture_memory_size = 0x800000;
    g_kamui_device.vram_size = 0x800000;
    g_kamui_device.global_clip = (KMINT32)zero;
    g_kamui_device.presort = (KMINT32)zero;
    g_kamui_device.regions_stale = (KMINT32)zero;
    g_kamui_device.strip_length = 3;
    g_kamui_device.display_changed = 1;
    kmiInitializeBackGroundPlane();
    region_size = kmiGetProfileInt(k_txt_render, k_txt_regionsize, 0x6000);
    object_size =
        kmiGetProfileInt(k_txt_render, k_txt_objlistsize, 0x7a000);
    isp_size =
        kmiGetProfileInt(k_txt_render, k_txt_ispparamsize, 0x180000);
    tsp_size =
        kmiGetProfileInt(k_txt_render, k_txt_tspparamsize, 0x180000);
    region_size = (region_size >> 11) << 11;
    object_size = (object_size >> 11) << 11;
    isp_size = (isp_size >> 11) << 11;
    tsp_size = tsp_size >> 11;
    tsp_size = tsp_size << 11;
    g_kamui_device.isp_size = isp_size;
    g_kamui_device.tsp_size = tsp_size;
    object_offset = region_size;
    isp_offset = object_offset + object_size;
    tsp_offset = isp_offset + isp_size;
    for (i = 0; i < 2; i++) {
        g_kamui_device.ta_layout[i].region_array = i * 0x400000;
        g_kamui_device.ta_layout[i].object_list =
            object_offset + (i * 0x400000);
        g_kamui_device.ta_layout[i].isp_params =
            isp_offset + (i * 0x400000);
        g_kamui_device.ta_layout[i].tsp_params =
            tsp_offset + (i * 0x400000);
        g_kamui_device.bank_limit[i] = 0x7d0000 - (i * 0x400000);
    }
    if (0) {
        g_kamui_device.strip_buffer = (KMINT32)zero;
        g_kamui_device.level_adjust = (KMINT32)zero;
    }
    g_kamui_device.latency_model = (KMDWORD)zero;
    g_kamui_device.vertex_buffer_model = (KMDWORD)zero;
    g_kamui_device.slot_state[0] = (KMINT32)zero;
    g_kamui_device.slot_state[1] = (-1);
    g_kamui_device.slot_state[2] = (-1);
    g_kamui_device.slot_state[3] = (-1);
    g_kamui_device.write_slot = (KMINT32)zero;
    g_kamui_device.render_slot = (KMINT32)zero;
    g_kamui_device.ta_slot = (KMINT32)zero;
    g_kamui_device.frame_dma = (KMINT32)zero;
    g_kamui_device.common_modifier = (KMINT32)zero;
    g_kamui_device.frame_dma_wait = 1;
    g_kamui_device.vertex_base =
        kmiGetProfileInt(k_txt_vertexbuffer, k_txt_bufferbase, 0xacc00000);
    g_kamui_device.vertex_size =
        kmiGetProfileInt(k_txt_vertexbuffer, k_txt_buffersize, 0x400000);
    g_kamui_device.polling_ta =
        kmiGetProfileInt(k_txt_render, k_txt_poolingtastatus, 0);
    g_kamui_device.render_timeout =
        kmiGetProfileInt(k_txt_render, k_txt_rendertimeout, 10);
    g_kamui_device.vertex_timeout =
        kmiGetProfileInt(k_txt_render, k_txt_vertextimeout, 10);
    g_kamui_device.vsync_timeout =
        kmiGetProfileInt(k_txt_render, k_txt_vsynctimeout, 10);
    g_kamui_device.another_modifier = (KMINT32)zero;
    g_kamui_device.another_modifier_list = 1;
    g_kamui_device.ta_options = 15;
    g_kamui_device.ta_options |= (KMDWORD)zero;
    g_kamui_device.field_offset[0] = (KMINT32)zero;
    g_kamui_device.field_offset[1] = (KMINT32)zero;
    kmiInitTimer();
    do {
        kmiInitRenderer();
    } while (0);
}
void kmiReleaseHardware(void)
{
    if (g_kamui_device_ext) {
        kmiUnloadDevice();
        g_kamui_device_ext = 0;
    }
}
void kmiInitializeHardware(void)
{
    kmiModuleInitialize();
    kmi_init_pvr_hw();
    kmiInitializeTA();
    kmi_init_vram_layout();
    kmiInitInterrupt();
    kmiInitializeFog();
    g_kamui_device.ta_buffer_size = 0x100000;
    g_kamui_device.tiles_x = 0;
    g_kamui_device.tiles_y = 0;
    g_kamui_device.dummy_translucent = 0;
    kmi_set_system_config(g_kamui_device.ta_layout[0].region_array >> 7,
                        g_kamui_device.ta_layout[0].object_list >> 7,
                        g_kamui_device.ta_layout[0].isp_params >> 7,
                        g_kamui_device.ta_layout[0].tsp_params >> 7,
                        g_kamui_device.ta_options, 0);
}
KMINT32 thunk_kmiWriteRegister(KMDWORD reg, KMDWORD data)
{
    return kmiWriteRegister(reg, data);
}
void kmi_delay_seconds(KMFLOAT seconds)
{
    volatile KMDWORD count;
    for (count = 0; count < (KMDWORD)(KMINT32)(seconds * 2000.0F); count++) {
    }
}
void kmiFatalErrorEntry(KMDWORD code)
{
    g_kamui_device.callback[8].function((void *)code);
}
