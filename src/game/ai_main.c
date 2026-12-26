/* ai_main.c; older than 1.17: no interbreeding cvars, team report or bot_challenge; it returns BLERR codes and
   calls botlib directly. */
#ifdef __GNUC__
/* The original calls abs() on a float; silence the host GCC's warning about it. */
#pragma GCC diagnostic ignored "-Wabsolute-value"
#endif
#define NULL ((void *)0)
#define MAX_CLIENTS 4
#define MAX_GENTITIES 1024
#define MAX_PS_EVENTS 2
#define MAX_STATS 16
#define MAX_PERSISTANT 16
#define MAX_POWERUPS 16
#define MAX_WEAPONS 16
#define MAX_ITEMS 256
#define MAX_FILEPATH 144
#define MAX_PATH 144
#define MAX_MATCHVARIABLES 8
#define PRT_MESSAGE 1
#define PRT_WARNING 2
#define PRT_ERROR 3
#define PRT_FATAL 4
#define PRT_EXIT 5
#define BLERR_NOERROR 0
#define BLERR_AICLIENTNOTSETUP 19
#define BLERR_AICLIENTALREADYSHUTDOWN 23
#define CTF_TEAM_RED 1
#define CONTEXT_NORMAL 1
#define CONTEXT_NEARBYITEM 2
#define CONTEXT_CTFREDTEAM 4
#define CONTEXT_CTFBLUETEAM 8
#define CONTEXT_NAMES 1024
#define CMS_NORMAL 0
#define CMS_CHAT 1
#define CHAT_ALL 0
#define CHAT_GENDERLESS 0
#define CHAT_GENDERFEMALE 1
#define CHAT_GENDERMALE 2
#define CHARACTERISTIC_GENDER 1
#define CHARACTERISTIC_WEAPONWEIGHTS 3
#define CHARACTERISTIC_VIEW_FACTOR 4
#define CHARACTERISTIC_VIEW_MAXCHANGE 5
#define CHARACTERISTIC_CHAT_NAME 22
#define CHARACTERISTIC_ITEMWEIGHTS 40
#define CHARACTERISTIC_WALKER 48
#define GT_TEAM 3
#define SVF_NOCLIENT 1
#define SOLID_BBOX 2
#define SOLID_BSP 3
#define CON_CONNECTED 2
#define ACTION_ATTACK 1
#define ACTION_USE 2
#define ACTION_RESPAWN 4
#define ACTION_JUMP 8
#define ACTION_MOVEUP 8
#define ACTION_CROUCH 16
#define ACTION_MOVEDOWN 16
#define ACTION_MOVEFORWARD 32
#define ACTION_MOVEBACK 64
#define ACTION_MOVELEFT 128
#define ACTION_MOVERIGHT 256
#define ACTION_DELAYEDJUMP 512
#define ACTION_TALK 1024
#define ACTION_GESTURE 2048
#define ACTION_WALK 4096
#define BUTTON_ATTACK 1
#define BUTTON_TALK 2
#define BUTTON_USE_HOLDABLE 4
#define BUTTON_GESTURE 8
#define BUTTON_WALKING 16
#define PITCH 0
#define YAW 1
#define ROLL 2
#define ANGLE2SHORT(x) ((int)((x)*65536/360) & 65535)
#define SHORT2ANGLE(x) ((x)*(360.0/65536))
#define strcpy _builtin_strcpy
#define VectorCopy(a,b) ((b)[0]=(a)[0],(b)[1]=(a)[1],(b)[2]=(a)[2])
#define DotProduct(x,y) ((x)[0]*(y)[0]+(x)[1]*(y)[1]+(x)[2]*(y)[2])
/* SHC's stdarg.h is unavailable; this reproduces its va_start for a last named argument of 4 bytes. */
#define VA_START(ap, last) ((ap) = ((unsigned long)((char *)&(last) + 4) & 3) ? \
    (char *)&(last) + 8 : (char *)&(last) + 4)
#define VA_ARG_PTR(ap) \
    (*(char **)((ap) = ((unsigned long)((ap) + 4) & 3) ? (ap) + 8 : (ap) + 4, \
                ((unsigned long)((ap) - 4) & 3) ? (ap) - 8 : (ap) - 4))

typedef float vec3_t[3];
typedef unsigned char byte;

typedef struct {
    vec3_t origin;
    int areanum;
    vec3_t mins, maxs;
    int entitynum;
    int number;
    int flags;
    int iteminfo;
} bot_goal_t;

typedef struct bot_waypoint_s {
    int inuse;
    char name[32];
    bot_goal_t goal;
    struct bot_waypoint_s *next, *prev;
} bot_waypoint_t;

typedef struct {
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

typedef struct {
    vec3_t normal;
    float dist;
    unsigned char type;
    unsigned char signbits;
    unsigned char pad[2];
} cplane_t;

typedef struct {
    char name[16];
    int flags;
    int value;
} bsp_surface_t;

typedef struct {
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

typedef struct {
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
    int events[MAX_PS_EVENTS];
    int eventParms[MAX_PS_EVENTS];
    int externalEvent;
    int externalEventParm;
    int externalEventTime;
    int clientNum;
    int weapon;
    int weaponstate;
    vec3_t viewangles;
    int viewheight;
    int damageEvent;
    int damageYaw;
    int damagePitch;
    int damageCount;
    int stats[MAX_STATS];
    int persistant[MAX_PERSISTANT];
    int powerups[MAX_POWERUPS];
    int ammo[MAX_WEAPONS];
    int ping;
} playerState_t;


typedef struct {
    int serverTime;
    byte buttons;
    byte weapon;
    int angles[3];
    signed char forwardmove, rightmove, upmove;
} usercmd_t;

typedef struct {
    char characterfile[MAX_FILEPATH];
    int skill;
    char team[MAX_FILEPATH];
} bot_settings_t;

typedef struct bot_state_s {
    int inuse;
    int botthink_residual;
    int client;
    int entitynum;
    playerState_t cur_ps;
    int last_eFlags;
    usercmd_t lastucmd;
    int entityeventTime[1024];
    bot_settings_t settings;
    int (*ainode)(struct bot_state_s *bs);
    float thinktime;
    vec3_t origin;
    vec3_t velocity;
    int presencetype;
    vec3_t eye;
    int areanum;
    int inventory[MAX_ITEMS];
    int tfl;
    int flags;
    int respawn_wait;
    int lasthealth;
    int lastkilledplayer;
    int lastkilledby;
    int botdeathtype;
    int enemydeathtype;
    int botsuicide;
    int enemysuicide;
    int setupcount;
    int entergamechat;
    int num_deaths;
    int num_kills;
    int revenge_enemy;
    int revenge_kills;
    int lastframe_health;
    int lasthitcount;
    int chatto;
    float walker;
    float ltime;
    float entergame_time;
    float ltg_time;
    float nbg_time;
    float respawn_time;
    float respawnchat_time;
    float chase_time;
    float enemyvisible_time;
    float check_time;
    float stand_time;
    float lastchat_time;
    float standfindenemy_time;
    float attackstrafe_time;
    float attackcrouch_time;
    float attackchase_time;
    float attackjump_time;
    float enemysight_time;
    float enemydeath_time;
    float enemyposition_time;
    float activate_time;
    float activatemessage_time;
    float defendaway_time;
    float defendaway_range;
    float rushbaseaway_time;
    float ctfroam_time;
    float killedenemy_time;
    float arrive_time;
    float lastair_time;
    float teleport_time;
    float camp_time;
    float camp_range;
    float weaponchange_time;
    char unknown1[0x2c];
    int character;
    int ms;
    int gs;
    int cs;
    int ws;
    int enemy;
    int lastenemyareanum;
    vec3_t lastenemyorigin;
    int weaponnum;
    vec3_t viewangles;
    vec3_t ideal_viewangles;
    int ltgtype;
    int teammate;
    bot_goal_t teamgoal;
    float teammessage_time;
    float teamgoal_time;
    float teammatevisible_time;
    int lead_teammate;
    bot_goal_t lead_teamgoal;
    float lead_time;
    float leadvisible_time;
    float leadmessage_time;
    float leadbackup_time;
    char teamleader[32];
    float askteamleader_time;
    float becometeamleader_time;
    float teamgiveorders_time;
    int numteammates;
    int redflagstatus;
    int blueflagstatus;
    int flagstatuschanged;
    int forceorders;
    int flagcarrier;
    char subteam[32];
    float formation_dist;
    char formation_teammate[16];
    float formation_angle;
    vec3_t formation_dir;
    vec3_t formation_origin;
    bot_goal_t formation_goal;
    bot_goal_t activategoal;
    bot_waypoint_t *checkpoints;
    bot_waypoint_t *patrolpoints;
    bot_waypoint_t *curpatrolpoint;
    int patrolflags;
} bot_state_t;

typedef struct {
    char *name;
    char *string;
    char *resetString;
    char *latchedString;
    int flags;
    int modified;
    int modificationCount;
    float value;
    int integer;
} cvar_t;

typedef struct {
    int allsolid;
    int startsolid;
    float fraction;
    vec3_t endpos;
    cplane_t plane;
    int surfaceFlags;
    int contents;
    int entityNum;
} trace_t;

typedef struct {
    float thinktime;
    vec3_t dir;
    float speed;
    vec3_t viewangles;
    int actionflags;
    int weapon;
} bot_input_t;

typedef struct {
    int type;
    int flags;
    vec3_t origin;
    vec3_t angles;
    vec3_t old_origin;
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
} bot_entitystate_t;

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
    int linked;
    int linkcount;
    int svFlags;
    int bmodel;
    vec3_t mins, maxs;
    int contents;
    vec3_t absmin, absmax;
    vec3_t currentOrigin;
    vec3_t currentAngles;
    int ownerNum;
} entityShared_t;

typedef struct {
    int connected;
} clientPersistant_t;

typedef struct {
    playerState_t ps;
    clientPersistant_t pers;
} gclient_t;

typedef struct {
    entityState_t s;
    char pad1[408 - sizeof(entityState_t)];
    entityShared_t r;
    gclient_t *client;
    int inuse;
    char pad2[792 - 512];
} gentity_t;

typedef struct {
    char pad[0x18330];
} client_t;

typedef struct {
    int initialized;
    int time;
    int snapFlagServerBit;
    client_t *clients;
} serverStatic_t;

extern gentity_t g_entities[];
extern serverStatic_t svs;
extern int gametype;

int Q_vsnprintf(char *dest, const char *fmt, char *args, int size);
void Com_Printf(const char *fmt, ...);
void Com_DPrintf(const char *fmt, ...);
void G_Error(const char *fmt, ...);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
int Q_stricmp(const char *s1, const char *s2);
char *fn_8c06bdd4(char *in, int size, char *out);
float AngleMod(float a);
void AngleVectors(const vec3_t angles, vec3_t forward, vec3_t right, vec3_t up);
unsigned long strlen(const char *s);
char *strcpy(char *d, const char *s);
char *strchr(const char *s, int c);
void *memset(void *d, int c, unsigned long n);
void fn_8c055d78(void *dest, const void *src, int count);
int abs(int v);
cvar_t *Cvar_Get(const char *name, const char *value, int flags);
void Cvar_Set(const char *name, const char *value);
int Cvar_VariableIntegerValue(const char *name);
void Cvar_VariableStringBuffer(const char *name, char *buffer, int size);
void SV_Trace(trace_t *results, const vec3_t start, const vec3_t mins, const vec3_t maxs, const vec3_t end, int passEntityNum, int contentmask);
int SV_BotGetSnapshotEntity(int client, int sequence);
int SV_BotGetConsoleMessage(int client, char *buf, int size);
void SV_ClientThink(client_t *cl, usercmd_t *cmd);
void G_CheckBotSpawn(void);
void *GetClearedMemory(unsigned long size);
int Export_BotLibSetup(void);
int Export_BotLibShutdown(void);
int Export_BotLibVarSet(char *var_name, char *value);
int Export_BotLibStartFrame(float time);
int Export_BotLibLoadMap(const char *mapname);
int Export_BotLibUpdateEntity(int ent, bot_entitystate_t *state);
void AAS_EntityInfo(int entnum, aas_entityinfo_t *info);
int AAS_Initialized(void);
float AAS_Time(void);
void EA_SelectWeapon(int client, int weapon);
void EA_View(int client, vec3_t viewangles);
void EA_GetInput(int client, float thinktime, bot_input_t *input);
void EA_ResetInput(int client);
int BotLoadCharacter(char *charfile, int skill);
void BotFreeCharacter(int character);
float Characteristic_BFloat(int character, int index, float min, float max);
void Characteristic_String(int character, int index, char *buf, int size);
void BotQueueConsoleMessage(int chatstate, int type, char *message);
void BotInitialChat(int chatstate, char *type, int mcontext, char *var0, char *var1, char *var2, char *var3, char *var4, char *var5, char *var6, char *var7);
void BotEnterChat(int chatstate, int client, int sendto);
int BotLoadChatFile(int chatstate, char *chatfile, char *chatname);
void BotSetChatGender(int chatstate, int gender);
int BotAllocChatState(void);
void BotFreeChatState(int handle);
int GeneticParentsAndChildSelection(int numranks, float *ranks, int *parent1, int *parent2, int *child);
void BotInterbreedGoalFuzzyLogic(int parent1, int parent2, int child);
void BotMutateGoalFuzzyLogic(int goalstate, float range);
void BotResetAvoidGoals(int goalstate);
void BotUpdateEntityItems(void);
void BotResetGoalState(int goalstate);
int BotLoadItemWeights(int goalstate, char *filename);
int BotAllocGoalState(int client);
void BotFreeGoalState(int handle);
int BotAllocMoveState(void);
void BotFreeMoveState(int handle);
void BotResetAvoidReach(int movestate);
void BotResetMoveState(int movestate);
int BotLoadWeaponWeights(int weaponstate, char *filename);
void BotResetWeaponState(int weaponstate);
int BotAllocWeaponState(void);
void BotFreeWeaponState(int weaponstate);
int BotCTFTeam(bot_state_t *bs);
int BotPointAreaNum(vec3_t origin);
void BotFreeWaypoints(bot_waypoint_t *wp);
int BotChat_ExitGame(bot_state_t *bs);
void BotChatTest(bot_state_t *bs);
void BotDeathmatchAI(bot_state_t *bs, float thinktime);
void BotSetupDeathmatchAI(void);

bot_state_t *botstates[MAX_CLIENTS];
int numbots;
float regularupdate_time;
cvar_t *bot_thinktime;
cvar_t *bot_memorydump;
int local_time;
int botlib_residual;
int lastbotthink_time;

void BotAI_Print(int type, char *fmt, ...) {
    char str[128];
    char *ap;

    VA_START(ap, fmt);
    Q_vsnprintf(str, fmt, ap, sizeof(str));

    switch (type) {
        case PRT_MESSAGE: {
            Com_Printf("%s", str);
            break;
        }
        case PRT_WARNING: {
            Com_DPrintf("Warning: %s", str);
            break;
        }
        case PRT_ERROR: {
            Com_DPrintf("Error: %s", str);
            break;
        }
        case PRT_FATAL: {
            Com_DPrintf("Fatal: %s", str);
            break;
        }
        case PRT_EXIT: {
            G_Error("Exit: %s", str);
            break;
        }
    }
}

void BotAI_Trace(bsp_trace_t *bsptrace, vec3_t start, vec3_t mins, vec3_t maxs, vec3_t end, int passent, int contentmask) {
    trace_t trace;

    SV_Trace(&trace, start, mins, maxs, end, passent, contentmask);
    bsptrace->allsolid = trace.allsolid;
    bsptrace->startsolid = trace.startsolid;
    bsptrace->fraction = trace.fraction;
    VectorCopy(trace.endpos, bsptrace->endpos);
    bsptrace->plane.dist = trace.plane.dist;
    VectorCopy(trace.plane.normal, bsptrace->plane.normal);
    bsptrace->plane.signbits = trace.plane.signbits;
    bsptrace->plane.type = trace.plane.type;
    bsptrace->surface.value = trace.surfaceFlags;
    bsptrace->ent = trace.entityNum;
    bsptrace->exp_dist = 0;
    bsptrace->sidenum = 0;
    bsptrace->contents = 0;
}

int BotAI_GetClientState(int clientNum, playerState_t *state) {
    gentity_t *ent;

    ent = &g_entities[clientNum];
    if (!ent->inuse) {
        return 0;
    }
    if (!ent->client) {
        return 0;
    }

    fn_8c055d78(state, &ent->client->ps, sizeof(playerState_t));
    return 1;
}

int BotAI_GetEntityState(int entityNum, entityState_t *state) {
    gentity_t *ent;

    ent = &g_entities[entityNum];
    memset(state, 0, sizeof(entityState_t));
    if (!ent->inuse) return 0;
    if (!ent->r.linked) return 0;
    if (ent->r.svFlags & SVF_NOCLIENT) return 0;
    fn_8c055d78(state, &ent->s, sizeof(entityState_t));
    return 1;
}

int BotAI_GetSnapshotEntity(int clientNum, int sequence, entityState_t *state) {
    int entNum;

    entNum = SV_BotGetSnapshotEntity(clientNum, sequence);
    if (entNum == -1) {
        memset(state, 0, sizeof(entityState_t));
        return -1;
    }

    BotAI_GetEntityState(entNum, state);

    return sequence + 1;
}

void BotAI_BotInitialChat(bot_state_t *bs, char *type, ...) {
    int i, mcontext;
    char *ap;
    char *p;
    char *vars[MAX_MATCHVARIABLES];

    memset(vars, 0, sizeof(vars));
    VA_START(ap, type);
    p = VA_ARG_PTR(ap);
    for (i = 0; i < MAX_MATCHVARIABLES; i++) {
        if (!p) {
            break;
        }
        vars[i] = p;
        p = VA_ARG_PTR(ap);
    }

    mcontext = CONTEXT_NORMAL|CONTEXT_NEARBYITEM|CONTEXT_NAMES;
    if (BotCTFTeam(bs) == CTF_TEAM_RED) mcontext |= CONTEXT_CTFREDTEAM;
    else mcontext |= CONTEXT_CTFBLUETEAM;

    BotInitialChat(bs->cs, type, mcontext, vars[0], vars[1], vars[2], vars[3], vars[4], vars[5], vars[6], vars[7]);
}

void BotInterbreedBots(void) {
    float ranks[MAX_CLIENTS];
    int parent1, parent2, child;
    int i;

    for (i = 0; i < MAX_CLIENTS; i++) {
        if (botstates[i] && botstates[i]->inuse) {
            ranks[i] = botstates[i]->num_kills * 2 - botstates[i]->num_deaths;
        }
        else {
            ranks[i] = -1;
        }
    }

    if (GeneticParentsAndChildSelection(MAX_CLIENTS, ranks, &parent1, &parent2, &child)) {
        BotInterbreedGoalFuzzyLogic(botstates[parent1]->gs, botstates[parent2]->gs, botstates[child]->gs);
        BotMutateGoalFuzzyLogic(botstates[child]->gs, 1);
    }
    for (i = 0; i < MAX_CLIENTS; i++) {
        if (botstates[i] && botstates[i]->inuse) {
            botstates[i]->num_kills = 0;
            botstates[i]->num_deaths = 0;
        }
    }
}

void BotEntityInfo(int entnum, aas_entityinfo_t *info) {
    AAS_EntityInfo(entnum, info);
}

int NumBots(void) {
    return numbots;
}

float AngleDifference(float ang1, float ang2) {
    float diff;

    diff = ang1 - ang2;
    if (ang1 > ang2) {
        if (diff > 180.0) diff -= 360.0;
    }
    else {
        if (diff < -180.0) diff += 360.0;
    }
    return diff;
}

float BotChangeViewAngle(float angle, float ideal_angle, float speed) {
    float move;

    angle = AngleMod(angle);
    ideal_angle = AngleMod(ideal_angle);
    if (angle == ideal_angle) return angle;
    move = ideal_angle - angle;
    if (ideal_angle > angle) {
        if (move > 180.0) move -= 360.0;
    }
    else {
        if (move < -180.0) move += 360.0;
    }
    if (move > 0) {
        if (move > speed) move = speed;
    }
    else {
        if (move < -speed) move = -speed;
    }
    return AngleMod(angle + move);
}

void BotChangeViewAngles(bot_state_t *bs, float thinktime) {
    float diff, factor, maxchange, anglespeed;
    int i;

    if (bs->ideal_viewangles[PITCH] > 180) bs->ideal_viewangles[PITCH] -= 360;
    if (bs->enemy >= 0) {
        factor = Characteristic_BFloat(bs->character, CHARACTERISTIC_VIEW_FACTOR, 0.01, 1);
        maxchange = Characteristic_BFloat(bs->character, CHARACTERISTIC_VIEW_MAXCHANGE, 1, 1800);
    }
    else {
        factor = 0.25;
        maxchange = 300;
    }
    maxchange *= thinktime;
    for (i = 0; i < 2; i++) {
        diff = abs(AngleDifference(bs->viewangles[i], bs->ideal_viewangles[i]));
        anglespeed = diff * factor;
        if (anglespeed > maxchange) anglespeed = maxchange;
        bs->viewangles[i] = BotChangeViewAngle(bs->viewangles[i], bs->ideal_viewangles[i], anglespeed);
    }
    if (bs->viewangles[PITCH] > 180) bs->viewangles[PITCH] -= 360;
    EA_View(bs->client, bs->viewangles);
}

void BotInputToUserCommand(bot_input_t *bi, usercmd_t *ucmd, int delta_angles[3], int time) {
    vec3_t angles, forward, right;
    short temp;
    int j;

    memset(ucmd, 0, sizeof(usercmd_t));
    ucmd->serverTime = time;
    if (bi->actionflags & ACTION_DELAYEDJUMP) {
        bi->actionflags |= ACTION_JUMP;
        bi->actionflags &= ~ACTION_DELAYEDJUMP;
    }
    if (bi->actionflags & ACTION_RESPAWN) ucmd->buttons = BUTTON_ATTACK;
    if (bi->actionflags & ACTION_ATTACK) ucmd->buttons |= BUTTON_ATTACK;
    if (bi->actionflags & ACTION_TALK) ucmd->buttons |= BUTTON_TALK;
    if (bi->actionflags & ACTION_GESTURE) ucmd->buttons |= BUTTON_GESTURE;
    if (bi->actionflags & ACTION_USE) ucmd->buttons |= BUTTON_USE_HOLDABLE;
    if (bi->actionflags & ACTION_WALK) ucmd->buttons |= BUTTON_WALKING;
    ucmd->weapon = bi->weapon;
    ucmd->angles[PITCH] = ANGLE2SHORT(bi->viewangles[PITCH]);
    ucmd->angles[YAW] = ANGLE2SHORT(bi->viewangles[YAW]);
    ucmd->angles[ROLL] = ANGLE2SHORT(bi->viewangles[ROLL]);
    for (j = 0; j < 3; j++) {
        temp = ucmd->angles[j] - delta_angles[j];
        ucmd->angles[j] = temp;
    }
    if (bi->dir[2]) angles[PITCH] = bi->viewangles[PITCH];
    else angles[PITCH] = 0;
    angles[YAW] = bi->viewangles[YAW];
    angles[ROLL] = 0;
    AngleVectors(angles, forward, right, NULL);
    bi->speed = bi->speed * 127 / 400;
    ucmd->forwardmove = DotProduct(forward, bi->dir) * bi->speed;
    ucmd->rightmove = DotProduct(right, bi->dir) * bi->speed;
    ucmd->upmove = abs(forward[2]) * bi->dir[2] * bi->speed;
    if (bi->actionflags & ACTION_MOVEFORWARD) ucmd->forwardmove += 127;
    if (bi->actionflags & ACTION_MOVEBACK) ucmd->forwardmove -= 127;
    if (bi->actionflags & ACTION_MOVELEFT) ucmd->rightmove -= 127;
    if (bi->actionflags & ACTION_MOVERIGHT) ucmd->rightmove += 127;
    if (bi->actionflags & ACTION_JUMP) ucmd->upmove += 127;
    if (bi->actionflags & ACTION_CROUCH) ucmd->upmove -= 127;
}

void BotUpdateInput(bot_state_t *bs, int time) {
    bot_input_t bi;
    int j;

    for (j = 0; j < 3; j++) {
        bs->viewangles[j] = AngleMod(bs->viewangles[j] + SHORT2ANGLE(bs->cur_ps.delta_angles[j]));
    }
    BotChangeViewAngles(bs, (float) time / 1000);
    EA_GetInput(bs->client, (float) time / 1000, &bi);
    if (bi.actionflags & ACTION_RESPAWN) {
        if (bs->lastucmd.buttons & BUTTON_ATTACK) bi.actionflags &= ~(ACTION_RESPAWN|ACTION_ATTACK);
    }
    BotInputToUserCommand(&bi, &bs->lastucmd, bs->cur_ps.delta_angles, time);
    bs->lastucmd.serverTime = time;
    for (j = 0; j < 3; j++) {
        bs->viewangles[j] = AngleMod(bs->viewangles[j] - SHORT2ANGLE(bs->cur_ps.delta_angles[j]));
    }
}

void BotAIRegularUpdate(void) {
    if (regularupdate_time < AAS_Time()) {
        BotUpdateEntityItems();
        regularupdate_time = AAS_Time() + 1;
    }
}

int BotAI(int client, float thinktime) {
    bot_state_t *bs;
    char buf[1024], *args;
    int j;

    EA_ResetInput(client);
    bs = botstates[client];
    if (!bs || !bs->inuse) {
        BotAI_Print(PRT_FATAL, "client %d hasn't been setup\n", client);
        return BLERR_AICLIENTNOTSETUP;
    }

    BotAI_GetClientState(client, &bs->cur_ps);

    while (SV_BotGetConsoleMessage(client, buf, sizeof(buf))) {
        args = strchr(buf, ' ');
        if (!args) continue;
        *args++ = '\0';

        fn_8c06bdd4(args, strlen(args) + 1, args);

        if (!Q_stricmp(buf, "cp "))
            { }
        else if (!Q_stricmp(buf, "cs"))
            { }
        else if (!Q_stricmp(buf, "print")) {
            BotQueueConsoleMessage(bs->cs, CMS_NORMAL, args);
        }
        else if (!Q_stricmp(buf, "chat")) {
            BotQueueConsoleMessage(bs->cs, CMS_CHAT, args);
        }
        else if (!Q_stricmp(buf, "tchat")) {
            BotQueueConsoleMessage(bs->cs, CMS_CHAT, args);
        }
        else if (!Q_stricmp(buf, "scores"))
            { }
    }
    for (j = 0; j < 3; j++) {
        bs->viewangles[j] = AngleMod(bs->viewangles[j] + SHORT2ANGLE(bs->cur_ps.delta_angles[j]));
    }
    bs->ltime += thinktime;
    bs->thinktime = thinktime;
    VectorCopy(bs->cur_ps.origin, bs->origin);
    VectorCopy(bs->cur_ps.origin, bs->eye);
    bs->eye[2] += bs->cur_ps.viewheight;
    bs->areanum = BotPointAreaNum(bs->origin);
    BotDeathmatchAI(bs, thinktime);
    EA_SelectWeapon(bs->client, bs->weaponnum);
    for (j = 0; j < 3; j++) {
        bs->viewangles[j] = AngleMod(bs->viewangles[j] - SHORT2ANGLE(bs->cur_ps.delta_angles[j]));
    }
    return BLERR_NOERROR;
}

void BotScheduleBotThink(void) {
    int i, botnum;

    botnum = 0;

    for (i = 0; i < MAX_CLIENTS; i++) {
        if (!botstates[i] || !botstates[i]->inuse) {
            continue;
        }
        botstates[i]->botthink_residual = bot_thinktime->integer * botnum / numbots;
        botnum++;
    }
}

int BotAISetupClient(int client, bot_settings_t *settings) {
    char filename[MAX_PATH], name[MAX_PATH], gender[MAX_PATH];
    bot_state_t *bs;
    int errnum;

    if (!botstates[client]) botstates[client] = GetClearedMemory(sizeof(bot_state_t));
    bs = botstates[client];

    if (bs && bs->inuse) {
        BotAI_Print(PRT_FATAL, "client %d already setup\n", client);
        return 0;
    }

    if (!AAS_Initialized()) {
        BotAI_Print(PRT_FATAL, "AAS not initialized\n");
        return 0;
    }

    bs->character = BotLoadCharacter(settings->characterfile, settings->skill);
    if (!bs->character) {
        BotAI_Print(PRT_FATAL, "couldn't load skill %d from %s\n", settings->skill, settings->characterfile);
        return 0;
    }
    fn_8c055d78(&bs->settings, settings, sizeof(bot_settings_t));
    bs->gs = BotAllocGoalState(client);
    Characteristic_String(bs->character, CHARACTERISTIC_ITEMWEIGHTS, filename, MAX_PATH);
    errnum = BotLoadItemWeights(bs->gs, filename);
    if (errnum != BLERR_NOERROR) {
        BotFreeGoalState(bs->gs);
        return 0;
    }
    bs->ws = BotAllocWeaponState();
    Characteristic_String(bs->character, CHARACTERISTIC_WEAPONWEIGHTS, filename, MAX_PATH);
    errnum = BotLoadWeaponWeights(bs->ws, filename);
    if (errnum != BLERR_NOERROR) {
        BotFreeGoalState(bs->gs);
        BotFreeWeaponState(bs->ws);
        return 0;
    }
    bs->cs = BotAllocChatState();
    if (gametype >= GT_TEAM) {
        Characteristic_String(bs->character, CHARACTERISTIC_CHAT_NAME, name, MAX_PATH);
        errnum = BotLoadChatFile(bs->cs, "teamplay.c", name);
        if (errnum != BLERR_NOERROR) {
            BotFreeChatState(bs->cs);
            BotFreeGoalState(bs->gs);
            BotFreeWeaponState(bs->ws);
            return 0;
        }
    }
    Characteristic_String(bs->character, CHARACTERISTIC_GENDER, gender, MAX_PATH);
    if (*gender == 'f' || *gender == 'F') BotSetChatGender(bs->cs, CHAT_GENDERFEMALE);
    else if (*gender == 'm' || *gender == 'M') BotSetChatGender(bs->cs, CHAT_GENDERMALE);
    else BotSetChatGender(bs->cs, CHAT_GENDERLESS);

    bs->inuse = 1;
    bs->client = client;
    bs->entitynum = client;
    bs->setupcount = 4;
    bs->entergame_time = AAS_Time();
    bs->ms = BotAllocMoveState();
    bs->walker = Characteristic_BFloat(bs->character, CHARACTERISTIC_WALKER, 0, 1);
    numbots++;

    if (Cvar_VariableIntegerValue("bot_testichat")) {
        Export_BotLibVarSet("bot_testichat", "1");
        BotChatTest(bs);
    }
    BotScheduleBotThink();
    return 1;
}

int BotAIShutdownClient(int client) {
    bot_state_t *bs;

    bs = botstates[client];
    if (!bs || !bs->inuse) {
        return BLERR_AICLIENTALREADYSHUTDOWN;
    }

    if (BotChat_ExitGame(bs)) {
        BotEnterChat(bs->cs, bs->client, CHAT_ALL);
    }

    BotFreeMoveState(bs->ms);
    BotFreeGoalState(bs->gs);
    BotFreeChatState(bs->cs);
    BotFreeWeaponState(bs->ws);
    BotFreeCharacter(bs->character);
    BotFreeWaypoints(bs->checkpoints);
    BotFreeWaypoints(bs->patrolpoints);
    memset(bs, 0, sizeof(bot_state_t));
    bs->inuse = 0;
    numbots--;
    return BLERR_NOERROR;
}

void BotResetState(bot_state_t *bs) {
    int client, entitynum, inuse;
    int movestate, goalstate, chatstate, weaponstate;
    bot_settings_t settings;
    int character;
    playerState_t ps;
    float entergame_time;

    fn_8c055d78(&settings, &bs->settings, sizeof(bot_settings_t));
    fn_8c055d78(&ps, &bs->cur_ps, sizeof(playerState_t));
    inuse = bs->inuse;
    client = bs->client;
    entitynum = bs->entitynum;
    character = bs->character;
    movestate = bs->ms;
    goalstate = bs->gs;
    chatstate = bs->cs;
    weaponstate = bs->ws;
    entergame_time = bs->entergame_time;
    BotFreeWaypoints(bs->checkpoints);
    BotFreeWaypoints(bs->patrolpoints);
    memset(bs, 0, sizeof(bot_state_t));
    bs->ms = movestate;
    bs->gs = goalstate;
    bs->cs = chatstate;
    bs->ws = weaponstate;
    fn_8c055d78(&bs->cur_ps, &ps, sizeof(playerState_t));
    fn_8c055d78(&bs->settings, &settings, sizeof(bot_settings_t));
    bs->inuse = inuse;
    bs->client = client;
    bs->entitynum = entitynum;
    bs->character = character;
    bs->entergame_time = entergame_time;
    if (bs->ms) BotResetMoveState(bs->ms);
    if (bs->gs) BotResetGoalState(bs->gs);
    if (bs->ws) BotResetWeaponState(bs->ws);
    if (bs->gs) BotResetAvoidGoals(bs->gs);
    if (bs->ms) BotResetAvoidReach(bs->ms);
}

int BotAILoadMap(int restart) {
    int i;
    cvar_t *mapname;

    if (!restart) {
        mapname = Cvar_Get("mapname", "", 68);
        Export_BotLibLoadMap(mapname->string);
    }

    for (i = 0; i < MAX_CLIENTS; i++) {
        if (botstates[i] && botstates[i]->inuse) {
            BotResetState(botstates[i]);
            botstates[i]->setupcount = 4;
        }
    }

    BotSetupDeathmatchAI();

    return BLERR_NOERROR;
}

int BotAIStartFrame(int time) {
    int i;
    gentity_t *ent;
    bot_entitystate_t state;
    int elapsed_time, thinktime;

    G_CheckBotSpawn();

    if (bot_memorydump->integer) {
        Export_BotLibVarSet("memorydump", "1");
        Cvar_Set("memorydump", "0");
    }
    if (bot_thinktime->integer != lastbotthink_time) {
        lastbotthink_time = bot_thinktime->integer;
        BotScheduleBotThink();
    }

    elapsed_time = time - local_time;
    local_time = time;

    botlib_residual += elapsed_time;

    if (elapsed_time > bot_thinktime->integer) thinktime = elapsed_time;
    else thinktime = bot_thinktime->integer;

    if (botlib_residual >= thinktime) {
        botlib_residual -= thinktime;

        Export_BotLibStartFrame((float) time / 1000);

        if (!AAS_Initialized()) return BLERR_NOERROR;

        for (i = 0; i < MAX_GENTITIES; i++) {
            ent = &g_entities[i];
            if (!ent->inuse) continue;
            if (!ent->r.linked) continue;
            if (ent->r.svFlags & SVF_NOCLIENT) continue;
            memset(&state, 0, sizeof(bot_entitystate_t));
            VectorCopy(ent->r.currentOrigin, state.origin);
            VectorCopy(ent->r.currentAngles, state.angles);
            VectorCopy(ent->s.origin2, state.old_origin);
            VectorCopy(ent->r.mins, state.mins);
            VectorCopy(ent->r.maxs, state.maxs);
            state.type = ent->s.eType;
            state.flags = ent->s.eFlags;
            if (ent->r.bmodel) state.solid = SOLID_BSP;
            else state.solid = SOLID_BBOX;
            state.groundent = ent->s.groundEntityNum;
            state.modelindex = ent->s.modelindex;
            state.modelindex2 = ent->s.modelindex2;
            state.frame = ent->s.frame;
            state.event = ent->s.event;
            state.eventParm = ent->s.eventParm;
            state.powerups = ent->s.powerups;
            state.legsAnim = ent->s.legsAnim;
            state.torsoAnim = ent->s.torsoAnim;
            state.weapon = ent->s.weapon;
            Export_BotLibUpdateEntity(i, &state);
        }

        BotAIRegularUpdate();
    }

    for (i = 0; i < MAX_CLIENTS; i++) {
        if (!botstates[i] || !botstates[i]->inuse) {
            continue;
        }
        botstates[i]->botthink_residual += elapsed_time;
        if (botstates[i]->botthink_residual >= thinktime) {
            botstates[i]->botthink_residual -= thinktime;

            if (!AAS_Initialized()) return BLERR_NOERROR;

            if (g_entities[i].client->pers.connected == CON_CONNECTED) {
                BotAI(i, (float) thinktime / 1000);
            }
        }
    }

    for (i = 0; i < MAX_CLIENTS; i++) {
        if (!botstates[i] || !botstates[i]->inuse) {
            continue;
        }
        if (g_entities[i].client->pers.connected == CON_CONNECTED) {
            BotUpdateInput(botstates[i], time);
            SV_ClientThink(&svs.clients[botstates[i]->client], &botstates[i]->lastucmd);
        }
    }

    return BLERR_NOERROR;
}

int BotInitLibrary(void) {
    char buf[144];

    Cvar_VariableStringBuffer("sv_maxclients", buf, sizeof(buf));
    if (!strlen(buf)) strcpy(buf, "8");
    Export_BotLibVarSet("maxclients", buf);
    Com_sprintf(buf, sizeof(buf), "%d", MAX_GENTITIES);
    Export_BotLibVarSet("maxentities", buf);
    Cvar_VariableStringBuffer("sv_mapChecksum", buf, sizeof(buf));
    if (strlen(buf)) Export_BotLibVarSet("sv_mapChecksum", buf);
    Cvar_VariableStringBuffer("max_aaslinks", buf, sizeof(buf));
    if (strlen(buf)) Export_BotLibVarSet("max_aaslinks", buf);
    Cvar_VariableStringBuffer("max_levelitems", buf, sizeof(buf));
    if (strlen(buf)) Export_BotLibVarSet("max_levelitems", buf);
    Cvar_VariableStringBuffer("autolaunchbspc", buf, sizeof(buf));
    if (strlen(buf)) Export_BotLibVarSet("autolaunchbspc", "1");
    Cvar_VariableStringBuffer("g_gametype", buf, sizeof(buf));
    if (!strlen(buf)) strcpy(buf, "0");
    Export_BotLibVarSet("g_gametype", buf);
    Cvar_VariableStringBuffer("bot_developer", buf, sizeof(buf));
    if (!strlen(buf)) strcpy(buf, "0");
    Export_BotLibVarSet("bot_developer", buf);
    Cvar_VariableStringBuffer("bot_developer", buf, sizeof(buf));
    if (!strlen(buf)) strcpy(buf, "0");
    Export_BotLibVarSet("log", buf);
    Cvar_VariableStringBuffer("bot_nochat", buf, sizeof(buf));
    if (strlen(buf)) Export_BotLibVarSet("nochat", buf);
    Cvar_VariableStringBuffer("forceclustering", buf, sizeof(buf));
    if (strlen(buf)) Export_BotLibVarSet("forceclustering", buf);
    Cvar_VariableStringBuffer("forcereachability", buf, sizeof(buf));
    if (strlen(buf)) Export_BotLibVarSet("forcereachability", buf);
    Cvar_VariableStringBuffer("nooptimize", buf, sizeof(buf));
    if (strlen(buf)) Export_BotLibVarSet("nooptimize", buf);
    Cvar_VariableStringBuffer("framereachability", buf, sizeof(buf));
    if (!strlen(buf)) strcpy(buf, "20");
    Export_BotLibVarSet("framereachability", buf);
    Cvar_VariableStringBuffer("bot_reloadcharacters", buf, sizeof(buf));
    if (!strlen(buf)) strcpy(buf, "0");
    Export_BotLibVarSet("bot_reloadcharacters", buf);
    Cvar_VariableStringBuffer("fs_basepath", buf, sizeof(buf));
    if (strlen(buf)) Export_BotLibVarSet("basedir", buf);
    Cvar_VariableStringBuffer("fs_game", buf, sizeof(buf));
    if (strlen(buf)) Export_BotLibVarSet("gamedir", buf);
    Cvar_VariableStringBuffer("fs_cdpath", buf, sizeof(buf));
    if (strlen(buf)) Export_BotLibVarSet("cddir", buf);
    return Export_BotLibSetup();
}

int BotAISetup(int restart) {
    int errnum;

    bot_thinktime = Cvar_Get("bot_thinktime", "100", 0);
    bot_memorydump = Cvar_Get("memorydump", "0", 0);

    if (restart) {
        return BLERR_NOERROR;
    }

    memset(botstates, 0, sizeof(botstates));

    errnum = BotInitLibrary();
    if (errnum != BLERR_NOERROR) return BLERR_NOERROR;
    local_time = 0;
    botlib_residual = 0;
    lastbotthink_time = 0;
    return BLERR_NOERROR;
}

int BotAIShutdown(int restart) {
    int i;

    if (restart) {
        for (i = 0; i < MAX_CLIENTS; i++) {
            if (botstates[i] && botstates[i]->inuse) {
                BotAIShutdownClient(botstates[i]->client);
            }
        }
        return BLERR_NOERROR;
    }
    Export_BotLibShutdown();
    return BLERR_NOERROR;
}
