/* g_client.c; the DC build starts sinking bodies 100 ms after queueing them, and has a "client" userinfo key
   for local players and cvar-driven spawn loadouts. */
#define strcmp _builtin_strcmp
#define strcpy _builtin_strcpy
#define NULL ((void *)0)
#define MAX_CLIENTS 4
#define MAX_GENTITIES 1024
#define MAX_STRING_CHARS 1024
#define MAX_INFO_STRING 1024
#define MAX_QPATH 64
#define MAX_SPAWN_VARS 64
#define MAX_SPAWN_VARS_CHARS 2048
#define MAX_PERSISTANT 16
#define MAX_SPAWN_POINTS 128
#define BODY_QUEUE_SIZE 8
#define ENTITYNUM_NONE 1023
#define CS_PLAYERS 544
#define FOFS(x) ((int)(long)&(((gentity_t *)0)->x))
#define ANGLE2SHORT(x) ((int)((x) * 65536 / 360) & 65535)
#define VectorCopy(a, b) ((b)[0] = (a)[0], (b)[1] = (a)[1], (b)[2] = (a)[2])
#define VectorAdd(a, b, c) ((c)[0] = (a)[0] + (b)[0], (c)[1] = (a)[1] + (b)[1], (c)[2] = (a)[2] + (b)[2])
#define VectorSubtract(a, b, c) ((c)[0] = (a)[0] - (b)[0], (c)[1] = (a)[1] - (b)[1], (c)[2] = (a)[2] - (b)[2])
#define Q_COLOR_ESCAPE '^'
#define FL_NO_BOTS 0x00002000
#define FL_NO_HUMANS 0x00004000
#define SVF_BOT 0x00000008
#define CONTENTS_SOLID 1
#define CONTENTS_PLAYERCLIP 0x10000
#define CONTENTS_BODY 0x2000000
#define CONTENTS_CORPSE 0x4000000
#define CONTENTS_NODROP 0x80000000
#define MASK_PLAYERSOLID (CONTENTS_SOLID | CONTENTS_PLAYERCLIP | CONTENTS_BODY)
#define EF_DEAD 0x00000001
#define EF_TELEPORT_BIT 0x00000004
#define PMF_TIME_KNOCKBACK 64
#define PMF_RESPAWNED 512
#define TR_STATIONARY 0
#define TR_GRAVITY 5
#define CON_DISCONNECTED 0
#define CON_CONNECTING 1
#define CON_CONNECTED 2
#define TEAM_FREE 0
#define TEAM_RED 1
#define TEAM_BLUE 2
#define TEAM_SPECTATOR 3
#define TEAM_NUM_TEAMS 4
#define TEAM_BEGIN 0
#define TEAM_ACTIVE 1
#define SPECTATOR_FOLLOW 2
#define SPECTATOR_SCOREBOARD 3
#define GT_TOURNAMENT 1
#define GT_TEAM 3
#define GT_CTF 4
#define STAT_HEALTH 0
#define STAT_WEAPONS 2
#define STAT_ARMOR 3
#define STAT_MAX_HEALTH 6
#define PERS_TEAM 3
#define PERS_SPAWN_COUNT 4
#define WP_GAUNTLET 1
#define WP_MACHINEGUN 2
#define WP_GRAPPLING_HOOK 10
#define WP_NUM_WEAPONS 11
#define WEAPON_READY 0
#define EV_PLAYER_TELEPORT_IN 42
#define EV_PLAYER_TELEPORT_OUT 43
#define GIB_HEALTH -40
#define ANIM_TOGGLEBIT 128
#define BOTH_DEATH1 0
#define BOTH_DEAD1 1
#define BOTH_DEATH2 2
#define BOTH_DEAD2 3
#define BOTH_DEATH3 4
#define BOTH_DEAD3 5
#define TORSO_STAND 11
#define LEGS_IDLE 22

typedef float vec_t;
typedef vec_t vec3_t[3];
typedef enum {qfalse, qtrue} qboolean;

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
    int trType;
    int trTime;
    int trDuration;
    vec3_t trBase;
    vec3_t trDelta;
} trajectory_t;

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

typedef struct gitem_s {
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
    int persistant[MAX_PERSISTANT];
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
    int state;
    int location;
    int captures;
    int basedefense;
    int carrierdefense;
    int flagrecovery;
    int fragcarrier;
    int assists;
    float lasthurtcarrier;
    float lastreturnedflag;
    float flagsince;
    float lastfraggedcarrier;
} playerTeamState_t;

typedef struct {
    int connected;
    usercmd_t cmd;
    qboolean localClient;
    qboolean initialSpawn;
    qboolean predictItemPickup;
    char netname[32];
    int maxHealth;
    int enterTime;
    playerTeamState_t teamState;
    int voteCount;
    int clientValue; /* the "client" userinfo key of a local client; name unknown */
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
    clientSession_t sess;
    qboolean readyToExit;
    qboolean noclip;
    int lastCmdTime;
    int buttons;
    int oldbuttons;
    int latched_buttons;
    int damage_armor;
    int damage_blood;
    int damage_knockback;
    vec3_t damage_from;
    qboolean damage_fromWorld;
    int lastkilled_client;
    int lasthurt_client;
    int lasthurt_mod;
    int respawnTime;
    int inactivityTime;
    qboolean inactivityWarning;
    int rewardTime;
    int airOutTime;
    int lastKillTime;
    qboolean fireHeld;
    struct gentity_s *hook;
    int switchTeamTime;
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
    int legsAnim;
    int torsoAnim;
} entityState_t;

typedef struct {
    entityState_t unused;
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

typedef enum {
    MOVER_POS1,
    MOVER_POS2,
    MOVER_1TO2,
    MOVER_2TO1
} moverState_t;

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
    float physicsBounce;
    int clipmask;
    moverState_t moverState;
    int soundPos1;
    int sound1to2;
    int sound2to1;
    int soundPos2;
    int soundLoop;
    gentity_t *parent;
    gentity_t *nextTrain;
    gentity_t *prevTrain;
    vec3_t pos1, pos2;
    char *message;
    int timestamp;
    float angle;
    char *target;
    char *targetname;
    char *team;
    gentity_t *target_ent;
    float speed;
    vec3_t movedir;
    int nextthink;
    void (*think)(gentity_t *self);
    void (*reached)(gentity_t *self);
    void (*blocked)(gentity_t *self, gentity_t *other);
    void (*touch)(gentity_t *self, gentity_t *other, trace_t *trace);
    void (*use)(gentity_t *self, gentity_t *other, gentity_t *activator);
    void (*pain)(gentity_t *self, gentity_t *attacker, int damage);
    void (*die)(gentity_t *self, gentity_t *inflictor, gentity_t *attacker, int damage, int mod);
    int pain_debounce_time;
    int fly_sound_debounce_time;
    int last_move_time;
    int health;
    qboolean takedamage;
    int damage;
    int splashDamage;
    int splashRadius;
    int methodOfDeath;
    int splashMethodOfDeath;
    int count;
    gentity_t *chain;
    gentity_t *enemy;
    gentity_t *activator;
    gentity_t *teamchain;
    gentity_t *teammaster;
    int watertype;
    int waterlevel;
    int noise_index;
    float wait;
    float random;
    gitem_t *item;
    qboolean botDelayBegin;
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
extern vec3_t vec3_origin;
extern gitem_t bg_itemlist[];
extern qboolean itemRegistered[];
extern cvar_t *g_8c316948;
extern cvar_t *g_8c31695c;
extern cvar_t *g_8c316988;

static vec3_t playerMins = {-15, -15, -24};
static vec3_t playerMaxs = {15, 15, 32};

int strcmp(const char *s1, const char *s2);
char *strcpy(char *dest, const char *src);
char *strchr(const char *s, int c);
int atoi(const char *s);
void *memset(void *dest, int c, unsigned long count);
int rand(void);
char *va(char *format, ...);
void Q_strncpyz(char *dest, const char *src, int destsize);
void Q_strcat(char *dest, int size, const char *src);
char *Info_ValueForKey(const char *s, const char *key);
qboolean Info_Validate(const char *s);
void G_Error(const char *fmt, ...);
void G_LogPrintf(const char *fmt, ...);
vec_t VectorLength(const vec3_t v);
qboolean G_SpawnInt(const char *key, const char *defaultString, int *out);
gentity_t *G_Find(gentity_t *from, int fieldofs, const char *match);
gentity_t *G_Spawn(void);
void G_InitGentity(gentity_t *e);
gentity_t *G_TempEntity(vec3_t origin, int event);
void G_SetOrigin(gentity_t *ent, vec3_t origin);
void G_KillBox(gentity_t *ent);
void G_UseTargets(gentity_t *ent, gentity_t *activator);
void FindIntermissionPoint(void);
void MoveClientToIntermission(gentity_t *ent);
void CalculateRanks(void);
gentity_t *SelectCTFSpawnPoint(int team, int teamstate, vec3_t origin, vec3_t angles);
void G_InitSessionData(gclient_t *client, char *userinfo);
void G_ReadSessionData(gclient_t *client);
void body_die(gentity_t *self, gentity_t *inflictor, gentity_t *attacker, int damage, int meansOfDeath);
void player_die(gentity_t *self, gentity_t *inflictor, gentity_t *attacker, int damage, int meansOfDeath);
void TossClientItems(gentity_t *self);
void StopFollowing(gentity_t *ent);
gitem_t *BG_FindItemForWeapon(int weapon);
void Add_Ammo(gentity_t *ent, int weapon, int count);
void BG_PlayerStateToEntityState(playerState_t *ps, entityState_t *s, qboolean snap);
qboolean G_BotConnect(int clientNum, qboolean restart);
void G_QueueBotBegin(int clientNum);
void ClientThink(int clientNum);
void ClientEndFrame(gentity_t *ent);
int BotAIShutdownClient(int client);
void SV_GameSendServerCommand(int clientNum, const char *text);
void SV_SetConfigstring(int num, const char *string);
void SV_GetUserinfo(int num, char *buffer, int bufferSize);
void SV_GetUsercmd(int clientNum, usercmd_t *cmd);
void SV_LinkEntity(gentity_t *ent);
void SV_UnlinkEntity(gentity_t *ent);
int SV_AreaEntities(const vec3_t mins, const vec3_t maxs, int *list, int maxcount);
int SV_PointContents(const vec3_t point, int passEntityNum);

void SP_info_player_deathmatch(gentity_t *ent) {
    int i;

    G_SpawnInt("nobots", "0", &i);
    if (i) {
        ent->flags |= FL_NO_BOTS;
    }
    G_SpawnInt("nohumans", "0", &i);
    if (i) {
        ent->flags |= FL_NO_HUMANS;
    }
}

void SP_info_player_start(gentity_t *ent) {
    ent->classname = "info_player_deathmatch";
    SP_info_player_deathmatch(ent);
}

void SP_info_player_intermission(gentity_t *ent) {
    (void)ent;
}

qboolean SpotWouldTelefrag(gentity_t *spot) {
    int i, num;
    int touch[MAX_GENTITIES];
    gentity_t *hit;
    vec3_t mins, maxs;

    VectorAdd(spot->s.origin, playerMins, mins);
    VectorAdd(spot->s.origin, playerMaxs, maxs);
    num = SV_AreaEntities(mins, maxs, touch, MAX_GENTITIES);

    for (i = 0; i < num; i++) {
        hit = &g_entities[touch[i]];
        if (hit->client && hit->client->ps.stats[STAT_HEALTH] > 0) {
            return qtrue;
        }
    }
    return qfalse;
}

gentity_t *SelectNearestDeathmatchSpawnPoint(vec3_t from) {
    gentity_t *spot;
    vec3_t delta;
    float dist, nearestDist;
    gentity_t *nearestSpot;

    nearestDist = 999999;
    nearestSpot = NULL;
    spot = NULL;

    while ((spot = G_Find(spot, FOFS(classname), "info_player_deathmatch")) != NULL) {
        VectorSubtract(spot->s.origin, from, delta);
        dist = VectorLength(delta);
        if (dist < nearestDist) {
            nearestDist = dist;
            nearestSpot = spot;
        }
    }
    return nearestSpot;
}

gentity_t *SelectRandomDeathmatchSpawnPoint(void) {
    gentity_t *spot;
    int count;
    int selection;
    gentity_t *spots[MAX_SPAWN_POINTS];

    count = 0;
    spot = NULL;

    while ((spot = G_Find(spot, FOFS(classname), "info_player_deathmatch")) != NULL) {
        if (SpotWouldTelefrag(spot)) {
            continue;
        }
        spots[count] = spot;
        count++;
    }

    if (!count) {
        return G_Find(NULL, FOFS(classname), "info_player_deathmatch");
    }

    selection = rand() % count;
    return spots[selection];
}

gentity_t *SelectSpawnPoint(vec3_t avoidPoint, vec3_t origin, vec3_t angles) {
    gentity_t *spot;
    gentity_t *nearestSpot;

    nearestSpot = SelectNearestDeathmatchSpawnPoint(avoidPoint);

    spot = SelectRandomDeathmatchSpawnPoint();
    if (spot == nearestSpot) {
        spot = SelectRandomDeathmatchSpawnPoint();
        if (spot == nearestSpot) {
            spot = SelectRandomDeathmatchSpawnPoint();
        }
    }

    if (!spot) {
        G_Error("Couldn't find a spawn point");
    }

    VectorCopy(spot->s.origin, origin);
    origin[2] += 9;
    VectorCopy(spot->s.angles, angles);

    return spot;
}

gentity_t *SelectInitialSpawnPoint(vec3_t origin, vec3_t angles) {
    gentity_t *spot;

    spot = NULL;
    while ((spot = G_Find(spot, FOFS(classname), "info_player_deathmatch")) != NULL) {
        if (spot->spawnflags & 1) {
            break;
        }
    }

    if (!spot || SpotWouldTelefrag(spot)) {
        return SelectSpawnPoint(vec3_origin, origin, angles);
    }

    VectorCopy(spot->s.origin, origin);
    origin[2] += 9;
    VectorCopy(spot->s.angles, angles);

    return spot;
}

gentity_t *SelectSpectatorSpawnPoint(vec3_t origin, vec3_t angles) {
    FindIntermissionPoint();

    VectorCopy(level.intermission_origin, origin);
    VectorCopy(level.intermission_angle, angles);

    return NULL;
}

void InitBodyQue(void) {
    int i;
    gentity_t *ent;

    level.bodyQueIndex = 0;
    for (i = 0; i < BODY_QUEUE_SIZE; i++) {
        ent = G_Spawn();
        ent->classname = "bodyque";
        ent->neverFree = qtrue;
        level.bodyQue[i] = ent;
    }
}

void BodySink(gentity_t *ent) {
    if (level.time - ent->timestamp > 1500) {
        SV_UnlinkEntity(ent);
        ent->physicsObject = qfalse;
        return;
    }
    ent->nextthink = level.time + 100;
    ent->s.pos.trBase[2] -= 1;
}

void CopyToBodyQue(gentity_t *ent) {
    gentity_t *body;
    int contents;

    SV_UnlinkEntity(ent);

    contents = SV_PointContents(ent->s.origin, -1);
    if (contents & CONTENTS_NODROP) {
        return;
    }

    body = level.bodyQue[level.bodyQueIndex];
    level.bodyQueIndex = (level.bodyQueIndex + 1) % BODY_QUEUE_SIZE;

    SV_UnlinkEntity(body);

    body->s = ent->s;
    body->s.eFlags = EF_DEAD;
    body->s.powerups = 0;
    body->s.loopSound = 0;
    body->s.number = body - g_entities;
    body->timestamp = level.time;
    body->physicsObject = qtrue;
    body->physicsBounce = 0;
    if (body->s.groundEntityNum == ENTITYNUM_NONE) {
        body->s.pos.trType = TR_GRAVITY;
        body->s.pos.trTime = level.time;
        VectorCopy(ent->client->ps.velocity, body->s.pos.trDelta);
    } else {
        body->s.pos.trType = TR_STATIONARY;
    }
    body->s.event = 0;

    switch (body->s.legsAnim & ~ANIM_TOGGLEBIT) {
    case BOTH_DEATH1:
    case BOTH_DEAD1:
        body->s.torsoAnim = body->s.legsAnim = BOTH_DEAD1;
        break;
    case BOTH_DEATH2:
    case BOTH_DEAD2:
        body->s.torsoAnim = body->s.legsAnim = BOTH_DEAD2;
        break;
    case BOTH_DEATH3:
    case BOTH_DEAD3:
    default:
        body->s.torsoAnim = body->s.legsAnim = BOTH_DEAD3;
        break;
    }

    body->r.svFlags = ent->r.svFlags;
    VectorCopy(ent->r.mins, body->r.mins);
    VectorCopy(ent->r.maxs, body->r.maxs);
    VectorCopy(ent->r.absmin, body->r.absmin);
    VectorCopy(ent->r.absmax, body->r.absmax);

    body->clipmask = CONTENTS_SOLID | CONTENTS_PLAYERCLIP;
    body->r.contents = CONTENTS_CORPSE;
    body->r.ownerNum = ent->r.ownerNum;

    body->nextthink = level.time + 100;
    body->think = BodySink;

    body->die = body_die;

    if (ent->health <= GIB_HEALTH) {
        body->takedamage = qfalse;
    } else {
        body->takedamage = qtrue;
    }

    VectorCopy(body->s.pos.trBase, body->r.currentOrigin);
    SV_LinkEntity(body);
}

void SetClientViewAngle(gentity_t *ent, vec3_t angle) {
    int i;

    for (i = 0; i < 3; i++) {
        int cmdAngle;

        cmdAngle = ANGLE2SHORT(angle[i]);
        ent->client->ps.delta_angles[i] = cmdAngle - ent->client->pers.cmd.angles[i];
    }
    VectorCopy(angle, ent->s.angles);
    VectorCopy(ent->s.angles, ent->client->ps.viewangles);
}

void ClientSpawn(gentity_t *ent);

void respawn(gentity_t *ent) {
    gentity_t *tent;

    CopyToBodyQue(ent);
    ClientSpawn(ent);

    tent = G_TempEntity(ent->client->ps.origin, EV_PLAYER_TELEPORT_IN);
    tent->s.clientNum = ent->s.clientNum;
}

int PickTeam(int ignoreClientNum) {
    int i;
    int counts[TEAM_NUM_TEAMS];

    memset(counts, 0, sizeof(counts));

    for (i = 0; i < level.maxclients; i++) {
        if (i == ignoreClientNum) {
            continue;
        }
        if (level.clients[i].pers.connected == CON_DISCONNECTED) {
            continue;
        }
        if (level.clients[i].sess.sessionTeam == TEAM_BLUE) {
            counts[TEAM_BLUE]++;
        } else if (level.clients[i].sess.sessionTeam == TEAM_RED) {
            counts[TEAM_RED]++;
        }
    }

    if (counts[TEAM_BLUE] > counts[TEAM_RED]) {
        return TEAM_RED;
    }
    if (counts[TEAM_RED] > counts[TEAM_BLUE]) {
        return TEAM_BLUE;
    }
    if (level.teamScores[TEAM_BLUE] > level.teamScores[TEAM_RED]) {
        return TEAM_RED;
    }
    return TEAM_BLUE;
}

void ForceClientSkin(gclient_t *client, char *model, const char *skin) {
    char *p;

    (void)client;
    if ((p = strchr(model, '/')) != NULL) {
        *p = 0;
    }

    Q_strcat(model, MAX_QPATH, "/");
    Q_strcat(model, MAX_QPATH, skin);
}

static void ClientCleanName(const char *in, char *out, int outSize) {
    int len, colorlessLen;
    char ch;
    char *p;
    int spaces;

    outSize--;

    len = 0;
    colorlessLen = 0;
    p = out;
    *p = 0;
    spaces = 0;

    while (1) {
        ch = *in++;
        if (!ch) {
            break;
        }

        if (!*p && ch == ' ') {
            continue;
        }

        if (ch == Q_COLOR_ESCAPE) {
            if (!*in) {
                break;
            }

            if (len == outSize - 2) {
                break;
            }

            *out++ = ch;
            *out++ = *in++;
            len += 2;
            continue;
        }

        if (ch == ' ') {
            spaces++;
            if (spaces > 3) {
                continue;
            }
        } else {
            spaces = 0;
        }

        *out++ = ch;
        colorlessLen++;
        len++;
        if (len == outSize - 1) {
            break;
        }
    }
    *out = 0;

    if (*p == 0 || colorlessLen == 0) {
        Q_strncpyz(p, "NONAME", outSize);
    }
}

void ClientUserinfoChanged(int clientNum) {
    gentity_t *ent;
    char *s;
    char model[MAX_QPATH];
    gclient_t *client;
    char *c1;
    char userinfo[MAX_INFO_STRING];

    ent = g_entities + clientNum;
    client = ent->client;

    SV_GetUserinfo(clientNum, userinfo, sizeof(userinfo));

    if (!Info_Validate(userinfo)) {
        strcpy(userinfo, "\\name\\badinfo");
    }

    s = Info_ValueForKey(userinfo, "ip");
    if (!strcmp(s, "localhost")) {
        client->pers.localClient = qtrue;
        client->pers.clientValue = atoi(Info_ValueForKey(userinfo, "client"));
    }

    s = Info_ValueForKey(userinfo, "cg_predictItems");
    if (!atoi(s)) {
        client->pers.predictItemPickup = qfalse;
    } else {
        client->pers.predictItemPickup = qtrue;
    }

    s = Info_ValueForKey(userinfo, "name");
    ClientCleanName(s, client->pers.netname, sizeof(client->pers.netname));

    if (client->sess.sessionTeam == TEAM_SPECTATOR) {
        if (client->sess.spectatorState == SPECTATOR_SCOREBOARD) {
            Q_strncpyz(client->pers.netname, "scoreboard", sizeof(client->pers.netname));
        }
    }

    client->pers.maxHealth = atoi(Info_ValueForKey(userinfo, "handicap"));
    if (client->pers.maxHealth < 1 || client->pers.maxHealth > 100) {
        client->pers.maxHealth = 100;
    }
    if (!(ent->r.svFlags & SVF_BOT) && (g_8c31695c->integer & 0x20000)) {
        client->pers.maxHealth = 150;
    }
    client->ps.stats[STAT_MAX_HEALTH] = client->pers.maxHealth;

    Q_strncpyz(model, Info_ValueForKey(userinfo, "model"), sizeof(model));

    switch (client->sess.sessionTeam) {
    case TEAM_RED:
        ForceClientSkin(client, model, "red");
        break;
    case TEAM_BLUE:
        ForceClientSkin(client, model, "blue");
        break;
    }
    if (g_8c316948->integer >= GT_TEAM && client->sess.sessionTeam == TEAM_SPECTATOR) {
        ForceClientSkin(client, model, "red");
    }

    c1 = Info_ValueForKey(userinfo, "color");

    if (ent->r.svFlags & SVF_BOT) {
        s = va("n\\%s\\t\\%i\\model\\%s\\c1\\%s\\hc\\%i\\w\\%i\\l\\%i\\skill\\%s",
            client->pers.netname, client->sess.sessionTeam, model, c1,
            client->pers.maxHealth, client->sess.wins, client->sess.losses,
            Info_ValueForKey(userinfo, "skill"));
    } else {
        s = va("n\\%s\\t\\%i\\model\\%s\\c1\\%s\\hc\\%i\\w\\%i\\l\\%i\\client\\%d",
            client->pers.netname, client->sess.sessionTeam, model, c1,
            client->pers.maxHealth, client->sess.wins, client->sess.losses,
            client->pers.clientValue);
    }

    SV_SetConfigstring(CS_PLAYERS + clientNum, s);
}

char *ClientConnect(int clientNum, qboolean firstTime, qboolean isBot) {
    gclient_t *client;
    char userinfo[MAX_INFO_STRING];
    gentity_t *ent;

    ent = &g_entities[clientNum];

    SV_GetUserinfo(clientNum, userinfo, sizeof(userinfo));

    ent->client = level.clients + clientNum;
    client = ent->client;
    memset(client, 0, sizeof(*client));


    client->pers.connected = CON_CONNECTING;

    if (firstTime || level.newSession) {
        G_InitSessionData(client, userinfo);
    }
    G_ReadSessionData(client);

    if (isBot) {
        ent->r.svFlags |= SVF_BOT;
        ent->inuse = qtrue;
        if (!G_BotConnect(clientNum, !firstTime)) {
            return "BotConnectfailed";
        }
    }

    ClientUserinfoChanged(clientNum);

    if (firstTime) {
        SV_GameSendServerCommand(-1, va("print \"%s^7 connected\n\"", client->pers.netname));
    }

    CalculateRanks();

    return NULL;
}

void ClientBegin(int clientNum) {
    gentity_t *ent;
    gclient_t *client;
    gentity_t *tent;
    int flags;

    ent = g_entities + clientNum;

    if (ent->botDelayBegin) {
        ent->botDelayBegin = qfalse;
        G_QueueBotBegin(clientNum);
        return;
    }

    client = level.clients + clientNum;

    if (ent->r.linked) {
        SV_UnlinkEntity(ent);
    }
    G_InitGentity(ent);
    ent->touch = 0;
    ent->pain = 0;
    ent->client = client;

    client->pers.connected = CON_CONNECTED;
    client->pers.enterTime = level.time;
    client->pers.teamState.state = TEAM_BEGIN;

    flags = client->ps.eFlags;
    memset(&client->ps, 0, sizeof(client->ps));
    client->ps.eFlags = flags;

    ClientSpawn(ent);

    if (client->sess.sessionTeam != TEAM_SPECTATOR) {
        tent = G_TempEntity(ent->client->ps.origin, EV_PLAYER_TELEPORT_IN);
        tent->s.clientNum = ent->s.clientNum;

        if (g_8c316948->integer != GT_TOURNAMENT) {
            SV_GameSendServerCommand(-1, va("print \"%s^7 entered the game\n\"", client->pers.netname));
        }
    }
    G_LogPrintf("ClientBegin: %i\n", clientNum);

    CalculateRanks();
}

void ClientSpawn(gentity_t *ent) {
    int index;
    vec3_t spawn_origin, spawn_angles;
    gclient_t *client;
    int i;
    clientPersistant_t saved;
    clientSession_t savedSess;
    int persistant[MAX_PERSISTANT];
    gentity_t *spawnPoint;
    int flags;
    int savedPing;
    gitem_t *item;

    index = ent - g_entities;
    client = ent->client;

    if (client->sess.sessionTeam == TEAM_SPECTATOR) {
        spawnPoint = SelectSpectatorSpawnPoint(spawn_origin, spawn_angles);
    } else if (g_8c316948->integer == GT_CTF) {
        spawnPoint = SelectCTFSpawnPoint(client->sess.sessionTeam, client->pers.teamState.state, spawn_origin, spawn_angles);
    } else {
        do {
            if (!client->pers.initialSpawn && client->pers.localClient) {
                client->pers.initialSpawn = qtrue;
                spawnPoint = SelectInitialSpawnPoint(spawn_origin, spawn_angles);
            } else {
                spawnPoint = SelectSpawnPoint(client->ps.origin, spawn_origin, spawn_angles);
            }

            if ((spawnPoint->flags & FL_NO_BOTS) && (ent->r.svFlags & SVF_BOT)) {
                continue;
            }
            if ((spawnPoint->flags & FL_NO_HUMANS) && !(ent->r.svFlags & SVF_BOT)) {
                continue;
            }

            break;
        } while (1);
    }
    client->pers.teamState.state = TEAM_ACTIVE;

    flags = ent->client->ps.eFlags & EF_TELEPORT_BIT;
    flags ^= EF_TELEPORT_BIT;

    saved = client->pers;
    savedSess = client->sess;
    savedPing = client->ps.ping;
    for (i = 0; i < MAX_PERSISTANT; i++) {
        persistant[i] = client->ps.persistant[i];
    }
    memset(client, 0, sizeof(*client));

    client->pers = saved;
    client->sess = savedSess;
    client->ps.ping = savedPing;
    for (i = 0; i < MAX_PERSISTANT; i++) {
        client->ps.persistant[i] = persistant[i];
    }

    client->ps.persistant[PERS_SPAWN_COUNT]++;
    client->ps.persistant[PERS_TEAM] = client->sess.sessionTeam;

    client->airOutTime = level.time + 12000;

    client->ps.stats[STAT_MAX_HEALTH] = client->pers.maxHealth;
    client->ps.eFlags = flags;

    ent->s.groundEntityNum = ENTITYNUM_NONE;
    ent->client = &level.clients[index];
    ent->takedamage = qtrue;
    ent->inuse = qtrue;
    ent->classname = "player";
    ent->r.contents = CONTENTS_BODY;
    ent->clipmask = MASK_PLAYERSOLID;
    ent->die = player_die;
    ent->waterlevel = 0;
    ent->watertype = 0;
    ent->flags = 0;

    VectorCopy(playerMins, ent->r.mins);
    VectorCopy(playerMaxs, ent->r.maxs);

    client->ps.clientNum = index;

    client->ps.stats[STAT_WEAPONS] = (1 << WP_MACHINEGUN);
    if (g_8c316948->integer == GT_TEAM) {
        client->ps.ammo[WP_MACHINEGUN] = 50;
    } else {
        client->ps.ammo[WP_MACHINEGUN] = 100;
    }

    client->ps.stats[STAT_WEAPONS] |= (1 << WP_GAUNTLET);
    client->ps.ammo[WP_GAUNTLET] = -1;
    client->ps.ammo[WP_GRAPPLING_HOOK] = -1;

    i = client->ps.stats[STAT_MAX_HEALTH] * 1.25f;
    if (i > 200) {
        i = 200;
    }
    ent->health = client->ps.stats[STAT_HEALTH] = i;
    if (!(ent->r.svFlags & SVF_BOT) && (g_8c31695c->integer & 0x10000)) {
        client->ps.stats[STAT_ARMOR] = 150;
    }

    G_SetOrigin(ent, spawn_origin);
    VectorCopy(spawn_origin, client->ps.origin);

    client->ps.pm_flags |= PMF_RESPAWNED;

    SV_GetUsercmd(client - level.clients, &ent->client->pers.cmd);
    SetClientViewAngle(ent, spawn_angles);

    if (ent->client->sess.sessionTeam == TEAM_SPECTATOR) {

    } else {
        G_KillBox(ent);
        SV_LinkEntity(ent);

        client->ps.weapon = WP_MACHINEGUN;
        client->ps.weaponstate = WEAPON_READY;
    }

    client->ps.pm_flags |= PMF_TIME_KNOCKBACK;
    client->ps.pm_time = 100;

    client->respawnTime = level.time;
    client->inactivityTime = level.time + g_8c316988->integer * 1000;
    client->latched_buttons = 0;
    client->buttons = -1;

    client->ps.torsoAnim = TORSO_STAND;
    client->ps.legsAnim = LEGS_IDLE;

    if (level.intermissiontime) {
        MoveClientToIntermission(ent);
    } else {
        G_UseTargets(spawnPoint, ent);

        if (!(ent->r.svFlags & SVF_BOT) && (g_8c31695c->integer & 0x100000)) {
            for (i = WP_GAUNTLET; i < WP_NUM_WEAPONS; i++) {
                client->ps.ammo[i] = -1;
            }
        }
        if (!(ent->r.svFlags & SVF_BOT) && (g_8c31695c->integer & 0x40000)) {
            for (i = WP_GAUNTLET; i < WP_NUM_WEAPONS; i++) {
                item = BG_FindItemForWeapon(i);
                if (item && itemRegistered[item - bg_itemlist]) {
                    client->ps.stats[STAT_WEAPONS] |= 1 << i;
                    if (!client->ps.ammo[i]) {
                        Add_Ammo(ent, item->giTag, item->quantity);
                    }
                }
            }
        }

        client->ps.weapon = 1;
        for (i = WP_NUM_WEAPONS - 1; i > 0; i--) {
            if (client->ps.stats[STAT_WEAPONS] & (1 << i)) {
                client->ps.weapon = i;
                break;
            }
        }
    }

    client->ps.commandTime = level.time - 100;
    ent->client->pers.cmd.serverTime = level.time;
    ClientThink(ent - g_entities);

    if (ent->client->sess.sessionTeam != TEAM_SPECTATOR) {
        BG_PlayerStateToEntityState(&client->ps, &ent->s, qtrue);
        VectorCopy(ent->client->ps.origin, ent->r.currentOrigin);
        SV_LinkEntity(ent);
    }

    ClientEndFrame(ent);

    BG_PlayerStateToEntityState(&client->ps, &ent->s, qtrue);
}

void ClientDisconnect(int clientNum) {
    gentity_t *ent;
    gentity_t *tent;
    int i;

    ent = g_entities + clientNum;
    if (!ent->client) {
        return;
    }

    for (i = 0; i < level.maxclients; i++) {
        if (level.clients[i].sess.sessionTeam == TEAM_SPECTATOR
            && level.clients[i].sess.spectatorState == SPECTATOR_FOLLOW
            && level.clients[i].sess.spectatorClient == clientNum) {
            StopFollowing(&g_entities[i]);
        }
    }

    if (ent->client->pers.connected == CON_CONNECTED
        && ent->client->sess.sessionTeam != TEAM_SPECTATOR) {
        tent = G_TempEntity(ent->client->ps.origin, EV_PLAYER_TELEPORT_OUT);
        tent->s.clientNum = ent->s.clientNum;

        TossClientItems(ent);
    }

    G_LogPrintf("ClientDisconnect: %i\n", clientNum);

    if (g_8c316948->integer == GT_TOURNAMENT && !level.intermissiontime
        && !level.warmupTime && level.sortedClients[1] == clientNum) {
        level.clients[level.sortedClients[0]].sess.wins++;
        ClientUserinfoChanged(level.sortedClients[0]);
    }

    SV_UnlinkEntity(ent);
    ent->s.modelindex = 0;
    ent->inuse = qfalse;
    ent->classname = "disconnected";
    ent->client->pers.connected = CON_DISCONNECTED;
    ent->client->ps.persistant[PERS_TEAM] = TEAM_FREE;
    ent->client->sess.sessionTeam = TEAM_FREE;

    SV_SetConfigstring(CS_PLAYERS + clientNum, "");

    CalculateRanks();

    if (ent->r.svFlags & SVF_BOT) {
        BotAIShutdownClient(clientNum);
    }
}
