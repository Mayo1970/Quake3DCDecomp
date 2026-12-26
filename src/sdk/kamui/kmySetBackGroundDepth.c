/* Kamui2 kmySetBackGroundDepth (0xcf12c): stores the float bits of the depth in a native handle context. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD w[4];
} KmyContext;

typedef struct {
    char pad[0x88];
    KmyContext *ctx;
} KmyHandle;

int kmyiCheckNativeHandle(KmyHandle *h);

int kmySetBackGroundDepth(KmyHandle *h, float depth)
{
    KmyHandle *p;
    KmyContext *c;

    if (kmyiCheckNativeHandle(h) == 0) {
        return 0xeeee;
    }
    p = h;
    c = p->ctx;
    c->w[3] = *(KMDWORD *)&depth;
    return 0;
}
