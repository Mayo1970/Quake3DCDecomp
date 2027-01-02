/* cg_servercmds.c; the 1.17 server commands without team info or the deferred loads; team chat is handled like chat. */
#define NULL ((void *)0)
#define qfalse 0
#define qtrue 1
#define MAX_CLIENTS 4
#define MAX_SPLIT 4
#define CA_ACTIVE 9
#define CS_SERVERINFO 0
#define CS_MUSIC 2
#define CS_WARMUP 5
#define CS_SCORES1 6
#define CS_SCORES2 7
#define CS_VOTE_TIME 8
#define CS_VOTE_STRING 9
#define CS_VOTE_YES 10
#define CS_VOTE_NO 11
#define CS_LEVEL_START_TIME 13
#define CS_INTERMISSION 14
#define CS_MODELS 32
#define CS_SOUNDS 288
#define CS_PLAYERS 544
#define MAX_MODELS 256
#define GT_TOURNAMENT 1
#define CHAN_LOCAL_SOUND 6
#define CHAN_ANNOUNCER 7
#define strcmp _builtin_strcmp
#define strcpy _builtin_strcpy

typedef int qboolean;
typedef int sfxHandle_t;
typedef int qhandle_t;

typedef struct {
    int client;
    int score;
    int ping;
    int time;
    int scoreFlags;
    int pad0;
} score_t;

typedef struct {
    int pad0;
    int numScores;
    int teamScores[2];
    score_t scores[MAX_CLIENTS];
} scores_t;

typedef struct {
    char pad0[88];
    int score;
    char pad1[120 - 92];
    int powerups;
    char pad2[0x364 - 124];
} clientInfo_t;

typedef struct {
    int serverCommandSequence;
    char pad0[12 - 4];
    int localNum;
    char pad1[36 - 16];
    int intermissionStarted;
    char pad2[0x19c30 - 40];
    int time;
    char pad3[0x19c3c - 0x19c34];
    int timelimitWarnings;
    int fraglimitWarnings;
    char pad4[0x1a0b8 - 0x19c44];
    int stepTime;
    int pad5;
    int duckTime;
    int pad6;
    int landTime;
    char pad7[0x1a2b0 - 0x1a0cc];
    int zoomTime;
    char pad8[0x1a6cc - 0x1a2b4];
    int centerPrintTime;
    void *centerPrintFont;
    int centerPrintCharWidth;
    char centerPrint[0x1a718 - 0x1a6d8];
    int centerPrintLines;
    int centerPrintFlags;
    unsigned int centerPrintColor;
    unsigned int centerPrintColor2;
    int lowAmmoWarning;
    int f1a72c;
    int pad9;
    int crosshairClientTime;
    int pad10;
    int powerupTime;
    int attackerTime;
    int rewardTime;
    char pad11[0x1a754 - 0x1a748];
    int warmup;
    int warmupCount;
    int warmupStartTime;
    int pad12;
    int itemPickupTime;
    int itemPickupBlendTime;
    int weaponSelectTime;
    int pad13;
    int weaponAnimationTime;
    float damageTime;
    char pad14[0x1a794 - 0x1a77c];
    int headEndTime;
    char pad15[0x1a7a0 - 0x1a798];
    int headStartTime;
    float v_dmg_time;
} cg_t;

typedef struct {
    int loading;
    int gametype;
    int dmflags;
    int teamflags;
    int fraglimit;
    int capturelimit;
    int timelimit;
    int maxclients;
    char mapname[64];
    int voteTime;
    int voteYes;
    int voteNo;
    qboolean voteModified;
    char voteString[256];
    int levelStartTime;
    int scores1;
    int scores2;
    int pad0;
    qhandle_t gameModels[MAX_MODELS];
    sfxHandle_t gameSounds[MAX_MODELS];
    char pad1[0x1984 - 0x980];
    clientInfo_t clientinfo[MAX_CLIENTS];
    char pad2[0x34a8 - 0x1984 - 4 * 0x364];
    sfxHandle_t talkSound;
    char pad3[0x3520 - 0x34ac];
    sfxHandle_t countFightSound;
    sfxHandle_t countPrepareSound;
} cgs_t;

typedef struct {
    int **pad0;
    int state;
    char pad1[0xcb8 - 8];
    int *ptr;
    int pad2;
} localClient_t;

typedef struct {
    char pad0[0x8f0];
    int serverId;
    char pad1[0x9e78c - 0x8f4];
    int splitscreen;
    localClient_t local[MAX_SPLIT];
} clientStatic_t;

extern cg_t *g_client;
extern cgs_t cgs;
extern scores_t cgScoreboard;
extern clientStatic_t cls;
extern int numLocalViews;
extern char fontProp_200x200[];

int atoi(const char *s);
int strcmp(const char *a, const char *b);
char *strcpy(char *d, const char *s);
char *GetArg(int n);
char *Info_ValueForKey(const char *s, const char *key);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
void Com_Printf(const char *fmt, ...);
void Q_strncpyz(char *dest, const char *src, int destsize);
const char *CG_ConfigString(int index);
void CG_StartMusic(void);
void CG_ShowScoreboard(cg_t *cg);
void CG_ResetScoreboard(cg_t *cg);
void S_StartLocalSound(sfxHandle_t sfx, int channel);
void UI_SetActiveMenu(int a, int b);
qhandle_t RE_RegisterModel(const char *name, int flags);
sfxHandle_t S_RegisterSound(const char *sample);
void CG_NewClientInfo(int clientNum);
void CG_InitLocalEntities(void);
void CG_InitMarkPolys(void);
void CG_CenterPrint(const char *str);
int CL_GetServerCommand(int localNum, int serverCommandNumber);

static void CG_ParseScores(void)
{
    int i, j, powerups;
    score_t *score;

    cgScoreboard.numScores = atoi(GetArg(1));
    if (cgScoreboard.numScores > MAX_CLIENTS) {
        cgScoreboard.numScores = MAX_CLIENTS;
    }

    cgScoreboard.teamScores[0] = atoi(GetArg(2));
    cgScoreboard.teamScores[1] = atoi(GetArg(3));

    score = cgScoreboard.scores;
    j = 4;
    for (i = 0; i < cgScoreboard.numScores; i++, j += 6, score++) {
        score->client = atoi(GetArg(j));
        if (score->client < 0 || score->client >= MAX_CLIENTS) {
            score->client = 0;
        }
        score->score = atoi(GetArg(j + 1));
        score->ping = atoi(GetArg(j + 2));
        score->time = atoi(GetArg(j + 3));
        score->scoreFlags = atoi(GetArg(j + 4));
        powerups = atoi(GetArg(j + 5));

        cgs.clientinfo[score->client].score = score->score;
        cgs.clientinfo[score->client].powerups = powerups;
    }

    CG_ShowScoreboard(g_client);
}

void CG_ParseServerinfo(void)
{
    const char *info;
    char *mapname;

    info = CG_ConfigString(CS_SERVERINFO);
    cgs.gametype = atoi(Info_ValueForKey(info, "g_gametype"));
    cgs.dmflags = atoi(Info_ValueForKey(info, "dmflags"));
    cgs.teamflags = atoi(Info_ValueForKey(info, "teamflags"));
    cgs.fraglimit = atoi(Info_ValueForKey(info, "fraglimit"));
    cgs.capturelimit = atoi(Info_ValueForKey(info, "capturelimit"));
    cgs.timelimit = atoi(Info_ValueForKey(info, "timelimit"));
    cgs.maxclients = atoi(Info_ValueForKey(info, "sv_maxclients"));
    mapname = Info_ValueForKey(info, "mapname");
    Com_sprintf(cgs.mapname, sizeof(cgs.mapname), "maps/%s.bsp", mapname);
}

static void CG_ParseWarmup(void)
{
    const char *info;
    int warmup;

    info = CG_ConfigString(CS_WARMUP);

    warmup = atoi(info);
    g_client->warmupCount = -1;

    if (warmup == 0 && g_client->warmup) {

    } else if (warmup > 0 && g_client->warmup <= 0) {
        S_StartLocalSound(cgs.countPrepareSound, CHAN_ANNOUNCER);
        g_client->warmupStartTime = g_client->time;
    }

    g_client->warmup = warmup;

    if (warmup == 0 && cgs.gametype == GT_TOURNAMENT) {
        S_StartLocalSound(cgs.countFightSound, CHAN_ANNOUNCER);
        strcpy(g_client->centerPrint, "FIGHT!");
        g_client->centerPrintTime = g_client->time + 1000;
        g_client->centerPrintCharWidth = 120;
        g_client->centerPrintFont = fontProp_200x200;
        g_client->centerPrintLines = 1;
        g_client->centerPrintFlags = 1;
        g_client->centerPrintColor = 0xd0d000ff;
        g_client->centerPrintColor2 = 0xff000000;
    }
}

static void CG_ConfigStringModified(void)
{
    const char *str;
    int num;

    num = atoi(GetArg(1));

    str = CG_ConfigString(num);

    if (num == CS_MUSIC) {
        CG_StartMusic();
    } else if (num == CS_SERVERINFO) {
        CG_ParseServerinfo();
    } else if (num == CS_SCORES1) {
        cgs.scores1 = atoi(str);
    } else if (num == CS_SCORES2) {
        cgs.scores2 = atoi(str);
    } else if (num == CS_WARMUP) {
        CG_ParseWarmup();
    } else if (num == CS_LEVEL_START_TIME) {
        cgs.levelStartTime = atoi(str);
    } else if (num == CS_VOTE_TIME) {
        cgs.voteTime = atoi(str);
        cgs.voteModified = qtrue;
        if (cgs.voteTime) {
            UI_SetActiveMenu(10, 1);
        }
    } else if (num == CS_VOTE_YES) {
        cgs.voteYes = atoi(str);
        cgs.voteModified = qtrue;
    } else if (num == CS_VOTE_NO) {
        cgs.voteNo = atoi(str);
        cgs.voteModified = qtrue;
    } else if (num == CS_VOTE_STRING) {
        Q_strncpyz(cgs.voteString, str, sizeof(cgs.voteString));
    } else if (num == CS_INTERMISSION) {
        g_client->intermissionStarted = atoi(str);
    } else if (num >= CS_MODELS && num < CS_MODELS + MAX_MODELS && cgs.loading) {
        cgs.gameModels[num - CS_MODELS] = RE_RegisterModel(str, 2);
    } else if (num >= CS_SOUNDS && num < CS_SOUNDS + MAX_MODELS) {
        if (str[0] != '*' && cgs.loading) {
            cgs.gameSounds[num - CS_SOUNDS] = S_RegisterSound(str);
        }
    } else if (num >= CS_PLAYERS && num < CS_PLAYERS + MAX_CLIENTS) {
        CG_NewClientInfo(num - CS_PLAYERS);
    }
}

static void CG_MapRestart(void)
{
    int i, count;

    CG_InitLocalEntities();
    CG_InitMarkPolys();

    g_client->fraglimitWarnings = 0;
    g_client->timelimitWarnings = 0;
    g_client->intermissionStarted = qfalse;
    g_client->centerPrintTime = 0;
    g_client->stepTime = 0;
    g_client->duckTime = 0;
    g_client->landTime = 0;
    g_client->zoomTime = 0;
    g_client->lowAmmoWarning = 0;
    g_client->f1a72c = 0;
    g_client->crosshairClientTime = 0;
    g_client->powerupTime = 0;
    g_client->attackerTime = 0;
    g_client->rewardTime = 0;
    g_client->itemPickupTime = 0;
    g_client->itemPickupBlendTime = 0;
    g_client->weaponSelectTime = 0;
    g_client->weaponAnimationTime = 0;
    g_client->damageTime = 0;
    g_client->headEndTime = 0;
    g_client->headStartTime = 0;
    g_client->v_dmg_time = 0;
    CG_ResetScoreboard(g_client);

    count = 0;
    for (i = 0; i < MAX_SPLIT; i++) {
        if (cls.local[i].state == CA_ACTIVE && *cls.local[i].ptr == cls.serverId) {
            count++;
        }
    }
    if (count >= cls.splitscreen) {
        CG_StartMusic();
    }
}

static void CG_ServerCommand(void)
{
    const char *cmd;

    cmd = GetArg(0);

    if (!cmd[0]) {
        return;
    }

    if (!strcmp(cmd, "cp")) {
        CG_CenterPrint(GetArg(1));
        return;
    }

    if (!strcmp(cmd, "cs")) {
        CG_ConfigStringModified();
        return;
    }

    if (!strcmp(cmd, "print")) {
        Com_Printf("%s", GetArg(1));
        return;
    }

    if (!strcmp(cmd, "chat")) {
        if (numLocalViews == 1) {
            S_StartLocalSound(cgs.talkSound, CHAN_LOCAL_SOUND);
            Com_Printf("%s\n", GetArg(1));
        }
        return;
    }

    if (!strcmp(cmd, "tchat")) {
        if (numLocalViews == 1) {
            S_StartLocalSound(cgs.talkSound, CHAN_LOCAL_SOUND);
            Com_Printf("%s\n", GetArg(1));
        }
        return;
    }

    if (!strcmp(cmd, "scores")) {
        CG_ParseScores();
        return;
    }

    if (!strcmp(cmd, "map_restart")) {
        CG_MapRestart();
        return;
    }
}

void CG_ExecuteNewServerCommands(int latestSequence)
{
    while (g_client->serverCommandSequence < latestSequence) {
        if (CL_GetServerCommand(g_client->localNum, ++g_client->serverCommandSequence)) {
            CG_ServerCommand();
        }
    }
}
