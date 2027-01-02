/* Kamui2 kmySetBGPlane (0xba224): converts the plane, then writes it with the global BG settings. */
typedef struct {
    unsigned long x0;
    unsigned long size;
    unsigned long isp;
} KmBG;

extern KmBG kmyBGPlaneExtension;

int kmyGetBGPlaneBase(void *p, unsigned long *out);
int kmyCopyToFrameBuffer(unsigned long v, unsigned long *dst, unsigned long n);
int kmySetSkipCount(void *p, unsigned long v);

int kmySetBGPlane(void *p)
{
    KmBG *g = &kmyBGPlaneExtension;
    unsigned long v;

    kmyGetBGPlaneBase(p, &v);
    kmyCopyToFrameBuffer(v, &g->isp, g->size);
    return kmySetSkipCount(p, g->isp);
}
