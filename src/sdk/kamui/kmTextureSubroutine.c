/* Kamui2 texture format encoding and size calculation (0xbdb54..0xbe14c). */
#define get_imask() _builtin_get_imask()
#define set_imask(m) _builtin_set_imask(m)
#define prefetch(p) _builtin_prefetch(p)

#define TCNT0 (*(volatile unsigned long *)0xffd8000c)
#define QACR0 (*(volatile unsigned long *)0xff000038)
#define QACR1 (*(volatile unsigned long *)0xff00003c)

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
    unsigned long bg_plane[25];
};

typedef struct {
    unsigned long count[3];
    unsigned long used[3];
    unsigned long pend[3];
    unsigned long lock[3];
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
    unsigned long list_base[8][8][5];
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

typedef struct {
    unsigned long mask;
    unsigned long dirty;
    unsigned long flags[2];
    float depth;
    unsigned long bg_plane[25];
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
    unsigned long (**ppBuffer)[5];
    char pad10[0x18 - 0x10];
    struct {
        char pad00[0x0c];
        unsigned long nDirectTransferList;
    } *pPassInfo;
} KmList;

typedef void (*KmFunc)(void);

extern KmGlobal kmiExtension;
extern volatile KmRes kmiFlowCTRLExtension;
extern volatile KmReg kmiMiscParam;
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
void kmySetDMACallback(unsigned long d, KmFunc f);
void kmySetDMAValue(unsigned long d, unsigned long a);
unsigned long kmyRequestDMA(unsigned long d);
int kmyUpdatePalette(void);
void kmyUpdateFogParameter(void);
int kmyRegisterBGPlane(unsigned long *a);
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
int kmiFLWCTRLEOVCallBackFunc(void *volatile a);
int kmiFLWCTRLEoDMACallBackFunc(void *a);
void kmyTileIndexToXYInRect(unsigned long *p);
KmQue *kmiFLWCTRLFindTopQueue(void);
KmQue *kmiFLWCTRLFindTailQueue(void);
KmQue *kmiFLWCTRLFindVacantQueue(void);


typedef struct {
    unsigned long type;
    unsigned long depth;
    unsigned long format;
    unsigned long width;
    unsigned long height;
    unsigned long size;
    unsigned long flags;
} KmTex;

int kmtex_Align(int n)
{
    int r;

    r = 1;
    while (r < n) {
        r <<= 1;
    }
    return r;
}

void kmyCalcTextureSize(KmTex *t);

int kmtex_CheckTextureFormat(KmTex *t, unsigned long w, unsigned long h, unsigned long type)
{
    int ret;
    unsigned long bits;
    unsigned long fmt;
    unsigned long col;

    ret = 0;
    bits = 0;
    fmt = type & 0xff00;
    col = type & 0xff;
    if (fmt == 0x1000 || fmt == 0x1100) {
        t->type = 3;
    } else {
        t->type = 2;
    }
    if (fmt == 0x500 || fmt == 0x600 || fmt == 0x3000 || fmt == 0x3100) {
        t->depth = 1;
        t->format = 0x28000000;
    } else if (fmt == 0x700 || fmt == 0x800 || fmt == 0x4000 || fmt == 0x4100) {
        t->depth = 1;
        t->format = 0x30000000;
    } else {
        t->depth = 1;
        switch (col) {
        case 0:
            t->format = 0;
            break;
        case 1:
            t->format = 0x8000000;
            break;
        case 2:
            t->format = 0x10000000;
            break;
        case 3:
            t->format = 0x18000000;
            break;
        case 4:
            t->format = 0x20000000;
            break;
        default:
            ret = 4;
            break;
        }
    }
    t->width = w;
    t->height = h;
    if (fmt == 0xb00) {
        w = kmtex_Align(w);
        h = kmtex_Align(h);
    }
    switch (w) {
    case 8:
        break;
    case 16:
        bits = 8;
        break;
    case 32:
        bits = 16;
        break;
    case 64:
        bits = 24;
        break;
    case 128:
        bits = 32;
        break;
    case 256:
        bits = 40;
        break;
    case 512:
        bits = 48;
        break;
    case 1024:
        bits = 56;
        break;
    default:
        ret = 4;
        break;
    }
    switch (h) {
    case 8:
        break;
    case 16:
        bits |= 1;
        break;
    case 32:
        bits |= 2;
        break;
    case 64:
        bits |= 3;
        break;
    case 128:
        bits |= 4;
        break;
    case 256:
        bits |= 5;
        break;
    case 512:
        bits |= 6;
        break;
    case 1024:
        bits |= 7;
        break;
    default:
        ret = 4;
        break;
    }
    if (fmt != 0x900 && fmt != 0xb00 && fmt != 0xd00 && fmt != 0x500 && fmt != 0x700 && w != h) {
        ret = 4;
    }
    t->flags = 0;
    if (fmt == 0xf00 || fmt == 0x200 || fmt == 0x1200 || fmt == 0x400 || fmt == 0x1100 ||
        fmt == 0x600 || fmt == 0x800 || fmt == 0x3100 || fmt == 0x4100) {
        t->flags |= 0x80000000;
    }
    if (fmt == 0x1200) {
        t->flags |= 0x100;
    }
    if (fmt == 0xb00 || fmt == 0x900) {
        t->flags |= 0x4000000;
    }
    if (fmt == 0x300 || fmt == 0x400 || fmt == 0x1000 || fmt == 0x1100 || fmt == 0x3000 ||
        fmt == 0x3100 || fmt == 0x4000 || fmt == 0x4100) {
        t->flags |= 0x40000000;
    }
    if (fmt == 0xb00) {
        t->flags |= 0x2000000;
    }
    if (fmt == 0x500 || fmt == 0x600 || fmt == 0x700 || fmt == 0x800) {
        t->flags |= 0x8000;
    }
    t->flags |= bits;
    kmyCalcTextureSize(t);
    return ret;
}

int kmtex_GetTextureLevel(int w, int h)
{
    if (w >= h) {
        w = h;
    }
    switch (w) {
    case 1:
        return 0;
    case 2:
        return 1;
    case 4:
        return 2;
    case 8:
        return 3;
    case 16:
        return 4;
    case 32:
        return 5;
    case 64:
        return 6;
    case 128:
        return 7;
    case 256:
        return 8;
    case 512:
        return 9;
    case 1024:
        return 10;
    }
    return 3;
}

int kmtex_ConfirmSmallVQ(KmTex *t)
{
    switch (t->width) {
    case 8:
        if (t->flags & 0x80000000) {
            return 2;
        }
        return 1;
    case 16:
        if (t->flags & 0x80000000) {
            return 4;
        }
        return 3;
    case 32:
        if (t->flags & 0x80000000) {
            return 6;
        }
        break;
    case 64:
        if (t->flags & 0x80000000) {
            return 8;
        }
        return 7;
    }
    return 5;
}

unsigned long kmyCalcDirectTextureSize(KmTex *t);
unsigned long kmyCalcVQTextureSize(KmTex *t);
unsigned long kmyCalcPaletteTextureSize(KmTex *t);
unsigned long kmyCalcSmallVQTextureSize(KmTex *t);

void kmyCalcTextureSize(KmTex *t)
{
    unsigned long size;

    if ((t->type & 0xffff) == 3) {
        size = kmyCalcSmallVQTextureSize(t);
    } else if (t->flags & 0x40000000) {
        size = kmyCalcVQTextureSize(t);
    } else if (t->flags & 0x8000) {
        size = kmyCalcPaletteTextureSize(t);
    } else {
        size = kmyCalcDirectTextureSize(t);
    }
    t->size = size;
}

unsigned long kmyCalcDirectTextureSize(KmTex *t)
{
    unsigned long w;
    unsigned long h;
    unsigned long size;
    unsigned long m;

    w = t->width;
    h = t->height;
    size = w * h;
    if (t->flags & 0x80000000) {
        w >>= 1;
        h >>= 1;
        m = (w < h) ? w : h;
        while (m > 1) {
            size += w * h;
            w >>= 1;
            h >>= 1;
            m >>= 1;
        }
        if (w == h) {
            size += 4;
        } else {
            size += w * h;
        }
    }
    if (t->depth == 1) {
        size <<= 1;
    } else {
        size <<= 2;
    }
    return size;
}

unsigned long kmyCalcVQTextureSize(KmTex *t)
{
    unsigned long w;
    unsigned long h;
    unsigned long size;
    unsigned long m;

    w = t->width >> 1;
    h = t->height >> 1;
    size = w * h;
    if (t->flags & 0x80000000) {
        w >>= 1;
        h >>= 1;
        m = (w < h) ? w : h;
        while (m > 1) {
            size += w * h;
            w >>= 1;
            h >>= 1;
            m >>= 1;
        }
        if (w == h) {
            size += 2;
        } else {
            size += w * h;
        }
        size += 10;
    } else if (t->width == 8 && t->height == 8) {
        size += 16;
    }
    if (t->format == 0x30000000) {
        size >>= 1;
    } else if (t->format == 0x28000000) {
        size >>= 2;
    }
    size += 0x800;
    return size;
}

unsigned long kmyCalcPaletteTextureSize(KmTex *t)
{
    unsigned long w;
    unsigned long h;
    unsigned long size;
    unsigned long m;

    w = t->width;
    h = t->height;
    size = w * h;
    if (t->flags & 0x80000000) {
        w >>= 1;
        h >>= 1;
        m = (w < h) ? w : h;
        while (m > 1) {
            size += w * h;
            w >>= 1;
            h >>= 1;
            m >>= 1;
        }
        if (w == h) {
            size += 1;
        } else {
            size += w * h;
        }
        if (t->format == 0x28000000) {
            size += 43;
        } else {
            size += 11;
        }
    }
    if (t->format == 0x28000000) {
        if (size == 1) {
            size = 1;
        } else {
            size >>= 1;
        }
    }
    return size;
}

const unsigned long kmtex_CodebookSize[7] = {0, 0, 0, 0x80, 0x80, 0x100, 0x400};
const unsigned long kmtex_CodebookSizeMM[7] = {0, 0, 0, 0x80, 0x80, 0x200, 0x800};
const unsigned long kmtex_MapSize2[11] = {
    0, 0, 0, 0xac, 0x2ac, 0xaac, 0x2aac, 0xaaac, 0x2aaac, 0xaaaac, 0x2aaaac
};
const unsigned long kmtex_VQsize[11] = {
    0, 1, 4, 0x10, 0x40, 0x100, 0x400, 0x1000, 0x4000, 0x10000, 0x40000
};
const unsigned long kmtex_VQMMsize[11] = {
    1, 2, 6, 0x16, 0x56, 0x156, 0x556, 0x1556, 0x5556, 0x15556, 0x55556
};

typedef struct {
    unsigned long w;
    unsigned long h;
} KmDim;

unsigned long kmyCalcSmallVQTextureSize(KmTex *t)
{
    volatile KmDim dim;
    unsigned long w;
    unsigned long h;
    unsigned long size;
    unsigned long m;
    int lvl;

    w = t->width;
    dim.w = w;
    w >>= 1;
    h = t->height;
    dim.h = h;
    h = h >> 1;
    size = w * h;
    lvl = kmtex_GetTextureLevel(dim.w, dim.h);
    if (t->flags & 0x80000000) {
        w >>= 1;
        h >>= 1;
        m = (w < h) ? w : h;
        while (m > 1) {
            size += w * h;
            w >>= 1;
            h >>= 1;
            m >>= 1;
        }
        if (w == h) {
            size += 2;
        } else {
            size += w * h;
        }
        size += 10;
        size += kmtex_CodebookSizeMM[lvl];
    } else {
        size += kmtex_CodebookSize[lvl];
    }
    return size;
}
