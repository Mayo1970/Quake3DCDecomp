/* Kamui2 (0xcc058): applies the pending render settings (size strategy); only the background depth and plane go
   to h. dirty is cleared whole, so a change that mask blocks is dropped. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD mask;
    KMDWORD dirty;
    KMDWORD flags[2];
    float depth;
    char pad14[0x78 - 0x14];
    int stride;
    KMDWORD shadow_mode;
    KMDWORD shadow_intensity;
    float cull;
    KMDWORD clamp_max;
    KMDWORD clamp_min;
    KMDWORD punch_through;
    KMDWORD y0;
    KMDWORD y1;
    KMDWORD alpha_threshold;
} KmyPending;

typedef struct {
    char pad[0x7d8];
    void *handle[2];
} KmyStripState;

extern KmyPending kmiMiscParam;
extern KmyStripState kmiExtension;

int kmySetBackGroundDepth(void *h, float depth);
int kmySetBGPlane(void *h);
int kmySetCullingValue(float value);
int kmySetCheapShadowMode(KMDWORD mode, KMDWORD intensity);
int kmySetStrideWidth(int v);
int kmySetColorClampMAX(KMDWORD color);
int kmySetColorClampMIN(KMDWORD color);
int kmySetPunchThroughThreshold(KMDWORD v);
int kmySetYCoefficient(void *h, KMDWORD y0, KMDWORD y1);
int kmySetAlphaThreshold(void *h, KMDWORD v);

int kmiSetupRender(int idx, void *h)
{
    KmyPending *p;
    KMDWORD changed;
    int i;

    p = &kmiMiscParam;
    changed = p->dirty;
    changed &= ~p->mask;
    p->dirty = 0;
    if (p->flags[idx] & 1) {
        kmySetBackGroundDepth(h, p->depth);
        kmySetBGPlane(h);
        p->flags[idx] &= ~1;
    }
    if (changed & 2) {
        kmySetCullingValue(p->cull);
    }
    if (changed & 4) {
        kmySetCheapShadowMode(p->shadow_mode, p->shadow_intensity);
    }
    if (changed & 8) {
        kmySetStrideWidth(p->stride);
    }
    if (changed & 0x10) {
        kmySetColorClampMAX(p->clamp_max);
    }
    if (changed & 0x20) {
        kmySetColorClampMIN(p->clamp_min);
    }
    if (changed & 0x40) {
        kmySetPunchThroughThreshold(p->punch_through);
    }
    if (changed & 0x80) {
        for (i = 0; i < 2; i++) {
            kmySetYCoefficient(kmiExtension.handle[i], p->y0, p->y1);
        }
    }
    if (changed & 0x800) {
        for (i = 0; i < 2; i++) {
            kmySetAlphaThreshold(kmiExtension.handle[i], p->alpha_threshold);
        }
    }
    return 0;
}
