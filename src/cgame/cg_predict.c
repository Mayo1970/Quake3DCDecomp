/* cg_predict.c; 1.17 player prediction with the DC split-screen cg pointer. */
#define NULL ((void *)0)
#define qfalse 0
#define qtrue 1
#define ET_ITEM 2
#define ET_PUSH_TRIGGER 8
#define ET_TELEPORT_TRIGGER 9
#define SOLID_BMODEL 0xffffff
#define ENTITYNUM_NONE 1023
#define ENTITYNUM_WORLD 1022
#define PM_NORMAL 0
#define PM_SPECTATOR 2
#define PM_DEAD 3
#define PMF_FOLLOW 4096
#define STAT_HEALTH 0
#define STAT_WEAPONS 2
#define PERS_TEAM 3
#define TEAM_RED 1
#define TEAM_BLUE 2
#define TEAM_SPECTATOR 3
#define PW_FLIGHT 6
#define PW_REDFLAG 7
#define PW_BLUEFLAG 8
#define IT_WEAPON 1
#define EV_JUMP_PAD 13
#define EV_ITEM_PICKUP 19
#define EF_NODRAW 128
#define DF_NO_FOOTSTEPS 32
#define CMD_BACKUP 64
#define CONTENTS_SOLID 1
#define CONTENTS_PLAYERCLIP 0x10000
#define CONTENTS_BODY 0x2000000
#define MASK_PLAYERSOLID (CONTENTS_SOLID | CONTENTS_PLAYERCLIP | CONTENTS_BODY)
#define MAX_ENTITIES_IN_SNAPSHOT 256
#define MAX_TOUCHENTS 32

#define DotProduct(x, y) ((x)[0] * (y)[0] + (x)[1] * (y)[1] + (x)[2] * (y)[2])
#define VectorSubtract(a, b, c) ((c)[0] = (a)[0] - (b)[0], (c)[1] = (a)[1] - (b)[1], (c)[2] = (a)[2] - (b)[2])
#define VectorAdd(a, b, c) ((c)[0] = (a)[0] + (b)[0], (c)[1] = (a)[1] + (b)[1], (c)[2] = (a)[2] + (b)[2])
#define VectorCopy(a, b) ((b)[0] = (a)[0], (b)[1] = (a)[1], (b)[2] = (a)[2])
#define VectorScale(v, s, o) {vec_t _s = (s); (o)[0] = (v)[0] * _s; (o)[1] = (v)[1] * _s; (o)[2] = (v)[2] * _s;}
#define VectorClear(a) ((a)[0] = (a)[1] = (a)[2] = 0)

typedef int qboolean;
typedef int clipHandle_t;
typedef float vec_t;
typedef vec_t vec3_t[3];

typedef struct {
    char pad0[28];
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
    char pad0[432 - 408];
    int miscTime;
    char pad1[640 - 436];
    vec3_t lerpOrigin;
    vec3_t lerpAngles;
} centity_t;

typedef struct {
    int commandTime;
    int pm_type;
    int bobCycle;
    int pm_flags;
    int pm_time;
    vec3_t origin;
    vec3_t velocity;
    char pad0[68 - 44];
    int groundEntityNum;
    char pad1[152 - 72];
    vec3_t viewangles;
    char pad2[184 - 164];
    int stats[16];
    int persistant[16];
    int powerups[16];
    int ammo[16];
    char pad3[444 - 440];
} playerState_t;

typedef struct {
    int serverTime;
    int angles[3];
    int buttons;
    unsigned char weapon;
    signed char forwardmove, rightmove, upmove;
} usercmd_t;

typedef struct {
    vec3_t normal;
    float dist;
    unsigned char type;
    unsigned char signbits;
    unsigned char pad[2];
} cplane_t;

typedef struct {
    qboolean allsolid;
    qboolean startsolid;
    float fraction;
    vec3_t endpos;
    cplane_t plane;
    int surfaceFlags;
    int contents;
    int entityNum;
} trace_t;

typedef struct {
    playerState_t *ps;
    usercmd_t cmd;
    int tracemask;
    int debugLevel;
    qboolean noFootsteps;
    qboolean gauntletHit;
    int numtouch;
    int touchents[MAX_TOUCHENTS];
    vec3_t mins, maxs;
    int watertype;
    int waterlevel;
    float xyspeed;
    void (*trace)(trace_t *results, const vec3_t start, const vec3_t mins, const vec3_t maxs,
                  const vec3_t end, int passEntityNum, int contentMask);
    int (*pointcontents)(const vec3_t point, int passEntityNum);
} pmove_t;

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
    char pad1[48 - 16];
    snapshot_t *snap;
    snapshot_t *nextSnap;
    char pad2[0x19c24 - 56];
    qboolean thisFrameTeleport;
    qboolean nextFrameTeleport;
    int frametime;
    int time;
    int oldTime;
    int physicsTime;
    char pad3[0x19c48 - 0x19c3c];
    qboolean hyperspace;
    playerState_t predictedPlayerState;
    char pad4[0x1a0a0 - 0x19e08];
    qboolean validPPS;
    int predictedErrorTime;
    vec3_t predictedError;
} cg_t;

typedef struct {
    char pad0[8];
    int dmflags;
} cgs_t;

typedef struct {
    char *classname;
    char *pickup_sound;
    char *world_model[4];
    char *icon;
    char *pickup_name;
    int quantity;
    int giType;
    int giTag;
    char *precaches;
    char *sounds;
} gitem_t;

extern cg_t *g_client;
extern cgs_t cgs;
extern centity_t cg_entities[];
extern int clsDemoPlayback;
extern cvar_t *cg_errorDecay;
extern cvar_t *cg_nopredict;
extern cvar_t *cg_showmiss;
extern cvar_t *cg_synchronousClients;
extern cvar_t *cg_predictItems;
extern gitem_t bg_itemlist[];
extern vec3_t vec3_origin;

void Com_DPrintf(const char *fmt, ...);
clipHandle_t CM_InlineModel(int index);
clipHandle_t CM_TempBoxModel(const vec3_t mins, const vec3_t maxs);
int CM_PointContents(const vec3_t p, clipHandle_t model);
int CM_TransformedPointContents(const vec3_t p, clipHandle_t model, const vec3_t origin, const vec3_t angles);
void CM_BoxTrace(trace_t *results, const vec3_t start, const vec3_t end, const vec3_t mins,
                 const vec3_t maxs, clipHandle_t model, int brushmask);
void CM_TransformedBoxTrace(trace_t *results, const vec3_t start, const vec3_t end, const vec3_t mins,
                            const vec3_t maxs, clipHandle_t model, int brushmask,
                            const vec3_t origin, const vec3_t angles);
void BG_EvaluateTrajectory(const trajectory_t *tr, int atTime, vec3_t result);
qboolean BG_PlayerTouchesItem(playerState_t *ps, entityState_t *item, int atTime);
qboolean BG_CanItemBeGrabbed(const entityState_t *ent, const playerState_t *ps);
void BG_AddPredictableEventToPlayerstate(int newEvent, int eventParm, playerState_t *ps);
float LerpAngle(float from, float to, float frac);
float VectorLength(const vec3_t v);
float VectorNormalize2(const vec3_t v, vec3_t out);
void Pmove(pmove_t *pmove);
int CL_GetCurrentCmdNumber(int localNum);
qboolean CL_GetUserCmd(int localNum, int cmdNumber, usercmd_t *ucmd);
void PM_UpdateViewAngles(playerState_t *ps, const usercmd_t *cmd);
void CG_AdjustPositionForMover(const vec3_t in, int moverNum, int fromTime, int toTime, vec3_t out);
void CG_TransitionPlayerState(playerState_t *ps, playerState_t *ops);

static pmove_t cg_pmove;

static int cg_numSolidEntities;
static centity_t *cg_solidEntities[MAX_ENTITIES_IN_SNAPSHOT];
static int cg_numTriggerEntities;
static centity_t *cg_triggerEntities[MAX_ENTITIES_IN_SNAPSHOT];

void CG_BuildSolidList(void)
{
    int i;
    centity_t *cent;
    snapshot_t *snap;
    entityState_t *ent;

    cg_numSolidEntities = 0;
    cg_numTriggerEntities = 0;

    if (g_client->nextSnap && !g_client->nextFrameTeleport && !g_client->thisFrameTeleport) {
        snap = g_client->nextSnap;
    } else {
        snap = g_client->snap;
    }

    for (i = 0; i < snap->numEntities; i++) {
        cent = &cg_entities[snap->entities[i].number];
        ent = &cent->currentState;

        if (ent->eType == ET_ITEM || ent->eType == ET_PUSH_TRIGGER || ent->eType == ET_TELEPORT_TRIGGER) {
            cg_triggerEntities[cg_numTriggerEntities] = cent;
            cg_numTriggerEntities++;
            continue;
        }

        if (cent->nextState.solid) {
            cg_solidEntities[cg_numSolidEntities] = cent;
            cg_numSolidEntities++;
            continue;
        }
    }
}

static void CG_ClipMoveToEntities(const vec3_t start, const vec3_t mins, const vec3_t maxs, const vec3_t end,
                                  int skipNumber, int mask, trace_t *tr)
{
    int i, x, zd, zu;
    trace_t trace;
    entityState_t *ent;
    clipHandle_t cmodel;
    vec3_t bmins, bmaxs;
    vec3_t origin, angles;
    centity_t *cent;

    for (i = 0; i < cg_numSolidEntities; i++) {
        cent = cg_solidEntities[i];
        ent = &cent->currentState;

        if (ent->number == skipNumber) {
            continue;
        }

        if (ent->solid == SOLID_BMODEL) {
            cmodel = CM_InlineModel(ent->modelindex);
            VectorCopy(cent->lerpAngles, angles);
            BG_EvaluateTrajectory(&cent->currentState.pos, g_client->physicsTime, origin);
        } else {
            x = (ent->solid & 255);
            zd = ((ent->solid >> 8) & 255);
            zu = ((ent->solid >> 16) & 255) - 32;

            bmins[0] = bmins[1] = -x;
            bmaxs[0] = bmaxs[1] = x;
            bmins[2] = -zd;
            bmaxs[2] = zu;

            cmodel = CM_TempBoxModel(bmins, bmaxs);
            VectorCopy(vec3_origin, angles);
            VectorCopy(cent->lerpOrigin, origin);
        }

        CM_TransformedBoxTrace(&trace, start, end, mins, maxs, cmodel, mask, origin, angles);

        if (trace.allsolid || trace.fraction < tr->fraction) {
            trace.entityNum = ent->number;
            *tr = trace;
        } else if (trace.startsolid) {
            tr->startsolid = qtrue;
        }
        if (tr->allsolid) {
            return;
        }
    }
}

void CG_Trace(trace_t *result, const vec3_t start, const vec3_t mins, const vec3_t maxs, const vec3_t end,
              int skipNumber, int mask)
{
    trace_t t;

    CM_BoxTrace(&t, start, end, mins, maxs, 0, mask);
    t.entityNum = t.fraction != 1.0 ? ENTITYNUM_WORLD : ENTITYNUM_NONE;
    CG_ClipMoveToEntities(start, mins, maxs, end, skipNumber, mask, &t);

    *result = t;
}

int CG_PointContents(const vec3_t point, int passEntityNum)
{
    int i;
    entityState_t *ent;
    centity_t *cent;
    clipHandle_t cmodel;
    int contents;

    contents = CM_PointContents(point, 0);

    for (i = 0; i < cg_numSolidEntities; i++) {
        cent = cg_solidEntities[i];

        ent = &cent->currentState;

        if (ent->number == passEntityNum) {
            continue;
        }

        if (ent->solid != SOLID_BMODEL) {
            continue;
        }

        cmodel = CM_InlineModel(ent->modelindex);
        if (!cmodel) {
            continue;
        }

        contents |= CM_TransformedPointContents(point, cmodel, ent->origin, ent->angles);
    }

    return contents;
}

static void CG_InterpolatePlayerState(qboolean grabAngles)
{
    float f;
    int i;
    playerState_t *out;
    snapshot_t *prev, *next;

    out = &g_client->predictedPlayerState;
    prev = g_client->snap;
    next = g_client->nextSnap;

    *out = g_client->snap->ps;

    if (grabAngles) {
        usercmd_t cmd;
        int cmdNum;

        cmdNum = CL_GetCurrentCmdNumber(g_client->localNum);
        CL_GetUserCmd(g_client->localNum, cmdNum, &cmd);

        PM_UpdateViewAngles(out, &cmd);
    }

    if (g_client->nextFrameTeleport) {
        return;
    }

    if (!next || next->serverTime <= prev->serverTime) {
        return;
    }

    f = (float)(g_client->time - prev->serverTime) / (next->serverTime - prev->serverTime);

    i = next->ps.bobCycle;
    if (i < prev->ps.bobCycle) {
        i += 256;
    }
    out->bobCycle = prev->ps.bobCycle + f * (i - prev->ps.bobCycle);

    for (i = 0; i < 3; i++) {
        out->origin[i] = prev->ps.origin[i] + f * (next->ps.origin[i] - prev->ps.origin[i]);
        if (!grabAngles) {
            out->viewangles[i] = LerpAngle(prev->ps.viewangles[i], next->ps.viewangles[i], f);
        }
        out->velocity[i] = prev->ps.velocity[i] + f * (next->ps.velocity[i] - prev->ps.velocity[i]);
    }
}

static void CG_TouchItem(centity_t *cent)
{
    gitem_t *item;

    if (!cg_predictItems->integer) {
        return;
    }
    if (!BG_PlayerTouchesItem(&g_client->predictedPlayerState, &cent->currentState, g_client->time)) {
        return;
    }

    if (cent->miscTime == g_client->time) {
        return;
    }

    if (!BG_CanItemBeGrabbed(&cent->currentState, &g_client->predictedPlayerState)) {
        return;
    }

    item = &bg_itemlist[cent->currentState.modelindex];

    if (g_client->predictedPlayerState.persistant[PERS_TEAM] == TEAM_RED && item->giTag == PW_REDFLAG)
        return;
    if (g_client->predictedPlayerState.persistant[PERS_TEAM] == TEAM_BLUE && item->giTag == PW_BLUEFLAG)
        return;

    BG_AddPredictableEventToPlayerstate(EV_ITEM_PICKUP, cent->currentState.modelindex,
                                        &g_client->predictedPlayerState);

    cent->currentState.eFlags |= EF_NODRAW;

    cent->miscTime = g_client->time;

    if (item->giType == IT_WEAPON) {
        g_client->predictedPlayerState.stats[STAT_WEAPONS] |= 1 << item->giTag;
        if (!g_client->predictedPlayerState.ammo[item->giTag]) {
            g_client->predictedPlayerState.ammo[item->giTag] = 1;
        }
    }
}

static void CG_TouchTriggerPrediction(void)
{
    int i;
    trace_t trace;
    entityState_t *ent;
    clipHandle_t cmodel;
    centity_t *cent;
    qboolean spectator;

    if (g_client->predictedPlayerState.stats[STAT_HEALTH] <= 0) {
        return;
    }

    spectator = (g_client->predictedPlayerState.pm_type == PM_SPECTATOR);

    if (g_client->predictedPlayerState.pm_type != PM_NORMAL && !spectator) {
        return;
    }

    for (i = 0; i < cg_numTriggerEntities; i++) {
        cent = cg_triggerEntities[i];
        ent = &cent->currentState;

        if (ent->eType == ET_ITEM && !spectator) {
            CG_TouchItem(cent);
            continue;
        }

        if (ent->solid != SOLID_BMODEL) {
            continue;
        }

        cmodel = CM_InlineModel(ent->modelindex);
        if (!cmodel) {
            continue;
        }

        CM_BoxTrace(&trace, g_client->predictedPlayerState.origin, g_client->predictedPlayerState.origin,
                    cg_pmove.mins, cg_pmove.maxs, cmodel, -1);

        if (!trace.startsolid) {
            continue;
        }

        if (ent->eType == ET_TELEPORT_TRIGGER) {
            g_client->hyperspace = qtrue;
        } else {
            float s;
            vec3_t dir;

            if (spectator) {
                continue;
            }

            if (g_client->predictedPlayerState.powerups[PW_FLIGHT]) {
                continue;
            }

            VectorNormalize2(ent->origin2, dir);
            s = DotProduct(g_client->predictedPlayerState.velocity, dir);
            if (s < 500) {
                BG_AddPredictableEventToPlayerstate(EV_JUMP_PAD, 0, &g_client->predictedPlayerState);
            }
            VectorCopy(ent->origin2, g_client->predictedPlayerState.velocity);
        }
    }
}

void CG_PredictPlayerState(void)
{
    int cmdNum, current;
    playerState_t oldPlayerState;
    qboolean moved;
    usercmd_t oldestCmd;
    usercmd_t latestCmd;

    g_client->hyperspace = qfalse;

    if (!g_client->validPPS) {
        g_client->validPPS = qtrue;
        g_client->predictedPlayerState = g_client->snap->ps;
    }

    if (clsDemoPlayback || (g_client->snap->ps.pm_flags & PMF_FOLLOW)) {
        CG_InterpolatePlayerState(qfalse);
        return;
    }

    if (cg_nopredict->integer || cg_synchronousClients->integer) {
        CG_InterpolatePlayerState(qtrue);
        return;
    }

    cg_pmove.ps = &g_client->predictedPlayerState;
    cg_pmove.trace = CG_Trace;
    cg_pmove.pointcontents = CG_PointContents;
    if (cg_pmove.ps->pm_type == PM_DEAD) {
        cg_pmove.tracemask = MASK_PLAYERSOLID & ~CONTENTS_BODY;
    } else {
        cg_pmove.tracemask = MASK_PLAYERSOLID;
    }
    if (g_client->snap->ps.persistant[PERS_TEAM] == TEAM_SPECTATOR) {
        cg_pmove.tracemask &= ~CONTENTS_BODY;
    }
    cg_pmove.noFootsteps = (cgs.dmflags & DF_NO_FOOTSTEPS) > 0;

    oldPlayerState = g_client->predictedPlayerState;

    current = CL_GetCurrentCmdNumber(g_client->localNum);

    cmdNum = current - CMD_BACKUP + 1;
    CL_GetUserCmd(g_client->localNum, cmdNum, &oldestCmd);
    if (oldestCmd.serverTime > g_client->snap->ps.commandTime
        && oldestCmd.serverTime < g_client->time) {
        if (cg_showmiss->integer) {
            Com_DPrintf("exceeded PACKET_BACKUP on commands\n");
        }
        return;
    }

    CL_GetUserCmd(g_client->localNum, current, &latestCmd);

    if (g_client->nextSnap && !g_client->nextFrameTeleport && !g_client->thisFrameTeleport) {
        g_client->predictedPlayerState = g_client->nextSnap->ps;
        g_client->physicsTime = g_client->nextSnap->serverTime;
    } else {
        g_client->predictedPlayerState = g_client->snap->ps;
        g_client->physicsTime = g_client->snap->serverTime;
    }

    moved = qfalse;
    for (cmdNum = current - CMD_BACKUP + 1; cmdNum <= current; cmdNum++) {
        CL_GetUserCmd(g_client->localNum, cmdNum, &cg_pmove.cmd);

        if (cg_pmove.cmd.serverTime <= g_client->predictedPlayerState.commandTime) {
            continue;
        }

        if (cg_pmove.cmd.serverTime > latestCmd.serverTime) {
            continue;
        }

        if (g_client->predictedPlayerState.commandTime == oldPlayerState.commandTime) {
            vec3_t delta;
            float len;

            if (g_client->thisFrameTeleport) {
                VectorClear(g_client->predictedError);
                if (cg_showmiss->integer) {
                    Com_DPrintf("PredictionTeleport\n");
                }
                g_client->thisFrameTeleport = qfalse;
            } else {
                vec3_t adjusted;
                CG_AdjustPositionForMover(g_client->predictedPlayerState.origin,
                            g_client->predictedPlayerState.groundEntityNum, g_client->physicsTime,
                            g_client->oldTime, adjusted);

                VectorSubtract(oldPlayerState.origin, adjusted, delta);
                len = VectorLength(delta);
                if (len > 0.1) {
                    if (cg_showmiss->integer) {
                        Com_DPrintf("Prediction miss: %f\n", len);
                    }
                    if (cg_errorDecay->integer) {
                        int t;
                        float f;

                        t = g_client->time - g_client->predictedErrorTime;
                        f = (cg_errorDecay->value - t) / cg_errorDecay->value;
                        if (f < 0) {
                            f = 0;
                        }
                        if (f > 0 && cg_showmiss->integer) {
                            Com_DPrintf("Double prediction decay: %f\n", f);
                        }
                        VectorScale(g_client->predictedError, f, g_client->predictedError)
                    } else {
                        VectorClear(g_client->predictedError);
                    }
                    VectorAdd(delta, g_client->predictedError, g_client->predictedError);
                    g_client->predictedErrorTime = g_client->oldTime;
                }
            }
        }

        cg_pmove.gauntletHit = qfalse;

        Pmove(&cg_pmove);

        moved = qtrue;

        CG_TouchTriggerPrediction();
    }

    if (cg_showmiss->integer > 1) {
        Com_DPrintf("[%i : %i] ", cg_pmove.cmd.serverTime, g_client->time);
    }

    if (!moved) {
        if (cg_showmiss->integer) {
            Com_DPrintf("not moved\n");
        }
        return;
    }

    CG_AdjustPositionForMover(g_client->predictedPlayerState.origin, g_client->predictedPlayerState.groundEntityNum,
                g_client->physicsTime, g_client->time, g_client->predictedPlayerState.origin);

    CG_TransitionPlayerState(&g_client->predictedPlayerState, &oldPlayerState);
}
