/* cg_localents.c; the 1.17 local entities, with the DC cg pointer and direct renderer calls. */
#define NULL ((void *)0)
#define MAX_LOCAL_ENTITIES 512
#define ENTITYNUM_WORLD 1022
#define CHAN_AUTO 0
#define CONTENTS_SOLID 1
#define CONTENTS_NODROP 0x80000000
#define RF_LIGHTING_ORIGIN 128
#define SINK_TIME 500
#define RT_SPRITE 2
#define TR_STATIONARY 0
#define LEF_PUFF_DONT_SCALE 1
#define LEF_TUMBLE 2
#define VectorCopy(a, b) ((b)[0] = (a)[0], (b)[1] = (a)[1], (b)[2] = (a)[2])
#define VectorSubtract(a, b, c) ((c)[0] = (a)[0] - (b)[0], (c)[1] = (a)[1] - (b)[1], (c)[2] = (a)[2] - (b)[2])
#define VectorScale(v, s, o) {vec_t _s = (s); (o)[0] = (v)[0] * _s; (o)[1] = (v)[1] * _s; (o)[2] = (v)[2] * _s;}
#define VectorMA(v, s, b, o) {vec_t _s = (s); (o)[0] = (v)[0] + (b)[0] * _s; (o)[1] = (v)[1] + (b)[1] * _s; (o)[2] = (v)[2] + (b)[2] * _s;}
#define DotProduct(x, y) ((x)[0] * (y)[0] + (x)[1] * (y)[1] + (x)[2] * (y)[2])
#define random() (1.0f * rand() / 32767)

typedef int qboolean;
typedef int qhandle_t;
typedef int sfxHandle_t;
typedef unsigned char byte;
typedef float vec_t;
typedef vec_t vec3_t[3];

typedef enum {
    LE_MARK,
    LE_EXPLOSION,
    LE_SPRITE_EXPLOSION,
    LE_FRAGMENT,
    LE_MOVE_SCALE_FADE,
    LE_FALL_SCALE_FADE,
    LE_FADE_RGB,
    LE_SCALE_FADE
} leType_t;

typedef enum {
    LEMT_NONE,
    LEMT_BLOOD
} leMarkType_t;

typedef enum {
    LEBS_NONE,
    LEBS_BLOOD,
    LEBS_BRASS
} leBounceSoundType_t;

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

typedef struct localEntity_s {
    struct localEntity_s *prev, *next;
    leType_t leType;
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
    leMarkType_t leMarkType;
    leBounceSoundType_t leBounceSoundType;
    refEntity_t refEntity;
} localEntity_t;

typedef struct {
    char pad0[0x19c2c];
    int frametime;
    int time;
    char pad1[0x1a148 - 0x19c34];
    vec3_t vieworg;
} cg_t;

typedef struct {
    char pad0[0x3364];
    qhandle_t bloodTrailShader;
    char pad1[0x3370 - 0x3368];
    qhandle_t bloodMarkShader;
    char pad2[0x348c - 0x3374];
    sfxHandle_t gibBounce1Sound;
    sfxHandle_t gibBounce2Sound;
    sfxHandle_t gibBounce3Sound;
} cgs_t;

extern cg_t *g_client;
extern cgs_t g_8c17d7a0;
extern vec3_t vec3_origin;

void *memset(void *dest, int c, unsigned long count);
int rand(void);
void ErrorDrop(const char *fmt, ...);
vec_t VectorLength(const vec3_t v);
void AnglesToAxis(const vec3_t angles, vec3_t axis[3]);
void BG_EvaluateTrajectory(const trajectory_t *tr, int atTime, vec3_t result);
void BG_EvaluateTrajectoryDelta(const trajectory_t *tr, int atTime, vec3_t result);
int CM_PointContents(const vec3_t p, int model);
void CG_ImpactMark(qhandle_t markShader, const vec3_t origin, const vec3_t dir,
                   float orientation, float red, float green, float blue, float alpha,
                   qboolean alphaFade, float radius, qboolean temporary);
localEntity_t *CG_SmokePuff(const vec3_t p, const vec3_t vel, float radius,
                           float r, float g, float b, float a, float duration,
                           int startTime, int leFlags, qhandle_t hShader);
void CG_Trace(trace_t *result, const vec3_t start, const vec3_t mins, const vec3_t maxs,
                 const vec3_t end, int skipNumber, int mask);
void fn_8c050994(vec3_t origin, int entityNum, int entchannel, sfxHandle_t sfx);
void RE_AddRefEntityToScene(const refEntity_t *re);
void RE_AddDynamicLightToScene(const vec3_t org, float intensity, float r, float g, float b);

localEntity_t cg_localEntities[MAX_LOCAL_ENTITIES];
localEntity_t cg_activeLocalEntities;
localEntity_t *cg_freeLocalEntities;

void CG_InitLocalEntities(void)
{
    int i;

    memset(cg_localEntities, 0, sizeof(cg_localEntities));
    cg_activeLocalEntities.next = &cg_activeLocalEntities;
    cg_activeLocalEntities.prev = &cg_activeLocalEntities;
    cg_freeLocalEntities = cg_localEntities;
    for (i = 0; i < MAX_LOCAL_ENTITIES - 1; i++) {
        cg_localEntities[i].next = &cg_localEntities[i + 1];
    }
}

void CG_FreeLocalEntity(localEntity_t *le)
{
    if (!le->prev) {
        ErrorDrop("CG_FreeLocalEntity: not active");
    }

    le->prev->next = le->next;
    le->next->prev = le->prev;

    le->next = cg_freeLocalEntities;
    cg_freeLocalEntities = le;
}

localEntity_t *CG_AllocLocalEntity(void)
{
    localEntity_t *le;

    if (!cg_freeLocalEntities) {
        CG_FreeLocalEntity(cg_activeLocalEntities.prev);
    }

    le = cg_freeLocalEntities;
    cg_freeLocalEntities = cg_freeLocalEntities->next;

    memset(le, 0, sizeof(*le));

    le->next = cg_activeLocalEntities.next;
    le->prev = &cg_activeLocalEntities;
    cg_activeLocalEntities.next->prev = le;
    cg_activeLocalEntities.next = le;
    return le;
}

void CG_BloodTrail(localEntity_t *le)
{
    int t;
    int t2;
    int step;
    vec3_t newOrigin;
    localEntity_t *blood;

    step = 150;
    t = step * ((g_client->time - g_client->frametime + step) / step);
    t2 = step * (g_client->time / step);

    for (; t <= t2; t += step) {
        BG_EvaluateTrajectory(&le->pos, t, newOrigin);

        blood = CG_SmokePuff(newOrigin, vec3_origin,
                            20,
                            1, 1, 1, 1,
                            2000,
                            t,
                            0,
                            g_8c17d7a0.bloodTrailShader);
        blood->leType = LE_FALL_SCALE_FADE;
        blood->pos.trDelta[2] = 40;
    }
}

void CG_FragmentBounceMark(localEntity_t *le, trace_t *trace)
{
    int radius;

    if (le->leMarkType == LEMT_BLOOD) {
        radius = 16 + (rand() & 31);
        CG_ImpactMark(g_8c17d7a0.bloodMarkShader, trace->endpos, trace->plane.normal, random() * 360,
                      1, 1, 1, 1, 1, radius, 0);
    }

    le->leMarkType = LEMT_NONE;
}

void CG_FragmentBounceSound(localEntity_t *le, trace_t *trace)
{
    if (le->leBounceSoundType == LEBS_BLOOD) {
        if (rand() & 1) {
            int r = rand() & 3;
            sfxHandle_t s;

            if (r < 2) {
                s = g_8c17d7a0.gibBounce1Sound;
            } else if (r == 2) {
                s = g_8c17d7a0.gibBounce2Sound;
            } else {
                s = g_8c17d7a0.gibBounce3Sound;
            }
            fn_8c050994(trace->endpos, ENTITYNUM_WORLD, CHAN_AUTO, s);
        }
    } else if (le->leBounceSoundType == LEBS_BRASS) {
    }

    le->leBounceSoundType = LEBS_NONE;
}

void CG_ReflectVelocity(localEntity_t *le, trace_t *trace)
{
    vec3_t velocity;
    float dot;
    int hitTime;

    hitTime = g_client->time - g_client->frametime + g_client->frametime * trace->fraction;
    BG_EvaluateTrajectoryDelta(&le->pos, hitTime, velocity);
    dot = DotProduct(velocity, trace->plane.normal);
    VectorMA(velocity, -2 * dot, trace->plane.normal, le->pos.trDelta)

    VectorScale(le->pos.trDelta, le->bounceFactor, le->pos.trDelta)

    VectorCopy(trace->endpos, le->pos.trBase);
    le->pos.trTime = g_client->time;

    if (trace->allsolid ||
        (trace->plane.normal[2] > 0 &&
         (le->pos.trDelta[2] < 40 || le->pos.trDelta[2] < -g_client->frametime * le->pos.trDelta[2]))) {
        le->pos.trType = TR_STATIONARY;
    } else {
    }
}

void CG_AddFragment(localEntity_t *le)
{
    vec3_t newOrigin;
    trace_t trace;

    if (le->pos.trType == TR_STATIONARY) {
        int t;
        float oldZ;

        t = le->endTime - g_client->time;
        if (t < SINK_TIME) {
            VectorCopy(le->refEntity.origin, le->refEntity.lightingOrigin);
            le->refEntity.renderfx |= RF_LIGHTING_ORIGIN;
            oldZ = le->refEntity.origin[2];
            le->refEntity.origin[2] -= 16 * (1.0 - (float)t / SINK_TIME);
            RE_AddRefEntityToScene(&le->refEntity);
            le->refEntity.origin[2] = oldZ;
        } else {
            RE_AddRefEntityToScene(&le->refEntity);
        }
        return;
    }

    BG_EvaluateTrajectory(&le->pos, g_client->time, newOrigin);

    CG_Trace(&trace, le->refEntity.origin, NULL, NULL, newOrigin, -1, CONTENTS_SOLID);
    if (trace.fraction == 1.0) {
        VectorCopy(newOrigin, le->refEntity.origin);

        if (le->leFlags & LEF_TUMBLE) {
            vec3_t angles;

            BG_EvaluateTrajectory(&le->angles, g_client->time, angles);
            AnglesToAxis(angles, le->refEntity.axis);
        }

        RE_AddRefEntityToScene(&le->refEntity);

        if (le->leBounceSoundType == LEBS_BLOOD) {
            CG_BloodTrail(le);
        }

        return;
    }

    if (CM_PointContents(trace.endpos, 0) & CONTENTS_NODROP) {
        CG_FreeLocalEntity(le);
        return;
    }

    CG_FragmentBounceMark(le, &trace);
    CG_FragmentBounceSound(le, &trace);
    CG_ReflectVelocity(le, &trace);
    RE_AddRefEntityToScene(&le->refEntity);
}

void CG_AddFadeRGB(localEntity_t *le)
{
    refEntity_t *re;
    float c;

    re = &le->refEntity;

    c = (le->endTime - g_client->time) * le->lifeRate;
    c *= 0xff;

    re->shaderRGBA[0] = le->color[0] * c;
    re->shaderRGBA[1] = le->color[1] * c;
    re->shaderRGBA[2] = le->color[2] * c;
    re->shaderRGBA[3] = le->color[3] * c;

    RE_AddRefEntityToScene(re);
}

static void CG_AddMoveScaleFade(localEntity_t *le)
{
    refEntity_t *re;
    float c;
    vec3_t delta;
    float len;

    re = &le->refEntity;

    c = (le->endTime - g_client->time) * le->lifeRate;

    re->shaderRGBA[3] = 0xff * c * le->color[3];

    if (!(le->leFlags & LEF_PUFF_DONT_SCALE)) {
        re->radius = le->radius * (1.0 - c) + 8;
    }

    BG_EvaluateTrajectory(&le->pos, g_client->time, re->origin);

    VectorSubtract(re->origin, g_client->vieworg, delta);
    len = VectorLength(delta);
    if (len < le->radius) {
        CG_FreeLocalEntity(le);
        return;
    }

    RE_AddRefEntityToScene(re);
}

static void CG_AddScaleFade(localEntity_t *le)
{
    refEntity_t *re;
    float c;
    vec3_t delta;
    float len;

    re = &le->refEntity;

    c = (le->endTime - g_client->time) * le->lifeRate;

    re->shaderRGBA[3] = 0xff * c * le->color[3];
    re->radius = le->radius * (1.0 - c) + 8;

    VectorSubtract(re->origin, g_client->vieworg, delta);
    len = VectorLength(delta);
    if (len < le->radius) {
        CG_FreeLocalEntity(le);
        return;
    }

    RE_AddRefEntityToScene(re);
}

static void CG_AddFallScaleFade(localEntity_t *le)
{
    refEntity_t *re;
    float c;
    vec3_t delta;
    float len;

    re = &le->refEntity;

    c = (le->endTime - g_client->time) * le->lifeRate;

    re->shaderRGBA[3] = 0xff * c * le->color[3];

    re->origin[2] = le->pos.trBase[2] - (1.0 - c) * le->pos.trDelta[2];

    re->radius = le->radius * (1.0 - c) + 16;

    VectorSubtract(re->origin, g_client->vieworg, delta);
    len = VectorLength(delta);
    if (len < le->radius) {
        CG_FreeLocalEntity(le);
        return;
    }

    RE_AddRefEntityToScene(re);
}

static void CG_AddExplosion(localEntity_t *ex)
{
    refEntity_t *ent;

    ent = &ex->refEntity;

    RE_AddRefEntityToScene(ent);

    if (ex->light) {
        float light;

        light = (float)(g_client->time - ex->startTime) / (ex->endTime - ex->startTime);
        if (light < 0.5) {
            light = 1.0;
        } else {
            light = 1.0 - (light - 0.5) * 2;
        }
        light = ex->light * light;
        RE_AddDynamicLightToScene(ent->origin, light, ex->lightColor[0], ex->lightColor[1], ex->lightColor[2]);
    }
}

static void CG_AddSpriteExplosion(localEntity_t *le)
{
    refEntity_t re;
    float c;

    re = le->refEntity;

    c = (le->endTime - g_client->time) / (float)(le->endTime - le->startTime);
    if (c > 1) {
        c = 1.0;
    }

    re.shaderRGBA[0] = 0xff;
    re.shaderRGBA[1] = 0xff;
    re.shaderRGBA[2] = 0xff;
    re.shaderRGBA[3] = 0xff * c * 0.33;

    re.reType = RT_SPRITE;
    re.radius = 42 * (1.0 - c) + 30;

    RE_AddRefEntityToScene(&re);

    if (le->light) {
        float light;

        light = (float)(g_client->time - le->startTime) / (le->endTime - le->startTime);
        if (light < 0.5) {
            light = 1.0;
        } else {
            light = 1.0 - (light - 0.5) * 2;
        }
        light = le->light * light;
        RE_AddDynamicLightToScene(re.origin, light, le->lightColor[0], le->lightColor[1], le->lightColor[2]);
    }
}

void CG_AddLocalEntities(void)
{
    localEntity_t *le, *next;

    le = cg_activeLocalEntities.prev;
    for (; le != &cg_activeLocalEntities; le = next) {
        next = le->prev;

        if (g_client->time >= le->endTime) {
            CG_FreeLocalEntity(le);
            continue;
        }
        switch (le->leType) {
        default:
            ErrorDrop("Bad leType: %i", le->leType);
            break;

        case LE_MARK:
            break;

        case LE_SPRITE_EXPLOSION:
            CG_AddSpriteExplosion(le);
            break;

        case LE_EXPLOSION:
            CG_AddExplosion(le);
            break;

        case LE_FRAGMENT:
            CG_AddFragment(le);
            break;

        case LE_MOVE_SCALE_FADE:
            CG_AddMoveScaleFade(le);
            break;

        case LE_FADE_RGB:
            CG_AddFadeRGB(le);
            break;

        case LE_FALL_SCALE_FADE:
            CG_AddFallScaleFade(le);
            break;

        case LE_SCALE_FADE:
            CG_AddScaleFade(le);
            break;
        }
    }
}
