/* Kamui2 (0xca368, 164 bytes, speed): stores a count from 1 to 4 in bits 24-26 of w[2] in a handle's context.
   fn_8c0da3c0 reads a word from the handle itself. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD w[8];
} KmyContext;

typedef struct {
    KMDWORD pad[9];
    KMDWORD f36;
} KmySub;

typedef struct {
    KMDWORD pad[6];
    KmySub sub;
    char pad2[0x88 - 24 - sizeof(KmySub)];
    KmyContext *ctx;
} KmyHandle;

int kmyiCheckNativeHandle(KmyHandle *h);

int fn_8c0da368(KmyHandle *h, KMDWORD flags)
{
    KMDWORD n;
    KmyContext *c;
    KmyHandle *p;

    n = 1;
    if (kmyiCheckNativeHandle(h) == 0) {
        return 0xeeee;
    }
    p = h;
    if (flags & 0x2000000) {
        n++;
        if (flags & 0x1000000) {
            n++;
        }
        if ((flags & 0x400000) == 0) {
            n++;
        }
        c = p->ctx;
    } else {
        c = p->ctx;
    }
    c->w[2] &= 0xffffff;
    c->w[2] |= (n & 7) << 24;
    return 0;
}

int fn_8c0da3c0(KmyHandle *h, KMDWORD *out)
{
    KmySub *s;

    if (kmyiCheckNativeHandle(h) == 0) {
        return 0xeeee;
    }
    s = &h->sub;
    *out = s->f36;
    return 0;
}
