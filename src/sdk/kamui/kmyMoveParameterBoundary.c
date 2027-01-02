/* Kamui2 kmyMoveParameterBoundary (0xca7b4): moves a native handle's parameter boundary by size rounded down to
   32 bytes. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD pad0[4];
    KMDWORD ol_base;
    KMDWORD isp_limit;
    KMDWORD ol_limit;
    KMDWORD pad28[3];
    KMDWORD itp_current;
} KmySub;

typedef struct {
    KMDWORD pad[6];
    KmySub sub;
} KmyHandle;

int kmyiCheckNativeHandle(KmyHandle *h);

int kmyMoveParameterBoundary(KmyHandle *h, int up, KMDWORD size)
{
    int ret;
    KmySub *s;
    KMDWORD b;
    KMDWORD t;
    KMDWORD a;
    KMDWORD d;

    ret = 0;
    if (kmyiCheckNativeHandle(h) == 0) {
        return 0xeeee;
    }
    s = &h->sub;
    b = s->ol_limit;
    t = size + b - 256;
    a = size & ~31;
    if (up) {
        if (t < s->ol_base) {
            d = a;
            goto move;
        }
    } else {
        if (t > s->itp_current) {
            d = -a;
            goto move;
        }
    }
    ret = 0xeeee;
    d = 0;
move:
    b += d;
    s->ol_limit = b;
    s->isp_limit = s->ol_limit - 256;
    return ret;
}
