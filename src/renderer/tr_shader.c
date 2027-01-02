/* tr_shader.c; the DC shader script parser and shader registry. */
#define NULL ((void *)0)

#define MAX_QPATH 64
#define MAX_SHADERS 1024
#define FILE_HASH_SIZE 1024
#define MAX_SHADER_STAGES 8
#define MAX_SHADER_DEFORMS 3
#define TR_MAX_TEXMODS 4
#define MAX_IMAGE_ANIMATIONS 8
#define NUM_TEXTURE_BUNDLES 2

#define ERR_FATAL 0
#define ERR_DROP 1

#define M_PI 3.14159265358979323846

#define GL_ADD 0x0104
#define GL_MODULATE 0x2100
#define GL_DECAL 0x2101
#define GL_CLAMP 0x2900
#define GL_REPEAT 0x2901

#define CONTENTS_FOG 64

#define GLS_SRCBLEND_ZERO 0x00000001
#define GLS_SRCBLEND_ONE 0x00000002
#define GLS_SRCBLEND_DST_COLOR 0x00000003
#define GLS_SRCBLEND_ONE_MINUS_DST_COLOR 0x00000004
#define GLS_SRCBLEND_SRC_ALPHA 0x00000005
#define GLS_SRCBLEND_ONE_MINUS_SRC_ALPHA 0x00000006
#define GLS_SRCBLEND_DST_ALPHA 0x00000007
#define GLS_SRCBLEND_ONE_MINUS_DST_ALPHA 0x00000008
#define GLS_SRCBLEND_ALPHA_SATURATE 0x00000009
#define GLS_SRCBLEND_BITS 0x0000000f
#define GLS_DSTBLEND_ZERO 0x00000010
#define GLS_DSTBLEND_ONE 0x00000020
#define GLS_DSTBLEND_SRC_COLOR 0x00000030
#define GLS_DSTBLEND_ONE_MINUS_SRC_COLOR 0x00000040
#define GLS_DSTBLEND_SRC_ALPHA 0x00000050
#define GLS_DSTBLEND_ONE_MINUS_SRC_ALPHA 0x00000060
#define GLS_DSTBLEND_DST_ALPHA 0x00000070
#define GLS_DSTBLEND_ONE_MINUS_DST_ALPHA 0x00000080
#define GLS_DSTBLEND_BITS 0x000000f0
#define GLS_DEPTHMASK_TRUE 0x00000100
#define GLS_DEPTHTEST_DISABLE 0x00010000
#define GLS_DEPTHFUNC_EQUAL 0x00020000
#define GLS_DEFAULT GLS_DEPTHMASK_TRUE

#define LIGHTMAP_2D -4
#define LIGHTMAP_BY_VERTEX -3
#define LIGHTMAP_WHITEIMAGE -2
#define LIGHTMAP_NONE -1

#define SS_BAD 0
#define SS_PORTAL 1
#define SS_ENVIRONMENT 2
#define SS_OPAQUE 3
#define SS_DECAL 4
#define SS_SEE_THROUGH 5
#define SS_BANNER 6
#define SS_FOG 7
#define SS_UNDERWATER 8
#define SS_BLEND0 9
#define SS_BLEND1 10
#define SS_STENCIL_SHADOW 14
#define SS_NEAREST 16

#define GF_SIN 1
#define GF_SQUARE 2
#define GF_TRIANGLE 3
#define GF_SAWTOOTH 4
#define GF_INVERSE_SAWTOOTH 5
#define GF_NOISE 6

#define DEFORM_WAVE 1
#define DEFORM_NORMALS 2
#define DEFORM_BULGE 3
#define DEFORM_MOVE 4
#define DEFORM_PROJECTION_SHADOW 5
#define DEFORM_AUTOSPRITE 6
#define DEFORM_AUTOSPRITE2 7
#define DEFORM_TEXT0 8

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

#define CGEN_BAD 0
#define CGEN_IDENTITY_LIGHTING 1
#define CGEN_IDENTITY 2
#define CGEN_ENTITY 3
#define CGEN_ONE_MINUS_ENTITY 4
#define CGEN_EXACT_VERTEX 5
#define CGEN_VERTEX 6
#define CGEN_ONE_MINUS_VERTEX 7
#define CGEN_WAVEFORM 8
#define CGEN_LIGHTING_DIFFUSE 9
#define CGEN_CONST 11

#define TCGEN_BAD 0
#define TCGEN_LIGHTMAP 2
#define TCGEN_TEXTURE 3
#define TCGEN_ENVIRONMENT_MAPPED 4
#define TCGEN_VECTOR 6

#define TMOD_TRANSFORM 1
#define TMOD_TURBULENT 2
#define TMOD_SCROLL 3
#define TMOD_SCALE 4
#define TMOD_STRETCH 5
#define TMOD_ROTATE 6
#define TMOD_ENTITY_TRANSLATE 7

#define CT_BACK_SIDED 1
#define CT_TWO_SIDED 2

#define FP_EQUAL 1
#define FP_LE 2

#define ACFF_MODULATE_RGB 1
#define ACFF_MODULATE_RGBA 2
#define ACFF_MODULATE_ALPHA 3

#define VectorScale(v, s, o) {vec_t _s = (s); (o)[0] = (v)[0] * _s; (o)[1] = (v)[1] * _s; (o)[2] = (v)[2] * _s;}

typedef float vec_t;
typedef vec_t vec3_t[3];
typedef unsigned char byte;
typedef int qboolean;
typedef int qhandle_t;
typedef int genFunc_t;

#define qfalse 0
#define qtrue 1

typedef struct {
    char pad0[32];
    int integer;
} cvar_t;

typedef struct image_s {
    char imgName[MAX_QPATH];
    int pad64[10];
    void *data;
    char pad108[28];
} image_t;

typedef struct {
    genFunc_t func;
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
    image_t *image[MAX_IMAGE_ANIMATIONS];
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
    qboolean isDetail;
} shaderStage_t;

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
    float cloudHeight;
    image_t *outerbox[6];
} skyParms_t;

typedef struct {
    vec3_t color;
    float depthForOpaque;
} fogParms_t;

typedef struct shader_s {
    char name[MAX_QPATH];
    int lightmapIndex;
    int index;
    int sortedIndex;
    float sort;
    qboolean defaultShader;
    qboolean explicitlyDefined;
    int surfaceFlags;
    int contentFlags;
    qboolean entityMergable;
    qboolean isSky;
    skyParms_t sky;
    fogParms_t fogParms;
    float portalRange;
    int multitextureEnv;
    int cullType;
    qboolean polygonOffset;
    int fogPass;
    qboolean needsNormal;
    qboolean needsST1;
    qboolean needsST2;
    qboolean needsColor;
    int numDeforms;
    deformStage_t deforms[MAX_SHADER_DEFORMS];
    int numUnfoggedPasses;
    shaderStage_t *stages[MAX_SHADER_STAGES];
    void (*optimalStageIteratorFunc)(void);
    struct shader_s *next;
} shader_t;

typedef struct {
    char pad0[36];
    image_t *defaultImage;
    char pad40[16];
    image_t *whiteImage;
    image_t *identityLightImage;
    shader_t *defaultShader;
    shader_t *shadowShader;
    shader_t *pad72;
    shader_t *flareShader;
    shader_t *pad80;
    shader_t *whiteShader;
    int numLightmaps;
    image_t *lightmaps[1];
    char pad96[2284];
    vec3_t sunLight;
    vec3_t sunDirection;
    char pad2404[12368];
    int numShaders;
    shader_t *shaders[MAX_SHADERS];
    shader_t *sortedShaders[MAX_SHADERS];
} trGlobals_t;

extern trGlobals_t tr;
extern int qglActiveTextureARB;
extern unsigned char _ctype[];
extern cvar_t *r_ignoreFastPath;
extern cvar_t *r_detailTextures;
extern cvar_t *r_vertexLight;
extern cvar_t *r_printShaders;

#define tolower(c) ((_ctype[(c) & 0xff] & 1) ? (c) + 32 : (c))

unsigned long strlen(const char *s);
int strcmp(const char *a, const char *b);
char *strcat(char *d, const char *s);
int memcmp(const void *a, const void *b, unsigned long n);
void *memmove(void *d, const void *s, unsigned long n);
void *memset(void *d, int c, unsigned long n);
double atof(const char *s);
double sin(double x);
double cos(double x);
void Com_DPrintf(const char *fmt, ...);
void Com_Error(int code, const char *fmt, ...);
void *Hunk_Alloc(int size, const char *name);
int FS_ReadFile(const char *qpath, void **buffer);
int FS_FreeFile(void *buffer);
void Com_Memcpy(void *d, const void *s, int n);
char *COM_ParseExt(char **text, qboolean allowLineBreaks);
void SkipBracedSection(char **text);
void SkipRestOfLine(char **text);
void COM_StripExtension(const char *in, char *out);
void COM_DefaultExtension(char *path, int maxSize, const char *extension);
int Q_stricmp(const char *a, const char *b);
int Q_stricmpn(const char *a, const char *b, int n);
void Q_strncpyz(char *dest, const char *src, int destsize);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
int Cmd_Argc(void);
vec_t VectorNormalize(vec3_t v);
image_t *R_FindImageFile(const char *name, int glWrapClampMode);
void R_ReloadImageFile(image_t *image);
void R_SyncRenderThread(void);
void R_InitSkyBoxFaces(void);
void R_InitSkyTexCoords(float cloudLayerHeight);
void RB_StageIteratorGeneric(void);
void RB_StageIteratorSky(void);
void RB_StageIteratorVertexLitTexture(void);
void RB_StageIteratorLightmappedMultitexture(void);

#define strcmp _builtin_strcmp
int strcmp(const char *a, const char *b);

static char *s_shaderText;

static shaderStage_t stages[MAX_SHADER_STAGES];
static shader_t shader;
static texModInfo_t texMods[MAX_SHADER_STAGES][TR_MAX_TEXMODS];

static shader_t *hashTable[FILE_HASH_SIZE];

shader_t *R_FindShader(const char *name, int lightmapIndex, qboolean mipRawImage);
void R_ReloadShaderImages(shader_t *sh);

static long generateHashValue(const char *fname)
{
    int i;
    long hash;
    char letter;

    hash = 0;
    i = 0;
    while (fname[i] != '\0') {
        letter = tolower(fname[i]);
        if (letter == '.') break;
        if (letter == '\\') letter = '/';
        hash += (long)(letter) * (i + 119);
        i++;
    }
    hash &= (FILE_HASH_SIZE - 1);
    return hash;
}

static qboolean ParseVector(char **text, int count, float *v)
{
    char *token;
    int i;

    token = COM_ParseExt(text, qfalse);
    if (strcmp(token, "(")) {
        Com_DPrintf("WARNING: missing parenthesis in shader '%s'\n", shader.name);
        return qfalse;
    }

    for (i = 0; i < count; i++) {
        token = COM_ParseExt(text, qfalse);
        if (!token[0]) {
            Com_DPrintf("WARNING: missing vector element in shader '%s'\n", shader.name);
            return qfalse;
        }
        v[i] = atof(token);
    }

    token = COM_ParseExt(text, qfalse);
    if (strcmp(token, ")")) {
        Com_DPrintf("WARNING: missing parenthesis in shader '%s'\n", shader.name);
        return qfalse;
    }

    return qtrue;
}

static int NameToSrcBlendMode(const char *name)
{
    if (!Q_stricmp(name, "GL_ONE")) {
        return GLS_SRCBLEND_ONE;
    } else if (!Q_stricmp(name, "GL_ZERO")) {
        return GLS_SRCBLEND_ZERO;
    } else if (!Q_stricmp(name, "GL_DST_COLOR")) {
        return GLS_SRCBLEND_DST_COLOR;
    } else if (!Q_stricmp(name, "GL_ONE_MINUS_DST_COLOR")) {
        return GLS_SRCBLEND_ONE_MINUS_DST_COLOR;
    } else if (!Q_stricmp(name, "GL_SRC_ALPHA")) {
        return GLS_SRCBLEND_SRC_ALPHA;
    } else if (!Q_stricmp(name, "GL_ONE_MINUS_SRC_ALPHA")) {
        return GLS_SRCBLEND_ONE_MINUS_SRC_ALPHA;
    } else if (!Q_stricmp(name, "GL_DST_ALPHA")) {
        return GLS_SRCBLEND_DST_ALPHA;
    } else if (!Q_stricmp(name, "GL_ONE_MINUS_DST_ALPHA")) {
        return GLS_SRCBLEND_ONE_MINUS_DST_ALPHA;
    } else if (!Q_stricmp(name, "GL_SRC_ALPHA_SATURATE")) {
        return GLS_SRCBLEND_ALPHA_SATURATE;
    }

    Com_DPrintf("WARNING: unknown blend mode '%s' in shader '%s', substituting GL_ONE\n", name, shader.name);
    return GLS_SRCBLEND_ONE;
}

static int NameToDstBlendMode(const char *name)
{
    if (!Q_stricmp(name, "GL_ONE")) {
        return GLS_DSTBLEND_ONE;
    } else if (!Q_stricmp(name, "GL_ZERO")) {
        return GLS_DSTBLEND_ZERO;
    } else if (!Q_stricmp(name, "GL_SRC_ALPHA")) {
        return GLS_DSTBLEND_SRC_ALPHA;
    } else if (!Q_stricmp(name, "GL_ONE_MINUS_SRC_ALPHA")) {
        return GLS_DSTBLEND_ONE_MINUS_SRC_ALPHA;
    } else if (!Q_stricmp(name, "GL_DST_ALPHA")) {
        return GLS_DSTBLEND_DST_ALPHA;
    } else if (!Q_stricmp(name, "GL_ONE_MINUS_DST_ALPHA")) {
        return GLS_DSTBLEND_ONE_MINUS_DST_ALPHA;
    } else if (!Q_stricmp(name, "GL_SRC_COLOR")) {
        return GLS_DSTBLEND_SRC_COLOR;
    } else if (!Q_stricmp(name, "GL_ONE_MINUS_SRC_COLOR")) {
        return GLS_DSTBLEND_ONE_MINUS_SRC_COLOR;
    }

    Com_DPrintf("WARNING: unknown blend mode '%s' in shader '%s', substituting GL_ONE\n", name, shader.name);
    return GLS_DSTBLEND_ONE;
}

static genFunc_t NameToGenFunc(const char *funcname)
{
    if (!Q_stricmp(funcname, "sin")) {
        return GF_SIN;
    } else if (!Q_stricmp(funcname, "square")) {
        return GF_SQUARE;
    } else if (!Q_stricmp(funcname, "triangle")) {
        return GF_TRIANGLE;
    } else if (!Q_stricmp(funcname, "sawtooth")) {
        return GF_SAWTOOTH;
    } else if (!Q_stricmp(funcname, "inversesawtooth")) {
        return GF_INVERSE_SAWTOOTH;
    } else if (!Q_stricmp(funcname, "noise")) {
        return GF_NOISE;
    }

    Com_DPrintf("WARNING: invalid genfunc name '%s' in shader '%s'\n", funcname, shader.name);
    return GF_SIN;
}

static void ParseWaveForm(char **text, waveForm_t *wave)
{
    char *token;

    token = COM_ParseExt(text, qfalse);
    if (token[0] == 0) {
        Com_DPrintf("WARNING: missing waveform parm in shader '%s'\n", shader.name);
        return;
    }
    wave->func = NameToGenFunc(token);

    token = COM_ParseExt(text, qfalse);
    if (token[0] == 0) {
        Com_DPrintf("WARNING: missing waveform parm in shader '%s'\n", shader.name);
        return;
    }
    wave->base = atof(token);

    token = COM_ParseExt(text, qfalse);
    if (token[0] == 0) {
        Com_DPrintf("WARNING: missing waveform parm in shader '%s'\n", shader.name);
        return;
    }
    wave->amplitude = atof(token);

    token = COM_ParseExt(text, qfalse);
    if (token[0] == 0) {
        Com_DPrintf("WARNING: missing waveform parm in shader '%s'\n", shader.name);
        return;
    }
    wave->phase = atof(token);

    token = COM_ParseExt(text, qfalse);
    if (token[0] == 0) {
        Com_DPrintf("WARNING: missing waveform parm in shader '%s'\n", shader.name);
        return;
    }
    wave->frequency = atof(token);
}

static void ParseTexMod(char *_text, shaderStage_t *stage)
{
    const char *token;
    char **text = &_text;
    texModInfo_t *tmi;

    if (stage->bundle[0].numTexMods == TR_MAX_TEXMODS) {
        Com_Error(ERR_DROP, "ERROR: too many tcMod stages in shader '%s'\n", shader.name);
        return;
    }

    tmi = &stage->bundle[0].texMods[stage->bundle[0].numTexMods];
    stage->bundle[0].numTexMods++;

    token = COM_ParseExt(text, qfalse);

    if (!Q_stricmp(token, "turb")) {
        token = COM_ParseExt(text, qfalse);
        if (token[0] == 0) {
            Com_DPrintf("WARNING: missing tcMod turb parms in shader '%s'\n", shader.name);
            return;
        }
        tmi->wave.base = atof(token);
        token = COM_ParseExt(text, qfalse);
        if (token[0] == 0) {
            Com_DPrintf("WARNING: missing tcMod turb in shader '%s'\n", shader.name);
            return;
        }
        tmi->wave.amplitude = atof(token);
        token = COM_ParseExt(text, qfalse);
        if (token[0] == 0) {
            Com_DPrintf("WARNING: missing tcMod turb in shader '%s'\n", shader.name);
            return;
        }
        tmi->wave.phase = atof(token);
        token = COM_ParseExt(text, qfalse);
        if (token[0] == 0) {
            Com_DPrintf("WARNING: missing tcMod turb in shader '%s'\n", shader.name);
            return;
        }
        tmi->wave.frequency = atof(token);

        tmi->type = TMOD_TURBULENT;
    } else if (!Q_stricmp(token, "scale")) {
        token = COM_ParseExt(text, qfalse);
        if (token[0] == 0) {
            Com_DPrintf("WARNING: missing scale parms in shader '%s'\n", shader.name);
            return;
        }
        tmi->scale[0] = atof(token);

        token = COM_ParseExt(text, qfalse);
        if (token[0] == 0) {
            Com_DPrintf("WARNING: missing scale parms in shader '%s'\n", shader.name);
            return;
        }
        tmi->scale[1] = atof(token);
        tmi->type = TMOD_SCALE;
    } else if (!Q_stricmp(token, "scroll")) {
        token = COM_ParseExt(text, qfalse);
        if (token[0] == 0) {
            Com_DPrintf("WARNING: missing scale scroll parms in shader '%s'\n", shader.name);
            return;
        }
        tmi->scroll[0] = atof(token);
        token = COM_ParseExt(text, qfalse);
        if (token[0] == 0) {
            Com_DPrintf("WARNING: missing scale scroll parms in shader '%s'\n", shader.name);
            return;
        }
        tmi->scroll[1] = atof(token);
        tmi->type = TMOD_SCROLL;
    } else if (!Q_stricmp(token, "stretch")) {
        token = COM_ParseExt(text, qfalse);
        if (token[0] == 0) {
            Com_DPrintf("WARNING: missing stretch parms in shader '%s'\n", shader.name);
            return;
        }
        tmi->wave.func = NameToGenFunc(token);

        token = COM_ParseExt(text, qfalse);
        if (token[0] == 0) {
            Com_DPrintf("WARNING: missing stretch parms in shader '%s'\n", shader.name);
            return;
        }
        tmi->wave.base = atof(token);

        token = COM_ParseExt(text, qfalse);
        if (token[0] == 0) {
            Com_DPrintf("WARNING: missing stretch parms in shader '%s'\n", shader.name);
            return;
        }
        tmi->wave.amplitude = atof(token);

        token = COM_ParseExt(text, qfalse);
        if (token[0] == 0) {
            Com_DPrintf("WARNING: missing stretch parms in shader '%s'\n", shader.name);
            return;
        }
        tmi->wave.phase = atof(token);

        token = COM_ParseExt(text, qfalse);
        if (token[0] == 0) {
            Com_DPrintf("WARNING: missing stretch parms in shader '%s'\n", shader.name);
            return;
        }
        tmi->wave.frequency = atof(token);

        tmi->type = TMOD_STRETCH;
    } else if (!Q_stricmp(token, "transform")) {
        token = COM_ParseExt(text, qfalse);
        if (token[0] == 0) {
            Com_DPrintf("WARNING: missing transform parms in shader '%s'\n", shader.name);
            return;
        }
        tmi->matrix[0][0] = atof(token);

        token = COM_ParseExt(text, qfalse);
        if (token[0] == 0) {
            Com_DPrintf("WARNING: missing transform parms in shader '%s'\n", shader.name);
            return;
        }
        tmi->matrix[0][1] = atof(token);

        token = COM_ParseExt(text, qfalse);
        if (token[0] == 0) {
            Com_DPrintf("WARNING: missing transform parms in shader '%s'\n", shader.name);
            return;
        }
        tmi->matrix[1][0] = atof(token);

        token = COM_ParseExt(text, qfalse);
        if (token[0] == 0) {
            Com_DPrintf("WARNING: missing transform parms in shader '%s'\n", shader.name);
            return;
        }
        tmi->matrix[1][1] = atof(token);

        token = COM_ParseExt(text, qfalse);
        if (token[0] == 0) {
            Com_DPrintf("WARNING: missing transform parms in shader '%s'\n", shader.name);
            return;
        }
        tmi->translate[0] = atof(token);

        token = COM_ParseExt(text, qfalse);
        if (token[0] == 0) {
            Com_DPrintf("WARNING: missing transform parms in shader '%s'\n", shader.name);
            return;
        }
        tmi->translate[1] = atof(token);

        tmi->type = TMOD_TRANSFORM;
    } else if (!Q_stricmp(token, "rotate")) {
        token = COM_ParseExt(text, qfalse);
        if (token[0] == 0) {
            Com_DPrintf("WARNING: missing tcMod rotate parms in shader '%s'\n", shader.name);
            return;
        }
        tmi->rotateSpeed = atof(token);
        tmi->type = TMOD_ROTATE;
    } else if (!Q_stricmp(token, "entityTranslate")) {
        tmi->type = TMOD_ENTITY_TRANSLATE;
    } else {
        Com_DPrintf("WARNING: unknown tcMod '%s' in shader '%s'\n", token, shader.name);
    }
}

static qboolean ParseStage(shaderStage_t *stage, char **text)
{
    char *token;
    int depthMaskBits = GLS_DEPTHMASK_TRUE, blendSrcBits = 0, blendDstBits = 0, atestBits = 0, depthFuncBits = 0;
    int depthTestBits = 0;
    qboolean depthMaskExplicit = qfalse;

    stage->active = qtrue;

    while (1) {
        token = COM_ParseExt(text, qtrue);
        if (!token[0]) {
            Com_DPrintf("WARNING: no matching '}' found\n");
            return qfalse;
        }

        if (token[0] == '}') {
            break;
        } else if (!Q_stricmp(token, "map")) {
            token = COM_ParseExt(text, qfalse);
            if (!token[0]) {
                Com_DPrintf("WARNING: missing parameter for 'map' keyword in shader '%s'\n", shader.name);
                return qfalse;
            }

            if (!Q_stricmp(token, "$whiteimage")) {
                stage->bundle[0].image[0] = tr.whiteImage;
                continue;
            } else if (!Q_stricmp(token, "$lightmap")) {
                stage->bundle[0].isLightmap = qtrue;
                if (shader.lightmapIndex < 0) {
                    stage->bundle[0].image[0] = tr.whiteImage;
                } else {
                    stage->bundle[0].image[0] = tr.lightmaps[shader.lightmapIndex];
                }
                continue;
            } else {
                stage->bundle[0].image[0] = R_FindImageFile(token, GL_REPEAT);
                if (!stage->bundle[0].image[0]) {
                    Com_DPrintf("WARNING: R_FindImageFile could not find '%s' in shader '%s'\n", token, shader.name);
                    return qfalse;
                }
            }
        } else if (!Q_stricmp(token, "clampmap")) {
            token = COM_ParseExt(text, qfalse);
            if (!token[0]) {
                Com_DPrintf("WARNING: missing parameter for 'clampmap' keyword in shader '%s'\n", shader.name);
                return qfalse;
            }

            stage->bundle[0].image[0] = R_FindImageFile(token, GL_CLAMP);
            if (!stage->bundle[0].image[0]) {
                Com_DPrintf("WARNING: R_FindImageFile could not find '%s' in shader '%s'\n", token, shader.name);
                return qfalse;
            }
        } else if (!Q_stricmp(token, "animMap")) {
            token = COM_ParseExt(text, qfalse);
            if (!token[0]) {
                Com_DPrintf("WARNING: missing parameter for 'animMmap' keyword in shader '%s'\n", shader.name);
                return qfalse;
            }
            stage->bundle[0].imageAnimationSpeed = atof(token);

            while (1) {
                int num;

                token = COM_ParseExt(text, qfalse);
                if (!token[0]) {
                    break;
                }
                num = stage->bundle[0].numImageAnimations;
                if (num < MAX_IMAGE_ANIMATIONS) {
                    stage->bundle[0].image[num] = R_FindImageFile(token, GL_REPEAT);
                    if (!stage->bundle[0].image[num]) {
                        Com_DPrintf("WARNING: R_FindImageFile could not find '%s' in shader '%s'\n", token, shader.name);
                        return qfalse;
                    }
                    stage->bundle[0].numImageAnimations++;
                }
            }
        } else if (!Q_stricmp(token, "depthfunc")) {
            token = COM_ParseExt(text, qfalse);

            if (!token[0]) {
                Com_DPrintf("WARNING: missing parameter for 'depthfunc' keyword in shader '%s'\n", shader.name);
                return qfalse;
            }

            if (!Q_stricmp(token, "lequal")) {
                depthFuncBits = 0;
            } else if (!Q_stricmp(token, "equal")) {
                depthFuncBits = GLS_DEPTHFUNC_EQUAL;
            } else {
                Com_DPrintf("WARNING: unknown depthfunc '%s' in shader '%s'\n", token, shader.name);
                continue;
            }
        } else if (!Q_stricmp(token, "detail")) {
            stage->isDetail = qtrue;
        } else if (!Q_stricmp(token, "blendfunc")) {
            token = COM_ParseExt(text, qfalse);
            if (token[0] == 0) {
                Com_DPrintf("WARNING: missing parm for blendFunc in shader '%s'\n", shader.name);
                continue;
            }
            if (!Q_stricmp(token, "add")) {
                blendSrcBits = GLS_SRCBLEND_ONE;
                blendDstBits = GLS_DSTBLEND_ONE;
            } else if (!Q_stricmp(token, "filter")) {
                blendSrcBits = GLS_SRCBLEND_DST_COLOR;
                blendDstBits = GLS_DSTBLEND_ZERO;
            } else if (!Q_stricmp(token, "blend")) {
                blendSrcBits = GLS_SRCBLEND_SRC_ALPHA;
                blendDstBits = GLS_DSTBLEND_ONE_MINUS_SRC_ALPHA;
            } else {
                blendSrcBits = NameToSrcBlendMode(token);

                token = COM_ParseExt(text, qfalse);
                if (token[0] == 0) {
                    Com_DPrintf("WARNING: missing parm for blendFunc in shader '%s'\n", shader.name);
                    continue;
                }
                blendDstBits = NameToDstBlendMode(token);
            }

            if (!depthMaskExplicit) {
                depthMaskBits = 0;
            }
        } else if (!Q_stricmp(token, "rgbGen")) {
            token = COM_ParseExt(text, qfalse);
            if (token[0] == 0) {
                Com_DPrintf("WARNING: missing parameters for rgbGen in shader '%s'\n", shader.name);
                continue;
            }

            if (!Q_stricmp(token, "wave")) {
                ParseWaveForm(text, &stage->rgbWave);
                stage->rgbGen = CGEN_WAVEFORM;
            } else if (!Q_stricmp(token, "const")) {
                vec3_t color;

                ParseVector(text, 3, color);
                stage->constantColor[0] = 255 * color[0];
                stage->constantColor[1] = 255 * color[1];
                stage->constantColor[2] = 255 * color[2];

                stage->rgbGen = CGEN_CONST;
            } else if (!Q_stricmp(token, "identity")) {
                stage->rgbGen = CGEN_IDENTITY;
            } else if (!Q_stricmp(token, "identityLighting")) {
                stage->rgbGen = CGEN_IDENTITY_LIGHTING;
            } else if (!Q_stricmp(token, "entity")) {
                stage->rgbGen = CGEN_ENTITY;
            } else if (!Q_stricmp(token, "oneMinusEntity")) {
                stage->rgbGen = CGEN_ONE_MINUS_ENTITY;
            } else if (!Q_stricmp(token, "vertex")) {
                stage->rgbGen = CGEN_VERTEX;
                if (stage->alphaGen == 0) {
                    stage->alphaGen = AGEN_VERTEX;
                }
            } else if (!Q_stricmp(token, "exactVertex")) {
                stage->rgbGen = CGEN_EXACT_VERTEX;
            } else if (!Q_stricmp(token, "lightingDiffuse")) {
                stage->rgbGen = CGEN_LIGHTING_DIFFUSE;
            } else if (!Q_stricmp(token, "oneMinusVertex")) {
                stage->rgbGen = CGEN_ONE_MINUS_VERTEX;
            } else {
                Com_DPrintf("WARNING: unknown rgbGen parameter '%s' in shader '%s'\n", token, shader.name);
                continue;
            }
        } else if (!Q_stricmp(token, "alphaGen")) {
            token = COM_ParseExt(text, qfalse);
            if (token[0] == 0) {
                Com_DPrintf("WARNING: missing parameters for alphaGen in shader '%s'\n", shader.name);
                continue;
            }

            if (!Q_stricmp(token, "wave")) {
                ParseWaveForm(text, &stage->alphaWave);
                stage->alphaGen = AGEN_WAVEFORM;
            } else if (!Q_stricmp(token, "const")) {
                token = COM_ParseExt(text, qfalse);
                stage->constantColor[3] = 255 * atof(token);
                stage->alphaGen = AGEN_CONST;
            } else if (!Q_stricmp(token, "identity")) {
                stage->alphaGen = AGEN_IDENTITY;
            } else if (!Q_stricmp(token, "entity")) {
                stage->alphaGen = AGEN_ENTITY;
            } else if (!Q_stricmp(token, "oneMinusEntity")) {
                stage->alphaGen = AGEN_ONE_MINUS_ENTITY;
            } else if (!Q_stricmp(token, "vertex")) {
                stage->alphaGen = AGEN_VERTEX;
            } else if (!Q_stricmp(token, "lightingSpecular")) {
                stage->alphaGen = AGEN_LIGHTING_SPECULAR;
            } else if (!Q_stricmp(token, "oneMinusVertex")) {
                stage->alphaGen = AGEN_ONE_MINUS_VERTEX;
            } else if (!Q_stricmp(token, "portal")) {
                stage->alphaGen = AGEN_PORTAL;
                token = COM_ParseExt(text, qfalse);
                if (token[0] == 0) {
                    shader.portalRange = 256;
                    Com_DPrintf("WARNING: missing range parameter for alphaGen portal in shader '%s', defaulting to 256\n", shader.name);
                } else {
                    shader.portalRange = atof(token);
                }
            } else {
                Com_DPrintf("WARNING: unknown alphaGen parameter '%s' in shader '%s'\n", token, shader.name);
                continue;
            }
        } else if (!Q_stricmp(token, "texgen") || !Q_stricmp(token, "tcGen")) {
            token = COM_ParseExt(text, qfalse);
            if (token[0] == 0) {
                Com_DPrintf("WARNING: missing texgen parm in shader '%s'\n", shader.name);
                continue;
            }

            if (!Q_stricmp(token, "environment")) {
                stage->bundle[0].tcGen = TCGEN_ENVIRONMENT_MAPPED;
            } else if (!Q_stricmp(token, "lightmap")) {
                stage->bundle[0].tcGen = TCGEN_LIGHTMAP;
            } else if (!Q_stricmp(token, "texture") || !Q_stricmp(token, "base")) {
                stage->bundle[0].tcGen = TCGEN_TEXTURE;
            } else if (!Q_stricmp(token, "vector")) {
                ParseVector(text, 3, stage->bundle[0].tcGenVectors[0]);
                ParseVector(text, 3, stage->bundle[0].tcGenVectors[1]);

                stage->bundle[0].tcGen = TCGEN_VECTOR;
            } else {
                Com_DPrintf("WARNING: unknown texgen parm in shader '%s'\n", shader.name);
            }
        } else if (!Q_stricmp(token, "tcMod")) {
            char buffer[1024] = "";

            while (1) {
                token = COM_ParseExt(text, qfalse);
                if (token[0] == 0) {
                    break;
                }
                strcat(buffer, token);
                strcat(buffer, " ");
            }

            ParseTexMod(buffer, stage);

            continue;
        } else if (!Q_stricmp(token, "depthwrite")) {
            depthMaskBits = GLS_DEPTHMASK_TRUE;
            depthMaskExplicit = qtrue;

            continue;
        } else if (!Q_stricmp(token, "nodepthtest")) {
            depthTestBits = GLS_DEPTHTEST_DISABLE;
            continue;
        } else {
            Com_DPrintf("WARNING: unknown parameter '%s' in shader '%s'\n", token, shader.name);
            return qfalse;
        }
    }

    if (stage->rgbGen == CGEN_BAD) {
        if (blendSrcBits == 0 ||
            blendSrcBits == GLS_SRCBLEND_ONE ||
            blendSrcBits == GLS_SRCBLEND_SRC_ALPHA) {
            stage->rgbGen = CGEN_IDENTITY_LIGHTING;
        } else {
            stage->rgbGen = CGEN_IDENTITY;
        }
    }

    if ((blendSrcBits == GLS_SRCBLEND_ONE) &&
        (blendDstBits == GLS_DSTBLEND_ZERO)) {
        blendDstBits = blendSrcBits = 0;
        depthMaskBits = GLS_DEPTHMASK_TRUE;
    }

    if (stage->alphaGen == CGEN_IDENTITY) {
        if (stage->rgbGen == CGEN_IDENTITY
            || stage->rgbGen == CGEN_LIGHTING_DIFFUSE) {
            stage->alphaGen = AGEN_SKIP;
        }
    }

    stage->stateBits = depthMaskBits |
                       blendSrcBits | blendDstBits |
                       atestBits |
                       depthFuncBits |
                       depthTestBits;

    return qtrue;
}

static void ParseDeform(char **text)
{
    char *token;
    deformStage_t *ds;

    token = COM_ParseExt(text, qfalse);
    if (token[0] == 0) {
        Com_DPrintf("WARNING: missing deform parm in shader '%s'\n", shader.name);
        return;
    }

    if (shader.numDeforms == MAX_SHADER_DEFORMS) {
        Com_DPrintf("WARNING: MAX_SHADER_DEFORMS in '%s'\n", shader.name);
        return;
    }

    ds = &shader.deforms[shader.numDeforms];
    shader.numDeforms++;

    if (!Q_stricmp(token, "projectionShadow")) {
        ds->deformation = DEFORM_PROJECTION_SHADOW;
        return;
    }

    if (!Q_stricmp(token, "autosprite")) {
        ds->deformation = DEFORM_AUTOSPRITE;
        return;
    }

    if (!Q_stricmp(token, "autosprite2")) {
        ds->deformation = DEFORM_AUTOSPRITE2;
        return;
    }

    if (!Q_stricmpn(token, "text", 4)) {
        int n;

        n = token[4] - '0';
        if (n < 0 || n > 7) {
            n = 0;
        }
        ds->deformation = DEFORM_TEXT0 + n;
        return;
    }

    if (!Q_stricmp(token, "bulge")) {
        token = COM_ParseExt(text, qfalse);
        if (token[0] == 0) {
            Com_DPrintf("WARNING: missing deformVertexes bulge parm in shader '%s'\n", shader.name);
            return;
        }
        ds->bulgeWidth = atof(token);

        token = COM_ParseExt(text, qfalse);
        if (token[0] == 0) {
            Com_DPrintf("WARNING: missing deformVertexes bulge parm in shader '%s'\n", shader.name);
            return;
        }
        ds->bulgeHeight = atof(token);

        token = COM_ParseExt(text, qfalse);
        if (token[0] == 0) {
            Com_DPrintf("WARNING: missing deformVertexes bulge parm in shader '%s'\n", shader.name);
            return;
        }
        ds->bulgeSpeed = atof(token);

        ds->deformation = DEFORM_BULGE;
        return;
    }

    if (!Q_stricmp(token, "wave")) {
        token = COM_ParseExt(text, qfalse);
        if (token[0] == 0) {
            Com_DPrintf("WARNING: missing deformVertexes parm in shader '%s'\n", shader.name);
            return;
        }

        if (atof(token) != 0) {
            ds->deformationSpread = 1.0f / atof(token);
        } else {
            ds->deformationSpread = 100.0f;
            Com_DPrintf("WARNING: illegal div value of 0 in deformVertexes command for shader '%s'\n", shader.name);
        }

        ParseWaveForm(text, &ds->deformationWave);
        ds->deformation = DEFORM_WAVE;
        return;
    }

    if (!Q_stricmp(token, "normal")) {
        token = COM_ParseExt(text, qfalse);
        if (token[0] == 0) {
            Com_DPrintf("WARNING: missing deformVertexes parm in shader '%s'\n", shader.name);
            return;
        }
        ds->deformationWave.amplitude = atof(token);

        token = COM_ParseExt(text, qfalse);
        if (token[0] == 0) {
            Com_DPrintf("WARNING: missing deformVertexes parm in shader '%s'\n", shader.name);
            return;
        }
        ds->deformationWave.frequency = atof(token);

        ds->deformation = DEFORM_NORMALS;
        return;
    }

    if (!Q_stricmp(token, "move")) {
        int i;

        for (i = 0; i < 3; i++) {
            token = COM_ParseExt(text, qfalse);
            if (token[0] == 0) {
                Com_DPrintf("WARNING: missing deformVertexes parm in shader '%s'\n", shader.name);
                return;
            }
            ds->moveVector[i] = atof(token);
        }

        ParseWaveForm(text, &ds->deformationWave);
        ds->deformation = DEFORM_MOVE;
        return;
    }

    Com_DPrintf("WARNING: unknown deformVertexes subtype '%s' found in shader '%s'\n", token, shader.name);
}

static void ParseSkyParms(char **text)
{
    char *token;
    static char *suf[6] = {"rt", "bk", "lf", "ft", "up", "dn"};
    char pathname[MAX_QPATH];
    int i;

    token = COM_ParseExt(text, qfalse);
    if (token[0] == 0) {
        Com_DPrintf("WARNING: 'skyParms' missing parameter in shader '%s'\n", shader.name);
        return;
    }
    if (strcmp(token, "-")) {
        for (i = 0; i < 6; i++) {
            Com_sprintf(pathname, sizeof(pathname), "%s_%s.tga", token, suf[i]);
            shader.sky.outerbox[i] = R_FindImageFile((char *)pathname, GL_CLAMP);
        }
        R_InitSkyBoxFaces();
    }

    token = COM_ParseExt(text, qfalse);
    if (token[0] == 0) {
        Com_DPrintf("WARNING: 'skyParms' missing parameter in shader '%s'\n", shader.name);
        return;
    }
    if (strcmp(token, "-")) {
        shader.sky.cloudHeight = atof(token);
        if (!shader.sky.cloudHeight) {
            shader.sky.cloudHeight = 512;
        }
        R_InitSkyTexCoords(shader.sky.cloudHeight);
    }

    token = COM_ParseExt(text, qfalse);
    if (token[0] == 0) {
        Com_DPrintf("WARNING: 'skyParms' missing parameter in shader '%s'\n", shader.name);
        return;
    }

    shader.isSky = qtrue;
}

void ParseSort(char **text)
{
    char *token;

    token = COM_ParseExt(text, qfalse);
    if (token[0] == 0) {
        Com_DPrintf("WARNING: missing sort parameter in shader '%s'\n", shader.name);
        return;
    }

    if (!Q_stricmp(token, "portal")) {
        shader.sort = SS_PORTAL;
    } else if (!Q_stricmp(token, "sky")) {
        shader.sort = SS_ENVIRONMENT;
    } else if (!Q_stricmp(token, "opaque")) {
        shader.sort = SS_OPAQUE;
    } else if (!Q_stricmp(token, "decal")) {
        shader.sort = SS_DECAL;
    } else if (!Q_stricmp(token, "seeThrough")) {
        shader.sort = SS_SEE_THROUGH;
    } else if (!Q_stricmp(token, "banner")) {
        shader.sort = SS_BANNER;
    } else if (!Q_stricmp(token, "additive")) {
        shader.sort = SS_BLEND1;
    } else if (!Q_stricmp(token, "nearest")) {
        shader.sort = SS_NEAREST;
    } else if (!Q_stricmp(token, "underwater")) {
        shader.sort = SS_UNDERWATER;
    } else {
        shader.sort = atof(token);
    }
}

typedef struct {
    char *name;
    int clearSolid, surfaceFlags, contents;
} infoParm_t;

infoParm_t infoParms[] = {
    {"water", 1, 0, 0x20},
    {"slime", 1, 0, 0x10},
    {"lava", 1, 0, 0x8},
    {"playerclip", 1, 0, 0x10000},
    {"monsterclip", 1, 0, 0x20000},
    {"botclip", 1, 0, 0x400000},
    {"nodrop", 1, 0, 0x80000000},
    {"nonsolid", 1, 0x4000, 0},
    {"origin", 1, 0, 0x1000000},
    {"trans", 0, 0, 0x20000000},
    {"detail", 0, 0, 0x8000000},
    {"structural", 0, 0, 0x10000000},
    {"areaportal", 1, 0, 0x8000},
    {"clusterportal", 1, 0, 0x100000},
    {"donotenter", 1, 0, 0x200000},
    {"fog", 1, 0, 0x40},
    {"sky", 0, 0x4, 0},
    {"lightfilter", 0, 0x8000, 0},
    {"alphashadow", 0, 0x10000, 0},
    {"hint", 0, 0x100, 0},
    {"slick", 0, 0x2, 0},
    {"noimpact", 0, 0x10, 0},
    {"nomarks", 0, 0x20, 0},
    {"ladder", 0, 0x8, 0},
    {"nodamage", 0, 0x1, 0},
    {"metalsteps", 0, 0x1000, 0},
    {"flesh", 0, 0x40, 0},
    {"nosteps", 0, 0x2000, 0},
    {"nodraw", 0, 0x80, 0},
    {"pointlight", 0, 0x800, 0},
    {"nolightmap", 0, 0x400, 0},
    {"nodlight", 0, 0x20000, 0}
};

static void ParseSurfaceParm(char **text)
{
    char *token;
    int numInfoParms = sizeof(infoParms) / sizeof(infoParms[0]);
    int i;

    token = COM_ParseExt(text, qfalse);
    for (i = 0; i < numInfoParms; i++) {
        if (!Q_stricmp(token, infoParms[i].name)) {
            shader.surfaceFlags |= infoParms[i].surfaceFlags;
            shader.contentFlags |= infoParms[i].contents;
            break;
        }
    }
}

static qboolean ParseShader(char **text)
{
    char *token;
    int s;

    s = 0;

    token = COM_ParseExt(text, qtrue);
    if (token[0] != '{') {
        Com_DPrintf("WARNING: expecting '{', found '%s' instead in shader '%s'\n", token, shader.name);
        return qfalse;
    }

    while (1) {
        token = COM_ParseExt(text, qtrue);
        if (!token[0]) {
            Com_DPrintf("WARNING: no concluding '}' in shader %s\n", shader.name);
            return qfalse;
        }

        if (token[0] == '}') {
            break;
        } else if (token[0] == '{') {
            if (!ParseStage(&stages[s], text)) {
                return qfalse;
            }
            stages[s].active = qtrue;
            s++;
            continue;
        } else if (!Q_stricmpn(token, "qer", 3)) {
            SkipRestOfLine(text);
            continue;
        } else if (!Q_stricmp(token, "q3map_sun")) {
            float a, b;

            token = COM_ParseExt(text, qfalse);
            tr.sunLight[0] = atof(token);
            token = COM_ParseExt(text, qfalse);
            tr.sunLight[1] = atof(token);
            token = COM_ParseExt(text, qfalse);
            tr.sunLight[2] = atof(token);

            VectorNormalize(tr.sunLight);

            token = COM_ParseExt(text, qfalse);
            a = atof(token);
            VectorScale(tr.sunLight, a, tr.sunLight);

            token = COM_ParseExt(text, qfalse);
            a = atof(token);
            a = a / 180 * M_PI;

            token = COM_ParseExt(text, qfalse);
            b = atof(token);
            b = b / 180 * M_PI;

            tr.sunDirection[0] = cos(a) * cos(b);
            tr.sunDirection[1] = sin(a) * cos(b);
            tr.sunDirection[2] = sin(b);
        } else if (!Q_stricmp(token, "deformVertexes")) {
            ParseDeform(text);
            continue;
        } else if (!Q_stricmp(token, "tesssize")) {
            SkipRestOfLine(text);
            continue;
        } else if (!Q_stricmpn(token, "q3map", 5)) {
            SkipRestOfLine(text);
            continue;
        } else if (!Q_stricmp(token, "surfaceParm")) {
            ParseSurfaceParm(text);
            continue;
        } else if (!Q_stricmp(token, "polygonOffset")) {
            shader.polygonOffset = qtrue;
            continue;
        } else if (!Q_stricmp(token, "entityMergable")) {
            shader.entityMergable = qtrue;
            continue;
        } else if (!Q_stricmp(token, "fogParms")) {
            if (!ParseVector(text, 3, shader.fogParms.color)) {
                return qfalse;
            }

            token = COM_ParseExt(text, qfalse);
            if (!token[0]) {
                Com_DPrintf("WARNING: missing parm for 'fogParms' keyword in shader '%s'\n", shader.name);
                continue;
            }
            shader.fogParms.depthForOpaque = atof(token);
            continue;
        } else if (!Q_stricmp(token, "portal")) {
            shader.sort = SS_PORTAL;
            continue;
        } else if (!Q_stricmp(token, "skyparms")) {
            ParseSkyParms(text);
            continue;
        } else if (!Q_stricmp(token, "light")) {
            token = COM_ParseExt(text, qfalse);
            continue;
        } else if (!Q_stricmp(token, "cull")) {
            token = COM_ParseExt(text, qfalse);
            if (token[0] == 0) {
                Com_DPrintf("WARNING: missing cull parms in shader '%s'\n", shader.name);
                continue;
            }

            if (!Q_stricmp(token, "none") || !Q_stricmp(token, "twosided") || !Q_stricmp(token, "disable")) {
                shader.cullType = CT_TWO_SIDED;
            } else if (!Q_stricmp(token, "back") || !Q_stricmp(token, "backside") || !Q_stricmp(token, "backsided")) {
                shader.cullType = CT_BACK_SIDED;
            } else {
                Com_DPrintf("WARNING: invalid cull parm '%s' in shader '%s'\n", token, shader.name);
            }
            continue;
        } else if (!Q_stricmp(token, "sort")) {
            ParseSort(text);
            continue;
        } else {
            Com_DPrintf("WARNING: unknown general shader parameter '%s' in '%s'\n", token, shader.name);
            return qfalse;
        }
    }

    if (s == 0 && !shader.isSky && !(shader.contentFlags & CONTENTS_FOG)) {
        return qfalse;
    }

    shader.explicitlyDefined = qtrue;

    return qtrue;
}

static void ComputeStageIteratorFunc(void)
{
    shader.optimalStageIteratorFunc = RB_StageIteratorGeneric;

    if (shader.isSky) {
        shader.optimalStageIteratorFunc = RB_StageIteratorSky;
        goto done;
    }

    if (r_ignoreFastPath->integer) {
        return;
    }

    if (shader.numUnfoggedPasses == 1) {
        if (stages[0].rgbGen == CGEN_LIGHTING_DIFFUSE) {
            if (stages[0].alphaGen == AGEN_IDENTITY) {
                if (stages[0].bundle[0].tcGen == TCGEN_TEXTURE) {
                    if (!shader.polygonOffset) {
                        if (!shader.multitextureEnv) {
                            if (!shader.numDeforms) {
                                shader.optimalStageIteratorFunc = RB_StageIteratorVertexLitTexture;
                                goto done;
                            }
                        }
                    }
                }
            }
        }
    }

    if (shader.numUnfoggedPasses == 1) {
        if ((stages[0].rgbGen == CGEN_IDENTITY) && (stages[0].alphaGen == AGEN_IDENTITY)) {
            if (stages[0].bundle[0].tcGen == TCGEN_TEXTURE &&
                stages[0].bundle[1].tcGen == TCGEN_LIGHTMAP) {
                if (!shader.polygonOffset) {
                    if (!shader.numDeforms) {
                        if (shader.multitextureEnv) {
                            shader.optimalStageIteratorFunc = RB_StageIteratorLightmappedMultitexture;
                            goto done;
                        }
                    }
                }
            }
        }
    }

done:
    return;
}

typedef struct {
    int blendA;
    int blendB;

    int multitextureEnv;
    int multitextureBlend;
} collapse_t;

static collapse_t collapse[] = {
    { 0, GLS_DSTBLEND_SRC_COLOR | GLS_SRCBLEND_ZERO,
      GL_MODULATE, 0 },

    { 0, GLS_DSTBLEND_ZERO | GLS_SRCBLEND_DST_COLOR,
      GL_MODULATE, 0 },

    { GLS_DSTBLEND_ZERO | GLS_SRCBLEND_DST_COLOR, GLS_DSTBLEND_ZERO | GLS_SRCBLEND_DST_COLOR,
      GL_MODULATE, GLS_DSTBLEND_ZERO | GLS_SRCBLEND_DST_COLOR },

    { GLS_DSTBLEND_SRC_COLOR | GLS_SRCBLEND_ZERO, GLS_DSTBLEND_ZERO | GLS_SRCBLEND_DST_COLOR,
      GL_MODULATE, GLS_DSTBLEND_ZERO | GLS_SRCBLEND_DST_COLOR },

    { GLS_DSTBLEND_ZERO | GLS_SRCBLEND_DST_COLOR, GLS_DSTBLEND_SRC_COLOR | GLS_SRCBLEND_ZERO,
      GL_MODULATE, GLS_DSTBLEND_ZERO | GLS_SRCBLEND_DST_COLOR },

    { GLS_DSTBLEND_SRC_COLOR | GLS_SRCBLEND_ZERO, GLS_DSTBLEND_SRC_COLOR | GLS_SRCBLEND_ZERO,
      GL_MODULATE, GLS_DSTBLEND_ZERO | GLS_SRCBLEND_DST_COLOR },

    { 0, GLS_DSTBLEND_ONE | GLS_SRCBLEND_ONE,
      GL_ADD, 0 },

    { GLS_DSTBLEND_ONE | GLS_SRCBLEND_ONE, GLS_DSTBLEND_ONE | GLS_SRCBLEND_ONE,
      GL_ADD, GLS_DSTBLEND_ONE | GLS_SRCBLEND_ONE },

    { -1, 0, 0, 0 }
};

static qboolean CollapseMultitexture(void)
{
    int abits, bbits;
    int i;
    textureBundle_t tmpBundle;

    if (!qglActiveTextureARB) {
        return qfalse;
    }

    if (!stages[0].active || !stages[1].active) {
        return qfalse;
    }

    abits = stages[0].stateBits;
    bbits = stages[1].stateBits;

    if ((abits & ~(GLS_DSTBLEND_BITS | GLS_SRCBLEND_BITS | GLS_DEPTHMASK_TRUE)) !=
        (bbits & ~(GLS_DSTBLEND_BITS | GLS_SRCBLEND_BITS | GLS_DEPTHMASK_TRUE))) {
        return qfalse;
    }

    abits &= (GLS_DSTBLEND_BITS | GLS_SRCBLEND_BITS);
    bbits &= (GLS_DSTBLEND_BITS | GLS_SRCBLEND_BITS);

    for (i = 0; collapse[i].blendA != -1; i++) {
        if (abits == collapse[i].blendA
            && bbits == collapse[i].blendB) {
            break;
        }
    }

    if (collapse[i].blendA == -1) {
        return qfalse;
    }

    if (collapse[i].multitextureEnv == GL_ADD) {
        return qfalse;
    }

    if ((stages[0].rgbGen != stages[1].rgbGen) ||
        (stages[0].alphaGen != stages[1].alphaGen)) {
        return qfalse;
    }

    if (stages[0].rgbGen == CGEN_WAVEFORM) {
        if (memcmp(&stages[0].rgbWave,
                   &stages[1].rgbWave,
                   sizeof(stages[0].rgbWave))) {
            return qfalse;
        }
    }
    if (stages[0].alphaGen == CGEN_WAVEFORM) {
        if (memcmp(&stages[0].alphaWave,
                   &stages[1].alphaWave,
                   sizeof(stages[0].alphaWave))) {
            return qfalse;
        }
    }

    if (stages[0].bundle[0].isLightmap) {
        tmpBundle = stages[0].bundle[0];
        stages[0].bundle[0] = stages[1].bundle[0];
        stages[0].bundle[1] = tmpBundle;
    } else {
        stages[0].bundle[1] = stages[1].bundle[0];
    }

    shader.multitextureEnv = collapse[i].multitextureEnv;
    stages[0].stateBits &= ~(GLS_DSTBLEND_BITS | GLS_SRCBLEND_BITS);
    stages[0].stateBits |= collapse[i].multitextureBlend;

    memmove(&stages[1], &stages[2], sizeof(stages[0]) * (MAX_SHADER_STAGES - 2));
    memset(&stages[MAX_SHADER_STAGES - 1], 0, sizeof(stages[0]));

    return qtrue;
}

static void SortNewShader(void)
{
    int i;
    float sort;
    shader_t *newShader;

    newShader = tr.shaders[tr.numShaders - 1];
    sort = newShader->sort;

    for (i = tr.numShaders - 2; i >= 0; i--) {
        if (tr.sortedShaders[i]->sort <= sort) {
            break;
        }
        tr.sortedShaders[i + 1] = tr.sortedShaders[i];
        tr.sortedShaders[i + 1]->sortedIndex++;
    }

    newShader->sortedIndex = i + 1;
    tr.sortedShaders[i + 1] = newShader;
}

static shader_t *GeneratePermanentShader(void)
{
    shader_t *newShader;
    int i, b;
    int size, hash;

    if (tr.numShaders == MAX_SHADERS) {
        Com_DPrintf("WARNING: GeneratePermanentShader - MAX_SHADERS hit\n");
        return tr.defaultShader;
    }

    newShader = Hunk_Alloc(sizeof(shader_t), "shader");

    *newShader = shader;

    if (shader.sort <= SS_OPAQUE) {
        newShader->fogPass = FP_EQUAL;
    } else if (shader.contentFlags & CONTENTS_FOG) {
        newShader->fogPass = FP_LE;
    }

    tr.shaders[tr.numShaders] = newShader;
    newShader->index = tr.numShaders;

    tr.sortedShaders[tr.numShaders] = newShader;
    newShader->sortedIndex = tr.numShaders;

    tr.numShaders++;

    for (i = 0; i < newShader->numUnfoggedPasses; i++) {
        if (!stages[i].active) {
            break;
        }
        newShader->stages[i] = Hunk_Alloc(sizeof(stages[i]), "stage");
        *newShader->stages[i] = stages[i];

        for (b = 0; b < NUM_TEXTURE_BUNDLES; b++) {
            size = newShader->stages[i]->bundle[b].numTexMods * sizeof(texModInfo_t);
            newShader->stages[i]->bundle[b].texMods = Hunk_Alloc(size, "texmods");
            Com_Memcpy(newShader->stages[i]->bundle[b].texMods, stages[i].bundle[b].texMods, size);
        }
    }

    SortNewShader();

    hash = generateHashValue(newShader->name);
    newShader->next = hashTable[hash];
    hashTable[hash] = newShader;

    return newShader;
}

static void VertexLightingCollapse(void)
{
    int stage;
    shaderStage_t *bestStage;
    int bestImageRank;
    int rank;

    if (shader.sort == SS_OPAQUE) {
        bestStage = &stages[0];
        bestImageRank = -999999;

        for (stage = 0; stage < MAX_SHADER_STAGES; stage++) {
            shaderStage_t *pStage = &stages[stage];

            if (!pStage->active) {
                break;
            }
            rank = 0;

            if (pStage->bundle[0].isLightmap) {
                rank -= 100;
            }
            if (pStage->bundle[0].tcGen != TCGEN_TEXTURE) {
                rank -= 5;
            }
            if (pStage->bundle[0].numTexMods) {
                rank -= 5;
            }
            if (pStage->rgbGen != CGEN_IDENTITY && pStage->rgbGen != CGEN_IDENTITY_LIGHTING) {
                rank -= 3;
            }

            if (rank > bestImageRank) {
                bestImageRank = rank;
                bestStage = pStage;
            }
        }

        stages[0].bundle[0] = bestStage->bundle[0];
        stages[0].stateBits &= ~(GLS_DSTBLEND_BITS | GLS_SRCBLEND_BITS);
        stages[0].stateBits |= GLS_DEPTHMASK_TRUE;
        if (shader.lightmapIndex == LIGHTMAP_NONE) {
            stages[0].rgbGen = CGEN_LIGHTING_DIFFUSE;
        } else {
            stages[0].rgbGen = CGEN_EXACT_VERTEX;
        }
        stages[0].alphaGen = AGEN_SKIP;
    } else {
        if (stages[0].bundle[0].isLightmap) {
            stages[0] = stages[1];
        }

        if (stages[0].rgbGen == CGEN_ONE_MINUS_ENTITY || stages[1].rgbGen == CGEN_ONE_MINUS_ENTITY) {
            stages[0].rgbGen = CGEN_IDENTITY_LIGHTING;
        }
        if ((stages[0].rgbGen == CGEN_WAVEFORM && stages[0].rgbWave.func == GF_SAWTOOTH)
            && (stages[1].rgbGen == CGEN_WAVEFORM && stages[1].rgbWave.func == GF_INVERSE_SAWTOOTH)) {
            stages[0].rgbGen = CGEN_IDENTITY_LIGHTING;
        }
        if ((stages[0].rgbGen == CGEN_WAVEFORM && stages[0].rgbWave.func == GF_INVERSE_SAWTOOTH)
            && (stages[1].rgbGen == CGEN_WAVEFORM && stages[1].rgbWave.func == GF_SAWTOOTH)) {
            stages[0].rgbGen = CGEN_IDENTITY_LIGHTING;
        }
    }

    for (stage = 1; stage < MAX_SHADER_STAGES; stage++) {
        shaderStage_t *pStage = &stages[stage];

        if (!pStage->active) {
            break;
        }

        memset(pStage, 0, sizeof(*pStage));
    }
}

static shader_t *FinishShader(void)
{
    int stage;
    qboolean hasLightmapStage;

    hasLightmapStage = qfalse;

    if (shader.isSky) {
        shader.sort = SS_ENVIRONMENT;
    }

    if (shader.polygonOffset && !shader.sort) {
        shader.sort = SS_DECAL;
    }

    for (stage = 0; stage < MAX_SHADER_STAGES; stage++) {
        shaderStage_t *pStage = &stages[stage];

        if (!pStage->active) {
            break;
        }

        if (!pStage->bundle[0].image[0]) {
            Com_DPrintf("Shader %i has a stage with no image\n", shader.name);
            pStage->active = qfalse;
            continue;
        }

        if (pStage->isDetail && !r_detailTextures->integer) {
            if (stage < (MAX_SHADER_STAGES - 1)) {
                memmove(pStage, pStage + 1, sizeof(*pStage) * (MAX_SHADER_STAGES - stage - 1));
                memset(pStage + 1, 0, sizeof(*pStage));
            }
            continue;
        }

        if (pStage->bundle[0].isLightmap) {
            if (pStage->bundle[0].tcGen == TCGEN_BAD) {
                pStage->bundle[0].tcGen = TCGEN_LIGHTMAP;
            }
            hasLightmapStage = qtrue;
        } else {
            if (pStage->bundle[0].tcGen == TCGEN_BAD) {
                pStage->bundle[0].tcGen = TCGEN_TEXTURE;
            }
        }

        if ((pStage->stateBits & (GLS_SRCBLEND_BITS | GLS_DSTBLEND_BITS)) &&
            (stages[0].stateBits & (GLS_SRCBLEND_BITS | GLS_DSTBLEND_BITS))) {
            int blendSrcBits = pStage->stateBits & GLS_SRCBLEND_BITS;
            int blendDstBits = pStage->stateBits & GLS_DSTBLEND_BITS;

            if (((blendSrcBits == GLS_SRCBLEND_ONE) && (blendDstBits == GLS_DSTBLEND_ONE)) ||
                ((blendSrcBits == GLS_SRCBLEND_ZERO) && (blendDstBits == GLS_DSTBLEND_ONE_MINUS_SRC_COLOR))) {
                pStage->adjustColorsForFog = ACFF_MODULATE_RGB;
            } else if ((blendSrcBits == GLS_SRCBLEND_SRC_ALPHA) && (blendDstBits == GLS_DSTBLEND_ONE_MINUS_SRC_ALPHA)) {
                pStage->adjustColorsForFog = ACFF_MODULATE_ALPHA;
            } else if ((blendSrcBits == GLS_SRCBLEND_ONE) && (blendDstBits == GLS_DSTBLEND_ONE_MINUS_SRC_ALPHA)) {
                pStage->adjustColorsForFog = ACFF_MODULATE_RGBA;
            } else {
            }

            if (!shader.sort) {
                if (pStage->stateBits & GLS_DEPTHMASK_TRUE) {
                    shader.sort = SS_SEE_THROUGH;
                } else {
                    shader.sort = SS_BLEND0;
                }
            }
        }
    }

    if (!shader.sort) {
        shader.sort = SS_OPAQUE;
    }

    if (stage > 1 && r_vertexLight->integer) {
        VertexLightingCollapse();
        stage = 1;
        hasLightmapStage = qfalse;
    }

    if (stage > 1 && CollapseMultitexture()) {
        stage--;
    }

    if (shader.lightmapIndex >= 0 && !hasLightmapStage) {
        Com_DPrintf("WARNING: shader '%s' has lightmap but no lightmap stage!\n", shader.name);
        shader.lightmapIndex = LIGHTMAP_NONE;
    }

    shader.numUnfoggedPasses = stage;

    if (stage == 0) {
        shader.sort = SS_FOG;
    }

    ComputeStageIteratorFunc();

    return GeneratePermanentShader();
}

static char *FindShaderInShaderText(const char *shadername)
{
    char *p = s_shaderText;
    char *token;

    if (!p) {
        return NULL;
    }

    while (1) {
        token = COM_ParseExt(&p, qtrue);
        if (token[0] == 0) {
            break;
        }

        if (token[0] == '{') {
            SkipBracedSection(&p);
            continue;
        }

        if (!Q_stricmp(token, shadername)) {
            return p;
        }

        SkipRestOfLine(&p);
    }

    return NULL;
}

shader_t *R_FindShader(const char *name, int lightmapIndex, qboolean mipRawImage)
{
    char strippedName[MAX_QPATH];
    char fileName[MAX_QPATH];
    int i, hash;
    char *shaderText;
    image_t *image;
    shader_t *sh;

    if (name[0] == 0) {
        return tr.defaultShader;
    }

    if (lightmapIndex >= 0 && lightmapIndex >= tr.numLightmaps) {
        lightmapIndex = LIGHTMAP_BY_VERTEX;
    }

    COM_StripExtension(name, strippedName);

    hash = generateHashValue(strippedName);

    for (sh = hashTable[hash]; sh; sh = sh->next) {
        if (sh->lightmapIndex == lightmapIndex &&
            !Q_stricmp(sh->name, strippedName)) {
            R_ReloadShaderImages(sh);
            return sh;
        }
    }

    R_SyncRenderThread();

    memset(&shader, 0, sizeof(shader));
    memset(&stages, 0, sizeof(stages));
    Q_strncpyz(shader.name, strippedName, sizeof(shader.name));
    shader.lightmapIndex = lightmapIndex;
    for (i = 0; i < MAX_SHADER_STAGES; i++) {
        stages[i].bundle[0].texMods = texMods[i];
    }

    shader.needsNormal = qtrue;
    shader.needsST1 = qtrue;
    shader.needsST2 = qtrue;
    shader.needsColor = qtrue;

    shaderText = FindShaderInShaderText(strippedName);
    if (shaderText) {
        if (r_printShaders->integer) {
            Com_DPrintf("*SHADER* %s\n", name);
        }

        if (!ParseShader(&shaderText)) {
            shader.defaultShader = qtrue;
        }
        sh = FinishShader();
        return sh;
    }

    Q_strncpyz(fileName, name, sizeof(fileName));
    COM_DefaultExtension(fileName, sizeof(fileName), ".tga");
    image = R_FindImageFile(fileName, mipRawImage ? GL_REPEAT : GL_CLAMP);
    if (!image) {
        Com_DPrintf("Couldn't find image for shader %s\n", name);
        shader.defaultShader = qtrue;
        return FinishShader();
    }

    if (shader.lightmapIndex == LIGHTMAP_NONE) {
        stages[0].bundle[0].image[0] = image;
        stages[0].active = qtrue;
        stages[0].rgbGen = CGEN_LIGHTING_DIFFUSE;
        stages[0].stateBits = GLS_DEFAULT;
    } else if (shader.lightmapIndex == LIGHTMAP_BY_VERTEX) {
        stages[0].bundle[0].image[0] = image;
        stages[0].active = qtrue;
        stages[0].rgbGen = CGEN_EXACT_VERTEX;
        stages[0].alphaGen = AGEN_SKIP;
        stages[0].stateBits = GLS_DEFAULT;
    } else if (shader.lightmapIndex == LIGHTMAP_2D) {
        stages[0].bundle[0].image[0] = image;
        stages[0].active = qtrue;
        stages[0].rgbGen = CGEN_VERTEX;
        stages[0].alphaGen = AGEN_VERTEX;
        stages[0].stateBits = GLS_DEPTHTEST_DISABLE |
                              GLS_SRCBLEND_SRC_ALPHA |
                              GLS_DSTBLEND_ONE_MINUS_SRC_ALPHA;
    } else if (shader.lightmapIndex == LIGHTMAP_WHITEIMAGE) {
        stages[0].bundle[0].image[0] = tr.whiteImage;
        stages[0].active = qtrue;
        stages[0].rgbGen = CGEN_IDENTITY_LIGHTING;
        stages[0].stateBits = GLS_DEFAULT;

        stages[1].bundle[0].image[0] = image;
        stages[1].active = qtrue;
        stages[1].rgbGen = CGEN_IDENTITY;
        stages[1].stateBits |= GLS_SRCBLEND_DST_COLOR | GLS_DSTBLEND_ZERO;
    } else {
        stages[0].bundle[0].image[0] = tr.lightmaps[shader.lightmapIndex];
        stages[0].bundle[0].isLightmap = qtrue;
        stages[0].active = qtrue;
        stages[0].rgbGen = CGEN_IDENTITY;
        stages[0].stateBits = GLS_DEFAULT;

        stages[1].bundle[0].image[0] = image;
        stages[1].active = qtrue;
        stages[1].rgbGen = CGEN_IDENTITY;
        stages[1].stateBits |= GLS_SRCBLEND_DST_COLOR | GLS_DSTBLEND_ZERO;
    }

    return FinishShader();
}

void R_ReloadShaderImages(shader_t *sh)
{
    int i, b, j;
    textureBundle_t *bundle;
    shaderStage_t *pStage;
    image_t *image;

    for (i = 0; i < MAX_SHADER_STAGES; i++) {
        pStage = sh->stages[i];
        if (!pStage) {
            break;
        }
        for (b = 0; b < NUM_TEXTURE_BUNDLES; b++) {
            bundle = &pStage->bundle[b];
            for (j = 0; j < MAX_IMAGE_ANIMATIONS; j++) {
                image = bundle->image[j];
                if (!image) {
                    break;
                }
                if (!image->data) {
                    R_ReloadImageFile(image);
                }
            }
        }
    }
}

qhandle_t RE_RegisterShader(const char *name)
{
    shader_t *sh;

    if (strlen(name) >= MAX_QPATH) {
        Com_DPrintf("Shader name exceeds MAX_QPATH\n");
        return 0;
    }

    sh = R_FindShader(name, LIGHTMAP_2D, qtrue);

    if (sh->defaultShader) {
        return 0;
    }

    return sh->index;
}

qhandle_t RE_RegisterShaderNoMip(const char *name)
{
    shader_t *sh;

    if (strlen(name) >= MAX_QPATH) {
        Com_DPrintf("Shader name exceeds MAX_QPATH\n");
        return 0;
    }

    sh = R_FindShader(name, LIGHTMAP_2D, qfalse);

    if (sh->defaultShader) {
        return 0;
    }

    return sh->index;
}

shader_t *R_GetShaderByHandle(qhandle_t hShader)
{
    if (hShader < 0) {
        Com_DPrintf("R_GetShaderByHandle: out of range hShader '%d'\n", hShader);
        return tr.defaultShader;
    }
    if (hShader >= tr.numShaders) {
        Com_DPrintf("R_GetShaderByHandle: out of range hShader '%d'\n", hShader);
        return tr.defaultShader;
    }
    return tr.shaders[hShader];
}

void R_ShaderList_f(void)
{
    int i, j;
    int count;
    shader_t *shader;

    Com_DPrintf("-----------------------\n");

    count = 0;
    for (i = 0; i < tr.numShaders; i++) {
        if (Cmd_Argc() > 1) {
            shader = tr.sortedShaders[i];
        } else {
            shader = tr.shaders[i];
        }

        Com_DPrintf("%i ", shader->numUnfoggedPasses);

        if (shader->lightmapIndex >= 0) {
            Com_DPrintf("L ");
        } else {
            Com_DPrintf("  ");
        }
        if (shader->multitextureEnv == GL_ADD) {
            Com_DPrintf("MT(a) ");
        } else if (shader->multitextureEnv == GL_MODULATE) {
            Com_DPrintf("MT(m) ");
        } else if (shader->multitextureEnv == GL_DECAL) {
            Com_DPrintf("MT(d) ");
        } else {
            Com_DPrintf("      ");
        }
        if (shader->explicitlyDefined) {
            Com_DPrintf("E ");
        } else {
            Com_DPrintf("  ");
        }

        if (shader->optimalStageIteratorFunc == RB_StageIteratorGeneric) {
            Com_DPrintf("gen ");
        } else if (shader->optimalStageIteratorFunc == RB_StageIteratorSky) {
            Com_DPrintf("sky ");
        } else if (shader->optimalStageIteratorFunc == RB_StageIteratorLightmappedMultitexture) {
            Com_DPrintf("lmmt");
        } else if (shader->optimalStageIteratorFunc == RB_StageIteratorVertexLitTexture) {
            Com_DPrintf("vlt ");
        } else {
            Com_DPrintf("    ");
        }

        if (shader->defaultShader) {
            Com_DPrintf(": %s (DEFAULTED)\n", shader->name);
        } else {
            Com_DPrintf(": %s\n", shader->name);
        }
        for (j = 0; j < shader->numUnfoggedPasses; j++) {
            if (!shader->defaultShader) {
                Com_DPrintf("                > %s\n", shader->stages[j]->bundle[0].image[0]->imgName);
            }
        }
        count++;
    }
    Com_DPrintf("%i total shaders\n", count);
    Com_DPrintf("------------------\n");
}

void ScanAndLoadShaderFiles(void)
{
    char *buf;
    int len;

    len = FS_ReadFile("scripts/shaders.txt", (void **)&buf);
    if (!buf) {
        Com_Error(ERR_FATAL, "Couldn't load shaders");
    }

    s_shaderText = Hunk_Alloc(len + 1, "shadertext");
    Com_Memcpy(s_shaderText, buf, len);
    s_shaderText[len] = 0;

    FS_FreeFile(buf);
}

static void CreateInternalShaders(void)
{
    tr.numShaders = 0;

    memset(&shader, 0, sizeof(shader));
    memset(&stages, 0, sizeof(stages));

    Q_strncpyz(shader.name, "<default>", sizeof(shader.name));

    shader.lightmapIndex = LIGHTMAP_NONE;
    stages[0].bundle[0].image[0] = tr.defaultImage;
    stages[0].active = qtrue;
    stages[0].stateBits = GLS_DEFAULT;
    tr.defaultShader = FinishShader();

    Q_strncpyz(shader.name, "<stencil shadow>", sizeof(shader.name));
    shader.sort = SS_STENCIL_SHADOW;
    tr.shadowShader = FinishShader();
}

static void CreateExternalShaders(void)
{
    tr.flareShader = R_FindShader("flareShader", LIGHTMAP_NONE, qtrue);
    tr.whiteShader = R_FindShader("white", LIGHTMAP_NONE, qtrue);
}

void R_InitShaders(void)
{
    Com_DPrintf("R_InitShaders:\n");

    memset(hashTable, 0, sizeof(hashTable));

    CreateInternalShaders();

    CreateExternalShaders();
}
