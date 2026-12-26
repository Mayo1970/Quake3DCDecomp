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
    int f19c3c;
    int f19c40;
    char pad4[0x1a0b8 - 0x19c44];
    int f1a0b8;
    int pad5;
    int f1a0c0;
    int pad6;
    int f1a0c8;
    char pad7[0x1a2b0 - 0x1a0cc];
    int f1a2b0;
    char pad8[0x1a6cc - 0x1a2b4];
    int centerPrintTime;
    void *centerPrintFont;
    int centerPrintCharWidth;
    char centerPrint[0x1a718 - 0x1a6d8];
    int f1a718;
    int f1a71c;
    unsigned int f1a720;
    unsigned int f1a724;
    int f1a728;
    int f1a72c;
    int pad9;
    int f1a734;
    int pad10;
    int f1a73c;
    int f1a740;
    int f1a744;
    char pad11[0x1a754 - 0x1a748];
    int warmup;
    int warmupCount;
    int f1a75c;
    int pad12;
    int f1a764;
    int f1a768;
    int f1a76c;
    int pad13;
    int f1a774;
    float f1a778;
    char pad14[0x1a794 - 0x1a77c];
    int f1a794;
    char pad15[0x1a7a0 - 0x1a798];
    int f1a7a0;
    float f1a7a4;
} cg_t;

typedef struct {
    int f0;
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
    int f8f0;
    char pad1[0x9e78c - 0x8f4];
    int f9e78c;
    localClient_t local[MAX_SPLIT];
} clientStatic_t;

extern cg_t *g_client;
extern cgs_t g_8c17d7a0;
extern scores_t g_8c228d64;
extern clientStatic_t g_8c232be0;
extern int g_8c2d136c;
extern char g_8c10d2a8[];

int atoi(const char *s);
int strcmp(const char *a, const char *b);
char *strcpy(char *d, const char *s);
char *GetArg(int n);
char *Info_ValueForKey(const char *s, const char *key);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
void Com_Printf(const char *fmt, ...);
void Q_strncpyz(char *dest, const char *src, int destsize);
const char *fn_8c040c34(int index);
void fn_8c040c68(void);
void fn_8c046634(cg_t *cg);
void fn_8c046740(cg_t *cg);
void fn_8c050a88(sfxHandle_t sfx, int channel);
void fn_8c0aea14(int a, int b);
qhandle_t RE_RegisterModel(const char *name, int flags);
sfxHandle_t fn_8c0507cc(const char *sample);
void CG_NewClientInfo(int clientNum);
void CG_InitLocalEntities(void);
void CG_InitMarkPolys(void);
void fn_8c038ae4(const char *str);
int fn_8c04bb02(int localNum, int serverCommandNumber);

static void CG_ParseScores(void)
{
    int i, j, powerups;
    score_t *score;

    g_8c228d64.numScores = atoi(GetArg(1));
    if (g_8c228d64.numScores > MAX_CLIENTS) {
        g_8c228d64.numScores = MAX_CLIENTS;
    }

    g_8c228d64.teamScores[0] = atoi(GetArg(2));
    g_8c228d64.teamScores[1] = atoi(GetArg(3));

    score = g_8c228d64.scores;
    j = 4;
    for (i = 0; i < g_8c228d64.numScores; i++, j += 6, score++) {
        score->client = atoi(GetArg(j));
        if (score->client < 0 || score->client >= MAX_CLIENTS) {
            score->client = 0;
        }
        score->score = atoi(GetArg(j + 1));
        score->ping = atoi(GetArg(j + 2));
        score->time = atoi(GetArg(j + 3));
        score->scoreFlags = atoi(GetArg(j + 4));
        powerups = atoi(GetArg(j + 5));

        g_8c17d7a0.clientinfo[score->client].score = score->score;
        g_8c17d7a0.clientinfo[score->client].powerups = powerups;
    }

    fn_8c046634(g_client);
}

void CG_ParseServerinfo(void)
{
    const char *info;
    char *mapname;

    info = fn_8c040c34(CS_SERVERINFO);
    g_8c17d7a0.gametype = atoi(Info_ValueForKey(info, "g_gametype"));
    g_8c17d7a0.dmflags = atoi(Info_ValueForKey(info, "dmflags"));
    g_8c17d7a0.teamflags = atoi(Info_ValueForKey(info, "teamflags"));
    g_8c17d7a0.fraglimit = atoi(Info_ValueForKey(info, "fraglimit"));
    g_8c17d7a0.capturelimit = atoi(Info_ValueForKey(info, "capturelimit"));
    g_8c17d7a0.timelimit = atoi(Info_ValueForKey(info, "timelimit"));
    g_8c17d7a0.maxclients = atoi(Info_ValueForKey(info, "sv_maxclients"));
    mapname = Info_ValueForKey(info, "mapname");
    Com_sprintf(g_8c17d7a0.mapname, sizeof(g_8c17d7a0.mapname), "maps/%s.bsp", mapname);
}

static void CG_ParseWarmup(void)
{
    const char *info;
    int warmup;

    info = fn_8c040c34(CS_WARMUP);

    warmup = atoi(info);
    g_client->warmupCount = -1;

    if (warmup == 0 && g_client->warmup) {

    } else if (warmup > 0 && g_client->warmup <= 0) {
        fn_8c050a88(g_8c17d7a0.countPrepareSound, CHAN_ANNOUNCER);
        g_client->f1a75c = g_client->time;
    }

    g_client->warmup = warmup;

    if (warmup == 0 && g_8c17d7a0.gametype == GT_TOURNAMENT) {
        fn_8c050a88(g_8c17d7a0.countFightSound, CHAN_ANNOUNCER);
        strcpy(g_client->centerPrint, "FIGHT!");
        g_client->centerPrintTime = g_client->time + 1000;
        g_client->centerPrintCharWidth = 120;
        g_client->centerPrintFont = g_8c10d2a8;
        g_client->f1a718 = 1;
        g_client->f1a71c = 1;
        g_client->f1a720 = 0xd0d000ff;
        g_client->f1a724 = 0xff000000;
    }
}

static void CG_ConfigStringModified(void)
{
    const char *str;
    int num;

    num = atoi(GetArg(1));

    str = fn_8c040c34(num);

    if (num == CS_MUSIC) {
        fn_8c040c68();
    } else if (num == CS_SERVERINFO) {
        CG_ParseServerinfo();
    } else if (num == CS_SCORES1) {
        g_8c17d7a0.scores1 = atoi(str);
    } else if (num == CS_SCORES2) {
        g_8c17d7a0.scores2 = atoi(str);
    } else if (num == CS_WARMUP) {
        CG_ParseWarmup();
    } else if (num == CS_LEVEL_START_TIME) {
        g_8c17d7a0.levelStartTime = atoi(str);
    } else if (num == CS_VOTE_TIME) {
        g_8c17d7a0.voteTime = atoi(str);
        g_8c17d7a0.voteModified = qtrue;
        if (g_8c17d7a0.voteTime) {
            fn_8c0aea14(10, 1);
        }
    } else if (num == CS_VOTE_YES) {
        g_8c17d7a0.voteYes = atoi(str);
        g_8c17d7a0.voteModified = qtrue;
    } else if (num == CS_VOTE_NO) {
        g_8c17d7a0.voteNo = atoi(str);
        g_8c17d7a0.voteModified = qtrue;
    } else if (num == CS_VOTE_STRING) {
        Q_strncpyz(g_8c17d7a0.voteString, str, sizeof(g_8c17d7a0.voteString));
    } else if (num == CS_INTERMISSION) {
        g_client->intermissionStarted = atoi(str);
    } else if (num >= CS_MODELS && num < CS_MODELS + MAX_MODELS && g_8c17d7a0.f0) {
        g_8c17d7a0.gameModels[num - CS_MODELS] = RE_RegisterModel(str, 2);
    } else if (num >= CS_SOUNDS && num < CS_SOUNDS + MAX_MODELS) {
        if (str[0] != '*' && g_8c17d7a0.f0) {
            g_8c17d7a0.gameSounds[num - CS_SOUNDS] = fn_8c0507cc(str);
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

    g_client->f19c40 = 0;
    g_client->f19c3c = 0;
    g_client->intermissionStarted = qfalse;
    g_client->centerPrintTime = 0;
    g_client->f1a0b8 = 0;
    g_client->f1a0c0 = 0;
    g_client->f1a0c8 = 0;
    g_client->f1a2b0 = 0;
    g_client->f1a728 = 0;
    g_client->f1a72c = 0;
    g_client->f1a734 = 0;
    g_client->f1a73c = 0;
    g_client->f1a740 = 0;
    g_client->f1a744 = 0;
    g_client->f1a764 = 0;
    g_client->f1a768 = 0;
    g_client->f1a76c = 0;
    g_client->f1a774 = 0;
    g_client->f1a778 = 0;
    g_client->f1a794 = 0;
    g_client->f1a7a0 = 0;
    g_client->f1a7a4 = 0;
    fn_8c046740(g_client);

    count = 0;
    for (i = 0; i < MAX_SPLIT; i++) {
        if (g_8c232be0.local[i].state == CA_ACTIVE && *g_8c232be0.local[i].ptr == g_8c232be0.f8f0) {
            count++;
        }
    }
    if (count >= g_8c232be0.f9e78c) {
        fn_8c040c68();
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
        fn_8c038ae4(GetArg(1));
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
        if (g_8c2d136c == 1) {
            fn_8c050a88(g_8c17d7a0.talkSound, CHAN_LOCAL_SOUND);
            Com_Printf("%s\n", GetArg(1));
        }
        return;
    }

    if (!strcmp(cmd, "tchat")) {
        if (g_8c2d136c == 1) {
            fn_8c050a88(g_8c17d7a0.talkSound, CHAN_LOCAL_SOUND);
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
        if (fn_8c04bb02(g_client->localNum, ++g_client->serverCommandSequence)) {
            CG_ServerCommand();
        }
    }
}
