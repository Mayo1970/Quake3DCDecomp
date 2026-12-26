/* tr_shade_calc.c; the DC deform, colour and texture coordinate generators. */
#ifdef __GNUC__
/* Host build only: the DC library prototypes differ. */
#pragma GCC diagnostic ignored "-Wbuiltin-declaration-mismatch"
#endif
#define NULL ((void *)0)

#define ERR_DROP 1

#define SHADER_MAX_VERTEXES 1000
#define SHADER_MAX_INDEXES (6 * SHADER_MAX_VERTEXES)

#define FUNCTABLE_SIZE 1024
#define FUNCTABLE_MASK (FUNCTABLE_SIZE - 1)

#define GF_NONE 0
#define GF_SIN 1
#define GF_SQUARE 2
#define GF_TRIANGLE 3
#define GF_SAWTOOTH 4
#define GF_INVERSE_SAWTOOTH 5
#define GF_NOISE 6

#define DEFORM_NONE 0
#define DEFORM_WAVE 1
#define DEFORM_NORMALS 2
#define DEFORM_BULGE 3
#define DEFORM_MOVE 4
#define DEFORM_PROJECTION_SHADOW 5
#define DEFORM_AUTOSPRITE 6
#define DEFORM_AUTOSPRITE2 7
#define DEFORM_TEXT0 8
#define DEFORM_TEXT1 9
#define DEFORM_TEXT2 10
#define DEFORM_TEXT3 11
#define DEFORM_TEXT4 12
#define DEFORM_TEXT5 13
#define DEFORM_TEXT6 14
#define DEFORM_TEXT7 15

#define M_PI 3.14159265358979323846

typedef float vec_t;
typedef vec_t vec2_t[2];
typedef vec_t vec3_t[3];
typedef vec_t vec4_t[4];
typedef unsigned char byte;
typedef unsigned char color4ub_t[4];
typedef int qboolean;
typedef int genFunc_t;

typedef struct {
    genFunc_t func;
    float base;
    float amplitude;
    float phase;
    float frequency;
} waveForm_t;

typedef struct {
    int deformation;
    vec3_t moveVector;
    waveForm_t deformationWave;
    float deformationSpread;
    float bulgeWidth;
    float bulgeHeight;
    float bulgeSpeed;
} deformStage_t;

typedef struct {
    int type;
    waveForm_t wave;
    float matrix[2][2];
    float translate[2];
    float scale[2];
    float scroll[2];
    float rotateSpeed;
} texModInfo_t;

typedef struct {
    char name[184];
    int numDeforms;
    deformStage_t deforms[3];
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
    int pad0[29];
    byte shaderRGBA[4];
    int pad120[5];
} refEntity_t;

typedef struct {
    refEntity_t e;
    float axisLength;
    qboolean needDlights;
    qboolean lightingCalculated;
    vec3_t lightDir;
    vec3_t ambientLight;
    int ambientLightInt;
    vec3_t directedLight;
} trRefEntity_t;

typedef struct {
    vec3_t origin;
    vec3_t axis[3];
    vec3_t viewOrigin;
    float modelMatrix[16];
} orientationr_t;

typedef struct {
    orientationr_t or;
    orientationr_t world;
    int pad248[4];
    int isMirror;
} viewParms_t;

typedef struct {
    int pad0[22];
    int time;
    int pad92[10];
    float floatTime;
    char text[8][32];
    int pad392[8];
} trRefdef_t;

typedef struct {
    trRefdef_t refdef;
    viewParms_t viewParms;
    char pad692[224];
    orientationr_t or;
    char pad1040[52];
    trRefEntity_t *currentEntity;
} backEndState_t;

typedef struct {
    int pad0[8];
    float tcScale;
    int pad36[4];
    qboolean hasSurface;
    float surface[4];
} fog_t;

typedef struct {
    char pad0[184];
    fog_t *fogs;
} world_t;

typedef struct {
    int pad0[7];
    world_t *world;
    char pad32[1088];
    trRefEntity_t worldEntity;
    char pad1312[504];
    float identityLight;
    char pad1820[25248];
    float sinTable[FUNCTABLE_SIZE];
    float squareTable[FUNCTABLE_SIZE];
    float triangleTable[FUNCTABLE_SIZE];
    float sawToothTable[FUNCTABLE_SIZE];
    float inverseSawToothTable[FUNCTABLE_SIZE];
} trGlobals_t;

extern backEndState_t g_8c3ef03c;
#define backEnd g_8c3ef03c
extern shaderCommands_t g_8c4b49e0;
#define tess g_8c4b49e0
extern trGlobals_t g_8c4a83ec;
#define tr g_8c4a83ec

extern vec3_t vec3_origin;

void Com_Error(int code, const char *fmt, ...);
void Com_DPrintf(const char *fmt, ...);
vec_t VectorNormalize(vec3_t v);
vec_t VectorNormalize2(const vec3_t v, vec3_t out);
vec_t VectorLength(const vec3_t v);
void CrossProduct(const vec3_t v1, const vec3_t v2, vec3_t cross);
int strlen(const char *s);
float R_NoiseGet4f(float x, float y, float z, float t);
float R_FogFactor(float s, float t);
float fn_8c0b72a0(float x);
void RB_AddQuadStampExt(vec3_t origin, vec3_t left, vec3_t up, byte *color, float s1, float t1, float s2, float t2);
void RB_AddQuadStamp(vec3_t origin, vec3_t left, vec3_t up, byte *color);
float _builtin_fsrra(float x);
float _builtin_sqrtf(float x);
#define sqrt _builtin_sqrtf

#define floor fn_8c0b72a0
#define VectorNormalizeFast(v) VectorNormalize2(v, v)

#define DotProduct(x, y) ((x)[0] * (y)[0] + (x)[1] * (y)[1] + (x)[2] * (y)[2])
#define VectorSubtract(a, b, c) ((c)[0] = (a)[0] - (b)[0], (c)[1] = (a)[1] - (b)[1], (c)[2] = (a)[2] - (b)[2])
#define VectorAdd(a, b, c) ((c)[0] = (a)[0] + (b)[0], (c)[1] = (a)[1] + (b)[1], (c)[2] = (a)[2] + (b)[2])
#define VectorCopy(a, b) ((b)[0] = (a)[0], (b)[1] = (a)[1], (b)[2] = (a)[2])
#define VectorClear(a) ((a)[0] = (a)[1] = (a)[2] = 0)
#define VectorScale(v, s, o) {vec_t _s = (s); (o)[0] = (v)[0] * _s; (o)[1] = (v)[1] * _s; (o)[2] = (v)[2] * _s;}
#define VectorMA(v, s, b, o) {vec_t _s = (s); (o)[0] = (v)[0] + (b)[0] * _s; (o)[1] = (v)[1] + (b)[1] * _s; (o)[2] = (v)[2] + (b)[2] * _s;}

#define WAVEVALUE(table, base, amplitude, phase, freq) ((base) + table[(int)((((phase) + backEnd.refdef.floatTime * (freq)) * FUNCTABLE_SIZE)) & FUNCTABLE_MASK] * (amplitude))

void RB_CalcTransformTexCoords(const texModInfo_t *tmi, float *st);
void RB_CalcDeformNormals(deformStage_t *ds);
void RB_CalcDeformVertexes(deformStage_t *ds);

static float *TableForFunc(genFunc_t func)
{
    switch (func) {
    case GF_SIN:
        return tr.sinTable;
    case GF_TRIANGLE:
        return tr.triangleTable;
    case GF_SQUARE:
        return tr.squareTable;
    case GF_SAWTOOTH:
        return tr.sawToothTable;
    case GF_INVERSE_SAWTOOTH:
        return tr.inverseSawToothTable;
    case GF_NONE:
    default:
        break;
    }

    Com_Error(ERR_DROP, "TableForFunc called with invalid function '%d' in shader '%s'\n", func, tess.shader->name);
    return NULL;
}

float EvalWaveForm(const waveForm_t *wf)
{
    float *table;

    table = TableForFunc(wf->func);

    return WAVEVALUE(table, wf->base, wf->amplitude, wf->phase, wf->frequency);
}

float EvalWaveFormClamped(const waveForm_t *wf)
{
    float glow = EvalWaveForm(wf);

    if (glow < 0) {
        return 0;
    }

    if (glow > 1) {
        return 1;
    }

    return glow;
}

void RB_CalcStretchTexCoords(const waveForm_t *wf, float *st)
{
    float p;
    texModInfo_t tmi;

    p = 1.0f / EvalWaveForm(wf);

    tmi.matrix[0][0] = p;
    tmi.matrix[1][0] = 0;
    tmi.translate[0] = 0.5f - 0.5f * p;

    tmi.matrix[0][1] = 0;
    tmi.matrix[1][1] = p;
    tmi.translate[1] = 0.5f - 0.5f * p;

    RB_CalcTransformTexCoords(&tmi, st);
}

void RB_CalcDeformVertexes(deformStage_t *ds)
{
    int i;
    vec3_t offset;
    float scale;
    float *xyz = (float *)tess.xyz;
    float *normal = (float *)tess.normal;
    float *table;

    if (ds->deformationWave.frequency == 0) {
        scale = EvalWaveForm(&ds->deformationWave);

        for (i = 0; i < tess.numVertexes; i++, xyz += 4, normal += 4) {
            VectorScale(normal, scale, offset);

            xyz[0] += offset[0];
            xyz[1] += offset[1];
            xyz[2] += offset[2];
        }
    } else {
        table = TableForFunc(ds->deformationWave.func);

        for (i = 0; i < tess.numVertexes; i++, xyz += 4, normal += 4) {
            float off = (xyz[0] + xyz[1] + xyz[2]) * ds->deformationSpread;

            scale = WAVEVALUE(table, ds->deformationWave.base,
                ds->deformationWave.amplitude,
                ds->deformationWave.phase + off,
                ds->deformationWave.frequency);

            VectorScale(normal, scale, offset);

            xyz[0] += offset[0];
            xyz[1] += offset[1];
            xyz[2] += offset[2];
        }
    }
}

void RB_CalcDeformNormals(deformStage_t *ds)
{
    int i;
    float scale;
    float *xyz = (float *)tess.xyz;
    float *normal = (float *)tess.normal;

    for (i = 0; i < tess.numVertexes; i++, xyz += 4, normal += 4) {
        scale = 0.98f;
        scale = R_NoiseGet4f(xyz[0] * scale, xyz[1] * scale, xyz[2] * scale,
            backEnd.refdef.floatTime * ds->deformationWave.frequency);
        normal[0] += ds->deformationWave.amplitude * scale;

        scale = 0.98f;
        scale = R_NoiseGet4f(100 + xyz[0] * scale, xyz[1] * scale, xyz[2] * scale,
            backEnd.refdef.floatTime * ds->deformationWave.frequency);
        normal[1] += ds->deformationWave.amplitude * scale;

        scale = 0.98f;
        scale = R_NoiseGet4f(200 + xyz[0] * scale, xyz[1] * scale, xyz[2] * scale,
            backEnd.refdef.floatTime * ds->deformationWave.frequency);
        normal[2] += ds->deformationWave.amplitude * scale;

        VectorNormalizeFast(normal);
    }
}

void RB_CalcBulgeVertexes(deformStage_t *ds)
{
    int i;
    const float *st = (const float *)tess.texCoords[0];
    float *xyz = (float *)tess.xyz;
    float *normal = (float *)tess.normal;
    float now;

    now = backEnd.refdef.time * ds->bulgeSpeed * 0.001f;

    for (i = 0; i < tess.numVertexes; i++, xyz += 4, st += 4, normal += 4) {
        int off;
        float scale;

        off = (float)(FUNCTABLE_SIZE / (M_PI * 2)) * (st[0] * ds->bulgeWidth + now);

        scale = tr.sinTable[off & FUNCTABLE_MASK] * ds->bulgeHeight;

        xyz[0] += normal[0] * scale;
        xyz[1] += normal[1] * scale;
        xyz[2] += normal[2] * scale;
    }
}

void RB_CalcMoveVertexes(deformStage_t *ds)
{
    int i;
    float *xyz;
    float *table;
    float scale;
    vec3_t offset;

    table = TableForFunc(ds->deformationWave.func);

    scale = WAVEVALUE(table, ds->deformationWave.base,
        ds->deformationWave.amplitude,
        ds->deformationWave.phase,
        ds->deformationWave.frequency);

    VectorScale(ds->moveVector, scale, offset);

    xyz = (float *)tess.xyz;
    for (i = 0; i < tess.numVertexes; i++, xyz += 4) {
        VectorAdd(xyz, offset, xyz);
    }
}

void DeformText(const char *text)
{
    int i;
    vec3_t origin, width, height;
    int len;
    int ch;
    byte color[4];
    float bottom, top;
    vec3_t mid;

    height[0] = 0;
    height[1] = 0;
    height[2] = -1;
    CrossProduct(tess.normal[0], height, width);

    VectorClear(mid);
    bottom = 999999;
    top = -999999;
    for (i = 0; i < 4; i++) {
        VectorAdd(tess.xyz[i], mid, mid);
        if (tess.xyz[i][2] < bottom) {
            bottom = tess.xyz[i][2];
        }
        if (tess.xyz[i][2] > top) {
            top = tess.xyz[i][2];
        }
    }
    VectorScale(mid, 0.25f, origin);

    height[0] = 0;
    height[1] = 0;
    height[2] = (top - bottom) * 0.5f;

    VectorScale(width, height[2] * -0.75f, width);

    len = strlen(text);
    VectorMA(origin, (len - 1), width, origin);

    tess.numIndexes = 0;
    tess.numVertexes = 0;

    color[0] = color[1] = color[2] = color[3] = 255;

    for (i = 0; i < len; i++) {
        ch = text[i];
        ch &= 255;

        if (ch != ' ') {
            int row, col;
            float frow, fcol, size;

            row = ch >> 4;
            col = ch & 15;

            frow = row * 0.0625f;
            fcol = col * 0.0625f;
            size = 0.0625f;

            RB_AddQuadStampExt(origin, width, height, color, fcol, frow, fcol + size, frow + size);
        }
        VectorMA(origin, -2, width, origin);
    }
}

static void GlobalVectorToLocal(const vec3_t in, vec3_t out)
{
    out[0] = DotProduct(in, backEnd.or.axis[0]);
    out[1] = DotProduct(in, backEnd.or.axis[1]);
    out[2] = DotProduct(in, backEnd.or.axis[2]);
}

static void AutospriteDeform(void)
{
    int i;
    int oldVerts;
    float *xyz;
    vec3_t mid, delta;
    float radius;
    vec3_t left, up;
    vec3_t leftDir, upDir;

    if (tess.numVertexes & 3) {
        Com_Error(ERR_DROP, "Autosprite shader %s had odd vertex count", tess.shader->name);
    }
    if (tess.numIndexes != (tess.numVertexes >> 2) * 6) {
        Com_Error(ERR_DROP, "Autosprite shader %s had odd index count", tess.shader->name);
    }

    oldVerts = tess.numVertexes;
    tess.numVertexes = 0;
    tess.numIndexes = 0;

    if (backEnd.currentEntity != &tr.worldEntity) {
        GlobalVectorToLocal(backEnd.viewParms.or.axis[1], leftDir);
        GlobalVectorToLocal(backEnd.viewParms.or.axis[2], upDir);
    } else {
        VectorCopy(backEnd.viewParms.or.axis[1], leftDir);
        VectorCopy(backEnd.viewParms.or.axis[2], upDir);
    }

    for (i = 0; i < oldVerts; i += 4) {
        xyz = tess.xyz[i];

        mid[0] = 0.25f * (xyz[0] + xyz[4] + xyz[8] + xyz[12]);
        mid[1] = 0.25f * (xyz[1] + xyz[5] + xyz[9] + xyz[13]);
        mid[2] = 0.25f * (xyz[2] + xyz[6] + xyz[10] + xyz[14]);

        VectorSubtract(xyz, mid, delta);
        radius = VectorLength(delta) * 0.707f;

        VectorScale(leftDir, radius, left);
        VectorScale(upDir, radius, up);

        if (backEnd.viewParms.isMirror) {
            VectorSubtract(vec3_origin, left, left);
        }

        RB_AddQuadStamp(mid, left, up, tess.vertexColors[i]);
    }
}

int edgeVerts[6][2] = {
    {0, 1},
    {0, 2},
    {0, 3},
    {1, 2},
    {1, 3},
    {2, 3}
};

static void Autosprite2Deform(void)
{
    int i, j, k;
    int indexes;
    float *xyz;
    vec3_t forward;

    if (tess.numVertexes & 3) {
        Com_DPrintf("Autosprite shader %s had odd vertex count", tess.shader->name);
    }
    if (tess.numIndexes != (tess.numVertexes >> 2) * 6) {
        Com_DPrintf("Autosprite shader %s had odd index count", tess.shader->name);
    }

    if (backEnd.currentEntity != &tr.worldEntity) {
        GlobalVectorToLocal(backEnd.viewParms.or.axis[0], forward);
    } else {
        VectorCopy(backEnd.viewParms.or.axis[0], forward);
    }

    for (i = 0, indexes = 0; i < tess.numVertexes; i += 4, indexes += 6) {
        float lengths[2];
        int nums[2];
        vec3_t mid[2];
        vec3_t major, minor;
        float *v1, *v2;

        xyz = tess.xyz[i];

        nums[0] = nums[1] = 0;
        lengths[0] = lengths[1] = 999999;

        for (j = 0; j < 6; j++) {
            float l;
            vec3_t temp;

            v1 = xyz + 4 * edgeVerts[j][0];
            v2 = xyz + 4 * edgeVerts[j][1];

            VectorSubtract(v1, v2, temp);

            l = DotProduct(temp, temp);
            if (l < lengths[0]) {
                nums[1] = nums[0];
                lengths[1] = lengths[0];
                nums[0] = j;
                lengths[0] = l;
            } else if (l < lengths[1]) {
                nums[1] = j;
                lengths[1] = l;
            }
        }

        for (j = 0; j < 2; j++) {
            v1 = xyz + 4 * edgeVerts[nums[j]][0];
            v2 = xyz + 4 * edgeVerts[nums[j]][1];

            mid[j][0] = 0.5f * (v1[0] + v2[0]);
            mid[j][1] = 0.5f * (v1[1] + v2[1]);
            mid[j][2] = 0.5f * (v1[2] + v2[2]);
        }

        VectorSubtract(mid[1], mid[0], major);

        CrossProduct(major, forward, minor);
        VectorNormalize(minor);

        for (j = 0; j < 2; j++) {
            float l;

            v1 = xyz + 4 * edgeVerts[nums[j]][0];
            v2 = xyz + 4 * edgeVerts[nums[j]][1];

            l = 0.5 * sqrt(lengths[j]);

            for (k = 0; k < 5; k++) {
                if (tess.indexes[indexes + k] == (unsigned)(i + edgeVerts[nums[j]][0])
                    && tess.indexes[indexes + k + 1] == (unsigned)(i + edgeVerts[nums[j]][1])) {
                    break;
                }
            }

            if (k == 5) {
                VectorMA(mid[j], l, minor, v1);
                VectorMA(mid[j], -l, minor, v2);
            } else {
                VectorMA(mid[j], -l, minor, v1);
                VectorMA(mid[j], l, minor, v2);
            }
        }
    }
}

void RB_DeformTessGeometry(void)
{
    int i;
    deformStage_t *ds;

    for (i = 0; i < tess.shader->numDeforms; i++) {
        ds = &tess.shader->deforms[i];

        switch (ds->deformation) {
        case DEFORM_NONE:
            break;
        case DEFORM_NORMALS:
            RB_CalcDeformNormals(ds);
            break;
        case DEFORM_WAVE:
            RB_CalcDeformVertexes(ds);
            break;
        case DEFORM_BULGE:
            RB_CalcBulgeVertexes(ds);
            break;
        case DEFORM_MOVE:
            RB_CalcMoveVertexes(ds);
            break;
        case DEFORM_PROJECTION_SHADOW:
            break;
        case DEFORM_AUTOSPRITE:
            AutospriteDeform();
            break;
        case DEFORM_AUTOSPRITE2:
            Autosprite2Deform();
            break;
        case DEFORM_TEXT0:
        case DEFORM_TEXT1:
        case DEFORM_TEXT2:
        case DEFORM_TEXT3:
        case DEFORM_TEXT4:
        case DEFORM_TEXT5:
        case DEFORM_TEXT6:
        case DEFORM_TEXT7:
            DeformText(backEnd.refdef.text[ds->deformation - DEFORM_TEXT0]);
            break;
        }
    }
}

void RB_CalcColorFromEntity(unsigned char *dstColors)
{
    int i;
    int *pColors = (int *)dstColors;
    int c;

    if (!backEnd.currentEntity)
        return;

    c = *(int *)backEnd.currentEntity->e.shaderRGBA;

    for (i = 0; i < tess.numVertexes; i++, pColors++) {
        *pColors = c;
    }
}

void RB_CalcColorFromOneMinusEntity(unsigned char *dstColors)
{
    int i;
    int *pColors = (int *)dstColors;
    unsigned char invModulate[4];
    int c;

    if (!backEnd.currentEntity)
        return;

    invModulate[0] = 255 - backEnd.currentEntity->e.shaderRGBA[0];
    invModulate[1] = 255 - backEnd.currentEntity->e.shaderRGBA[1];
    invModulate[2] = 255 - backEnd.currentEntity->e.shaderRGBA[2];
    invModulate[3] = 255 - backEnd.currentEntity->e.shaderRGBA[3];

    c = *(int *)invModulate;

    for (i = 0; i < tess.numVertexes; i++, pColors++) {
        *pColors = *(int *)invModulate;
    }
}

void RB_CalcAlphaFromEntity(unsigned char *dstColors)
{
    int i;

    if (!backEnd.currentEntity)
        return;

    dstColors += 3;

    for (i = 0; i < tess.numVertexes; i++, dstColors += 4) {
        *dstColors = backEnd.currentEntity->e.shaderRGBA[3];
    }
}

void RB_CalcAlphaFromOneMinusEntity(unsigned char *dstColors)
{
    int i;

    if (!backEnd.currentEntity)
        return;

    dstColors += 3;

    for (i = 0; i < tess.numVertexes; i++, dstColors += 4) {
        *dstColors = 0xff - backEnd.currentEntity->e.shaderRGBA[3];
    }
}

void RB_CalcWaveColor(const waveForm_t *wf, unsigned char *dstColors)
{
    int i;
    int v;
    float glow;
    int *colors = (int *)dstColors;
    byte color[4];

    if (wf->func == GF_NOISE) {
        glow = wf->base + R_NoiseGet4f(0, 0, 0, (backEnd.refdef.floatTime + wf->phase) * wf->frequency) * wf->amplitude;
    } else {
        glow = EvalWaveForm(wf) * tr.identityLight;
    }

    if (glow < 0) {
        glow = 0;
    } else if (glow > 1) {
        glow = 1;
    }

    v = 255 * glow;
    color[0] = color[1] = color[2] = v;
    color[3] = 255;
    v = *(int *)color;

    for (i = 0; i < tess.numVertexes; i++, colors++) {
        *colors = v;
    }
}

void RB_CalcWaveAlpha(const waveForm_t *wf, unsigned char *dstColors)
{
    int i;
    int v;
    float glow;

    glow = EvalWaveFormClamped(wf);

    v = 255 * glow;

    for (i = 0; i < tess.numVertexes; i++, dstColors += 4) {
        dstColors[3] = v;
    }
}

void RB_CalcFogTexCoords(float *st);

void RB_CalcModulateColorsByFog(unsigned char *colors)
{
    int i;
    float texCoords[SHADER_MAX_VERTEXES][2];

    RB_CalcFogTexCoords(texCoords[0]);

    for (i = 0; i < tess.numVertexes; i++, colors += 4) {
        float f = 1.0 - R_FogFactor(texCoords[i][0], texCoords[i][1]);
        colors[0] *= f;
        colors[1] *= f;
        colors[2] *= f;
    }
}

void RB_CalcModulateAlphasByFog(unsigned char *colors)
{
    int i;
    float texCoords[SHADER_MAX_VERTEXES][2];

    RB_CalcFogTexCoords(texCoords[0]);

    for (i = 0; i < tess.numVertexes; i++, colors += 4) {
        float f = 1.0 - R_FogFactor(texCoords[i][0], texCoords[i][1]);
        colors[3] *= f;
    }
}

void RB_CalcModulateRGBAsByFog(unsigned char *colors)
{
    int i;
    float texCoords[SHADER_MAX_VERTEXES][2];

    RB_CalcFogTexCoords(texCoords[0]);

    for (i = 0; i < tess.numVertexes; i++, colors += 4) {
        float f = 1.0 - R_FogFactor(texCoords[i][0], texCoords[i][1]);
        colors[0] *= f;
        colors[1] *= f;
        colors[2] *= f;
        colors[3] *= f;
    }
}

void RB_CalcFogTexCoords(float *st)
{
    int i;
    float *v;
    float s, t;
    float eyeT;
    qboolean eyeOutside;
    fog_t *fog;
    vec3_t local;
    vec4_t fogDistanceVector, fogDepthVector;

    fog = tr.world->fogs + tess.fogNum;

    VectorSubtract(backEnd.or.origin, backEnd.viewParms.or.origin, local);
    fogDistanceVector[0] = -backEnd.or.modelMatrix[2];
    fogDistanceVector[1] = -backEnd.or.modelMatrix[6];
    fogDistanceVector[2] = -backEnd.or.modelMatrix[10];
    fogDistanceVector[3] = DotProduct(local, backEnd.viewParms.or.axis[0]);

    fogDistanceVector[0] *= fog->tcScale;
    fogDistanceVector[1] *= fog->tcScale;
    fogDistanceVector[2] *= fog->tcScale;
    fogDistanceVector[3] *= fog->tcScale;

    if (fog->hasSurface) {
        fogDepthVector[0] = fog->surface[0] * backEnd.or.axis[0][0] +
            fog->surface[1] * backEnd.or.axis[0][1] + fog->surface[2] * backEnd.or.axis[0][2];
        fogDepthVector[1] = fog->surface[0] * backEnd.or.axis[1][0] +
            fog->surface[1] * backEnd.or.axis[1][1] + fog->surface[2] * backEnd.or.axis[1][2];
        fogDepthVector[2] = fog->surface[0] * backEnd.or.axis[2][0] +
            fog->surface[1] * backEnd.or.axis[2][1] + fog->surface[2] * backEnd.or.axis[2][2];
        fogDepthVector[3] = -fog->surface[3] + DotProduct(backEnd.or.origin, fog->surface);

        eyeT = DotProduct(backEnd.or.viewOrigin, fogDepthVector) + fogDepthVector[3];
    } else {
        eyeT = 1;
    }

    if (eyeT < 0) {
        eyeOutside = 1;
    } else {
        eyeOutside = 0;
    }

    fogDistanceVector[3] += 1.0 / 512;

    for (i = 0, v = tess.xyz[0]; i < tess.numVertexes; i++, v += 4) {
        s = DotProduct(v, fogDistanceVector) + fogDistanceVector[3];
        t = DotProduct(v, fogDepthVector) + fogDepthVector[3];

        if (eyeOutside) {
            if (t < 1.0) {
                t = 1.0 / 32;
            } else {
                t = 1.0 / 32 + 30.0 / 32 * t / (t - eyeT);
            }
        } else {
            if (t < 0) {
                t = 1.0 / 32;
            } else {
                t = 31.0 / 32;
            }
        }

        st[0] = s;
        st[1] = t;
        st += 2;
    }
}

void RB_CalcEnvironmentTexCoords(float *st)
{
    int i;
    float *v, *normal;
    vec3_t viewer, reflected;
    float d;

    v = tess.xyz[0];
    normal = tess.normal[0];

    for (i = 0; i < tess.numVertexes; i++, v += 4, normal += 4, st += 2) {
        VectorSubtract(backEnd.or.viewOrigin, v, viewer);
        VectorNormalizeFast(viewer);

        d = DotProduct(normal, viewer);

        reflected[0] = normal[0] * 2 * d - viewer[0];
        reflected[1] = normal[1] * 2 * d - viewer[1];
        reflected[2] = normal[2] * 2 * d - viewer[2];

        st[0] = 0.5 + reflected[1] * 0.5;
        st[1] = 0.5 - reflected[2] * 0.5;
    }
}

void RB_CalcTurbulentTexCoords(const waveForm_t *wf, float *st)
{
    int i;
    float now;

    now = (wf->phase + backEnd.refdef.floatTime * wf->frequency);

    for (i = 0; i < tess.numVertexes; i++, st += 2) {
        float s = st[0];
        float t = st[1];

        st[0] = s + tr.sinTable[((int)(((tess.xyz[i][0] + tess.xyz[i][2]) * 1.0 / 128 * 0.125 + now) * FUNCTABLE_SIZE)) & (FUNCTABLE_MASK)] * wf->amplitude;
        st[1] = t + tr.sinTable[((int)((tess.xyz[i][1] * 1.0 / 128 * 0.125 + now) * FUNCTABLE_SIZE)) & (FUNCTABLE_MASK)] * wf->amplitude;
    }
}

void RB_CalcScaleTexCoords(const float scale[2], float *st)
{
    int i;

    for (i = 0; i < tess.numVertexes; i++, st += 2) {
        st[0] *= scale[0];
        st[1] *= scale[1];
    }
}

void RB_CalcScrollTexCoords(const float scrollSpeed[2], float *st)
{
    int i;
    float timeScale = backEnd.refdef.floatTime;
    float adjustedScrollS, adjustedScrollT;

    adjustedScrollS = scrollSpeed[0] * timeScale;
    adjustedScrollT = scrollSpeed[1] * timeScale;

    adjustedScrollS = adjustedScrollS - floor(adjustedScrollS);
    adjustedScrollT = adjustedScrollT - floor(adjustedScrollT);

    for (i = 0; i < tess.numVertexes; i++, st += 2) {
        st[0] += adjustedScrollS;
        st[1] += adjustedScrollT;
    }
}

void RB_CalcTransformTexCoords(const texModInfo_t *tmi, float *st)
{
    int i;

    for (i = 0; i < tess.numVertexes; i++, st += 2) {
        float s = st[0];
        float t = st[1];

        st[0] = s * tmi->matrix[0][0] + t * tmi->matrix[1][0] + tmi->translate[0];
        st[1] = s * tmi->matrix[0][1] + t * tmi->matrix[1][1] + tmi->translate[1];
    }
}

void RB_CalcRotateTexCoords(float degsPerSecond, float *st)
{
    float timeScale = backEnd.refdef.floatTime;
    float degs;
    int index;
    float sinValue, cosValue;
    texModInfo_t tmi;

    degs = -degsPerSecond * timeScale;
    index = degs * (FUNCTABLE_SIZE / 360.0f);

    sinValue = tr.sinTable[index & FUNCTABLE_MASK];
    cosValue = tr.sinTable[(index + FUNCTABLE_SIZE / 4) & FUNCTABLE_MASK];

    tmi.matrix[0][0] = cosValue;
    tmi.matrix[1][0] = -sinValue;
    tmi.translate[0] = 0.5 - 0.5 * cosValue + 0.5 * sinValue;

    tmi.matrix[0][1] = sinValue;
    tmi.matrix[1][1] = cosValue;
    tmi.translate[1] = 0.5 - 0.5 * sinValue - 0.5 * cosValue;

    RB_CalcTransformTexCoords(&tmi, st);
}

vec3_t lightOrigin = {-960, 1980, 96};

void RB_CalcSpecularAlpha(unsigned char *alphas)
{
    int i;
    float *v, *normal;
    vec3_t viewer, reflected;
    float l, d;
    int b;
    vec3_t lightDir;
    int numVertexes;

    v = tess.xyz[0];
    normal = tess.normal[0];

    alphas += 3;

    numVertexes = tess.numVertexes;
    for (i = 0; i < numVertexes; i++, v += 4, normal += 4, alphas += 4) {
        float ilength;

        VectorSubtract(lightOrigin, v, lightDir);
        VectorNormalizeFast(lightDir);

        d = DotProduct(normal, lightDir);

        reflected[0] = normal[0] * 2 * d - lightDir[0];
        reflected[1] = normal[1] * 2 * d - lightDir[1];
        reflected[2] = normal[2] * 2 * d - lightDir[2];

        VectorSubtract(backEnd.or.viewOrigin, v, viewer);
        ilength = _builtin_fsrra(DotProduct(viewer, viewer));
        l = DotProduct(reflected, viewer);
        l *= ilength;

        if (l < 0) {
            b = 0;
        } else {
            l = l * l;
            l = l * l;
            b = l * 255;
            if (b > 255) {
                b = 255;
            }
        }

        *alphas = b;
    }
}

void RB_CalcDiffuseColor(unsigned char *colors)
{
    int i, j;
    float *v, *normal;
    float incoming;
    trRefEntity_t *ent;
    int ambientLightInt;
    vec3_t ambientLight;
    vec3_t lightDir;
    vec3_t directedLight;
    int numVertexes;

    ent = backEnd.currentEntity;
    ambientLightInt = ent->ambientLightInt;
    VectorCopy(ent->ambientLight, ambientLight);
    VectorCopy(ent->directedLight, directedLight);
    VectorCopy(ent->lightDir, lightDir);

    v = tess.xyz[0];
    normal = tess.normal[0];

    numVertexes = tess.numVertexes;
    for (i = 0; i < numVertexes; i++, v += 4, normal += 4) {
        incoming = DotProduct(normal, lightDir);
        if (incoming <= 0) {
            *(int *)&colors[i * 4] = ambientLightInt;
            continue;
        }
        j = ambientLight[0] + incoming * directedLight[0];
        if (j > 255) {
            j = 255;
        }
        colors[i * 4 + 0] = j;

        j = ambientLight[1] + incoming * directedLight[1];
        if (j > 255) {
            j = 255;
        }
        colors[i * 4 + 1] = j;

        j = ambientLight[2] + incoming * directedLight[2];
        if (j > 255) {
            j = 255;
        }
        colors[i * 4 + 2] = j;

        colors[i * 4 + 3] = 255;
    }
}
