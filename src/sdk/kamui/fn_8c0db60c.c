/* Kamui2 (0xcb60c): like fn_8c0db538, but renders to base + 0x1000000, with stride in 16-bit pixels.
   Returns 0xeeee if g_8c52ab68 is nonzero, where fn_8c0db538 only skips the buffer base. */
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

extern KmyState g_8c52ad68;
extern volatile KMDWORD g_8c52ab68;

int kmyiCheckNativeHandle(KmyHandle *h);
int fn_8c0d9e50(KMDWORD off, KMDWORD val);
int kmyResetRenderer(void);

int fn_8c0db60c(KmyHandle *h, KMDWORD base, KMDWORD stride)
{
    KmyHandle *p;
    KmyContext *c;
    KMDWORD *s;
    KMDWORD old;
    KmyState *g;
    KMDWORD t;

    if (kmyiCheckNativeHandle(h) == 0) {
        return 0xeeee;
    }
    if (g_8c52ab68 != 0) {
        return 0xeeee;
    }
    p = h;
    s = p->sub;
    c = p->ctx;
    g = &g_8c52ad68;
    old = g->flicker;
    g->flicker = c->w[9] & 0xffff;
    if (old != g->flicker) {
        kmyResetRenderer();
    }
    t = (stride << 4) >> 6;
    fn_8c0d9e50(44, s[3]);
    fn_8c0d9e50(32, s[2]);
    fn_8c0d9e50(0xf4, c->w[9]);
    fn_8c0d9e50(0x118, c->w[10]);
    fn_8c0d9e50(72, c->w[1]);
    fn_8c0d9e50(0x8c, c->w[2]);
    fn_8c0d9e50(0x88, c->w[3] & ~15);
    fn_8c0d9e50(104, c->w[5]);
    fn_8c0d9e50(108, c->w[6]);
    fn_8c0d9e50(76, t);
    fn_8c0d9e50(96, base + 0x1000000);
    fn_8c0d9e50(20, 1);
    return 0;
}
