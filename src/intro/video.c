/* INTRO.BIN: video and sound start-up, the fade over the movies and the legal screens. */
#define NULL 0
#define KEEP 32
#define SECTOR 2048
#define NOT_FINISHED 102
#define TICKS 60.0f

typedef unsigned char Uint8;
typedef long Sint32;
typedef unsigned long Uint32;

typedef struct {
    Uint32 packed;
} KMPACKEDARGB;

typedef struct {
    Uint32 words[8];
} Surface;

typedef struct {
    Uint32 words[60];
} VertexBuffer;

typedef struct {
    Uint32 words[16];
} StripHead;

typedef struct {
    Uint32 words[35];
    void *texture;
} StripContext;

typedef struct {
    Uint32 size;
    Uint32 flags;
    Surface **surfaces;
    Uint32 surface_count;
    Uint32 pad16;
    Uint32 texture_memory;
    Uint32 texture_count;
    Uint32 small_vq_count;
    void *vertex_buffer;
    VertexBuffer *buffer_desc;
    Uint32 bank_count;
    void *texture_work;
    Uint32 texture_work_size;
    Uint32 opaque;
    Uint32 opaque_mod;
    Uint32 pad60;
    Uint32 pad64;
    Uint32 trans_mod;
    float buffer_share[5];
    Uint32 rest[33];
    Uint32 reserved[70];
} VideoConfig;

typedef struct {
    Uint32 control;
    float x;
    float y;
    float z;
    float a;
    float r;
    float g;
    float b;
} FlatVertex;

typedef struct {
    Uint32 control;
    float x;
    float y;
    float z;
    float u;
    float v;
    Uint32 color;
    Uint32 offset_color;
} TexVertex;

typedef struct Player Player;

typedef struct {
    void *calls[11];
    void (*SetOutVol)(Player *ply, Sint32 volume);
} PlayerVtbl;

struct Player {
    PlayerVtbl *vtbl;
};

extern Player *introPlayer;
extern int introMovieDone;
extern int introFadeStart;
extern int introTicks;

static Uint32 s_chain = 0;
static StripContext s_context = {
    { 0x90, 2, 0, 0, 1, 0, 1, 7, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
      8, 6, 0, 0, 2, 0, 1, 0, 0, 0, 1, 0, 4, 3, 0 },
    0,
};

Surface introFrameSurface0;
Surface introFrameSurface1;
VertexBuffer introVertexBufferDesc;
StripHead introFadeStripHead;
Surface *introSurfaces[2];
VideoConfig introVideoConfig;
void *introTextureWork;
Sint32 introFrameIds[3];
Uint8 introVertexBuffer[0x1900];

void Intro_ExitToBoot(void);
void Intro_InitSystem(Sint32 mode, Sint32 format, Sint32 count);
void Intro_WaitRender(void);

void *memcpy(void *dst, const void *src, Uint32 n);
void *memset(void *dst, int c, Uint32 n);
int syCblCheck(void);
void syBtExit(void);
void *syMalloc(Uint32 size);
void syFree(void *p);
Uint32 syChainAddHandler(int ev, void (*fn)(void *), Uint32 prio, void *arg);
void syChainDeleteHandler(Uint32 id);
void pdExecPeripheralServer(void);
void pdMouseExecServer(void);
Sint32 gdFsChangeDir(const char *name);

int kmSetDisplayMode(int mode, int bpp, int dither, int aa);
int kmSetPALEXTCallback(void (*fn)(void *), long a);
int kmSetSystemConfiguration(VideoConfig *config);
int kmSetBorderColor(KMPACKEDARGB color);
int kmGenerateStripHead01(StripHead *head, StripContext *ctx);
int kmBeginScene(VideoConfig *config);
int kmBeginPass(VertexBuffer *desc);
int kmStartStrip(VertexBuffer *desc, StripHead *head);
int kmSetVertex(VertexBuffer *desc, void *vertex, int type, int size);
int kmEndStrip(VertexBuffer *desc);
int kmEndPass(VertexBuffer *desc);
int kmRender(int flag);
int kmEndScene(VideoConfig *config);
int kmWaitVBlank(void);
int kmGetRenderStatus(Sint32 frame);
int kmCreateTextureSurface(Surface *surf, int width, int height, int type);
int kmLoadTexture(Surface *surf, void *src);
int kmGenerateStripHead03(StripHead *head, StripContext *ctx);
int kmFreeTexture(Surface *surf);

Sint32 a64FileInit(void);
Sint32 a64FileGetSize(const char *name, Uint32 *size);
Sint32 a64FileLoad(const char *name, void *buf, Uint32 size);
void acIntInstallCallbackHandler(void *fn);
Sint32 acIntInit(void);
Sint32 acSystemInit(Sint32 type, void *driver, Uint32 size, Sint32 messaging);
Sint32 acSystemShutdown(void);
Uint32 acSystemGetFirstFreeSoundMemory(void);
Sint32 acSetTransferMode(Sint32 mode);
void mwSetupAudio64(Uint32 sound_ram, Uint32 size, Sint32 *ports, Uint32 nport);

void Intro_PALExtCallback(int *p)
{
    p[1] = 1;
}

VertexBuffer *Intro_InitVideo(Sint32 *mode, Sint32 *format, Sint32 *count, Sint32 *latency)
{
    KMPACKEDARGB border;

    switch (syCblCheck()) {
    case 0:
        *mode = 56;
        break;
    case 2:
        *mode = 122;
        break;
    case 1:
        *mode = 49;
        break;
    default:
        syBtExit();
    }
    *format = 4;
    *count = 1;
    *latency = 2;
    Intro_InitSystem(*mode, *format, *count);
    if (*mode == 122) {
        kmSetPALEXTCallback((void (*)(void *))Intro_PALExtCallback, 0);
        kmSetDisplayMode(122, 4, 1, 0);
    }

    introSurfaces[0] = &introFrameSurface0;
    introSurfaces[1] = &introFrameSurface1;
    introTextureWork = (void *)(((Uint32)syMalloc(0x100000) & 0x0fffffff) | 0xa0000000);
    introVideoConfig.size = sizeof(introVideoConfig);
    introVideoConfig.flags = 0x100031;
    introVideoConfig.surfaces = introSurfaces;
    introVideoConfig.surface_count = 2;
    introVideoConfig.texture_memory = 0x400000;
    introVideoConfig.texture_count = 64;
    introVideoConfig.small_vq_count = 64;
    introVideoConfig.vertex_buffer = introVertexBuffer;
    introVideoConfig.buffer_desc = &introVertexBufferDesc;
    introVideoConfig.bank_count = 2;
    introVideoConfig.texture_work = introTextureWork;
    introVideoConfig.texture_work_size = 0x100000;
    introVideoConfig.opaque = 1;
    introVideoConfig.opaque_mod = 0;
    introVideoConfig.trans_mod = 0;
    introVideoConfig.buffer_share[0] = 0.0f;
    introVideoConfig.buffer_share[1] = 0.0f;
    introVideoConfig.buffer_share[2] = 100.0f;
    introVideoConfig.buffer_share[3] = 0.0f;
    introVideoConfig.buffer_share[4] = 0.0f;
    kmSetSystemConfiguration(&introVideoConfig);

    border.packed = 0;
    kmSetBorderColor(border);
    kmGenerateStripHead01(&introFadeStripHead, &s_context);
    gdFsChangeDir("\\QUAKE3\\INTRO");
    return &introVertexBufferDesc;
}

void Intro_ShutdownVideo(void)
{
}

void Intro_SetVBlankHandler(void (*fn)(void *))
{
    if (s_chain) {
        syChainDeleteHandler(s_chain);
    }
    s_chain = syChainAddHandler(0x900, fn, 0x90, NULL);
}

void Intro_BeginFrame(void)
{
    kmBeginScene(&introVideoConfig);
    kmBeginPass(&introVertexBufferDesc);
}

void Intro_EndFrame(void)
{
    FlatVertex v[4];
    FlatVertex *p;
    float t;
    int i;

    if (introFadeStart) {
        t = (introTicks - introFadeStart) * 1.5f / TICKS;
        if (t > 1.0f) {
            t = 1.0f;
            introMovieDone = 1;
        }
        kmStartStrip(&introVertexBufferDesc, &introFadeStripHead);
        v[0].control = 0xe0000000;
        v[0].x = 0.0f;
        v[0].y = 480.0f;
        v[0].z = 1.0f;
        v[0].a = t;
        v[0].r = 0.0f;
        v[0].g = 0.0f;
        v[0].b = 0.0f;
        v[1].control = 0xe0000000;
        v[1].x = 0.0f;
        v[1].y = 0.0f;
        v[1].z = 1.0f;
        v[1].a = t;
        v[1].r = 0.0f;
        v[1].g = 0.0f;
        v[1].b = 0.0f;
        v[2].control = 0xe0000000;
        v[2].x = 640.0f;
        v[2].y = 480.0f;
        v[2].z = 1.0f;
        v[2].a = t;
        v[2].r = 0.0f;
        v[2].g = 0.0f;
        v[2].b = 0.0f;
        v[3].control = 0xf0000000;
        v[3].x = 640.0f;
        v[3].y = 0.0f;
        v[3].z = 1.0f;
        v[3].a = t;
        v[3].r = 0.0f;
        v[3].g = 0.0f;
        v[3].b = 0.0f;
        for (p = v, i = 0; i < 4; i++, p++) {
            kmSetVertex(&introVertexBufferDesc, p, 1, sizeof(*p));
        }
        kmEndStrip(&introVertexBufferDesc);
        introPlayer->vtbl->SetOutVol(introPlayer, (Sint32)(-(t * 999.0f) / 4.0f));
    }
    kmEndPass(&introVertexBufferDesc);
    introFrameIds[1] = introFrameIds[0];
    introFrameIds[0] = kmRender(0);
    kmEndScene(&introVideoConfig);
    pdExecPeripheralServer();
    pdMouseExecServer();
}

void Intro_WaitRender(void)
{
    int stat;

    for (;;) {
        stat = kmGetRenderStatus(introFrameIds[1]);
        if (stat != NOT_FINISHED) {
            break;
        }
        kmWaitVBlank();
    }
}

void Intro_InitAudio(void)
{
    const char *name;
    Uint32 size;
    Sint32 ports[8];
    Uint32 room;
    void *driver;
    Uint32 ram;
    Uint32 i;

    a64FileInit();
    acIntInstallCallbackHandler(NULL);
    if (!acIntInit()) {
        Intro_ExitToBoot();
    }
    name = "AUDIO64.DRV";
    if (!a64FileGetSize(name, &size)) {
        Intro_ExitToBoot();
    }
    room = (size + SECTOR - 1) & ~(SECTOR - 1);
    driver = syMalloc(room);
    if (driver == NULL) {
        Intro_ExitToBoot();
    }
    if (!a64FileLoad(name, driver, room)) {
        Intro_ExitToBoot();
    }
    if (!acSystemInit(1, driver, size, 0)) {
        Intro_ExitToBoot();
    }
    syFree(driver);
    ram = acSystemGetFirstFreeSoundMemory();
    for (i = 0; i < 8; i++) {
        ports[i] = i;
    }
    mwSetupAudio64(ram, 0x20200, ports, 8);
    acSetTransferMode(1);
}

void Intro_ShutdownAudio(void)
{
    acSystemShutdown();
}

/* Loads a 512x512 PVR, fades it in, shows it for some seconds and fades it out. */
void Intro_ShowScreen(const char *name, float seconds)
{
    Uint32 size;
    int start;
    int leaving;
    TexVertex v[4];
    Surface tex;
    StripHead head;
    StripContext ctx;
    TexVertex *p;
    void *buf;
    int stat;
    float t;
    int i;
    Uint32 color;

    if (!a64FileGetSize(name, &size)) {
        Intro_ExitToBoot();
    }
    size = (size + SECTOR - 1) & ~(SECTOR - 1);
    buf = syMalloc(size);
    if (buf == NULL) {
        Intro_ExitToBoot();
    }
    if (!a64FileLoad(name, buf, size)) {
        Intro_ExitToBoot();
    }
    stat = kmCreateTextureSurface(&tex, 512, 512, 257);
    if (stat) {
        Intro_ExitToBoot();
    }
    stat = kmLoadTexture(&tex, (Uint8 *)buf + 16);
    if (stat) {
        Intro_ExitToBoot();
    }
    syFree(buf);

    memcpy(&ctx, &s_context, sizeof(ctx));
    ctx.texture = &tex;
    memset(&head, 0, sizeof(head));
    stat = kmGenerateStripHead03(&head, &ctx);
    if (stat) {
        Intro_ExitToBoot();
    }

    v[0].control = 0xe0000000;
    v[0].x = 0.0f;
    v[0].y = 480.0f;
    v[0].z = 1.0f;
    v[0].u = 0.0f;
    v[0].v = 1.0f;
    v[1].control = 0xe0000000;
    v[1].x = 0.0f;
    v[1].y = 0.0f;
    v[1].z = 1.0f;
    v[1].u = 0.0f;
    v[1].v = 0.0f;
    v[2].control = 0xe0000000;
    v[2].x = 640.0f;
    v[2].y = 480.0f;
    v[2].z = 1.0f;
    v[2].u = 1.0f;
    v[2].v = 1.0f;
    v[3].control = 0xf0000000;
    v[3].x = 640.0f;
    v[3].y = 0.0f;
    v[3].z = 1.0f;
    v[3].u = 1.0f;
    v[3].v = 0.0f;

    start = introTicks;
    leaving = 0;
    for (;;) {
        t = (introTicks - start) * 1.0f / TICKS;
        if (!leaving) {
            if (t >= seconds) {
                leaving = 1;
                start = introTicks;
            }
        } else {
            t = 1.0f - t;
            if (t <= 0.0f) {
                break;
            }
        }
        if (t < 0.0f) {
            t = 0.0f;
        } else if (t > 1.0f) {
            t = 1.0f;
        }
        i = (int)(t * 255.0f);
        color = (i << 16) | (i << 8) | i | 0xff000000;
        for (i = 0; i < 4; i++) {
            v[i].color = color;
        }
        kmBeginScene(&introVideoConfig);
        kmBeginPass(&introVertexBufferDesc);
        kmStartStrip(&introVertexBufferDesc, &head);
        for (p = v, i = 0; i < 4; i++, p++) {
            kmSetVertex(&introVertexBufferDesc, p, 3, sizeof(*p));
        }
        kmEndStrip(&introVertexBufferDesc);
        kmEndPass(&introVertexBufferDesc);
        introFrameIds[1] = introFrameIds[0];
        introFrameIds[0] = kmRender(0);
        kmEndScene(&introVideoConfig);
    }
    Intro_WaitRender();
    kmFreeTexture(&tex);
}
