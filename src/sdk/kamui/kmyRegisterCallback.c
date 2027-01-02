/* Kamui2 (0xba19c): installs callback n with its argument, or removes it for a null function. */
typedef struct {
    int (*f)(void *arg);
    void *arg;
} KmyCallback;

extern KmyCallback kmyCallbackTable[];

int kmyUnregisterCallback(unsigned long n);

int kmyRegisterCallback(unsigned long n, int (*f)(void *arg), void *arg)
{
    /* dead block: matches the disc register choice */
    if (0) { return kmyUnregisterCallback(n); }
    if (f == 0) {
        return kmyUnregisterCallback(n);
    }
    kmyCallbackTable[n].f = f;
    ((volatile KmyCallback *)kmyCallbackTable)[n].arg = arg;
    return 0;
}
