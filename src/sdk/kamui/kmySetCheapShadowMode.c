/* Kamui2 kmySetCheapShadowMode (0xcf16c): writes the cheap shadow mode and intensity register. */
typedef unsigned long KMDWORD;

#define CHEAP_SHADOW_REG 0x74

int kmiWriteRegister(KMDWORD off, KMDWORD val);

int kmySetCheapShadowMode(KMDWORD mode, KMDWORD intensity)
{
    kmiWriteRegister(CHEAP_SHADOW_REG, (mode << 8) | (intensity & 0xff));
    return 0;
}
