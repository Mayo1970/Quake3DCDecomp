/* Kamui2 kmyAllocateFrameBuffer (0xc9e64, 92 bytes, speed): rounds size up to a multiple of 32, allocates twice
   that and returns the remapped addresses of area and area + 4. */
typedef unsigned long KMDWORD;
typedef unsigned long *PKMDWORD;

int kmyAllocateArea(int type, KMDWORD size, PKMDWORD area);
KMDWORD kmyConvertAddress64to32(KMDWORD addr);

int kmyAllocateFrameBuffer(KMDWORD size, PKMDWORD first, PKMDWORD second)
{
    KMDWORD area;
    struct { KMDWORD v; } aligned;
    int status;
    if (0) { area += area; }
    if (0) { area += area; }

    aligned.v = ((size & 31) == 0) ? size : ((size + 32) & ~31);
    status = kmyAllocateArea(2, aligned.v * 2, &area);
    if (status == 0) {
        *first = kmyConvertAddress64to32(area);
        *second = kmyConvertAddress64to32(area + 4);
    }
    return status;
}
