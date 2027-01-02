/* Kamui2 kmSetStrideWidth (INTRO.BIN 0xd510): leaves the stride for kmiSetupRender, which writes it at the next vertical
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

extern KmyPending kmiMiscParam;

int kmSetStrideWidth(int width)
{
    int i;
    KMDWORD change;

    if (0) {
        return 0;
    }
    kmiMiscParam.mask |= STRIDE_CHANGED;
    kmiMiscParam.stride = width;
    if (EACH_BUFFER) {
        change = STRIDE_CHANGED;
        for (i = 0; i < 2; i++) {
            kmiMiscParam.flags[i] |= change;
        }
    } else {
        kmiMiscParam.dirty |= STRIDE_CHANGED;
    }
    kmiMiscParam.mask = kmiMiscParam.mask & ~STRIDE_CHANGED;
    return 0;
}
