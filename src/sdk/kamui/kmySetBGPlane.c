/* Kamui2 kmySetBGPlane (0xba224): converts the plane, then writes it with the global BG settings. */
typedef struct {
    unsigned long x0;
    unsigned long x4;
    unsigned long x8;
} KmBG;

extern KmBG g_8c52aca0;

int fn_8c0da3c0(void *p, unsigned long *out);
int kmyCopyToFrameBuffer(unsigned long v, unsigned long *dst, unsigned long n);
int fn_8c0da368(void *p, unsigned long v);

int kmySetBGPlane(void *p)
{
    KmBG *g = &g_8c52aca0;
    unsigned long v;

    fn_8c0da3c0(p, &v);
    kmyCopyToFrameBuffer(v, &g->x8, g->x4);
    return fn_8c0da368(p, g->x8);
}
