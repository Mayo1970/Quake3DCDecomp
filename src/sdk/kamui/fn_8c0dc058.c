/* Kamui2 (0xcc058): applies the pending render settings (size strategy); only the background depth and plane go
   to h. dirty is cleared whole, so a change that mask blocks is dropped. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD mask;
    KMDWORD dirty;
    KMDWORD flags[2];
    float depth;
    char pad14[0x78 - 0x14];
    int ycoef;
    KMDWORD shadow_mode;
    KMDWORD shadow_intensity;
    float cull;
    KMDWORD clamp_max;
    KMDWORD clamp_min;
    KMDWORD reg11c;
    KMDWORD y0;
    KMDWORD y1;
    KMDWORD aad4;
} KmyPending;

typedef struct {
    char pad[0x7d8];
    void *handle[2];
} KmyStripState;

extern KmyPending g_8c52b360;
extern KmyStripState g_8c527644;

int kmySetBackGroundDepth(void *h, float depth);
int kmySetBGPlane(void *h);
int kmySetCullingValue(float value);
int kmySetCheapShadowMode(KMDWORD mode, KMDWORD intensity);
int fn_8c0df1d4(int v);
int kmySetColorClampMAX(KMDWORD color);
int kmySetColorClampMIN(KMDWORD color);
int fn_8c0df1b4(KMDWORD v);
int kmySetYCoefficient(void *h, KMDWORD y0, KMDWORD y1);
int fn_8c0df0d4(void *h, KMDWORD v);

int fn_8c0dc058(int idx, void *h)
{
    KmyPending *p;
    KMDWORD changed;
    int i;

    p = &g_8c52b360;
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
        fn_8c0df1d4(p->ycoef);
    }
    if (changed & 0x10) {
        kmySetColorClampMAX(p->clamp_max);
    }
    if (changed & 0x20) {
        kmySetColorClampMIN(p->clamp_min);
    }
    if (changed & 0x40) {
        fn_8c0df1b4(p->reg11c);
    }
    if (changed & 0x80) {
        for (i = 0; i < 2; i++) {
            kmySetYCoefficient(g_8c527644.handle[i], p->y0, p->y1);
        }
    }
    if (changed & 0x800) {
        for (i = 0; i < 2; i++) {
            fn_8c0df0d4(g_8c527644.handle[i], p->aad4);
        }
    }
    return 0;
}
