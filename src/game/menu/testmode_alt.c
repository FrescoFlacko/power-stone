/* NAOMI-style test mode (colour test (0c0cdac0-0c0cf408) */

/* named globals (symbols.txt) */
extern char g_game_config[];
int testmode_draw_text_table(int, int);
int testmode_draw_game_config_options(int, int, int, int);
int testmode_edit_game_config_option(int, int, int, int);
int testmode_game_config_commit(void);
int testmode_game_config_load(void);
int _slow_mvn(int);

int testmode_game_config_screen(int a4, int a5)
{
    int stk[1];

    register int R1;
    register int R2;
    register int R3;
    int R5;
    register int R9;
    int R11;
    register int T_;
    register int v0_0;
    register int v0_1;
    register int v0_2;
    register int v0_3;
    register int v0_4;
    register int v0_5;
    R5 = a5;
    v0_3 = *(signed char *)0xC7F2EE7;
    v0_2 = ((unsigned char)v0_3);
    v0_1 = (0x0);
    v0_0 = (0xC7F2EE0);
    v0_4 = (0xC7F2EE7);
    if (((unsigned char)v0_3 == 0))
        goto L_C0CECFC;
    if ((v0_2 == 1))
        goto L_C0CED0A;
    testmode_game_config_load();
    *(unsigned char *)((v0_0 + 0x5)) = 0x1;
    *(unsigned char *)((v0_0 + 0x7)) = v0_1;
    *(unsigned char *)((v0_0 + 0x8)) = v0_1;
    *(unsigned char *)((v0_0 + 0x9)) = v0_1;
    v0_2 = (v0_1);
L_C0CEDEC:;
    return v0_2;
L_C0CED0A:;
    testmode_draw_text_table(0xC33F1CC, 0x2);
    v0_3 = *(signed char *)((v0_0 + 0x28));
    *(unsigned int *)(((int)stk + 0)) = (unsigned char)v0_3;
    v0_2 = (0x4);
    v0_3 = (((((unsigned char)v0_3 == 1)) ? 1 : 0));
    if (((*(int *)(((int)stk + 0))) == 1))
        goto L_C0CED2A;
    R5 = (0xC33F204);
L_C0CED2C:;
    testmode_edit_game_config_option(0xD, R5, v0_2, v0_3);
    v0_3 = *(signed char *)((v0_0 + 0x28));
    *(unsigned int *)(((int)stk + 0)) = (unsigned char)v0_3;
    v0_2 = (0x4);
    v0_3 = (((((unsigned char)v0_3 == 1)) ? 1 : 0));
    if (((*(int *)(((int)stk + 0))) == 1))
        goto L_C0CED4A;
    R5 = (0xC33F204);
L_C0CED4C:;
    testmode_draw_game_config_options(0xD, R5, v0_2, v0_3);
    v0_4 = *(signed char *)((v0_0 + 0x8));
    v0_2 = ((unsigned char)v0_4);
    v0_3 = (0xC49491C);
    R11 = (0x4);
    v0_5 = (0xC33F1CC);
    if (((unsigned char)v0_4 == 11))
        goto L_C0CED74;
    if ((v0_2 == 12))
        goto L_C0CEDBA;
    testmode_draw_text_table((v0_5 + 0x10), 0x2);
    v0_0 = *(signed char *)((v0_3 + 0x9));
    v0_2 = (v0_0);
    if ((v0_0 != 1))
        goto L_C0CEDEC;
    *(unsigned char *)((v0_3 + 0x0)) = v0_1;
    goto L_C0CEDEC;
L_C0CEDBA:;
    testmode_draw_text_table((v0_5 + 0x28), 0x2);
    v0_3 = *(short *)0xC361BFC;
    v0_2 = ((unsigned short)v0_3);
    if ((((unsigned short)v0_3 & R11) == 0))
        goto L_C0CEDEC;
    *(unsigned char *)((v0_0 + 0x7)) = ((*(signed char *)((v0_0 + 0x7))) + 0x1);
    *(unsigned char *)((v0_0 + 0x8)) = v0_1;
    v0_2 = (v0_1);
    goto L_C0CEDEC;
L_C0CED74:;
    testmode_draw_text_table((v0_5 + 0x20), 0x1);
    v0_1 = *(short *)0xC361BFC;
    v0_2 = (v0_1);
    v0_4 = (0xC361BF0);
    R5 = ((unsigned short)v0_1);
    if ((((unsigned short)v0_1 & R11) == 0))
        goto L_C0CED90;
    v0_1 = *(short *)((v0_4 + 0x8));
    v0_2 = ((unsigned short)v0_1);
    if ((((unsigned short)v0_1 & 2) != 0))
        goto L_C0CED9E;
L_C0CED90:;
    if (((0x2 & R5) == 0))
        goto L_C0CEDEC;
    v0_1 = *(short *)((v0_4 + 0x8));
    v0_2 = ((unsigned short)v0_1);
    if ((((unsigned short)v0_1 & R11) == 0))
        goto L_C0CEDEC;
L_C0CED9E:;
    {
        struct mvb11 {
            char b[11];
        };
        *(struct mvb11 *)(v0_3) =
            *(struct mvb11 *)((((unsigned short)(unsigned char)(*(signed char *)((v0_0 + 0x28))) *
                                (unsigned short)0xB) +
                               0xC11B380));
    }
    goto L_C0CEDEC;
L_C0CED4A:;
    R5 = (0xC33F33C);
    goto L_C0CED4C;
L_C0CED2A:;
    R5 = (0xC33F33C);
    goto L_C0CED2C;
L_C0CECFC:;
    *(unsigned char *)((v0_4 + 0x0)) = ((*(signed char *)((v0_4 + 0x0))) + 0x1);
    *(unsigned char *)((v0_0 + 0x8)) = v0_1;
    testmode_game_config_commit();
    goto L_C0CED0A;
}
