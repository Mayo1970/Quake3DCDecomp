/* CRI utility: longword fill from the end, 16 longwords per block. */
typedef unsigned long Uint32;

void UTY_MemsetDword(Uint32 *dst, Uint32 value, Uint32 count)
{
    Uint32 left;

    dst += count;
    left = (count & 15) + 1;
    while (--left) {
        *--dst = value;
    }
    count = (count >> 4) + 1;
    while (--count) {
        *--dst = value;
        *--dst = value;
        *--dst = value;
        *--dst = value;
        *--dst = value;
        *--dst = value;
        *--dst = value;
        *--dst = value;
        *--dst = value;
        *--dst = value;
        *--dst = value;
        *--dst = value;
        *--dst = value;
        *--dst = value;
        *--dst = value;
        *--dst = value;
    }
}
