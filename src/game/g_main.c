/* g_main.c; the DC build keeps cvar pointers, has no log file and no bot interbreeding. */
#define strcmp _builtin_strcmp
#define NULL ((void *)0)
#define MAX_CLIENTS 4
#define MAX_GENTITIES 1024
#define MAX_STRING_CHARS 1024
#define MAX_SPAWN_VARS 64
#define MAX_SPAWN_VARS_CHARS 2048
#define SVF_BOT 0x00000008
#define FL_TEAMSLAVE 0x00000400
#define CON_DISCONNECTED 0
#define CON_CONNECTING 1
#define CON_CONNECTED 2
#define TEAM_FREE 0
#define TEAM_RED 1
#define TEAM_BLUE 2
#define TEAM_SPECTATOR 3
#define SPECTATOR_FOLLOW 2
#define SPECTATOR_SCOREBOARD 3
#define GT_TOURNAMENT 1
#define GT_SINGLE_PLAYER 2
#define GT_TEAM 3
#define GT_CTF 4
#define ET_GENERAL 0
#define ET_ITEM 2
#define ET_MISSILE 3
#define ET_MOVER 4
#define PM_INTERMISSION 5
#define STAT_CLIENTS_READY 5
#define PERS_SCORE 0
#define PERS_RANK 2
#define PERS_KILLED 8
#define PERS_IMPRESSIVE_COUNT 9
#define PERS_EXCELLENT_COUNT 10
#define PERS_GAUNTLET_FRAG_COUNT 11
#define PERS_ACCURACY_SHOTS 12
#define PERS_ACCURACY_HITS 13
#define RANK_TIED_FLAG 0x4000
#define SCORE_NOT_PRESENT -9999
#define CS_SCORES1 6
#define CS_SCORES2 7
#define CS_VOTE_TIME 8
#define CS_WARMUP 5
#define CS_INTERMISSION 14
#define EXEC_APPEND 2
#define EVENT_VALID_MSEC 300
#define INTERMISSION_DELAY_TIME 2000
#define VOTE_TIME 30000
#define FOFS(x) ((int)(long)&(((gentity_t *)0)->x))
#define VectorCopy(a, b) ((b)[0] = (a)[0], (b)[1] = (a)[1], (b)[2] = (a)[2])
#define VectorSubtract(a, b, c) ((c)[0] = (a)[0] - (b)[0], (c)[1] = (a)[1] - (b)[1], (c)[2] = (a)[2] - (b)[2])
#define VA_START(ap, last) ((ap) = ((unsigned long)((char *)&(last) + 4) & 3) ? (char *)&(last) + 8 : (char *)&(last) + 4)

typedef float vec_t;
typedef vec_t vec3_t[3];
typedef enum {qfalse, qtrue} qboolean;

typedef struct {
    char *name;
    char *string;
    char *resetString;
    char *latchedString;
    int flags;
    qboolean modified;
    int modificationCount;
    float value;
    int integer;
} cvar_t;

typedef struct {
    int trType;
    int trTime;
    int trDuration;
    vec3_t trBase;
    vec3_t trDelta;
} trajectory_t;

typedef struct {
    int commandTime;
    int pm_type;
    int bobCycle;
    int pm_flags;
    int pm_time;
    vec3_t origin;
    vec3_t velocity;
    int weaponTime;
    int gravity;
    int speed;
    int delta_angles[3];
    int groundEntityNum;
    int legsTimer;
    int legsAnim;
    int torsoTimer;
    int torsoAnim;
    int movementDir;
    vec3_t grapplePoint;
    int eFlags;
    int eventSequence;
    int events[2];
    int eventParms[2];
    int externalEvent;
    int externalEventParm;
    int externalEventTime;
    int clientNum;
    int weapon;
    int weaponstate;
    vec3_t viewangles;
    char pad1[0xb8 - 0xa4];
    int stats[16];
    int persistant[16];
    int powerups[16];
    int ammo[16];
} playerState_t;

typedef struct {
    int serverTime;
    unsigned char buttons;
    unsigned char weapon;
    char pad1[2];
    int angles[3];
    signed char forwardmove, rightmove, upmove;
    char pad2;
} usercmd_t;

typedef struct {
    int connected;
    usercmd_t cmd;
    qboolean localClient;
    qboolean initialSpawn;
    qboolean predictItemPickup;
    char netname[36];
} clientPersistant_t;

typedef struct {
    int sessionTeam;
    int spectatorTime;
    int spectatorState;
    int spectatorClient;
    int wins, losses;
} clientSession_t;

typedef struct {
    playerState_t ps;
    char pad1[0x1bc - sizeof(playerState_t)];
    clientPersistant_t pers;
    char pad2[0x244 - 0x208];
    clientSession_t sess;
    qboolean readyToExit;
    char pad3[0x2c0 - 0x260];
} gclient_t;

typedef struct {
    int number;
    int eType;
    int eFlags;
    trajectory_t pos;
    trajectory_t apos;
    int time;
    int time2;
    vec3_t origin;
    vec3_t origin2;
    vec3_t angles;
    vec3_t angles2;
    int otherEntityNum;
    int otherEntityNum2;
    int groundEntityNum;
    int constantLight;
    int loopSound;
    int modelindex;
    int modelindex2;
    int clientNum;
    int frame;
    int solid;
    int event;
    int eventParm;
    int powerups;
    int weapon;
    char pad1[0x198 - 0xc4];
} entityState_t;

typedef struct {
    qboolean linked;
    int linkcount;
    int svFlags;
    qboolean bmodel;
    vec3_t mins, maxs;
    int contents;
    vec3_t absmin, absmax;
    vec3_t currentOrigin;
    vec3_t currentAngles;
    int ownerNum;
} entityShared_t;

typedef struct gentity_s gentity_t;

struct gentity_s {
    entityState_t s;
    entityShared_t r;
    gclient_t *client;
    qboolean inuse;
    char *classname;
    int spawnflags;
    qboolean neverFree;
    int flags;
    char *model;
    char *model2;
    int freetime;
    int eventTime;
    qboolean freeAfterEvent;
    qboolean unlinkAfterEvent;
    qboolean physicsObject;
    char pad1[0x270 - 0x22c];
    char *message;
    int timestamp;
    float angle;
    char *target;
    char *targetname;
    char *team;
    char pad2[0x29c - 0x288];
    int nextthink;
    void (*think)(gentity_t *self);
    char pad3[0x2c8 - 0x2a4];
    int health;
    char pad4[0x2f4 - 0x2cc];
    gentity_t *teamchain;
    gentity_t *teammaster;
    char pad5[0x318 - 0x2fc];
};

typedef struct {
    gclient_t *clients;
    gentity_t *gentities;
    int gentitySize;
    int num_entities;
    int warmupTime;
    int logFile;
    int maxclients;
    int framenum;
    int time;
    int previousTime;
    int startTime;
    int teamScores[4];
    int lastTeamLocationTime;
    qboolean newSession;
    qboolean restarted;
    int numConnectedClients;
    int numNonSpectatorClients;
    int numPlayingClients;
    int sortedClients[MAX_CLIENTS];
    int follow1, follow2;
    int snd_fry;
    int warmupModificationCount;
    char voteString[MAX_STRING_CHARS];
    int voteTime;
    int voteYes;
    int voteNo;
    int numVotingClients;
    qboolean spawning;
    int numSpawnVars;
    char *spawnVars[MAX_SPAWN_VARS][2];
    int numSpawnVarChars;
    char spawnVarChars[MAX_SPAWN_VARS_CHARS];
    int intermissionQueued;
    int intermissiontime;
    char *changemap;
    qboolean readyToExit;
    int exitTime;
    vec3_t intermission_origin;
    vec3_t intermission_angle;
    qboolean locationLinked;
    gentity_t *locationHead;
    int bodyQueIndex;
    gentity_t *bodyQue[8];
} level_locals_t;

typedef struct {
    cvar_t **vmCvar;
    char *cvarName;
    char *defaultString;
    int cvarFlags;
} cvarTable_t;

cvar_t *g_gametype;
cvar_t *g_cheats;
cvar_t *g_maxclients;
cvar_t *g_maxGameClients;
cvar_t *g_restarted;
cvar_t *g_dmflags;
cvar_t *g_fraglimit;
cvar_t *g_timelimit;
cvar_t *g_capturelimit;
cvar_t *g_friendlyFire;
cvar_t *g_password;
cvar_t *g_gravity;
cvar_t *g_speed;
cvar_t *g_knockback;
cvar_t *g_quadfactor;
cvar_t *g_forcerespawn;
cvar_t *g_inactivity;
cvar_t *g_debugMove;
cvar_t *g_debugAlloc;
cvar_t *g_debugDamage;
cvar_t *g_weaponRespawn;
cvar_t *g_synchronousClients;
cvar_t *g_motd;
cvar_t *g_warmup;
cvar_t *g_blood;
cvar_t *g_allowVote;
cvar_t *g_spSkill;
cvar_t *g_spScores1;
cvar_t *g_spScores2;
cvar_t *g_spScores3;
cvar_t *g_spScores4;
cvar_t *g_spScores5;
cvar_t *g_spAwards;
int g_warmupStarted;
level_locals_t level;
gentity_t g_entities[MAX_GENTITIES];
gclient_t g_clients[MAX_CLIENTS];

cvarTable_t gameCvarTable[] = {
    {&g_cheats, "cl_cheats", "", 0},
    {NULL, "gamename", "baseq3", 0x44},
    {&g_restarted, "g_restarted", "0", 0x40},
    {NULL, "sv_mapname", "", 0x44},
    {&g_gametype, "g_gametype", "0", 0x24},
    {&g_maxclients, "sv_maxclients", "4", 0x24},
    {&g_maxGameClients, "g_maxGameClients", "0", 0x24},
    {&g_dmflags, "dmflags", "0", 0x4},
    {&g_fraglimit, "fraglimit", "20", 0x404},
    {&g_timelimit, "timelimit", "0", 0x404},
    {&g_capturelimit, "capturelimit", "8", 0x404},
    {&g_synchronousClients, "g_syncronousClients", "0", 0x8},
    {&g_friendlyFire, "g_friendlyFire", "0", 0},
    {&g_forcerespawn, "g_forcerespawn", "5", 0},
    {&g_warmup, "g_warmup", "20", 0},
    {&g_password, "g_password", "", 0x2},
    {&g_speed, "g_speed", "320", 0},
    {&g_gravity, "g_gravity", "800", 0},
    {&g_knockback, "g_knockback", "1000", 0},
    {&g_quadfactor, "g_quadfactor", "3", 0},
    {&g_weaponRespawn, "g_weaponrespawn", "5", 0},
    {&g_inactivity, "g_inactivity", "0", 0},
    {&g_debugMove, "g_debugMove", "0", 0},
    {&g_debugDamage, "g_debugDamage", "0", 0},
    {&g_debugAlloc, "g_debugAlloc", "0", 0},
    {&g_motd, "g_motd", "", 0},
    {&g_blood, "com_blood", "1", 0},
    {&g_allowVote, "g_allowVote", "1", 0},
    {&g_spSkill, "g_spSkill", "2", 0},
    {&g_spScores1, "g_spScores1", "", 0},
    {&g_spScores2, "g_spScores2", "", 0},
    {&g_spScores3, "g_spScores3", "", 0},
    {&g_spScores4, "g_spScores4", "", 0},
    {&g_spScores5, "g_spScores5", "", 0},
    {&g_spAwards, "g_spAwards", "", 0}
};

int gameCvarTableSize = sizeof(gameCvarTable) / sizeof(gameCvarTable[0]);

void *memset(void *dest, int c, unsigned long count);
int strcmp(const char *s1, const char *s2);
unsigned long strlen(const char *s);
char *strcat(char *dest, const char *src);
int Q_vsnprintf(char *dest, const char *fmt, char *args, int size);
void Com_Error(int level, const char *fmt, ...);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
char *va(char *format, ...);
int Q_stricmp(const char *s1, const char *s2);
void Com_DPrintf(const char *fmt, ...);
cvar_t *Cvar_Get(const char *name, const char *value, int flags);
void Cvar_Set(const char *name, const char *value);
int Cvar_VariableIntegerValue(const char *name);
char *Cvar_VariableString(const char *name);
void Cbuf_AddText(const char *text);
void Cbuf_ExecuteText(int exec_when, const char *text);
void SV_GameSendServerCommand(int clientNum, const char *text);
void SV_SetConfigstring(int num, const char *string);
void SV_LocateGameData(gentity_t *gEnts, int numGEntities, int sizeofGEntity_t, playerState_t *clients, int sizeofGameClient);
void SV_UnlinkEntity(gentity_t *ent);
int G_SoundIndex(char *name);
void G_InitWorldSession(void);
void G_WriteSessionData(void);
void InitBodyQue(void);
void ClearRegisteredItems(void);
void G_SpawnEntitiesFromString(void);
void G_CheckTeamItems(void);
void SaveRegisteredItems(void);
int BotAISetup(int restart);
int BotAILoadMap(int restart);
void G_InitBots(int restart);
int BotAIShutdown(int restart);
void SetTeam(gentity_t *ent, char *s);
void ClientUserinfoChanged(int clientNum);
void qsort(void *base, unsigned long num, unsigned long width, int (*compare)(const void *, const void *));
void DeathmatchScoreboardMessage(gentity_t *ent);
void StopFollowing(gentity_t *ent);
gentity_t *G_Find(gentity_t *from, int fieldofs, const char *match);
gentity_t *G_PickTarget(char *targetname);
gentity_t *SelectSpawnPoint(vec3_t avoidPoint, vec3_t origin, vec3_t angles);
void vectoangles(const vec3_t value1, vec3_t angles);
void respawn(gentity_t *ent);
void G_FreeEntity(gentity_t *ent);
void G_RunMissile(gentity_t *ent);
void G_RunItem(gentity_t *ent);
void G_RunMover(gentity_t *ent);
void G_RunClient(gentity_t *ent);
void ClientEndFrame(gentity_t *ent);
void CheckTeamStatus(void);
extern vec3_t vec3_origin;

void CheckExitRules(void);

void G_Error(const char *fmt, ...) {
    char *argptr;
    char text[128];

    VA_START(argptr, fmt);
    Q_vsnprintf(text, fmt, argptr, sizeof(text));
    Com_Error(1, text);
}

void G_FindTeams(void) {
    gentity_t *e, *e2;
    int i, j;
    int c, c2;

    c = 0;
    c2 = 0;
    for (i = 1, e = g_entities + i; i < level.num_entities; i++, e++) {
        if (!e->inuse)
            continue;
        if (!e->team)
            continue;
        if (e->flags & FL_TEAMSLAVE)
            continue;
        e->teammaster = e;
        c++;
        c2++;
        for (j = i + 1, e2 = e + 1; j < level.num_entities; j++, e2++) {
            if (!e2->inuse)
                continue;
            if (!e2->team)
                continue;
            if (e2->flags & FL_TEAMSLAVE)
                continue;
            if (!strcmp(e->team, e2->team)) {
                c2++;
                e2->teamchain = e->teamchain;
                e->teamchain = e2;
                e2->teammaster = e;
                e2->flags |= FL_TEAMSLAVE;
                if (e2->targetname) {
                    e->targetname = e2->targetname;
                    e2->targetname = NULL;
                }
            }
        }
    }
    Com_DPrintf("%i teams with %i entities\n", c, c2);
}

void G_RegisterCvars(void) {
    int i;
    cvarTable_t *cv;
    cvar_t *p;

    for (i = 0, cv = gameCvarTable; i < gameCvarTableSize; i++, cv++) {
        p = Cvar_Get(cv->cvarName, cv->defaultString, cv->cvarFlags);
        if (cv->vmCvar)
            *cv->vmCvar = p;
    }
}

void G_InitGame(int levelTime, int randomSeed, int restart) {
    int i;

    (void)randomSeed;
    memset(&level, 0, sizeof(level));
    level.time = levelTime;
    level.startTime = levelTime;
    level.snd_fry = G_SoundIndex("sound/player/fry.adp");
    G_InitWorldSession();
    memset(g_entities, 0, MAX_GENTITIES * sizeof(g_entities[0]));
    level.gentities = g_entities;
    level.maxclients = g_maxclients->integer;
    memset(g_clients, 0, MAX_CLIENTS * sizeof(g_clients[0]));
    level.clients = g_clients;
    for (i = 0; i < level.maxclients; i++) {
        g_entities[i].client = level.clients + i;
    }
    level.num_entities = MAX_CLIENTS;
    SV_LocateGameData(level.gentities, level.num_entities, sizeof(gentity_t), &level.clients[0].ps, sizeof(level.clients[0]));
    InitBodyQue();
    ClearRegisteredItems();
    G_SpawnEntitiesFromString();
    G_FindTeams();
    G_CheckTeamItems();
    SaveRegisteredItems();
    if (Cvar_VariableIntegerValue("bot_enable")) {
        BotAISetup(restart);
        BotAILoadMap(restart);
        G_InitBots(restart);
    }
}

void G_ShutdownGame(int restart) {
    G_WriteSessionData();
    if (Cvar_VariableIntegerValue("bot_enable")) {
        BotAIShutdown(restart);
    }
    if (restart) {
        SV_SetConfigstring(CS_INTERMISSION, "0");
    }
}

void CalculateRanks(void);

void UpdateTournamentInfo(void) {
    int i;
    gentity_t *player;
    int playerClientNum;
    int n, accuracy, perfect, msglen, buflen;
    char buf[32];
    char msg[256];

    player = NULL;
    for (i = 0; i < level.maxclients; i++) {
        player = &g_entities[i];
        if (!player->inuse)
            continue;
        if (!(player->r.svFlags & SVF_BOT))
            break;
    }
    if (!player || i == level.maxclients)
        return;
    playerClientNum = i;
    CalculateRanks();
    if (level.clients[playerClientNum].sess.sessionTeam == TEAM_SPECTATOR) {
        Com_sprintf(msg, sizeof(msg), "wait 5 ; postgame %i %i 0 0 0 0 0 0", level.numNonSpectatorClients, playerClientNum);
    } else {
        if (player->client->ps.persistant[PERS_ACCURACY_SHOTS]) {
            accuracy = player->client->ps.persistant[PERS_ACCURACY_HITS] * 100 / player->client->ps.persistant[PERS_ACCURACY_SHOTS];
        } else {
            accuracy = 0;
        }
        perfect = (level.clients[playerClientNum].ps.persistant[PERS_RANK] == 0 && player->client->ps.persistant[PERS_KILLED] == 0) ? 1 : 0;
        Com_sprintf(msg, sizeof(msg), "wait 5 ; postgame %i %i %i %i %i %i %i %i", level.numNonSpectatorClients, playerClientNum, accuracy,
            player->client->ps.persistant[PERS_IMPRESSIVE_COUNT], player->client->ps.persistant[PERS_EXCELLENT_COUNT],
            player->client->ps.persistant[PERS_GAUNTLET_FRAG_COUNT], player->client->ps.persistant[PERS_SCORE], perfect);
    }
    msglen = strlen(msg);
    for (i = 0; i < level.numNonSpectatorClients; i++) {
        n = level.sortedClients[i];
        Com_sprintf(buf, sizeof(buf), " %i %i %i", n, level.clients[n].ps.persistant[PERS_RANK], level.clients[n].ps.persistant[PERS_SCORE]);
        buflen = strlen(buf);
        if ((unsigned long)(msglen + buflen + 1) >= sizeof(msg))
            break;
        strcat(msg, buf);
    }
    Cbuf_AddText(msg);
    Cbuf_AddText("\n");
}

void AddTournamentPlayer(void) {
    int i;
    gclient_t *client;
    gclient_t *nextInLine;

    for (i = 0; i < level.maxclients; i++) {
        if (level.clients[i].pers.connected == CON_CONNECTED) {
            if (!(g_entities[i].r.svFlags & SVF_BOT))
                break;
        }
    }
    if (i >= level.maxclients)
        return;
    nextInLine = NULL;
    for (i = 0; i < level.maxclients; i++) {
        client = &level.clients[i];
        if (client->pers.connected != CON_CONNECTED)
            continue;
        if (client->sess.sessionTeam != TEAM_SPECTATOR)
            continue;
        if (client->sess.spectatorState == SPECTATOR_SCOREBOARD || client->sess.spectatorClient < 0)
            continue;
        if (!nextInLine || client->sess.spectatorTime < nextInLine->sess.spectatorTime)
            nextInLine = client;
    }
    if (!nextInLine)
        return;
    level.warmupTime = -1;
    SetTeam(&g_entities[nextInLine - level.clients], "f");
}

void RemoveTournamentLoser(void) {
    int clientNum;

    if (level.numPlayingClients != 2)
        return;
    clientNum = level.sortedClients[1];
    if (level.clients[clientNum].pers.connected != CON_CONNECTED)
        return;
    SetTeam(&g_entities[clientNum], "s");
}

void AdjustTournamentScores(void) {
    int clientNum;

    clientNum = level.sortedClients[0];
    if (level.clients[clientNum].pers.connected == CON_CONNECTED) {
        level.clients[clientNum].sess.wins++;
        ClientUserinfoChanged(clientNum);
    }
    clientNum = level.sortedClients[1];
    if (level.clients[clientNum].pers.connected == CON_CONNECTED) {
        level.clients[clientNum].sess.losses++;
        ClientUserinfoChanged(clientNum);
    }
}

int SortRanks(const void *a, const void *b) {
    gclient_t *ca, *cb;

    ca = &level.clients[*(int *)a];
    cb = &level.clients[*(int *)b];
    if (ca->sess.spectatorState == SPECTATOR_SCOREBOARD || ca->sess.spectatorClient < 0)
        return 1;
    if (cb->sess.spectatorState == SPECTATOR_SCOREBOARD || cb->sess.spectatorClient < 0)
        return -1;
    if (ca->pers.connected == CON_CONNECTING)
        return 1;
    if (cb->pers.connected == CON_CONNECTING)
        return -1;
    if (ca->sess.sessionTeam == TEAM_SPECTATOR && cb->sess.sessionTeam == TEAM_SPECTATOR) {
        if (ca->sess.spectatorTime < cb->sess.spectatorTime)
            return -1;
        if (ca->sess.spectatorTime > cb->sess.spectatorTime)
            return 1;
        return 0;
    }
    if (ca->sess.sessionTeam == TEAM_SPECTATOR)
        return 1;
    if (cb->sess.sessionTeam == TEAM_SPECTATOR)
        return -1;
    if (ca->ps.persistant[PERS_SCORE] > cb->ps.persistant[PERS_SCORE])
        return -1;
    if (ca->ps.persistant[PERS_SCORE] < cb->ps.persistant[PERS_SCORE])
        return 1;
    return 0;
}

void SendScoreboardMessageToAllClients(void);

void CalculateRanks(void) {
    int i;
    int rank;
    int score;
    int newScore;
    gclient_t *cl;

    level.follow1 = -1;
    level.follow2 = -1;
    level.numConnectedClients = 0;
    level.numNonSpectatorClients = 0;
    level.numPlayingClients = 0;
    level.numVotingClients = 0;
    for (i = 0; i < level.maxclients; i++) {
        if (level.clients[i].pers.connected != CON_DISCONNECTED) {
            level.sortedClients[level.numConnectedClients] = i;
            level.numConnectedClients++;
            if (level.clients[i].sess.sessionTeam != TEAM_SPECTATOR) {
                level.numNonSpectatorClients++;
                if (level.clients[i].pers.connected == CON_CONNECTED) {
                    level.numPlayingClients++;
                    if (!(g_entities[i].r.svFlags & SVF_BOT)) {
                        level.numVotingClients++;
                    }
                    if (level.follow1 == -1) {
                        level.follow1 = i;
                    } else if (level.follow2 == -1) {
                        level.follow2 = i;
                    }
                }
            }
        }
    }
    qsort(level.sortedClients, level.numConnectedClients, sizeof(level.sortedClients[0]), SortRanks);
    if (g_gametype->integer >= GT_TEAM) {
        for (i = 0; i < level.numConnectedClients; i++) {
            cl = &level.clients[level.sortedClients[i]];
            if (level.teamScores[TEAM_RED] == level.teamScores[TEAM_BLUE]) {
                cl->ps.persistant[PERS_RANK] = 2;
            } else if (level.teamScores[TEAM_RED] > level.teamScores[TEAM_BLUE]) {
                cl->ps.persistant[PERS_RANK] = 0;
            } else {
                cl->ps.persistant[PERS_RANK] = 1;
            }
        }
    } else {
        rank = -1;
        score = 0;
        for (i = 0; i < level.numPlayingClients; i++) {
            cl = &level.clients[level.sortedClients[i]];
            newScore = cl->ps.persistant[PERS_SCORE];
            if (i == 0 || newScore != score) {
                rank = i;
                level.clients[level.sortedClients[i]].ps.persistant[PERS_RANK] = rank;
            } else {
                level.clients[level.sortedClients[i - 1]].ps.persistant[PERS_RANK] = rank | RANK_TIED_FLAG;
                level.clients[level.sortedClients[i]].ps.persistant[PERS_RANK] = rank | RANK_TIED_FLAG;
            }
            score = newScore;
            if (g_gametype->integer == GT_SINGLE_PLAYER && level.numPlayingClients == 1) {
                level.clients[level.sortedClients[i]].ps.persistant[PERS_RANK] = rank | RANK_TIED_FLAG;
            }
        }
    }
    if (g_gametype->integer >= GT_TEAM) {
        SV_SetConfigstring(CS_SCORES1, va("%i", level.teamScores[TEAM_RED]));
        SV_SetConfigstring(CS_SCORES2, va("%i", level.teamScores[TEAM_BLUE]));
    } else {
        if (level.numConnectedClients == 0) {
            SV_SetConfigstring(CS_SCORES1, va("%i", SCORE_NOT_PRESENT));
            SV_SetConfigstring(CS_SCORES2, va("%i", SCORE_NOT_PRESENT));
        } else if (level.numConnectedClients == 1) {
            SV_SetConfigstring(CS_SCORES1, va("%i", level.clients[level.sortedClients[0]].ps.persistant[PERS_SCORE]));
            SV_SetConfigstring(CS_SCORES2, va("%i", SCORE_NOT_PRESENT));
        } else {
            SV_SetConfigstring(CS_SCORES1, va("%i", level.clients[level.sortedClients[0]].ps.persistant[PERS_SCORE]));
            SV_SetConfigstring(CS_SCORES2, va("%i", level.clients[level.sortedClients[1]].ps.persistant[PERS_SCORE]));
        }
    }
    CheckExitRules();
    if (level.intermissiontime) {
        SendScoreboardMessageToAllClients();
    }
}

void SendScoreboardMessageToAllClients(void) {
    int i;

    for (i = 0; i < level.maxclients; i++) {
        if (level.clients[i].pers.connected == CON_CONNECTED) {
            DeathmatchScoreboardMessage(g_entities + i);
        }
    }
}

void MoveClientToIntermission(gentity_t *ent) {
    if (ent->client->sess.spectatorState == SPECTATOR_FOLLOW) {
        StopFollowing(ent);
    }
    VectorCopy(level.intermission_origin, ent->s.origin);
    VectorCopy(level.intermission_origin, ent->client->ps.origin);
    VectorCopy(level.intermission_angle, ent->client->ps.viewangles);
    ent->client->ps.pm_type = PM_INTERMISSION;
    memset(ent->client->ps.powerups, 0, sizeof(ent->client->ps.powerups));
    ent->client->ps.eFlags = 0;
    ent->s.eFlags = 0;
    ent->s.eType = ET_GENERAL;
    ent->s.modelindex = 0;
    ent->s.loopSound = 0;
    ent->s.event = 0;
    ent->r.contents = 0;
}

void FindIntermissionPoint(void) {
    gentity_t *ent, *target;
    vec3_t dir;

    ent = G_Find(NULL, FOFS(classname), "info_player_intermission");
    if (!ent) {
        SelectSpawnPoint(vec3_origin, level.intermission_origin, level.intermission_angle);
    } else {
        VectorCopy(ent->s.origin, level.intermission_origin);
        VectorCopy(ent->s.angles, level.intermission_angle);
        if (ent->target) {
            target = G_PickTarget(ent->target);
            if (target) {
                VectorSubtract(target->s.origin, level.intermission_origin, dir);
                vectoangles(dir, level.intermission_angle);
            }
        }
    }
}

void BeginIntermission(void) {
    int i;
    gentity_t *client;

    if (level.intermissiontime)
        return;
    if (g_gametype->integer == GT_TOURNAMENT)
        AdjustTournamentScores();
    level.intermissiontime = level.time;
    FindIntermissionPoint();
    for (i = 0; i < level.maxclients; i++) {
        client = g_entities + i;
        if (!client->inuse)
            continue;
        if (client->health <= 0) {
            respawn(client);
        }
        MoveClientToIntermission(client);
    }
    SendScoreboardMessageToAllClients();
    SV_SetConfigstring(CS_INTERMISSION, "2");
}

void ExitLevel(void) {
    int i;
    char *nextmap;

    if (g_gametype->integer == GT_TOURNAMENT) {
        if (!level.restarted) {
            RemoveTournamentLoser();
            Cbuf_AddText("map_restart\n");
            level.restarted = qtrue;
            level.changemap = NULL;
            level.intermissiontime = 0;
        }
        return;
    }
    level.changemap = NULL;
    level.intermissiontime = 0;
    nextmap = Cvar_VariableString("nextmap");
    if (!Q_stricmp(nextmap, Cvar_VariableString("mapname"))) {
        Cbuf_AddText("map_restart\n");
        level.restarted = qtrue;
        return;
    }
    Cbuf_AddText(va("map %s\n", nextmap));
    G_WriteSessionData();
    for (i = 0; i < g_maxclients->integer; i++) {
        if (level.clients[i].pers.connected == CON_CONNECTED) {
            level.clients[i].pers.connected = CON_CONNECTING;
        }
    }
}

void G_LogPrintf(const char *fmt, ...) {
    (void)fmt;
}

void LogExit(void) {
    SV_SetConfigstring(CS_INTERMISSION, "1");
    level.intermissionQueued = level.time;
}

void CheckIntermissionExit(void) {
    int ready, notReady;
    int i;
    gclient_t *cl;
    int readyMask;

    if (g_gametype->integer == GT_SINGLE_PLAYER)
        return;
    ready = 0;
    notReady = 0;
    readyMask = 0;
    for (i = 0; i < g_maxclients->integer; i++) {
        cl = level.clients + i;
        /* The DC code keeps this compare but not its continue. */
        if (cl->pers.connected != CON_CONNECTED) {
        }
        if (g_entities[cl->ps.clientNum].r.svFlags & SVF_BOT)
            continue;
        if (cl->readyToExit) {
            ready++;
            if (i < 16)
                readyMask |= 1 << i;
        } else {
            notReady++;
        }
    }
    for (i = 0; i < g_maxclients->integer; i++) {
        cl = level.clients + i;
        if (cl->pers.connected != CON_CONNECTED)
            continue;
        cl->ps.stats[STAT_CLIENTS_READY] = readyMask;
    }
    if (level.time < level.intermissiontime + 5000)
        return;
    if (!ready) {
        level.readyToExit = qfalse;
        return;
    }
    if (!notReady) {
        ExitLevel();
        return;
    }
    if (!level.readyToExit) {
        level.readyToExit = qtrue;
        level.exitTime = level.time;
    }
    if (level.time < level.exitTime + 10000)
        return;
    ExitLevel();
}

qboolean ScoreIsTied(void) {
    int a, b;

    if (level.numPlayingClients < 2)
        return qfalse;
    if (g_gametype->integer >= GT_TEAM) {
        return level.teamScores[TEAM_RED] == level.teamScores[TEAM_BLUE];
    }
    a = level.clients[level.sortedClients[0]].ps.persistant[PERS_SCORE];
    b = level.clients[level.sortedClients[1]].ps.persistant[PERS_SCORE];
    return a == b;
}

void CheckExitRules(void) {
    int i;
    gclient_t *cl;

    if (level.intermissiontime) {
        CheckIntermissionExit();
        return;
    }
    if (level.intermissionQueued) {
        if (level.time - level.intermissionQueued >= INTERMISSION_DELAY_TIME) {
            level.intermissionQueued = 0;
            if (g_gametype->integer == GT_SINGLE_PLAYER) {
                UpdateTournamentInfo();
            }
            BeginIntermission();
        }
        return;
    }
    if (g_timelimit->integer && !level.warmupTime) {
        if (level.time - level.startTime >= g_timelimit->integer * 60000) {
            if (g_gametype->integer != GT_CTF && ScoreIsTied())
                return;
            SV_GameSendServerCommand(-1, "print \"Timelimit hit.\n\"");
            LogExit();
            return;
        }
    }
    if (level.numPlayingClients < 2)
        return;
    if (g_gametype->integer != GT_CTF && g_fraglimit->integer) {
        if (level.teamScores[TEAM_RED] >= g_fraglimit->integer) {
            SV_GameSendServerCommand(-1, "print \"Red hit the fraglimit.\n\"");
            LogExit();
            return;
        }
        if (level.teamScores[TEAM_BLUE] >= g_fraglimit->integer) {
            SV_GameSendServerCommand(-1, "print \"Blue hit the fraglimit.\n\"");
            LogExit();
            return;
        }
        for (i = 0; i < g_maxclients->integer; i++) {
            cl = level.clients + i;
            if (cl->pers.connected != CON_CONNECTED)
                continue;
            if (cl->sess.sessionTeam != TEAM_FREE)
                continue;
            if (cl->ps.persistant[PERS_SCORE] >= g_fraglimit->integer) {
                LogExit();
                SV_GameSendServerCommand(-1, va("print \"%s^7 hit the fraglimit.\n\"", cl->pers.netname));
                return;
            }
        }
    }
    if (g_gametype->integer == GT_CTF && g_capturelimit->integer) {
        if (level.teamScores[TEAM_RED] >= g_capturelimit->integer) {
            SV_GameSendServerCommand(-1, "print \"Red hit the capturelimit.\n\"");
            LogExit();
            return;
        }
        if (level.teamScores[TEAM_BLUE] >= g_capturelimit->integer) {
            SV_GameSendServerCommand(-1, "print \"Blue hit the capturelimit.\n\"");
            LogExit();
            return;
        }
    }
}

void CheckTournament(void) {
    if (g_gametype->integer != GT_TOURNAMENT)
        return;
    if (level.numConnectedClients == 0)
        return;
    if (level.intermissiontime)
        return;
    if (level.numPlayingClients < 2) {
        AddTournamentPlayer();
    }
    if (level.numPlayingClients != 2) {
        if (level.warmupTime != -1) {
            SV_SetConfigstring(CS_WARMUP, va("%i", level.warmupTime = -1));
        }
        return;
    }
    if (level.warmupTime != -1 && !g_warmupStarted) {
        SV_SetConfigstring(CS_WARMUP, va("%i", level.warmupTime = -1));
        return;
    }
    if (level.warmupTime == 0)
        return;
    if (level.warmupTime == -1) {
        if (level.numPlayingClients == 2) {
            if (g_warmup->integer) {
                level.warmupTime = level.time + g_warmup->integer * 1000;
            } else {
                level.warmupTime = 0;
            }
            SV_SetConfigstring(CS_WARMUP, va("%i", level.warmupTime));
            g_warmupStarted = 1;
        }
        return;
    }
    if (level.time > level.warmupTime) {
        level.warmupTime += 10000;
        Cvar_Set("g_restarted", "1");
        Cbuf_ExecuteText(EXEC_APPEND, "map_restart\n");
        level.restarted = qtrue;
    }
}

void CheckVote(void) {
    if (!level.voteTime)
        return;
    if (level.time - level.voteTime >= VOTE_TIME) {
        SV_GameSendServerCommand(-1, "print \"Vote failed.\n\"");
    } else {
        if (level.voteYes > level.numVotingClients / 2) {
            SV_GameSendServerCommand(-1, "print \"Vote passed.\n\"");
            Cbuf_ExecuteText(EXEC_APPEND, va("%s\n", level.voteString));
        } else if (level.voteNo >= level.numVotingClients / 2) {
            SV_GameSendServerCommand(-1, "print \"Vote failed.\n\"");
        } else {
            return;
        }
    }
    level.voteTime = 0;
    SV_SetConfigstring(CS_VOTE_TIME, "");
}

void G_RunThink(gentity_t *ent) {
    float thinktime;

    thinktime = ent->nextthink;
    if (thinktime <= 0)
        return;
    if (thinktime > level.time)
        return;
    ent->nextthink = 0;
    if (!ent->think)
        G_Error("NULL ent->think");
    ent->think(ent);
}

void G_RunFrame(int levelTime) {
    int i;
    gentity_t *ent;

    if (level.restarted)
        return;
    level.framenum++;
    level.previousTime = level.time;
    level.time = levelTime;
    ent = &g_entities[0];
    for (i = 0; i < level.num_entities; i++, ent++) {
        if (!ent->inuse)
            continue;
        if (level.time - ent->eventTime > EVENT_VALID_MSEC) {
            if (ent->s.event) {
                ent->s.event = 0;
                if (ent->client) {
                    ent->client->ps.externalEvent = 0;
                    ent->client->ps.events[0] = 0;
                    ent->client->ps.events[1] = 0;
                }
            }
            if (ent->freeAfterEvent) {
                G_FreeEntity(ent);
                continue;
            } else if (ent->unlinkAfterEvent) {
                ent->unlinkAfterEvent = qfalse;
                SV_UnlinkEntity(ent);
            }
        }
        if (ent->freeAfterEvent)
            continue;
        if (!ent->r.linked && ent->neverFree)
            continue;
        if (ent->s.eType == ET_MISSILE) {
            G_RunMissile(ent);
            continue;
        }
        if (ent->s.eType == ET_ITEM || ent->physicsObject) {
            G_RunItem(ent);
            continue;
        }
        if (ent->s.eType == ET_MOVER) {
            G_RunMover(ent);
            continue;
        }
        if (i < MAX_CLIENTS) {
            G_RunClient(ent);
            continue;
        }
        G_RunThink(ent);
    }
    ent = &g_entities[0];
    for (i = 0; i < level.maxclients; i++, ent++) {
        if (ent->inuse) {
            ClientEndFrame(ent);
        }
    }
    CheckTournament();
    CheckExitRules();
    CheckTeamStatus();
    CheckVote();
}
