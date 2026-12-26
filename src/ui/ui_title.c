/* ui_title.c; the DC SEGA splash, the intro scene with three player models and the title menu. */
#define NULL ((void *)0)

typedef float vec3_t[3];

typedef struct {
    int state;
    char pad4[152];
    int frametime;
    int realtime;
} clientStatic_t;

typedef struct {
    int type;
    int id;
    int x;
    int y;
    int flags;
    int (*callback)(void *item, int key);
    int (*key)(void *m, void *item, int down, int key);
    void (*draw)(void *item, int focus);
} item_t;

typedef struct {
    int unknown0;
    int count;
    void **items;
    void (*frame)(void);
    void (*draw)(void);
    int (*key)(void *item, int key);
    int unknown24;
    int cursor;
    int time;
    int frames;
    int depth;
} menu_t;

typedef struct {
    int *handle;
    char *name;
} shaderinfo_t;

typedef struct {
    int unknown0;
    int unknown4;
    float scalex;
    float scaley;
} font_t;

typedef struct {
    int x;
    int y;
    int width;
    int height;
    float fov_x;
    float fov_y;
    vec3_t vieworg;
    vec3_t viewaxis[3];
    int time;
    int rdflags;
    char areamask[32];
    char text[8][32];
} refdef_t;

typedef struct {
    int model;
    vec3_t origin;
    char pad16[620];
    int sound636;
    int sound640;
    char pad644[68];
    int weapon;
    char pad716[28];
    int silent;
    char pad748[20];
} model_t;

extern clientStatic_t g_8c232be0;
extern int g_8c5259f0;
extern int g_8c525a8c;
extern int g_8c525aa0;
extern int g_8c525c60;
extern int g_8c525c64;
extern int g_8c525c68;
extern int g_8c525c6c;
extern int g_8c525c70;
extern int g_8c525c74;
extern int g_8c525cc4;
extern int g_8c525cc8;
extern int g_8c525cd0;
extern int g_8c525cd4;
extern char *g_8c101af4[];
extern font_t g_8c10d0a0;

char *va(char *format, ...);
int sprintf(char *buf, const char *format, ...);
int rand(void);
void *memset(void *s, int c, unsigned long n);
double sin(double x);
double cos(double x);
void AnglesToAxis(vec3_t angles, vec3_t axis[3]);
void AxisClear(vec3_t axis[3]);
char *Info_ValueForKey(const char *s, const char *key);
void Cbuf_AddText(const char *text);
void Cvar_SetValue(const char *name, float value);
int FS_ReadFile(const char *name, void **buf);
int FS_LoadZipFile(const char *name);
void FS_UnloadZipFile(const char *name);
void RE_ClearScene(void);
void RE_AddDynamicLightToScene(vec3_t org, float intensity, float r, float g, float b);
void RE_RenderScene(refdef_t *fd);
int fn_8c0507cc(char *name);
void fn_8c050a88(int sfx, int channel);
int fn_8c05387c(int port, int a, int b, int c);
void fn_8c053e7c(int a);
void fn_8c053f16(void);
void fn_8c04c520(int controller, int localNum);
int fn_8c081cd2(int value);
void fn_8c081d34(int tag);
void fn_8c07ebc0(void);
void RE_LoadWorldMap(char *name);
int RE_RegisterShaderNoMip(char *name);
void fn_8c09bf7c(void);
void fn_8c09bfdc(int a, int b);
void fn_8c09ce2a(void);
void fn_8c09d02a(void);
void fn_8c0a8732(int mode, void (*func)(void), int arg);
void fn_8c0a9b04(int a, int b);
void UI_PlayerInfo_SetModel(model_t *m, char *name);
void UI_PlayerInfo_SetInfo(model_t *m, int legs, int torso, float *viewAngles, float *moveAngles, int weapon, int chat);
int fn_8c0ac804(void);
int fn_8c0ac882(int a);
void UI_DrawPlayer(model_t *m);
int fn_8c0ae092(menu_t *m, void *item, int key);
void fn_8c0ae34c(int x, int y, int w, int h, int a, int b);
void fn_8c0adf18(menu_t *m);
void fn_8c0ae612(int sound);
void fn_8c0ae69c(int a, int b);
void fn_8c0ae7a0(menu_t *m, int a);
void fn_8c0ae940(shaderinfo_t *shaders);
unsigned int fn_8c0aed34(int from, int to, float frac);
void fn_8c0aef24(int x, int y, font_t *font, unsigned int color, int style, char *text);
void fn_8c0af296(int x, int y, int w, int h, unsigned int color, int shader);
void fn_8c0af64c(int x, int y, int w, int h);
void fn_8c0b2520(void);

static void fn_8c0af8fe(void);
static int fn_8c0af8ea(void *item, int key);
static int fn_8c0b0320(void *m, void *item, int down, int key);
static void fn_8c0b03f0(void *item, int focus);
static int fn_8c0b0884(void *item, int key);
static void fn_8c0b08e0(void);
static int fn_8c0b0c94(void *item, int key);
static void fn_8c0b0d18(void);

static model_t g_8c525cd8;
static model_t g_8c525fd8;
static model_t g_8c5262d8;
static refdef_t g_8c5265d8;
static int g_8c526748;
static int g_8c52674c;
static int g_8c526750;
static int g_8c526754;
static int g_8c526758;
static int g_8c52675c;
static int g_8c526760;
static int g_8c526764[5];
static int g_8c526778;
static int g_8c52677c;
static float g_8c526780;
static int g_8c526784;
static int g_8c526788;
static int g_8c52678c;
static int g_8c526790;
static int g_8c526794;
static int g_8c526798;
static int g_8c52679c;
static int g_8c5267a0;
static int g_8c5267a4;
static int g_8c5267a8;
static int g_8c5267ac;
static int g_8c5267b0;
static int g_8c5267b4;
static int g_8c5267b8[3];
static int g_8c5267c4;
static int g_8c5267c8;

static shaderinfo_t g_8c10d930[] = {
    { &g_8c525cc4, "bracket1" },
    { &g_8c525cc8, "bracket2" },
    { &g_8c525c60, "ui/bracket1_layer" },
    { &g_8c525c64, "ui/bracket2_layer" },
    { &g_8c526748, "quake3banner1a" },
    { &g_8c52674c, "quake3banner1b" },
    { &g_8c526750, "ui/quake3_text1" },
    { &g_8c525cd0, "newlogo" },
    { &g_8c526754, "arena_a" },
    { &g_8c526758, "arena_r" },
    { &g_8c52675c, "arena_e" },
    { &g_8c526760, "arena_n" },
    { NULL, NULL }
};
static char *g_8c10d998[] = { "SINGLE PLAYER", "MULTI PLAYER", "INTERNET GAME", "LOAD GAME", "SETUP" };
static item_t g_8c10d9ac = { 105, 100, 320, 0, 0, fn_8c0b0884, fn_8c0b0320, fn_8c0b03f0 };
static void *g_8c10d9cc[] = { &g_8c10d9ac };
static menu_t g_8c10d9d0 = { 1, 1, g_8c10d9cc, fn_8c0b0d18, fn_8c0b08e0, fn_8c0b0c94, 0, 0, 0, 0, 0 };
static menu_t g_8c10d9fc = { 0, 0, NULL, NULL, fn_8c0af8fe, fn_8c0af8ea, 0, 0, 0, 0, 0 };
static int g_8c10da28[] = { 3, 1, 4, 0, 2 };

static void fn_8c0af8b0(void)
{
    if (!g_8c526788) {
        g_8c526788 = 3000;
    } else if (g_8c526788 < 0) {
        if (g_8c525a8c == 1) {
            fn_8c0ae69c(5, -1);
            fn_8c09bf7c();
        } else {
            fn_8c0ae69c(1, -1);
        }
    }
}

static int fn_8c0af8ea(void *item, int key)
{
    (void)item;
    if (g_8c526788 > 0 && key) {
        g_8c526788 = 1;
    }
    return 0;
}

static void fn_8c0af8fe(void)
{
    fn_8c0af296(64, 112, 512, 256, -1, g_8c525cd4);
    if (g_8c526788 > 0 && g_8c232be0.realtime - g_8c10d9fc.time >= g_8c526788) {
        g_8c526788 = -1;
        fn_8c0a8732(1, fn_8c0af8b0, 0);
    }
}

void fn_8c0af974(void)
{
    vec3_t angles;
    vec3_t org;
    float t;
    float x;
    float a;
    float d;

    g_8c5259f0 = g_8c232be0.realtime * 0.7f;
    g_8c5265d8.time = g_8c232be0.realtime;
    t = (g_8c232be0.realtime - g_8c10d9d0.time) * 0.00059999998f;
    if (t > 0) {
        if (t < 1.0f) {
            x = -500.0f + 575.0f * t;
            if (x > -250.0f && !g_8c5267b0) {
                fn_8c050a88(g_8c5267b4, 0);
                g_8c5267b0 = 1;
            }
        } else {
            x = 75.0f;
            g_8c525cd8.silent = 0;
            g_8c525fd8.silent = 0;
            g_8c5262d8.silent = 0;
        }
        a = 30.0f + (g_8c232be0.realtime - g_8c10d9d0.time) * 0.00024999999f;
        g_8c5265d8.vieworg[0] = -(x * cos(a));
        g_8c5265d8.vieworg[1] = -(x * sin(a));
        angles[1] = a * 57.295781f;
        angles[0] = -5.0f;
        angles[2] = 0;
        AnglesToAxis(angles, g_8c5265d8.viewaxis);

        d = g_8c525cd8.origin[0] * g_8c5265d8.viewaxis[0][0] + g_8c525cd8.origin[1] * g_8c5265d8.viewaxis[0][1] + g_8c525cd8.origin[2] * g_8c5265d8.viewaxis[0][2];
        if (d < -19.0f && (g_8c52678c < 0 || !g_8c526798)) {
            if (!g_8c525cd8.silent) {
                fn_8c050a88(g_8c525cd8.sound640, 0);
            }
            if (g_8c52678c < 0) {
                g_8c52678c = g_8c525cd8.weapon + 1;
                if (g_8c52678c > 9) {
                    g_8c52678c = 2;
                }
                UI_PlayerInfo_SetInfo(&g_8c525cd8, 22, 11, NULL, NULL, g_8c52678c, 0);
            } else {
                g_8c526798 = 1;
                if (!g_8c525cd8.silent) {
                    fn_8c050a88(g_8c525cd8.sound636, 0);
                }
                UI_PlayerInfo_SetInfo(&g_8c525cd8, 22, 6, NULL, NULL, -1, 0);
            }
        } else if (d > 0 && g_8c52678c > 0 && g_8c526798) {
            g_8c5267a4 ^= 1;
            if (g_8c5267a4) {
                g_8c52678c = -1;
            } else {
                g_8c526798 = 0;
            }
        }
        d = g_8c525fd8.origin[0] * g_8c5265d8.viewaxis[0][0] + g_8c525fd8.origin[1] * g_8c5265d8.viewaxis[0][1] + g_8c525fd8.origin[2] * g_8c5265d8.viewaxis[0][2];
        if (d < -19.0f && (g_8c526790 < 0 || !g_8c52679c)) {
            if (!g_8c525fd8.silent) {
                fn_8c050a88(g_8c525fd8.sound640, 0);
            }
            if (g_8c526790 < 0) {
                g_8c526790 = g_8c525fd8.weapon + 1;
                if (g_8c526790 > 9) {
                    g_8c526790 = 2;
                }
                UI_PlayerInfo_SetInfo(&g_8c525fd8, 22, 11, NULL, NULL, g_8c526790, 0);
            } else {
                g_8c52679c = 1;
                if (!g_8c525fd8.silent) {
                    fn_8c050a88(g_8c525fd8.sound636, 0);
                }
                UI_PlayerInfo_SetInfo(&g_8c525fd8, 22, 6, NULL, NULL, -1, 0);
            }
        } else if (d > 0 && g_8c526790 > 0 && g_8c52679c) {
            g_8c5267a8 ^= 1;
            if (g_8c5267a8) {
                g_8c526790 = -1;
            } else {
                g_8c52679c = 0;
            }
        }
        d = g_8c5262d8.origin[0] * g_8c5265d8.viewaxis[0][0] + g_8c5262d8.origin[1] * g_8c5265d8.viewaxis[0][1] + g_8c5262d8.origin[2] * g_8c5265d8.viewaxis[0][2];
        if (d < -19.0f && (g_8c526794 < 0 || !g_8c5267a0)) {
            if (!g_8c5262d8.silent) {
                fn_8c050a88(g_8c5262d8.sound640, 0);
            }
            if (g_8c526794 < 0) {
                g_8c526794 = g_8c5262d8.weapon + 1;
                if (g_8c526794 > 9) {
                    g_8c526794 = 2;
                }
                UI_PlayerInfo_SetInfo(&g_8c5262d8, 22, 11, NULL, NULL, g_8c526794, 0);
            } else {
                g_8c5267a0 = 1;
                if (!g_8c5262d8.silent) {
                    fn_8c050a88(g_8c5262d8.sound636, 0);
                }
                UI_PlayerInfo_SetInfo(&g_8c5262d8, 22, 6, NULL, NULL, -1, 0);
            }
        } else if (d > 0 && g_8c526794 > 0 && g_8c5267a0) {
            g_8c5267ac ^= 1;
            if (g_8c5267ac) {
                g_8c526794 = -1;
            } else {
                g_8c5267a0 = 0;
            }
        }
        RE_ClearScene();
        UI_DrawPlayer(&g_8c525cd8);
        UI_DrawPlayer(&g_8c525fd8);
        UI_DrawPlayer(&g_8c5262d8);
        org[0] = g_8c5265d8.vieworg[0] * 2.0f;
        org[1] = g_8c5265d8.vieworg[1] * 2.0f;
        org[2] = -50.0f;
        RE_AddDynamicLightToScene(org, 650.0f, 1.0f, 1.0f, 1.0f);
        RE_RenderScene(&g_8c5265d8);
    }
}

static void fn_8c0afe48(void)
{
    vec3_t viewAngles;
    vec3_t moveAngles;
    int mark;
    int n;
    int m;
    int i;
    int j;

    n = fn_8c0ac804();
    m = fn_8c0ac882(0);
    if (g_8c525cd8.model != m || g_8c525fd8.model != m || g_8c5262d8.model != m) {
        n++;
    }
    if (n) {
        memset(&g_8c525cd8, 0, 768);
        memset(&g_8c525fd8, 0, 768);
        memset(&g_8c5262d8, 0, 768);
        for (i = 0; i < 3; i++) {
            g_8c5267b8[i] = rand() % 32;
            for (j = 0; j < i; j++) {
                if (g_8c5267b8[i] == g_8c5267b8[j]) {
                    i--;
                    break;
                }
            }
        }
        fn_8c081d34(2);
        fn_8c0ac882(1);
        mark = fn_8c081cd2(2);
        UI_PlayerInfo_SetModel(&g_8c525cd8, Info_ValueForKey(g_8c101af4[g_8c5267b8[0]], "model"));
        UI_PlayerInfo_SetModel(&g_8c525fd8, Info_ValueForKey(g_8c101af4[g_8c5267b8[1]], "model"));
        UI_PlayerInfo_SetModel(&g_8c5262d8, Info_ValueForKey(g_8c101af4[g_8c5267b8[2]], "model"));
        FS_LoadZipFile("sound/intro.zip");
        g_8c5267b4 = fn_8c0507cc("sound/items/poweruprespawn.adp");
        FS_UnloadZipFile("sound/intro.zip");
        fn_8c081cd2(mark);
    }
    memset(&g_8c5265d8, 0, 368);
    AxisClear(g_8c5265d8.viewaxis);
    g_8c5265d8.rdflags = 1;
    g_8c5265d8.width = 640;
    g_8c5265d8.height = 480;
    g_8c5265d8.fov_x = 90.0f;
    g_8c5265d8.fov_y = 73.74f;
    viewAngles[0] = viewAngles[1] = viewAngles[2] = 0;
    moveAngles[0] = moveAngles[1] = moveAngles[2] = 0;
    viewAngles[1] = 60.0f;
    UI_PlayerInfo_SetInfo(&g_8c525cd8, 22, 11, viewAngles, moveAngles, 0, 0);
    UI_PlayerInfo_SetInfo(&g_8c525cd8, 22, 11, NULL, NULL, 2, 0);
    g_8c525cd8.origin[0] = 10.0f;
    g_8c525cd8.origin[1] = 17.3205f;
    g_8c525cd8.origin[2] = 0;
    viewAngles[1] = 180.0f;
    UI_PlayerInfo_SetInfo(&g_8c525fd8, 22, 11, viewAngles, moveAngles, 0, 0);
    UI_PlayerInfo_SetInfo(&g_8c525fd8, 22, 11, NULL, NULL, 2, 0);
    g_8c525fd8.origin[0] = -20.0f;
    g_8c525fd8.origin[1] = 0;
    g_8c525fd8.origin[2] = 0;
    viewAngles[1] = 300.0f;
    UI_PlayerInfo_SetInfo(&g_8c5262d8, 22, 11, viewAngles, moveAngles, 0, 0);
    UI_PlayerInfo_SetInfo(&g_8c5262d8, 22, 11, NULL, NULL, 2, 0);
    g_8c5262d8.origin[0] = 10.0f;
    g_8c5262d8.origin[1] = -17.3205f;
    g_8c5262d8.origin[2] = 0;
    g_8c52678c = -1;
    g_8c526790 = -1;
    g_8c526794 = -1;
    g_8c526798 = 1;
    g_8c52679c = 1;
    g_8c5267a0 = 1;
    g_8c5267a4 = 1;
    g_8c5267a8 = 1;
    g_8c5267ac = 1;
    g_8c525cd8.silent = 1;
    g_8c525fd8.silent = 1;
    g_8c5262d8.silent = 1;
    g_8c5267b0 = 0;
}

static void fn_8c0b0154(void)
{
    char name[64];
    int i;
    int len;

    for (i = 0; i < 4; i++) {
        fn_8c05387c(i, 0, 0, g_8c525c68);
    }
    fn_8c053f16();
    for (;;) {
        sprintf(name, "demos/demo%4.4d.dm3", g_8c5267c4);
        len = FS_ReadFile(name, NULL);
        if (len > 0) {
            Cbuf_AddText(va("demo %s\n", name));
            g_8c525cd4 = 0;
            g_8c5267c4++;
            return;
        } else if (g_8c5267c4) {
            g_8c5267c4 = 0;
        } else {
            return;
        }
    }
}

static void fn_8c0b0260(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        fn_8c05387c(i, 0, 0, g_8c525c68);
    }
    fn_8c053f16();
    switch (g_8c52677c) {
    case 0:
        fn_8c09d02a();
        break;
    case 1:
        fn_8c09ce2a();
        break;
    case 2:
        fn_8c0b2520();
        break;
    case 3:
        fn_8c09bfdc(0, 18);
        break;
    case 4:
        fn_8c0a9b04(0, 0);
        break;
    }
    fn_8c0a8732(2, NULL, 0);
}

static int fn_8c0b0320(void *m, void *item, int down, int key)
{
    (void)m;
    (void)item;
    (void)down;
    if (!g_8c526780) {
        switch (key) {
        case 208:
        case 200:
        case 183:
        case 131:
        case 166:
        case 212:
            g_8c52677c--;
            if (g_8c52677c < 0) {
                g_8c52677c = 4;
            }
            g_8c526780 = -22.0f;
            fn_8c0ae612(g_8c525c74);
            return 1;
        case 209:
        case 201:
        case 184:
        case 132:
        case 172:
        case 213:
            g_8c52677c++;
            if (g_8c52677c > 4) {
                g_8c52677c = 0;
            }
            g_8c526780 = 22.0f;
            fn_8c0ae612(g_8c525c74);
            return 1;
        }
    }
    return 0;
}

static void fn_8c0b03f0(void *item, int focus)
{
    int y;
    int i;
    int n;
    int style;
    unsigned int color;
    float sx;
    float sy;

    (void)item;
    (void)focus;
    y = g_8c10d9ac.y;
    fn_8c0ae34c(113, y, 75, 80, 414, 16544);
    if (g_8c526780 > 0) {
        g_8c526780 -= g_8c232be0.frametime * 0.09999999f;
        if (g_8c526780 < 0) {
            g_8c526780 = 0;
        }
    } else if (g_8c526780 < 0) {
        g_8c526780 += g_8c232be0.frametime * 0.09999999f;
        if (g_8c526780 > 0) {
            g_8c526780 = 0;
        }
    }
    fn_8c0af64c(0, y + 13, 640, 57);
    y += g_8c526780 - 9.0f;
    for (i = 0; i < 5; i++) {
        n = (g_8c52677c + i + 3) % 5;
        if ((i == 2 && !g_8c526780) || (i == 1 && g_8c526780 > 0) || (i == 3 && g_8c526780 < 0)) {
            color = 0xff7700ff;
            style = 25;
            y -= g_8c10d0a0.scaley * 0.149999995f / 2.0f;
            sx = g_8c10d0a0.scalex;
            sy = g_8c10d0a0.scaley;
            g_8c10d0a0.scalex *= 1.15f;
            g_8c10d0a0.scaley *= 1.15f;
        } else {
            color = 0x808080ff;
            style = 9;
        }
        fn_8c0aef24(g_8c10d9ac.x, y, &g_8c10d0a0, color, style, g_8c10d998[n]);
        if (style & 16) {
            g_8c10d0a0.scalex = sx;
            g_8c10d0a0.scaley = sy;
        }
        y += 22;
}
    fn_8c0af64c(0, 0, 0, 0);
}

static int fn_8c0b0884(void *item, int key)
{
    (void)item;
    if (key != 100) {
        return 0;
    }
    fn_8c0ae612(g_8c525c70);
    fn_8c0a8732(1, fn_8c0b0260, 0);
    return -1;
}

static void fn_8c0b08e0(void)
{
    unsigned int c[5];
    refdef_t rd;
    vec3_t pad;
    unsigned int v;
    int i;
    int y;
    float t;

    (void)pad;
    memset(&rd, 0, 368);
    AxisClear(rd.viewaxis);
    rd.vieworg[0] = -3600.0f;
    rd.vieworg[1] = 128.0f;
    rd.vieworg[2] = 128.0f;
    rd.time = g_8c232be0.realtime;
    rd.width = 640;
    rd.height = 480;
    rd.fov_x = 90.0f;
    rd.fov_y = 73.74f;
    RE_ClearScene();
    RE_RenderScene(&rd);
    fn_8c0af296(13, 28, 613, 84, 0xcc0000cc, g_8c526750);
    fn_8c0af64c(13, 28, 601, 75);
    fn_8c0af296(0, 18, 640, 70, 0xaa0000ff, g_8c526748);
    fn_8c0af296(0, 58, 640, 70, 0xaa0000ff, g_8c52674c);
    fn_8c0af64c(0, 0, 0, 0);
    for (i = 0; i < 5; i++) {
        t = (g_8c232be0.realtime - g_8c10d9d0.time - g_8c526764[i]) * 0.00099999996f;
        c[i] = fn_8c0aed34(0, 0x55303000, t);
    }
    fn_8c0af296(100, 105, 57, 48, c[0], g_8c526754);
    fn_8c0af296(200, 105, 57, 48, c[1], g_8c526758);
    fn_8c0af296(300, 105, 57, 48, c[2], g_8c52675c);
    fn_8c0af296(400, 105, 57, 48, c[3], g_8c526760);
    fn_8c0af296(500, 105, 57, 48, c[4], g_8c526754);
    fn_8c0af974();
    t = (g_8c232be0.realtime - g_8c10d9d0.time - 1000) * 0.0029999999f;
    if (t <= 0) {
        v = 140;
    } else {
        v = 100.0f + sin(t + 1.5707963f) * 40.0f;
    }
    fn_8c0af296(79, 33, 481, 414, (v << 24) | (v << 16) | (v << 8) | 0xff, g_8c525cd0);
    t = (g_8c232be0.realtime - g_8c10d9d0.time - 1800) * 0.0039999998f;
    if (t < 0) {
        y = 0;
    } else if (t > 1.0f) {
        y = 120;
    } else {
        y = t * 120.0f;
    }
    g_8c10d9ac.y = 480 - y;
    fn_8c0adf18(&g_8c10d9d0);
    t = 1.0f - (g_8c232be0.realtime - g_8c10d9d0.time) * 0.00099999996f;
    if (t > 0) {
        fn_8c0af296(0, 0, 640, 480, t * 255.0f, g_8c525aa0);
    }
    if (g_8c526778 && g_8c232be0.realtime > g_8c526778) {
        if (g_8c232be0.state & 1) {
            g_8c526778 = g_8c232be0.realtime + 45000;
        } else {
            g_8c526778 = 0;
            fn_8c0a8732(3, fn_8c0b0154, 0);
        }
    }
    if (g_8c5267c8 != g_8c232be0.realtime >> 5) {
        g_8c5267c8 = g_8c232be0.realtime >> 5;
        for (i = 0; i < 4; i++) {
            fn_8c05387c(i, g_8c5267c8, 0, g_8c525c6c);
        }
    }
}

static int fn_8c0b0c94(void *item, int key)
{
    g_8c526778 = g_8c232be0.realtime + 45000;
    if (g_8c232be0.realtime - g_8c10d9d0.time < 1000) {
        return 0;
    }
    return fn_8c0ae092(&g_8c10d9d0, item, key);
}

static void fn_8c0b0d18(void)
{
    int i;

    if (!g_8c526784) {
        RE_LoadWorldMap("maps/p_tube.bsp");
        fn_8c07ebc0();
        g_8c526784 = 1;
    }
    fn_8c0ae940(g_8c10d930);
    fn_8c0afe48();
    for (i = 0; i < 5; i++) {
        g_8c526764[g_8c10da28[i]] = i * 300;
    }
    g_8c526778 = g_8c232be0.realtime + 45000;
    fn_8c053e7c(10);
}

void fn_8c0b0d74(int a)
{
    int i;

    g_8c52677c = 1;
    g_8c526784 = 0;
    for (i = 0; i < 4; i++) {
        fn_8c04c520(i, 0);
        Cvar_SetValue(va("port%d", i), 0);
    }
    fn_8c0ae7a0(&g_8c10d9d0, a);
}

void fn_8c0b0dea(void)
{
    g_8c525cd4 = RE_RegisterShaderNoMip("ui/pr_sega");
    g_8c526788 = 0;
    fn_8c0ae7a0(&g_8c10d9fc, 1);
    fn_8c0a8732(2, fn_8c0af8b0, 0);
}
