/* Kamui2 register shadow at 0x8c52b150 (0xbaec4): 128 words for the registers from offset 0x200, plus 0xb0,
   0xb4 and 0xb8. One dirty flag covers all 128 words; the other three registers have one each. */
typedef struct {
    unsigned long reg[128];
    unsigned long flags;
    unsigned long xb4;
    unsigned long xb0;
    unsigned long xb8;
} KmShadow;

extern volatile KmShadow g_8c52b150;

void *memset(void *p, int c, unsigned long n);
int fn_8c0d9e50(unsigned long off, unsigned long val);
int fn_8c0db370(void *h, unsigned long reg, unsigned long src, unsigned long size);

int fn_8c0caec4(void)
{
    unsigned long i;

    i = 0x80;
    do {
        i--;
        g_8c52b150.reg[i] = 0;
        fn_8c0d9e50(0x200 + (i << 2), 0);
    } while (i != 0);
    return 0;
}

int fn_8c0caefc(void)
{
    memset((void *)&g_8c52b150, 0, sizeof(KmShadow));
    fn_8c0caec4();
    return 120;
}

int fn_8c0caf12(void)
{
    unsigned long i;

    if (g_8c52b150.flags & 4) {
        g_8c52b150.flags &= ~4;
        for (i = 0; i < 0x80; i++) {
            fn_8c0d9e50(0x200 + (i << 2), g_8c52b150.reg[i]);
        }
    }
    return 120;
}

void fn_8c0caf52(void)
{
    if (g_8c52b150.flags & 4) {
        fn_8c0caf12();
    }
    if (g_8c52b150.flags & 8) {
        g_8c52b150.flags &= ~8;
        fn_8c0d9e50(0xb4, g_8c52b150.xb4);
    }
    if (g_8c52b150.flags & 1) {
        g_8c52b150.flags &= ~1;
        fn_8c0d9e50(0xb0, g_8c52b150.xb0);
    }
    if (g_8c52b150.flags & 2) {
        g_8c52b150.flags &= ~2;
        fn_8c0d9e50(0xb8, g_8c52b150.xb8);
    }
}

int fn_8c0cafb2(void *a)
{
    volatile unsigned long *reg;
    unsigned long src;

    if (((unsigned long)&g_8c52b150 & 31) == 0) {
        fn_8c0db370(a, 0, (unsigned long)&g_8c52b150, 0x200);
        return 0;
    } else {
        reg = g_8c52b150.reg;
        src = (unsigned long)reg;
        fn_8c0db370(a, 0, (unsigned long)&g_8c52b150, 0x200);
        return;
    }
}
