/* Kamui2 render queue (0xbb6d8..0xbd030).
   The dead if (0) and if (0.0f) blocks are inferred; the match needs them. */
#define get_imask() _builtin_get_imask()
#define set_imask(m) _builtin_set_imask(m)
#define prefetch(p) _builtin_prefetch(p)

#define TCNT0 (*(volatile unsigned long *)0xffd8000c)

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
    unsigned long a;
    unsigned long b;
    unsigned long c;
} KmTri;

typedef struct {
    KmTri count;
    KmTri used;
    KmTri pend;
    KmTri lock;
    KmQue slot[8];
    unsigned long latency_2v;
    unsigned long handle[2];
    KmSurf *fb_handle[4];
    unsigned long odd_field[4];
    KmQue *cur;
    unsigned long rendering;
    KmQue *render_entry;
    KmQue *finished_entry;
    unsigned long display_busy;
    unsigned long display_fb;
    KmQue *display_entry;
    long display_wait;
    unsigned long max_pass;
    unsigned long next_fb;
    unsigned long dma_id;
    unsigned long timeout;
    unsigned long next_id;
    unsigned long next_nbuf;
    unsigned long ff_mode;
} KmRes;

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
    unsigned long mask;
    unsigned long dirty;
    unsigned long flags[2];
    float depth;
    KmRegs bg_plane;
    unsigned long stride;
} KmReg;

typedef struct {
    unsigned long *pCurrentPtr;
    char pad04[0x08 - 0x04];
    struct {
        char pad00[0x0c];
        unsigned long VertexBank;
        unsigned long index;
    } *pCurrentListState;
    KmListBuf **ppBuffer;
    char pad10[0x18 - 0x10];
    struct {
        char pad00[0x0c];
        unsigned long nDirectTransferList;
    } *pPassInfo;
} KmList;

typedef void (*KmFunc)(void);

void _builtin_prefetch(void *p);

/* 32 zero bytes at the start of section DSG32; invented name. */
extern unsigned long kmy_zero_block[8];
extern KmGlobal kmiExtension;
extern volatile KmRes kmiFlowCTRLExtension;
extern KmReg kmiMiscParam;
extern volatile KmRes *volatile kmiFlowCTRLObject;

int kmyRequestCallback(int n);
int kmWaitVBlank(void);
int kmyMoveParameterBoundary(unsigned long h, int a, unsigned long b);
int kmResetRenderer(void);
int kmyDeleteNativeBuffer(unsigned long a, unsigned long b);
int kmyReleaseFrameBufferHandle(unsigned long a);
int kmyConnectInterrupt(int n, KmFunc f, void *arg);
int kmySetDMAErrorCallback(int n, KmFunc f);
int kmyResetRenderer(void);
int kmyCreateRegionArray(unsigned long a);
int kmySetRenderBpp(unsigned long h, unsigned long a);
int kmyGetDMAValue(void *a);
int kmyGetNativeBufferStatus(unsigned long h, unsigned long *a);
int kmySetupTA(unsigned long h);
int kmyQueryFinishDMA(unsigned long a);
int kmyContinueTA(unsigned long h);
unsigned long kmyGetDMAHANDLE(int a);
int kmySetTADMA(unsigned long d, unsigned long h, unsigned long a, unsigned long n, unsigned long b, unsigned long m);
int kmySetDMACallback(unsigned long d, KmFunc f);
int kmySetDMAValue(unsigned long d, unsigned long a);
unsigned long kmyRequestDMA(unsigned long d);
int kmyUpdatePalette(void);
void kmyUpdateFogParameter(void);
int kmyRegisterBGPlane(KmRegs *a);
int kmySetDitherMode(unsigned long h, unsigned long a);
int kmySetPixelClippingX(unsigned long h, unsigned long a, unsigned long b);
int kmySetPixelClippingY(unsigned long h, unsigned long a, unsigned long b);
int kmySetRegionArrayCallback(unsigned long h, KmFunc f);
void kmyGenerateRegionArray(unsigned long h);
int kmyBlankScreen(int a);
int kmiSetupRender(unsigned long a, unsigned long h);
unsigned long kmyIsDisplayOddField(void);
int kmySetFlickerFilterMode(unsigned long h, unsigned long a);
int kmyStartRender(unsigned long h, KmSurf *s);
int kmySetVirticalFilterMode(unsigned long h, unsigned long a);
int kmyStartRenderTexture(unsigned long h, unsigned long a, unsigned long b);
int kmySetDisplayFrameBuffer(KmSurf *a, KmSurf *b);

int kmiFLWCTRLRotateReadyQueue(int a);
int kmiFLWCTRLEORCallBackFunc(void);
int kmiFLWCTRLVsyncCallBackFunc(void);
void kmiFLWCTRLOBJOverflowCallback(void);
void kmiFLWCTRLITPOverflowCallback(void);
int kmiFLWCTRLEOVCallBackFunc(void *a);
int kmiFLWCTRLEoDMACallBackFunc(void *a);
void kmyTileIndexToXYInRect(unsigned long *p);
KmQue *kmiFLWCTRLFindTopQueue(void);
KmQue *kmiFLWCTRLFindTailQueue(void);
KmQue *kmiFLWCTRLFindVacantQueue(void);

#pragma inline(kmiFLWCTRLGetVBufLockStatus, kmiFLWCTRLLockVBuf, kmiFLWCTRLLockFB, kmiFLWCTRLUnLockVBuf, kmiFLWCTRLUnLockNBuf, kmiFLWCTRLUnLockFB)

void kmiFLWCTRLOBJOverflowCallback(void)
{
    KmGlobal *g;
    KmQue *q;

    if ((q = kmiFLWCTRLFindTopQueue()) != 0) {
        do {
            if (q->state == 3) {
                kmyMoveParameterBoundary(q->handle, 0, 0x2000);
                break;
            }
            q = q->next;
        } while (q != 0);
    }
    g = &kmiExtension;
    g->nOBJOverflowCount++;
    g->dwReason = 3;
    kmyRequestCallback(8);
}

void kmiFLWCTRLITPOverflowCallback(void)
{
    KmGlobal *g;
    KmQue *q;

    if ((q = kmiFLWCTRLFindTopQueue()) != 0) {
        do {
            if (q->state == 3) {
                kmyMoveParameterBoundary(q->handle, 1, 0x8000);
                break;
            }
            q = q->next;
        } while (q != 0);
    }
    g = &kmiExtension;
    g->nParamOverflowCount++;
    g->dwReason = 3;
    kmyRequestCallback(8);
}

int kmiQueryFinishAllPacket(void)
{
    unsigned long i;

    if (kmiFlowCTRLExtension.ff_mode != 0) {
        kmWaitVBlank();
        kmiFlowCTRLExtension.ff_mode = 0;
    }
    for (i = 0; i < 8; i++) {
        if (kmiFlowCTRLExtension.slot[i].used != 0) {
            return 0xeeee;
        }
    }
    return 0;
}

void kmiFLWCTRLInitFLWControl(void)
{
    unsigned long i;

    if (kmiFlowCTRLObject == 0) {
        kmiFlowCTRLObject = &kmiFlowCTRLExtension;
        for (i = 0; i < 2; i++) {
            kmiExtension.handle[i] = 0;
        }
        for (i = 0; i < 4; i++) {
            kmiExtension.fb_handle[i] = 0;
        }
    } else {
        kmResetRenderer();
        for (i = 0; i < 2; i++) {
            if (kmiExtension.handle[i] != 0) {
                kmyDeleteNativeBuffer(kmiExtension.ta_pool, kmiExtension.handle[i]);
            }
        }
        for (i = 0; i < 4; i++) {
            kmiFlowCTRLExtension.odd_field[i] = -1;
            if (kmiExtension.fb_handle[i] != 0) {
                kmyReleaseFrameBufferHandle(kmiExtension.fb_handle[i]);
            }
        }
    }
    kmiFlowCTRLExtension.rendering = 0;
    kmiFlowCTRLExtension.display_busy = 0;
    kmiFlowCTRLExtension.display_fb = -1;
    kmiFlowCTRLExtension.used.a = 0;
    kmiFlowCTRLExtension.used.b = 0;
    kmiFlowCTRLExtension.used.c = 0;
    kmiFlowCTRLExtension.pend.a = 0;
    kmiFlowCTRLExtension.pend.b = 0;
    kmiFlowCTRLExtension.pend.c = 0;
    kmiFlowCTRLExtension.lock.a = 0;
    kmiFlowCTRLExtension.lock.b = 0;
    kmiFlowCTRLExtension.lock.c = 0;
    kmiFlowCTRLExtension.next_fb = 0;
    kmiFlowCTRLExtension.dma_id = 0;
    kmiFlowCTRLExtension.next_id = 0;
    for (i = 0; i < 8; i++) {
        kmiFlowCTRLExtension.slot[i].used = 0;
        kmiFlowCTRLExtension.slot[i].prev = 0;
        kmiFlowCTRLExtension.slot[i].next = 0;
    }
    kmiFlowCTRLExtension.render_entry = 0;
    kmiFlowCTRLExtension.finished_entry = 0;
    kmiFlowCTRLExtension.next_nbuf = 0;
    kmyConnectInterrupt(20, (KmFunc)kmiFLWCTRLEORCallBackFunc, 0);
    kmyConnectInterrupt(29, (KmFunc)kmiFLWCTRLVsyncCallBackFunc, 0);
    if (0.0f) { i = 0; }
    if (0.0f) { i = 0; }
    kmySetDMAErrorCallback(0, kmiFLWCTRLOBJOverflowCallback);
    kmySetDMAErrorCallback(1, kmiFLWCTRLITPOverflowCallback);
}

KmQue *kmiFLWCTRLFindVacantQueue(void)
{
    unsigned long i;

    for (i = 0; i < 8; i++) {
        if (kmiFlowCTRLExtension.slot[i].used == 0) {
            return (KmQue *)&kmiFlowCTRLExtension.slot[i];
        }
    }
    return 0;
}

KmQue *kmiFLWCTRLFindTopQueue(void)
{
    unsigned long i;

    for (i = 0; i < 8; i++) {
        if (kmiFlowCTRLExtension.slot[i].used == 1 && kmiFlowCTRLExtension.slot[i].prev == 0) {
            return (KmQue *)&kmiFlowCTRLExtension.slot[i];
        }
    }
    return 0;
}

KmQue *kmiFLWCTRLFindTailQueue(void)
{
    unsigned long i;

    for (i = 0; i < 8; i++) {
        if (kmiFlowCTRLExtension.slot[i].used == 1 && kmiFlowCTRLExtension.slot[i].next == 0) {
            return (KmQue *)&kmiFlowCTRLExtension.slot[i];
        }
    }
    return 0;
}

unsigned long kmiFLWCTRLGetVBufLockStatus(unsigned long n)
{
    unsigned long p;

    p = kmiFlowCTRLExtension.pend.a;
    if (p != 0) {
        kmiFlowCTRLExtension.pend.a = 0;
        kmiFlowCTRLExtension.lock.a = 1;
        kmiFlowCTRLExtension.used.a &= ~p;
        kmiFlowCTRLExtension.lock.a = 0;
    }
    return (kmiFlowCTRLExtension.used.a >> n) & 1;
}

unsigned long kmiFLWCTRLGetNBufLockStatus(unsigned long n)
{
    unsigned long p;

    p = kmiFlowCTRLExtension.pend.b;
    if (p != 0) {
        kmiFlowCTRLExtension.pend.b = 0;
        kmiFlowCTRLExtension.lock.b = 1;
        kmiFlowCTRLExtension.used.b &= ~p;
        kmiFlowCTRLExtension.lock.b = 0;
    }
    return (kmiFlowCTRLExtension.used.b >> n) & 1;
}

unsigned long kmiFLWCTRLGetFBLockStatus(unsigned long n)
{
    unsigned long p;

    p = kmiFlowCTRLExtension.pend.c;
    if (p != 0) {
        kmiFlowCTRLExtension.pend.c = 0;
        kmiFlowCTRLExtension.lock.c = 1;
        kmiFlowCTRLExtension.used.c &= ~p;
        kmiFlowCTRLExtension.lock.c = 0;
    }
    return (kmiFlowCTRLExtension.used.c >> n) & 1;
}

void kmiFLWCTRLLockVBuf(unsigned long n)
{
    kmiFlowCTRLExtension.lock.a = 1;
    kmiFlowCTRLExtension.used.a |= 1 << n;
    kmiFlowCTRLExtension.lock.a = 0;
}

void kmiFLWCTRLLockFB(unsigned long n)
{
    kmiFlowCTRLExtension.lock.c = 1;
    kmiFlowCTRLExtension.used.c |= 1 << n;
    kmiFlowCTRLExtension.lock.c = 0;
}

void kmiFLWCTRLLockNBuf(unsigned long n)
{
    kmiFlowCTRLExtension.lock.b = 1;
    kmiFlowCTRLExtension.used.b |= 1 << n;
    kmiFlowCTRLExtension.lock.b = 0;
    if (kmiFlowCTRLExtension.ff_mode != 0) {
        kmiFlowCTRLExtension.next_nbuf = (kmiFlowCTRLExtension.next_nbuf + 1) & 1;
    }
}

void kmiFLWCTRLUnLockVBuf(unsigned long n)
{
    if (n < kmiFlowCTRLExtension.count.a) {
        if (kmiFlowCTRLExtension.lock.a != 0) {
            kmiFlowCTRLExtension.pend.a |= 1 << n;
        } else {
            kmiFlowCTRLExtension.used.a &= ~(1 << n);
        }
    }
}

void kmiFLWCTRLUnLockNBuf(unsigned long n)
{
    if (n < kmiFlowCTRLExtension.count.b) {
        if (kmiFlowCTRLExtension.lock.b != 0) {
            kmiFlowCTRLExtension.pend.b |= 1 << n;
        } else {
            kmiFlowCTRLExtension.used.b &= ~(1 << n);
        }
    }
}

void kmiFLWCTRLUnLockFB(unsigned long n)
{
    if (n < kmiFlowCTRLExtension.count.c) {
        if (kmiFlowCTRLExtension.lock.c != 0) {
            kmiFlowCTRLExtension.pend.c |= 1 << n;
        } else {
            kmiFlowCTRLExtension.used.c &= ~(1 << n);
        }
    }
}

int kmiFLWCTRLFindFreeNBuf(void)
{
    unsigned long p;
    unsigned long i;

    p = kmiFlowCTRLExtension.pend.b;
    if (p != 0) {
        kmiFlowCTRLExtension.pend.b = 0;
        kmiFlowCTRLExtension.lock.b = 1;
        kmiFlowCTRLExtension.used.b &= ~p;
        kmiFlowCTRLExtension.lock.b = 0;
    }
    if (kmiFlowCTRLExtension.ff_mode != 0) {
        if ((kmiFlowCTRLExtension.used.b & (1 << kmiFlowCTRLExtension.next_nbuf)) == 0) {
            return kmiFlowCTRLExtension.next_nbuf;
        }
    } else {
    for (i = 0; i < kmiFlowCTRLExtension.count.b; i++) {
        if ((kmiFlowCTRLExtension.used.b & (1 << i)) == 0) {
            return i;
        }
    }
    }
    return -1;
}

void kmiFLWCTRLCheckTimeOut(void)
{
    unsigned long i;

    if (kmiFlowCTRLExtension.rendering != 0) {
        kmiFlowCTRLExtension.timeout--;
        if (kmiFlowCTRLExtension.timeout == 0) {
            kmiExtension.nRenderTimeOutCount++;
            kmiFLWCTRLEORCallBackFunc();
            kmyResetRenderer();
            if (kmiExtension.nCurrentTimeOutCount != 1) {
                for (i = 0; i < 2; i++) {
                    kmyCreateRegionArray(kmiExtension.handle[i]);
                }
            }
            kmiFlowCTRLExtension.timeout = kmiExtension.nCurrentTimeOutCount;
        }
    }
}

int kmiFLWCTRLVsyncCallBackFunc(void)
{
    if (kmiFlowCTRLExtension.display_busy != 0) {
        kmiFlowCTRLExtension.display_wait--;
        if (kmiFlowCTRLExtension.display_wait < 0) {
            kmiFlowCTRLExtension.display_entry->state = 8;
            kmiFLWCTRLUnLockFB(kmiFlowCTRLExtension.display_entry->fb);
            kmiFlowCTRLExtension.display_entry->fb = -1;
            kmiFlowCTRLExtension.display_busy = 0;
        }
    }
    kmiFLWCTRLCheckTimeOut();
    kmiFLWCTRLRotateReadyQueue(1);
    kmyRequestCallback(1);
    kmiExtension.vblank_count++;
    return 0;
}

int kmiFLWCTRLEORCallBackFunc(void)
{
    if (kmiFlowCTRLExtension.rendering == 0) {
        return 0;
    }
    kmiExtension.nLastRenderTime[kmiExtension.render_time_index++] -= TCNT0;
    kmiExtension.render_time_index &= 7;
    kmiFlowCTRLExtension.rendering = 0;
    kmiFlowCTRLExtension.render_entry->state = 6;
    if (kmiFlowCTRLExtension.render_entry->render_kind == 0) {
        kmySetRenderBpp(kmiFlowCTRLExtension.render_entry->handle, kmiExtension.bpp);
    }
    if (kmiFlowCTRLExtension.ff_mode == 0) {
        kmiFLWCTRLUnLockNBuf(kmiFlowCTRLExtension.render_entry->nbuf);
        kmiFlowCTRLExtension.render_entry->nbuf = -1;
    }
    kmiFlowCTRLExtension.finished_entry = kmiFlowCTRLExtension.render_entry;
    kmiFLWCTRLRotateReadyQueue(0);
    kmyRequestCallback(0);
    return 0;
}

int kmiFLWCTRLEOVCallBackFunc(void *a)
{
    KmQue *q;
    int n;

    if ((q = kmiFLWCTRLFindTopQueue()) != 0) {
        n = kmyGetDMAValue(a);
        kmiExtension.nLastDMATime[n] = kmiExtension.dma_start_time - TCNT0;
        kmyGetNativeBufferStatus(q->handle, &kmiExtension.native_status);
        do {
            if (q->state == 3) {
                kmiFLWCTRLUnLockVBuf(q->vbuf);
                q->vbuf = -1;
                q->state = 4;
                break;
            }
            q = q->next;
        } while (q != 0);
        kmiFLWCTRLRotateReadyQueue(0);
        kmyRequestCallback(5);
    }
    return 0;
}

int kmiFLWCTRLGetRenderPacket(KmList *a, unsigned long b)
{
    register KmQue *q;
    register KmQue *p;
    unsigned long n;
    int imask;
    if (kmiFlowCTRLExtension.count.c == 4 && kmiExtension.flicker_filter != 0) {
        kmiFlowCTRLExtension.ff_mode = 1;
    } else {
        kmiFlowCTRLExtension.ff_mode = 0;
    }
    while ((q = kmiFLWCTRLFindVacantQueue()) == 0) {
        kmyRequestCallback(7);
    }
    n = a->pCurrentListState->VertexBank;
    q->vbuf = -1;
    q->nbuf = -1;
    q->fb = -1;
    kmiFlowCTRLExtension.latency_2v = b;
    if (b == 0) {
        while (kmiFLWCTRLGetVBufLockStatus(n) != 0) {
            kmyRequestCallback(7);
        }
        kmiFLWCTRLLockVBuf(n);
        q->state = 1;
        q->vbuf = n;
        if (kmiExtension.nCurrentTimeOutCount == 1) {
        }
    } else {
        if (kmiExtension.nCurrentTimeOutCount == 1 && kmiExtension.wait_vsync != 0) {
        }
        while (kmiFLWCTRLGetVBufLockStatus(n) != 0) {
            kmyRequestCallback(7);
        }
        kmiFLWCTRLLockVBuf(n);
        q->vbuf = n;
        while ((n = kmiFLWCTRLFindFreeNBuf()) == (unsigned long)-1) {
            kmyRequestCallback(7);
        }
        kmiFLWCTRLLockNBuf(n);
        q->nbuf = n;
        q->handle = kmiFlowCTRLExtension.handle[n];
        q->state = 3;
        kmySetupTA(q->handle);
    }
    imask = get_imask();
    set_imask(15);
    if ((p = kmiFLWCTRLFindTailQueue()) != 0) {
        p->next = q;
        q->prev = p;
        q->next = 0;
    } else {
        q->prev = 0;
        q->next = 0;
    }
    q->id = 0x7fffffff & kmiFlowCTRLExtension.next_id;
    q->used = 1;
    set_imask(imask);
    kmiFlowCTRLExtension.next_id++;
    kmiFlowCTRLExtension.cur = q;
    return 0;
}

int kmiFLWCTRLStartPass(KmList *a)
{
    KmQue *q;
    unsigned long t;

    if (kmiFlowCTRLExtension.latency_2v == 0) {
        return 0;
    }
    q = kmiFlowCTRLExtension.cur;
    t = a->pCurrentListState->index;
    while (kmyQueryFinishDMA(kmiFlowCTRLExtension.dma_id) != 0x101) {
        kmyRequestCallback(7);
    }
    if (t == 0) {
        kmySetupTA(q->handle);
    } else {
        kmyContinueTA(q->handle);
    }
}

int kmiFLWCTRLCheckVBufOverflow(KmList *a, KmQue *q, unsigned long i, unsigned long j)
{
    unsigned long lo;
    unsigned long hi;
    unsigned long k;

    (void)a;
    if (kmiExtension.separate_passes != 0) {
        lo = kmiExtension.VertexBufferSize[i][j];
        hi = q->list_size[i][j];
    } else {
        lo = 0;
        for (k = 0; k < i; k++) {
            lo += q->list_size[k][j];
        }
        hi = q->list_size[i][j] + lo;
        lo = kmiExtension.VertexBufferSize[0][j] - lo;
    }
    if (hi > kmiExtension.MaxVertexSize[i][j]) {
        kmiExtension.MaxVertexSize[i][j] = hi;
    }
    if (lo < q->list_size[i][j]) {
        kmiExtension.dwReason = 2;
        kmyRequestCallback(8);
    }
    return 0;
}

int kmiFLWCTRLEoDMACallBackFunc(void *a)
{
    int n;

    n = kmyGetDMAValue(a);
    kmiExtension.nLastDMATime[n] = kmiExtension.dma_start_time - TCNT0;
    kmiExtension.dma_start_time = TCNT0;
    return 0;
}

int kmiFLWCTRLFinalizePass(KmList *a)
{
    register unsigned long k;
    unsigned long *p;
    unsigned long first;
    register KmQue *q;
    unsigned long j;
    struct { char pad00[0x0c]; unsigned long VertexBank; unsigned long index; } *s;
    unsigned long cnt;
    unsigned long d;
    unsigned long last;
    unsigned long r;
    first = a->pPassInfo->nDirectTransferList;
    s = (void *)a->pCurrentListState;
    r = s->index;
    if (0) { d = s->index; }
    q = kmiFlowCTRLExtension.cur;
    q->list_mask[r] = 0;
    if (kmiFlowCTRLExtension.latency_2v == 0) {
        k = 0;
    } else {
        k = first;
        kmiExtension.dma_start_time = TCNT0;
        for (j = k, last = k, cnt = 5; cnt != 0; cnt--) {
            if (q->list_mask[kmiExtension.nCurrentPass] & (1 << j)) {
                last = j;
            }
            j = (j + 1) % 5;
        }
    }
    for (cnt = 5; cnt > 0; cnt--) {
        q->list_size[r][k] = a->pCurrentPtr[k]
            - (q->list_addr[r][k] = a->ppBuffer[a->pCurrentListState->VertexBank]->r[r].w[k]);
        if (kmiFlowCTRLExtension.latency_2v == 0 || k != first) {
            kmiFLWCTRLCheckVBufOverflow(a, q, r, k);
        }
        if (q->list_size[r][k] != 0) {
            if (kmiFlowCTRLExtension.latency_2v == 0) {
                p = (unsigned long *)((a->pCurrentPtr[k] & 0x3ffffff) | 0xe0000000);
                *(unsigned long *)0xff000038 = *(unsigned long *)0xff00003c = (*(unsigned long **)a)[k] >> 24;
                *p = 0;
                prefetch(p);
                a->pCurrentPtr[k] += 32;
                q->list_size[r][k] += 32;
                q->list_mask[r] |= 1 << k;
            } else {
                if (k != first) {
                    p = (unsigned long *)((a->pCurrentPtr[k] & 0x3ffffff) | 0xe0000000);
                    *(unsigned long *)0xff000038 = *(unsigned long *)0xff00003c = (*(unsigned long **)a)[k] >> 24;
                    *p = 0;
                    prefetch(p);
                    q->list_size[r][k] += 32;
                    q->list_mask[r] |= 1 << k;
                } else {
                    q->list_mask[r] |= 1 << k;
                    q->list_addr[r][k] = (unsigned long)kmy_zero_block;
                    q->list_size[r][k] = 32;
                }
                a->pCurrentPtr[k] += 32;
                if (r != kmiFlowCTRLExtension.max_pass - 1) {
                    while ((d = kmyGetDMAHANDLE(0)) == 0) {
                        kmyRequestCallback(7);
                    }
                    kmySetTADMA(d, q->handle, q->list_addr[r][k], q->list_size[r][k], 0, 1 << k);
                    if (last == k) {
                        kmySetDMACallback(d, (KmFunc)kmiFLWCTRLEoDMACallBackFunc);
                        kmySetDMAValue(d, r);
                    }
                    kmiFlowCTRLExtension.dma_id = kmyRequestDMA(d);
                }
            }
        }
        k++;
        if (k >= 5) {
            k = 0;
        }
    }
    return 0;
}

int kmiFLWCTRLCheckFreeNBuf(void)
{
    if (kmiFlowCTRLExtension.latency_2v != 0 && kmiFLWCTRLFindFreeNBuf() == -1) {
        return 0;
    }
    return 1;
}

unsigned long kmiFLWCTRLLaunchPacket(unsigned long a, unsigned long b, unsigned long c, KmSurf *s)
{
    unsigned long cnt;
    register KmQue *q;
    unsigned long r;
    unsigned long k;
    unsigned long last;
    unsigned long first;
    unsigned long i;
    unsigned long volatile d;
    q = kmiFlowCTRLExtension.cur;
    if (kmiExtension.wait_vsync != 0 && b != 0) {
        q->wait_vsync = 1;
    } else {
        q->wait_vsync = 0;
    }
    q->dither = c;
    q->render_kind = a;
    q->clip_xmin = kmiExtension.clip_xmin;
    q->clip_xmax = kmiExtension.clip_xmax;
    q->clip_ymin = kmiExtension.clip_ymin;
    q->clip_ymax = kmiExtension.clip_ymax;
    q->region.xmin = kmiExtension.region_xmin;
    q->region.xmax = kmiExtension.region_xmax;
    q->region.ymin = kmiExtension.region_ymin;
    q->region.ymax = kmiExtension.region_ymax;
    if ((q->bg_changed = kmiMiscParam.dirty & 0x100) != 0) {
        kmiMiscParam.dirty &= ~0x100;
        for (i = 0; i < 25; i++) {
            ((unsigned long *)&q->bg_plane)[i] = ((unsigned long *)&kmiMiscParam.bg_plane)[i];
        }
    }
    if (a == 0) {
        q->surface = s;
        b = 0;
    }
    q->target_fb = kmiFlowCTRLExtension.next_fb;
    if (b != 0) {
        q->last_state = 8;
        kmiFlowCTRLExtension.next_fb++;
        if (kmiFlowCTRLExtension.next_fb >= kmiFlowCTRLExtension.count.c) {
            kmiFlowCTRLExtension.next_fb = 0;
        }
        if (kmiFlowCTRLExtension.ff_mode != 0) {
            kmiFlowCTRLExtension.next_fb &= 1;
        }
    } else {
        q->last_state = 6;
    }
    q->wait_vsync_count = kmiExtension.wait_vsync_count;
    if (kmiFlowCTRLExtension.latency_2v == 0) {
        q->state = 2;
    } else {
        first = kmiExtension.direct_list[kmiExtension.nMaxPass - 1];
        for (cnt = 5, k = first; cnt != 0; cnt--) {
            if (q->list_mask[kmiExtension.nMaxPass - 1] & (1 << k)) {
                last = k;
            }
            k = (k + 1) % 5;
        }
        for (cnt = 5, r = first; cnt != 0; cnt--) {
            if (q->list_mask[kmiFlowCTRLExtension.max_pass - 1] & (1 << r)) {
                while ((d = kmyGetDMAHANDLE(0)) == 0) {
                    kmyRequestCallback(7);
                }
                kmySetTADMA(d, q->handle, q->list_addr[kmiFlowCTRLExtension.max_pass - 1][r],
                    q->list_size[kmiFlowCTRLExtension.max_pass - 1][r], 0, 1 << r);
                if (r == last) {
                    kmySetDMACallback(d, (KmFunc)kmiFLWCTRLEOVCallBackFunc);
                    kmySetDMAValue(d, kmiFlowCTRLExtension.max_pass - 1);
                }
                kmiFlowCTRLExtension.dma_id = kmyRequestDMA(d);
            }
            r = (r + 1) % 5;
        }
    }
    kmiFLWCTRLRotateReadyQueue(0);
    return q->id;
}

int kmiFLWCTRLCheckFinishPacket(KmQue *q)
{
    KmQue *prev;
    KmQue *next;

    if (q->state == q->last_state) {
    if (q->vbuf != (unsigned long)-1) {
        kmiFLWCTRLUnLockVBuf(q->vbuf);
    }
    if (q->nbuf != (unsigned long)-1) {
        kmiFLWCTRLUnLockNBuf(q->nbuf);
    }
    if (q->fb != (unsigned long)-1) {
        kmiFLWCTRLUnLockFB(q->fb);
    }
    q->used = 0;
    prev = q->prev;
    next = q->next;
    if (prev != 0) {
        if (next != 0) {
            prev->next = next;
            next->prev = prev;
        } else {
            prev->next = 0;
        }
    } else if (next != 0) {
        next->prev = 0;
    }
    return 0;
    }
    return 1;
}

int kmiFLWCTRLStartDMAEntry(KmQue *a)
{
    KmQue *q;
    unsigned long mode;
    unsigned long k;
    unsigned long i;
    unsigned long last[8];
    unsigned long n;
    unsigned long d;
    unsigned long first;
    long j;
    unsigned long r;
    if (0) { mode = 0; }
    if (0) { mode = 1; }
    q = a;
    n = kmiFLWCTRLFindFreeNBuf();
    if (n == (unsigned long)-1) {
        return 0;
    }
    if (0) { last[0] = 1; last[1] = 0; }
    kmiFLWCTRLLockNBuf(n);
    q->handle = kmiFlowCTRLExtension.handle[n];
    q->nbuf = n;
    q->state = 3;
    for (i = 0; i < kmiFlowCTRLExtension.max_pass; i++) {
        for (j = 4; j >= 0; j--) {
            if (q->list_mask[i] & (1 << j)) {
                last[i] = j;
                break;
            }
        }
    }
    kmiExtension.dma_start_time = TCNT0;
    for (r = 0; r < kmiFlowCTRLExtension.max_pass; r++) {
        first = 1;
        for (k = 0; i = 5, k < i; k++) {
            if (q->list_mask[r] & (1 << k)) {
                if (first != 0) {
                    if (r == 0) {
                        mode = 1;
                    } else {
                        if (0.0f) { ((int (*)())mode)(d, r); }
                        first = 2;
                        mode = first;
                    }
                    first = 0;
                } else {
                    mode = 0;
                }
                if (0) { mode = (unsigned long)kmySetDMACallback; }
                if (0) { q->list_mask[r] = 2; }
                if (0.0f) { j = 0; }
                d = kmyGetDMAHANDLE(0);
                if (0.0f) { j = 0; }
                kmySetTADMA(d, q->handle, q->list_addr[r][k], q->list_size[r][k], mode, 1 << k);
                if (k == last[r]) {
                    if (0.0f) { first = k; }
                    mode = (unsigned long)kmySetDMACallback;
                    if (r == kmiFlowCTRLExtension.max_pass - 1) {
                        ((int (*)())mode)(d, (unsigned long)kmiFLWCTRLEOVCallBackFunc);
                    } else {
                        ((int (*)())mode)(d, (unsigned long)kmiFLWCTRLEoDMACallBackFunc);
                    }
                    mode = (unsigned long)kmySetDMAValue;
                    ((int (*)())mode)(d, r);
                }
                mode = (unsigned long)kmyRequestDMA;
                ((int (*)())mode)(d);
            }
        }
        if (0.0f) { j = 0; }
    }
    return 0;
}

void kmyTileIndexToXYInRect(unsigned long *p)
{
    KmRect *r;
    unsigned long w;
    unsigned long h;

    r = kmiExtension.region_rect;
    w = r->xmax - r->xmin + 1;
    h = r->ymax - r->ymin + 1;
    p[1] = p[0] / h + r->xmin;
    p[2] = p[0] % h + kmiExtension.region_rect->ymin;
    if (p[0] == w * h - 1) {
        p[6] = 1;
    }
}

int kmiFLWCTRLStartRenderEntry(KmQue *q)
{
    int r;
    KmSurf *s;
    unsigned long i;
    unsigned long t;
    unsigned long w;

    r = 0xeeee;
    kmyUpdatePalette();
    kmyUpdateFogParameter();
    if (q->bg_changed != 0) {
        kmiMiscParam.mask |= 1;
        kmiMiscParam.depth = q->bg_plane.depth;
        kmyRegisterBGPlane(&q->bg_plane);
        for (i = 0; i < 2; i++) {
            kmiMiscParam.flags[i] |= 1;
        }
        kmiMiscParam.mask &= ~1;
    }
    if (q->render_kind != 0) {
        if (kmiFlowCTRLExtension.count.c != 1) {
            if (kmiFLWCTRLGetFBLockStatus(q->target_fb) != 0) {
                goto end;
            } else if (kmiFlowCTRLExtension.display_fb == q->target_fb) {
                goto end;
            }
        }
        if (kmiExtension.nCurrentTimeOutCount == 1) {
            kmyResetRenderer();
        }
        q->surface = kmiFlowCTRLExtension.fb_handle[q->target_fb];
        q->fb = q->target_fb;
        if (kmiFlowCTRLExtension.count.c != 1) {
            kmiFLWCTRLLockFB(q->fb);
        }
        kmySetDitherMode(q->handle, q->dither);
        kmySetPixelClippingX(q->handle, q->clip_xmin, q->clip_xmax - 1);
        kmySetPixelClippingY(q->handle, q->clip_ymin, q->clip_ymax - 1);
        if (q->render_kind == 2 && kmiExtension.strip_buffer == 0) {
            kmiExtension.region_rect = &q->region;
            kmySetRegionArrayCallback(q->handle, (KmFunc)kmyTileIndexToXYInRect);
            kmyGenerateRegionArray(q->handle);
        }
        if (kmiExtension.strip_buffer != 0 && kmiExtension.blanked != 0) {
            kmiExtension.blanked = 0;
            kmyBlankScreen(0);
        }
        kmiSetupRender(q->nbuf, q->handle);
        kmiExtension.nLastRenderTime[kmiExtension.render_time_index] = TCNT0;
        if (kmiExtension.flicker_filter != 0) {
            q->odd_field = kmiFlowCTRLExtension.odd_field[q->target_fb] = kmyIsDisplayOddField();
            kmySetFlickerFilterMode(q->handle, q->odd_field);
        }
        kmyStartRender(q->handle, q->surface);
        kmiFlowCTRLExtension.render_entry = q;
        kmiFlowCTRLExtension.rendering = 1;
        q->state = 5;
        kmiFlowCTRLExtension.timeout = kmiExtension.nCurrentTimeOutCount;
        r = 0;
    } else {
        if (kmiExtension.nCurrentTimeOutCount == 1) {
            kmyResetRenderer();
        }
        s = q->surface;
        kmySetDitherMode(q->handle, q->dither);
        w = s->width - 1;
        t = s->height - 1;
        kmySetPixelClippingX(q->handle, 0, w);
        kmySetPixelClippingY(q->handle, 0, t);
        kmySetRenderBpp(q->handle, q->bpp);
        kmiSetupRender(q->nbuf, q->handle);
        kmySetVirticalFilterMode(q->handle, 0);
        kmiExtension.nLastRenderTime[kmiExtension.render_time_index] = TCNT0;
        if (s->flags & 0x2000000) {
            w = kmiMiscParam.stride;
        } else {
            w = s->width;
        }
        kmyStartRenderTexture(q->handle, s->addr, w);
        kmySetVirticalFilterMode(q->handle, kmiExtension.vertical_scale_mode);
        kmiFlowCTRLExtension.render_entry = q;
        kmiFlowCTRLExtension.rendering = 1;
        q->state = 5;
        kmiFlowCTRLExtension.timeout = kmiExtension.nCurrentTimeOutCount + 10;
        r = 0;
    }
end:
    return r;
}

int kmiFLWCTRLStartDisplayEntry(KmQue *q)
{
    KmGlobal *g;

    kmiFlowCTRLExtension.display_busy = 1;
    kmiFlowCTRLExtension.display_wait = q->wait_vsync_count;
    kmiFlowCTRLExtension.display_entry = q;
    kmiFlowCTRLExtension.display_fb = q->target_fb;
    q->state = 7;
    g = &kmiExtension;
    if (g->flicker_filter != 0) {
        kmySetDisplayFrameBuffer(q->surface, q->surface);
    } else if (g->strip_buffer == 0) {
        kmySetDisplayFrameBuffer(q->surface, 0);
    }
    if (g->blanked != 0) {
        g->blanked = 0;
        kmyBlankScreen(0);
    }
    return 0;
}

void kmiGuaranteeFFModeProcessOver(int a, int b)
{
    long n;

    if (kmiFlowCTRLExtension.ff_mode == 0) {
        return;
    }
    if (a == 0) {
        return;
    }
    if (b != 0) {
        if (kmiFlowCTRLExtension.finished_entry == 0) {
            return;
        } else {
            kmiFLWCTRLUnLockNBuf(kmiFlowCTRLExtension.finished_entry->nbuf);
            kmiFlowCTRLExtension.finished_entry->nbuf = -1;
        }
    } else {
        if (kmiFlowCTRLExtension.rendering == 0) {
            if (kmiFlowCTRLExtension.render_entry != 0) {
                if (kmiFlowCTRLExtension.render_entry->fb != (unsigned long)-1) {
                    kmiFLWCTRLUnLockFB(kmiFlowCTRLExtension.render_entry->fb);
                    kmiFlowCTRLExtension.render_entry->fb = -1;
                }
                n = ((kmiFlowCTRLExtension.render_entry->target_fb + 1) & 1) + 2;
                kmiFLWCTRLUnLockFB(n);
                kmiFlowCTRLExtension.display_fb = -1;
                kmiFlowCTRLExtension.render_entry->target_fb = n;
                kmiFlowCTRLExtension.display_busy = 0;
                kmiFLWCTRLStartRenderEntry(kmiFlowCTRLExtension.render_entry);
            }
        }
    }
}

int kmiFLWCTRLRotateReadyQueue(int a)
{
    KmQue *q;
    int done;
    int imask;

    if ((q = kmiFLWCTRLFindTopQueue()) != 0) {
        done = 0;
        imask = get_imask();
        set_imask(15);
        do {
            if (kmiFLWCTRLCheckFinishPacket(q) != 0) {
                if ((q->state & 1) == 0) {
                    switch (q->state) {
                    case 2:
                        kmiFLWCTRLStartDMAEntry(q);
                        break;
                    case 4:
                        if (q->wait_vsync == 0 || a == 1) {
                            if (kmiFlowCTRLExtension.rendering == 0 && kmiFLWCTRLStartRenderEntry(q) == 0) {
                                done = 1;
                            }
                        }
                        break;
                    case 6:
                        if (kmiFlowCTRLExtension.display_busy == 0) {
                            if (a != 0) {
                                kmiFLWCTRLStartDisplayEntry(q);
                            }
                        }
                        break;
                    }
                }
            }
            q = q->next;
        } while (q != 0);
        kmiGuaranteeFFModeProcessOver(a, done);
        set_imask(imask);
    }
    return 0;
}
