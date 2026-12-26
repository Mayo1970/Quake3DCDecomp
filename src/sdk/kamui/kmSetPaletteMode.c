/* Kamui2 palette functions: they fill the copy in RAM and mark what fn_8c0db7cc must send to the PVR.
   The dead assignments in the bank functions are inferred; the match needs them. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD entry[1024];
} KmPaletteData;

typedef struct {
    KMDWORD ram[1024];
    KMDWORD flags;
    KMDWORD low;
    KMDWORD high;
    KMDWORD format;
} KmyPalette;

#define MODE_CHANGED 1
#define ALL_CHANGED 2
#define BANKS_CHANGED 4

extern volatile KmyPalette g_8c52d0e8;

void kmyMemCopy(void *dst, void *src, KMDWORD n);

int kmSetPaletteMode(int mode)
{
    int ret;

    if (mode & ~3) {
        ret = 0xeeee;
    } else {
        g_8c52d0e8.flags &= ~MODE_CHANGED;
        g_8c52d0e8.format = mode;
        g_8c52d0e8.flags |= MODE_CHANGED;
        ret = 0;
    }
    return ret;
}

int kmSetPaletteData(KmPaletteData *colors)
{
    g_8c52d0e8.flags &= ~ALL_CHANGED;
    kmyMemCopy((void *)g_8c52d0e8.ram, colors, 4096);
    g_8c52d0e8.flags |= ALL_CHANGED;
    return 0;
}

/* colors is a whole palette: the copy starts at the same index in both. */
int kmSetPaletteBankData(int first, int count, KmPaletteData *colors)
{
    int i;
    int start;
    int last;
    int banks;
    int bank;
    int unused;

    g_8c52d0e8.flags &= ~BANKS_CHANGED;
    start = first & 1023;
    if (start + count > 1024) {
        count = 1024 - start;
    }
    kmyMemCopy((void *)&g_8c52d0e8.ram[start], &colors->entry[start], count * 4);
    bank = start >> 4;
    last = (count + start - 1) >> 4;
    banks = last - bank + 1;
    unused = 0;
    for (i = 0; i < banks; i++) {
        if (bank + i >= 32) {
            g_8c52d0e8.high |= 1 << (bank + i - 32);
        } else {
            g_8c52d0e8.low |= 1 << (bank + i);
        }
    }
    g_8c52d0e8.flags |= BANKS_CHANGED;
    return 0;
}

/* Loads one bank of 16 or 256 colors. */
int kmSetPaletteBank(int bank, int count, KMDWORD *colors)
{
    int i;
    int start;
    int index;

    g_8c52d0e8.flags &= ~BANKS_CHANGED;
    if (count == 256) {
        start = 48 & bank;
    } else {
        start = 63 & bank;
    }
    bank = start;
    index = start * 16;
    kmyMemCopy((void *)&g_8c52d0e8.ram[index], colors, count * 4);
    for (i = 0; i < count / 16; i++) {
        if (start + i >= 32) {
            g_8c52d0e8.high |= 1 << (start + i - 32);
        } else {
            g_8c52d0e8.low |= 1 << (start + i);
        }
    }
    g_8c52d0e8.flags |= BANKS_CHANGED;
    return 0;
}

/* Original bug: every bank is copied to bank 0, and no bank is marked as changed. */
int kmSetPaletteEntry4bppMode(int bank, int count, KMDWORD *colors)
{
    int i;
    int banks;

    (void)bank;
    g_8c52d0e8.flags &= ~BANKS_CHANGED;
    banks = count = 32;
    for (i = 0; i < banks; i++) {
        kmyMemCopy((void *)g_8c52d0e8.ram, &colors[i * 16], 64);
    }
    g_8c52d0e8.flags |= BANKS_CHANGED;
    return 0;
}
