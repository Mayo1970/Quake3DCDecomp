int fn_8c0ca19c(unsigned long n, int (*f)(void *arg), void *arg);

int kmSetHSyncCallback(int (*func)(void *arg), void *arg)
{
    return fn_8c0ca19c(2, func, arg);
}
