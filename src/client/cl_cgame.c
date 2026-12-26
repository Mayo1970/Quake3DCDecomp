/* cl_cgame.c; DC split-screen client: each local player has its own cl and clc in
   g_8c232be0.locals[], and all share g_8c232be0.gameState. */
#define strcmp _builtin_strcmp
#define NULL ((void *)0)
#define qfalse 0
#define qtrue 1
#define ERR_DROP 1
#define ERR_SERVERDISCONNECT 2
#define MAX_CONFIGSTRINGS 1024
#define MAX_GAMESTATE_CHARS 16000
#define MAX_GENTITIES 1024
#define MAX_PARSE_ENTITIES 2048
#define MAX_RELIABLE_COMMANDS 64
#define MAX_ENTITIES_IN_SNAPSHOT 256
#define PACKET_BACKUP 32
#define PACKET_MASK (PACKET_BACKUP - 1)
#define CMD_BACKUP 64
#define CMD_MASK (CMD_BACKUP - 1)
#define CS_SYSTEMINFO 1
#define SNAPFLAG_NOT_ACTIVE 2
#define RESET_TIME 500
#define MAX_LOCAL_CLIENTS 4

#define CA_LOADING 6
#define CA_LOADED 7
#define CA_PRIMED 8
#define CA_ACTIVE 9

typedef int qboolean;
typedef unsigned char byte;

typedef struct {
    char pad0[28];
    float value;
    int integer;
} cvar_t;

typedef struct {
    int serverTime;
    byte buttons;
    byte weapon;
    int angles[3];
    signed char forwardmove, rightmove, upmove;
} usercmd_t;

typedef struct {
    int number;
    char pad4[200];
} entityState_t;

typedef struct {
    int commandTime;
    char pad4[440];
} playerState_t;

typedef struct {
    int snapFlags;
    int ping;
    int serverTime;
    unsigned char areamask[32];
    playerState_t ps;
    int numEntities;
    entityState_t entities[MAX_ENTITIES_IN_SNAPSHOT];
    int numServerCommands;
    int serverCommandSequence;
} snapshot_t;

typedef struct {
    qboolean valid;
    int snapFlags;
    int serverTime;
    int messageNum;
    int deltaNum;
    int ping;
    unsigned char areamask[32];
    int cmdNum;
    playerState_t ps;
    int numEntities;
    int parseEntitiesNum;
    int serverCommandNum;
} clSnapshot_t;

typedef struct {
    int serverId;
    int timeoutcount;
    clSnapshot_t snap;
    int serverTime;
    int oldServerTime;
    int oldFrameServerTime;
    int serverTimeDelta;
    qboolean extrapolatedSnapshot;
    qboolean newSnapshots;
    int cgameUserCmdValue;
    float cgameSensitivity;
    int clientNum;
    usercmd_t cmds[CMD_BACKUP];
    int cmdNumber;
    char pad2100[404];
    clSnapshot_t *snapshots;
} clientActive_t;

typedef struct {
    char pad0[0x10048];
    int serverMessageSequence;
    int serverCommandSequence;
    char serverCommands[MAX_RELIABLE_COMMANDS][1024];
} clientConnection_t;

typedef struct {
    int unknown0;
    int state;
    char pad8[3224];
    int view[5];
    int unknown3252;
    clientActive_t *cl;
    clientConnection_t *clc;
} localClient_t;

typedef struct {
    int stringOffsets[MAX_CONFIGSTRINGS];
    char stringData[MAX_GAMESTATE_CHARS];
    int dataCount;
} gameState_t;

typedef struct {
    int keyCatchers;
    char pad4[144];
    int unknown148;
    char pad152[8];
    int realtime;
    char pad164[1060];
    char info1224[1024];
    int unknown2248;
    int demoplaying;
    int demowaiting;
    int firstDemoFrameSkipped;
    char pad2264[12];
    int timeDemoFrames;
    int timeDemoStart;
    int timeDemoBaseTime;
    int serverId;
    int parseEntitiesNum;
    gameState_t gameState;
    entityState_t entityBaselines[MAX_GENTITIES];
    entityState_t parseEntities[MAX_PARSE_ENTITIES];
    char pad[0x9e78c - 0x3877c - MAX_PARSE_ENTITIES * 204];
    int splitscreen;
    localClient_t locals[MAX_LOCAL_CLIENTS];
} clientStatic_t;

typedef struct {
    char pad0[12];
    int localNum;
    int view[5];
} cg_t;

extern clientStatic_t g_8c232be0;
extern cvar_t *com_sv_running;
extern cvar_t *com_timescale;
extern cvar_t *cl_paused;
extern cvar_t *g_8c2d4680;
extern cvar_t *g_8c2d4684;
extern cvar_t *g_8c2d4688;

void *memset(void *s, int c, unsigned long n);
unsigned long strlen(const char *s);
int strcmp(const char *a, const char *b);
int atoi(const char *s);
int abs(int n);
void *fn_8c055d78(void *dst, const void *src, int n);
void Q_strncpyz(char *dest, const char *src, int destsize);
char *va(char *fmt, ...);
char *Info_ValueForKey(const char *s, const char *key);
void Com_DPrintf(const char *fmt, ...);
void Com_Error(int code, const char *fmt, ...);
char *Cmd_Argv(int arg);
void Cmd_TokenizeString(const char *text);
void Cvar_Set(const char *name, const char *value);
int Cvar_VariableIntegerValue(const char *name);
void CL_SystemInfoChanged(void);
void fn_8c0a9e1e(void);
void CL_ReadDemoMessage(void);
void fn_8c04d4a8(void);
void fn_8c04d53a(void);
void fn_8c0aea14(int a, int b);
void CG_Init(void);
void fn_8c040e78(int clientNum, int serverMessageSequence, int serverCommandSequence);
void fn_8c0aad70(int a);
void fn_8c0aaefa(char *s);
void fn_8c040c68(void);
int fn_8c057fb0(void);

int fn_8c04b69c(int index, char *buf, int size) {
    int offset;

    if (index < 0 || index >= MAX_CONFIGSTRINGS) {
        return qfalse;
    }

    offset = g_8c232be0.gameState.stringOffsets[index];
    if (!offset) {
        if (size) {
            buf[0] = 0;
        }
        return qfalse;
    }

    Q_strncpyz(buf, g_8c232be0.gameState.stringData + offset, size);

    return qtrue;
}

qboolean CL_GetUserCmd(int localNum, int cmdNumber, usercmd_t *ucmd) {
    clientActive_t *cl;

    cl = g_8c232be0.locals[localNum].cl;

    if (cmdNumber > cl->cmdNumber) {
        Com_Error(ERR_DROP, "CL_GetUserCmd: %i >= %i", cmdNumber, cl->cmdNumber);
    }

    if (cmdNumber <= cl->cmdNumber - CMD_BACKUP) {
        return qfalse;
    }

    *ucmd = cl->cmds[cmdNumber & CMD_MASK];

    return qtrue;
}

int CL_GetCurrentCmdNumber(int localNum) {
    return g_8c232be0.locals[localNum].cl->cmdNumber;
}

void fn_8c04b770(int localNum, int *snapshotNumber, int *serverTime) {
    clientActive_t *cl;

    cl = g_8c232be0.locals[localNum].cl;
    *snapshotNumber = cl->snap.messageNum;
    *serverTime = cl->snap.serverTime;
}

qboolean fn_8c04b7a4(int localNum, int snapshotNumber, snapshot_t *snapshot) {
    clientActive_t *cl;
    clSnapshot_t *clSnap;
    int i, count;

    cl = g_8c232be0.locals[localNum].cl;

    if (snapshotNumber > cl->snap.messageNum) {
        Com_Error(ERR_DROP, "CL_GetSnapshot: snapshotNumber > clptr->snapshot.messageNum");
    }

    if (cl->snap.messageNum - snapshotNumber >= PACKET_BACKUP) {
        return qfalse;
    }

    if (g_8c232be0.unknown2248) {
        clSnap = &cl->snap;
    } else {
        clSnap = &cl->snapshots[snapshotNumber & PACKET_MASK];
    }
    if (!clSnap->valid) {
        return qfalse;
    }

    if (g_8c232be0.parseEntitiesNum - clSnap->parseEntitiesNum >= MAX_PARSE_ENTITIES) {
        return qfalse;
    }

    snapshot->snapFlags = clSnap->snapFlags;
    snapshot->serverCommandSequence = clSnap->serverCommandNum;
    snapshot->ping = clSnap->ping;
    snapshot->serverTime = clSnap->serverTime;
    fn_8c055d78(snapshot->areamask, clSnap->areamask, sizeof(snapshot->areamask));
    snapshot->ps = clSnap->ps;
    count = clSnap->numEntities;
    if (count > MAX_ENTITIES_IN_SNAPSHOT) {
        Com_DPrintf("CL_GetSnapshot: truncated %i entities to %i\n", count, MAX_ENTITIES_IN_SNAPSHOT);
        count = MAX_ENTITIES_IN_SNAPSHOT;
    }
    snapshot->numEntities = count;
    for (i = 0; i < count; i++) {
        snapshot->entities[i] =
            g_8c232be0.parseEntities[(clSnap->parseEntitiesNum + i) & (MAX_PARSE_ENTITIES - 1)];
    }

    return qtrue;
}

void fn_8c04b8fc(int localNum, int userCmdValue, float sensitivityScale) {
    clientActive_t *cl;

    cl = g_8c232be0.locals[localNum].cl;
    cl->cgameUserCmdValue = userCmdValue;
    cl->cgameSensitivity = sensitivityScale;
}

void fn_8c04b910(int localNum, int clientNum, cg_t *cg) {
    localClient_t *lc;

    lc = &g_8c232be0.locals[localNum];
    lc->cl->clientNum = clientNum;
    cg->localNum = localNum;
    cg->view[0] = lc->view[0];
    cg->view[1] = lc->view[1];
    cg->view[2] = lc->view[2];
    cg->view[3] = lc->view[3];
    cg->view[4] = lc->view[4];
}

void CL_ConfigstringModified(void) {
    char *old, *s;
    int i, index;
    char *dup;
    gameState_t oldGs;
    int len;
    localClient_t *lc;

    index = atoi(Cmd_Argv(1));
    if (index < 0 || index >= MAX_CONFIGSTRINGS) {
        Com_Error(ERR_DROP, "configstring > MAX_CONFIGSTRINGS");
    }
    s = Cmd_Argv(2);

    old = g_8c232be0.gameState.stringData + g_8c232be0.gameState.stringOffsets[index];
    if (!strcmp(old, s)) {
        return;
    }

    oldGs = g_8c232be0.gameState;

    memset(&g_8c232be0.gameState, 0, sizeof(g_8c232be0.gameState));

    g_8c232be0.gameState.dataCount = 1;

    for (i = 0; i < MAX_CONFIGSTRINGS; i++) {
        if (i == index) {
            dup = s;
        } else {
            dup = oldGs.stringData + oldGs.stringOffsets[i];
        }
        if (!dup[0]) {
            continue;
        }

        len = strlen(dup);

        if (len + 1 + g_8c232be0.gameState.dataCount > MAX_GAMESTATE_CHARS) {
            Com_Error(ERR_DROP, "MAX_GAMESTATE_CHARS exceeded");
        }

        g_8c232be0.gameState.stringOffsets[i] = g_8c232be0.gameState.dataCount;
        fn_8c055d78(g_8c232be0.gameState.stringData + g_8c232be0.gameState.dataCount, dup, len + 1);
        g_8c232be0.gameState.dataCount += len + 1;
    }

    if (index == CS_SYSTEMINFO) {
        CL_SystemInfoChanged();
        for (lc = g_8c232be0.locals, i = 0; i < MAX_LOCAL_CLIENTS; i++, lc++) {
            if (lc->state == CA_ACTIVE) {
                lc->cl->serverId = g_8c232be0.serverId;
            }
        }
    }
}

qboolean fn_8c04bb02(int localNum, int serverCommandNumber) {
    char *s;
    char *cmd;
    clientConnection_t *clc;

    clc = g_8c232be0.locals[localNum].clc;

    if (serverCommandNumber <= clc->serverCommandSequence - MAX_RELIABLE_COMMANDS) {
        Com_Error(ERR_DROP, "CL_GetServerCommand: a reliable command was cycled out");
        return qfalse;
    }

    if (serverCommandNumber > clc->serverCommandSequence) {
        Com_Error(ERR_DROP, "CL_GetServerCommand: requested a command not received");
        return qfalse;
    }

    s = clc->serverCommands[serverCommandNumber & (MAX_RELIABLE_COMMANDS - 1)];

    Cmd_TokenizeString(s);
    cmd = Cmd_Argv(0);

    if (!strcmp(cmd, "disconnect")) {
        Com_Error(ERR_SERVERDISCONNECT, "");
    }

    if (!strcmp(cmd, "cs")) {
        CL_ConfigstringModified();
        Cmd_TokenizeString(s);
        return qtrue;
    }

    if (!strcmp(cmd, "map_restart")) {
        fn_8c0a9e1e();
        memset(g_8c232be0.locals[localNum].cl->cmds, 0, sizeof(g_8c232be0.locals[localNum].cl->cmds));
        return qtrue;
    }

    return qtrue;
}

void CL_AdjustTimeDelta(clientActive_t *cl) {
    int resetTime;
    int newDelta;
    int deltaDelta;

    cl->newSnapshots = qfalse;

    if (g_8c232be0.demoplaying) {
        return;
    }

    if (com_sv_running->integer) {
        resetTime = 100;
    } else {
        resetTime = RESET_TIME;
    }

    newDelta = cl->snap.serverTime - g_8c232be0.realtime;
    deltaDelta = abs(newDelta - cl->serverTimeDelta);

    if (deltaDelta > RESET_TIME) {
        cl->serverTimeDelta = newDelta;
        cl->oldServerTime = cl->snap.serverTime;
        cl->serverTime = cl->snap.serverTime;
        if (g_8c2d4684->integer) {
            Com_DPrintf("<RESET>\n");
        }
    } else if (deltaDelta > 100) {
        cl->serverTimeDelta = (cl->serverTimeDelta + newDelta) >> 1;
        if (g_8c2d4684->integer) {
            Com_DPrintf("<FAST>\n");
        }
    } else {
        if (com_timescale->value == 0 || com_timescale->value == 1) {
            if (cl->extrapolatedSnapshot) {
                cl->extrapolatedSnapshot = qfalse;
                cl->serverTimeDelta -= 2;
            } else {
                cl->serverTimeDelta++;
            }
        }
    }

    if (g_8c2d4684->integer) {
        Com_DPrintf("%i\n", cl->serverTimeDelta);
    }
}

void CL_SetCGameTime(localClient_t *lc) {
    clientActive_t *cl;
    int i, count;

    cl = lc->cl;

    if (lc->state == CA_LOADING) {
        if (g_8c232be0.demoplaying) {
            CL_ReadDemoMessage();
        }
        count = 0;
        for (i = 0; i < MAX_LOCAL_CLIENTS; i++) {
            if (g_8c232be0.locals[i].state == CA_LOADING &&
                g_8c232be0.locals[i].cl->serverId == g_8c232be0.serverId) {
                count++;
            }
        }
        if (count < g_8c232be0.splitscreen) {
            return;
        }
        if (g_8c232be0.unknown148) {
            fn_8c04d4a8();
        }
        fn_8c04d53a();
        for (i = 0; i < MAX_LOCAL_CLIENTS; i++) {
            if (g_8c232be0.locals[i].state == CA_LOADING) {
                g_8c232be0.locals[i].state = CA_LOADED;
            }
        }
        fn_8c0aea14(5, -1);
        if (!g_8c232be0.unknown148) {
            g_8c232be0.unknown148 = 1;
            CG_Init();
        }
        for (i = 0; i < MAX_LOCAL_CLIENTS; i++) {
            if (g_8c232be0.locals[i].state == CA_LOADED) {
                g_8c232be0.locals[i].state = CA_PRIMED;
                fn_8c040e78(g_8c232be0.locals[i].cl->clientNum,
                            g_8c232be0.locals[i].clc->serverMessageSequence,
                            g_8c232be0.locals[i].clc->serverCommandSequence);
            }
        }
        Cvar_Set("cl_paused", "0");
        return;
    }
    if (lc->state == CA_PRIMED) {
        if (g_8c232be0.demoplaying) {
            if (!g_8c232be0.firstDemoFrameSkipped) {
                g_8c232be0.firstDemoFrameSkipped = qtrue;
                return;
            }
            CL_ReadDemoMessage();
        }
        if (cl->newSnapshots) {
            cl->newSnapshots = qfalse;
            if (!(cl->snap.snapFlags & SNAPFLAG_NOT_ACTIVE)) {
                cl->serverTimeDelta = cl->snap.serverTime - g_8c232be0.realtime;
                cl->oldServerTime = cl->snap.serverTime;
                g_8c232be0.timeDemoBaseTime = cl->snap.serverTime;
                lc->state = CA_ACTIVE;
            }
        }
        if (lc->state != CA_ACTIVE) {
            return;
        }
        count = 0;
        for (i = 0; i < MAX_LOCAL_CLIENTS; i++) {
            if (g_8c232be0.locals[i].state == CA_ACTIVE) {
                count++;
            }
        }
        if (count == g_8c232be0.splitscreen) {
            fn_8c0aea14(0, 0);
            fn_8c0aad70(1);
            if (!g_8c232be0.unknown2248 && !g_8c232be0.demoplaying) {
                char *motd;

                motd = Info_ValueForKey(g_8c232be0.info1224, "motd");
                if (motd[0]) {
                    fn_8c0aaefa(va("SEGA Message:\n%s\n", motd));
                }
            }
            fn_8c040c68();
        }
    }

    if (lc->state != CA_ACTIVE) {
        return;
    }

    if (!cl->snap.valid) {
        Com_Error(ERR_DROP, "CL_SetCGameTime: !clptr->snap.valid");
    }

    if (cl_paused->integer && com_sv_running->integer) {
        return;
    }

    if (cl->snap.serverTime < cl->oldFrameServerTime) {
        Com_Error(ERR_DROP, "clptr->snap.serverTime < clptr->oldFrameServerTime");
    }
    cl->oldFrameServerTime = cl->snap.serverTime;

    cl->serverTime = g_8c232be0.realtime + cl->serverTimeDelta - g_8c2d4680->integer;

    if (cl->serverTime < cl->oldServerTime) {
        cl->serverTime = cl->oldServerTime;
    }
    cl->oldServerTime = cl->serverTime;

    if (g_8c232be0.realtime + cl->serverTimeDelta >= cl->snap.serverTime - 5) {
        cl->extrapolatedSnapshot = qtrue;
    }

    if (cl->newSnapshots) {
        CL_AdjustTimeDelta(cl);
    }

    if (!g_8c232be0.demoplaying) {
        return;
    }

    if (g_8c2d4688->integer) {
        if (!g_8c232be0.timeDemoStart) {
            g_8c232be0.timeDemoStart = fn_8c057fb0();
        }
        g_8c232be0.timeDemoFrames++;
        cl->serverTime = g_8c232be0.timeDemoBaseTime + g_8c232be0.timeDemoFrames * 50;
    }

    while (cl->serverTime >= cl->snap.serverTime && !g_8c232be0.demowaiting) {
        CL_ReadDemoMessage();
        if (lc->state != CA_ACTIVE) {
            return;
        }
    }
}

int fn_8c04c298(void) {
    if (!g_8c232be0.unknown2248) {
        return qfalse;
    }
    if (g_8c232be0.serverId != Cvar_VariableIntegerValue("sv_serverid")) {
        return qfalse;
    }
    return qtrue;
}
