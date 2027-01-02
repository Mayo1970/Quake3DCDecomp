/* g_active.c; the DC build has no jump pads in G_TouchTriggers and adds an armor regen dmflag. */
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
#define ET_PLAYER 1
#define TEAM_FREE 0
#define TEAM_RED 1
#define TEAM_BLUE 2
#define TEAM_SPECTATOR 3
#define TEAM_NUM_TEAMS 4
#define TEAM_BEGIN 0
#define TEAM_ACTIVE 1
#define SPECTATOR_FREE 1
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


#define MAX_PS_EVENTS 2
#define MAX_POWERUPS 16
#define MAXTOUCH 32
#define PM_NORMAL 0
#define PM_NOCLIP 1
#define PM_SPECTATOR 2
#define PM_DEAD 3
#define PMF_FOLLOW 4096
#define PMF_SCOREBOARD 8192
#define EF_AWARD_EXCELLENT 0x00000008
#define EF_AWARD_GAUNTLET 0x00000040
#define EF_FIRING 0x00000100
#define EF_TALK 0x00001000
#define EF_CONNECTION 0x00002000
#define EF_AWARD_IMPRESSIVE 0x00008000
#define FL_GODMODE 0x00000010
#define BUTTON_ATTACK 1
#define BUTTON_USE_HOLDABLE 4
#define CONTENTS_LAVA 8
#define CONTENTS_SLIME 16
#define CONTENTS_BOTCLIP 0x400000
#define CONTENTS_TRIGGER 0x40000000
#define CHAN_VOICE 3
#define DAMAGE_NO_ARMOR 0x00000002
#define DF_NO_FALLING 8
#define DF_NO_FOOTSTEPS 32
#define PW_BATTLESUIT 2
#define PW_HASTE 3
#define PW_REGEN 5
#define ET_ITEM 2
#define ET_TELEPORT_TRIGGER 9
#define EV_FALL_MEDIUM 11
#define EV_FALL_FAR 12
#define EV_FIRE_WEAPON 23
#define EV_USE_ITEM1 25
#define EV_USE_ITEM2 26
#define EV_PAIN 54
#define EV_POWERUP_BATTLESUIT 60
#define EV_POWERUP_REGEN 61
#define MOD_WATER 14
#define MOD_SLIME 15
#define MOD_LAVA 16
#define MOD_FALLING 19
#define PITCH 0
#define YAW 1
#define VectorSet(v, x, y, z) ((v)[0] = (x), (v)[1] = (y), (v)[2] = (z))

typedef struct {
    playerState_t *ps;
    usercmd_t cmd;
    int tracemask;
    int debugLevel;
    qboolean noFootsteps;
    qboolean gauntletHit;
    int numtouch;
    int touchents[MAXTOUCH];
    vec3_t mins, maxs;
    int watertype;
    int waterlevel;
    float xyspeed;
    void (*trace)(trace_t *results, const vec3_t start, const vec3_t mins, const vec3_t maxs, const vec3_t end, int passEntityNum, int contentMask);
    int (*pointcontents)(const vec3_t point, int passEntityNum);
} pmove_t;

extern level_locals_t level;
extern gentity_t g_entities[];
extern cvar_t *g_dmflags;
extern cvar_t *g_gravity;
extern cvar_t *g_speed;
extern cvar_t *g_forcerespawn;
extern cvar_t *g_inactivity;
extern cvar_t *g_debugMove;
extern cvar_t *g_synchronousClients;

void *memset(void *dest, int c, unsigned long count);
int rand(void);
void vectoangles(const vec3_t value1, vec3_t angles);
int G_SoundIndex(char *name);
void G_Sound(gentity_t *ent, int channel, int soundIndex);
void G_AddEvent(gentity_t *ent, int event, int eventParm);
void G_Damage(gentity_t *targ, gentity_t *inflictor, gentity_t *attacker, vec3_t dir, vec3_t point, int damage, int dflags, int mod);
void Pmove(pmove_t *pmove);
qboolean BG_PlayerTouchesItem(playerState_t *ps, entityState_t *item, int atTime);
void BG_PlayerStateToEntityState(playerState_t *ps, entityState_t *s, qboolean snap);
void Cmd_FollowCycle_f(gentity_t *ent, int dir);
void FireWeapon(gentity_t *ent);
qboolean CheckGauntletAttack(gentity_t *ent);
void Weapon_HookFree(gentity_t *ent);
gentity_t *SelectSpawnPoint(vec3_t avoidPoint, vec3_t origin, vec3_t angles);
void TeleportPlayer(gentity_t *player, vec3_t origin, vec3_t angles);
void respawn(gentity_t *ent);
void ClientBegin(int clientNum);
void SV_GameDropClient(int clientNum, const char *reason);
void SV_GameSendServerCommand(int clientNum, const char *text);
void SV_GetUsercmd(int clientNum, usercmd_t *cmd);
int SV_EntityContact(const vec3_t mins, const vec3_t maxs, const gentity_t *ent);
void SV_LinkEntity(gentity_t *ent);
void SV_UnlinkEntity(gentity_t *ent);
int SV_AreaEntities(const vec3_t mins, const vec3_t maxs, int *list, int maxcount);
void SV_Trace(trace_t *results, const vec3_t start, const vec3_t mins, const vec3_t maxs, const vec3_t end, int passEntityNum, int contentmask);
int SV_PointContents(const vec3_t point, int passEntityNum);

void P_DamageFeedback(gentity_t *player) {
    gclient_t *client;
    float count;
    vec3_t angles;

    client = player->client;
    if (client->ps.pm_type == PM_DEAD) {
        return;
    }

    count = client->damage_blood + client->damage_armor;
    if (count == 0) {
        return;
    }

    if (count > 255) {
        count = 255;
    }

    if (client->damage_fromWorld) {
        client->ps.damagePitch = 255;
        client->ps.damageYaw = 255;

        client->damage_fromWorld = qfalse;
    } else {
        vectoangles(client->damage_from, angles);
        client->ps.damagePitch = angles[PITCH] / 360.0 * 256;
        client->ps.damageYaw = angles[YAW] / 360.0 * 256;
    }

    if ((level.time > player->pain_debounce_time) && !(player->flags & FL_GODMODE)) {
        player->pain_debounce_time = level.time + 700;
        G_AddEvent(player, EV_PAIN, player->health);
        client->ps.damageEvent++;
    }

    client->ps.damageCount = count;

    client->damage_blood = 0;
    client->damage_armor = 0;
    client->damage_knockback = 0;
}

void P_WorldEffects(gentity_t *ent) {
    qboolean envirosuit;
    int waterlevel;

    if (ent->client->noclip) {
        ent->client->airOutTime = level.time + 12000;
        return;
    }

    waterlevel = ent->waterlevel;

    envirosuit = ent->client->ps.powerups[PW_BATTLESUIT] > level.time;

    if (waterlevel == 3) {
        if (envirosuit) {
            ent->client->airOutTime = level.time + 10000;
        }

        if (ent->client->airOutTime < level.time) {
            ent->client->airOutTime += 1000;
            if (ent->health > 0) {
                ent->damage += 2;
                if (ent->damage > 15)
                    ent->damage = 15;

                if (ent->health <= ent->damage) {
                    G_Sound(ent, CHAN_VOICE, G_SoundIndex("*drown.adp"));
                } else if (rand() & 1) {
                    G_Sound(ent, CHAN_VOICE, G_SoundIndex("sound/player/gurp1.adp"));
                } else {
                    G_Sound(ent, CHAN_VOICE, G_SoundIndex("sound/player/gurp2.adp"));
                }

                ent->pain_debounce_time = level.time + 200;

                G_Damage(ent, NULL, NULL, NULL, NULL, ent->damage, DAMAGE_NO_ARMOR, MOD_WATER);
            }
        }
    } else {
        ent->client->airOutTime = level.time + 12000;
        ent->damage = 2;
    }

    if (waterlevel && (ent->watertype & (CONTENTS_LAVA | CONTENTS_SLIME))) {
        if (ent->health > 0 && ent->pain_debounce_time <= level.time) {
            if (envirosuit) {
                G_AddEvent(ent, EV_POWERUP_BATTLESUIT, 0);
            } else {
                if (ent->watertype & CONTENTS_LAVA) {
                    G_Damage(ent, NULL, NULL, NULL, NULL, 30 * waterlevel, 0, MOD_LAVA);
                }

                if (ent->watertype & CONTENTS_SLIME) {
                    G_Damage(ent, NULL, NULL, NULL, NULL, 10 * waterlevel, 0, MOD_SLIME);
                }
            }
        }
    }
}

void G_SetClientSound(gentity_t *ent) {
    if (ent->waterlevel && (ent->watertype & (CONTENTS_LAVA | CONTENTS_SLIME))) {
        ent->s.loopSound = level.snd_fry;
    } else {
        ent->s.loopSound = 0;
    }
}

void ClientImpacts(gentity_t *ent, pmove_t *pm) {
    int i, j;
    trace_t trace;
    gentity_t *other;

    memset(&trace, 0, sizeof(trace));
    for (i = 0; i < pm->numtouch; i++) {
        for (j = 0; j < i; j++) {
            if (pm->touchents[j] == pm->touchents[i]) {
                break;
            }
        }
        if (j != i) {
            continue;
        }
        other = &g_entities[pm->touchents[i]];

        if ((ent->r.svFlags & SVF_BOT) && (ent->touch)) {
            ent->touch(ent, other, &trace);
        }

        if (!other->touch) {
            continue;
        }

        other->touch(other, ent, &trace);
    }
}

void G_TouchTriggers(gentity_t *ent) {
    int i, num;
    int touch[MAX_GENTITIES];
    gentity_t *hit;
    trace_t trace;
    vec3_t mins, maxs;
    static vec3_t range = {40, 40, 52};

    if (!ent->client) {
        return;
    }

    if (ent->client->ps.stats[STAT_HEALTH] <= 0) {
        return;
    }

    VectorSubtract(ent->client->ps.origin, range, mins);
    VectorAdd(ent->client->ps.origin, range, maxs);

    num = SV_AreaEntities(mins, maxs, touch, MAX_GENTITIES);

    VectorAdd(ent->client->ps.origin, ent->r.mins, mins);
    VectorAdd(ent->client->ps.origin, ent->r.maxs, maxs);

    for (i = 0; i < num; i++) {
        hit = &g_entities[touch[i]];

        if (!hit->touch && !ent->touch) {
            continue;
        }
        if (!(hit->r.contents & CONTENTS_TRIGGER)) {
            continue;
        }

        if (ent->client->sess.sessionTeam == TEAM_SPECTATOR) {
            if (hit->s.eType != ET_TELEPORT_TRIGGER) {
                continue;
            }
        }

        if (hit->s.eType == ET_ITEM) {
            if (!BG_PlayerTouchesItem(&ent->client->ps, &hit->s, level.time)) {
                continue;
            }
        } else {
            if (!SV_EntityContact(mins, maxs, hit)) {
                continue;
            }
        }

        memset(&trace, 0, sizeof(trace));

        if (hit->touch) {
            hit->touch(hit, ent, &trace);
        }

        if ((ent->r.svFlags & SVF_BOT) && (ent->touch)) {
            ent->touch(ent, hit, &trace);
        }
    }
}

void SpectatorThink(gentity_t *ent, usercmd_t *ucmd) {
    pmove_t pm;
    gclient_t *client;

    client = ent->client;

    if (client->sess.spectatorState != SPECTATOR_FOLLOW) {
        client->ps.pm_type = PM_SPECTATOR;
        client->ps.speed = 400;

        memset(&pm, 0, sizeof(pm));
        pm.ps = &client->ps;
        pm.cmd = *ucmd;
        pm.tracemask = MASK_PLAYERSOLID & ~CONTENTS_BODY;
        pm.trace = SV_Trace;
        pm.pointcontents = SV_PointContents;

        Pmove(&pm);

        VectorCopy(client->ps.origin, ent->s.origin);

        G_TouchTriggers(ent);
        SV_UnlinkEntity(ent);
    }

    client->oldbuttons = client->buttons;
    client->buttons = ucmd->buttons;

    if ((client->buttons & BUTTON_ATTACK) && !(client->oldbuttons & BUTTON_ATTACK)) {
        Cmd_FollowCycle_f(ent, 1);
    }
}

qboolean ClientInactivityTimer(gclient_t *client) {
    if (!g_inactivity->integer) {
        client->inactivityTime = level.time + 60 * 1000;
        client->inactivityWarning = qfalse;
    } else if (client->pers.cmd.forwardmove ||
               client->pers.cmd.rightmove ||
               client->pers.cmd.upmove ||
               (client->pers.cmd.buttons & BUTTON_ATTACK)) {
        client->inactivityTime = level.time + g_inactivity->integer * 1000;
        client->inactivityWarning = qfalse;
    } else if (!client->pers.localClient) {
        if (level.time > client->inactivityTime) {
            SV_GameDropClient(client - level.clients, "Dropped due to inactivity");
            return qfalse;
        }
        if (level.time > client->inactivityTime - 10000 && !client->inactivityWarning) {
            client->inactivityWarning = qtrue;
            SV_GameSendServerCommand(client - level.clients, "cp \"Ten seconds until inactivity drop!\n\"");
        }
    }
    return qtrue;
}

void ClientTimerActions(gentity_t *ent, int msec) {
    gclient_t *client;

    client = ent->client;
    client->timeResidual += msec;

    while (client->timeResidual >= 1000) {
        client->timeResidual -= 1000;

        if (client->ps.powerups[PW_REGEN]) {
            if (ent->health < client->ps.stats[STAT_MAX_HEALTH]) {
                ent->health += 15;
                if (ent->health > client->ps.stats[STAT_MAX_HEALTH] * 1.1) {
                    ent->health = client->ps.stats[STAT_MAX_HEALTH] * 1.1;
                }
                G_AddEvent(ent, EV_POWERUP_REGEN, 0);
            } else if (ent->health < client->ps.stats[STAT_MAX_HEALTH] * 2) {
                ent->health += 5;
                if (ent->health > client->ps.stats[STAT_MAX_HEALTH] * 2) {
                    ent->health = client->ps.stats[STAT_MAX_HEALTH] * 2;
                }
                G_AddEvent(ent, EV_POWERUP_REGEN, 0);
            }
        } else {
            if (ent->health > client->ps.stats[STAT_MAX_HEALTH]) {
                ent->health--;
            }
        }

        if (client->ps.stats[STAT_ARMOR] > client->ps.stats[STAT_MAX_HEALTH]) {
            client->ps.stats[STAT_ARMOR]--;
        } else if (!(ent->r.svFlags & SVF_BOT) && (g_dmflags->integer & 0x10000)) {
            if (client->ps.stats[STAT_ARMOR] < client->ps.stats[STAT_MAX_HEALTH]) {
                client->ps.stats[STAT_ARMOR] += 2;
                if (client->ps.stats[STAT_ARMOR] > client->ps.stats[STAT_MAX_HEALTH]) {
                    client->ps.stats[STAT_ARMOR] = client->ps.stats[STAT_MAX_HEALTH];
                }
            }
        }
    }
}

void ClientIntermissionThink(gclient_t *client) {
    client->ps.eFlags &= ~EF_TALK;
    client->ps.eFlags &= ~EF_FIRING;

    client->oldbuttons = client->buttons;
    client->buttons = client->pers.cmd.buttons;
    if (client->buttons & (BUTTON_ATTACK | BUTTON_USE_HOLDABLE) & (client->oldbuttons ^ client->buttons)) {
        client->readyToExit = 1;
    }
}

void ClientEvents(gentity_t *ent, int oldEventSequence) {
    int i;
    int event;
    gclient_t *client;
    int damage;
    vec3_t dir;
    vec3_t origin, angles;

    client = ent->client;

    if (oldEventSequence < client->ps.eventSequence - MAX_PS_EVENTS) {
        oldEventSequence = client->ps.eventSequence - MAX_PS_EVENTS;
    }
    for (i = oldEventSequence; i < client->ps.eventSequence; i++) {
        event = client->ps.events[i & (MAX_PS_EVENTS - 1)];

        switch (event) {
        case EV_FALL_MEDIUM:
        case EV_FALL_FAR:
            if (ent->s.eType != ET_PLAYER) {
                break;
            }
            if (g_dmflags->integer & DF_NO_FALLING) {
                break;
            }
            if (event == EV_FALL_FAR) {
                damage = 10;
            } else {
                damage = 5;
            }
            VectorSet(dir, 0, 0, 1);
            (void)dir;
            ent->pain_debounce_time = level.time + 200;
            G_Damage(ent, NULL, NULL, NULL, NULL, damage, 0, MOD_FALLING);
            break;

        case EV_FIRE_WEAPON:
            FireWeapon(ent);
            break;

        case EV_USE_ITEM1:
            SelectSpawnPoint(ent->client->ps.origin, origin, angles);
            TeleportPlayer(ent, origin, angles);
            break;

        case EV_USE_ITEM2:
            ent->health = ent->client->ps.stats[STAT_MAX_HEALTH];
            break;

        default:
            break;
        }
    }
}

void ClientThink_real(gentity_t *ent) {
    gclient_t *client;
    pmove_t pm;
    vec3_t oldOrigin;
    int oldEventSequence;
    int msec;
    usercmd_t *ucmd;

    client = ent->client;

    ucmd = &ent->client->pers.cmd;

    if (ucmd->serverTime > level.time + 200) {
        ucmd->serverTime = level.time + 200;
    }
    if (ucmd->serverTime < level.time - 1000) {
        ucmd->serverTime = level.time - 1000;
    }

    msec = ucmd->serverTime - client->ps.commandTime;
    if (msec < 1 && client->sess.spectatorState != SPECTATOR_FOLLOW) {
        return;
    }
    if (msec > 200) {
        msec = 200;
    }

    if (level.intermissiontime) {
        ClientIntermissionThink(client);
        return;
    }

    if (client->sess.sessionTeam == TEAM_SPECTATOR) {
        if (client->sess.spectatorState == SPECTATOR_SCOREBOARD) {
            return;
        }
        SpectatorThink(ent, ucmd);
        return;
    }

    if (!ClientInactivityTimer(client)) {
        return;
    }

    if (level.time > client->rewardTime) {
        client->ps.eFlags &= ~(EF_AWARD_IMPRESSIVE | EF_AWARD_EXCELLENT | EF_AWARD_GAUNTLET);
    }

    if (client->noclip) {
        client->ps.pm_type = PM_NOCLIP;
    } else if (client->ps.stats[STAT_HEALTH] <= 0) {
        client->ps.pm_type = PM_DEAD;
    } else {
        client->ps.pm_type = PM_NORMAL;
    }

    client->ps.gravity = g_gravity->value;

    client->ps.speed = g_speed->value;

    if (client->ps.powerups[PW_HASTE]) {
        client->ps.speed *= 1.3;
    }

    if (client->ps.weapon == WP_GRAPPLING_HOOK &&
        client->hook && !(ucmd->buttons & BUTTON_ATTACK)) {
        Weapon_HookFree(client->hook);
    }

    oldEventSequence = client->ps.eventSequence;

    memset(&pm, 0, sizeof(pm));

    if (client->ps.weapon == WP_GAUNTLET && (ucmd->buttons & BUTTON_ATTACK) && client->ps.weaponTime <= 0) {
        pm.gauntletHit = CheckGauntletAttack(ent);
    }

    pm.ps = &client->ps;
    pm.cmd = *ucmd;
    if (pm.ps->pm_type == PM_DEAD) {
        pm.tracemask = MASK_PLAYERSOLID & ~CONTENTS_BODY;
    } else if (ent->r.svFlags & SVF_BOT) {
        pm.tracemask = MASK_PLAYERSOLID | CONTENTS_BOTCLIP;
    } else {
        pm.tracemask = MASK_PLAYERSOLID;
    }
    pm.trace = SV_Trace;
    pm.pointcontents = SV_PointContents;
    pm.debugLevel = g_debugMove->integer;
    pm.noFootsteps = (g_dmflags->integer & DF_NO_FOOTSTEPS) > 0;

    VectorCopy(client->ps.origin, oldOrigin);
    (void)oldOrigin;

    Pmove(&pm);

    if (ent->client->ps.eventSequence != oldEventSequence) {
        ent->eventTime = level.time;
    }
    BG_PlayerStateToEntityState(&ent->client->ps, &ent->s, qtrue);
    if (!(ent->client->ps.eFlags & EF_FIRING)) {
        client->fireHeld = qfalse;
    }

    VectorCopy(ent->client->ps.origin, ent->r.currentOrigin);

    VectorCopy(pm.mins, ent->r.mins);
    VectorCopy(pm.maxs, ent->r.maxs);

    ent->waterlevel = pm.waterlevel;
    ent->watertype = pm.watertype;

    ClientEvents(ent, oldEventSequence);

    SV_LinkEntity(ent);
    if (!ent->client->noclip) {
        G_TouchTriggers(ent);
    }

    ClientImpacts(ent, &pm);

    client->oldbuttons = client->buttons;
    client->buttons = ucmd->buttons;
    client->latched_buttons |= client->buttons & ~client->oldbuttons;

    if (client->ps.stats[STAT_HEALTH] <= 0) {
        if (level.time > client->respawnTime) {
            if (level.time - client->respawnTime > g_forcerespawn->integer * 1000) {
                respawn(ent);
                return;
            }

            if (ucmd->buttons & (BUTTON_ATTACK | BUTTON_USE_HOLDABLE)) {
                respawn(ent);
            }
        }
        return;
    }

    ClientTimerActions(ent, msec);
}

void ClientThink(int clientNum) {
    gentity_t *ent;

    ent = g_entities + clientNum;
    SV_GetUsercmd(clientNum, &ent->client->pers.cmd);

    ent->client->lastCmdTime = level.time;

    if (!g_synchronousClients->integer) {
        ClientThink_real(ent);
    }
}

void G_RunClient(gentity_t *ent) {
    if (!g_synchronousClients->integer) {
        return;
    }
    ent->client->pers.cmd.serverTime = level.time;
    ClientThink_real(ent);
}

void SpectatorClientEndFrame(gentity_t *ent) {
    gclient_t *cl;

    if (ent->client->sess.spectatorState == SPECTATOR_FOLLOW) {
        int clientNum;

        clientNum = ent->client->sess.spectatorClient;

        if (clientNum == -1) {
            clientNum = level.follow1;
        } else if (clientNum == -2) {
            clientNum = level.follow2;
        }
        if (clientNum >= 0) {
            cl = &level.clients[clientNum];
            if (cl->pers.connected == CON_CONNECTED && cl->sess.sessionTeam != TEAM_SPECTATOR) {
                ent->client->ps = cl->ps;
                ent->client->ps.pm_flags |= PMF_FOLLOW;
                return;
            } else {
                if (ent->client->sess.spectatorClient >= 0) {
                    ent->client->sess.spectatorState = SPECTATOR_FREE;
                    ClientBegin(ent->client - level.clients);
                }
            }
        }
    }

    if (ent->client->sess.spectatorState == SPECTATOR_SCOREBOARD) {
        ent->client->ps.pm_flags |= PMF_SCOREBOARD;
    } else {
        ent->client->ps.pm_flags &= ~PMF_SCOREBOARD;
    }
}

void ClientEndFrame(gentity_t *ent) {
    int i;

    if (ent->client->sess.sessionTeam == TEAM_SPECTATOR) {
        SpectatorClientEndFrame(ent);
        return;
    }

    for (i = 0; i < MAX_POWERUPS; i++) {
        if (ent->client->ps.powerups[i] < level.time) {
            ent->client->ps.powerups[i] = 0;
        }
    }

    if (level.intermissiontime) {
        return;
    }

    P_WorldEffects(ent);

    P_DamageFeedback(ent);

    if (level.time - ent->client->lastCmdTime > 1000) {
        ent->s.eFlags |= EF_CONNECTION;
    } else {
        ent->s.eFlags &= ~EF_CONNECTION;
    }

    ent->client->ps.stats[STAT_HEALTH] = ent->health;

    G_SetClientSound(ent);

    BG_PlayerStateToEntityState(&ent->client->ps, &ent->s, qtrue);
}
