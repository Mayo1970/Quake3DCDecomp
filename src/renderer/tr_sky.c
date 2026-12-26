/* tr_sky.c; the DC renderer sky: polygon clipping onto the sky box, cloud layers and the box draw. */
#ifdef __GNUC__
/* Host build only: the DC library prototypes differ. */
#pragma GCC diagnostic ignored "-Wbuiltin-declaration-mismatch"
#endif
#define NULL ((void *)0)

#define ERR_DROP 1

#define SKY_SUBDIVISIONS 8
#define HALF_SKY_SUBDIVISIONS (SKY_SUBDIVISIONS / 2)
#define SHADER_MAX_VERTEXES 1000
#define SHADER_MAX_INDEXES (6 * SHADER_MAX_VERTEXES)
#define MAX_SHADER_STAGES 8

#define ON_EPSILON 0.1f
#define MAX_CLIP_VERTS 64

#define SIDE_FRONT 0
#define SIDE_BACK 1
#define SIDE_ON 2

#define GL_TRIANGLE_STRIP 5

typedef float vec_t;
typedef vec_t vec2_t[2];
typedef vec_t vec3_t[3];
typedef vec_t vec4_t[4];
typedef unsigned char byte;
typedef unsigned char color4ub_t[4];
typedef int qboolean;

typedef struct image_s image_t;

typedef struct {
    float cloudHeight;
    image_t *outerbox[6];
    image_t *innerbox[6];
} skyParms_t;

typedef struct {
    char pad0[104];
    skyParms_t sky;
} shader_t;

typedef struct shaderStage_s shaderStage_t;

typedef struct {
    unsigned indexes[SHADER_MAX_INDEXES];
    vec4_t xyz[SHADER_MAX_VERTEXES];
    vec4_t normal[SHADER_MAX_VERTEXES];
    vec2_t texCoords[SHADER_MAX_VERTEXES][2];
    color4ub_t vertexColors[SHADER_MAX_VERTEXES];
    int vertexDlightBits[SHADER_MAX_VERTEXES];
    char svars[20000];
    shader_t *shader;
    int fogNum;
    int dlightBits;
    int numIndexes;
    int numVertexes;
    int numPasses;
    void (*currentStageIteratorFunc)(void);
    shaderStage_t **xstages;
} shaderCommands_t;

typedef struct {
    vec3_t origin;
    vec3_t axis[3];
    vec3_t viewOrigin;
    float modelMatrix[16];
} orientationr_t;

typedef struct {
    orientationr_t or;
    orientationr_t world;
    char pad248[240];
    float zFar;
} viewParms_t;

typedef struct {
    char pad0[132];
    float floatTime;
    char pad136[288];
} trRefdef_t;

typedef struct {
    trRefdef_t refdef;
    viewParms_t viewParms;
    char pad916[180];
    int skyRenderedThisView;
} backEndState_t;

extern backEndState_t g_8c3ef03c;
#define backEnd g_8c3ef03c
extern shaderCommands_t g_8c4b49e0;
#define tess g_8c4b49e0

extern vec3_t vec3_origin;

void Com_Error(int code, const char *fmt, ...);
vec_t VectorNormalize(vec3_t v);
float fn_8c0b72a0(float x);
float ceil(float x);
float fn_8c0b7148(float x);
float _builtin_fabsf(float x);
float _builtin_sqrtf(float x);
void GL_Bind(image_t *image);
void GL_State(unsigned long stateBits);
void GL_Cull(int cullType);
void fn_8c05630c(int mode);
void fn_8c056f02(const float *v);
void fn_8c0573a4(const float *v);
void fn_8c056794(void);
void fn_8c056c9e(void);
void fn_8c056c70(void);
void fn_8c057224(float x, float y, float z);
void fn_8c056d1e(float x, float y, float z);
void fn_8c088478(void);

#define floor fn_8c0b72a0
#define Q_acos fn_8c0b7148
#define fabs _builtin_fabsf
#define sqrt _builtin_sqrtf
#define qglBegin fn_8c05630c
#define qglTexCoord2fv fn_8c056f02
#define qglVertex3fv fn_8c0573a4
#define qglEnd fn_8c056794
#define qglPushMatrix fn_8c056c9e
#define qglPopMatrix fn_8c056c70
#define qglTranslatef fn_8c057224
#define RB_StageIteratorGeneric fn_8c088478

#define DotProduct(x, y) ((x)[0] * (y)[0] + (x)[1] * (y)[1] + (x)[2] * (y)[2])
#define VectorSubtract(a, b, c) ((c)[0] = (a)[0] - (b)[0], (c)[1] = (a)[1] - (b)[1], (c)[2] = (a)[2] - (b)[2])
#define VectorAdd(a, b, c) ((c)[0] = (a)[0] + (b)[0], (c)[1] = (a)[1] + (b)[1], (c)[2] = (a)[2] + (b)[2])
#define VectorCopy(a, b) ((b)[0] = (a)[0], (b)[1] = (a)[1], (b)[2] = (a)[2])
#define VectorScale(v, s, o) {vec_t _s = (s); (o)[0] = (v)[0] * _s; (o)[1] = (v)[1] * _s; (o)[2] = (v)[2] * _s;}

static int sky_texorder[6] = {0, 2, 1, 3, 4, 5};

static float s_cloudTexCoords[6][SKY_SUBDIVISIONS + 1][SKY_SUBDIVISIONS + 1][2];
static float s_cloudTexP[6][SKY_SUBDIVISIONS + 1][SKY_SUBDIVISIONS + 1];

static vec3_t sky_clip[6] = {
    {1, 1, 0},
    {1, -1, 0},
    {0, -1, 1},
    {0, 1, 1},
    {1, 0, 1},
    {-1, 0, 1}
};

static float sky_mins[2][6], sky_maxs[2][6];
static float sky_min, sky_max;

static void AddSkyPolygon(int nump, vec3_t vecs)
{
    int i, j;
    vec3_t v, av;
    float s, t, dv;
    int axis;
    float *vp;
    static int vec_to_st[6][3] = {
        {-2, 3, 1},
        {2, 3, -1},

        {1, 3, 2},
        {-1, 3, -2},

        {-2, -1, 3},
        {-2, 1, -3}
    };

    VectorCopy(vec3_origin, v);
    for (i = 0, vp = vecs; i < nump; i++, vp += 3) {
        VectorAdd(vp, v, v);
    }
    av[0] = fabs(v[0]);
    av[1] = fabs(v[1]);
    av[2] = fabs(v[2]);
    if (av[0] > av[1] && av[0] > av[2]) {
        if (v[0] < 0)
            axis = 1;
        else
            axis = 0;
    } else if (av[1] > av[2] && av[1] > av[0]) {
        if (v[1] < 0)
            axis = 3;
        else
            axis = 2;
    } else {
        if (v[2] < 0)
            axis = 5;
        else
            axis = 4;
    }

    for (i = 0; i < nump; i++, vecs += 3) {
        j = vec_to_st[axis][2];
        if (j > 0)
            dv = vecs[j - 1];
        else
            dv = -vecs[-j - 1];
        if (dv < 0.001)
            continue;
        j = vec_to_st[axis][0];
        if (j < 0)
            s = -vecs[-j - 1] / dv;
        else
            s = vecs[j - 1] / dv;
        j = vec_to_st[axis][1];
        if (j < 0)
            t = -vecs[-j - 1] / dv;
        else
            t = vecs[j - 1] / dv;

        if (s < sky_mins[0][axis])
            sky_mins[0][axis] = s;
        if (t < sky_mins[1][axis])
            sky_mins[1][axis] = t;
        if (s > sky_maxs[0][axis])
            sky_maxs[0][axis] = s;
        if (t > sky_maxs[1][axis])
            sky_maxs[1][axis] = t;
    }
}

static void ClipSkyPolygon(int nump, vec3_t vecs, int stage)
{
    float *norm;
    float *v;
    qboolean front, back;
    float d, e;
    float dists[MAX_CLIP_VERTS];
    int sides[MAX_CLIP_VERTS];
    vec3_t newv[2][MAX_CLIP_VERTS];
    int newc[2];
    int i, j;

    if (nump > MAX_CLIP_VERTS - 2)
        Com_Error(ERR_DROP, "ClipSkyPolygon: MAX_CLIP_VERTS");
    if (stage == 6) {
        AddSkyPolygon(nump, vecs);
        return;
    }

    front = back = 0;
    norm = sky_clip[stage];
    for (i = 0, v = vecs; i < nump; i++, v += 3) {
        d = DotProduct(v, norm);
        if (d > ON_EPSILON) {
            front = 1;
            sides[i] = SIDE_FRONT;
        } else if (d < -ON_EPSILON) {
            back = 1;
            sides[i] = SIDE_BACK;
        } else
            sides[i] = SIDE_ON;
        dists[i] = d;
    }

    if (!front || !back) {
        ClipSkyPolygon(nump, vecs, stage + 1);
        return;
    }

    sides[i] = sides[0];
    dists[i] = dists[0];
    VectorCopy(vecs, (vecs + (i * 3)));
    newc[0] = newc[1] = 0;

    for (i = 0, v = vecs; i < nump; i++, v += 3) {
        switch (sides[i]) {
        case SIDE_FRONT:
            VectorCopy(v, newv[0][newc[0]]);
            newc[0]++;
            break;
        case SIDE_BACK:
            VectorCopy(v, newv[1][newc[1]]);
            newc[1]++;
            break;
        case SIDE_ON:
            VectorCopy(v, newv[0][newc[0]]);
            newc[0]++;
            VectorCopy(v, newv[1][newc[1]]);
            newc[1]++;
            break;
        }

        if (sides[i] == SIDE_ON || sides[i + 1] == SIDE_ON || sides[i + 1] == sides[i])
            continue;

        d = dists[i] / (dists[i] - dists[i + 1]);
        for (j = 0; j < 3; j++) {
            e = v[j] + d * (v[j + 3] - v[j]);
            newv[0][newc[0]][j] = e;
            newv[1][newc[1]][j] = e;
        }
        newc[0]++;
        newc[1]++;
    }

    ClipSkyPolygon(newc[0], newv[0][0], stage + 1);
    ClipSkyPolygon(newc[1], newv[1][0], stage + 1);
}

void RB_ClipSkyPolygons(shaderCommands_t *input)
{
    vec3_t p[5];
    int i, j;

    for (i = 0; i < 6; i++) {
        sky_mins[0][i] = sky_mins[1][i] = 9999;
        sky_maxs[0][i] = sky_maxs[1][i] = -9999;
    }

    for (i = 0; i < input->numIndexes; i += 3) {
        for (j = 0; j < 3; j++) {
            VectorSubtract(input->xyz[input->indexes[i + j]],
                backEnd.viewParms.or.origin,
                p[j]);
        }
        ClipSkyPolygon(3, p[0], 0);
    }
}

static void MakeSkyVec(float s, float t, int axis, float outSt[2], vec3_t outXYZ)
{
    static int st_to_vec[6][3] = {
        {3, -1, 2},
        {-3, 1, 2},

        {1, 3, 2},
        {-1, -3, 2},

        {-2, -1, 3},
        {2, -1, -3}
    };

    vec3_t b;
    int j, k;
    float boxSize;

    boxSize = 16384;
    b[0] = s * boxSize;
    b[1] = t * boxSize;
    b[2] = boxSize;

    for (j = 0; j < 3; j++) {
        k = st_to_vec[axis][j];
        if (k < 0) {
            outXYZ[j] = -b[-k - 1];
        } else {
            outXYZ[j] = b[k - 1];
        }
    }

    s = (s + 1) * 0.5;
    t = (t + 1) * 0.5;

    if (s < sky_min) {
        s = sky_min;
    } else if (s > sky_max) {
        s = sky_max;
    }
    if (t < sky_min) {
        t = sky_min;
    } else if (t > sky_max) {
        t = sky_max;
    }

    t = 1.0 - t;

    if (outSt) {
        outSt[0] = s;
        outSt[1] = t;
    }
}

static vec3_t s_skyPoints[SKY_SUBDIVISIONS + 1][SKY_SUBDIVISIONS + 1];
static float s_skyTexCoords[SKY_SUBDIVISIONS + 1][SKY_SUBDIVISIONS + 1][2];
static vec3_t s_boxPoints[6][4];
static float s_boxTexCoords[6][4][2];

static void DrawSkyBox(shader_t *shader)
{
    int i, j;

    for (i = 0; i < 6; i++) {
        int side = sky_texorder[i];

        GL_Bind(shader->sky.outerbox[side]);

        qglBegin(GL_TRIANGLE_STRIP);
        for (j = 0; j < 4; j++) {
            qglTexCoord2fv(s_boxTexCoords[side][j]);
            qglVertex3fv(s_boxPoints[side][j]);
        }
        qglEnd();
    }
}

void fn_8c08dd98(void)
{
    int i;

    sky_min = 1.0 / 1024;
    sky_max = 1023.0 / 1024;

    for (i = 0; i < 6; i++) {
        int side = sky_texorder[i];

        MakeSkyVec(-1, -1, i, s_boxTexCoords[side][0], s_boxPoints[side][0]);
        MakeSkyVec(-1, 1, i, s_boxTexCoords[side][1], s_boxPoints[side][1]);
        MakeSkyVec(1, -1, i, s_boxTexCoords[side][2], s_boxPoints[side][2]);
        MakeSkyVec(1, 1, i, s_boxTexCoords[side][3], s_boxPoints[side][3]);
    }
}

static void FillCloudySkySide(const int mins[2], const int maxs[2], qboolean addIndexes)
{
    int s, t;
    int vertexStart = tess.numVertexes;
    int tHeight, sWidth;

    tHeight = maxs[1] - mins[1] + 1;
    sWidth = maxs[0] - mins[0] + 1;

    for (t = mins[1] + HALF_SKY_SUBDIVISIONS; t <= maxs[1] + HALF_SKY_SUBDIVISIONS; t++) {
        for (s = mins[0] + HALF_SKY_SUBDIVISIONS; s <= maxs[0] + HALF_SKY_SUBDIVISIONS; s++) {
            VectorAdd(s_skyPoints[t][s], backEnd.viewParms.or.origin, tess.xyz[tess.numVertexes]);
            tess.texCoords[tess.numVertexes][0][0] = s_skyTexCoords[t][s][0];
            tess.texCoords[tess.numVertexes][0][1] = s_skyTexCoords[t][s][1];

            tess.numVertexes++;

            if (tess.numVertexes >= SHADER_MAX_VERTEXES) {
                Com_Error(ERR_DROP, "SHADER_MAX_VERTEXES hit in FillCloudySkySide()\n");
            }
        }
    }

    if (addIndexes) {
        for (t = 0; t < tHeight - 1; t++) {
            for (s = 0; s < sWidth - 1; s++) {
                tess.indexes[tess.numIndexes] = vertexStart + s + t * (sWidth);
                tess.numIndexes++;
                tess.indexes[tess.numIndexes] = vertexStart + s + (t + 1) * (sWidth);
                tess.numIndexes++;
                tess.indexes[tess.numIndexes] = vertexStart + s + 1 + t * (sWidth);
                tess.numIndexes++;

                tess.indexes[tess.numIndexes] = vertexStart + s + (t + 1) * (sWidth);
                tess.numIndexes++;
                tess.indexes[tess.numIndexes] = vertexStart + s + 1 + (t + 1) * (sWidth);
                tess.numIndexes++;
                tess.indexes[tess.numIndexes] = vertexStart + s + 1 + t * (sWidth);
                tess.numIndexes++;
            }
        }
    }
}

static void FillCloudBox(const shader_t *shader, int stage)
{
    int i;

    (void)shader;
    for (i = 0; i < 6; i++) {
        int sky_mins_subd[2], sky_maxs_subd[2];
        int s, t;
        float MIN_T;

        MIN_T = -HALF_SKY_SUBDIVISIONS;

        if (i == 5)
            continue;

        sky_mins[0][i] = floor(sky_mins[0][i] * HALF_SKY_SUBDIVISIONS) / HALF_SKY_SUBDIVISIONS;
        sky_mins[1][i] = floor(sky_mins[1][i] * HALF_SKY_SUBDIVISIONS) / HALF_SKY_SUBDIVISIONS;
        sky_maxs[0][i] = ceil(sky_maxs[0][i] * HALF_SKY_SUBDIVISIONS) / HALF_SKY_SUBDIVISIONS;
        sky_maxs[1][i] = ceil(sky_maxs[1][i] * HALF_SKY_SUBDIVISIONS) / HALF_SKY_SUBDIVISIONS;

        if ((sky_mins[0][i] >= sky_maxs[0][i]) ||
            (sky_mins[1][i] >= sky_maxs[1][i])) {
            continue;
        }

        sky_mins_subd[0] = sky_mins[0][i] * HALF_SKY_SUBDIVISIONS;
        sky_mins_subd[1] = sky_mins[1][i] * HALF_SKY_SUBDIVISIONS;
        sky_maxs_subd[0] = sky_maxs[0][i] * HALF_SKY_SUBDIVISIONS;
        sky_maxs_subd[1] = sky_maxs[1][i] * HALF_SKY_SUBDIVISIONS;

        if (sky_mins_subd[0] < -HALF_SKY_SUBDIVISIONS)
            sky_mins_subd[0] = -HALF_SKY_SUBDIVISIONS;
        else if (sky_mins_subd[0] > HALF_SKY_SUBDIVISIONS)
            sky_mins_subd[0] = HALF_SKY_SUBDIVISIONS;
        if (sky_mins_subd[1] < MIN_T)
            sky_mins_subd[1] = MIN_T;
        else if (sky_mins_subd[1] > HALF_SKY_SUBDIVISIONS)
            sky_mins_subd[1] = HALF_SKY_SUBDIVISIONS;

        if (sky_maxs_subd[0] < -HALF_SKY_SUBDIVISIONS)
            sky_maxs_subd[0] = -HALF_SKY_SUBDIVISIONS;
        else if (sky_maxs_subd[0] > HALF_SKY_SUBDIVISIONS)
            sky_maxs_subd[0] = HALF_SKY_SUBDIVISIONS;
        if (sky_maxs_subd[1] < MIN_T)
            sky_maxs_subd[1] = MIN_T;
        else if (sky_maxs_subd[1] > HALF_SKY_SUBDIVISIONS)
            sky_maxs_subd[1] = HALF_SKY_SUBDIVISIONS;

        for (t = sky_mins_subd[1] + HALF_SKY_SUBDIVISIONS; t <= sky_maxs_subd[1] + HALF_SKY_SUBDIVISIONS; t++) {
            for (s = sky_mins_subd[0] + HALF_SKY_SUBDIVISIONS; s <= sky_maxs_subd[0] + HALF_SKY_SUBDIVISIONS; s++) {
                MakeSkyVec((s - HALF_SKY_SUBDIVISIONS) / (float)HALF_SKY_SUBDIVISIONS,
                    (t - HALF_SKY_SUBDIVISIONS) / (float)HALF_SKY_SUBDIVISIONS,
                    i,
                    NULL,
                    s_skyPoints[t][s]);

                s_skyTexCoords[t][s][0] = s_cloudTexCoords[i][t][s][0];
                s_skyTexCoords[t][s][1] = s_cloudTexCoords[i][t][s][1];
            }
        }

        FillCloudySkySide(sky_mins_subd, sky_maxs_subd, (stage == 0));
    }
}

void R_BuildCloudData(shaderCommands_t *input)
{
    int i;
    shader_t *shader;

    shader = input->shader;

    sky_min = 1.0 / 256.0f;
    sky_max = 255.0 / 256.0f;

    tess.numIndexes = 0;
    tess.numVertexes = 0;

    for (i = 0; i < MAX_SHADER_STAGES; i++) {
        if (!tess.xstages[i]) {
            break;
        }
        FillCloudBox(input->shader, i);
    }
}

#define SQR(a) ((a) * (a))

void R_InitSkyTexCoords(float heightCloud)
{
    int i, s, t;
    float radiusWorld = 4096;
    float p;
    float sRad, tRad;
    vec3_t skyVec;
    vec3_t v;

    backEnd.viewParms.zFar = 1024;

    for (i = 0; i < 6; i++) {
        for (t = 0; t <= SKY_SUBDIVISIONS; t++) {
            for (s = 0; s <= SKY_SUBDIVISIONS; s++) {
                MakeSkyVec((s - HALF_SKY_SUBDIVISIONS) / (float)HALF_SKY_SUBDIVISIONS,
                    (t - HALF_SKY_SUBDIVISIONS) / (float)HALF_SKY_SUBDIVISIONS,
                    i,
                    NULL,
                    skyVec);

                p = (1.0f / (2 * DotProduct(skyVec, skyVec))) *
                    (-2 * skyVec[2] * radiusWorld +
                     2 * sqrt(SQR(skyVec[2]) * SQR(radiusWorld) +
                              2 * SQR(skyVec[0]) * radiusWorld * heightCloud +
                              SQR(skyVec[0]) * SQR(heightCloud) +
                              2 * SQR(skyVec[1]) * radiusWorld * heightCloud +
                              SQR(skyVec[1]) * SQR(heightCloud) +
                              2 * SQR(skyVec[2]) * radiusWorld * heightCloud +
                              SQR(skyVec[2]) * SQR(heightCloud)));

                s_cloudTexP[i][t][s] = p;

                VectorScale(skyVec, p, v);
                v[2] += radiusWorld;

                VectorNormalize(v);

                sRad = Q_acos(v[0]);
                tRad = Q_acos(v[1]);

                s_cloudTexCoords[i][t][s][0] = sRad;
                s_cloudTexCoords[i][t][s][1] = tRad;
            }
        }
    }
}

void RB_StageIteratorSky(void)
{
    if (tess.shader->sky.outerbox[0]) {
        qglPushMatrix();
        GL_State(0);
        GL_Cull(0);
        qglTranslatef(backEnd.viewParms.or.origin[0], backEnd.viewParms.or.origin[1], backEnd.viewParms.or.origin[2]);
        fn_8c056d1e(backEnd.refdef.floatTime * 2.5f, 0, backEnd.refdef.floatTime * 1.2f);
        DrawSkyBox(tess.shader);
        qglPopMatrix();
    } else if (tess.shader->sky.cloudHeight) {
        RB_ClipSkyPolygons(&tess);
        R_BuildCloudData(&tess);
        RB_StageIteratorGeneric();
    }

    backEnd.skyRenderedThisView = 1;
}
