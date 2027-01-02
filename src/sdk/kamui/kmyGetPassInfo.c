/* Kamui2 (0xb912c): stores pass n's ISP/TSP word in *info with bit 28 cleared, and returns 0.
   If the handle check fails or n is out of range, returns 0xeeee and leaves *info alone. */
typedef unsigned long KMDWORD;
typedef struct { KMDWORD flags; KMDWORD start; } KmyPass;
typedef struct { KMDWORD x0,w,h,npass; char pad10[0x48-0x10]; KmyPass pass[8]; } KmyHandle;
int kmyiCheckNativeHandle(KmyHandle *h);
int kmyGetPassInfo(KmyHandle *h, KMDWORD n, KMDWORD *info)
{
    KmyHandle *p;

    if (kmyiCheckNativeHandle(h) != 0) {
        p = h;
        if (n < p->npass) {
            *info = p->pass[n].flags;
            *info &= 0xefffffff;
            goto done;
        }
    }
    return 0xeeee;
done:
    return 0;
}
