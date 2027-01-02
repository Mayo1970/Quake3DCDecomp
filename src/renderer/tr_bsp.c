/* tr_bsp.c; the DC renderer world loader: lightmaps, surfaces, nodes, fogs and the light grid.
   The dead if (0) blocks are inferred; the match needs them. */
#ifdef __GNUC__
/* Host build only: the code casts between pointers and 32-bit ints, and the DC library prototypes
   differ from GCC's built-ins. */
#pragma GCC diagnostic ignored "-Wbuiltin-declaration-mismatch"
#pragma GCC diagnostic ignored "-Wint-to-pointer-cast"
#pragma GCC diagnostic ignored "-Wpointer-to-int-cast"
#endif
#define NULL ((void *)0)

#define ERR_DROP 1
#define LIGHTMAP_SIZE 128
#define MAX_FACE_POINTS 64
#define LIGHTMAP_BY_VERTEX -3
#define LIGHTMAP_WHITEIMAGE -2
#define LIGHTMAP_NONE -1
#define GL_CLAMP 0x2900
#define SURF_NODRAW 0x80
#define BSP_VERSION 46

#define SF_SKIP 1
#define SF_FACE 2
#define SF_GRID 3
#define SF_TRIANGLES 4
#define SF_FLARE 8

#define MST_PLANAR 1
#define MST_PATCH 2
#define MST_TRIANGLE_SOUP 3
#define MST_FLARE 4

#define MOD_BRUSH 1
#define CONTENTS_NODE -1

#define LUMP_SHADERS 1
#define LUMP_PLANES 2
#define LUMP_NODES 3
#define LUMP_LEAFS 4
#define LUMP_LEAFSURFACES 5
#define LUMP_MODELS 7
#define LUMP_BRUSHES 8
#define LUMP_BRUSHSIDES 9
#define LUMP_DRAWVERTS 10
#define LUMP_DRAWINDEXES 11
#define LUMP_FOGS 12
#define LUMP_SURFACES 13
#define LUMP_LIGHTMAPS 14
#define LUMP_LIGHTGRID 15
#define LUMP_VISIBILITY 16
#define HEADER_LUMPS 17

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

typedef struct {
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
    char shader[64];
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
    char shader[64];
    int brushNum;
    int visibleSide;
} dfog_t;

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
    vec3_t color;
    float depthForOpaque;
} fogParms_t;

typedef struct shader_s {
    char pad0[80];
    int defaultShader;
    char pad84[16];
    int isSky;
    char pad104[28];
    fogParms_t fogParms;
} shader_t;

typedef struct {
    int originalBrushNumber;
    vec3_t bounds[2];
    unsigned colorInt;
    float tcScale;
    fogParms_t parms;
    qboolean hasSurface;
    float surface[4];
} fog_t;

typedef struct msurface_s {
    int viewCount;
    shader_t *shader;
    int fogIndex;
    surfaceType_t *data;
} msurface_t;

typedef struct mnode_s {
    int contents;
    int visframe;
    vec3_t mins, maxs;
    struct mnode_s *parent;
    cplane_t *plane;
    struct mnode_s *children[2];
    int cluster;
    int area;
    msurface_t **firstmarksurface;
    int nummarksurfaces;
} mnode_t;

typedef struct {
    vec3_t bounds[2];
    msurface_t *firstSurface;
    int numSurfaces;
} bmodel_t;

typedef struct {
    char name[64];
    char baseName[64];
    int dataSize;
    int numShaders;
    dshader_t *shaders;
    bmodel_t *bmodels;
    int numplanes;
    cplane_t *planes;
    int numnodes;
    int numDecisionNodes;
    mnode_t *nodes;
    int numsurfaces;
    msurface_t *surfaces;
    int nummarksurfaces;
    msurface_t **marksurfaces;
    int numfogs;
    fog_t *fogs;
    vec3_t lightGridOrigin;
    vec3_t lightGridSize;
    vec3_t lightGridInverseSize;
    int lightGridBounds[3];
    byte *lightGridData;
    int numClusters;
    int clusterBytes;
    const byte *vis;
    byte *novis;
} world_t;

typedef struct {
    surfaceType_t surfaceType;
    cplane_t plane;
    int dlightBits;
    int numPoints;
    int numIndices;
    int ofsIndices;
    float points[1][8];
} srfSurfaceFace_t;

typedef struct {
    surfaceType_t surfaceType;
    char pad4[44];
    vec3_t lodOrigin;
    float lodRadius;
} srfGridMesh_t;

typedef struct {
    surfaceType_t surfaceType;
    int dlightBits;
    vec3_t bounds[2];
    vec3_t localOrigin;
    float radius;
    int numIndexes;
    int *indexes;
    int numVerts;
    drawVert_t *verts;
} srfTriangles_t;

typedef struct {
    surfaceType_t surfaceType;
    vec3_t origin;
    vec3_t normal;
    vec3_t color;
} srfFlare_t;

typedef struct {
    char name[64];
    int type;
    char pad68[8];
    bmodel_t *bmodel;
} model_t;

typedef struct image_s image_t;

typedef struct {
    int registered;
    char pad4[20];
    int worldMapLoaded;
    world_t *world;
    const byte *externalVisData;
    char pad36[28];
    shader_t *defaultShader;
    char pad68[20];
    int numLightmaps;
    image_t *lightmaps[1];
    char pad96[1720];
    float identityLight;
    int identityLightByte;
    int overbrightBits;
    char pad1828[564];
    vec3_t sunDirection;
} trGlobals_t;

extern trGlobals_t tr;
extern vec3_t vec3_origin;

extern cvar_t *r_singleShader;
extern cvar_t *r_fullbright;
extern cvar_t *r_lightmap;
extern cvar_t *r_vertexLight;
extern cvar_t *r_mapOverBrightBits;

void UI_UpdateLoadingScreen(void);
void R_SyncRenderThread(void);
void DC_AssertFailed(const char *file, int line);
void *Hunk_Alloc(int size, const char *name);
void *Hunk_AllocateTempMemory(int size);
void Hunk_FreeTempMemory(void *buf);
void *memset(void *dest, int c, unsigned long count);
void Com_Memcpy(void *dest, const void *src, int count);
void Com_Error(int level, const char *fmt, ...);
void Com_DPrintf(const char *fmt, ...);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
char *va(const char *fmt, ...);
float floorf(float x);
float ceil(float x);
int _slow_strcmp1(const char *a, const char *b);
image_t *R_CreateImage(const char *name, const byte *pic, int width, int height, int wrapClampMode);
shader_t *R_FindShader(const char *name, int lightmapIndex, qboolean mipRawImage);
srfGridMesh_t *R_SubdividePatchToGrid(int width, int height, drawVert_t *points);
model_t *R_AllocModel(void);
void SetPlaneSignbits(cplane_t *out);
int PlaneTypeForNormal(vec3_t normal);
void ClearBounds(vec3_t mins, vec3_t maxs);
void AddPointToBounds(const vec3_t v, vec3_t mins, vec3_t maxs);
vec_t VectorLength(const vec3_t v);
vec_t VectorNormalize(vec3_t v);
unsigned ColorBytes4(float r, float g, float b, float a);
int FS_ReadFile(const char *qpath, void **buffer);
int FS_FreeFile(void *buffer);
void Q_strncpyz(char *dest, const char *src, int destsize);
char *COM_SkipPath(char *pathname);
void COM_StripExtension(const char *in, char *out);

#define DotProduct(x, y) ((x)[0] * (y)[0] + (x)[1] * (y)[1] + (x)[2] * (y)[2])
#define VectorSubtract(a, b, c) ((c)[0] = (a)[0] - (b)[0], (c)[1] = (a)[1] - (b)[1], (c)[2] = (a)[2] - (b)[2])
#define VectorAdd(a, b, c) ((c)[0] = (a)[0] + (b)[0], (c)[1] = (a)[1] + (b)[1], (c)[2] = (a)[2] + (b)[2])
#define VectorScale(v, s, o) {vec_t _s = (s); (o)[0] = (v)[0] * _s; (o)[1] = (v)[1] * _s; (o)[2] = (v)[2] * _s;}

static world_t s_worldData;
static byte *fileBase;
int c_subdivisions;
int c_gridVerts;
static byte *startMarker;

static void HSVtoRGB(float h, float s, float v, float rgb[3])
{
    int i;
    float f;
    float p, q, t;

    h *= 5;

    i = floorf(h);
    f = h - i;

    p = v * (1 - s);
    q = v * (1 - s * f);
    t = v * (1 - s * (1 - f));

    switch (i) {
    case 0:
        rgb[0] = v;
        rgb[1] = t;
        rgb[2] = p;
        break;
    case 1:
        rgb[0] = q;
        rgb[1] = v;
        rgb[2] = p;
        break;
    case 2:
        rgb[0] = p;
        rgb[1] = v;
        rgb[2] = t;
        break;
    case 3:
        rgb[0] = p;
        rgb[1] = q;
        rgb[2] = v;
        break;
    case 4:
        rgb[0] = t;
        rgb[1] = p;
        rgb[2] = v;
        break;
    case 5:
        rgb[0] = v;
        rgb[1] = p;
        rgb[2] = q;
        break;
    }
}

static void R_ColorShiftLightingBytes(byte in[4], byte out[4])
{
    int shift, r, g, b;

    shift = r_mapOverBrightBits->integer - tr.overbrightBits;

    r = in[0] << shift;
    g = in[1] << shift;
    b = in[2] << shift;

    if ((r | g | b) > 255) {
        int max;

        max = r > g ? r : g;
        max = max > b ? max : b;
        r = r * 255 / max;
        g = g * 255 / max;
        b = b * 255 / max;
    }

    out[0] = r;
    out[1] = g;
    out[2] = b;
    out[3] = in[3];
}

static void R_LoadLightmaps(lump_t *l)
{
    byte *buf, *buf_p;
    int len;
    byte *image;
    int i, j;
    float maxIntensity = 0;

    UI_UpdateLoadingScreen();

    if (r_vertexLight->integer) {
        return;
    }

    len = l->filelen;
    if (!len) {
        return;
    }

    image = Hunk_AllocateTempMemory(LIGHTMAP_SIZE * LIGHTMAP_SIZE * 4);
    buf = fileBase + l->fileofs;

    R_SyncRenderThread();

    tr.numLightmaps = len / (LIGHTMAP_SIZE * LIGHTMAP_SIZE * 3);

    for (i = 0; i < tr.numLightmaps; i++) {
        buf_p = buf + i * LIGHTMAP_SIZE * LIGHTMAP_SIZE * 3;

        if (r_lightmap->integer == 2) {
            for (j = 0; j < LIGHTMAP_SIZE * LIGHTMAP_SIZE; j++) {
                float r = buf_p[j * 3 + 0];
                float g = buf_p[j * 3 + 1];
                float b = buf_p[j * 3 + 2];
                float intensity;
                float out[3];

                intensity = 0.33f * r + 0.685f * g + 0.063f * b;

                if (intensity > 255) {
                    intensity = 1.0f;
                } else {
                    intensity /= 255.0f;
                }

                if (intensity > maxIntensity) {
                    maxIntensity = intensity;
                }

                HSVtoRGB(intensity, 1.00f, 0.50f, out);

                image[j * 4 + 0] = out[0] * 255;
                image[j * 4 + 1] = out[1] * 255;
                image[j * 4 + 2] = out[2] * 255;
                image[j * 4 + 3] = 255;
            }
        } else {
            for (j = 0; j < LIGHTMAP_SIZE * LIGHTMAP_SIZE; j++) {
                R_ColorShiftLightingBytes(&buf_p[j * 3], &image[j * 4]);
                image[j * 4 + 3] = 255;
            }
        }
        tr.lightmaps[i] = R_CreateImage(va("*lightmap%d", i), image, LIGHTMAP_SIZE, LIGHTMAP_SIZE, GL_CLAMP);
    }

    if (r_lightmap->integer == 2) {
        Com_DPrintf("Brightest lightmap value: %d\n", (int)(maxIntensity * 255));
    }

    Hunk_FreeTempMemory(image);
}

void RE_SetWorldVisData(const byte *vis)
{
    tr.externalVisData = vis;
}

static void R_LoadVisibility(lump_t *l)
{
    int len;
    byte *buf;

    UI_UpdateLoadingScreen();

    len = (s_worldData.numClusters + 63) & ~63;
    s_worldData.novis = Hunk_Alloc(len, "vis");
    memset(s_worldData.novis, 0xff, len);

    len = l->filelen;
    if (!len) {
        return;
    }
    buf = fileBase + l->fileofs;

    s_worldData.numClusters = ((int *)buf)[0];
    s_worldData.clusterBytes = ((int *)buf)[1];

    if (tr.externalVisData) {
        s_worldData.vis = tr.externalVisData;
    } else {
        byte *dest;

        dest = Hunk_Alloc(len - 8, "vis");
        Com_Memcpy(dest, buf + 8, len - 8);
        s_worldData.vis = dest;
    }
}

static shader_t *ShaderForShaderNum(int shaderNum, int lightmapNum)
{
    shader_t *shader;
    dshader_t *dsh;

    if (shaderNum < 0 || shaderNum >= s_worldData.numShaders) {
        Com_Error(ERR_DROP, "ShaderForShaderNum: bad num %i", shaderNum);
    }
    dsh = &s_worldData.shaders[shaderNum];

    if (r_vertexLight->integer) {
        lightmapNum = LIGHTMAP_BY_VERTEX;
    }
    if (r_fullbright->integer) {
        lightmapNum = LIGHTMAP_WHITEIMAGE;
    }

    shader = R_FindShader(dsh->shader, lightmapNum, 1);

    if (shader->defaultShader) {
        return tr.defaultShader;
    }

    return shader;
}

static void ParseFace(dsurface_t *ds, drawVert_t *verts, msurface_t *surf, int *indexes)
{
    int i, j;
    srfSurfaceFace_t *cv;
    int numPoints, numIndexes;
    int sfaceSize, ofsIndexes;

    surf->fogIndex = ds->fogNum + 1;
    surf->shader = (shader_t *)((ds->shaderNum << 16) | (ds->lightmapNum & 0xffff));

    numPoints = ds->numVerts;
    if (numPoints > MAX_FACE_POINTS) {
        Com_Error(ERR_DROP, "MAX_FACE_POINTS exceeded: %i\n", numPoints);
    }

    numIndexes = ds->numIndexes;

    sfaceSize = (int)&((srfSurfaceFace_t *)0)->points[numPoints];
    ofsIndexes = sfaceSize;
    sfaceSize += sizeof(int) * numIndexes;

    cv = Hunk_Alloc(sfaceSize, "rmap");
    cv->surfaceType = SF_FACE;
    cv->numPoints = numPoints;
    cv->numIndices = numIndexes;
    cv->ofsIndices = ofsIndexes;

    verts += ds->firstVert;
    for (i = 0; i < numPoints; i++) {
        for (j = 0; j < 3; j++) {
            cv->points[i][j] = verts[i].xyz[j];
        }
        for (j = 0; j < 2; j++) {
            cv->points[i][3 + j] = verts[i].st[j];
            cv->points[i][5 + j] = verts[i].lightmap[j];
        }
        R_ColorShiftLightingBytes(verts[i].color, (byte *)&cv->points[i][7]);
    }

    indexes += ds->firstIndex;
    for (i = 0; i < numIndexes; i++) {
        ((int *)((byte *)cv + cv->ofsIndices))[i] = indexes[i];
    }

    for (i = 0; i < 3; i++) {
        cv->plane.normal[i] = ds->lightmapVecs[2][i];
    }
    cv->plane.dist = DotProduct(cv->points[0], cv->plane.normal);
    SetPlaneSignbits(&cv->plane);
    cv->plane.type = PlaneTypeForNormal(cv->plane.normal);

    surf->data = (surfaceType_t *)cv;
}

static surfaceType_t skipData = SF_SKIP;

static void ParseMesh(dsurface_t *ds, drawVert_t *verts, msurface_t *surf)
{
    srfGridMesh_t *grid;
    int i, j;
    int width, height, numPoints;
    drawVert_t *points;
    vec3_t bounds[2];
    vec3_t tmpVec;

    surf->fogIndex = ds->fogNum + 1;
    surf->shader = (shader_t *)((ds->shaderNum << 16) | (ds->lightmapNum & 0xffff));

    if (s_worldData.shaders[ds->shaderNum].surfaceFlags & SURF_NODRAW) {
        surf->data = &skipData;
        return;
    }

    points = Hunk_AllocateTempMemory(32 * 32 * sizeof(drawVert_t));

    width = ds->patchWidth;
    height = ds->patchHeight;

    verts += ds->firstVert;
    numPoints = width * height;
    for (i = 0; i < numPoints; i++) {
        for (j = 0; j < 3; j++) {
            points[i].xyz[j] = verts[i].xyz[j];
            points[i].normal[j] = verts[i].normal[j];
        }
        for (j = 0; j < 2; j++) {
            points[i].st[j] = verts[i].st[j];
            points[i].lightmap[j] = verts[i].lightmap[j];
        }
        R_ColorShiftLightingBytes(verts[i].color, points[i].color);
    }

    grid = R_SubdividePatchToGrid(width, height, points);
    surf->data = (surfaceType_t *)grid;

    for (i = 0; i < 3; i++) {
        bounds[0][i] = ds->lightmapVecs[0][i];
        bounds[1][i] = ds->lightmapVecs[1][i];
    }
    VectorAdd(bounds[0], bounds[1], bounds[1]);
    VectorScale(bounds[1], 0.5f, grid->lodOrigin);
    VectorSubtract(bounds[0], grid->lodOrigin, tmpVec);
    grid->lodRadius = VectorLength(tmpVec);

    Hunk_FreeTempMemory(points);
}

static void ParseTriSurf(dsurface_t *ds, drawVert_t *verts, msurface_t *surf, int *indexes)
{
    srfTriangles_t *tri;
    int i, j;
    int numVerts, numIndexes;

    surf->fogIndex = ds->fogNum + 1;
    surf->shader = (shader_t *)((ds->shaderNum << 16) | (LIGHTMAP_BY_VERTEX & 0xffff));

    numVerts = ds->numVerts;
    numIndexes = ds->numIndexes;

    tri = Hunk_Alloc(sizeof(*tri) + numVerts * sizeof(tri->verts[0]) + numIndexes * sizeof(tri->indexes[0]), "rmap");
    tri->surfaceType = SF_TRIANGLES;
    tri->numVerts = numVerts;
    tri->numIndexes = numIndexes;
    tri->verts = (drawVert_t *)(tri + 1);
    tri->indexes = (int *)(tri->verts + tri->numVerts);

    surf->data = (surfaceType_t *)tri;

    ClearBounds(tri->bounds[0], tri->bounds[1]);
    verts += ds->firstVert;
    for (i = 0; i < numVerts; i++) {
        for (j = 0; j < 3; j++) {
            tri->verts[i].xyz[j] = verts[i].xyz[j];
            tri->verts[i].normal[j] = verts[i].normal[j];
        }
        AddPointToBounds(tri->verts[i].xyz, tri->bounds[0], tri->bounds[1]);
        for (j = 0; j < 2; j++) {
            tri->verts[i].st[j] = verts[i].st[j];
            tri->verts[i].lightmap[j] = verts[i].lightmap[j];
        }
        R_ColorShiftLightingBytes(verts[i].color, tri->verts[i].color);
    }

    indexes += ds->firstIndex;
    for (i = 0; i < numIndexes; i++) {
        tri->indexes[i] = indexes[i];
        if (tri->indexes[i] < 0 || tri->indexes[i] >= numVerts) {
            Com_Error(ERR_DROP, "Bad index in triangle surface");
        }
    }
}

static void ParseFlare(dsurface_t *ds, drawVert_t *verts, msurface_t *surf, int *indexes)
{
    srfFlare_t *flare;
    int i;

    (void)indexes;
    (void)verts;
    surf->fogIndex = ds->fogNum + 1;
    surf->shader = (shader_t *)((ds->shaderNum << 16) | (LIGHTMAP_BY_VERTEX & 0xffff));

    flare = Hunk_Alloc(sizeof(*flare), "flare");
    flare->surfaceType = SF_FLARE;

    surf->data = (surfaceType_t *)flare;

    for (i = 0; i < 3; i++) {
        flare->origin[i] = ds->lightmapOrigin[i];
        flare->color[i] = ds->lightmapVecs[0][i];
        flare->normal[i] = ds->lightmapVecs[2][i];
    }
}

static void R_LoadSurfaces(lump_t *surfs, lump_t *verts, lump_t *indexLump)
{
    dsurface_t *in;
    msurface_t *out;
    drawVert_t *dv;
    int *indexes;
    int count;
    int numFaces, numMeshes, numTriSurfs, numFlares;
    int i;

    UI_UpdateLoadingScreen();

    numFaces = 0;
    numMeshes = 0;
    numTriSurfs = 0;
    numFlares = 0;

    in = (void *)(fileBase + surfs->fileofs);
    if (surfs->filelen % sizeof(*in)) {
        Com_Error(ERR_DROP, "LoadMap: funny lump size in %s", s_worldData.name);
    }
    count = surfs->filelen / sizeof(*in);

    dv = (void *)(fileBase + verts->fileofs);
    if (verts->filelen % sizeof(*dv)) {
        Com_Error(ERR_DROP, "LoadMap: funny lump size in %s", s_worldData.name);
    }

    indexes = (void *)(fileBase + indexLump->fileofs);
    if (indexLump->filelen % sizeof(*indexes)) {
        Com_Error(ERR_DROP, "LoadMap: funny lump size in %s", s_worldData.name);
    }

    out = Hunk_Alloc(count * sizeof(*out), "rmap");

    s_worldData.surfaces = out;
    s_worldData.numsurfaces = count;

    for (i = 0; i < count; i++, in++, out++) {
        switch (in->surfaceType) {
        case MST_PATCH:
            ParseMesh(in, dv, out);
            numMeshes++;
            break;
        case MST_TRIANGLE_SOUP:
            ParseTriSurf(in, dv, out, indexes);
            numTriSurfs++;
            break;
        case MST_PLANAR:
            ParseFace(in, dv, out, indexes);
            numFaces++;
            break;
        case MST_FLARE:
            ParseFlare(in, dv, out, indexes);
            numFlares++;
            break;
        default:
            Com_Error(ERR_DROP, "Bad surfaceType");
        }
    }

    Com_DPrintf("...loaded %d faces, %i meshes, %i trisurfs, %i flares\n", numFaces, numMeshes, numTriSurfs, numFlares);
}

static void R_LoadSubmodels(lump_t *l)
{
    dmodel_t *in;
    bmodel_t *out;
    int i, j, count;

    UI_UpdateLoadingScreen();

    in = (void *)(fileBase + l->fileofs);
    if (l->filelen % sizeof(*in)) {
        Com_Error(ERR_DROP, "LoadMap: funny lump size in %s", s_worldData.name);
    }
    count = l->filelen / sizeof(*in);

    s_worldData.bmodels = out = Hunk_Alloc(count * sizeof(*out), "rmap");

    for (i = 0; i < count; i++, in++, out++) {
        model_t *model;

        model = R_AllocModel();

        if (!model) {
            DC_AssertFailed("renderer/tr_bsp.c", 590);
        }

        model->type = MOD_BRUSH;
        model->bmodel = out;
        Com_sprintf(model->name, sizeof(model->name), "*%d", i);

        for (j = 0; j < 3; j++) {
            out->bounds[0][j] = in->mins[j];
            out->bounds[1][j] = in->maxs[j];
        }

        out->firstSurface = s_worldData.surfaces + in->firstSurface;
        out->numSurfaces = in->numSurfaces;
    }
}

static void R_SetParent(mnode_t *node, mnode_t *parent)
{
    node->parent = parent;
    if (node->contents != -1) {
        return;
    }
    R_SetParent(node->children[0], node);
    R_SetParent(node->children[1], node);
}

static void R_LoadNodesAndLeafs(lump_t *nodeLump, lump_t *leafLump)
{
    int i, j, p;
    dnode_t *in;
    dleaf_t *inLeaf;
    mnode_t *out;
    int numNodes, numLeafs;

    UI_UpdateLoadingScreen();

    in = (void *)(fileBase + nodeLump->fileofs);
    if (nodeLump->filelen % sizeof(dnode_t) || leafLump->filelen % sizeof(dleaf_t)) {
        Com_Error(ERR_DROP, "LoadMap: funny lump size in %s", s_worldData.name);
    }
    numNodes = nodeLump->filelen / sizeof(dnode_t);
    numLeafs = leafLump->filelen / sizeof(dleaf_t);

    out = Hunk_Alloc((numNodes + numLeafs) * sizeof(*out), "rmap");

    s_worldData.nodes = out;
    s_worldData.numnodes = numNodes + numLeafs;
    s_worldData.numDecisionNodes = numNodes;

    for (i = 0; i < numNodes; i++, in++, out++) {
        for (j = 0; j < 3; j++) {
            out->mins[j] = in->mins[j];
            out->maxs[j] = in->maxs[j];
        }

        out->plane = s_worldData.planes + in->planeNum;

        out->contents = CONTENTS_NODE;

        for (j = 0; j < 2; j++) {
            p = in->children[j];
            if (p >= 0) {
                out->children[j] = s_worldData.nodes + p;
            } else {
                out->children[j] = s_worldData.nodes + numNodes + (-1 - p);
            }
        }
    }

    inLeaf = (void *)(fileBase + leafLump->fileofs);
    for (i = 0; i < numLeafs; i++, inLeaf++, out++) {
        for (j = 0; j < 3; j++) {
            out->mins[j] = inLeaf->mins[j];
            out->maxs[j] = inLeaf->maxs[j];
        }

        out->cluster = inLeaf->cluster;
        out->area = inLeaf->area;

        if (out->cluster >= s_worldData.numClusters) {
            s_worldData.numClusters = out->cluster + 1;
        }

        out->firstmarksurface = s_worldData.marksurfaces + inLeaf->firstLeafSurface;
        out->nummarksurfaces = inLeaf->numLeafSurfaces;
    }

    R_SetParent(s_worldData.nodes, NULL);
}

static void R_LoadShaders(lump_t *l)
{
    int count;
    dshader_t *in;

    UI_UpdateLoadingScreen();

    in = (void *)(fileBase + l->fileofs);
    count = l->filelen / sizeof(*in);
    if (l->filelen % sizeof(*in)) {
        Com_Error(ERR_DROP, "LoadMap: funny lump size in %s", s_worldData.name);
    }

    s_worldData.shaders = in;
    s_worldData.numShaders = count;
}

static void R_LoadMarksurfaces(lump_t *l)
{
    int i, count;
    int *in;
    msurface_t **out;

    UI_UpdateLoadingScreen();

    in = (void *)(fileBase + l->fileofs);
    if (l->filelen % sizeof(*in)) {
        Com_Error(ERR_DROP, "LoadMap: funny lump size in %s", s_worldData.name);
    }
    count = l->filelen / sizeof(*in);
    out = Hunk_Alloc(count * sizeof(*out), "rmap");

    s_worldData.marksurfaces = out;
    s_worldData.nummarksurfaces = count;

    for (i = 0; i < count; i++) {
        out[i] = s_worldData.surfaces + in[i];
    }
}

static void R_LoadPlanes(lump_t *l)
{
    int i, j;
    cplane_t *out;
    dplane_t *in;
    int count;
    int bits;

    UI_UpdateLoadingScreen();

    in = (void *)(fileBase + l->fileofs);
    if (l->filelen % sizeof(*in)) {
        Com_Error(ERR_DROP, "LoadMap: funny lump size in %s", s_worldData.name);
    }
    count = l->filelen / sizeof(*in);
    out = Hunk_Alloc(count * 2 * sizeof(*out), "rmap");

    s_worldData.planes = out;
    s_worldData.numplanes = count;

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

static void R_LoadFogs(lump_t *l, lump_t *brushesLump, lump_t *sidesLump)
{
    int i, j;
    fog_t *out;
    dfog_t *fogs;
    dbrush_t *brushes, *brush;
    dbrushside_t *sides;
    int count, brushesCount, sidesCount;
    dshader_t *shader;
    int sideNum;
    long planeNum;
    int firstSide;

    UI_UpdateLoadingScreen();

    fogs = (void *)(fileBase + l->fileofs);
    if (l->filelen % sizeof(*fogs)) {
        Com_Error(ERR_DROP, "LoadMap: funny lump size in %s", s_worldData.name);
    }
    count = l->filelen / sizeof(*fogs);
    count = l->filelen / sizeof(*fogs);

    s_worldData.numfogs = count + 1;
    s_worldData.fogs = Hunk_Alloc(s_worldData.numfogs * sizeof(*out), "rmap");
    out = s_worldData.fogs + 1;

    if (!count) {
        return;
    }

    brushes = (void *)(fileBase + brushesLump->fileofs);
    if (brushesLump->filelen % sizeof(*brushes)) {
        Com_Error(ERR_DROP, "LoadMap: funny lump size in %s", s_worldData.name);
    }
    brushesCount = brushesLump->filelen / sizeof(*brushes);

    sides = (void *)(fileBase + sidesLump->fileofs);
    if (sidesLump->filelen % sizeof(*sides)) {
        Com_Error(ERR_DROP, "LoadMap: funny lump size in %s", s_worldData.name);
    }
    sidesCount = sidesLump->filelen / sizeof(*sides);

    for (i = 0; i < count; i++, fogs++) {
        if (0) { brush = brushes + out->originalBrushNumber; }
        out->originalBrushNumber = fogs->brushNum;

        if ((unsigned)out->originalBrushNumber >= (unsigned)brushesCount) {
            Com_Error(ERR_DROP, "fog brushNumber out of range");
        }
        if (0) { brush = brushes + out->originalBrushNumber; }
        brush = brushes + out->originalBrushNumber;

        firstSide = brush->firstSide;
        if (0) { firstSide = brush->firstSide; }

        if ((unsigned)firstSide > (unsigned)(sidesCount - 6)) {
            Com_Error(ERR_DROP, "fog brush sideNumber out of range");
        }

        sideNum = firstSide + 0;
        planeNum = sides[sideNum].planeNum;
        out->bounds[0][0] = -s_worldData.planes[planeNum].dist;

        sideNum = firstSide + 1;
        planeNum = sides[sideNum].planeNum;
        out->bounds[1][0] = s_worldData.planes[planeNum].dist;

        sideNum = firstSide + 2;
        planeNum = sides[sideNum].planeNum;
        out->bounds[0][1] = -s_worldData.planes[planeNum].dist;

        sideNum = firstSide + 3;
        planeNum = sides[sideNum].planeNum;
        out->bounds[1][1] = s_worldData.planes[planeNum].dist;

        sideNum = firstSide + 4;
        planeNum = sides[sideNum].planeNum;
        out->bounds[0][2] = -s_worldData.planes[planeNum].dist;

        sideNum = firstSide + 5;
        planeNum = sides[sideNum].planeNum;
        out->bounds[1][2] = s_worldData.planes[planeNum].dist;

        shader = s_worldData.shaders;
        for (j = 0; j < s_worldData.numShaders; j++, shader++) {
            if (!_slow_strcmp1(fogs->shader, shader->shader)) {
                break;
            }
        }
        if (j >= s_worldData.numShaders) {
            Com_Error(ERR_DROP, "R_LoadFogs: fog shader not found");
        }
        out->colorInt = j;

        sideNum = fogs->visibleSide;

        if (sideNum == -1) {
            out->hasSurface = 0;
        } else {
            out->hasSurface = 1;
            planeNum = sides[firstSide + sideNum].planeNum;
            VectorSubtract(vec3_origin, s_worldData.planes[planeNum].normal, out->surface);
            out->surface[3] = -s_worldData.planes[planeNum].dist;
        }

        out++;
    }
}

void R_LoadLightGrid(lump_t *l)
{
    int i;
    vec3_t maxs;
    int numGridPoints;
    world_t *w;
    float *wMins, *wMaxs;

    UI_UpdateLoadingScreen();

    w = &s_worldData;

    w->lightGridSize[0] = 64;
    w->lightGridSize[1] = 64;
    w->lightGridSize[2] = 128;

    w->lightGridInverseSize[0] = 1.0f / w->lightGridSize[0];
    w->lightGridInverseSize[1] = 1.0f / w->lightGridSize[1];
    w->lightGridInverseSize[2] = 1.0f / w->lightGridSize[2];

    wMins = w->bmodels[0].bounds[0];
    wMaxs = w->bmodels[0].bounds[1];

    for (i = 0; i < 3; i++) {
        w->lightGridOrigin[i] = w->lightGridSize[i] * ceil(wMins[i] / w->lightGridSize[i]);
        maxs[i] = w->lightGridSize[i] * floorf(wMaxs[i] / w->lightGridSize[i]);
        w->lightGridBounds[i] = (maxs[i] - w->lightGridOrigin[i]) / w->lightGridSize[i] + 1;
    }

    numGridPoints = w->lightGridBounds[0] * w->lightGridBounds[1] * w->lightGridBounds[2];

    if (l->filelen != numGridPoints * 8) {
        Com_DPrintf("WARNING: light grid mismatch\n");
        w->lightGridData = NULL;
        return;
    }

    w->lightGridData = Hunk_Alloc(l->filelen, "rmap");
    Com_Memcpy(w->lightGridData, (void *)(fileBase + l->fileofs), l->filelen);

    for (i = 0; i < numGridPoints; i++) {
        R_ColorShiftLightingBytes(&w->lightGridData[i * 8], &w->lightGridData[i * 8]);
        R_ColorShiftLightingBytes(&w->lightGridData[i * 8 + 3], &w->lightGridData[i * 8 + 3]);
    }
}

void RE_FinishWorldShaders(void)
{
    int i;
    int count, step;
    msurface_t *surf;
    fog_t *fog;
    shader_t *shader;
    float d;

    surf = s_worldData.surfaces;
    count = s_worldData.numsurfaces;
    step = count / 16;
    for (i = 0; i < count; i++, surf++) {
        unsigned shaderNum = (unsigned)surf->shader >> 16;
        int lightmapNum = (int)surf->shader;

        surf->shader = ShaderForShaderNum((short)shaderNum, (short)lightmapNum);
        if (r_singleShader->integer && !surf->shader->isSky) {
            surf->shader = tr.defaultShader;
        }
        if (!(i % step)) {
            UI_UpdateLoadingScreen();
        }
    }

    fog = s_worldData.fogs + 1;
    count = s_worldData.numfogs - 1;
    for (i = 0; i < count; i++, fog++) {
        short shaderNum = fog->colorInt;

        shader = R_FindShader(s_worldData.shaders[shaderNum].shader, LIGHTMAP_NONE, 1);

        fog->parms = shader->fogParms;

        fog->colorInt = ColorBytes4(shader->fogParms.color[0] * tr.identityLight,
                                    shader->fogParms.color[1] * tr.identityLight,
                                    shader->fogParms.color[2] * tr.identityLight, 1.0f);

        d = shader->fogParms.depthForOpaque < 1 ? 1 : shader->fogParms.depthForOpaque;
        fog->tcScale = 1.0f / (d * 8);
    }

    s_worldData.dataSize = (byte *)Hunk_Alloc(0, 0) - startMarker;

    tr.world = &s_worldData;
}

void RE_LoadWorldMap(const char *name)
{
    int i;
    dheader_t *header;
    byte *buffer;

    if (tr.worldMapLoaded) {
        Com_Error(ERR_DROP, "ERROR: attempted to redundantly load world map\n");
    }

    tr.sunDirection[0] = 0.45f;
    tr.sunDirection[1] = 0.3f;
    tr.sunDirection[2] = 0.9f;

    VectorNormalize(tr.sunDirection);

    tr.worldMapLoaded = 1;

    FS_ReadFile(name, (void **)&buffer);
    if (!buffer) {
        Com_Error(ERR_DROP, "RE_LoadWorldMap: %s not found", name);
    }

    tr.world = NULL;

    memset(&s_worldData, 0, sizeof(s_worldData));
    Q_strncpyz(s_worldData.name, name, sizeof(s_worldData.name));

    Q_strncpyz(s_worldData.baseName, COM_SkipPath(s_worldData.name), sizeof(s_worldData.name));
    COM_StripExtension(s_worldData.baseName, s_worldData.baseName);

    startMarker = Hunk_Alloc(0, 0);
    c_gridVerts = 0;

    header = (dheader_t *)buffer;
    fileBase = (byte *)header;

    i = header->version;
    if (i != BSP_VERSION) {
        Com_Error(ERR_DROP, "RE_LoadWorldMap: %s has wrong version number (%i should be %i)", name, i, BSP_VERSION);
    }

    R_LoadShaders(&header->lumps[LUMP_SHADERS]);
    R_LoadLightmaps(&header->lumps[LUMP_LIGHTMAPS]);
    R_LoadPlanes(&header->lumps[LUMP_PLANES]);
    R_LoadFogs(&header->lumps[LUMP_FOGS], &header->lumps[LUMP_BRUSHES], &header->lumps[LUMP_BRUSHSIDES]);
    R_LoadSurfaces(&header->lumps[LUMP_SURFACES], &header->lumps[LUMP_DRAWVERTS], &header->lumps[LUMP_DRAWINDEXES]);
    R_LoadMarksurfaces(&header->lumps[LUMP_LEAFSURFACES]);
    R_LoadNodesAndLeafs(&header->lumps[LUMP_NODES], &header->lumps[LUMP_LEAFS]);
    R_LoadSubmodels(&header->lumps[LUMP_MODELS]);
    R_LoadVisibility(&header->lumps[LUMP_VISIBILITY]);
    R_LoadLightGrid(&header->lumps[LUMP_LIGHTGRID]);

    while (FS_FreeFile(buffer)) {
    }
}
