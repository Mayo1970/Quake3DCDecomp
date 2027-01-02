/* g_cmds.c; the DC build has no give, where or vote commands and no chat log. */
#define strcmp _builtin_strcmp
#define strcpy _builtin_strcpy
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
#define FL_GODMODE 0x00000010
#define FL_NOTARGET 0x00000020
#define SPECTATOR_NOT 0
#define SPECTATOR_FREE 1
#define SAY_ALL 0
#define SAY_TEAM 1
#define SAY_TELL 2
#define MAX_SAY_TEXT 150
#define MAX_TOKEN_CHARS 1024
#define MOD_SUICIDE 20
#define STAT_HEALTH 0
#define PERS_TEAM 3
#define tolower(c) ((_ctype[(c) & 0xff] & 1) ? (c) + 32 : (c))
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
    int ping;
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
    int enterTime;
    int teamState;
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
    clientPersistant_t pers;
    char pad2[0x244 - 0x210];
    clientSession_t sess;
    qboolean readyToExit;
    qboolean noclip;
    char pad3[0x2c0 - 0x264];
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

extern level_locals_t level;
extern gentity_t g_entities[];
extern cvar_t *g_gametype;
extern cvar_t *g_cheats;
extern cvar_t *g_maxGameClients;
extern int svsNumLocalClients;
extern unsigned char _ctype[];

int strcmp(const char *s1, const char *s2);
char *strcpy(char *dest, const char *src);
unsigned long strlen(const char *s);
int atoi(const char *s);
void Com_Memcpy(void *dest, const void *src, int count);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
char *va(char *format, ...);
int Q_stricmp(const char *s1, const char *s2);
void Q_strncpyz(char *dest, const char *src, int destsize);
int Cmd_Argc(void);
void Cmd_ArgvBuffer(int n, char *buffer, int bufferLength);
void SV_GameSendServerCommand(int clientNum, const char *text);
void G_LogPrintf(const char *fmt, ...);
void player_die(gentity_t *self, gentity_t *inflictor, gentity_t *attacker, int damage, int meansOfDeath);
int PickTeam(int ignoreClientNum);
void ClientUserinfoChanged(int clientNum);
void ClientBegin(int clientNum);
qboolean OnSameTeam(gentity_t *ent1, gentity_t *ent2);
qboolean Team_GetLocationMsg(gentity_t *ent, char *loc, int loclen);

void DeathmatchScoreboardMessage(gentity_t *ent) {
    char entry[1024];
    char string[1400];
    int stringlength;
    int i, j;
    gclient_t *cl;
    int numSorted;
    int scoreFlags;

    string[0] = 0;
    stringlength = 0;
    scoreFlags = 0;
    numSorted = level.numConnectedClients;
    if (numSorted > 32) {
        numSorted = 32;
    }
    for (i = 0; i < numSorted; i++) {
        int ping;

        cl = &level.clients[level.sortedClients[i]];
        if (cl->pers.connected == CON_CONNECTING) {
            ping = -1;
        } else {
            ping = cl->ps.ping < 999 ? cl->ps.ping : 999;
        }
        Com_sprintf(entry, sizeof(entry), " %i %i %i %i %i %i", level.sortedClients[i], cl->ps.persistant[PERS_SCORE], ping,
            (level.time - cl->pers.enterTime) / 60000, scoreFlags, g_entities[level.sortedClients[i]].s.powerups);
        j = strlen(entry);
        if (stringlength + j > 1024)
            break;
        strcpy(string + stringlength, entry);
        stringlength += j;
    }
    SV_GameSendServerCommand(ent - g_entities, va("scores %i %i %i%s", i, level.teamScores[TEAM_RED], level.teamScores[TEAM_BLUE], string));
}

void Cmd_Score_f(gentity_t *ent) {
    DeathmatchScoreboardMessage(ent);
}

qboolean CheatsOk(gentity_t *ent) {
    if (!g_cheats->integer) {
        SV_GameSendServerCommand(ent - g_entities, va("print \"Cheats are not enabled on this server.\n\""));
        return qfalse;
    }
    if (ent->health <= 0) {
        SV_GameSendServerCommand(ent - g_entities, va("print \"You must be alive to use this command.\n\""));
        return qfalse;
    }
    return qtrue;
}

char *ConcatArgs(int start) {
    int i, c, tlen;
    static char line[MAX_STRING_CHARS];
    int len;
    char arg[MAX_STRING_CHARS];

    len = 0;
    c = Cmd_Argc();
    for (i = start; i < c; i++) {
        Cmd_ArgvBuffer(i, arg, sizeof(arg));
        tlen = strlen(arg);
        if (len + tlen >= MAX_STRING_CHARS - 1) {
            break;
        }
        Com_Memcpy(line + len, arg, tlen);
        len += tlen;
        if (i != c - 1) {
            line[len] = ' ';
            len++;
        }
    }
    line[len] = 0;
    return line;
}

void SanitizeString(char *in, char *out) {
    while (*in) {
        if (*in == '^') {
            in += 2;
            continue;
        }
        if (*in < ' ') {
            in++;
            continue;
        }
        *out++ = tolower(*in++);
    }
    *out = 0;
}

int ClientNumberFromString(gentity_t *to, char *s) {
    gclient_t *cl;
    int idnum;
    char s2[MAX_STRING_CHARS];
    char n2[MAX_STRING_CHARS];

    if (s[0] >= '0' && s[0] <= '9') {
        idnum = atoi(s);
        if (idnum < 0 || idnum >= level.maxclients) {
            SV_GameSendServerCommand(to - g_entities, va("print \"Bad client slot: %i\n\"", idnum));
            return -1;
        }
        cl = &level.clients[idnum];
        if (cl->pers.connected != CON_CONNECTED) {
            SV_GameSendServerCommand(to - g_entities, va("print \"Client %i is not active\n\"", idnum));
            return -1;
        }
        return idnum;
    }
    SanitizeString(s, s2);
    for (idnum = 0, cl = level.clients; idnum < level.maxclients; idnum++, cl++) {
        if (cl->pers.connected != CON_CONNECTED) {
            continue;
        }
        SanitizeString(cl->pers.netname, n2);
        if (!strcmp(n2, s2)) {
            return idnum;
        }
    }
    SV_GameSendServerCommand(to - g_entities, va("print \"User %s is not on the server\n\"", s));
    return -1;
}

void Cmd_God_f(gentity_t *ent) {
    char *msg;

    if (!CheatsOk(ent)) {
        return;
    }
    ent->flags ^= FL_GODMODE;
    if (!(ent->flags & FL_GODMODE))
        msg = "godmode OFF\n";
    else
        msg = "godmode ON\n";
    SV_GameSendServerCommand(ent - g_entities, va("print \"%s\"", msg));
}

void Cmd_Notarget_f(gentity_t *ent) {
    char *msg;

    if (!CheatsOk(ent)) {
        return;
    }
    ent->flags ^= FL_NOTARGET;
    if (!(ent->flags & FL_NOTARGET))
        msg = "notarget OFF\n";
    else
        msg = "notarget ON\n";
    SV_GameSendServerCommand(ent - g_entities, va("print \"%s\"", msg));
}

void Cmd_Noclip_f(gentity_t *ent) {
    char *msg;

    if (!CheatsOk(ent)) {
        return;
    }
    if (ent->client->noclip) {
        msg = "noclip OFF\n";
    } else {
        msg = "noclip ON\n";
    }
    ent->client->noclip = !ent->client->noclip;
    SV_GameSendServerCommand(ent - g_entities, va("print \"%s\"", msg));
}

void Cmd_Kill_f(gentity_t *ent) {
    if (ent->client->sess.sessionTeam == TEAM_SPECTATOR) {
        return;
    }
    ent->flags &= ~FL_GODMODE;
    ent->client->ps.stats[STAT_HEALTH] = ent->health = 0;
    player_die(ent, ent, ent, 100000, MOD_SUICIDE);
}

void SetTeam(gentity_t *ent, char *s) {
    int team, oldTeam;
    gclient_t *client;
    int clientNum;
    int specState;
    int specClient;

    client = ent->client;
    clientNum = client - level.clients;
    specClient = 0;
    specState = SPECTATOR_NOT;
    if (!Q_stricmp(s, "scoreboard") || !Q_stricmp(s, "score")) {
        team = TEAM_SPECTATOR;
        specState = SPECTATOR_SCOREBOARD;
    } else if (!Q_stricmp(s, "follow1")) {
        team = TEAM_SPECTATOR;
        specState = SPECTATOR_FOLLOW;
        specClient = -1;
    } else if (!Q_stricmp(s, "follow2")) {
        team = TEAM_SPECTATOR;
        specState = SPECTATOR_FOLLOW;
        specClient = -2;
    } else if (!Q_stricmp(s, "spectator") || !Q_stricmp(s, "s")) {
        team = TEAM_SPECTATOR;
        specState = SPECTATOR_FREE;
        specClient = clientNum;
    } else if (g_gametype->integer >= GT_TEAM) {
        specState = SPECTATOR_NOT;
        if (!Q_stricmp(s, "red") || !Q_stricmp(s, "r")) {
            team = TEAM_RED;
        } else if (!Q_stricmp(s, "blue") || !Q_stricmp(s, "b")) {
            team = TEAM_BLUE;
        } else {
            team = PickTeam(clientNum);
        }
    } else {
        team = TEAM_FREE;
    }
    if (g_gametype->integer == GT_TOURNAMENT && level.numNonSpectatorClients >= 2) {
        team = TEAM_SPECTATOR;
    } else if (g_maxGameClients->integer > 0 && level.numNonSpectatorClients >= g_maxGameClients->integer) {
        team = TEAM_SPECTATOR;
    }
    oldTeam = client->sess.sessionTeam;
    if (team == oldTeam && team != TEAM_SPECTATOR) {
        return;
    }
    client->pers.teamState = 0;
    if (oldTeam != TEAM_SPECTATOR) {
        ent->flags &= ~FL_GODMODE;
        ent->client->ps.stats[STAT_HEALTH] = ent->health = 0;
        player_die(ent, ent, ent, 100000, MOD_SUICIDE);
    }
    if (client->sess.spectatorState != SPECTATOR_FOLLOW && team == TEAM_SPECTATOR) {
        client->sess.spectatorTime = level.time;
    }
    client->sess.sessionTeam = team;
    client->sess.spectatorState = specState;
    client->sess.spectatorClient = specClient;
    if (team == TEAM_RED) {
        SV_GameSendServerCommand(-1, va("cp \"%s^7 joined the red team.\n\"", client->pers.netname));
    } else if (team == TEAM_BLUE) {
        SV_GameSendServerCommand(-1, va("cp \"%s^7 joined the blue team.\n\"", client->pers.netname));
    } else if (team == TEAM_SPECTATOR && oldTeam != TEAM_SPECTATOR) {
        SV_GameSendServerCommand(-1, va("cp \"%s^7 joined the spectators.\n\"", client->pers.netname));
    } else if (team == TEAM_FREE) {
        SV_GameSendServerCommand(-1, va("cp \"%s^7 joined the battle.\n\"", client->pers.netname));
    }
    ClientUserinfoChanged(clientNum);
    ClientBegin(clientNum);
}

void StopFollowing(gentity_t *ent) {
    ent->client->ps.persistant[PERS_TEAM] = TEAM_SPECTATOR;
    ent->client->sess.sessionTeam = TEAM_SPECTATOR;
    ent->client->sess.spectatorState = SPECTATOR_FREE;
    ent->r.svFlags &= ~SVF_BOT;
    ent->client->ps.clientNum = ent - g_entities;
}

void Cmd_Team_f(gentity_t *ent) {
    int oldTeam;
    char s[MAX_TOKEN_CHARS];

    if (Cmd_Argc() != 2) {
        oldTeam = ent->client->sess.sessionTeam;
        switch (oldTeam) {
        case TEAM_BLUE:
            SV_GameSendServerCommand(ent - g_entities, "print \"Blue team\n\"");
            break;
        case TEAM_RED:
            SV_GameSendServerCommand(ent - g_entities, "print \"Red team\n\"");
            break;
        case TEAM_FREE:
            SV_GameSendServerCommand(ent - g_entities, "print \"Free team\n\"");
            break;
        case TEAM_SPECTATOR:
            SV_GameSendServerCommand(ent - g_entities, "print \"Spectator team\n\"");
            break;
        }
        return;
    }
    if (g_gametype->integer == GT_TOURNAMENT && ent->client->sess.sessionTeam == TEAM_FREE) {
        ent->client->sess.losses++;
    }
    Cmd_ArgvBuffer(1, s, sizeof(s));
    SetTeam(ent, s);
}

void Cmd_Follow_f(gentity_t *ent) {
    int i;
    char arg[MAX_TOKEN_CHARS];

    if (Cmd_Argc() != 2) {
        if (ent->client->sess.spectatorState == SPECTATOR_FOLLOW) {
            StopFollowing(ent);
        }
        return;
    }
    Cmd_ArgvBuffer(1, arg, sizeof(arg));
    i = ClientNumberFromString(ent, arg);
    if (i == -1) {
        return;
    }
    if (&level.clients[i] == ent->client) {
        return;
    }
    if (level.clients[i].sess.sessionTeam == TEAM_SPECTATOR) {
        return;
    }
    if (g_gametype->integer == GT_TOURNAMENT && ent->client->sess.sessionTeam == TEAM_FREE) {
        ent->client->sess.losses++;
    }
    if (ent->client->sess.sessionTeam != TEAM_SPECTATOR) {
        SetTeam(ent, "spectator");
    }
    ent->client->sess.spectatorState = SPECTATOR_FOLLOW;
    ent->client->sess.spectatorClient = i;
}

void Cmd_FollowCycle_f(gentity_t *ent, int dir) {
    int clientnum;
    int original;

    if (svsNumLocalClients > 1) {
        SetTeam(ent, "s");
        return;
    }
    if (dir != 1 && dir != -1) {
        dir = 1;
    }
    if (g_gametype->integer == GT_TOURNAMENT && ent->client->sess.sessionTeam == TEAM_FREE) {
        ent->client->sess.losses++;
    }
    if (ent->client->sess.spectatorState == SPECTATOR_NOT) {
        SetTeam(ent, "spectator");
    }
    clientnum = ent->client->sess.spectatorClient;
    original = clientnum;
    do {
        clientnum += dir;
        if (clientnum >= level.maxclients) {
            clientnum = 0;
        }
        if (clientnum < 0) {
            clientnum = level.maxclients - 1;
        }
        if (clientnum == ent - g_entities) {
            SetTeam(ent, "s");
            break;
        }
        if (level.clients[clientnum].pers.connected != CON_CONNECTED) {
            continue;
        }
        if (level.clients[clientnum].sess.sessionTeam == TEAM_SPECTATOR) {
            continue;
        }
        ent->client->sess.spectatorClient = clientnum;
        ent->client->sess.spectatorState = SPECTATOR_FOLLOW;
        break;
    } while (clientnum != original);
}

void G_SayTo(gentity_t *ent, gentity_t *other, int mode, int color, const char *name, const char *message) {
    if (!other) {
        return;
    }
    if (!other->inuse) {
        return;
    }
    if (!other->client) {
        return;
    }
    if (mode == SAY_TEAM && !OnSameTeam(ent, other)) {
        return;
    }
    if (g_gametype->integer == GT_TOURNAMENT && other->client->sess.sessionTeam == TEAM_FREE && ent->client->sess.sessionTeam != TEAM_FREE) {
        return;
    }
    SV_GameSendServerCommand(other - g_entities, va("%s \"%s^%c%s\"", mode == SAY_TEAM ? "tchat" : "chat", name, color, message));
}

void G_Say(gentity_t *ent, gentity_t *target, int mode, const char *chatText) {
    int j;
    gentity_t *other;
    int color;
    char name[64];
    char text[MAX_SAY_TEXT];
    char location[64];

    if (g_gametype->integer < GT_TEAM && mode == SAY_TEAM) {
        mode = SAY_ALL;
    }
    switch (mode) {
    default:
    case SAY_ALL:
        Com_sprintf(name, sizeof(name), "^7%s^7: ", ent->client->pers.netname);
        color = '2';
        break;
    case SAY_TEAM:
        if (Team_GetLocationMsg(ent, location, sizeof(location)))
            Com_sprintf(name, sizeof(name), "^7(%s^7) (%s): ", ent->client->pers.netname, location);
        else
            Com_sprintf(name, sizeof(name), "^7(%s^7): ", ent->client->pers.netname);
        color = '5';
        break;
    case SAY_TELL:
        if (target && g_gametype->integer >= GT_TEAM && target->client->sess.sessionTeam == ent->client->sess.sessionTeam &&
            Team_GetLocationMsg(ent, location, sizeof(location)))
            Com_sprintf(name, sizeof(name), "^7[%s^7] (%s): ", ent->client->pers.netname, location);
        else
            Com_sprintf(name, sizeof(name), "^7[%s^7]: ", ent->client->pers.netname);
        color = '6';
        break;
    }
    Q_strncpyz(text, chatText, sizeof(text));
    if (target) {
        G_SayTo(ent, target, mode, color, name, text);
        return;
    }
    for (j = 0; j < level.maxclients; j++) {
        other = &g_entities[j];
        G_SayTo(ent, other, mode, color, name, text);
    }
}

void Cmd_Say_f(gentity_t *ent, int mode, qboolean arg0) {
    char *p;

    if (Cmd_Argc() < 2 && !arg0) {
        return;
    }
    if (arg0) {
        p = ConcatArgs(0);
    } else {
        p = ConcatArgs(1);
    }
    G_Say(ent, NULL, mode, p);
}

void Cmd_Tell_f(gentity_t *ent) {
    int targetNum;
    gentity_t *target;
    char *p;
    char arg[MAX_TOKEN_CHARS];

    if (Cmd_Argc() < 2) {
        return;
    }
    Cmd_ArgvBuffer(1, arg, sizeof(arg));
    targetNum = atoi(arg);
    if (targetNum < 0 || targetNum >= level.maxclients) {
        return;
    }
    target = &g_entities[targetNum];
    if (!target || !target->inuse || !target->client) {
        return;
    }
    p = ConcatArgs(2);
    G_LogPrintf("tell: %s to %s: %s\n", ent->client->pers.netname, target->client->pers.netname, p);
    G_Say(ent, target, SAY_TELL, p);
    G_Say(ent, ent, SAY_TELL, p);
}

static char *gc_orders[] = {
    "hold your position",
    "hold this position",
    "come here",
    "cover me",
    "guard location",
    "search and destroy",
    "report"
};

void Cmd_GameCommand_f(gentity_t *ent) {
    int player;
    int order;
    char str[MAX_TOKEN_CHARS];

    Cmd_ArgvBuffer(1, str, sizeof(str));
    player = atoi(str);
    Cmd_ArgvBuffer(2, str, sizeof(str));
    order = atoi(str);
    if (player < 0 || player >= MAX_CLIENTS) {
        return;
    }
    if (order < 0 || (unsigned)order > sizeof(gc_orders) / sizeof(char *)) {
        return;
    }
    G_Say(ent, &g_entities[player], SAY_TELL, gc_orders[order]);
    G_Say(ent, ent, SAY_TELL, gc_orders[order]);
}

void ClientCommand(int clientNum) {
    gentity_t *ent;
    char cmd[MAX_TOKEN_CHARS];

    ent = g_entities + clientNum;
    if (!ent->client) {
        return;
    }
    Cmd_ArgvBuffer(0, cmd, sizeof(cmd));
    if (Q_stricmp(cmd, "say") == 0) {
        Cmd_Say_f(ent, SAY_ALL, qfalse);
        return;
    }
    if (Q_stricmp(cmd, "say_team") == 0) {
        Cmd_Say_f(ent, SAY_TEAM, qfalse);
        return;
    }
    if (Q_stricmp(cmd, "tell") == 0) {
        Cmd_Tell_f(ent);
        return;
    }
    if (Q_stricmp(cmd, "score") == 0) {
        Cmd_Score_f(ent);
        return;
    }
    if (level.intermissiontime) {
        return;
    } else if (Q_stricmp(cmd, "god") == 0)
        Cmd_God_f(ent);
    else if (Q_stricmp(cmd, "notarget") == 0)
        Cmd_Notarget_f(ent);
    else if (Q_stricmp(cmd, "noclip") == 0)
        Cmd_Noclip_f(ent);
    else if (Q_stricmp(cmd, "kill") == 0)
        Cmd_Kill_f(ent);
    else if (Q_stricmp(cmd, "follow") == 0)
        Cmd_Follow_f(ent);
    else if (Q_stricmp(cmd, "follownext") == 0)
        Cmd_FollowCycle_f(ent, 1);
    else if (Q_stricmp(cmd, "followprev") == 0)
        Cmd_FollowCycle_f(ent, -1);
    else if (Q_stricmp(cmd, "team") == 0)
        Cmd_Team_f(ent);
    else if (Q_stricmp(cmd, "gc") == 0)
        Cmd_GameCommand_f(ent);
    else
        SV_GameSendServerCommand(clientNum, va("print \"unknown cmd %s\n\"", cmd));
}
