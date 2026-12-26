/* Kamui2 kmyClip (0xca1b0): pixel clipping X and Y of a native handle. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD w[8];
} KmyContext;

typedef struct {
    char pad[0x88];
    KmyContext *ctx;
} KmyHandle;

int kmyiCheckNativeHandle(KmyHandle *h);

int kmySetPixelClippingX(KmyHandle *h, KMDWORD min, KMDWORD max)
{
    KmyContext *c;

    if (kmyiCheckNativeHandle(h) == 0) {
        return 0xeeee;
    }
    c = h->ctx;
    c->w[5] = ((max & 0x7ff) << 16) | (min & 0x7ff);
    return 0;
}

int kmySetPixelClippingY(KmyHandle *h, KMDWORD min, KMDWORD max)
{
    KmyContext *c;

    if (kmyiCheckNativeHandle(h) == 0) {
        return 0xeeee;
    }
    c = h->ctx;
    c->w[6] = ((max & 0x7ff) << 16) | (min & 0x7ff);
    return 0;
}
