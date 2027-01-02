/* Kamui2 (0xba1c4): calls callback n with its argument. */
typedef struct {
    int (*f)(void *arg);
    void *arg;
} KmyCallback;

extern KmyCallback kmyCallbackTable[];

int kmyRequestCallback(long n)
{
    /* dead block: makes SHC choose the registers the disc has */
    if (0) { n--; }
    kmyCallbackTable[n].f(kmyCallbackTable[n].arg);
    return 0;
}
