int kmyRegisterCallback(unsigned long n, int (*f)(void *arg), void *arg);

int kmSetWaitVsyncCallback(int (*func)(void *arg), void *arg)
{
    return kmyRegisterCallback(7, func, arg);
}
