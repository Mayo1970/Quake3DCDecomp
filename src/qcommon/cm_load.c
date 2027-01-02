/* cm_load.c; the DC build reads the BSP without byte swapping and has no checksums. */
#define strcmp _builtin_strcmp
#define NULL 0
#define MAX_QPATH 64
#define MAX_SUBMODELS 256
#define BOX_MODEL_HANDLE 255
#define MAX_PATCH_VERTS 1024
#define BSP_VERSION 46
#define ERR_DROP 1
#define CVAR_CHEAT 512
#define CONTENTS_BODY 0x2000000
#define MST_PATCH 2
#define VIS_HEADER 8

#define BOX_BRUSHES 1
#define BOX_SIDES 6
#define BOX_LEAFS 2
#define BOX_PLANES 12

#define LUMP_ENTITIES 0
#define LUMP_SHADERS 1
#define LUMP_PLANES 2
#define LUMP_NODES 3
#define LUMP_LEAFS 4
#define LUMP_LEAFSURFACES 5
#define LUMP_LEAFBRUSHES 6
#define LUMP_MODELS 7
#define LUMP_BRUSHES 8
#define LUMP_BRUSHSIDES 9
#define LUMP_DRAWVERTS 10
#define LUMP_SURFACES 13
#define LUMP_VISIBILITY 16
#define HEADER_LUMPS 17

#define VectorCopy(a, b) ((b)[0] = (a)[0], (b)[1] = (a)[1], (b)[2] = (a)[2])
#define VectorClear(a) ((a)[0] = (a)[1] = (a)[2] = 0)

typedef enum {qfalse, qtrue} qboolean;
typedef unsigned char byte;
typedef float vec_t;
typedef vec_t vec3_t[3];
typedef int clipHandle_t;

typedef struct {
    char *name;
    char *string;
    char *resetString;
    char *latchedString;
    int flags;
    qboolean modified;
    int modificationCount;
    float value;
    int integer;
} cvar_t;

typedef struct cplane_s {
    vec3_t normal;
    float dist;
    byte type;
    byte signbits;
    byte pad[2];
} cplane_t;

typedef struct {
    int fileofs, filelen;
} lump_t;

typedef struct {
    int ident;
    int version;
    lump_t lumps[HEADER_LUMPS];
} dheader_t;

typedef struct {
    float mins[3], maxs[3];
    int firstSurface, numSurfaces;
    int firstBrush, numBrushes;
} dmodel_t;

typedef struct {
    char shader[MAX_QPATH];
    int surfaceFlags;
    int contentFlags;
} dshader_t;

typedef struct {
    float normal[3];
    float dist;
} dplane_t;

typedef struct {
    int planeNum;
    int children[2];
    int mins[3];
    int maxs[3];
} dnode_t;

typedef struct {
    int cluster;
    int area;
    int mins[3];
    int maxs[3];
    int firstLeafSurface;
    int numLeafSurfaces;
    int firstLeafBrush;
    int numLeafBrushes;
} dleaf_t;

typedef struct {
    int planeNum;
    int shaderNum;
} dbrushside_t;

typedef struct {
    int firstSide;
    int numSides;
    int shaderNum;
} dbrush_t;

typedef struct {
    vec3_t xyz;
    float st[2];
    float lightmap[2];
    vec3_t normal;
    byte color[4];
} drawVert_t;

typedef struct {
    int shaderNum;
    int fogNum;
    int surfaceType;
    int firstVert;
    int numVerts;
    int firstIndex;
    int numIndexes;
    int lightmapNum;
    int lightmapX, lightmapY;
    int lightmapWidth, lightmapHeight;
    vec3_t lightmapOrigin;
    vec3_t lightmapVecs[3];
    int patchWidth;
    int patchHeight;
} dsurface_t;

typedef struct {
    cplane_t *plane;
    int children[2];
} cNode_t;

typedef struct {
    int cluster;
    int area;
    int firstLeafBrush;
    int numLeafBrushes;
    int firstLeafSurface;
    int numLeafSurfaces;
} cLeaf_t;

typedef struct cmodel_s {
    vec3_t mins, maxs;
    cLeaf_t leaf;
} cmodel_t;

typedef struct {
    cplane_t *plane;
    int surfaceFlags;
    int shaderNum;
} cbrushside_t;

typedef struct {
    int shaderNum;
    int contents;
    vec3_t bounds[2];
    int numsides;
    cbrushside_t *sides;
    int checkcount;
} cbrush_t;

typedef struct {
    int checkcount;
    int surfaceFlags;
    int contents;
    struct patchCollide_s *pc;
} cPatch_t;

typedef struct {
    int floodnum;
    int floodvalid;
} cArea_t;

typedef struct {
    char name[MAX_QPATH];

    int numShaders;
    dshader_t *shaders;

    int numBrushSides;
    cbrushside_t *brushsides;

    int numPlanes;
    cplane_t *planes;

    int numNodes;
    cNode_t *nodes;

    int numLeafs;
    cLeaf_t *leafs;

    int numLeafBrushes;
    int *leafbrushes;

    int numLeafSurfaces;
    int *leafsurfaces;

    int numSubModels;
    cmodel_t *cmodels;

    int numBrushes;
    cbrush_t *brushes;

    int numClusters;
    int clusterBytes;
    byte *visibility;
    qboolean vised;

    int numEntityChars;
    char *entityString;

    int numAreas;
    cArea_t *areas;
    int *areaPortals;

    int numSurfaces;
    cPatch_t **surfaces;

    int floodvalid;
    int checkcount;
} clipMap_t;

int _builtin_strcmp(const char *s1, const char *s2);
void *memset(void *dest, int c, unsigned long count);
void Com_Memcpy(void *dest, const void *src, int count);
void Com_Error(int level, const char *error, ...);
void Com_DPrintf(const char *msg, ...);
void *Hunk_Alloc(int size, const char *name);
cvar_t *Cvar_Get(const char *var_name, const char *value, int flags);
int FS_ReadFile(const char *name, void **buffer);
void UI_UpdateLoadingScreen(void);
void Q_strncpyz(char *dest, const char *src, int destsize);
void SetPlaneSignbits(cplane_t *out);
int PlaneTypeForNormal(vec3_t normal);
struct patchCollide_s *CM_GeneratePatchCollide(int width, int height, vec3_t *points);
void CM_ClearLevelPatches(void);
void CM_FloodAreaConnections(void);
void RE_SetWorldVisData(byte *vis);

void CM_InitBoxHull(void);

clipMap_t cm;
int c_pointcontents;
int c_traces, c_brush_traces, c_patch_traces;
cvar_t *cm_noAreas;
cvar_t *cm_noCurves;
cvar_t *cm_playerCurveClip;
byte *cmod_base;
cmodel_t box_model;
cplane_t *box_planes;
cbrush_t *box_brush;

void CMod_LoadShaders(lump_t *l)
{
    dshader_t *in;
    int count;

    UI_UpdateLoadingScreen();
    in = (void *)(cmod_base + l->fileofs);
    if (!l->filelen || l->filelen % sizeof(*in)) {
        Com_Error(ERR_DROP, "CMod_LoadShaders: funny lump size");
    }
    count = l->filelen / sizeof(*in);

    cm.shaders = Hunk_Alloc(count * sizeof(*cm.shaders), "map");
    cm.numShaders = count;

    Com_Memcpy(cm.shaders, in, count * sizeof(*cm.shaders));
}

void CMod_LoadSubmodels(lump_t *l)
{
    dmodel_t *in;
    cmodel_t *out;
    int i, j, count;
    int *indexes;

    UI_UpdateLoadingScreen();
    in = (void *)(cmod_base + l->fileofs);
    if (!l->filelen || l->filelen % sizeof(*in)) {
        Com_Error(ERR_DROP, "CMod_LoadSubmodels: funny lump size");
    }
    count = l->filelen / sizeof(*in);

    if (count > MAX_SUBMODELS) {
        Com_Error(ERR_DROP, "MAX_SUBMODELS exceeded");
    }

    cm.cmodels = Hunk_Alloc(count * sizeof(*cm.cmodels), "map");
    cm.numSubModels = count;

    for (i = 0; i < count; i++, in++) {
        out = &cm.cmodels[i];

        for (j = 0; j < 3; j++) {
            out->mins[j] = in->mins[j] - 1;
            out->maxs[j] = in->maxs[j] + 1;
        }

        if (i == 0) {
            continue;
        }

        out->leaf.numLeafBrushes = in->numBrushes;
        indexes = Hunk_Alloc(out->leaf.numLeafBrushes * 4, "map");
        out->leaf.firstLeafBrush = indexes - cm.leafbrushes;
        for (j = 0; j < out->leaf.numLeafBrushes; j++) {
            indexes[j] = in->firstBrush + j;
        }

        out->leaf.numLeafSurfaces = in->numSurfaces;
        indexes = Hunk_Alloc(out->leaf.numLeafSurfaces * 4, "map");
        out->leaf.firstLeafSurface = indexes - cm.leafsurfaces;
        for (j = 0; j < out->leaf.numLeafSurfaces; j++) {
            indexes[j] = in->firstSurface + j;
        }
    }
}

void CMod_LoadNodes(lump_t *l)
{
    dnode_t *in;
    cNode_t *out;
    int i, count;

    UI_UpdateLoadingScreen();
    in = (void *)(cmod_base + l->fileofs);
    if (!l->filelen || l->filelen % sizeof(*in)) {
        Com_Error(ERR_DROP, "MOD_LoadBmodel: funny lump size");
    }
    count = l->filelen / sizeof(*in);

    cm.nodes = Hunk_Alloc(count * sizeof(*cm.nodes), "map");
    cm.numNodes = count;

    out = cm.nodes;
    for (i = 0; i < count; i++, out++, in++) {
        out->plane = cm.planes + in->planeNum;
        out->children[0] = in->children[0];
        out->children[1] = in->children[1];
    }
}

void CM_BoundBrush(cbrush_t *b)
{
    b->bounds[0][0] = -b->sides[0].plane->dist;
    b->bounds[1][0] = b->sides[1].plane->dist;

    b->bounds[0][1] = -b->sides[2].plane->dist;
    b->bounds[1][1] = b->sides[3].plane->dist;

    b->bounds[0][2] = -b->sides[4].plane->dist;
    b->bounds[1][2] = b->sides[5].plane->dist;
}

void CMod_LoadBrushes(lump_t *l)
{
    dbrush_t *in;
    cbrush_t *out;
    int i, count;

    UI_UpdateLoadingScreen();
    in = (void *)(cmod_base + l->fileofs);
    if (l->filelen % sizeof(*in)) {
        Com_Error(ERR_DROP, "MOD_LoadBmodel: funny lump size");
    }
    count = l->filelen / sizeof(*in);

    cm.brushes = Hunk_Alloc((BOX_BRUSHES + count) * sizeof(*cm.brushes), "map");
    cm.numBrushes = count;

    out = cm.brushes;
    for (i = 0; i < count; i++, out++, in++) {
        out->sides = cm.brushsides + in->firstSide;
        out->numsides = in->numSides;

        out->shaderNum = in->shaderNum;
        if (out->shaderNum < 0 || out->shaderNum >= cm.numShaders) {
            Com_Error(ERR_DROP, "CMod_LoadBrushes: bad shaderNum: %i", out->shaderNum);
        }
        out->contents = cm.shaders[out->shaderNum].contentFlags;

        CM_BoundBrush(out);
    }
}

void CMod_LoadLeafs(lump_t *l)
{
    int i;
    cLeaf_t *out;
    dleaf_t *in;
    int count;

    UI_UpdateLoadingScreen();
    in = (void *)(cmod_base + l->fileofs);
    if (!l->filelen || l->filelen % sizeof(*in)) {
        Com_Error(ERR_DROP, "MOD_LoadBmodel: funny lump size");
    }
    count = l->filelen / sizeof(*in);

    cm.leafs = Hunk_Alloc((BOX_LEAFS + count) * sizeof(*cm.leafs), "map");
    cm.numLeafs = count;

    out = cm.leafs;
    for (i = 0; i < count; i++, in++, out++) {
        out->cluster = in->cluster;
        out->area = in->area;
        out->firstLeafBrush = in->firstLeafBrush;
        out->numLeafBrushes = in->numLeafBrushes;
        out->firstLeafSurface = in->firstLeafSurface;
        out->numLeafSurfaces = in->numLeafSurfaces;

        if (out->cluster >= cm.numClusters) {
            cm.numClusters = out->cluster + 1;
        }
        if (out->area >= cm.numAreas) {
            cm.numAreas = out->area + 1;
        }
    }

    cm.areas = Hunk_Alloc(cm.numAreas * sizeof(*cm.areas), "map");
    cm.areaPortals = Hunk_Alloc(cm.numAreas * cm.numAreas * sizeof(*cm.areaPortals), "map");
}

void CMod_LoadPlanes(lump_t *l)
{
    int i, j;
    cplane_t *out;
    dplane_t *in;
    int count;
    int bits;

    UI_UpdateLoadingScreen();
    in = (void *)(cmod_base + l->fileofs);
    if (!l->filelen || l->filelen % sizeof(*in)) {
        Com_Error(ERR_DROP, "MOD_LoadBmodel: funny lump size");
    }
    count = l->filelen / sizeof(*in);

    cm.planes = Hunk_Alloc((BOX_PLANES + count) * sizeof(*cm.planes), "map");
    cm.numPlanes = count;

    out = cm.planes;
    for (i = 0; i < count; i++, in++, out++) {
        bits = 0;
        for (j = 0; j < 3; j++) {
            out->normal[j] = in->normal[j];
            if (out->normal[j] < 0) {
                bits |= 1 << j;
            }
        }

        out->dist = in->dist;
        out->type = PlaneTypeForNormal(out->normal);
        out->signbits = bits;
    }
}

void CMod_LoadLeafBrushes(lump_t *l)
{
    int *in;
    int count;

    UI_UpdateLoadingScreen();
    in = (void *)(cmod_base + l->fileofs);
    if (l->filelen % sizeof(*in)) {
        Com_Error(ERR_DROP, "MOD_LoadBmodel: funny lump size");
    }
    count = l->filelen / sizeof(*in);

    cm.leafbrushes = Hunk_Alloc((count + BOX_BRUSHES) * sizeof(*cm.leafbrushes), "map");
    cm.numLeafBrushes = count;

    Com_Memcpy(cm.leafbrushes, in, count * sizeof(*cm.leafbrushes));
}

void CMod_LoadLeafSurfaces(lump_t *l)
{
    int *in;
    int count;

    UI_UpdateLoadingScreen();
    in = (void *)(cmod_base + l->fileofs);
    if (l->filelen % sizeof(*in)) {
        Com_Error(ERR_DROP, "MOD_LoadBmodel: funny lump size");
    }
    count = l->filelen / sizeof(*in);

    cm.leafsurfaces = Hunk_Alloc(count * sizeof(*cm.leafsurfaces), "map");
    cm.numLeafSurfaces = count;

    Com_Memcpy(cm.leafsurfaces, in, count * sizeof(*cm.leafsurfaces));
}

void CMod_LoadBrushSides(lump_t *l)
{
    int i;
    cbrushside_t *out;
    dbrushside_t *in;
    int count;
    int num;

    UI_UpdateLoadingScreen();
    in = (void *)(cmod_base + l->fileofs);
    if (l->filelen % sizeof(*in)) {
        Com_Error(ERR_DROP, "MOD_LoadBmodel: funny lump size");
    }
    count = l->filelen / sizeof(*in);

    cm.brushsides = Hunk_Alloc((BOX_SIDES + count) * sizeof(*cm.brushsides), "map");
    cm.numBrushSides = count;

    out = cm.brushsides;
    for (i = 0; i < count; i++, in++, out++) {
        num = in->planeNum;
        out->plane = &cm.planes[num];
        out->shaderNum = in->shaderNum;
        if (out->shaderNum < 0 || out->shaderNum >= cm.numShaders) {
            Com_Error(ERR_DROP, "CMod_LoadBrushSides: bad shaderNum: %i", out->shaderNum);
        }
        out->surfaceFlags = cm.shaders[out->shaderNum].surfaceFlags;
    }
}

void CMod_LoadEntityString(lump_t *l)
{
    UI_UpdateLoadingScreen();
    cm.entityString = Hunk_Alloc(l->filelen, "map");
    cm.numEntityChars = l->filelen;
    Com_Memcpy(cm.entityString, cmod_base + l->fileofs, l->filelen);
}

void CMod_LoadVisibility(lump_t *l)
{
    int len;
    byte *buf;

    UI_UpdateLoadingScreen();
    len = l->filelen;
    if (!len) {
        cm.clusterBytes = (cm.numClusters + 31) & ~31;
        cm.visibility = Hunk_Alloc(cm.clusterBytes, "map");
        memset(cm.visibility, 255, cm.clusterBytes);
        return;
    }
    buf = cmod_base + l->fileofs;

    cm.vised = qtrue;
    cm.visibility = Hunk_Alloc(len, "map");
    cm.numClusters = ((int *)buf)[0];
    cm.clusterBytes = ((int *)buf)[1];
    Com_Memcpy(cm.visibility, buf + VIS_HEADER, len - VIS_HEADER);
    RE_SetWorldVisData(cm.visibility);
}

void CMod_LoadPatches(lump_t *surfs, lump_t *verts)
{
    int count;
    drawVert_t *dv, *dv_p;
    dsurface_t *in;
    int i, j;
    int c;
    cPatch_t *patch;
    vec3_t points[MAX_PATCH_VERTS];
    int width, height;

    UI_UpdateLoadingScreen();
    in = (void *)(cmod_base + surfs->fileofs);
    if (surfs->filelen % sizeof(*in)) {
        Com_Error(ERR_DROP, "MOD_LoadBmodel: funny lump size");
    }
    cm.numSurfaces = count = surfs->filelen / sizeof(*in);
    cm.surfaces = Hunk_Alloc(cm.numSurfaces * sizeof(cm.surfaces[0]), "map");

    dv = (void *)(cmod_base + verts->fileofs);
    if (verts->filelen % sizeof(*dv)) {
        Com_Error(ERR_DROP, "MOD_LoadBmodel: funny lump size");
    }

    for (i = 0; i < count; i++, in++) {
        if (in->surfaceType != MST_PATCH) {
            continue;
        }
        cm.surfaces[i] = patch = Hunk_Alloc(sizeof(*patch), "map");

        width = in->patchWidth;
        height = in->patchHeight;
        c = width * height;
        if (c > MAX_PATCH_VERTS) {
            Com_Error(ERR_DROP, "ParseMesh: MAX_PATCH_VERTS");
        }

        dv_p = dv + in->firstVert;
        for (j = 0; j < c; j++, dv_p++) {
            points[j][0] = dv_p->xyz[0];
            points[j][1] = dv_p->xyz[1];
            points[j][2] = dv_p->xyz[2];
        }

        patch->contents = cm.shaders[in->shaderNum].contentFlags;
        patch->surfaceFlags = cm.shaders[in->shaderNum].surfaceFlags;

        patch->pc = CM_GeneratePatchCollide(width, height, points);
    }
}

void CM_ClearMap(void)
{
    memset(&cm, 0, sizeof(cm));
}

void CM_LoadMap(const char *name, qboolean clientload, int *checksum)
{
    int *buf;
    dheader_t header;

    if (!name || !name[0]) {
        Com_Error(ERR_DROP, "CM_LoadMap: NULL name");
    }

    Com_DPrintf("CM_LoadMap: %s, clientload=%i\n", name, clientload);

    cm_noAreas = Cvar_Get("cm_noAreas", "0", CVAR_CHEAT);
    cm_noCurves = Cvar_Get("cm_noCurves", "0", CVAR_CHEAT);
    cm_playerCurveClip = Cvar_Get("cm_playerCurveClip", "1", CVAR_CHEAT);

    if (clientload && !strcmp(cm.name, name)) {
        *checksum = 0;
        return;
    }

    memset(&cm, 0, sizeof(cm));
    CM_ClearLevelPatches();

    FS_ReadFile(name, (void **)&buf);
    if (!buf) {
        Com_Error(ERR_DROP, "Couldn't load %s", name);
    }

    *checksum = 0;

    header = *(dheader_t *)buf;

    if (header.version != BSP_VERSION) {
        Com_Error(ERR_DROP, "CM_LoadMap: %s has wrong version number (%i should be %i)", name, header.version, BSP_VERSION);
    }

    cmod_base = (byte *)buf;

    CMod_LoadShaders(&header.lumps[LUMP_SHADERS]);
    CMod_LoadLeafs(&header.lumps[LUMP_LEAFS]);
    CMod_LoadLeafBrushes(&header.lumps[LUMP_LEAFBRUSHES]);
    CMod_LoadLeafSurfaces(&header.lumps[LUMP_LEAFSURFACES]);
    CMod_LoadPlanes(&header.lumps[LUMP_PLANES]);
    CMod_LoadBrushSides(&header.lumps[LUMP_BRUSHSIDES]);
    CMod_LoadBrushes(&header.lumps[LUMP_BRUSHES]);
    CMod_LoadSubmodels(&header.lumps[LUMP_MODELS]);
    CMod_LoadNodes(&header.lumps[LUMP_NODES]);
    CMod_LoadEntityString(&header.lumps[LUMP_ENTITIES]);
    CMod_LoadVisibility(&header.lumps[LUMP_VISIBILITY]);
    CMod_LoadPatches(&header.lumps[LUMP_SURFACES], &header.lumps[LUMP_DRAWVERTS]);

    CM_InitBoxHull();

    CM_FloodAreaConnections();

    if (!clientload) {
        Q_strncpyz(cm.name, name, sizeof(cm.name));
    }
}

cmodel_t *CM_ClipHandleToModel(clipHandle_t handle)
{
    if (handle < 0) {
        Com_Error(ERR_DROP, "CM_ClipHandleToModel: bad handle %i", handle);
    }
    if (handle < cm.numSubModels) {
        return &cm.cmodels[handle];
    }
    if (handle == BOX_MODEL_HANDLE) {
        return &box_model;
    }
    if (handle < MAX_SUBMODELS) {
        Com_Error(ERR_DROP, "CM_ClipHandleToModel: bad handle %i < %i < %i", cm.numSubModels, handle, MAX_SUBMODELS);
    }
    Com_Error(ERR_DROP, "CM_ClipHandleToModel: bad handle %i", handle + MAX_SUBMODELS);

    return NULL;
}

clipHandle_t CM_InlineModel(int index)
{
    if (index < 0 || index >= cm.numSubModels) {
        Com_Error(ERR_DROP, "CM_InlineModel: bad number");
    }
    return index;
}

int CM_NumClusters(void)
{
    return cm.numClusters;
}

int CM_NumInlineModels(void)
{
    return cm.numSubModels;
}

char *CM_EntityString(void)
{
    return cm.entityString;
}

int CM_LeafCluster(int leafnum)
{
    if (leafnum < 0 || leafnum >= cm.numLeafs) {
        Com_Error(ERR_DROP, "CM_LeafCluster: bad number");
    }
    return cm.leafs[leafnum].cluster;
}

int CM_LeafArea(int leafnum)
{
    if (leafnum < 0 || leafnum >= cm.numLeafs) {
        Com_Error(ERR_DROP, "CM_LeafArea: bad number");
    }
    return cm.leafs[leafnum].area;
}

void CM_InitBoxHull(void)
{
    int i;
    int side;
    cplane_t *p;
    cbrushside_t *s;

    box_planes = &cm.planes[cm.numPlanes];

    box_brush = &cm.brushes[cm.numBrushes];
    box_brush->numsides = 6;
    box_brush->sides = cm.brushsides + cm.numBrushSides;
    box_brush->contents = CONTENTS_BODY;

    box_model.leaf.numLeafBrushes = 1;
    box_model.leaf.firstLeafBrush = cm.numLeafBrushes;
    cm.leafbrushes[cm.numLeafBrushes] = cm.numBrushes;

    for (i = 0; i < 6; i++) {
        side = i & 1;

        s = &cm.brushsides[cm.numBrushSides + i];
        s->plane = cm.planes + (cm.numPlanes + i * 2 + side);
        s->surfaceFlags = 0;

        p = &box_planes[i * 2];
        p->type = i >> 1;
        p->signbits = 0;
        VectorClear(p->normal);
        p->normal[i >> 1] = 1;

        p = &box_planes[i * 2 + 1];
        p->type = 3 + (i >> 1);
        p->signbits = 0;
        VectorClear(p->normal);
        p->normal[i >> 1] = -1;
        SetPlaneSignbits(p);
    }
}

clipHandle_t CM_TempBoxModel(const vec3_t mins, const vec3_t maxs)
{
    box_planes[0].dist = maxs[0];
    box_planes[1].dist = -maxs[0];
    box_planes[2].dist = mins[0];
    box_planes[3].dist = -mins[0];
    box_planes[4].dist = maxs[1];
    box_planes[5].dist = -maxs[1];
    box_planes[6].dist = mins[1];
    box_planes[7].dist = -mins[1];
    box_planes[8].dist = maxs[2];
    box_planes[9].dist = -maxs[2];
    box_planes[10].dist = mins[2];
    box_planes[11].dist = -mins[2];

    VectorCopy(mins, box_brush->bounds[0]);
    VectorCopy(maxs, box_brush->bounds[1]);

    return BOX_MODEL_HANDLE;
}

void CM_ModelBounds(clipHandle_t model, vec3_t mins, vec3_t maxs)
{
    cmodel_t *cmod;

    cmod = CM_ClipHandleToModel(model);
    VectorCopy(cmod->mins, mins);
    VectorCopy(cmod->maxs, maxs);
}
