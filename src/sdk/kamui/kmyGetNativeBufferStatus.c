/* Kamui2 kmyGetNativeBufferStatus (0xca6b4): copies six buffer words of a native handle. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD base;
    KMDWORD size;
    KMDWORD pad8[3];
    KMDWORD isp_limit;
    KMDWORD ol_limit;
    KMDWORD pad28[3];
    KMDWORD itp_current;
    KMDWORD opb_current;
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
            st->w[0] = s->base;
            st->w[1] = s->size;
            st->w[2] = s->isp_limit;
            st->w[3] = s->ol_limit;
            st->w[4] = s->itp_current;
            st->w[5] = s->opb_current;
            ret = 0;
        }
    }
    return ret;
}
