/* @unit 0c112f8c-0c112ff8 @fill 00 */
/* VMS fiber wrappers (shinobi vms_fiber.c): one fiber server, created at init, used by the rest. */
/* vmsfb_server */
extern int g_vmsfb_server;
/* buFbrInit */
extern void buFbrInit(void);
/* buFbrCreateServer */
extern int buFbrCreateServer(int);
/* buFbrCreateFiber */
extern int buFbrCreateFiber(int, int, int, int);
/* buFbrExecFiberServer */
extern int buFbrExecFiberServer(int);
/* buFbrDestroyServer */
extern int buFbrDestroyServer(int);
/* buFbrSleepVFiber */
extern int buFbrSleepVFiber(void);
/* buFbrEndFiber */
extern int buFbrEndFiber(void);

int vmsfb_init(void)
{
    buFbrInit();
    return g_vmsfb_server = buFbrCreateServer(8);
}

int vmsfb_create(int entry, int work, int size)
{
    return buFbrCreateFiber(g_vmsfb_server, entry, work, size);
}

int vmsfb_exec(void)
{
    return buFbrExecFiberServer(g_vmsfb_server);
}

int vmsfb_exit(void)
{
    return buFbrDestroyServer(g_vmsfb_server);
}

int thunk_buFbrSleepVFiber(void)
{
    return buFbrSleepVFiber();
}

int vmsfb_end(void)
{
    return buFbrEndFiber();
}
