/* Kamui2 slot pool at 0x8c52ad68 (0xbb3ac): four 0x8c-byte entries handed out by bit mask. */
typedef struct {
    unsigned long a;
    unsigned long b;
    unsigned long c;
    unsigned long d;
    unsigned long e;
} KmSplit;

typedef struct {
    unsigned long x0;
    unsigned long x4;
    unsigned long x8;
    unsigned long xc;
    unsigned long x10;
    unsigned long x14;
    unsigned long x18;
    unsigned long x1c;
    unsigned long x20;
    unsigned long x24;
    unsigned long x28;
} KmSlotInfo;

typedef struct {
    unsigned long index;
    char pad04[0x18 - 0x04];
    unsigned long x18;
    unsigned long x1c;
    unsigned long x20;
    char pad24[0x88 - 0x24];
    KmSlotInfo *info;
} KmSlot;

typedef struct {
    unsigned long x0;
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

extern KmPool g_8c52ad68;
extern volatile KmRegister g_8c52b120;
extern char g_8c52ac48[];
extern int (*volatile g_8c52ac5c)(void *a, void *b, void *c);
extern volatile KmPair g_8c52ab04;

int kmyGetRenderPacket(KmPool *pool, KmSlotInfo **info);
int kmyiCheckNativeHandle(KmSlot *slot);
int kmyReleaseRenderPacket(KmSlotInfo *info);

int fn_8c0cb3ac(KmPool *p)
{
    KmPool *g;
    int r;

    g = &g_8c52ad68;
    r = (g == p);
    return r;
}

void fn_8c0cb3b6(KmSplit *s)
{
    s->b = s->a / s->e;
    s->c = s->a % s->e;
}

void fn_8c0cb3d0(KmSplit *s)
{
    s->b = s->a % s->d;
    s->c = s->a / s->d;
}

void fn_8c0cb3ea(KmPoolOwner *o)
{
    KmPool *p;
    unsigned long i;

    p = o->pool;
    p->x0 = 0x3b8;
    p->used = 0;
    p->count = 0;
    p->split0 = fn_8c0cb3b6;
    p->split1 = fn_8c0cb3d0;
    p->max = 4;
    for (i = 0; i < p->max; i++) {
        p->slot[i].index = i;
    }
}

int fn_8c0cb420(KmPoolOwner *o)
{
    KmPool *p;
    unsigned long i;

    o->init = fn_8c0cb3ea;
    p = o->pool;
    p->x0 = 0x3b8;
    p->used = 0;
    p->count = 0;
    p->split0 = fn_8c0cb3b6;
    p->split1 = fn_8c0cb3d0;
    p->max = 4;
    for (i = 0; i < p->max; i++) {
        p->slot[i].index = i;
    }
    return 0;
}

int fn_8c0cb45a(KmPool **out)
{
    KmPool *g;

    g = &g_8c52ad68;
    *out = g;
    g_8c52b120.init = fn_8c0cb420;
    return (*g_8c52ac5c)(g_8c52ac48, (void *)&g_8c52b120, g);
}

int fn_8c0cb474(KmSlot *s, unsigned long a, unsigned long b, unsigned long c)
{
    s->info->x28 = g_8c52ab04.a;
    s->info->x24 = g_8c52ab04.b;
    s->x1c = b;
    s->x18 = a;
    s->info->x1c = c;
    if (c != 0) {
        s->info->x24 |= 0x10000;
    }
    return 0;
}

int fn_8c0cb4dc(KmPool *p, KmSlot **out, unsigned long a, unsigned long b, unsigned long c)
{
    KmPool *g;
    KmSlot *s;
    int ok;
    int i;

    g = &g_8c52ad68;
    *out = 0;
    ok = 0;
    if (!fn_8c0cb3ac(p)) {
        return 0xeeee;
    }
    if (g->count < g->max) {
        for (i = 0; i < 4; i++) {
            if ((g->used & (1 << i)) == 0) {
                g->used |= 1 << i;
                s = &g->slot[i];
                g->count++;
                if (kmyGetRenderPacket(g, &s->info) == 0) {
                    fn_8c0cb474(s, a, b, c);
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

int fn_8c0cb578(KmPool *volatile p, KmSlot *s)
{
    KmSlot *t = s;
    KmPool *g = &g_8c52ad68;
    unsigned long idx;

    if (!fn_8c0cb3ac(p) || !kmyiCheckNativeHandle(s)) {
        return 0xeeee;
    }
    idx = t->index;
    if (g->used & (1 << idx)) {
        g->used &= ~(1 << idx);
        g->count--;
    }
    kmyReleaseRenderPacket(t->info);
    t->x1c = 0;
    t->x20 = 0;
    return 0;
}
