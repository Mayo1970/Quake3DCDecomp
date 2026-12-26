/* ui_loading.c; the DC connect, level load and versus screens with the progress bar and fades. */
#define NULL ((void *)0)
#define CS_SERVERINFO 0
#define CS_PLAYERS 544
#define GT_FFA 0
#define GT_TOURNAMENT 1
#define GT_TEAM 3
#define GT_CTF 4

typedef int qhandle_t;

typedef struct {
    int unknown0;
} font_t;

typedef struct {
    int stringOffsets[1024];
    char stringData[16000];
} gameState_t;

typedef struct {
    int lastPacketSentTime;
    int lastPacketTime;
    int serverAddress[3];
    int connectTime;
    int connectPacketCount;
    char serverMessage[32];
} clientConnection_t;

typedef struct {
    int localNum;
    int state;
    int viewport;
    int unknown12;
    char pad16[3240];
    void *cl;
    clientConnection_t *clc;
} localClient_t;

typedef struct {
    int keyCatchers;
    int activeLocal;
    int unknown8;
    char servername[128];
    int rendererStarted;
    int uiStarted;
    int cgameStarted;
    int framecount;
    int frametime;
    int realtime;
    char pad164[2084];
    int unknown2248;
    int demoplaying;
    char pad2256[40];
    gameState_t gameState;
    char pad[0x9e790 - 2296 - (int)sizeof(gameState_t)];
    localClient_t locals[4];
} clientStatic_t;

typedef struct {
    int x;
    int y;
    int unused[2];
} slotPos_t;

typedef struct {
    char *name;
    char *model;
    char *skin;
    int unknown[9];
    int active;
    int unknown2[3];
} slot_t;

typedef struct {
    qhandle_t levelshot;
    qhandle_t connectShader;
    qhandle_t versusBack;
    qhandle_t versusShader;
    qhandle_t splash[4];
    int numSplash;
    slotPos_t pos[4];
    int order[4];
    int waitStart;
    int connecting;
    int stage;
    int frames;
    float fadeIn;
    float fadeOut;
} loading_t;

extern clientStatic_t g_8c232be0;
extern loading_t g_8c5259fc;
extern int g_8c5219d8;
extern slot_t g_8c5209a8[];
slotPos_t g_8c10c73c[4][4] = {
    {{61, 91, {0, 0}}, {0, 0, {0, 0}},
     {0, 0, {0, 0}}, {0, 0, {0, 0}}},
    {{61, 91, {0, 0}}, {429, 91, {0, 0}},
     {0, 0, {0, 0}}, {0, 0, {0, 0}}},
    {{58, 12, {0, 0}}, {246, 171, {0, 0}},
     {434, 12, {0, 0}}, {0, 0, {0, 0}}},
    {{40, 5, {0, 0}}, {156, 171, {0, 0}},
     {451, 5, {0, 0}}, {334, 171, {0, 0}}},
};
slotPos_t g_8c10c83c[4][4] = {
    {{259, 91, {0, 0}}, {0, 0, {0, 0}},
     {0, 0, {0, 0}}, {0, 0, {0, 0}}},
    {{293, 32, {0, 0}}, {166, 149, {0, 0}},
     {0, 0, {0, 0}}, {0, 0, {0, 0}}},
    {{309, 144, {0, 0}}, {219, 0, {0, 0}},
     {117, 175, {0, 0}}, {0, 0, {0, 0}}},
    {{315, 20, {0, 0}}, {155, 20, {0, 0}},
     {315, 140, {0, 0}}, {155, 140, {0, 0}}},
};
typedef struct {
    char *name;
    char *string;
} cvar_t;
extern cvar_t *sv_mapname;
extern qhandle_t g_8c525aa0;
extern int g_8c2d136c;

typedef struct {
    int unknown0;
    int nitems;
    void **items;
    void (*init)(void);
    void (*draw)(void);
    int (*key)(void *menu, int key);
    int unknown6;
    int cursor;
    int unknown8[3];
} menu_t;

void fn_8c0ad780(void);
int fn_8c0ad7ce(void *menu, int key);

menu_t g_8c10c93c = {0, 0, NULL, NULL, fn_8c0ad780, fn_8c0ad7ce, 0, 0, {0, 0, 0}};
extern font_t g_8c10d118;
extern font_t g_8c10d320;
extern font_t g_8c10d708;

void *memset(void *s, int c, unsigned long n);
void fn_8c055d78(void *dest, const void *src, int count);
char *strchr(const char *s, int c);
int atoi(const char *s);
char *va(char *format, ...);
void Com_Error(int level, const char *fmt, ...);
int Q_stricmp(const char *a, const char *b);
void Q_strncpyz(char *dest, const char *src, int destsize);
char *Info_ValueForKey(const char *s, const char *key);
char *fn_8c06bdd4(const char *in, int size, char *out);
char *fn_8c06be50(char *in, int size, int width, char *out);
qhandle_t RE_RegisterShaderNoMip(const char *name);
int fn_8c0521e8(void);
void fn_8c0aef24(int x, int y, font_t *font, unsigned int color, int style, const char *text);
void fn_8c0af296(int x, int y, int w, int h, unsigned int color, qhandle_t shader);
void fn_8c0af304(int x, int y, int w, int h, unsigned int color1, unsigned int color2, qhandle_t shader);
void fn_8c0af4e6(int x, int y, int w, int h, unsigned int color);
void SCR_UpdateScreen(void);
int fn_8c057fb0(void);
void fn_8c081d34(int);
int fn_8c081cd2(int mode);
void fn_8c0ae7a0(void *, int);

static void fn_8c0acd04(void)
{
    float frac;

    frac = g_8c5259fc.frames / 64.0f;
    if (frac > 1.0f) {
        frac = 1.0f;
    }
    fn_8c0aef24(400, 410, &g_8c10d118, 0x70d8ff, 2, "Loading...");
    fn_8c0af296(400, 433, 224, 12, 0x262626ff, g_8c525aa0);
    fn_8c0af296(400, 433, frac * 224.0f, 12, 0x70d8ff, g_8c525aa0);
    fn_8c0af4e6(400, 433, 224, 12, 0xa0a0a0ff);
}

static void fn_8c0acdc8(void)
{
    int y;
    char *s;
    char message[128];
    char line[64];
    int i;
    int c;
    int t;
    unsigned int alpha;
    unsigned int color;

    if (!g_8c5259fc.connectShader) {
        g_8c5259fc.connectShader = RE_RegisterShaderNoMip("loading/loading3");
    }
    fn_8c0af296(0, 0, 640, 480, 0xffffffff, g_8c5259fc.connectShader);
    fn_8c0aef24(320, 104, &g_8c10d118, 0xff7700ff, 8, "Connecting To:");
    fn_8c0aef24(320, 124, &g_8c10d708, 0x707070ff, 8, g_8c232be0.servername);

    if (g_8c232be0.locals[0].clc->serverMessage[0]) {
        fn_8c06bdd4(g_8c232be0.locals[0].clc->serverMessage, sizeof(message), message);
        fn_8c06be50(message, sizeof(message), 28, message);
        y = 190;
        s = message;
        for (;;) {
            i = 0;
            do {
                c = *s++;
                if (!c || c == '\n') {
                    break;
                }
                line[i] = c;
                i++;
            } while ((unsigned int)i < 63);
            line[i] = 0;
            fn_8c0aef24(320, y, &g_8c10d320, 0xb02020ff, 0x89, line);
            if (!c) {
                break;
            }
            y += 30;
        }
    } else {
        if (g_8c232be0.locals[0].state >= 4) {
            if (g_8c232be0.locals[0].state > 4) {
                fn_8c0aef24(485, 170, &g_8c10d708, 0xff7700ff, 2, "OK");
            }
            color = 0x8888ffff;
        } else {
            color = 0x44447fff;
        }
        fn_8c0aef24(320, 170, &g_8c10d708, color, 8, "OPENING CONNECTION:  ");
        if (g_8c232be0.locals[0].state >= 5) {
            if (g_8c232be0.locals[0].state > 5) {
                fn_8c0aef24(485, 190, &g_8c10d708, 0xff7700ff, 2, "OK");
            }
            color = 0x8888ffff;
        } else {
            color = 0x44447fff;
        }
        fn_8c0aef24(320, 190, &g_8c10d708, color, 8, "TESTING CONNECTION:  ");
        if (g_8c232be0.locals[0].state >= 6) {
            if (g_8c232be0.locals[0].state > 6) {
                fn_8c0aef24(485, 210, &g_8c10d708, 0xff7700ff, 2, "OK");
            }
            color = 0x8888ffff;
        } else {
            color = 0x44447fff;
        }
        fn_8c0aef24(320, 210, &g_8c10d708, color, 8, "GETTING ARENA INFO:  ");
    }

    t = fn_8c0521e8();
    fn_8c0aef24(320, 390, &g_8c10d708, 0xa0a0a0ff, 0x208, "^/PRESS ^3\x12^/ TO CANCEL");
    fn_8c0aef24(320, 410, &g_8c10d708, 0x8888ffff, 8, va("%2.2d:%2.2d:%2.2d", t / 3600, t / 60 % 60, t % 60));

    alpha = (1.0f - g_8c5259fc.fadeOut) * 255.0f;
    if (alpha) {
        fn_8c0af296(0, 0, 640, 480, alpha, g_8c525aa0);
    }
}

static void fn_8c0ad0f0(void)
{
    char *info;
    char *mapname;
    int t;

    if (!g_8c5259fc.levelshot) {
        info = g_8c232be0.gameState.stringData + g_8c232be0.gameState.stringOffsets[CS_SERVERINFO];
        mapname = Info_ValueForKey(info, "mapname");
        g_8c5259fc.levelshot = RE_RegisterShaderNoMip(va("loading/%s", mapname));
        if (!g_8c5259fc.levelshot) {
            g_8c5259fc.levelshot = RE_RegisterShaderNoMip("loading/loading3");
        }
    }
    fn_8c0af296(0, 0, 640, 480, 0xffffffff, g_8c5259fc.levelshot);

    t = g_8c232be0.realtime;
    if (g_8c232be0.locals[0].state == 8 && !g_8c5259fc.waitStart) {
        g_8c5259fc.waitStart = t;
        return;
    }
    if (g_8c5259fc.waitStart && t - g_8c5259fc.waitStart > 3000) {
        fn_8c0aef24(320, 345, &g_8c10d118, 0x8888ffff, 8, "WAITING FOR SERVER...");
        t = fn_8c0521e8();
        fn_8c0aef24(320, 390, &g_8c10d708, 0xa0a0a0ff, 0x208, "^/PRESS ^3\x12^/ TO CANCEL");
        fn_8c0aef24(320, 410, &g_8c10d708, 0x8888ffff, 8, va("%2.2d:%2.2d:%2.2d", t / 3600, t / 60 % 60, t % 60));
        g_8c5259fc.connecting = 1;
        return;
    }
    fn_8c0acd04();
}

static void fn_8c0ad290(void)
{
    char *mapname;
    char *info;
    unsigned int white;
    unsigned int color;

    if (!g_8c5259fc.levelshot) {
        if (g_8c232be0.demoplaying) {
            info = g_8c232be0.gameState.stringData + g_8c232be0.gameState.stringOffsets[CS_SERVERINFO];
            mapname = Info_ValueForKey(info, "mapname");
        } else {
            mapname = sv_mapname->string;
        }
        g_8c5259fc.levelshot = RE_RegisterShaderNoMip(va("loading/%s", mapname));
        if (!g_8c5259fc.levelshot) {
            g_8c5259fc.levelshot = RE_RegisterShaderNoMip("loading/loading3");
        }
    }
    if (g_8c5259fc.fadeIn) {
        white = 0xffffff00;
        color = (long)(g_8c5259fc.fadeIn * 255.0f) | white;
        /* Dead assignment: it makes SHC choose the disc's registers (docs/history.md). */
        if (0) {
            white = 0;
        }
        fn_8c0af296(0, 0, 640, 480, color, g_8c5259fc.levelshot);
        fn_8c0acd04();
    }
}

static void fn_8c0ad360(void)
{
    int numRed;
    int i;
    char *model;
    int mode;
    int red[4];
    int blue[4];
    char info[1024];
    char *s;
    int y;
    char *skin;
    int numBlue;
    int count;
    int k;
    slot_t *slot;
    slotPos_t *p;
    unsigned int alpha;

    if (!g_8c5259fc.versusBack) {
        if (g_8c232be0.demoplaying) {
            s = g_8c232be0.gameState.stringData + g_8c232be0.gameState.stringOffsets[CS_SERVERINFO];
            g_8c5219d8 = atoi(Info_ValueForKey(s, "g_gametype"));
        }
        mode = fn_8c081cd2(4);
        if (g_8c5219d8 == GT_CTF) {
            model = "loading/loading_ctf";
        } else if (g_8c5219d8 == GT_TEAM) {
            model = "loading/loading_team";
        } else if (g_8c5219d8 == GT_TOURNAMENT) {
            model = "loading/loading_tourney";
        } else if (g_8c5219d8 == GT_FFA) {
            model = "loading/loading_ffa";
        } else {
            model = "loading/loading";
        }
        g_8c5259fc.versusBack = RE_RegisterShaderNoMip(model);
        g_8c5259fc.versusShader = RE_RegisterShaderNoMip("loading/versus");

        numRed = 0;
        slot = g_8c5209a8;
        numBlue = 0;
        for (count = i = 0; i < 4; i++, slot++) {
            if (g_8c232be0.demoplaying) {
                s = g_8c232be0.gameState.stringData + g_8c232be0.gameState.stringOffsets[(unsigned int)(CS_PLAYERS + i)];
                if (!*s) {
                    continue;
                }
                Q_strncpyz(info, Info_ValueForKey(s, "model"), sizeof(info));
                model = info;
                skin = strchr(info, '/');
                if (skin) {
                    *skin++ = 0;
                } else {
                    skin = "default";
                }
            } else {
                if (slot->active && !Q_stricmp(slot->name, "OFF")) {
                    continue;
                }
                model = slot->model;
                skin = slot->skin;
            }
            g_8c5259fc.splash[count] = RE_RegisterShaderNoMip(va("models/players/%s/splash_%s", model, skin));
            if (g_8c5219d8 >= GT_TEAM) {
                if (!Q_stricmp("red", skin)) {
                    red[numRed++] = count;
                } else {
                    blue[numBlue++] = count;
                }
            }
            count++;
        }
        g_8c5259fc.numSplash = count;

        if (g_8c5219d8 < GT_TEAM) {
            if (count > 0) {
                fn_8c055d78(g_8c5259fc.pos, g_8c10c73c[count - 1], sizeof(g_8c5259fc.pos));
                for (i = 0; i < count; i++) {
                    g_8c5259fc.order[i] = i;
                }
            }
        } else {
            k = 0;
            if (numRed > 0) {
                p = g_8c10c83c[numRed - 1];
                for (i = 0; i < numRed; i++, k++, p++) {
                    g_8c5259fc.pos[k].x = 320 - p->x;
                    g_8c5259fc.pos[k].y = p->y;
                    g_8c5259fc.order[k] = red[i];
                }
            }
            if (numBlue > 0) {
                p = g_8c10c83c[numBlue - 1];
                for (i = 0; i < numBlue; i++, k++, p++) {
                    g_8c5259fc.pos[k].x = p->x + 170;
                    g_8c5259fc.pos[k].y = p->y;
                    g_8c5259fc.order[k] = blue[i];
                }
            }
        }
        fn_8c081cd2(mode);
    }

    fn_8c0af296(0, 0, 640, 480, 0xffffffff, g_8c5259fc.versusBack);
    for (i = 0; i < g_8c5259fc.numSplash; i++) {
        fn_8c0af304(g_8c5259fc.pos[i].x, g_8c5259fc.pos[i].y, 150, 300, 0xffffffff, 0xffffff00,
        g_8c5259fc.splash[g_8c5259fc.order[i]]);
    }
    if (g_8c5259fc.numSplash == 2) {
        y = 173;
    } else {
        y = 71;
    }
    fn_8c0af296(244, y, 161, 119, 0xffffffff, g_8c5259fc.versusShader);
    fn_8c0acd04();

    alpha = (1.0f - g_8c5259fc.fadeOut) * 255.0f;
    if (alpha) {
        fn_8c0af296(0, 0, 640, 480, alpha, g_8c525aa0);
    }
}

void fn_8c0ad780(void)
{
    if (!g_8c232be0.unknown2248 && !g_8c232be0.demoplaying) {
        if (g_8c232be0.locals[0].state >= 7 && g_8c5259fc.frames > 2) {
            g_8c5259fc.connecting = 0;
            fn_8c0ad0f0();
        } else {
            g_8c5259fc.connecting = 1;
            fn_8c0acdc8();
        }
    } else {
        if (g_8c5259fc.stage == 0) {
            fn_8c0ad360();
        }
        fn_8c0ad290();
    }
}

int fn_8c0ad7ce(void *menu, int key)
{
    (void)menu;
    if (!g_8c5259fc.connecting) {
        return 0;
    }
    g_8c5259fc.connecting = 0;
    if (key == 195 || key == 'x' || key == 'X') {
        Com_Error(7, NULL);
    }
    return 0;
}

void fn_8c0ad838(void)
{
    int start;

    g_8c5259fc.frames++;
    if (!g_8c2d136c) {
        return;
    }
    start = 0;
    for (;;) {
        SCR_UpdateScreen();
        if (g_8c5259fc.fadeOut == 1.0f) {
            break;
        }
        if (!start) {
            start = fn_8c057fb0();
        }
        g_8c5259fc.fadeOut = (fn_8c057fb0() - start) * 0.0015f;
        if (g_8c5259fc.fadeOut > 1.0f) {
            g_8c5259fc.fadeOut = 1.0f;
        }
    }
}

void fn_8c0ad8a4(void)
{
    int start;

    if (g_8c2d136c) {
        start = fn_8c057fb0();
        while (g_8c5259fc.fadeIn < 1.0f) {
            g_8c5259fc.fadeIn = (fn_8c057fb0() - start) * 0.0015f;
            if (g_8c5259fc.fadeIn > 1.0f) {
                g_8c5259fc.fadeIn = 1.0f;
            }
            SCR_UpdateScreen();
        }
    }
    g_8c5259fc.stage++;
    fn_8c081d34(4);
}

void fn_8c0ad914(void)
{
    memset(&g_8c5259fc, 0, sizeof(g_8c5259fc));
    fn_8c0ae7a0(&g_8c10c93c, 1);
}
