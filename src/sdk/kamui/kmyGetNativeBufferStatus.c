/* Kamui2 kmyGetNativeBufferStatus (0xca6b4): copies six buffer words of a native handle. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD a0;
    KMDWORD a4;
    KMDWORD pad8[3];
    KMDWORD a20;
    KMDWORD a24;
    KMDWORD pad28[3];
    KMDWORD a40;
    KMDWORD a44;
} KmySub;

typedef struct {
    KMDWORD pad[6];
    KmySub sub;
} KmyHandle;

typedef struct {
    KMDWORD w[6];
} KmyBufferStatus;

int kmyiCheckNativeHandle(KmyHandle *h);

int kmyGetNativeBufferStatus(KmyHandle *h, KmyBufferStatus *st)
{
    int ret;
    KmySub *s;

    ret = 0xeeee;
    if (kmyiCheckNativeHandle(h) != 0) {
        s = &h->sub;
        if (st != 0) {
            st->w[0] = s->a0;
            st->w[1] = s->a4;
            st->w[2] = s->a20;
            st->w[3] = s->a24;
            st->w[4] = s->a40;
            st->w[5] = s->a44;
            ret = 0;
        }
    }
    return ret;
}
