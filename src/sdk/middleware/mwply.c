/* mwPly: the frame and server calls go to the middleware manager. */
void mwMngStartFrame(void);
void mwMngEntryErrFn(void (*func)(void *obj, char *message), void *obj);
void mwMngExecServer(void);
void mwMngInit(void *params);
void mwMngFinish(void);

char *mwg_ply_build = "\nmwPly Ver.2.05 Build:May 30 2000 12:04:31\n";

void mwPlyStartFrame(void)
{
    mwMngStartFrame();
}

void mwPlyEntryErrFunc(void (*func)(void *obj, char *message), void *obj)
{
    mwMngEntryErrFn(func, obj);
}

void mwPlyExecServer(void)
{
    mwMngExecServer();
}

void mwPlyInitSystem(void *params)
{
    mwMngInit(params);
}

void mwPlyExitSystem(void)
{
    mwMngFinish();
}
