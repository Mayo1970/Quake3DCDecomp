/* tr_init.c; the DC renderer setup: default GL state, cvar registration, R_Init and registration helpers. */
#define NULL ((void *)0)

#define FUNCTABLE_SIZE 1024

#define GL_LEQUAL 0x0203
#define GL_FRONT 0x0404
#define GL_CULL_FACE 0x0B44
#define GL_DEPTH_TEST 0x0B71
#define GL_BLEND 0x0BE2
#define GL_TEXTURE_2D 0x0DE1
#define GL_MODULATE 0x2100
#define GL_VERTEX_ARRAY 0x8074

typedef struct cvar_s cvar_t;
typedef struct memzone_s memzone_t;

typedef struct {
    int currenttextures[2];
    int currenttmu;
    int texEnv[2];
    int faceCulling;
    unsigned long glStateBits;
} glstate_t;

typedef struct {
    char name[80];
    void *data[3];
    int tag;
    int pad96[2];
    int numData;
} model_t;

typedef struct {
    char name[96];
    int tag;
    int pad100;
    int texnum;
} image_t;

typedef struct {
    int registered;
    char pad4[2372];
    int viewCluster;
    char pad2380[88];
    int tag;
    memzone_t *zone;
    model_t *models[1024];
    int numModels;
    int numImages;
    image_t *images[2048];
    char pad14772[12296];
    float sinTable[FUNCTABLE_SIZE];
    float squareTable[FUNCTABLE_SIZE];
    float triangleTable[FUNCTABLE_SIZE];
    float sawToothTable[FUNCTABLE_SIZE];
    float inverseSawToothTable[FUNCTABLE_SIZE];
    char pad47548[1024];
} trGlobals_t;

extern trGlobals_t tr;
extern char backEnd[1296];
extern char backEndData[0xb7840];
extern char tess[0x186c0];

void *memset(void *dest, int c, unsigned long count);
cvar_t *Cvar_Get(const char *name, const char *value, int flags);
void Cvar_SetValue(const char *name, float value);
void Com_DPrintf(const char *fmt, ...);
void Zone_Free(memzone_t *zone, void *ptr);
void _builtin_fsca(long angle, float *sinv, float *cosv);

void qglCullFace(int mode);
void qglDeleteTextures(image_t *image);
void qglDepthFunc(int func);
void qglDepthMask(int flag);
void qglDisable(int cap);
void qglEnable(int cap);
void qglEnableClientState(int array);
void DC_InitGL(void);
void R_SyncRenderThread(void);
void GL_TexEnv(int env);
void R_InitFogTable(void);
void R_InitImages(void);
void R_DeleteTextures(void);
void R_InitSkins(void);
void R_ModelInit(void);
void R_NoiseInit(void);
void R_ToggleSmpFrame(void);
void RE_ClearScene(void);
void ScanAndLoadShaderFiles(void);
void R_InitShaders(void);

glstate_t glState;

cvar_t *r_flareSize;
cvar_t *r_flareFade;
cvar_t *r_railWidth;
cvar_t *r_railCoreWidth;
cvar_t *r_railSegmentLength;
cvar_t *r_ignore;
cvar_t *r_verbose;
cvar_t *r_ignoreFastPath;
cvar_t *r_znear;
cvar_t *r_stencilbits;
cvar_t *r_depthbits;
cvar_t *r_colorbits;
cvar_t *g_8c4a82e8;
cvar_t *r_measureOverdraw;
cvar_t *r_lodscale;
cvar_t *r_primitives;
cvar_t *r_drawSun;
cvar_t *r_dynamiclight;
cvar_t *r_dlightBacks;
cvar_t *r_norefresh;
cvar_t *r_drawentities;
cvar_t *r_drawworld;
cvar_t *r_speeds;
cvar_t *r_detailTextures;
cvar_t *r_novis;
cvar_t *r_nocull;
cvar_t *r_facePlaneCull;
cvar_t *r_nocurves;
cvar_t *r_showcluster;
cvar_t *r_mode;
cvar_t *r_fullscreen;
cvar_t *r_gamma;
cvar_t *g_8c4a8338;
cvar_t *r_ignorehwgamma;
cvar_t *r_allowExtensions;
cvar_t *r_ext_compressed_textures;
cvar_t *r_ext_gamma_control;
cvar_t *r_ext_multitexture;
cvar_t *r_ext_texture_env_add;
cvar_t *r_nobind;
cvar_t *r_singleShader;
cvar_t *r_roundImagesDown;
cvar_t *r_colorMipLevels;
cvar_t *r_drawBuffer;
cvar_t *r_swapInterval;
cvar_t *r_offsetFactor;
cvar_t *r_offsetUnits;
cvar_t *r_fullbright;
cvar_t *r_lightmap;
cvar_t *r_vertexLight;
cvar_t *r_showsky;
cvar_t *r_clear;
cvar_t *r_shadows;
cvar_t *r_flares;
cvar_t *r_intensity;
cvar_t *r_lockpvs;
cvar_t *r_noportals;
cvar_t *r_portalOnly;
cvar_t *r_subdivisions;
cvar_t *r_lodCurveError;
cvar_t *r_skipBackEnd;
cvar_t *r_ignoreGLErrors;
cvar_t *r_overBrightBits;
cvar_t *r_mapOverBrightBits;
cvar_t *r_debugSurface;
cvar_t *r_showImages;
cvar_t *r_debugSort;
cvar_t *r_printShaders;
int qglMultiTexCoord2fARB;
int qglActiveTextureARB;
int qglClientActiveTextureARB;
cvar_t *r_customwidth;
cvar_t *r_customheight;
cvar_t *r_customaspect;
cvar_t *r_ambientScale;
cvar_t *r_directedScale;
cvar_t *r_debugLight;

void GL_SetDefaultState(void);

void InitOpenGL(void)
{
    DC_InitGL();
    GL_SetDefaultState();
}

void GL_SetDefaultState(void)
{
    qglCullFace(GL_FRONT);
    qglEnable(GL_TEXTURE_2D);
    GL_TexEnv(GL_MODULATE);
    qglDepthFunc(GL_LEQUAL);
    qglEnableClientState(GL_VERTEX_ARRAY);
    glState.glStateBits = 0x10100;
    qglDepthMask(1);
    qglDisable(GL_DEPTH_TEST);
    qglDisable(GL_CULL_FACE);
    qglDisable(GL_BLEND);
    glState.glStateBits = 0x10112;
    glState.faceCulling = 2;
}

void R_Register(void)
{
    r_allowExtensions = Cvar_Get("r_allowExtensions", "1", 0);
    r_ext_compressed_textures = Cvar_Get("r_ext_compress_textures", "1", 0);
    r_ext_gamma_control = Cvar_Get("r_ext_gamma_control", "1", 0);
    r_ext_multitexture = Cvar_Get("r_ext_multitexture", "1", 0);
    r_ext_texture_env_add = Cvar_Get("r_ext_texture_env_add", "1", 0);
    r_roundImagesDown = Cvar_Get("r_roundImagesDown", "1", 0);
    r_colorMipLevels = Cvar_Get("r_colorMipLevels", "0", 0);
    r_detailTextures = Cvar_Get("r_detailtextures", "1", 0);
    r_colorbits = Cvar_Get("r_colorbits", "0", 0);
    r_stencilbits = Cvar_Get("r_stencilbits", "8", 0);
    r_depthbits = Cvar_Get("r_depthbits", "0", 0);
    r_overBrightBits = Cvar_Get("r_overBrightBits", "1", 0);
    r_ignorehwgamma = Cvar_Get("r_ignorehwgamma", "0", 0);
    r_mode = Cvar_Get("r_mode", "3", 0);
    r_fullscreen = Cvar_Get("r_fullscreen", "1", 0);
    r_customwidth = Cvar_Get("r_customwidth", "1600", 0);
    r_customheight = Cvar_Get("r_customheight", "1024", 0);
    r_customaspect = Cvar_Get("r_customaspect", "1", 0);
    r_vertexLight = Cvar_Get("r_vertexLight", "0", 0);
    r_subdivisions = Cvar_Get("r_subdivisions", "4", 0);
    r_ignoreFastPath = Cvar_Get("r_ignoreFastPath", "1", 0);
    r_fullbright = Cvar_Get("r_fullbright", "0", 0);
    r_mapOverBrightBits = Cvar_Get("r_mapOverBrightBits", "2", 0);
    r_intensity = Cvar_Get("r_intensity", "1", 0);
    r_singleShader = Cvar_Get("r_singleShader", "0", 0);
    r_lodCurveError = Cvar_Get("r_lodCurveError", "64", 0);
    r_flares = Cvar_Get("r_flares", "0", 0);
    r_znear = Cvar_Get("r_znear", "4", 0);
    r_ignoreGLErrors = Cvar_Get("r_ignoreGLErrors", "1", 0);
    r_drawSun = Cvar_Get("r_drawSun", "0", 0);
    r_dynamiclight = Cvar_Get("r_dynamiclight", "1", 0);
    r_dlightBacks = Cvar_Get("r_dlightBacks", "1", 0);
    r_swapInterval = Cvar_Get("r_swapInterval", "0", 0);
    r_gamma = Cvar_Get("r_gamma", "1", 0);
    r_facePlaneCull = Cvar_Get("r_facePlaneCull", "1", 0);
    r_railWidth = Cvar_Get("r_railWidth", "16", 0);
    r_railCoreWidth = Cvar_Get("r_railCoreWidth", "6", 0);
    r_railSegmentLength = Cvar_Get("r_railSegmentLength", "32", 0);
    r_primitives = Cvar_Get("r_primitives", "1", 0);
    r_ambientScale = Cvar_Get("r_ambientScale", "0.5", 0);
    r_directedScale = Cvar_Get("r_directedScale", "1", 0);
    r_showImages = Cvar_Get("r_showImages", "0", 0);
    r_debugLight = Cvar_Get("r_debuglight", "0", 0);
    r_debugSort = Cvar_Get("r_debugSort", "0", 0);
    r_printShaders = Cvar_Get("r_printShaders", "0", 0);
    r_nocurves = Cvar_Get("r_nocurves", "0", 0);
    r_drawworld = Cvar_Get("r_drawworld", "1", 0);
    r_lightmap = Cvar_Get("r_lightmap", "0", 0);
    r_portalOnly = Cvar_Get("r_portalOnly", "0", 0);
    r_flareSize = Cvar_Get("r_flareSize", "40", 0);
    r_flareFade = Cvar_Get("r_flareFade", "7", 0);
    r_skipBackEnd = Cvar_Get("r_skipBackEnd", "0", 0);
    r_measureOverdraw = Cvar_Get("r_measureOverdraw", "0", 0);
    r_lodscale = Cvar_Get("r_lodscale", "5", 0);
    r_norefresh = Cvar_Get("r_norefresh", "0", 0);
    r_drawentities = Cvar_Get("r_drawentities", "1", 0);
    r_ignore = Cvar_Get("r_ignore", "1", 0);
    r_nocull = Cvar_Get("r_nocull", "0", 0);
    r_novis = Cvar_Get("r_novis", "0", 0);
    r_showcluster = Cvar_Get("r_showcluster", "0", 0);
    r_speeds = Cvar_Get("r_speeds", "0", 0);
    r_verbose = Cvar_Get("r_verbose", "0", 0);
    r_debugSurface = Cvar_Get("r_debugSurface", "0", 0);
    r_nobind = Cvar_Get("r_nobind", "0", 0);
    r_showsky = Cvar_Get("r_showsky", "0", 0);
    r_clear = Cvar_Get("r_clear", "0", 0);
    r_offsetFactor = Cvar_Get("r_offsetfactor", "-1", 0);
    r_offsetUnits = Cvar_Get("r_offsetunits", "-2", 0);
    r_drawBuffer = Cvar_Get("r_drawBuffer", "GL_BACK", 0);
    r_lockpvs = Cvar_Get("r_lockpvs", "0", 0);
    r_noportals = Cvar_Get("r_noportals", "0", 0);
    r_shadows = Cvar_Get("cg_shadows", "1", 0);
}

void R_Init(void)
{
    int i;
    float s, c;

    memset(&tr, 0, sizeof(tr));
    memset(backEnd, 0, sizeof(backEnd));
    memset(backEndData, 0, sizeof(backEndData));
    memset(tess, 0, sizeof(tess));

    for (i = 0; i < FUNCTABLE_SIZE; i++) {
        _builtin_fsca((long)(i * 65536.0f / (float)(FUNCTABLE_SIZE - 1)), &s, &c);
        tr.sinTable[i] = s;
        tr.squareTable[i] = (i < FUNCTABLE_SIZE / 2) ? 1.0f : -1.0f;
        tr.sawToothTable[i] = (float)i / FUNCTABLE_SIZE;
        tr.inverseSawToothTable[i] = 1.0f - tr.sawToothTable[i];

        if (i < FUNCTABLE_SIZE / 2) {
            if (i < FUNCTABLE_SIZE / 4) {
                tr.triangleTable[i] = (float)i / (FUNCTABLE_SIZE / 4);
            } else {
                tr.triangleTable[i] = 1.0f - tr.triangleTable[i - FUNCTABLE_SIZE / 4];
            }
        } else {
            tr.triangleTable[i] = -tr.triangleTable[i - FUNCTABLE_SIZE / 2];
        }
    }

    R_InitFogTable();
    R_NoiseInit();
    R_Register();
    R_ToggleSmpFrame();
    DC_InitGL();
    GL_SetDefaultState();
    R_InitImages();
    R_InitShaders();
    R_InitSkins();
    R_ModelInit();
}

void RE_SetLowCurveDetail(int low)
{
    if (low) {
        Cvar_SetValue("r_lodCurveError", 999);
        Cvar_SetValue("r_subdivisions", 64);
    } else {
        Cvar_SetValue("r_lodCurveError", 64);
        Cvar_SetValue("r_subdivisions", 4);
    }
}

void RE_Shutdown(void)
{
    if (tr.registered) {
        R_SyncRenderThread();
        R_DeleteTextures();
    }
    tr.registered = 0;
}

void RE_SetModelZone(memzone_t *zone)
{
    tr.zone = zone;
}

void RE_BeginRegistration(void)
{
    R_Init();
    R_SyncRenderThread();
    tr.viewCluster = -1;
    RE_ClearScene();
    tr.registered = 1;
}

int RE_SetResourceTag(int tag)
{
    int old;

    old = tr.tag;
    tr.tag = tag;
    return old;
}

void RE_FreeTaggedResources(int tag)
{
    int i, j;
    model_t *mod;
    image_t *image;

    if (tr.zone) {
        for (i = 0; i < tr.numModels; i++) {
            mod = tr.models[i];
            if (mod->data[0] && mod->tag == tag) {
                Com_DPrintf("Discarding: %s\n", mod);
                for (j = 0; j < mod->numData; j++) {
                    Zone_Free(tr.zone, mod->data[j]);
                    mod->data[j] = 0;
                }
            }
        }
    }
    for (i = 0; i < tr.numImages; i++) {
        image = tr.images[i];
        if (image->texnum && image->tag == tag) {
            Com_DPrintf("Discarding: %s\n", image);
            qglDeleteTextures(image);
        }
    }
}

void RE_LoadShaderFiles(void)
{
    ScanAndLoadShaderFiles();
}
