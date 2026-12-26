/* cg_players.c; the 1.17 player media and animation, with a per-model cache, LOD zips and DC sound indices. */
#ifdef __GNUC__
/* Host build only: the DC library prototypes differ from GCC's built-ins. */
#pragma GCC diagnostic ignored "-Wbuiltin-declaration-mismatch"
#endif
#define NULL ((void *)0)
#define qfalse 0
#define qtrue 1
#define MAX_QPATH 64
#define MAX_CLIENTS 4
#define MAX_GENTITIES 1024
#define MAX_ANIMATIONS 25
#define MAX_CUSTOM_SOUNDS 13
#define CS_PLAYERS 544
#define GT_SINGLE_PLAYER 2
#define GT_TEAM 3
#define TEAM_RED 1
#define ET_PLAYER 1
#define FOOTSTEP_NORMAL 0
#define FOOTSTEP_BOOT 1
#define FOOTSTEP_FLESH 2
#define FOOTSTEP_MECH 3
#define FOOTSTEP_ENERGY 4
#define GENDER_MALE 0
#define GENDER_FEMALE 1
#define GENDER_NEUTER 2
#define ANIM_TOGGLEBIT 128
#define TORSO_GESTURE 6
#define TORSO_STAND 11
#define LEGS_WALKCR 13
#define LEGS_RUN 15
#define LEGS_BACK 16
#define LEGS_IDLE 22
#define LEGS_TURN 24
#define PW_QUAD 1
#define PW_BATTLESUIT 2
#define PW_HASTE 3
#define PW_INVIS 4
#define PW_REGEN 5
#define PW_FLIGHT 6
#define PW_REDFLAG 7
#define PW_BLUEFLAG 8
#define EF_DEAD 1
#define EF_AWARD_EXCELLENT 8
#define EF_AWARD_GAUNTLET 64
#define EF_TALK 4096
#define EF_CONNECTION 8192
#define EF_AWARD_IMPRESSIVE 32768
#define PERS_TEAM 3
#define RT_SPRITE 2
#define RF_THIRD_PERSON 2
#define RF_LIGHTING_ORIGIN 128
#define LE_SCALE_FADE 7
#define CONTENTS_SOLID 1
#define CONTENTS_LAVA 8
#define CONTENTS_SLIME 16
#define CONTENTS_WATER 32
#define MASK_PLAYERSOLID 0x2010001
#define PAIN_TWITCH_TIME 200
#define SHADOW_DISTANCE 128
#define PITCH 0
#define YAW 1
#define ROLL 2
#define DEFAULT_MODEL "sarge"
#define strcpy _builtin_strcpy
#define fabs _builtin_fabsf
#define VectorCopy(a, b) ((b)[0] = (a)[0], (b)[1] = (a)[1], (b)[2] = (a)[2])
#define VectorScale(v, s, o) {vec_t _s = (s); (o)[0] = (v)[0] * _s; (o)[1] = (v)[1] * _s; (o)[2] = (v)[2] * _s;}
#define VectorMA(v, s, b, o) {vec_t _s = (s); (o)[0] = (v)[0] + (b)[0] * _s; (o)[1] = (v)[1] + (b)[1] * _s; (o)[2] = (v)[2] + (b)[2] * _s;}
#define VectorClear(a) ((a)[0] = (a)[1] = (a)[2] = 0)
#define VectorSet(v, x, y, z) ((v)[0] = (x), (v)[1] = (y), (v)[2] = (z))
#define DotProduct(x, y) ((x)[0] * (y)[0] + (x)[1] * (y)[1] + (x)[2] * (y)[2])

typedef int qboolean;
typedef int qhandle_t;
typedef int sfxHandle_t;
typedef unsigned char byte;
typedef float vec_t;
typedef vec_t vec3_t[3];

typedef struct {
    int firstFrame;
    int numFrames;
    int loopFrames;
    int frameLerp;
    int initialLerp;
} animation_t;

typedef struct {
    qboolean infoValid;
    char name[MAX_QPATH];
    int team;
    int botSkill;
    vec3_t color;
    int score;
    int location;
    int health;
    int armor;
    int curWeapon;
    int handicap;
    int wins, losses;
    int powerups;
    qboolean deferred;
    char modelName[MAX_QPATH];
    char skinName[MAX_QPATH];
    vec3_t headOffset;
    int footsteps;
    int gender;
    qhandle_t modelIcon;
    qhandle_t lcdIcon;
    qhandle_t legsModel;
    qhandle_t legsSkin;
    qhandle_t torsoModel;
    qhandle_t torsoSkin;
    qhandle_t headModel;
    qhandle_t headSkin;
    animation_t animations[MAX_ANIMATIONS];
    sfxHandle_t sounds[MAX_CUSTOM_SOUNDS];
    sfxHandle_t announceSound;
    sfxHandle_t winsSound;
} clientInfo_t;

/* Models already loaded, shared by clients with the same model and skin. */
typedef struct {
    qboolean inUse;
    char modelName[MAX_QPATH];
    char skinName[MAX_QPATH];
    vec3_t headOffset;
    int footsteps;
    int gender;
    qhandle_t modelIcon;
    qhandle_t lcdIcon;
    qhandle_t legsModel;
    qhandle_t legsSkin;
    qhandle_t torsoModel;
    qhandle_t torsoSkin;
    qhandle_t headModel;
    qhandle_t headSkin;
    animation_t animations[MAX_ANIMATIONS];
    sfxHandle_t sounds[MAX_CUSTOM_SOUNDS];
    sfxHandle_t announceSound;
    sfxHandle_t winsSound;
} modelCache_t;

typedef struct {
    int oldFrame;
    int oldFrameTime;
    int frame;
    int frameTime;
    float backlerp;
    float yawAngle;
    qboolean yawing;
    float pitchAngle;
    qboolean pitching;
    int animationNumber;
    animation_t *animation;
    int animationTime;
} lerpFrame_t;

typedef struct {
    lerpFrame_t legs, torso;
    int painTime;
    int painDirection;
} playerEntity_t;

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
    int muzzleFlashTime;
    int previousEvent;
    int teleportFlag;
    int trailTime;
    int miscTime;
    playerEntity_t pe;
    char pad0[572 - 540];
    int errorTime;
    vec3_t errorOrigin;
    vec3_t errorAngles;
    qboolean extrapolated;
    vec3_t rawOrigin;
    vec3_t rawAngles;
    vec3_t beamEnd;
    vec3_t lerpOrigin;
    vec3_t lerpAngles;
} centity_t;

typedef struct {
    int reType;
    int renderfx;
    qhandle_t hModel;
    vec3_t lightingOrigin;
    float shadowPlane;
    vec3_t axis[3];
    qboolean nonNormalizedAxes;
    vec3_t origin;
    int frame;
    vec3_t oldorigin;
    int oldframe;
    float backlerp;
    int skinNum;
    qhandle_t customSkin;
    qhandle_t customShader;
    byte shaderRGBA[4];
    float shaderTexCoord[2];
    float shaderTime;
    float radius;
    float rotation;
} refEntity_t;

typedef struct {
    vec3_t xyz;
    float st[2];
    byte modulate[4];
} polyVert_t;

typedef struct {
    vec3_t normal;
    float dist;
    byte type;
    byte signbits;
    byte pad[2];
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
    char pad0[8];
    int leType;
} localEntity_t;

typedef struct {
    char pad0[140];
    int clientNum;
    char pad1[248 - 144];
    int persistant[16];
    char pad2[444 - 312];
} playerState_t;

typedef struct {
    int snapFlags;
    int ping;
    int serverTime;
    unsigned char areamask[32];
    playerState_t ps;
} snapshot_t;

typedef struct {
    char pad0[48];
    snapshot_t *snap;
    char pad1[0x19c2c - 52];
    int frametime;
    int time;
    char pad2[0x19c44 - 0x19c34];
    qboolean renderingThirdPerson;
    char pad3[0x19e08 - 0x19c48];
    centity_t predictedPlayerEntity;
    char pad4[0x1a0dc - 0x19e08 - sizeof(centity_t)];
    vec3_t autoAxis[3];
} cg_t;

typedef struct {
    qboolean loading;
    int gametype;
    char pad0[28 - 8];
    int maxclients;
    char pad1[0x1984 - 32];
    clientInfo_t clientinfo[MAX_CLIENTS];
    modelCache_t modelCache[MAX_CLIENTS];
    cg_t *localCg[MAX_CLIENTS];
    qhandle_t redFlagModel;
    qhandle_t blueFlagModel;
    char pad2[0x3310 - 0x32cc];
    qhandle_t friendShader;
    qhandle_t balloonShader;
    qhandle_t connectionShader;
    char pad3[0x3368 - 0x331c];
    qhandle_t shadowMarkShader;
    qhandle_t wakeMarkShader;
    char pad4[0x3384 - 0x3370];
    qhandle_t quadShader;
    qhandle_t redQuadShader;
    qhandle_t quadWeaponShader;
    qhandle_t invisShader;
    qhandle_t regenShader;
    qhandle_t battleSuitShader;
    qhandle_t battleWeaponShader;
    qhandle_t hastePuffShader;
    char pad5[0x33d8 - 0x33a4];
    qhandle_t medalImpressive;
    qhandle_t medalExcellent;
    qhandle_t medalGauntlet;
    char pad6[0x3500 - 0x33e4];
    sfxHandle_t flightSound;
} cgs_t;

extern cg_t *g_client;
extern cgs_t g_8c17d7a0;
extern centity_t cg_entities[MAX_GENTITIES];
extern int g_8c228d4c;
extern int g_8c2334ac;
extern int g_8c2d136c;
extern vec3_t vec3_origin;

float _builtin_fabsf(float);
void *memset(void *s, int c, int n);
void fn_8c055d78(void *dest, const void *src, int count);
int strlen(const char *s);
char *strchr(const char *s, int c);
int atoi(const char *s);
float atof(const char *s);
int rand(void);
int Q_stricmp(const char *a, const char *b);
int Q_strncmp(const char *a, const char *b, int n);
void Q_strncpyz(char *dest, const char *src, int destsize);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
void Com_DPrintf(const char *fmt, ...);
char *va(char *format, ...);
char *COM_Parse(char **data_p);
char *Info_ValueForKey(const char *s, const char *key);
void ErrorDrop(const char *fmt, ...);
int FS_ReadFile(const char *qpath, void **buffer);
int FS_FreeFile(void *buffer);
int FS_LoadZipFile(const char *name);
void FS_UnloadZipFile(const char *name);
void fn_8c0af84c(const char *src, int size, int maxChars, char *dest);
const char *fn_8c040c34(int index);
sfxHandle_t fn_8c0507cc(const char *sample);
qhandle_t RE_RegisterSkin(const char *name);
qhandle_t RE_RegisterModel(const char *name, int lod);
qhandle_t RE_RegisterShaderNoMip(const char *name);
qhandle_t fn_8c053a68(const char *name, int flags);
int fn_8c053fea(void);
void fn_8c053f16(void);
void fn_8c050b08(void);
void fn_8c053e7c(int track);
float AngleSubtract(float a1, float a2);
float AngleMod(float a);
void AnglesSubtract(vec3_t v1, vec3_t v2, vec3_t v3);
void AnglesToAxis(const vec3_t angles, vec3_t axis[3]);
vec_t VectorNormalize(vec3_t v);
void BG_EvaluateTrajectory(const trajectory_t *tr, int atTime, vec3_t result);
localEntity_t *CG_SmokePuff(const vec3_t p, const vec3_t vel, float radius,
                            float r, float g, float b, float a, float duration,
                            int startTime, int leFlags, qhandle_t hShader);
void CG_ImpactMark(qhandle_t markShader, const vec3_t origin, const vec3_t dir,
                   float orientation, float red, float green, float blue, float alpha,
                   qboolean alphaFade, float radius, qboolean temporary);
void CG_PositionRotatedEntityOnTag(refEntity_t *entity, const refEntity_t *parent,
                                   qhandle_t parentModel, char *tagName);
void CM_BoxTrace(trace_t *results, const vec3_t start, const vec3_t end, vec3_t mins, vec3_t maxs,
                 int model, int brushmask);
int CM_PointContents(const vec3_t p, int model);
void RE_AddRefEntityToScene(const refEntity_t *re);
void RE_AddDynamicLightToScene(const vec3_t org, float intensity, float r, float g, float b);
void RE_AddPolyToScene(qhandle_t hShader, int numVerts, const polyVert_t *verts);
void fn_8c050b80(int entityNum, const vec3_t origin, sfxHandle_t sfx);
void CG_AddPlayerWeapon(refEntity_t *parent, void *ps, centity_t *cent);
void CG_ResetPlayerEntity(centity_t *cent);

char *cg_customSoundNames[MAX_CUSTOM_SOUNDS] = {
    "*death1",
    "*death2",
    "*death3",
    "*jump1",
    "*pain25_1",
    "*pain50_1",
    "*pain75_1",
    "*pain100_1",
    "*falling1",
    "*gasp",
    "*drown",
    "*fall1",
    "*taunt"
};

sfxHandle_t CG_CustomSound(int clientNum, int soundIndex)
{
    clientInfo_t *ci;

    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        clientNum = 0;
    }
    ci = &g_8c17d7a0.clientinfo[clientNum];

    if (soundIndex < 0 || soundIndex >= MAX_CUSTOM_SOUNDS) {
        return 0;
    }
    return ci->sounds[soundIndex];
}

sfxHandle_t CG_CustomSoundName(int clientNum, const char *soundName)
{
    clientInfo_t *ci;
    int i;
    const char *s;
    int len;

    if (soundName[0] != '*') {
        return fn_8c0507cc(soundName);
    }

    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        clientNum = 0;
    }
    ci = &g_8c17d7a0.clientinfo[clientNum];

    for (i = 0; i < MAX_CUSTOM_SOUNDS; i++) {
        s = cg_customSoundNames[i];
        len = strlen(s);
        if (!Q_strncmp(s, soundName, len)) {
            return ci->sounds[i];
        }
    }

    return 0;
}

static qboolean CG_ParseAnimationFile(const char *filename, clientInfo_t *ci)
{
    char *text_p, *prev;
    int len;
    int i;
    char *token;
    float fps;
    int skip;
    char *buffer;
    animation_t *animations;
    qboolean ret;

    ret = qfalse;

    len = FS_ReadFile(filename, (void **)&buffer);
    if (len <= 0) {
        return qfalse;
    }

    animations = ci->animations;

    text_p = buffer;
    skip = 0;

    ci->footsteps = FOOTSTEP_NORMAL;
    VectorClear(ci->headOffset);
    ci->gender = GENDER_MALE;

    while (1) {
        prev = text_p;
        token = COM_Parse(&text_p);
        if (!token) {
            break;
        }
        if (!Q_stricmp(token, "footsteps")) {
            token = COM_Parse(&text_p);
            if (!token) {
                break;
            }
            if (!Q_stricmp(token, "default") || !Q_stricmp(token, "normal")) {
                ci->footsteps = FOOTSTEP_NORMAL;
            } else if (!Q_stricmp(token, "boot")) {
                ci->footsteps = FOOTSTEP_BOOT;
            } else if (!Q_stricmp(token, "flesh")) {
                ci->footsteps = FOOTSTEP_FLESH;
            } else if (!Q_stricmp(token, "mech")) {
                ci->footsteps = FOOTSTEP_MECH;
            } else if (!Q_stricmp(token, "energy")) {
                ci->footsteps = FOOTSTEP_ENERGY;
            } else {
                Com_DPrintf("Bad footsteps parm in %s: %s\n", filename, token);
            }
            continue;
        } else if (!Q_stricmp(token, "headoffset")) {
            for (i = 0; i < 3; i++) {
                token = COM_Parse(&text_p);
                if (!token) {
                    break;
                }
                ci->headOffset[i] = atof(token);
            }
            continue;
        } else if (!Q_stricmp(token, "sex")) {
            token = COM_Parse(&text_p);
            if (!token) {
                break;
            }
            if (token[0] == 'f' || token[0] == 'F') {
                ci->gender = GENDER_FEMALE;
            } else if (token[0] == 'n' || token[0] == 'N') {
                ci->gender = GENDER_NEUTER;
            } else {
                ci->gender = GENDER_MALE;
            }
            continue;
        }

        if (token[0] >= '0' && token[0] <= '9') {
            text_p = prev;
            break;
        }
        Com_DPrintf("unknown token '%s' is %s\n", token, filename);
    }

    for (i = 0; i < MAX_ANIMATIONS; i++) {

        token = COM_Parse(&text_p);
        if (!token) {
            break;
        }
        animations[i].firstFrame = atoi(token);
        if (i == LEGS_WALKCR) {
            skip = animations[LEGS_WALKCR].firstFrame - animations[TORSO_GESTURE].firstFrame;
        }
        if (i >= LEGS_WALKCR) {
            animations[i].firstFrame -= skip;
        }

        token = COM_Parse(&text_p);
        if (!token) {
            break;
        }
        animations[i].numFrames = atoi(token);

        token = COM_Parse(&text_p);
        if (!token) {
            break;
        }
        animations[i].loopFrames = atoi(token);

        token = COM_Parse(&text_p);
        if (!token) {
            break;
        }
        fps = atof(token);
        if (fps == 0) {
            fps = 1;
        }
        animations[i].frameLerp = 1000 / fps;
        animations[i].initialLerp = 1000 / fps;
    }

    if (i != MAX_ANIMATIONS) {
        Com_DPrintf("Error parsing animation file: %s", filename);
    } else {
        ret = qtrue;
    }

    FS_FreeFile(buffer);
    return ret;
}

static qboolean CG_RegisterClientSkin(clientInfo_t *ci, const char *modelName, const char *skinName)
{
    char filename[MAX_QPATH];

    Com_sprintf(filename, sizeof(filename), "models/players/%s/lower_%s.skin", modelName, skinName);
    ci->legsSkin = RE_RegisterSkin(filename);

    Com_sprintf(filename, sizeof(filename), "models/players/%s/upper_%s.skin", modelName, skinName);
    ci->torsoSkin = RE_RegisterSkin(filename);

    Com_sprintf(filename, sizeof(filename), "models/players/%s/head_%s.skin", modelName, skinName);
    ci->headSkin = RE_RegisterSkin(filename);

    if (!ci->legsSkin || !ci->torsoSkin || !ci->headSkin) {
        return qfalse;
    }

    return qtrue;
}

static qboolean CG_RegisterClientModelname(clientInfo_t *ci, const char *modelName,
                                           const char *skinName, int lod)
{
    char zipName[MAX_QPATH];
    char filename[MAX_QPATH];
    qboolean ret;
    int i;
    const char *s;
    const char *name;

    ret = qfalse;

    Com_sprintf(zipName, sizeof(zipName), "models/players/%s/lod_%d.zip", modelName, lod);
    FS_LoadZipFile(zipName);

    Com_sprintf(filename, sizeof(filename), "models/players/%s/icon_%s", modelName, skinName);
    ci->modelIcon = RE_RegisterShaderNoMip(filename);
    if (!ci->modelIcon) {
        goto done;
    }

    Com_sprintf(filename, sizeof(filename), "models/players/%s/lower.md3", modelName);
    ci->legsModel = RE_RegisterModel(filename, lod);
    if (!ci->legsModel) {
        goto done;
    }

    Com_sprintf(filename, sizeof(filename), "models/players/%s/upper.md3", modelName);
    ci->torsoModel = RE_RegisterModel(filename, lod);
    if (!ci->torsoModel) {
        goto done;
    }

    Com_sprintf(filename, sizeof(filename), "models/players/%s/head.md3", modelName);
    ci->headModel = RE_RegisterModel(filename, lod);
    if (!ci->headModel) {
        goto done;
    }

    if (!CG_RegisterClientSkin(ci, modelName, skinName)) {
        goto done;
    }

    Com_sprintf(filename, sizeof(filename), "models/players/%s/animation.cfg", modelName);
    if (!CG_ParseAnimationFile(filename, ci)) {
        goto done;
    }

    for (i = 0; i < MAX_CUSTOM_SOUNDS; i++) {
        s = cg_customSoundNames[i];
        if (!g_8c17d7a0.loading && !g_8c17d7a0.maxclients && i != 12) {
            ci->sounds[i] = 0;
            continue;
        }
        ci->sounds[i] = fn_8c0507cc(va("sound/player/%s/%s.adp", modelName, s + 1));
        if (!ci->sounds[i]) {
            ci->sounds[i] = fn_8c0507cc(va("sound/player/%s/%s.adp", DEFAULT_MODEL, s + 1));
        }
    }

    if (!Q_stricmp(skinName, "default") || !Q_stricmp(skinName, "red") || !Q_stricmp(skinName, "blue")) {
        name = modelName;
    } else {
        name = skinName;
    }

    ci->lcdIcon = fn_8c053a68(va("ui/lcd/%s.lcd", name), 0);
    if (!ci->lcdIcon) {
        goto done;
    }

    if ((!g_8c17d7a0.loading && !g_8c17d7a0.maxclients) || g_8c17d7a0.gametype == GT_SINGLE_PLAYER) {
        ci->announceSound = fn_8c0507cc(va("sound/player/announce/%s.adp", name));
        ci->winsSound = fn_8c0507cc(va("sound/player/announce/%s_wins.adp", name));
    }

    ret = qtrue;

done:
    if (!ret) {
        Com_DPrintf("Failure loading %s/%s\n", modelName, skinName);
    }
    FS_UnloadZipFile(zipName);
    return ret;
}

static void CG_ColorFromString(const char *v, vec3_t color)
{
    int val;

    VectorClear(color);

    val = atoi(v);

    if (val < 1 || val > 7) {
        VectorSet(color, 1, 1, 1);
        return;
    }

    if (val & 1) {
        color[2] = 1.0f;
    }
    if (val & 2) {
        color[1] = 1.0f;
    }
    if (val & 4) {
        color[0] = 1.0f;
    }
}

static void CG_LoadClientInfo(clientInfo_t *ci)
{
    int i;
    int lod;
    int track;
    modelCache_t *cache;

    if (!g_8c17d7a0.loading) {
        track = fn_8c053fea();
        fn_8c053f16();
        fn_8c050b08();
    } else {
        track = 0;
    }

    if (g_8c17d7a0.maxclients == 1) {
        lod = 0;
    } else if (g_8c17d7a0.maxclients == 2 && g_8c2d136c == 1) {
        lod = 1;
    } else {
        lod = 2;
    }

    if (!CG_RegisterClientModelname(ci, ci->modelName, ci->skinName, lod)) {
        if (g_8c17d7a0.gametype >= GT_TEAM) {
            if (!CG_RegisterClientModelname(ci, DEFAULT_MODEL, ci->skinName, lod)) {
                ErrorDrop("DEFAULT_MODEL / skin (%s/%s) failed to register",
                          DEFAULT_MODEL, ci->skinName);
            }
        } else {
            if (!CG_RegisterClientModelname(ci, DEFAULT_MODEL, "default", lod)) {
                ErrorDrop("DEFAULT_MODEL (%s) failed to register", DEFAULT_MODEL);
            }
        }
    }

    ci->deferred = qfalse;

    cache = g_8c17d7a0.modelCache;
    for (i = 0; i < MAX_CLIENTS; i++, cache++) {
        if (cache->inUse) {
            continue;
        }
        strcpy(cache->modelName, ci->modelName);
        strcpy(cache->skinName, ci->skinName);
        VectorCopy(ci->headOffset, cache->headOffset);
        cache->footsteps = ci->footsteps;
        cache->gender = ci->gender;
        cache->modelIcon = ci->modelIcon;
        cache->lcdIcon = ci->lcdIcon;
        cache->legsModel = ci->legsModel;
        cache->legsSkin = ci->legsSkin;
        cache->torsoModel = ci->torsoModel;
        cache->torsoSkin = ci->torsoSkin;
        cache->headModel = ci->headModel;
        cache->headSkin = ci->headSkin;
        cache->announceSound = ci->announceSound;
        cache->winsSound = ci->winsSound;
        fn_8c055d78(cache->animations, ci->animations, sizeof(cache->animations));
        fn_8c055d78(cache->sounds, ci->sounds, sizeof(cache->sounds));
        cache->inUse = qtrue;
        break;
    }

    if (track) {
        fn_8c053e7c(track);
    }
}

static void CG_CopyClientInfoModel(clientInfo_t *from, clientInfo_t *to)
{
    VectorCopy(from->headOffset, to->headOffset);
    to->footsteps = from->footsteps;
    to->gender = from->gender;
    to->modelIcon = from->modelIcon;
    to->lcdIcon = from->lcdIcon;

    to->legsModel = from->legsModel;
    to->legsSkin = from->legsSkin;
    to->torsoModel = from->torsoModel;
    to->torsoSkin = from->torsoSkin;
    to->headModel = from->headModel;
    to->headSkin = from->headSkin;
    to->announceSound = from->announceSound;
    to->winsSound = from->winsSound;

    fn_8c055d78(to->animations, from->animations, sizeof(to->animations));
    fn_8c055d78(to->sounds, from->sounds, sizeof(to->sounds));
}

static void CG_CopyCachedModel(modelCache_t *from, clientInfo_t *to)
{
    VectorCopy(from->headOffset, to->headOffset);
    to->footsteps = from->footsteps;
    to->gender = from->gender;
    to->modelIcon = from->modelIcon;
    to->lcdIcon = from->lcdIcon;

    to->legsModel = from->legsModel;
    to->legsSkin = from->legsSkin;
    to->torsoModel = from->torsoModel;
    to->torsoSkin = from->torsoSkin;
    to->headModel = from->headModel;
    to->headSkin = from->headSkin;
    to->announceSound = from->announceSound;
    to->winsSound = from->winsSound;

    fn_8c055d78(to->animations, from->animations, sizeof(to->animations));
    fn_8c055d78(to->sounds, from->sounds, sizeof(to->sounds));
}

static qboolean CG_ScanForExistingClientInfo(clientInfo_t *ci)
{
    int i;
    modelCache_t *match;

    for (match = g_8c17d7a0.modelCache, i = 0; i < g_8c17d7a0.maxclients; i++, match++) {
        if (!match->inUse) {
            continue;
        }
        if (!Q_stricmp(ci->modelName, match->modelName)
            && !Q_stricmp(ci->skinName, match->skinName)) {
            ci->deferred = qfalse;

            CG_CopyCachedModel(match, ci);

            return qtrue;
        }
    }

    return qfalse;
}

static void CG_SetDeferredClientInfo(clientInfo_t *ci)
{
    int i;
    modelCache_t *match;

    if (g_8c17d7a0.gametype >= GT_TEAM) {
        for (match = g_8c17d7a0.modelCache, i = 0; i < g_8c17d7a0.maxclients; i++, match++) {
            if (!match->inUse || Q_stricmp(ci->skinName, match->skinName)) {
                continue;
            }
            ci->deferred = qtrue;
            CG_CopyCachedModel(match, ci);
            return;
        }

        CG_LoadClientInfo(ci);
        return;
    }

    for (match = g_8c17d7a0.modelCache, i = 0; i < g_8c17d7a0.maxclients; i++, match++) {
        if (!match->inUse) {
            continue;
        }

        ci->deferred = qtrue;
        CG_CopyCachedModel(match, ci);
        return;
    }

    Com_DPrintf("CG_SetDeferredClientInfo: no valid clients!\n");

    CG_LoadClientInfo(ci);
}

void CG_NewClientInfo(int clientNum)
{
    clientInfo_t *ci;
    clientInfo_t newInfo;
    const char *configstring;
    const char *v;
    char *slash;
    int i;
    cg_t *cg;

    ci = &g_8c17d7a0.clientinfo[clientNum];

    configstring = fn_8c040c34(clientNum + CS_PLAYERS);
    if (!configstring[0]) {
        memset(ci, 0, sizeof(*ci));
        return;
    }

    memset(&newInfo, 0, sizeof(newInfo));

    v = Info_ValueForKey(configstring, "n");
    fn_8c0af84c(v, sizeof(newInfo.name), 11, newInfo.name);

    v = Info_ValueForKey(configstring, "c1");
    CG_ColorFromString(v, newInfo.color);

    v = Info_ValueForKey(configstring, "skill");
    newInfo.botSkill = atoi(v);

    v = Info_ValueForKey(configstring, "hc");
    newInfo.handicap = atoi(v);

    v = Info_ValueForKey(configstring, "w");
    newInfo.wins = atoi(v);

    v = Info_ValueForKey(configstring, "l");
    newInfo.losses = atoi(v);

    v = Info_ValueForKey(configstring, "t");
    newInfo.team = atoi(v);

    v = Info_ValueForKey(configstring, "model");
    Q_strncpyz(newInfo.modelName, v, sizeof(newInfo.modelName));

    slash = strchr(newInfo.modelName, '/');
    if (!slash) {
        Q_strncpyz(newInfo.skinName, "default", sizeof(newInfo.skinName));
    } else {
        Q_strncpyz(newInfo.skinName, slash + 1, sizeof(newInfo.skinName));
        *slash = 0;
    }

    if (!CG_ScanForExistingClientInfo(&newInfo)) {
        if (!g_8c17d7a0.loading) {
            if (ci->infoValid &&
                (g_8c17d7a0.gametype < GT_TEAM || !Q_stricmp(newInfo.skinName, ci->skinName))) {
                newInfo.deferred = qtrue;
                CG_CopyClientInfoModel(ci, &newInfo);
            } else {
                CG_SetDeferredClientInfo(&newInfo);
            }
        } else {
            CG_LoadClientInfo(&newInfo);
        }
    }

    newInfo.infoValid = qtrue;
    *ci = newInfo;

    for (i = 0; i < MAX_GENTITIES; i++) {
        if (cg_entities[i].currentState.clientNum == clientNum
            && cg_entities[i].currentState.eType == ET_PLAYER) {
            CG_ResetPlayerEntity(&cg_entities[i]);
        }
    }

    for (i = 0; i < MAX_CLIENTS; i++) {
        cg = g_8c17d7a0.localCg[i];
        if (!cg) {
            continue;
        }
        if (cg->predictedPlayerEntity.currentState.clientNum == clientNum) {
            CG_ResetPlayerEntity(&cg->predictedPlayerEntity);
        }
    }
}

static void CG_SetLerpFrameAnimation(clientInfo_t *ci, lerpFrame_t *lf, int newAnimation)
{
    animation_t *anim;

    lf->animationNumber = newAnimation;
    newAnimation &= ~ANIM_TOGGLEBIT;

    if (newAnimation < 0 || newAnimation >= MAX_ANIMATIONS) {
        ErrorDrop("Bad animation number: %i", newAnimation);
    }

    anim = &ci->animations[newAnimation];

    lf->animation = anim;
    lf->animationTime = lf->frameTime + anim->initialLerp;
}

static void CG_RunLerpFrame(clientInfo_t *ci, lerpFrame_t *lf, int newAnimation, float speedScale)
{
    int f;
    animation_t *anim;

    if (newAnimation != lf->animationNumber || !lf->animation) {
        CG_SetLerpFrameAnimation(ci, lf, newAnimation);
    }

    if (g_client->time >= lf->frameTime) {
        lf->oldFrame = lf->frame;
        lf->oldFrameTime = lf->frameTime;

        anim = lf->animation;
        if (!anim->frameLerp) {
            return;
        }
        if (g_client->time < lf->animationTime) {
            lf->frameTime = lf->animationTime;
        } else {
            lf->frameTime = lf->oldFrameTime + anim->frameLerp;
        }
        f = (lf->frameTime - lf->animationTime) / anim->frameLerp;
        f *= speedScale;
        if (f >= anim->numFrames) {
            f -= anim->numFrames;
            if (anim->loopFrames) {
                f %= anim->loopFrames;
                f += anim->numFrames - anim->loopFrames;
            } else {
                f = anim->numFrames - 1;
                lf->frameTime = g_client->time;
            }
        }
        lf->frame = anim->firstFrame + f;
        if (g_client->time > lf->frameTime) {
            lf->frameTime = g_client->time;
        }
    }

    if (lf->frameTime > g_client->time + 200) {
        lf->frameTime = g_client->time;
    }

    if (lf->oldFrameTime > g_client->time) {
        lf->oldFrameTime = g_client->time;
    }
    if (lf->frameTime == lf->oldFrameTime) {
        lf->backlerp = 0;
    } else {
        lf->backlerp = 1.0 - (float)(g_client->time - lf->oldFrameTime) / (lf->frameTime - lf->oldFrameTime);
    }
}

static void CG_ClearLerpFrame(clientInfo_t *ci, lerpFrame_t *lf, int animationNumber, int time)
{
    lf->frameTime = lf->oldFrameTime = time;
    CG_SetLerpFrameAnimation(ci, lf, animationNumber);
    lf->oldFrame = lf->frame = lf->animation->firstFrame;
}

static void CG_PlayerAnimation(centity_t *cent, int *legsOld, int *legs, float *legsBackLerp,
                               int *torsoOld, int *torso, float *torsoBackLerp)
{
    clientInfo_t *ci;
    int clientNum;
    float speedScale;

    clientNum = cent->currentState.clientNum;

    if (cent->currentState.powerups & (1 << PW_HASTE)) {
        speedScale = 1.5;
    } else {
        speedScale = 1;
    }

    ci = &g_8c17d7a0.clientinfo[clientNum];

    if (cent->pe.legs.yawing && (cent->currentState.legsAnim & ~ANIM_TOGGLEBIT) == LEGS_IDLE) {
        CG_RunLerpFrame(ci, &cent->pe.legs, LEGS_TURN, speedScale);
    } else {
        CG_RunLerpFrame(ci, &cent->pe.legs, cent->currentState.legsAnim, speedScale);
    }

    *legsOld = cent->pe.legs.oldFrame;
    *legs = cent->pe.legs.frame;
    *legsBackLerp = cent->pe.legs.backlerp;

    CG_RunLerpFrame(ci, &cent->pe.torso, cent->currentState.torsoAnim, speedScale);

    *torsoOld = cent->pe.torso.oldFrame;
    *torso = cent->pe.torso.frame;
    *torsoBackLerp = cent->pe.torso.backlerp;
}

static void CG_SwingAngles(float destination, float swingTolerance, float clampTolerance,
                           float speed, float *angle, qboolean *swinging)
{
    float swing;
    float move;
    float scale;

    if (!*swinging) {
        swing = AngleSubtract(*angle, destination);
        if (swing > swingTolerance || swing < -swingTolerance) {
            *swinging = qtrue;
        }
    }

    if (!*swinging) {
        return;
    }

    swing = AngleSubtract(destination, *angle);
    scale = fabs(swing);
    if (scale < swingTolerance * 0.5) {
        scale = 0.5;
    } else if (scale < swingTolerance) {
        scale = 1.0;
    } else {
        scale = 2.0;
    }

    if (swing >= 0) {
        move = g_client->frametime * scale * speed;
        if (move >= swing) {
            move = swing;
            *swinging = qfalse;
        }
        *angle = AngleMod(*angle + move);
    } else if (swing < 0) {
        move = g_client->frametime * scale * -speed;
        if (move <= swing) {
            move = swing;
            *swinging = qfalse;
        }
        *angle = AngleMod(*angle + move);
    }

    swing = AngleSubtract(destination, *angle);
    if (swing > clampTolerance) {
        *angle = AngleMod(destination - (clampTolerance - 1));
    } else if (swing < -clampTolerance) {
        *angle = AngleMod(destination + (clampTolerance - 1));
    }
}

static void CG_AddPainTwitch(centity_t *cent, vec3_t torsoAngles)
{
    int t;
    float f;

    t = g_client->time - cent->pe.painTime;
    if (t >= PAIN_TWITCH_TIME) {
        return;
    }

    f = 1.0 - (float)t / PAIN_TWITCH_TIME;

    if (cent->pe.painDirection) {
        torsoAngles[ROLL] += 20 * f;
    } else {
        torsoAngles[ROLL] -= 20 * f;
    }
}

static void CG_PlayerAngles(centity_t *cent, vec3_t legs[3], vec3_t torso[3], vec3_t head[3])
{
    vec3_t legsAngles, torsoAngles, headAngles;
    float dest;
    static int movementOffsets[8] = { 0, 22, 45, -22, 0, 22, -45, -22 };
    vec3_t velocity;
    float speed;
    int dir;

    VectorCopy(cent->lerpAngles, headAngles);
    headAngles[YAW] = AngleMod(headAngles[YAW]);
    VectorClear(legsAngles);
    VectorClear(torsoAngles);

    if ((cent->currentState.legsAnim & ~ANIM_TOGGLEBIT) != LEGS_IDLE
        || (cent->currentState.torsoAnim & ~ANIM_TOGGLEBIT) != TORSO_STAND) {
        cent->pe.torso.yawing = qtrue;
        cent->pe.torso.pitching = qtrue;
        cent->pe.legs.yawing = qtrue;
    }

    if (cent->currentState.eFlags & EF_DEAD) {
        dir = 0;
    } else {
        dir = cent->currentState.angles2[YAW];
        if (dir < 0 || dir > 7) {
            ErrorDrop("Bad player movement angle");
        }
    }
    legsAngles[YAW] = headAngles[YAW] + movementOffsets[dir];
    torsoAngles[YAW] = headAngles[YAW] + 0.25 * movementOffsets[dir];

    CG_SwingAngles(torsoAngles[YAW], 25, 90, 0.3, &cent->pe.torso.yawAngle, &cent->pe.torso.yawing);
    CG_SwingAngles(legsAngles[YAW], 40, 90, 0.3, &cent->pe.legs.yawAngle, &cent->pe.legs.yawing);

    torsoAngles[YAW] = cent->pe.torso.yawAngle;
    legsAngles[YAW] = cent->pe.legs.yawAngle;

    if (headAngles[PITCH] > 180) {
        dest = (-360 + headAngles[PITCH]) * 0.75;
    } else {
        dest = headAngles[PITCH] * 0.75;
    }
    CG_SwingAngles(dest, 15, 30, 0.1, &cent->pe.torso.pitchAngle, &cent->pe.torso.pitching);
    torsoAngles[PITCH] = cent->pe.torso.pitchAngle;

    VectorCopy(cent->currentState.pos.trDelta, velocity);
    speed = VectorNormalize(velocity);
    if (speed) {
        vec3_t axis[3];
        float side;

        speed *= 0.05;

        AnglesToAxis(legsAngles, axis);
        side = speed * DotProduct(velocity, axis[1]);
        legsAngles[ROLL] -= side;

        side = speed * DotProduct(velocity, axis[0]);
        legsAngles[PITCH] += side;
    }

    CG_AddPainTwitch(cent, torsoAngles);

    AnglesSubtract(headAngles, torsoAngles, headAngles);
    AnglesSubtract(torsoAngles, legsAngles, torsoAngles);
    AnglesToAxis(legsAngles, legs);
    AnglesToAxis(torsoAngles, torso);
    AnglesToAxis(headAngles, head);
}

static void CG_HasteTrail(centity_t *cent)
{
    localEntity_t *smoke;
    vec3_t origin;
    int anim;

    if (cent->trailTime > g_client->time) {
        return;
    }
    anim = cent->pe.legs.animationNumber & ~ANIM_TOGGLEBIT;
    if (anim != LEGS_RUN && anim != LEGS_BACK) {
        return;
    }

    cent->trailTime += 100;
    if (cent->trailTime < g_client->time) {
        cent->trailTime = g_client->time;
    }

    VectorCopy(cent->lerpOrigin, origin);
    origin[2] -= 16;

    smoke = CG_SmokePuff(origin, vec3_origin,
                         8,
                         1, 1, 1, 1,
                         500,
                         g_client->time,
                         0,
                         g_8c17d7a0.hastePuffShader);

    smoke->leType = LE_SCALE_FADE;
}

static void CG_TrailItem(centity_t *cent, qhandle_t hModel)
{
    refEntity_t ent;
    vec3_t angles;
    vec3_t axis[3];

    VectorCopy(cent->lerpAngles, angles);
    angles[PITCH] = 0;
    angles[ROLL] = 0;
    AnglesToAxis(angles, axis);

    memset(&ent, 0, sizeof(ent));
    VectorMA(cent->lerpOrigin, -24, axis[0], ent.origin);
    ent.origin[2] += 20;
    VectorScale(g_client->autoAxis[0], 0.75, ent.axis[0]);
    VectorScale(g_client->autoAxis[1], 0.75, ent.axis[1]);
    VectorScale(g_client->autoAxis[2], 0.75, ent.axis[2]);

    ent.hModel = hModel;
    RE_AddRefEntityToScene(&ent);
}

static void CG_PlayerPowerups(centity_t *cent)
{
    int powerups;

    powerups = cent->currentState.powerups;
    if (!powerups) {
        return;
    }

    if (powerups & (1 << PW_QUAD)) {
        RE_AddDynamicLightToScene(cent->lerpOrigin, 200 + (rand() & 31), 0.2, 0.2, 1);
    }

    if (powerups & (1 << PW_FLIGHT)) {
        fn_8c050b80(cent->currentState.number, cent->lerpOrigin, g_8c17d7a0.flightSound);
    }

    if (powerups & (1 << PW_REDFLAG)) {
        CG_TrailItem(cent, g_8c17d7a0.redFlagModel);
        RE_AddDynamicLightToScene(cent->lerpOrigin, 200 + (rand() & 31), 1, 0.2, 0.2);
    }

    if (powerups & (1 << PW_BLUEFLAG)) {
        CG_TrailItem(cent, g_8c17d7a0.blueFlagModel);
        RE_AddDynamicLightToScene(cent->lerpOrigin, 200 + (rand() & 31), 0.2, 0.2, 1);
    }

    if (powerups & (1 << PW_HASTE)) {
        CG_HasteTrail(cent);
    }
}

static void CG_PlayerFloatSprite(centity_t *cent, qhandle_t shader)
{
    int rf;
    refEntity_t ent;

    if (cent->currentState.number == g_client->snap->ps.clientNum) {
        if (g_client->renderingThirdPerson) {
            return;
        }
        rf = RF_THIRD_PERSON;
    } else {
        rf = 0;
    }

    memset(&ent, 0, sizeof(ent));
    VectorCopy(cent->lerpOrigin, ent.origin);
    ent.origin[2] += 48;
    ent.reType = RT_SPRITE;
    ent.customShader = shader;
    ent.radius = 10;
    ent.renderfx = rf;
    ent.shaderRGBA[0] = 255;
    ent.shaderRGBA[1] = 255;
    ent.shaderRGBA[2] = 255;
    ent.shaderRGBA[3] = 255;
    RE_AddRefEntityToScene(&ent);
}

static void CG_PlayerSprites(centity_t *cent)
{
    if (cent->currentState.eFlags & EF_CONNECTION) {
        CG_PlayerFloatSprite(cent, g_8c17d7a0.connectionShader);
        return;
    }

    if ((cent->currentState.eFlags & EF_TALK) && !g_8c2334ac) {
        CG_PlayerFloatSprite(cent, g_8c17d7a0.balloonShader);
        return;
    }

    if (cent->currentState.eFlags & EF_AWARD_IMPRESSIVE) {
        CG_PlayerFloatSprite(cent, g_8c17d7a0.medalImpressive);
        return;
    }

    if (cent->currentState.eFlags & EF_AWARD_EXCELLENT) {
        CG_PlayerFloatSprite(cent, g_8c17d7a0.medalExcellent);
        return;
    }

    if (cent->currentState.eFlags & EF_AWARD_GAUNTLET) {
        CG_PlayerFloatSprite(cent, g_8c17d7a0.medalGauntlet);
        return;
    }

    if (g_8c17d7a0.gametype >= GT_TEAM && !(cent->currentState.eFlags & EF_DEAD) &&
        g_client->snap->ps.persistant[PERS_TEAM] == g_8c17d7a0.clientinfo[cent->currentState.clientNum].team) {
        CG_PlayerFloatSprite(cent, g_8c17d7a0.friendShader);
        return;
    }
}

static qboolean CG_PlayerShadow(centity_t *cent, float *shadowPlane)
{
    vec3_t end;
    trace_t trace;
    float alpha;

    *shadowPlane = 0;

    if (g_8c228d4c == 0) {
        return qfalse;
    }

    if (cent->currentState.powerups & (1 << PW_INVIS)) {
        return qfalse;
    }

    VectorCopy(cent->lerpOrigin, end);
    end[2] -= SHADOW_DISTANCE;

    CM_BoxTrace(&trace, cent->lerpOrigin, end, NULL, NULL, 0, MASK_PLAYERSOLID);

    if (trace.fraction == 1.0) {
        return qfalse;
    }

    *shadowPlane = trace.endpos[2] + 1;

    alpha = 1.0 - trace.fraction;

    CG_ImpactMark(g_8c17d7a0.shadowMarkShader, trace.endpos, trace.plane.normal,
                  cent->pe.legs.yawAngle, alpha, alpha, alpha, 1, qfalse, 24, qtrue);

    return qtrue;
}

static void CG_PlayerSplash(centity_t *cent)
{
    vec3_t start, end;
    trace_t trace;
    int contents;
    polyVert_t verts[4];

    if (!g_8c228d4c) {
        return;
    }

    VectorCopy(cent->lerpOrigin, end);
    end[2] -= 24;

    contents = CM_PointContents(end, 0);
    if (!(contents & (CONTENTS_WATER | CONTENTS_SLIME | CONTENTS_LAVA))) {
        return;
    }

    VectorCopy(cent->lerpOrigin, start);
    start[2] += 32;

    contents = CM_PointContents(start, 0);
    if (contents & (CONTENTS_SOLID | CONTENTS_WATER | CONTENTS_SLIME | CONTENTS_LAVA)) {
        return;
    }

    CM_BoxTrace(&trace, start, end, NULL, NULL, 0, (CONTENTS_WATER | CONTENTS_SLIME | CONTENTS_LAVA));

    if (trace.fraction == 1.0) {
        return;
    }

    VectorCopy(trace.endpos, verts[0].xyz);
    verts[0].xyz[0] -= 32;
    verts[0].xyz[1] -= 32;
    verts[0].st[0] = 0;
    verts[0].st[1] = 0;
    verts[0].modulate[0] = 255;
    verts[0].modulate[1] = 255;
    verts[0].modulate[2] = 255;
    verts[0].modulate[3] = 255;

    VectorCopy(trace.endpos, verts[1].xyz);
    verts[1].xyz[0] -= 32;
    verts[1].xyz[1] += 32;
    verts[1].st[0] = 0;
    verts[1].st[1] = 1;
    verts[1].modulate[0] = 255;
    verts[1].modulate[1] = 255;
    verts[1].modulate[2] = 255;
    verts[1].modulate[3] = 255;

    VectorCopy(trace.endpos, verts[2].xyz);
    verts[2].xyz[0] += 32;
    verts[2].xyz[1] += 32;
    verts[2].st[0] = 1;
    verts[2].st[1] = 1;
    verts[2].modulate[0] = 255;
    verts[2].modulate[1] = 255;
    verts[2].modulate[2] = 255;
    verts[2].modulate[3] = 255;

    VectorCopy(trace.endpos, verts[3].xyz);
    verts[3].xyz[0] += 32;
    verts[3].xyz[1] -= 32;
    verts[3].st[0] = 1;
    verts[3].st[1] = 0;
    verts[3].modulate[0] = 255;
    verts[3].modulate[1] = 255;
    verts[3].modulate[2] = 255;
    verts[3].modulate[3] = 255;

    RE_AddPolyToScene(g_8c17d7a0.wakeMarkShader, 4, verts);
}

void CG_AddRefEntityWithPowerups(refEntity_t *ent, int powerups, int team)
{

    if (powerups & (1 << PW_INVIS)) {
        ent->customShader = g_8c17d7a0.invisShader;
        RE_AddRefEntityToScene(ent);
    } else {
        RE_AddRefEntityToScene(ent);

        if (powerups & (1 << PW_QUAD))
        {
            if (team == TEAM_RED)
                ent->customShader = g_8c17d7a0.redQuadShader;
            else
                ent->customShader = g_8c17d7a0.quadShader;
            RE_AddRefEntityToScene(ent);
        }
        if (powerups & (1 << PW_REGEN)) {
            if (((g_client->time / 100) % 10) == 1) {
                ent->customShader = g_8c17d7a0.regenShader;
                RE_AddRefEntityToScene(ent);
            }
        }
        if (powerups & (1 << PW_BATTLESUIT)) {
            ent->customShader = g_8c17d7a0.battleSuitShader;
            RE_AddRefEntityToScene(ent);
        }
    }
}

void CG_Player(centity_t *cent)
{
    clientInfo_t *ci;
    refEntity_t legs;
    refEntity_t torso;
    refEntity_t head;
    int clientNum;
    int renderfx;
    qboolean shadow;
    float shadowPlane;

    clientNum = cent->currentState.clientNum;
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        ErrorDrop("Bad clientNum on player entity");
    }
    ci = &g_8c17d7a0.clientinfo[clientNum];

    if (!ci->infoValid) {
        return;
    }

    memset(&legs, 0, sizeof(legs));
    memset(&torso, 0, sizeof(torso));
    memset(&head, 0, sizeof(head));

    CG_PlayerAngles(cent, legs.axis, torso.axis, head.axis);

    CG_PlayerAnimation(cent, &legs.oldframe, &legs.frame, &legs.backlerp,
                       &torso.oldframe, &torso.frame, &torso.backlerp);

    CG_PlayerPowerups(cent);

    CG_PlayerSprites(cent);

    shadow = CG_PlayerShadow(cent, &shadowPlane);

    CG_PlayerSplash(cent);

    renderfx = 0;
    if (cent->currentState.number == g_client->snap->ps.clientNum && !g_client->renderingThirdPerson) {
        renderfx = RF_THIRD_PERSON;
    }
    renderfx |= RF_LIGHTING_ORIGIN;

    legs.hModel = ci->legsModel;
    legs.customSkin = ci->legsSkin;

    VectorCopy(cent->lerpOrigin, legs.origin);

    VectorCopy(cent->lerpOrigin, legs.lightingOrigin);
    legs.shadowPlane = shadowPlane;
    legs.renderfx = renderfx;
    VectorCopy(legs.origin, legs.oldorigin);

    CG_AddRefEntityWithPowerups(&legs, cent->currentState.powerups, ci->team);

    if (!legs.hModel) {
        return;
    }

    torso.hModel = ci->torsoModel;
    if (!torso.hModel) {
        return;
    }

    torso.customSkin = ci->torsoSkin;

    VectorCopy(cent->lerpOrigin, torso.lightingOrigin);

    CG_PositionRotatedEntityOnTag(&torso, &legs, ci->legsModel, "tag_torso");

    torso.shadowPlane = shadowPlane;
    torso.renderfx = renderfx;

    CG_AddRefEntityWithPowerups(&torso, cent->currentState.powerups, ci->team);

    head.hModel = ci->headModel;
    if (!head.hModel) {
        return;
    }
    head.customSkin = ci->headSkin;

    VectorCopy(cent->lerpOrigin, head.lightingOrigin);

    CG_PositionRotatedEntityOnTag(&head, &torso, ci->torsoModel, "tag_head");

    head.shadowPlane = shadowPlane;
    head.renderfx = renderfx;

    CG_AddRefEntityWithPowerups(&head, cent->currentState.powerups, ci->team);

    CG_AddPlayerWeapon(&torso, NULL, cent);
}

void CG_ResetPlayerEntity(centity_t *cent)
{
    int time;
    int clientNum;

    if (g_client) {
        time = g_client->time;
    } else {
        time = 0;
    }

    cent->errorTime = -99999;
    cent->extrapolated = qfalse;

    clientNum = cent->currentState.clientNum;
    CG_ClearLerpFrame(&g_8c17d7a0.clientinfo[clientNum], &cent->pe.legs, cent->currentState.legsAnim, time);
    CG_ClearLerpFrame(&g_8c17d7a0.clientinfo[clientNum], &cent->pe.torso, cent->currentState.torsoAnim, time);

    BG_EvaluateTrajectory(&cent->currentState.pos, time, cent->lerpOrigin);
    BG_EvaluateTrajectory(&cent->currentState.apos, time, cent->lerpAngles);

    VectorCopy(cent->lerpOrigin, cent->rawOrigin);
    VectorCopy(cent->lerpAngles, cent->rawAngles);

    memset(&cent->pe.legs, 0, sizeof(cent->pe.legs));
    cent->pe.legs.yawAngle = cent->rawAngles[YAW];
    cent->pe.legs.yawing = qfalse;
    cent->pe.legs.pitchAngle = 0;
    cent->pe.legs.pitching = qfalse;

    memset(&cent->pe.torso, 0, sizeof(cent->pe.legs));
    cent->pe.torso.yawAngle = cent->rawAngles[YAW];
    cent->pe.torso.yawing = qfalse;
    cent->pe.torso.pitchAngle = cent->rawAngles[PITCH];
    cent->pe.torso.pitching = qfalse;
}
