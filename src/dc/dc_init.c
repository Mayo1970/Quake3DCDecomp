/* DC system start-up and shutdown over Shinobi and Kamui2. */
#define DC_ASSERT(x) if (!(x)) DC_AssertFailed(__FILE__, __LINE__)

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
extern void *dc_frameBuffers[2];
extern kmConfig_t dc_kmConfig;
extern int dc_vertexBuffDesc;
extern int dc_frameBuffer0;
extern int dc_frameBuffer1;
extern Uint32 dc_vblankHandlerId;
extern char dc_mapleRecvBuf[];
extern char dc_mapleSendBuf[];
extern char dc_textureWork[];
extern int randSeed;

static int s_vblankCount;

void Sys_Error(const char *fmt, ...);
void DC_Printf(const char *fmt, ...);
void DC_SetMasterVolume(float volume);
void DC_InitTimer(void);
void DC_RenderDoneCallback(void);
void DC_InitInput(void);
void DC_InitFileSystem(void);
void DC_ShowTitleScreen(void);
void DC_InitAudio(void);
int Sys_Milliseconds(void);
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
int kmInitDevice(unsigned long mode);
int kmSetDisplayMode(int mode, int bpp, int dither, int aa);
int kmSetWaitVsyncCount(long n);
int kmSetPALEXTCallback(void (*fn)(void *), long a);
int kmSetEORCallback(void (*fn)(void), long b);
int kmSetSystemConfiguration(kmConfig_t *config);
int kmSetBorderColor(KMPACKEDARGB color);

#pragma inline(DC_AssertFailed)
void DC_AssertFailed(const char *file, int line)
{
    Sys_Error("FAILURE:\nFile: %s\nLine: %d", file, line);
}

void DC_VBlankHandler(void *arg)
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

void DC_PALExtCallback(int *p)
{
    p[1] = 1;
}

void Sys_Quit(void)
{
    DC_SetMasterVolume(0.0f);
    gdFsFinish();
    pdExitPeripheral();
    syMallocFinish();
    syHwFinish();
    _builtin_set_imask(15);
    syBtExit();
    for (;;) {
    }
}

void DC_InitSystem(void)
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
    kmInitDevice(0);
    kmSetDisplayMode(mode, 0, 1, 0);
    kmSetWaitVsyncCount(1);
    syHwInit2();
    pdInitPeripheral(0, dc_mapleRecvBuf, dc_mapleSendBuf);
    _builtin_set_imask(0);

    if (mode == 122) {
        kmSetPALEXTCallback((void (*)(void *))DC_PALExtCallback, 0);
        kmSetDisplayMode(122, 0, 1, 0);
    }

    DC_Printf("\n**** QUAKE3 DREAMCAST ****\n");
    DC_Printf("Code Size:  %d\n", (Uint32)heap - 0x8c000000);
    DC_Printf("Heap Start: 0x%x\n", heap);
    DC_Printf("Heap Size:  %d\n", size);
    Hunk_Init(heap, size);
    DC_InitTimer();
    kmSetEORCallback(DC_RenderDoneCallback, 0);

    dc_frameBuffers[0] = &dc_frameBuffer0;
    dc_frameBuffers[1] = &dc_frameBuffer1;
    dc_kmConfig.size = 504;
    dc_kmConfig.flags = 48;
    dc_kmConfig.surfaces = dc_frameBuffers;
    dc_kmConfig.numFrameBuffers = 2;
    dc_kmConfig.textureMemory = 0x408000;
    dc_kmConfig.numTextures = 512;
    dc_kmConfig.numSmallVQ = 48;
    dc_kmConfig.vertexBuffer = dc_textureWork;
    dc_kmConfig.bufferDesc = &dc_vertexBuffDesc;
    dc_kmConfig.numBanks = 2;
    dc_kmConfig.opaque = 1;
    dc_kmConfig.opaqueMod = 1;
    dc_kmConfig.transMod = 2;
    stat = kmSetSystemConfiguration(&dc_kmConfig);
#line 266 "dc/dc_init.c"
    DC_ASSERT(stat == 0);

    border.packed = 0;
    kmSetBorderColor(border);
    DC_InitInput();
    DC_InitFileSystem();
    dc_vblankHandlerId = syChainAddHandler(2304, DC_VBlankHandler, 144, 0);
    DC_ShowTitleScreen();
    DC_InitAudio();
    randSeed = Sys_Milliseconds();
    DC_Printf("DC_InitSystem: End\n");
}
