/* Kamui2 kmyUseAnotherList: for kinds 1, 3 and 4, sets kind's 4-bit field in *p to use bit 2 when the field it
   depends on is in use, else returns KMY_ERROR. The dead block is inferred; it gives the disc's register order. */
typedef unsigned long KMDWORD;

#define KMY_ERROR 0xeeee

int kmyUseAnotherList(KMDWORD *p, int kind)
{
    int r;
    KMDWORD v;
    if (0.0f) {
        v = 0;
    }
    v = *p;
    switch (kind) {
    case 0:
        r = KMY_ERROR;
        break;
    case 1:
        if (v & 0x3000) {
            v &= 0xffffff4f;
            v |= 0x40;
            r = 0;
        } else {
            r = KMY_ERROR;
        }
        break;
    case 2:
        r = KMY_ERROR;
        break;
    case 3:
        if (v & 0x30) {
            v &= 0xffff4fff;
            v |= 0x4000;
            r = 0;
        } else {
            r = KMY_ERROR;
        }
        break;
    case 4:
        if (v & 0x300) {
            v &= 0xfffcffff;
            v |= 0x40000;
            r = 0;
        } else {
            r = KMY_ERROR;
        }
        break;
    default:
        r = KMY_ERROR;
        break;
    }
    *p = v;
    return r;
}
