/* REFERENCE ONLY, not built: C of behaviour for functions whose matching unit is elsewhere or still assembly */
/* INLINE-ASM: hand-written assembly routine (register-based calling convention, FPU transfer-size mode, no C form) */
/* Hand-written SH-4 routine: walks a display command list, transforming vertices with the matrix and writing store-queue output */
#pragma inline_asm(nl_objasm_draw_obj)
int nl_objasm_draw_obj(void)
{
    NOP
    ADD #24,R4
    MOV.L C_1,R7
    FLDI1 FR1
    FMOV.S FR15,@-R15
    FMOV.S @R7,FR0
    FMOV.S FR14,@-R15
    FMOV.S FR13,@-R15
    FDIV FR0,FR1
    FMOV.S FR12,@-R15
    MOV.L R14,@-R15
    MOV.L R13,@-R15
    MOV.L R12,@-R15
    MOV.L R11,@-R15
    MOV.L R10,@-R15
    MOV.L R9,@-R15
    MOV.L R8,@-R15
    MOV #0,R0
    STS.L PR,@-R15
    ADD #-64,R15
    FLDI1 FR7
    FMOV.S FR4,@(R0,R15)
    MOV #4,R0
    FABS FR0
    FMOV.S FR0,@(R0,R15)
    MOV.L C_2,R0
    FMOV.S FR7,@R7
    MOV.L @R0,R1
    MOV.L C_3,R2
    MOV.L R1,@(8,R15)
    MOV.L @R2,R1
    MOV.L C_4,R0
    MOV.L C_5,R2
    MOV.L R1,@(16,R15)
    MOV.L @R2,R3
    MOV.L @R0,R1
    MOV.L R3,@(12,R15)
    FMOV.S @R5+,FR10
    MOV.L R1,@(20,R15)
    FMOV.S @R5+,FR8
    FMOV.S @R5+,FR9
    MOV.L @R5+,R12
    MOV #56,R0
    FMOV.S FR10,@(R0,R15)
    MOV #48,R0
    FMOV.S FR8,@(R0,R15)
    MOV #52,R0
    FMOV.S FR9,@(R0,R15)
    FMOV.S @R5+,FR14
    FMOV.S @R5+,FR12
    FMOV.S @R5+,FR13
    FMUL FR1,FR12
    MOV.L @R5+,R0
    FMUL FR1,FR13
    MOV.L R0,@(36,R15)
    MOV.L @R5+,R7
    FMUL FR1,FR14
    MOV.L C_6,R0
    MOV.L @R0+,R1
    MOV.L @R0+,R2
    MOV.L @R0+,R3
    MOV.L R1,@(24,R15)
    MOV.L R2,@(28,R15)
    MOV.L R3,@(32,R15)
    MOV.L C_7,R0
    MOV.L @R0+,R5
    MOV.L R5,@(40,R15)
    MOV.L @R0+,R6
    MOV.L R6,@(44,R15)
    MOV.L C_8,R10
    MOV R15,R3
    MOV.L @R4+,R8
    ADD #4,R3
    MOV.L @R10,R10
    MOV #-1,R11
    FMOV FR4,FR11
    OR R5,R8
    FCMP/GT FR11,FR7
    FMOV.S @R4+,FR2
    MOV.L @R4+,R1
    OR R6,R1
    BT/S S_1
    FMOV.S @R4+,FR3
    BRA L_0C0E7326
    NOP
S_1:
    BF S_2
    BRA L_0C0E7300
    NOP
S_2:
L_0C0E72E8:
    MOV.L @(40,R15),R3
    MOV.L @(44,R15),R0
    OR R3,R8
    MOV R15,R3
    FMOV.S @R3+,FR11
    OR R0,R1
    FLDI1 FR7
    FCMP/GT FR11,FR7
    MOV R4,R0
    ADD #48,R0
    BT/S S_3
    PREF @R0
    BRA L_0C0E7326
    NOP
S_3:
L_0C0E7300:
    MOV #2,R2
    MOV R1,R0
    SHLL16 R2
    SHLL8 R2
    MOV.L C_9,R9
    OR R2,R8
    OR #192,R0
    SWAP.W R0,R0
    MOV.L @R9,R9
    OR #16,R0
    SWAP.B R0,R0
    OR #252,R0
    XOR R9,R0
    SWAP.B R0,R0
    SWAP.W R0,R0
    ADD R2,R2
    MOV R0,R1
    NOT R2,R2
    AND R2,R8
L_0C0E7326:
    MOV R8,R0
    FMOV.S @R4+,FR4
    SHLR16 R0
    FMOV.S @R4+,FR5
    SHLR8 R0
    FMOV.S @R4+,FR6
    AND #7,R0
    BRA J_1
    NOP
C_1:
    .DATA.W H'D648
    .DATA.W H'0C7F
C_2:
    .DATA.W H'CF68
    .DATA.W H'0C7F
C_3:
    .DATA.W H'6AC4
    .DATA.W H'0C34
C_4:
    .DATA.W H'6AC8
    .DATA.W H'0C34
C_5:
    .DATA.W H'CF6C
    .DATA.W H'0C7F
C_6:
    .DATA.W H'68B0
    .DATA.W H'0C34
C_7:
    .DATA.W H'D4C8
    .DATA.W H'0C7F
C_8:
    .DATA.W H'3DF4
    .DATA.W H'0C80
C_9:
    .DATA.W H'68E8
    .DATA.W H'0C34
J_1:
    MOV #4,R2
    SHLL2 R0
    FTRV XMTRX,FV4
    FMOV.S @R3+,FR1
    SHLL8 R2
    FMOV.S @R4+,FR0
    CMP/EQ R0,R11
    MOV R0,R11
    MOV #-32,R6
    FMUL FR1,FR0
    SHLL16 R2
    BF/S S_4
    MOV.L @(R0,R10),R5
    BRA L_0C0E7360
    NOP
S_4:
    MOV #-1,R0
    SHLL16 R0
    SHLL8 R0
    OR #56,R0
    MOV R5,R9
    SHLR16 R9
    SHLR8 R9
    MOV.L R9,@R0
    MOV.L R9,@(4,R0)
L_0C0E7360:
    ADD #-1,R2
    LDS R12,FPUL
    MOV #-2,R0
    FADD FR0,FR7
    AND R5,R2
    FSTS FPUL,FR1
    SHLL8 R6
    FCMP/GT FR1,FR7
    SHLL16 R6
    OR R2,R6
    FSUB FR0,FR7
    AND R0,R12
    MOV.L C_10,R9
    BT/S S_5
    FSUB FR0,FR7
    BRA L_0C0E7404
    NOP
S_5:
    FCMP/GT FR1,FR7
    BT/S S_6
    ADD #1,R12
    BRA L_0C0E7404
    NOP
S_6:
L_0C0E7384:
    MOV R4,R2
    ADD #44,R4
    MOV.L @R4+,R0
    MOV.L R8,@R6
    MOV R8,R1
    ADD R0,R4
    MOV.L @R4+,R8
    TST R8,R8
    BT S_7
    BRA L_0C0E739C
    NOP
S_7:
    BRA L_0C0E757C
    NOP
    .DATA.W H'0009
L_0C0E739C:
    MOV R15,R9
    ADD #24,R9
    FMOV.S @R9+,FR5
    FMOV.S @R9+,FR6
    ADD #12,R2
    FMOV.S @R9+,FR7
    MOV R1,R0
    TST #16,R0
    BT/S S_8
    TST #32,R0
    BRA L_0C0E73FA
    NOP
S_8:
    BF S_9
    BRA L_0C0E73FA
    NOP
S_9:
    FMOV.S @R2+,FR0
    FMOV.S @R2+,FR1
    FMOV.S @R2+,FR2
    FMOV.S @R2+,FR3
    FMUL FR11,FR0
    MOV.L C_11,R0
    FMOV.S @R0+,FR11
    FMUL FR5,FR1
    FMOV.S @R2+,FR4
    FMOV.S @R2+,FR5
    FMUL FR11,FR5
    FMOV.S @R0+,FR11
    FMUL FR6,FR2
    FMOV.S @R2+,FR6
    FMUL FR11,FR6
    FMOV.S @R0+,FR11
    FMUL FR7,FR3
    FMOV.S @R2+,FR7
    FSCHG
    FMUL FR11,FR7
    MOV #0,R0
    MOV.L R0,@(4,R6)
    MOV.L R0,@(8,R6)
    MOV.L R0,@(12,R6)
    PREF @R6
    ADD #64,R6
    FMOV.S FR6,@-R6
    FMOV.S FR4,@-R6
    MOV R11,R0
    FMOV.S FR2,@-R6
    ADD #64,R5
    FMOV.S FR0,@-R6
    FSCHG
    PREF @R6
    ADD #32,R6
    MOV.L R5,@(R0,R10)
L_0C0E73FA:
    FMOV.S @R4+,FR2
    MOV.L @R4+,R1
    BRA L_0C0E72E8
    FMOV.S @R4+,FR3
    .DATA.W H'0009
L_0C0E7404:
    FMOV.S @R3+,FR1
    ADD #16,R9
    FNEG FR0
    FMUL FR0,FR1
    FMOV.S FR3,@-R9
    MOV R4,R2
    FMOV.S @R3+,FR3
    FCMP/GT FR1,FR5
    MOV.L R1,@-R9
    FMUL FR0,FR3
    FMOV.S @R3+,FR0
    BT/S S_10
    FCMP/GT FR3,FR6
    BRA L_0C0E7384
    NOP
S_10:
    FMOV.S @R3+,FR7
    FMUL FR4,FR0
    FSUB FR1,FR0
    BT/S S_11
    FCMP/GT FR0,FR5
    BRA L_0C0E7384
    NOP
S_11:
    FMOV.S @R3+,FR5
    FMUL FR4,FR7
    BF/S S_12
    FMOV.S FR2,@-R9
    BRA L_0C0E7384
    NOP
S_12:
    FSUB FR3,FR7
    MOV.L R8,@-R9
    MOV #8,R1
    FCMP/GT FR7,FR6
    FMOV.S @R3+,FR6
    BF S_13
    BRA L_0C0E7384
    NOP
S_13:
    MOV R8,R0
    TST #16,R0
    MOV.B @(4,R2),R0
    ADD #8,R2
    FMOV.S @R3+,FR7
    MOV R0,R8
    FMOV.S @R2+,FR15
    BT/S S_14
    ADD #48,R4
    BRA L_0C0E7484
    NOP
S_14:
    BRA J_2
    NOP
    .DATA.W H'0009
C_10:
    .DATA.W H'D240
    .DATA.W H'0C7F
C_11:
    .DATA.W H'68C0
    .DATA.W H'0C34
    .DATA.W H'0009
J_2:
    FMOV.S @R2+,FR0
    FMOV.S @R2+,FR1
    FMOV.S @R2+,FR2
    FMOV.S @R2+,FR3
    FMUL FR11,FR0
    MOV.L C_12,R0
    FMOV.S @R0+,FR11
    FMUL FR5,FR1
    FMOV.S @R2+,FR4
    FMOV.S @R2+,FR5
    FMUL FR11,FR5
    FMOV.S @R0+,FR11
    FMUL FR6,FR2
    FMOV.S @R2+,FR6
    FMUL FR11,FR6
    FMOV.S @R0+,FR11
    FMUL FR7,FR3
    FMOV.S @R2+,FR7
    ADD #64,R6
    FMUL FR11,FR7
    FSCHG
    FMOV.S FR6,@-R6
    FMOV.S FR4,@-R6
    FMOV.S FR2,@-R6
    FMOV.S FR0,@-R6
    FSCHG
    ADD #-32,R6
L_0C0E7484:
    CMP/PZ R8
    BF S_15
    BRA L_0C0E74BC
    NOP
S_15:
    MOV R8,R0
    CMP/EQ #-1,R0
    BF/S S_16
    CMP/EQ #-2,R0
    BRA L_0C0E74B8
    NOP
S_16:
    BT S_17
    BRA L_0C0E74A4
    NOP
S_17:
    MOV.L C_13,R0
    JSR @R0
    NOP
    BF S_18
    BRA L_0C0E757C
    NOP
S_18:
    FMOV.S @R4+,FR2
    MOV.L @R4+,R1
    BRA L_0C0E72E8
    FMOV.S @R4+,FR3
    .DATA.W H'0009
L_0C0E74A4:
    CMP/EQ #-3,R0
    BT S_19
    BRA L_0C0E74B8
    NOP
S_19:
    MOV.L C_14,R0
    JSR @R0
    NOP
    BF S_20
    BRA L_0C0E757C
    NOP
S_20:
    FMOV.S @R4+,FR2
    MOV.L @R4+,R1
    BRA L_0C0E72E8
    FMOV.S @R4+,FR3
L_0C0E74B8:
    BRA L_0C0E74DA
    FLDI1 FR15
L_0C0E74BC:
    CMP/PL R8
    MOV #56,R0
    BT S_21
    BRA L_0C0E74D4
    NOP
S_21:
    FMOV.S @(R0,R15),FR10
    MOV #48,R0
    FMOV.S @(R0,R15),FR8
    MOV #52,R0
    FMOV.S @(R0,R15),FR9
    MOV #9,R0
    SHLD R0,R8
    MOV.L C_15,R0
    ADD R0,R8
L_0C0E74D4:
    MOV #36,R0
    FMOV.S @(R0,R15),FR1
    FMUL FR1,FR15
L_0C0E74DA:
    MOV.L @R4+,R0
L_0C0E74DC:
    CMP/PL R0
    MOV.L C_16,R9
    BF/S S_22
    CMP/PZ R0
    BRA L_0C0E74F4
    NOP
S_22:
    MOV R0,R8
    MOV R11,R0
    MOV.L R5,@(R0,R10)
    BF S_23
    BRA L_0C0E757C
    NOP
S_23:
    FMOV.S @R4+,FR2
    MOV.L @R4+,R1
    BRA L_0C0E72E8
    FMOV.S @R4+,FR3
L_0C0E74F4:
    MOV R0,R1
    MOV #-5,R2
    MOV.L @R9+,R3
    AND #64,R0
    SHLD R2,R0
    MOV #-3,R2
    AND R2,R3
    OR R3,R0
    TST #16,R0
    ADD #32,R4
    BT/S S_24
    LDS R0,FPUL
    BRA L_0C0E7512
    NOP
S_24:
    OR #16,R0
    MOV R9,R2
    MOV.L R0,@-R2
L_0C0E7512:
    MOV.L @(40,R15),R2
    MOVT R3
    MOV R1,R0
    CMP/PZ R2
    MOV #27,R2
    BF/S S_25
    AND #3,R0
    BRA L_0C0E7522
    NOP
S_25:
    XOR #1,R0
L_0C0E7522:
    SHLD R2,R0
    CMP/PL R3
    MOV #3,R3
    BRA J_3
    NOP
C_12:
    .DATA.W H'68C0
    .DATA.W H'0C34
C_13:
    .DATA.W H'CCE0
    .DATA.W H'0C0E
C_14:
    .DATA.W H'C180
    .DATA.W H'0C0E
C_15:
    .DATA.W H'42AC
    .DATA.W H'0C7F
C_16:
    .DATA.W H'D240
    .DATA.W H'0C7F
J_3:
    FSCHG
    SHLD R2,R3
    PREF @R4
    NOT R3,R3
    MOV.L @R9+,R2
    AND R3,R2
    FSTS FPUL,FR0
    OR R0,R2
    LDS R2,FPUL
    ADD #-32,R4
    FSTS FPUL,FR1
    ADD #16,R6
    FMOV.S @R9+,FR2
    FMOV.S FR2,@-R6
    ADD #32,R5
    FMOV.S FR0,@-R6
    FSCHG
    PREF @R6
    BT/S S_26
    ADD #32,R6
    BRA L_0C0E7556
    NOP
S_26:
    PREF @R6
    ADD #32,R6
    ADD #32,R5
L_0C0E7556:
    ROTCR R12
    MOV R1,R0
    BF/S S_27
    SHLL R12
    BRA L_0C0E759C
    NOP
S_27:
    TST #8,R0
    BT S_28
    BRA L_0C0E7574
    NOP
S_28:
    NOP
    MOV.L R13,@-R15
    MOV.L P_0,R13
    JSR @R13
    MOV.L @R15+,R13
    NOP
    BRA L_0C0E74DC
    MOV.L @R4+,R0
    .DATA.W H'0009
    .DATA.W H'0009
    .DATA.W H'AFB5
    .DATA.W H'6046
    .DATA.W H'0009
L_0C0E7574:
    NOP
    MOV.L R13,@-R15
    MOV.L P_1,R13
    JSR @R13
    MOV.L @R15+,R13
    NOP
    BRA L_0C0E74DC
    MOV.L @R4+,R0
L_0C0E757C:
    ADD #64,R15
    LDS.L @R15+,PR
    MOV.L @R15+,R8
    MOV.L @R15+,R9
    MOV.L @R15+,R10
    MOV.L @R15+,R11
    MOV.L @R15+,R12
    MOV.L @R15+,R13
    MOV.L @R15+,R14
    FMOV.S @R15+,FR12
    FMOV.S @R15+,FR13
    FMOV.S @R15+,FR14
    FMOV.S @R15+,FR15
    RTS
    NOP
    .DATA.W H'0009
L_0C0E759C:
    MOV #0,R1
    TST #64,R0
    ADDC R1,R12
    TST #16,R0
    BF/S S_29
    TST #8,R0
    BRA L_0C0E75B0
    NOP
S_29:
    TST #32,R0
    MOV.L R13,@-R15
    MOV.L P_2,R13
    JSR @R13
    MOV.L @R15+,R13
    NOP
    BRA L_0C0E74DC
    MOV.L @R4+,R0
L_0C0E75B0:
    TST #32,R0
    MOV.L R13,@-R15
    MOV.L P_3,R13
    JSR @R13
    MOV.L @R15+,R13
    NOP
    BRA L_0C0E74DC
    MOV.L @R4+,R0
L_0C0E75B8:
    .DATA.W H'3DF4
    .DATA.W H'0C80
L_0C0E75BC:
    .DATA.W H'D240
    .DATA.W H'0C7F
L_0C0E75C0:
    .DATA.W H'D648
    .DATA.W H'0C7F
L_0C0E75C4:
    .DATA.W H'68B0
    .DATA.W H'0C34
L_0C0E75C8:
    .DATA.W H'68C0
    .DATA.W H'0C34
L_0C0E75CC:
    .DATA.W H'CF68
    .DATA.W H'0C7F
L_0C0E75D0:
    .DATA.W H'CF6C
    .DATA.W H'0C7F
L_0C0E75D4:
    .DATA.W H'6AC4
    .DATA.W H'0C34
L_0C0E75D8:
    .DATA.W H'6AC8
    .DATA.W H'0C34
L_0C0E75DC:
    .DATA.W H'CCE0
    .DATA.W H'0C0E
L_0C0E75E0:
    .DATA.W H'C180
    .DATA.W H'0C0E
L_0C0E75E4:
    .DATA.W H'68E8
    .DATA.W H'0C34
L_0C0E75E8:
    .DATA.W H'D4C8
    .DATA.W H'0C7F
L_0C0E75EC:
    .DATA.W H'42AC
    .DATA.W H'0C7F
P_0:
    .DATA.W H'7600
    .DATA.W H'0C0E
P_1:
    .DATA.W H'8000
    .DATA.W H'0C0E
P_2:
    .DATA.W H'7960
    .DATA.W H'0C0E
P_3:
    .DATA.W H'7E00
    .DATA.W H'0C0E
}
