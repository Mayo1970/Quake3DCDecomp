/* Kamui2 kmyGetDisplayRegionSize (0xb8fac): stores the region grid size for the display flags; w and h may be null. */
int kmyGetDisplayRegionSize(unsigned long flags, long *w, long *h, int big)
{
    long x;
    long y;

    if (big) {
        if (flags & 16) {
            x = 40;
        } else {
            x = 20;
        }
        y = 15;
    } else {
        if (flags & 16) {
            x = 20;
        } else {
            x = 10;
        }
        if (flags & 32) {
            y = 15;
        } else {
            y = 8;
        }
    }
    /* dead block: matches the disc branch layout */
    if (0) { flags += flags; }
    if (w) {
        *w = x;
    }
    if (h) {
        *h = y;
    }
    return 0;
}
