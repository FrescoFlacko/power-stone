/* @unit 0c0eafe0-0c0eb0c0 @fill 00 -align16 */
/* Shared PVR polygon state: the two words the draw routines merge into each
   global parameter (TSP/ISP mode bits). Each setter replaces one field. */
typedef struct {
    unsigned int mode;
    unsigned int attributes;
} PolygonState;

extern PolygonState g_nl_material_pcw_bits;

void nl_material_set_mode_bits16(int value)
{
    g_nl_material_pcw_bits.mode &= 0xfffcffff;
    g_nl_material_pcw_bits.mode |= value << 16;
}

void nl_material_set_mode_bits6(int value)
{
    g_nl_material_pcw_bits.mode &= 0xffffff3f;
    g_nl_material_pcw_bits.mode |= value << 6;
}

void nl_material_set_attr_bit22(int value)
{
    g_nl_material_pcw_bits.attributes &= 0xff3fffff;
    g_nl_material_pcw_bits.attributes |= value << 22;
}

void nl_material_set_attr_bit21(int value)
{
    g_nl_material_pcw_bits.attributes &= 0xffdfffff;
    g_nl_material_pcw_bits.attributes |= value << 21;
}

void nl_material_set_attr_bits8(int value)
{
    g_nl_material_pcw_bits.attributes &= 0xfffff0ff;
    g_nl_material_pcw_bits.attributes |= value << 8;
}

void nl_material_set_mode_bit31(int enable)
{
    if (enable == 0) {
        g_nl_material_pcw_bits.mode &= 0x7fffffff;
    } else {
        g_nl_material_pcw_bits.mode |= 0x80000000;
    }
}
