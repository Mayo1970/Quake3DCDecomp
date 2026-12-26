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
    int unknown48;
    char pad1[4];
    int flags;
    char pad2[244];
    int unknown304;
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
    int online;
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
extern clientStatic_t g_8c232be0;
extern cgs_t g_8c17d7a0;
extern int g_8c51ef5c;
extern int g_8c51f0ec;
extern int g_8c2d136c;
extern int g_8c525b6c;
extern menu_t *g_8c525b44[];

char *strcpy(char *d, const char *s);
void Cbuf_AddText(const char *text);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
char *va(char *format, ...);
void Cvar_Set(const char *name, const char *value);
int Cvar_VariableIntegerValue(const char *name);
char *Info_ValueForKey(const char *s, const char *key);
char *fn_8c06bdd4(const char *in, int size, char *out);
int fn_8c04b69c(int index, char *buf, int size);
int fn_8c04c298(void);
void fn_8c0466a4(void);
void fn_8c046740(gentity_t *ent);
void fn_8c050b08(void);
void fn_8c05328c(int n);
void fn_8c053f16(void);
void fn_8c053f50(void);
void fn_8c053f72(void);
void fn_8c099b14(void);
void fn_8c09a114(void);
void fn_8c09fd20(void);
void fn_8c0a0202(listmenu_t *m);
void fn_8c0a029a(void);
int fn_8c0a0810(void);
void fn_8c0a0832(void);
void fn_8c0a0348(void);
int fn_8c0a0852(void *m, int key);
void fn_8c0a6860(int n);
void fn_8c0a84e8(int n);
void fn_8c0a858c(void);
void fn_8c0a8732(int mode, void (*func)(void), int arg);
void fn_8c0a9588(void);
void fn_8c0ae69c(int a, int b);
void fn_8c0ae7a0(menu_t *m, int a);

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

static menu_t pauseScreen = { 1, 0, NULL, NULL, Pause_Draw, fn_8c0a0852, Pause_Key };

static void ShowOrders(void);
static void ShowCTFOrders(void);
static void ShowTargets(void);
static void ShowTeam(void);

static int GameOver_Event(listmenu_t *m)
{
    switch (m->cursor) {
    case 0:
        g_8c51ef5c = 1;
        fn_8c0a0348();
        break;
    case 1:
        g_8c51ef5c = 2;
        fn_8c0a0348();
        break;
    case 2:
        g_8c51ef5c = 3;
        fn_8c0a0348();
        break;
    }
    return 0;
}

static int Vote_Event(listmenu_t *m)
{
    switch (m->cursor) {
    case 0:
        Cbuf_AddText("vote n\n");
        fn_8c0a029a();
        break;
    case 1:
        Cbuf_AddText("vote y\n");
        fn_8c0a029a();
        break;
    }
    return 0;
}

static int Setup_Event(listmenu_t *m)
{
    int n;

    n = g_8c232be0.localClient;
    switch (m->cursor) {
    case 0:
        fn_8c0a84e8(n);
        break;
    case 1:
        fn_8c0a6860(n);
        break;
    case 2:
        fn_8c09fd20();
        break;
    case 3:
        fn_8c0a9588();
        break;
    case 4:
        fn_8c09a114();
        break;
    case 5:
        fn_8c099b14();
        break;
    }
    return 0;
}

static int Restart_Event(listmenu_t *m)
{
    switch (m->cursor) {
    case 0:
        fn_8c0a0348();
        break;
    case 1:
        fn_8c053f16();
        if (fn_8c04c298()) {
            Cbuf_AddText("map_restart\n");
        }
        fn_8c0a0348();
        break;
    }
    return 0;
}

static int Exit_Event(listmenu_t *m)
{
    switch (m->cursor) {
    case 0:
        fn_8c0a0348();
        break;
    case 1:
        fn_8c0a0348();
        fn_8c0a8732(3, fn_8c0a858c, 0);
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
        Cbuf_AddText(va("cmd %d say_team \"%s\"\n", g_8c232be0.localClient, message));
        fn_8c0a0348();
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
        Cbuf_AddText(va("cmd %d say_team \"%s\"\n", g_8c232be0.localClient, message));
        fn_8c0a0348();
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
        if (g_8c17d7a0.gametype == 4) {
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
        Cbuf_AddText(va("cmd %d team red\n", g_8c232be0.localClient));
        fn_8c0a0348();
        break;
    case 1:
        Cbuf_AddText(va("cmd %d team blue\n", g_8c232be0.localClient));
        fn_8c0a0348();
        break;
    case 2:
        Cbuf_AddText(va("cmd %d team free\n", g_8c232be0.localClient));
        fn_8c0a0348();
        break;
    case 3:
        Cbuf_AddText(va("cmd %d team spectator\n", g_8c232be0.localClient));
        fn_8c0a0348();
        break;
    }
    return 0;
}

static int Pause_Event(listmenu_t *m)
{
    switch (m->cursor) {
    case 0:
        fn_8c0a0202(&setupMenu);
        break;
    case 1:
        ShowTeam();
        break;
    case 2:
        ShowTargets();
        break;
    case 3:
        fn_8c0a0202(&restartMenu);
        break;
    case 4:
        fn_8c0a0202(&exitMenu);
        break;
    }
    return 0;
}

static void Pause_Draw(void)
{
    if (pauseScreen.depth > 0) {
        g_8c525b44[pauseScreen.depth - 1]->draw();
    }
    fn_8c0a0832();
    if (!fn_8c0a0810() && pauseScreen.depth == g_8c525b6c - 1) {
        fn_8c0ae69c(1, -1);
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
    ent = g_8c17d7a0.entities[g_8c232be0.lc[g_8c232be0.localClient].snap->entityNum];
    if (ent->client->unknown48 == 5) {
        fn_8c0466a4();
    }
    Cvar_Set("cl_paused", "0");
    fn_8c053f72();
}

static void ShowOrders(void)
{
    ordersMenu.title = targetMenu.items[targetMenu.cursor].text;
    fn_8c0a0202(&ordersMenu);
}

static void ShowCTFOrders(void)
{
    ctfOrdersMenu.title = targetMenu.items[targetMenu.cursor].text;
    fn_8c0a0202(&ctfOrdersMenu);
}

static void ShowTargets(void)
{
    snap_t *snap;
    int playerTeam;
    int team;
    int n;
    int i;
    char info[1024];

    snap = g_8c232be0.lc[g_8c232be0.localClient].snap;
    strcpy(targetNames[0], "Everyone");
    n = 1;
    fn_8c04b69c(0, info, sizeof(info));
    fn_8c04b69c(snap->clientNum + 544, info, sizeof(info));
    playerTeam = *Info_ValueForKey(info, "t");
    for (i = 0; i < g_8c17d7a0.maxclients; i++) {
        fn_8c04b69c(i + 544, info, sizeof(info));
        if (i == snap->clientNum) {
            continue;
        }
        team = *Info_ValueForKey(info, "t");
        if (team != playerTeam) {
            continue;
        }
        fn_8c06bdd4(Info_ValueForKey(info, "n"), 12, targetNames[n]);
        n++;
    }
    for (i = 0; i < n; i++) {
        targetMenu.items[i].text = targetNames[i];
    }
    targetMenu.count = n;
    fn_8c0a0202(&targetMenu);
}

static void ShowTeam(void)
{
    teamItems[0].disabled = g_8c17d7a0.gametype < 3;
    teamItems[1].disabled = g_8c17d7a0.gametype < 3;
    teamItems[2].disabled = g_8c17d7a0.gametype >= 3;
    fn_8c0a0202(&teamMenu);
}

void fn_8c0a8e00(void)
{
    fn_8c0a0202(&gameOverMenu);
    fn_8c0ae7a0(&pauseScreen, 0);
}

void fn_8c0a8e14(void)
{
    fn_8c0a0202(&voteMenu);
    if (!cl_paused->integer) {
        fn_8c0ae7a0(&pauseScreen, 0);
    }
}

void fn_8c0a8e78(void)
{
    int i;
    gentity_t *ent;

    fn_8c053f50();
    fn_8c050b08();
    for (i = 0; i < 4; i++) {
        fn_8c05328c(i);
    }
    Cvar_Set("cl_paused", "1");
    ent = g_8c17d7a0.entities[g_8c232be0.lc[g_8c232be0.localClient].snap->entityNum];
    fn_8c046740(ent);
    g_8c232be0.pausetime = g_8c232be0.realtime;
    g_8c51f0ec = 0;
    fn_8c0a0202(&pauseMenu);
    pauseItems[1].disabled = g_8c17d7a0.gametype == 1 || g_8c17d7a0.gametype == 2;
    pauseItems[2].disabled = g_8c17d7a0.gametype < 3 || (ent->client->flags & 4096) || g_8c2d136c > 1 || ent->client->unknown304 == 3;
    i = Cvar_VariableIntegerValue("sv_running");
    pauseItems[3].disabled = !i;
    setupItems[4].disabled = g_8c232be0.online;
    setupItems[5].disabled = !g_8c232be0.online;
    fn_8c0ae7a0(&pauseScreen, 0);
}
