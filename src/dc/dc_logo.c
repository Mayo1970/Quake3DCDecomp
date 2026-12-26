/* Start-up title screen: loads a PVR and fades it in through Kamui2. */
#define DC_ASSERT(x) if (!(x)) fn_8c054f68(__FILE__, __LINE__)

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

kmStripContext_t g_8c101030 = {
    { 0x90, 2, 0, 0, 0, 0, 1, 7, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { { { 10, 11, 0, 0, 2, 0, 1, 0, 0, 0, 1, 0, 4, 3, 0 }, 0 } }
};

extern int g_8c2e52a0;
extern int g_8c2e52ac;
extern int g_8c2e54a4;

void fn_8c054f68(const char *file, int line);
int fn_8c054a02(const char *name, int mode);
int fn_8c054cc4(int f, int offset, int whence);
int fn_8c054b00(int f, void *buf, int len);
int fn_8c054a9a(int f);
void *Hunk_AllocateTempMemory(int size);
void Hunk_FreeTempMemory(void *buf);
int fn_8c057fb0(void);
void fn_8c055e60(void);
void *memset(void *dst, int c, unsigned long n);

int fn_8c0b8764(kmSurface_t *surf, int width, int height, int type);
int fn_8c0b899c(kmSurface_t *surf, char *src);
int kmGenerateStripHead03(kmStripHead_t *head, kmStripContext_t *ctx);
int fn_8c0b8094(void *config);
int fn_8c0b7f3c(void *desc);
int kmStartStrip(void *desc, kmStripHead_t *head);
int fn_8c0b8acc(void *desc, void *vertex, int type, int size);
int fn_8c0b8260(void *desc);
int fn_8c0b8478(int flag);
int kmEndScene(void *config);
int kmFreeTexture(kmSurface_t *surf);

void fn_8c053be8(void)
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

    f = fn_8c054a02("A:\\QUAKE3\\BASEQ3\\LOADING\\TITLELOADING.PVR", 512);
#line 30 "dc/dc_logo.c"
    DC_ASSERT(f >= 0);
    size = fn_8c054cc4(f, 0, 2);
    fn_8c054cc4(f, 0, 0);
    buf = Hunk_AllocateTempMemory(size);
    fn_8c054b00(f, buf, size);
    fn_8c054a9a(f);

    stat = fn_8c0b8764(&tex, 512, 512, 257);
#line 44 "dc/dc_logo.c"
    DC_ASSERT(stat == 0);
    stat = fn_8c0b899c(&tex, buf + 16);
#line 47 "dc/dc_logo.c"
    DC_ASSERT(stat == 0);
    Hunk_FreeTempMemory(buf);

    g_8c101030.image[0].texture = &tex;
    memset(&head, 0, sizeof(head));
    stat = kmGenerateStripHead03(&head, &g_8c101030);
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

    start = fn_8c057fb0();
    do {
        t = (int)(255 * 0.001f * (fn_8c057fb0() - start));
        if (t > 255) {
            t = 255;
        }
        color = (t << 16) | (t << 8) | t | 0xff000000;
        fn_8c0b8094(&g_8c2e52ac);
        fn_8c0b7f3c(&g_8c2e54a4);
        kmStartStrip(&g_8c2e54a4, &head);
        for (v = verts, i = 0; i < 4; i++, v++) {
            v->baseRGB = color;
            fn_8c0b8acc(&g_8c2e54a4, v, 3, 32);
        }
        fn_8c0b8260(&g_8c2e54a4);
        g_8c2e52a0 = 1;
        fn_8c0b8478(0);
        kmEndScene(&g_8c2e52ac);
    } while (color != 0xffffffff);

    fn_8c055e60();
    kmFreeTexture(&tex);
}
