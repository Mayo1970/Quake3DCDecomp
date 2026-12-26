/* Kamui2 kmyAllocateNativeCommandBuffer (0xc9ec0): rounds size up to a multiple of 32, allocates twice that,
   and returns the remapped addresses of area and area + 4. */
typedef unsigned long KMDWORD;
typedef unsigned long *PKMDWORD;

int fn_8c0df088(int type, KMDWORD size, PKMDWORD area);
KMDWORD fn_8c0df0a8(KMDWORD addr);

int kmyAllocateNativeCommandBuffer(KMDWORD size, PKMDWORD first, PKMDWORD second)
{
    KMDWORD area;
    KMDWORD aligned;
    int status;
    /* Dead code; it only steers the compiler's register choice. */
    if (0) {
        *first = 1;
        first += 1;
    }

    aligned = ((size & 31) == 0) ? size : ((size + 32) & ~31);
    *first = 0;
    status = fn_8c0df088(2, aligned * 2, first);
    if (status == 0) {
        area = *first;
        *first = fn_8c0df0a8(area);
        *second = fn_8c0df0a8(area + 4);
    }
    return status;
}
