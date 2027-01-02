/* g_weapon.c; an early g_weapon with rand spreads, reward counters in persistant and no kamikaze or nailgun. */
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
    int viewheight;
    int damageEvent;
    int damageYaw;
    int damagePitch;
    int damageCount;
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
    int clientValue; /* value of a local client's "client" userinfo key; the field's original name is unknown */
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
    int accurateCount;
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
    int timeResidual;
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


#define MAX_POWERUPS 16
#define EF_AWARD_EXCELLENT 0x00000008
#define EF_AWARD_GAUNTLET 0x00000040
#define EF_AWARD_IMPRESSIVE 0x00008000
#define PMF_GRAPPLE_PULL 2048
#define SURF_NOIMPACT 0x10
#define MASK_SHOT (CONTENTS_SOLID | CONTENTS_BODY | CONTENTS_CORPSE)
#define ENTITYNUM_MAX_NORMAL (MAX_GENTITIES - 2)
#define PW_QUAD 1
#define PERS_SCORE 0
#define PERS_REWARD_COUNT 5
#define PERS_REWARD 6
#define PERS_IMPRESSIVE_COUNT 9
#define PERS_ACCURACY_SHOTS 12
#define PERS_ACCURACY_HITS 13
#define REWARD_IMPRESSIVE 1
#define REWARD_SPRITE_TIME 2000
#define WP_SHOTGUN 3
#define WP_GRENADE_LAUNCHER 4
#define WP_ROCKET_LAUNCHER 5
#define WP_LIGHTNING 6
#define WP_RAILGUN 7
#define WP_PLASMAGUN 8
#define WP_BFG 9
#define EV_BULLET_HIT_FLESH 47
#define EV_BULLET_HIT_WALL 48
#define EV_MISSILE_HIT 49
#define EV_MISSILE_MISS 50
#define EV_RAILTRAIL 51
#define EV_SHOTGUN 52
#define EV_POWERUP_QUAD 59
#define MOD_SHOTGUN 1
#define MOD_GAUNTLET 2
#define MOD_MACHINEGUN 3
#define MOD_RAILGUN 10
#define MOD_LIGHTNING 11
#define MACHINEGUN_SPREAD 200
#define MACHINEGUN_DAMAGE 7
#define MACHINEGUN_TEAM_DAMAGE 5
#define DEFAULT_SHOTGUN_SPREAD 700
#define DEFAULT_SHOTGUN_COUNT 11
#define DEFAULT_SHOTGUN_DAMAGE 10
#define LIGHTNING_RANGE 768
#define MAX_RAIL_HITS 4
#define random() (1.0f * rand() / 32767)
#define crandom() (2.0f * random() - 1)
#define VectorMA(v, s, b, o) {vec_t _s = (s); (o)[0] = (v)[0] + (b)[0] * _s; (o)[1] = (v)[1] + (b)[1] * _s; (o)[2] = (v)[2] + (b)[2] * _s;}
#define VectorScale(v, s, o) {vec_t _s = (s); (o)[0] = (v)[0] * _s; (o)[1] = (v)[1] * _s; (o)[2] = (v)[2] * _s;}
#define SnapVector(v) {v[0] = (int)v[0]; v[1] = (int)v[1]; v[2] = (int)v[2];}

extern level_locals_t level;
extern gentity_t g_entities[];
extern cvar_t *g_gametype;
extern cvar_t *g_quadfactor;

int rand(void);
void AngleVectors(const vec3_t angles, vec3_t forward, vec3_t right, vec3_t up);
float VectorNormalize(vec3_t v);
float VectorNormalize2(const vec3_t v, vec3_t out);
void PerpendicularVector(vec3_t dst, const vec3_t src);
void CrossProduct(const vec3_t v1, const vec3_t v2, vec3_t cross);
int DirToByte(vec3_t dir);
gentity_t *G_TempEntity(vec3_t origin, int event);
void G_AddEvent(gentity_t *ent, int event, int eventParm);
void G_FreeEntity(gentity_t *ent);
void G_SetOrigin(gentity_t *ent, vec3_t origin);
void G_Damage(gentity_t *targ, gentity_t *inflictor, gentity_t *attacker, vec3_t dir, vec3_t point, int damage, int dflags, int mod);
qboolean OnSameTeam(gentity_t *ent1, gentity_t *ent2);
gentity_t *fire_plasma(gentity_t *self, vec3_t start, vec3_t dir);
gentity_t *fire_grenade(gentity_t *self, vec3_t start, vec3_t dir);
gentity_t *fire_rocket(gentity_t *self, vec3_t start, vec3_t dir);
gentity_t *fire_bfg(gentity_t *self, vec3_t start, vec3_t dir);
gentity_t *fire_grapple(gentity_t *self, vec3_t start, vec3_t dir);
void SV_LinkEntity(gentity_t *ent);
void SV_UnlinkEntity(gentity_t *ent);
void SV_Trace(trace_t *results, const vec3_t start, const vec3_t mins, const vec3_t maxs, const vec3_t end, int passEntityNum, int contentmask);

qboolean LogAccuracyHit(gentity_t *target, gentity_t *attacker);
void CalcMuzzlePoint(gentity_t *ent, vec3_t forward, vec3_t right, vec3_t up, vec3_t muzzlePoint);

static float s_quadFactor;
static vec3_t forward, right, up;
static vec3_t muzzle;

void Weapon_Gauntlet(gentity_t *ent) {
    (void)ent;
}

qboolean CheckGauntletAttack(gentity_t *ent) {
    trace_t tr;
    vec3_t end;
    gentity_t *tent;
    gentity_t *traceEnt;
    int damage;

    AngleVectors(ent->client->ps.viewangles, forward, right, up);

    CalcMuzzlePoint(ent, forward, right, up, muzzle);

    VectorMA(muzzle, 32, forward, end);

    SV_Trace(&tr, muzzle, NULL, NULL, end, ent->s.number, MASK_SHOT);
    if (tr.surfaceFlags & SURF_NOIMPACT) {
        return qfalse;
    }

    traceEnt = &g_entities[tr.entityNum];

    if (traceEnt->takedamage && traceEnt->client) {
        tent = G_TempEntity(tr.endpos, EV_MISSILE_HIT);
        tent->s.otherEntityNum = traceEnt->s.number;
        tent->s.eventParm = DirToByte(tr.plane.normal);
        tent->s.weapon = ent->s.weapon;
    }

    if (!traceEnt->takedamage) {
        return qfalse;
    }

    if (ent->client->ps.powerups[PW_QUAD]) {
        G_AddEvent(ent, EV_POWERUP_QUAD, 0);
        s_quadFactor = g_quadfactor->value;
    } else {
        s_quadFactor = 1;
    }

    damage = 50 * s_quadFactor;
    G_Damage(traceEnt, ent, ent, forward, tr.endpos, damage, 0, MOD_GAUNTLET);

    return qtrue;
}

void SnapVectorTowards(vec3_t v, vec3_t to) {
    int i;

    for (i = 0; i < 3; i++) {
        if (to[i] <= v[i]) {
            v[i] = (int)v[i];
        } else {
            v[i] = (int)v[i] + 1;
        }
    }
}

void Bullet_Fire(gentity_t *ent, float spread, int damage) {
    trace_t tr;
    vec3_t end;
    float r;
    float u;
    gentity_t *tent;
    gentity_t *traceEnt;

    damage *= s_quadFactor;

    r = crandom() * spread;
    u = crandom() * spread;
    VectorMA(muzzle, 8192, forward, end);
    VectorMA(end, r, right, end);
    VectorMA(end, u, up, end);

    SV_Trace(&tr, muzzle, NULL, NULL, end, ent->s.number, MASK_SHOT);
    if (tr.surfaceFlags & SURF_NOIMPACT) {
        return;
    }

    traceEnt = &g_entities[tr.entityNum];

    SnapVectorTowards(tr.endpos, muzzle);

    if (traceEnt->takedamage && traceEnt->client) {
        tent = G_TempEntity(tr.endpos, EV_BULLET_HIT_FLESH);
        tent->s.eventParm = traceEnt->s.number;
        if (LogAccuracyHit(traceEnt, ent)) {
            ent->client->ps.persistant[PERS_ACCURACY_HITS]++;
        }
    } else {
        tent = G_TempEntity(tr.endpos, EV_BULLET_HIT_WALL);
        tent->s.eventParm = DirToByte(tr.plane.normal);
    }
    tent->s.otherEntityNum = ent->s.number;

    if (traceEnt->takedamage) {
        G_Damage(traceEnt, ent, ent, forward, tr.endpos, damage, 0, MOD_MACHINEGUN);
    }
}

void BFG_Fire(gentity_t *ent) {
    gentity_t *m;

    m = fire_bfg(ent, muzzle, forward);
    m->damage *= s_quadFactor;
    m->splashDamage *= s_quadFactor;
}

qboolean ShotgunPellet(vec3_t start, vec3_t end, gentity_t *ent) {
    trace_t tr;
    int damage;
    gentity_t *traceEnt;

    SV_Trace(&tr, start, NULL, NULL, end, ent->s.number, MASK_SHOT);
    traceEnt = &g_entities[tr.entityNum];

    if (tr.surfaceFlags & SURF_NOIMPACT) {
        return qfalse;
    }

    if (traceEnt->takedamage) {
        damage = DEFAULT_SHOTGUN_DAMAGE * s_quadFactor;
        G_Damage(traceEnt, ent, ent, forward, tr.endpos, damage, 0, MOD_SHOTGUN);
        if (LogAccuracyHit(traceEnt, ent)) {
            return qtrue;
        }
    }
    return qfalse;
}

void ShotgunPattern(vec3_t origin, vec3_t origin2, int seed, gentity_t *ent) {
    int i;
    float r, u;
    vec3_t end;
    vec3_t forward, right, up;
    int oldScore;
    qboolean hitClient = qfalse;

    (void)seed;
    VectorNormalize2(origin2, forward);
    PerpendicularVector(right, forward);
    CrossProduct(forward, right, up);

    oldScore = ent->client->ps.persistant[PERS_SCORE];
    (void)oldScore;

    for (i = 0; i < DEFAULT_SHOTGUN_COUNT; i++) {
        r = crandom() * DEFAULT_SHOTGUN_SPREAD;
        u = crandom() * DEFAULT_SHOTGUN_SPREAD;
        VectorMA(origin, 8192, forward, end);
        VectorMA(end, r, right, end);
        VectorMA(end, u, up, end);
        if (ShotgunPellet(origin, end, ent) && !hitClient) {
            hitClient = qtrue;
            ent->client->ps.persistant[PERS_ACCURACY_HITS]++;
        }
    }
}

void weapon_supershotgun_fire(gentity_t *ent) {
    gentity_t *tent;

    tent = G_TempEntity(muzzle, EV_SHOTGUN);
    VectorScale(forward, 4096, tent->s.origin2);
    SnapVector(tent->s.origin2);
    tent->s.eventParm = rand() & 255;
    tent->s.otherEntityNum = ent->s.number;

    ShotgunPattern(tent->s.pos.trBase, tent->s.origin2, tent->s.eventParm, ent);
}

void weapon_grenadelauncher_fire(gentity_t *ent) {
    gentity_t *m;

    forward[2] += 0.2f;
    VectorNormalize(forward);

    m = fire_grenade(ent, muzzle, forward);
    m->damage *= s_quadFactor;
    m->splashDamage *= s_quadFactor;
}

void Weapon_RocketLauncher_Fire(gentity_t *ent) {
    gentity_t *m;

    m = fire_rocket(ent, muzzle, forward);
    m->damage *= s_quadFactor;
    m->splashDamage *= s_quadFactor;
}

void Weapon_Plasmagun_Fire(gentity_t *ent) {
    gentity_t *m;

    m = fire_plasma(ent, muzzle, forward);
    m->damage *= s_quadFactor;
    m->splashDamage *= s_quadFactor;
}

void weapon_railgun_fire(gentity_t *ent) {
    vec3_t end;
    trace_t trace;
    gentity_t *tent;
    gentity_t *traceEnt;
    int damage;
    int i;
    int hits;
    int unlinked;
    gentity_t *unlinkedEntities[MAX_RAIL_HITS];

    damage = 100 * s_quadFactor;

    VectorMA(muzzle, 8192, forward, end);

    unlinked = 0;
    hits = 0;
    do {
        SV_Trace(&trace, muzzle, NULL, NULL, end, ent->s.number, MASK_SHOT);
        if (trace.entityNum >= ENTITYNUM_MAX_NORMAL) {
            break;
        }
        traceEnt = &g_entities[trace.entityNum];
        if (traceEnt->takedamage) {
            if (LogAccuracyHit(traceEnt, ent)) {
                hits++;
            }
            G_Damage(traceEnt, ent, ent, forward, trace.endpos, damage, 0, MOD_RAILGUN);
        }
        if (trace.contents & CONTENTS_SOLID) {
            break;
        }
        SV_UnlinkEntity(traceEnt);
        unlinkedEntities[unlinked] = traceEnt;
        unlinked++;
    } while (unlinked < MAX_RAIL_HITS);

    for (i = 0; i < unlinked; i++) {
        SV_LinkEntity(unlinkedEntities[i]);
    }

    SnapVectorTowards(trace.endpos, muzzle);

    tent = G_TempEntity(trace.endpos, EV_RAILTRAIL);

    tent->s.clientNum = ent->s.clientNum;

    VectorCopy(muzzle, tent->s.origin2);
    VectorMA(tent->s.origin2, 4, right, tent->s.origin2);
    VectorMA(tent->s.origin2, -1, up, tent->s.origin2);

    if (trace.surfaceFlags & SURF_NOIMPACT) {
        tent->s.eventParm = 255;
    } else {
        tent->s.eventParm = DirToByte(trace.plane.normal);
    }
    tent->s.clientNum = ent->s.clientNum;

    if (hits == 0) {
        ent->client->accurateCount = 0;
    } else {
        ent->client->accurateCount += hits;
        if (ent->client->accurateCount >= 2) {
            ent->client->accurateCount -= 2;
            ent->client->ps.persistant[PERS_REWARD_COUNT]++;
            ent->client->ps.persistant[PERS_REWARD] = REWARD_IMPRESSIVE;
            ent->client->ps.persistant[PERS_IMPRESSIVE_COUNT]++;
            ent->client->ps.eFlags &= ~(EF_AWARD_IMPRESSIVE | EF_AWARD_EXCELLENT | EF_AWARD_GAUNTLET);
            ent->client->ps.eFlags |= EF_AWARD_IMPRESSIVE;
            ent->client->rewardTime = level.time + REWARD_SPRITE_TIME;
        }
        ent->client->ps.persistant[PERS_ACCURACY_HITS]++;
    }
}

void Weapon_GrapplingHook_Fire(gentity_t *ent) {
    if (!ent->client->fireHeld && !ent->client->hook) {
        fire_grapple(ent, muzzle, forward);
    }

    ent->client->fireHeld = qtrue;
}

void Weapon_HookFree(gentity_t *ent) {
    ent->parent->client->hook = NULL;
    ent->parent->client->ps.pm_flags &= ~PMF_GRAPPLE_PULL;
    G_FreeEntity(ent);
}

void Weapon_HookThink(gentity_t *ent) {
    if (ent->enemy) {
        vec3_t v, oldorigin;

        VectorCopy(ent->r.currentOrigin, oldorigin);
        v[0] = ent->enemy->r.currentOrigin[0] + (ent->enemy->r.mins[0] + ent->enemy->r.maxs[0]) * 0.5;
        v[1] = ent->enemy->r.currentOrigin[1] + (ent->enemy->r.mins[1] + ent->enemy->r.maxs[1]) * 0.5;
        v[2] = ent->enemy->r.currentOrigin[2] + (ent->enemy->r.mins[2] + ent->enemy->r.maxs[2]) * 0.5;
        SnapVectorTowards(v, oldorigin);

        G_SetOrigin(ent, v);
    }

    VectorCopy(ent->r.currentOrigin, ent->parent->client->ps.grapplePoint);
}

void Weapon_LightningFire(gentity_t *ent) {
    trace_t tr;
    vec3_t end;
    gentity_t *traceEnt, *tent;
    int damage;

    damage = 8 * s_quadFactor;

    VectorMA(muzzle, LIGHTNING_RANGE, forward, end);

    SV_Trace(&tr, muzzle, NULL, NULL, end, ent->s.number, MASK_SHOT);

    if (tr.entityNum == ENTITYNUM_NONE) {
        return;
    }

    traceEnt = &g_entities[tr.entityNum];

    if (traceEnt->takedamage && traceEnt->client) {
        tent = G_TempEntity(tr.endpos, EV_MISSILE_HIT);
        tent->s.otherEntityNum = traceEnt->s.number;
        tent->s.eventParm = DirToByte(tr.plane.normal);
        tent->s.weapon = ent->s.weapon;
        if (LogAccuracyHit(traceEnt, ent)) {
            ent->client->ps.persistant[PERS_ACCURACY_HITS]++;
        }
    } else if (!(tr.surfaceFlags & SURF_NOIMPACT)) {
        tent = G_TempEntity(tr.endpos, EV_MISSILE_MISS);
        tent->s.eventParm = DirToByte(tr.plane.normal);
    }

    if (traceEnt->takedamage) {
        G_Damage(traceEnt, ent, ent, forward, tr.endpos, damage, 0, MOD_LIGHTNING);
    }
}

qboolean LogAccuracyHit(gentity_t *target, gentity_t *attacker) {
    if (!target->takedamage) {
        return qfalse;
    }

    if (target == attacker) {
        return qfalse;
    }

    if (!target->client) {
        return qfalse;
    }

    if (!attacker->client) {
        return qfalse;
    }

    if (target->client->ps.stats[STAT_HEALTH] <= 0) {
        return qfalse;
    }

    if (OnSameTeam(target, attacker)) {
        return qfalse;
    }

    return qtrue;
}

void CalcMuzzlePoint(gentity_t *ent, vec3_t forward, vec3_t right, vec3_t up, vec3_t muzzlePoint) {
    (void)right;
    (void)up;
    VectorCopy(ent->s.pos.trBase, muzzlePoint);
    muzzlePoint[2] += ent->client->ps.viewheight;
    VectorMA(muzzlePoint, 14, forward, muzzlePoint);
    SnapVector(muzzlePoint);
}

void FireWeapon(gentity_t *ent) {
    if (ent->client->ps.powerups[PW_QUAD]) {
        s_quadFactor = g_quadfactor->value;
    } else {
        s_quadFactor = 1;
    }

    if (ent->s.weapon != WP_GRAPPLING_HOOK && ent->s.weapon != WP_GAUNTLET) {
        ent->client->ps.persistant[PERS_ACCURACY_SHOTS]++;
    }

    AngleVectors(ent->client->ps.viewangles, forward, right, up);

    CalcMuzzlePoint(ent, forward, right, up, muzzle);

    switch (ent->s.weapon) {
    case WP_GAUNTLET:
        Weapon_Gauntlet(ent);
        break;
    case WP_LIGHTNING:
        Weapon_LightningFire(ent);
        break;
    case WP_SHOTGUN:
        weapon_supershotgun_fire(ent);
        break;
    case WP_MACHINEGUN:
        if (g_gametype->integer != GT_TEAM) {
            Bullet_Fire(ent, MACHINEGUN_SPREAD, MACHINEGUN_DAMAGE);
        } else {
            Bullet_Fire(ent, MACHINEGUN_SPREAD, MACHINEGUN_TEAM_DAMAGE);
        }
        break;
    case WP_GRENADE_LAUNCHER:
        weapon_grenadelauncher_fire(ent);
        break;
    case WP_ROCKET_LAUNCHER:
        Weapon_RocketLauncher_Fire(ent);
        break;
    case WP_PLASMAGUN:
        Weapon_Plasmagun_Fire(ent);
        break;
    case WP_RAILGUN:
        weapon_railgun_fire(ent);
        break;
    case WP_BFG:
        BFG_Fire(ent);
        break;
    case WP_GRAPPLING_HOOK:
        Weapon_GrapplingHook_Fire(ent);
        break;
    default:
        break;
    }
}
