/* tr_main.c; the DC renderer frame control: culling, view setup, portals and drawsurf sorting. */
#define NULL ((void *)0)

#define ERR_DROP 1

#define CULL_IN 0
#define CULL_CLIP 1
#define CULL_OUT 2

#define PLANE_NON_AXIAL 3
#define ENTITYNUM_WORLD 1022
#define MAX_DRAWSURFS 0x10000
#define DRAWSURF_MASK (MAX_DRAWSURFS - 1)
#define MAX_SHADERS 1024

#define QSORT_SHADERNUM_SHIFT 22
#define QSORT_ENTITYNUM_SHIFT 12
#define QSORT_FOGNUM_SHIFT 3

#define RDF_NOWORLDMODEL 1
#define RF_THIRD_PERSON 2
#define RF_FIRST_PERSON 4

#define RT_MODEL 0
#define RT_SPRITE 2
#define RT_BEAM 3
#define RT_RAIL_CORE 4
#define RT_RAIL_RINGS 5
#define RT_LIGHTNING 6
#define RT_PORTALSURFACE 7

#define MOD_BAD 0
#define MOD_BRUSH 1
#define MOD_MESH 2

#define SF_FACE 2
#define SF_TRIANGLES 4
#define SF_ENTITY 9

#define SS_BAD 0
#define SS_PORTAL 1

#define M_PI 3.14159265358979323846

typedef float vec_t;
typedef vec_t vec3_t[3];
typedef vec_t vec4_t[4];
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
    unsigned char type;
    unsigned char signbits;
    unsigned char pad[2];
} cplane_t;

typedef struct {
    vec3_t origin;
    vec3_t axis[3];
} orientation_t;

typedef struct {
    vec3_t origin;
    vec3_t axis[3];
    vec3_t viewOrigin;
    float modelMatrix[16];
} orientationr_t;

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
    cplane_t frustum[4];
    vec3_t visBounds[2];
    float zFar;
} viewParms_t;

typedef struct {
    int reType;
    int renderfx;
    int hModel;
    vec3_t lightingOrigin;
    float shadowPlane;
    vec3_t axis[3];
    qboolean nonNormalizedAxes;
    vec3_t origin;
    int frame;
    vec3_t oldorigin;
    int oldframe;
    float backlerp;
    int skinNum;
    int customSkin;
    int customShader;
    unsigned char shaderRGBA[4];
    float shaderTexCoord[2];
    float shaderTime;
    float radius;
    float rotation;
} refEntity_t;

typedef struct {
    refEntity_t e;
    float axisLength;
    qboolean needDlights;
    char pad148[44];
} trRefEntity_t;

typedef struct {
    char name[72];
    int sortedIndex;
    float sort;
    char pad80[68];
    float portalRange;
} shader_t;

typedef struct {
    unsigned sort;
    surfaceType_t *surface;
} drawSurf_t;

typedef struct {
    char pad0[32];
    float fov_x, fov_y;
    char pad40[48];
    int time;
    int rdflags;
    char pad96[296];
    int num_entities;
    trRefEntity_t *entities;
    char pad400[16];
    int numDrawSurfs;
    drawSurf_t *drawSurfs;
} trRefdef_t;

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
    char name[64];
    int type;
} model_t;

typedef struct {
    vec3_t xyz;
    char pad12[32];
} drawVert_t;

typedef struct {
    surfaceType_t surfaceType;
    cplane_t plane;
} srfSurfaceFace_t;

typedef struct {
    surfaceType_t surfaceType;
    char pad4[44];
    int numIndexes;
    int *indexes;
    int numVerts;
    drawVert_t *verts;
} srfTriangles_t;

typedef struct {
    int indexes[6000];
    vec4_t xyz[1000];
    vec4_t normal[3750];
    shader_t *shader;
    char pad100004[8];
    int numIndexes;
    int numVertexes;
} shaderCommands_t;

typedef struct {
    char pad0[8];
    int frameCount;
    char pad12[4];
    int viewCount;
    int frameSceneNum;
    char pad24[4];
    world_t *world;
    char pad32[32];
    shader_t *defaultShader;
    char pad68[1048];
    trRefEntity_t *currentEntity;
    char pad1120[192];
    int currentEntityNum;
    int shiftedEntityNum;
    model_t *currentModel;
    viewParms_t viewParms;
    char pad1816[12];
    orientationr_t or;
    trRefdef_t refdef;
    char pad2376[16496];
    shader_t *sortedShaders[MAX_SHADERS];
    char pad22968[25604];
} trGlobals_t;

trGlobals_t g_8c4a83ec;
#define tr g_8c4a83ec

surfaceType_t entitySurface = SF_ENTITY;

extern cvar_t *r_nocull;
extern cvar_t *r_znear;
extern cvar_t *r_noportals;
extern cvar_t *r_portalOnly;
extern cvar_t *r_drawentities;

extern float g_8c106f00[16];
#define s_flipMatrix g_8c106f00
extern shaderCommands_t g_8c4b49e0;
#define tess g_8c4b49e0
extern void (*g_8c1073d0[])(void *);
#define rb_surfaceTable g_8c1073d0
extern vec3_t vec3_origin;

void *memset(void *dest, int c, unsigned long count);
void Com_DPrintf(const char *fmt, ...);
void Com_Error(int code, const char *fmt, ...);
void fn_8c054f68(const char *file, int line);
vec_t VectorLength(const vec3_t v);
void CrossProduct(const vec3_t v1, const vec3_t v2, vec3_t cross);
void fn_8c055b0c(const float *a, const float *b, float *out);
qboolean PlaneFromPoints(vec4_t plane, const vec3_t a, const vec3_t b, const vec3_t c);
void RotatePointAroundVector(vec3_t dst, const vec3_t dir, const vec3_t point, float degrees);
void AxisCopy(vec3_t in[3], vec3_t out[3]);
void SetPlaneSignbits(cplane_t *out);
void PerpendicularVector(vec3_t dst, const vec3_t src);
float fn_8c0b7930(float x);
void _builtin_fsca(long angle, float *sinv, float *cosv);
float _builtin_sqrtf(float x);
void fn_8c087436(shader_t *shader, int fogNum);
void fn_8c07c77c(drawSurf_t *drawSurfs, int numDrawSurfs);
shader_t *R_GetShaderByHandle(int hShader);
model_t *R_GetModelByHandle(int index);
void R_AddMD3Surfaces(trRefEntity_t *e);
void R_AddBrushModelSurfaces(trRefEntity_t *e);
void R_AddWorldSurfaces(void);
void R_AddPolygonSurfaces(void);

void R_LocalPointToWorld(vec3_t local, vec3_t world);
int R_CullPointAndRadius(vec3_t pt, float radius);
void R_SetupProjection(void);
void R_AddEntitySurfaces(void);
void R_RenderView(viewParms_t *parms);
void R_DecomposeSort(unsigned sort, int *entityNum, shader_t **shader, int *fogNum, int *dlightMap);

#define DotProduct(x, y) ((x)[0] * (y)[0] + (x)[1] * (y)[1] + (x)[2] * (y)[2])
#define VectorSubtract(a, b, c) ((c)[0] = (a)[0] - (b)[0], (c)[1] = (a)[1] - (b)[1], (c)[2] = (a)[2] - (b)[2])
#define VectorAdd(a, b, c) ((c)[0] = (a)[0] + (b)[0], (c)[1] = (a)[1] + (b)[1], (c)[2] = (a)[2] + (b)[2])
#define VectorCopy(a, b) ((b)[0] = (a)[0], (b)[1] = (a)[1], (b)[2] = (a)[2])
#define VectorClear(a) ((a)[0] = (a)[1] = (a)[2] = 0)

#define VectorScale(v, s, o) {vec_t _s = (s); (o)[0] = (v)[0] * _s; (o)[1] = (v)[1] * _s; (o)[2] = (v)[2] * _s;}
#define VectorMA(v, s, b, o) {vec_t _s = (s); (o)[0] = (v)[0] + (b)[0] * _s; (o)[1] = (v)[1] + (b)[1] * _s; (o)[2] = (v)[2] + (b)[2] * _s;}

int R_CullLocalBox(vec3_t bounds[2])
{
    int i, j;
    vec3_t transformed[8];
    float dists[8];
    vec3_t v;
    cplane_t *frust;
    int anyBack;
    int front, back;

    if (r_nocull->integer) {
        return CULL_CLIP;
    }

    for (i = 0; i < 8; i++) {
        v[0] = bounds[i & 1][0];
        v[1] = bounds[(i >> 1) & 1][1];
        v[2] = bounds[(i >> 2) & 1][2];

        VectorCopy(tr.or.origin, transformed[i]);
        VectorMA(transformed[i], v[0], tr.or.axis[0], transformed[i]);
        VectorMA(transformed[i], v[1], tr.or.axis[1], transformed[i]);
        VectorMA(transformed[i], v[2], tr.or.axis[2], transformed[i]);
    }

    anyBack = 0;
    for (i = 0; i < 4; i++) {
        frust = &tr.viewParms.frustum[i];

        front = back = 0;
        for (j = 0; j < 8; j++) {
            dists[j] = DotProduct(transformed[j], frust->normal);
            if (dists[j] > frust->dist) {
                front = 1;
                if (back) {
                    break;
                }
            } else {
                back = 1;
            }
        }
        if (!front) {
            return CULL_OUT;
        }
        anyBack |= back;
    }

    if (!anyBack) {
        return CULL_IN;
    }

    return CULL_CLIP;
}

int R_CullLocalPointAndRadius(vec3_t pt, float radius)
{
    vec3_t transformed;

    R_LocalPointToWorld(pt, transformed);

    return R_CullPointAndRadius(transformed, radius);
}

int R_CullPointAndRadius(vec3_t pt, float radius)
{
    int i;
    float dist;
    cplane_t *frust;
    qboolean mightBeClipped = 0;

    if (r_nocull->integer) {
        return CULL_CLIP;
    }

    for (i = 0; i < 4; i++) {
        frust = &tr.viewParms.frustum[i];

        dist = DotProduct(pt, frust->normal) - frust->dist;
        if (dist < -radius) {
            return CULL_OUT;
        } else if (dist <= radius) {
            mightBeClipped = 1;
        }
    }

    if (mightBeClipped) {
        return CULL_CLIP;
    }

    return CULL_IN;
}

void R_LocalNormalToWorld(vec3_t local, vec3_t world)
{
    world[0] = local[0] * tr.or.axis[0][0] + local[1] * tr.or.axis[1][0] + local[2] * tr.or.axis[2][0];
    world[1] = local[0] * tr.or.axis[0][1] + local[1] * tr.or.axis[1][1] + local[2] * tr.or.axis[2][1];
    world[2] = local[0] * tr.or.axis[0][2] + local[1] * tr.or.axis[1][2] + local[2] * tr.or.axis[2][2];
}

void R_LocalPointToWorld(vec3_t local, vec3_t world)
{
    world[0] = local[0] * tr.or.axis[0][0] + local[1] * tr.or.axis[1][0] + local[2] * tr.or.axis[2][0] + tr.or.origin[0];
    world[1] = local[0] * tr.or.axis[0][1] + local[1] * tr.or.axis[1][1] + local[2] * tr.or.axis[2][1] + tr.or.origin[1];
    world[2] = local[0] * tr.or.axis[0][2] + local[1] * tr.or.axis[1][2] + local[2] * tr.or.axis[2][2] + tr.or.origin[2];
}

void R_WorldToLocal(vec3_t world, vec3_t local)
{
    local[0] = DotProduct(world, tr.or.axis[0]);
    local[1] = DotProduct(world, tr.or.axis[1]);
    local[2] = DotProduct(world, tr.or.axis[2]);
}

void R_TransformModelToClip(const vec3_t src, const float *modelMatrix, const float *projectionMatrix,
                            vec4_t eye, vec4_t dst)
{
    int i;

    for (i = 0; i < 4; i++) {
        eye[i] =
            src[0] * modelMatrix[i + 0 * 4] +
            src[1] * modelMatrix[i + 1 * 4] +
            src[2] * modelMatrix[i + 2 * 4] +
            1 * modelMatrix[i + 3 * 4];
    }

    for (i = 0; i < 4; i++) {
        dst[i] =
            eye[0] * projectionMatrix[i + 0 * 4] +
            eye[1] * projectionMatrix[i + 1 * 4] +
            eye[2] * projectionMatrix[i + 2 * 4] +
            eye[3] * projectionMatrix[i + 3 * 4];
    }
}

void R_TransformClipToWindow(const vec4_t clip, const viewParms_t *view, vec4_t normalized, vec4_t window)
{
    normalized[0] = clip[0] / clip[3];
    normalized[1] = clip[1] / clip[3];
    normalized[2] = (clip[2] + clip[3]) / (2 * clip[3]);

    window[0] = 0.5f * (1.0f + normalized[0]) * view->viewportWidth;
    window[1] = 0.5f * (1.0f + normalized[1]) * view->viewportHeight;
    window[2] = normalized[2];

    window[0] = (int)(window[0] + 0.5);
    window[1] = (int)(window[1] + 0.5);
}

void R_RotateForEntity(const trRefEntity_t *ent, const viewParms_t *viewParms,
                       orientationr_t *or)
{
    float glMatrix[16];
    vec3_t delta;
    float axisLength;

    if (ent->e.reType != RT_MODEL) {
        *or = viewParms->world;
        return;
    }

    VectorCopy(ent->e.origin, or->origin);

    VectorCopy(ent->e.axis[0], or->axis[0]);
    VectorCopy(ent->e.axis[1], or->axis[1]);
    VectorCopy(ent->e.axis[2], or->axis[2]);

    glMatrix[0] = or->axis[0][0];
    glMatrix[4] = or->axis[1][0];
    glMatrix[8] = or->axis[2][0];
    glMatrix[12] = or->origin[0];

    glMatrix[1] = or->axis[0][1];
    glMatrix[5] = or->axis[1][1];
    glMatrix[9] = or->axis[2][1];
    glMatrix[13] = or->origin[1];

    glMatrix[2] = or->axis[0][2];
    glMatrix[6] = or->axis[1][2];
    glMatrix[10] = or->axis[2][2];
    glMatrix[14] = or->origin[2];

    glMatrix[3] = 0;
    glMatrix[7] = 0;
    glMatrix[11] = 0;
    glMatrix[15] = 1;

    fn_8c055b0c(glMatrix, viewParms->world.modelMatrix, or->modelMatrix);

    VectorSubtract(viewParms->or.origin, or->origin, delta);

    if (ent->e.nonNormalizedAxes) {
        axisLength = VectorLength(ent->e.axis[0]);
        if (!axisLength) {
            axisLength = 0;
        } else {
            axisLength = 1.0f / axisLength;
        }
    } else {
        axisLength = 1.0f;
    }

    or->viewOrigin[0] = DotProduct(delta, or->axis[0]) * axisLength;
    or->viewOrigin[1] = DotProduct(delta, or->axis[1]) * axisLength;
    or->viewOrigin[2] = DotProduct(delta, or->axis[2]) * axisLength;
}

void R_RotateForViewer(void)
{
    float viewerMatrix[16];
    vec3_t origin;

    memset(&tr.or, 0, sizeof(tr.or));
    tr.or.axis[0][0] = 1;
    tr.or.axis[1][1] = 1;
    tr.or.axis[2][2] = 1;
    VectorCopy(tr.viewParms.or.origin, tr.or.viewOrigin);

    VectorCopy(tr.viewParms.or.origin, origin);

    viewerMatrix[0] = tr.viewParms.or.axis[0][0];
    viewerMatrix[4] = tr.viewParms.or.axis[0][1];
    viewerMatrix[8] = tr.viewParms.or.axis[0][2];
    viewerMatrix[12] = -origin[0] * viewerMatrix[0] + -origin[1] * viewerMatrix[4] + -origin[2] * viewerMatrix[8];

    viewerMatrix[1] = tr.viewParms.or.axis[1][0];
    viewerMatrix[5] = tr.viewParms.or.axis[1][1];
    viewerMatrix[9] = tr.viewParms.or.axis[1][2];
    viewerMatrix[13] = -origin[0] * viewerMatrix[1] + -origin[1] * viewerMatrix[5] + -origin[2] * viewerMatrix[9];

    viewerMatrix[2] = tr.viewParms.or.axis[2][0];
    viewerMatrix[6] = tr.viewParms.or.axis[2][1];
    viewerMatrix[10] = tr.viewParms.or.axis[2][2];
    viewerMatrix[14] = -origin[0] * viewerMatrix[2] + -origin[1] * viewerMatrix[6] + -origin[2] * viewerMatrix[10];

    viewerMatrix[3] = 0;
    viewerMatrix[7] = 0;
    viewerMatrix[11] = 0;
    viewerMatrix[15] = 1;

    fn_8c055b0c(viewerMatrix, s_flipMatrix, tr.or.modelMatrix);

    tr.viewParms.world = tr.or;
}

static void SetFarClip(void)
{
    float farthestCornerDistance = 0;
    int i;

    if (tr.refdef.rdflags & RDF_NOWORLDMODEL) {
        tr.viewParms.zFar = 2048;
        return;
    }

    farthestCornerDistance = 0;
    for (i = 0; i < 8; i++) {
        vec3_t v;
        vec3_t vecTo;
        float distance;

        if (i & 1) {
            v[0] = tr.viewParms.visBounds[0][0];
        } else {
            v[0] = tr.viewParms.visBounds[1][0];
        }

        if (i & 2) {
            v[1] = tr.viewParms.visBounds[0][1];
        } else {
            v[1] = tr.viewParms.visBounds[1][1];
        }

        if (i & 4) {
            v[2] = tr.viewParms.visBounds[0][2];
        } else {
            v[2] = tr.viewParms.visBounds[1][2];
        }

        VectorSubtract(v, tr.viewParms.or.origin, vecTo);

        distance = vecTo[0] * vecTo[0] + vecTo[1] * vecTo[1] + vecTo[2] * vecTo[2];

        if (distance > farthestCornerDistance) {
            farthestCornerDistance = distance;
        }
    }
    tr.viewParms.zFar = _builtin_sqrtf(farthestCornerDistance);
}

void R_SetupProjection(void)
{
    float xmin, xmax, ymin, ymax;
    float width, height, depth;
    float zNear, zFar;

    SetFarClip();

    zNear = r_znear->value;
    zFar = tr.viewParms.zFar;

    ymax = zNear * fn_8c0b7930(tr.refdef.fov_y * M_PI / 360.0f);
    ymin = -ymax;

    xmax = zNear * fn_8c0b7930(tr.refdef.fov_x * M_PI / 360.0f);
    xmin = -xmax;

    width = xmax - xmin;
    height = ymax - ymin;
    depth = zFar - zNear;

    tr.viewParms.projectionMatrix[0] = 2 * zNear / width;
    tr.viewParms.projectionMatrix[4] = 0;
    tr.viewParms.projectionMatrix[8] = (xmax + xmin) / width;
    tr.viewParms.projectionMatrix[12] = 0;

    tr.viewParms.projectionMatrix[1] = 0;
    tr.viewParms.projectionMatrix[5] = 2 * zNear / height;
    tr.viewParms.projectionMatrix[9] = (ymax + ymin) / height;
    tr.viewParms.projectionMatrix[13] = 0;

    tr.viewParms.projectionMatrix[2] = 0;
    tr.viewParms.projectionMatrix[6] = 0;
    tr.viewParms.projectionMatrix[10] = -(zFar + zNear) / depth;
    tr.viewParms.projectionMatrix[14] = -2 * zFar * zNear / depth;

    tr.viewParms.projectionMatrix[3] = 0;
    tr.viewParms.projectionMatrix[7] = 0;
    tr.viewParms.projectionMatrix[11] = -1;
    tr.viewParms.projectionMatrix[15] = 0;
}

void R_SetupFrustum(void)
{
    int i;
    float xs, xc;
    float ang;

    ang = tr.viewParms.fovX * (65536.0 / 720.0);
    _builtin_fsca((long)ang, &xs, &xc);

    VectorScale(tr.viewParms.or.axis[0], xs, tr.viewParms.frustum[0].normal);
    VectorMA(tr.viewParms.frustum[0].normal, xc, tr.viewParms.or.axis[1], tr.viewParms.frustum[0].normal);

    VectorScale(tr.viewParms.or.axis[0], xs, tr.viewParms.frustum[1].normal);
    VectorMA(tr.viewParms.frustum[1].normal, -xc, tr.viewParms.or.axis[1], tr.viewParms.frustum[1].normal);

    ang = tr.viewParms.fovY * (65536.0 / 720.0);
    _builtin_fsca((long)ang, &xs, &xc);

    VectorScale(tr.viewParms.or.axis[0], xs, tr.viewParms.frustum[2].normal);
    VectorMA(tr.viewParms.frustum[2].normal, xc, tr.viewParms.or.axis[2], tr.viewParms.frustum[2].normal);

    VectorScale(tr.viewParms.or.axis[0], xs, tr.viewParms.frustum[3].normal);
    VectorMA(tr.viewParms.frustum[3].normal, -xc, tr.viewParms.or.axis[2], tr.viewParms.frustum[3].normal);

    for (i = 0; i < 4; i++) {
        tr.viewParms.frustum[i].type = PLANE_NON_AXIAL;
        tr.viewParms.frustum[i].dist = DotProduct(tr.viewParms.or.origin, tr.viewParms.frustum[i].normal);
        SetPlaneSignbits(&tr.viewParms.frustum[i]);
    }
}

void R_MirrorPoint(vec3_t in, orientation_t *surface, orientation_t *camera, vec3_t out)
{
    int i;
    vec3_t local;
    vec3_t transformed;
    float d;

    VectorSubtract(in, surface->origin, local);

    VectorClear(transformed);
    for (i = 0; i < 3; i++) {
        d = DotProduct(local, surface->axis[i]);
        VectorMA(transformed, d, camera->axis[i], transformed);
    }

    VectorAdd(transformed, camera->origin, out);
}

void R_MirrorVector(vec3_t in, orientation_t *surface, orientation_t *camera, vec3_t out)
{
    int i;
    float d;

    VectorClear(out);
    for (i = 0; i < 3; i++) {
        d = DotProduct(in, surface->axis[i]);
        VectorMA(out, d, camera->axis[i], out);
    }
}

void R_PlaneForSurface(surfaceType_t *surfType, cplane_t *plane)
{
    srfTriangles_t *tri;
    drawVert_t *v1, *v2, *v3;
    vec4_t plane4;

    if (!surfType) {
        memset(plane, 0, sizeof(*plane));
        plane->normal[0] = 1;
        return;
    }
    switch (*surfType) {
    case SF_FACE:
        *plane = ((srfSurfaceFace_t *)surfType)->plane;
        return;
    case SF_TRIANGLES:
        tri = (srfTriangles_t *)surfType;
        v1 = tri->verts + tri->indexes[0];
        v2 = tri->verts + tri->indexes[1];
        v3 = tri->verts + tri->indexes[2];
        PlaneFromPoints(plane4, v1->xyz, v2->xyz, v3->xyz);
        VectorCopy(plane4, plane->normal);
        plane->dist = plane4[3];
        return;
    default:
        memset(plane, 0, sizeof(*plane));
        plane->normal[0] = 1;
        return;
    }
}

qboolean R_GetPortalOrientations(drawSurf_t *drawSurf, int entityNum,
                                 orientation_t *surface, orientation_t *camera,
                                 vec3_t pvsOrigin, qboolean *mirror)
{
    int i;
    cplane_t originalPlane, plane;
    trRefEntity_t *e;
    float d;
    vec3_t transformed;
    float c;

    R_PlaneForSurface(drawSurf->surface, &originalPlane);

    if (entityNum != ENTITYNUM_WORLD) {
        tr.currentEntityNum = entityNum;
        tr.currentEntity = &tr.refdef.entities[entityNum];

        R_RotateForEntity(tr.currentEntity, &tr.viewParms, &tr.or);

        R_LocalNormalToWorld(originalPlane.normal, plane.normal);
        plane.dist = originalPlane.dist + DotProduct(plane.normal, tr.or.origin);

        originalPlane.dist = originalPlane.dist + DotProduct(originalPlane.normal, tr.or.origin);
    } else {
        plane = originalPlane;
    }

    VectorCopy(plane.normal, surface->axis[0]);
    PerpendicularVector(surface->axis[1], surface->axis[0]);
    CrossProduct(surface->axis[0], surface->axis[1], surface->axis[2]);

    for (i = 0; i < tr.refdef.num_entities; i++) {
        e = &tr.refdef.entities[i];
        if (e->e.reType != RT_PORTALSURFACE) {
            continue;
        }

        d = DotProduct(e->e.origin, originalPlane.normal) - originalPlane.dist;
        if (d > 64 || d < -64) {
            continue;
        }

        VectorCopy(e->e.oldorigin, pvsOrigin);

        if (e->e.oldorigin[0] == e->e.origin[0] &&
            e->e.oldorigin[1] == e->e.origin[1] &&
            e->e.oldorigin[2] == e->e.origin[2]) {
            VectorScale(plane.normal, plane.dist, surface->origin);
            VectorCopy(surface->origin, camera->origin);
            VectorSubtract(vec3_origin, surface->axis[0], camera->axis[0]);
            VectorCopy(surface->axis[1], camera->axis[1]);
            VectorCopy(surface->axis[2], camera->axis[2]);

            *mirror = 1;
            return 1;
        }

        d = DotProduct(e->e.origin, plane.normal) - plane.dist;
        VectorMA(e->e.origin, -d, surface->axis[0], surface->origin);

        VectorCopy(e->e.oldorigin, camera->origin);
        AxisCopy(e->e.axis, camera->axis);
        VectorSubtract(vec3_origin, camera->axis[0], camera->axis[0]);
        VectorSubtract(vec3_origin, camera->axis[1], camera->axis[1]);

        if (e->e.frame) {
            d = (float)tr.refdef.time * e->e.frame * 0.001f;
            VectorCopy(camera->axis[1], transformed);
            RotatePointAroundVector(camera->axis[1], camera->axis[0], transformed, d);
            CrossProduct(camera->axis[0], camera->axis[1], camera->axis[2]);
        } else {
            _builtin_fsca((long)((float)tr.refdef.time * (0.003 * 65536.0 / (2 * M_PI))), &d, &c);
            d = e->e.skinNum + d * 4;
            VectorCopy(camera->axis[1], transformed);
            RotatePointAroundVector(camera->axis[1], camera->axis[0], transformed, d);
            CrossProduct(camera->axis[0], camera->axis[1], camera->axis[2]);
        }
        *mirror = 0;
        return 1;
    }

    return 0;
}

static qboolean IsMirror(const drawSurf_t *drawSurf, int entityNum)
{
    int i;
    cplane_t originalPlane, plane;
    trRefEntity_t *e;
    float d;

    R_PlaneForSurface(drawSurf->surface, &originalPlane);

    if (entityNum != ENTITYNUM_WORLD) {
        tr.currentEntityNum = entityNum;
        tr.currentEntity = &tr.refdef.entities[entityNum];

        R_RotateForEntity(tr.currentEntity, &tr.viewParms, &tr.or);

        R_LocalNormalToWorld(originalPlane.normal, plane.normal);
        plane.dist = originalPlane.dist + DotProduct(plane.normal, tr.or.origin);

        originalPlane.dist = originalPlane.dist + DotProduct(originalPlane.normal, tr.or.origin);
    } else {
        plane = originalPlane;
    }

    for (i = 0; i < tr.refdef.num_entities; i++) {
        e = &tr.refdef.entities[i];
        if (e->e.reType != RT_PORTALSURFACE) {
            continue;
        }

        d = DotProduct(e->e.origin, originalPlane.normal) - originalPlane.dist;
        if (d > 64 || d < -64) {
            continue;
        }

        if (e->e.oldorigin[0] == e->e.origin[0] &&
            e->e.oldorigin[1] == e->e.origin[1] &&
            e->e.oldorigin[2] == e->e.origin[2]) {
            return 1;
        }

        return 0;
    }
    return 0;
}

static qboolean SurfIsOffscreen(const drawSurf_t *drawSurf, vec4_t clipDest[128])
{
    float shortest = 100000;
    int entityNum;
    int numTriangles;
    shader_t *shader;
    int fogNum;
    int dlighted;
    vec4_t clip, eye;
    int i;
    unsigned int pointOr = 0;
    unsigned int pointAnd = (unsigned int)~0;

    (void)clipDest;
    R_RotateForViewer();

    R_DecomposeSort(drawSurf->sort, &entityNum, &shader, &fogNum, &dlighted);
    fn_8c087436(shader, fogNum);
    rb_surfaceTable[*drawSurf->surface](drawSurf->surface);

    if (tess.numVertexes >= 128) {
        fn_8c054f68("renderer/tr_main.c", 772);
    }

    for (i = 0; i < tess.numVertexes; i++) {
        int j;
        unsigned int pointFlags = 0;

        R_TransformModelToClip(tess.xyz[i], tr.or.modelMatrix, tr.viewParms.projectionMatrix, eye, clip);

        for (j = 0; j < 3; j++) {
            if (clip[j] >= clip[3]) {
                pointFlags |= (1 << (j * 2));
            } else if (clip[j] <= -clip[3]) {
                pointFlags |= (1 << (j * 2 + 1));
            }
        }
        pointAnd &= pointFlags;
        pointOr |= pointFlags;
    }

    if (pointAnd) {
        return 1;
    }

    numTriangles = tess.numIndexes / 3;

    for (i = 0; i < tess.numIndexes; i += 3) {
        vec3_t normal;
        float dot;
        float len;

        VectorSubtract(tess.xyz[tess.indexes[i]], tr.viewParms.or.origin, normal);

        len = VectorLength(normal);
        if (len < shortest) {
            shortest = len;
        }

        if ((dot = DotProduct(normal, tess.normal[tess.indexes[i]])) >= 0) {
            numTriangles--;
        }
    }
    if (!numTriangles) {
        return 1;
    }

    if (IsMirror(drawSurf, entityNum)) {
        return 0;
    }

    if (shortest > tess.shader->portalRange) {
        return 1;
    }

    return 0;
}

qboolean R_MirrorViewBySurface(drawSurf_t *drawSurf, int entityNum)
{
    vec4_t clipDest[128];
    viewParms_t newParms;
    viewParms_t oldParms;
    orientation_t surface, camera;

    if (tr.viewParms.isPortal) {
        Com_DPrintf("WARNING: recursive mirror/portal found\n");
        return 0;
    }

    if (r_noportals->integer) {
        return 0;
    }

    if (SurfIsOffscreen(drawSurf, clipDest)) {
        return 0;
    }

    oldParms = tr.viewParms;

    newParms = tr.viewParms;
    newParms.isPortal = 1;
    if (!R_GetPortalOrientations(drawSurf, entityNum, &surface, &camera,
                                 newParms.pvsOrigin, &newParms.isMirror)) {
        return 0;
    }

    R_MirrorPoint(oldParms.or.origin, &surface, &camera, newParms.or.origin);

    VectorSubtract(vec3_origin, camera.axis[0], newParms.portalPlane.normal);
    newParms.portalPlane.dist = DotProduct(camera.origin, newParms.portalPlane.normal);

    R_MirrorVector(oldParms.or.axis[0], &surface, &camera, newParms.or.axis[0]);
    R_MirrorVector(oldParms.or.axis[1], &surface, &camera, newParms.or.axis[1]);
    R_MirrorVector(oldParms.or.axis[2], &surface, &camera, newParms.or.axis[2]);

    R_RenderView(&newParms);

    tr.viewParms = oldParms;

    return 1;
}

int R_SpriteFogNum(trRefEntity_t *ent)
{
    int i, j;
    fog_t *fog;

    if (tr.refdef.rdflags & RDF_NOWORLDMODEL) {
        return 0;
    }

    for (i = 1; i < tr.world->numfogs; i++) {
        fog = &tr.world->fogs[i];
        for (j = 0; j < 3; j++) {
            if (ent->e.origin[j] - ent->e.radius >= fog->bounds[1][j]) {
                break;
            }
            if (ent->e.origin[j] + ent->e.radius <= fog->bounds[0][j]) {
                break;
            }
        }
        if (j == 3) {
            return i;
        }
    }

    return 0;
}

#define SWAP_DRAW_SURF(a, b) temp = ((int *)a)[0]; ((int *)a)[0] = ((int *)b)[0]; ((int *)b)[0] = temp; temp = ((int *)a)[1]; ((int *)a)[1] = ((int *)b)[1]; ((int *)b)[1] = temp;

#define CUTOFF 8

static void shortsort(drawSurf_t *lo, drawSurf_t *hi)
{
    drawSurf_t *p, *max;
    int temp;

    while (hi > lo) {
        max = lo;
        for (p = lo + 1; p <= hi; p++) {
            if (p->sort > max->sort) {
                max = p;
            }
        }
        SWAP_DRAW_SURF(max, hi);
        hi--;
    }
}

void qsortFast(void *base, unsigned num, unsigned width)
{
    char *lo, *hi;
    char *mid;
    char *loguy, *higuy;
    unsigned size;
    char *lostk[30], *histk[30];
    int stkptr;
    int temp;

    if (sizeof(drawSurf_t) != 8) {
        Com_Error(ERR_DROP, "change SWAP_DRAW_SURF macro");
    }

    if (num < 2 || width == 0)
        return;

    stkptr = 0;

    lo = base;
    hi = (char *)base + width * (num - 1);

recurse:

    size = (hi - lo) / width + 1;

    if (size <= CUTOFF) {
        shortsort((drawSurf_t *)lo, (drawSurf_t *)hi);
    } else {
        mid = lo + (size / 2) * width;
        SWAP_DRAW_SURF(mid, lo);

        loguy = lo;
        higuy = hi + width;

        for (;;) {
            do {
                loguy += width;
            } while (loguy <= hi &&
                     (((drawSurf_t *)loguy)->sort <= ((drawSurf_t *)lo)->sort));

            do {
                higuy -= width;
            } while (higuy > lo &&
                     (((drawSurf_t *)higuy)->sort >= ((drawSurf_t *)lo)->sort));

            if (higuy < loguy)
                break;

            SWAP_DRAW_SURF(loguy, higuy);
        }

        SWAP_DRAW_SURF(lo, higuy);

        if (higuy - 1 - lo >= hi - loguy) {
            if (lo + width < higuy) {
                lostk[stkptr] = lo;
                histk[stkptr] = higuy - width;
                ++stkptr;
            }

            if (loguy < hi) {
                lo = loguy;
                goto recurse;
            }
        } else {
            if (loguy < hi) {
                lostk[stkptr] = loguy;
                histk[stkptr] = hi;
                ++stkptr;
            }

            if (lo + width < higuy) {
                hi = higuy - width;
                goto recurse;
            }
        }
    }

    --stkptr;
    if (stkptr >= 0) {
        lo = lostk[stkptr];
        hi = histk[stkptr];
        goto recurse;
    } else
        return;
}

void R_AddDrawSurf(surfaceType_t *surface, shader_t *shader,
                   int fogIndex, int dlightMap)
{
    int index;

    index = tr.refdef.numDrawSurfs & DRAWSURF_MASK;
    tr.refdef.drawSurfs[index].sort = (shader->sortedIndex << QSORT_SHADERNUM_SHIFT)
        | tr.shiftedEntityNum | (fogIndex << QSORT_FOGNUM_SHIFT) | (int)dlightMap;
    tr.refdef.drawSurfs[index].surface = surface;
    tr.refdef.numDrawSurfs++;
}

void R_DecomposeSort(unsigned sort, int *entityNum, shader_t **shader,
                     int *fogNum, int *dlightMap)
{
    *fogNum = (sort >> QSORT_FOGNUM_SHIFT) & 31;
    *shader = tr.sortedShaders[(sort >> QSORT_SHADERNUM_SHIFT) & (MAX_SHADERS - 1)];
    *entityNum = (sort >> QSORT_ENTITYNUM_SHIFT) & 1023;
    *dlightMap = sort & 3;
}

void R_SortDrawSurfs(drawSurf_t *drawSurfs, int numDrawSurfs)
{
    shader_t *shader;
    int fogNum;
    int entityNum;
    int dlighted;
    int i;

    if (numDrawSurfs < 1) {
        fn_8c07c77c(drawSurfs, numDrawSurfs);
        return;
    }

    if (numDrawSurfs > MAX_DRAWSURFS) {
        numDrawSurfs = MAX_DRAWSURFS;
    }

    qsortFast(drawSurfs, numDrawSurfs, sizeof(drawSurf_t));

    for (i = 0; i < numDrawSurfs; i++) {
        R_DecomposeSort((drawSurfs + i)->sort, &entityNum, &shader, &fogNum, &dlighted);

        if (shader->sort > SS_PORTAL) {
            break;
        }

        if (shader->sort == SS_BAD) {
            Com_Error(ERR_DROP, "Shader '%s'with sort == SS_BAD", shader->name);
        }

        if (R_MirrorViewBySurface((drawSurfs + i), entityNum)) {
            if (r_portalOnly->integer) {
                return;
            }
            break;
        }
    }

    fn_8c07c77c(drawSurfs, numDrawSurfs);
}

void R_AddEntitySurfaces(void)
{
    trRefEntity_t *ent;
    shader_t *shader;

    if (!r_drawentities->integer) {
        return;
    }

    for (tr.currentEntityNum = 0;
         tr.currentEntityNum < tr.refdef.num_entities;
         tr.currentEntityNum++) {
        ent = tr.currentEntity = &tr.refdef.entities[tr.currentEntityNum];

        ent->needDlights = 0;

        tr.shiftedEntityNum = tr.currentEntityNum << QSORT_ENTITYNUM_SHIFT;

        if ((ent->e.renderfx & RF_FIRST_PERSON) && tr.viewParms.isPortal) {
            continue;
        }

        switch (ent->e.reType) {
        case RT_PORTALSURFACE:
            break;
        case RT_SPRITE:
        case RT_BEAM:
        case RT_LIGHTNING:
        case RT_RAIL_CORE:
        case RT_RAIL_RINGS:
            if ((ent->e.renderfx & RF_THIRD_PERSON) && !tr.viewParms.isPortal) {
                continue;
            }
            shader = R_GetShaderByHandle(ent->e.customShader);
            R_AddDrawSurf(&entitySurface, shader, R_SpriteFogNum(ent), 0);
            break;

        case RT_MODEL:
            R_RotateForEntity(ent, &tr.viewParms, &tr.or);

            tr.currentModel = R_GetModelByHandle(ent->e.hModel);
            if (!tr.currentModel) {
                R_AddDrawSurf(&entitySurface, tr.defaultShader, 0, 0);
            } else {
                switch (tr.currentModel->type) {
                case MOD_MESH:
                    R_AddMD3Surfaces(ent);
                    break;
                case MOD_BRUSH:
                    R_AddBrushModelSurfaces(ent);
                    break;
                case MOD_BAD:
                    if ((ent->e.renderfx & RF_THIRD_PERSON) && !tr.viewParms.isPortal) {
                        break;
                    }
                    shader = R_GetShaderByHandle(ent->e.customShader);
                    R_AddDrawSurf(&entitySurface, tr.defaultShader, 0, 0);
                    break;
                default:
                    Com_Error(ERR_DROP, "R_AddEntitySurfaces: Bad modeltype");
                    break;
                }
            }
            break;
        default:
            Com_Error(ERR_DROP, "R_AddEntitySurfaces: Bad reType");
        }
    }
}

void R_GenerateDrawSurfs(void)
{
    R_AddWorldSurfaces();

    R_AddPolygonSurfaces();

    R_SetupProjection();

    R_AddEntitySurfaces();
}

void R_DebugGraphics(void)
{
}

void R_RenderView(viewParms_t *parms)
{
    int firstDrawSurf;

    if (parms->viewportWidth <= 0 || parms->viewportHeight <= 0) {
        return;
    }

    tr.viewCount++;

    tr.viewParms = *parms;
    tr.viewParms.frameSceneNum = tr.frameSceneNum;
    tr.viewParms.frameCount = tr.frameCount;

    firstDrawSurf = tr.refdef.numDrawSurfs;

    tr.viewCount++;

    R_RotateForViewer();

    R_SetupFrustum();

    R_GenerateDrawSurfs();

    R_SortDrawSurfs(tr.refdef.drawSurfs + firstDrawSurf, tr.refdef.numDrawSurfs - firstDrawSurf);
}
