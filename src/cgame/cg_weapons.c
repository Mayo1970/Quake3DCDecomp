/* cg_weapons.c; the 1.17 weapon effects with the DC split-screen weapon commands moved to the end. */
#ifdef __GNUC__
/* Host build only: DC library prototypes, such as sin's, differ from GCC's built-ins. */
#pragma GCC diagnostic ignored "-Wbuiltin-declaration-mismatch"
#endif
#define NULL ((void *)0)
#define qfalse 0
#define qtrue 1
#define PITCH 0
#define YAW 1
#define ROLL 2
#define M_PI 3.14159265358979323846
#define CONTENTS_WATER 32
#define TR_LINEAR 2
#define TR_GRAVITY 5
#define LE_FRAGMENT 3
#define LEF_TUMBLE 2
#define LEBS_BRASS 2
#define LEMT_NONE 0
#define VectorCopy(a, b) ((b)[0] = (a)[0], (b)[1] = (a)[1], (b)[2] = (a)[2])
#define VectorAdd(a, b, c) ((c)[0] = (a)[0] + (b)[0], (c)[1] = (a)[1] + (b)[1], (c)[2] = (a)[2] + (b)[2])
#define VectorSubtract(a, b, c) ((c)[0] = (a)[0] - (b)[0], (c)[1] = (a)[1] - (b)[1], (c)[2] = (a)[2] - (b)[2])
#define VectorScale(v, s, o) {vec_t _s = (s); (o)[0] = (v)[0] * _s; (o)[1] = (v)[1] * _s; (o)[2] = (v)[2] * _s;}
#define VectorMA(v, s, b, o) {vec_t _s = (s); (o)[0] = (v)[0] + (b)[0] * _s; (o)[1] = (v)[1] + (b)[1] * _s; (o)[2] = (v)[2] + (b)[2] * _s;}
#define VectorClear(a) ((a)[0] = (a)[1] = (a)[2] = 0)
#define DotProduct(x, y) ((x)[0] * (y)[0] + (x)[1] * (y)[1] + (x)[2] * (y)[2])
#define random() (1.0f * rand() / 32767)
#define crandom() (2.0f * random() - 1)
#define BRASS_TIME 1250
#define RAIL_TRAIL_TIME 400
#define LE_FADE_RGB 6
#define LE_SCALE_FADE 7
#define RT_RAIL_CORE 4
#define RT_RAIL_RINGS 5
#define RT_LIGHTNING 6
#define TR_STATIONARY 0
#define CONTENTS_LAVA 8
#define CONTENTS_SLIME 16
#define MASK_SHOT 0x6000001
#define SURF_NOIMPACT 16
#define ET_PLAYER 1
#define DEFAULT_SHOTGUN_COUNT 11
#define DEFAULT_SHOTGUN_SPREAD 700
#define ANIM_TOGGLEBIT 128
#define LEGS_WALKCR 13
#define LEGS_IDLECR 23
#define CROUCH_VIEWHEIGHT 12
#define DEFAULT_VIEWHEIGHT 26
#define PMF_FOLLOW 4096
#define IT_WEAPON 1
#define IT_AMMO 2
#define WP_GAUNTLET 1
#define WP_MACHINEGUN 2
#define WP_SHOTGUN 3
#define WP_GRENADE_LAUNCHER 4
#define WP_ROCKET_LAUNCHER 5
#define WP_LIGHTNING 6
#define WP_RAILGUN 7
#define WP_PLASMAGUN 8
#define WP_BFG 9
#define WP_GRAPPLING_HOOK 10
#define WP_NUM_WEAPONS 11
#define TORSO_ATTACK 7
#define TORSO_ATTACK2 8
#define TORSO_DROP 9
#define LAND_DEFLECT_TIME 150
#define LAND_RETURN_TIME 300
#define DEFAULT_VIEWHEIGHT 26
#define LIGHTNING_RANGE 768
#define EF_FIRING 256
#define PW_QUAD 1
#define PW_BATTLESUIT 2
#define PW_INVIS 4
#define STAT_WEAPONS 2
#define CHAN_WEAPON 2
#define CHAN_ITEM 4
#define WP_NONE 0
#define ENTITYNUM_WORLD 1022
#define CHAN_AUTO 0
#define WEAPON_FIRING 3
#define MUZZLE_FLASH_TIME 20
#define PERS_TEAM 3
#define TEAM_SPECTATOR 3
#define PM_INTERMISSION 5
#define RF_MINLIGHT 1
#define RF_FIRST_PERSON 4
#define RF_DEPTHHACK 8
#define MAKERGB(v, r, g, b) v[0] = r; v[1] = g; v[2] = b

typedef int qboolean;
typedef int qhandle_t;
typedef int sfxHandle_t;
typedef unsigned char byte;
typedef float vec_t;
typedef vec_t vec3_t[3];

typedef struct {
    int trType;
    int trTime;
    int trDuration;
    vec3_t trBase;
    vec3_t trDelta;
} trajectory_t;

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
    vec3_t origin;
    vec3_t axis[3];
} orientation_t;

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
    char pad0[28];
    float value;
    int integer;
} cvar_t;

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

typedef struct {
    int firstFrame;
    int numFrames;
    int loopFrames;
    int frameLerp;
    int initialLerp;
} animation_t;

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
    void *animation;
    int animationTime;
} lerpFrame_t;

typedef struct {
    lerpFrame_t legs, torso;
    int painTime;
    int painDirection;
    int lightningFiring;
    vec3_t railgunImpact;
    qboolean railgunFlash;
    float barrelAngle;
    int barrelTime;
    qboolean barrelSpinning;
} playerEntity_t;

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

typedef struct localEntity_s {
    struct localEntity_s *prev, *next;
    int leType;
    int leFlags;
    int startTime;
    int endTime;
    float lifeRate;
    trajectory_t pos;
    trajectory_t angles;
    float bounceFactor;
    float color[4];
    float radius;
    float light;
    vec3_t lightColor;
    int leMarkType;
    int leBounceSoundType;
    refEntity_t refEntity;
} localEntity_t;

typedef struct {
    char pad0[76];
    vec3_t color;
    char pad1[308 - 88];
    animation_t animations[25];
    char pad2[868 - 808];
} clientInfo_t;

typedef struct {
    int commandTime;
    int pm_type;
    int bobCycle;
    int pm_flags;
    int pm_time;
    vec3_t origin;
    vec3_t velocity;
    int weaponTime;
    char pad0[104 - 48];
    int eFlags;
    char pad1[140 - 108];
    int clientNum;
    int weapon;
    int weaponstate;
    vec3_t viewangles;
    int viewheight;
    char pad2[184 - 168];
    int stats[16];
    int persistant[16];
    int powerups[16];
    int ammo[16];
    int pad3;
} playerState_t;

typedef struct {
    int snapFlags;
    int ping;
    int serverTime;
    byte areamask[32];
    playerState_t ps;
} snapshot_t;

typedef struct {
    char pad0[24];
    cvar_t *cv24;
    char pad0a[48 - 28];
    snapshot_t *snap;
    char pad0b[0x19c30 - 52];
    int time;
    char pad0c[0x19c44 - 0x19c34];
    qboolean renderingThirdPerson;
    char pad0d[0x19c4c - 0x19c48];
    playerState_t predictedPlayerState;
    centity_t predictedPlayerEntity;
    char pad1[0x1a0c4 - 0x19e08 - sizeof(centity_t)];
    float landChange;
    int landTime;
    int weaponSelect;
    char pad2[0x1a148 - 0x1a0d0];
    vec3_t vieworg;
    vec3_t viewaxis[3];
    char pad3[0x1a2a0 - 0x1a178];
    vec3_t refdefViewAngles;
    char pad4[0x1a764 - 0x1a2ac];
    int itemPickupTime;
    int pad4b;
    int weaponSelectTime;
    char pad5[0x1a7c8 - 0x1a770];
    float bobfracsin;
    int bobcycle;
    float xyspeed;
} cg_t;

typedef struct {
    char pad0[0x1984];
    clientInfo_t clientinfo[4];
    char pad1[0x32fc - 0x1984 - 4 * 868];
    qhandle_t machinegunBrassModel;
    qhandle_t shotgunBrassModel;
    qhandle_t railRingsShader;
    qhandle_t railCoreShader;
    qhandle_t lightningShader;
    char pad2[0x331c - 0x3310];
    qhandle_t selectShader;
    char pad2b[0x3324 - 0x3320];
    qhandle_t tracerShader;
    char pad2c[0x3350 - 0x3328];
    qhandle_t noammoShader;
    qhandle_t smokePuffShader;
    char pad3[0x3374 - 0x3358];
    qhandle_t bulletMarkShader;
    qhandle_t burnMarkShader;
    qhandle_t holeMarkShader;
    qhandle_t energyMarkShader;
    char pad3b[0x338c - 0x3384];
    qhandle_t quadWeaponShader;
    qhandle_t invisShader;
    char pad4[0x339c - 0x3394];
    qhandle_t battleWeaponShader;
    char pad5[0x33a4 - 0x33a0];
    qhandle_t bulletFlashModel;
    qhandle_t ringFlashModel;
    qhandle_t dishFlashModel;
    qhandle_t lightningExplosionModel;
    qhandle_t railExplosionShader;
    qhandle_t plasmaExplosionShader;
    qhandle_t bulletExplosionShader;
    qhandle_t rocketExplosionShader;
    qhandle_t grenadeExplosionShader;
    qhandle_t bfgExplosionShader;
    char pad6[0x341c - 0x33cc];
    sfxHandle_t quadSound;
    sfxHandle_t tracerSound;
    char pad6b[0x3468 - 0x3424];
    sfxHandle_t sfx_lghit1;
    sfxHandle_t sfx_lghit2;
    sfxHandle_t sfx_lghit3;
    sfxHandle_t sfx_ric1;
    sfxHandle_t sfx_ric2;
    sfxHandle_t sfx_ric3;
    sfxHandle_t sfx_rockexp;
    sfxHandle_t sfx_plasmaexp;
} cgs_t;

typedef struct weaponInfo_s {
    qboolean registered;
    gitem_t *item;
    qhandle_t handsModel;
    qhandle_t weaponModel;
    qhandle_t barrelModel;
    qhandle_t flashModel;
    vec3_t weaponMidpoint;
    float flashDlight;
    vec3_t flashDlightColor;
    sfxHandle_t flashSound[4];
    qhandle_t weaponIcon;
    qhandle_t ammoIcon;
    qhandle_t ammoModel;
    qhandle_t missileModel;
    sfxHandle_t missileSound;
    void (*missileTrailFunc)(centity_t *, const struct weaponInfo_s *);
    float missileDlight;
    vec3_t missileDlightColor;
    int missileRenderfx;
    void (*ejectBrassFunc)(centity_t *);
    float trailRadius;
    float wiTrailTime;
    sfxHandle_t readySound;
    sfxHandle_t firingSound;
} weaponInfo_t;

extern cg_t *g_client;
extern cgs_t g_8c17d7a0;
extern centity_t cg_entities[];
extern weaponInfo_t g_8c226ce8[];
extern gitem_t bg_itemlist[];
extern int g_8c228d54;
extern int g_8c2d136c;
extern vec3_t vec3_origin;
extern char g_8c10d6e0[];
extern vec3_t axisDefault[3];
extern cg_t *g_8c180a54[];
extern int g_8c228d60;

int rand(void);
typedef struct {
    vec3_t xyz;
    float st[2];
    byte modulate[4];
} polyVert_t;
int CM_PointContents(const vec3_t p, int model);
void CM_BoxTrace(trace_t *results, const vec3_t start, const vec3_t end,
                 vec3_t mins, vec3_t maxs, int model, int brushmask);
vec_t VectorNormalize2(const vec3_t v, vec3_t out);
void PerpendicularVector(vec3_t dst, const vec3_t src);
void CrossProduct(const vec3_t v1, const vec3_t v2, vec3_t cross);
void RE_AddPolyToScene(qhandle_t hShader, int numVerts, const polyVert_t *verts);
void *memset(void *s, int c, unsigned int n);
char *strcat(char *d, const char *s);
#define strcpy _builtin_strcpy
char *_builtin_strcpy(char *d, const char *s);
float sin(float x);
void ErrorDrop(const char *fmt, ...);
localEntity_t *CG_AllocLocalEntity(void);
void AnglesToAxis(const vec3_t angles, vec3_t axis[3]);
int CG_PointContents(const vec3_t point, int passEntityNum);
void CG_Trace(trace_t *result, const vec3_t start, const vec3_t mins, const vec3_t maxs, const vec3_t end, int skipNumber, int mask);
void AxisCopy(vec3_t in[3], vec3_t out[3]);
void AxisClear(vec3_t axis[3]);
void AngleVectors(const vec3_t angles, vec3_t forward, vec3_t right, vec3_t up);
vec_t VectorNormalize(vec3_t v);
vec_t Distance(const vec3_t p1, const vec3_t p2);
float AngleMod(float a);
void BG_EvaluateTrajectory(const trajectory_t *tr, int atTime, vec3_t result);
void CG_BubbleTrail(vec3_t start, vec3_t end, float spacing);
localEntity_t *CG_SmokePuff(const vec3_t p, const vec3_t vel, float radius,
                           float r, float g, float b, float a, float duration,
                           int startTime, int leFlags, qhandle_t hShader);
void CG_RegisterItemVisuals(int itemNum);
qhandle_t RE_RegisterModel(const char *name, int flags);
void R_ModelBounds(qhandle_t model, vec3_t mins, vec3_t maxs);
qhandle_t RE_RegisterShader(const char *name);
sfxHandle_t fn_8c0507cc(const char *name);
void COM_StripExtension(const char *in, char *out);
void RE_AddRefEntityToScene(const refEntity_t *re);
void RE_AddDynamicLightToScene(const vec3_t org, float intensity, float r, float g, float b);
void fn_8c050b80(int entityNum, const vec3_t origin, sfxHandle_t sfx);
void fn_8c043764(int clientNum, int type);
localEntity_t *CG_MakeExplosion(vec3_t origin, vec3_t dir, qhandle_t hModel, qhandle_t shader, int msec, qboolean isSprite);
void CG_ImpactMark(qhandle_t markShader, const vec3_t origin, const vec3_t dir,
                 float orientation, float r, float g, float b, float a,
                 qboolean alphaFade, float radius, qboolean temporary);
void CG_Bleed(vec3_t origin, int entityNum);
void fn_8c050994(vec3_t origin, int entityNum, int entchannel, sfxHandle_t sfx);
void fn_8c0af2bc(int x, int y, int w, int h, int color, qhandle_t shader);
void fn_8c0aef24(int x, int y, void *font, int color, int flags, const char *text);
void CG_PositionEntityOnTag(refEntity_t *entity, const refEntity_t *parent, qhandle_t parentModel, char *tagName);
void CG_PositionRotatedEntityOnTag(refEntity_t *entity, const refEntity_t *parent, qhandle_t parentModel, char *tagName);

static void CG_MachineGunEjectBrass(centity_t *cent)
{
    localEntity_t *le;
    refEntity_t *re;
    vec3_t velocity, xvelocity;
    vec3_t offset, xoffset;
    float waterScale = 1.0f;
    vec3_t v[3];

    if (!g_8c228d54) {
        return;
    }

    le = CG_AllocLocalEntity();
    re = &le->refEntity;

    velocity[0] = 0;
    velocity[1] = -50 + 40 * crandom();
    velocity[2] = 100 + 50 * crandom();

    le->leType = LE_FRAGMENT;
    le->startTime = g_client->time;
    le->endTime = le->startTime + BRASS_TIME + (BRASS_TIME / 4) * random();

    le->pos.trType = TR_GRAVITY;
    le->pos.trTime = g_client->time - (rand() & 15);

    AnglesToAxis(cent->lerpAngles, v);

    offset[0] = 8;
    offset[1] = -4;
    offset[2] = 24;

    xoffset[0] = offset[0] * v[0][0] + offset[1] * v[1][0] + offset[2] * v[2][0];
    xoffset[1] = offset[0] * v[0][1] + offset[1] * v[1][1] + offset[2] * v[2][1];
    xoffset[2] = offset[0] * v[0][2] + offset[1] * v[1][2] + offset[2] * v[2][2];
    VectorAdd(cent->lerpOrigin, xoffset, re->origin);

    VectorCopy(re->origin, le->pos.trBase);

    if (CG_PointContents(re->origin, -1) & CONTENTS_WATER) {
        waterScale = 0.10f;
    }

    xvelocity[0] = velocity[0] * v[0][0] + velocity[1] * v[1][0] + velocity[2] * v[2][0];
    xvelocity[1] = velocity[0] * v[0][1] + velocity[1] * v[1][1] + velocity[2] * v[2][1];
    xvelocity[2] = velocity[0] * v[0][2] + velocity[1] * v[1][2] + velocity[2] * v[2][2];
    VectorScale(xvelocity, waterScale, le->pos.trDelta);

    AxisCopy(axisDefault, re->axis);
    re->hModel = g_8c17d7a0.machinegunBrassModel;

    le->bounceFactor = 0.4f * waterScale;

    le->angles.trType = TR_LINEAR;
    le->angles.trTime = g_client->time;
    le->angles.trBase[0] = rand() & 31;
    le->angles.trBase[1] = rand() & 31;
    le->angles.trBase[2] = rand() & 31;
    le->angles.trDelta[0] = 2;
    le->angles.trDelta[1] = 1;
    le->angles.trDelta[2] = 0;

    le->leFlags = LEF_TUMBLE;
    le->leBounceSoundType = LEBS_BRASS;
    le->leMarkType = LEMT_NONE;
}

static void CG_ShotgunEjectBrass(centity_t *cent)
{
    localEntity_t *le;
    refEntity_t *re;
    vec3_t velocity, xvelocity;
    vec3_t offset, xoffset;
    vec3_t v[3];
    int i;

    if (!g_8c228d54) {
        return;
    }

    for (i = 0; i < 2; i++) {
        float waterScale = 1.0f;

        le = CG_AllocLocalEntity();
        re = &le->refEntity;

        velocity[0] = 60 + 60 * crandom();
        if (i == 0) {
            velocity[1] = 40 + 10 * crandom();
        } else {
            velocity[1] = -40 + 10 * crandom();
        }
        velocity[2] = 100 + 50 * crandom();

        le->leType = LE_FRAGMENT;
        le->startTime = g_client->time;
        le->endTime = le->startTime + BRASS_TIME * 3 + BRASS_TIME * random();

        le->pos.trType = TR_GRAVITY;
        le->pos.trTime = g_client->time;

        AnglesToAxis(cent->lerpAngles, v);

        offset[0] = 8;
        offset[1] = 0;
        offset[2] = 24;

        xoffset[0] = offset[0] * v[0][0] + offset[1] * v[1][0] + offset[2] * v[2][0];
        xoffset[1] = offset[0] * v[0][1] + offset[1] * v[1][1] + offset[2] * v[2][1];
        xoffset[2] = offset[0] * v[0][2] + offset[1] * v[1][2] + offset[2] * v[2][2];
        VectorAdd(cent->lerpOrigin, xoffset, re->origin);
        VectorCopy(re->origin, le->pos.trBase);
        if (CG_PointContents(re->origin, -1) & CONTENTS_WATER) {
            waterScale = 0.10f;
        }

        xvelocity[0] = velocity[0] * v[0][0] + velocity[1] * v[1][0] + velocity[2] * v[2][0];
        xvelocity[1] = velocity[0] * v[0][1] + velocity[1] * v[1][1] + velocity[2] * v[2][1];
        xvelocity[2] = velocity[0] * v[0][2] + velocity[1] * v[1][2] + velocity[2] * v[2][2];
        VectorScale(xvelocity, waterScale, le->pos.trDelta);

        AxisCopy(axisDefault, re->axis);
        re->hModel = g_8c17d7a0.shotgunBrassModel;
        le->bounceFactor = 0.3f;

        le->angles.trType = TR_LINEAR;
        le->angles.trTime = g_client->time;
        le->angles.trBase[0] = rand() & 31;
        le->angles.trBase[1] = rand() & 31;
        le->angles.trBase[2] = rand() & 31;
        le->angles.trDelta[0] = 1;
        le->angles.trDelta[1] = 0.5f;
        le->angles.trDelta[2] = 0;

        le->leFlags = LEF_TUMBLE;
        le->leBounceSoundType = LEBS_BRASS;
        le->leMarkType = LEMT_NONE;
    }
}

void CG_RailTrail(clientInfo_t *ci, vec3_t start, vec3_t end)
{
    localEntity_t *le;
    refEntity_t *re;

    le = CG_AllocLocalEntity();
    re = &le->refEntity;

    le->leType = LE_FADE_RGB;
    le->startTime = g_client->time;
    le->endTime = g_client->time + (float)RAIL_TRAIL_TIME;
    le->lifeRate = 1.0f / (le->endTime - le->startTime);

    re->shaderTime = g_client->time / 1000.0f;
    re->reType = RT_RAIL_RINGS;
    re->customShader = g_8c17d7a0.railRingsShader;

    VectorCopy(start, re->origin);
    VectorCopy(end, re->oldorigin);

    re->origin[2] -= 8;
    re->oldorigin[2] -= 8;

    le->color[0] = ci->color[0] * 0.75f;
    le->color[1] = ci->color[1] * 0.75f;
    le->color[2] = ci->color[2] * 0.75f;
    le->color[3] = 1.0f;

    AxisClear(re->axis);

    le = CG_AllocLocalEntity();
    re = &le->refEntity;

    le->leType = LE_FADE_RGB;
    le->startTime = g_client->time;
    le->endTime = g_client->time + (float)RAIL_TRAIL_TIME;
    le->lifeRate = 1.0f / (le->endTime - le->startTime);

    re->shaderTime = g_client->time / 1000.0f;
    re->reType = RT_RAIL_CORE;
    re->customShader = g_8c17d7a0.railCoreShader;

    VectorCopy(start, re->origin);
    VectorCopy(end, re->oldorigin);

    re->origin[2] -= 8;
    re->oldorigin[2] -= 8;

    le->color[0] = ci->color[0] * 0.75f;
    le->color[1] = ci->color[1] * 0.75f;
    le->color[2] = ci->color[2] * 0.75f;
    le->color[3] = 1.0f;

    AxisClear(re->axis);
}

static void CG_RocketTrail(centity_t *ent, const weaponInfo_t *wi)
{
    int step;
    vec3_t origin, lastPos;
    int t;
    int startTime, contents;
    int lastContents;
    entityState_t *es;
    vec3_t up;
    localEntity_t *smoke;

    up[0] = 0;
    up[1] = 0;
    up[2] = 0;

    step = 50;

    es = &ent->currentState;
    startTime = ent->trailTime;
    t = step * ((startTime + step) / step);

    BG_EvaluateTrajectory(&es->pos, g_client->time, origin);
    contents = CG_PointContents(origin, -1);

    if (es->pos.trType == TR_STATIONARY) {
        ent->trailTime = g_client->time;
        return;
    }

    BG_EvaluateTrajectory(&es->pos, ent->trailTime, lastPos);
    lastContents = CG_PointContents(lastPos, -1);

    ent->trailTime = g_client->time;

    if (contents & (CONTENTS_WATER | CONTENTS_SLIME | CONTENTS_LAVA)) {
        if (contents & lastContents & CONTENTS_WATER) {
            CG_BubbleTrail(lastPos, origin, 8);
        }
        return;
    }

    for (; t <= ent->trailTime; t += step) {
        BG_EvaluateTrajectory(&es->pos, t, lastPos);

        smoke = CG_SmokePuff(lastPos, up,
                            wi->trailRadius,
                            1, 1, 1, 0.33f,
                            wi->wiTrailTime,
                            t,
                            0,
                            g_8c17d7a0.smokePuffShader);
        smoke->leType = LE_SCALE_FADE;
    }
}

void CG_GrappleTrail(centity_t *ent, const weaponInfo_t *wi)
{
    vec3_t origin;
    entityState_t *es;
    vec3_t forward, up;
    refEntity_t beam;

    (void)wi;
    es = &ent->currentState;

    BG_EvaluateTrajectory(&es->pos, g_client->time, origin);
    ent->trailTime = g_client->time;

    memset(&beam, 0, sizeof(beam));
    VectorCopy(cg_entities[ent->currentState.otherEntityNum].lerpOrigin, beam.origin);
    beam.origin[2] += 26;
    AngleVectors(cg_entities[ent->currentState.otherEntityNum].lerpAngles, forward, NULL, up);
    VectorMA(beam.origin, -6, up, beam.origin);
    VectorCopy(origin, beam.oldorigin);

    if (Distance(beam.origin, beam.oldorigin) < 64)
        return;

    beam.reType = RT_LIGHTNING;
    beam.customShader = g_8c17d7a0.lightningShader;

    AxisClear(beam.axis);
    beam.shaderRGBA[0] = 0xff;
    beam.shaderRGBA[1] = 0xff;
    beam.shaderRGBA[2] = 0xff;
    beam.shaderRGBA[3] = 0xff;
    RE_AddRefEntityToScene(&beam);
}

static void CG_GrenadeTrail(centity_t *ent, const weaponInfo_t *wi)
{
    CG_RocketTrail(ent, wi);
}

void CG_RegisterWeapon(int weaponNum)
{
    weaponInfo_t *weaponInfo;
    gitem_t *item, *ammo;
    char path[64];
    vec3_t mins, maxs;
    int i;
    int flags;

    if (weaponNum == 0) {
        return;
    }

    weaponInfo = &g_8c226ce8[weaponNum];

    if (weaponInfo->registered) {
        return;
    }

    memset(weaponInfo, 0, sizeof(*weaponInfo));
    weaponInfo->registered = qtrue;

    for (item = bg_itemlist + 1; item->classname; item++) {
        if (item->giType == IT_WEAPON && item->giTag == weaponNum) {
            weaponInfo->item = item;
            break;
        }
    }
    if (!item->classname) {
        ErrorDrop("Couldn't find weapon %i", weaponNum);
    }
    CG_RegisterItemVisuals(item - bg_itemlist);

    if (g_8c2d136c <= 1) {
        flags = 0;
    } else {
        flags = 2;
    }

    weaponInfo->weaponModel = RE_RegisterModel(item->world_model[0], flags);

    R_ModelBounds(weaponInfo->weaponModel, mins, maxs);
    for (i = 0; i < 3; i++) {
        weaponInfo->weaponMidpoint[i] = mins[i] + 0.5f * (maxs[i] - mins[i]);
    }

    weaponInfo->weaponIcon = RE_RegisterShader(item->icon);
    weaponInfo->ammoIcon = RE_RegisterShader(item->icon);

    for (ammo = bg_itemlist + 1; ammo->classname; ammo++) {
        if (ammo->giType == IT_AMMO && ammo->giTag == weaponNum) {
            break;
        }
    }
    if (ammo->classname && ammo->world_model[0]) {
        weaponInfo->ammoModel = RE_RegisterModel(ammo->world_model[0], 2);
    }

    strcpy(path, item->world_model[0]);
    COM_StripExtension(path, path);
    strcat(path, "_flash.md3");
    weaponInfo->flashModel = RE_RegisterModel(path, flags);

    if (weaponNum == WP_MACHINEGUN || weaponNum == WP_GAUNTLET || weaponNum == WP_BFG) {
        strcpy(path, item->world_model[0]);
        COM_StripExtension(path, path);
        strcat(path, "_barrel.md3");
        weaponInfo->barrelModel = RE_RegisterModel(path, flags);
    }

    strcpy(path, item->world_model[0]);
    COM_StripExtension(path, path);
    strcat(path, "_hand.md3");
    weaponInfo->handsModel = RE_RegisterModel(path, flags);

    if (!weaponInfo->handsModel) {
        weaponInfo->handsModel = RE_RegisterModel("models/weapons2/shotgun/shotgun_hand.md3", flags);
    }

    switch (weaponNum) {
    case WP_GAUNTLET:
        MAKERGB(weaponInfo->flashDlightColor, 0.6f, 0.6f, 1);
        weaponInfo->firingSound = fn_8c0507cc("sound/weapons/melee/fstrun.adp");
        weaponInfo->flashSound[0] = fn_8c0507cc("sound/weapons/melee/fstatck.adp");
        break;

    case WP_LIGHTNING:
        MAKERGB(weaponInfo->flashDlightColor, 0.6f, 0.6f, 1);
        weaponInfo->readySound = fn_8c0507cc("sound/weapons/melee/fsthum.adp");
        weaponInfo->firingSound = fn_8c0507cc("sound/weapons/lightning/lg_hum.adp");

        weaponInfo->flashSound[0] = fn_8c0507cc("sound/weapons/lightning/lg_fire.adp");
        g_8c17d7a0.lightningShader = RE_RegisterShader("lightningBolt");
        g_8c17d7a0.lightningExplosionModel = RE_RegisterModel("models/weaphits/crackle.md3", 2);
        g_8c17d7a0.sfx_lghit1 = fn_8c0507cc("sound/weapons/lightning/lg_hit.adp");
        g_8c17d7a0.sfx_lghit2 = fn_8c0507cc("sound/weapons/lightning/lg_hit2.adp");
        g_8c17d7a0.sfx_lghit3 = fn_8c0507cc("sound/weapons/lightning/lg_hit3.adp");
        break;

    case WP_GRAPPLING_HOOK:
        MAKERGB(weaponInfo->flashDlightColor, 0.6f, 0.6f, 1);
        weaponInfo->missileModel = RE_RegisterModel("models/ammo/rocket/rocket.md3", 2);
        weaponInfo->missileTrailFunc = CG_GrappleTrail;
        weaponInfo->missileDlight = 200;
        weaponInfo->wiTrailTime = 2000;
        weaponInfo->trailRadius = 64;
        MAKERGB(weaponInfo->missileDlightColor, 1, 1, 0.5f);
        MAKERGB(weaponInfo->flashDlightColor, 0.6f, 0.6f, 0.5f);
        weaponInfo->readySound = fn_8c0507cc("sound/weapons/melee/fsthum.adp");
        weaponInfo->firingSound = fn_8c0507cc("sound/weapons/melee/fstrun.adp");
        break;

    case WP_MACHINEGUN:
        MAKERGB(weaponInfo->flashDlightColor, 1, 1, 0);
        weaponInfo->flashSound[0] = fn_8c0507cc("sound/weapons/machinegun/machgf1b.adp");
        weaponInfo->flashSound[1] = fn_8c0507cc("sound/weapons/machinegun/machgf2b.adp");
        weaponInfo->flashSound[2] = fn_8c0507cc("sound/weapons/machinegun/machgf3b.adp");
        weaponInfo->flashSound[3] = fn_8c0507cc("sound/weapons/machinegun/machgf4b.adp");
        weaponInfo->ejectBrassFunc = CG_MachineGunEjectBrass;
        g_8c17d7a0.bulletExplosionShader = RE_RegisterShader("bulletExplosion");
        g_8c17d7a0.sfx_ric1 = fn_8c0507cc("sound/weapons/machinegun/ric1.adp");
        g_8c17d7a0.sfx_ric2 = fn_8c0507cc("sound/weapons/machinegun/ric2.adp");
        g_8c17d7a0.sfx_ric3 = fn_8c0507cc("sound/weapons/machinegun/ric3.adp");
        break;

    case WP_SHOTGUN:
        MAKERGB(weaponInfo->flashDlightColor, 1, 1, 0);
        weaponInfo->flashSound[0] = fn_8c0507cc("sound/weapons/shotgun/sshotf1b.adp");
        weaponInfo->ejectBrassFunc = CG_ShotgunEjectBrass;
        break;

    case WP_ROCKET_LAUNCHER:
        weaponInfo->missileModel = RE_RegisterModel("models/ammo/rocket/rocket.md3", 2);
        weaponInfo->missileSound = fn_8c0507cc("sound/weapons/rocket/rockfly.adp");
        weaponInfo->missileTrailFunc = CG_RocketTrail;
        weaponInfo->missileDlight = 200;
        weaponInfo->wiTrailTime = 2000;
        weaponInfo->trailRadius = 64;
        MAKERGB(weaponInfo->missileDlightColor, 1, 0.75f, 0);
        MAKERGB(weaponInfo->flashDlightColor, 1, 0.75f, 0);
        weaponInfo->flashSound[0] = fn_8c0507cc("sound/weapons/rocket/rocklf1a.adp");
        g_8c17d7a0.rocketExplosionShader = RE_RegisterShader("rocketExplosion");
        g_8c17d7a0.sfx_rockexp = fn_8c0507cc("sound/weapons/rocket/rocklx1a.adp");
        break;

    case WP_GRENADE_LAUNCHER:
        weaponInfo->missileModel = RE_RegisterModel("models/ammo/grenade1.md3", 2);
        weaponInfo->missileTrailFunc = CG_GrenadeTrail;
        weaponInfo->wiTrailTime = 700;
        weaponInfo->trailRadius = 32;
        MAKERGB(weaponInfo->flashDlightColor, 1, 0.7f, 0.5f);
        weaponInfo->flashSound[0] = fn_8c0507cc("sound/weapons/grenade/grenlf1a.adp");
        g_8c17d7a0.grenadeExplosionShader = RE_RegisterShader("grenadeExplosion");
        g_8c17d7a0.sfx_rockexp = fn_8c0507cc("sound/weapons/rocket/rocklx1a.adp");
        break;

    case WP_PLASMAGUN:
        weaponInfo->missileSound = fn_8c0507cc("sound/weapons/plasma/lasfly.adp");
        MAKERGB(weaponInfo->flashDlightColor, 0.6f, 0.6f, 1);
        weaponInfo->flashSound[0] = fn_8c0507cc("sound/weapons/plasma/hyprbf1a.adp");
        g_8c17d7a0.plasmaExplosionShader = RE_RegisterShader("plasmaExplosion");
        g_8c17d7a0.sfx_plasmaexp = fn_8c0507cc("sound/weapons/plasma/plasmx1a.adp");
        break;

    case WP_RAILGUN:
        weaponInfo->readySound = fn_8c0507cc("sound/weapons/railgun/rg_hum.adp");
        MAKERGB(weaponInfo->flashDlightColor, 1, 0.5f, 0);
        weaponInfo->flashSound[0] = fn_8c0507cc("sound/weapons/railgun/railgf1a.adp");
        g_8c17d7a0.railExplosionShader = RE_RegisterShader("railExplosion");
        g_8c17d7a0.railRingsShader = RE_RegisterShader("railDisc");
        g_8c17d7a0.railCoreShader = RE_RegisterShader("railCore");
        g_8c17d7a0.sfx_plasmaexp = fn_8c0507cc("sound/weapons/plasma/plasmx1a.adp");
        break;

    case WP_BFG:
        weaponInfo->readySound = fn_8c0507cc("sound/weapons/bfg/bfg_hum.adp");
        MAKERGB(weaponInfo->flashDlightColor, 1, 0.7f, 1);
        weaponInfo->flashSound[0] = fn_8c0507cc("sound/weapons/bfg/bfg_fire.adp");
        g_8c17d7a0.bfgExplosionShader = RE_RegisterShader("bfgExplosion");
        weaponInfo->missileModel = RE_RegisterModel("models/weaphits/bfg.md3", 2);
        weaponInfo->missileSound = fn_8c0507cc("sound/weapons/rocket/rockfly.adp");
        g_8c17d7a0.sfx_rockexp = fn_8c0507cc("sound/weapons/rocket/rocklx1a.adp");
        break;

    default:
        MAKERGB(weaponInfo->flashDlightColor, 1, 1, 1);
        weaponInfo->flashSound[0] = fn_8c0507cc("sound/weapons/rocket/rocklf1a.adp");
        break;
    }
}

static int CG_MapTorsoToWeaponFrame(clientInfo_t *ci, int frame)
{
    if (frame >= ci->animations[TORSO_DROP].firstFrame
        && frame < ci->animations[TORSO_DROP].firstFrame + 9) {
        return frame - ci->animations[TORSO_DROP].firstFrame + 6;
    }

    if (frame >= ci->animations[TORSO_ATTACK].firstFrame
        && frame < ci->animations[TORSO_ATTACK].firstFrame + 6) {
        return 1 + frame - ci->animations[TORSO_ATTACK].firstFrame;
    }

    if (frame >= ci->animations[TORSO_ATTACK2].firstFrame
        && frame < ci->animations[TORSO_ATTACK2].firstFrame + 6) {
        return 1 + frame - ci->animations[TORSO_ATTACK].firstFrame;
    }

    return 0;
}

static void CG_CalculateWeaponPosition(vec3_t origin, vec3_t angles)
{
    float scale;
    int delta;
    float fracsin;

    VectorCopy(g_client->vieworg, origin);
    VectorCopy(g_client->refdefViewAngles, angles);

    if (g_client->bobcycle & 1) {
        scale = -g_client->xyspeed;
    } else {
        scale = g_client->xyspeed;
    }

    angles[ROLL] += scale * g_client->bobfracsin * 0.005f;
    angles[YAW] += scale * g_client->bobfracsin * 0.01f;
    angles[PITCH] += g_client->xyspeed * g_client->bobfracsin * 0.005f;

    delta = g_client->time - g_client->landTime;
    if (delta < LAND_DEFLECT_TIME) {
        origin[2] += g_client->landChange * 0.25f * delta / LAND_DEFLECT_TIME;
    } else if (delta < LAND_DEFLECT_TIME + LAND_RETURN_TIME) {
        origin[2] += g_client->landChange * 0.25f *
            (LAND_DEFLECT_TIME + LAND_RETURN_TIME - delta) / LAND_RETURN_TIME;
    }

    scale = g_client->xyspeed + 40;
    fracsin = sin(g_client->time * 0.001f);
    angles[ROLL] += scale * fracsin * 0.01f;
    angles[YAW] += scale * fracsin * 0.01f;
    angles[PITCH] += scale * fracsin * 0.01f;
}

static void CG_LightningBolt(centity_t *cent, vec3_t origin)
{
    trace_t trace;
    refEntity_t beam;
    vec3_t forward;
    vec3_t muzzlePoint, endPoint;

    if (cent->currentState.weapon != WP_LIGHTNING) {
        return;
    }

    memset(&beam, 0, sizeof(beam));

    VectorCopy(cent->lerpOrigin, muzzlePoint);
    AngleVectors(cent->lerpAngles, forward, NULL, NULL);

    muzzlePoint[2] += DEFAULT_VIEWHEIGHT;

    VectorMA(muzzlePoint, 14, forward, muzzlePoint);

    VectorMA(muzzlePoint, LIGHTNING_RANGE, forward, endPoint);

    CG_Trace(&trace, muzzlePoint, vec3_origin, vec3_origin, endPoint,
                cent->currentState.number, MASK_SHOT);

    VectorCopy(trace.endpos, beam.oldorigin);

    VectorCopy(origin, beam.origin);

    beam.reType = RT_LIGHTNING;
    beam.customShader = g_8c17d7a0.lightningShader;
    RE_AddRefEntityToScene(&beam);

    if (trace.fraction < 1.0f) {
        vec3_t angles;
        vec3_t dir;

        VectorSubtract(beam.oldorigin, beam.origin, dir);
        VectorNormalize(dir);

        memset(&beam, 0, sizeof(beam));
        beam.hModel = g_8c17d7a0.lightningExplosionModel;

        VectorMA(trace.endpos, -16, dir, beam.origin);

        angles[0] = rand() % 360;
        angles[1] = rand() % 360;
        angles[2] = rand() % 360;
        AnglesToAxis(angles, beam.axis);
        RE_AddRefEntityToScene(&beam);
    }
}

static void CG_SpawnRailTrail(centity_t *cent, vec3_t origin)
{
    clientInfo_t *ci;

    if (cent->currentState.weapon != WP_RAILGUN) {
        return;
    }
    if (!cent->pe.railgunFlash) {
        return;
    }
    cent->pe.railgunFlash = qtrue;
    ci = &g_8c17d7a0.clientinfo[cent->currentState.clientNum];
    CG_RailTrail(ci, origin, cent->pe.railgunImpact);
}

#define SPIN_SPEED 0.9f
#define COAST_TIME 1000
static float CG_MachinegunSpinAngle(centity_t *cent)
{
    int delta;
    float angle;
    float speed;

    delta = g_client->time - cent->pe.barrelTime;
    if (cent->pe.barrelSpinning) {
        angle = cent->pe.barrelAngle + delta * SPIN_SPEED;
    } else {
        if (delta > COAST_TIME) {
            delta = COAST_TIME;
        }

        speed = 0.5f * (SPIN_SPEED + (float)(COAST_TIME - delta) / COAST_TIME);
        angle = cent->pe.barrelAngle + delta * speed;
    }

    if (cent->pe.barrelSpinning == !(cent->currentState.eFlags & EF_FIRING)) {
        cent->pe.barrelTime = g_client->time;
        cent->pe.barrelAngle = AngleMod(angle);
        cent->pe.barrelSpinning = !!(cent->currentState.eFlags & EF_FIRING);
    }

    return angle;
}

static void CG_AddWeaponWithPowerups(refEntity_t *gun, int powerups)
{
    if (powerups & (1 << PW_INVIS)) {
        gun->customShader = g_8c17d7a0.invisShader;
        RE_AddRefEntityToScene(gun);
    } else {
        RE_AddRefEntityToScene(gun);

        if (powerups & (1 << PW_BATTLESUIT)) {
            gun->customShader = g_8c17d7a0.battleWeaponShader;
            RE_AddRefEntityToScene(gun);
        }
        if (powerups & (1 << PW_QUAD)) {
            gun->customShader = g_8c17d7a0.quadWeaponShader;
            RE_AddRefEntityToScene(gun);
        }
    }
}

void CG_AddPlayerWeapon(refEntity_t *parent, playerState_t *ps, centity_t *cent)
{
    refEntity_t gun;
    refEntity_t barrel;
    refEntity_t flash;
    vec3_t angles;
    int weaponNum;
    weaponInfo_t *weapon;
    centity_t *nonPredictedCent;

    weaponNum = cent->currentState.weapon;

    weapon = &g_8c226ce8[weaponNum];

    memset(&gun, 0, sizeof(gun));
    VectorCopy(parent->lightingOrigin, gun.lightingOrigin);
    gun.shadowPlane = parent->shadowPlane;
    gun.renderfx = parent->renderfx;

    if (ps) {
        if (g_client->predictedPlayerState.weapon == WP_RAILGUN
            && g_client->predictedPlayerState.weaponstate == WEAPON_FIRING) {
            float f;

            f = (float)g_client->predictedPlayerState.weaponTime / 1500;
            gun.shaderRGBA[1] = 0;
            gun.shaderRGBA[0] =
            gun.shaderRGBA[2] = 255 * (1.0f - f);
        } else {
            gun.shaderRGBA[0] = 255;
            gun.shaderRGBA[1] = 255;
            gun.shaderRGBA[2] = 255;
            gun.shaderRGBA[3] = 255;
        }
    }

    gun.hModel = weapon->weaponModel;
    if (!gun.hModel) {
        return;
    }

    if (!ps) {
        cent->pe.lightningFiring = qfalse;
        if ((cent->currentState.eFlags & EF_FIRING) && weapon->firingSound) {
            fn_8c050b80(cent->currentState.number, cent->lerpOrigin, weapon->firingSound);
            cent->pe.lightningFiring = qtrue;
        } else if (weapon->readySound) {
            fn_8c050b80(cent->currentState.number, cent->lerpOrigin, weapon->readySound);
        }
    }

    CG_PositionEntityOnTag(&gun, parent, parent->hModel, "tag_weapon");

    CG_AddWeaponWithPowerups(&gun, cent->currentState.powerups);

    if (weaponNum == WP_MACHINEGUN || weaponNum == WP_GAUNTLET || weaponNum == WP_BFG) {
        memset(&barrel, 0, sizeof(barrel));
        VectorCopy(parent->lightingOrigin, barrel.lightingOrigin);
        barrel.shadowPlane = parent->shadowPlane;
        barrel.renderfx = parent->renderfx;

        barrel.hModel = weapon->barrelModel;
        angles[YAW] = 0;
        angles[PITCH] = 0;
        angles[ROLL] = CG_MachinegunSpinAngle(cent);
        AnglesToAxis(angles, barrel.axis);

        CG_PositionRotatedEntityOnTag(&barrel, &gun, weapon->weaponModel, "tag_barrel");

        CG_AddWeaponWithPowerups(&barrel, cent->currentState.powerups);
    }

    nonPredictedCent = &cg_entities[cent->currentState.clientNum];

    if ((nonPredictedCent - cg_entities) != cent->currentState.clientNum) {
        nonPredictedCent = cent;
    }

    if ((nonPredictedCent->currentState.eFlags & EF_FIRING) && weaponNum == WP_GAUNTLET
        && nonPredictedCent->currentState.clientNum == g_client->snap->ps.clientNum) {
        fn_8c043764(nonPredictedCent->currentState.clientNum, 0);
    }

    if ((weaponNum == WP_LIGHTNING || weaponNum == WP_GAUNTLET || weaponNum == WP_GRAPPLING_HOOK)
        && (nonPredictedCent->currentState.eFlags & EF_FIRING)) {
    } else {
        if (g_client->time - cent->muzzleFlashTime > MUZZLE_FLASH_TIME && !cent->pe.railgunFlash) {
            return;
        }
    }

    memset(&flash, 0, sizeof(flash));
    VectorCopy(parent->lightingOrigin, flash.lightingOrigin);
    flash.shadowPlane = parent->shadowPlane;
    flash.renderfx = parent->renderfx;

    flash.hModel = weapon->flashModel;
    if (!flash.hModel) {
        return;
    }
    angles[YAW] = 0;
    angles[PITCH] = 0;
    angles[ROLL] = crandom() * 10;
    AnglesToAxis(angles, flash.axis);

    if (weaponNum == WP_RAILGUN) {
        clientInfo_t *ci;

        ci = &g_8c17d7a0.clientinfo[cent->currentState.clientNum];
        flash.shaderRGBA[0] = 255 * ci->color[0];
        flash.shaderRGBA[1] = 255 * ci->color[1];
        flash.shaderRGBA[2] = 255 * ci->color[2];
    }

    CG_PositionRotatedEntityOnTag(&flash, &gun, weapon->weaponModel, "tag_flash");
    RE_AddRefEntityToScene(&flash);

    if (ps || g_client->renderingThirdPerson ||
        cent->currentState.number != g_client->predictedPlayerState.clientNum) {
        CG_LightningBolt(nonPredictedCent, flash.origin);

        CG_SpawnRailTrail(cent, flash.origin);

        if (weapon->flashDlightColor[0] || weapon->flashDlightColor[1] || weapon->flashDlightColor[2]) {
            RE_AddDynamicLightToScene(flash.origin, 200 + (rand() & 31), weapon->flashDlightColor[0],
                        weapon->flashDlightColor[1], weapon->flashDlightColor[2]);
        }
    }
}

void CG_AddViewWeapon(playerState_t *ps)
{
    refEntity_t hand;
    centity_t *cent;
    clientInfo_t *ci;
    vec3_t angles;
    weaponInfo_t *weapon;

    if (g_client->renderingThirdPerson) {
        return;
    }

    if (ps->persistant[PERS_TEAM] == TEAM_SPECTATOR) {
        return;
    }

    if (ps->pm_type == PM_INTERMISSION) {
        return;
    }

    cent = &g_client->predictedPlayerEntity;
    weapon = &g_8c226ce8[ps->weapon];

    memset(&hand, 0, sizeof(hand));

    CG_CalculateWeaponPosition(hand.origin, angles);

    AnglesToAxis(angles, hand.axis);

    ci = &g_8c17d7a0.clientinfo[cent->currentState.clientNum];
    hand.frame = CG_MapTorsoToWeaponFrame(ci, cent->pe.torso.frame);
    hand.oldframe = CG_MapTorsoToWeaponFrame(ci, cent->pe.torso.oldFrame);
    hand.backlerp = cent->pe.torso.backlerp;

    hand.hModel = weapon->handsModel;
    hand.renderfx = RF_DEPTHHACK | RF_FIRST_PERSON | RF_MINLIGHT;

    CG_AddPlayerWeapon(&hand, ps, &g_client->predictedPlayerEntity);
}
void CG_DrawWeaponSelect(void)
{
    int i;
    int bits;
    int count;
    int x, y, w, h;
    int color, colorLo;
    char *name;
    float alpha;

    if (!g_client->weaponSelectTime) {
        return;
    }
    if (g_client->time <= g_client->weaponSelectTime) {
        alpha = 1.0f;
    } else {
        alpha = 1.0f - (g_client->time - g_client->weaponSelectTime) * 0.0025f;
        if (alpha <= 0) {
            g_client->weaponSelectTime = 0;
            return;
        }
    }

    if (g_8c2d136c == 1) {
        if (g_client->cv24->integer) {
            y = 305;
        } else {
            y = 415;
        }
        w = 32;
        h = 32;
    } else if (g_8c2d136c == 2) {
        if (g_client->cv24->integer) {
            y = 335;
        } else {
            y = 411;
        }
        w = 32;
        h = 40;
    } else {
        if (g_client->cv24->integer) {
            y = 340;
        } else {
            y = 411;
        }
        w = 45;
        h = 45;
    }

    g_client->itemPickupTime = 0;

    bits = g_client->snap->ps.stats[STAT_WEAPONS];
    count = 0;
    for (i = 1; i < WP_NUM_WEAPONS; i++) {
        if (bits & (1 << i)) {
            count++;
        }
    }

    colorLo = (int)(alpha * 170) | 0xffffff00;
    x = 320 - count * (w + 8) / 2;

    for (i = 1; i < WP_NUM_WEAPONS; i++) {
        if (!(bits & (1 << i))) {
            continue;
        }

        if (i == g_client->weaponSelect) {
            fn_8c0af2bc(x - 4, y - 4, w + 8, h + 8, (int)(alpha * 255) | 0xc0c00000, g_8c17d7a0.selectShader);
            color = (int)(alpha * 255) | 0xffffff00;
        } else {
            color = colorLo;
        }
        fn_8c0af2bc(x, y, w, h, color, g_8c226ce8[i].weaponIcon);

        if (!g_client->snap->ps.ammo[i]) {
            fn_8c0af2bc(x, y, w, h, colorLo, g_8c17d7a0.noammoShader);
        }

        x += w + 8;
    }

    if (g_8c2d136c == 1 && g_8c226ce8[g_client->weaponSelect].item) {
        name = g_8c226ce8[g_client->weaponSelect].item->pickup_name;
        if (name) {
            fn_8c0aef24(320, y - 24, g_8c10d6e0, (int)(alpha * 255) | 0xa0a0a000, 8, name);
        }
    }
}

static qboolean CG_WeaponSelectable(cg_t *cg, int i)
{
    if (!cg->snap->ps.ammo[i]) {
        return qfalse;
    }
    if (!(cg->snap->ps.stats[STAT_WEAPONS] & (1 << i))) {
        return qfalse;
    }

    return qtrue;
}

void CG_OutOfAmmoChange(void)
{
    int i;

    g_client->weaponSelectTime = g_client->time + 1000;

    for (i = 15; i > 0; i--) {
        if (CG_WeaponSelectable(g_client, i)) {
            g_client->weaponSelect = i;
            break;
        }
    }
}

void CG_FireWeapon(centity_t *cent)
{
    entityState_t *ent;
    int c;
    weaponInfo_t *weap;

    ent = &cent->currentState;
    if (ent->weapon == WP_NONE) {
        return;
    }
    if (ent->weapon >= WP_NUM_WEAPONS) {
        ErrorDrop("CG_FireWeapon: ent->weapon >= WP_NUM_WEAPONS");
        return;
    }
    weap = &g_8c226ce8[ent->weapon];

    if (ent->clientNum == g_client->snap->ps.clientNum) {
        if (ent->weapon == WP_MACHINEGUN) {
            fn_8c043764(ent->clientNum, 1);
        } else if (ent->weapon == WP_SHOTGUN || ent->weapon == WP_GRENADE_LAUNCHER) {
            fn_8c043764(ent->clientNum, 2);
        } else if (ent->weapon == WP_ROCKET_LAUNCHER) {
            fn_8c043764(ent->clientNum, 3);
        } else if (ent->weapon == WP_LIGHTNING) {
            fn_8c043764(ent->clientNum, 4);
        } else if (ent->weapon == WP_PLASMAGUN) {
            fn_8c043764(ent->clientNum, 5);
        } else if (ent->weapon == WP_RAILGUN) {
            fn_8c043764(ent->clientNum, 6);
        } else if (ent->weapon == WP_BFG) {
            fn_8c043764(ent->clientNum, 7);
        }
    }

    cent->muzzleFlashTime = g_client->time;

    if (ent->weapon == WP_LIGHTNING) {
        if (cent->pe.lightningFiring) {
            return;
        }
    }

    if (cent->currentState.powerups & (1 << PW_QUAD)) {
        fn_8c050994(NULL, cent->currentState.number, CHAN_ITEM, g_8c17d7a0.quadSound);
    }

    for (c = 0; c < 4; c++) {
        if (!weap->flashSound[c]) {
            break;
        }
    }
    if (c > 0) {
        c = rand() % c;
        if (weap->flashSound[c]) {
            fn_8c050994(NULL, ent->number, CHAN_WEAPON, weap->flashSound[c]);
        }
    }

    if (weap->ejectBrassFunc && g_8c228d54) {
        weap->ejectBrassFunc(cent);
    }
}
void CG_MissileHitWall(int weapon, int clientNum, vec3_t origin, vec3_t dir)
{
    qhandle_t mod;
    qhandle_t mark;
    qhandle_t shader;
    sfxHandle_t sfx;
    float radius;
    float light;
    vec3_t lightColor;
    localEntity_t *le;
    int r;
    qboolean alphaFade;
    qboolean isSprite;
    int duration;

    mark = 0;
    radius = 32;
    sfx = 0;
    mod = 0;
    shader = 0;
    light = 0;
    lightColor[0] = 1;
    lightColor[1] = 1;
    lightColor[2] = 0;

    isSprite = qfalse;
    duration = 600;

    switch (weapon) {
    default:
    case WP_LIGHTNING:
        r = rand() & 3;
        if (r < 2) {
            sfx = g_8c17d7a0.sfx_lghit2;
        } else if (r == 2) {
            sfx = g_8c17d7a0.sfx_lghit1;
        } else {
            sfx = g_8c17d7a0.sfx_lghit3;
        }
        mark = g_8c17d7a0.holeMarkShader;
        radius = 12;
        break;
    case WP_GRENADE_LAUNCHER:
        mod = g_8c17d7a0.dishFlashModel;
        shader = g_8c17d7a0.grenadeExplosionShader;
        sfx = g_8c17d7a0.sfx_rockexp;
        mark = g_8c17d7a0.burnMarkShader;
        radius = 64;
        light = 300;
        isSprite = qtrue;
        break;
    case WP_ROCKET_LAUNCHER:
        mod = g_8c17d7a0.dishFlashModel;
        shader = g_8c17d7a0.rocketExplosionShader;
        sfx = g_8c17d7a0.sfx_rockexp;
        mark = g_8c17d7a0.burnMarkShader;
        radius = 64;
        light = 300;
        isSprite = qtrue;
        duration = 1000;
        lightColor[0] = 1;
        lightColor[1] = 0.75f;
        lightColor[2] = 0.0f;
        break;
    case WP_RAILGUN:
        mod = g_8c17d7a0.ringFlashModel;
        shader = g_8c17d7a0.railExplosionShader;
        sfx = g_8c17d7a0.sfx_plasmaexp;
        mark = g_8c17d7a0.energyMarkShader;
        radius = 24;
        break;
    case WP_PLASMAGUN:
        mod = g_8c17d7a0.ringFlashModel;
        shader = g_8c17d7a0.plasmaExplosionShader;
        sfx = g_8c17d7a0.sfx_plasmaexp;
        mark = g_8c17d7a0.energyMarkShader;
        radius = 16;
        break;
    case WP_BFG:
        mod = g_8c17d7a0.dishFlashModel;
        shader = g_8c17d7a0.bfgExplosionShader;
        sfx = g_8c17d7a0.sfx_rockexp;
        mark = g_8c17d7a0.burnMarkShader;
        radius = 32;
        isSprite = qtrue;
        break;
    case WP_SHOTGUN:
        mod = g_8c17d7a0.bulletFlashModel;
        shader = g_8c17d7a0.bulletExplosionShader;
        mark = g_8c17d7a0.bulletMarkShader;
        sfx = 0;
        radius = 4;
        break;

    case WP_MACHINEGUN:
        mod = g_8c17d7a0.bulletFlashModel;
        shader = g_8c17d7a0.bulletExplosionShader;
        mark = g_8c17d7a0.bulletMarkShader;

        r = rand() & 3;
        if (r < 2) {
            sfx = g_8c17d7a0.sfx_ric1;
        } else if (r == 2) {
            sfx = g_8c17d7a0.sfx_ric2;
        } else {
            sfx = g_8c17d7a0.sfx_ric3;
        }

        radius = 8;
        break;
    }

    if (sfx) {
        fn_8c050994(origin, ENTITYNUM_WORLD, CHAN_AUTO, sfx);
    }

    if (mod) {
        le = CG_MakeExplosion(origin, dir,
                         mod, shader,
                         duration, isSprite);
        le->light = light;
        VectorCopy(lightColor, le->lightColor);
        if (weapon == WP_RAILGUN) {
            VectorCopy(g_8c17d7a0.clientinfo[clientNum].color, le->color);
        }
    }

    alphaFade = (mark == g_8c17d7a0.energyMarkShader);
    if (weapon == WP_RAILGUN) {
        float *color;

        color = g_8c17d7a0.clientinfo[clientNum].color;
        CG_ImpactMark(mark, origin, dir, random() * 360, color[0], color[1], color[2], 1, alphaFade, radius, qfalse);
    } else {
        CG_ImpactMark(mark, origin, dir, random() * 360, 1, 1, 1, 1, alphaFade, radius, qfalse);
    }
}

void CG_MissileHitPlayer(int weapon, vec3_t origin, vec3_t dir, int entityNum)
{
    CG_Bleed(origin, entityNum);

    switch (weapon) {
    case WP_GRENADE_LAUNCHER:
    case WP_ROCKET_LAUNCHER:
        CG_MissileHitWall(weapon, 0, origin, dir);
        break;
    default:
        break;
    }
}

static void CG_ShotgunPellet(vec3_t start, vec3_t end, int skipNum)
{
    trace_t tr;
    int sourceContentType, destContentType;

    CG_Trace(&tr, start, NULL, NULL, end, skipNum, MASK_SHOT);

    sourceContentType = CM_PointContents(start, 0);
    destContentType = CM_PointContents(tr.endpos, 0);

    if (sourceContentType == destContentType) {
        if (sourceContentType & CONTENTS_WATER) {
            CG_BubbleTrail(start, tr.endpos, 32);
        }
    } else if (sourceContentType & CONTENTS_WATER) {
        trace_t trace;

        CM_BoxTrace(&trace, end, start, NULL, NULL, 0, CONTENTS_WATER);
        CG_BubbleTrail(start, trace.endpos, 32);
    } else if (destContentType & CONTENTS_WATER) {
        trace_t trace;

        CM_BoxTrace(&trace, start, end, NULL, NULL, 0, CONTENTS_WATER);
        CG_BubbleTrail(tr.endpos, trace.endpos, 32);
    }

    if (tr.surfaceFlags & SURF_NOIMPACT) {
        return;
    }

    if (cg_entities[tr.entityNum].currentState.eType == ET_PLAYER) {
        CG_MissileHitPlayer(WP_SHOTGUN, tr.endpos, tr.plane.normal, tr.entityNum);
    } else {
        if (tr.surfaceFlags & SURF_NOIMPACT) {
            return;
        }
        CG_MissileHitWall(WP_SHOTGUN, 0, tr.endpos, tr.plane.normal);
    }
}

static void CG_ShotgunPattern(vec3_t origin, vec3_t origin2, int otherEntNum)
{
    int i;
    float r, u;
    vec3_t end;
    vec3_t forward, right, up;

    VectorNormalize2(origin2, forward);
    PerpendicularVector(right, forward);
    CrossProduct(forward, right, up);

    for (i = 0; i < DEFAULT_SHOTGUN_COUNT; i++) {
        r = crandom() * DEFAULT_SHOTGUN_SPREAD;
        u = crandom() * DEFAULT_SHOTGUN_SPREAD;
        VectorMA(origin, 8192, forward, end);
        VectorMA(end, r, right, end);
        VectorMA(end, u, up, end);

        CG_ShotgunPellet(origin, end, otherEntNum);
    }
}

void CG_ShotgunFire(entityState_t *es)
{
    vec3_t v;

    VectorSubtract(es->origin2, es->pos.trBase, v);
    VectorNormalize(v);
    VectorScale(v, 32, v);
    VectorAdd(es->pos.trBase, v, v);
    CG_ShotgunPattern(es->pos.trBase, es->origin2, es->otherEntityNum);
}

void CG_Tracer(vec3_t source, vec3_t dest)
{
    vec3_t forward, right;
    polyVert_t verts[4];
    vec3_t line;
    float len, begin, end;
    vec3_t start, finish;
    vec3_t midpoint;

    VectorSubtract(dest, source, forward);
    len = VectorNormalize(forward);

    if (len < 100) {
        return;
    }
    begin = 50 + random() * (len - 60);
    end = begin + 100;
    if (end > len) {
        end = len;
    }
    VectorMA(source, begin, forward, start);
    VectorMA(source, end, forward, finish);

    line[0] = DotProduct(forward, g_client->viewaxis[1]);
    line[1] = DotProduct(forward, g_client->viewaxis[2]);

    VectorScale(g_client->viewaxis[1], line[1], right);
    VectorMA(right, -line[0], g_client->viewaxis[2], right);
    VectorNormalize(right);

    VectorMA(finish, 1, right, verts[0].xyz);
    verts[0].st[0] = 0;
    verts[0].st[1] = 1;
    verts[0].modulate[0] = 255;
    verts[0].modulate[1] = 255;
    verts[0].modulate[2] = 255;
    verts[0].modulate[3] = 255;

    VectorMA(finish, -1, right, verts[1].xyz);
    verts[1].st[0] = 1;
    verts[1].st[1] = 0;
    verts[1].modulate[0] = 255;
    verts[1].modulate[1] = 255;
    verts[1].modulate[2] = 255;
    verts[1].modulate[3] = 255;

    VectorMA(start, -1, right, verts[2].xyz);
    verts[2].st[0] = 1;
    verts[2].st[1] = 1;
    verts[2].modulate[0] = 255;
    verts[2].modulate[1] = 255;
    verts[2].modulate[2] = 255;
    verts[2].modulate[3] = 255;

    VectorMA(start, 1, right, verts[3].xyz);
    verts[3].st[0] = 0;
    verts[3].st[1] = 0;
    verts[3].modulate[0] = 255;
    verts[3].modulate[1] = 255;
    verts[3].modulate[2] = 255;
    verts[3].modulate[3] = 255;

    RE_AddPolyToScene(g_8c17d7a0.tracerShader, 4, verts);

    midpoint[0] = (start[0] + finish[0]) * 0.5f;
    midpoint[1] = (start[1] + finish[1]) * 0.5f;
    midpoint[2] = (start[2] + finish[2]) * 0.5f;

    fn_8c050994(midpoint, ENTITYNUM_WORLD, CHAN_AUTO, g_8c17d7a0.tracerSound);
}

static qboolean CG_CalcMuzzlePoint(int entityNum, vec3_t muzzle)
{
    vec3_t forward;
    centity_t *cent;
    int anim;

    if (entityNum == g_client->snap->ps.clientNum) {
        VectorCopy(g_client->snap->ps.origin, muzzle);
        muzzle[2] += g_client->snap->ps.viewheight;
        AngleVectors(g_client->snap->ps.viewangles, forward, NULL, NULL);
        VectorMA(muzzle, 14, forward, muzzle);
        return qtrue;
    }

    cent = &cg_entities[entityNum];
    if (!cent->currentValid) {
        return qfalse;
    }

    VectorCopy(cent->currentState.pos.trBase, muzzle);

    AngleVectors(cent->currentState.apos.trBase, forward, NULL, NULL);
    anim = cent->currentState.legsAnim & ~ANIM_TOGGLEBIT;
    if (anim == LEGS_WALKCR || anim == LEGS_IDLECR) {
        muzzle[2] += CROUCH_VIEWHEIGHT;
    } else {
        muzzle[2] += DEFAULT_VIEWHEIGHT;
    }

    VectorMA(muzzle, 14, forward, muzzle);

    return qtrue;
}

void CG_Bullet(vec3_t end, int sourceEntityNum, vec3_t normal, qboolean flesh, int fleshEntityNum)
{
    trace_t trace;
    int sourceContentType, destContentType;
    vec3_t start;

    if (sourceEntityNum >= 0 && g_8c228d60) {
        if (CG_CalcMuzzlePoint(sourceEntityNum, start)) {
            sourceContentType = CM_PointContents(start, 0);
            destContentType = CM_PointContents(end, 0);

            if ((sourceContentType == destContentType) && (sourceContentType & CONTENTS_WATER)) {
                CG_BubbleTrail(start, end, 32);
            } else if ((sourceContentType & CONTENTS_WATER)) {
                CM_BoxTrace(&trace, end, start, NULL, NULL, 0, CONTENTS_WATER);
                CG_BubbleTrail(start, trace.endpos, 32);
            } else if ((destContentType & CONTENTS_WATER)) {
                CM_BoxTrace(&trace, start, end, NULL, NULL, 0, CONTENTS_WATER);
                CG_BubbleTrail(end, trace.endpos, 32);
            }

            if (random() < 0.5f) {
                CG_Tracer(start, end);
            }
        }
    }

    if (flesh) {
        CG_Bleed(end, fleshEntityNum);
    } else {
        CG_MissileHitWall(WP_MACHINEGUN, 0, end, normal);
    }
}

void CG_NextWeapon_f(int localNum)
{
    cg_t *cg;
    int i, sel;

    cg = g_8c180a54[localNum];
    if (!cg->snap || (cg->snap->ps.pm_flags & PMF_FOLLOW)) {
        return;
    }

    cg->weaponSelectTime = cg->time + 1000;
    sel = cg->weaponSelect;

    for (i = 0; i < WP_NUM_WEAPONS; i++) {
        sel++;
        if (sel == WP_NUM_WEAPONS) {
            sel = 0;
        }
        if (CG_WeaponSelectable(cg, sel)) {
            cg->weaponSelect = sel;
            break;
        }
    }
}

void CG_PrevWeapon_f(int localNum)
{
    cg_t *cg;
    int i, sel;

    cg = g_8c180a54[localNum];
    if (!cg->snap || (cg->snap->ps.pm_flags & PMF_FOLLOW)) {
        return;
    }

    cg->weaponSelectTime = cg->time + 1000;
    sel = cg->weaponSelect;

    for (i = 0; i < WP_NUM_WEAPONS; i++) {
        sel--;
        if (sel < 0) {
            sel = WP_NUM_WEAPONS - 1;
        }
        if (CG_WeaponSelectable(cg, sel)) {
            cg->weaponSelect = sel;
            break;
        }
    }
}

void CG_Weapon_f(int localNum, int num)
{
    cg_t *cg;

    cg = g_8c180a54[localNum];
    if (!cg->snap || (cg->snap->ps.pm_flags & PMF_FOLLOW)) {
        return;
    }

    if (num < 1 || num > WP_NUM_WEAPONS) {
        return;
    }

    cg->weaponSelectTime = cg->time + 1000;

    if (!(cg->snap->ps.stats[STAT_WEAPONS] & (1 << num))) {
        return;
    }

    cg->weaponSelect = num;
}
