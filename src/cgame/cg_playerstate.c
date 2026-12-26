/* cg_playerstate.c; 1.17 player state transitions plus the DC rumble helper. */
#define NULL ((void *)0)
#define qfalse 0
#define qtrue 1
#define MAX_CLIENTS 4
#define MAX_PS_EVENTS 2
#define WP_MACHINEGUN 2
#define WP_SHOTGUN 3
#define WP_GRENADE_LAUNCHER 4
#define WP_ROCKET_LAUNCHER 5
#define WP_RAILGUN 7
#define WP_NUM_WEAPONS 11
#define STAT_HEALTH 0
#define STAT_WEAPONS 2
#define PERS_HITS 1
#define PERS_RANK 2
#define PERS_TEAM 3
#define PERS_SPAWN_COUNT 4
#define PERS_REWARD_COUNT 5
#define PERS_REWARD 6
#define PERS_IMPRESSIVE_COUNT 9
#define PERS_EXCELLENT_COUNT 10
#define PERS_GAUNTLET_FRAG_COUNT 11
#define REWARD_IMPRESSIVE 1
#define REWARD_EXCELLENT 2
#define REWARD_DENIED 3
#define REWARD_GAUNTLET 4
#define RANK_TIED_FLAG 0x4000
#define GT_CTF 4
#define GT_TEAM 3
#define TEAM_SPECTATOR 3
#define PM_INTERMISSION 5
#define CHAN_LOCAL_SOUND 6
#define CHAN_ANNOUNCER 7
#define CS_WARMUP 5
#define DAMAGE_TIME 500
#define PITCH 0
#define YAW 1
#define ROLL 2

typedef int qboolean;
typedef int sfxHandle_t;
typedef int qhandle_t;
typedef float vec_t;
typedef vec_t vec3_t[3];

typedef struct {
    char pad0[32];
    int integer;
} cvar_t;

typedef struct {
    int number;
    char pad0[180 - 4];
    int event;
    int eventParm;
    char pad1[204 - 188];
} entityState_t;

typedef struct {
    entityState_t currentState;
    entityState_t nextState;
    char pad0[640 - 408];
    vec3_t lerpOrigin;
    vec3_t lerpAngles;
} centity_t;

typedef struct {
    int commandTime;
    int pm_type;
    char pad0[108 - 8];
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
    int stats[16];
    int persistant[16];
    int powerups[16];
    int ammo[16];
    char pad1[444 - 440];
} playerState_t;

typedef struct {
    int snapFlags;
    int ping;
    int serverTime;
    unsigned char areamask[32];
    playerState_t ps;
} snapshot_t;

typedef struct {
    char pad0[12];
    int localNum;
    char pad1[36 - 16];
    int intermissionStarted;
    char pad2[48 - 40];
    snapshot_t *snap;
    char pad3[0x19c24 - 52];
    qboolean thisFrameTeleport;
    qboolean nextFrameTeleport;
    int frametime;
    int time;
    char pad4[0x19c3c - 0x19c34];
    int timelimitWarnings;
    int fraglimitWarnings;
    char pad5[0x19e08 - 0x19c44];
    centity_t predictedPlayerEntity;
    char pad6[0x1a0bc - 0x19e08 - sizeof(centity_t)];
    float duckChange;
    int duckTime;
    char pad7[0x1a0cc - 0x1a0c4];
    int weaponSelect;
    char pad8[0x1a154 - 0x1a0d0];
    vec3_t viewaxis[3];
    char pad9[0x1a728 - 0x1a178];
    int lowAmmoWarning;
    char pad10[0x1a740 - 0x1a72c];
    int attackerTime;
    int rewardTime;
    int rewardCount;
    qhandle_t rewardShader;
    int rewardModel;
    char pad11[0x1a76c - 0x1a754];
    int weaponSelectTime;
    char pad12[0x1a778 - 0x1a770];
    float damageTime;
    float damageX;
    float damageY;
    float damageValue;
    char pad13[0x1a7a4 - 0x1a788];
    float v_dmg_time;
    float v_dmg_pitch;
    float v_dmg_roll;
} cg_t;

typedef struct {
    int pad0;
    int gametype;
    char pad1[16 - 8];
    int fraglimit;
    char pad2[24 - 20];
    int timelimit;
    char pad3[368 - 28];
    int levelStartTime;
    int scores1;
    char pad4[13272 - 376];
    qhandle_t medalImpressive;
    qhandle_t medalExcellent;
    qhandle_t medalGauntlet;
    char pad5[13300 - 13284];
    int medalImpressiveModel;
    int medalExcellentModel;
    int medalGauntletModel;
    char pad6[0x34a0 - 13312];
    sfxHandle_t noAmmoSound;
    char pad7[13496 - 0x34a4];
    sfxHandle_t oneMinuteSound;
    sfxHandle_t fiveMinuteSound;
    sfxHandle_t suddenDeathSound;
    sfxHandle_t threeFragSound;
    sfxHandle_t twoFragSound;
    sfxHandle_t oneFragSound;
    sfxHandle_t hitSound;
    sfxHandle_t hitTeamSound;
    sfxHandle_t impressiveSound;
    sfxHandle_t excellentSound;
    sfxHandle_t deniedSound;
    sfxHandle_t humiliationSound;
    sfxHandle_t takenLeadSound;
    sfxHandle_t tiedLeadSound;
    sfxHandle_t lostLeadSound;
    char pad8[13576 - 13556];
    sfxHandle_t redLeadsSound;
    sfxHandle_t blueLeadsSound;
    sfxHandle_t teamsTiedSound;
} cgs_t;

typedef struct {
    char pad0[3252];
    cvar_t *rumble;
    char pad1[3264 - 3256];
} localClient_t;

typedef struct {
    char pad0[0x9e77c];
    int portLocal[4];
    char pad1[0x9e790 - 0x9e78c];
    localClient_t local[MAX_CLIENTS];
} clientStatic_t;

typedef struct {
    int power;
    int freq;
    int inc;
    int flag;
} rumble_t;

extern cg_t *g_client;
extern cgs_t g_8c17d7a0;
extern centity_t cg_entities[];
extern cg_t *g_8c180a54[];
extern int g_8c2334ac;
extern cvar_t *cl_paused;
extern clientStatic_t g_8c232be0;
extern int g_8c2d136c;
extern vec3_t vec3_origin;

rumble_t g_8c100530[] = {
    {2, 15, 1, 8},
    {4, 15, 1, 128},
    {7, 15, 0, 0},
    {6, 15, 1, 8},
    {6, 15, 0, 0},
    {3, 15, 0, 0},
    {7, 15, 1, 8},
    {5, 15, 1, 128},
    {7, 15, 1, 8},
    {3, 15, 0, 0},
};

void ErrorDrop(const char *fmt, ...);
void fn_8c050a88(sfxHandle_t sfx, int channelNum);
void fn_8c053224(int port, rumble_t *r);
const char *fn_8c040c34(int index);
void AngleVectors(const vec3_t angles, vec3_t forward, vec3_t right, vec3_t up);
vec_t VectorLength(const vec3_t v);
void CG_EntityEvent(centity_t *cent, vec3_t position);
void CG_PainEvent(centity_t *cent, int health);

void fn_8c043764(int clientNum, int type)
{
    int localNum;
    int i;

    if (g_8c180a54[clientNum] && !g_8c2334ac && !cl_paused->integer) {
        localNum = g_8c180a54[clientNum]->localNum;
        if (g_8c232be0.local[localNum].rumble->integer) {
            for (i = 0; i < 4; i++) {
                if (g_8c232be0.portLocal[i] == localNum) {
                    fn_8c053224(i, &g_8c100530[type]);
                }
            }
        }
    }
}

void CG_CheckAmmo(void)
{
    int i;
    int total;
    int previous;
    int weapons;

    (void)previous;
    weapons = g_client->snap->ps.stats[STAT_WEAPONS];
    total = 0;
    for (i = WP_MACHINEGUN; i < WP_NUM_WEAPONS; i++) {
        if (!(weapons & (1 << i))) {
            continue;
        }
        switch (i) {
        case WP_ROCKET_LAUNCHER:
        case WP_GRENADE_LAUNCHER:
        case WP_RAILGUN:
        case WP_SHOTGUN:
            total += g_client->snap->ps.ammo[i] * 1000;
            break;
        default:
            total += g_client->snap->ps.ammo[i] * 200;
            break;
        }
        if (total >= 5000) {
            g_client->lowAmmoWarning = 0;
            return;
        }
    }

    if (!g_client->lowAmmoWarning) {
        fn_8c050a88(g_8c17d7a0.noAmmoSound, CHAN_LOCAL_SOUND);
    }

    if (total == 0) {
        g_client->lowAmmoWarning = 2;
    } else {
        g_client->lowAmmoWarning = 1;
    }
}

void CG_DamageFeedback(int yawByte, int pitchByte, int damage)
{
    float left, front, up;
    float kick;
    int health;
    float scale;
    vec3_t dir;
    vec3_t angles;
    float dist;
    float yaw, pitch;

    g_client->attackerTime = g_client->time + 2000;

    health = g_client->snap->ps.stats[STAT_HEALTH];
    if (health < 40) {
        scale = 1;
    } else {
        scale = 40.0f / health;
    }
    kick = damage * scale;

    if (kick < 5)
        kick = 5;
    if (kick > 10)
        kick = 10;

    if (yawByte == 255 && pitchByte == 255) {
        g_client->damageX = 0;
        g_client->damageY = 0;
        g_client->v_dmg_roll = 0;
        g_client->v_dmg_pitch = -kick;
    } else {
        pitch = pitchByte / 255.0f * 360;
        yaw = yawByte / 255.0f * 360;

        angles[PITCH] = pitch;
        angles[YAW] = yaw;
        angles[ROLL] = 0;

        AngleVectors(angles, dir, NULL, NULL);
        dir[0] = vec3_origin[0] - dir[0];
        dir[1] = vec3_origin[1] - dir[1];
        dir[2] = vec3_origin[2] - dir[2];

        front = dir[0] * g_client->viewaxis[0][0] + dir[1] * g_client->viewaxis[0][1] + dir[2] * g_client->viewaxis[0][2];
        left = dir[0] * g_client->viewaxis[1][0] + dir[1] * g_client->viewaxis[1][1] + dir[2] * g_client->viewaxis[1][2];
        up = dir[0] * g_client->viewaxis[2][0] + dir[1] * g_client->viewaxis[2][1] + dir[2] * g_client->viewaxis[2][2];

        dir[0] = front;
        dir[1] = left;
        dir[2] = 0;
        dist = VectorLength(dir);
        if (dist < 0.1f) {
            dist = 0.1f;
        }

        g_client->v_dmg_roll = kick * left;

        g_client->v_dmg_pitch = -kick * front;

        if (front <= 0.1f) {
            front = 0.1f;
        }
        g_client->damageX = -left / front;
        g_client->damageY = up / dist;
    }

    if (g_client->damageX > 1.0f) {
        g_client->damageX = 1.0f;
    }
    if (g_client->damageX < -1.0f) {
        g_client->damageX = -1.0f;
    }

    if (g_client->damageY > 1.0f) {
        g_client->damageY = 1.0f;
    }
    if (g_client->damageY < -1.0f) {
        g_client->damageY = -1.0f;
    }

    if (kick > 10) {
        kick = 10;
    }
    g_client->damageValue = kick;
    g_client->v_dmg_time = g_client->time + DAMAGE_TIME;
    g_client->damageTime = g_client->snap->serverTime;
}

void CG_Respawn(void)
{
    g_client->thisFrameTeleport = qtrue;

    g_client->weaponSelectTime = g_client->time + 1000;

    g_client->weaponSelect = g_client->snap->ps.weapon;
}

void CG_CheckPlayerstateEvents(playerState_t *ps, playerState_t *ops)
{
    int i;
    int event;
    centity_t *cent;

    if (ps->externalEvent && ps->externalEvent != ops->externalEvent) {
        cent = &cg_entities[ps->clientNum];
        cent->currentState.event = ps->externalEvent;
        cent->currentState.eventParm = ps->externalEventParm;
        CG_EntityEvent(cent, cent->lerpOrigin);
    }

    cent = &g_client->predictedPlayerEntity;

    for (i = ps->eventSequence - MAX_PS_EVENTS; i < ps->eventSequence; i++) {
        if (ps->events[i & (MAX_PS_EVENTS - 1)] != ops->events[i & (MAX_PS_EVENTS - 1)]
            || i >= ops->eventSequence) {
            event = ps->events[i & (MAX_PS_EVENTS - 1)];

            cent->currentState.event = event;
            cent->currentState.eventParm = ps->eventParms[i & (MAX_PS_EVENTS - 1)];
            CG_EntityEvent(cent, cent->lerpOrigin);
        }
    }
}

void CG_CheckLocalSounds(playerState_t *ps, playerState_t *ops)
{
    int highScore;
    const char *s;

    if (ps->persistant[PERS_HITS] > ops->persistant[PERS_HITS]) {
        fn_8c050a88(g_8c17d7a0.hitSound, CHAN_LOCAL_SOUND);
    } else if (ps->persistant[PERS_HITS] < ops->persistant[PERS_HITS]) {
        fn_8c050a88(g_8c17d7a0.hitTeamSound, CHAN_LOCAL_SOUND);
    }

    if (ps->stats[STAT_HEALTH] < ops->stats[STAT_HEALTH] - 1) {
        fn_8c043764(ps->clientNum, 8);
        if (ps->stats[STAT_HEALTH] > 0) {
            CG_PainEvent(&g_client->predictedPlayerEntity, ps->stats[STAT_HEALTH]);
        }
    }

    if (g_client->intermissionStarted) {
        return;
    }

    if (ps->persistant[PERS_REWARD_COUNT] > ops->persistant[PERS_REWARD_COUNT]) {
        switch (ps->persistant[PERS_REWARD]) {
        case REWARD_IMPRESSIVE:
            fn_8c050a88(g_8c17d7a0.impressiveSound, CHAN_ANNOUNCER);
            g_client->rewardTime = g_client->time + 2000;
            g_client->rewardShader = g_8c17d7a0.medalImpressive;
            g_client->rewardCount = ps->persistant[PERS_IMPRESSIVE_COUNT];
            g_client->rewardModel = g_8c17d7a0.medalImpressiveModel;
            break;
        case REWARD_EXCELLENT:
            fn_8c050a88(g_8c17d7a0.excellentSound, CHAN_ANNOUNCER);
            g_client->rewardTime = g_client->time + 2000;
            g_client->rewardShader = g_8c17d7a0.medalExcellent;
            g_client->rewardCount = ps->persistant[PERS_EXCELLENT_COUNT];
            g_client->rewardModel = g_8c17d7a0.medalExcellentModel;
            break;
        case REWARD_DENIED:
            fn_8c050a88(g_8c17d7a0.deniedSound, CHAN_ANNOUNCER);
            break;
        case REWARD_GAUNTLET:
            fn_8c050a88(g_8c17d7a0.humiliationSound, CHAN_ANNOUNCER);
            if (ps->stats[STAT_HEALTH] > 0) {
                g_client->rewardTime = g_client->time + 2000;
                g_client->rewardShader = g_8c17d7a0.medalGauntlet;
                g_client->rewardCount = ps->persistant[PERS_GAUNTLET_FRAG_COUNT];
                g_client->rewardModel = g_8c17d7a0.medalGauntletModel;
            }
            break;
        default:
            ErrorDrop("Bad reward_t");
        }
    } else {
        s = fn_8c040c34(CS_WARMUP);
        if (!s[0]) {
            if (ps->persistant[PERS_RANK] != ops->persistant[PERS_RANK]) {
                if (g_8c17d7a0.gametype >= GT_TEAM) {
                    if (ps->persistant[PERS_RANK] == 2) {
                        fn_8c050a88(g_8c17d7a0.teamsTiedSound, CHAN_ANNOUNCER);
                    } else if (ps->persistant[PERS_RANK] == 0) {
                        fn_8c050a88(g_8c17d7a0.redLeadsSound, CHAN_ANNOUNCER);
                    } else if (ps->persistant[PERS_RANK] == 1) {
                        fn_8c050a88(g_8c17d7a0.blueLeadsSound, CHAN_ANNOUNCER);
                    }
                } else if (g_8c2d136c == 1) {
                    if (ps->persistant[PERS_RANK] == 0) {
                        fn_8c050a88(g_8c17d7a0.takenLeadSound, CHAN_ANNOUNCER);
                    } else if (ps->persistant[PERS_RANK] == RANK_TIED_FLAG) {
                        fn_8c050a88(g_8c17d7a0.tiedLeadSound, CHAN_ANNOUNCER);
                    } else if ((ops->persistant[PERS_RANK] & ~RANK_TIED_FLAG) == 0) {
                        fn_8c050a88(g_8c17d7a0.lostLeadSound, CHAN_ANNOUNCER);
                    }
                }
            }
        }
    }

    if (g_8c17d7a0.timelimit > 0) {
        int msec;

        msec = g_client->time - g_8c17d7a0.levelStartTime;

        if (g_8c17d7a0.timelimit > 5 && !(g_client->timelimitWarnings & 1) && msec > (g_8c17d7a0.timelimit - 5) * 60 * 1000) {
            g_client->timelimitWarnings |= 1;
            fn_8c050a88(g_8c17d7a0.fiveMinuteSound, CHAN_ANNOUNCER);
        }
        if (!(g_client->timelimitWarnings & 2) && msec > (g_8c17d7a0.timelimit - 1) * 60 * 1000) {
            g_client->timelimitWarnings |= 2;
            fn_8c050a88(g_8c17d7a0.oneMinuteSound, CHAN_ANNOUNCER);
        }
        if (!(g_client->timelimitWarnings & 4) && msec > (g_8c17d7a0.timelimit * 60 + 2) * 1000) {
            g_client->timelimitWarnings |= 4;
            fn_8c050a88(g_8c17d7a0.suddenDeathSound, CHAN_ANNOUNCER);
        }
    }

    if (g_8c17d7a0.fraglimit > 0 && g_8c17d7a0.gametype != GT_CTF) {
        highScore = g_8c17d7a0.scores1;
        if (g_8c17d7a0.fraglimit > 3 && !(g_client->fraglimitWarnings & 1) && highScore == (g_8c17d7a0.fraglimit - 3)) {
            g_client->fraglimitWarnings |= 1;
            fn_8c050a88(g_8c17d7a0.threeFragSound, CHAN_ANNOUNCER);
        }
        if (g_8c17d7a0.fraglimit > 2 && !(g_client->fraglimitWarnings & 2) && highScore == (g_8c17d7a0.fraglimit - 2)) {
            g_client->fraglimitWarnings |= 2;
            fn_8c050a88(g_8c17d7a0.twoFragSound, CHAN_ANNOUNCER);
        }
        if (!(g_client->fraglimitWarnings & 4) && highScore == (g_8c17d7a0.fraglimit - 1)) {
            g_client->fraglimitWarnings |= 4;
            fn_8c050a88(g_8c17d7a0.oneFragSound, CHAN_ANNOUNCER);
        }
    }
}

void CG_TransitionPlayerState(playerState_t *ps, playerState_t *ops)
{
    if (ps->clientNum != ops->clientNum) {
        g_client->thisFrameTeleport = qtrue;
        *ops = *ps;
    }

    if (ps->damageEvent != ops->damageEvent && ps->damageCount) {
        CG_DamageFeedback(ps->damageYaw, ps->damagePitch, ps->damageCount);
    }

    if (ps->persistant[PERS_SPAWN_COUNT] != ops->persistant[PERS_SPAWN_COUNT]) {
        CG_Respawn();
    }

    if (g_client->snap->ps.pm_type != PM_INTERMISSION
        && ps->persistant[PERS_TEAM] != TEAM_SPECTATOR) {
        CG_CheckLocalSounds(ps, ops);
    }

    CG_CheckAmmo();

    CG_CheckPlayerstateEvents(ps, ops);

    if (ps->viewheight != ops->viewheight) {
        g_client->duckChange = ps->viewheight - ops->viewheight;
        g_client->duckTime = g_client->time;
    }
}
