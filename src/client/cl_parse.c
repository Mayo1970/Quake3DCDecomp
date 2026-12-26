/* cl_parse.c; DC split-screen client: each local player has its own cl and clc; all share the
   gamestate, entity baselines and parsed entities in g_8c232be0. */
#define NULL ((void *)0)
#define qfalse 0
#define qtrue 1
#define ERR_DROP 1
#define MAX_CONFIGSTRINGS 1024
#define MAX_GAMESTATE_CHARS 16000
#define GENTITYNUM_BITS 10
#define MAX_GENTITIES 1024
#define MAX_PARSE_ENTITIES 2048
#define MAX_RELIABLE_COMMANDS 64
#define PACKET_BACKUP 32
#define PACKET_MASK (PACKET_BACKUP - 1)
#define CS_SYSTEMINFO 1
#define SVC_LOCAL_SNAPSHOTS 8

typedef int qboolean;

typedef struct {
    char pad0[32];
    int integer;
} cvar_t;

typedef struct {
    qboolean allowoverflow;
    qboolean overflowed;
    unsigned char *data;
    int maxsize;
    int cursize;
    int readcount;
    int bit;
} msg_t;

typedef struct {
    int number;
    char pad4[200];
} entityState_t;

typedef struct {
    int commandTime;
    char pad4[440];
} playerState_t;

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
    int p_cmdNumber;
    int p_serverTime;
    int p_realtime;
} outPacket_t;

typedef struct {
    int serverId;
    int timeoutcount;
    clSnapshot_t snap;
    char pad524[20];
    int newSnapshots;
    char pad548[1552];
    outPacket_t outPackets[PACKET_BACKUP];
    char pad2484[20];
    clSnapshot_t *snapshots;
} clientActive_t;

typedef struct {
    int unknown0;
    int unknown4;
    char pad8[16];
    int connectPacketCount;
    char pad28[40];
    int reliableAcknowledge;
    char pad72[0x10048 - 72];
    int serverMessageSequence;
    int serverCommandSequence;
    char serverCommands[MAX_RELIABLE_COMMANDS][1024];
    char pad20050[0x2006c - 0x20050];
    int outgoingSequence;
} clientConnection_t;

typedef struct {
    int unknown0;
    int state;
    char pad8[3248];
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
    char pad4[156];
    int realtime;
    char pad164[2084];
    int unknown2248;
    int demoplaying;
    int demowaiting;
    char pad2260[28];
    int serverId;
    int parseEntitiesNum;
    gameState_t gameState;
    entityState_t entityBaselines[MAX_GENTITIES];
    entityState_t parseEntities[MAX_PARSE_ENTITIES];
    char pad[0x9e78c - 0x3877c - MAX_PARSE_ENTITIES * 204];
    int splitscreen;
    localClient_t locals[4];
} clientStatic_t;

extern clientStatic_t g_8c232be0;
extern cvar_t *g_8c2d4678;

char *svc_strings[] = {
    "svc_bad",
    "svc_nop",
    "svc_gamestate",
    "svc_configstring",
    "svc_baseline",
    "svc_serverCommand",
    "svc_download",
    "svc_snapshot",
    "svc_snapshot2",
    "svc_serverCommand2",
};

void *memset(void *s, int c, unsigned long n);
unsigned long strlen(const char *s);
int atoi(const char *s);
void *fn_8c055d78(void *dst, const void *src, int n);
void Q_strncpyz(char *dest, const char *src, int destsize);
void Com_DPrintf(const char *fmt, ...);
void Com_Error(int code, const char *fmt, ...);
char *Info_ValueForKey(const char *s, const char *key);
void Info_NextPair(const char **s, char *key, char *value);
void Cvar_Set(const char *name, const char *value);
void Cvar_SetCheatState(void);
int MSG_ReadByte(msg_t *msg);
int fn_8c076b54(msg_t *msg);
int MSG_ReadLong(msg_t *msg);
char *MSG_ReadString(msg_t *msg);
int fn_8c07692a(msg_t *msg, int bits);
void fn_8c076cb4(msg_t *msg, void *data, int len);
void fn_8c077182(msg_t *msg, entityState_t *from, entityState_t *to, int number);
void fn_8c0779fc(msg_t *msg, playerState_t *from, playerState_t *to);
void fn_8c04d8f6(localClient_t *lc);

void SHOWNET(msg_t *msg, char *s) {
    if (g_8c2d4678->integer >= 2) {
        Com_DPrintf("%3i:%s\n", msg->readcount - 1, s);
    }
}

void CL_DeltaEntity(msg_t *msg, clSnapshot_t *frame, int newnum, entityState_t *old,
                    qboolean unchanged) {
    entityState_t *state;

    state = &g_8c232be0.parseEntities[g_8c232be0.parseEntitiesNum & (MAX_PARSE_ENTITIES - 1)];

    if (unchanged) {
        *state = *old;
    } else {
        fn_8c077182(msg, old, state, newnum);
    }

    if (state->number == (MAX_GENTITIES - 1)) {
        return;
    }
    g_8c232be0.parseEntitiesNum++;
    frame->numEntities++;
}

void CL_ParsePacketEntities(localClient_t *lc, msg_t *msg, clSnapshot_t *oldframe,
                            clSnapshot_t *newframe) {
    int newnum;
    entityState_t *oldstate;
    int oldindex, oldnum;

    (void)lc;
    newframe->parseEntitiesNum = g_8c232be0.parseEntitiesNum;
    newframe->numEntities = 0;

    oldindex = 0;
    oldstate = NULL;
    if (!oldframe) {
        oldnum = 99999;
    } else {
        if (oldindex >= oldframe->numEntities) {
            oldnum = 99999;
        } else {
            oldstate = &g_8c232be0.parseEntities[
                (oldframe->parseEntitiesNum + oldindex) & (MAX_PARSE_ENTITIES - 1)];
            oldnum = oldstate->number;
        }
    }

    while (1) {
        newnum = fn_8c07692a(msg, GENTITYNUM_BITS);

        if (newnum == (MAX_GENTITIES - 1)) {
            break;
        }

        if (msg->readcount > msg->cursize) {
            Com_Error(ERR_DROP, "CL_ParsePacketEntities: end of message");
        }

        while (oldnum < newnum) {
            if (g_8c2d4678->integer == 3) {
                Com_DPrintf("%3i:  unchanged: %i\n", msg->readcount, oldnum);
            }
            CL_DeltaEntity(msg, newframe, oldnum, oldstate, qtrue);

            oldindex++;

            if (oldindex >= oldframe->numEntities) {
                oldnum = 99999;
            } else {
                oldstate = &g_8c232be0.parseEntities[
                    (oldframe->parseEntitiesNum + oldindex) & (MAX_PARSE_ENTITIES - 1)];
                oldnum = oldstate->number;
            }
        }
        if (oldnum == newnum) {
            if (g_8c2d4678->integer == 3) {
                Com_DPrintf("%3i:  delta: %i\n", msg->readcount, newnum);
            }
            CL_DeltaEntity(msg, newframe, newnum, oldstate, qfalse);

            oldindex++;

            if (oldindex >= oldframe->numEntities) {
                oldnum = 99999;
            } else {
                oldstate = &g_8c232be0.parseEntities[
                    (oldframe->parseEntitiesNum + oldindex) & (MAX_PARSE_ENTITIES - 1)];
                oldnum = oldstate->number;
            }
            continue;
        }

        if (oldnum > newnum) {
            if (g_8c2d4678->integer == 3) {
                Com_DPrintf("%3i:  baseline: %i\n", msg->readcount, newnum);
            }
            CL_DeltaEntity(msg, newframe, newnum, &g_8c232be0.entityBaselines[newnum], qfalse);
            continue;
        }
    }

    while (oldnum != 99999) {
        if (g_8c2d4678->integer == 3) {
            Com_DPrintf("%3i:  unchanged: %i\n", msg->readcount, oldnum);
        }
        CL_DeltaEntity(msg, newframe, oldnum, oldstate, qtrue);

        oldindex++;

        if (oldindex >= oldframe->numEntities) {
            oldnum = 99999;
        } else {
            oldstate = &g_8c232be0.parseEntities[
                (oldframe->parseEntitiesNum + oldindex) & (MAX_PARSE_ENTITIES - 1)];
            oldnum = oldstate->number;
        }
    }
}

void CL_ParseSnapshot(localClient_t *lc, msg_t *msg) {
    int len;
    clSnapshot_t *old;
    clSnapshot_t newSnap;
    int deltaNum;
    int oldMessageNum;
    int i, packetNum;
    clientConnection_t *clc;
    clientActive_t *cl;

    clc = lc->clc;
    cl = lc->cl;

    clc->reliableAcknowledge = MSG_ReadLong(msg);

    memset(&newSnap, 0, sizeof(newSnap));

    newSnap.serverCommandNum = clc->serverCommandSequence;

    newSnap.serverTime = MSG_ReadLong(msg);

    newSnap.messageNum = clc->serverMessageSequence;

    deltaNum = MSG_ReadByte(msg);
    if (!deltaNum) {
        newSnap.deltaNum = -1;
    } else {
        newSnap.deltaNum = newSnap.messageNum - deltaNum;
    }
    newSnap.snapFlags = MSG_ReadByte(msg);

    if (newSnap.deltaNum <= 0) {
        newSnap.valid = qtrue;
        old = NULL;
        g_8c232be0.demowaiting = qfalse;
    } else {
        old = &cl->snapshots[newSnap.deltaNum & PACKET_MASK];
        if (!old->valid) {
            Com_DPrintf("Delta from invalid frame (not supposed to happen!).\n");
        } else if (old->messageNum != newSnap.deltaNum) {
            Com_DPrintf("Delta frame too old.\n");
        } else if (g_8c232be0.parseEntitiesNum - old->parseEntitiesNum > MAX_PARSE_ENTITIES - 128) {
            Com_DPrintf("Delta parseEntitiesNum too old.\n");
        } else {
            newSnap.valid = qtrue;
        }
    }

    len = MSG_ReadByte(msg);
    fn_8c076cb4(msg, &newSnap.areamask, len);

    SHOWNET(msg, "playerstate");
    if (old) {
        fn_8c0779fc(msg, &old->ps, &newSnap.ps);
    } else {
        fn_8c0779fc(msg, NULL, &newSnap.ps);
    }

    SHOWNET(msg, "packet entities");
    CL_ParsePacketEntities(lc, msg, old, &newSnap);

    if (!newSnap.valid) {
        Com_DPrintf("Snapshot dumped\n");
        return;
    }

    oldMessageNum = cl->snap.messageNum + 1;

    if (newSnap.messageNum - oldMessageNum >= PACKET_BACKUP) {
        oldMessageNum = newSnap.messageNum - (PACKET_BACKUP - 1);
    }
    for (; oldMessageNum < newSnap.messageNum; oldMessageNum++) {
        cl->snapshots[oldMessageNum & PACKET_MASK].valid = qfalse;
    }

    fn_8c055d78(&cl->snap, &newSnap, sizeof(newSnap));
    cl->snap.ping = 999;
    for (i = 0; i < PACKET_BACKUP; i++) {
        packetNum = (clc->outgoingSequence - 1 - i) & PACKET_MASK;
        if (cl->snap.ps.commandTime == cl->outPackets[packetNum].p_serverTime) {
            cl->snap.ping = g_8c232be0.realtime - cl->outPackets[packetNum].p_realtime;
            break;
        }
    }
    fn_8c055d78(&cl->snapshots[cl->snap.messageNum & PACKET_MASK], &cl->snap, sizeof(cl->snap));

    if (g_8c2d4678->integer == 3) {
        Com_DPrintf("   snapshot:%i  delta:%i  ping:%i\n", cl->snap.messageNum,
                    cl->snap.deltaNum, cl->snap.ping);
    }

    cl->newSnapshots = qtrue;
}

/* SVC_LOCAL_SNAPSHOTS: one shared entity snapshot, then a player state for each listed local client. */
void CL_ParseLocalSnapshots(localClient_t *lc, msg_t *msg) {
    int i;
    int count;
    int serverTime;
    int snapFlags;
    int unknown4;
    int messageNum;
    int len;
    int n;
    clientConnection_t *clc;
    clientActive_t *cl;
    clSnapshot_t newSnap;

    memset(&newSnap, 0, sizeof(newSnap));
    count = MSG_ReadLong(msg);
    serverTime = MSG_ReadLong(msg);
    snapFlags = MSG_ReadByte(msg);
    messageNum = lc->clc->serverMessageSequence;
    unknown4 = lc->clc->unknown4;

    len = MSG_ReadByte(msg);
    fn_8c076cb4(msg, &newSnap.areamask, len);
    CL_ParsePacketEntities(lc, msg, NULL, &newSnap);

    for (i = 0; i < count; i++) {
        n = MSG_ReadLong(msg);
        clc = g_8c232be0.locals[n].clc;
        cl = g_8c232be0.locals[n].cl;
        clc->reliableAcknowledge = MSG_ReadLong(msg);
        newSnap.serverCommandNum = clc->serverCommandSequence;
        newSnap.serverTime = serverTime;
        newSnap.messageNum = messageNum;
        newSnap.snapFlags = snapFlags;
        newSnap.deltaNum = -1;
        newSnap.valid = qtrue;
        memset(&newSnap.ps, 0, sizeof(newSnap.ps));
        fn_8c0779fc(msg, NULL, &newSnap.ps);
        fn_8c055d78(&cl->snap, &newSnap, sizeof(newSnap));
        cl->newSnapshots = qtrue;
        clc->unknown4 = unknown4;
        clc->serverMessageSequence = messageNum;
    }
}

void CL_SystemInfoChanged(void) {
    char *systemInfo;
    const char *s;
    char key[1024];
    char value[1024];

    systemInfo = g_8c232be0.gameState.stringData + g_8c232be0.gameState.stringOffsets[CS_SYSTEMINFO];
    g_8c232be0.serverId = atoi(Info_ValueForKey(systemInfo, "sv_serverid"));

    if (g_8c232be0.demoplaying) {
        return;
    }

    s = Info_ValueForKey(systemInfo, "cheats");
    if (atoi(s) == 0) {
        Cvar_SetCheatState();
    }

    s = systemInfo;
    while (s) {
        Info_NextPair(&s, key, value);
        if (!key[0]) {
            break;
        }
        Cvar_Set(key, value);
    }
}

void CL_ParseGamestate(localClient_t *lc, msg_t *msg) {
    int i;
    entityState_t *es;
    int newnum;
    entityState_t nullstate;
    int cmd;
    char *s;
    clientActive_t *cl;
    clientConnection_t *clc;

    fn_8c04d8f6(lc);

    cl = lc->cl;
    clc = lc->clc;
    clc->connectPacketCount = 0;

    clc->serverCommandSequence = MSG_ReadLong(msg);

    memset(&g_8c232be0.gameState, 0, sizeof(g_8c232be0.gameState));
    memset(g_8c232be0.entityBaselines, 0, sizeof(g_8c232be0.entityBaselines));
    memset(g_8c232be0.parseEntities, 0, sizeof(g_8c232be0.parseEntities));
    g_8c232be0.parseEntitiesNum = 0;

    g_8c232be0.gameState.dataCount = 1;
    while (1) {
        cmd = MSG_ReadByte(msg);

        if (cmd <= 0) {
            break;
        }

        if (cmd == 3) {
            int len;

            i = fn_8c076b54(msg);
            if (i < 0 || i >= MAX_CONFIGSTRINGS) {
                Com_Error(ERR_DROP, "configstring > MAX_CONFIGSTRINGS");
            }
            s = MSG_ReadString(msg);
            len = strlen(s);

            if (len + 1 + g_8c232be0.gameState.dataCount > MAX_GAMESTATE_CHARS) {
                Com_Error(ERR_DROP, "MAX_GAMESTATE_CHARS exceeded");
            }

            g_8c232be0.gameState.stringOffsets[i] = g_8c232be0.gameState.dataCount;
            fn_8c055d78(g_8c232be0.gameState.stringData + g_8c232be0.gameState.dataCount, s, len + 1);
            g_8c232be0.gameState.dataCount += len + 1;
        } else if (cmd == 4) {
            newnum = fn_8c07692a(msg, GENTITYNUM_BITS);
            if (newnum < 0 || newnum >= MAX_GENTITIES) {
                Com_Error(ERR_DROP, "Baseline number out of range: %i", newnum);
            }
            memset(&nullstate, 0, sizeof(nullstate));
            es = &g_8c232be0.entityBaselines[newnum];
            fn_8c077182(msg, &nullstate, es, newnum);
        } else {
            Com_Error(ERR_DROP, "CL_ParseGamestate: bad command byte");
        }
    }

    CL_SystemInfoChanged();
    cl->serverId = g_8c232be0.serverId;
    lc->state = 6;
}

void CL_ParseCommandString(localClient_t *lc, msg_t *msg) {
    char *s;
    int seq;

    seq = MSG_ReadLong(msg);
    s = MSG_ReadString(msg);

    if (lc->clc->serverCommandSequence >= seq) {
        return;
    }
    lc->clc->serverCommandSequence = seq;

    Q_strncpyz(lc->clc->serverCommands[seq & (MAX_RELIABLE_COMMANDS - 1)], s, 1024);
}

/* svc 9: a server command for the local client whose index starts the message. */
void CL_ParseLocalCommandString(localClient_t *lc, msg_t *msg) {
    char *s;
    int seq;
    localClient_t *other;

    (void)lc;
    other = &g_8c232be0.locals[MSG_ReadLong(msg)];
    seq = MSG_ReadLong(msg);
    s = MSG_ReadString(msg);

    if (other->clc->serverCommandSequence >= seq) {
        return;
    }
    other->clc->serverCommandSequence = seq;

    Q_strncpyz(other->clc->serverCommands[seq & (MAX_RELIABLE_COMMANDS - 1)], s, 1024);
}

void CL_ParseServerMessage(localClient_t *lc, msg_t *msg) {
    int cmd;

    if (g_8c2d4678->integer == 1) {
        Com_DPrintf("%i ", msg->cursize);
    } else if (g_8c2d4678->integer >= 2) {
        Com_DPrintf("------------------\n");
    }

    while (1) {
        if (msg->readcount > msg->cursize) {
            Com_Error(ERR_DROP, "CL_ParseServerMessage: read past end of server message");
            break;
        }

        cmd = MSG_ReadByte(msg);

        if (cmd == -1) {
            SHOWNET(msg, "END OF MESSAGE");
            break;
        }

        if (g_8c2d4678->integer >= 2) {
            SHOWNET(msg, svc_strings[cmd]);
        }

        switch (cmd) {
        case 1:
            break;
        case 5:
            CL_ParseCommandString(lc, msg);
            break;
        case 9:
            CL_ParseLocalCommandString(lc, msg);
            break;
        case 2:
            CL_ParseGamestate(lc, msg);
            break;
        case 7:
            CL_ParseSnapshot(lc, msg);
            break;
        case SVC_LOCAL_SNAPSHOTS:
            CL_ParseLocalSnapshots(lc, msg);
            break;
        default:
            Com_Error(ERR_DROP, "CL_ParseServerMessage: Illegible server message\n");
            break;
        }
    }
}
