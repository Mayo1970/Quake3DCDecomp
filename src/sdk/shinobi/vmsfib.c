/* Shinobi vmsfib: one fiber server runs the VMS drive tasks, one fiber per drive. */
typedef long Sint32;

typedef struct FbServer FbServer;

extern void rfInitSystem(void);
extern FbServer *rfCreateServer(Sint32 count);
extern void rfDestroyServer(FbServer *srv);
extern Sint32 rfCreateFiber(FbServer *srv, void (*entry)(void), void *stack, Sint32 bytes);
extern void rfExecFiberServer(FbServer *srv);
extern void rfEndFiber(void);
extern void rfSleepVFiber(void);

static FbServer *fbSrv;

FbServer *vmsfb_init(void)
{
    rfInitSystem();
    fbSrv = rfCreateServer(8);
    return fbSrv;
}

Sint32 vmsfb_create(void (*entry)(void), void *stack, Sint32 bytes)
{
    return rfCreateFiber(fbSrv, entry, stack, bytes);
}

void vmsfb_exec(void)
{
    rfExecFiberServer(fbSrv);
}

void vmsfb_exit(void)
{
    rfDestroyServer(fbSrv);
}

void vmsfb_sleep(void)
{
    rfSleepVFiber();
}

void vmsfb_end(void)
{
    rfEndFiber();
}
