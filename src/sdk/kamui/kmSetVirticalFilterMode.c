/* Kamui2 kmSetVirticalFilterMode (0xa7e9c): picks the vertical filter. Modes 2 and 3 each need a matching display
   mode; without it they change nothing and still return 0. */
typedef struct {
    char pad00[0x0c];
    unsigned long mode;
    unsigned long dither;
    unsigned long antialias;
    unsigned long bpp;
    unsigned long flags;
    long vertical_scale_mode;
    unsigned long vertical_filter_mode;
} KmGlobal;

extern KmGlobal kmiExtension;

int kmyGetDefaultFilterMode(unsigned long mode, unsigned long d, unsigned long *a, long *b);

long kmSetVirticalFilterMode(long mode)
{
    long s;
    unsigned long t;
    long ret;

    s = kmiExtension.vertical_scale_mode;
    t = kmiExtension.vertical_filter_mode;
    switch (mode) {
    case 0:
        ret = 0;
        if (s != 2) {
            s = 0;
            t = 0;
        }
        break;
    case 3:
        ret = 0;
        if ((kmiExtension.mode & 35) == 33) {
            s = 1;
            t = 3;
        }
        break;
    case 1:
        kmyGetDefaultFilterMode(kmiExtension.mode, kmiExtension.antialias, &kmiExtension.antialias, &s);
        t = 1;
        ret = 0;
        break;
    case 2:
        if ((kmiExtension.mode & 35) == 32) {
            t = 2;
            s = 3;
        }
        ret = 0;
        break;
    default:
        ret = 0xeeee;
        break;
    }
    if (kmiExtension.vertical_filter_mode != t) {
        kmiExtension.vertical_scale_mode = s;
        kmiExtension.vertical_filter_mode = t;
        kmiExtension.flags |= 2;
    }
    return ret;
}
