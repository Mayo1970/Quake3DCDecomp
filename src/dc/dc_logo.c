/* Start-up title screen: loads a PVR and fades it in through Kamui2. */
#define DC_ASSERT(x) if (!(x)) DC_AssertFailed(__FILE__, __LINE__)

typedef struct {
    unsigned long words[15];
    void *texture;
} kmImageControl_t;

typedef struct {
    unsigned long words[20];
    kmImageControl_t image[1];
} kmStripContext_t;

typedef struct {
    unsigned long words[16];
} kmStripHead_t;

typedef struct {
    unsigned long words[8];
} kmSurface_t;

typedef struct {
    unsigned long paramControl;
    float x;
    float y;
    float z;
    float u;
    float v;
    unsigned long baseRGB;
    unsigned long offsetRGB;
} kmVertex3_t;

kmStripContext_t dc_stripContext = {
    { 0x90, 2, 0, 0, 0, 0, 1, 7, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { { { 10, 11, 0, 0, 2, 0, 1, 0, 0, 0, 1, 0, 4, 3, 0 }, 0 } }
};

extern int dc_renderBusy;
extern int dc_kmConfig;
extern int dc_vertexBuffDesc;

void DC_AssertFailed(const char *file, int line);
int DC_open(const char *name, int mode);
int DC_lseek(int f, int offset, int whence);
int DC_read(int f, void *buf, int len);
int DC_close(int f);
void *Hunk_AllocateTempMemory(int size);
void Hunk_FreeTempMemory(void *buf);
int Sys_Milliseconds(void);
void DC_WaitForRender(void);
void *memset(void *dst, int c, unsigned long n);

int kmCreateTextureSurface(kmSurface_t *surf, int width, int height, int type);
int kmLoadTexture(kmSurface_t *surf, char *src);
int kmGenerateStripHead03(kmStripHead_t *head, kmStripContext_t *ctx);
int kmBeginScene(void *config);
int kmBeginPass(void *desc);
int kmStartStrip(void *desc, kmStripHead_t *head);
int kmSetVertex(void *desc, void *vertex, int type, int size);
int kmEndPass(void *desc);
int kmRender(int flag);
int kmEndScene(void *config);
int kmFreeTexture(kmSurface_t *surf);

void DC_ShowTitleScreen(void)
{
    kmVertex3_t verts[4];
    kmSurface_t tex;
    kmStripHead_t head;
    int start;
    int f;
    int size;
    char *buf;
    int stat;
    int t;
    int i;
    kmVertex3_t *v;
    unsigned long color;

    f = DC_open("A:\\QUAKE3\\BASEQ3\\LOADING\\TITLELOADING.PVR", 512);
#line 30 "dc/dc_logo.c"
    DC_ASSERT(f >= 0);
    size = DC_lseek(f, 0, 2);
    DC_lseek(f, 0, 0);
    buf = Hunk_AllocateTempMemory(size);
    DC_read(f, buf, size);
    DC_close(f);

    stat = kmCreateTextureSurface(&tex, 512, 512, 257);
#line 44 "dc/dc_logo.c"
    DC_ASSERT(stat == 0);
    stat = kmLoadTexture(&tex, buf + 16);
#line 47 "dc/dc_logo.c"
    DC_ASSERT(stat == 0);
    Hunk_FreeTempMemory(buf);

    dc_stripContext.image[0].texture = &tex;
    memset(&head, 0, sizeof(head));
    stat = kmGenerateStripHead03(&head, &dc_stripContext);
#line 57 "dc/dc_logo.c"
    DC_ASSERT(stat == 0);

    verts[0].paramControl = 0xe0000000;
    verts[0].x = 0.0f;
    verts[0].y = 480.0f;
    verts[0].z = 1.0f;
    verts[0].u = 0.0f;
    verts[0].v = 1.0f;
    verts[1].paramControl = 0xe0000000;
    verts[1].x = 0.0f;
    verts[1].y = 0.0f;
    verts[1].z = 1.0f;
    verts[1].u = 0.0f;
    verts[1].v = 0.0f;
    verts[2].paramControl = 0xe0000000;
    verts[2].x = 640.0f;
    verts[2].y = 480.0f;
    verts[2].z = 1.0f;
    verts[2].u = 1.0f;
    verts[2].v = 1.0f;
    verts[3].paramControl = 0xf0000000;
    verts[3].x = 640.0f;
    verts[3].y = 0.0f;
    verts[3].z = 1.0f;
    verts[3].u = 1.0f;
    verts[3].v = 0.0f;

    start = Sys_Milliseconds();
    do {
        t = (int)(255 * 0.001f * (Sys_Milliseconds() - start));
        if (t > 255) {
            t = 255;
        }
        color = (t << 16) | (t << 8) | t | 0xff000000;
        kmBeginScene(&dc_kmConfig);
        kmBeginPass(&dc_vertexBuffDesc);
        kmStartStrip(&dc_vertexBuffDesc, &head);
        for (v = verts, i = 0; i < 4; i++, v++) {
            v->baseRGB = color;
            kmSetVertex(&dc_vertexBuffDesc, v, 3, 32);
        }
        kmEndPass(&dc_vertexBuffDesc);
        dc_renderBusy = 1;
        kmRender(0);
        kmEndScene(&dc_kmConfig);
    } while (color != 0xffffffff);

    DC_WaitForRender();
    kmFreeTexture(&tex);
}
