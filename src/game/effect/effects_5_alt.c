/* effect object spawn/tick pairs (obj_create class 5/6/1/3 + tick); consecutive rows are one module game_fx (0c0332a0-0c033670) */

int fx_tick_falcon_attack68_burst_core(int);
int fx_tick_falcon_attack68_burst_shell(int);
int fx_tick_falcon_attack68_burst_ring(int);
int obj_destroy(int);
struct Obj {
    char pad0[0x2E0];
    char *handler_0; /* 0x2E0 */
    char *handler_1; /* 0x2E4 */
    char *handler_2; /* 0x2E8 */
};

void fx_tick_falcon_attack68_burst(struct Obj *obj)
{
    int active = 0;

    if (*obj->handler_0 != 0) {
        fx_tick_falcon_attack68_burst_core((int)obj);
        active++;
    }
    if (*obj->handler_1 != 0) {
        fx_tick_falcon_attack68_burst_shell((int)obj);
        active++;
    }
    if (*obj->handler_2 != 0) {
        fx_tick_falcon_attack68_burst_ring((int)obj);
        active++;
    }
    if (active == 0) {
        obj_destroy((int)obj);
    }
}
