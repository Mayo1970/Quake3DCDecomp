/* ui_serverinfo.c; the DC "Internet" server info panel that slides in over the pause screen. */
#ifdef __GNUC__
/* Host build only: serverInfoMenu's initializer omits its trailing zero fields. */
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#endif
#define NULL ((void *)0)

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
    int unknown0;
} font_t;

typedef struct {
    char pad0[12];
    char servername[148];
    int realtime;
} clientStatic_t;

extern cvar_t *cl_paused;
extern clientStatic_t cls;
extern menu_t *menuStack[];
extern char *gameTypeNames[];
extern font_t fontFixed_100x100;
extern font_t fontFixed_100x140;

char *va(char *format, ...);
int atoi(const char *s);
float Com_Clamp(float min, float max, float value);
char *Q_strupr(char *s);
char *Info_ValueForKey(const char *s, const char *key);
char *Q_CleanStrCopy(const char *in, int size, char *out);
void UI2_CopyVisibleChars(const char *src, int size, int maxChars, char *dest);
int GetConfigString(int index, char *buf, int size);
int NET_ConnectedSeconds(void);
void CG_DrawLagometer(int x, int y, int w, int h);
void UI2_PopMenu(int a, int b);
void ListMenu_Pop(void);
void ListMenu_Push(int a);
void UI2_DrawString(int x, int y, font_t *font, unsigned int color, int style, char *text);
void UI2_DrawMenu(menu_t *m);
void UI2_DrawPopupFrame(int x, int y, int w, int h, char *text);
int UI2_DefaultKey(menu_t *m, void *item, int key);
void UI2_PushMenu(menu_t *m, int a);

static void ServerInfo_DrawDone(void *item, int focus);
static int ServerInfo_DoneKey(item_t *item, int key);
static void ServerInfo_Draw(void);
static int ServerInfo_Key(void *item, int key);

static int serverInfoSlideTime;
static int serverInfoSlideX;
static char serverInfoMapName[9];
static char serverInfoHostName[35];
static int serverInfoMaxClients;
static int serverInfoTimeLimit;
static int serverInfoFragLimit;
static int serverInfoCaptureLimit;
static int serverInfoGameType;

static item_t serverInfoDoneItem = { 105, 100, 320, 350, 0, (int (*)(void *, int))ServerInfo_DoneKey, 0,
    ServerInfo_DrawDone };
static void *serverInfoItems[] = { &serverInfoDoneItem };
static menu_t serverInfoMenu = { 1, 1, serverInfoItems, NULL, ServerInfo_Draw, ServerInfo_Key };

void ServerInfo_Close(void)
{
    ListMenu_Pop();
    serverInfoSlideTime = -cls.realtime;
}

static void ServerInfo_DrawDone(void *item, int focus)
{
    int x;
    int y;
    unsigned int color;
    int style;

    (void)item;
    x = serverInfoDoneItem.x + serverInfoSlideX;
    y = serverInfoDoneItem.y;
    if (focus) {
        color = 0xc05900ff;
        style = 24;
    } else {
        color = 0x202020ff;
        style = 8;
    }
    UI2_DrawString(x, y, &fontFixed_100x140, color, style, "\x08\t\t\t\t\t\t\n");
    UI2_DrawString(x, y, &fontFixed_100x140, 0xc0c0c0ff, 8, "\x05\x06\x06\x06\x06\x06\x06\x07");
    UI2_DrawString(x, y + 2, &fontFixed_100x100, 0xc0c0c0ff, 8, "DONE");
}

static int ServerInfo_DoneKey(item_t *item, int key)
{
    switch (item->id) {
    case 100:
        if (key == 100) {
            ServerInfo_Close();
        }
        break;
    }
    return -1;
}

static void ServerInfo_Draw(void)
{
    float t;
    int left;
    int right;
    int y;
    int seconds;
    char *text;

    menuStack[serverInfoMenu.depth - 1]->draw();
    if (serverInfoSlideTime > 0) {
        t = (cls.realtime - serverInfoSlideTime) * 0.003f;
        if (t > 1.0f) {
            t = 1.0f;
            serverInfoSlideTime = 0;
        }
    } else if (serverInfoSlideTime < 0) {
        t = 1 - (cls.realtime + serverInfoSlideTime) * 0.003f;
        if (t < 0) {
            serverInfoSlideTime = 0;
            UI2_PopMenu(1, -1);
            return;
        }
    } else {
        t = 1.0f;
    }
    serverInfoSlideX = 595 - t * 595;
    UI2_DrawPopupFrame(serverInfoSlideX + 45, 112, 550, 255, "Internet");
    CG_DrawLagometer(serverInfoSlideX + 510, 310, 64, 64);
    left = serverInfoSlideX + 315;
    right = serverInfoSlideX + 325;
    y = 125;
    UI2_DrawString(serverInfoSlideX + 320, y, &fontFixed_100x100, 0x8888ffff, 8, "CONNECTED TO:");
    y += 20;
    UI2_DrawString(serverInfoSlideX + 320, y, &fontFixed_100x100, 0x707070ff, 520, serverInfoHostName);
    y += 20;
    UI2_DrawString(serverInfoSlideX + 320, y, &fontFixed_100x100, 0x707070ff, 8, va("%.24s", cls.servername));
    y += 30;
    UI2_DrawString(left, y, &fontFixed_100x100, 0x8888ffff, 4, "MAP:");
    UI2_DrawString(right, y, &fontFixed_100x100, 0x707070ff, 2, serverInfoMapName);
    y += 20;
    UI2_DrawString(left, y, &fontFixed_100x100, 0x8888ffff, 4, "GAME TYPE:");
    UI2_DrawString(right, y, &fontFixed_100x100, 0x707070ff, 2, gameTypeNames[serverInfoGameType]);
    y += 20;
    UI2_DrawString(left, y, &fontFixed_100x100, 0x8888ffff, 4, "MAX PLAYERS:");
    UI2_DrawString(right, y, &fontFixed_100x100, 0x707070ff, 2, va("%d", serverInfoMaxClients));
    y += 20;
    UI2_DrawString(left, y, &fontFixed_100x100, 0x8888ffff, 4, "FRAG LIMIT:");
    if (!serverInfoFragLimit) {
        text = "--";
    } else {
        text = va("%d", serverInfoFragLimit);
    }
    UI2_DrawString(right, y, &fontFixed_100x100, 0x707070ff, 2, text);
    y += 20;
    UI2_DrawString(left, y, &fontFixed_100x100, 0x8888ffff, 4, "TIME LIMIT:");
    if (!serverInfoTimeLimit) {
        text = "--";
    } else {
        text = va("%d", serverInfoTimeLimit);
    }
    UI2_DrawString(right, y, &fontFixed_100x100, 0x707070ff, 2, text);
    y += 20;
    UI2_DrawString(left, y, &fontFixed_100x100, 0x8888ffff, 4, "CAPTURE LIMIT:");
    if (!serverInfoCaptureLimit) {
        text = "--";
    } else {
        text = va("%d", serverInfoCaptureLimit);
    }
    UI2_DrawString(right, y, &fontFixed_100x100, 0x707070ff, 2, text);
    y += 20;
    seconds = NET_ConnectedSeconds();
    UI2_DrawString(left, y, &fontFixed_100x100, 0x8888ffff, 4, "TIME ONLINE:");
    UI2_DrawString(right, y, &fontFixed_100x100, 0x707070ff, 2, va("%2.2d:%2.2d:%2.2d", seconds / 3600,
        seconds / 60 % 60, seconds % 60));
    UI2_DrawMenu(&serverInfoMenu);
}

static int ServerInfo_Key(void *item, int key)
{
    if (serverInfoSlideTime) {
        return 0;
    }
    switch (key) {
    case 204:
        if (!cl_paused->integer) {
            break;
        }
        /* fall through */
    case 207:
    case 192:
    case 27:
        ServerInfo_Close();
        return 0;
    }
    return UI2_DefaultKey(&serverInfoMenu, item, key);
}

void ServerInfo_Open(void)
{
    char info[1024];

    ListMenu_Push(0);
    serverInfoSlideTime = cls.realtime;
    GetConfigString(0, info, sizeof(info));
    Q_CleanStrCopy(Info_ValueForKey(info, "mapname"), 9, serverInfoMapName);
    Q_strupr(serverInfoMapName);
    UI2_CopyVisibleChars(Info_ValueForKey(info, "sv_hostname"), 32, 25, serverInfoHostName);
    serverInfoGameType = Com_Clamp(0, 5, atoi(Info_ValueForKey(info, "g_gametype")));
    serverInfoMaxClients = Com_Clamp(0, 4, atoi(Info_ValueForKey(info, "sv_maxclients")));
    serverInfoTimeLimit = Com_Clamp(0, 999, atoi(Info_ValueForKey(info, "timelimit")));
    serverInfoFragLimit = Com_Clamp(0, 999, atoi(Info_ValueForKey(info, "fraglimit")));
    serverInfoCaptureLimit = Com_Clamp(0, 999, atoi(Info_ValueForKey(info, "capturelimit")));
    UI2_PushMenu(&serverInfoMenu, 0);
}
