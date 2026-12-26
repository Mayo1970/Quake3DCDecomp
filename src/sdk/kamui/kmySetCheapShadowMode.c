/* Kamui2 kmySetCheapShadowMode (0xcf16c): writes the cheap shadow mode and intensity register. */
typedef unsigned long KMDWORD;

#define CHEAP_SHADOW_REG 0x74

int fn_8c0d9e50(KMDWORD off, KMDWORD val);

int kmySetCheapShadowMode(KMDWORD mode, KMDWORD intensity)
{
    fn_8c0d9e50(CHEAP_SHADOW_REG, (mode << 8) | (intensity & 0xff));
    return 0;
}
