/* Kamui2 kmSetVirticalFilterMode (0xa7e9c): picks the vertical filter. Modes 2 and 3 each need a matching display
   mode; without it they change nothing and still return 0. */
typedef struct {
    char pad00[0x0c];
    unsigned long x0c;
    unsigned long x10;
    unsigned long x14;
    unsigned long x18;
    unsigned long x1c;
    long x20;
    unsigned long x24;
} KmGlobal;

extern KmGlobal g_8c527644;

int fn_8c0c8ebc(unsigned long mode, unsigned long d, unsigned long *a, long *b);

long kmSetVirticalFilterMode(long mode)
{
    long s;
    unsigned long t;
    long ret;

    s = g_8c527644.x20;
    t = g_8c527644.x24;
    switch (mode) {
    case 0:
        ret = 0;
        if (s != 2) {
            s = 0;
            t = 0;
        }
        break;
    case 3:
        ret = 0;
        if ((g_8c527644.x0c & 35) == 33) {
            s = 1;
            t = 3;
        }
        break;
    case 1:
        fn_8c0c8ebc(g_8c527644.x0c, g_8c527644.x14, &g_8c527644.x14, &s);
        t = 1;
        ret = 0;
        break;
    case 2:
        if ((g_8c527644.x0c & 35) == 32) {
            t = 2;
            s = 3;
        }
        ret = 0;
        break;
    default:
        ret = 0xeeee;
        break;
    }
    if (g_8c527644.x24 != t) {
        g_8c527644.x20 = s;
        g_8c527644.x24 = t;
        g_8c527644.x1c |= 2;
    }
    return ret;
}
