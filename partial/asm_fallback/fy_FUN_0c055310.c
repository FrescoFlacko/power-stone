/* INLINE-ASM: asm fallback: an ordinary compiled game function (a C form exists) whose original instructions are wrapped as inline assembly because the C was not written in this pass; calls out go through push/load/jsr sequences. */
#pragma inline_asm(game_start_ranking_win_pose)
int game_start_ranking_win_pose(void)
{
    MOV.L R14,@-R15
    MOV.L R13,@-R15
    MOV.L R12,@-R15
    MOV.L R11,@-R15
    MOV.L R8,@-R15
    STS.L PR,@-R15
    STS.L MACL,@-R15
    ADD #-4,R15
    MOV.L C_1,R14
    MOV #9,R3
    MOV #0,R13
    MOV.B R4,@R15
    MOV.B R3,@R14
    MOV R13,R0
    NOP
    MOV.L C_2,R12
    MOV.B R0,@(1,R14)
    MOV.B R0,@(2,R14)
    MOV.B R0,@(3,R14)
    MOV.B R0,@(4,R14)
    JSR @R12
    MOV #1,R4
    JSR @R12
    MOV #2,R4
    JSR @R12
    MOV #3,R4
    JSR @R12
    MOV #4,R4
    JSR @R12
    MOV #5,R4
    MOV.L C_3,R3
    JSR @R3
    NOP
    MOV.L C_4,R2
    JSR @R2
    MOV R13,R4
    MOV.L C_5,R3
    JSR @R3
    MOV #1,R4
    MOV.L C_6,R2
    JSR @R2
    NOP
    MOV.L C_7,R3
    JSR @R3
    NOP
    MOV.W C_8,R0
    MOV.W C_9,R2
    MOV.B R13,@(R0,R14)
    MOV #36,R0
    MOV.B R13,@(R0,R14)
    MOV.W C_10,R0
    MOV.L C_11,R12
    MOV.B R13,@(R0,R14)
    MOV #76,R0
    MOV.B R13,@(R0,R14)
    MOV.W C_12,R0
    MOV.W R13,@(R0,R14)
    MOV #35,R0
    MOV.B @R15,R3
    MOV.B R3,@(R0,R14)
    MOV.B @(R0,R14),R3
    NEG R3,R3
    ADD #1,R3
    MULU.W R2,R3
    STS MACL,R3
    EXTU.W R3,R3
    ADD R12,R3
    MOV R13,R0
    NOP
    MOV.B R0,@(1,R3)
    MOV #35,R0
    MOV.B @(R0,R14),R1
    MOV #37,R0
    MULU.W R2,R1
    MOV.B @(R0,R14),R2
    MOV.L C_13,R0
    MOV R2,R3
    SHLL R2
    STS MACL,R1
    ADD R3,R2
    MOV.L C_14,R3
    SHLL2 R2
    EXTU.W R1,R1
    ADD R12,R1
    ADD R0,R2
    ADD #32,R1
    JSR @R3
    MOV #12,R0
    MOV #35,R0
    MOV.W L_0C05548A,R2
    MOV.B @(R0,R14),R3
    MOV #37,R0
    MOV.B @(R0,R14),R1
    MULU.W R2,R3
    MOV.L C_15,R0
    SHLL2 R1
    MOV.L @(R0,R1),R1
    MOVA L_0C0554B4,R0
    STS MACL,R3
    EXTU.W R3,R3
    ADD R12,R3
    MOV.L R1,@(48,R3)
    FMOV.S @R0,FR4
    MOV #35,R0
    MOV.B @(R0,R14),R4
    MOV #32,R0
    NEG R4,R3
    ADD #1,R3
    MULU.W R2,R3
    STS MACL,R3
    MULU.W R2,R4
    EXTU.W R3,R3
    ADD R12,R3
    STS MACL,R1
    EXTU.W R1,R1
    ADD R12,R1
    FMOV.S @(R0,R1),FR3
    FADD FR4,FR3
    FMOV.S FR3,@(R0,R3)
    MOV #35,R0
    MOV.B @(R0,R14),R4
    MOV #40,R0
    NEG R4,R3
    ADD #1,R3
    MULU.W R2,R3
    STS MACL,R3
    MULU.W R2,R4
    EXTU.W R3,R3
    ADD R12,R3
    STS MACL,R1
    EXTU.W R1,R1
    ADD R12,R1
    FMOV.S @(R0,R1),FR3
    FADD FR4,FR3
    BRA J_1
    NOP
C_1:
    .DATA.W H'302C
    .DATA.W H'0C7F
C_2:
    .DATA.W H'909A
    .DATA.W H'0C05
C_3:
    .DATA.W H'9738
    .DATA.W H'0C09
C_4:
    .DATA.W H'1E14
    .DATA.W H'0C04
C_5:
    .DATA.W H'1E14
    .DATA.W H'0C04
C_6:
    .DATA.W H'C074
    .DATA.W H'0C0C
C_7:
    .DATA.W H'FC00
    .DATA.W H'0C05
C_8:
    .DATA.W H'016B
    .DATA.W H'0000
C_9:
    .DATA.W H'72D0
    .DATA.W H'0000
C_10:
    .DATA.W H'0166
    .DATA.W H'0000
C_11:
    .DATA.W H'40C4
    .DATA.W H'0C7E
C_12:
    .DATA.W H'0168
    .DATA.W H'0000
C_13:
    .DATA.W H'5DF4
    .DATA.W H'0C34
C_14:
    .DATA.W H'6FE8
    .DATA.W H'0C0E
C_15:
    .DATA.W H'5EE4
    .DATA.W H'0C34
J_1:
    FMOV.S FR3,@(R0,R3)
    MOV.L L_0C0554B8,R3
    JSR @R3
    NOP
    MOVA L_0C0554BC,R0
    MOV.L L_0C0554C0,R3
    FMOV.S @R0,FR3
    FMOV FR0,FR2
    LDS R3,FPUL
    FMUL FR3,FR2
    FSTS FPUL,FR1
    FCMP/GT FR2,FR1
    BF S_1
    BRA L_0C05543A
    NOP
S_1:
    FADD FR1,FR1
    FSUB FR1,FR2
L_0C05543A:
    FTRC FR2,FPUL
    MOV.L L_0C0554C4,R2
    STS FPUL,R1
    JSR @R2
    MOV #2,R0
    MOV #0,R7
    MOV.L L_0C0554C8,R3
    MOV R7,R5
    MOV R0,R11
    MOV #99,R6
    JSR @R3
    MOV R7,R4
    MOV.L L_0C0554CC,R2
    MOV #0,R5
    MOV #64,R6
    JSR @R2
    MOV R5,R4
    MOV #35,R0
    MOV.W L_0C05548A,R3
    MOV.B @(R0,R14),R5
    MOV R11,R2
    MOV.L L_0C0554D0,R1
    SHLL2 R2
    MOV.B R5,@R15
    MOV.L R5,@-R15
    MOV.B @(4,R15),R0
    MULU.W R3,R0
    STS MACL,R0
    EXTU.W R0,R0
    ADD R12,R0
    MOV.B @(4,R0),R0
    SHLL2 R0
    SHLL R0
    ADD R1,R0
    ADD R2,R0
    BRA L_0C0554D4
    MOV R0,R8
L_0C055484:
    .DATA.W H'016B
L_0C055486:
    .DATA.W H'0166
L_0C055488:
    .DATA.W H'0168
L_0C05548A:
    .DATA.W H'72D0
L_0C05548C:
    .DATA.W H'302C
    .DATA.W H'0C7F
L_0C055490:
    .DATA.W H'909A
    .DATA.W H'0C05
L_0C055494:
    .DATA.W H'9738
    .DATA.W H'0C09
L_0C055498:
    .DATA.W H'1E14
    .DATA.W H'0C04
L_0C05549C:
    .DATA.W H'C074
    .DATA.W H'0C0C
L_0C0554A0:
    .DATA.W H'FC00
    .DATA.W H'0C05
L_0C0554A4:
    .DATA.W H'40C4
    .DATA.W H'0C7E
L_0C0554A8:
    .DATA.W H'5DF4
    .DATA.W H'0C34
L_0C0554AC:
    .DATA.W H'6FE8
    .DATA.W H'0C0E
L_0C0554B0:
    .DATA.W H'5EE4
    .DATA.W H'0C34
L_0C0554B4:
    .DATA.W H'0000
    .DATA.W H'C3C8
L_0C0554B8:
    .DATA.W H'F940
    .DATA.W H'0C0D
L_0C0554BC:
    .DATA.W H'0000
    .DATA.W H'437F
L_0C0554C0:
    .DATA.W H'0000
    .DATA.W H'4F00
L_0C0554C4:
    .DATA.W H'6F24
    .DATA.W H'0C0E
L_0C0554C8:
    .DATA.W H'C1C0
    .DATA.W H'0C0D
L_0C0554CC:
    .DATA.W H'8F10
    .DATA.W H'0C0D
L_0C0554D0:
    .DATA.W H'5400
    .DATA.W H'0C15
L_0C0554D4:
    MOV.L C_16,R2
    JSR @R2
    NOP
    MOVA C_17,R0
    MOV.L C_18,R3
    FMOV.S @R0,FR3
    FMOV FR0,FR2
    LDS R3,FPUL
    FMUL FR3,FR2
    FSTS FPUL,FR1
    FCMP/GT FR2,FR1
    BF S_2
    BRA L_0C0554F0
    NOP
S_2:
    FADD FR1,FR1
    FSUB FR1,FR2
L_0C0554F0:
    FTRC FR2,FPUL
    MOV.L C_19,R2
    STS FPUL,R1
    JSR @R2
    MOV #4,R0
    MOV.L C_20,R3
    MOV.B @(R0,R8),R4
    JSR @R3
    MOV.L @R15+,R5
    MOV #35,R0
    MOV.W C_21,R3
    MOV.B @(R0,R14),R4
    MOV #21,R5
    MOV.L C_22,R2
    MOV R11,R6
    MULU.W R3,R4
    STS MACL,R4
    EXTU.W R4,R4
    JSR @R2
    ADD R12,R4
    MOV #35,R0
    MOV.W C_23,R3
    MOV.B @(R0,R14),R4
    MOV #8,R5
    MOV #0,R6
    NEG R4,R4
    ADD #1,R4
    EXTS.B R4,R4
    MULU.W R3,R4
    STS MACL,R4
    EXTU.W R4,R4
    ADD R12,R4
    ADD #4,R15
    LDS.L @R15+,MACL
    MOV.L C_24,R2
    LDS.L @R15+,PR
    MOV.L @R15+,R8
    MOV.L @R15+,R11
    MOV.L @R15+,R12
    MOV.L @R15+,R13
    JMP @R2
    MOV.L @R15+,R14
C_16:
    .DATA.W H'F940
    .DATA.W H'0C0D
C_17:
    .DATA.W H'0000
    .DATA.W H'437F
C_18:
    .DATA.W H'0000
    .DATA.W H'4F00
C_19:
    .DATA.W H'6F24
    .DATA.W H'0C0E
C_20:
    .DATA.W H'A590
    .DATA.W H'0C0D
C_21:
    .DATA.W H'72D0
    .DATA.W H'0000
C_22:
    .DATA.W H'2E26
    .DATA.W H'0C0A
C_23:
    .DATA.W H'72D0
    .DATA.W H'0000
C_24:
    .DATA.W H'2E26
    .DATA.W H'0C0A
}
