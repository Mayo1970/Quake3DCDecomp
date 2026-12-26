/* Kamui2 kmySetFlickerFilterMode (0xcb310): sets the flicker filter bits in a native handle's context.
   Bit 17 is set even when on is 0; on controls only bit 18. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD w[10];
} KmyContext;

typedef struct {
    char pad[0x88];
    KmyContext *ctx;
} KmyHandle;

int kmyiCheckNativeHandle(KmyHandle *h);

int kmySetFlickerFilterMode(KmyHandle *h, int on)
{
    KmyContext *c;

    if (kmyiCheckNativeHandle(h) == 0) {
        return 0xeeee;
    }
    c = h->ctx;
    c->w[9] &= 0xfff9ffff;
    c->w[9] |= 0x20000;
    if (on) {
        c->w[9] |= 0x40000;
    }
    return 0;
}
