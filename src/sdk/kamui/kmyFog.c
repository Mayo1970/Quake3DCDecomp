/* Kamui2 register shadow at 0x8c52b150 (0xbaec4): 128 words for the registers from offset 0x200, plus 0xb0,
   0xb4 and 0xb8. One dirty flag covers all 128 words; the other three registers have one each. */
typedef struct {
    unsigned long reg[128];
    unsigned long flags;
    unsigned long vertex_color;
    unsigned long table_color;
    unsigned long density;
} KmShadow;

extern volatile KmShadow kmyFogExtension;

void *memset(void *p, int c, unsigned long n);
int kmiWriteRegister(unsigned long off, unsigned long val);
int kmiSetFogDMA(void *h, unsigned long reg, unsigned long src, unsigned long size);

int kmyInitializeFogTable(void)
{
    unsigned long i;

    i = 0x80;
    do {
        i--;
        kmyFogExtension.reg[i] = 0;
        kmiWriteRegister(0x200 + (i << 2), 0);
    } while (i != 0);
    return 0;
}

int kmyInitializeFog(void)
{
    memset((void *)&kmyFogExtension, 0, sizeof(KmShadow));
    kmyInitializeFogTable();
    return 120;
}

int kmyWriteFogTable(void)
{
    unsigned long i;

    if (kmyFogExtension.flags & 4) {
        kmyFogExtension.flags &= ~4;
        for (i = 0; i < 0x80; i++) {
            kmiWriteRegister(0x200 + (i << 2), kmyFogExtension.reg[i]);
        }
    }
    return 120;
}

void kmyUpdateFogParameter(void)
{
    if (kmyFogExtension.flags & 4) {
        kmyWriteFogTable();
    }
    if (kmyFogExtension.flags & 8) {
        kmyFogExtension.flags &= ~8;
        kmiWriteRegister(0xb4, kmyFogExtension.vertex_color);
    }
    if (kmyFogExtension.flags & 1) {
        kmyFogExtension.flags &= ~1;
        kmiWriteRegister(0xb0, kmyFogExtension.table_color);
    }
    if (kmyFogExtension.flags & 2) {
        kmyFogExtension.flags &= ~2;
        kmiWriteRegister(0xb8, kmyFogExtension.density);
    }
}

int kmyWriteFogDMA(void *a)
{
    volatile unsigned long *reg;
    unsigned long src;

    if (((unsigned long)&kmyFogExtension & 31) == 0) {
        kmiSetFogDMA(a, 0, (unsigned long)&kmyFogExtension, 0x200);
        return 0;
    } else {
        reg = kmyFogExtension.reg;
        src = (unsigned long)reg;
        kmiSetFogDMA(a, 0, (unsigned long)&kmyFogExtension, 0x200);
        return;
    }
}
