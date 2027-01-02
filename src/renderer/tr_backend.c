/* tr_backend.c; the DC back end: GL state cache, view setup, surface list, 2D quads and frame end. */
#define NULL ((void *)0)

#define ERR_DROP 1
#define ENTITYNUM_WORLD 1022
#define RDF_HYPERSPACE 4
#define RF_DEPTHHACK 8
#define CT_FRONT_SIDED 0
#define CT_BACK_SIDED 1
#define CT_TWO_SIDED 2

#define GL_FRONT 0x0404
#define GL_BACK 0x0405
#define GL_CULL_FACE 0x0B44
#define GL_BLEND 0x0BE2
#define GL_DEPTH_TEST 0x0B71
#define GL_CLIP_PLANE0 0x3000
#define GL_PROJECTION 0x1701
#define GL_MODELVIEW 0x1700
#define GL_DEPTH_BUFFER_BIT 0x0100
#define GL_TEXTURE0_ARB 0x84C0
#define GL_TEXTURE1_ARB 0x84C1
#define GL_NEVER 0x0200
#define GL_EQUAL 0x0202
#define GL_LEQUAL 0x0203
#define GL_ZERO 0
#define GL_ONE 1
#define GL_SRC_COLOR 0x0300
#define GL_ONE_MINUS_SRC_COLOR 0x0301
#define GL_SRC_ALPHA 0x0302
#define GL_ONE_MINUS_SRC_ALPHA 0x0303
#define GL_DST_ALPHA 0x0304
#define GL_ONE_MINUS_DST_ALPHA 0x0305
#define GL_DST_COLOR 0x0306
#define GL_ONE_MINUS_DST_COLOR 0x0307
#define GL_SRC_ALPHA_SATURATE 0x0308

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

#define SHADER_MAX_VERTEXES 1000
#define SHADER_MAX_INDEXES 6000

#define DotProduct(x, y) ((x)[0] * (y)[0] + (x)[1] * (y)[1] + (x)[2] * (y)[2])

typedef float vec_t;
typedef vec_t vec3_t[3];
typedef vec_t vec4_t[4];
typedef vec_t vec2_t[2];
typedef unsigned char byte;
typedef int qboolean;
typedef int qhandle_t;

typedef struct cvar_s {
    char pad0[28];
    float value;
    int integer;
} cvar_t;

typedef struct {
    int currenttextures[2];
    int currenttmu;
    int texEnv[2];
    int faceCulling;
    unsigned long glStateBits;
} glstate_t;

typedef struct image_s {
    char imgName[64];
    int width;
    int height;
    int texnum;
    int frameUsed;
    int internalFormat;
    int TMU;
    int wrapClampMode;
    struct image_s *next;
    int tag;
    int pad100;
    void *data;
    char pad108[28];
} image_t;

typedef struct shader_s {
    char name[64];
    int pad64;
    int index;
    char pad72[24];
    int entityMergable;
} shader_t;

typedef struct {
    vec3_t origin;
    vec3_t axis[3];
    vec3_t viewOrigin;
    float modelMatrix[16];
} orientationr_t;

typedef struct {
    vec3_t normal;
    float dist;
    byte type;
    byte signbits;
    byte pad[2];
} cplane_t;

typedef struct {
    orientationr_t or;
    orientationr_t world;
    vec3_t pvsOrigin;
    qboolean isPortal;
    qboolean isMirror;
    int frameSceneNum;
    int frameCount;
    cplane_t portalPlane;
    int viewportX, viewportY, viewportWidth, viewportHeight;
    float fovX, fovY;
    float projectionMatrix[16];
    char pad384[104];
    float zFar;
} viewParms_t;

typedef struct {
    int pad0[4];
    int x, y, width, height;
    char pad32[56];
    int time;
    int rdflags;
    byte areamask[32];
    qboolean areamaskModified;
    float floatTime;
    char pad136[256];
    int num_entities;
    struct trRefEntity_s *entities;
    int num_dlights;
    struct dlight_s *dlights;
    int numPolys;
    void *polys;
    int numDrawSurfs;
    void *drawSurfs;
} trRefdef_t;

typedef struct {
    int reType;
    int renderfx;
    char pad8[120];
    float shaderTime;
    char pad132[8];
} refEntity_t;

typedef struct trRefEntity_s {
    refEntity_t e;
    float axisLength;
    qboolean needDlights;
    char pad148[44];
} trRefEntity_t;

typedef struct {
    int c_surfaces, c_shaders, c_vertexes, c_indexes, c_totalIndexes;
    float c_overDraw;
    int c_dlightVertexes;
    int c_dlightIndexes;
    int c_flareAdds;
    int c_flareTests;
    int c_flareRenders;
    int pad44;
} backEndCounters_t;

typedef struct {
    trRefdef_t refdef;
    viewParms_t viewParms;
    orientationr_t or;
    backEndCounters_t pc;
    qboolean isHyperspace;
    trRefEntity_t *currentEntity;
    qboolean skyRenderedThisView;
    qboolean projection2D;
    trRefEntity_t entity2D;
} backEndState_t;

typedef struct {
    int c_sphere_cull_patch_in, c_sphere_cull_patch_clip, c_sphere_cull_patch_out;
    int c_box_cull_patch_in, c_box_cull_patch_clip, c_box_cull_patch_out;
    int c_sphere_cull_md3_in, c_sphere_cull_md3_clip, c_sphere_cull_md3_out;
    int c_box_cull_md3_in, c_box_cull_md3_clip, c_box_cull_md3_out;
    int c_leafs;
    int c_dlightSurfaces;
    int c_dlightSurfacesCulled;
} frontEndCounters_t;

typedef struct {
    qboolean registered;
    int pad4;
    int frameCount;
    int pad12[2];
    int frameSceneNum;
    int pad24[3];
    image_t *defaultImage;
    image_t *pad40;
    image_t *fogImage;
    image_t *dlightImage;
    char pad52[32];
    shader_t *whiteShader;
    char pad88[1032];
    trRefEntity_t worldEntity;
    char pad1312[12];
    viewParms_t viewParms;
    char pad1816[136];
    trRefdef_t refdef;
    int viewCluster;
    char pad2380[24];
    frontEndCounters_t pc;
} trGlobals_t;

typedef struct {
    unsigned sort;
    int *surface;
} drawSurf_t;

typedef struct {
    unsigned int indexes[SHADER_MAX_INDEXES];
    vec4_t xyz[SHADER_MAX_VERTEXES];
    vec4_t normal[SHADER_MAX_VERTEXES];
    vec2_t texCoords[SHADER_MAX_VERTEXES][2];
    byte vertexColors[SHADER_MAX_VERTEXES][4];
    char pad76000[24000];
    shader_t *shader;
    int pad100004[2];
    int numIndexes;
    int numVertexes;
} shaderCommands_t;

typedef struct {
    float x[4];
    float y[4];
    float s[4];
    float t[4];
    int color[4];
} polyQuad_t;

typedef struct {
    int x, y;
    float s, t;
} polyVert_t;

extern trGlobals_t tr;
extern glstate_t glState;
extern shaderCommands_t tess;
extern cvar_t *r_nobind;
extern cvar_t *r_speeds;
extern void (*qglActiveTextureARB)(int unit);
extern void (*qglClientActiveTextureARB)(int unit);
extern void (*rb_surfaceTable[])(void *surface);

void Com_DPrintf(const char *fmt, ...);
void Com_Error(int code, const char *fmt, ...);
void *memset(void *dest, int c, unsigned long count);
float _builtin_fsrra(float x);

void qglBindTexture(image_t *image);
void qglBlendFunc(int src, int dst);
void qglClear(int bits);
void qglClipPlane(int plane, float *equation);
void qglCullFace(int mode);
void qglDepthFunc(int func);
void qglDepthMask(int flag);
void qglDisable(int cap);
void qglEnable(int cap);
void qglLoadIdentity(void);
void qglLoadMatrixf(const float *m);
void qglMatrixMode(int mode);
void qglOrtho(float left, float right, float bottom, float top, float zNear, float zFar);
void DC_SetRenderArea(int x, int y, int w, int h);
void qglViewport(int x, int y, int w, int h);
void DC_BeginFrame(void);
void DC_EndFrame(int show);
int Sys_Milliseconds(void);
int LongSwap(int l);
int R_SumOfUsedImages(void);
void R_ReloadImageFile(image_t *image);
void R_TransformDlights(int count, struct dlight_s *dl, orientationr_t *or);
void R_RotateForEntity(const trRefEntity_t *ent, const viewParms_t *viewParms, orientationr_t *or);
void R_DecomposeSort(unsigned sort, int *entityNum, shader_t **shader, int *fogNum, int *dlightMap);
void R_ToggleSmpFrame(void);
void RB_BeginSurface(shader_t *shader, int fogNum);
void RB_EndSurface(void);
shader_t *R_GetShaderByHandle(qhandle_t hShader);
void RB_CheckOverflow(int verts, int indexes);

void RB_SetGL2D(void);

float s_flipMatrix[16] = {
    0, 0, -1, 0,
    -1, 0, 0, 0,
    0, 1, 0, 0,
    0, 0, 0, 1
};

int re_viewRects[7][4] = {
    { 0, 0, 640, 480 },
    { 32, 0, 576, 224 },
    { 32, 224, 576, 224 },
    { 0, 0, 320, 224 },
    { 320, 0, 320, 224 },
    { 0, 224, 320, 224 },
    { 320, 224, 320, 224 }
};

backEndState_t backEnd;
char backEndData[0xb7840];

void R_SyncRenderThread(void)
{
}

void GL_Bind(image_t *image)
{
    int texnum;

    if (!image) {
        Com_DPrintf("GL_Bind: NULL image\n");
        texnum = tr.defaultImage->texnum;
    } else {
        texnum = image->texnum;
    }

    if (r_nobind->integer && tr.dlightImage) {
        texnum = tr.dlightImage->texnum;
    }

    if (glState.currenttextures[glState.currenttmu] != texnum) {
        glState.currenttextures[glState.currenttmu] = texnum;
        qglBindTexture(image);
        if (!image->data) {
            R_ReloadImageFile(image);
        }
    }
}

void GL_SelectTexture(int unit)
{
    if (glState.currenttmu == unit) {
        return;
    }

    if (unit == 0) {
        qglActiveTextureARB(GL_TEXTURE0_ARB);
        qglClientActiveTextureARB(GL_TEXTURE0_ARB);
    } else if (unit == 1) {
        qglActiveTextureARB(GL_TEXTURE1_ARB);
        qglClientActiveTextureARB(GL_TEXTURE1_ARB);
    } else {
        Com_Error(ERR_DROP, "GL_SelectTexture: unit = %i", unit);
    }

    glState.currenttmu = unit;
}

void GL_BindMultitexture(image_t *image0, int env0, image_t *image1, int env1)
{
    int texnum0, texnum1;

    (void)env0;
    (void)env1;
    texnum0 = image0->texnum;
    texnum1 = image1->texnum;

    if (r_nobind->integer && tr.dlightImage) {
        texnum0 = texnum1 = tr.dlightImage->texnum;
    }

    if (glState.currenttextures[1] != texnum1) {
        GL_SelectTexture(1);
        glState.currenttextures[1] = texnum1;
        qglBindTexture(image1);
    }
    if (glState.currenttextures[0] != texnum0) {
        GL_SelectTexture(0);
        glState.currenttextures[0] = texnum0;
        qglBindTexture(image0);
    }
}

void GL_Cull(int cullType)
{
    if (glState.faceCulling == cullType) {
        return;
    }

    glState.faceCulling = cullType;

    if (cullType == CT_TWO_SIDED) {
        qglDisable(GL_CULL_FACE);
    } else {
        qglEnable(GL_CULL_FACE);

        if (cullType == CT_BACK_SIDED) {
            if (backEnd.viewParms.isMirror) {
                qglCullFace(GL_FRONT);
            } else {
                qglCullFace(GL_BACK);
            }
        } else {
            if (backEnd.viewParms.isMirror) {
                qglCullFace(GL_BACK);
            } else {
                qglCullFace(GL_FRONT);
            }
        }
    }
}

void GL_TexEnv(int env)
{
    if (env == glState.texEnv[glState.currenttmu]) {
        return;
    }

    glState.texEnv[glState.currenttmu] = env;
}

void GL_State(unsigned long stateBits)
{
    unsigned long diff = stateBits ^ glState.glStateBits;

    if (!diff) {
        return;
    }

    if (diff & GLS_DEPTHFUNC_EQUAL) {
        if (stateBits & GLS_DEPTHFUNC_EQUAL) {
            qglDepthFunc(GL_EQUAL);
        } else {
            qglDepthFunc(GL_LEQUAL);
        }
    }

    if (diff & (GLS_SRCBLEND_BITS | GLS_DSTBLEND_BITS)) {
        int srcFactor, dstFactor;

        if (stateBits & (GLS_SRCBLEND_BITS | GLS_DSTBLEND_BITS)) {
            switch (stateBits & GLS_SRCBLEND_BITS) {
            case GLS_SRCBLEND_ZERO:
                srcFactor = GL_ZERO;
                break;
            case GLS_SRCBLEND_ONE:
                srcFactor = GL_ONE;
                break;
            case GLS_SRCBLEND_DST_COLOR:
                srcFactor = GL_DST_COLOR;
                break;
            case GLS_SRCBLEND_ONE_MINUS_DST_COLOR:
                srcFactor = GL_ONE_MINUS_DST_COLOR;
                break;
            case GLS_SRCBLEND_SRC_ALPHA:
                srcFactor = GL_SRC_ALPHA;
                break;
            case GLS_SRCBLEND_ONE_MINUS_SRC_ALPHA:
                srcFactor = GL_ONE_MINUS_SRC_ALPHA;
                break;
            case GLS_SRCBLEND_DST_ALPHA:
                srcFactor = GL_DST_ALPHA;
                break;
            case GLS_SRCBLEND_ONE_MINUS_DST_ALPHA:
                srcFactor = GL_ONE_MINUS_DST_ALPHA;
                break;
            case GLS_SRCBLEND_ALPHA_SATURATE:
                srcFactor = GL_SRC_ALPHA_SATURATE;
                break;
            default:
                srcFactor = GL_ONE;
                Com_Error(ERR_DROP, "GL_State: invalid src blend state bits\n");
                break;
            }

            switch (stateBits & GLS_DSTBLEND_BITS) {
            case GLS_DSTBLEND_ZERO:
                dstFactor = GL_ZERO;
                break;
            case GLS_DSTBLEND_ONE:
                dstFactor = GL_ONE;
                break;
            case GLS_DSTBLEND_SRC_COLOR:
                dstFactor = GL_SRC_COLOR;
                break;
            case GLS_DSTBLEND_ONE_MINUS_SRC_COLOR:
                dstFactor = GL_ONE_MINUS_SRC_COLOR;
                break;
            case GLS_DSTBLEND_SRC_ALPHA:
                dstFactor = GL_SRC_ALPHA;
                break;
            case GLS_DSTBLEND_ONE_MINUS_SRC_ALPHA:
                dstFactor = GL_ONE_MINUS_SRC_ALPHA;
                break;
            case GLS_DSTBLEND_DST_ALPHA:
                dstFactor = GL_DST_ALPHA;
                break;
            case GLS_DSTBLEND_ONE_MINUS_DST_ALPHA:
                dstFactor = GL_ONE_MINUS_DST_ALPHA;
                break;
            default:
                dstFactor = GL_ONE;
                Com_Error(ERR_DROP, "GL_State: invalid dst blend state bits\n");
                break;
            }

            qglEnable(GL_BLEND);
            qglBlendFunc(srcFactor, dstFactor);
        } else {
            qglDisable(GL_BLEND);
        }
    }

    if (diff & GLS_DEPTHMASK_TRUE) {
        if (stateBits & GLS_DEPTHMASK_TRUE) {
            qglDepthMask(1);
        } else {
            qglDepthMask(0);
        }
    }

    if (diff & GLS_DEPTHTEST_DISABLE) {
        if (stateBits & GLS_DEPTHTEST_DISABLE) {
            qglDisable(GL_DEPTH_TEST);
        } else {
            qglEnable(GL_DEPTH_TEST);
        }
    }

    glState.glStateBits = stateBits;
}

void SetViewportAndScissor(void)
{
    qglMatrixMode(GL_PROJECTION);
    qglLoadMatrixf(backEnd.viewParms.projectionMatrix);
    qglMatrixMode(GL_MODELVIEW);

    qglViewport(backEnd.viewParms.viewportX, backEnd.viewParms.viewportY,
        backEnd.viewParms.viewportWidth, backEnd.viewParms.viewportHeight);
}

void RB_BeginDrawingView(void)
{
    backEnd.projection2D = 0;

    SetViewportAndScissor();

    GL_State(GLS_DEFAULT);
    qglClear(GL_DEPTH_BUFFER_BIT);

    if (backEnd.refdef.rdflags & RDF_HYPERSPACE) {
        backEnd.isHyperspace = 1;
        return;
    } else {
        backEnd.isHyperspace = 0;
    }

    glState.faceCulling = -1;

    backEnd.skyRenderedThisView = 0;

    if (backEnd.viewParms.isPortal) {
        float plane[4];
        float plane2[4];

        plane[0] = backEnd.viewParms.portalPlane.normal[0];
        plane[1] = backEnd.viewParms.portalPlane.normal[1];
        plane[2] = backEnd.viewParms.portalPlane.normal[2];
        plane[3] = backEnd.viewParms.portalPlane.dist;

        plane2[0] = DotProduct(backEnd.viewParms.or.axis[0], plane);
        plane2[1] = DotProduct(backEnd.viewParms.or.axis[1], plane);
        plane2[2] = DotProduct(backEnd.viewParms.or.axis[2], plane);
        plane2[3] = DotProduct(plane, backEnd.viewParms.or.origin) - plane[3];

        qglLoadMatrixf(s_flipMatrix);
        qglClipPlane(GL_CLIP_PLANE0, plane2);
        qglEnable(GL_CLIP_PLANE0);
    } else {
        qglDisable(GL_CLIP_PLANE0);
    }
}

void RB_RenderDrawSurfList(drawSurf_t *drawSurfs, int numDrawSurfs)
{
    shader_t *shader, *oldShader;
    int fogNum, oldFogNum;
    int entityNum, oldEntityNum;
    int dlighted, oldDlighted;
    qboolean depthRange;
    int i;
    drawSurf_t *drawSurf;
    int oldSort;
    float originalTime;

    originalTime = backEnd.refdef.floatTime;

    RB_BeginDrawingView();

    oldEntityNum = -1;
    backEnd.currentEntity = &tr.worldEntity;
    oldShader = NULL;
    oldFogNum = -1;
    oldDlighted = 0;
    oldSort = -1;
    depthRange = 0;

    backEnd.pc.c_surfaces += numDrawSurfs;

    for (i = 0, drawSurf = drawSurfs; i < numDrawSurfs; i++, drawSurf++) {
        if ((int)drawSurf->sort == oldSort) {
            rb_surfaceTable[*drawSurf->surface](drawSurf->surface);
            continue;
        }
        oldSort = drawSurf->sort;
        R_DecomposeSort(drawSurf->sort, &entityNum, &shader, &fogNum, &dlighted);

        if (shader != oldShader || fogNum != oldFogNum || dlighted != oldDlighted
            || (entityNum != oldEntityNum && !shader->entityMergable)) {
            if (oldShader != NULL) {
                RB_EndSurface();
            }
            RB_BeginSurface(shader, fogNum);
            oldShader = shader;
            oldFogNum = fogNum;
            oldDlighted = dlighted;
        }

        if (entityNum != oldEntityNum) {
            depthRange = 0;

            if (entityNum != ENTITYNUM_WORLD) {
                backEnd.currentEntity = &backEnd.refdef.entities[entityNum];
                backEnd.refdef.floatTime = originalTime - backEnd.currentEntity->e.shaderTime;

                R_RotateForEntity(backEnd.currentEntity, &backEnd.viewParms, &backEnd.or);

                if (backEnd.currentEntity->needDlights) {
                    R_TransformDlights(backEnd.refdef.num_dlights, backEnd.refdef.dlights, &backEnd.or);
                }

                if (backEnd.currentEntity->e.renderfx & RF_DEPTHHACK) {
                    depthRange = 1;
                }
            } else {
                backEnd.currentEntity = &tr.worldEntity;
                backEnd.refdef.floatTime = originalTime;
                backEnd.or = backEnd.viewParms.world;
                R_TransformDlights(backEnd.refdef.num_dlights, backEnd.refdef.dlights, &backEnd.or);
            }

            qglLoadMatrixf(backEnd.or.modelMatrix);

            oldEntityNum = entityNum;
        }

        rb_surfaceTable[*drawSurf->surface](drawSurf->surface);
    }

    if (oldShader != NULL) {
        RB_EndSurface();
    }

    qglLoadMatrixf(backEnd.viewParms.world.modelMatrix);
}

void RB_SetGL2D(void)
{
    backEnd.projection2D = 1;

    qglMatrixMode(GL_PROJECTION);
    qglLoadIdentity();
    qglOrtho(0, 640, 480, 0, 0, 1);
    qglMatrixMode(GL_MODELVIEW);
    qglLoadIdentity();
    qglViewport(tr.refdef.x, tr.refdef.y, tr.refdef.width, tr.refdef.height);

    GL_State(GLS_DEPTHTEST_DISABLE | GLS_SRCBLEND_SRC_ALPHA | GLS_DSTBLEND_ONE_MINUS_SRC_ALPHA);

    qglDisable(GL_CULL_FACE);
    qglDisable(GL_CLIP_PLANE0);

    backEnd.refdef.time = Sys_Milliseconds();
    backEnd.refdef.floatTime = backEnd.refdef.time * 0.001f;
}

void R_PerformanceCounters(void)
{
    if (r_speeds->integer == 1) {
        Com_DPrintf("%i/%i shaders/surfs %i leafs %i verts %i/%i tris %.2f mtex %.2f dc\n",
            backEnd.pc.c_shaders, backEnd.pc.c_surfaces, tr.pc.c_leafs, backEnd.pc.c_vertexes,
            backEnd.pc.c_indexes / 3, backEnd.pc.c_totalIndexes / 3,
            R_SumOfUsedImages() / (1000000.0f), backEnd.pc.c_overDraw / (float)(640 * 480));
    } else if (r_speeds->integer == 2) {
        Com_DPrintf("(patch) %i sin %i sclip  %i sout %i bin %i bclip %i bout\n",
            tr.pc.c_sphere_cull_patch_in, tr.pc.c_sphere_cull_patch_clip, tr.pc.c_sphere_cull_patch_out,
            tr.pc.c_box_cull_patch_in, tr.pc.c_box_cull_patch_clip, tr.pc.c_box_cull_patch_out);
        Com_DPrintf("(md3) %i sin %i sclip  %i sout %i bin %i bclip %i bout\n",
            tr.pc.c_sphere_cull_md3_in, tr.pc.c_sphere_cull_md3_clip, tr.pc.c_sphere_cull_md3_out,
            tr.pc.c_box_cull_md3_in, tr.pc.c_box_cull_md3_clip, tr.pc.c_box_cull_md3_out);
    } else if (r_speeds->integer == 3) {
        Com_DPrintf("viewcluster: %i\n", tr.viewCluster);
    } else if (r_speeds->integer == 4) {
        if (backEnd.pc.c_dlightVertexes) {
            Com_DPrintf("dlight srf:%i  culled:%i  verts:%i  tris:%i\n",
                tr.pc.c_dlightSurfaces, tr.pc.c_dlightSurfacesCulled,
                backEnd.pc.c_dlightVertexes, backEnd.pc.c_dlightIndexes / 3);
        }
    } else if (r_speeds->integer == 5) {
        Com_DPrintf("zFar: %.0f\n", tr.viewParms.zFar);
    } else if (r_speeds->integer == 6) {
        Com_DPrintf("flare adds:%i tests:%i renders:%i\n",
            backEnd.pc.c_flareAdds, backEnd.pc.c_flareTests, backEnd.pc.c_flareRenders);
    }

    memset(&tr.pc, 0, sizeof(tr.pc));
    memset(&backEnd.pc, 0, sizeof(backEnd.pc));
}

void R_AddDrawSurfCmd(drawSurf_t *drawSurfs, int numDrawSurfs)
{
    if (tess.numIndexes) {
        RB_EndSurface();
    }

    backEnd.refdef = tr.refdef;
    backEnd.viewParms = tr.viewParms;

    RB_RenderDrawSurfList(drawSurfs, numDrawSurfs);
}

void RE_StretchPic(float x, float y, float w, float h,
    float s1, float t1, float s2, float t2, int color, qhandle_t hShader)
{
    shader_t *shader;
    int numVerts, numIndexes;

    if (!backEnd.projection2D) {
        RB_SetGL2D();
    }

    shader = R_GetShaderByHandle(hShader);
    if (shader != tess.shader) {
        if (tess.numIndexes) {
            RB_EndSurface();
        }
        backEnd.currentEntity = &backEnd.entity2D;
        RB_BeginSurface(shader, 0);
    }

    if (tess.numVertexes + 4 >= SHADER_MAX_VERTEXES || tess.numIndexes + 6 >= SHADER_MAX_INDEXES) {
        RB_CheckOverflow(4, 6);
    }

    numVerts = tess.numVertexes;
    numIndexes = tess.numIndexes;

    tess.numVertexes += 4;
    tess.numIndexes += 6;

    tess.indexes[numIndexes] = numVerts + 3;
    tess.indexes[numIndexes + 1] = numVerts + 0;
    tess.indexes[numIndexes + 2] = numVerts + 2;
    tess.indexes[numIndexes + 3] = numVerts + 2;
    tess.indexes[numIndexes + 4] = numVerts + 0;
    tess.indexes[numIndexes + 5] = numVerts + 1;

    *(int *)tess.vertexColors[numVerts] =
        *(int *)tess.vertexColors[numVerts + 1] =
        *(int *)tess.vertexColors[numVerts + 2] =
        *(int *)tess.vertexColors[numVerts + 3] = LongSwap(color);

    tess.xyz[numVerts][0] = x;
    tess.xyz[numVerts][1] = y;
    tess.xyz[numVerts][2] = 0;

    tess.texCoords[numVerts][0][0] = s1;
    tess.texCoords[numVerts][0][1] = t1;

    tess.xyz[numVerts + 1][0] = x + w;
    tess.xyz[numVerts + 1][1] = y;
    tess.xyz[numVerts + 1][2] = 0;

    tess.texCoords[numVerts + 1][0][0] = s2;
    tess.texCoords[numVerts + 1][0][1] = t1;

    tess.xyz[numVerts + 2][0] = x + w;
    tess.xyz[numVerts + 2][1] = y + h;
    tess.xyz[numVerts + 2][2] = 0;

    tess.texCoords[numVerts + 2][0][0] = s2;
    tess.texCoords[numVerts + 2][0][1] = t2;

    tess.xyz[numVerts + 3][0] = x;
    tess.xyz[numVerts + 3][1] = y + h;
    tess.xyz[numVerts + 3][2] = 0;

    tess.texCoords[numVerts + 3][0][0] = s1;
    tess.texCoords[numVerts + 3][0][1] = t2;
}

void RE_DrawQuad2D(polyQuad_t *p, qhandle_t hShader)
{
    shader_t *shader;
    int numVerts, numIndexes;

    if (!backEnd.projection2D) {
        RB_SetGL2D();
    }

    shader = R_GetShaderByHandle(hShader);
    if (shader != tess.shader) {
        if (tess.numIndexes) {
            RB_EndSurface();
        }
        backEnd.currentEntity = &backEnd.entity2D;
        RB_BeginSurface(shader, 0);
    }

    if (tess.numVertexes + 4 >= SHADER_MAX_VERTEXES || tess.numIndexes + 6 >= SHADER_MAX_INDEXES) {
        RB_CheckOverflow(4, 6);
    }

    numVerts = tess.numVertexes;
    numIndexes = tess.numIndexes;

    tess.numVertexes += 4;
    tess.numIndexes += 6;

    tess.indexes[numIndexes] = numVerts + 3;
    tess.indexes[numIndexes + 1] = numVerts + 0;
    tess.indexes[numIndexes + 2] = numVerts + 2;
    tess.indexes[numIndexes + 3] = numVerts + 2;
    tess.indexes[numIndexes + 4] = numVerts + 0;
    tess.indexes[numIndexes + 5] = numVerts + 1;

    *(int *)tess.vertexColors[numVerts] = LongSwap(p->color[0]);
    *(int *)tess.vertexColors[numVerts + 1] = LongSwap(p->color[1]);
    *(int *)tess.vertexColors[numVerts + 2] = LongSwap(p->color[2]);
    *(int *)tess.vertexColors[numVerts + 3] = LongSwap(p->color[3]);

    tess.xyz[numVerts][0] = p->x[0];
    tess.xyz[numVerts][1] = p->y[0];
    tess.xyz[numVerts][2] = 0;

    tess.texCoords[numVerts][0][0] = p->s[0];
    tess.texCoords[numVerts][0][1] = p->t[0];

    tess.xyz[numVerts + 1][0] = p->x[1];
    tess.xyz[numVerts + 1][1] = p->y[1];
    tess.xyz[numVerts + 1][2] = 0;

    tess.texCoords[numVerts + 1][0][0] = p->s[1];
    tess.texCoords[numVerts + 1][0][1] = p->t[1];

    tess.xyz[numVerts + 2][0] = p->x[2];
    tess.xyz[numVerts + 2][1] = p->y[2];
    tess.xyz[numVerts + 2][2] = 0;

    tess.texCoords[numVerts + 2][0][0] = p->s[2];
    tess.texCoords[numVerts + 2][0][1] = p->t[2];

    tess.xyz[numVerts + 3][0] = p->x[3];
    tess.xyz[numVerts + 3][1] = p->y[3];
    tess.xyz[numVerts + 3][2] = 0;

    tess.texCoords[numVerts + 3][0][0] = p->s[3];
    tess.texCoords[numVerts + 3][0][1] = p->t[3];
}

void RE_DrawPoly2D(polyVert_t *verts, int numVerts, qhandle_t hShader, int color)
{
    shader_t *shader;
    int i, j;
    int base, n;

    if (!backEnd.projection2D) {
        RB_SetGL2D();
    }

    shader = R_GetShaderByHandle(hShader);
    if (shader != tess.shader) {
        if (tess.numIndexes) {
            RB_EndSurface();
        }
        backEnd.currentEntity = &backEnd.entity2D;
        RB_BeginSurface(shader, 0);
    }

    if (tess.numVertexes + numVerts >= SHADER_MAX_VERTEXES
        || tess.numIndexes + (numVerts - 2) * 3 >= SHADER_MAX_INDEXES) {
        RB_CheckOverflow(numVerts, (numVerts - 2) * 3);
    }

    n = tess.numVertexes;
    color = LongSwap(color);
    for (i = 0; i < numVerts; i++, n++, verts++) {
        tess.xyz[n][0] = verts->x;
        tess.xyz[n][1] = verts->y;
        tess.xyz[n][2] = 0;
        tess.texCoords[n][0][0] = verts->s;
        tess.texCoords[n][0][1] = verts->t;
        *(int *)tess.vertexColors[n] = color;
    }

    base = tess.numVertexes;
    n = tess.numIndexes;
    for (i = 0, j = numVerts - 1; i < j - 1; j--, i++) {
        tess.indexes[n++] = base + j;
        tess.indexes[n++] = base + i;
        tess.indexes[n++] = base + j - 1;
        if (j - 1 > i + 1) {
            tess.indexes[n++] = base + j - 1;
            tess.indexes[n++] = base + i;
            tess.indexes[n++] = base + i + 1;
        }
    }

    tess.numVertexes += numVerts;
    tess.numIndexes += (numVerts - 2) * 3;
}

void RE_DrawLines2D(polyVert_t *points, int numPoints, float width, int color)
{
    polyVert_t verts[4];
    int i;
    int dx, dy;
    polyVert_t *p;
    float scale, a, b;

    p = points;
    for (i = 0; i < numPoints - 1; i++, p++) {
        dx = p[0].y - p[1].y - p[1].x + p[0].x;
        dy = p[1].x - p[0].x - p[1].y + p[0].y;
        scale = width * _builtin_fsrra((float)(dx * dx + dy * dy));
        a = dx * scale;
        b = dy * scale;

        verts[0].x = p[0].x - b;
        verts[0].y = p[0].y + a;
        verts[1].x = p[1].x - a;
        verts[1].y = p[1].y - b;
        verts[2].x = p[1].x + b;
        verts[2].y = p[1].y - a;
        verts[3].x = p[0].x + a;
        verts[3].y = p[0].y + b;

        RE_DrawPoly2D(verts, 4, tr.whiteShader->index, color);
    }
}

void RE_BeginFrame(int viewport)
{
    int *rect = re_viewRects[viewport];

    tr.refdef.x = rect[0];
    tr.refdef.y = rect[1];
    tr.refdef.width = rect[2];
    tr.refdef.height = rect[3];
    DC_SetRenderArea(rect[0], rect[1], rect[2], rect[3]);

    backEnd.projection2D = 0;
    tr.frameSceneNum = 0;
    R_ToggleSmpFrame();
    DC_BeginFrame();

    glState.glStateBits = 0x10112;
    glState.faceCulling = CT_TWO_SIDED;
    glState.currenttextures[0] = 0;
    glState.currenttextures[1] = 0;
}

void RE_EndFrame(int show)
{
    if (!tr.registered) {
        return;
    }

    if (tess.numIndexes) {
        RB_EndSurface();
    }

    DC_EndFrame(show);

    if (show) {
        tr.frameCount++;
    }

    if (r_speeds->integer) {
        R_PerformanceCounters();
    }
}
