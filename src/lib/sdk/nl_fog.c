/* @unit 0c0e0790-0c0e0880 @fill 00 @shc 5.1r01 -align16 -macsave=1 */
/* NAOMI nl fog settings, passed on to Kamui */
typedef unsigned char u8;
typedef unsigned int u32;

typedef union {
    u32 word;
    struct {
        u8 blue, green, red, alpha;
    } byte;
} PackedColor;

extern int kmSetFogTableColor(PackedColor color);
extern int kmSetFogDensity(u32 density);
extern int kmSetFogTable(float *table);
void thunk_kmSetFogTable(float *table);

/* clear the fog table */
void gfx_clear_fog_table(void)
{
    float table[128];
    int i;

    for (i = 0; i < 128; i++) {
        table[i] = 0.0f;
    }
    thunk_kmSetFogTable(table);
}

void gfx_set_fog_color(int argb)
{
    PackedColor color;
    int alpha = argb >> 24;
    int red = argb >> 16;
    int green = argb >> 8;

    color.byte.alpha = alpha;
    color.byte.red = red;
    color.byte.green = green;
    color.byte.blue = argb;
    kmSetFogTableColor(color);
}

void gfx_set_fog_density(int density)
{
    kmSetFogDensity(density);
}

void thunk_kmSetFogTable(float *table)
{
    kmSetFogTable(table);
}

/* set the density from a float: an 8-bit mantissa and an exponent byte */
int gfx_set_fog_density_float(float density)
{
    int word = *(int *)&density;
    int exponent = (word >> 23) - 127;
    int mantissa = ((word >> 16) | 0x80) & 0xff;

    if (exponent < 0) {
        exponent = -exponent;
        mantissa >>= exponent;
        exponent = 0;
    }
    mantissa <<= 8;
    exponent = (u8)exponent;
    word = mantissa;
    word |= exponent;
    kmSetFogDensity(word);
    return word;
}
