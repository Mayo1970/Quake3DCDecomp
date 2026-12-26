/* Kamui2 (0xa845c): stores four words at 0x818 to 0x824 in the global at 0x8c527644. */
typedef struct {
    unsigned long mode;
    const char * copyright;
    const char * version;
    char pad0c[0x818 - 0xc];
    unsigned long x818;
    unsigned long x81c;
    unsigned long x820;
    unsigned long x824;
} KmGlobal;

extern KmGlobal g_8c527644;

int fn_8c0b845c(unsigned long a, unsigned long b, unsigned long c, unsigned long d)
{
    g_8c527644.x818 = a;
    g_8c527644.x820 = c;
    g_8c527644.x81c = b;
    g_8c527644.x824 = d;
    return 0;
}
