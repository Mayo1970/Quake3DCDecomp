/* Kamui2 (0xa8420): sets global word 0x82c to 30, or to 1 - n when n <= 0, and word 0x7f4 to |n| - 1. */
typedef struct {
    unsigned long mode;
    const char * copyright;
    const char * version;
    char pad0c[0x7f4 - 0xc];
    unsigned long x7f4;
    char pad7f8[0x82c - 0x7f8];
    unsigned long x82c;
} KmGlobal;

extern KmGlobal g_8c527644;

int fn_8c0b8420(long n)
{
    g_8c527644.x82c = 30;
    if (n <= 0) {
        n = -n;
        g_8c527644.x82c = n + 1;
    }
    g_8c527644.x7f4 = n - 1;
    return 0;
}
