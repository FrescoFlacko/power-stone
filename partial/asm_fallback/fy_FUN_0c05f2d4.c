/* INLINE-ASM: asm fallback: an ordinary compiled game function (a C form exists) whose original instructions are wrapped as inline assembly because the C was not written in this pass; calls out go through push/load/jsr sequences. */
#pragma inline_asm(fxslot_setup_scene_lights)
int fxslot_setup_scene_lights(void)
{
    MOV.L R14,@-R15
    MOV.L R13,@-R15
    MOV.L R12,@-R15
    MOV.L R11,@-R15
    MOV.L R10,@-R15
    MOV.L R9,@-R15
    MOV.L R8,@-R15
    FMOV.S FR15,@-R15
    STS.L PR,@-R15
    ADD #-16,R15
    MOV R4,R0
    NOP
    MOV.B R0,@(8,R15)
    MOV R5,R0
    NOP
    MOV.L L_0C05F390,R2
    MOV R15,R1
    MOV.L L_0C05F394,R3
    ADD #12,R1
    MOV.B R0,@(4,R15)
    JSR @R3
    MOV #4,R0
    NOP
    MOV.L R13,@-R15
    MOV.L P_0,R13
    JSR @R13
    MOV.L @R15+,R13
    NOP
    MOV.L L_0C05F39C,R0
    MOV #1,R12
    MOV.L L_0C05F398,R14
    MOV.L R0,@R15
    MOV.B @(8,R15),R0
    MOV.L L_0C05F3A0,R8
    MOV.W L_0C05F382,R10
    CMP/EQ #1,R0
    MOV.W L_0C05F380,R9
    MOV.W L_0C05F384,R11
    FLDI1 FR15
    BF/S S_1
    MOV #0,R13
    BRA L_0C05F32A
    NOP
S_1:
    CMP/EQ #2,R0
    BF S_2
    BRA L_0C05F3A4
    NOP
S_2:
    CMP/EQ #3,R0
    BF S_3
    BRA L_0C05F406
    NOP
S_3:
    BRA L_0C05F442
    NOP
L_0C05F32A:
    MOV.B @(4,R15),R0
    CMP/EQ #0,R0
    BF S_4
    BRA L_0C05F338
    NOP
S_4:
    CMP/EQ #1,R0
    BF S_5
    BRA L_0C05F338
    NOP
S_5:
    BRA L_0C05F338
    NOP
L_0C05F338:
    MOV.L @R15,R3
    MOV #3,R6
    MOV R11,R5
    MOV #0,R7
    MOV.L @R3,R2
    FMOV FR15,FR4
    MOV.L R2,@-R15
    MOV.L R8,@-R15
    MOV R7,R4
    MOV.L R13,@-R15
    MOV.L P_1,R13
    JSR @R13
    MOV.L @R15+,R13
    NOP
    MOV.W L_0C05F386,R0
    ADD R14,R9
    ADD R14,R10
    FMOV FR15,FR4
    MOV.B R13,@(R0,R14)
    MOV R11,R5
    MOV.W L_0C05F388,R0
    MOV #3,R6
    MOV #0,R7
    MOV.B R13,@(R0,R14)
    MOV.W L_0C05F38A,R0
    MOV.B R13,@(R0,R14)
    MOV.W L_0C05F38C,R0
    MOV.B R13,@(R0,R14)
    MOV.B R13,@R10
    MOV.B R13,@R9
    MOV.L @(8,R15),R3
    MOV.L @R3,R2
    MOV.L R2,@-R15
    MOV.L R8,@-R15
    MOV #5,R4
    MOV.L R13,@-R15
    MOV.L P_2,R13
    JSR @R13
    MOV.L @R15+,R13
    NOP
    ADD #16,R15
    MOV.W L_0C05F38E,R0
    BRA L_0C05F498
    MOV.B R12,@(R0,R14)
L_0C05F380:
    .DATA.W H'03F0
L_0C05F382:
    .DATA.W H'0360
L_0C05F384:
    .DATA.W H'0080
L_0C05F386:
    .DATA.W H'0090
L_0C05F388:
    .DATA.W H'0120
L_0C05F38A:
    .DATA.W H'01B0
L_0C05F38C:
    .DATA.W H'0240
L_0C05F38E:
    .DATA.W H'02D4
L_0C05F390:
    .DATA.W H'D948
    .DATA.W H'0C14
L_0C05F394:
    .DATA.W H'7140
    .DATA.W H'0C0E
L_0C05F398:
    .DATA.W H'3238
    .DATA.W H'0C7F
L_0C05F39C:
    .DATA.W H'6504
    .DATA.W H'0C33
L_0C05F3A0:
    .DATA.W H'D7D8
    .DATA.W H'0C14
L_0C05F3A4:
    MOV.B @(4,R15),R0
    MOV #0,R5
    MOV R0,R4
    MOV.L R13,@-R15
    MOV.L P_3,R13
    JSR @R13
    MOV.L @R15+,R13
    NOP
    MOV #0,R4
    MOV.L R13,@-R15
    MOV.L P_4,R13
    JSR @R13
    MOV.L @R15+,R13
    NOP
    MOV #1,R4
    MOV.L R13,@-R15
    MOV.L P_5,R13
    JSR @R13
    MOV.L @R15+,R13
    NOP
    MOV.L C_1,R3
    ADD R14,R9
    BRA J_1
    NOP
P_0:
    .DATA.W H'EEA0
    .DATA.W H'0C05
P_1:
    .DATA.W H'EF02
    .DATA.W H'0C05
P_2:
    .DATA.W H'EF02
    .DATA.W H'0C05
P_3:
    .DATA.W H'F0B8
    .DATA.W H'0C05
P_4:
    .DATA.W H'EF8C
    .DATA.W H'0C05
P_5:
    .DATA.W H'EF8C
    .DATA.W H'0C05
C_1:
    .DATA.W H'6510
    .DATA.W H'0C33
J_1:
    MOV.W C_2,R0
    ADD R14,R10
    MOV.L C_3,R1
    MOV #0,R7
    MOV.B R13,@(R0,R14)
    MOV R11,R5
    MOV.W C_4,R0
    MOV #3,R6
    FMOV FR15,FR4
    MOV.B R13,@(R0,R14)
    MOV.B R13,@R10
    MOV.B R13,@R9
    MOV.L @R3,R2
    MOV.L R2,@-R15
    MOV.L R1,@-R15
    MOV #5,R4
    MOV.L R13,@-R15
    MOV.L P_6,R13
    JSR @R13
    MOV.L @R15+,R13
    NOP
    ADD #8,R15
    MOV.W C_5,R0
    FLDI0 FR3
    MOV.B R12,@(R0,R14)
    MOV.B @(4,R15),R0
    MOV R0,R3
    SHLL R0
    ADD R3,R0
    MOV.L C_6,R3
    SHLL2 R0
    EXTU.B R0,R14
    ADD R3,R14
    FMOV.S @R14,FR2
    FCMP/GT FR2,FR3
    BF S_6
    BRA L_0C05F498
    NOP
S_6:
    MOV #4,R0
    MOV.L @(8,R14),R4
    FMOV.S @(R0,R14),FR5
    FMOV.S @R14,FR4
    MOV.L R13,@-R15
    MOV.L P_7,R13
    JSR @R13
    MOV.L @R15+,R13
    NOP
    BRA L_0C05F49C
    NOP
L_0C05F406:
    MOV.L @R15,R3
    MOV #3,R6
    MOV R11,R5
    MOV #0,R7
    MOV.L @R3,R2
    FMOV FR15,FR4
    MOV.L R2,@-R15
    MOV.L R8,@-R15
    MOV R7,R4
    MOV.L R13,@-R15
    MOV.L P_8,R13
    JSR @R13
    MOV.L @R15+,R13
    NOP
    MOV R12,R0
    NOP
    MOV.B R0,@(4,R14)
    ADD R14,R9
    MOV.W L_0C05F4B8,R0
    ADD R14,R10
    MOV.B R13,@(R0,R14)
    MOV.W L_0C05F4BA,R0
    MOV.B R13,@(R0,R14)
    MOV.W L_0C05F4B2,R0
    MOV.B R13,@(R0,R14)
    MOV.W L_0C05F4B4,R0
    MOV.B R13,@(R0,R14)
    MOV.B R13,@R10
    MOV.B R13,@R9
    MOV.L @(8,R15),R3
    MOV.L @R3,R2
    MOV.L R2,@-R15
    BRA L_0C05F484
    NOP
L_0C05F442:
    MOV.L L_0C05F4C0,R3
    MOV #3,R6
    MOV R11,R5
    MOV #0,R7
    MOV.L R3,@R15
    MOV.L @R3,R2
    FMOV FR15,FR4
    MOV.L R2,@-R15
    MOV.L R8,@-R15
    MOV R7,R4
    MOV.L R13,@-R15
    MOV.L P_9,R13
    JSR @R13
    MOV.L @R15+,R13
    NOP
    MOV R12,R0
    NOP
    MOV.B R0,@(4,R14)
    MOV #0,R4
    MOV.L R13,@-R15
    MOV.L P_10,R13
    JSR @R13
    MOV.L @R15+,R13
    NOP
    MOV.W L_0C05F4BC,R0
    MOV.B R12,@(R0,R14)
    MOV #1,R4
    MOV.L R13,@-R15
    MOV.L P_11,R13
    JSR @R13
    MOV.L @R15+,R13
    NOP
    MOV.W L_0C05F4BE,R0
    ADD R14,R9
    ADD R14,R10
    MOV.B R12,@(R0,R14)
    MOV.W L_0C05F4B2,R0
    MOV.B R13,@(R0,R14)
    MOV.W L_0C05F4B4,R0
    MOV.B R13,@(R0,R14)
    MOV.B R13,@R10
    MOV.B R13,@R9
    MOV.L @(8,R15),R3
    BRA J_2
    NOP
C_2:
    .DATA.W H'01B0
    .DATA.W H'0000
C_3:
    .DATA.W H'D7D8
    .DATA.W H'0C14
C_4:
    .DATA.W H'0240
    .DATA.W H'0000
P_6:
    .DATA.W H'EF02
    .DATA.W H'0C05
C_5:
    .DATA.W H'02D4
    .DATA.W H'0000
C_6:
    .DATA.W H'D894
    .DATA.W H'0C14
P_7:
    .DATA.W H'F20E
    .DATA.W H'0C05
P_8:
    .DATA.W H'EF02
    .DATA.W H'0C05
P_9:
    .DATA.W H'EF02
    .DATA.W H'0C05
P_10:
    .DATA.W H'EF8C
    .DATA.W H'0C05
P_11:
    .DATA.W H'EF8C
    .DATA.W H'0C05
J_2:
    MOV.L @R3,R2
    MOV.L R2,@-R15
L_0C05F484:
    MOV #3,R6
    MOV R11,R5
    MOV #0,R7
    MOV.L R8,@-R15
    FMOV FR15,FR4
    MOV #5,R4
    MOV.L R13,@-R15
    MOV.L P_12,R13
    JSR @R13
    MOV.L @R15+,R13
    NOP
    ADD #16,R15
    MOV.W L_0C05F4B6,R0
    MOV.B R12,@(R0,R14)
L_0C05F498:
    NOP
    MOV.L R13,@-R15
    MOV.L P_13,R13
    JSR @R13
    MOV.L @R15+,R13
    NOP
L_0C05F49C:
    ADD #16,R15
    LDS.L @R15+,PR
    FMOV.S @R15+,FR15
    MOV.L @R15+,R8
    MOV.L @R15+,R9
    MOV.L @R15+,R10
    MOV.L @R15+,R11
    MOV.L @R15+,R12
    MOV.L @R15+,R13
    RTS
    MOV.L @R15+,R14
L_0C05F4B2:
    .DATA.W H'01B0
L_0C05F4B4:
    .DATA.W H'0240
L_0C05F4B6:
    .DATA.W H'02D4
L_0C05F4B8:
    .DATA.W H'0090
L_0C05F4BA:
    .DATA.W H'0120
L_0C05F4BC:
    .DATA.W H'0094
L_0C05F4BE:
    .DATA.W H'0124
L_0C05F4C0:
    .DATA.W H'6510
    .DATA.W H'0C33
L_0C05F4C4:
    .DATA.W H'D7D8
    .DATA.W H'0C14
L_0C05F4C8:
    .DATA.W H'D894
    .DATA.W H'0C14
P_12:
    .DATA.W H'EF02
    .DATA.W H'0C05
P_13:
    .DATA.W H'F136
    .DATA.W H'0C05
}
