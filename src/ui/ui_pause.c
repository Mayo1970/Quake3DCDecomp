/* ui_pause.c; the DC pause menu with the game over, vote, team and team orders lists. */
#ifdef __GNUC__
/* Host build only: the menu initializers omit trailing fields, which C sets to zero. */
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#endif
#define NULL ((void *)0)
#define strcpy _builtin_strcpy

typedef struct {
    char pad[32];
    int integer;
} cvar_t;

typedef struct {
    char *text;
    int disabled;
    int color;
} listitem_t;

typedef struct listmenu_s {
    char *title;
    int count;
    listitem_t *items;
    int (*callback)(struct listmenu_s *m);
    int unknown16;
    int cursor;
    int unknown24[2];
} listmenu_t;

typedef struct {
    int unknown0;
    int count;
    void **items;
    void (*frame)(void);
    void (*draw)(void);
    int (*key)(void *m, int key);
    void (*key2)(void *item, int key);
    int cursor;
    int unknown32[2];
    int depth;
} menu_t;

typedef struct {
    char pad0[48];
    int pm_type;
    char pad1[4];
    int flags;
    char pad2[244];
    int team;
} gclient_t;

typedef struct {
    char pad0[48];
    gclient_t *client;
} gentity_t;

typedef struct {
    char pad0[208];
    int clientNum;
    char pad1[344];
    int entityNum;
} snap_t;

typedef struct {
    char pad0[3256];
    snap_t *snap;
    int pad1;
} localClient_t;

typedef struct {
    char pad0[4];
    int localClient;
    int pausetime;
    char pad1[148];
    int realtime;
    char pad2[2084];
    int localServer;
    char pad3[0x9e790 - 2252];
    localClient_t lc[4];
} clientStatic_t;

typedef struct {
    char pad0[4];
    int gametype;
    char pad1[20];
    int maxclients;
    char pad2[0x32b4 - 32];
    gentity_t *entities[1];
} cgs_t;

extern cvar_t *cl_paused;
extern clientStatic_t cls;
extern cgs_t cgs;
extern int postgameAction;
extern int listMenuDepth;
extern int numLocalViews;
extern int menuStackDepth;
extern menu_t *menuStack[];

char *strcpy(char *d, const char *s);
void Cbuf_AddText(const char *text);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
char *va(char *format, ...);
void Cvar_Set(const char *name, const char *value);
int Cvar_VariableIntegerValue(const char *name);
char *Info_ValueForKey(const char *s, const char *key);
char *Q_CleanStrCopy(const char *in, int size, char *out);
int GetConfigString(int index, char *buf, int size);
int CL_IsLocalServer(void);
void CG_ScoresDown_f(void);
void CG_ResetScoreboard(gentity_t *ent);
void S_StopAllSounds(void);
void DC_StopVibration(int n);
void DC_StopCDTrack(void);
void DC_PauseCDTrack(void);
void DC_ResumeCDTrack(void);
void Cheats_Open(void);
void ServerInfo_Open(void);
void CenterDisplay_Open(void);
void ListMenu_Push(listmenu_t *m);
void ListMenu_Pop(void);
int ListMenu_IsActive(void);
void ListMenu_Draw(void);
void ListMenu_CloseAll(void);
int ListMenu_Key(void *m, int key);
void PlayerSettings_Open(int n);
void Controls_Open(int n);
void Fade_ComError(void);
void Fade_Start(int mode, void (*func)(void), int arg);
void SoundMenu_Open(void);
void UI2_PopMenu(int a, int b);
void UI2_PushMenu(menu_t *m, int a);

static int GameOver_Event(listmenu_t *m);
static int Setup_Event(listmenu_t *m);
static int Orders_Event(listmenu_t *m);
static int CTFOrders_Event(listmenu_t *m);
static int Target_Event(listmenu_t *m);
static int Vote_Event(listmenu_t *m);
static int Restart_Event(listmenu_t *m);
static int Exit_Event(listmenu_t *m);
static int Team_Event(listmenu_t *m);
static int Pause_Event(listmenu_t *m);
static void Pause_Draw(void);
static void Pause_Key(void *item, int key);

static listitem_t targetItems[4];
static char targetNames[4][12];

static listitem_t gameOverItems[] = {
    { "CONTINUE", 0, 0 },
    { "PLAY AGAIN", 0, 0 },
    { "EXIT GAME", 0, 0 }
};
static listmenu_t gameOverMenu = { "GAME OVER", 3, gameOverItems, GameOver_Event };

static listitem_t setupItems[] = {
    { "CONTROLS", 0, 0 },
    { "PLAYER", 0, 0 },
    { "DISPLAY", 0, 0 },
    { "SOUND", 0, 0 },
    { "INTERNET", 0, 0 },
    { "CHEATS!", 0, 0 }
};
static listmenu_t setupMenu = { "SETUP", 6, setupItems, Setup_Event };

static char *ctfOrders[] = {
    "I am the leader",
    "I stop being the leader",
    "%s report",
    "%s cover me",
    "%s roam",
    "%s camp here",
    "%s wait for me",
    "%s where are you?",
    "%s lead the way",
    "%s get enemy flag",
    "%s defend the base",
    "%s go to base"
};

static char *teamOrders[] = {
    "I am the leader",
    "I stop being the leader",
    "%s report",
    "%s cover me",
    "%s roam",
    "%s camp here",
    "%s wait for me",
    "%s where are you?",
    "%s lead the way"
};

static listitem_t ordersItems[] = {
    { "I AM LEADER", 0, 0 },
    { "NOT LEADER", 0, 0 },
    { "REPORT", 0, 0 },
    { "COVER ME", 0, 0 },
    { "ROAM", 0, 0 },
    { "CAMP HERE", 0, 0 },
    { "WAIT FOR ME", 0, 0 },
    { "LOCATION?", 0, 0 },
    { "LEAD ON", 0, 0 }
};
static listmenu_t ordersMenu = { NULL, 9, ordersItems, Orders_Event };

static listitem_t ctfOrdersItems[] = {
    { "I AM LEADER", 0, 0 },
    { "NOT LEADER", 0, 0 },
    { "REPORT", 0, 0 },
    { "COVER ME", 0, 0 },
    { "ROAM", 0, 0 },
    { "CAMP HERE", 0, 0 },
    { "WAIT FOR ME", 0, 0 },
    { "LOCATION?", 0, 0 },
    { "LEAD ON", 0, 0 },
    { "GET FLAG", 0, 0 },
    { "DEFEND BASE", 0, 0 },
    { "GO TO BASE", 0, 0 }
};
static listmenu_t ctfOrdersMenu = { NULL, 12, ctfOrdersItems, CTFOrders_Event };

static listmenu_t targetMenu = { "TEAM ORDERS", 0, targetItems, Target_Event };

static listitem_t yesNoItems[] = {
    { "NO", 0, 0 },
    { "YES", 0, 0 }
};
static listmenu_t voteMenu = { "VOTE", 2, yesNoItems, Vote_Event };
static listmenu_t restartMenu = { "RESTART?", 2, yesNoItems, Restart_Event };
static listmenu_t exitMenu = { "EXIT GAME?", 2, yesNoItems, Exit_Event };

static listitem_t teamItems[] = {
    { "JOIN RED", 0, 0xa02020ff },
    { "JOIN BLUE", 0, 0x2020c0ff },
    { "JOIN GAME", 0, 0 },
    { "SPECTATE", 0, 0 }
};
static listmenu_t teamMenu = { "TEAM", 4, teamItems, Team_Event };

static listitem_t pauseItems[] = {
    { "SETUP", 0, 0 },
    { "CHOOSE TEAM", 0, 0 },
    { "TEAM ORDERS", 0, 0 },
    { "RESTART", 0, 0 },
    { "EXIT GAME", 0, 0 }
};
static listmenu_t pauseMenu = { "PAUSED", 5, pauseItems, Pause_Event };

static menu_t pauseScreen = { 1, 0, NULL, NULL, Pause_Draw, ListMenu_Key, Pause_Key };

static void ShowOrders(void);
static void ShowCTFOrders(void);
static void ShowTargets(void);
static void ShowTeam(void);

static int GameOver_Event(listmenu_t *m)
{
    switch (m->cursor) {
    case 0:
        postgameAction = 1;
        ListMenu_CloseAll();
        break;
    case 1:
        postgameAction = 2;
        ListMenu_CloseAll();
        break;
    case 2:
        postgameAction = 3;
        ListMenu_CloseAll();
        break;
    }
    return 0;
}

static int Vote_Event(listmenu_t *m)
{
    switch (m->cursor) {
    case 0:
        Cbuf_AddText("vote n\n");
        ListMenu_Pop();
        break;
    case 1:
        Cbuf_AddText("vote y\n");
        ListMenu_Pop();
        break;
    }
    return 0;
}

static int Setup_Event(listmenu_t *m)
{
    int n;

    n = cls.localClient;
    switch (m->cursor) {
    case 0:
        Controls_Open(n);
        break;
    case 1:
        PlayerSettings_Open(n);
        break;
    case 2:
        CenterDisplay_Open();
        break;
    case 3:
        SoundMenu_Open();
        break;
    case 4:
        ServerInfo_Open();
        break;
    case 5:
        Cheats_Open();
        break;
    }
    return 0;
}

static int Restart_Event(listmenu_t *m)
{
    switch (m->cursor) {
    case 0:
        ListMenu_CloseAll();
        break;
    case 1:
        DC_StopCDTrack();
        if (CL_IsLocalServer()) {
            Cbuf_AddText("map_restart\n");
        }
        ListMenu_CloseAll();
        break;
    }
    return 0;
}

static int Exit_Event(listmenu_t *m)
{
    switch (m->cursor) {
    case 0:
        ListMenu_CloseAll();
        break;
    case 1:
        ListMenu_CloseAll();
        Fade_Start(3, Fade_ComError, 0);
        break;
    }
    return 0;
}

static int CTFOrders_Event(listmenu_t *m)
{
    int id;
    char message[128];

    switch (m->cursor) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        id = m->cursor;
        Com_sprintf(message, sizeof(message), ctfOrders[id], ctfOrdersMenu.title);
        Cbuf_AddText(va("cmd %d say_team \"%s\"\n", cls.localClient, message));
        ListMenu_CloseAll();
        break;
    }
    return 0;
}

static int Orders_Event(listmenu_t *m)
{
    int id;
    char message[128];

    switch (m->cursor) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        id = m->cursor;
        Com_sprintf(message, sizeof(message), teamOrders[id], ordersMenu.title);
        Cbuf_AddText(va("cmd %d say_team \"%s\"\n", cls.localClient, message));
        ListMenu_CloseAll();
        break;
    }
    return 0;
}

static int Target_Event(listmenu_t *m)
{
    switch (m->cursor) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        if (cgs.gametype == 4) {
            ShowCTFOrders();
        } else {
            ShowOrders();
        }
        break;
    }
    return 0;
}

static int Team_Event(listmenu_t *m)
{
    switch (m->cursor) {
    case 0:
        Cbuf_AddText(va("cmd %d team red\n", cls.localClient));
        ListMenu_CloseAll();
        break;
    case 1:
        Cbuf_AddText(va("cmd %d team blue\n", cls.localClient));
        ListMenu_CloseAll();
        break;
    case 2:
        Cbuf_AddText(va("cmd %d team free\n", cls.localClient));
        ListMenu_CloseAll();
        break;
    case 3:
        Cbuf_AddText(va("cmd %d team spectator\n", cls.localClient));
        ListMenu_CloseAll();
        break;
    }
    return 0;
}

static int Pause_Event(listmenu_t *m)
{
    switch (m->cursor) {
    case 0:
        ListMenu_Push(&setupMenu);
        break;
    case 1:
        ShowTeam();
        break;
    case 2:
        ShowTargets();
        break;
    case 3:
        ListMenu_Push(&restartMenu);
        break;
    case 4:
        ListMenu_Push(&exitMenu);
        break;
    }
    return 0;
}

static void Pause_Draw(void)
{
    if (pauseScreen.depth > 0) {
        menuStack[pauseScreen.depth - 1]->draw();
    }
    ListMenu_Draw();
    if (!ListMenu_IsActive() && pauseScreen.depth == menuStackDepth - 1) {
        UI2_PopMenu(1, -1);
    }
}

static void Pause_Key(void *item, int key)
{
    gentity_t *ent;

    (void)item;
    if (key != 200) {
        return;
    }
    if (!cl_paused->integer) {
        return;
    }
    ent = cgs.entities[cls.lc[cls.localClient].snap->entityNum];
    if (ent->client->pm_type == 5) {
        CG_ScoresDown_f();
    }
    Cvar_Set("cl_paused", "0");
    DC_ResumeCDTrack();
}

static void ShowOrders(void)
{
    ordersMenu.title = targetMenu.items[targetMenu.cursor].text;
    ListMenu_Push(&ordersMenu);
}

static void ShowCTFOrders(void)
{
    ctfOrdersMenu.title = targetMenu.items[targetMenu.cursor].text;
    ListMenu_Push(&ctfOrdersMenu);
}

static void ShowTargets(void)
{
    snap_t *snap;
    int playerTeam;
    int team;
    int n;
    int i;
    char info[1024];

    snap = cls.lc[cls.localClient].snap;
    strcpy(targetNames[0], "Everyone");
    n = 1;
    GetConfigString(0, info, sizeof(info));
    GetConfigString(snap->clientNum + 544, info, sizeof(info));
    playerTeam = *Info_ValueForKey(info, "t");
    for (i = 0; i < cgs.maxclients; i++) {
        GetConfigString(i + 544, info, sizeof(info));
        if (i == snap->clientNum) {
            continue;
        }
        team = *Info_ValueForKey(info, "t");
        if (team != playerTeam) {
            continue;
        }
        Q_CleanStrCopy(Info_ValueForKey(info, "n"), 12, targetNames[n]);
        n++;
    }
    for (i = 0; i < n; i++) {
        targetMenu.items[i].text = targetNames[i];
    }
    targetMenu.count = n;
    ListMenu_Push(&targetMenu);
}

static void ShowTeam(void)
{
    teamItems[0].disabled = cgs.gametype < 3;
    teamItems[1].disabled = cgs.gametype < 3;
    teamItems[2].disabled = cgs.gametype >= 3;
    ListMenu_Push(&teamMenu);
}

void Pause_OpenGameOver(void)
{
    ListMenu_Push(&gameOverMenu);
    UI2_PushMenu(&pauseScreen, 0);
}

void Pause_OpenVote(void)
{
    ListMenu_Push(&voteMenu);
    if (!cl_paused->integer) {
        UI2_PushMenu(&pauseScreen, 0);
    }
}

void Pause_Open(void)
{
    int i;
    gentity_t *ent;

    DC_PauseCDTrack();
    S_StopAllSounds();
    for (i = 0; i < 4; i++) {
        DC_StopVibration(i);
    }
    Cvar_Set("cl_paused", "1");
    ent = cgs.entities[cls.lc[cls.localClient].snap->entityNum];
    CG_ResetScoreboard(ent);
    cls.pausetime = cls.realtime;
    listMenuDepth = 0;
    ListMenu_Push(&pauseMenu);
    pauseItems[1].disabled = cgs.gametype == 1 || cgs.gametype == 2;
    pauseItems[2].disabled = cgs.gametype < 3 || (ent->client->flags & 4096) || numLocalViews > 1
        || ent->client->team == 3;
    i = Cvar_VariableIntegerValue("sv_running");
    pauseItems[3].disabled = !i;
    setupItems[4].disabled = cls.localServer;
    setupItems[5].disabled = !cls.localServer;
    UI2_PushMenu(&pauseScreen, 0);
}
