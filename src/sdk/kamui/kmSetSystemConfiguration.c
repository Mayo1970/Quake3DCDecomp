/* Kamui2 (0xa8568): applies the system configuration. The dead blocks set SHC's register choice for the call
   addresses. */
typedef struct {
    char pad00[0x14];
    unsigned long size;
    char pad18[0x1c - 0x18];
    unsigned long addr;
} KmSurf;

typedef struct {
    unsigned long size;
    unsigned long flags;
    KmSurf **surfs;
    unsigned long nsurfs;
    unsigned long nStripBufferHeight;
    unsigned long nTextureMemorySize;
    int nNumOfTextureStruct;
    unsigned long nNumOfSmallVQStruct;
    unsigned long pTextureWork;
    unsigned long desc;
    unsigned long nNumOfVertexBank;
} KmConfig;

typedef struct {
    unsigned long w[5];
} KmSlot;

typedef struct {
    char pad00[0x28];
    unsigned long flicker_filter;
    unsigned long strip_buffer;
    char pad30[0x48 - 0x30];
    unsigned long nMaxPass;
    char pad4c[0x7d8 - 0x4c];
    unsigned long handle[2];
    unsigned long fb_handle[5];
    unsigned long wait_vsync_count;
    unsigned long vram_size;
    char pad7fc[0x82c - 0x7fc];
    unsigned long nCurrentTimeOutCount;
    unsigned long nRenderTimeOutCount;
    unsigned long nOBJOverflowCount;
    unsigned long nParamOverflowCount;
    char pad83c[0x854 - 0x83c];
    KmSlot MaxVertexSize[8];
    char pad8f4[0x93c - 0x8f4];
    unsigned long blanked;
    char pad940[0x960 - 0x940];
    unsigned long align_texture_2k;
} KmGlobal;

typedef struct {
    unsigned long vbuf_count;
    unsigned long nbuf_count;
    unsigned long fb_count;
    char pad0c[0x11b4 - 0x0c];
    unsigned long handle[2];
    unsigned long fb_handle[16];
    unsigned long max_pass;
} KmQueue;

extern KmGlobal kmiExtension;
extern volatile KmQueue kmiFlowCTRLExtension;

int kmiCheckSysConfigSetting(KmConfig *c);
int kmyInitAllocator(unsigned long a, unsigned long b, unsigned long c, unsigned long d, unsigned long e);
int kmyEnableASyncCopy(int on);
int kmySetStripBuffer(int on, unsigned long n);
void kmiFLWCTRLInitFLWControl(void);
int kmiCalculateWorkSize(KmConfig *c);
int kmiSetNativeBufferInfo(KmConfig *c);
int kmiAllocateFB(KmConfig *c);
int kmiSetVertexBufferBase(KmConfig *c);
int kmiInitVertexBufferDesc(KmConfig *c);
int kmiSetFBSurfaceDesc(KmConfig *c);
int kmiSetDisplayClipSize(void);
void kmyZeroMemory(unsigned long dst, unsigned long n);
int kmySetDisplayFrameBuffer(unsigned long a, unsigned long b);

int kmSetSystemConfiguration(KmConfig *c)
{
    unsigned long i;
    unsigned long j;

    kmiCheckSysConfigSetting(c);
    if (c->flags & 0x100) {
        kmiExtension.align_texture_2k = 1;
    } else {
        kmiExtension.align_texture_2k = 0;
    }
    kmyInitAllocator(kmiExtension.vram_size, c->nNumOfTextureStruct, c->pTextureWork, c->nNumOfSmallVQStruct,
        c->pTextureWork + (unsigned long)c->nNumOfTextureStruct * 24 / 4 * 4);
    if (c->flags & 0x100000) {
        kmyEnableASyncCopy(1);
    } else {
        kmyEnableASyncCopy(0);
    }
    if (c->flags & 2) {
        kmiExtension.strip_buffer = 1;
        kmySetStripBuffer(1, c->nStripBufferHeight);
    } else {
        kmiExtension.strip_buffer = 0;
        kmySetStripBuffer(0, 0);
    }
    kmiFLWCTRLInitFLWControl();
    kmiCalculateWorkSize(c);
    if (0.0f) {
        j = 0;
    }
    kmiSetNativeBufferInfo(c);
    if (0.0f) {
        j = 0;
    }
    kmiAllocateFB(c);
    if (0.0f) {
        j = 0;
    }
    kmiSetVertexBufferBase(c);
    if (0.0f) {
        j = 0;
    }
    kmiInitVertexBufferDesc(c);
    if (0.0f) {
        j = 0;
    }
    kmiSetFBSurfaceDesc(c);
    if (0.0f) {
        j = 0;
    }
    kmiSetDisplayClipSize();
    for (i = 0; i < 2; i++) {
        kmiFlowCTRLExtension.handle[i] = kmiExtension.handle[i];
    }
    for (i = 0; i < c->nsurfs; i++) {
        kmiFlowCTRLExtension.fb_handle[i] = kmiExtension.fb_handle[i];
        if (c->flags & 1) {
            kmyZeroMemory(c->surfs[i]->addr + 0xa5000000, c->surfs[i]->size);
        }
    }
    kmiExtension.nCurrentTimeOutCount = 30;
    kmiExtension.wait_vsync_count = 0;
    kmiFlowCTRLExtension.vbuf_count = c->nNumOfVertexBank;
    kmiFlowCTRLExtension.nbuf_count = 2;
    kmiFlowCTRLExtension.fb_count = c->nsurfs;
    kmiFlowCTRLExtension.max_pass = kmiExtension.nMaxPass;
    kmiExtension.nRenderTimeOutCount = 0;
    kmiExtension.nOBJOverflowCount = 0;
    kmiExtension.nParamOverflowCount = 0;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 5; j++) {
            kmiExtension.MaxVertexSize[i].w[j] = 0;
        }
    }
    if (kmiExtension.strip_buffer != 0 || kmiExtension.flicker_filter != 0) {
        kmySetDisplayFrameBuffer(kmiFlowCTRLExtension.fb_handle[0], kmiFlowCTRLExtension.fb_handle[1]);
    }
    kmiExtension.blanked = 1;
    return 0;
}
