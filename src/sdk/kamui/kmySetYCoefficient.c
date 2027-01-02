/* Kamui2 kmySetYCoefficient (0xcf1f4): packs two Y coefficients into the shadow word and a handle context. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD w[11];
} KmyContext;

typedef struct {
    char pad[0x88];
    KmyContext *ctx;
} KmyHandle;

extern volatile KMDWORD kmyDisplayYCoeff;

int kmyiCheckNativeHandle(KmyHandle *h);

int kmySetYCoefficient(KmyHandle *h, KMDWORD y0, KMDWORD y1)
{
    KmyHandle *p;

    if (kmyiCheckNativeHandle(h) == 0) {
        return 0xeeee;
    }
    p = h;
    kmyDisplayYCoeff = ((y1 & 0xff) << 8) | (y0 & 0xff);
    p->ctx->w[10] = kmyDisplayYCoeff;
    return 0;
}
