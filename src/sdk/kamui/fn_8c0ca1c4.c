/* Kamui2 (0xba1c4): calls callback n with its argument. */
typedef struct {
    int (*f)(void *arg);
    void *arg;
} KmyCallback;

extern KmyCallback g_8c527370[];

int fn_8c0ca1c4(long n)
{
    /* dead block: makes SHC choose the registers the disc has */
    if (0) { n--; }
    g_8c527370[n].f(g_8c527370[n].arg);
    return 0;
}
