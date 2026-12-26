/* ui_lords.c; the DC "ARENA LORDS" ending: player model, credits, flying titles and the VMU maze. */
#define NULL ((void *)0)
#define strcpy _builtin_strcpy

typedef float vec3_t[3];

typedef struct {
    char pad[32];
    int integer;
} cvar_t;

typedef struct {
    int type;
    int id;
    int x;
    int y;
    int flags;
    int (*callback)(void *item, int key);
    int unknown24;
    void (*draw)(void *item, int focus);
} item_t;

typedef struct {
    item_t generic;
    int width;
    int height;
    int *shader;
    int *focusShader;
} button_t;

typedef struct {
    int unknown0;
    int count;
    void **items;
    void (*frame)(void);
    void (*draw)(void);
    int (*key)(void *m, int key);
    int unknown24;
    int cursor;
    int unknown32[2];
    int depth;
} menu_t;

typedef struct {
    int *handle;
    char *name;
} shaderinfo_t;

typedef struct {
    int unknown0;
} font_t;

typedef struct {
    int y;
    font_t *font;
    int color;
    int style;
    char *text;
} credit_t;

typedef struct {
    int start;
    int x;
    int y;
    int type;
    int color;
} flyer_t;

typedef struct {
    float xyz[3];
    float st[2];
    unsigned char modulate[4];
} polyVert_t;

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
    char pad[368 - 80];
} refdef_t;

typedef struct {
    char pad0[4];
    char *model;
    char *skin;
    char pad1[4];
    int icon;
    char pad2[4];
} botmodel_t;

typedef struct {
    float scale;
    char pad[40];
} modelinfo_t;

typedef struct {
    char pad0[160];
    int realtime;
} clientStatic_t;

typedef struct {
    char data[768];
} pinfo_t;

extern cvar_t *g_8c3169b0;
extern cvar_t *g_8c2d468c;
extern cvar_t *g_8c3e9e18;
extern clientStatic_t g_8c232be0;
extern int g_8c51ecd4;
extern int g_8c52010c;
extern botmodel_t g_8c51f1f4[];
extern refdef_t g_8c521a04;
extern pinfo_t g_8c521b74;
extern modelinfo_t g_8c109f5c[];
extern int g_8c5259f0;
extern int g_8c525b0c;
extern int g_8c525b10;
extern int g_8c525b1c;
extern int g_8c525b20;
extern void *g_8c525c68;
extern int g_8c525c78;
extern font_t g_8c10d0a0;
extern font_t g_8c10d2f8;
extern font_t g_8c10d3c0;
extern font_t g_8c10d3e8;
extern font_t g_8c10d708;
extern font_t g_8c10d7f8;

char *strcpy(char *d, const char *s);
void *memset(void *s, int c, unsigned long n);
int rand(void);
double sin(double x);
char *va(char *format, ...);
void _builtin_fsca(long angle, float *sinv, float *cosv);
void Cvar_SetValue(const char *name, float value);
void Cvar_VariableStringBuffer(const char *name, char *buf, int size);
char *Cvar_VariableString(const char *name);
void AnglesToAxis(const vec3_t angles, vec3_t axis[3]);
void RE_ClearScene(void);
void RE_AddPolyToScene(int shader, int numVerts, const polyVert_t *verts);
void RE_AddDynamicLightToScene(const vec3_t org, float intensity, float r, float g, float b);
void RE_RenderScene(const refdef_t *fd);
int fn_8c081cd2(int a);
void fn_8c081d34(int a);
int RE_RegisterShaderNoMip(const char *name);
int fn_8c04c2d0(int local, int key);
void *fn_8c053a68(const char *name, int a);
unsigned char *fn_8c053b6c(void *file);
void fn_8c053b90(void *file);
void fn_8c05380e(int port, int a);
int fn_8c05387c(int port, int x, int y, void *image);
void fn_8c053e7c(int a);
void fn_8c0b46b4(char *a, char *b, int c, int d, int e);
int fn_8c0a521a(char *name, int *a, int *b);
int fn_8c0a163e(botmodel_t *models, int a);
int fn_8c0ac804(void);
int fn_8c0ac882(int a);
void UI_PlayerInfo_SetModel(void *pi, char *model);
void UI_PlayerInfo_SetInfo(void *pi, int legs, int torso, vec3_t viewAngles, vec3_t moveAngles, int weapon, int chat);
void UI_DrawPlayer(void *pi);
void fn_8c09bfdc(int player, int mode);
int fn_8c0aed34(int from, int to, float frac);
void fn_8c0aef24(int x, int y, font_t *font, unsigned int color, int style, char *text);
void fn_8c0af296(int x, int y, int w, int h, int color, int shader);
void fn_8c0ae69c(int a, int b);
void fn_8c0ae612(int sound);
void fn_8c0a8732(int mode, void (*func)(int), int arg);
void fn_8c0adee0(char *title);
void fn_8c0adf18(menu_t *m);
int fn_8c0ae092(menu_t *m, void *item, int key);
void fn_8c0ae7a0(menu_t *m, int a);
void fn_8c0ae066(menu_t *m, int id);
void fn_8c0ae940(shaderinfo_t *shaders);

void fn_8c099232(button_t *b, int focus);
int fn_8c09932c(item_t *item, int key);
void fn_8c099480(void);
void fn_8c0993a4(void);
int fn_8c0993f4(void *item, int key);

static int g_8c51ec24;
static int g_8c51ec28;
static int g_8c51ec2c;
static int g_8c51ec30;
static int g_8c51ec34;
static void *g_8c51ec38;
static int g_8c51ec3c;
static int g_8c51ec40;
static int g_8c51ec44;
static int g_8c51ec48;
static unsigned char *g_8c51ec4c;
static int g_8c51ec50;
static flyer_t g_8c51ec54[2];
static int g_8c51ec7c;

static int g_8c1085dc[] = { 0xff80ffc0, 0x40ff40c0, 0x4040ffc0, 0xff7700c0, 0xffe040c0, 0x8888ffc0 };

static shaderinfo_t g_8c1085f4[] = {
    { &g_8c525b0c, "button3_left0" },
    { &g_8c525b10, "button3_left1" },
    { &g_8c525b1c, "button3_right0" },
    { &g_8c525b20, "button3_right1" },
    { &g_8c51ec30, "arenalords" },
    { &g_8c51ec24, "ui/end/winner" },
    { &g_8c51ec28, "ui/end/champion" },
    { &g_8c51ec2c, "ui/end/victory" },
    { &g_8c51ec34, "swirl" },
    { NULL, NULL }
};

static button_t g_8c108644 = { { 104, 100, 90, 400, 1, (int (*)(void *, int))fn_8c09932c, 0, (void (*)(void *, int))fn_8c099232 }, 171, 72, &g_8c525b0c, &g_8c525b10 };
static button_t g_8c108674 = { { 104, 101, 379, 400, 1, (int (*)(void *, int))fn_8c09932c, 0, (void (*)(void *, int))fn_8c099232 }, 171, 72, &g_8c525b1c, &g_8c525b20 };
static void *g_8c1086a4[] = { &g_8c108644, &g_8c108674 };
static menu_t g_8c1086ac = { 1, 2, g_8c1086a4, fn_8c099480, fn_8c0993a4, fn_8c0993f4, 0, 0, { 0, 0 }, 0 };

static polyVert_t g_8c1086d8[4] = {
    { { 64, -64, -25 }, { 0, 1 }, { 0x60, 0x60, 0x60, 0x60 } },
    { { -64, -64, -25 }, { 0, 0 }, { 0x60, 0x60, 0x60, 0x60 } },
    { { -64, 64, -25 }, { 1, 0 }, { 0x60, 0x60, 0x60, 0x60 } },
    { { 64, 64, -25 }, { 1, 1 }, { 0x60, 0x60, 0x60, 0x60 } }
};

static credit_t g_8c108738[] = {
    { 365, &g_8c10d3e8, 0x8888ffff, 17, "CONGRATULATIONS" },
    { 55, &g_8c10d2f8, 0xa0a0a0ff, 513, "" },
    { 50, &g_8c10d2f8, 0xc0c0c0ff, 1, "YOU ARE AN ARENA LORD." },
    { 250, &g_8c10d2f8, 0xc0c0c0ff, 1, "THERE IS YET ANOTHER" },
    { 35, &g_8c10d2f8, 0xc0c0c0ff, 1, "CHALLENGE." },
    { 70, &g_8c10d2f8, 0xc0c0c0ff, 1, "ITS REWARD WILL BRING" },
    { 35, &g_8c10d2f8, 0xc0c0c0ff, 1, "YOU GREAT STRENGTH AND" },
    { 35, &g_8c10d2f8, 0xc0c0c0ff, 1, "POWER." },
    { 70, &g_8c10d2f8, 0xc0c0c0ff, 1, "YOUR VMU WILL BE" },
    { 35, &g_8c10d2f8, 0xc0c0c0ff, 1, "YOUR GUIDE." },
    { 250, &g_8c10d3c0, 0xc0c0c0ff, 1, "id Software is:" },
    { 50, &g_8c10d708, 0x8888ffff, 1, "PROGRAMMING" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "John Carmack, Robert A. Duffy," },
    { 20, &g_8c10d708, 0xc0c0c0ff, 1, "Jim Dose" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "ART" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Adrian Carmack, Kevin Cloud," },
    { 20, &g_8c10d708, 0xc0c0c0ff, 1, "Kenneth Scott, Seneca Menard" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "GAME DESIGNER" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Graeme Devine" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "LEVEL DESIGN" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Tim Willits, Christian Antkow," },
    { 20, &g_8c10d708, 0xc0c0c0ff, 1, "Paul Jaquays" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "CEO" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Todd Hollenshead" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "DIRECTOR OF BUSINESS DEVELOPMENT" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Marty Stratton" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "OFFICE MANAGER" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Donna Jackson" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "DEVELOPMENT ASSISTANT" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Eric Webb" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "BOT AI" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Jan Paul van Waveren" },
    { 250, &g_8c10d3c0, 0xc0c0c0ff, 1, "Raster Productions" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "PROGRAMMING" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Aaron Seeler" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "ART" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Won Choi" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "LEVEL DESIGN" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Martin Kaai Cluney" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "ORIGINAL DREAMCAST MUSIC" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Razor" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "ADDITIONAL LEVEL DESIGN" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "William Joseph" },
    { 250, &g_8c10d3c0, 0xc0c0c0ff, 1, "Sega of America Dreamcast" },
    { 50, &g_8c10d708, 0x8888ffff, 1, "SENIOR PRODUCER" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Scott Hawkins" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "NETWORK PRODUCER" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Jeff Hedges" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "PRODUCT MANAGER" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Rob Alvarez" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "ASSISTANT PRODUCT MANAGER" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Cord Smith" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "PROJECT COORDINATOR" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Frank Viloria" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "LEAD TESTER" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Chris Meyer" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "LEAD NETWORK TESTER" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Darren Nagtalon" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "ASSISTANT LEAD TESTERS" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Keehwan Her, Jordan Romaidis" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "DEVELOPER SUPPORT" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Gary Lake, David Rudolph," },
    { 20, &g_8c10d708, 0xc0c0c0ff, 1, "Sammy Tabikh" },
    { 250, &g_8c10d3c0, 0xc0c0c0ff, 1, "Activision" },
    { 50, &g_8c10d708, 0x8888ffff, 1, "EXECUTIVE PRODUCER" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Jonathan Knight" },
    { 40, &g_8c10d708, 0x8888ffff, 1, "ASSISTANT PRODUCER" },
    { 25, &g_8c10d708, 0xc0c0c0ff, 1, "Steve Rosenthal" },
    { 250, &g_8c10d7f8, 0xa0a0a0ff, 1, "QUAKE III ARENA" },
    { 25, &g_8c10d7f8, 0xa0a0a0ff, 1, "DEVELOPED BY" },
    { 25, &g_8c10d7f8, 0xa0a0a0ff, 1, "ID SOFTWARE, INC." },
    { 25, &g_8c10d7f8, 0xa0a0a0ff, 1, "WWW.IDSOFTWARE.COM" },
    { 75, &g_8c10d7f8, 0xa0a0a0ff, 1, "DREAMCAST EDITION BY" },
    { 25, &g_8c10d7f8, 0xa0a0a0ff, 1, "RASTER PRODUCTIONS, LLC." },
    { 25, &g_8c10d7f8, 0xa0a0a0ff, 1, "WWW.RASTERPRODUCTIONS.COM" }
};

static int g_8c108d14 = 0;

void fn_8c098698(void)
{
    int i;
    int n;
    int y;
    int t;
    unsigned int color;
    float f;
    credit_t *c;

    if (!g_8c51ec7c) {
        return;
    }
    t = (g_8c232be0.realtime - g_8c51ec7c) * 0.025f;
    y = -t;
    n = sizeof(g_8c108738) / sizeof(g_8c108738[0]);
    for (i = 0; i < n; i++) {
        c = &g_8c108738[i];
        y += c->y;
        if (y <= 0) {
            continue;
        } else if (y >= 480) {
            break;
        }
        f = (y - 240) * 1.0f / 125;
        f = 1.0f - f * f;
        color = fn_8c0aed34(c->color & 0xffffff00, c->color, f);
        if ((unsigned char)color) {
            fn_8c0aef24(320, y, c->font, color, c->style | 8, c->text);
        }
    }
    if (y <= 0) {
        g_8c51ec7c = g_8c232be0.realtime;
    }
}

void fn_8c098760(void)
{
    unsigned int i;
    flyer_t *f;
    float t;
    float s;
    float c;
    int x;
    int color;
    int w;
    int shader;

    f = g_8c51ec54;
    for (i = 0; i < sizeof(g_8c51ec54) / sizeof(g_8c51ec54[0]); i++, f++) {
        t = (g_8c232be0.realtime - f->start) * 0.0002f;
        if (t <= 0) {
            continue;
        } else if (t > 1.0f) {
            f->x = rand() % 600 + 20;
            f->y = (g_8c51ec54[i ^ 1].y + ((rand() & 1) + 1) * 120) % 480;
            f->start = g_8c232be0.realtime + rand() * 1.0f / 32767 * 2000 + 1000;
            f->color = g_8c1085dc[rand() % 6];
            f->type = rand() % 3;
            continue;
        }
        _builtin_fsca((long)(t * 65536 + 32768), &s, &c);
        x = f->x - (g_8c232be0.realtime - f->start) * 0.1f;
        color = fn_8c0aed34(f->color & 0xffffff00, f->color, c * 0.5f + 0.5f);
        if (f->type == 0) {
            shader = g_8c51ec2c;
            w = 568;
        } else if (f->type == 1) {
            shader = g_8c51ec28;
            w = 682;
        } else {
            shader = g_8c51ec24;
            w = 527;
        }
        fn_8c0af296(x, f->y, w, 119, color, shader);
    }
}

void fn_8c098958(int side)
{
    int i;
    int n;
    int offset;
    int x;
    int y;
    botmodel_t *m;

    offset = (int)(g_8c232be0.realtime * 0.04f) / 96 % g_8c52010c;
    n = (int)(g_8c232be0.realtime * 0.04f) % 96;
    if (!side) {
        x = 0;
        y = n - 96;
        offset = -offset;
    } else {
        x = 544;
        y = -n;
    }
    for (i = 0; i < 6; i++) {
        m = &g_8c51f1f4[(i + offset + g_8c52010c) % g_8c52010c];
        fn_8c0af296(x, y, 96, 96, 0xffffff50, m->icon);
        y += 98;
    }
}

void fn_8c098a88(void)
{
    int head;
    int skin;
    int old;
    char model[64];
    vec3_t angles;

    Cvar_VariableStringBuffer("model0", model, sizeof(model));
    if (!fn_8c0a521a(model, &head, &skin)) {
        strcpy(model, "sarge");
        head = 0;
        skin = 0;
    }
    fn_8c0ac804();
    fn_8c081d34(2);
    fn_8c0ac882(1);
    old = fn_8c081cd2(2);
    memset(&g_8c521b74, 0, sizeof(g_8c521b74));
    UI_PlayerInfo_SetModel(&g_8c521b74, model);
    UI_PlayerInfo_SetInfo(&g_8c521b74, 22, 11, NULL, NULL, 2, 0);
    fn_8c081cd2(old);
    memset(&g_8c521a04, 0, sizeof(g_8c521a04));
    g_8c521a04.rdflags = 1;
    g_8c521a04.x = 0;
    g_8c521a04.y = 0;
    g_8c521a04.width = 640;
    g_8c521a04.height = 480;
    g_8c521a04.fov_x = 90;
    g_8c521a04.fov_y = 73.74f;
    g_8c521a04.vieworg[0] = g_8c109f5c[head].scale * 70;
    g_8c521a04.vieworg[1] = 0;
    g_8c521a04.vieworg[2] = 10;
    angles[1] = 180;
    angles[0] = 0;
    angles[2] = 0;
    AnglesToAxis(angles, g_8c521a04.viewaxis);
    g_8c108738[1].text = Cvar_VariableString("name0");
}

void fn_8c098bfc(void)
{
    float org[6];

    g_8c5259f0 = g_8c232be0.realtime * 0.7f;
    g_8c521a04.time = g_8c232be0.realtime;
    RE_ClearScene();
    RE_AddPolyToScene(g_8c51ec34, 4, g_8c1086d8);
    UI_DrawPlayer(&g_8c521b74);
    org[0] = g_8c521a04.vieworg[0] * 2;
    org[1] = g_8c521a04.vieworg[1] * 2;
    org[2] = g_8c521a04.vieworg[2] * 5;
    RE_AddDynamicLightToScene(org, 800, 1, 1, 1);
    RE_RenderScene(&g_8c521a04);
}

void fn_8c098c8a(int mode)
{
    switch (mode) {
    case 1:
        fn_8c09bfdc(0, 4);
        break;
    case 2:
        g_8c51ec7c = g_8c232be0.realtime;
        if (g_8c51ecd4 >= 0) {
            fn_8c05380e(g_8c51ecd4, 0);
        }
        break;
    case 3:
        fn_8c0ae69c(1, -1);
        break;
    }
}

void fn_8c098d18(void)
{
    int i;

    if (g_8c51ec38) {
        fn_8c053b90(g_8c51ec38);
        g_8c51ec38 = 0;
    }
    for (i = 0; i < 4; i++) {
        fn_8c05387c(i, 0, 0, g_8c525c68);
    }
    fn_8c0ae612(g_8c525c78);
    fn_8c0a8732(1, fn_8c098c8a, 3);
}

#pragma inline(fn_8c098d76, fn_8c098d8a)
int fn_8c098d76(int x, int y)
{
    return g_8c51ec4c[y * g_8c51ec44 + x];
}

void fn_8c098d8a(int x, int y, int value)
{
    g_8c51ec4c[y * g_8c51ec44 + x] = value;
}

void fn_8c098d9c(void)
{
    int changed;
    int dx;
    int dy;
    int c;
    int bit;
    cvar_t *cheats;

    changed = 0;
    if ((g_8c232be0.realtime & 256) && !g_8c108d14) {
        g_8c108d14 = 1;
        changed = 1;
    } else if (!(g_8c232be0.realtime & 256) && g_8c108d14) {
        g_8c108d14 = 0;
        changed = 1;
    }
    dx = 0;
    dy = 0;
    if (g_8c232be0.realtime >= g_8c51ec50) {
        g_8c51ec50 = g_8c232be0.realtime + 50;
        if (fn_8c04c2d0(0, 202) > 31) {
            dx = -1;
        } else if (fn_8c04c2d0(0, 203) > 31) {
            dx = 1;
        }
        if (fn_8c04c2d0(0, 200) > 31) {
            dy = -1;
        } else if (fn_8c04c2d0(0, 201) > 31) {
            dy = 1;
        }
        if (dx || dy) {
            c = fn_8c098d76(g_8c51ec3c + dx, g_8c51ec40 + dy);
            if (!(c & 240)) {
                c = fn_8c098d76(g_8c51ec3c + dx, g_8c51ec40);
                if (!(c & 240)) {
                    c = fn_8c098d76(g_8c51ec3c, g_8c51ec40 + dy);
                    if (!(c & 240)) {
                        dx = 0;
                        dy = 0;
                    } else {
                        dx = 0;
                    }
                } else {
                    dy = 0;
                }
            }
            if (dx || dy) {
                if (c & 16) {
                    bit = 1 << (g_8c3169b0->integer - 1);
                    cheats = g_8c2d468c;
                    if (!(cheats->integer & bit)) {
                        Cvar_SetValue("cl_cheats", bit | cheats->integer);
                        fn_8c0b46b4("CHEAT", "UNLOCKED!", 0, 0, 0);
                    }
                }
                g_8c108d14 = 0;
                changed |= 1;
            }
        }
    }
    if (!changed) {
        return;
    }
    if (!g_8c108d14) {
        c = fn_8c098d76(g_8c51ec3c, g_8c51ec40 - 1);
        if (!(c & 128)) {
            fn_8c098d8a(g_8c51ec3c, g_8c51ec40 - 1, c & 240);
        }
        c = fn_8c098d76(g_8c51ec3c - 1, g_8c51ec40);
        if (!(c & 128)) {
            fn_8c098d8a(g_8c51ec3c - 1, g_8c51ec40, c & 240);
        }
        c = fn_8c098d76(g_8c51ec3c + 1, g_8c51ec40);
        if (!(c & 128)) {
            fn_8c098d8a(g_8c51ec3c + 1, g_8c51ec40, c & 240);
        }
        c = fn_8c098d76(g_8c51ec3c, g_8c51ec40 + 1);
        if (!(c & 128)) {
            fn_8c098d8a(g_8c51ec3c, g_8c51ec40 + 1, c & 240);
        }
    } else {
        fn_8c098d8a(g_8c51ec3c, g_8c51ec40 - 1, fn_8c098d76(g_8c51ec3c, g_8c51ec40 - 1) | 15);
        fn_8c098d8a(g_8c51ec3c - 1, g_8c51ec40, fn_8c098d76(g_8c51ec3c - 1, g_8c51ec40) | 15);
        fn_8c098d8a(g_8c51ec3c + 1, g_8c51ec40, fn_8c098d76(g_8c51ec3c + 1, g_8c51ec40) | 15);
        fn_8c098d8a(g_8c51ec3c, g_8c51ec40 + 1, fn_8c098d76(g_8c51ec3c, g_8c51ec40 + 1) | 15);
    }
    if (dx || dy) {
        g_8c51ec3c += dx;
        g_8c51ec40 += dy;
        if ((g_8c3169b0->integer == 1 || g_8c3e9e18->integer) && ((g_8c51ec3c & 1) ^ (g_8c51ec40 & 1))) {
            c = fn_8c098d76(g_8c51ec3c, g_8c51ec40);
            if ((c & 112) == 64) {
                fn_8c098d8a(g_8c51ec3c, g_8c51ec40, c | 143);
            }
        }
    }
    fn_8c05387c(g_8c51ecd4 >> 1, g_8c51ec3c - 24, g_8c51ec40 - 16, g_8c51ec38);
}

void fn_8c0991a0(void)
{
    int x;
    int y;
    int c;
    unsigned char *p;

    g_8c51ec4c = fn_8c053b6c(g_8c51ec38);
    g_8c51ec44 = ((short *)g_8c51ec4c)[0];
    g_8c51ec48 = ((short *)g_8c51ec4c)[1];
    g_8c51ec3c = 24;
    g_8c51ec40 = 16;
    g_8c51ec50 = 0;
    g_8c51ec4c += 4;
    p = g_8c51ec4c;
    for (y = 0; y < g_8c51ec48; y++) {
        for (x = 0; x < g_8c51ec44; x++, p++) {
            c = *p;
            if (c & 240) {
                *p = c & 112;
                if (c & 32) {
                    g_8c51ec3c = x;
                    g_8c51ec40 = y;
                }
            }
        }
    }
}

void fn_8c099232(button_t *b, int focus)
{
    int color;
    int style;

    if (focus) {
        color = fn_8c0aed34(0x808080ff, -1, sin(g_8c232be0.realtime * 0.013333333f) * 0.5f + 0.5f);
        fn_8c0af296(b->generic.x, b->generic.y, b->width, b->height, color, *b->focusShader);
        color = 0xff7700ff;
        style = 24;
    } else {
        color = 255;
        style = 8;
    }
    fn_8c0af296(b->generic.x, b->generic.y, b->width, b->height, -1, *b->shader);
    if (b == &g_8c108644) {
        fn_8c0aef24(b->generic.x + 84, b->generic.y + 30, &g_8c10d0a0, color, style, "BACK");
    } else {
        fn_8c0aef24(b->generic.x + 96, b->generic.y + 30, &g_8c10d0a0, color, style, "MORE");
    }
}

int fn_8c09932c(item_t *item, int key)
{
    int next;

    next = -1;
    switch (item->id) {
    case 100:
        if (key == 103 || key == 104) {
            next = 101;
        } else if (key == 100) {
            fn_8c098d18();
        }
        break;
    case 101:
        if (key == 103 || key == 104) {
            next = 100;
        } else if (key == 100) {
            fn_8c0a8732(1, fn_8c098c8a, 1);
        }
        break;
    }
    return next;
}

void fn_8c0993a4(void)
{
    if (g_8c51ec38 && g_8c51ecd4 >= 0) {
        fn_8c098d9c();
    }
    fn_8c098760();
    fn_8c0af296(27, 0, 586, 356, -1, g_8c51ec30);
    fn_8c098bfc();
    fn_8c098958(0);
    fn_8c098958(1);
    fn_8c098698();
    fn_8c0adee0("ARENA LORDS");
    fn_8c0adf18(&g_8c1086ac);
}

int fn_8c0993f4(void *item, int key)
{
    switch (key) {
    case 202:
    case 203:
    case 201:
    case 200:
        return 0;
    case 207:
    case 192:
    case 27:
        fn_8c098d18();
        return 0;
    }
    return fn_8c0ae092(&g_8c1086ac, item, key);
}

void fn_8c099480(void)
{
    int i;

    if (g_8c51ecd4 >= 0) {
        g_8c51ecd4 &= ~1;
    }
    if (g_8c51ecd4 >= 0 && !g_8c51ec38) {
        g_8c51ec38 = fn_8c053a68(va("ui/lcd/mazes/maze%d.lcd", g_8c3169b0->integer - 1), 1);
    }
    if (g_8c51ecd4 >= 0 && g_8c51ec38) {
        fn_8c0991a0();
        fn_8c05380e(g_8c51ecd4, 1);
    } else {
        for (i = 0; i < 4; i++) {
            fn_8c05387c(i, 0, 0, g_8c525c68);
        }
    }
    g_8c51ec7c = 0;
    fn_8c0a8732(2, fn_8c098c8a, 2);
    fn_8c053e7c(15);
}

void fn_8c09952a(void)
{
    int i;
    botmodel_t *m;

    fn_8c0ae940(g_8c1085f4);
    fn_8c098a88();
    g_8c52010c = fn_8c0a163e(g_8c51f1f4, 4);
    for (i = 0, m = g_8c51f1f4; i < g_8c52010c; i++, m++) {
        if (!m->icon) {
            m->icon = RE_RegisterShaderNoMip(va("models/players/%s/icon_%s", m->model, m->skin));
        }
    }
    g_8c51ecd4 = -1;
    g_8c51ec38 = 0;
    fn_8c0ae7a0(&g_8c1086ac, 0);
    fn_8c0ae066(&g_8c1086ac, 101);
}
