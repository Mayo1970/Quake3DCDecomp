/* ui_backdrop.c; the DC menu backgrounds: pulsing character layers, pulsing weapon layers on dark blue, and the
   circuit scene. */
#ifdef __GNUC__
/* Host build only: the DC library prototypes below differ from GCC's built-ins. */
#pragma GCC diagnostic ignored "-Wbuiltin-declaration-mismatch"
#endif
#define NULL ((void *)0)

typedef struct {
    int x;
    int y;
    int w;
    int h;
    int *shader;
} layer_t;

typedef struct {
    int *handle;
    char *name;
} shaderinfo_t;

typedef struct {
    float xyz[3];
    float st[2];
    unsigned int modulate;
} polyVert_t;

typedef struct {
    int x;
    int y;
    int width;
    int height;
    float fov_x;
    float fov_y;
    float vieworg[3];
    float viewaxis[3][3];
    int time;
    int rdflags;
    unsigned char areamask[32];
    char text[8][32];
} refdef_t;

typedef struct {
    char pad0[160];
    int realtime;
} clientStatic_t;

extern clientStatic_t g_8c232be0;
extern int g_8c525aa0;
extern int g_8c525ccc;

float sin(float x);
float cos(float x);
int rand(void);
void *memset(void *s, int c, unsigned int n);
void AxisClear(float axis[3][3]);
int fn_8c0507cc(char *name);
void fn_8c050a88(int sfx, int channel);
int FS_LoadZipFile(char *name);
void FS_UnloadZipFile(char *name);
int RE_RegisterShader(char *name);
void RE_ClearScene(void);
void RE_AddPolyToScene(int shader, int numVerts, polyVert_t *verts);
void RE_RenderScene(refdef_t *fd);
void fn_8c0ae940(shaderinfo_t *shaders);
unsigned int fn_8c0aed34(unsigned int from, unsigned int to, float frac);
void fn_8c0af296(int x, int y, int w, int h, unsigned int color, int shader);

static int g_8c526ba4;
static int g_8c526ba8;
static int g_8c526bac;
static int g_8c526bb0;
static int g_8c526bb4;
static int g_8c526bb8;
static int g_8c526bbc;
static int g_8c526bc0;
static int g_8c526bc4;
static int g_8c526bc8;
static int g_8c526bcc;
static int g_8c526bd0;
static int g_8c526bd4;
static int g_8c526bd8;
static int g_8c526bdc;
static int g_8c526be0;
static int g_8c526be4;
static int g_8c526be8;
static int g_8c526bec[2];
static int g_8c526bf4;

static layer_t g_8c10f108[] = {
    { 0, 29, 602, 422, &g_8c526ba4 },
    { -30, 24, 418, 456, &g_8c526bb0 },
    { 0, 40, 399, 440, &g_8c526bc0 },
    { 0, 43, 402, 433, &g_8c526bc4 },
    { 0, 54, 494, 432, &g_8c526bc8 }
};
static layer_t g_8c10f16c[] = {
    { 13, 11, 184, 457, &g_8c526bb4 },
    { 17, 25, 206, 429, &g_8c526bd4 }
};
static layer_t g_8c10f194[] = {
    { 181, 18, 459, 443, &g_8c526bb8 },
    { 260, 43, 403, 434, &g_8c526bac },
    { 78, 35, 562, 409, &g_8c526bcc },
    { 0, 9, 640, 462, &g_8c526bbc },
    { 224, 40, 427, 440, &g_8c526bd0 }
};
static layer_t g_8c10f1f8[] = {
    { 317, 90, 324, 391, &g_8c526ba8 }
};
static shaderinfo_t g_8c10f20c[] = {
    { &g_8c526ba4, "uimajor" },
    { &g_8c526ba8, "uisarge01" },
    { &g_8c526bac, "uisarge02" },
    { &g_8c526bb0, "uistripe01" },
    { &g_8c526bb4, "uislash03" },
    { &g_8c526bb8, "uivisor01" },
    { &g_8c526bbc, "uivisor02" },
    { &g_8c526bc0, "uipatriot" },
    { &g_8c526bc4, "uianarki" },
    { &g_8c526bc8, "uiwrack" },
    { &g_8c526bcc, "uitankjr" },
    { &g_8c526bd0, "uiklesk" },
    { &g_8c526bd4, "uicrash" },
    { NULL, NULL }
};
static shaderinfo_t g_8c10f27c[] = {
    { &g_8c526bd8, "uibfg" },
    { &g_8c526be4, "uimachine" },
    { &g_8c526be0, "uirocket" },
    { &g_8c526bdc, "uirail" },
    { NULL, NULL }
};
static float g_8c10f2a4[] = { 1.5708f, 4.7123895f, 3.1415899f, 0 };
static int g_8c10f2b4[] = { 1, 1, 1, 1 };
static polyVert_t g_8c10f2c4[] = {
    { { 1024, 1024, 175 }, { 0, 1 }, 0xff000000 },
    { { 8, 1024, 175 }, { 0, 0 }, 0xffff8888 },
    { { 8, -1024, 175 }, { 1, 0 }, 0xffff8888 },
    { { 1024, -1024, 175 }, { 1, 1 }, 0xff000000 }
};
static polyVert_t g_8c10f324[] = {
    { { 8, 1024, -175 }, { 0, 0 }, 0xffff8888 },
    { { 1024, 1024, -175 }, { 0, 1 }, 0xff000000 },
    { { 1024, -1024, -175 }, { 1, 1 }, 0xff000000 },
    { { 8, -1024, -175 }, { 1, 0 }, 0xffff8888 }
};

void fn_8c0b637c(void)
{
    int i;
    int n;
    float a;
    float f;
    int k;
    unsigned int color;
    layer_t *l;
    float x;
    float c;
    float w;

    fn_8c0af296(0, 0, 640, 480, 0xffffffff, g_8c525ccc);
    for (i = 0; i < 4; i++) {
        a = g_8c232be0.realtime * 0.0005f + g_8c10f2a4[i];
        f = sin(a) * 3;
        if (f <= -1) {
            if (g_8c10f2b4[i] > 0) {
                g_8c10f2b4[i] = -g_8c10f2b4[i];
            }
            continue;
        }
        if (f > 1) {
            f = 1;
        }
        if (g_8c10f2b4[i] < 0) {
            n = 1 - g_8c10f2b4[i];
            switch (i) {
            case 0:
                n = n % (sizeof(g_8c10f108) / sizeof(g_8c10f108[0]));
                break;
            case 1:
                n = n % (sizeof(g_8c10f16c) / sizeof(g_8c10f16c[0]));
                break;
            case 2:
                n = n % (sizeof(g_8c10f194) / sizeof(g_8c10f194[0]));
                break;
            case 3:
                n = n % (sizeof(g_8c10f1f8) / sizeof(g_8c10f1f8[0]));
                break;
            }
            g_8c10f2b4[i] = n + 1;
        }
        n = g_8c10f2b4[i] - 1;
        switch (i) {
        case 0:
            l = &g_8c10f108[n];
            break;
        case 1:
            l = &g_8c10f16c[n];
            break;
        case 2:
            l = &g_8c10f194[n];
            break;
        case 3:
            l = &g_8c10f1f8[n];
            break;
        }
        k = f * 64 + 64;
        color = k << 24 | k << 16 | k << 8 | 255;
        c = cos(a);
        if (c < 0) {
            f = 1.05f - f * 0.05f;
            if (f < 1) {
                f = 1;
            }
        } else {
            f = 1;
        }
        if (i < 2) {
            w = l->w * f;
            x = l->x;
        } else {
            w = l->w * f;
            x = l->x + l->w - w;
        }
        fn_8c0af296(x, l->y, w, l->h * f, color, *l->shader);
    }
}

void fn_8c0b65a4(void)
{
    int i;
    unsigned int c;
    unsigned int color;
    float f;

    fn_8c0af296(0, 0, 640, 480, 0x181830ff, g_8c525aa0);
    for (i = 0; i < 4; i++) {
        if ((f = sin(g_8c10f2a4[i] + g_8c232be0.realtime * 0.0005f) * 2 + 0.5f) <= 0) {
            continue;
        }
        if (i & 2) {
            c = 0x202030ff;
        } else {
            c = 0x101010ff;
        }
        color = fn_8c0aed34(0, c, f);
        fn_8c0af296(0, 0, 640, 480, color, *g_8c10f27c[i].handle);
    }
}

void fn_8c0b6666(void)
{
    fn_8c0ae940(g_8c10f20c);
    fn_8c0ae940(g_8c10f27c);
    g_8c526be8 = RE_RegisterShader("ui/circuit");
    g_8c525ccc = RE_RegisterShader("splash1");
    FS_LoadZipFile("sound/intro.zip");
    g_8c526bec[0] = fn_8c0507cc("sound/misc/electric_01.adp");
    g_8c526bec[1] = fn_8c0507cc("sound/misc/electric_02.adp");
    FS_UnloadZipFile("sound/intro.zip");
}

void fn_8c0b6728(void)
{
    refdef_t refdef;
    polyVert_t verts[4];

    (void)verts;
    memset(&refdef, 0, sizeof(refdef));
    AxisClear(refdef.viewaxis);
    refdef.rdflags = 1;
    refdef.time = g_8c232be0.realtime;
    refdef.width = 640;
    refdef.height = 480;
    refdef.fov_x = 90;
    refdef.fov_y = 73.74f;
    RE_ClearScene();
    RE_AddPolyToScene(g_8c526be8, 4, g_8c10f2c4);
    RE_AddPolyToScene(g_8c526be8, 4, g_8c10f324);
    RE_RenderScene(&refdef);
    if (g_8c232be0.realtime > g_8c526bf4) {
        fn_8c050a88(g_8c526bec[rand() & 1], 0);
        g_8c526bf4 = g_8c232be0.realtime + rand() % 2500 + 1000;
    }
}
