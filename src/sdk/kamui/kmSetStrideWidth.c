/* Kamui2 kmSetStrideWidth (INTRO.BIN 0xd510): leaves the stride for fn_8c0dc058, which writes it at the next vertical
   blank. The constant conditions are inferred from the dead loop on the disc. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD mask;
    KMDWORD dirty;
    KMDWORD flags[2];
    float depth;
    char pad14[0x78 - 0x14];
    int stride;
} KmyPending;

#define STRIDE_CHANGED 8
#define EACH_BUFFER 0

extern KmyPending g_8c52b360;

int kmSetStrideWidth(int width)
{
    int i;
    KMDWORD change;

    if (0) {
        return 0;
    }
    g_8c52b360.mask |= STRIDE_CHANGED;
    g_8c52b360.stride = width;
    if (EACH_BUFFER) {
        change = STRIDE_CHANGED;
        for (i = 0; i < 2; i++) {
            g_8c52b360.flags[i] |= change;
        }
    } else {
        g_8c52b360.dirty |= STRIDE_CHANGED;
    }
    g_8c52b360.mask = g_8c52b360.mask & ~STRIDE_CHANGED;
    return 0;
}
