/* Kamui2 display mode lookup; the intro links it without the texture compaction of kmyGarbageCollection.c.
   The dead if (0) block is inferred; the match needs it. */
typedef unsigned long KMDWORD;

long kmyiGetPALExtRatio(long in);

int kmyGetDefaultFilterMode(KMDWORD flags, KMDWORD x, KMDWORD *p, KMDWORD *out)
{
    KMDWORD a[5] = {20, 21, 22, 23, 24};
    KMDWORD b[5] = {30, 31, 32, 33, 34};
    int idx;

    *p = x;
    if (0) { flags += flags; }
    if ((flags & 66) == 66)
        idx = kmyiGetPALExtRatio(flags);
    if (x) {
        if ((flags & 66) == 66) {
            if ((flags & 1) == 1 ? 0 : (flags & 44) == 32 ? 1 : 0)
                *out = b[idx];
            else
                *out = a[idx];
        } else if (flags & 32) {
            if ((flags & 1) == 1 ? 0 : (flags & 44) == 32 ? 1 : 0)
                *out = 2;
            else
                *out = 1;
        } else {
            *out = 4;
        }
    } else if (flags & 1) {
        *out = 0;
    } else if ((flags & 66) == 66) {
        if ((flags & 1) == 1 ? 0 : (flags & 44) == 32 ? 1 : 0)
            *out = b[idx];
        else
            *out = a[idx];
    } else {
        if ((flags & 1) == 1 ? 0 : (flags & 44) == 32 ? 1 : 0)
            *out = 2;
        else
            *out = 1;
    }
    return 0;
}
