/* Straight-line functions with calls and guards (batch gen_cu): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

int game_should_end_effects(void);
int item_chest_appear(int);
int item_chest_wait_and_open(int, int, int, int, int, int, int, int, int, int, int, int);
int obj_destroy(int);
int thunk_obj_destroy(int);
int item_chest_tick(int a4);

int item_chest_tick(int a4)
{
    int stk[2];
    register int t0;
    register int t2;
    register int t3;
    register int t5;
    register int t7;

    t0 = game_should_end_effects();
    if (t0 != 0) {
        return obj_destroy(a4);
    }
    t2 = *(signed char *)((a4 + 0x8));
    if (t2 != 0) {
        if (t2 != 1) {
            if (t2 != 2) {
                t3 = *(signed char *)((a4 + 0xD));
                *(unsigned char *)(((0xC7F2974 + t3) + 0x0)) = 0x1;
                return t3;
            }
            return thunk_obj_destroy(a4);
        }
        item_chest_wait_and_open(a4, 0x0, 0x0, 0x0, *(int *)((int)stk + 0), *(int *)((int)stk + 0 + 4),
                     *(int *)((int)stk + 0 + 8), *(int *)((int)stk + 0 + 12),
                     *(int *)((int)stk + 0 + 16), *(int *)((int)stk + 0 + 20),
                     *(int *)((int)stk + 0 + 24), *(int *)((int)stk + 0 + 28));
        t5 = *(signed char *)((a4 + 0xD));
        *(unsigned char *)(((0xC7F2974 + t5) + 0x0)) = 0x1;
        return t5;
    }
    item_chest_appear(a4);
    t7 = *(signed char *)((a4 + 0xD));
    *(unsigned char *)(((0xC7F2974 + t7) + 0x0)) = 0x1;
    return t7;
}
