/* g_bot.c; the DC build has built-in bot and arena tables, no minimum-player check and no bot list command. */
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


#define BOT_BEGIN_DELAY_BASE 2000
#define BOT_BEGIN_DELAY_INCREMENT 1500
#define BOT_SPAWN_QUEUE_DEPTH 4
#define MAX_BOTS 32
#define MAX_TOKEN_CHARS 1024
#define EXEC_INSERT 1
#define EXEC_APPEND 2
#define GT_SINGLE_PLAYER 2

typedef struct {
    char characterfile[144];
    int skill;
    char team[144];
} bot_settings_t;

typedef struct {
    int clientNum;
    int spawnTime;
} botSpawnQueue_t;

extern level_locals_t level;
extern gentity_t g_entities[];
extern cvar_t *g_gametype;

static int botBeginDelay;
static botSpawnQueue_t botSpawnQueue[BOT_SPAWN_QUEUE_DEPTH];

static char *g_botInfos[] = {
    "\\name\\Anarki\\funname\\^1A^2n^3a^4r^5k^6i\\model\\anarki\\aifile\\bots/anarki_c.c",
    "\\name\\Angel\\model\\lucy/angel\\aifile\\bots/angel_c.c",
    "\\name\\Biker\\model\\biker\\aifile\\bots/biker_c.c",
    "\\name\\Bitterman\\model\\bitterman\\aifile\\bots/bitterman_c.c",
    "\\name\\Bones\\model\\bones\\aifile\\bots/bones_c.c",
    "\\name\\Cadavre\\model\\biker/cadavre\\aifile\\bots/cadavre_c.c",
    "\\name\\Crash\\model\\crash\\aifile\\bots/crash_c.c",
    "\\name\\Daemia\\model\\major/daemia\\aifile\\bots/daemia_c.c",
    "\\name\\Doom\\model\\doom\\aifile\\bots/doom_c.c",
    "\\name\\Gorre\\model\\visor/gorre\\aifile\\bots/gorre_c.c",
    "\\name\\Grunt\\model\\grunt\\aifile\\bots/grunt_c.c",
    "\\name\\Hossman\\model\\biker/hossman\\aifile\\bots/hossman_c.c",
    "\\name\\Hunter\\model\\hunter\\aifile\\bots/hunter_c.c",
    "\\name\\Keel\\model\\keel\\aifile\\bots/keel_c.c",
    "\\name\\Klesk\\model\\klesk\\aifile\\bots/klesk_c.c",
    "\\name\\Lucy\\model\\lucy\\aifile\\bots/lucy_c.c",
    "\\name\\Major\\model\\major\\aifile\\bots/major_c.c",
    "\\name\\Mynx\\model\\mynx\\aifile\\bots/mynx_c.c",
    "\\name\\Orbb\\model\\orbb\\aifile\\bots/orbb_c.c",
    "\\name\\Patriot\\model\\razor/patriot\\aifile\\bots/patriot_c.c",
    "\\name\\Phobos\\model\\doom/phobos\\aifile\\bots/phobos_c.c",
    "\\name\\Ranger\\model\\ranger\\aifile\\bots/ranger_c.c",
    "\\name\\Razor\\model\\razor\\aifile\\bots/razor_c.c",
    "\\name\\Sarge\\model\\sarge\\aifile\\bots/sarge_c.c",
    "\\name\\Slash\\model\\slash\\aifile\\bots/slash_c.c",
    "\\name\\Sorlag\\model\\sorlag\\aifile\\bots/sorlag_c.c",
    "\\name\\Stripe\\model\\grunt/stripe\\aifile\\bots/stripe_c.c",
    "\\name\\Tankjr\\model\\tankjr\\aifile\\bots/tankjr_c.c",
    "\\name\\Uriel\\model\\uriel\\aifile\\bots/uriel_c.c",
    "\\name\\Visor\\model\\visor\\aifile\\bots/visor_c.c",
    "\\name\\Wrack\\model\\ranger/wrack\\aifile\\bots/wrack_c.c",
    "\\name\\Xaero\\model\\xaero\\aifile\\bots/xaero_c.c",
};

static char *g_arenaInfos[] = {
    "\\num\\0\\map\\dc_map01\\bots\\crash\\longname\\Introduction\\special\\Training\\fraglimit\\5\\type\\single",
    "\\num\\1\\map\\dc_map02\\bots\\ranger\\longname\\Arena Gate\\fraglimit\\10\\type\\single ffa tourney team",
    "\\num\\2\\map\\dc_map03\\bots\\phobos\\longname\\House Of Pain\\fraglimit\\10\\type\\single ffa tourney team",
    "\\num\\3\\map\\dc_map04\\bots\\anarki\\longname\\Powerstation 0218\\fraglimit\\10\\type\\single ffa tourney team",
    "\\num\\4\\map\\dc_map05\\bots\\mynx orbb\\longname\\Arena Of Death\\fraglimit\\15\\type\\single ffa team",
    "\\num\\5\\map\\dc_map06\\bots\\wrack doom\\longname\\Blue Monday\\fraglimit\\15\\type\\single ffa team",
    "\\num\\6\\map\\dc_map07\\bots\\keel visor daemia\\longname\\Hidden Fortress\\fraglimit\\15\\type\\single ffa team",
    "\\num\\7\\map\\dc_map08\\bots\\klesk\\longname\\Dark Chapel\\fraglimit\\15\\type\\single ffa team",
    "\\num\\8\\map\\dc_map09\\bots\\angel bitterman grunt\\longname\\Place Of Many Deaths\\fraglimit\\20\\type\\single ffa team",
    "\\num\\9\\map\\dc_map10\\bots\\hossman stripe\\longname\\The Forgotten Place\\fraglimit\\15\\type\\single ffa team",
    "\\num\\10\\map\\dc_map11\\bots\\wrack patriot biker\\longname\\The Camping Grounds\\fraglimit\\20\\type\\single ffa team",
    "\\num\\11\\map\\dc_map12\\bots\\uriel\\longname\\Fatal Instinct\\fraglimit\\10\\type\\single ffa tourney team",
    "\\num\\12\\map\\dc_map13\\bots\\lucy major keel\\longname\\Temple of Retribution\\fraglimit\\20\\type\\single ffa team",
    "\\num\\13\\map\\dc_map14\\bots\\visor hunter cadavre\\longname\\Lost World\\fraglimit\\20\\type\\single ffa team",
    "\\num\\14\\map\\dc_map15\\bots\\razor gorre slash\\longname\\Gaze Of The Abyss\\fraglimit\\20\\type\\single ffa tourney team",
    "\\num\\15\\map\\dc_map16\\bots\\tankjr\\longname\\The Proving Grounds\\fraglimit\\10\\type\\single ffa tourney team",
    "\\num\\16\\map\\dc_map17\\bots\\daemia patriot angel\\longname\\Evil Playground\\fraglimit\\15\\type\\single ffa team",
    "\\num\\17\\map\\dc_map18\\bots\\doom sarge bones\\longname\\The Bouncy Map\\fraglimit\\15\\type\\single ffa team",
    "\\num\\18\\map\\dc_map19\\bots\\major sorlag orbb\\longname\\The Longest Yard\\fraglimit\\20\\type\\single ffa team",
    "\\num\\19\\map\\dc_map20\\bots\\xaero\\longname\\Hell's Gate\\fraglimit\\10\\type\\single ffa tourney team",
    "\\num\\20\\map\\dc_map21\\longname\\Dueling Keeps\\type\\ctf",
    "\\num\\21\\map\\dc_map22\\longname\\Space CTF\\type\\ctf",
    "\\num\\22\\map\\dc_map23\\longname\\Blast Radius\\type\\ctf",
    "\\num\\23\\map\\dc_map24\\longname\\Fallout Bunker\\type\\ctf",
    "\\num\\24\\map\\dc_ss401\\longname\\Revolver\\type\\ffa tourney team ss2 ss4",
    "\\num\\25\\map\\dc_ss402\\longname\\Frenzy\\type\\ffa tourney team ss2 ss4",
    "\\num\\26\\map\\dc_ss403\\longname\\Incinerator\\type\\ffa tourney team ss2 ss4",
    "\\num\\27\\map\\dc_ss404\\longname\\Brute Force\\type\\ffa tourney team ss2 ss4",
    "\\num\\28\\map\\dc_ss405\\longname\\Agony\\type\\ffa tourney team ss2 ss4",
    "\\num\\29\\map\\dc_ss406\\longname\\Crisis\\type\\ffa tourney team ss2 ss4",
    "\\num\\30\\map\\dc_ss407\\longname\\Incinerator\\type\\ctf ss2 ss4",
    "\\num\\31\\map\\dc_ss408\\longname\\Slow Burn\\type\\ctf ss2 ss4",
    "\\num\\32\\map\\dc_ss409\\longname\\Revolver\\type\\ctf ss2 ss4",
    "\\num\\33\\map\\dc_ss201\\longname\\House Of Pain\\type\\ffa tourney team ss2",
    "\\num\\34\\map\\dc_ss202\\longname\\Arena Of Death\\type\\ffa team ss2",
    "\\num\\35\\map\\dc_ss203\\longname\\Place Of Many Deaths\\type\\ffa team ss2",
    "\\num\\36\\map\\dc_ss204\\longname\\Powerstation 0218\\type\\ffa team ss2",
    "\\num\\37\\map\\dc_ss205\\longname\\Blue Monday\\type\\ffa tourney team ss2",
};

int atoi(const char *s);
void *memset(void *dest, int c, unsigned long count);
char *va(char *format, ...);
int Q_stricmp(const char *s1, const char *s2);
void Q_strncpyz(char *dest, const char *src, int destsize);
char *Q_strrchr(const char *string, int c);
char *Info_ValueForKey(const char *s, const char *key);
void Info_SetValueForKey(char *s, const char *key, const char *value);
char *Q_CleanStrCopy(char *out, int size, const char *in);
void Com_DPrintf(const char *fmt, ...);
int Cvar_VariableIntegerValue(const char *var_name);
void Cvar_SetValue(const char *var_name, float value);
void Cbuf_ExecuteText(int exec_when, const char *text);
void Cmd_ArgvBuffer(int n, char *buffer, int bufferLength);
int PickTeam(int ignoreClientNum);
char *ClientConnect(int clientNum, qboolean firstTime, qboolean isBot);
void ClientBegin(int clientNum);
int BotAISetupClient(int client, bot_settings_t *settings);
void SV_GameDropClient(int clientNum, const char *reason);
void SV_GameSendServerCommand(int clientNum, const char *text);
void SV_GetUserinfo(int num, char *buffer, int bufferSize);
void SV_SetUserinfo(int num, const char *buffer);
void SV_GetServerinfo(char *buffer, int bufferSize);
int SV_BotAllocateClient(void);
char *G_GetBotInfoByName(const char *name);

const char *G_GetArenaInfoByMap(const char *map) {
    int n;

    for (n = 0; n < 38; n++) {
        if (Q_stricmp(Info_ValueForKey(g_arenaInfos[n], "map"), map) == 0) {
            return g_arenaInfos[n];
        }
    }


    return NULL;
}

static void PlayerIntroSound(const char *modelAndSkin) {
    char model[MAX_QPATH];
    char *skin;

    Q_strncpyz(model, modelAndSkin, sizeof(model));
    skin = Q_strrchr(model, '/');
    if (skin) {
        *skin++ = '\0';
    } else {
        skin = model;
    }

    if (Q_stricmp(skin, "default") == 0) {
        skin = model;
    }

    Cbuf_ExecuteText(EXEC_APPEND, va("play sound/player/announce/%s.adp\n", skin));
}

void G_CheckBotSpawn(void) {
    int n;
    char userinfo[MAX_INFO_STRING];

    for (n = 0; n < BOT_SPAWN_QUEUE_DEPTH; n++) {
        if (!botSpawnQueue[n].spawnTime) {
            continue;
        }
        if (botSpawnQueue[n].spawnTime > level.time) {
            continue;
        }
        ClientBegin(botSpawnQueue[n].clientNum);
        botSpawnQueue[n].spawnTime = 0;

        if (g_gametype->integer == GT_SINGLE_PLAYER) {
            SV_GetUserinfo(botSpawnQueue[n].clientNum, userinfo, sizeof(userinfo));
            PlayerIntroSound(Info_ValueForKey(userinfo, "model"));
        }
    }
}

static void AddBotToSpawnQueue(int clientNum, int delay) {
    int n;

    for (n = 0; n < BOT_SPAWN_QUEUE_DEPTH; n++) {
        if (!botSpawnQueue[n].spawnTime) {
            botSpawnQueue[n].spawnTime = level.time + delay;
            botSpawnQueue[n].clientNum = clientNum;
            return;
        }
    }

    ClientBegin(clientNum);
}

void G_QueueBotBegin(int clientNum) {
    AddBotToSpawnQueue(clientNum, botBeginDelay);
    botBeginDelay += BOT_BEGIN_DELAY_INCREMENT;
}

qboolean G_BotConnect(int clientNum, qboolean restart) {
    bot_settings_t settings;
    char userinfo[MAX_INFO_STRING];

    SV_GetUserinfo(clientNum, userinfo, sizeof(userinfo));

    Q_strncpyz(settings.characterfile, Info_ValueForKey(userinfo, "characterfile"), sizeof(settings.characterfile));
    settings.skill = atoi(Info_ValueForKey(userinfo, "skill"));
    Q_strncpyz(settings.team, Info_ValueForKey(userinfo, "team"), sizeof(settings.team));

    if (!BotAISetupClient(clientNum, &settings)) {
        SV_GameDropClient(clientNum, "BotAISetupClient failed");
        return qfalse;
    }

    if (restart && g_gametype->integer == GT_SINGLE_PLAYER) {
        g_entities[clientNum].botDelayBegin = qtrue;
    } else {
        g_entities[clientNum].botDelayBegin = qfalse;
    }

    return qtrue;
}

static void G_AddBot(const char *name, int skill, const char *team, int delay) {
    int clientNum;
    char *botinfo;
    gentity_t *bot;
    char *key;
    char *s;
    char *botname;
    char *model;
    char userinfo[MAX_INFO_STRING];

    botinfo = G_GetBotInfoByName(name);
    if (!botinfo) {
        Com_DPrintf("Error: Bot '%s' not defined\n", name);
        return;
    }

    clientNum = SV_BotAllocateClient();
    if (clientNum == -1) {
        return;
    }

    if (!team || !*team) {
        if (g_gametype->integer == GT_TEAM || g_gametype->integer == GT_CTF) {
            if (PickTeam(clientNum) == TEAM_RED) {
                team = "red";
            } else {
                team = "blue";
            }
        } else {
            team = "red";
        }
    }
    if (g_gametype->integer == GT_TOURNAMENT) {
        team = "s";
    }

    userinfo[0] = '\0';

    botname = Info_ValueForKey(botinfo, "funname");
    if (!botname[0]) {
        botname = Info_ValueForKey(botinfo, "name");
    }
    Info_SetValueForKey(userinfo, "name", botname);
    Info_SetValueForKey(userinfo, "rate", "25000");
    Info_SetValueForKey(userinfo, "snaps", "20");
    Info_SetValueForKey(userinfo, "skill", va("%i", skill));

    if (skill == 1) {
        Info_SetValueForKey(userinfo, "handicap", "50");
    } else if (skill == 2) {
        Info_SetValueForKey(userinfo, "handicap", "70");
    } else if (skill == 3) {
        Info_SetValueForKey(userinfo, "handicap", "90");
    }

    key = "model";
    model = Info_ValueForKey(botinfo, key);
    if (!*model) {
        model = "visor/default";
    }
    Info_SetValueForKey(userinfo, key, model);

    key = "gender";
    s = Info_ValueForKey(botinfo, key);
    if (!*s) {
        s = "male";
    }
    Info_SetValueForKey(userinfo, "sex", s);

    key = "color";
    s = Info_ValueForKey(botinfo, key);
    if (!*s) {
        s = "4";
    }
    Info_SetValueForKey(userinfo, key, s);

    s = Info_ValueForKey(botinfo, "aifile");
    if (!*s) {
        return;
    }

    Info_SetValueForKey(userinfo, "characterfile", Info_ValueForKey(botinfo, "aifile"));
    Info_SetValueForKey(userinfo, "skill", va("%i", skill));
    Info_SetValueForKey(userinfo, "team", team);

    bot = &g_entities[clientNum];
    bot->r.svFlags |= SVF_BOT;
    bot->inuse = qtrue;

    SV_SetUserinfo(clientNum, userinfo);

    if (ClientConnect(clientNum, qtrue, qtrue)) {
        return;
    }

    if (delay == 0) {
        ClientBegin(clientNum);
        return;
    }

    AddBotToSpawnQueue(clientNum, delay);
}

void Svcmd_AddBot_f(void) {
    int skill;
    int delay;
    char name[MAX_TOKEN_CHARS];
    char string[MAX_TOKEN_CHARS];
    char team[MAX_TOKEN_CHARS];

    if (!Cvar_VariableIntegerValue("bot_enable")) {
        return;
    }

    Cmd_ArgvBuffer(1, name, sizeof(name));
    if (!name[0]) {
        return;
    }
    Q_CleanStrCopy(name, sizeof(name), name);

    Cmd_ArgvBuffer(2, string, sizeof(string));
    if (!string[0]) {
        skill = 4;
    } else {
        skill = atoi(string);
    }

    Cmd_ArgvBuffer(3, team, sizeof(team));
    if (team[0] == '?' && team[1] == 0) {
        team[0] = 0;
    }

    Cmd_ArgvBuffer(4, string, sizeof(string));
    if (!string[0]) {
        delay = 0;
    } else {
        delay = atoi(string);
    }

    G_AddBot(name, skill, team, delay);

    if (level.time - level.startTime > 1000 && Cvar_VariableIntegerValue("cl_running")) {
        SV_GameSendServerCommand(-1, "loaddefered\n");
    }
}

static void G_SpawnBots(char *botList, int baseDelay) {
    char *bot;
    char *p;
    int skill;
    int delay;
    char bots[MAX_INFO_STRING];

    skill = Cvar_VariableIntegerValue("g_spSkill");
    if (skill < 1 || skill > 5) {
        skill = 2;
    }

    Q_strncpyz(bots, botList, sizeof(bots));
    p = &bots[0];
    delay = baseDelay;
    while (*p) {
        while (*p && *p == ' ') {
            p++;
        }
        if (!p) {
            break;
        }

        bot = p;

        while (*p && *p != ' ') {
            p++;
        }
        if (*p) {
            *p++ = 0;
        }

        Cbuf_ExecuteText(EXEC_INSERT, va("addbot %s %i free %i\n", bot, skill, delay));

        delay += BOT_BEGIN_DELAY_INCREMENT;
    }
}

char *G_GetBotInfoByName(const char *name) {
    int n;
    char *value;

    for (n = 0; n < MAX_BOTS; n++) {
        value = Info_ValueForKey(g_botInfos[n], "name");
        if (Q_stricmp(value, name) == 0) {
            return g_botInfos[n];
        }
    }

    return NULL;
}

void G_InitBots(qboolean restart) {
    int fragLimit;
    int timeLimit;
    const char *arenainfo;
    char *strValue;
    int basedelay;
    char map[MAX_QPATH];
    char serverinfo[MAX_INFO_STRING];

    botBeginDelay = BOT_BEGIN_DELAY_BASE;
    memset(botSpawnQueue, 0, sizeof(botSpawnQueue));

    if (g_gametype->integer == GT_SINGLE_PLAYER) {
        SV_GetServerinfo(serverinfo, sizeof(serverinfo));

        Q_strncpyz(map, Info_ValueForKey(serverinfo, "mapname"), sizeof(map));
        arenainfo = G_GetArenaInfoByMap(map);
        if (!arenainfo) {
            return;
        }

        strValue = Info_ValueForKey(arenainfo, "fraglimit");
        fragLimit = atoi(strValue);
        Cvar_SetValue("fraglimit", fragLimit);

        strValue = Info_ValueForKey(arenainfo, "timelimit");
        timeLimit = atoi(strValue);
        Cvar_SetValue("timelimit", timeLimit);

        if (!fragLimit && !timeLimit) {
            Cvar_SetValue("fraglimit", 10);
            Cvar_SetValue("timelimit", 0);
        }

        basedelay = BOT_BEGIN_DELAY_BASE;
        strValue = Info_ValueForKey(arenainfo, "special");
        if (Q_stricmp(strValue, "training") == 0) {
            basedelay += 10000;
        }

        if (!restart) {
            G_SpawnBots(Info_ValueForKey(arenainfo, "bots"), basedelay);
        } else {
            botBeginDelay = basedelay;
        }
    }
}
