/* Kamui2 (0xcb49c): resets a native handle to its first buffer, resets the TA and programs its registers. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD a;
    KMDWORD b;
} KmyPair;

typedef struct {
    KMDWORD w[12];
    KmyPair pair[8];
} KmySub;

typedef struct {
    KMDWORD pad[4];
    KMDWORD index;
    KMDWORD pad20;
    KmySub sub;
} KmyHandle;

int kmyiCheckNativeHandle(KmyHandle *h);
int fn_8c0d9e50(KMDWORD off, KMDWORD val);
KMDWORD fn_8c0d9e5a(KMDWORD off);

int fn_8c0db49c(KmyHandle *h)
{
    KmyHandle *p;
    KmySub *s;

    if (kmyiCheckNativeHandle(h) == 0) {
        return 0xeeee;
    }
    p = h;
    s = &p->sub;
    p->index = 0;
    fn_8c0d9e50(8, 1);
    fn_8c0d9e50(8, 0);
    fn_8c0d9e50(0x13c, s->w[8]);
    fn_8c0d9e50(0x140, s->pair[0].a);
    fn_8c0d9e50(0x124, s->w[4]);
    fn_8c0d9e50(0x128, s->w[2]);
    fn_8c0d9e50(0x12c, s->w[6]);
    fn_8c0d9e50(0x130, s->w[5]);
    fn_8c0d9e50(0x164, s->w[7]);
    fn_8c0d9e50(0x144, 0x80000000);
    fn_8c0d9e5a(0x144);
    return 0;
}
