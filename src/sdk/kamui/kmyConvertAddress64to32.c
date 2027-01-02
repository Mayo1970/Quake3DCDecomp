/* Kamui2 (0xcf0a8): separates interleaved 32-bit words. Within each 8 MB block, even words go to
   the lower 4 MB and odd words to the upper 4 MB. x is a byte offset below 0x1000000. */
typedef unsigned long KMDWORD;

KMDWORD kmyConvertAddress64to32(KMDWORD x)
{
    KMDWORD r;

    r = ((x & ~7) >> 1) + (x & 3);
    if (x & 4) {
        r += 0x400000;
    }
    if (x >= 0x800000) {
        r += 0x400000;
    }
    return r;
}
