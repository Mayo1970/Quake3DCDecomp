/* Kamui2 (0xcb538): programs the render registers from a native handle and info's buffer, then starts the
   render. If flicker changes, it resets the renderer first. flicker must stay non-volatile. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD w[11];
} KmyContext;

typedef struct {
    KMDWORD w[12];
} KmyBufferInfo;

typedef struct {
    KMDWORD pad[4];
    KMDWORD index;
    KMDWORD pad20;
    KMDWORD sub[4];
    char pad28[0x88 - 0x28];
    KmyContext *ctx;
} KmyHandle;

typedef struct {
    char pad[0x3b4];
    KMDWORD flicker;
} KmyState;

extern KmyState kmyTAExtension;
extern volatile KMDWORD kmyDisplayStripBufferOn;

int kmyiCheckNativeHandle(KmyHandle *h);
int kmiWriteRegister(KMDWORD off, KMDWORD val);
int kmyResetRenderer(void);

int kmyStartRender(KmyHandle *h, KmyBufferInfo *info)
{
    KmyHandle *p;
    KmyBufferInfo *q;
    KmyContext *c;
    KMDWORD *s;
    KMDWORD old;
    KmyState *g;

    if (kmyiCheckNativeHandle(h) == 0) {
        return 0xeeee;
    }
    if (info == 0) {
        return 0xeeee;
    }
    p = h;
    q = info;
    s = p->sub;
    c = p->ctx;
    g = &kmyTAExtension;
    old = g->flicker;
    g->flicker = c->w[9] & 0xffff;
    if (old != g->flicker) {
        kmyResetRenderer();
    }
    kmiWriteRegister(44, s[3]);
    kmiWriteRegister(32, s[2]);
    kmiWriteRegister(0xf4, c->w[9]);
    kmiWriteRegister(0x118, c->w[10]);
    kmiWriteRegister(72, c->w[1]);
    kmiWriteRegister(0x8c, c->w[2]);
    kmiWriteRegister(0x88, c->w[3] & ~15);
    kmiWriteRegister(104, c->w[5]);
    kmiWriteRegister(108, c->w[6]);
    kmiWriteRegister(76, q->w[11]);
    if (kmyDisplayStripBufferOn == 0) {
        kmiWriteRegister(96, q->w[7]);
    }
    kmiWriteRegister(20, 1);
    return 0;
}
