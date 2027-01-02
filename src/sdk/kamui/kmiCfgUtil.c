/* Kamui2 pass setup and native buffers (0xbd030..0xbdb54).
   The dead if (0) and if (0.0f) blocks are inferred; the match needs them. */

typedef struct {
    unsigned long xmin;
    unsigned long ymin;
    unsigned long xmax;
    unsigned long ymax;
} KmRect;

typedef struct {
    char pad00[0x0c];
    unsigned long width;
    unsigned long height;
    char pad14[0x18 - 0x14];
    unsigned long flags;
    unsigned long addr;
} KmSurf;

typedef struct {
    unsigned long x0[6];
    float depth;
    unsigned long x1c[18];
} KmRegs;

typedef struct KmQue KmQue;

struct KmQue {
    unsigned long used;
    unsigned long id;
    unsigned long render_kind;
    KmQue *prev;
    KmQue *next;
    unsigned long state;
    unsigned long last_state;
    unsigned long vbuf;
    unsigned long nbuf;
    unsigned long fb;
    unsigned long target_fb;
    unsigned long wait_vsync_count;
    unsigned long dither;
    unsigned long odd_field;
    unsigned long wait_vsync;
    unsigned long handle;
    KmSurf *surface;
    unsigned long list_addr[8][5];
    unsigned long list_size[8][5];
    unsigned long list_mask[8];
    unsigned long clip_xmin;
    unsigned long clip_ymin;
    unsigned long clip_xmax;
    unsigned long clip_ymax;
    KmRect region;
    unsigned long bpp;
    unsigned long bg_changed;
    KmRegs bg_plane;
};

typedef struct {
    unsigned long w[5];
} KmListPtr;

typedef struct {
    KmListPtr r[8];
} KmListBuf;

typedef struct {
    char pad000[0x0c];
    unsigned long mode;
    char pad010[0x14 - 0x10];
    unsigned long antialias;
    unsigned long bpp;
    char pad01c[0x20 - 0x1c];
    unsigned long vertical_scale_mode;
    char pad024[0x28 - 0x24];
    unsigned long flicker_filter;
    unsigned long strip_buffer;
    unsigned long max_bank;
    unsigned long ListType;
    unsigned long GlobalParamSize;
    unsigned long VertexType;
    unsigned long VertexBank;
    unsigned long nCurrentPass;
    unsigned long nMaxPass;
    unsigned long list_flags;
    char pad050[0x70 - 0x50];
    unsigned long global_param;
    char pad074[0xb0 - 0x74];
    unsigned long current_ptr[8][5];
    unsigned long bank_ptr[8];
    KmListBuf list_base[8];
    unsigned long bank_base[8][5];
    unsigned long direct_list[8];
    unsigned long VertexBufferSize[8][5];
    unsigned long separate_passes;
    unsigned long ta_pool;
    unsigned long handle[2];
    unsigned long fb_handle[4];
    char pad7f0[0x7f4 - 0x7f0];
    unsigned long wait_vsync_count;
    unsigned long vram_size;
    unsigned long texture_size;
    unsigned long native_size;
    unsigned long fb_size;
    unsigned long clip_xmin;
    unsigned long clip_ymin;
    unsigned long clip_xmax;
    unsigned long clip_ymax;
    unsigned long region_xmin;
    unsigned long region_ymin;
    unsigned long region_xmax;
    unsigned long region_ymax;
    KmRect *region_rect;
    unsigned long nCurrentTimeOutCount;
    unsigned long nRenderTimeOutCount;
    unsigned long nOBJOverflowCount;
    unsigned long nParamOverflowCount;
    unsigned long native_status;
    char pad840[0x854 - 0x840];
    unsigned long MaxVertexSize[8][5];
    unsigned long nLastDMATime[8];
    unsigned long nLastRenderTime[8];
    unsigned long dma_start_time;
    unsigned long render_time_index;
    unsigned long blanked;
    unsigned long vblank_count;
    char pad944[0x954 - 0x944];
    unsigned long wait_vsync;
    char pad958[0x95c - 0x958];
    unsigned long dwReason;
} KmGlobal;

typedef struct {
    unsigned long type;
    unsigned long depth;
    unsigned long format;
    unsigned long width;
    unsigned long height;
    unsigned long size;
    unsigned long flags;
    unsigned long addr;
} KmFbSurf;

typedef struct {
    void *pCurrentPtr;
    void *global;
    void *pCurrentListState;
    void *ppBuffer;
    void *pFirstPassPtr;
    unsigned long nMaxBank;
    void *pPassInfo;
} KmDesc;

typedef struct {
    unsigned long dwRegionArrayFlag;
    unsigned long pVertexBuffer;
    unsigned long nVertexBufferSize;
    unsigned long nDirectTransferList;
    float f[5];
    char pad24[0x38 - 0x24];
} KmPass;

typedef struct {
    unsigned long size;
    unsigned long flags;
    KmFbSurf **surf;
    unsigned long nsurfs;
    unsigned long nStripBufferHeight;
    unsigned long nTextureMemorySize;
    unsigned long nNumOfTextureStruct;
    unsigned long nNumOfSmallVQStruct;
    unsigned long pTextureWork;
    KmDesc *desc;
    unsigned long nNumOfVertexBank;
    unsigned long pVertexBuffer;
    unsigned long nVertexBufferSize;
    unsigned long nPassDepth;
    KmPass pass[8];
} KmFb;

typedef void (*KmFunc)(void);

extern KmGlobal kmiExtension;

int kmyReleaseFrameBufferHandle(unsigned long a);
int kmyCreateRegionArray(unsigned long a);
int kmySetRegionArrayCallback(unsigned long h, KmFunc f);
int kmySetVirticalFilterMode(unsigned long h, unsigned long a);

int kmyAllocateNativeCommandBuffer(unsigned long n, unsigned long *a, unsigned long *b);
int kmyRegisterNativeBuffer(unsigned long h, unsigned long *out, unsigned long buf, unsigned long n, unsigned long m);
int kmySetRegionArrayCallback(unsigned long h, KmFunc f);
void kmiHolizontalStripBufferArray(void *p);
void kmiVRightArray(void *p);
int kmyGetDisplayRegionSize(unsigned long a, unsigned long *w, unsigned long *h, unsigned long b);
int kmySetPassDepth(unsigned long h, unsigned long w, unsigned long hh, unsigned long n);
int kmyGeneratePassInfo(unsigned long *info, unsigned long a, unsigned long b, unsigned long c, unsigned long d, unsigned long e);
void kmyEnablePassInfoZClear(unsigned long *info);
void kmyDisablePassInfoZClear(unsigned long *info);
void kmyEnablePassInfoPreSort(unsigned long *info);
void kmyDisablePassInfoPreSort(unsigned long *info);
int kmyUseAnotherList(unsigned long *info, unsigned long n);
int kmySetPassInfo(unsigned long h, unsigned long n, unsigned long info);
int kmyCreateRegionArray(unsigned long h);
void kmyInitializeBGPlane(unsigned long h);
int kmySetVirticalFilterMode(unsigned long h, unsigned long a);

int kmiSetNativeBufferInfo(KmFb *c)
{
    unsigned long i;
    unsigned long j;
    unsigned long k;
    int r;
    unsigned long info;
    unsigned long w;
    unsigned long h;
    unsigned long ncb[2];
    unsigned long mode[5];
    for (i = 0; i < 2; i++) {
        kmiExtension.handle[i] = 0;
    }
    r = kmyAllocateNativeCommandBuffer(kmiExtension.native_size >> 1, &ncb[0], &ncb[1]);
    if (r != 0) {
        return r;
    }
    for (i = 0; i < 2; i++) {
        kmyRegisterNativeBuffer(kmiExtension.ta_pool, &kmiExtension.handle[i], ncb[i], kmiExtension.native_size >> 1,
            kmiExtension.antialias);
        if (!(c->flags & 2)) {
            kmySetRegionArrayCallback(kmiExtension.handle[i], (KmFunc)kmiVRightArray);
        } else {
            kmySetRegionArrayCallback(kmiExtension.handle[i], (KmFunc)kmiHolizontalStripBufferArray);
        }
        kmyGetDisplayRegionSize(kmiExtension.mode, &w, &h, kmiExtension.antialias);
        kmySetPassDepth(kmiExtension.handle[i], w, h, c->nPassDepth);
        for (j = 0; j < c->nPassDepth; j++) {
            for (k = 0; k < 5; k++) {
                if (c->pass[j].f[k] == 0.0f) {
                    if ((c->flags & 0x10) && c->pass[j].nDirectTransferList == k) {
                        mode[k] = 3;
                    } else {
                        mode[k] = 0;
                    }
                } else {
                    switch (k) {
                    case 0:
                    case 4:
                    case 2:
                        if (c->pass[j].f[k] > 50.0f) {
                            mode[k] = 3;
                        } else {
                            mode[k] = 2;
                        }
                        break;
                    default:
                        mode[k] = 1;
                        break;
                    }
                }
            }
            kmyGeneratePassInfo(&info, mode[0], mode[1], mode[2], mode[3], mode[4]);
            if (j != 0) {
                kmyDisablePassInfoZClear(&info);
            } else {
                kmyEnablePassInfoZClear(&info);
            }
            if (c->pass[j].dwRegionArrayFlag & 1) {
                kmyEnablePassInfoPreSort(&info);
            } else {
                kmyDisablePassInfoPreSort(&info);
            }
            if (c->pass[j].dwRegionArrayFlag & 0x80) {
                if (c->pass[j].dwRegionArrayFlag & 0x10) {
                    if (mode[3] != 0) {
                        kmyUseAnotherList(&info, 1);
                    }
                } else if ((c->pass[j].dwRegionArrayFlag & 0x20) && mode[1] != 0) {
                    kmyUseAnotherList(&info, 3);
                }
                if ((c->pass[j].dwRegionArrayFlag & 0x40) && mode[4] != 0) {
                    kmyUseAnotherList(&info, 4);
                }
            }
            kmySetPassInfo(kmiExtension.handle[i], j, info);
        }
        kmyCreateRegionArray(kmiExtension.handle[i]);
        kmyInitializeBGPlane(kmiExtension.handle[i]);
    }
    if (kmiExtension.strip_buffer != 0) {
        for (i = 0; i < 2; i++) {
            kmySetVirticalFilterMode(kmiExtension.handle[i], 0);
        }
    }
    return 0;
}

int kmiSetVertexBufferBase(KmFb *c)
{
    unsigned long base;
    KmDesc *d;
    float f[5];
    unsigned long k;
    float *p;
    unsigned long i;
    unsigned long addr;
    unsigned long len;
    unsigned long j;
    unsigned long size;
    d = c->desc;
    kmiExtension.nMaxPass = c->nPassDepth;
    base = c->pVertexBuffer;
    size = c->nVertexBufferSize;
    base = (base + 31) & ~31;
    size = size - (base & 31);
    if (c->flags & 0x10) {
        kmiExtension.max_bank = d->nMaxBank = 1;
    } else {
        kmiExtension.max_bank = d->nMaxBank = c->nNumOfVertexBank;
        size = (size / c->nNumOfVertexBank) & ~31;
    }
    for (i = 0; i < kmiExtension.max_bank; i++) {
        kmiExtension.bank_ptr[i] = (unsigned long)kmiExtension.list_base[i].r[0].w;
        for (j = 0; j < c->nPassDepth; j = j + 1) {
            for (k = 0; k < 5; k++) {
                kmiExtension.list_base[i].r[j].w[k] = 0;
            }
        }
    }
    if (c->flags & 0x40) {
        kmiExtension.separate_passes = 1;
        for (j = 0; j < c->nPassDepth; j++) {
            kmiExtension.direct_list[j] = c->pass[j].nDirectTransferList;
            for (k = 0; k < 5; k++) {
                f[k] = 0.0f;
            }
            for (k = 0; k < 5; k++) {
                if (c->flags & 0x10) {
                    if (c->pass[j].nDirectTransferList != k) {
                        f[k] = c->pass[j].f[k];
                    }
                } else {
                    f[k] = c->pass[j].f[k];
                }
            }
            addr = c->pass[j].pVertexBuffer;
            len = c->pass[j].nVertexBufferSize;
            if (!(c->flags & 0x10)) {
                len = len / c->nNumOfVertexBank;
            }
            len &= ~31;
            for (k = 0; k < 5; k++) {
                kmiExtension.VertexBufferSize[j][k] = (unsigned long)(f[k] * (float)len / 100.0f) & ~31;
            }
            for (i = 0; i < kmiExtension.max_bank; i++) {
                for (k = 0; k < 5; k++) {
                    if ((c->flags & 0x10) && k == c->pass[j].nDirectTransferList) {
                        kmiExtension.list_base[i].r[j].w[k] = 0x10000000;
                    } else {
                        kmiExtension.list_base[i].r[j].w[k] = addr;
                        addr += kmiExtension.VertexBufferSize[j][k];
                    }
                }
            }
            for (k = 0; k < 5; k++) {
                kmiExtension.current_ptr[j][k] = kmiExtension.list_base[0].r[j].w[k];
            }
        }
    } else {
        kmiExtension.separate_passes = 0;
        for (k = 0; k < 5; k++) {
            f[k] = 0.0f;
        }
        for (j = 0; j < c->nPassDepth; j++) {
            kmiExtension.direct_list[j] = c->pass[j].nDirectTransferList;
            for (k = 0; k < 5; k++) {
                if (c->flags & 0x10) {
                    if (c->pass[j].nDirectTransferList != k) {
                        f[k] += c->pass[j].f[k];
                    }
                } else {
                    f[k] += c->pass[j].f[k];
                }
            }
        }
        for (p = f; p < &f[5]; p++) {
            *p /= (float)c->nPassDepth;
        }
        if (0.0f) { kmiExtension.direct_list[j] = 1; }
        for (i = 0; i < kmiExtension.max_bank; i++) {
            for (k = 0; k < 5; k++) {
                if ((c->flags & 0x10) && c->pass[0].nDirectTransferList == k) {
                    if (0) { size += size; }
                    if (0.0f) { kmiExtension.current_ptr[0][k] = base; }
                    kmiExtension.list_base[i].r[0].w[k] = 0x10000000;
                    kmiExtension.list_base[i].r[1].w[k] = base;
                    kmiExtension.bank_base[i][k] = base;
                    len = (unsigned long)(f[k] * (float)size / 100.0f) & ~31;
                    kmiExtension.VertexBufferSize[0][k] = len;
                    base += len;
                } else {
                    kmiExtension.list_base[i].r[0].w[k] = base;
                    kmiExtension.bank_base[i][k] = base;
                    len = (unsigned long)(f[k] * (float)size / 100.0f) & ~31;
                    kmiExtension.VertexBufferSize[0][k] = len;
                    base += len;
                }
            }
        }
        for (k = 0; k < 5; k++) {
            kmiExtension.current_ptr[0][k] = kmiExtension.list_base[0].r[0].w[k];
        }
    }
    return 0;
}

int kmyGetDisplayParametersInfo(int n, int a, unsigned long *out);
unsigned long kmyGetFrameBufferSize(unsigned long n);
int kmyAllocateFrameBuffer(unsigned long n, unsigned long *a, unsigned long *b);
int kmyReleaseFrameBufferHandle(unsigned long a);
unsigned long kmyGetFrameBufferHandle(unsigned long a);

int kmiSetDisplayClipSize(void)
{
    kmiExtension.clip_xmin = 0;
    kmiExtension.clip_ymin = 0;
    kmyGetDisplayParametersInfo(7, 0, &kmiExtension.clip_xmax);
    kmyGetDisplayParametersInfo(8, 0, &kmiExtension.clip_ymax);
    if (kmiExtension.antialias != 0) {
        kmiExtension.clip_ymax--;
    }
    return 0;
}

int kmiCalculateWorkSize(KmFb *p)
{
    KmGlobal *g;
    unsigned long half;

    g = &kmiExtension;
    g->texture_size = p->nTextureMemorySize;
    if (g->vram_size == 0x1000000) {
        half = g->vram_size >> 1;
        if (g->texture_size < half) {
            g->texture_size = half;
        }
    }
    g->fb_size = kmyGetFrameBufferSize(g->bpp) * ((p->nsurfs + 1) & ~1);
    if (g->texture_size + g->fb_size >= g->vram_size) {
        g->texture_size = g->vram_size - g->fb_size - 0x40000;
    }
    g->native_size = g->vram_size - g->fb_size - g->texture_size;
    return 0;
}

int kmiAllocateFB(KmFb *p)
{
    KmGlobal *g;
    unsigned long size;
    unsigned long a;
    unsigned long b;

    g = &kmiExtension;
    size = kmyGetFrameBufferSize(g->bpp);
    kmyAllocateFrameBuffer(size, &a, &b);
    kmyReleaseFrameBufferHandle(g->fb_handle[0]);
    kmyReleaseFrameBufferHandle(g->fb_handle[1]);
    g->fb_handle[0] = kmyGetFrameBufferHandle(a);
    g->fb_handle[1] = kmyGetFrameBufferHandle(b);
    p->surf[0]->addr = a;
    p->surf[0]->size = size;
    if (p->nsurfs > 1) {
        p->surf[1]->addr = b;
        p->surf[1]->size = size;
    }
    if ((p->flags & 2) == 0 && p->nsurfs > 2) {
        kmyAllocateFrameBuffer(size, &a, &b);
        kmyReleaseFrameBufferHandle(g->fb_handle[2]);
        kmyReleaseFrameBufferHandle(g->fb_handle[3]);
        g->fb_handle[2] = kmyGetFrameBufferHandle(a);
        g->fb_handle[3] = kmyGetFrameBufferHandle(b);
        p->surf[2]->addr = a;
        p->surf[2]->size = size;
        if (p->nsurfs > 3) {
            p->surf[3]->addr = b;
            p->surf[3]->size = size;
        }
    }
    return 0;
}

int kmiInitVertexBufferDesc(KmFb *p)
{
    KmDesc *d;
    volatile unsigned long t;

    d = p->desc;
    kmiExtension.VertexBank = 0;
    kmiExtension.VertexType = 0;
    kmiExtension.GlobalParamSize = 0;
    kmiExtension.nCurrentPass = 0;
    kmiExtension.ListType = 0;
    kmiExtension.list_flags = 0;
    d->pCurrentPtr = kmiExtension.current_ptr;
    d->pFirstPassPtr = kmiExtension.current_ptr;
    t = (unsigned long)&kmiExtension.global_param;
    d->global = (void *)(t & ~31);
    d->pCurrentListState = &kmiExtension.ListType;
    d->ppBuffer = kmiExtension.bank_ptr;
    d->pPassInfo = p->pass;
    return 0;
}

int kmiSetFBSurfaceDesc(KmFb *p)
{
    unsigned long tab[6] = {1, 1, 1, 1, 2, 3};
    KmFbSurf *s;
    unsigned long n;
    unsigned long i;

    if (p->flags & 2) {
        n = 2;
    } else {
        n = p->nsurfs;
    }
    for (i = 0; i < n; i++) {
        s = p->surf[i];
        s->type = 1;
        s->format = kmiExtension.bpp;
        s->depth = tab[kmiExtension.bpp];
        s->flags = 0;
        if (kmiExtension.strip_buffer != 0) {
            s->flags |= 1;
        }
        kmyGetDisplayParametersInfo(7, 0, &s->width);
        kmyGetDisplayParametersInfo(8, 0, &s->height);
    }
    return 0;
}

int kmiCheckSysConfigSetting(KmFb *p)
{
    if ((p->flags & 2) || kmiExtension.flicker_filter != 0) {
        if (p->nsurfs != 2 || (p->flags & 0x20)) {
            return 0xeeee;
        }
    }
    return 0;
}
