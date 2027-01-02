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

extern clientStatic_t cls;
extern int uiShader_white;
extern int uiShader_splash1;

float sin(float x);
float cos(float x);
int rand(void);
void *memset(void *s, int c, unsigned int n);
void AxisClear(float axis[3][3]);
int S_RegisterSound(char *name);
void S_StartLocalSound(int sfx, int channel);
int FS_LoadZipFile(char *name);
void FS_UnloadZipFile(char *name);
int RE_RegisterShader(char *name);
void RE_ClearScene(void);
void RE_AddPolyToScene(int shader, int numVerts, polyVert_t *verts);
void RE_RenderScene(refdef_t *fd);
void UI2_RegisterShaders(shaderinfo_t *shaders);
unsigned int UI2_LerpColor(unsigned int from, unsigned int to, float frac);
void UI2_DrawPic(int x, int y, int w, int h, unsigned int color, int shader);

static int uiShader_uimajor;
static int uiShader_uisarge01;
static int uiShader_uisarge02;
static int uiShader_uistripe01;
static int uiShader_uislash03;
static int uiShader_uivisor01;
static int uiShader_uivisor02;
static int uiShader_uipatriot;
static int uiShader_uianarki;
static int uiShader_uiwrack;
static int uiShader_uitankjr;
static int uiShader_uiklesk;
static int uiShader_uicrash;
static int uiShader_uibfg;
static int uiShader_uirail;
static int uiShader_uirocket;
static int uiShader_uimachine;
static int uiShader_circuit;
static int uiSound_electric[2];
static int circuitNextSoundTime;

static layer_t backdropCharLayers0[] = {
    { 0, 29, 602, 422, &uiShader_uimajor },
    { -30, 24, 418, 456, &uiShader_uistripe01 },
    { 0, 40, 399, 440, &uiShader_uipatriot },
    { 0, 43, 402, 433, &uiShader_uianarki },
    { 0, 54, 494, 432, &uiShader_uiwrack }
};
static layer_t backdropCharLayers1[] = {
    { 13, 11, 184, 457, &uiShader_uislash03 },
    { 17, 25, 206, 429, &uiShader_uicrash }
};
static layer_t backdropCharLayers2[] = {
    { 181, 18, 459, 443, &uiShader_uivisor01 },
    { 260, 43, 403, 434, &uiShader_uisarge02 },
    { 78, 35, 562, 409, &uiShader_uitankjr },
    { 0, 9, 640, 462, &uiShader_uivisor02 },
    { 224, 40, 427, 440, &uiShader_uiklesk }
};
static layer_t backdropCharLayers3[] = {
    { 317, 90, 324, 391, &uiShader_uisarge01 }
};
static shaderinfo_t backdropCharShaders[] = {
    { &uiShader_uimajor, "uimajor" },
    { &uiShader_uisarge01, "uisarge01" },
    { &uiShader_uisarge02, "uisarge02" },
    { &uiShader_uistripe01, "uistripe01" },
    { &uiShader_uislash03, "uislash03" },
    { &uiShader_uivisor01, "uivisor01" },
    { &uiShader_uivisor02, "uivisor02" },
    { &uiShader_uipatriot, "uipatriot" },
    { &uiShader_uianarki, "uianarki" },
    { &uiShader_uiwrack, "uiwrack" },
    { &uiShader_uitankjr, "uitankjr" },
    { &uiShader_uiklesk, "uiklesk" },
    { &uiShader_uicrash, "uicrash" },
    { NULL, NULL }
};
static shaderinfo_t backdropWeaponShaders[] = {
    { &uiShader_uibfg, "uibfg" },
    { &uiShader_uimachine, "uimachine" },
    { &uiShader_uirocket, "uirocket" },
    { &uiShader_uirail, "uirail" },
    { NULL, NULL }
};
static float backdropPhases[] = { 1.5708f, 4.7123895f, 3.1415899f, 0 };
static int backdropLayerIndex[] = { 1, 1, 1, 1 };
static polyVert_t circuitCeilingVerts[] = {
    { { 1024, 1024, 175 }, { 0, 1 }, 0xff000000 },
    { { 8, 1024, 175 }, { 0, 0 }, 0xffff8888 },
    { { 8, -1024, 175 }, { 1, 0 }, 0xffff8888 },
    { { 1024, -1024, 175 }, { 1, 1 }, 0xff000000 }
};
static polyVert_t circuitFloorVerts[] = {
    { { 8, 1024, -175 }, { 0, 0 }, 0xffff8888 },
    { { 1024, 1024, -175 }, { 0, 1 }, 0xff000000 },
    { { 1024, -1024, -175 }, { 1, 1 }, 0xff000000 },
    { { 8, -1024, -175 }, { 1, 0 }, 0xffff8888 }
};

void UI2_DrawCharacterBackdrop(void)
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

    UI2_DrawPic(0, 0, 640, 480, 0xffffffff, uiShader_splash1);
    for (i = 0; i < 4; i++) {
        a = cls.realtime * 0.0005f + backdropPhases[i];
        f = sin(a) * 3;
        if (f <= -1) {
            if (backdropLayerIndex[i] > 0) {
                backdropLayerIndex[i] = -backdropLayerIndex[i];
            }
            continue;
        }
        if (f > 1) {
            f = 1;
        }
        if (backdropLayerIndex[i] < 0) {
            n = 1 - backdropLayerIndex[i];
            switch (i) {
            case 0:
                n = n % (sizeof(backdropCharLayers0) / sizeof(backdropCharLayers0[0]));
                break;
            case 1:
                n = n % (sizeof(backdropCharLayers1) / sizeof(backdropCharLayers1[0]));
                break;
            case 2:
                n = n % (sizeof(backdropCharLayers2) / sizeof(backdropCharLayers2[0]));
                break;
            case 3:
                n = n % (sizeof(backdropCharLayers3) / sizeof(backdropCharLayers3[0]));
                break;
            }
            backdropLayerIndex[i] = n + 1;
        }
        n = backdropLayerIndex[i] - 1;
        switch (i) {
        case 0:
            l = &backdropCharLayers0[n];
            break;
        case 1:
            l = &backdropCharLayers1[n];
            break;
        case 2:
            l = &backdropCharLayers2[n];
            break;
        case 3:
            l = &backdropCharLayers3[n];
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
        UI2_DrawPic(x, l->y, w, l->h * f, color, *l->shader);
    }
}

void UI2_DrawWeaponBackdrop(void)
{
    int i;
    unsigned int c;
    unsigned int color;
    float f;

    UI2_DrawPic(0, 0, 640, 480, 0x181830ff, uiShader_white);
    for (i = 0; i < 4; i++) {
        if ((f = sin(backdropPhases[i] + cls.realtime * 0.0005f) * 2 + 0.5f) <= 0) {
            continue;
        }
        if (i & 2) {
            c = 0x202030ff;
        } else {
            c = 0x101010ff;
        }
        color = UI2_LerpColor(0, c, f);
        UI2_DrawPic(0, 0, 640, 480, color, *backdropWeaponShaders[i].handle);
    }
}

void UI2_RegisterBackdrops(void)
{
    UI2_RegisterShaders(backdropCharShaders);
    UI2_RegisterShaders(backdropWeaponShaders);
    uiShader_circuit = RE_RegisterShader("ui/circuit");
    uiShader_splash1 = RE_RegisterShader("splash1");
    FS_LoadZipFile("sound/intro.zip");
    uiSound_electric[0] = S_RegisterSound("sound/misc/electric_01.adp");
    uiSound_electric[1] = S_RegisterSound("sound/misc/electric_02.adp");
    FS_UnloadZipFile("sound/intro.zip");
}

void UI2_DrawCircuitBackdrop(void)
{
    refdef_t refdef;
    polyVert_t verts[4];

    (void)verts;
    memset(&refdef, 0, sizeof(refdef));
    AxisClear(refdef.viewaxis);
    refdef.rdflags = 1;
    refdef.time = cls.realtime;
    refdef.width = 640;
    refdef.height = 480;
    refdef.fov_x = 90;
    refdef.fov_y = 73.74f;
    RE_ClearScene();
    RE_AddPolyToScene(uiShader_circuit, 4, circuitCeilingVerts);
    RE_AddPolyToScene(uiShader_circuit, 4, circuitFloorVerts);
    RE_RenderScene(&refdef);
    if (cls.realtime > circuitNextSoundTime) {
        S_StartLocalSound(uiSound_electric[rand() & 1], 0);
        circuitNextSoundTime = cls.realtime + rand() % 2500 + 1000;
    }
}
