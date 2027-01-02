/* Kamui2 kmyAllocateArea (0xb7b7c): picks one of two allocators by flag bit 0 and its kind by bit 1.
   It passes fit = 1 only if kmytex_TW isn't 1 and kmytex_GetfreememEx gives lo < hi. */
extern long kmytex_TW;

int kmytex_GetfreememEx(unsigned long *a, unsigned long *b);
int kmytex_TXalloc2(int kind, void *a, void *b, int fit);
int kmytex_TXalloc(int kind, void *a, void *b, int fit);

int kmyAllocateArea(unsigned long flags, void *a, void *b)
{
    unsigned long lo;
    unsigned long hi;
    int kind;
    int r;

    kind = 0;
    if (flags & 2) {
        kind = 2;
    }
    if (kmytex_TW == 1) {
        if ((flags & 1) != 0) {
            r = kmytex_TXalloc2(kind, a, b, 0);
        } else {
            r = kmytex_TXalloc(kind, a, b, 0);
        }
    } else {
        kmytex_GetfreememEx(&lo, &hi);
        if (lo < hi) {
            if ((flags & 1) != 0) {
                r = kmytex_TXalloc2(kind, a, b, 1);
            } else {
                r = kmytex_TXalloc(kind, a, b, 1);
            }
        } else {
            if ((flags & 1) != 0) {
                r = kmytex_TXalloc2(kind, a, b, 0);
            } else {
                r = kmytex_TXalloc(kind, a, b, 0);
            }
        }
    }
    return r;
}
