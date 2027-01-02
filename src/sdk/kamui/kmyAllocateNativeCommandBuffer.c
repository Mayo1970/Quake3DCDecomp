/* Kamui2 kmyAllocateNativeCommandBuffer (0xc9ec0): rounds size up to a multiple of 32, allocates twice that,
   and returns the remapped addresses of area and area + 4. */
typedef unsigned long KMDWORD;
typedef unsigned long *PKMDWORD;

int kmyAllocateAreaWithAddress(int type, KMDWORD size, PKMDWORD area);
KMDWORD kmyConvertAddress64to32(KMDWORD addr);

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
    status = kmyAllocateAreaWithAddress(2, aligned * 2, first);
    if (status == 0) {
        area = *first;
        *first = kmyConvertAddress64to32(area);
        *second = kmyConvertAddress64to32(area + 4);
    }
    return status;
}
