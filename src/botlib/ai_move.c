#define strcmp _builtin_strcmp
int strcmp(const char *a, const char *b);
/* be_ai_move.c; the DC build has 16 clients and the older movement code. */
#define MAX_CLIENTS 16
#define PRT_MESSAGE 1
#define PRT_WARNING 2
#define PRT_ERROR 3
#define PRT_FATAL 4
#define PRESENCE_NORMAL 2
#define PRESENCE_CROUCH 4
#define CONTENTS_SOLID 1
#define CONTENTS_PLAYERCLIP 0x10000
#define CONTENTS_LAVA 8
#define CONTENTS_SLIME 16
#define CONTENTS_WATER 32
#define CONTENTS_BODY 0x2000000
#define MOVERESULT_MOVEMENTVIEW 1
#define MOVERESULT_SWIMVIEW 2
#define MOVERESULT_WAITING 4
#define MOVERESULT_MOVEMENTVIEWSET 8
#define MOVERESULT_MOVEMENTWEAPON 16
#define WEAPONINDEX_ROCKET_LAUNCHER 5
#define PITCH 0
#define MOVERESULT_ONTOPOFOBSTACLE 32
#define MOVERESULT_ONTOPOF_FUNCBOB 64
#define MOVERESULT_ONTOPOF_ELEVATOR 128
#define RESULTTYPE_ELEVATORUP 1
#define MOVE_WALK 1
#define MOVE_CROUCH 2
#define MOVE_JUMP 4
#define SE_HITGROUND 1
#define SE_ENTERWATER 4
#define SE_ENTERSLIME 8
#define SE_ENTERLAVA 16
#define SE_HITGROUNDDAMAGE 32
#define PREDICTIONTIME_JUMP 3
#define ENTITYNUM_NONE 1023
#define ENTITYNUM_WORLD 1022
#define MODELTYPE_FUNC_PLAT 1
#define MODELTYPE_FUNC_BOB 2
#define MFL_BARRIERJUMP 1
#define MFL_ONGROUND 2
#define MFL_SWIMMING 4
#define MFL_AGAINSTLADDER 8
#define MFL_WATERJUMP 16
#define MFL_TELEPORTED 32
#define MFL_ACTIVEGRAPPLE 64
#define MFL_GRAPPLERESET 128
#define MFL_WALK 256
#define CMD_HOOKOFF "hookoff"
#define CMD_HOOKON "hookon"
#define MAX_AVOIDREACH 1
#define MAX_EPAIRKEY 128
#define BLERR_NOERROR 0
#define AVOIDREACH_TRIES 4
#define TRAVEL_TELEPORT 10
#define TRAVEL_ELEVATOR 11
#define TRAVEL_WALK 2
#define TRAVEL_CROUCH 3
#define TRAVEL_BARRIERJUMP 4
#define TRAVEL_JUMP 5
#define TRAVEL_LADDER 6
#define TRAVEL_WALKOFFLEDGE 7
#define TRAVEL_SWIM 8
#define TRAVEL_WATERJUMP 9
#define TRAVEL_ROCKETJUMP 12
#define TRAVEL_BFGJUMP 13
#define TRAVEL_GRAPPLEHOOK 14
#define TRAVEL_JUMPPAD 18
#define TRAVEL_FUNCBOB 19
#define TFL_DONOTENTER 0x00800000
#define TFL_JUMPPAD 0x00040000
#define AVOIDREACH_TIME 6
#define MAX_MODELS 256
#define DotProduct(x,y) ((x)[0]*(y)[0]+(x)[1]*(y)[1]+(x)[2]*(y)[2])
#define VectorCopy(a,b) ((b)[0]=(a)[0],(b)[1]=(a)[1],(b)[2]=(a)[2])
#define VectorAdd(a,b,c) ((c)[0]=(a)[0]+(b)[0],(c)[1]=(a)[1]+(b)[1],(c)[2]=(a)[2]+(b)[2])
#define VectorSubtract(a,b,c) ((c)[0]=(a)[0]-(b)[0],(c)[1]=(a)[1]-(b)[1],(c)[2]=(a)[2]-(b)[2])
#define VectorSet(v,x,y,z) ((v)[0]=(x),(v)[1]=(y),(v)[2]=(z))
/* The DC macros copy the scale to a float first, so SHC keeps it in fr0 for fmac. */
#define VectorScale(v,s,o) {float s_ = (s); (o)[0]=(v)[0]*s_; (o)[1]=(v)[1]*s_; (o)[2]=(v)[2]*s_;}
#define VectorMA(v,s,b,o) {float s_ = (s); (o)[0]=(v)[0]+(b)[0]*s_; (o)[1]=(v)[1]+(b)[1]*s_; (o)[2]=(v)[2]+(b)[2]*s_;}

typedef float vec2_t[2];
typedef float vec3_t[3];

typedef struct aas_reachability_s {
    int areanum;
    int facenum;
    int edgenum;
    vec3_t start;
    vec3_t end;
    int traveltype;
    unsigned short traveltime;
} aas_reachability_t;

typedef struct bot_goal_s {
    vec3_t origin;
    int areanum;
    vec3_t mins, maxs;
    int entitynum;
    int number;
    int flags;
    int iteminfo;
} bot_goal_t;

typedef struct aas_trace_s {
    int startsolid;
    float fraction;
    vec3_t endpos;
    int ent;
    int lastarea;
    int area;
    int planenum;
} aas_trace_t;

typedef struct aas_clientmove_s {
    vec3_t endpos;
    vec3_t velocity;
    aas_trace_t trace;
    int presencetype;
    int stopevent;
    float endcontents;
    float time;
    int frames;
} aas_clientmove_t;

typedef struct cplane_s {
    vec3_t normal;
    float dist;
    unsigned char type;
    unsigned char signbits;
    unsigned char pad[2];
} cplane_t;

typedef struct bsp_surface_s {
    char name[16];
    int flags;
    int value;
} bsp_surface_t;

typedef struct bsp_trace_s {
    int allsolid;
    int startsolid;
    float fraction;
    vec3_t endpos;
    cplane_t plane;
    float exp_dist;
    int sidenum;
    bsp_surface_t surface;
    int contents;
    int ent;
} bsp_trace_t;

typedef struct bot_initmove_s {
    vec3_t origin;
    vec3_t velocity;
    vec3_t viewoffset;
    int entitynum;
    int client;
    float thinktime;
    int presencetype;
    vec3_t viewangles;
    int or_moveflags;
} bot_initmove_t;

typedef struct bot_moveresult_s {
    int failure;
    int type;
    int blocked;
    int blockentity;
    int traveltype;
    int flags;
    int weapon;
    vec3_t movedir;
    vec3_t ideal_viewangles;
} bot_moveresult_t;

typedef struct libvar_s {
    char *name;
    char *string;
    int flags;
    int modified;
    float value;
    struct libvar_s *next;
} libvar_t;

typedef struct aas_entityinfo_s {
    int valid;
    int type;
    int flags;
    float ltime;
    float update_time;
    int number;
    vec3_t origin;
    vec3_t angles;
    vec3_t old_origin;
    vec3_t lastvisorigin;
    vec3_t mins;
    vec3_t maxs;
    int groundent;
    int solid;
    int modelindex;
    int modelindex2;
    int frame;
    int event;
    int eventParm;
    int powerups;
    int weapon;
    int legsAnim;
    int torsoAnim;
} aas_entityinfo_t;

typedef struct bot_movestate_s {
    vec3_t origin;
    vec3_t velocity;
    vec3_t viewoffset;
    int entitynum;
    int client;
    float thinktime;
    int presencetype;
    vec3_t viewangles;
    int areanum;
    int lastareanum;
    int lastgoalareanum;
    int lastreachnum;
    vec3_t lastorigin;
    int reachareanum;
    int moveflags;
    int jumpreach;
    float grapplevisible_time;
    float lastgrappledist;
    float reachability_time;
    int avoidreach[MAX_AVOIDREACH];
    float avoidreachtimes[MAX_AVOIDREACH];
    int avoidreachtries[MAX_AVOIDREACH];
} bot_movestate_t;

extern bot_movestate_t *botmovestates[MAX_CLIENTS + 1];
extern int modeltypes[];
extern float sv_maxstep;
extern float sv_maxbarrier;
extern float sv_gravity;
extern int bot_developer;

void BotImport_Print(int type, char *fmt, ...);
void *GetClearedMemory(unsigned long size);
void FreeMemory(void *ptr);
int AAS_PointAreaNum(vec3_t point);
int AAS_AreaReachability(int areanum);
int AAS_TraceAreas(vec3_t start, vec3_t end, int *areas, vec3_t *points, int maxareas);
float VectorLength(const vec3_t v);
void AAS_PresenceTypeBoundingBox(int presencetype, vec3_t mins, vec3_t maxs);
bsp_trace_t AAS_Trace(vec3_t start, vec3_t mins, vec3_t maxs, vec3_t end, int passent, int contentmask);
aas_trace_t AAS_TraceClientBBox(vec3_t start, vec3_t end, int presencetype, int passent);
int AAS_EntityModelindex(int entnum);
int AAS_NextModelReachability(int num, int modelnum);
void AAS_ReachabilityFromNum(int num, aas_reachability_t *reach);
int AAS_Swimming(vec3_t origin);
void AAS_BSPModelMinsMaxsOrigin(int modelnum, vec3_t angles, vec3_t mins, vec3_t maxs, vec3_t origin);
int AAS_OriginOfMoverWithModelNum(int modelnum, vec3_t origin);
int AAS_EntityModelNum(int entnum);
int AAS_NextBSPEntity(int ent);
int AAS_TravelFlagForType(int traveltype);
int AAS_AreaContentsTravelFlags(int areanum);
float AAS_Time(void);
int AAS_AreaDoNotEnter(int areanum);
int AAS_NextAreaReachability(int areanum, int reachnum);
int AAS_AreaTravelTimeToGoalArea(int areanum, vec3_t origin, int goalareanum, int travelflags);
float VectorNormalize(vec3_t v);
#define fabs _builtin_fabsf
float _builtin_fabsf(float);
int AAS_PointContents(vec3_t point);
void EA_Jump(int client);
void EA_Crouch(int client);
void EA_Walk(int client);
float LibVarValue(char *var_name, char *value);
int AAS_OnGround(vec3_t origin, int presencetype, int passent);
int AAS_AgainstLadder(vec3_t origin);
int AAS_AreaJumpPad(int areanum);
void EA_Attack(int client);
void EA_View(int client, vec3_t viewangles);
void EA_SelectWeapon(int client, int weapon);
void EA_Command(int client, char *command);
libvar_t *LibVar(char *var_name, char *value);
int AAS_IndexFromModel(char *modelname);
int AAS_NextEntity(int entnum);
void AAS_EntityInfo(int entnum, aas_entityinfo_t *info);
int VectorCompare(const vec3_t v1, const vec3_t v2);
void EA_DelayedJump(int client);
void AAS_JumpReachRunStart(aas_reachability_t *reach, vec3_t runstart);
void EA_MoveForward(int client);
void EA_MoveUp(int client);
int rand(void);
#define random() (1.0f * rand() / 32767)
#define crandom() (2.0f * random() - 1)
void vectoangles(const vec3_t value1, vec3_t angles);
int AAS_AreaPresenceType(int areanum);
int AAS_HorizontalVelocityForJump(float zvel, vec3_t start, vec3_t end, float *velocity);
float VectorNormalize2(const vec3_t v, vec3_t out);
float VectorLength(const vec3_t v);
int AAS_PredictClientMovement(aas_clientmove_t *move, int entnum, vec3_t origin, int presencetype, int onground,
                              vec3_t velocity, vec3_t cmdmove, int cmdframes, int maxframes, float frametime,
                              int stopevent, int stopareanum, int visualize);
void EA_Move(int client, vec3_t dir, float speed);
int AAS_ValueForBSPEpairKey(int ent, char *key, char *value, int size);
void *memset(void *s, int c, unsigned long n);
int atoi(const char *s);
int abs(int n);

int BotAllocMoveState(void)
{
    int i;

    for (i = 1; i <= MAX_CLIENTS; i++) {
        if (!botmovestates[i]) {
            botmovestates[i] = GetClearedMemory(sizeof(bot_movestate_t));
            return i;
        }
    }
    return 0;
}

void BotFreeMoveState(int handle)
{
    if (handle <= 0 || handle > MAX_CLIENTS) {
        BotImport_Print(PRT_FATAL, "move state handle %d out of range\n", handle);
        return;
    }
    if (!botmovestates[handle]) {
        BotImport_Print(PRT_FATAL, "invalid move state %d\n", handle);
        return;
    }
    FreeMemory(botmovestates[handle]);
    botmovestates[handle] = (void *)0;
}

bot_movestate_t *BotMoveStateFromHandle(int handle)
{
    if (handle <= 0 || handle > MAX_CLIENTS) {
        BotImport_Print(PRT_FATAL, "move state handle %d out of range\n", handle);
        return (void *)0;
    }
    if (!botmovestates[handle]) {
        BotImport_Print(PRT_FATAL, "invalid move state %d\n", handle);
        return (void *)0;
    }
    return botmovestates[handle];
}

void BotInitMoveState(int handle, bot_initmove_t *initmove)
{
    bot_movestate_t *ms;

    ms = BotMoveStateFromHandle(handle);
    if (!ms) return;
    VectorCopy(initmove->origin, ms->origin);
    VectorCopy(initmove->velocity, ms->velocity);
    VectorCopy(initmove->viewoffset, ms->viewoffset);
    ms->entitynum = initmove->entitynum;
    ms->client = initmove->client;
    ms->thinktime = initmove->thinktime;
    ms->presencetype = initmove->presencetype;
    VectorCopy(initmove->viewangles, ms->viewangles);
    ms->moveflags &= ~MFL_ONGROUND;
    if (initmove->or_moveflags & MFL_ONGROUND) ms->moveflags |= MFL_ONGROUND;
    ms->moveflags &= ~MFL_TELEPORTED;
    if (initmove->or_moveflags & MFL_TELEPORTED) ms->moveflags |= MFL_TELEPORTED;
    ms->moveflags &= ~MFL_WATERJUMP;
    if (initmove->or_moveflags & MFL_WATERJUMP) ms->moveflags |= MFL_WATERJUMP;
    ms->moveflags &= ~MFL_WALK;
    if (initmove->or_moveflags & MFL_WALK) ms->moveflags |= MFL_WALK;
}

float AngleDiff(float ang1, float ang2)
{
    float diff;

    diff = ang1 - ang2;
    if (ang1 > ang2) {
        if (diff > 180.0) diff -= 360.0;
    } else {
        if (diff < -180.0) diff += 360.0;
    }
    return diff;
}

int BotFuzzyPointReachabilityArea(vec3_t origin)
{
    int firstareanum, j, x, y, z;
    int areas[10], numareas, areanum, bestareanum;
    float dist, bestdist;
    vec3_t points[10], v, end;

    firstareanum = 0;
    areanum = AAS_PointAreaNum(origin);
    if (areanum) {
        firstareanum = areanum;
        if (AAS_AreaReachability(areanum)) return areanum;
    }
    VectorCopy(origin, end);
    end[2] += 4;
    numareas = AAS_TraceAreas(origin, end, areas, points, 10);
    for (j = 0; j < numareas; j++) {
        if (AAS_AreaReachability(areas[j])) return areas[j];
    }
    bestdist = 999999;
    bestareanum = 0;
    for (z = 1; z >= -1; z -= 1) {
        for (x = 1; x >= -1; x -= 1) {
            for (y = 1; y >= -1; y -= 1) {
                VectorCopy(origin, end);
                end[0] += x * 8;
                end[1] += y * 8;
                end[2] += z * 12;
                numareas = AAS_TraceAreas(origin, end, areas, points, 10);
                for (j = 0; j < numareas; j++) {
                    if (AAS_AreaReachability(areas[j])) {
                        VectorSubtract(points[j], origin, v);
                        dist = VectorLength(v);
                        if (dist < bestdist) {
                            bestareanum = areas[j];
                            bestdist = dist;
                        }
                    }
                    if (!firstareanum) firstareanum = areas[j];
                }
            }
        }
        if (bestareanum) return bestareanum;
    }
    return firstareanum;
}

int BotReachabilityArea(vec3_t origin, int client)
{
    int modelnum, modeltype, reachnum, areanum;
    aas_reachability_t reach;
    vec3_t org, end, mins, maxs, up = {0, 0, 1};
    bsp_trace_t bsptrace;
    aas_trace_t trace;

    AAS_PresenceTypeBoundingBox(PRESENCE_CROUCH, mins, maxs);
    VectorMA(origin, -3, up, end);
    bsptrace = AAS_Trace(origin, mins, maxs, end, client, CONTENTS_SOLID | CONTENTS_PLAYERCLIP);
    if (!bsptrace.startsolid && bsptrace.fraction < 1 && bsptrace.ent != ENTITYNUM_NONE) {
        if (bsptrace.ent == ENTITYNUM_WORLD) {
            return BotFuzzyPointReachabilityArea(origin);
        }
        modelnum = AAS_EntityModelindex(bsptrace.ent);
        modeltype = modeltypes[modelnum];
        if (modeltype == MODELTYPE_FUNC_PLAT || modeltype == MODELTYPE_FUNC_BOB) {
            reachnum = AAS_NextModelReachability(0, modelnum);
            if (reachnum) {
                AAS_ReachabilityFromNum(reachnum, &reach);
                return reach.areanum;
            }
        }
        if (AAS_Swimming(origin)) {
            return BotFuzzyPointReachabilityArea(origin);
        }
        areanum = BotFuzzyPointReachabilityArea(origin);
        if (areanum && AAS_AreaReachability(areanum)) return areanum;
        VectorCopy(origin, org);
        VectorCopy(org, end);
        end[2] -= 800;
        trace = AAS_TraceClientBBox(org, end, PRESENCE_CROUCH, -1);
        if (!trace.startsolid) {
            VectorCopy(trace.endpos, org);
        }
        return BotFuzzyPointReachabilityArea(org);
    }
    return BotFuzzyPointReachabilityArea(origin);
}

int BotOnMover(vec3_t origin, int entnum, aas_reachability_t *reach)
{
    int i, modelnum;
    vec3_t mins, maxs, modelorigin, org, end;
    vec3_t angles = {0, 0, 0};
    vec3_t boxmins = {-16, -16, -8}, boxmaxs = {16, 16, 8};
    bsp_trace_t trace;

    modelnum = reach->facenum & 0x0000FFFF;
    AAS_BSPModelMinsMaxsOrigin(modelnum, angles, mins, maxs, (void *)0);
    if (!AAS_OriginOfMoverWithModelNum(modelnum, modelorigin)) {
        BotImport_Print(PRT_MESSAGE, "no entity with model %d\n", modelnum);
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if (origin[i] > modelorigin[i] + maxs[i] + 16) return 0;
        if (origin[i] < modelorigin[i] + mins[i] - 16) return 0;
    }
    VectorCopy(origin, org);
    org[2] += 24;
    VectorCopy(origin, end);
    end[2] -= 48;
    trace = AAS_Trace(org, boxmins, boxmaxs, end, entnum, CONTENTS_SOLID | CONTENTS_PLAYERCLIP);
    if (!trace.startsolid && !trace.allsolid) {
        if (trace.ent != ENTITYNUM_NONE && AAS_EntityModelNum(trace.ent) == modelnum) {
            return 1;
        }
    }
    return 0;
}

int MoverDown(aas_reachability_t *reach)
{
    int modelnum;
    vec3_t mins, maxs, origin;
    vec3_t angles = {0, 0, 0};

    modelnum = reach->facenum & 0x0000FFFF;
    AAS_BSPModelMinsMaxsOrigin(modelnum, angles, mins, maxs, origin);
    if (!AAS_OriginOfMoverWithModelNum(modelnum, origin)) {
        BotImport_Print(PRT_MESSAGE, "no entity with model %d\n", modelnum);
        return 0;
    }
    if (origin[2] + maxs[2] < reach->start[2]) return 1;
    return 0;
}

void BotSetBrushModelTypes(void)
{
    int ent, modelnum;
    char classname[MAX_EPAIRKEY], model[MAX_EPAIRKEY];

    memset(modeltypes, 0, MAX_MODELS * sizeof(int));
    for (ent = AAS_NextBSPEntity(0); ent; ent = AAS_NextBSPEntity(ent)) {
        if (!AAS_ValueForBSPEpairKey(ent, "classname", classname, MAX_EPAIRKEY)) continue;
        if (!AAS_ValueForBSPEpairKey(ent, "model", model, MAX_EPAIRKEY)) continue;
        if (model[0]) modelnum = atoi(model + 1);
        else modelnum = 0;
        if (modelnum < 0 || modelnum > MAX_MODELS) {
            BotImport_Print(PRT_MESSAGE, "entity %s model number out of range\n", classname);
            continue;
        }
        if (!strcmp(classname, "func_bobbing")) modeltypes[modelnum] = MODELTYPE_FUNC_BOB;
        else if (!strcmp(classname, "func_plat")) modeltypes[modelnum] = MODELTYPE_FUNC_PLAT;
    }
}

int BotOnTopOfEntity(bot_movestate_t *ms)
{
    vec3_t mins, maxs, end, up = {0, 0, 1};
    bsp_trace_t trace;

    AAS_PresenceTypeBoundingBox(ms->presencetype, mins, maxs);
    VectorMA(ms->origin, -3, up, end);
    trace = AAS_Trace(ms->origin, mins, maxs, end, ms->entitynum, CONTENTS_SOLID | CONTENTS_PLAYERCLIP);
    if (!trace.startsolid && (trace.ent != ENTITYNUM_WORLD && trace.ent != ENTITYNUM_NONE)) {
        return trace.ent;
    }
    return -1;
}

int BotValidTravel(vec3_t origin, aas_reachability_t *reach, int travelflags)
{
    (void)origin;
    if (AAS_TravelFlagForType(reach->traveltype) & ~travelflags) return 0;
    if (AAS_AreaContentsTravelFlags(reach->areanum) & ~travelflags) return 0;
    return 1;
}

void BotAddToAvoidReach(bot_movestate_t *ms, int number, float avoidtime)
{
    int i;

    for (i = 0; i < MAX_AVOIDREACH; i++) {
        if (ms->avoidreach[i] == number) {
            if (ms->avoidreachtimes[i] > AAS_Time()) ms->avoidreachtries[i]++;
            else ms->avoidreachtries[i] = 1;
            ms->avoidreachtimes[i] = AAS_Time() + avoidtime;
            return;
        }
    }
    for (i = 0; i < MAX_AVOIDREACH; i++) {
        if (ms->avoidreachtimes[i] < AAS_Time()) {
            ms->avoidreach[i] = number;
            ms->avoidreachtimes[i] = AAS_Time() + avoidtime;
            ms->avoidreachtries[i] = 1;
            return;
        }
    }
}

int BotGetReachabilityToGoal(vec3_t origin, int areanum, int lastgoalareanum, int lastareanum,
                             int *avoidreach, float *avoidreachtimes, int *avoidreachtries,
                             bot_goal_t *goal, int travelflags, int movetravelflags)
{
    int i, t, besttime, bestreachnum, reachnum;
    aas_reachability_t reach;

    if (!areanum) return 0;
    if (AAS_AreaDoNotEnter(areanum) || AAS_AreaDoNotEnter(goal->areanum)) {
        travelflags |= TFL_DONOTENTER;
        movetravelflags |= TFL_DONOTENTER;
    }
    besttime = 0;
    bestreachnum = 0;
    for (reachnum = AAS_NextAreaReachability(areanum, 0); reachnum;
         reachnum = AAS_NextAreaReachability(areanum, reachnum)) {
        for (i = 0; i < MAX_AVOIDREACH; i++) {
            if (avoidreach[i] == reachnum && avoidreachtimes[i] >= AAS_Time()) break;
        }
        if (i != MAX_AVOIDREACH && avoidreachtries[i] > AVOIDREACH_TRIES) continue;
        AAS_ReachabilityFromNum(reachnum, &reach);
        if (lastgoalareanum == goal->areanum && reach.areanum == lastareanum) continue;
        if (!BotValidTravel(origin, &reach, movetravelflags)) continue;
        t = AAS_AreaTravelTimeToGoalArea(reach.areanum, reach.end, goal->areanum, travelflags);
        if (!t) continue;
        t += reach.traveltime;
        if (!besttime || t < besttime) {
            besttime = t;
            bestreachnum = reachnum;
        }
    }
    return bestreachnum;
}

int BotAddToTarget(vec3_t start, vec3_t end, float maxdist, float *dist, vec3_t target)
{
    vec3_t dir;
    float curdist;

    VectorSubtract(end, start, dir);
    curdist = VectorNormalize(dir);
    if (*dist + curdist < maxdist) {
        VectorCopy(end, target);
        *dist += curdist;
        return 0;
    } else {
        VectorMA(start, maxdist - *dist, dir, target);
        *dist = maxdist;
        return 1;
    }
}

int BotMovementViewTarget(int movestate, bot_goal_t *goal, int travelflags, float lookahead, vec3_t target)
{
    aas_reachability_t reach;
    int reachnum, lastareanum;
    bot_movestate_t *ms;
    vec3_t end;
    float dist;

    ms = BotMoveStateFromHandle(movestate);
    if (!ms) return 0;
    reachnum = 0;
    if (!ms->lastreachnum || !goal) return 0;
    reachnum = ms->lastreachnum;
    VectorCopy(ms->origin, end);
    lastareanum = ms->lastareanum;
    dist = 0;
    while (reachnum && dist < lookahead) {
        AAS_ReachabilityFromNum(reachnum, &reach);
        if (BotAddToTarget(end, reach.start, lookahead, &dist, target)) return 1;
        if (reach.traveltype == TRAVEL_TELEPORT) return 1;
        if (reach.traveltype != TRAVEL_JUMPPAD &&
            reach.traveltype != TRAVEL_ELEVATOR &&
            reach.traveltype != TRAVEL_FUNCBOB) {
            if (BotAddToTarget(reach.start, reach.end, lookahead, &dist, target)) return 1;
        }
        reachnum = BotGetReachabilityToGoal(reach.end, reach.areanum,
                                            ms->lastgoalareanum, lastareanum,
                                            ms->avoidreach, ms->avoidreachtimes, ms->avoidreachtries,
                                            goal, travelflags, travelflags);
        VectorCopy(reach.end, end);
        lastareanum = reach.areanum;
        if (lastareanum == goal->areanum) {
            BotAddToTarget(reach.end, goal->origin, lookahead, &dist, target);
            return 1;
        }
    }
    return 0;
}

int BotVisible(int ent, vec3_t eye, vec3_t target)
{
    bsp_trace_t trace;

    trace = AAS_Trace(eye, (void *)0, (void *)0, target, ent, CONTENTS_SOLID | CONTENTS_PLAYERCLIP);
    if (trace.fraction >= 1) return 1;
    return 0;
}

int BotPredictVisiblePosition(vec3_t origin, int areanum, bot_goal_t *goal, int travelflags, vec3_t target)
{
    aas_reachability_t reach;
    int reachnum, lastgoalareanum, lastareanum, i;
    int avoidreach[MAX_AVOIDREACH];
    float avoidreachtimes[MAX_AVOIDREACH];
    int avoidreachtries[MAX_AVOIDREACH];
    vec3_t end;

    if (!goal) return 0;
    if (!areanum) return 0;
    if (!goal->areanum) return 0;
    memset(avoidreach, 0, MAX_AVOIDREACH * sizeof(int));
    lastgoalareanum = goal->areanum;
    lastareanum = areanum;
    VectorCopy(origin, end);
    for (i = 0; i < 20 && (areanum != goal->areanum); i++) {
        reachnum = BotGetReachabilityToGoal(end, areanum,
                                            lastgoalareanum, lastareanum,
                                            avoidreach, avoidreachtimes, avoidreachtries,
                                            goal, travelflags, travelflags);
        if (!reachnum) return 0;
        AAS_ReachabilityFromNum(reachnum, &reach);
        if (BotVisible(goal->entitynum, goal->origin, reach.start)) {
            VectorCopy(reach.start, target);
            return 1;
        }
        if (BotVisible(goal->entitynum, goal->origin, reach.end)) {
            VectorCopy(reach.end, target);
            return 1;
        }
        if (reach.areanum == goal->areanum) {
            VectorCopy(reach.end, target);
            return 1;
        }
        lastareanum = areanum;
        areanum = reach.areanum;
        VectorCopy(reach.end, end);
    }
    return 0;
}

void MoverBottomCenter(aas_reachability_t *reach, vec3_t bottomcenter)
{
    int modelnum;
    vec3_t mins, maxs, origin, mids;
    vec3_t angles = {0, 0, 0};

    modelnum = reach->facenum & 0x0000FFFF;
    AAS_BSPModelMinsMaxsOrigin(modelnum, angles, mins, maxs, origin);
    if (!AAS_OriginOfMoverWithModelNum(modelnum, origin)) {
        BotImport_Print(PRT_MESSAGE, "no entity with model %d\n", modelnum);
    }
    VectorAdd(mins, maxs, mids);
    VectorMA(origin, 0.5, mids, bottomcenter);
    bottomcenter[2] = reach->start[2];
}

float BotGapDistance(vec3_t origin, vec3_t hordir, int entnum)
{
    float dist, startz;
    vec3_t start, end;
    aas_trace_t trace;

    startz = origin[2];
    {
        VectorCopy(origin, start);
        VectorCopy(origin, end);
        end[2] -= 60;
        trace = AAS_TraceClientBBox(start, end, PRESENCE_CROUCH, entnum);
        if (trace.fraction >= 1) return 1;
        startz = trace.endpos[2] + 1;
    }
    for (dist = 8; dist <= 100; dist += 8) {
        VectorMA(origin, dist, hordir, start);
        start[2] = startz + 24;
        VectorCopy(start, end);
        end[2] -= 48 + sv_maxbarrier;
        trace = AAS_TraceClientBBox(start, end, PRESENCE_CROUCH, entnum);
        if (!trace.startsolid) {
            if (trace.endpos[2] < startz - sv_maxstep - 8) {
                VectorCopy(trace.endpos, end);
                end[2] -= 20;
                if (AAS_PointContents(end) & CONTENTS_WATER) break;
                return dist;
            }
            startz = trace.endpos[2];
        }
    }
    return 0;
}

int BotCheckBarrierJump(bot_movestate_t *ms, vec3_t dir, float speed)
{
    vec3_t start, hordir, end;
    aas_trace_t trace;

    VectorCopy(ms->origin, end);
    end[2] += sv_maxbarrier;
    trace = AAS_TraceClientBBox(ms->origin, end, PRESENCE_NORMAL, ms->entitynum);
    if (trace.startsolid) return 0;
    if (trace.endpos[2] - ms->origin[2] < sv_maxstep) return 0;
    hordir[0] = dir[0];
    hordir[1] = dir[1];
    hordir[2] = 0;
    VectorNormalize(hordir);
    VectorMA(ms->origin, ms->thinktime * speed * 0.5, hordir, end);
    VectorCopy(trace.endpos, start);
    end[2] = trace.endpos[2];
    trace = AAS_TraceClientBBox(start, end, PRESENCE_NORMAL, ms->entitynum);
    if (trace.startsolid) return 0;
    VectorCopy(trace.endpos, start);
    VectorCopy(trace.endpos, end);
    end[2] = ms->origin[2];
    trace = AAS_TraceClientBBox(start, end, PRESENCE_NORMAL, ms->entitynum);
    if (trace.startsolid) return 0;
    if (trace.fraction >= 1.0) return 0;
    if (trace.endpos[2] - ms->origin[2] < sv_maxstep) return 0;
    EA_Jump(ms->client);
    EA_Move(ms->client, hordir, speed);
    ms->moveflags |= MFL_BARRIERJUMP;
    return 1;
}

int BotSwimInDirection(bot_movestate_t *ms, vec3_t dir, float speed, int type)
{
    vec3_t normdir;

    (void)type;
    VectorCopy(dir, normdir);
    VectorNormalize(normdir);
    EA_Move(ms->client, normdir, speed);
    return 1;
}

int BotWalkInDirection(bot_movestate_t *ms, vec3_t dir, float speed, int type)
{
    vec3_t hordir, cmdmove, velocity, tmpdir, origin;
    int presencetype, maxframes, cmdframes, stopevent;
    aas_clientmove_t move;
    float dist;

    if (ms->moveflags & MFL_ONGROUND) {
        if (BotCheckBarrierJump(ms, dir, speed)) return 1;
        ms->moveflags &= ~MFL_BARRIERJUMP;
        if ((type & MOVE_CROUCH) && !(type & MOVE_JUMP)) presencetype = PRESENCE_CROUCH;
        else presencetype = PRESENCE_NORMAL;
        hordir[0] = dir[0];
        hordir[1] = dir[1];
        hordir[2] = 0;
        VectorNormalize(hordir);
        if (!(type & MOVE_JUMP)) {
            if (BotGapDistance(ms->origin, hordir, ms->entitynum) > 0) type |= MOVE_JUMP;
        }
        VectorScale(hordir, speed, cmdmove);
        VectorCopy(ms->velocity, velocity);
        if (type & MOVE_JUMP) {
            cmdmove[2] = 400;
            maxframes = PREDICTIONTIME_JUMP / 0.1;
            cmdframes = 1;
            stopevent = SE_HITGROUND | SE_HITGROUNDDAMAGE | SE_ENTERWATER | SE_ENTERSLIME | SE_ENTERLAVA;
        } else {
            maxframes = 2;
            cmdframes = 2;
            stopevent = SE_HITGROUNDDAMAGE | SE_ENTERWATER | SE_ENTERSLIME | SE_ENTERLAVA;
        }
        VectorCopy(ms->origin, origin);
        origin[2] += 0.5;
        AAS_PredictClientMovement(&move, ms->entitynum, origin, presencetype, 1,
                                  velocity, cmdmove, cmdframes, maxframes, 0.1f,
                                  stopevent, 0, 0);
        if (move.frames >= maxframes && (type & MOVE_JUMP)) return 0;
        if (move.stopevent & (SE_ENTERSLIME | SE_ENTERLAVA | SE_HITGROUNDDAMAGE)) return 0;
        if (move.stopevent & SE_HITGROUND) {
            VectorNormalize2(move.velocity, tmpdir);
            dist = BotGapDistance(move.endpos, tmpdir, ms->entitynum);
            if (dist > 0) return 0;
            dist = BotGapDistance(move.endpos, hordir, ms->entitynum);
            if (dist > 0) return 0;
        }
        tmpdir[0] = move.endpos[0] - ms->origin[0];
        tmpdir[1] = move.endpos[1] - ms->origin[1];
        tmpdir[2] = 0;
        if (VectorLength(tmpdir) < speed * ms->thinktime * 0.5) return 0;
        if (type & MOVE_JUMP) EA_Jump(ms->client);
        if (type & MOVE_CROUCH) EA_Crouch(ms->client);
        EA_Move(ms->client, hordir, speed);
        return 1;
    } else {
        if (ms->moveflags & MFL_BARRIERJUMP) {
            if (ms->velocity[2] < 50) {
                EA_Move(ms->client, dir, speed);
            }
        }
        return 1;
    }
}

int BotMoveInDirection(int movestate, vec3_t dir, float speed, int type)
{
    bot_movestate_t *ms;

    ms = BotMoveStateFromHandle(movestate);
    if (!ms) return 0;
    if (AAS_Swimming(ms->origin)) {
        return BotSwimInDirection(ms, dir, speed, type);
    } else {
        return BotWalkInDirection(ms, dir, speed, type);
    }
}

int Intersection(vec2_t p1, vec2_t p2, vec2_t p3, vec2_t p4, vec2_t out)
{
    float x1, dx1, dy1, x2, dx2, dy2, d;

    dx1 = p2[0] - p1[0];
    dy1 = p2[1] - p1[1];
    dx2 = p4[0] - p3[0];
    dy2 = p4[1] - p3[1];
    d = dy1 * dx2 - dx1 * dy2;
    if (d != 0) {
        x1 = p1[1] * dx1 - p1[0] * dy1;
        x2 = p3[1] * dx2 - p3[0] * dy2;
        out[0] = (int)((dx1 * x2 - dx2 * x1) / d);
        out[1] = (int)((dy1 * x2 - dy2 * x1) / d);
        return 1;
    } else {
        return 0;
    }
}

void BotCheckBlocked(bot_movestate_t *ms, vec3_t dir, int checkbottom, bot_moveresult_t *result)
{
    vec3_t mins, maxs, end, up = {0, 0, 1};
    bsp_trace_t trace;

    AAS_PresenceTypeBoundingBox(ms->presencetype, mins, maxs);
    if (fabs(DotProduct(dir, up)) < 0.7) {
        mins[2] += sv_maxstep;
        maxs[2] -= 10;
    }
    VectorMA(ms->origin, 3, dir, end);
    trace = AAS_Trace(ms->origin, mins, maxs, end, ms->entitynum, CONTENTS_SOLID | CONTENTS_PLAYERCLIP | CONTENTS_BODY);
    if (!trace.startsolid && (trace.ent != ENTITYNUM_WORLD && trace.ent != ENTITYNUM_NONE)) {
        result->blocked = 1;
        result->blockentity = trace.ent;
    } else if (checkbottom && !AAS_AreaReachability(ms->areanum)) {
        AAS_PresenceTypeBoundingBox(ms->presencetype, mins, maxs);
        VectorMA(ms->origin, -3, up, end);
        trace = AAS_Trace(ms->origin, mins, maxs, end, ms->entitynum, CONTENTS_SOLID | CONTENTS_PLAYERCLIP);
        if (!trace.startsolid && (trace.ent != ENTITYNUM_WORLD && trace.ent != ENTITYNUM_NONE)) {
            result->blocked = 1;
            result->blockentity = trace.ent;
            result->flags |= MOVERESULT_ONTOPOFOBSTACLE;
        }
    }
}

void BotClearMoveResult(bot_moveresult_t *moveresult)
{
    moveresult->failure = 0;
    moveresult->type = 0;
    moveresult->blocked = 0;
    moveresult->blockentity = 0;
    moveresult->traveltype = 0;
    moveresult->flags = 0;
}

bot_moveresult_t BotTravel_Walk(bot_movestate_t *ms, aas_reachability_t *reach)
{
    float dist, speed;
    vec3_t hordir;
    bot_moveresult_t result;

    BotClearMoveResult(&result);
    hordir[0] = reach->start[0] - ms->origin[0];
    hordir[1] = reach->start[1] - ms->origin[1];
    hordir[2] = 0;
    dist = VectorNormalize(hordir);
    BotCheckBlocked(ms, hordir, 1, &result);
    if (dist < 10) {
        hordir[0] = reach->end[0] - ms->origin[0];
        hordir[1] = reach->end[1] - ms->origin[1];
        hordir[2] = 0;
        dist = VectorNormalize(hordir);
    }
    if (!(AAS_AreaPresenceType(reach->areanum) & PRESENCE_NORMAL)) {
        if (dist < 20) EA_Crouch(ms->client);
    }
    dist = BotGapDistance(ms->origin, hordir, ms->entitynum);
    if (ms->moveflags & MFL_WALK) {
        if (dist > 0) speed = 200 - (180 - 1 * dist);
        else speed = 200;
        EA_Walk(ms->client);
    } else {
        if (dist > 0) speed = 400 - (360 - 2 * dist);
        else speed = 400;
    }
    EA_Move(ms->client, hordir, speed);
    VectorCopy(hordir, result.movedir);
    return result;
}

bot_moveresult_t BotFinishTravel_Walk(bot_movestate_t *ms, aas_reachability_t *reach)
{
    vec3_t hordir;
    float dist, speed;
    bot_moveresult_t result;

    BotClearMoveResult(&result);
    hordir[0] = reach->end[0] - ms->origin[0];
    hordir[1] = reach->end[1] - ms->origin[1];
    hordir[2] = 0;
    dist = VectorNormalize(hordir);
    if (dist > 100) dist = 100;
    speed = 400 - (400 - 3 * dist);
    EA_Move(ms->client, hordir, speed);
    VectorCopy(hordir, result.movedir);
    return result;
}

bot_moveresult_t BotTravel_Crouch(bot_movestate_t *ms, aas_reachability_t *reach)
{
    float speed;
    vec3_t hordir;
    bot_moveresult_t result;

    BotClearMoveResult(&result);
    speed = 400;
    hordir[0] = reach->end[0] - ms->origin[0];
    hordir[1] = reach->end[1] - ms->origin[1];
    hordir[2] = 0;
    VectorNormalize(hordir);
    BotCheckBlocked(ms, hordir, 1, &result);
    EA_Crouch(ms->client);
    EA_Move(ms->client, hordir, speed);
    VectorCopy(hordir, result.movedir);
    return result;
}

bot_moveresult_t BotTravel_BarrierJump(bot_movestate_t *ms, aas_reachability_t *reach)
{
    float dist, speed;
    vec3_t hordir;
    bot_moveresult_t result;

    BotClearMoveResult(&result);
    hordir[0] = reach->start[0] - ms->origin[0];
    hordir[1] = reach->start[1] - ms->origin[1];
    hordir[2] = 0;
    dist = VectorNormalize(hordir);
    BotCheckBlocked(ms, hordir, 1, &result);
    if (dist < 9) {
        EA_Jump(ms->client);
    } else {
        if (dist > 60) dist = 60;
        speed = 360 - (360 - 6 * dist);
        EA_Move(ms->client, hordir, speed);
    }
    VectorCopy(hordir, result.movedir);
    return result;
}

bot_moveresult_t BotFinishTravel_BarrierJump(bot_movestate_t *ms, aas_reachability_t *reach)
{
    float dist, speed;
    vec3_t hordir;
    bot_moveresult_t result;

    BotClearMoveResult(&result);
    if (ms->velocity[2] < 250) {
        hordir[0] = reach->end[0] - ms->origin[0];
        hordir[1] = reach->end[1] - ms->origin[1];
        hordir[2] = 0;
        dist = VectorNormalize(hordir);
        BotCheckBlocked(ms, hordir, 1, &result);
        if (dist > 60) dist = 60;
        speed = 360 - (360 - 6 * dist);
        EA_Move(ms->client, hordir, speed);
        VectorCopy(hordir, result.movedir);
    }
    return result;
}

bot_moveresult_t BotTravel_Swim(bot_movestate_t *ms, aas_reachability_t *reach)
{
    vec3_t dir;
    bot_moveresult_t result;

    BotClearMoveResult(&result);
    VectorSubtract(reach->start, ms->origin, dir);
    VectorNormalize(dir);
    BotCheckBlocked(ms, dir, 1, &result);
    EA_Move(ms->client, dir, 400);
    VectorCopy(dir, result.movedir);
    vectoangles(dir, result.ideal_viewangles);
    result.flags |= MOVERESULT_SWIMVIEW;
    return result;
}

bot_moveresult_t BotTravel_WaterJump(bot_movestate_t *ms, aas_reachability_t *reach)
{
    vec3_t dir, hordir;
    float dist;
    bot_moveresult_t result;

    BotClearMoveResult(&result);
    VectorSubtract(reach->end, ms->origin, dir);
    VectorCopy(dir, hordir);
    hordir[2] = 0;
    dir[2] += 15 + crandom() * 40;
    VectorNormalize(dir);
    dist = VectorNormalize(hordir);
    EA_MoveForward(ms->client);
    if (dist < 40) EA_MoveUp(ms->client);
    vectoangles(dir, result.ideal_viewangles);
    result.flags |= MOVERESULT_MOVEMENTVIEW;
    VectorCopy(dir, result.movedir);
    return result;
}

bot_moveresult_t BotFinishTravel_WaterJump(bot_movestate_t *ms, aas_reachability_t *reach)
{
    vec3_t dir, pnt;
    float dist;
    bot_moveresult_t result;

    BotClearMoveResult(&result);
    if (ms->moveflags & MFL_WATERJUMP) return result;
    VectorCopy(ms->origin, pnt);
    pnt[2] -= 32;
    if (!(AAS_PointContents(pnt) & (CONTENTS_LAVA | CONTENTS_SLIME | CONTENTS_WATER))) return result;
    VectorSubtract(reach->end, ms->origin, dir);
    dir[0] += crandom() * 10;
    dir[1] += crandom() * 10;
    dir[2] += 70 + crandom() * 10;
    dist = VectorNormalize(dir);
    (void)dist;
    EA_Move(ms->client, dir, 400);
    vectoangles(dir, result.ideal_viewangles);
    result.flags |= MOVERESULT_MOVEMENTVIEW;
    VectorCopy(dir, result.movedir);
    return result;
}

bot_moveresult_t BotTravel_WalkOffLedge(bot_movestate_t *ms, aas_reachability_t *reach)
{
    vec3_t hordir, dir;
    float dist, speed, reachhordist;
    bot_moveresult_t result;

    BotClearMoveResult(&result);
    VectorSubtract(reach->start, ms->origin, dir);
    VectorNormalize(dir);
    BotCheckBlocked(ms, dir, 1, &result);
    VectorSubtract(reach->end, reach->start, dir);
    dir[2] = 0;
    reachhordist = VectorLength(dir);
    hordir[0] = reach->start[0] - ms->origin[0];
    hordir[1] = reach->start[1] - ms->origin[1];
    hordir[2] = 0;
    dist = VectorNormalize(hordir);
    if (dist < 48) {
        hordir[0] = reach->end[0] - ms->origin[0];
        hordir[1] = reach->end[1] - ms->origin[1];
        hordir[2] = 0;
        VectorNormalize(hordir);
        if (reachhordist < 20) {
            speed = 100;
        } else if (!AAS_HorizontalVelocityForJump(0, reach->start, reach->end, &speed)) {
            speed = 400;
        }
    } else {
        if (reachhordist < 20) {
            if (dist > 64) dist = 64;
            speed = 400 - (256 - 4 * dist);
        } else {
            speed = 400;
        }
    }
    BotCheckBlocked(ms, hordir, 1, &result);
    EA_Move(ms->client, hordir, speed);
    VectorCopy(hordir, result.movedir);
    return result;
}

int BotAirControl(vec3_t origin, vec3_t velocity, vec3_t goal, vec3_t dir, float *speed)
{
    vec3_t org, vel;
    float dist;
    int i;

    VectorCopy(origin, org);
    VectorScale(velocity, 0.1, vel);
    for (i = 0; i < 50; i++) {
        vel[2] -= sv_gravity * 0.01;
        if (vel[2] < 0 && org[2] + vel[2] < goal[2]) {
            VectorScale(vel, (goal[2] - org[2]) / vel[2], vel);
            VectorAdd(org, vel, org);
            VectorSubtract(goal, org, dir);
            dist = VectorNormalize(dir);
            if (dist > 32) dist = 32;
            *speed = 400 - (400 - 13 * dist);
            return 1;
        } else {
            VectorAdd(org, vel, org);
        }
    }
    VectorSet(dir, 0, 0, 0);
    *speed = 400;
    return 0;
}

bot_moveresult_t BotFinishTravel_WalkOffLedge(bot_movestate_t *ms, aas_reachability_t *reach)
{
    vec3_t dir, hordir, end, v;
    float dist, speed;
    bot_moveresult_t result;

    BotClearMoveResult(&result);
    VectorSubtract(reach->end, ms->origin, dir);
    BotCheckBlocked(ms, dir, 1, &result);
    VectorSubtract(reach->end, ms->origin, v);
    v[2] = 0;
    dist = VectorNormalize(v);
    if (dist > 16) {
        VectorMA(reach->end, 16, v, end);
    } else {
        VectorCopy(reach->end, end);
    }
    if (!BotAirControl(ms->origin, ms->velocity, end, hordir, &speed)) {
        VectorCopy(dir, hordir);
        hordir[2] = 0;
        dist = VectorNormalize(hordir);
        speed = 400;
    }
    EA_Move(ms->client, hordir, speed);
    VectorCopy(hordir, result.movedir);
    return result;
}

bot_moveresult_t BotTravel_Jump(bot_movestate_t *ms, aas_reachability_t *reach)
{
    vec3_t hordir, dir1, dir2, start, end, runstart;
    float dist1, dist2, speed;
    bot_moveresult_t result;

    BotClearMoveResult(&result);
    AAS_JumpReachRunStart(reach, runstart);
    hordir[0] = runstart[0] - reach->start[0];
    hordir[1] = runstart[1] - reach->start[1];
    hordir[2] = 0;
    VectorNormalize(hordir);
    VectorCopy(reach->start, start);
    start[2] += 1;
    VectorMA(reach->start, 80, hordir, runstart);
    for (dist1 = 0; dist1 < 80; dist1 += 10) {
        VectorMA(start, dist1 + 10, hordir, end);
        end[2] += 1;
        if (AAS_PointAreaNum(end) != ms->reachareanum) break;
    }
    if (dist1 < 80) {
        VectorMA(reach->start, dist1, hordir, runstart);
    }
    VectorSubtract(ms->origin, reach->start, dir1);
    dir1[2] = 0;
    dist1 = VectorNormalize(dir1);
    VectorSubtract(ms->origin, runstart, dir2);
    dir2[2] = 0;
    dist2 = VectorNormalize(dir2);
    if (DotProduct(dir1, dir2) < -0.8 || dist2 < 5) {
        hordir[0] = reach->end[0] - ms->origin[0];
        hordir[1] = reach->end[1] - ms->origin[1];
        hordir[2] = 0;
        VectorNormalize(hordir);
        if (dist1 < 24) EA_Jump(ms->client);
        else if (dist1 < 32) EA_DelayedJump(ms->client);
        EA_Move(ms->client, hordir, 600);
        ms->jumpreach = ms->lastreachnum;
    } else {
        hordir[0] = runstart[0] - ms->origin[0];
        hordir[1] = runstart[1] - ms->origin[1];
        hordir[2] = 0;
        VectorNormalize(hordir);
        if (dist2 > 80) dist2 = 80;
        speed = 400 - (400 - 5 * dist2);
        EA_Move(ms->client, hordir, speed);
    }
    VectorCopy(hordir, result.movedir);
    return result;
}

bot_moveresult_t BotFinishTravel_Jump(bot_movestate_t *ms, aas_reachability_t *reach)
{
    vec3_t hordir, hordir2;
    float speed, dist;
    bot_moveresult_t result;

    BotClearMoveResult(&result);
    if (!ms->jumpreach) return result;
    hordir[0] = reach->end[0] - ms->origin[0];
    hordir[1] = reach->end[1] - ms->origin[1];
    hordir[2] = 0;
    dist = VectorNormalize(hordir);
    hordir2[0] = reach->end[0] - reach->start[0];
    hordir2[1] = reach->end[1] - reach->start[1];
    hordir2[2] = 0;
    VectorNormalize(hordir2);
    if (DotProduct(hordir, hordir2) < -0.5 && dist < 24) return result;
    speed = 800;
    EA_Move(ms->client, hordir, speed);
    VectorCopy(hordir, result.movedir);
    return result;
}

bot_moveresult_t BotTravel_Ladder(bot_movestate_t *ms, aas_reachability_t *reach)
{
    vec3_t dir, viewdir;
    vec3_t origin = {0, 0, 0};
    bot_moveresult_t result;

    BotClearMoveResult(&result);
    {
        VectorSubtract(reach->end, ms->origin, dir);
        VectorNormalize(dir);
        viewdir[0] = dir[0];
        viewdir[1] = dir[1];
        viewdir[2] = 3 * dir[2];
        vectoangles(viewdir, result.ideal_viewangles);
        EA_Move(ms->client, origin, 0);
        EA_MoveForward(ms->client);
        result.flags |= MOVERESULT_MOVEMENTVIEW;
    }
    VectorCopy(dir, result.movedir);
    return result;
}

bot_moveresult_t BotTravel_Teleport(bot_movestate_t *ms, aas_reachability_t *reach)
{
    vec3_t hordir;
    float dist;
    bot_moveresult_t result;

    BotClearMoveResult(&result);
    if (ms->moveflags & MFL_TELEPORTED) return result;
    VectorSubtract(reach->start, ms->origin, hordir);
    if (!(ms->moveflags & MFL_SWIMMING)) hordir[2] = 0;
    dist = VectorNormalize(hordir);
    BotCheckBlocked(ms, hordir, 1, &result);
    if (dist < 30) EA_Move(ms->client, hordir, 200);
    else EA_Move(ms->client, hordir, 400);
    if (ms->moveflags & MFL_SWIMMING) result.flags |= MOVERESULT_SWIMVIEW;
    VectorCopy(hordir, result.movedir);
    return result;
}

bot_moveresult_t BotTravel_Elevator(bot_movestate_t *ms, aas_reachability_t *reach)
{
    vec3_t dir, dir1, dir2, hordir, bottomcenter;
    float dist, dist1, dist2, speed;
    bot_moveresult_t result;

    BotClearMoveResult(&result);
    if (BotOnMover(ms->origin, ms->entitynum, reach)) {
        if (abs((int)(ms->origin[2] - reach->end[2])) < sv_maxbarrier) {
            VectorSubtract(reach->end, ms->origin, hordir);
            hordir[2] = 0;
            VectorNormalize(hordir);
            if (!BotCheckBarrierJump(ms, hordir, 100)) {
                EA_Move(ms->client, hordir, 400);
            }
            VectorCopy(hordir, result.movedir);
        } else {
            MoverBottomCenter(reach, bottomcenter);
            VectorSubtract(bottomcenter, ms->origin, hordir);
            hordir[2] = 0;
            dist = VectorNormalize(hordir);
            if (dist > 10) {
                if (dist > 100) dist = 100;
                speed = 400 - (400 - 4 * dist);
                EA_Move(ms->client, hordir, speed);
                VectorCopy(hordir, result.movedir);
            }
        }
    } else {
        VectorSubtract(reach->end, ms->origin, dir);
        dist = VectorLength(dir);
        if (dist < 64) {
            if (dist > 60) dist = 60;
            speed = 360 - (360 - 6 * dist);
            if ((ms->moveflags & MFL_SWIMMING) || !BotCheckBarrierJump(ms, dir, 50)) {
                if (speed > 5) EA_Move(ms->client, dir, speed);
            }
            VectorCopy(dir, result.movedir);
            if (ms->moveflags & MFL_SWIMMING) result.flags |= MOVERESULT_SWIMVIEW;
            ms->reachability_time = 0;
            return result;
        }
        VectorSubtract(reach->start, ms->origin, dir1);
        if (!(ms->moveflags & MFL_SWIMMING)) dir1[2] = 0;
        dist1 = VectorNormalize(dir1);
        if (!MoverDown(reach)) {
            dist = dist1;
            VectorCopy(dir1, dir);
            BotCheckBlocked(ms, dir, 0, &result);
            if (dist > 60) dist = 60;
            speed = 360 - (360 - 6 * dist);
            if (!(ms->moveflags & MFL_SWIMMING) && !BotCheckBarrierJump(ms, dir, 50)) {
                if (speed > 5) EA_Move(ms->client, dir, speed);
            }
            VectorCopy(dir, result.movedir);
            if (ms->moveflags & MFL_SWIMMING) result.flags |= MOVERESULT_SWIMVIEW;
            result.type = RESULTTYPE_ELEVATORUP;
            result.flags |= MOVERESULT_WAITING;
            return result;
        }
        MoverBottomCenter(reach, bottomcenter);
        VectorSubtract(bottomcenter, ms->origin, dir2);
        if (!(ms->moveflags & MFL_SWIMMING)) dir2[2] = 0;
        dist2 = VectorNormalize(dir2);
        if (dist1 < 20 || dist2 < dist1 || DotProduct(dir1, dir2) < 0) {
            dist = dist2;
            VectorCopy(dir2, dir);
        } else {
            dist = dist1;
            VectorCopy(dir1, dir);
        }
        BotCheckBlocked(ms, dir, 0, &result);
        if (dist > 60) dist = 60;
        speed = 400 - (400 - 6 * dist);
        if (!(ms->moveflags & MFL_SWIMMING) && !BotCheckBarrierJump(ms, dir, 50)) {
            EA_Move(ms->client, dir, speed);
        }
        VectorCopy(dir, result.movedir);
        if (ms->moveflags & MFL_SWIMMING) result.flags |= MOVERESULT_SWIMVIEW;
    }
    return result;
}

bot_moveresult_t BotFinishTravel_Elevator(bot_movestate_t *ms, aas_reachability_t *reach)
{
    vec3_t bottomcenter, bottomdir, topdir;
    bot_moveresult_t result;

    BotClearMoveResult(&result);
    MoverBottomCenter(reach, bottomcenter);
    VectorSubtract(bottomcenter, ms->origin, bottomdir);
    VectorSubtract(reach->end, ms->origin, topdir);
    if (fabs(bottomdir[2]) < fabs(topdir[2])) {
        VectorNormalize(bottomdir);
        EA_Move(ms->client, bottomdir, 300);
    } else {
        VectorNormalize(topdir);
        EA_Move(ms->client, topdir, 300);
    }
    return result;
}

void BotFuncBobStartEnd(aas_reachability_t *reach, vec3_t start, vec3_t end, vec3_t origin)
{
    int spawnflags, modelnum;
    vec3_t mins, maxs, mid, angles = {0, 0, 0};
    int num0, num1;

    modelnum = reach->facenum & 0x0000FFFF;
    if (!AAS_OriginOfMoverWithModelNum(modelnum, origin)) {
        BotImport_Print(PRT_MESSAGE, "BotFuncBobStartEnd: no entity with model %d\n", modelnum);
        VectorSet(start, 0, 0, 0);
        VectorSet(end, 0, 0, 0);
        return;
    }
    AAS_BSPModelMinsMaxsOrigin(modelnum, angles, mins, maxs, (void *)0);
    VectorAdd(mins, maxs, mid);
    VectorScale(mid, 0.5, mid);
    VectorCopy(mid, start);
    VectorCopy(mid, end);
    spawnflags = reach->facenum >> 16;
    num0 = reach->edgenum >> 16;
    if (num0 > 0x00007FFF) num0 |= 0xFFFF0000;
    num1 = reach->edgenum & 0x0000FFFF;
    if (num1 > 0x00007FFF) num1 |= 0xFFFF0000;
    if (spawnflags & 1) {
        start[0] = num0;
        end[0] = num1;
        origin[0] += mid[0];
        origin[1] = mid[1];
        origin[2] = mid[2];
    } else if (spawnflags & 2) {
        start[1] = num0;
        end[1] = num1;
        origin[0] = mid[0];
        origin[1] += mid[1];
        origin[2] = mid[2];
    } else {
        start[2] = num0;
        end[2] = num1;
        origin[0] = mid[0];
        origin[1] = mid[1];
        origin[2] += mid[2];
    }
}

bot_moveresult_t BotTravel_FuncBobbing(bot_movestate_t *ms, aas_reachability_t *reach)
{
    vec3_t dir, dir1, dir2, hordir, bottomcenter, bob_start, bob_end, bob_origin;
    float dist, dist1, dist2, speed;
    bot_moveresult_t result;

    BotClearMoveResult(&result);
    BotFuncBobStartEnd(reach, bob_start, bob_end, bob_origin);
    if (BotOnMover(ms->origin, ms->entitynum, reach)) {
        VectorSubtract(bob_origin, bob_end, dir);
        if (VectorLength(dir) < 24) {
            VectorSubtract(reach->end, ms->origin, hordir);
            hordir[2] = 0;
            VectorNormalize(hordir);
            if (!BotCheckBarrierJump(ms, hordir, 100)) {
                EA_Move(ms->client, hordir, 400);
            }
            VectorCopy(hordir, result.movedir);
        } else {
            MoverBottomCenter(reach, bottomcenter);
            VectorSubtract(bottomcenter, ms->origin, hordir);
            hordir[2] = 0;
            dist = VectorNormalize(hordir);
            if (dist > 10) {
                if (dist > 100) dist = 100;
                speed = 400 - (400 - 4 * dist);
                EA_Move(ms->client, hordir, speed);
                VectorCopy(hordir, result.movedir);
            }
        }
    } else {
        VectorSubtract(reach->end, ms->origin, dir);
        dist = VectorLength(dir);
        if (dist < 64) {
            if (dist > 60) dist = 60;
            speed = 360 - (360 - 6 * dist);
            if ((ms->moveflags & MFL_SWIMMING) || !BotCheckBarrierJump(ms, dir, 50)) {
                if (speed > 5) EA_Move(ms->client, dir, speed);
            }
            VectorCopy(dir, result.movedir);
            if (ms->moveflags & MFL_SWIMMING) result.flags |= MOVERESULT_SWIMVIEW;
            ms->reachability_time = 0;
            return result;
        }
        VectorSubtract(reach->start, ms->origin, dir1);
        if (!(ms->moveflags & MFL_SWIMMING)) dir1[2] = 0;
        dist1 = VectorNormalize(dir1);
        VectorSubtract(bob_origin, bob_start, dir);
        if (VectorLength(dir) > 16) {
            dist = dist1;
            VectorCopy(dir1, dir);
            BotCheckBlocked(ms, dir, 0, &result);
            if (dist > 60) dist = 60;
            speed = 360 - (360 - 6 * dist);
            if (!(ms->moveflags & MFL_SWIMMING) && !BotCheckBarrierJump(ms, dir, 50)) {
                if (speed > 5) EA_Move(ms->client, dir, speed);
            }
            VectorCopy(dir, result.movedir);
            if (ms->moveflags & MFL_SWIMMING) result.flags |= MOVERESULT_SWIMVIEW;
            result.type = RESULTTYPE_ELEVATORUP;
            result.flags |= MOVERESULT_WAITING;
            return result;
        }
        MoverBottomCenter(reach, bottomcenter);
        VectorSubtract(bottomcenter, ms->origin, dir2);
        if (!(ms->moveflags & MFL_SWIMMING)) dir2[2] = 0;
        dist2 = VectorNormalize(dir2);
        if (dist1 < 20 || dist2 < dist1 || DotProduct(dir1, dir2) < 0) {
            dist = dist2;
            VectorCopy(dir2, dir);
        } else {
            dist = dist1;
            VectorCopy(dir1, dir);
        }
        BotCheckBlocked(ms, dir, 0, &result);
        if (dist > 60) dist = 60;
        speed = 400 - (400 - 6 * dist);
        if (!(ms->moveflags & MFL_SWIMMING) && !BotCheckBarrierJump(ms, dir, 50)) {
            EA_Move(ms->client, dir, speed);
        }
        VectorCopy(dir, result.movedir);
        if (ms->moveflags & MFL_SWIMMING) result.flags |= MOVERESULT_SWIMVIEW;
    }
    return result;
}

bot_moveresult_t BotFinishTravel_FuncBobbing(bot_movestate_t *ms, aas_reachability_t *reach)
{
    vec3_t bob_origin, bob_start, bob_end, dir, hordir, bottomcenter;
    bot_moveresult_t result;
    float dist, speed;

    BotClearMoveResult(&result);
    BotFuncBobStartEnd(reach, bob_start, bob_end, bob_origin);
    VectorSubtract(bob_origin, bob_end, dir);
    dist = VectorLength(dir);
    if (dist < 16) {
        VectorSubtract(reach->end, ms->origin, hordir);
        if (!(ms->moveflags & MFL_SWIMMING)) hordir[2] = 0;
        dist = VectorNormalize(hordir);
        if (dist > 60) dist = 60;
        speed = 360 - (360 - 6 * dist);
        if (speed > 5) EA_Move(ms->client, dir, speed);
        VectorCopy(dir, result.movedir);
        if (ms->moveflags & MFL_SWIMMING) result.flags |= MOVERESULT_SWIMVIEW;
    } else {
        MoverBottomCenter(reach, bottomcenter);
        VectorSubtract(bottomcenter, ms->origin, hordir);
        if (!(ms->moveflags & MFL_SWIMMING)) hordir[2] = 0;
        dist = VectorNormalize(hordir);
        if (dist > 5) {
            if (dist > 100) dist = 100;
            speed = 400 - (400 - 4 * dist);
            EA_Move(ms->client, hordir, speed);
            VectorCopy(hordir, result.movedir);
        }
    }
    return result;
}

int GrappleState(bot_movestate_t *ms, aas_reachability_t *reach)
{
    static int grapplemodelindex;
    static libvar_t *laserhook;
    int i;
    vec3_t dir;
    aas_entityinfo_t entinfo;

    (void)ms;
    if (!laserhook) laserhook = LibVar("laserhook", "0");
    if (!laserhook->value && !grapplemodelindex) {
        grapplemodelindex = AAS_IndexFromModel("models/weapons/grapple/hook/tris.md2");
    }
    for (i = AAS_NextEntity(0); i; i = AAS_NextEntity(i)) {
        if (!laserhook->value && AAS_EntityModelindex(i) == grapplemodelindex) {
            AAS_EntityInfo(i, &entinfo);
            if (VectorCompare(entinfo.origin, entinfo.lastvisorigin)) {
                VectorSubtract(entinfo.origin, reach->end, dir);
                if (VectorLength(dir) < 32) return 2;
            } else {
                return 1;
            }
        }
    }
    return 0;
}

void BotResetGrapple(bot_movestate_t *ms)
{
    aas_reachability_t reach;

    AAS_ReachabilityFromNum(ms->lastreachnum, &reach);
    if (reach.traveltype != TRAVEL_GRAPPLEHOOK) {
        if ((ms->moveflags & MFL_ACTIVEGRAPPLE) || ms->grapplevisible_time) {
            EA_Command(ms->client, CMD_HOOKOFF);
            ms->moveflags &= ~MFL_ACTIVEGRAPPLE;
            ms->grapplevisible_time = 0;
        }
    }
}

bot_moveresult_t BotTravel_Grapple(bot_movestate_t *ms, aas_reachability_t *reach)
{
    bot_moveresult_t result;
    float dist, speed;
    vec3_t dir, viewdir, org;
    int state, areanum;

    BotClearMoveResult(&result);
    if (ms->moveflags & MFL_GRAPPLERESET) {
        EA_Command(ms->client, CMD_HOOKOFF);
        ms->moveflags &= ~MFL_ACTIVEGRAPPLE;
        return result;
    }
    if (ms->moveflags & MFL_ACTIVEGRAPPLE) {
        state = GrappleState(ms, reach);
        VectorSubtract(reach->end, ms->origin, dir);
        dir[2] = 0;
        dist = VectorLength(dir);
        if (state && dist < 48) {
            if (ms->lastgrappledist - dist < 1) {
                EA_Command(ms->client, CMD_HOOKOFF);
                ms->moveflags &= ~MFL_ACTIVEGRAPPLE;
                ms->moveflags |= MFL_GRAPPLERESET;
                ms->reachability_time = 0;
            }
        } else if (!state || (state == 2 && dist > ms->lastgrappledist - 2)) {
            if (ms->grapplevisible_time < AAS_Time() - 0.4) {
                EA_Command(ms->client, CMD_HOOKOFF);
                ms->moveflags &= ~MFL_ACTIVEGRAPPLE;
                ms->moveflags |= MFL_GRAPPLERESET;
                ms->reachability_time = 0;
                return result;
            }
        } else {
            ms->grapplevisible_time = AAS_Time();
        }
        ms->lastgrappledist = dist;
    } else {
        ms->grapplevisible_time = AAS_Time();
        VectorSubtract(reach->start, ms->origin, dir);
        if (!(ms->moveflags & MFL_SWIMMING)) dir[2] = 0;
        VectorAdd(ms->origin, ms->viewoffset, org);
        VectorSubtract(reach->end, org, viewdir);
        dist = VectorNormalize(dir);
        vectoangles(viewdir, result.ideal_viewangles);
        result.flags |= MOVERESULT_MOVEMENTVIEW;
        if (dist < 5 &&
            fabs(AngleDiff(result.ideal_viewangles[0], ms->viewangles[0])) < 2 &&
            fabs(AngleDiff(result.ideal_viewangles[1], ms->viewangles[1])) < 2) {
            EA_Command(ms->client, CMD_HOOKON);
            ms->moveflags |= MFL_ACTIVEGRAPPLE;
            ms->lastgrappledist = 999999;
        } else {
            if (dist < 70) speed = 300 - (300 - 4 * dist);
            else speed = 400;
            BotCheckBlocked(ms, dir, 1, &result);
            EA_Move(ms->client, dir, speed);
            VectorCopy(dir, result.movedir);
        }
        areanum = AAS_PointAreaNum(ms->origin);
        if (areanum && areanum != ms->reachareanum) ms->reachability_time = 0;
    }
    return result;
}

bot_moveresult_t BotTravel_RocketJump(bot_movestate_t *ms, aas_reachability_t *reach)
{
    vec3_t hordir;
    float dist, speed;
    bot_moveresult_t result;

    BotClearMoveResult(&result);
    hordir[0] = reach->start[0] - ms->origin[0];
    hordir[1] = reach->start[1] - ms->origin[1];
    hordir[2] = 0;
    dist = VectorNormalize(hordir);
    if (dist < 5) {
        hordir[0] = reach->end[0] - ms->origin[0];
        hordir[1] = reach->end[1] - ms->origin[1];
        hordir[2] = 0;
        VectorNormalize(hordir);
        EA_Jump(ms->client);
        EA_Attack(ms->client);
        EA_Move(ms->client, hordir, 800);
        ms->jumpreach = ms->lastreachnum;
    } else {
        if (dist > 80) dist = 80;
        speed = 400 - (400 - 5 * dist);
        EA_Move(ms->client, hordir, speed);
    }
    vectoangles(hordir, result.ideal_viewangles);
    result.ideal_viewangles[PITCH] = 90;
    EA_View(ms->client, result.ideal_viewangles);
    result.flags |= MOVERESULT_MOVEMENTVIEWSET;
    EA_SelectWeapon(ms->client, WEAPONINDEX_ROCKET_LAUNCHER);
    result.weapon = WEAPONINDEX_ROCKET_LAUNCHER;
    result.flags |= MOVERESULT_MOVEMENTWEAPON;
    VectorCopy(hordir, result.movedir);
    return result;
}

bot_moveresult_t BotTravel_BFGJump(bot_movestate_t *ms, aas_reachability_t *reach)
{
    bot_moveresult_t result;

    (void)ms;
    (void)reach;
    BotClearMoveResult(&result);
    return result;
}

bot_moveresult_t BotFinishTravel_WeaponJump(bot_movestate_t *ms, aas_reachability_t *reach)
{
    vec3_t hordir;
    bot_moveresult_t result;

    BotClearMoveResult(&result);
    if (!ms->jumpreach) return result;
    hordir[0] = reach->end[0] - ms->origin[0];
    hordir[1] = reach->end[1] - ms->origin[1];
    hordir[2] = 0;
    VectorNormalize(hordir);
    EA_Move(ms->client, hordir, 800);
    VectorCopy(hordir, result.movedir);
    return result;
}

bot_moveresult_t BotTravel_JumpPad(bot_movestate_t *ms, aas_reachability_t *reach)
{
    float dist, speed;
    vec3_t hordir;
    bot_moveresult_t result;

    BotClearMoveResult(&result);
    hordir[0] = reach->start[0] - ms->origin[0];
    hordir[1] = reach->start[1] - ms->origin[1];
    hordir[2] = 0;
    dist = VectorNormalize(hordir);
    (void)dist;
    BotCheckBlocked(ms, hordir, 1, &result);
    speed = 400;
    EA_Move(ms->client, hordir, speed);
    VectorCopy(hordir, result.movedir);
    return result;
}

bot_moveresult_t BotFinishTravel_JumpPad(bot_movestate_t *ms, aas_reachability_t *reach)
{
    float speed;
    vec3_t hordir;
    bot_moveresult_t result;

    BotClearMoveResult(&result);
    if (!BotAirControl(ms->origin, ms->velocity, reach->end, hordir, &speed)) {
        hordir[0] = reach->end[0] - ms->origin[0];
        hordir[1] = reach->end[1] - ms->origin[1];
        hordir[2] = 0;
        VectorNormalize(hordir);
        speed = 400;
    }
    BotCheckBlocked(ms, hordir, 1, &result);
    EA_Move(ms->client, hordir, speed);
    VectorCopy(hordir, result.movedir);
    return result;
}

int BotReachabilityTime(aas_reachability_t *reach)
{
    switch (reach->traveltype) {
    case TRAVEL_WALK: return 5;
    case TRAVEL_CROUCH: return 5;
    case TRAVEL_BARRIERJUMP: return 5;
    case TRAVEL_LADDER: return 6;
    case TRAVEL_WALKOFFLEDGE: return 5;
    case TRAVEL_JUMP: return 5;
    case TRAVEL_SWIM: return 5;
    case TRAVEL_WATERJUMP: return 5;
    case TRAVEL_TELEPORT: return 5;
    case TRAVEL_ELEVATOR: return 10;
    case TRAVEL_GRAPPLEHOOK: return 8;
    case TRAVEL_ROCKETJUMP: return 6;
    case TRAVEL_JUMPPAD: return 10;
    case TRAVEL_FUNCBOB: return 10;
    default:
        BotImport_Print(PRT_ERROR, "travel type %d not implemented yet\n", reach->traveltype);
        return 8;
    }
}

bot_moveresult_t BotMoveInGoalArea(bot_movestate_t *ms, bot_goal_t *goal)
{
    bot_moveresult_t result;
    vec3_t dir;
    float dist, speed;

    BotClearMoveResult(&result);
    dir[0] = goal->origin[0] - ms->origin[0];
    dir[1] = goal->origin[1] - ms->origin[1];
    if (ms->moveflags & MFL_SWIMMING) {
        dir[2] = goal->origin[2] - ms->origin[2];
        result.traveltype = TRAVEL_SWIM;
    } else {
        dir[2] = 0;
        result.traveltype = TRAVEL_WALK;
    }
    dist = VectorNormalize(dir);
    if (dist > 100) dist = 100;
    speed = 400 - (400 - 4 * dist);
    if (speed < 10) speed = 0;
    BotCheckBlocked(ms, dir, 1, &result);
    EA_Move(ms->client, dir, speed);
    VectorCopy(dir, result.movedir);
    if (ms->moveflags & MFL_SWIMMING) {
        vectoangles(dir, result.ideal_viewangles);
        result.flags |= MOVERESULT_SWIMVIEW;
    }
    ms->lastreachnum = 0;
    ms->lastareanum = 0;
    ms->lastgoalareanum = goal->areanum;
    VectorCopy(ms->origin, ms->lastorigin);
    return result;
}

void BotMoveToGoal(bot_moveresult_t *result, int movestate, bot_goal_t *goal, int travelflags)
{
    int reachnum, lastreachnum, foundjumppad, ent;
    aas_reachability_t reach, lastreach;
    bot_movestate_t *ms;

    BotClearMoveResult(result);
    ms = BotMoveStateFromHandle(movestate);
    if (!ms) return;
    BotResetGrapple(ms);
    if (!goal) {
        result->failure = 1;
        return;
    }
    ms->moveflags &= ~(MFL_SWIMMING | MFL_AGAINSTLADDER);
    if (AAS_OnGround(ms->origin, ms->presencetype, ms->entitynum)) ms->moveflags |= MFL_ONGROUND;
    if (ms->moveflags & MFL_ONGROUND) {
        int modeltype, modelnum;

        ent = BotOnTopOfEntity(ms);
        if (ent != -1) {
            modelnum = AAS_EntityModelindex(ent);
            if (modelnum >= 0 && modelnum < MAX_MODELS) {
                modeltype = modeltypes[modelnum];
                if (modeltype == MODELTYPE_FUNC_PLAT) {
                    AAS_ReachabilityFromNum(ms->lastreachnum, &reach);
                    if (reach.traveltype != TRAVEL_ELEVATOR ||
                        (reach.facenum & 0x0000FFFF) != modelnum) {
                        reachnum = AAS_NextModelReachability(0, modelnum);
                        if (reachnum) {
                            AAS_ReachabilityFromNum(reachnum, &reach);
                            ms->lastreachnum = reachnum;
                            ms->reachability_time = AAS_Time() + BotReachabilityTime(&reach);
                        } else {
                            if (bot_developer) {
                                BotImport_Print(PRT_MESSAGE, "client %d: on func_plat without reachability\n", ms->client);
                            }
                            result->blocked = 1;
                            result->blockentity = ent;
                            result->flags |= MOVERESULT_ONTOPOFOBSTACLE;
                            return;
                        }
                    }
                    result->flags |= MOVERESULT_ONTOPOF_ELEVATOR;
                } else if (modeltype == MODELTYPE_FUNC_BOB) {
                    AAS_ReachabilityFromNum(ms->lastreachnum, &reach);
                    if (reach.traveltype != TRAVEL_FUNCBOB ||
                        (reach.facenum & 0x0000FFFF) != modelnum) {
                        reachnum = AAS_NextModelReachability(0, modelnum);
                        if (reachnum) {
                            AAS_ReachabilityFromNum(reachnum, &reach);
                            ms->lastreachnum = reachnum;
                            ms->reachability_time = AAS_Time() + BotReachabilityTime(&reach);
                        } else {
                            if (bot_developer) {
                                BotImport_Print(PRT_MESSAGE, "client %d: on func_bobbing without reachability\n", ms->client);
                            }
                            result->blocked = 1;
                            result->blockentity = ent;
                            result->flags |= MOVERESULT_ONTOPOFOBSTACLE;
                            return;
                        }
                    }
                    result->flags |= MOVERESULT_ONTOPOF_FUNCBOB;
                } else {
                    result->blocked = 1;
                    result->blockentity = ent;
                    result->flags |= MOVERESULT_ONTOPOFOBSTACLE;
                    return;
                }
            }
        }
    }
    if (AAS_Swimming(ms->origin)) ms->moveflags |= MFL_SWIMMING;
    if (AAS_AgainstLadder(ms->origin)) ms->moveflags |= MFL_AGAINSTLADDER;
    if (ms->moveflags & (MFL_ONGROUND | MFL_SWIMMING | MFL_AGAINSTLADDER)) {
        AAS_ReachabilityFromNum(ms->lastreachnum, &lastreach);
        ms->areanum = BotFuzzyPointReachabilityArea(ms->origin);
        if (ms->areanum == goal->areanum) {
            *result = BotMoveInGoalArea(ms, goal);
            return;
        }
        reachnum = ms->lastreachnum;
        if (reachnum) {
            AAS_ReachabilityFromNum(reachnum, &reach);
            if (!(AAS_TravelFlagForType(reach.traveltype) & travelflags)) {
                reachnum = 0;
            } else if (reach.traveltype == TRAVEL_GRAPPLEHOOK) {
                if (ms->reachability_time < AAS_Time() ||
                    (ms->moveflags & MFL_GRAPPLERESET)) {
                    reachnum = 0;
                }
            } else if (reach.traveltype == TRAVEL_ELEVATOR || reach.traveltype == TRAVEL_FUNCBOB) {
                if ((result->flags & MOVERESULT_ONTOPOF_FUNCBOB) ||
                    (result->flags & MOVERESULT_ONTOPOF_FUNCBOB)) {
                    ms->reachability_time = AAS_Time() + 5;
                }
                if (ms->areanum == reach.areanum ||
                    ms->reachability_time < AAS_Time()) {
                    reachnum = 0;
                }
            } else {
                if (ms->lastgoalareanum != goal->areanum ||
                    ms->reachability_time < AAS_Time() ||
                    ms->lastareanum != ms->areanum) {
                    reachnum = 0;
                }
            }
        }
        if (!reachnum) {
            if (!AAS_AreaReachability(ms->areanum)) {
                /* The DC build keeps the call; only a debug print was removed. */
            }
            reachnum = BotGetReachabilityToGoal(ms->origin, ms->areanum,
                                                ms->lastgoalareanum, ms->lastareanum,
                                                ms->avoidreach, ms->avoidreachtimes, ms->avoidreachtries,
                                                goal, travelflags, travelflags);
            ms->reachareanum = ms->areanum;
            ms->jumpreach = 0;
            ms->moveflags &= ~MFL_GRAPPLERESET;
            if (reachnum) {
                AAS_ReachabilityFromNum(reachnum, &reach);
                ms->reachability_time = AAS_Time() + BotReachabilityTime(&reach);
                BotAddToAvoidReach(ms, reachnum, AVOIDREACH_TIME);
            }
        }
        ms->lastreachnum = reachnum;
        ms->lastgoalareanum = goal->areanum;
        ms->lastareanum = ms->areanum;
        if (reachnum) {
            AAS_ReachabilityFromNum(reachnum, &reach);
            result->traveltype = reach.traveltype;
            switch (reach.traveltype) {
            case TRAVEL_WALK: *result = BotTravel_Walk(ms, &reach); break;
            case TRAVEL_CROUCH: *result = BotTravel_Crouch(ms, &reach); break;
            case TRAVEL_BARRIERJUMP: *result = BotTravel_BarrierJump(ms, &reach); break;
            case TRAVEL_LADDER: *result = BotTravel_Ladder(ms, &reach); break;
            case TRAVEL_WALKOFFLEDGE: *result = BotTravel_WalkOffLedge(ms, &reach); break;
            case TRAVEL_JUMP: *result = BotTravel_Jump(ms, &reach); break;
            case TRAVEL_SWIM: *result = BotTravel_Swim(ms, &reach); break;
            case TRAVEL_WATERJUMP: *result = BotTravel_WaterJump(ms, &reach); break;
            case TRAVEL_TELEPORT: *result = BotTravel_Teleport(ms, &reach); break;
            case TRAVEL_ELEVATOR: *result = BotTravel_Elevator(ms, &reach); break;
            case TRAVEL_GRAPPLEHOOK: *result = BotTravel_Grapple(ms, &reach); break;
            case TRAVEL_ROCKETJUMP: *result = BotTravel_RocketJump(ms, &reach); break;
            case TRAVEL_JUMPPAD: *result = BotTravel_JumpPad(ms, &reach); break;
            case TRAVEL_FUNCBOB: *result = BotTravel_FuncBobbing(ms, &reach); break;
            default:
                BotImport_Print(PRT_FATAL, "travel type %d not implemented yet\n", reach.traveltype);
                break;
            }
        } else {
            result->failure = 1;
            memset(&reach, 0, sizeof(aas_reachability_t));
        }
    } else {
        int i, numareas, areas[16];
        vec3_t end;

        foundjumppad = 0;
        VectorMA(ms->origin, -2 * ms->thinktime, ms->velocity, end);
        numareas = AAS_TraceAreas(ms->origin, end, areas, (void *)0, 16);
        for (i = numareas - 1; i >= 0; i--) {
            if (AAS_AreaJumpPad(areas[i])) {
                foundjumppad = 1;
                lastreachnum = BotGetReachabilityToGoal(end, areas[i],
                                                        ms->lastgoalareanum, ms->lastareanum,
                                                        ms->avoidreach, ms->avoidreachtimes, ms->avoidreachtries,
                                                        goal, travelflags, TFL_JUMPPAD);
                if (lastreachnum) {
                    ms->lastreachnum = lastreachnum;
                    ms->lastareanum = areas[i];
                    break;
                } else {
                    for (lastreachnum = AAS_NextAreaReachability(areas[i], 0); lastreachnum;
                         lastreachnum = AAS_NextAreaReachability(areas[i], lastreachnum)) {
                        AAS_ReachabilityFromNum(lastreachnum, &reach);
                        if (reach.traveltype == TRAVEL_JUMPPAD) {
                            ms->lastreachnum = lastreachnum;
                            ms->lastareanum = areas[i];
                            break;
                        }
                    }
                    if (lastreachnum) break;
                }
            }
        }
        if (bot_developer) {
            if (foundjumppad && !ms->lastreachnum) {
                BotImport_Print(PRT_MESSAGE, "client %d didn't find jumppad reachability\n", ms->client);
            }
        }
        if (ms->lastreachnum) {
            AAS_ReachabilityFromNum(ms->lastreachnum, &reach);
            result->traveltype = reach.traveltype;
            switch (reach.traveltype) {
            case TRAVEL_WALK: *result = BotTravel_Walk(ms, &reach); break;
            case TRAVEL_CROUCH: break;
            case TRAVEL_BARRIERJUMP: *result = BotFinishTravel_BarrierJump(ms, &reach); break;
            case TRAVEL_LADDER: *result = BotTravel_Ladder(ms, &reach); break;
            case TRAVEL_WALKOFFLEDGE: *result = BotFinishTravel_WalkOffLedge(ms, &reach); break;
            case TRAVEL_JUMP: *result = BotFinishTravel_Jump(ms, &reach); break;
            case TRAVEL_SWIM: *result = BotTravel_Swim(ms, &reach); break;
            case TRAVEL_WATERJUMP: *result = BotFinishTravel_WaterJump(ms, &reach); break;
            case TRAVEL_TELEPORT: break;
            case TRAVEL_ELEVATOR: *result = BotFinishTravel_Elevator(ms, &reach); break;
            case TRAVEL_GRAPPLEHOOK: *result = BotTravel_Grapple(ms, &reach); break;
            case TRAVEL_ROCKETJUMP: *result = BotFinishTravel_WeaponJump(ms, &reach); break;
            case TRAVEL_JUMPPAD: *result = BotFinishTravel_JumpPad(ms, &reach); break;
            case TRAVEL_FUNCBOB: *result = BotFinishTravel_FuncBobbing(ms, &reach); break;
            default:
                BotImport_Print(PRT_FATAL, "(last) travel type %d not implemented yet\n", reach.traveltype);
                break;
            }
        }
    }
    if (result->blocked) ms->reachability_time -= 10 * ms->thinktime;
    VectorCopy(ms->origin, ms->lastorigin);
}

void BotResetAvoidReach(int movestate)
{
    bot_movestate_t *ms;

    ms = BotMoveStateFromHandle(movestate);
    if (!ms) return;
    memset(ms->avoidreach, 0, MAX_AVOIDREACH * sizeof(int));
    memset(ms->avoidreachtimes, 0, MAX_AVOIDREACH * sizeof(float));
    memset(ms->avoidreachtries, 0, MAX_AVOIDREACH * sizeof(int));
}

void BotResetLastAvoidReach(int movestate)
{
    int i, latest;
    float latesttime;
    bot_movestate_t *ms;

    ms = BotMoveStateFromHandle(movestate);
    if (!ms) return;
    latesttime = 0;
    latest = 0;
    for (i = 0; i < MAX_AVOIDREACH; i++) {
        if (ms->avoidreachtimes[i] > latesttime) {
            latesttime = ms->avoidreachtimes[i];
            latest = i;
        }
    }
    if (latesttime) {
        ms->avoidreachtimes[latest] = 0;
        if (ms->avoidreachtries[i] > 0) ms->avoidreachtries[latest]--;
    }
}

void BotResetMoveState(int movestate)
{
    bot_movestate_t *ms;

    ms = BotMoveStateFromHandle(movestate);
    if (!ms) return;
    memset(ms, 0, sizeof(bot_movestate_t));
}

int BotSetupMoveAI(void)
{
    BotSetBrushModelTypes();
    sv_maxstep = LibVarValue("sv_step", "18");
    sv_maxbarrier = LibVarValue("sv_maxbarrier", "32");
    sv_gravity = LibVarValue("sv_gravity", "800");
    return BLERR_NOERROR;
}

void BotShutdownMoveAI(void)
{
    int i;

    for (i = 1; i <= MAX_CLIENTS; i++) {
        if (botmovestates[i]) {
            FreeMemory(botmovestates[i]);
            botmovestates[i] = (void *)0;
        }
    }
}
