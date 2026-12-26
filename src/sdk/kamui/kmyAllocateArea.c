/* Kamui2 kmyAllocateArea (0xb7b7c): picks one of two allocators by flag bit 0 and its kind by bit 1.
   It passes fit = 1 only if kmytex_TW isn't 1 and fn_8c0dc018 gives lo < hi. */
extern long kmytex_TW;

int fn_8c0dc018(unsigned long *a, unsigned long *b);
int fn_8c0dbc8a(int kind, void *a, void *b, int fit);
int fn_8c0dbb78(int kind, void *a, void *b, int fit);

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
            r = fn_8c0dbc8a(kind, a, b, 0);
        } else {
            r = fn_8c0dbb78(kind, a, b, 0);
        }
    } else {
        fn_8c0dc018(&lo, &hi);
        if (lo < hi) {
            if ((flags & 1) != 0) {
                r = fn_8c0dbc8a(kind, a, b, 1);
            } else {
                r = fn_8c0dbb78(kind, a, b, 1);
            }
        } else {
            if ((flags & 1) != 0) {
                r = fn_8c0dbc8a(kind, a, b, 0);
            } else {
                r = fn_8c0dbb78(kind, a, b, 0);
            }
        }
    }
    return r;
}
