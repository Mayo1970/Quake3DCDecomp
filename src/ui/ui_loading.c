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
    int lastView;
    char pad16[3240];
    void *cl;
    clientConnection_t *clc;
} localClient_t;

typedef struct {
    int keyCatchers;
    int activeLocal;
    int pausetime;
    char servername[128];
    int rendererStarted;
    int uiStarted;
    int cgameStarted;
    int framecount;
    int frametime;
    int realtime;
    char pad164[2084];
    int localServer;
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

extern clientStatic_t cls;
extern loading_t loadingState;
extern int uiGameType;
extern slot_t playerSlots[];
slotPos_t loadingSlotPos[4][4] = {
    {{61, 91, {0, 0}}, {0, 0, {0, 0}},
     {0, 0, {0, 0}}, {0, 0, {0, 0}}},
    {{61, 91, {0, 0}}, {429, 91, {0, 0}},
     {0, 0, {0, 0}}, {0, 0, {0, 0}}},
    {{58, 12, {0, 0}}, {246, 171, {0, 0}},
     {434, 12, {0, 0}}, {0, 0, {0, 0}}},
    {{40, 5, {0, 0}}, {156, 171, {0, 0}},
     {451, 5, {0, 0}}, {334, 171, {0, 0}}},
};
slotPos_t loadingTeamSlotPos[4][4] = {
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
extern qhandle_t uiShader_white;
extern int numLocalViews;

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

void Loading_Draw(void);
int Loading_Key(void *menu, int key);

menu_t loadingMenu = {0, 0, NULL, NULL, Loading_Draw, Loading_Key, 0, 0, {0, 0, 0}};
extern font_t fontProp_81x60;
extern font_t fontProp_60x60;
extern font_t fontFixed_120x120;

void *memset(void *s, int c, unsigned long n);
void Com_Memcpy(void *dest, const void *src, int count);
char *strchr(const char *s, int c);
int atoi(const char *s);
char *va(char *format, ...);
void Com_Error(int level, const char *fmt, ...);
int Q_stricmp(const char *a, const char *b);
void Q_strncpyz(char *dest, const char *src, int destsize);
char *Info_ValueForKey(const char *s, const char *key);
char *Q_CleanStrCopy(const char *in, int size, char *out);
char *Q_WrapText(char *in, int size, int width, char *out);
qhandle_t RE_RegisterShaderNoMip(const char *name);
int NET_ConnectedSeconds(void);
void UI2_DrawString(int x, int y, font_t *font, unsigned int color, int style, const char *text);
void UI2_DrawPic(int x, int y, int w, int h, unsigned int color, qhandle_t shader);
void UI2_DrawPicGradientV(int x, int y, int w, int h, unsigned int color1, unsigned int color2, qhandle_t shader);
void UI2_DrawRect(int x, int y, int w, int h, unsigned int color);
void SCR_UpdateScreen(void);
int Sys_Milliseconds(void);
void RE_FreeTaggedResources(int);
int RE_SetResourceTag(int mode);
void UI2_PushMenu(void *, int);

static void Loading_DrawProgress(void)
{
    float frac;

    frac = loadingState.frames / 64.0f;
    if (frac > 1.0f) {
        frac = 1.0f;
    }
    UI2_DrawString(400, 410, &fontProp_81x60, 0x70d8ff, 2, "Loading...");
    UI2_DrawPic(400, 433, 224, 12, 0x262626ff, uiShader_white);
    UI2_DrawPic(400, 433, frac * 224.0f, 12, 0x70d8ff, uiShader_white);
    UI2_DrawRect(400, 433, 224, 12, 0xa0a0a0ff);
}

static void Loading_DrawConnect(void)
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

    if (!loadingState.connectShader) {
        loadingState.connectShader = RE_RegisterShaderNoMip("loading/loading3");
    }
    UI2_DrawPic(0, 0, 640, 480, 0xffffffff, loadingState.connectShader);
    UI2_DrawString(320, 104, &fontProp_81x60, 0xff7700ff, 8, "Connecting To:");
    UI2_DrawString(320, 124, &fontFixed_120x120, 0x707070ff, 8, cls.servername);

    if (cls.locals[0].clc->serverMessage[0]) {
        Q_CleanStrCopy(cls.locals[0].clc->serverMessage, sizeof(message), message);
        Q_WrapText(message, sizeof(message), 28, message);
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
            UI2_DrawString(320, y, &fontProp_60x60, 0xb02020ff, 0x89, line);
            if (!c) {
                break;
            }
            y += 30;
        }
    } else {
        if (cls.locals[0].state >= 4) {
            if (cls.locals[0].state > 4) {
                UI2_DrawString(485, 170, &fontFixed_120x120, 0xff7700ff, 2, "OK");
            }
            color = 0x8888ffff;
        } else {
            color = 0x44447fff;
        }
        UI2_DrawString(320, 170, &fontFixed_120x120, color, 8, "OPENING CONNECTION:  ");
        if (cls.locals[0].state >= 5) {
            if (cls.locals[0].state > 5) {
                UI2_DrawString(485, 190, &fontFixed_120x120, 0xff7700ff, 2, "OK");
            }
            color = 0x8888ffff;
        } else {
            color = 0x44447fff;
        }
        UI2_DrawString(320, 190, &fontFixed_120x120, color, 8, "TESTING CONNECTION:  ");
        if (cls.locals[0].state >= 6) {
            if (cls.locals[0].state > 6) {
                UI2_DrawString(485, 210, &fontFixed_120x120, 0xff7700ff, 2, "OK");
            }
            color = 0x8888ffff;
        } else {
            color = 0x44447fff;
        }
        UI2_DrawString(320, 210, &fontFixed_120x120, color, 8, "GETTING ARENA INFO:  ");
    }

    t = NET_ConnectedSeconds();
    UI2_DrawString(320, 390, &fontFixed_120x120, 0xa0a0a0ff, 0x208, "^/PRESS ^3\x12^/ TO CANCEL");
    UI2_DrawString(320, 410, &fontFixed_120x120, 0x8888ffff, 8, va("%2.2d:%2.2d:%2.2d", t / 3600, t / 60 % 60, t % 60));

    alpha = (1.0f - loadingState.fadeOut) * 255.0f;
    if (alpha) {
        UI2_DrawPic(0, 0, 640, 480, alpha, uiShader_white);
    }
}

static void Loading_DrawRemote(void)
{
    char *info;
    char *mapname;
    int t;

    if (!loadingState.levelshot) {
        info = cls.gameState.stringData + cls.gameState.stringOffsets[CS_SERVERINFO];
        mapname = Info_ValueForKey(info, "mapname");
        loadingState.levelshot = RE_RegisterShaderNoMip(va("loading/%s", mapname));
        if (!loadingState.levelshot) {
            loadingState.levelshot = RE_RegisterShaderNoMip("loading/loading3");
        }
    }
    UI2_DrawPic(0, 0, 640, 480, 0xffffffff, loadingState.levelshot);

    t = cls.realtime;
    if (cls.locals[0].state == 8 && !loadingState.waitStart) {
        loadingState.waitStart = t;
        return;
    }
    if (loadingState.waitStart && t - loadingState.waitStart > 3000) {
        UI2_DrawString(320, 345, &fontProp_81x60, 0x8888ffff, 8, "WAITING FOR SERVER...");
        t = NET_ConnectedSeconds();
        UI2_DrawString(320, 390, &fontFixed_120x120, 0xa0a0a0ff, 0x208, "^/PRESS ^3\x12^/ TO CANCEL");
        UI2_DrawString(320, 410, &fontFixed_120x120, 0x8888ffff, 8, va("%2.2d:%2.2d:%2.2d", t / 3600, t / 60 % 60,
            t % 60));
        loadingState.connecting = 1;
        return;
    }
    Loading_DrawProgress();
}

static void Loading_DrawLevelshot(void)
{
    char *mapname;
    char *info;
    unsigned int white;
    unsigned int color;

    if (!loadingState.levelshot) {
        if (cls.demoplaying) {
            info = cls.gameState.stringData + cls.gameState.stringOffsets[CS_SERVERINFO];
            mapname = Info_ValueForKey(info, "mapname");
        } else {
            mapname = sv_mapname->string;
        }
        loadingState.levelshot = RE_RegisterShaderNoMip(va("loading/%s", mapname));
        if (!loadingState.levelshot) {
            loadingState.levelshot = RE_RegisterShaderNoMip("loading/loading3");
        }
    }
    if (loadingState.fadeIn) {
        white = 0xffffff00;
        color = (long)(loadingState.fadeIn * 255.0f) | white;
        /* Dead assignment: it makes SHC choose the disc's registers (docs/history.md). */
        if (0) {
            white = 0;
        }
        UI2_DrawPic(0, 0, 640, 480, color, loadingState.levelshot);
        Loading_DrawProgress();
    }
}

static void Loading_DrawVersus(void)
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

    if (!loadingState.versusBack) {
        if (cls.demoplaying) {
            s = cls.gameState.stringData + cls.gameState.stringOffsets[CS_SERVERINFO];
            uiGameType = atoi(Info_ValueForKey(s, "g_gametype"));
        }
        mode = RE_SetResourceTag(4);
        if (uiGameType == GT_CTF) {
            model = "loading/loading_ctf";
        } else if (uiGameType == GT_TEAM) {
            model = "loading/loading_team";
        } else if (uiGameType == GT_TOURNAMENT) {
            model = "loading/loading_tourney";
        } else if (uiGameType == GT_FFA) {
            model = "loading/loading_ffa";
        } else {
            model = "loading/loading";
        }
        loadingState.versusBack = RE_RegisterShaderNoMip(model);
        loadingState.versusShader = RE_RegisterShaderNoMip("loading/versus");

        numRed = 0;
        slot = playerSlots;
        numBlue = 0;
        for (count = i = 0; i < 4; i++, slot++) {
            if (cls.demoplaying) {
                s = cls.gameState.stringData + cls.gameState.stringOffsets[(unsigned int)(CS_PLAYERS + i)];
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
            loadingState.splash[count] = RE_RegisterShaderNoMip(va("models/players/%s/splash_%s", model, skin));
            if (uiGameType >= GT_TEAM) {
                if (!Q_stricmp("red", skin)) {
                    red[numRed++] = count;
                } else {
                    blue[numBlue++] = count;
                }
            }
            count++;
        }
        loadingState.numSplash = count;

        if (uiGameType < GT_TEAM) {
            if (count > 0) {
                Com_Memcpy(loadingState.pos, loadingSlotPos[count - 1], sizeof(loadingState.pos));
                for (i = 0; i < count; i++) {
                    loadingState.order[i] = i;
                }
            }
        } else {
            k = 0;
            if (numRed > 0) {
                p = loadingTeamSlotPos[numRed - 1];
                for (i = 0; i < numRed; i++, k++, p++) {
                    loadingState.pos[k].x = 320 - p->x;
                    loadingState.pos[k].y = p->y;
                    loadingState.order[k] = red[i];
                }
            }
            if (numBlue > 0) {
                p = loadingTeamSlotPos[numBlue - 1];
                for (i = 0; i < numBlue; i++, k++, p++) {
                    loadingState.pos[k].x = p->x + 170;
                    loadingState.pos[k].y = p->y;
                    loadingState.order[k] = blue[i];
                }
            }
        }
        RE_SetResourceTag(mode);
    }

    UI2_DrawPic(0, 0, 640, 480, 0xffffffff, loadingState.versusBack);
    for (i = 0; i < loadingState.numSplash; i++) {
        UI2_DrawPicGradientV(loadingState.pos[i].x, loadingState.pos[i].y, 150, 300, 0xffffffff, 0xffffff00,
        loadingState.splash[loadingState.order[i]]);
    }
    if (loadingState.numSplash == 2) {
        y = 173;
    } else {
        y = 71;
    }
    UI2_DrawPic(244, y, 161, 119, 0xffffffff, loadingState.versusShader);
    Loading_DrawProgress();

    alpha = (1.0f - loadingState.fadeOut) * 255.0f;
    if (alpha) {
        UI2_DrawPic(0, 0, 640, 480, alpha, uiShader_white);
    }
}

void Loading_Draw(void)
{
    if (!cls.localServer && !cls.demoplaying) {
        if (cls.locals[0].state >= 7 && loadingState.frames > 2) {
            loadingState.connecting = 0;
            Loading_DrawRemote();
        } else {
            loadingState.connecting = 1;
            Loading_DrawConnect();
        }
    } else {
        if (loadingState.stage == 0) {
            Loading_DrawVersus();
        }
        Loading_DrawLevelshot();
    }
}

int Loading_Key(void *menu, int key)
{
    (void)menu;
    if (!loadingState.connecting) {
        return 0;
    }
    loadingState.connecting = 0;
    if (key == 195 || key == 'x' || key == 'X') {
        Com_Error(7, NULL);
    }
    return 0;
}

void UI_UpdateLoadingScreen(void)
{
    int start;

    loadingState.frames++;
    if (!numLocalViews) {
        return;
    }
    start = 0;
    for (;;) {
        SCR_UpdateScreen();
        if (loadingState.fadeOut == 1.0f) {
            break;
        }
        if (!start) {
            start = Sys_Milliseconds();
        }
        loadingState.fadeOut = (Sys_Milliseconds() - start) * 0.0015f;
        if (loadingState.fadeOut > 1.0f) {
            loadingState.fadeOut = 1.0f;
        }
    }
}

void Loading_FadeInLevelshot(void)
{
    int start;

    if (numLocalViews) {
        start = Sys_Milliseconds();
        while (loadingState.fadeIn < 1.0f) {
            loadingState.fadeIn = (Sys_Milliseconds() - start) * 0.0015f;
            if (loadingState.fadeIn > 1.0f) {
                loadingState.fadeIn = 1.0f;
            }
            SCR_UpdateScreen();
        }
    }
    loadingState.stage++;
    RE_FreeTaggedResources(4);
}

void Loading_Open(void)
{
    memset(&loadingState, 0, sizeof(loadingState));
    UI2_PushMenu(&loadingMenu, 1);
}
