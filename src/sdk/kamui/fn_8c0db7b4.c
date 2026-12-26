/* Kamui2 (0xcb7b4): fn_8c0db7b4 sets the PVR palette format. fn_8c0db7cc writes the format if it changed,
   then the changed parts of the palette copy to the PVR palette RAM. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD ram[0x400];
    KMDWORD flags;
    KMDWORD low;
    KMDWORD high;
    KMDWORD format;
} KmyPalette;

extern volatile KmyPalette g_8c52d0e8;

int fn_8c0d9e50(KMDWORD off, KMDWORD val);
void kmyMemCopy(void *dst, void *src, KMDWORD n);

int fn_8c0db7b4(KMDWORD format)
{
    fn_8c0d9e50(0x108, format);
    return 0;
}

int fn_8c0db7cc(void)
{
    int i;
    int k;
    int r;
    int n;
    KMDWORD j;

    r = 0;
    if (g_8c52d0e8.flags & 1) {
        r = fn_8c0db7b4(g_8c52d0e8.format);
    }
    if (g_8c52d0e8.flags & 2) {
        /* SHC keeps the counter only with signed casts on the unsigned index. */
        n = 0x400;
        for (j = 0; (int)j < n; j++) {
            fn_8c0d9e50(((int)j + 0x400) * 4, g_8c52d0e8.ram[j]);
        }
    } else if (g_8c52d0e8.flags & 4) {
        if (g_8c52d0e8.low) {
            for (i = 0; i < 32; i++) {
                if ((1 << i) & g_8c52d0e8.low) {
                    k = i * 16;
                    kmyMemCopy((void *)(KMDWORD)(k * 4 + 0xa05f9000), (void *)&g_8c52d0e8.ram[k], 64);
                }
            }
        }
        if (g_8c52d0e8.high) {
            for (i = 0; i < 32; i++) {
                if ((1 << i) & g_8c52d0e8.high) {
                    k = i * 16 + 0x200;
                    kmyMemCopy((void *)(KMDWORD)(k * 4 + 0xa05f9000), (void *)&g_8c52d0e8.ram[k], 64);
                }
            }
        }
        g_8c52d0e8.low = 0;
        g_8c52d0e8.high = 0;
    }
    g_8c52d0e8.flags = 0;
    return r;
}
