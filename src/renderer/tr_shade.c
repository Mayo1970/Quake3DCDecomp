/* tr_shade.c; DC back end shading: stage iterators that draw tess through the GL wrapper. */
#define ERR_DROP 1

#define SHADER_MAX_VERTEXES 1000
#define SHADER_MAX_INDEXES (6 * SHADER_MAX_VERTEXES)
#define MAX_SHADER_STAGES 8
#define NUM_TEXTURE_BUNDLES 2
#define TR_MAX_TEXMODS 4
#define FUNCTABLE_SIZE 1024
#define FUNCTABLE_SIZE2 10
#define SS_OPAQUE 3
#define SURF_NODLIGHT 0x20000
#define SURF_SKY 0x4

#define GL_TRIANGLES 4
#define GL_UNSIGNED_BYTE 5121
#define GL_UNSIGNED_INT 5125
#define GL_FLOAT 5126
#define GL_TEXTURE_2D 3553
#define GL_REPLACE 7681
#define GL_MODULATE 8448
#define GL_COLOR_ARRAY 0x8076
#define GL_TEXTURE_COORD_ARRAY 0x8078
#define GL_INDEX_TYPE GL_UNSIGNED_INT

#define GLS_SRCBLEND_ONE 0x2
#define GLS_SRCBLEND_DST_COLOR 0x3
#define GLS_SRCBLEND_SRC_ALPHA 0x5
#define GLS_DSTBLEND_ONE 0x20
#define GLS_DSTBLEND_ONE_MINUS_SRC_ALPHA 0x60
#define GLS_DEPTHMASK_TRUE 0x100
#define GLS_DEPTHFUNC_EQUAL 0x20000
#define GLS_DEFAULT GLS_DEPTHMASK_TRUE

#define CGEN_IDENTITY_LIGHTING 1
#define CGEN_IDENTITY 2
#define CGEN_ENTITY 3
#define CGEN_ONE_MINUS_ENTITY 4
#define CGEN_EXACT_VERTEX 5
#define CGEN_VERTEX 6
#define CGEN_ONE_MINUS_VERTEX 7
#define CGEN_WAVEFORM 8
#define CGEN_LIGHTING_DIFFUSE 9
#define CGEN_FOG 10
#define CGEN_CONST 11

#define AGEN_IDENTITY 0
#define AGEN_SKIP 1
#define AGEN_ENTITY 2
#define AGEN_ONE_MINUS_ENTITY 3
#define AGEN_VERTEX 4
#define AGEN_ONE_MINUS_VERTEX 5
#define AGEN_LIGHTING_SPECULAR 6
#define AGEN_WAVEFORM 7
#define AGEN_PORTAL 8
#define AGEN_CONST 9

#define ACFF_NONE 0
#define ACFF_MODULATE_RGB 1
#define ACFF_MODULATE_RGBA 2
#define ACFF_MODULATE_ALPHA 3

#define TCGEN_BAD 0
#define TCGEN_IDENTITY 1
#define TCGEN_LIGHTMAP 2
#define TCGEN_TEXTURE 3
#define TCGEN_ENVIRONMENT_MAPPED 4
#define TCGEN_FOG 5
#define TCGEN_VECTOR 6

#define TMOD_NONE 0
#define TMOD_TRANSFORM 1
#define TMOD_TURBULENT 2
#define TMOD_SCROLL 3
#define TMOD_SCALE 4
#define TMOD_STRETCH 5
#define TMOD_ROTATE 6
#define TMOD_ENTITY_TRANSLATE 7

#define FP_EQUAL 1

typedef float vec_t;
typedef vec_t vec2_t[2];
typedef vec_t vec3_t[3];
typedef vec_t vec4_t[4];
typedef unsigned char byte;
typedef unsigned char color4ub_t[4];
typedef int qboolean;
typedef unsigned int glIndex_t;

typedef struct cvar_s {
    char pad0[28];
    float value;
    int integer;
} cvar_t;

typedef struct image_s image_t;

typedef struct {
    int func;
    float base;
    float amplitude;
    float phase;
    float frequency;
} waveForm_t;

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
    image_t *image[8];
    int numImageAnimations;
    float imageAnimationSpeed;
    int tcGen;
    vec3_t tcGenVectors[2];
    int numTexMods;
    texModInfo_t *texMods;
    qboolean isLightmap;
    qboolean vertexLightmap;
} textureBundle_t;

typedef struct {
    qboolean active;
    textureBundle_t bundle[NUM_TEXTURE_BUNDLES];
    waveForm_t rgbWave;
    int rgbGen;
    waveForm_t alphaWave;
    int alphaGen;
    byte constantColor[4];
    unsigned stateBits;
    int adjustColorsForFog;
} shaderStage_t;

typedef struct shader_s {
    char name[64];
    char pad64[12];
    float sort;
    char pad80[8];
    int surfaceFlags;
    char pad92[56];
    float portalRange;
    int multitextureEnv;
    int cullType;
    char pad160[4];
    int fogPass;
    char pad168[176];
    int numUnfoggedPasses;
    shaderStage_t *stages[MAX_SHADER_STAGES];
    void (*optimalStageIteratorFunc)(void);
} shader_t;

typedef struct {
    int originalBrushNumber;
    vec3_t bounds[2];
    unsigned colorInt;
    char pad32[40];
} fog_t;

typedef struct {
    char pad0[184];
    fog_t *fogs;
} world_t;

typedef struct {
    char pad0[28];
    world_t *world;
    char pad32[12];
    image_t *fogImage;
    image_t *dlightImage;
    char pad52[4];
    image_t *whiteImage;
    char pad60[8];
    shader_t *shadowShader;
    char pad72[1744];
    float identityLight;
    int identityLightByte;
} trGlobals_t;

typedef struct {
    vec3_t origin;
    vec3_t color;
    float radius;
    vec3_t transformed;
} dlight_t;

typedef struct {
    int pad0[30];
    float shaderTexCoord[2];
    int pad128[7];
} refEntity_t;

typedef struct {
    refEntity_t e;
} trRefEntity_t;

typedef struct {
    char pad0[132];
    float floatTime;
    char pad136[264];
    int num_dlights;
    dlight_t *dlights;
    char pad408[16];
} trRefdef_t;

typedef struct {
    vec3_t origin;
    vec3_t axis[3];
    vec3_t viewOrigin;
    float modelMatrix[16];
} orientationr_t;

typedef struct {
    orientationr_t or;
    char pad124[356];
} viewParms_t;

typedef struct {
    int c_surfaces, c_shaders, c_vertexes, c_indexes, c_totalIndexes;
    float c_overDraw;
    int c_dlightVertexes;
    int c_dlightIndexes;
} backEndCounters_t;

typedef struct {
    trRefdef_t refdef;
    viewParms_t viewParms;
    char pad904[136];
    backEndCounters_t pc;
    char pad1072[20];
    trRefEntity_t *currentEntity;
} backEndState_t;

typedef struct stageVars {
    color4ub_t colors[SHADER_MAX_VERTEXES];
    vec2_t texcoords[NUM_TEXTURE_BUNDLES][SHADER_MAX_VERTEXES];
} stageVars_t;

typedef struct shaderCommands_s {
    glIndex_t indexes[SHADER_MAX_INDEXES];
    vec4_t xyz[SHADER_MAX_VERTEXES];
    vec4_t normal[SHADER_MAX_VERTEXES];
    vec2_t texCoords[SHADER_MAX_VERTEXES][2];
    color4ub_t vertexColors[SHADER_MAX_VERTEXES];
    int vertexDlightBits[SHADER_MAX_VERTEXES];
    stageVars_t svars;
    shader_t *shader;
    int fogNum;
    int dlightBits;
    int numIndexes;
    int numVertexes;
    int numPasses;
    void (*currentStageIteratorFunc)(void);
    shaderStage_t **xstages;
} shaderCommands_t;

extern trGlobals_t g_8c4a83ec;
#define tr g_8c4a83ec
extern backEndState_t g_8c3ef03c;
#define backEnd g_8c3ef03c

extern cvar_t *r_primitives;
extern cvar_t *r_lightmap;
extern cvar_t *r_vertexLight;
extern cvar_t *r_debugSort;

void Com_Error(int code, const char *fmt, ...);
void *memset(void *s, int c, unsigned long n);
void fn_8c055d78(void *dest, const void *src, int count);
vec_t VectorLength(const vec3_t v);

void GL_Bind(image_t *image);
void GL_State(unsigned long stateBits);
void GL_Cull(int cullType);
void fn_8c07bddc(int unit);
void fn_8c07bf4c(int env);
void fn_8c056538(int mode, int count, int type, const void *indices);
void fn_8c056f4e(int size, int type, int stride, const void *ptr);
void fn_8c05639a(int size, int type, int stride, const void *ptr);
void fn_8c057406(int size, int type, int stride, const void *ptr);
void fn_8c056722(int array);
void fn_8c0564bc(int array);
void fn_8c0566b4(int cap);
void fn_8c056440(int cap);
void fn_8c057590(int first, int count);
void fn_8c0576a2(void);

void RB_DeformTessGeometry(void);
void RB_CalcDiffuseColor(unsigned char *colors);
void RB_CalcFogTexCoords(float *st);
void RB_CalcEnvironmentTexCoords(float *st);
void RB_CalcWaveColor(const waveForm_t *wf, unsigned char *colors);
void RB_CalcColorFromEntity(unsigned char *colors);
void RB_CalcColorFromOneMinusEntity(unsigned char *colors);
void RB_CalcWaveAlpha(const waveForm_t *wf, unsigned char *colors);
void RB_CalcSpecularAlpha(unsigned char *colors);
void RB_CalcAlphaFromEntity(unsigned char *colors);
void RB_CalcAlphaFromOneMinusEntity(unsigned char *colors);
void RB_CalcModulateColorsByFog(unsigned char *colors);
void RB_CalcModulateAlphasByFog(unsigned char *colors);
void RB_CalcModulateRGBAsByFog(unsigned char *colors);
void RB_CalcTurbulentTexCoords(const waveForm_t *wf, float *st);
void RB_CalcScrollTexCoords(const float scrollSpeed[2], float *st);
void RB_CalcScaleTexCoords(const float scale[2], float *st);
void RB_CalcStretchTexCoords(const waveForm_t *wf, float *st);
void RB_CalcTransformTexCoords(const texModInfo_t *tmi, float *st);
void RB_CalcRotateTexCoords(float degsPerSecond, float *st);
void fn_8c08756a(void);
void fn_8c0878b0(void);

#define Com_Memset memset
#define Com_Memcpy fn_8c055d78
#define GL_SelectTexture fn_8c07bddc
#define GL_TexEnv fn_8c07bf4c
#define qglDrawElements fn_8c056538
#define qglTexCoordPointer fn_8c056f4e
#define qglColorPointer fn_8c05639a
#define qglVertexPointer fn_8c057406
#define qglEnableClientState fn_8c056722
#define qglDisableClientState fn_8c0564bc
#define qglEnable fn_8c0566b4
#define qglDisable fn_8c056440
#define qglLockArraysEXT fn_8c057590
#define qglUnlockArraysEXT fn_8c0576a2

#define DotProduct(x, y) ((x)[0] * (y)[0] + (x)[1] * (y)[1] + (x)[2] * (y)[2])
#define VectorSubtract(a, b, c) ((c)[0] = (a)[0] - (b)[0], (c)[1] = (a)[1] - (b)[1], (c)[2] = (a)[2] - (b)[2])
#define VectorCopy(a, b) ((b)[0] = (a)[0], (b)[1] = (a)[1], (b)[2] = (a)[2])

/* Not static: SHC would then inline it, but the code on the disc calls it. */
void R_DrawElements(int numIndexes, const glIndex_t *indexes)
{
    if (!r_primitives->integer) {
        return;
    }
    qglDrawElements(GL_TRIANGLES, numIndexes, GL_INDEX_TYPE, indexes);
}

shaderCommands_t g_8c4b49e0;
#define tess g_8c4b49e0
static qboolean setArraysOnce;

static void R_BindAnimatedImage(textureBundle_t *bundle)
{
    int index;

    if (bundle->numImageAnimations <= 1) {
        GL_Bind(bundle->image[0]);
        return;
    }

    index = (int)(backEnd.refdef.floatTime * bundle->imageAnimationSpeed * FUNCTABLE_SIZE);
    index >>= FUNCTABLE_SIZE2;

    if (index < 0) {
        index = 0;
    }
    index %= bundle->numImageAnimations;

    GL_Bind(bundle->image[index]);
}

void fn_8c087436(shader_t *shader, int fogNum)
{
    tess.numIndexes = 0;
    tess.numVertexes = 0;
    tess.shader = shader;
    tess.fogNum = fogNum;
    tess.dlightBits = 0;
    tess.xstages = shader->stages;
    tess.numPasses = shader->numUnfoggedPasses;
    tess.currentStageIteratorFunc = shader->optimalStageIteratorFunc;
}

static void DrawMultitextured(shaderCommands_t *input, int stage)
{
    shaderStage_t *pStage;

    pStage = tess.xstages[stage];

    GL_State(pStage->stateBits);

    GL_SelectTexture(0);
    qglTexCoordPointer(2, GL_FLOAT, 0, input->svars.texcoords[0]);
    R_BindAnimatedImage(&pStage->bundle[0]);

    GL_SelectTexture(1);
    qglEnable(GL_TEXTURE_2D);
    qglEnableClientState(GL_TEXTURE_COORD_ARRAY);

    if (r_lightmap->integer) {
        GL_TexEnv(GL_REPLACE);
    } else {
        GL_TexEnv(tess.shader->multitextureEnv);
    }

    qglTexCoordPointer(2, GL_FLOAT, 0, input->svars.texcoords[1]);

    R_BindAnimatedImage(&pStage->bundle[1]);

    R_DrawElements(input->numIndexes, input->indexes);

    qglDisable(GL_TEXTURE_2D);

    GL_SelectTexture(0);
}

static void ProjectDlightTexture(void)
{
    int i, l;
    vec3_t origin;
    float *texCoords;
    byte *colors;
    byte clipBits[SHADER_MAX_VERTEXES];
    static float texCoordsArray[SHADER_MAX_VERTEXES][2];
    byte colorArray[SHADER_MAX_VERTEXES][4];
    unsigned hitIndexes[SHADER_MAX_INDEXES];
    int numIndexes;
    float scale;
    float radius;
    vec3_t floatColor;
    float modulate;

    if (!backEnd.refdef.num_dlights) {
        return;
    }

    for (l = 0; l < backEnd.refdef.num_dlights; l++) {
        dlight_t *dl;

        if (!(tess.dlightBits & (1 << l))) {
            continue;
        }
        texCoords = texCoordsArray[0];
        colors = colorArray[0];

        dl = &backEnd.refdef.dlights[l];
        VectorCopy(dl->transformed, origin);
        radius = dl->radius;
        scale = 1.0f / radius;

        floatColor[0] = dl->color[0] * 255.0f;
        floatColor[1] = dl->color[1] * 255.0f;
        floatColor[2] = dl->color[2] * 255.0f;
        for (i = 0; i < tess.numVertexes; i++, texCoords += 2, colors += 4) {
            vec3_t dist;
            int clip;

            backEnd.pc.c_dlightVertexes++;

            VectorSubtract(origin, tess.xyz[i], dist);
            texCoords[0] = 0.5f + dist[0] * scale;
            texCoords[1] = 0.5f + dist[1] * scale;

            clip = 0;
            if (texCoords[0] < 0.0f) {
                clip |= 1;
            } else if (texCoords[0] > 1.0f) {
                clip |= 2;
            }
            if (texCoords[1] < 0.0f) {
                clip |= 4;
            } else if (texCoords[1] > 1.0f) {
                clip |= 8;
            }
            clipBits[i] = clip;
            /* Inferred dead branch: its uses of 255, clipBits and i make SHC rank registers as the disc does. */
            if (0) {
                clipBits[i] = 255;
                continue;
            }
            if (dist[2] > radius) {
                modulate = 0.0f;
            } else if (dist[2] < -radius) {
                modulate = 0.0f;
            } else {
                if (dist[2] < 0) {
                    dist[2] = -dist[2];
                }
                if (dist[2] < radius * 0.5f) {
                    modulate = 1.0f;
                } else {
                    modulate = 2.0f * (radius - dist[2]) * scale;
                }
            }

            colors[0] = floatColor[0] * modulate;
            colors[1] = floatColor[1] * modulate;
            colors[2] = floatColor[2] * modulate;
            colors[3] = 255;
        }

        numIndexes = 0;
        for (i = 0; i < tess.numIndexes; i += 3) {
            int a, b, c;

            a = tess.indexes[i];
            b = tess.indexes[i + 1];
            c = tess.indexes[i + 2];
            if (clipBits[a] & clipBits[b] & clipBits[c]) {
                continue;
            }
            hitIndexes[numIndexes] = a;
            hitIndexes[numIndexes + 1] = b;
            hitIndexes[numIndexes + 2] = c;
            numIndexes += 3;
        }

        if (!numIndexes) {
            continue;
        }

        qglEnableClientState(GL_TEXTURE_COORD_ARRAY);
        qglTexCoordPointer(2, GL_FLOAT, 0, texCoordsArray[0]);

        qglEnableClientState(GL_COLOR_ARRAY);
        qglColorPointer(4, GL_UNSIGNED_BYTE, 0, colorArray);

        GL_Bind(tr.dlightImage);
        GL_State(GLS_SRCBLEND_DST_COLOR | GLS_DSTBLEND_ONE | GLS_DEPTHFUNC_EQUAL);
        R_DrawElements(numIndexes, hitIndexes);
        backEnd.pc.c_totalIndexes += numIndexes;
        backEnd.pc.c_dlightIndexes += numIndexes;
    }
}

static void RB_FogPass(void)
{
    fog_t *fog;
    int i;

    qglEnableClientState(GL_COLOR_ARRAY);
    qglColorPointer(4, GL_UNSIGNED_BYTE, 0, tess.svars.colors);

    qglEnableClientState(GL_TEXTURE_COORD_ARRAY);
    qglTexCoordPointer(2, GL_FLOAT, 0, tess.svars.texcoords[0]);

    fog = tr.world->fogs + tess.fogNum;

    for (i = 0; i < tess.numVertexes; i++) {
        *(int *)&tess.svars.colors[i] = fog->colorInt;
    }

    RB_CalcFogTexCoords((float *)tess.svars.texcoords[0]);

    GL_Bind(tr.fogImage);

    if (tess.shader->fogPass == FP_EQUAL) {
        GL_State(GLS_SRCBLEND_SRC_ALPHA | GLS_DSTBLEND_ONE_MINUS_SRC_ALPHA | GLS_DEPTHFUNC_EQUAL);
    } else {
        GL_State(GLS_SRCBLEND_SRC_ALPHA | GLS_DSTBLEND_ONE_MINUS_SRC_ALPHA);
    }

    R_DrawElements(tess.numIndexes, tess.indexes);
}

static void ComputeColors(shaderStage_t *pStage)
{
    int i;

    switch (pStage->rgbGen) {
    case CGEN_IDENTITY:
        Com_Memset(tess.svars.colors, 0xff, tess.numVertexes * 4);
        break;
    default:
    case CGEN_IDENTITY_LIGHTING:
        Com_Memset(tess.svars.colors, tr.identityLightByte, tess.numVertexes * 4);
        break;
    case CGEN_LIGHTING_DIFFUSE:
        RB_CalcDiffuseColor((unsigned char *)tess.svars.colors);
        break;
    case CGEN_EXACT_VERTEX:
        Com_Memcpy(tess.svars.colors, tess.vertexColors, tess.numVertexes * sizeof(tess.vertexColors[0]));
        break;
    case CGEN_CONST:
        for (i = 0; i < tess.numVertexes; i++) {
            *(int *)tess.svars.colors[i] = *(int *)pStage->constantColor;
        }
        break;
    case CGEN_VERTEX:
        if (tr.identityLight == 1) {
            Com_Memcpy(tess.svars.colors, tess.vertexColors, tess.numVertexes * sizeof(tess.vertexColors[0]));
        } else {
            for (i = 0; i < tess.numVertexes; i++) {
                tess.svars.colors[i][0] = tess.vertexColors[i][0] * tr.identityLight;
                tess.svars.colors[i][1] = tess.vertexColors[i][1] * tr.identityLight;
                tess.svars.colors[i][2] = tess.vertexColors[i][2] * tr.identityLight;
                tess.svars.colors[i][3] = tess.vertexColors[i][3];
            }
        }
        break;
    case CGEN_ONE_MINUS_VERTEX:
        if (tr.identityLight == 1) {
            for (i = 0; i < tess.numVertexes; i++) {
                tess.svars.colors[i][0] = 255 - tess.vertexColors[i][0];
                tess.svars.colors[i][1] = 255 - tess.vertexColors[i][1];
                tess.svars.colors[i][2] = 255 - tess.vertexColors[i][2];
            }
        } else {
            for (i = 0; i < tess.numVertexes; i++) {
                tess.svars.colors[i][0] = (255 - tess.vertexColors[i][0]) * tr.identityLight;
                tess.svars.colors[i][1] = (255 - tess.vertexColors[i][1]) * tr.identityLight;
                tess.svars.colors[i][2] = (255 - tess.vertexColors[i][2]) * tr.identityLight;
            }
        }
        break;
    case CGEN_FOG:
        {
            fog_t *fog;

            fog = tr.world->fogs + tess.fogNum;

            for (i = 0; i < tess.numVertexes; i++) {
                *(int *)&tess.svars.colors[i] = fog->colorInt;
            }
        }
        break;
    case CGEN_WAVEFORM:
        RB_CalcWaveColor(&pStage->rgbWave, (unsigned char *)tess.svars.colors);
        break;
    case CGEN_ENTITY:
        RB_CalcColorFromEntity((unsigned char *)tess.svars.colors);
        break;
    case CGEN_ONE_MINUS_ENTITY:
        RB_CalcColorFromOneMinusEntity((unsigned char *)tess.svars.colors);
        break;
    }

    switch (pStage->alphaGen) {
    case AGEN_SKIP:
        break;
    case AGEN_IDENTITY:
        if (pStage->rgbGen != CGEN_IDENTITY) {
            if ((pStage->rgbGen == CGEN_VERTEX && tr.identityLight != 1) ||
                pStage->rgbGen != CGEN_VERTEX) {
                for (i = 0; i < tess.numVertexes; i++) {
                    tess.svars.colors[i][3] = 0xff;
                }
            }
        }
        break;
    case AGEN_CONST:
        if (pStage->rgbGen != CGEN_CONST) {
            for (i = 0; i < tess.numVertexes; i++) {
                tess.svars.colors[i][3] = pStage->constantColor[3];
            }
        }
        break;
    case AGEN_WAVEFORM:
        RB_CalcWaveAlpha(&pStage->alphaWave, (unsigned char *)tess.svars.colors);
        break;
    case AGEN_LIGHTING_SPECULAR:
        RB_CalcSpecularAlpha((unsigned char *)tess.svars.colors);
        break;
    case AGEN_ENTITY:
        RB_CalcAlphaFromEntity((unsigned char *)tess.svars.colors);
        break;
    case AGEN_ONE_MINUS_ENTITY:
        RB_CalcAlphaFromOneMinusEntity((unsigned char *)tess.svars.colors);
        break;
    case AGEN_VERTEX:
        if (pStage->rgbGen != CGEN_VERTEX) {
            for (i = 0; i < tess.numVertexes; i++) {
                tess.svars.colors[i][3] = tess.vertexColors[i][3];
            }
        }
        break;
    case AGEN_ONE_MINUS_VERTEX:
        for (i = 0; i < tess.numVertexes; i++) {
            tess.svars.colors[i][3] = 255 - tess.vertexColors[i][3];
        }
        break;
    case AGEN_PORTAL:
        {
            unsigned char alpha;

            for (i = 0; i < tess.numVertexes; i++) {
                float len;
                vec3_t v;

                VectorSubtract(tess.xyz[i], backEnd.viewParms.or.origin, v);
                len = VectorLength(v);

                len /= tess.shader->portalRange;

                if (len < 0) {
                    alpha = 0;
                } else if (len > 1) {
                    alpha = 0xff;
                } else {
                    alpha = len * 0xff;
                }

                tess.svars.colors[i][3] = alpha;
            }
        }
        break;
    }

    if (tess.fogNum) {
        switch (pStage->adjustColorsForFog) {
        case ACFF_MODULATE_RGB:
            RB_CalcModulateColorsByFog((unsigned char *)tess.svars.colors);
            break;
        case ACFF_MODULATE_ALPHA:
            RB_CalcModulateAlphasByFog((unsigned char *)tess.svars.colors);
            break;
        case ACFF_MODULATE_RGBA:
            RB_CalcModulateRGBAsByFog((unsigned char *)tess.svars.colors);
            break;
        case ACFF_NONE:
            break;
        }
    }
}

static void ComputeTexCoords(shaderStage_t *pStage)
{
    int i;
    int b;

    for (b = 0; b < NUM_TEXTURE_BUNDLES; b++) {
        int tm;

        switch (pStage->bundle[b].tcGen) {
        case TCGEN_IDENTITY:
            Com_Memset(tess.svars.texcoords[b], 0, sizeof(float) * 2 * tess.numVertexes);
            break;
        case TCGEN_TEXTURE:
            for (i = 0; i < tess.numVertexes; i++) {
                tess.svars.texcoords[b][i][0] = tess.texCoords[i][0][0];
                tess.svars.texcoords[b][i][1] = tess.texCoords[i][0][1];
            }
            break;
        case TCGEN_LIGHTMAP:
            for (i = 0; i < tess.numVertexes; i++) {
                tess.svars.texcoords[b][i][0] = tess.texCoords[i][1][0];
                tess.svars.texcoords[b][i][1] = tess.texCoords[i][1][1];
            }
            break;
        case TCGEN_VECTOR:
            for (i = 0; i < tess.numVertexes; i++) {
                tess.svars.texcoords[b][i][0] = DotProduct(tess.xyz[i], pStage->bundle[b].tcGenVectors[0]);
                tess.svars.texcoords[b][i][1] = DotProduct(tess.xyz[i], pStage->bundle[b].tcGenVectors[1]);
            }
            break;
        case TCGEN_FOG:
            RB_CalcFogTexCoords((float *)tess.svars.texcoords[b]);
            break;
        case TCGEN_ENVIRONMENT_MAPPED:
            RB_CalcEnvironmentTexCoords((float *)tess.svars.texcoords[b]);
            break;
        case TCGEN_BAD:
            return;
        }

        for (tm = 0; tm < pStage->bundle[b].numTexMods; tm++) {
            switch (pStage->bundle[b].texMods[tm].type) {
            case TMOD_NONE:
                tm = TR_MAX_TEXMODS;
                break;

            case TMOD_TURBULENT:
                RB_CalcTurbulentTexCoords(&pStage->bundle[b].texMods[tm].wave,
                                          (float *)tess.svars.texcoords[b]);
                break;

            case TMOD_ENTITY_TRANSLATE:
                RB_CalcScrollTexCoords(backEnd.currentEntity->e.shaderTexCoord,
                                       (float *)tess.svars.texcoords[b]);
                break;

            case TMOD_SCROLL:
                RB_CalcScrollTexCoords(pStage->bundle[b].texMods[tm].scroll,
                                       (float *)tess.svars.texcoords[b]);
                break;

            case TMOD_SCALE:
                RB_CalcScaleTexCoords(pStage->bundle[b].texMods[tm].scale,
                                      (float *)tess.svars.texcoords[b]);
                break;

            case TMOD_STRETCH:
                RB_CalcStretchTexCoords(&pStage->bundle[b].texMods[tm].wave,
                                        (float *)tess.svars.texcoords[b]);
                break;

            case TMOD_TRANSFORM:
                RB_CalcTransformTexCoords(&pStage->bundle[b].texMods[tm],
                                          (float *)tess.svars.texcoords[b]);
                break;

            case TMOD_ROTATE:
                RB_CalcRotateTexCoords(pStage->bundle[b].texMods[tm].rotateSpeed,
                                       (float *)tess.svars.texcoords[b]);
                break;

            default:
                Com_Error(ERR_DROP, "ERROR: unknown texmod '%d' in shader '%s'\n", pStage->bundle[b].texMods[tm].type, tess.shader->name);
                break;
            }
        }
    }
}

static void RB_IterateStagesGeneric(shaderCommands_t *input)
{
    int stage;

    for (stage = 0; stage < MAX_SHADER_STAGES; stage++) {
        shaderStage_t *pStage = tess.xstages[stage];

        if (!pStage) {
            break;
        }

        ComputeColors(pStage);
        ComputeTexCoords(pStage);

        if (!setArraysOnce) {
            qglEnableClientState(GL_COLOR_ARRAY);
            qglColorPointer(4, GL_UNSIGNED_BYTE, 0, input->svars.colors);
        }

        if (pStage->bundle[1].image[0] != 0) {
            DrawMultitextured(input, stage);
        } else {
            if (!setArraysOnce) {
                qglTexCoordPointer(2, GL_FLOAT, 0, input->svars.texcoords[0]);
            }

            if (pStage->bundle[0].vertexLightmap && r_vertexLight->integer && r_lightmap->integer) {
                GL_Bind(tr.whiteImage);
            } else
                R_BindAnimatedImage(&pStage->bundle[0]);

            GL_State(pStage->stateBits);

            R_DrawElements(input->numIndexes, input->indexes);
        }
        if (r_lightmap->integer && (pStage->bundle[0].isLightmap || pStage->bundle[1].isLightmap || pStage->bundle[0].vertexLightmap)) {
            break;
        }
    }
}

void fn_8c088478(void)
{
    shaderCommands_t *input;

    input = &tess;

    RB_DeformTessGeometry();

    GL_Cull(input->shader->cullType);

    if (tess.numPasses > 1 || input->shader->multitextureEnv || (tess.fogNum && tess.shader->fogPass)) {
        setArraysOnce = 0;
        qglDisableClientState(GL_COLOR_ARRAY);
        qglDisableClientState(GL_TEXTURE_COORD_ARRAY);
    } else {
        setArraysOnce = 1;

        qglEnableClientState(GL_COLOR_ARRAY);
        qglColorPointer(4, GL_UNSIGNED_BYTE, 0, tess.svars.colors);

        qglEnableClientState(GL_TEXTURE_COORD_ARRAY);
        qglTexCoordPointer(2, GL_FLOAT, 0, tess.svars.texcoords[0]);
    }

    qglVertexPointer(3, GL_FLOAT, 16, input->xyz);
    qglLockArraysEXT(0, input->numVertexes);

    if (!setArraysOnce) {
        qglEnableClientState(GL_TEXTURE_COORD_ARRAY);
        qglEnableClientState(GL_COLOR_ARRAY);
    }

    RB_IterateStagesGeneric(input);

    if (tess.dlightBits && tess.shader->sort <= SS_OPAQUE
        && !(tess.shader->surfaceFlags & (SURF_NODLIGHT | SURF_SKY))) {
        ProjectDlightTexture();
    }

    if (tess.fogNum && tess.shader->fogPass) {
        RB_FogPass();
    }

    qglUnlockArraysEXT();
}

void fn_8c088610(void)
{
    shaderCommands_t *input;
    shader_t *shader;

    input = &tess;

    shader = input->shader;

    RB_CalcDiffuseColor((unsigned char *)tess.svars.colors);

    GL_Cull(input->shader->cullType);

    qglEnableClientState(GL_COLOR_ARRAY);
    qglEnableClientState(GL_TEXTURE_COORD_ARRAY);

    qglColorPointer(4, GL_UNSIGNED_BYTE, 0, tess.svars.colors);
    qglTexCoordPointer(2, GL_FLOAT, 16, tess.texCoords[0][0]);
    qglVertexPointer(3, GL_FLOAT, 16, input->xyz);

    qglLockArraysEXT(0, input->numVertexes);

    R_BindAnimatedImage(&tess.xstages[0]->bundle[0]);
    GL_State(tess.xstages[0]->stateBits);
    R_DrawElements(input->numIndexes, input->indexes);

    if (tess.dlightBits && tess.shader->sort <= SS_OPAQUE) {
        ProjectDlightTexture();
    }

    if (tess.fogNum && tess.shader->fogPass) {
        RB_FogPass();
    }

    qglUnlockArraysEXT();
}

static byte constantColor255[4] = {255, 255, 255, 255};

void fn_8c088744(void)
{
    shaderCommands_t *input;

    input = &tess;

    GL_Cull(input->shader->cullType);

    GL_State(GLS_DEFAULT);
    qglVertexPointer(3, GL_FLOAT, 16, input->xyz);

    qglEnableClientState(GL_COLOR_ARRAY);
    qglColorPointer(4, GL_UNSIGNED_BYTE, 0, constantColor255);

    GL_SelectTexture(0);

    qglEnableClientState(GL_TEXTURE_COORD_ARRAY);
    R_BindAnimatedImage(&tess.xstages[0]->bundle[0]);
    qglTexCoordPointer(2, GL_FLOAT, 16, tess.texCoords[0][0]);

    GL_SelectTexture(1);
    qglEnable(GL_TEXTURE_2D);
    if (r_lightmap->integer) {
        GL_TexEnv(GL_REPLACE);
    } else {
        GL_TexEnv(GL_MODULATE);
    }
    R_BindAnimatedImage(&tess.xstages[0]->bundle[1]);
    qglEnableClientState(GL_TEXTURE_COORD_ARRAY);
    qglTexCoordPointer(2, GL_FLOAT, 16, tess.texCoords[0][1]);

    qglLockArraysEXT(0, input->numVertexes);

    R_DrawElements(input->numIndexes, input->indexes);

    qglDisable(GL_TEXTURE_2D);
    qglDisableClientState(GL_TEXTURE_COORD_ARRAY);

    GL_SelectTexture(0);

    if (tess.dlightBits && tess.shader->sort <= SS_OPAQUE) {
        ProjectDlightTexture();
    }

    if (tess.fogNum && tess.shader->fogPass) {
        RB_FogPass();
    }

    qglUnlockArraysEXT();
}

void fn_8c088904(void)
{
    shaderCommands_t *input;

    input = &tess;

    if (input->numIndexes == 0) {
        return;
    }

    if (input->indexes[SHADER_MAX_INDEXES - 1] != 0) {
        Com_Error(ERR_DROP, "RB_EndSurface() - SHADER_MAX_INDEXES hit");
    }
    if (input->xyz[SHADER_MAX_VERTEXES - 1][0] != 0) {
        Com_Error(ERR_DROP, "RB_EndSurface() - SHADER_MAX_VERTEXES hit");
    }

    if (tess.shader == tr.shadowShader) {
        return;
    }

    if (r_debugSort->integer && r_debugSort->integer < tess.shader->sort) {
        return;
    }

    backEnd.pc.c_shaders++;
    backEnd.pc.c_vertexes += tess.numVertexes;
    backEnd.pc.c_indexes += tess.numIndexes;
    backEnd.pc.c_totalIndexes += tess.numIndexes * tess.numPasses;

    tess.currentStageIteratorFunc();

    tess.numIndexes = 0;
    tess.numVertexes = 0;
}
