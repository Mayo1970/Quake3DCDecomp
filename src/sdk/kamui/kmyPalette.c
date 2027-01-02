/* Kamui2 (0xcb7b4): kmySetPaletteMode sets the PVR palette format. kmyUpdatePalette writes the format if it changed,
   then the changed parts of the palette copy to the PVR palette RAM. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD ram[0x400];
    KMDWORD flags;
    KMDWORD low;
    KMDWORD high;
    KMDWORD format;
} KmyPalette;

extern volatile KmyPalette kmyPaletteExtension;

int kmiWriteRegister(KMDWORD off, KMDWORD val);
void kmyMemCopy(void *dst, void *src, KMDWORD n);

int kmySetPaletteMode(KMDWORD format)
{
    kmiWriteRegister(0x108, format);
    return 0;
}

int kmyUpdatePalette(void)
{
    int i;
    int k;
    int r;
    int n;
    KMDWORD j;

    r = 0;
    if (kmyPaletteExtension.flags & 1) {
        r = kmySetPaletteMode(kmyPaletteExtension.format);
    }
    if (kmyPaletteExtension.flags & 2) {
        /* SHC keeps the counter only with signed casts on the unsigned index. */
        n = 0x400;
        for (j = 0; (int)j < n; j++) {
            kmiWriteRegister(((int)j + 0x400) * 4, kmyPaletteExtension.ram[j]);
        }
    } else if (kmyPaletteExtension.flags & 4) {
        if (kmyPaletteExtension.low) {
            for (i = 0; i < 32; i++) {
                if ((1 << i) & kmyPaletteExtension.low) {
                    k = i * 16;
                    kmyMemCopy((void *)(KMDWORD)(k * 4 + 0xa05f9000), (void *)&kmyPaletteExtension.ram[k], 64);
                }
            }
        }
        if (kmyPaletteExtension.high) {
            for (i = 0; i < 32; i++) {
                if ((1 << i) & kmyPaletteExtension.high) {
                    k = i * 16 + 0x200;
                    kmyMemCopy((void *)(KMDWORD)(k * 4 + 0xa05f9000), (void *)&kmyPaletteExtension.ram[k], 64);
                }
            }
        }
        kmyPaletteExtension.low = 0;
        kmyPaletteExtension.high = 0;
    }
    kmyPaletteExtension.flags = 0;
    return r;
}
