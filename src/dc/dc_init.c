/* DC system start-up and shutdown over Shinobi and Kamui2. */
#define DC_ASSERT(x) if (!(x)) fn_8c054f68(__FILE__, __LINE__)

typedef unsigned char Uint8;
typedef long Sint32;
typedef unsigned long Uint32;

typedef struct {
    unsigned long packed;
} KMPACKEDARGB;

typedef struct {
    Uint32 size;
    Uint32 flags;
    void **surfaces;
    Uint32 numFrameBuffers;
    Uint32 pad16;
    Uint32 textureMemory;
    Uint32 numTextures;
    Uint32 numSmallVQ;
    void *vertexBuffer;
    void *bufferDesc;
    Uint32 numBanks;
    Uint32 pad44;
    Uint32 pad48;
    Uint32 opaque;
    Uint32 opaqueMod;
    Uint32 pad60;
    Uint32 pad64;
    Uint32 transMod;
} kmConfig_t;

extern Uint8 *_BSG_END;
extern void *g_8c2e52a4[2];
extern kmConfig_t g_8c2e52ac;
extern int g_8c2e54a4;
extern int g_8c2e54c4;
extern int g_8c2e54e4;
extern Uint32 g_8c2e5504;
extern char g_8c2e5508[];
extern char g_8c2f1528[];
extern char g_8c2fd560[];
extern int g_8c102154;

static int s_vblankCount;

void fn_8c05597c(const char *fmt, ...);
void fn_8c057fa4(const char *fmt, ...);
void fn_8c0540ce(float volume);
void fn_8c05802c(void);
void fn_8c057990(void);
void fn_8c05593a(void);
void fn_8c054760(void);
void fn_8c053be8(void);
void fn_8c0544e0(void);
int fn_8c057fb0(void);
void Hunk_Init(void *buf, int size);

Sint32 gdFsGetDrvStat(void);
Sint32 gdFsReqDrvStat(void);
void gdFsFinish(void);
void pdExitPeripheral(void);
void syMallocFinish(void);
void syHwFinish(void);
void syBtExit(void);
int syCblCheck(void);
void syHwInit(void);
void syHwInit2(void);
void syMallocInit(void *mem, Uint32 size);
void syStartGlobalConstructor(void);
void pdInitPeripheral(Sint32 logic, void *recvbuf, void *sendbuf);
Uint32 syChainAddHandler(int ev, void (*fn)(void *), Uint32 prio, void *arg);
int fn_8c0b7c52(unsigned long mode);
int kmSetDisplayMode(int mode, int bpp, int dither, int aa);
int fn_8c0b8420(long n);
int fn_8c0b79c0(void (*fn)(void *), long a);
int fn_8c0b79a8(void (*fn)(void), long b);
int fn_8c0b8568(kmConfig_t *config);
int fn_8c0b8448(KMPACKEDARGB color);

#pragma inline(fn_8c054f68)
void fn_8c054f68(const char *file, int line)
{
    fn_8c05597c("FAILURE:\nFile: %s\nLine: %d", file, line);
}

void fn_8c054f7e(void *arg)
{
    int stat;

    (void)arg;
    if (!(s_vblankCount & 127)) {
        stat = gdFsGetDrvStat();
        if (stat == 6 || stat == 0 || stat == 8) {
            gdFsReqDrvStat();
        }
    }
    s_vblankCount++;
}

void fn_8c054fb2(int *p)
{
    p[1] = 1;
}

void fn_8c054fb8(void)
{
    fn_8c0540ce(0.0f);
    gdFsFinish();
    pdExitPeripheral();
    syMallocFinish();
    syHwFinish();
    _builtin_set_imask(15);
    syBtExit();
    for (;;) {
    }
}

void fn_8c054fea(void)
{
    int mode;
    Uint8 *heap;
    int size;
    int pad[3];
    KMPACKEDARGB border;
    int stat;

    (void)pad;
    switch (syCblCheck()) {
    case 0:
        mode = 56;
        break;
    case 2:
        mode = 122;
        break;
    case 1:
        mode = 49;
        break;
    default:
        syBtExit();
    }

    _builtin_set_imask(15);
    syHwInit();
    heap = (Uint8 *)(((Uint32)_BSG_END + 31) & ~31);
    size = 0x8cff0000 - (Uint32)heap;
    syMallocInit(heap, 0x4000);
    heap += 0x4000;
    size += -0x4000;
    syStartGlobalConstructor();
    fn_8c0b7c52(0);
    kmSetDisplayMode(mode, 0, 1, 0);
    fn_8c0b8420(1);
    syHwInit2();
    pdInitPeripheral(0, g_8c2e5508, g_8c2f1528);
    _builtin_set_imask(0);

    if (mode == 122) {
        fn_8c0b79c0((void (*)(void *))fn_8c054fb2, 0);
        kmSetDisplayMode(122, 0, 1, 0);
    }

    fn_8c057fa4("\n**** QUAKE3 DREAMCAST ****\n");
    fn_8c057fa4("Code Size:  %d\n", (Uint32)heap - 0x8c000000);
    fn_8c057fa4("Heap Start: 0x%x\n", heap);
    fn_8c057fa4("Heap Size:  %d\n", size);
    Hunk_Init(heap, size);
    fn_8c05802c();
    fn_8c0b79a8(fn_8c057990, 0);

    g_8c2e52a4[0] = &g_8c2e54c4;
    g_8c2e52a4[1] = &g_8c2e54e4;
    g_8c2e52ac.size = 504;
    g_8c2e52ac.flags = 48;
    g_8c2e52ac.surfaces = g_8c2e52a4;
    g_8c2e52ac.numFrameBuffers = 2;
    g_8c2e52ac.textureMemory = 0x408000;
    g_8c2e52ac.numTextures = 512;
    g_8c2e52ac.numSmallVQ = 48;
    g_8c2e52ac.vertexBuffer = g_8c2fd560;
    g_8c2e52ac.bufferDesc = &g_8c2e54a4;
    g_8c2e52ac.numBanks = 2;
    g_8c2e52ac.opaque = 1;
    g_8c2e52ac.opaqueMod = 1;
    g_8c2e52ac.transMod = 2;
    stat = fn_8c0b8568(&g_8c2e52ac);
#line 266 "dc/dc_init.c"
    DC_ASSERT(stat == 0);

    border.packed = 0;
    fn_8c0b8448(border);
    fn_8c05593a();
    fn_8c054760();
    g_8c2e5504 = syChainAddHandler(2304, fn_8c054f7e, 144, 0);
    fn_8c053be8();
    fn_8c0544e0();
    g_8c102154 = fn_8c057fb0();
    fn_8c057fa4("DC_InitSystem: End\n");
}
