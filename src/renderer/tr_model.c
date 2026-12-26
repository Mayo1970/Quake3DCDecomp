/* tr_model.c; md3 model loading with the DC model cache (discards least recently used models). */
#ifdef __GNUC__
/* Host build only: the DC library prototypes differ. */
#pragma GCC diagnostic ignored "-Wbuiltin-declaration-mismatch"
#endif
#define NULL ((void *)0)
#define MAX_QPATH 64
#define MAX_MOD_KNOWN 1024
#define MD3_IDENT (('3' << 24) + ('P' << 16) + ('D' << 8) + 'I')
#define MD3_VERSION 15
#define SHADER_MAX_VERTEXES 1000
#define SHADER_MAX_INDEXES 6000
#define LIGHTMAP_NONE -1
#define ERR_FATAL 0
#define ERR_DROP 1
#define SF_MD3 6

typedef float vec_t;
typedef vec_t vec3_t[3];
typedef unsigned char byte;
typedef int qboolean;
typedef int qhandle_t;

typedef enum {
    MOD_BAD,
    MOD_BRUSH,
    MOD_MESH
} modtype_t;

typedef struct {
    vec3_t origin;
    vec3_t axis[3];
} orientation_t;

typedef struct {
    char pad0[68];
    int index;
    char pad72[8];
    qboolean defaultShader;
} shader_t;

typedef struct {
    vec3_t bounds[2];
    vec3_t localOrigin;
    float radius;
    char name[16];
} md3Frame_t;

typedef struct {
    char name[MAX_QPATH];
    vec3_t origin;
    vec3_t axis[3];
} md3Tag_t;

typedef struct {
    char name[MAX_QPATH];
    int shaderIndex;
} md3Shader_t;

typedef struct {
    int ident;
    char name[MAX_QPATH];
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
    char name[MAX_QPATH];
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
    vec3_t bounds[2];
} bmodel_t;

typedef struct model_s {
    char name[MAX_QPATH];
    modtype_t type;
    int index;
    int dataSize;
    bmodel_t *bmodel;
    md3Header_t *md3[3];
    int registration;
    int lastFrame;
    int lod;
    int numLods;
} model_t;

typedef struct {
    char pad0[8];
    int frameCount;
    char pad12[2456];
    int registration;
    void *modelCache;
    model_t *models[MAX_MOD_KNOWN];
    int numModels;
} trGlobals_t;

extern trGlobals_t g_8c4a83ec;
#define tr g_8c4a83ec

model_t *loadmodel;

void fn_8c055d78(void *dest, const void *src, int count);
void *Hunk_Alloc(int size, const char *tag);
void *fn_8c06c816(void *cache, int size);
void fn_8c06c86c(void *cache, void *ptr);
void Com_Error(int code, const char *fmt, ...);
void Com_DPrintf(const char *fmt, ...);
void Q_strncpyz(char *dest, const char *src, int destsize);
char *Q_strlwr(char *s1);
shader_t *R_FindShader(const char *name, int lightmapIndex, qboolean mipRawImage);
void AxisClear(vec3_t axis[3]);
vec_t VectorNormalize(vec3_t v);
void fn_8c07bd6c(void);
int FS_ReadFile(const char *qpath, void **buffer);
int FS_FreeFile(void *buffer);
int sprintf(char *s, const char *fmt, ...);
char *strcat(char *d, const char *s);
char *strrchr(const char *s, int c);
unsigned int strlen(const char *s);
int strcmp(const char *a, const char *b);
char *strcpy(char *d, const char *s);
#define strcmp _builtin_strcmp
#define strcpy _builtin_strcpy

#define VectorClear(a) ((a)[0] = (a)[1] = (a)[2] = 0)
#define VectorCopy(a, b) ((b)[0] = (a)[0], (b)[1] = (a)[1], (b)[2] = (a)[2])

void R_Modellist_f(void);

model_t *R_GetModelByHandle(qhandle_t index)
{
    model_t *mod;

    if (index < 1 || index >= tr.numModels) {
        return tr.models[0];
    }

    mod = tr.models[index];
    return mod;
}

model_t *R_AllocModel(void)
{
    model_t *mod;

    if (tr.numModels == MAX_MOD_KNOWN) {
        return NULL;
    }

    mod = Hunk_Alloc(sizeof(*mod), "model");
    mod->index = tr.numModels;
    tr.models[tr.numModels] = mod;
    tr.numModels++;

    return mod;
}

static void *R_ModelCacheAlloc(int size)
{
    void *p;
    model_t *mod, *best;
    int i, oldest;
    qboolean warned;

    if (!tr.modelCache) {
        return Hunk_Alloc(size, "md3");
    }

    warned = 0;
    while (1) {
        p = fn_8c06c816(tr.modelCache, size);
        if (p) {
            return p;
        }
        if (!warned) {
            Com_DPrintf("Loading Failure: %s\n", loadmodel);
            warned = 1;
        }

        best = NULL;
        oldest = 0x7fffffff;
        for (i = 0; i < tr.numModels; i++) {
            mod = tr.models[i];
            if (mod->md3[0] && mod->registration == tr.registration
                && mod->lastFrame < tr.frameCount && oldest > mod->lastFrame) {
                oldest = mod->lastFrame;
                best = mod;
            }
        }
        if (!best) {
            R_Modellist_f();
            Com_Error(ERR_FATAL, "Model Cache Overflow");
        }

        Com_DPrintf("Discarding: %s\n", best);
        for (i = 0; i < best->numLods; i++) {
            fn_8c06c86c(tr.modelCache, best->md3[i]);
            best->md3[i] = NULL;
        }
    }
}

static qboolean R_LoadMD3(model_t *mod, int lod, void *buffer)
{
    int i, j;
    md3Header_t *pinmodel;
    md3Surface_t *surf;
    md3Shader_t *shader;
    int version;
    int size;

    pinmodel = (md3Header_t *)buffer;

    version = pinmodel->version;
    if (version != MD3_VERSION) {
        Com_Error(ERR_FATAL, "R_LoadMD3: %s has wrong version (%i should be %i)\n",
                  mod->name, version, MD3_VERSION);
    }

    mod->type = MOD_MESH;
    size = pinmodel->ofsEnd;
    mod->dataSize += size;
    mod->md3[lod] = R_ModelCacheAlloc(size);

    fn_8c055d78(mod->md3[lod], buffer, pinmodel->ofsEnd);

    if (mod->md3[lod]->numFrames < 1) {
        Com_Error(ERR_FATAL, "R_LoadMD3: %s has no frames\n", mod->name);
    }

    surf = (md3Surface_t *)((byte *)mod->md3[lod] + mod->md3[lod]->ofsSurfaces);
    for (i = 0; i < mod->md3[lod]->numSurfaces; i++) {

        if (surf->numVerts > SHADER_MAX_VERTEXES) {
            Com_Error(ERR_DROP, "R_LoadMD3: %s has more than %i verts on a surface (%i)",
                      mod->name, SHADER_MAX_VERTEXES, surf->numVerts);
        }
        if (surf->numTriangles * 3 > SHADER_MAX_INDEXES) {
            Com_Error(ERR_DROP, "R_LoadMD3: %s has more than %i triangles on a surface (%i)",
                      mod->name, SHADER_MAX_INDEXES / 3, surf->numTriangles);
        }

        surf->ident = SF_MD3;

        Q_strlwr(surf->name);

        j = strlen(surf->name);
        if (j > 2 && surf->name[j - 2] == '_') {
            surf->name[j - 2] = 0;
        }

        shader = (md3Shader_t *)((byte *)surf + surf->ofsShaders);
        for (j = 0; j < surf->numShaders; j++, shader++) {
            shader_t *sh;

            sh = R_FindShader(shader->name, LIGHTMAP_NONE, 1);
            if (sh->defaultShader) {
                shader->shaderIndex = 0;
            } else {
                shader->shaderIndex = sh->index;
            }
        }

        surf = (md3Surface_t *)((byte *)surf + surf->ofsEnd);
    }

    return 1;
}

void R_ModelInit(void)
{
    model_t *mod;

    tr.numModels = 0;

    mod = R_AllocModel();
    mod->type = MOD_BAD;
}

void R_Modellist_f(void)
{
    int i;
    model_t *mod;
    int total;

    total = 0;
    for (i = 1; i < tr.numModels; i++) {
        mod = tr.models[i];
        Com_DPrintf("%8i : (lods = %i) (frame = %8i) (reg = %i) %s", mod->dataSize, mod->numLods,
                    mod->lastFrame, mod->registration, mod->name);
        if (mod->type == MOD_MESH && !mod->md3[0]) {
            Com_DPrintf(" (DISCARDED)\n");
        } else {
            Com_DPrintf("\n");
            total += mod->dataSize;
        }
    }
    Com_DPrintf("%8i : Total models\n", total);
}

static md3Tag_t *R_GetTag(md3Header_t *mod, int frame, const char *tagName)
{
    md3Tag_t *tag;
    int i;

    if (frame >= mod->numFrames) {
        frame = mod->numFrames - 1;
    }

    tag = (md3Tag_t *)((byte *)mod + mod->ofsTags) + frame * mod->numTags;
    for (i = 0; i < mod->numTags; i++, tag++) {
        if (!strcmp(tag->name, tagName)) {
            return tag;
        }
    }

    return NULL;
}

void R_LerpTag(orientation_t *tag, qhandle_t handle, int startFrame, int endFrame,
               float frac, const char *tagName)
{
    md3Tag_t *start, *end;
    int i;
    float frontLerp, backLerp;
    model_t *model;

    model = R_GetModelByHandle(handle);
    if (!model->md3[0]) {
        AxisClear(tag->axis);
        VectorClear(tag->origin);
        return;
    }

    start = R_GetTag(model->md3[0], startFrame, tagName);
    end = R_GetTag(model->md3[0], endFrame, tagName);
    if (!start || !end) {
        AxisClear(tag->axis);
        VectorClear(tag->origin);
        return;
    }

    frontLerp = frac;
    backLerp = 1.0f - frac;

    for (i = 0; i < 3; i++) {
        tag->origin[i] = start->origin[i] * backLerp + end->origin[i] * frontLerp;
        tag->axis[0][i] = start->axis[0][i] * backLerp + end->axis[0][i] * frontLerp;
        tag->axis[1][i] = start->axis[1][i] * backLerp + end->axis[1][i] * frontLerp;
        tag->axis[2][i] = start->axis[2][i] * backLerp + end->axis[2][i] * frontLerp;
    }
    VectorNormalize(tag->axis[0]);
    VectorNormalize(tag->axis[1]);
    VectorNormalize(tag->axis[2]);
}

void R_ModelBounds(qhandle_t handle, vec3_t mins, vec3_t maxs)
{
    model_t *model;
    md3Header_t *header;
    md3Frame_t *frame;

    model = R_GetModelByHandle(handle);

    if (model->bmodel) {
        VectorCopy(model->bmodel->bounds[0], mins);
        VectorCopy(model->bmodel->bounds[1], maxs);
        return;
    }

    if (!model->md3[0]) {
        VectorClear(mins);
        VectorClear(maxs);
        return;
    }

    header = model->md3[0];

    frame = (md3Frame_t *)((byte *)header + header->ofsFrames);

    VectorCopy(frame->bounds[0], mins);
    VectorCopy(frame->bounds[1], maxs);
}

static void R_LoadModelLods(model_t *mod, int lodArg)
{
    int lod;
    int i;
    void *buf;
    int ident;
    int size;
    char filename[128];
    char namebuf[80];

    fn_8c07bd6c();

    mod->numLods = 0;

    if (lodArg == 3) {
        i = 2;
    } else {
        i = lodArg;
    }
    for (lod = i; lod >= 0; lod--) {
        strcpy(filename, mod->name);

        if (lod != 0) {
            if (strrchr(filename, '.')) {
                *strrchr(filename, '.') = 0;
            }
            sprintf(namebuf, "_%d.md3", lod);
            strcat(filename, namebuf);
        }

        size = FS_ReadFile(filename, NULL);
        if (size <= 0) {
            continue;
        }
        FS_ReadFile(filename, &buf);
        if (!buf) {
            continue;
        }

        ident = *(unsigned *)buf;
        if (ident != MD3_IDENT) {
            Com_Error(ERR_DROP, "RE_RegisterModel: unknown fileid for %s\n", mod->name);
        }
        loadmodel = mod;
        R_LoadMD3(mod, lod, buf);
        FS_FreeFile(buf);
        mod->numLods++;
        if (lodArg != 3) {
            mod->lod = lod;
            break;
        }
    }

    switch (mod->numLods) {
    case 0:
        mod->type = MOD_BAD;
        break;
    case 1:
        for (i = 1; i <= 2; i++) {
            if (mod->md3[i]) {
                mod->md3[0] = mod->md3[i];
                break;
            }
        }
        break;
    case 2:
        for (i = 0; i <= 2; i++) {
            if (!mod->md3[i]) {
                break;
            }
        }
        if (i == 0) {
            mod->md3[0] = mod->md3[1];
            mod->md3[1] = mod->md3[2];
            mod->md3[2] = NULL;
        } else if (i == 1) {
            mod->md3[1] = mod->md3[2];
            mod->md3[2] = NULL;
        }
        break;
    }
}

qhandle_t RE_RegisterModel(const char *name, int lodArg)
{
    model_t *mod;
    qhandle_t hModel;

    if (!name || !name[0]) {
        Com_Error(ERR_FATAL, "RE_RegisterModel: NULL name\n");
    }

    if (strlen(name) >= MAX_QPATH) {
        Com_Error(ERR_FATAL, "Model name exceeds MAX_QPATH\n");
    }

    for (hModel = 1; hModel < tr.numModels; hModel++) {
        mod = tr.models[hModel];
        if (strcmp(mod->name, name)) {
            continue;
        }
        if (mod->type == MOD_BAD) {
            return 0;
        }
        if (mod->type == MOD_MESH) {
            if (!mod->md3[0]) {
                R_LoadModelLods(mod, mod->lod);
            } else if (mod->lod > lodArg) {
                continue;
            }
        }
        mod->lastFrame = tr.frameCount;
        return hModel;
    }

    mod = R_AllocModel();
    if (!mod) {
        Com_DPrintf("RE_RegisterModel: R_AllocModel() failed for '%s'\n", name);
        return 0;
    }

    Q_strncpyz(mod->name, name, sizeof(mod->name));

    R_LoadModelLods(mod, lodArg);

    mod->registration = tr.registration;
    mod->lastFrame = tr.frameCount;

    return mod->index;
}
