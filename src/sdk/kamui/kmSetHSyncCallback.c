int kmyRegisterCallback(unsigned long n, int (*f)(void *arg), void *arg);

int kmSetHSyncCallback(int (*func)(void *arg), void *arg)
{
    return kmyRegisterCallback(2, func, arg);
}
