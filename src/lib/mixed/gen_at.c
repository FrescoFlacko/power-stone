/* Straight-line functions with calls and guards (batch gen_at): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

struct o40_ushort { char p[0x40]; unsigned short v; };
int ADXRNA_SetOutVol(int, int, int, int);
int demo_attract_main(int, int, int, int);
int logo_screen_update(void);
int obj_update_matrices_class(int);
int obj_tick_class(int);
int math_mat_get_translate(int, int);
int gfx_set_background_plane(int, int, int, float);
int nlMultiMatrix(int);
int nl_matrix_multiply_by_previous_entry(void);
int nlPushMatrix(int);
int gdFsCreateHn(int, int);
int mpdrv_stat(int);
int buFbrSleepFiber(int, int, int, int, float, float, float, float, float, float, float, float);
int nlMakeModelViewProjectMatrix_objput(void);
int attract_logo_screen_draw(void);
int attract_title_draw(int a4, int a5, int a6, int a7);
int ADXT_SetOutVol(int a4, int a5, int a6, int a7);
int gfx_set_background_color(int a4, int a5, int a6);
int thunk_math_mat_get_translate(int a4, int a5);
int gdFsChangeDir(int a4);
int thunk_mpdrv_stat(int a4);
void fmMngMcpy(int a4, int a5, int a6);
int fmMngSncmp(int a4, int a5, int a6);
int buFbrSleepVFiber(int a4, int a5, int a6, int a7, float f4, float f5, float f6, float f7, float f8, float f9, float f10, float f11);

int ADXT_SetOutVol(int a4, int a5, int a6, int a7)
{
    (((struct o40_ushort *)(a4))->v) = a5;
    return ADXRNA_SetOutVol((*(int *)((a4 + 0xC))), a5, a6, a7);
}

int gdFsChangeDir(int a4)
{
    return gdFsCreateHn(a4, 0x0);
}

int thunk_mpdrv_stat(int a4)
{
    return mpdrv_stat(a4);
}

void fmMngMcpy(int a4, int a5, int a6)
{
    register int t0;
    register int t1;
    register int t2;
    register int t3;

    t0 = a4;
    t1 = a5;
    t2 = a6;
    for (;;) {
        t3 = (int)t2 <= 0;
        t2 = (t2 - 1);
        if (t3) {
            break;
        }
        t3 = (*(signed char *)((t0 + 0x0)));
        t0 = (t0 + 0x1);
        *(unsigned char *)((t1 + 0x0)) = t3;
        t1 = (t1 + 0x1);
    }
}

int fmMngSncmp(int a4, int a5, int a6)
{
    register int t0;
    register int t1;
    register int t2;
    register int t3;
    register int t4;

    t0 = a4;
    t1 = a5;
    t2 = a6;
    for (;;) {
        t3 = (int)t2 <= 0;
        t2 = (t2 - 1);
        if (t3) {
            return 0x1;
        }
        t3 = *(signed char *)((t1 + 0x0));
        t1 = (t1 + 0x1);
        t4 = *(signed char *)((t0 + 0x0));
        t0 = (t0 + 0x1);
        if (t4 != t3) {
            break;
        }
    }
    return 0x0;
}

int buFbrSleepVFiber(int a4, int a5, int a6, int a7, float f4, float f5, float f6, float f7, float f8, float f9, float f10, float f11)
{
    return buFbrSleepFiber(0x1, a5, a6, a7, f4, f5, f6, f7, f8, f9, f10, f11);
}
