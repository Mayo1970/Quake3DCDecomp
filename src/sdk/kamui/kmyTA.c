/* Kamui2 slot pool at 0x8c52ad68 (0xbb3ac): four 0x8c-byte entries handed out by bit mask. */
typedef struct {
    unsigned long a;
    unsigned long b;
    unsigned long c;
    unsigned long d;
    unsigned long e;
} KmSplit;

typedef struct {
    unsigned long id;
    unsigned long write_ctrl;
    unsigned long bg_tag;
    unsigned long bg_depth;
    unsigned long write_stride;
    unsigned long clip_x;
    unsigned long clip_y;
    unsigned long antialias;
    unsigned long x20;
    unsigned long scaler;
    unsigned long y_coeff;
} KmSlotInfo;

typedef struct {
    unsigned long index;
    char pad04[0x18 - 0x04];
    unsigned long base;
    unsigned long size;
    unsigned long isp_base;
    char pad24[0x88 - 0x24];
    KmSlotInfo *info;
} KmSlot;

typedef struct {
    unsigned long size;
    unsigned long used;
    unsigned long count;
    unsigned long max;
    void (*split0)(KmSplit *s);
    void (*split1)(KmSplit *s);
    KmSlot slot[4];
} KmPool;

typedef struct KmPoolOwner KmPoolOwner;

struct KmPoolOwner {
    unsigned long x0;
    unsigned long x4;
    KmPool *pool;
    char pad0c[0x14 - 0x0c];
    void (*init)(KmPoolOwner *o);
};

typedef struct {
    char pad00[0x0c];
    int (*init)(KmPoolOwner *o);
} KmRegister;

typedef struct {
    unsigned long a;
    unsigned long b;
} KmPair;

extern KmPool kmyTAExtension;
extern volatile KmRegister kmyTADevice;
extern char kmyDarknessObject[];
extern int (*volatile kmyDeviceRegisterFunc)(void *a, void *b, void *c);
extern volatile KmPair kmyDisplayYCoeff;

int kmyGetRenderPacket(KmPool *pool, KmSlotInfo **info);
int kmyiCheckNativeHandle(KmSlot *slot);
int kmyReleaseRenderPacket(KmSlotInfo *info);

int kmyCheckPoolHandle(KmPool *p)
{
    KmPool *g;
    int r;

    g = &kmyTAExtension;
    r = (g == p);
    return r;
}

void kmyTileIndexToXYColumns(KmSplit *s)
{
    s->b = s->a / s->e;
    s->c = s->a % s->e;
}

void kmyTileIndexToXYRows(KmSplit *s)
{
    s->b = s->a % s->d;
    s->c = s->a / s->d;
}

void kmyResetRenderPool(KmPoolOwner *o)
{
    KmPool *p;
    unsigned long i;

    p = o->pool;
    p->size = 0x3b8;
    p->used = 0;
    p->count = 0;
    p->split0 = kmyTileIndexToXYColumns;
    p->split1 = kmyTileIndexToXYRows;
    p->max = 4;
    for (i = 0; i < p->max; i++) {
        p->slot[i].index = i;
    }
}

int kmyInitRenderPool(KmPoolOwner *o)
{
    KmPool *p;
    unsigned long i;

    o->init = kmyResetRenderPool;
    p = o->pool;
    p->size = 0x3b8;
    p->used = 0;
    p->count = 0;
    p->split0 = kmyTileIndexToXYColumns;
    p->split1 = kmyTileIndexToXYRows;
    p->max = 4;
    for (i = 0; i < p->max; i++) {
        p->slot[i].index = i;
    }
    return 0;
}

int kmyInitializeTA(KmPool **out)
{
    KmPool *g;

    g = &kmyTAExtension;
    *out = g;
    kmyTADevice.init = kmyInitRenderPool;
    return (*kmyDeviceRegisterFunc)(kmyDarknessObject, (void *)&kmyTADevice, g);
}

int kmyiInitializeNativeBuffer(KmSlot *s, unsigned long a, unsigned long b, unsigned long c)
{
    s->info->y_coeff = kmyDisplayYCoeff.a;
    s->info->scaler = kmyDisplayYCoeff.b;
    s->size = b;
    s->base = a;
    s->info->antialias = c;
    if (c != 0) {
        s->info->scaler |= 0x10000;
    }
    return 0;
}

int kmyRegisterNativeBuffer(KmPool *p, KmSlot **out, unsigned long a, unsigned long b, unsigned long c)
{
    KmPool *g;
    KmSlot *s;
    int ok;
    int i;

    g = &kmyTAExtension;
    *out = 0;
    ok = 0;
    if (!kmyCheckPoolHandle(p)) {
        return 0xeeee;
    }
    if (g->count < g->max) {
        for (i = 0; i < 4; i++) {
            if ((g->used & (1 << i)) == 0) {
                g->used |= 1 << i;
                s = &g->slot[i];
                g->count++;
                if (kmyGetRenderPacket(g, &s->info) == 0) {
                    kmyiInitializeNativeBuffer(s, a, b, c);
                    *out = s;
                    ok = 1;
                }
                break;
            }
        }
    }
    if (ok != 1) {
        return 0xeeee;
    }
    return 0;
}

int kmyDeleteNativeBuffer(KmPool *volatile p, KmSlot *s)
{
    KmSlot *t = s;
    KmPool *g = &kmyTAExtension;
    unsigned long idx;

    if (!kmyCheckPoolHandle(p) || !kmyiCheckNativeHandle(s)) {
        return 0xeeee;
    }
    idx = t->index;
    if (g->used & (1 << idx)) {
        g->used &= ~(1 << idx);
        g->count--;
    }
    kmyReleaseRenderPacket(t->info);
    t->size = 0;
    t->isp_base = 0;
    return 0;
}
