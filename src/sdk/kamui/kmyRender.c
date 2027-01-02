/* Kamui2 kmyRender (0xcac24): render pixel format and dither mode of a native handle. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD w0;
    KMDWORD write_ctrl;
} KmyContext;

typedef struct {
    char pad[0x88];
    KmyContext *ctx;
} KmyHandle;

int kmyiCheckNativeHandle(KmyHandle *h);

int kmySetRenderBpp(KmyHandle *h, int bpp)
{
    KMDWORD v;
    KmyContext *c;
    KmyHandle *p;

    if (kmyiCheckNativeHandle(h) == 0) {
        return 0xeeee;
    }
    p = h;
    c = p->ctx;
    switch (bpp) {
    case 3:
        v = 3;
        break;
    case 0:
        v = 1;
        break;
    case 1:
        v = 0;
        break;
    case 2:
        v = 2;
        break;
    case 4:
        v = 4;
        break;
    case 5:
        v = 6;
        break;
    default:
        v = 1;
        break;
    }
    c->write_ctrl = (c->write_ctrl & ~7) | (v & 7);
    return 0;
}

int kmySetDitherMode(KmyHandle *h, int on)
{
    KmyContext *c;

    if (kmyiCheckNativeHandle(h) == 0) {
        return 0xeeee;
    }
    c = h->ctx;
    if (on) {
        c->write_ctrl |= 8;
    } else {
        c->write_ctrl &= ~8;
    }
    return 0;
}
