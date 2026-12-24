/* @unit 0c0fd8c0-0c0fdc60 @fill 0900:0900:0900 @poolalign 32 -extra=a=800 -speed */
/* Kamui: report the driver's state, and set up scaling and the render target. */
typedef unsigned int U32;

typedef struct {
    U32 type;
    U32 bits;
    U32 format;
    U32 width;
    U32 height;
    U32 size;
    U32 strip;
    U32 address;
} FrameBuffer;

typedef struct {
    U32 address;
    U32 type;
    U32 bits;
    U32 format;
    U32 width;
    U32 height;
    U32 size;
    U32 strip;
} ShiftedBuffer;

typedef struct {
    U32 pad_00;
    U32 base;
    U32 limit;
    U32 pad_0c;
} ListRange;

/* the part of Kamui's device record this file uses */
typedef struct {
    U32 pad_000[2];
    U32 flags;
    U32 pad_00c[131];
    U32 base[2]; /* 218 */
    U32 pad_220;
    U32 sync_mode; /* 224 */
    void *sync_callback;
    U32 pad_22c[32];
    U32 clip_x; /* 2ac */
    U32 clip_y;
    U32 pad_2b4[30];
    U32 page[2]; /* 32c */
    U32 fb_start_offset[2];
    int swapped; /* 33c */
    U32 pad_340[5];
    U32 frame; /* 354 */
    U32 pad_358[7];
    ListRange list[5]; /* 378 */
    U32 pad_3c4[26];
    U32 strip_on; /* 42c */
    U32 strip_a;
    U32 strip_b;
    U32 limit_a; /* 438 */
    U32 limit_b;
    U32 vram_bytes[9];
    ShiftedBuffer buffer[2];
    U32 pad_4a8[6];
    U32 list_size[5]; /* 4bc */
} KmDevice;

typedef struct {
    U32 pad_00[2];
    U32 size_a;
    U32 size_b;
    U32 pad_10[3];
    U32 total_a;
    U32 total_b;
    U32 surface[2];
    U32 list_used[5];
    U32 pad_40;
    U32 render_time;
    U32 pad_48;
    U32 frame_count;
} KmWork;

typedef struct {
    U32 size;
    U32 format;
    U32 type;
    U32 strip;
    U32 width;
    U32 surface;
} BufferInfo;

typedef struct {
    BufferInfo buffer[2];
    U32 front;
    U32 back;
    U32 base[2];
    U32 clip_x;
    U32 clip_y;
    U32 size_a;
    U32 size_b;
    U32 total_a;
    U32 total_b;
    U32 list_range[2][5];
    U32 list_size[5];
    U32 list_used[5];
    U32 frame_count;
    U32 render_time;
} DriverInfo;

extern volatile KmDevice g_kamui_device;
extern KmWork g_kamui_statistics;
#define DEVICE g_kamui_device
#define WORK g_kamui_statistics

#define DISPLAY_DIVIDE (*(volatile U32 *)0xa05f689c)
#define DEVICE_NO_SYNC 0x10

extern int kmiWriteRegister(U32 reg, U32 value);

int kmfSetVertexBufferBaseAddress(U32 a, U32 b)
{
    DEVICE.limit_a = a;
    DEVICE.limit_b = b;
    return 0;
}

int kmfGetInternalSystemMetrics(DriverInfo *info)
{
    int i;

    for (i = 0; i < 2; i++) {
        info->buffer[1 - i].size = DEVICE.buffer[i].size;
        info->buffer[1 - i].format = DEVICE.buffer[i].format;
        info->buffer[1 - i].type = DEVICE.buffer[i].type;
        info->buffer[1 - i].strip = DEVICE.buffer[i].strip;
        info->buffer[1 - i].width = DEVICE.buffer[i].width;
        info->buffer[1 - i].surface = WORK.surface[i];
        info->base[1 - i] = DEVICE.base[i];
    }
    if (DEVICE.swapped == 0) {
        info->front = DEVICE.page[DEVICE.frame & 1];
        info->back = DEVICE.page[1 - (DEVICE.frame & 1)];
    } else {
        info->back = DEVICE.page[DEVICE.frame & 1];
        info->front = DEVICE.page[1 - (DEVICE.frame & 1)];
    }
    info->clip_x = DEVICE.clip_x;
    info->clip_y = DEVICE.clip_y;
    info->size_a = WORK.size_a;
    info->size_b = WORK.size_b;
    info->total_a = WORK.total_a;
    info->total_b = WORK.total_b;
    for (i = 0; i < 5; i++) {
        info->list_range[0][i] = (&DEVICE.list[i])->base;
        info->list_range[1][i] = (&DEVICE.list[i])->limit;
        info->list_size[i] = DEVICE.list_size[i];
        info->list_used[i] = WORK.list_used[i];
    }
    info->frame_count = WORK.frame_count;
    info->render_time = WORK.render_time;
    return 0;
}

int kmfSetTimeOutCount(void *callback, U32 mode)
{
    DEVICE.sync_callback = callback;
    DEVICE.sync_mode = mode;
    if (mode == 0) {
        DEVICE.flags |= DEVICE_NO_SYNC;
    } else {
        U32 divide = *(U32 *)0xa05f689c;

        switch (divide) {
        case 4:
        case 5:
        case 6:
        case 8:
            DEVICE.flags |= DEVICE_NO_SYNC;
            break;
        case 0:
        case 1:
        case 2:
        case 9:
        default:
            DEVICE.flags &= ~DEVICE_NO_SYNC;
            break;
        }
    }
    return 0;
}

int kmfInitializeYUVConverter(FrameBuffer *target, int format, int stride, int width, int height)
{
    U32 type = 0;
    U32 control;
    U32 word;

    if (format == 3) {
        type = 0x01000000;
    }
    control = ((height - 1) & 63) << 8;
    control |= (width - 1) & 63;
    control |= type;
    if (stride == 0) {
        word = control;
    } else {
        word = 0x00010000 | control;
    }
    kmiWriteRegister(0x14c, word);
    kmiWriteRegister(0x148, target->address);
    return 0;
}

/* The two if (0U) statements never run. They only move the compiler's scratch
   register rotation to the original's. */
int kmSetStripOverRun(U32 a, U32 b)
{
    if (b == 0) {
        DEVICE.strip_on = 0;
    } else {
        if (0U) {
            DEVICE.strip_b = DEVICE.strip_a;
        }
        DEVICE.strip_on = 1;
        if (0U) {
            DEVICE.flags &= DEVICE.list_size[a];
        }
        if ((a & 31) || (b & 31)) {
            DEVICE.strip_on = 0;
            return 7;
        }
        DEVICE.strip_a = a;
        DEVICE.strip_b = b;
    }
    return 0;
}
