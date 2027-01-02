/* cg_snapshot.c; 1.17 snapshot transitions, but CG_TransitionSnapshot doesn't check snap or nextSnap for NULL. */
/* CG_ProcessSnapshots ends by saving framecount in cgLastSnapshotStamp. Until framecount changes again, later
   snapshots leave the entities in their lists alone; CG_SetInitialSnapshot always sets them. */
#define NULL ((void *)0)
#define qfalse 0
#define qtrue 1
#define ET_PLAYER 1
#define ET_INVISIBLE 10
#define EF_TELEPORT_BIT 4
#define PMF_FOLLOW 4096
#define SNAPFLAG_NOT_ACTIVE 2
#define SNAPFLAG_SERVERCOUNT 4
#define MAX_ENTITIES_IN_SNAPSHOT 256

typedef int qboolean;
typedef float vec_t;
typedef vec_t vec3_t[3];

typedef struct {
    char pad0[32];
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
    int legsAnim;
    int torsoAnim;
} entityState_t;

typedef struct {
    entityState_t currentState;
    entityState_t nextState;
    int interpolate;
    int currentValid;
    char pad0[0x1a4 - 0x1a0];
    int previousEvent;
    char pad1[0x1ac - 0x1a8];
    int trailTime;
    char pad2[0x280 - 0x1b0];
    vec3_t lerpOrigin;
    vec3_t lerpAngles;
} centity_t;

typedef struct {
    int commandTime;
    int pm_type;
    int bobCycle;
    int pm_flags;
    char pad0[104 - 16];
    int eFlags;
    char pad1[140 - 108];
    int clientNum;
    char pad2[444 - 144];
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
    int clientFrame;
    int processedSnapshotNum;
    int pad0;
    int localNum;
    char pad1[40 - 16];
    int latestSnapshotNum;
    int latestSnapshotTime;
    snapshot_t *snap;
    snapshot_t *nextSnap;
    snapshot_t activeSnapshots[2];
    char pad2[0x19c24 - 56 - 2 * sizeof(snapshot_t)];
    qboolean thisFrameTeleport;
    qboolean nextFrameTeleport;
    int frametime;
    int time;
} cg_t;

typedef struct {
    char pad0[0x98];
    int framecount;
    char pad1[0x8cc - 0x9c];
    int demoplaying;
} clientStatic_t;

extern cg_t *g_client;
extern centity_t cg_entities[];
extern cg_t *cgsCgByClientNum[];
extern int numLocalViews;
extern int cgLastSnapshotStamp;
extern clientStatic_t cls;
extern cvar_t *cg_nopredict;
extern cvar_t *cg_synchronousClients;

void CG_ResetPlayerEntity(centity_t *cent);
void CG_CheckEvents(centity_t *cent);
void BG_PlayerStateToEntityState(playerState_t *ps, entityState_t *s, qboolean snap);
void CG_BuildSolidList(void);
void CG_ExecuteNewServerCommands(int latestSequence);
void CG_Respawn(void);
void CG_TransitionPlayerState(playerState_t *ps, playerState_t *ops);
void CG_AddLagometerSnapshotInfo(snapshot_t *snap);
void ErrorDrop(const char *fmt, ...);
int CL_GetSnapshot(int localClientNum, int snapshotNumber, snapshot_t *snapshot);
void CL_GetCurrentSnapshotNumber(int localClientNum, int *snapshotNumber, int *serverTime);
void CG_ScoresUp_f(cg_t *cg);

static void CG_ResetEntity(centity_t *cent)
{
    cent->previousEvent = 0;

    cent->trailTime = g_client->snap->serverTime;

    cent->lerpOrigin[0] = cent->currentState.origin[0];
    cent->lerpOrigin[1] = cent->currentState.origin[1];
    cent->lerpOrigin[2] = cent->currentState.origin[2];
    cent->lerpAngles[0] = cent->currentState.angles[0];
    cent->lerpAngles[1] = cent->currentState.angles[1];
    cent->lerpAngles[2] = cent->currentState.angles[2];
    if (cent->currentState.eType == ET_PLAYER) {
        CG_ResetPlayerEntity(cent);
    }
}

static void CG_TransitionEntity(centity_t *cent)
{
    if (cgLastSnapshotStamp == cls.framecount) {
        return;
    }
    if ((cent->nextState.eType == ET_PLAYER || cent->nextState.eType == ET_INVISIBLE)
        && numLocalViews > 1 && cgsCgByClientNum[cent->nextState.clientNum]) {
        return;
    }

    cent->currentState = cent->nextState;
    cent->currentValid = qtrue;

    if (!cent->interpolate) {
        CG_ResetEntity(cent);
    }

    cent->interpolate = qfalse;

    CG_CheckEvents(cent);
}

void CG_SetInitialSnapshot(snapshot_t *snap)
{
    int i;
    centity_t *cent;
    entityState_t *state;

    g_client->snap = snap;

    BG_PlayerStateToEntityState(&snap->ps, &cg_entities[snap->ps.clientNum].currentState, qfalse);

    CG_BuildSolidList();

    CG_ExecuteNewServerCommands(snap->serverCommandSequence);

    CG_Respawn();

    for (i = 0; i < g_client->snap->numEntities; i++) {
        state = &g_client->snap->entities[i];
        cent = &cg_entities[state->number];

        cent->currentState = *state;
        cent->interpolate = qfalse;
        cent->currentValid = qtrue;

        CG_ResetEntity(cent);

        CG_CheckEvents(cent);
    }
}

static void CG_TransitionSnapshot(void)
{
    centity_t *cent;
    snapshot_t *oldFrame;
    int i;

    CG_ExecuteNewServerCommands(g_client->nextSnap->serverCommandSequence);

    if (cgLastSnapshotStamp != cls.framecount) {
        for (i = 0; i < g_client->snap->numEntities; i++) {
            cg_entities[g_client->snap->entities[i].number].currentValid = qfalse;
        }
    }

    oldFrame = g_client->snap;
    g_client->snap = g_client->nextSnap;

    BG_PlayerStateToEntityState(&g_client->snap->ps, &cg_entities[g_client->snap->ps.clientNum].currentState, qfalse);
    cg_entities[g_client->snap->ps.clientNum].interpolate = qfalse;

    if (cgLastSnapshotStamp != cls.framecount) {
        for (i = 0; i < g_client->snap->numEntities; i++) {
            cent = &cg_entities[g_client->snap->entities[i].number];
            CG_TransitionEntity(cent);
        }
    }

    g_client->nextSnap = NULL;

    if (oldFrame) {
        playerState_t *ops, *ps;

        ops = &oldFrame->ps;
        ps = &g_client->snap->ps;
        if ((ps->eFlags ^ ops->eFlags) & EF_TELEPORT_BIT) {
            g_client->thisFrameTeleport = qtrue;
        }

        if (cls.demoplaying || (g_client->snap->ps.pm_flags & PMF_FOLLOW)
            || cg_nopredict->integer || cg_synchronousClients->integer) {
            CG_TransitionPlayerState(ps, ops);
        }
    }
}

static void CG_SetNextSnap(snapshot_t *snap)
{
    int num;
    entityState_t *es;
    centity_t *cent;

    g_client->nextSnap = snap;

    BG_PlayerStateToEntityState(&snap->ps, &cg_entities[snap->ps.clientNum].nextState, qfalse);
    cg_entities[g_client->snap->ps.clientNum].interpolate = qtrue;

    if (cgLastSnapshotStamp != cls.framecount) {
        for (num = 0; num < snap->numEntities; num++) {
            es = &snap->entities[num];
            cent = &cg_entities[es->number];

            cent->nextState = *es;

            if (!cent->currentValid || ((cent->currentState.eFlags ^ es->eFlags) & EF_TELEPORT_BIT)) {
                cent->interpolate = qfalse;
            } else {
                cent->interpolate = qtrue;
            }
        }
    }

    if (g_client->snap && ((snap->ps.eFlags ^ g_client->snap->ps.eFlags) & EF_TELEPORT_BIT)) {
        g_client->nextFrameTeleport = qtrue;
    } else {
        g_client->nextFrameTeleport = qfalse;
    }

    if (g_client->nextSnap->ps.clientNum != g_client->snap->ps.clientNum) {
        g_client->nextFrameTeleport = qtrue;
        CG_ScoresUp_f(g_client);
    }

    if ((g_client->nextSnap->snapFlags ^ g_client->snap->snapFlags) & SNAPFLAG_SERVERCOUNT) {
        g_client->nextFrameTeleport = qtrue;
    }

    CG_BuildSolidList();
}

static snapshot_t *CG_ReadNextSnapshot(void)
{
    qboolean r;
    snapshot_t *dest;

    if (g_client->latestSnapshotNum > g_client->processedSnapshotNum + 1000) {
        ErrorDrop("CG_ReadNextSnapshot: way out of range, %i > %i",
            g_client->latestSnapshotNum, g_client->processedSnapshotNum);
    }

    if (g_client->snap == &g_client->activeSnapshots[0]) {
        dest = &g_client->activeSnapshots[1];
    } else {
        dest = &g_client->activeSnapshots[0];
    }

    while (g_client->processedSnapshotNum < g_client->latestSnapshotNum) {
        g_client->processedSnapshotNum++;
        r = CL_GetSnapshot(g_client->localNum, g_client->processedSnapshotNum, dest);

        if (r) {
            CG_AddLagometerSnapshotInfo(dest);
            return dest;
        }

        CG_AddLagometerSnapshotInfo(NULL);
    }

    return NULL;
}

void CG_ProcessSnapshots(void)
{
    snapshot_t *snap;
    int n;

    CL_GetCurrentSnapshotNumber(g_client->localNum, &n, &g_client->latestSnapshotTime);
    if (n != g_client->latestSnapshotNum) {
        if (n < g_client->latestSnapshotNum) {
            ErrorDrop("CG_ProcessSnapshots: n < cg->latestSnapshotNum");
        }
        g_client->latestSnapshotNum = n;
    }

    while (!g_client->snap) {
        snap = CG_ReadNextSnapshot();
        if (!snap) {
            return;
        }

        if (!(snap->snapFlags & SNAPFLAG_NOT_ACTIVE)) {
            CG_SetInitialSnapshot(snap);
        }
    }

    do {
        if (!g_client->nextSnap) {
            snap = CG_ReadNextSnapshot();

            if (!snap) {
                break;
            }

            CG_SetNextSnap(snap);

            if (g_client->nextSnap->serverTime < g_client->snap->serverTime) {
                ErrorDrop("CG_ProcessSnapshots: Server time went backwards");
            }
        }

        if (g_client->time >= g_client->snap->serverTime && g_client->time < g_client->nextSnap->serverTime) {
            break;
        }

        CG_TransitionSnapshot();
    } while (1);

    if (g_client->time < g_client->snap->serverTime) {
        g_client->time = g_client->snap->serverTime;
    }
    if (g_client->nextSnap != NULL && g_client->nextSnap->serverTime <= g_client->time) {
        ErrorDrop("CG_ProcessSnapshots: cg->nextSnap->serverTime <= cg->time");
    }

    cgLastSnapshotStamp = cls.framecount;
}
