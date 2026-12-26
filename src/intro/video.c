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

extern Player *intro_8c0669c0;
extern int intro_8c0669e8;
extern int intro_8c0669ec;
extern int intro_8c0669f0;

static Uint32 s_chain = 0;
static StripContext s_context = {
    { 0x90, 2, 0, 0, 1, 0, 1, 7, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
      8, 6, 0, 0, 2, 0, 1, 0, 0, 0, 1, 0, 4, 3, 0 },
    0,
};

Surface intro_8c082a00;
Surface intro_8c082a20;
VertexBuffer intro_8c082a40;
StripHead intro_8c082b30;
Surface *intro_8c082b70[2];
VideoConfig intro_8c082b78;
void *intro_8c082d70;
Sint32 intro_8c082d74[3];
Uint8 intro_8c082d80[0x1900];

void intro_8c010080(void);
void intro_8c0104a8(Sint32 mode, Sint32 format, Sint32 count);
void intro_8c0109f8(void);

void *memcpy(void *dst, const void *src, Uint32 n);
void *memset(void *dst, int c, Uint32 n);
int syCblCheck(void);
void syBtExit(void);
void *syMalloc(Uint32 size);
void syFree(void *p);
Uint32 syChainAddHandler(int ev, void (*fn)(void *), Uint32 prio, void *arg);
void syChainDeleteHandler(Uint32 id);
void pdExecPeripheralServer(void);
void fn_8c11e1d2(void);
Sint32 gdFsChangeDir(const char *name);

int kmSetDisplayMode(int mode, int bpp, int dither, int aa);
int fn_8c0b79c0(void (*fn)(void *), long a);
int fn_8c0b8568(VideoConfig *config);
int fn_8c0b8448(KMPACKEDARGB color);
int kmGenerateStripHead01(StripHead *head, StripContext *ctx);
int fn_8c0b8094(VideoConfig *config);
int fn_8c0b7f3c(VertexBuffer *desc);
int kmStartStrip(VertexBuffer *desc, StripHead *head);
int fn_8c0b8acc(VertexBuffer *desc, void *vertex, int type, int size);
int fn_8c0b8ac8(VertexBuffer *desc);
int fn_8c0b8260(VertexBuffer *desc);
int fn_8c0b8478(int flag);
int kmEndScene(VideoConfig *config);
int kmWaitVBlank(void);
int kmGetRenderStatus(Sint32 frame);
int fn_8c0b8764(Surface *surf, int width, int height, int type);
int fn_8c0b899c(Surface *surf, void *src);
int kmGenerateStripHead03(StripHead *head, StripContext *ctx);
int kmFreeTexture(Surface *surf);

Sint32 fn_8c0e2df8(void);
Sint32 a64FileGetSize(const char *name, Uint32 *size);
Sint32 a64FileLoad(const char *name, void *buf, Uint32 size);
void acIntInstallCallbackHandler(void *fn);
Sint32 acIntInit(void);
Sint32 acSystemInit(Sint32 type, void *driver, Uint32 size, Sint32 messaging);
Sint32 fn_8c0bb340(void);
Uint32 acSystemGetFirstFreeSoundMemory(void);
Sint32 acSetTransferMode(Sint32 mode);
void mwSetupAudio64(Uint32 sound_ram, Uint32 size, Sint32 *ports, Uint32 nport);

void intro_8c01063c(int *p)
{
    p[1] = 1;
}

VertexBuffer *intro_8c010642(Sint32 *mode, Sint32 *format, Sint32 *count, Sint32 *latency)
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
    intro_8c0104a8(*mode, *format, *count);
    if (*mode == 122) {
        fn_8c0b79c0((void (*)(void *))intro_8c01063c, 0);
        kmSetDisplayMode(122, 4, 1, 0);
    }

    intro_8c082b70[0] = &intro_8c082a00;
    intro_8c082b70[1] = &intro_8c082a20;
    intro_8c082d70 = (void *)(((Uint32)syMalloc(0x100000) & 0x0fffffff) | 0xa0000000);
    intro_8c082b78.size = sizeof(intro_8c082b78);
    intro_8c082b78.flags = 0x100031;
    intro_8c082b78.surfaces = intro_8c082b70;
    intro_8c082b78.surface_count = 2;
    intro_8c082b78.texture_memory = 0x400000;
    intro_8c082b78.texture_count = 64;
    intro_8c082b78.small_vq_count = 64;
    intro_8c082b78.vertex_buffer = intro_8c082d80;
    intro_8c082b78.buffer_desc = &intro_8c082a40;
    intro_8c082b78.bank_count = 2;
    intro_8c082b78.texture_work = intro_8c082d70;
    intro_8c082b78.texture_work_size = 0x100000;
    intro_8c082b78.opaque = 1;
    intro_8c082b78.opaque_mod = 0;
    intro_8c082b78.trans_mod = 0;
    intro_8c082b78.buffer_share[0] = 0.0f;
    intro_8c082b78.buffer_share[1] = 0.0f;
    intro_8c082b78.buffer_share[2] = 100.0f;
    intro_8c082b78.buffer_share[3] = 0.0f;
    intro_8c082b78.buffer_share[4] = 0.0f;
    fn_8c0b8568(&intro_8c082b78);

    border.packed = 0;
    fn_8c0b8448(border);
    kmGenerateStripHead01(&intro_8c082b30, &s_context);
    gdFsChangeDir("\\QUAKE3\\INTRO");
    return &intro_8c082a40;
}

void intro_8c01075c(void)
{
}

void intro_8c010760(void (*fn)(void *))
{
    if (s_chain) {
        syChainDeleteHandler(s_chain);
    }
    s_chain = syChainAddHandler(0x900, fn, 0x90, NULL);
}

void intro_8c01078c(void)
{
    fn_8c0b8094(&intro_8c082b78);
    fn_8c0b7f3c(&intro_8c082a40);
}

void intro_8c010820(void)
{
    FlatVertex v[4];
    FlatVertex *p;
    float t;
    int i;

    if (intro_8c0669ec) {
        t = (intro_8c0669f0 - intro_8c0669ec) * 1.5f / TICKS;
        if (t > 1.0f) {
            t = 1.0f;
            intro_8c0669e8 = 1;
        }
        kmStartStrip(&intro_8c082a40, &intro_8c082b30);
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
            fn_8c0b8acc(&intro_8c082a40, p, 1, sizeof(*p));
        }
        fn_8c0b8ac8(&intro_8c082a40);
        intro_8c0669c0->vtbl->SetOutVol(intro_8c0669c0, (Sint32)(-(t * 999.0f) / 4.0f));
    }
    fn_8c0b8260(&intro_8c082a40);
    intro_8c082d74[1] = intro_8c082d74[0];
    intro_8c082d74[0] = fn_8c0b8478(0);
    kmEndScene(&intro_8c082b78);
    pdExecPeripheralServer();
    fn_8c11e1d2();
}

void intro_8c0109f8(void)
{
    int stat;

    for (;;) {
        stat = kmGetRenderStatus(intro_8c082d74[1]);
        if (stat != NOT_FINISHED) {
            break;
        }
        kmWaitVBlank();
    }
}

void intro_8c010a22(void)
{
    const char *name;
    Uint32 size;
    Sint32 ports[8];
    Uint32 room;
    void *driver;
    Uint32 ram;
    Uint32 i;

    fn_8c0e2df8();
    acIntInstallCallbackHandler(NULL);
    if (!acIntInit()) {
        intro_8c010080();
    }
    name = "AUDIO64.DRV";
    if (!a64FileGetSize(name, &size)) {
        intro_8c010080();
    }
    room = (size + SECTOR - 1) & ~(SECTOR - 1);
    driver = syMalloc(room);
    if (driver == NULL) {
        intro_8c010080();
    }
    if (!a64FileLoad(name, driver, room)) {
        intro_8c010080();
    }
    if (!acSystemInit(1, driver, size, 0)) {
        intro_8c010080();
    }
    syFree(driver);
    ram = acSystemGetFirstFreeSoundMemory();
    for (i = 0; i < 8; i++) {
        ports[i] = i;
    }
    mwSetupAudio64(ram, 0x20200, ports, 8);
    acSetTransferMode(1);
}

void intro_8c010ae4(void)
{
    fn_8c0bb340();
}

/* Loads a 512x512 PVR, fades it in, shows it for some seconds and fades it out. */
void intro_8c010b44(const char *name, float seconds)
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
        intro_8c010080();
    }
    size = (size + SECTOR - 1) & ~(SECTOR - 1);
    buf = syMalloc(size);
    if (buf == NULL) {
        intro_8c010080();
    }
    if (!a64FileLoad(name, buf, size)) {
        intro_8c010080();
    }
    stat = fn_8c0b8764(&tex, 512, 512, 257);
    if (stat) {
        intro_8c010080();
    }
    stat = fn_8c0b899c(&tex, (Uint8 *)buf + 16);
    if (stat) {
        intro_8c010080();
    }
    syFree(buf);

    memcpy(&ctx, &s_context, sizeof(ctx));
    ctx.texture = &tex;
    memset(&head, 0, sizeof(head));
    stat = kmGenerateStripHead03(&head, &ctx);
    if (stat) {
        intro_8c010080();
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

    start = intro_8c0669f0;
    leaving = 0;
    for (;;) {
        t = (intro_8c0669f0 - start) * 1.0f / TICKS;
        if (!leaving) {
            if (t >= seconds) {
                leaving = 1;
                start = intro_8c0669f0;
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
        fn_8c0b8094(&intro_8c082b78);
        fn_8c0b7f3c(&intro_8c082a40);
        kmStartStrip(&intro_8c082a40, &head);
        for (p = v, i = 0; i < 4; i++, p++) {
            fn_8c0b8acc(&intro_8c082a40, p, 3, sizeof(*p));
        }
        fn_8c0b8ac8(&intro_8c082a40);
        fn_8c0b8260(&intro_8c082a40);
        intro_8c082d74[1] = intro_8c082d74[0];
        intro_8c082d74[0] = fn_8c0b8478(0);
        kmEndScene(&intro_8c082b78);
    }
    intro_8c0109f8();
    kmFreeTexture(&tex);
}
