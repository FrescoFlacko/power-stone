/*
 * Stand-in for SH4ZAM (https://github.com/gyrovorbis/sh4zam) in the host tests: the handful of names
 * dc/dc_sh4zam_glue.c uses, written from the SH-4 manual's definition of FTRV and of the back bank XMTRX.
 * The real library is SH-4 assembly; `make dc-check` compiles the glue against it.
 */
#ifndef HOST_SHZ_SH4ZAM_H
#define HOST_SHZ_SH4ZAM_H
#define SHZ_SH4 1
#define SHZ_BACKEND SHZ_SH4

typedef struct {
    float x, y, z, w;
} shz_vec4_t;

extern float host_xmtrx[16]; /* XF0..XF15 */

static inline shz_vec4_t shz_vec4_init(float x, float y, float z, float w)
{
    return (shz_vec4_t){x, y, z, w};
}

/* FTRV XMTRX,FVn: row i of the result is XF[i]*x + XF[i+4]*y + XF[i+8]*z + XF[i+12]*w. */
static inline shz_vec4_t shz_xmtrx_transform_vec4(shz_vec4_t v)
{
    float out[4];
    for (int i = 0; i < 4; i++)
        out[i] = host_xmtrx[i] * v.x + host_xmtrx[i + 4] * v.y + host_xmtrx[i + 8] * v.z + host_xmtrx[i + 12] * v.w;
    return (shz_vec4_t){out[0], out[1], out[2], out[3]};
}

static inline void shz_xmtrx_load_unaligned_4x4(const float *m)
{
    for (int i = 0; i < 16; i++)
        host_xmtrx[i] = m[i];
}

static inline void shz_xmtrx_store_unaligned_4x4(float *m)
{
    for (int i = 0; i < 16; i++)
        m[i] = host_xmtrx[i];
}
#endif
