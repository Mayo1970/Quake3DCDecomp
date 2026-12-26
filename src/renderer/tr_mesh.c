/* tr_mesh.c; triangle model (md3) culling, fog and surface adds; it draws only md3[0] and adds no shadow surfaces. */
#define CULL_IN 0
#define CULL_CLIP 1
#define CULL_OUT 2

#define RF_THIRD_PERSON 2
#define RF_WRAP_FRAMES 512
#define RDF_NOWORLDMODEL 1

#define MAX_SHADERS 1024

typedef float vec_t;
typedef vec_t vec3_t[3];
typedef unsigned char byte;
typedef int qboolean;
typedef int surfaceType_t;
typedef struct cvar_s {
    char pad0[28];
    float value;
    int integer;
} cvar_t;

typedef struct shader_s {
    char pad0[4];
} shader_t;

typedef struct {
    int reType;
    int renderfx;
    int hModel;
    vec3_t lightingOrigin;
    float shadowPlane;
    vec3_t axis[3];
    int nonNormalizedAxes;
    vec3_t origin;
    int frame;
    vec3_t oldorigin;
    int oldframe;
    float backlerp;
    int skinNum;
    int customSkin;
    int customShader;
    char pad116[24];
} refEntity_t;

typedef struct {
    refEntity_t e;
} trRefEntity_t;

typedef struct {
    vec3_t bounds[2];
    vec3_t localOrigin;
    float radius;
    char name[16];
} md3Frame_t;

typedef struct {
    char name[64];
    int shaderIndex;
} md3Shader_t;

typedef struct {
    int ident;
    char name[64];
    int flags;
    int numFrames;
    int numShaders;
    int numVerts;
    int numTriangles;
    int ofsTriangles;
    int ofsShaders;
    int ofsSt;
    int ofsXyzNormals;
    int ofsEnd;
} md3Surface_t;

typedef struct {
    int ident;
    int version;
    char name[64];
    int flags;
    int numFrames;
    int numTags;
    int numSurfaces;
    int numSkins;
    int ofsFrames;
    int ofsTags;
    int ofsSurfaces;
    int ofsEnd;
} md3Header_t;

typedef struct {
    char name[64];
    int type;
    int index;
    int dataSize;
    void *bmodel;
    md3Header_t *md3[1];
} model_t;

typedef struct {
    char name[64];
    shader_t *shader;
} skinSurface_t;

typedef struct {
    char name[64];
    int numSurfaces;
    skinSurface_t *surfaces[1];
} skin_t;

typedef struct {
    int originalBrushNumber;
    vec3_t bounds[2];
    char pad28[44];
} fog_t;

typedef struct {
    char pad0[180];
    int numfogs;
    fog_t *fogs;
} world_t;

typedef struct {
    char pad0[92];
    int rdflags;
    char pad96[328];
} trRefdef_t;

typedef struct {
    int c_sphere_cull_md3_in, c_sphere_cull_md3_clip, c_sphere_cull_md3_out;
    int c_box_cull_md3_in, c_box_cull_md3_clip, c_box_cull_md3_out;
} frontEndCounters_t;

typedef struct {
    char pad0[28];
    world_t *world;
    char pad32[32];
    shader_t *defaultShader;
    char pad68[1252];
    model_t *currentModel;
    char pad1324[260];
    qboolean isPortal;
    char pad1588[364];
    trRefdef_t refdef;
    char pad2376[52];
    frontEndCounters_t pc;
    char pad2452[12324];
    shader_t *shaders[MAX_SHADERS];
    char pad18872[4096];
    int numSkins;
} trGlobals_t;

extern trGlobals_t g_8c4a83ec;
#define tr g_8c4a83ec

extern cvar_t *r_shadows;

int R_CullLocalBox(vec3_t bounds[2]);
int R_CullLocalPointAndRadius(vec3_t pt, float radius);
void R_SetupEntityLighting(const trRefdef_t *refdef, trRefEntity_t *ent);
void R_AddDrawSurf(surfaceType_t *surface, shader_t *shader, int fogIndex, int dlightMap);
shader_t *R_GetShaderByHandle(int hShader);
skin_t *R_GetSkinByHandle(int hSkin);
void Com_DPrintf(const char *fmt, ...);
/* the runtime strcmp at 0x8c0b7090 is named _slow_strcmp1 in other units */
int _slow_strcmp1(const char *a, const char *b);
#define strcmp _slow_strcmp1

#define VectorAdd(a, b, c) ((c)[0] = (a)[0] + (b)[0], (c)[1] = (a)[1] + (b)[1], (c)[2] = (a)[2] + (b)[2])

static int R_CullModel(md3Header_t *header, trRefEntity_t *ent)
{
    vec3_t bounds[2];
    md3Frame_t *oldFrame, *newFrame;
    int i;

    newFrame = (md3Frame_t *)((byte *)header + header->ofsFrames) + ent->e.frame;
    oldFrame = (md3Frame_t *)((byte *)header + header->ofsFrames) + ent->e.oldframe;

    if (!ent->e.nonNormalizedAxes) {
        if (ent->e.frame == ent->e.oldframe) {
            switch (R_CullLocalPointAndRadius(newFrame->localOrigin, newFrame->radius)) {
            case CULL_OUT:
                tr.pc.c_sphere_cull_md3_out++;
                return CULL_OUT;

            case CULL_IN:
                tr.pc.c_sphere_cull_md3_in++;
                return CULL_IN;

            case CULL_CLIP:
                tr.pc.c_sphere_cull_md3_clip++;
                break;
            }
        } else {
            int sphereCull, sphereCullB;

            sphereCull = R_CullLocalPointAndRadius(newFrame->localOrigin, newFrame->radius);
            if (newFrame == oldFrame) {
                sphereCullB = sphereCull;
            } else {
                sphereCullB = R_CullLocalPointAndRadius(oldFrame->localOrigin, oldFrame->radius);
            }

            if (sphereCull == sphereCullB) {
                if (sphereCull == CULL_OUT) {
                    tr.pc.c_sphere_cull_md3_out++;
                    return CULL_OUT;
                } else if (sphereCull == CULL_IN) {
                    tr.pc.c_sphere_cull_md3_in++;
                    return CULL_IN;
                } else {
                    tr.pc.c_sphere_cull_md3_clip++;
                }
            }
        }
    }

    for (i = 0; i < 3; i++) {
        bounds[0][i] = oldFrame->bounds[0][i] < newFrame->bounds[0][i] ? oldFrame->bounds[0][i] : newFrame->bounds[0][i];
        bounds[1][i] = oldFrame->bounds[1][i] > newFrame->bounds[1][i] ? oldFrame->bounds[1][i] : newFrame->bounds[1][i];
    }

    switch (R_CullLocalBox(bounds)) {
    case CULL_IN:
        tr.pc.c_box_cull_md3_in++;
        return CULL_IN;
    case CULL_CLIP:
        tr.pc.c_box_cull_md3_clip++;
        return CULL_CLIP;
    case CULL_OUT:
    default:
        tr.pc.c_box_cull_md3_out++;
        return CULL_OUT;
    }
}

int R_ComputeFogNum(md3Header_t *header, trRefEntity_t *ent)
{
    int i, j;
    fog_t *fog;
    md3Frame_t *md3Frame;
    vec3_t localOrigin;

    if (tr.refdef.rdflags & RDF_NOWORLDMODEL) {
        return 0;
    }

    md3Frame = (md3Frame_t *)((byte *)header + header->ofsFrames) + ent->e.frame;
    VectorAdd(ent->e.origin, md3Frame->localOrigin, localOrigin);
    for (i = 1; i < tr.world->numfogs; i++) {
        fog = &tr.world->fogs[i];
        for (j = 0; j < 3; j++) {
            if (localOrigin[j] - md3Frame->radius >= fog->bounds[1][j]) {
                break;
            }
            if (localOrigin[j] + md3Frame->radius <= fog->bounds[0][j]) {
                break;
            }
        }
        if (j == 3) {
            return i;
        }
    }

    return 0;
}

void R_AddMD3Surfaces(trRefEntity_t *ent)
{
    int i;
    md3Header_t *header = 0;
    md3Surface_t *surface = 0;
    md3Shader_t *md3Shader = 0;
    shader_t *shader = 0;
    int cull;
    int fogNum;
    qboolean personalModel;

    personalModel = (ent->e.renderfx & RF_THIRD_PERSON) && !tr.isPortal;

    if (ent->e.renderfx & RF_WRAP_FRAMES) {
        ent->e.frame %= tr.currentModel->md3[0]->numFrames;
        ent->e.oldframe %= tr.currentModel->md3[0]->numFrames;
    }

    if ((ent->e.frame >= tr.currentModel->md3[0]->numFrames)
        || (ent->e.frame < 0)
        || (ent->e.oldframe >= tr.currentModel->md3[0]->numFrames)
        || (ent->e.oldframe < 0)) {
        Com_DPrintf("R_AddMD3Surfaces: no such frame %d to %d for '%s'\n",
                    ent->e.oldframe, ent->e.frame,
                    tr.currentModel->name);
        ent->e.frame = 0;
        ent->e.oldframe = 0;
    }

    header = tr.currentModel->md3[0];

    cull = R_CullModel(header, ent);
    if (cull == CULL_OUT) {
        return;
    }

    if (!personalModel || r_shadows->integer > 1) {
        R_SetupEntityLighting(&tr.refdef, ent);
    }

    fogNum = R_ComputeFogNum(header, ent);

    surface = (md3Surface_t *)((byte *)header + header->ofsSurfaces);
    for (i = 0; i < header->numSurfaces; i++) {

        if (ent->e.customShader) {
            shader = R_GetShaderByHandle(ent->e.customShader);
        } else if (ent->e.customSkin > 0 && ent->e.customSkin < tr.numSkins) {
            skin_t *skin;
            int hSkin;
            int j;

            hSkin = ent->e.customSkin;
            skin = R_GetSkinByHandle(hSkin);

            shader = tr.defaultShader;
            for (j = 0; j < skin->numSurfaces; j++) {
                if (!strcmp(skin->surfaces[j]->name, surface->name)) {
                    shader = skin->surfaces[j]->shader;
                    break;
                }
            }
        } else if (surface->numShaders <= 0) {
            shader = tr.defaultShader;
        } else {
            md3Shader = (md3Shader_t *)((byte *)surface + surface->ofsShaders);
            md3Shader += ent->e.skinNum % surface->numShaders;
            shader = tr.shaders[md3Shader->shaderIndex];
        }

        if (!personalModel) {
            R_AddDrawSurf((void *)surface, shader, fogNum, 0);
        }

        surface = (md3Surface_t *)((byte *)surface + surface->ofsEnd);
    }
}
