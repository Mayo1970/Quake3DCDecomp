int fn_8c0ca19c(unsigned long n, int (*f)(void *arg), void *arg);

int kmSetWaitVsyncCallback(int (*func)(void *arg), void *arg)
{
    return fn_8c0ca19c(7, func, arg);
}
