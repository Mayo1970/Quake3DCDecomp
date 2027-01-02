/* ui_lobby.c; the DC internet server list: master query, ping bursts, sorted list, map preview. */
#define NULL ((void *)0)
#define strcmp _builtin_strcmp
#define strcpy _builtin_strcpy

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
    item_t generic;
    int w;
    int h;
    int *shader;
    int *focusshader;
} button_t;

typedef struct {
    int type;
    int id;
    int x;
    int y;
    int height;
    int unknown20[3];
    char *text;
    int unknown36;
    int lines;
    int unknown44[4];
} helpbox_t;

typedef struct {
    int unknown0;
    int count;
    void **items;
    void (*frame)(int event);
    void (*draw)(void);
    int (*key)(void *item, int key);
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
    int x;
    int y;
    int w;
    int h;
    unsigned int color;
    int *shader;
} rect_t;

typedef struct {
    int unknown0;
} font_t;

typedef struct {
    char pad0[156];
    int frametime;
    int realtime;
    int numglobalservers;
} clientStatic_t;

typedef struct {
    int type;
    unsigned char ip[4];
    unsigned short port;
} netadr_t;

typedef struct {
    char adrstr[32];
    int start;
} pinglist_t;

typedef struct {
    char adrstr[32];
    char mapname[9];
    char hostname[19];
    short pingtime;
    short numclients;
    short maxclients;
    short gametype;
    int shader;
} servernode_t;

typedef struct {
    netadr_t adrs[4000];
    pinglist_t pinglist[10];
    servernode_t list[4000];
    int order[4000];
} lobby_t;

extern clientStatic_t cls;
extern int uiShader_white;
extern int uiShader_bracket_left;
extern int uiShader_bracket_right;
extern int uiShader_button3_left0;
extern int uiShader_button3_left1;
extern int uiShader_button3_center0;
extern int uiShader_button3_center1;
extern int uiShader_button3_right0;
extern int uiShader_button3_right1;
extern int uiShader_back_layer02a;
extern int uiShader_back_layer03a;
extern int uiSound_in;
extern int uiSound_move;
extern int uiSound_buzz;
extern font_t fontProp_59x44;
extern font_t fontProp_67x50;
extern font_t fontFixed_100x100;
extern font_t fontFixed_120x120;
extern font_t fontFixed_93x100;
extern font_t fontFixed_80x100;
extern font_t fontFixed_100x140;
extern font_t fontScoreboard;
extern float speedFontScaleX;

void *memset(void *s, int c, unsigned long n);
int atoi(const char *s);
double sin(double x);
void qsort(void *base, unsigned long n, unsigned long size, int (*cmp)(const void *, const void *));
char *va(char *format, ...);
void Cbuf_AddText(const char *text);
char *Info_ValueForKey(const char *s, const char *key);
void Q_strncpyz(char *dest, const char *src, int destsize);
int Q_stricmp(const char *s1, const char *s2);
int Q_stricmpn(const char *s1, const char *s2, int n);
int Q_strncmp(const char *s1, const char *s2, int n);
char *Q_strupr(char *s);
char *Q_CleanStrCopy(const char *in, int size, char *out);
const char *G_GetArenaInfoByMap(const char *map);
char *NET_AdrToString(netadr_t *a);
void CL_GlobalServers(char *filter, int max, void *list);
void CL_GetPing(int n, char *buf, int buflen, int *pingtime);
void CL_GetPingInfo(int n, char *buf, int buflen);
void CL_ClearPing(int n);
int CL_GetPingQueueCount(void);
void CL_Ping(char *server);
void *Hunk_AllocateTempMemory(int size);
void Hunk_FreeTempMemory(void *buf);
void NET_Disconnect(void);
int NET_LinkStatus(void);
int RE_RegisterShaderNoMip(char *name);
void Fade_Start(int mode, void (*func)(void), int arg);
void UI2_InitHelpBox(helpbox_t *box);
void UI2_DrawTitle(char *title);
void UI2_DrawMenu(menu_t *m);
void UI2_SetCursorToId(menu_t *m, int id);
int UI2_DefaultKey(menu_t *m, void *item, int key);
void UI2_DrawRects(rect_t *rects);
void UI2_PlaySound(int sound);
void UI2_PopMenu(int a, int b);
void UI2_PushMenu(menu_t *m, int a);
void UI2_RegisterShaders(shaderinfo_t *shaders);
unsigned int UI2_LerpColor(unsigned int from, unsigned int to, float frac);
void UI2_DrawString(int x, int y, font_t *font, unsigned int color, int style, char *text);
void UI2_DrawPic(int x, int y, int w, int h, unsigned int color, int shader);
void UI2_SetClipRect(int x, int y, int w, int h);
void Confirm_Open(char *text1, char *text2, int mode, int arg, void (*action)(int id, int arg));
void Servers_Open(char *address);
void UI2_DrawCharacterBackdrop(void);

void ArenaServers_Sort(void);
void ArenaServers_StartRefresh(void);
void ArenaServers_StopRefresh(void);
void ArenaServers_DoRefresh(void);
int Lobby_CheckConnection(void);
static int Lobby_ListKey(void *m, void *item, int down, int key);
static void Lobby_DrawList(void *item, int focus);
static void Lobby_DrawButton(void *item, int focus);
static int Lobby_ButtonEvent(void *item, int key);
static void Lobby_Activate(int event);
static void Lobby_Draw(void);
static int Lobby_Key(void *item, int key);

static lobby_t *lobbyData;
static int g_sortkey;
static int lobbyCursor;
static int lobbyTop;
static int lobbyNumServers;
static float lobbyScroll;
static unsigned int lobbyRevealTime;
static int lobbyScanning;
static int lobbyNoResponse;
static unsigned int lobbyNextPingTime;
static int lobbyCurrentPing;
static int lobbyNumQueried;
static unsigned int lobbyMasterTimeout;
static int lobbyLinkCheckTime;

static shaderinfo_t lobbyShaders[] = {
    { &uiShader_back_layer02a, "ui/back_layer02a" },
    { &uiShader_back_layer03a, "ui/back_layer03a" },
    { &uiShader_bracket_left, "bracket_left" },
    { &uiShader_bracket_right, "bracket_right" },
    { &uiShader_button3_left0, "button3_left0" },
    { &uiShader_button3_left1, "button3_left1" },
    { &uiShader_button3_right0, "button3_right0" },
    { &uiShader_button3_right1, "button3_right1" },
    { &uiShader_button3_center0, "button3_center0" },
    { &uiShader_button3_center1, "button3_center1" },
    { NULL, NULL }
};
static rect_t lobbyRects[] = {
    { 10, 34, 89, 411, 0xaf38, &uiShader_back_layer02a },
    { 99, 77, 442, 280, 0xaf38, &uiShader_white },
    { 541, 34, 89, 411, 0xaf38, &uiShader_back_layer03a },
    { 45, 102, 550, 2, 0x707070ff, &uiShader_white },
    { 20, 268, 600, 2, 0x707070ff, &uiShader_white },
    { 10, 34, 89, 411, 0xffffffff, &uiShader_bracket_left },
    { 541, 34, 89, 411, 0xffffffff, &uiShader_bracket_right },
    { 0, 0, 0, 0, 0, NULL }
};
static item_t lobbyList = { 105, 104, 0, 0, 0, NULL, Lobby_ListKey, Lobby_DrawList };
static helpbox_t lobbyHelp = { 102, 100, 0, 370, 16, { 0, 0, 0 }, NULL, 0, 26, { 0, 0, 0, 0 } };
static button_t lobbyBackButton = { { 104, 101, 90, 400, 1, Lobby_ButtonEvent, NULL, Lobby_DrawButton }, 171, 72,
    &uiShader_button3_left0, &uiShader_button3_left1 };
static button_t lobbyFightButton = { { 104, 102, 246, 395, 1, Lobby_ButtonEvent, NULL, Lobby_DrawButton }, 147, 78,
    &uiShader_button3_center0, &uiShader_button3_center1 };
static button_t lobbyMoreButton = { { 104, 103, 379, 400, 1, Lobby_ButtonEvent, NULL, Lobby_DrawButton }, 171, 72,
    &uiShader_button3_right0, &uiShader_button3_right1 };
static void *lobbyItems[] = { &lobbyList, &lobbyHelp, &lobbyBackButton, &lobbyFightButton, &lobbyMoreButton };
static char *lobbyHelpText[] = {
    "^/USE \002\003 TO SORT. PRESS ^3\022^/ OR SPACE TO RE-SCAN. PRESS ^1\023^/ OR ENTER TO SELECT. ",
    "^/PRESS ^3\022^/ TO STOP.",
    "^/PRESS ^3\022^/ TO RE-SCAN.",
    "^/RETURN TO PREVIOUS MENU. ",
    "^/ENTER SELECTED ARENA. ",
    "^/SPECIFY ALTERNATE OR UNLISTED SERVER. "
};
static char *lobbyGametypes[] = { "DEATH", "TOURNEY", "SINGLE", "TEAM DM", "CTF", "N/A" };
static menu_t lobbyMenu = { 1, 5, lobbyItems, Lobby_Activate, Lobby_Draw, Lobby_Key, 0, 0, { 0, 0 }, 0 };

static int Lobby_CanJoin(void)
{
    servernode_t *n;

    if (!lobbyNumServers) {
        return 0;
    }
    n = &lobbyData->list[lobbyData->order[lobbyCursor]];
    if (n->numclients >= n->maxclients) {
        return 0;
    }
    if (lobbyScanning) {
        return 0;
    }
    return 1;
}

static void Lobby_Connect(void)
{
    Cbuf_AddText(va("connect %s\n", lobbyData->list[lobbyData->order[lobbyCursor]].adrstr));
}

static int ArenaServers_Compare(const void *a, const void *b)
{
    servernode_t *t1;
    servernode_t *t2;
    int r;

    t1 = &lobbyData->list[*(int *)a];
    t2 = &lobbyData->list[*(int *)b];
    switch (g_sortkey) {
    case 0:
        r = Q_stricmp(t1->mapname, t2->mapname);
        if (r) {
            return r;
        }
        if (t1->pingtime < t2->pingtime) {
            return -1;
        }
        if (t1->pingtime > t2->pingtime) {
            return 1;
        }
        break;
    case 1:
        r = Q_stricmp(lobbyGametypes[t1->gametype], lobbyGametypes[t2->gametype]);
        if (r) {
            return r;
        }
        if (t1->pingtime < t2->pingtime) {
            return -1;
        }
        if (t1->pingtime > t2->pingtime) {
            return 1;
        }
        break;
    case 2:
        if (t1->numclients < t2->numclients) {
            return -1;
        }
        if (t1->numclients > t2->numclients) {
            return 1;
        }
        if (t1->maxclients < t2->maxclients) {
            return -1;
        }
        if (t1->maxclients > t2->maxclients) {
            return 1;
        }
        if (t1->pingtime < t2->pingtime) {
            return -1;
        }
        if (t1->pingtime > t2->pingtime) {
            return 1;
        }
        break;
    case 3:
        if (t1->pingtime < t2->pingtime) {
            return -1;
        }
        if (t1->pingtime > t2->pingtime) {
            return 1;
        }
        return Q_stricmp(lobbyGametypes[t1->gametype], lobbyGametypes[t2->gametype]);
    }
    return 0;
}

void ArenaServers_Sort(void)
{
    if (!lobbyNumServers) {
        return;
    }
    lobbyTop = 0;
    lobbyCursor = 0;
    lobbyRevealTime = cls.realtime;
    qsort(lobbyData->order, lobbyNumServers, 4, ArenaServers_Compare);
}

void ArenaServers_Insert(char *adrstr, char *info, int pingtime)
{
    char map[32];
    servernode_t *n;
    int i;

    if (!*info) {
        return;
    }
    if (lobbyNumServers >= 4000) {
        return;
    }
    Q_strncpyz(map, Info_ValueForKey(info, "mapname"), 32);
    if (!G_GetArenaInfoByMap(map)) {
        return;
    }
    if (!Q_stricmpn(map, "dc_ss", 5)) {
        return;
    }
    for (i = 0; i < lobbyNumServers; i++) {
        if (!strcmp(adrstr, lobbyData->list[i].adrstr)) {
            return;
        }
    }
    lobbyData->order[lobbyNumServers] = lobbyNumServers;
    n = &lobbyData->list[lobbyNumServers];
    lobbyNumServers++;
    Q_strncpyz(n->adrstr, adrstr, 32);
    Q_CleanStrCopy(Info_ValueForKey(info, "hostname"), 19, n->hostname);
    Q_CleanStrCopy(map, 9, n->mapname);
    Q_strupr(n->mapname);
    n->numclients = atoi(Info_ValueForKey(info, "clients"));
    n->maxclients = atoi(Info_ValueForKey(info, "sv_maxclients"));
    n->pingtime = pingtime;
    i = atoi(Info_ValueForKey(info, "gametype"));
    if (i < 0 || i > 5) {
        i = 5;
    }
    n->gametype = i;
    n->shader = 0;
}

void ArenaServers_StartRefresh(void)
{
    int i;

    lobbyNumServers = 0;
    lobbyRevealTime = 0;
    lobbyScanning = 1;
    lobbyNoResponse = 0;
    lobbyNextPingTime = 0;
    lobbyCurrentPing = 0;
    lobbyNumQueried = 0;
    for (i = 0; i < 10; i++) {
        lobbyData->pinglist[i].adrstr[0] = 0;
        CL_ClearPing(i);
    }
    lobbyMasterTimeout = cls.realtime + 30000;
    CL_GlobalServers("dreamcast empty full", 4000, lobbyData);
}

void ArenaServers_StopRefresh(void)
{
    lobbyScanning = 0;
    if (lobbyNumServers) {
        UI2_SetCursorToId(&lobbyMenu, 104);
        lobbyHelp.text = lobbyHelpText[0];
        UI2_InitHelpBox(&lobbyHelp);
    }
    ArenaServers_Sort();
}

void ArenaServers_DoRefresh(void)
{
    char adrstr[32];
    int time;
    int count;
    char info[1024];
    int n;
    int i;
    int j;

    lobbyNumQueried = cls.numglobalservers;
    n = lobbyNumQueried;
    if ((unsigned int)cls.realtime < lobbyMasterTimeout && n < 0) {
        return;
    }
    if (n < 0) {
        lobbyNoResponse = 1;
        ArenaServers_StopRefresh();
        UI2_PlaySound(uiSound_buzz);
        return;
    }
    if (n > 4000) {
        lobbyNumQueried = 4000;
    }
    if ((unsigned int)cls.realtime < lobbyNextPingTime) {
        return;
    }
    lobbyNextPingTime = cls.realtime + 100;
    for (i = 0; i < 10; i++) {
        CL_GetPing(i, adrstr, 32, &time);
        if (!adrstr[0]) {
            continue;
        }
        for (j = 0; j < 10; j++) {
            if (!Q_stricmp(adrstr, lobbyData->pinglist[j].adrstr)) {
                break;
            }
        }
        if (j < 10) {
            if (!time) {
                time = cls.realtime - lobbyData->pinglist[j].start;
                if (time < 800) {
                    continue;
                }
            }
            if (time < 800) {
                CL_GetPingInfo(i, info, 1024);
                ArenaServers_Insert(adrstr, info, time);
            }
            lobbyData->pinglist[j].adrstr[0] = 0;
        }
        CL_ClearPing(i);
    }
    for (count = 0; count < 10 && lobbyCurrentPing < lobbyNumQueried; count++) {
        if (CL_GetPingQueueCount() >= 10) {
            break;
        }
        for (j = 0; j < 10; j++) {
            if (!lobbyData->pinglist[j].adrstr[0]) {
                break;
            }
        }
        if (j >= 10) {
            break;
        }
        Q_strncpyz(adrstr, NET_AdrToString(&lobbyData->adrs[lobbyCurrentPing]), 32);
        strcpy(lobbyData->pinglist[j].adrstr, adrstr);
        lobbyData->pinglist[j].start = cls.realtime;
        CL_Ping(adrstr);
        lobbyCurrentPing++;
    }
    if (!CL_GetPingQueueCount()) {
        ArenaServers_StopRefresh();
        UI2_PlaySound(uiSound_in);
    }
}

static void Lobby_DrawButton(void *self, int focus)
{
    button_t *b;
    unsigned int color;
    unsigned int tcolor;
    int style;

    b = self;
    if (focus) {
        color = UI2_LerpColor(0x808080ff, -1, sin(cls.realtime * 0.013333333f) * 0.5f + 0.5f);
        UI2_DrawPic(b->generic.x, b->generic.y, b->w, b->h, color, *b->focusshader);
        tcolor = 0xff7700ff;
        style = 24;
    } else {
        tcolor = 255;
        style = 8;
    }
    if (b == &lobbyFightButton && !Lobby_CanJoin()) {
        color = 0xb04040ff;
    } else {
        color = -1;
    }
    UI2_DrawPic(b->generic.x, b->generic.y, b->w, b->h, color, *b->shader);
    if (b == &lobbyBackButton) {
        UI2_DrawString(b->generic.x + 84, b->generic.y + 30, &fontProp_59x44, tcolor, style, "BACK");
    } else if (b == &lobbyMoreButton) {
        UI2_DrawString(b->generic.x + 96, b->generic.y + 30, &fontProp_59x44, tcolor, style, "MORE");
    } else {
        UI2_DrawString(b->generic.x + 76, b->generic.y + 30, &fontProp_59x44, tcolor, style, "FIGHT");
    }
}

static void Lobby_DrawSpeedBar(int x, int y, int ping, int sel)
{
    float f;
    unsigned int color;

    f = 1 - ping * 0.00125f;
    if (sel) {
        color = 0x808080ff;
    } else {
        color = 0x70707080;
    }
    speedFontScaleX = 3.75f;
    UI2_DrawString(x, y - 3, &fontScoreboard, color, 2, "\004");
    if (f <= 0.3f) {
        color = 0xff000000;
    } else if (f <= 0.6f) {
        color = 0xff770000;
    } else {
        color = 0x00ff0000;
    }
    if (sel) {
        color |= 0xaa;
    } else {
        color |= 0x60;
    }
    speedFontScaleX = f * 60 / 16;
    UI2_DrawString(x, y - 3, &fontScoreboard, color, 2, "\004");
}

static void Lobby_DisconnectAction(int id, int key)
{
    int yes;

    yes = 0;
    switch (key) {
    case 100:
        if (id == 101) {
            yes = 1;
        }
        break;
    case 200:
        yes = 1;
        break;
    }
    if (yes) {
        ArenaServers_StopRefresh();
        NET_Disconnect();
        UI2_PopMenu(1, -1);
        Hunk_FreeTempMemory(lobbyData);
    }
}

void Lobby_AskDisconnect(void)
{
    Confirm_Open("DISCONNECT?", NULL, 1, 100, Lobby_DisconnectAction);
}

int Lobby_CheckConnection(void)
{
    if (lobbyLinkCheckTime) {
        if (NET_LinkStatus() > 0) {
            lobbyLinkCheckTime = cls.realtime + 5000;
            return 1;
        }
        lobbyLinkCheckTime = 0;
        ArenaServers_StopRefresh();
        Confirm_Open("DISCONNECTED", "FROM INTERNET.", 0, 200, Lobby_DisconnectAction);
    }
    return 0;
}

static int Lobby_ListKey(void *m, void *item, int down, int key)
{
    int ret;

    (void)item;
    (void)down;
    ret = 0;
    if (lobbyRevealTime) {
        return 1;
    }
    switch (key) {
    case 210:
    case 202:
    case 168:
    case 133:
    case 185:
        if (!lobbyScanning && lobbyNumServers) {
            g_sortkey--;
            if (g_sortkey < 0) {
                g_sortkey = 3;
            }
            ArenaServers_Sort();
            ret = 1;
            UI2_PlaySound(uiSound_move);
        }
        break;
    case 211:
    case 203:
    case 170:
    case 134:
    case 186:
        if (!lobbyScanning && lobbyNumServers) {
            g_sortkey++;
            if (g_sortkey > 3) {
                g_sortkey = 0;
            }
            ArenaServers_Sort();
            ret = 1;
            UI2_PlaySound(uiSound_move);
        }
        break;
    case 208:
    case 200:
    case 166:
    case 131:
    case 183:
    case 212:
        if (!lobbyScanning && lobbyNumServers) {
            if (lobbyCursor > 0) {
                lobbyCursor--;
                UI2_PlaySound(uiSound_move);
            } else {
                UI2_PlaySound(uiSound_buzz);
            }
            if (lobbyTop > lobbyCursor) {
                lobbyTop = lobbyCursor;
                lobbyScroll = -20.0f;
            }
            ret = 1;
        }
        break;
    case 209:
    case 201:
    case 172:
    case 132:
    case 184:
    case 213:
        if (!lobbyScanning && lobbyNumServers) {
            if (lobbyCursor < lobbyNumServers - 1) {
                lobbyCursor++;
                UI2_PlaySound(uiSound_move);
            } else {
                UI2_PlaySound(uiSound_buzz);
            }
            if (lobbyTop < lobbyCursor - 7) {
                lobbyTop = lobbyCursor - 7;
                lobbyScroll = 20.0f;
            }
            ret = 1;
        }
        break;
    case 141:
    case 167:
    case 198:
        if (!lobbyScanning && lobbyNumServers) {
            if (lobbyCursor > 0) {
                if (lobbyCursor != lobbyTop) {
                    lobbyCursor = lobbyTop;
                } else {
                    lobbyTop -= 7;
                    if (lobbyTop < 0) {
                        lobbyTop = 0;
                    }
                    lobbyCursor = lobbyTop;
                }
                UI2_PlaySound(uiSound_move);
            } else {
                UI2_PlaySound(uiSound_buzz);
            }
            ret = 1;
        }
        break;
    case 140:
    case 173:
    case 199:
        if (!lobbyScanning && lobbyNumServers) {
            if (lobbyCursor < lobbyNumServers - 1) {
                if (lobbyCursor != lobbyTop + 7) {
                    lobbyCursor = lobbyTop + 7;
                } else {
                    lobbyTop += 7;
                    lobbyCursor = lobbyTop + 7;
                    if (lobbyCursor >= lobbyNumServers) {
                        lobbyCursor = lobbyNumServers - 1;
                        lobbyTop = lobbyCursor - 7;
                        if (lobbyTop < 0) {
                            lobbyTop = 0;
                        }
                    }
                }
                UI2_PlaySound(uiSound_move);
            } else {
                UI2_PlaySound(uiSound_buzz);
            }
        }
        break;
    case 142:
    case 165:
        if (!lobbyScanning && lobbyNumServers) {
            if (lobbyCursor > 0) {
                lobbyCursor = 0;
                lobbyTop = 0;
                UI2_PlaySound(uiSound_move);
            } else {
                UI2_PlaySound(uiSound_buzz);
            }
            ret = 1;
        }
        break;
    case 143:
    case 171:
        if (!lobbyScanning && lobbyNumServers) {
            if (lobbyCursor != lobbyNumServers - 1) {
                lobbyCursor = lobbyNumServers - 1;
                lobbyTop = lobbyCursor - 7;
                if (lobbyTop < 0) {
                    lobbyTop = 0;
                }
                UI2_PlaySound(uiSound_move);
            } else {
                UI2_PlaySound(uiSound_buzz);
            }
            ret = 1;
        }
        break;
    case 97:
    case 65:
    case 13:
    case 174:
    case 191:
    case 205:
    case 9:
        if (Lobby_CanJoin()) {
            UI2_SetCursorToId(m, 102);
            lobbyHelp.text = lobbyHelpText[4];
        } else {
            UI2_SetCursorToId(m, 101);
            lobbyHelp.text = lobbyHelpText[3];
        }
        UI2_InitHelpBox(&lobbyHelp);
        UI2_PlaySound(uiSound_move);
        ret = 1;
        break;
    }
    return ret;
}

static void Lobby_DrawList(void *item, int focus)
{
    int y;
    unsigned int color;

    int flag;
    int i;
    int n;
    int t;
    servernode_t *node;

    if (!g_sortkey && !lobbyScanning && lobbyNumServers) {
        if (focus) {
            UI2_DrawString(138, 82, &fontFixed_100x100, 0xff7700ff, 24, "\002MAP\003");
        } else {
            UI2_DrawString(138, 82, &fontFixed_100x100, 0xff7700ff, 8, "MAP");
        }
    } else {
        UI2_DrawString(138, 82, &fontFixed_100x100, 0x8888ffff, 8, "MAP");
    }
    if (g_sortkey == 1 && !lobbyScanning && lobbyNumServers) {
        if (focus) {
            UI2_DrawString(280, 82, &fontFixed_100x100, 0xff7700ff, 24, "\002GAME\003");
        } else {
            UI2_DrawString(280, 82, &fontFixed_100x100, 0xff7700ff, 8, "GAME");
        }
    } else {
        UI2_DrawString(280, 82, &fontFixed_100x100, 0x8888ffff, 8, "GAME");
    }
    if (g_sortkey == 2 && !lobbyScanning && lobbyNumServers) {
        if (focus) {
            UI2_DrawString(410, 82, &fontFixed_100x100, 0xff7700ff, 24, "\002PLAYERS\003");
        } else {
            UI2_DrawString(410, 82, &fontFixed_100x100, 0xff7700ff, 8, "PLAYERS");
        }
    } else {
        UI2_DrawString(410, 82, &fontFixed_100x100, 0x8888ffff, 8, "PLAYERS");
    }
    if (g_sortkey == 3 && !lobbyScanning && lobbyNumServers) {
        if (focus) {
            UI2_DrawString(525, 82, &fontFixed_100x100, 0xff7700ff, 24, "\002SPEED\003");
        } else {
            UI2_DrawString(525, 82, &fontFixed_100x100, 0xff7700ff, 8, "SPEED");
        }
    } else {
        UI2_DrawString(525, 82, &fontFixed_100x100, 0x8888ffff, 8, "SPEED");
    }
    if (lobbyScanning) {
        UI2_DrawString(320, 162, &fontProp_67x50, 0xff7700ff, 8, "SCANNING INTERNET...");
        if (lobbyNumQueried > 0) {
            UI2_DrawString(320, 182, &fontProp_67x50, 0x707070ff, 8, va("SCANNING: %d of %d", lobbyCurrentPing,
                lobbyNumQueried));
            UI2_DrawString(320, 202, &fontProp_67x50, 0x707070ff, 8, va("FOUND: %d", lobbyNumServers));
        }
        UI2_DrawString(320, 305, &fontFixed_120x120, 0x707070ff, 520, lobbyHelpText[1]);
        return;
    } else if (lobbyNoResponse) {
        UI2_DrawString(320, 162, &fontProp_67x50, 0xff7700ff, 8, "NO RESPONSE FROM");
        UI2_DrawString(320, 182, &fontProp_67x50, 0xff7700ff, 8, "MASTER SERVER.");
        UI2_DrawString(320, 305, &fontFixed_120x120, 0x707070ff, 520, lobbyHelpText[2]);
        return;
    } else if (!lobbyNumServers) {
        UI2_DrawString(320, 162, &fontProp_67x50, 0xff7700ff, 8, "NO SERVERS FOUND.");
        UI2_DrawString(320, 305, &fontFixed_120x120, 0x707070ff, 520, lobbyHelpText[2]);
        return;
    }
    if (lobbyScroll > 0) {
        lobbyScroll -= cls.frametime * 0.099999994f;
        if (lobbyScroll < 0) {
            lobbyScroll = 0;
        }
    } else if (lobbyScroll < 0) {
        lobbyScroll += cls.frametime * 0.099999994f;
        if (lobbyScroll > 0) {
            lobbyScroll = 0;
        }
    }
    if (lobbyScroll) {
        UI2_SetClipRect(0, 103, 640, 165);
    }
    if (focus && !lobbyRevealTime) {
        UI2_DrawString(320, (lobbyCursor - lobbyTop) * 20 + 105, &fontFixed_100x140, 0xff770040, 8,
            "\010\011\011\011\011\011\011\011\011\011\011\011\011\011\011\011\011\011\011\011\011\011\011\011\011\011\011\011\011\011\011\012");
        UI2_DrawString(320, (lobbyCursor - lobbyTop) * 20 + 105, &fontFixed_100x140, 0xff7700ff, 8,
            "\005\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\007");
    }
    y = lobbyScroll + 87;
    for (i = -1; i < 9; i++, y += 20) {
        if (!lobbyScroll && (i < 0 || i > 7)) {
            continue;
        }
        n = lobbyTop + i;
        if (n >= lobbyNumServers) {
            break;
        }
        if (n < 0) {
            continue;
        }
        if (lobbyRevealTime) {
            t = (cls.realtime - lobbyRevealTime) / 50 - 1;
            if (i >= t) {
                break;
            }
            if (t >= 8) {
                lobbyRevealTime = 0;
            }
        }
        if (n == lobbyCursor && !lobbyScroll && !lobbyRevealTime) {
            color = 0xff7700ff;
            if (focus) {
                flag = 16;
            } else {
                flag = 0;
            }
        } else {
            color = 0x707070ff;
            flag = 0;
        }
        node = &lobbyData->list[lobbyData->order[n]];
        UI2_DrawString(80, y, &fontFixed_93x100, color, flag | 2, node->mapname);
        UI2_DrawString(280, y, &fontFixed_93x100, color, flag | 8, lobbyGametypes[node->gametype]);
        UI2_DrawString(410, y, &fontFixed_93x100, color, flag | 8, va("%2d/%-2d", node->numclients, node->maxclients));
        Lobby_DrawSpeedBar(496, y + 4, node->pingtime, color == 0xff7700ff);
    }
    if (lobbyScroll) {
        UI2_SetClipRect(0, 0, 0, 0);
    }
    node = &lobbyData->list[lobbyData->order[lobbyCursor]];
    if (!node->shader) {
        if (!Q_strncmp("DC_", node->mapname, 3)) {
            node->shader = RE_RegisterShaderNoMip(va("ui/mappix/%s", node->mapname));
        }
        if (!node->shader) {
            node->shader = RE_RegisterShaderNoMip("ui/mappix/dc_nomap");
        }
    }
    if (node->shader > 0) {
        UI2_DrawPic(80, 274, 96, 80, -1, node->shader);
    }
    UI2_DrawString(295, 295, &fontFixed_80x100, 0x8888ffff, 4, "SERVER:");
    UI2_DrawString(295, 315, &fontFixed_80x100, 0x8888ffff, 4, "ADDRESS:");
    UI2_DrawString(300, 295, &fontFixed_80x100, 0x707070ff, 2, node->hostname);
    UI2_DrawString(300, 315, &fontFixed_80x100, 0x707070ff, 2, node->adrstr);
    (void)item;

}

static int Lobby_ButtonEvent(void *self, int key)
{
    char *text;
    int next;
    char *adr;

    text = NULL;
    next = -1;
    switch (((item_t *)self)->id) {
    case 104:
        if (key == 102 || key == 101) {
            text = lobbyHelpText[3];
            next = 101;
        }
        break;
    case 101:
        if (key == 102 || key == 101) {
            if (lobbyNumServers) {
                text = lobbyHelpText[0];
                next = 104;
            } else {
                next = -1;
            }
        } else if (key == 103) {
            text = lobbyHelpText[5];
            next = 103;
        } else if (key == 104) {
            if (Lobby_CanJoin()) {
                text = lobbyHelpText[4];
                next = 102;
            } else {
                text = lobbyHelpText[5];
                next = 103;
            }
        } else if (key == 100) {
            Confirm_Open("DISCONNECT?", NULL, 1, 100, Lobby_DisconnectAction);
            next = -1;
        }
        break;
    case 102:
        if (key == 102 || key == 101) {
            if (lobbyNumServers) {
                text = lobbyHelpText[0];
                next = 104;
            } else {
                next = -1;
            }
        } else if (key == 103) {
            text = lobbyHelpText[3];
            next = 101;
        } else if (key == 104) {
            text = lobbyHelpText[5];
            next = 103;
        } else if (key == 100) {
            if (Lobby_CanJoin()) {
                UI2_PlaySound(uiSound_move);
                Fade_Start(3, Lobby_Connect, 0);
            }
            next = -1;
        }
        break;
    case 103:
        if (key == 102 || key == 101) {
            if (lobbyNumServers) {
                text = lobbyHelpText[0];
                next = 104;
            } else {
                next = -1;
            }
        } else if (key == 103) {
            if (Lobby_CanJoin()) {
                text = lobbyHelpText[4];
                next = 102;
            } else {
                text = lobbyHelpText[3];
                next = 101;
            }
        } else if (key == 104) {
            text = lobbyHelpText[3];
            next = 101;
        } else if (key == 100) {
            if (lobbyScanning) {
                ArenaServers_StopRefresh();
                adr = "";
            } else if (lobbyNumServers) {
                adr = lobbyData->list[lobbyData->order[lobbyCursor]].adrstr;
            } else {
                adr = "";
            }
            Servers_Open(adr);
            next = -1;
        }
        break;
    }
    if (text) {
        lobbyHelp.text = text;
        UI2_InitHelpBox(&lobbyHelp);
    }
    return next;
}

static int Lobby_Key(void *item, int key)
{
    int ret;

    switch (key) {
    case 207:
    case 27:
    case 192:
        if (lobbyScanning) {
            ArenaServers_StopRefresh();
            ret = uiSound_move;
        } else {
            Confirm_Open("DISCONNECT?", NULL, 1, 100, Lobby_DisconnectAction);
            ret = 0;
        }
        break;
    case 32:
    case 120:
    case 88:
    case 195:
        if (lobbyScanning) {
            ArenaServers_StopRefresh();
        } else {
            ArenaServers_StartRefresh();
        }
        ret = uiSound_move;
        break;
    default:
        ret = UI2_DefaultKey(&lobbyMenu, item, key);
        break;
    }
    return ret;
}

static void Lobby_Draw(void)
{
    if (lobbyLinkCheckTime && cls.realtime >= lobbyLinkCheckTime) {
        Lobby_CheckConnection();
    }
    if (lobbyScanning) {
        ArenaServers_DoRefresh();
    }
    UI2_DrawCharacterBackdrop();
    UI2_DrawRects(lobbyRects);
    UI2_DrawTitle("ARENAS");
    UI2_DrawMenu(&lobbyMenu);
}

static void Lobby_Activate(int event)
{
    UI2_InitHelpBox(&lobbyHelp);
    if (event == -999 && NET_LinkStatus() <= 0) {
        Lobby_DisconnectAction(102, 200);
    }
}

void Lobby_Open(void)
{
    UI2_RegisterShaders(lobbyShaders);
    lobbyData = Hunk_AllocateTempMemory(sizeof(lobby_t));
    memset(lobbyData, 0, sizeof(lobby_t));
    lobbyHelp.text = NULL;
    UI2_PushMenu(&lobbyMenu, 0);
    g_sortkey = 3;
    ArenaServers_StartRefresh();
    lobbyLinkCheckTime = cls.realtime + 5000;
}
