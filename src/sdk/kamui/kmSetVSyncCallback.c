int kmyRegisterCallback(unsigned long n, int (*f)(void *arg), void *arg);

int kmSetVSyncCallback(int (*func)(void *arg), void *arg)
{
    return kmyRegisterCallback(1, func, arg);
}
