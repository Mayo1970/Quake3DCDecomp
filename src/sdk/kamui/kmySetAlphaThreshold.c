/* Kamui2 (0xcf0d4): replaces bits 16-23 of the register copy with the low byte of v and stores the copy
   in the context. Returns 0, or 0xeeee before either store if h fails kmyiCheckNativeHandle. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD w[2];
} KmyContext;

typedef struct {
    char pad[0x88];
    KmyContext *ctx;
} KmyHandle;

typedef struct {
    KMDWORD pad00[9];
    KMDWORD write_ctrl;
} KmyDev;

extern volatile KmyDev kmyDisplayExtension;

int kmyiCheckNativeHandle(KmyHandle *h);

int kmySetAlphaThreshold(KmyHandle *h, KMDWORD v)
{
    KmyHandle *p;

    if (kmyiCheckNativeHandle(h) == 0) {
        return 0xeeee;
    }
    p = h;
    kmyDisplayExtension.write_ctrl = (kmyDisplayExtension.write_ctrl & 0xff00ffff) | ((KMDWORD)(v & 0xff) << 16);
    p->ctx->w[1] = kmyDisplayExtension.write_ctrl;
    return 0;
}
