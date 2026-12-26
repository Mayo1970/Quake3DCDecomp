/* Kamui2 (0xba19c): installs callback n with its argument, or removes it for a null function. */
typedef struct {
    int (*f)(void *arg);
    void *arg;
} KmyCallback;

extern KmyCallback g_8c527370[];

int kmyUnregisterCallback(unsigned long n);

int fn_8c0ca19c(unsigned long n, int (*f)(void *arg), void *arg)
{
    /* dead block: matches the disc register choice */
    if (0) { return kmyUnregisterCallback(n); }
    if (f == 0) {
        return kmyUnregisterCallback(n);
    }
    g_8c527370[n].f = f;
    ((volatile KmyCallback *)g_8c527370)[n].arg = arg;
    return 0;
}
