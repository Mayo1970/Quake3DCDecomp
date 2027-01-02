/* cg_view.c; 1.17 view setup without the model testing commands, cg_viewsize or the underwater warp. */
#ifdef __GNUC__
/* Host build only: the DC library prototypes differ. */
#pragma GCC diagnostic ignored "-Wbuiltin-declaration-mismatch"
#endif
/* Third person view swings from side to side in demo playback and turns with realtime - pausetime
   while paused; the run, bob and fov cvars are constants. */
#define NULL ((void *)0)
#define qfalse 0
#define qtrue 1
#define PITCH 0
#define YAW 1
#define ROLL 2
#define M_PI 3.14159265358979323846
#define PM_INTERMISSION 5
#define STAT_HEALTH 0
#define STAT_DEAD_YAW 4
#define PERS_TEAM 3
#define TEAM_SPECTATOR 3
#define PMF_DUCKED 1
#define MASK_SOLID 1
#define RT_SPRITE 2
#define RF_FIRST_PERSON 4
#define RDF_NOWORLDMODEL 1
#define RDF_HYPERSPACE 4
#define SNAPFLAG_NOT_ACTIVE 2
#define CHAN_ITEM 4
#define MAX_POWERUPS 16
#define POWERUP_BLINKS 5
#define POWERUP_BLINK_TIME 1000
#define FOCUS_DISTANCE 512
#define STEP_TIME 200
#define DUCK_TIME 100
#define DAMAGE_DEFLECT_TIME 100
#define DAMAGE_RETURN_TIME 400
#define DAMAGE_TIME 500
#define LAND_DEFLECT_TIME 150
#define LAND_RETURN_TIME 300
#define ZOOM_TIME 150
#define VectorCopy(a, b) ((b)[0] = (a)[0], (b)[1] = (a)[1], (b)[2] = (a)[2])
#define VectorAdd(a, b, c) ((c)[0] = (a)[0] + (b)[0], (c)[1] = (a)[1] + (b)[1], (c)[2] = (a)[2] + (b)[2])
#define VectorSubtract(a, b, c) ((c)[0] = (a)[0] - (b)[0], (c)[1] = (a)[1] - (b)[1], (c)[2] = (a)[2] - (b)[2])
#define DotProduct(x, y) ((x)[0] * (y)[0] + (x)[1] * (y)[1] + (x)[2] * (y)[2])
#define VectorMA(v, s, b, o) {vec_t _s = (s); (o)[0] = (v)[0] + (b)[0] * _s; (o)[1] = (v)[1] + (b)[1] * _s; (o)[2] = (v)[2] + (b)[2] * _s;}
/* fsca takes an angle in turns, as 16.16 fixed point. */
#define FSCA_TURN 65536.0f
#define SinCos(deg, s, c) _builtin_fsca((long)((deg) * (FSCA_TURN / 360.0f)), &(s), &(c))
#define fabs _builtin_fabsf
#define sqrt _builtin_sqrtf

typedef int qboolean;
typedef int qhandle_t;
typedef unsigned char byte;
typedef float vec_t;
typedef vec_t vec3_t[3];

typedef struct {
    char pad0[28];
    float value;
    int integer;
} cvar_t;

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
    int x, y, width, height;
    float fov_x, fov_y;
    vec3_t vieworg;
    vec3_t viewaxis[3];
    int time;
    int rdflags;
    byte areamask[32];
    char pad0[368 - 112];
} refdef_t;

typedef struct {
    int commandTime;
    int pm_type;
    int bobCycle;
    int pm_flags;
    int pm_time;
    vec3_t origin;
    vec3_t velocity;
    char pad0[140 - 44];
    int clientNum;
    char pad1[152 - 144];
    vec3_t viewangles;
    int viewheight;
    char pad2[184 - 168];
    int stats[16];
    int persistant[16];
    int powerups[16];
    char pad3[444 - 376];
} playerState_t;

typedef struct {
    int snapFlags;
    int ping;
    int serverTime;
    byte areamask[32];
    playerState_t ps;
} snapshot_t;

typedef struct {
    int pad0[2];
    int clientFrame;
    int localNum;
    int pad1;
    cvar_t *thirdPerson;
    char pad2[48 - 24];
    snapshot_t *snap;
    char pad3[0x19c2c - 52];
    int frametime;
    int time;
    int oldTime;
    char pad4[0x19c44 - 0x19c38];
    qboolean renderingThirdPerson;
    qboolean hyperspace;
    playerState_t predictedPlayerState;
    char pad5[0x1a0a4 - 0x19c4c - 444];
    int predictedErrorTime;
    vec3_t predictedError;
    float stepChange;
    int stepTime;
    float duckChange;
    int duckTime;
    float landChange;
    int landTime;
    int weaponSelect;
    char pad6[0x1a130 - 0x1a0d0];
    refdef_t refdef;
    vec3_t refdefViewAngles;
    qboolean zoomed;
    int zoomTime;
    float zoomSensitivity;
    char pad7[0x1a778 - 0x1a2b8];
    float damageTime;
    float damageX, damageY, damageValue;
    char pad8[0x1a7a8 - 0x1a788];
    float v_dmg_pitch;
    float v_dmg_roll;
    vec3_t kick_angles;
    vec3_t kick_origin;
    float bobfracsin;
    int bobcycle;
    float xyspeed;
} cg_t;

typedef struct {
    char pad0[0x3320];
    qhandle_t viewBloodShader;
    char pad1[0x342c - 0x3324];
    int wearOffSound;
} cgs_t;

typedef struct {
    char pad0[8];
    int pausetime;
    char pad1[160 - 12];
    int realtime;
    char pad2[0x8cc - 0xa4];
    int demoPlayback;
} clientStatic_t;

extern cg_t *g_client;
extern struct { cg_t *c; } cgsCgByClientNum[];
extern cgs_t cgs;
extern clientStatic_t cls;
extern cvar_t *cl_paused;
extern cvar_t *cg_errorDecay;
extern int clsDemoPlayback;

void _builtin_fsca(long angle, float *sinv, float *cosv);
float _builtin_sqrtf(float);
float _builtin_fabsf(float);
float sin(float x);
float atan2f(float y, float x);
void *memset(void *s, int c, unsigned int n);
void *Com_Memcpy(void *d, const void *s, unsigned int n);
void AngleVectors(const vec3_t angles, vec3_t forward, vec3_t right, vec3_t up);
void AnglesToAxis(const vec3_t angles, vec3_t axis[3]);
void CG_Trace(trace_t *result, const vec3_t start, const vec3_t mins, const vec3_t maxs, const vec3_t end, int skipNumber, int mask);
void RE_AddRefEntityToScene(const refEntity_t *re);
void S_StartSound(vec3_t origin, int entityNum, int entchannel, int sfx);
void RE_ClearScene(void);
void CG_ProcessSnapshots(void);
void CL_SetUserCmdValue(int localNum, int weaponSelect, float sensitivity);
void CG_PredictPlayerState(void);
void CG_AddPacketEntities(void);
void CG_AddMarks(void);
void CG_AddLocalEntities(void);
void CG_AddViewWeapon(playerState_t *ps);
void S_Respatialize(int entityNum, const vec3_t origin, vec3_t axis[3]);
void CG_AddLagometerFrameInfo(void);
void RE_RenderScene(const refdef_t *fd);
void CG_Draw2D(void);

static void CG_OffsetThirdPersonView(void)
{
    vec3_t forward, right, up;
    vec3_t view;
    vec3_t focusAngles;
    trace_t trace;
    static vec3_t mins = { -4, -4, -4 };
    static vec3_t maxs = { 4, 4, 4 };
    vec3_t focusPoint;
    float focusDist;
    float forwardScale, sideScale;
    float angle;
    float s, c;

    g_client->refdef.vieworg[2] += g_client->predictedPlayerState.viewheight;

    if (cls.demoPlayback) {
        _builtin_fsca((long)(g_client->time * (0.05f * FSCA_TURN / 360.0f)), &s, &c);
        angle = s * 75;
        SinCos(angle, sideScale, forwardScale);
    } else if (cl_paused->integer) {
        angle = 135 + (cls.realtime - cls.pausetime) * 0.01f;
        SinCos(angle, sideScale, forwardScale);
        g_client->refdefViewAngles[PITCH] = 0;
        g_client->refdefViewAngles[ROLL] = 0;
    } else {
        angle = 0;
        forwardScale = 1;
        sideScale = 0;
    }

    VectorCopy(g_client->refdefViewAngles, focusAngles);

    if (g_client->predictedPlayerState.stats[STAT_HEALTH] <= 0) {
        focusAngles[YAW] = g_client->predictedPlayerState.stats[STAT_DEAD_YAW];
        g_client->refdefViewAngles[YAW] = g_client->predictedPlayerState.stats[STAT_DEAD_YAW];
    }

    if (focusAngles[PITCH] > 45) {
        focusAngles[PITCH] = 45;
    }
    AngleVectors(focusAngles, forward, NULL, NULL);

    VectorMA(g_client->refdef.vieworg, FOCUS_DISTANCE, forward, focusPoint);

    VectorCopy(g_client->refdef.vieworg, view);

    view[2] += 8;

    g_client->refdefViewAngles[PITCH] *= 0.5;

    AngleVectors(g_client->refdefViewAngles, forward, right, up);

    VectorMA(view, -128 * forwardScale, forward, view);
    VectorMA(view, -128 * sideScale, right, view);

    CG_Trace(&trace, g_client->refdef.vieworg, mins, maxs, view, g_client->predictedPlayerState.clientNum, MASK_SOLID);

    if (trace.fraction != 1.0) {
        VectorCopy(trace.endpos, view);
        view[2] += (1.0 - trace.fraction) * 32;

        CG_Trace(&trace, g_client->refdef.vieworg, mins, maxs, view, g_client->predictedPlayerState.clientNum, MASK_SOLID);
        VectorCopy(trace.endpos, view);
    }

    VectorCopy(view, g_client->refdef.vieworg);

    VectorSubtract(focusPoint, g_client->refdef.vieworg, focusPoint);
    focusDist = sqrt(focusPoint[0] * focusPoint[0] + focusPoint[1] * focusPoint[1]);
    if (focusDist < 1) {
        focusDist = 1;
    }
    g_client->refdefViewAngles[PITCH] = -180 / M_PI * atan2f(focusPoint[2], focusDist);
    g_client->refdefViewAngles[YAW] -= angle;
}

static void CG_StepOffset(void)
{
    int timeDelta;

    timeDelta = g_client->time - g_client->stepTime;
    if (timeDelta < STEP_TIME) {
        g_client->refdef.vieworg[2] -= g_client->stepChange
            * (STEP_TIME - timeDelta) / STEP_TIME;
    }
}

static void CG_OffsetFirstPersonView(void)
{
    float *origin;
    float *angles;
    float bob;
    float ratio;
    float delta;
    float speed;
    float f;
    vec3_t predictedVelocity;
    int timeDelta;

    if (g_client->snap->ps.pm_type == PM_INTERMISSION) {
        return;
    }

    origin = g_client->refdef.vieworg;
    angles = g_client->refdefViewAngles;

    if (g_client->snap->ps.stats[STAT_HEALTH] <= 0) {
        angles[ROLL] = 40;
        angles[PITCH] = -15;
        angles[YAW] = g_client->snap->ps.stats[STAT_DEAD_YAW];
        origin[2] += g_client->predictedPlayerState.viewheight;
        return;
    }

    VectorAdd(angles, g_client->kick_angles, angles);

    if (g_client->damageTime) {
        ratio = g_client->time - g_client->damageTime;
        if (ratio < DAMAGE_DEFLECT_TIME) {
            ratio /= DAMAGE_DEFLECT_TIME;
            angles[PITCH] += ratio * g_client->v_dmg_pitch;
            angles[ROLL] += ratio * g_client->v_dmg_roll;
        } else {
            ratio = 1.0 - (ratio - DAMAGE_DEFLECT_TIME) / DAMAGE_RETURN_TIME;
            if (ratio > 0) {
                angles[PITCH] += ratio * g_client->v_dmg_pitch;
                angles[ROLL] += ratio * g_client->v_dmg_roll;
            }
        }
    }

    VectorCopy(g_client->predictedPlayerState.velocity, predictedVelocity);

    delta = DotProduct(predictedVelocity, g_client->refdef.viewaxis[0]);
    angles[PITCH] += delta * 0.002f;

    delta = DotProduct(predictedVelocity, g_client->refdef.viewaxis[1]);
    angles[ROLL] -= delta * 0.005f;

    speed = g_client->xyspeed > 200 ? g_client->xyspeed : 200;

    delta = g_client->bobfracsin * speed * 0.002f;
    if (g_client->predictedPlayerState.pm_flags & PMF_DUCKED)
        delta *= 3;
    angles[PITCH] += delta;
    delta = g_client->bobfracsin * speed * 0.002f;
    if (g_client->predictedPlayerState.pm_flags & PMF_DUCKED)
        delta *= 3;
    if (g_client->bobcycle & 1)
        delta = -delta;
    angles[ROLL] += delta;

    origin[2] += g_client->predictedPlayerState.viewheight;

    timeDelta = g_client->time - g_client->duckTime;
    if (timeDelta < DUCK_TIME) {
        g_client->refdef.vieworg[2] -= g_client->duckChange
            * (DUCK_TIME - timeDelta) / DUCK_TIME;
    }

    bob = g_client->bobfracsin * g_client->xyspeed * 0.005f;
    if (bob > 6) {
        bob = 6;
    }

    origin[2] += bob;

    delta = g_client->time - g_client->landTime;
    if (delta < LAND_DEFLECT_TIME) {
        f = delta / LAND_DEFLECT_TIME;
        g_client->refdef.vieworg[2] += g_client->landChange * f;
    } else if (delta < LAND_DEFLECT_TIME + LAND_RETURN_TIME) {
        delta -= LAND_DEFLECT_TIME;
        f = 1.0 - (delta / LAND_RETURN_TIME);
        g_client->refdef.vieworg[2] += g_client->landChange * f;
    }

    CG_StepOffset();

    VectorAdd(origin, g_client->kick_origin, origin);
}

void CG_ZoomDown_f(cg_t *cg)
{
    if (cg->zoomed) {
        return;
    }
    cg->zoomed = qtrue;
    cg->zoomTime = cg->time;
}

void CG_ZoomUp_f(cg_t *cg)
{
    if (!cg->zoomed) {
        return;
    }
    cg->zoomed = qfalse;
    cg->zoomTime = cg->time;
}

static void CG_CalcFov(void)
{
    float fov_x, fov_y;
    float f;
    float s, c;

    if (g_client->predictedPlayerState.pm_type == PM_INTERMISSION) {
        fov_x = 90;
    } else {
        if (g_client->zoomed) {
            f = (g_client->time - g_client->zoomTime) * 1.0f / ZOOM_TIME;
            if (f > 1.0) {
                fov_x = 22.5;
            } else {
                fov_x = 90 + f * (22.5 - 90);
            }
        } else {
            f = (g_client->time - g_client->zoomTime) * 1.0f / ZOOM_TIME;
            if (f > 1.0) {
                fov_x = 90;
            } else {
                fov_x = 22.5 + f * (90 - 22.5);
            }
        }
    }

    _builtin_fsca((long)(fov_x * 32768.0f / 360.0f), &s, &c);
    fov_y = atan2f(g_client->refdef.height, g_client->refdef.width * c / s) * 360 / M_PI;

    g_client->refdef.fov_x = fov_x;
    g_client->refdef.fov_y = fov_y;

    if (!g_client->zoomed) {
        g_client->zoomSensitivity = 1;
    } else {
        g_client->zoomSensitivity = g_client->refdef.fov_y * 1.0f / 75.0;
    }
}

static void CG_DamageBlendBlob(void)
{
    int t;
    int maxTime;
    refEntity_t ent;

    if (!g_client->damageValue) {
        return;
    }

    maxTime = DAMAGE_TIME;
    t = g_client->time - g_client->damageTime;
    if (t <= 0 || t >= maxTime) {
        return;
    }

    memset(&ent, 0, sizeof(ent));
    ent.reType = RT_SPRITE;
    ent.renderfx = RF_FIRST_PERSON;

    VectorMA(g_client->refdef.vieworg, 8, g_client->refdef.viewaxis[0], ent.origin);
    VectorMA(ent.origin, g_client->damageX * -8, g_client->refdef.viewaxis[1], ent.origin);
    VectorMA(ent.origin, g_client->damageY * 8, g_client->refdef.viewaxis[2], ent.origin);

    ent.radius = g_client->damageValue * 3;
    ent.customShader = cgs.viewBloodShader;
    ent.shaderRGBA[0] = 255;
    ent.shaderRGBA[1] = 255;
    ent.shaderRGBA[2] = 255;
    ent.shaderRGBA[3] = 200 * (1.0 - ((float)t / maxTime));
    RE_AddRefEntityToScene(&ent);
}

static void CG_CalcViewValues(int localClient)
{
    playerState_t *ps;

    (void)localClient;
    memset(&g_client->refdef, 0, sizeof(g_client->refdef));

    g_client->refdef.width = 640;
    g_client->refdef.height = 480;

    ps = &g_client->predictedPlayerState;

    if (ps->pm_type == PM_INTERMISSION) {
        VectorCopy(ps->origin, g_client->refdef.vieworg);
        VectorCopy(ps->viewangles, g_client->refdefViewAngles);
        AnglesToAxis(g_client->refdefViewAngles, g_client->refdef.viewaxis);
        CG_CalcFov();
        return;
    }

    g_client->bobcycle = (ps->bobCycle & 128) >> 7;
    g_client->bobfracsin = fabs(sin((ps->bobCycle & 127) / 127.0 * M_PI));
    g_client->xyspeed = sqrt(ps->velocity[0] * ps->velocity[0] +
        ps->velocity[1] * ps->velocity[1]);

    VectorCopy(ps->origin, g_client->refdef.vieworg);
    VectorCopy(ps->viewangles, g_client->refdefViewAngles);

    if (cg_errorDecay->value > 0) {
        int t;
        float f;

        t = g_client->time - g_client->predictedErrorTime;
        f = (cg_errorDecay->value - t) / cg_errorDecay->value;
        if (f > 0 && f < 1) {
            VectorMA(g_client->refdef.vieworg, f, g_client->predictedError, g_client->refdef.vieworg);
        } else {
            g_client->predictedErrorTime = 0;
        }
    }

    if (g_client->renderingThirdPerson) {
        CG_OffsetThirdPersonView();
    } else {
        CG_OffsetFirstPersonView();
    }

    AnglesToAxis(g_client->refdefViewAngles, g_client->refdef.viewaxis);

    if (g_client->hyperspace) {
        g_client->refdef.rdflags |= RDF_NOWORLDMODEL | RDF_HYPERSPACE;
    }

    CG_CalcFov();
}

static void CG_PowerupTimerSounds(void)
{
    int i;
    int t;

    for (i = 0; i < MAX_POWERUPS; i++) {
        t = g_client->snap->ps.powerups[i];
        if (t <= g_client->time) {
            continue;
        }
        if (t - g_client->time >= POWERUP_BLINKS * POWERUP_BLINK_TIME) {
            continue;
        }
        if ((t - g_client->time) / POWERUP_BLINK_TIME != (t - g_client->oldTime) / POWERUP_BLINK_TIME) {
            S_StartSound(NULL, g_client->snap->ps.clientNum, CHAN_ITEM, cgs.wearOffSound);
        }
    }
}

void CG_DrawActiveFrame(int localClient, int serverTime)
{
    /* cgsCgByClientNum wraps each cg_t pointer in a struct so that the compiler uses r2 and r3 as the disc does. */
    g_client = cgsCgByClientNum[localClient].c;
    g_client->time = serverTime;

    RE_ClearScene();

    CG_ProcessSnapshots();

    if (!g_client->snap || (g_client->snap->snapFlags & SNAPFLAG_NOT_ACTIVE)) {
        return;
    }

    CL_SetUserCmdValue(g_client->localNum, g_client->weaponSelect, g_client->zoomSensitivity);

    g_client->clientFrame++;

    CG_PredictPlayerState();

    g_client->renderingThirdPerson = g_client->snap->ps.persistant[PERS_TEAM] != TEAM_SPECTATOR
        && (g_client->snap->ps.stats[STAT_HEALTH] <= 0 || g_client->thirdPerson->integer
            || clsDemoPlayback || cl_paused->integer);

    CG_CalcViewValues(localClient);

    if (!g_client->renderingThirdPerson) {
        CG_DamageBlendBlob();
    }

    if (!g_client->hyperspace) {
        CG_AddPacketEntities();
        CG_AddMarks();
        CG_AddLocalEntities();
    }
    CG_AddViewWeapon(&g_client->predictedPlayerState);

    g_client->refdef.time = g_client->time;
    Com_Memcpy(g_client->refdef.areamask, g_client->snap->areamask, sizeof(g_client->refdef.areamask));

    S_Respatialize(g_client->snap->ps.clientNum, g_client->refdef.vieworg, g_client->refdef.viewaxis);

    CG_PowerupTimerSounds();

    g_client->frametime = g_client->time - g_client->oldTime;
    if (g_client->frametime < 0) {
        g_client->frametime = 0;
    }
    g_client->oldTime = g_client->time;
    CG_AddLagometerFrameInfo();

    RE_RenderScene(&g_client->refdef);

    CG_Draw2D();
}
