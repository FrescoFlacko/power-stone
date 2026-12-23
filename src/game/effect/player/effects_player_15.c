/* player-bound effect objects (layer 1): spawn + update pairs for transform/power/hit effects (0c0bbaf8-0c0bc1ec) */

struct at_101_uchar {
    char p[0x101];
    unsigned char hit_a;
};
struct at_102_uchar {
    char p[0x102];
    unsigned char hit_b;
};
struct at_1c_float {
    char p[0x1C];
    float scale_x;
};
struct at_20_float {
    char p[0x20];
    float pos_x;
};
struct part_scale_y_float {
    char pad[0x20];
    float scale_y;
};
struct at_24_float {
    char p[0x24];
    float scale_z;
};
struct at_28_float {
    char p[0x28];
    float pos_z;
};
struct at_2e4_int {
    char p[0x2E4];
    int part_1;
};
struct at_50_float {
    char p[0x50];
    float scale_x;
};
struct at_54_float {
    char p[0x54];
    float scale_y;
};
struct at_58_float {
    char p[0x58];
    float scale_z;
};
struct at_f2_ushort {
    char p[0xF2];
    unsigned short count_c;
};
int obj_create(int, int, int);
int obj_part_set_model(int, int, int);
int obj_set_record_char(int, int);
float math_cos_angle16(int);
float math_sin_angle16(int);
int thunk_math_mat_get_translate(int, int);

int fx_spawn_jack_projectile_alt(int owner, int variant)
{
    int frame_buf[5];
    register int effect;
    register int result;
    register int char_id;
    register int variant_b;
    register int tbl_off;
    register float radius;
    register float cos_val;
    register float new_x;
    register float radius_b;
    register float sin_val;
    register float new_z;
    register int idx;
    register int char_id_b;
    register int idx_off;

    *(unsigned char *)(((int)frame_buf + 8)) = variant;
    effect = ((int (*)(int, int, int, int))obj_create)(0x1, 0x1, 0x3, 0x0);
    result = effect;
    if (effect != 0) {
        *(unsigned char *)((effect + 0x0)) = 0x1;
        *(unsigned char *)((effect + 0x1)) = 0x1;
        *(unsigned char *)((effect + 0x3)) = (*(signed char *)((owner + 0x3)));
        *(unsigned int *)((effect + 0x10)) = 0xC0BBD02;
        *(unsigned int *)((effect + 0x1C)) = owner;
        *(unsigned short *)((effect + 0x6)) = 0x1F;
        *(unsigned char *)((effect + 0x5)) = 0x19;
        *(unsigned int *)((effect + 0x2C)) = (*(int *)((owner + 0x2C)));
        *(unsigned int *)((effect + 0x30)) = (*(int *)((owner + 0x30)));
        *(unsigned int *)((effect + 0x34)) = (*(int *)((owner + 0x34)));
        (((struct at_50_float *)(effect))->scale_x) = 1.0f;
        (((struct at_54_float *)(effect))->scale_y) = 1.0f;
        (((struct at_58_float *)(effect))->scale_z) = 1.0f;
        char_id = *(signed char *)((owner + 0x3));
        *(unsigned int *)(((int)frame_buf + 4)) =
            ((unsigned short)((unsigned short)char_id * (unsigned short)0x72D0) + 0xC7E40C4);
        thunk_math_mat_get_translate(
            ((((unsigned short)((unsigned short)char_id * (unsigned short)0x72D0) + 0xC7E40C4) +
              0x300) +
             (short)((short)(*(signed char *)((
                         ((unsigned short)((unsigned short)char_id * (unsigned short)0x72D0) +
                          0xC7E40C4) +
                         0x71F1))) *
                     (short)0xDC0)),
            (effect + 0x20));
        *(int *)((int)frame_buf + 0) = (effect + 0x20);
        variant_b = *(signed char *)(((int)frame_buf + 8));
        *(unsigned int *)(((int)frame_buf + 4)) = ((unsigned char)variant_b << 2);
        *(unsigned int *)(((int)frame_buf + 16)) = (((unsigned char)variant_b << 2) + 0xC33C3F8);
        tbl_off = *(int *)(((int)frame_buf + 4));
        radius = *(float *)(((((unsigned char)variant_b << 2) + 0xC33C3F8) + 0x0));
        *(unsigned int *)(((int)frame_buf + 12)) = (tbl_off + 0xC33C438);
        cos_val = math_cos_angle16(
            ((int)(((*(float *)(((tbl_off + 0xC33C438) + 0x0))) * 65536.0f) / 360.0f) + 0x4000));
        new_x = ((((struct at_20_float *)(effect))->pos_x));
        new_x = new_x + cos_val * radius;
        (((struct at_20_float *)(effect))->pos_x) = new_x;
        *(int *)((int)frame_buf + 0) = (effect + 0x28);
        radius_b = *(float *)(((*(int *)(((int)frame_buf + 16))) + 0x0));
        sin_val = math_sin_angle16(
            ((int)(((*(float *)(((*(int *)(((int)frame_buf + 12))) + 0x0))) * 65536.0f) / 360.0f) +
             0x4000));
        new_z = ((((struct at_28_float *)(effect))->pos_z));
        new_z = new_z + sin_val * radius_b;
        (((struct at_28_float *)(effect))->pos_z) = new_z;
        (((struct at_f2_ushort *)(effect))->count_c) =
            (unsigned char)(*(signed char *)(((int)frame_buf + 8)));
        (((struct at_101_uchar *)(effect))->hit_a) = 0x1;
        (((struct at_102_uchar *)(effect))->hit_b) = 0x1;
        obj_set_record_char(effect, 0x78);
        idx = 0x0;
        for (;;) {
            char_id_b = *(signed char *)((owner + 0x3));
            obj_part_set_model(
                (*(int *)((((0x2E0 + effect) + (idx << 2)) + 0x0))),
                ((signed char)((((char_id_b << 1) + char_id_b) << 2) << 1) + 0xC6002D0),
                (idx + 0x2));
            *(unsigned char *)(((*(int *)((((0x2E0 + effect) + (idx << 2)) + 0x0))) + 0x0)) = 0x1;
            *(unsigned short *)(((*(int *)((((0x2E0 + effect) + (idx << 2)) + 0x0))) + 0x2)) = 0x1F;
            (((struct at_1c_float *)((*(int *)((((0x2E0 + effect) + (idx << 2)) + 0x0)))))
                 ->scale_x) = 1.0f;
            idx_off = (idx << 2);
            idx = (idx + 0x1);
            (((struct part_scale_y_float *)((*(int *)((((0x2E0 + effect) + idx_off) + 0x0)))))
                 ->scale_y) = 1.0f;
            (((struct at_24_float *)((*(int *)(((idx_off + (0x2E0 + effect)) + 0x0)))))
                 ->scale_z) = 2.0f;
            if ((int)idx >= (int)0x3) {
                break;
            }
        }
        *(unsigned char *)((((((struct at_2e4_int *)(effect))->part_1)) + 0x0)) = 0x0;
        result = 0x2E4;
    }
    return result;
}
