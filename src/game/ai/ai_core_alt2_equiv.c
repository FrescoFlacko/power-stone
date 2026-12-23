/* CPU fighter AI: slot helpers, debug overlay, script runner/selector, ai_think, first opcode handlers (0c04bfd0-0c04e94c) */

struct pos_x_float {
    char pad[0x20];
    float value;
};
struct pos_y_float {
    char pad[0x24];
    float value;
};
struct fld26_ushort {
    char pad[0x26];
    unsigned short value;
};
struct pos_z_float {
    char pad[0x28];
    float value;
};
struct fld38_short {
    char pad[0x38];
    short value;
};
struct fld38_ushort {
    char pad[0x38];
    unsigned short value;
};
struct fld3A_short {
    char pad[0x3A];
    short value;
};
struct fld3A_ushort {
    char pad[0x3A];
    unsigned short value;
};
struct fld3C_short {
    char pad[0x3C];
    short value;
};
struct fld3C_ushort {
    char pad[0x3C];
    unsigned short value;
};
struct fld3E_short {
    char pad[0x3E];
    short value;
};
struct fld3E_ushort {
    char pad[0x3E];
    unsigned short value;
};
struct fld40_short {
    char pad[0x40];
    short value;
};
struct fld40_ushort {
    char pad[0x40];
    unsigned short value;
};
struct fld42_short {
    char pad[0x42];
    short value;
};
struct fld42_ushort {
    char pad[0x42];
    unsigned short value;
};
struct fld44_short {
    char pad[0x44];
    short value;
};
struct fld44_ushort {
    char pad[0x44];
    unsigned short value;
};
struct fld46_short {
    char pad[0x46];
    short value;
};
struct fld46_ushort {
    char pad[0x46];
    unsigned short value;
};
struct fld48_short {
    char pad[0x48];
    short value;
};
struct fld48_ushort {
    char pad[0x48];
    unsigned short value;
};
struct fld4A_short {
    char pad[0x4A];
    short value;
};
struct fld4A_ushort {
    char pad[0x4A];
    unsigned short value;
};
struct fld50_float {
    char pad[0x50];
    float value;
};
struct fld58_float {
    char pad[0x58];
    float value;
};
struct fld5C_short {
    char pad[0x5C];
    short value;
};
struct fld5C_ushort {
    char pad[0x5C];
    unsigned short value;
};
struct fld60_float {
    char pad[0x60];
    float value;
};
struct fld64_float {
    char pad[0x64];
    float value;
};
struct fld68_float {
    char pad[0x68];
    float value;
};
struct fld6C_uint {
    char pad[0x6C];
    unsigned int value;
};
struct fld70_ushort {
    char pad[0x70];
    unsigned short value;
};
float hit_get_volume_top(int, int);
int ai_calc_angle_to_target(int);
int ai_calc_gap_to_target(int);
int ai_calc_dist_to_saved_pos(int);
int ai_get_linked_obj_if_kind2(int);
int ai_get_linked_obj_if_kind6(int);
int ai_find_contact_obj_kind7(int, int, int, int);
int ai_find_contact_obj_kind8_16(int);
int ai_find_contact_obj_kind12(int);
int ai_find_incoming_threat(void);
int ai_get_blocking_contact_side(int);
int ai_push_state(void);
int ai_nop(void);
int ai_clear_op_state(void);
int ai_select_script(int, int, int);
int pl_is_in_air_hit_reaction(int);
float math_rand_float(void);

int ai_think(int player)
{
    int stack_args[4];

    register int tail_arg1;
    register int tail_arg2;
    register int tail_arg3;
    int bit_mask;
    register float ftmp0;
    register int fpul_val;
    register int reg0;
    register int reg1;
    register int reg2;
    register int reg3;
    register int reg4;
    register int reg5;
    register int reg6;
    register int reg7;
    register int reg8;
    register float freg0;
    register float freg1;
    register float freg2;
    register float freg3;
    reg6 = player;
    reg7 = *(signed char *)0xC7F3050;
    reg8 = (0x254);
    reg0 = (0x0);
    reg4 = (0x1);
    reg1 = (reg6);
    reg2 = (0xC366F40);
    reg3 = (0xC3673EE);
    reg6 = (reg7);
    bit_mask = (0x10);
    reg5 = (0x258);
    if (((unsigned short)((
             ((struct fld4A_short *)((
                  (short)((short)(unsigned char)(*(signed char *)0xC3673EE) * (short)0x254) +
                  0xC366F40)))
                 ->value)) == (signed char)reg7))
        goto L_C04D038;
    (((struct fld4A_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)reg8) + reg2)))
         ->value) = (signed char)reg6;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)reg8) + reg2) +
        0x14)) = reg5;
    (((struct fld38_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)reg8) + reg2)))
         ->value) = reg0;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)reg8) + reg2) +
        0x8)) = reg4;
L_C04D038:;
    reg8 = (0x71F3);
    reg7 = (0x254);
    if (((unsigned short)((
             ((struct fld44_short *)((
                  (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) +
                  reg2)))
                 ->value)) == (*(signed char *)((reg1 + 0x71F3)))))
        goto L_C04D09A;
    (((struct fld44_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)reg7) + reg2)))
         ->value) = (*(signed char *)((reg1 + reg8)));
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)reg7) + reg2) +
        0x14)) = reg5;
    (((struct fld38_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)reg7) + reg2)))
         ->value) = reg0;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)reg7) + reg2) +
        0x8)) = reg4;
L_C04D09A:;
    reg8 = (0x71F3);
    reg7 = (0x254);
    if (((unsigned short)((
             ((struct fld46_short *)((
                  (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) +
                  reg2)))
                 ->value)) == (*(signed char *)(((*(int *)((reg1 + 0x1C))) + 0x71F3)))))
        goto L_C04D100;
    (((struct fld46_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)reg7) + reg2)))
         ->value) = (*(signed char *)(((*(int *)((reg1 + 0x1C))) + reg8)));
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)reg7) + reg2) +
        0x14)) = reg5;
    (((struct fld38_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)reg7) + reg2)))
         ->value) = reg0;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)reg7) + reg2) +
        0x8)) = reg4;
L_C04D100:;
    reg8 = (0x71BA);
    reg7 = (0x254);
    if (((unsigned short)((
             ((struct fld48_short *)((
                  (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) +
                  reg2)))
                 ->value)) == (*(signed char *)((reg1 + 0x71BA)))))
        goto L_C04D182;
    (((struct fld48_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)reg7) + reg2)))
         ->value) = (*(signed char *)((reg1 + reg8)));
    reg6 = ((((*(signed char *)((reg1 + 0x71BA))) == 27)));
    if ((!reg6))
        goto L_C04D182;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)reg7) + reg2) +
        0x14)) = reg5;
    (((struct fld38_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)reg7) + reg2)))
         ->value) = reg0;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)reg7) + reg2) +
        0x8)) = reg4;
L_C04D182:;
    reg6 = *(signed char *)((reg3 + 0x0));
    reg8 = *(short *)((((short)((short)(unsigned char)reg6 * (short)0x254) + reg2) + 0x14));
    *(unsigned short *)((((short)((short)(unsigned char)reg6 * (short)0x254) + reg2) + 0x14)) =
        (reg8 - 1);
    reg7 = (0x254);
    reg6 = (reg1);
    if (((unsigned short)(reg8 - 1) != 0))
        goto L_C04D1D2;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)reg7) + reg2) +
        0x14)) = reg5;
    (((struct fld38_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)reg7) + reg2)))
         ->value) = reg0;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)reg7) + reg2) +
        0x8)) = reg4;
L_C04D1D2:;
    reg6 = (int)(unsigned short)(ai_calc_dist_to_saved_pos(reg6)) >= (int)0x5;
    if (reg6)
        goto L_C04D214;
    reg7 = *(signed char *)((reg1 + 0x71BA));
    reg6 = (reg7);
    if ((reg7 == 2))
        goto L_C04D1F2;
    if ((reg6 != 31))
        goto L_C04D214;
L_C04D1F2:;
    reg6 = *(signed char *)((reg3 + 0x0));
    (((struct fld5C_ushort *)(((short)((short)(unsigned char)reg6 * (short)0x254) + reg2)))
         ->value) =
        (((((struct fld5C_short *)(((short)((short)(unsigned char)reg6 * (short)0x254) + reg2)))
               ->value)) +
         0x1);
L_C04D226:;
    (((struct fld50_float *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = ((((struct pos_x_float *)(reg1))->value));
    (((struct fld58_float *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = ((((struct pos_z_float *)(reg1))->value));
    reg7 = *(signed char *)((reg3 + 0x0));
    reg6 = (((short)((short)(unsigned char)reg7 * (short)0x254) + reg2));
    if (!((((unsigned short)(*(
                short *)((((short)((short)(unsigned char)reg7 * (short)0x254) + reg2) + 0x8))) &
            0x1000) != 0)))
        goto L_C04D362;
    if (((int)(unsigned short)(*(short *)((reg6 + 0x6))) >= (int)0x1000))
        goto L_C04D362;
    reg7 = *(signed char *)((reg1 + 0x71BA));
    reg6 = (reg7);
    if ((reg7 == 34))
        goto L_C04D296;
    if ((reg6 == 26))
        goto L_C04D296;
    if ((reg6 == 36))
        goto L_C04D296;
    if ((reg6 != 39))
        goto L_C04D2DA;
    goto L_C04D296;
L_C04D362:;
    reg8 = *(signed char *)((reg3 + 0x0));
    reg7 = (0x800);
    reg6 = (((short)((short)(unsigned char)reg8 * (short)0x254) + reg2));
    freg0 = (255.0f);
    if (!((((unsigned short)(*(
                short *)((((short)((short)(unsigned char)reg8 * (short)0x254) + reg2) + 0x8))) &
            0x800) != 0)))
        goto L_C04D4F6;
    if (((int)(unsigned short)(*(short *)((reg6 + 0x6))) < (int)reg7))
        goto L_C04D38E;
    goto L_C04D4F6;
L_C04D4F6:;
    reg8 = *(signed char *)((reg3 + 0x0));
    reg7 = (0x400);
    reg6 = (((short)((short)(unsigned char)reg8 * (short)0x254) + reg2));
    if (!((((unsigned short)(*(
                short *)((((short)((short)(unsigned char)reg8 * (short)0x254) + reg2) + 0x8))) &
            0x400) != 0)))
        goto L_C04D720;
    if (((int)(unsigned short)(*(short *)((reg6 + 0x6))) < (int)reg7))
        goto L_C04D51E;
    goto L_C04D720;
L_C04D720:;
    reg8 = *(signed char *)((reg3 + 0x0));
    reg7 = (0x200);
    reg6 = (((short)((short)(unsigned char)reg8 * (short)0x254) + reg2));
    if ((((unsigned short)(*(
              short *)((((short)((short)(unsigned char)reg8 * (short)0x254) + reg2) + 0x8))) &
          0x200) == 0))
        goto L_C04D7EC;
    if (((int)(unsigned short)(*(short *)((reg6 + 0x6))) >= (int)reg7))
        goto L_C04D7EC;
    reg7 = *(signed char *)((reg1 + 0x71BA));
    reg6 = (reg7);
    if ((reg7 == 15))
        goto L_C04D752;
    if (!((reg6 != 16)))
        goto L_C04D752;
    if (((*(signed char *)((reg1 + 0x71BA))) != 13))
        goto L_C04D7EC;
    ai_push_state();
    (((struct fld38_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = reg4;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x6)) = 0x200;
    *(unsigned char *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x4)) = 0x91;
    ai_nop();
    ai_clear_op_state();
    tail_arg1 = 12;
    tail_arg2 = 1;
    goto L_C04DDC0;
L_C04D752:;
    ai_push_state();
    (((struct fld38_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = reg4;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x6)) = 0x200;
    *(unsigned char *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x4)) = 0x90;
    ai_nop();
    tail_arg1 = 12;
    tail_arg2 = 0;
    ai_clear_op_state();
L_C04DEC0:;
    return ai_select_script(reg1, tail_arg1, tail_arg2);
L_C04DDC0:;
    return ai_select_script(reg1, tail_arg1, tail_arg2);
L_C04D7EC:;
    reg8 = *(signed char *)((reg3 + 0x0));
    reg7 = (0x100);
    reg6 = (((short)((short)(unsigned char)reg8 * (short)0x254) + reg2));
    if ((((unsigned short)(*(
              short *)((((short)((short)(unsigned char)reg8 * (short)0x254) + reg2) + 0x8))) &
          0x100) == 0))
        goto L_C04D858;
    if (((int)(unsigned short)(*(short *)((reg6 + 0x6))) >= (int)reg7))
        goto L_C04D858;
    reg6 = (ai_find_incoming_threat()) == 0;
    if (reg6)
        goto L_C04D858;
    ai_push_state();
    (((struct fld38_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = reg4;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x6)) = 0x100;
    *(unsigned char *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x4)) = 0x90;
    ai_nop();
    ai_clear_op_state();
    tail_arg1 = 9;
    tail_arg2 = 0;
    goto L_C04DEC0;
L_C04D858:;
    reg7 = *(signed char *)((reg3 + 0x0));
    reg6 = (((short)((short)(unsigned char)reg7 * (short)0x254) + reg2));
    if ((((unsigned short)(*(
              short *)((((short)((short)(unsigned char)reg7 * (short)0x254) + reg2) + 0x8))) &
          128) == 0))
        goto L_C04D8DA;
    if (((int)(unsigned short)(*(short *)((reg6 + 0x6))) >= (int)0x80))
        goto L_C04D8DA;
    reg7 = *(signed char *)(((*(int *)((reg1 + 0x1C))) + 0x71BA));
    reg6 = (reg7);
    if ((reg7 == 36))
        goto L_C04D88E;
    if ((reg6 != 34))
        goto L_C04D8DA;
L_C04D88E:;
    ai_push_state();
    (((struct fld38_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = reg4;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x6)) = 0x80;
    *(unsigned char *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x4)) = 0x70;
    ai_nop();
    ai_clear_op_state();
    tail_arg1 = 7;
    tail_arg2 = 0;
    goto L_C04DEC0;
L_C04D8DA:;
    reg7 = *(signed char *)((reg3 + 0x0));
    reg6 = (((short)((short)(unsigned char)reg7 * (short)0x254) + reg2));
    if ((((unsigned short)(*(
              short *)((((short)((short)(unsigned char)reg7 * (short)0x254) + reg2) + 0x8))) &
          64) == 0))
        goto L_C04D978;
    if (((int)(unsigned short)(*(short *)((reg6 + 0x6))) >= (int)0x40))
        goto L_C04D978;
    if (((int)(unsigned short)((
             ((struct fld5C_short *)((
                  (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) +
                  reg2)))
                 ->value)) <= (int)0x3C))
        goto L_C04D978;
    if (((*(signed char *)((reg1 + 0x71BA))) == 2))
        goto L_C04D924;
    if (((*(signed char *)((reg1 + 0x71BA))) != 31))
        goto L_C04D978;
L_C04D924:;
    ai_push_state();
    (((struct fld5C_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = reg0;
    (((struct fld38_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = reg4;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x6)) = 0x40;
    *(unsigned char *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x4)) = 0x60;
    ai_nop();
    ai_clear_op_state();
    tail_arg1 = 6;
    tail_arg2 = 0;
    goto L_C04DEC0;
L_C04D978:;
    reg7 = *(signed char *)((reg3 + 0x0));
    reg6 = (((short)((short)(unsigned char)reg7 * (short)0x254) + reg2));
    if ((((unsigned short)(*(
              short *)((((short)((short)(unsigned char)reg7 * (short)0x254) + reg2) + 0x8))) &
          32) == 0))
        goto L_C04D9EA;
    if (((int)(unsigned short)(*(short *)((reg6 + 0x6))) >= (int)0x20))
        goto L_C04D9EA;
    if (((*(signed char *)((0x71BA + (*(int *)((reg1 + 0x1C)))))) != 15))
        goto L_C04D9EA;
    ai_push_state();
    (((struct fld38_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = reg4;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x6)) = 0x20;
    *(unsigned char *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x4)) = 0x40;
    ai_nop();
    ai_clear_op_state();
    tail_arg1 = 14;
    tail_arg2 = 0;
    goto L_C04DDC0;
L_C04D9EA:;
    reg7 = *(signed char *)((reg3 + 0x0));
    reg6 = (((short)((short)(unsigned char)reg7 * (short)0x254) + reg2));
    if ((((unsigned short)(*(
              short *)((((short)((short)(unsigned char)reg7 * (short)0x254) + reg2) + 0x8))) &
          bit_mask) == 0))
        goto L_C04DAE0;
    if (((int)(unsigned short)(*(short *)((reg6 + 0x6))) >= (int)bit_mask))
        goto L_C04DAE0;
    reg8 = (0x100);
    reg7 = (0x254);
    if (((unsigned short)((
             ((struct fld42_short *)((
                  (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) +
                  reg2)))
                 ->value)) == (*(signed char *)(((*(int *)((reg1 + 0x1C))) + 0x100)))))
        goto L_C04DAE0;
    (((struct fld42_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)reg7) + reg2)))
         ->value) = (*(signed char *)(((*(int *)((reg1 + 0x1C))) + reg8)));
    if (((*(signed char *)(((*(int *)((reg1 + 0x1C))) + 0x100))) == 0))
        goto L_C04DAE0;
    freg3 = math_rand_float();
    freg1 = (2.14748365e+09f);
    freg2 = ((freg3 * freg0));
    fpul_val = (0x4F000000);
    if ((2.14748365e+09f > (freg3 * freg0)))
        goto L_C04DA5C;
    freg2 = ((freg2 - (freg1 + freg1)));
L_C04DA5C:;
    reg6 = ((unsigned int)(int)freg2 % 100u) >= (unsigned int)0x64;
    if (reg6)
        goto L_C04DAE0;
    ai_push_state();
    (((struct fld38_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = reg4;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x6)) = bit_mask;
    *(unsigned char *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x4)) = 0x50;
    ai_nop();
    ai_clear_op_state();
    reg0 = *(int *)((reg1 + 0x1C));
    *(unsigned int *)(((int)stack_args + 4)) = reg0;
    reg0 = *(int *)((0xC32D6D0 + ((*(signed char *)((reg0 + 0x4))) << 2)));
    *(unsigned int *)(((int)stack_args + 8)) = reg0;
    tail_arg2 = *(signed char *)((
        (unsigned char)(*(signed char *)(((*(int *)(((int)stack_args + 4))) + 0x100))) + reg0));
    tail_arg1 = 5;
    goto L_C04DDC0;
L_C04DAE0:;
    reg7 = *(signed char *)((reg3 + 0x0));
    reg6 = (((short)((short)(unsigned char)reg7 * (short)0x254) + reg2));
    if ((((unsigned short)(*(
              short *)((((short)((short)(unsigned char)reg7 * (short)0x254) + reg2) + 0x8))) &
          8) == 0))
        goto L_C04DB9C;
    if (((int)(unsigned short)(*(short *)((reg6 + 0x6))) >= (int)0x8))
        goto L_C04DB9C;
    reg6 = (int)(unsigned short)(ai_calc_gap_to_target(reg1)) >= (int)0x12C;
    if (reg6)
        goto L_C04DB9C;
    freg0 = (((struct pos_y_float *)(reg1))->value);
    freg1 = (((struct pos_y_float *)((*(int *)((reg1 + 0x1C)))))->value);
    fpul_val = ((int)((freg1 - freg0) + 100.0f));
    if (((int)(unsigned short)(int)((freg1 - freg0) + 100.0f) >= (int)0xC8))
        goto L_C04DB9C;
    reg6 = (int)(ai_calc_angle_to_target(reg1)) >= (int)0x2000;
    if (reg6)
        goto L_C04DB9C;
    if (((*(signed char *)((0x71BA + (*(int *)((reg1 + 0x1C)))))) == 15))
        goto L_C04DB9C;
    ai_push_state();
    (((struct fld38_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = reg4;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x6)) = 0x8;
    *(unsigned char *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x4)) = 0x40;
    ai_nop();
    ai_clear_op_state();
    tail_arg1 = 4;
    tail_arg2 = 0;
    goto L_C04DDC0;
L_C04DB9C:;
    reg7 = *(signed char *)((reg3 + 0x0));
    reg6 = (((short)((short)(unsigned char)reg7 * (short)0x254) + reg2));
    if ((((unsigned short)(*(
              short *)((((short)((short)(unsigned char)reg7 * (short)0x254) + reg2) + 0x8))) &
          4) == 0))
        goto L_C04DC7A;
    if (((int)(unsigned short)(*(short *)((reg6 + 0x6))) >= (int)0x4))
        goto L_C04DC7A;
    reg6 = (int)(unsigned short)(ai_calc_gap_to_target(reg1)) >= (int)0x12C;
    if (reg6)
        goto L_C04DC68;
    freg0 = (((struct pos_y_float *)(reg1))->value);
    freg1 = (((struct pos_y_float *)((*(int *)((reg1 + 0x1C)))))->value);
    fpul_val = ((int)((freg1 - freg0) + 100.0f));
    if (((int)(unsigned short)(int)((freg1 - freg0) + 100.0f) >= (int)0xC8))
        goto L_C04DC68;
    if (((*(signed char *)((0x71BA + (*(int *)((reg1 + 0x1C)))))) == 15))
        goto L_C04DC68;
    reg6 = (0x254);
    if ((((((struct fld40_short *)((
                (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) +
                reg2)))
               ->value)) != 0))
        goto L_C04DC7A;
    (((struct fld40_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)reg6) + reg2)))
         ->value) = reg4;
    ai_push_state();
    (((struct fld38_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = reg4;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x6)) = 0x4;
    *(unsigned char *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x4)) = 0x41;
    ai_nop();
    ai_clear_op_state();
    tail_arg1 = 4;
    tail_arg2 = 1;
    goto L_C04DDC0;
L_C04DC7A:;
    reg7 = *(signed char *)((reg3 + 0x0));
    reg6 = (((short)((short)(unsigned char)reg7 * (short)0x254) + reg2));
    if (!((((unsigned short)(*(
                short *)((((short)((short)(unsigned char)reg7 * (short)0x254) + reg2) + 0x8))) &
            2) != 0)))
        goto L_C04DEF0;
    if (((int)(unsigned short)(*(short *)((reg6 + 0x6))) < (int)0x2))
        goto L_C04DCA2;
    goto L_C04DEF0;
L_C04DEF0:;
    reg8 = (0x38);
    reg7 = (0x254);
    if ((((((struct fld38_short *)((
                (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) +
                reg2)))
               ->value)) != 0))
        goto L_C04DFC4;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)reg7) + reg2) +
        reg8)) = reg4;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)reg7) + reg2) +
        0x6)) = reg4;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)reg7) + reg2) +
        0x8)) = 0xFFFE;
    *(unsigned char *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)reg7) + reg2) +
        0x4)) = bit_mask;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)reg7) + reg2) +
        0x14)) = reg5;
    (((struct fld70_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)reg7) + reg2)))
         ->value) = reg0;
    ai_clear_op_state();
    ai_select_script(reg1, 0x1, 0x0);
    if (((*(signed char *)((reg1 + 0x7236))) != 0))
        goto L_C04DF9A;
    reg1 = *(signed char *)((reg3 + 0x0));
    *(unsigned short *)((((short)((short)(unsigned char)reg1 * (short)0x254) + reg2) + 0x8)) =
        ((*(short *)((((short)((short)(unsigned char)reg1 * (short)0x254) + reg2) + 0x8))) | 0x2);
L_C04DFB0:;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x18)) = reg0;
    reg8 = (reg0);
L_C04DFC4:;
    return reg8;
L_C04DF9A:;
    reg1 = *(signed char *)((reg3 + 0x0));
    *(unsigned short *)((((short)((short)(unsigned char)reg1 * (short)0x254) + reg2) + 0x8)) =
        ((*(short *)((((short)((short)(unsigned char)reg1 * (short)0x254) + reg2) + 0x8))) &
         0xFFFD);
    goto L_C04DFB0;
L_C04DCA2:;
    reg6 = ai_get_linked_obj_if_kind6(reg1);
    *(unsigned int *)(((int)stack_args + 4)) = reg6;
    reg7 = (0x254);
    if (((*(int *)((
             ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) +
              reg2) +
             0x30))) == reg6))
        goto L_C04DD34;
    *(unsigned int *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)reg7) + reg2) +
        0x30)) = (*(int *)(((int)stack_args + 4)));
    if (((*(int *)(((int)stack_args + 4))) == 0))
        goto L_C04DD34;
    ai_push_state();
    (((struct fld38_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = reg4;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x6)) = 0x2;
    *(unsigned char *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x4)) = 0x31;
    (((struct fld26_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = (*(signed char *)(((*(int *)(((int)stack_args + 4))) + 0x4)));
    ai_nop();
    ai_clear_op_state();
    tail_arg1 = 3;
    tail_arg2 = 1;
    goto L_C04DEC0;
L_C04DD34:;
    reg7 = *(signed char *)((reg3 + 0x0));
    reg6 = (((short)((short)(unsigned char)reg7 * (short)0x254) + reg2));
    if ((((unsigned short)(*(
              short *)((((short)((short)(unsigned char)reg7 * (short)0x254) + reg2) + 0x8))) &
          2) != 0))
        goto L_C04DD4E;
    goto L_C04DEF0;
L_C04DD4E:;
    if (((int)(unsigned short)(*(short *)((reg6 + 0x6))) < (int)0x2))
        goto L_C04DD5C;
    goto L_C04DEF0;
L_C04DD5C:;
    reg6 = ai_get_linked_obj_if_kind2(reg1);
    *(unsigned int *)(((int)stack_args + 4)) = reg6;
    if ((reg6 == 0))
        goto L_C04DDE8;
    ai_push_state();
    (((struct fld38_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = reg4;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x6)) = 0x2;
    *(unsigned char *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x4)) = 0x30;
    (((struct fld26_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = (*(signed char *)(((*(int *)(((int)stack_args + 4))) + 0x4)));
    ai_nop();
    ai_clear_op_state();
    tail_arg1 = 3;
    tail_arg2 = 0;
    goto L_C04DDC0;
L_C04DDE8:;
    reg7 = *(signed char *)((reg3 + 0x0));
    reg6 = (((short)((short)(unsigned char)reg7 * (short)0x254) + reg2));
    if ((((unsigned short)(*(
              short *)((((short)((short)(unsigned char)reg7 * (short)0x254) + reg2) + 0x8))) &
          2) == 0))
        goto L_C04DEF0;
    if (((int)(unsigned short)(*(short *)((reg6 + 0x6))) >= (int)0x2))
        goto L_C04DEF0;
    reg6 = ai_find_contact_obj_kind7(reg1, tail_arg1, tail_arg2, tail_arg3);
    *(unsigned int *)(((int)stack_args + 4)) = reg6;
    if ((reg6 == 0))
        goto L_C04DEF0;
    ai_push_state();
    (((struct fld38_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = reg4;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x6)) = 0x2;
    *(unsigned char *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x4)) = 0x32;
    (((struct fld26_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = (*(signed char *)(((*(int *)(((int)stack_args + 4))) + 0x4)));
    (((struct fld6C_uint *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = (*(int *)(((int)stack_args + 4)));
    (((struct fld60_float *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = ((((struct pos_x_float *)((*(int *)(((int)stack_args + 4)))))->value));
    (((struct fld64_float *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = ((((struct pos_y_float *)((*(int *)(((int)stack_args + 4)))))->value));
    (((struct fld68_float *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = ((((struct pos_z_float *)((*(int *)(((int)stack_args + 4)))))->value));
    ai_clear_op_state();
    tail_arg1 = 3;
    tail_arg2 = 2;
    goto L_C04DEC0;
L_C04DC68:;
    (((struct fld40_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = reg0;
    goto L_C04DC7A;
L_C04D51E:;
    reg7 = *(signed char *)((reg1 + 0x71BA));
    reg6 = (reg7);
    if ((reg7 == 0))
        goto L_C04D542;
    if ((reg6 == 2))
        goto L_C04D542;
    if ((reg6 == 31))
        goto L_C04D542;
    if ((reg6 == 5))
        goto L_C04D542;
    goto L_C04D720;
L_C04D542:;
    *(unsigned short *)(((int)stack_args + 4)) = reg0;
    freg1 = (60.0f);
L_C04D5C4:;
    if (((int)(unsigned short)(*(short *)(((int)stack_args + 4))) <
         (int)(*(signed char *)((reg1 + 0x2D8)))))
        goto L_C04D56C;
    reg7 = ai_find_contact_obj_kind8_16(reg1);
    reg6 = (reg7);
    if ((reg7 == 0))
        goto L_C04D63C;
    if ((((((struct pos_y_float *)(reg1))->value)) > ((((struct pos_y_float *)(reg6))->value))))
        goto L_C04D63C;
L_C04D5E4:;
    ai_push_state();
    (((struct fld38_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = reg4;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x6)) = 0x400;
    *(unsigned char *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x4)) = reg0;
    ai_nop();
    ai_clear_op_state();
    tail_arg2 = 0;
L_C04D70A:;
    tail_arg1 = 10;
    goto L_C04DDC0;
L_C04D63C:;
    reg6 = ai_find_contact_obj_kind12(reg1);
    *(unsigned int *)(((int)stack_args + 4)) = reg6;
    if ((reg6 == 0))
        goto L_C04D720;
    if ((((((struct pos_y_float *)(reg1))->value)) >
         ((((struct pos_y_float *)((*(int *)(((int)stack_args + 4)))))->value))))
        goto L_C04D720;
    reg6 = (int)(unsigned short)(ai_calc_gap_to_target(reg1)) > (int)0x12C;
    if (reg6)
        goto L_C04D678;
    freg1 = (200.0f);
    if ((200.0f > ((((((struct pos_y_float *)((*(int *)((reg1 + 0x1C)))))->value)) -
                    ((((struct pos_y_float *)(reg1))->value))) +
                   100.0f)))
        goto L_C04D720;
L_C04D678:;
    ai_push_state();
    (((struct fld38_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = reg4;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x6)) = 0x400;
    *(unsigned char *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x4)) = reg4;
    (((struct fld6C_uint *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = (*(int *)(((int)stack_args + 4)));
    (((struct fld60_float *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = ((((struct pos_x_float *)((*(int *)(((int)stack_args + 4)))))->value));
    (((struct fld64_float *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = ((((struct pos_y_float *)((*(int *)(((int)stack_args + 4)))))->value));
    (((struct fld68_float *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = ((((struct pos_z_float *)((*(int *)(((int)stack_args + 4)))))->value));
    ai_clear_op_state();
    tail_arg2 = 1;
    goto L_C04D70A;
L_C04D56C:;
    reg7 = *(short *)(((int)stack_args + 4));
    *(unsigned int *)(((int)stack_args + 12)) = ((unsigned short)reg7 << 2);
    reg6 = *(short *)(((int)stack_args + 4));
    reg7 = *(int *)(((((unsigned short)reg7 << 2) + (0x2C0 + reg1)) + 0x0));
    *(unsigned int *)(((int)stack_args + 8)) = (unsigned short)reg6;
    reg6 = !((hit_get_volume_top((*(signed char *)((((unsigned short)reg6 + (0x2B8 + reg1)) + 0x0))),
                           reg7)) > (((((struct pos_y_float *)(reg1))->value)) + freg1));
    if (reg6)
        goto L_C04D5BE;
    reg6 = (((((struct pos_y_float *)(reg1))->value)) + 440.0f) >
           (hit_get_volume_top(
               (*(signed char *)((((0x2B8 + reg1) + (*(int *)(((int)stack_args + 8)))) + 0x0))),
               (*(int *)((((0x2C0 + reg1) + (*(int *)(((int)stack_args + 12)))) + 0x0)))));
    if (reg6)
        goto L_C04D5E4;
L_C04D5BE:;
    *(unsigned short *)(((int)stack_args + 4)) = ((*(short *)(((int)stack_args + 4))) + 0x1);
    goto L_C04D5C4;
L_C04D38E:;
    reg7 = (signed char)(pl_is_in_air_hit_reaction(reg1)) == 0;
    if (reg7)
        goto L_C04D420;
    if ((((((struct fld3A_short *)((
                (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) +
                reg2)))
               ->value)) != 0))
        goto L_C04D3E8;
    freg3 = math_rand_float();
    freg1 = (2.14748365e+09f);
    freg2 = ((freg3 * freg0));
    fpul_val = (0x4F000000);
    if ((2.14748365e+09f > (freg3 * freg0)))
        goto L_C04D3C8;
    freg2 = ((freg2 - (freg1 + freg1)));
L_C04D3C8:;
    reg7 = (int)((unsigned int)(int)freg2 % 100u);
    *(int *)((int)stack_args + 0) = reg7;
    if (((unsigned int)reg7 < (unsigned int)(unsigned short)(*(short *)((
                                  ((unsigned char)(*(signed char *)0xC7F305C) << 1) + 0xC32D768)))))
        goto L_C04D488;
L_C04D3E8:;
    (((struct fld3A_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = reg4;
L_C04D432:;
    if (((*(signed char *)((reg1 + 0x71BA))) != 29))
        goto L_C04D4E4;
    if ((((((struct fld3C_short *)((
                (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) +
                reg2)))
               ->value)) != 0))
        goto L_C04D4CE;
    freg3 = math_rand_float();
    freg1 = (2.14748365e+09f);
    freg2 = ((freg3 * freg0));
    fpul_val = (0x4F000000);
    if ((2.14748365e+09f > (freg3 * freg0)))
        goto L_C04D468;
    freg2 = ((freg2 - (freg1 + freg1)));
L_C04D468:;
    reg6 = (int)((unsigned int)(int)freg2 % 100u);
    *(int *)((int)stack_args + 0) = reg6;
    if (((unsigned int)reg6 >=
         (unsigned int)(unsigned short)(*(
             short *)((((unsigned char)(*(signed char *)0xC7F305C) << 1) + 0xC32D7A8)))))
        goto L_C04D4CE;
L_C04D488:;
    ai_push_state();
    (((struct fld38_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = reg4;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x6)) = 0x800;
    *(unsigned char *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x4)) = bit_mask;
    ai_nop();
    ai_clear_op_state();
    tail_arg1 = 11;
    tail_arg2 = 0;
    goto L_C04DEC0;
L_C04D4CE:;
    (((struct fld3C_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = reg4;
    goto L_C04D4F6;
L_C04D4E4:;
    (((struct fld3C_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = reg0;
    goto L_C04D4F6;
L_C04D420:;
    (((struct fld3A_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = reg0;
    goto L_C04D432;
L_C04D296:;
    ai_push_state();
    (((struct fld38_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = reg4;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x6)) = 0x1000;
    *(unsigned char *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x4)) = 0x30;
    ai_nop();
    ai_clear_op_state();
    tail_arg1 = 13;
    tail_arg2 = 0;
    goto L_C04DEC0;
L_C04D2DA:;
    reg6 = (ai_get_blocking_contact_side(reg1)) == 0;
    if (reg6)
        goto L_C04D350;
    reg8 = (0x3E);
    reg7 = (0x254);
    if ((((((struct fld3E_short *)((
                (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) +
                reg2)))
               ->value)) != 0))
        goto L_C04D362;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)reg7) + reg2) +
        reg8)) = reg4;
    ai_push_state();
    (((struct fld38_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = reg4;
    *(unsigned short *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x6)) = 0x1000;
    *(unsigned char *)((
        ((short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2) +
        0x4)) = 0x80;
    ai_nop();
    ai_clear_op_state();
    tail_arg1 = 8;
    tail_arg2 = 0;
    goto L_C04DEC0;
L_C04D350:;
    (((struct fld3E_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = reg0;
    goto L_C04D362;
L_C04D214:;
    (((struct fld5C_ushort *)((
          (short)((short)(unsigned char)(*(signed char *)((reg3 + 0x0))) * (short)0x254) + reg2)))
         ->value) = reg0;
    goto L_C04D226;
}
