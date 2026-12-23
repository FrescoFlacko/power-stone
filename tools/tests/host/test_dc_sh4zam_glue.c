/*
 * dc/dc_sh4zam_glue.c, the C behind SHC's ld_ext/ftrv/st_ext intrinsics: element order and aliasing.
 * Built against include/sh4zam/shz_sh4zam.h here, which models the SH-4's back bank.
 */
#include <string.h>
#include "check.h"

float host_xmtrx[16];
void dc_shz_ftrv(const float *in, float *out);
void dc_shz_ld_ext(const float *matrix);
void dc_shz_st_ext(float *matrix);

int main(void)
{
    /* the game's Mat4x4: row vectors, translation in the last row; v * M */
    static const float m[4][4] = {{2, 0, 0, 0}, {0, 3, 0, 0}, {1, 0, 4, 0}, {10, 20, 30, 1}};
    float back[17], v[4] = {1, 2, 3, 1}, out[4], want[4] = {0};
    int r, c;

    for (c = 0; c < 4; c++)
        for (r = 0; r < 4; r++)
            want[c] += v[r] * m[r][c];
    dc_shz_ld_ext(&m[0][0]);
    dc_shz_ftrv(v, out);
    CHECK(memcmp(out, want, sizeof out) == 0);
    CHECK(out[0] == 15 && out[1] == 26 && out[2] == 42 && out[3] == 1);
    dc_shz_ftrv(v, v); /* the game transforms vectors in place */
    CHECK(memcmp(v, want, sizeof v) == 0);
    back[16] = 77;
    dc_shz_st_ext(back); /* sixteen floats in memory order, and no more */
    CHECK(memcmp(back, m, sizeof m) == 0 && back[16] == 77);
    return check_report("dc_sh4zam_glue");
}
