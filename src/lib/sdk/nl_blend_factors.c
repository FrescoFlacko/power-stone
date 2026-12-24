/* @unit 0c0dcdb0-0c0dce00 @fill 00:NOP -align16 */
typedef struct {
    float x, y, z;
} Vec3;
extern Vec3 nl_color_scale;
extern Vec3 nl_color_scale_secondary;
extern unsigned int g_nl_color_clamp_bits;

void nl_set_color_scale(float x, float y, float z)
{
    nl_color_scale.x = x;
    nl_color_scale.y = y;
    nl_color_scale.z = z;
}

void nl_set_color_scale_secondary(float x, float y, float z)
{
    nl_color_scale_secondary.x = x;
    nl_color_scale_secondary.y = y;
    nl_color_scale_secondary.z = z;
}

/* Both PVR blend factors inverted and packed for the TSP instruction word. */
void nl_set_blend_factors_inverted(unsigned int source, unsigned int destination)
{
    g_nl_color_clamp_bits = ((~source & 7) << 5) + ((~destination & 7) << 2);
}
