/* @unit 0c0dfe10-0c0e0790 @data 0c155aa0-0c155ad0 @fill 00 -align16 -macsave=1 -nosize */
/* NAOMI library debug text printer: glyph table, cursor, number formatting and packed
   sprite packets. */
typedef char *va_list;
#define va_start(ap, param)                                                     \
    ((ap) = ((unsigned int)((char *)&(param) + sizeof(param)) % 4u              \
                 ? (char *)&(param) + sizeof(param) + (4u - sizeof(param) % 4u) \
                 : (char *)&(param) + sizeof(param)))
#define va_arg(ap, type)                                            \
    ((ap) = ((unsigned int)((ap) + sizeof(type)) % 4u               \
                 ? (ap) + sizeof(type) + (4u - sizeof(type) % 4u)   \
                 : (ap) + sizeof(type)),                            \
     *(type *)((unsigned int)((ap) - sizeof(type)) % 4u             \
                   ? (ap) - sizeof(type) - (4u - sizeof(type) % 4u) \
                   : (ap) - sizeof(type)))

typedef struct {
    unsigned int control, mode, param, texture, color, list;
} TextHeader;
typedef struct {
    unsigned int unused0[2];
    unsigned int param;
    unsigned int unused1[3];
    unsigned int format;
    unsigned int address;
} TextSurface;
typedef struct {
    unsigned int minus : 1;
    unsigned int plus : 1;
    unsigned int sharp : 1;
    unsigned int zero : 1;
    unsigned int has_precision : 1;
    unsigned int unused1 : 1;
    unsigned int is_long : 1;
    unsigned int unused2 : 1;
    int unused3;
    int width;
    int precision;
} FormatState;

extern void _builtin_prefetch(void *);
extern int kmCreateTextureSurface(void *, int, int, int);
extern int kmLoadTexture(void *, int, int, int);
extern int vsprintf(char *, const char *, va_list);

extern int k_dbg_text_rotated;
extern int g_dbg_text_glyphs;
extern unsigned int g_dbg_text_flags;
extern int g_dbg_cursor_x;
extern int g_dbg_cursor_y;
extern int g_dbg_cell_w;
extern int g_dbg_cell_h;
extern int g_dbg_line_start_x;
extern FormatState g_dbg_text_format;
extern short g_dbg_text_cell_w;
extern int g_dbg_text_argb;
extern float g_dbg_text_origin;
extern float g_dbg_text_depth;
extern float g_dbg_text_uv_scale;
extern TextHeader g_dbg_text_header;
extern int g_dbg_text_color;
extern TextSurface g_dbg_text_surface;
extern short g_dbg_text_uv_table[];
extern short g_nl_screen_h;
extern unsigned int *g_kamui_list_write_ptrs;
extern char g_dbg_vsprintf_buf[];

#define HEADER g_dbg_text_header
#define SURFACE g_dbg_text_surface
#define UV_TABLE g_dbg_text_uv_table
#define UV_SCALE g_dbg_text_uv_scale
#define ROTATED k_dbg_text_rotated
#define SCREEN_H g_nl_screen_h
#define RENDER_COUNTERS g_kamui_list_write_ptrs
#define FORMAT g_dbg_text_format
#define TEXT_DEPTH 1000.00006f

void dbg_text_reset_header(void);
void dbg_print_string(signed char *text);

void dbg_text_set_font_texture(int glyphs)
{
    g_dbg_text_glyphs = glyphs;
}

void dbg_text_init(void)
{
    int i;
    float f;
    g_dbg_cursor_x = 0;
    g_dbg_cursor_y = 0;
    g_dbg_line_start_x = 0;
    g_dbg_text_argb = -1;
    g_dbg_text_cell_w = 8;
    g_dbg_cell_w = 8;
    g_dbg_cell_h = 8;
    g_dbg_text_flags = 0;
    g_dbg_text_origin = 0.0f;
    g_dbg_text_depth = 1.0f;
    UV_SCALE = 0.0078125f;
    for (i = 0; i < 257; i++) {
        f = (float)i * UV_SCALE;
        UV_TABLE[i] = ((short *)&f)[1];
    }
    kmCreateTextureSurface(&SURFACE, 8, 0x400, 0x902);
    kmLoadTexture(&SURFACE, g_dbg_text_glyphs, 0, 0);
    dbg_text_reset_header();
}

void dbg_text_set_rotated(int rotated)
{
    ROTATED = rotated;
}

void dbg_text_set_list_type(int list)
{
    HEADER.list = list;
    HEADER.control &= 0xf8ffffff;
    HEADER.param &= 0x03ffffff;
    if (list) {
        HEADER.param |= 0x20000000;
    } else {
        HEADER.control |= 0x02000000;
        HEADER.param |= 0x94000000;
    }
}

void dbg_text_update_texture_word(void)
{
    TextHeader *h = &HEADER;
    unsigned int f = SURFACE.format;
    h->texture = (((f & 1) << 31) | ((f & 8) << 27)) | (SURFACE.param & 0x38000000) |
                 ((~f & 4) << 24) | ((f & 16) << 21) | (SURFACE.address >> 3);
}

void dbg_text_reset_header(void)
{
    HEADER.control = 0xa2000009;
    HEADER.mode = 0x80000000;
    HEADER.param = 0x949004c7;
    dbg_text_update_texture_word();
    HEADER.color = -1;
    HEADER.list = 0;
}

unsigned int *dbg_emit_glyph_quad(int x, int y, signed char glyph, unsigned int *packet)
{
    float y1;
    float y0;
    float x0;
    float x1;
    int u, v, t;
    if (!ROTATED) {
        x1 = (x0 = (float)x) + (float)g_dbg_cell_w;
        y1 = (y0 = (float)y) + (float)g_dbg_cell_h;
        u = UV_TABLE[glyph];
        v = (&UV_TABLE[glyph])[1];
        packet[0] = -1;
        ((float *)packet)[1] = x0;
        ((float *)packet)[2] = y0;
        ((float *)packet)[3] = TEXT_DEPTH;
        ((float *)packet)[4] = x1;
        ((float *)packet)[5] = y0;
        ((float *)packet)[6] = TEXT_DEPTH;
        ((float *)packet)[7] = x1;
        _builtin_prefetch(packet);
        packet += 8;
        ((float *)packet)[0] = y1;
        ((float *)packet)[1] = TEXT_DEPTH;
        ((float *)packet)[2] = x0;
        ((float *)packet)[3] = y1;
        packet[4] = (glyph << 24) | (glyph << 16) | (glyph << 8) | glyph;
        packet[5] = u;
        packet[6] = u | 0x3f800000;
        packet[7] = v | 0x3f800000;
    } else {
        t = x;
        x = (unsigned int)(-y) - g_dbg_cell_h + SCREEN_H;
        y = t;
        x0 = (x1 = (float)x) + (float)g_dbg_cell_h;
        y1 = (y0 = (float)y) + (float)g_dbg_cell_w;
        u = UV_TABLE[glyph];
        v = (&UV_TABLE[glyph])[1];
        packet[0] = -1;
        ((float *)packet)[1] = x1;
        ((float *)packet)[2] = y0;
        ((float *)packet)[3] = TEXT_DEPTH;
        ((float *)packet)[4] = x0;
        ((float *)packet)[5] = y0;
        ((float *)packet)[6] = TEXT_DEPTH;
        ((float *)packet)[7] = x0;
        _builtin_prefetch(packet);
        packet += 8;
        ((float *)packet)[0] = y1;
        ((float *)packet)[1] = TEXT_DEPTH;
        ((float *)packet)[2] = x1;
        ((float *)packet)[3] = y1;
        packet[4] = (glyph << 24) | (glyph << 16) | (glyph << 8) | glyph;
        packet[5] = v;
        packet[6] = u;
        packet[7] = u | 0x3f800000;
    }
    _builtin_prefetch(packet);
    packet += 8;
    return packet;
}

int dbg_text_delay_loop(void)
{
    int i;
    for (i = 0; i < 100; i++)
        ;
    return i;
}

int printf_hex_digits(int value, char *out, int upper)
{
    char *digits[2] = {"0123456789abcdef\0\0\0", "0123456789ABCDEF"};
    char buffer[32];
    char *table;
    int count;
    int length;
    if (!FORMAT.has_precision) {
        if (FORMAT.zero) {
            FORMAT.precision = FORMAT.width;
            if (FORMAT.sharp)
                FORMAT.precision -= 2;
        }
        if (FORMAT.precision < 1)
            FORMAT.precision = 1;
    }
    table = digits[upper];
    for (count = 0; value; count++) {
        buffer[count] = table[value % 16];
        value /= 16;
    }
    length = count;
    while (count) {
        *out++ = buffer[count - 1];
        count--;
    }
    return length;
}

int printf_decimal_digits(int value, char *out)
{
    char buffer[32];
    int count;
    int length;
    for (count = 0; value; count++) {
        buffer[count] = value % 10 + '0';
        value /= 10;
    }
    length = count;
    while (count) {
        *out++ = buffer[count - 1];
        count--;
    }
    return length;
}

void dbg_vsprintf(char *format, va_list arguments)
{
    char *string;
    char c;
    int length;
    length = 0;
    for (; (c = *format) != 0; format++) {
        if (c != '%') {
            g_dbg_vsprintf_buf[length++] = c;
        } else {
            for (;;) {
                c = *++format;
                if (c == '-')
                    FORMAT.minus = 1;
                else if (c == '+')
                    FORMAT.plus = 1;
                else if (c == ' ')
                    ;
                else if (c == '#')
                    FORMAT.sharp = 1;
                else if (c == '0')
                    FORMAT.zero = 1;
                else if (c == 'd' || c == 'x' || c == 'X' || c == 's' || c == 'f' || c == 'p' ||
                         c == 'c' || c == 0)
                    break;
            }
            switch (c) {
            case 'd':
                length +=
                    printf_decimal_digits(va_arg(arguments, int), g_dbg_vsprintf_buf + length);
                break;
            case 'p':
                FORMAT.is_long = 1;
                FORMAT.has_precision = 1;
                FORMAT.precision = 8;
            case 'x':
                length += printf_hex_digits(va_arg(arguments, int), g_dbg_vsprintf_buf + length, 0);
                break;
            case 'X':
                length += printf_hex_digits(va_arg(arguments, int), g_dbg_vsprintf_buf + length, 1);
                break;
            case 'c':
                c = va_arg(arguments, int);
                g_dbg_vsprintf_buf[length++] = c;
                break;
            case 's':
                string = va_arg(arguments, char *);
                while (*string)
                    g_dbg_vsprintf_buf[length++] = *string++;
                break;
            case 'f':
                break;
            }
        }
    }
    g_dbg_vsprintf_buf[length] = 0;
}

void dbg_text_enable_wrap(void)
{
    g_dbg_text_flags |= 1;
}

void dbg_text_disable_wrap(void)
{
    g_dbg_text_flags &= ~1;
}

void dbg_set_cell_size(int width, int height)
{
    g_dbg_cell_w = width;
    g_dbg_cell_h = height;
}

void dbg_print_string(signed char *text)
{
    unsigned int slot = HEADER.list ? 0 : 2;
    unsigned int address = RENDER_COUNTERS[slot];
    unsigned int *packet;
    int x = g_dbg_cursor_x, y = g_dbg_cursor_y, origin = g_dbg_text_flags & 1;
    *(unsigned int *)0xff00003c = *(unsigned int *)0xff000038 = address >> 24;
    packet = (unsigned int *)((address & 0x03ffffff) | 0xe0000000);
    packet[0] = HEADER.control;
    packet[1] = HEADER.mode;
    packet[2] = HEADER.param;
    packet[3] = HEADER.texture;
    packet[4] = HEADER.color;
    _builtin_prefetch(packet);
    packet += 8;
    while (*text) {
        if (*text != ' ') {
            if (*text == '\n') {
                x = 0;
                if (origin)
                    x = g_dbg_line_start_x;
                y += g_dbg_cell_h;
                goto next;
            } else if (*text == '\r') {
                x = 0;
                if (origin)
                    x = g_dbg_line_start_x;
                goto next;
            } else {
                packet = dbg_emit_glyph_quad(x, y, *text, packet);
            }
        }
        x += g_dbg_cell_w;
    next:
        text++;
    }
    g_dbg_cursor_x = x;
    g_dbg_cursor_y = y;
    RENDER_COUNTERS[slot] =
        (RENDER_COUNTERS[slot] & 0xfc000000) | ((unsigned int)packet & 0x03ffffff);
}

void dbg_set_cursor_cell(int column, int row)
{
    g_dbg_line_start_x = g_dbg_cursor_x = g_dbg_cell_w * column;
    g_dbg_cursor_y = g_dbg_cell_h * row;
}

void dbg_set_text_color(int color)
{
    g_dbg_text_color = color;
}

int dbg_printf(const char *format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    vsprintf(g_dbg_vsprintf_buf, format, arguments);
    dbg_print_string((signed char *)g_dbg_vsprintf_buf);
    return 0;
}
