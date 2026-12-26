/* tr_scene.c; scene building for the DC renderer, with a single backEndData
   and viewports scaled from 640x480. */
#define NULL ((void *)0)
#define ENTITYNUM_WORLD 1022
#define QSORT_ENTITYNUM_SHIFT 12
#define MAX_DLIGHTS 32
#define MAX_ENTITIES 1023
#define MAX_POLYS 256
#define MAX_POLYVERTS 1024
#define MAX_DRAWSURFS 0x10000
#define MAX_MAP_AREA_BYTES 32
#define RT_MAX_REF_ENTITY_TYPE 8
#define RDF_NOWORLDMODEL 1
#define ERR_DROP 1
#define SF_POLY 5

typedef float vec_t;
typedef vec_t vec3_t[3];
typedef unsigned char byte;
typedef int qboolean;
typedef int qhandle_t;
typedef int surfaceType_t;

typedef struct cvar_s {
    char pad0[28];
    float value;
    int integer;
} cvar_t;

typedef struct shader_s shader_t;

typedef struct {
    vec3_t xyz;
    float st[2];
    byte modulate[4];
} polyVert_t;

typedef struct {
    surfaceType_t surfaceType;
    qhandle_t hShader;
    int fogIndex;
    int numVerts;
    polyVert_t *verts;
} srfPoly_t;

typedef struct {
    int pad0[35];
} refEntity_t;

typedef struct {
    int reType;
    char pad4[136];
} refEntityType_t;

typedef struct {
    refEntity_t e;
    float axisLength;
    qboolean needDlights;
    qboolean lightingCalculated;
    char pad152[40];
} trRefEntity_t;

typedef struct {
    vec3_t origin;
    vec3_t color;
    float radius;
    vec3_t transformed;
} dlight_t;

typedef struct {
    unsigned sort;
    surfaceType_t *surface;
} drawSurf_t;

typedef struct {
    int x, y, width, height;
    float fov_x, fov_y;
    vec3_t vieworg;
    vec3_t viewaxis[3];
    int time;
    int rdflags;
    byte areamask[MAX_MAP_AREA_BYTES];
    char text[8][32];
} refdef_t;

typedef struct {
    int x, y, width, height;
    int offsetX, offsetY;
    int screenWidth, screenHeight;
    float fov_x, fov_y;
    vec3_t vieworg;
    vec3_t viewaxis[3];
    int time;
    int rdflags;
    byte areamask[MAX_MAP_AREA_BYTES];
    qboolean areamaskModified;
    float floatTime;
    char text[8][32];
    int num_entities;
    trRefEntity_t *entities;
    int num_dlights;
    dlight_t *dlights;
    int numPolys;
    srfPoly_t *polys;
    int numDrawSurfs;
    drawSurf_t *drawSurfs;
} trRefdef_t;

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
    char portalPlane[20];
    int viewportX, viewportY, viewportWidth, viewportHeight;
    float fovX, fovY;
    char pad320[172];
} viewParms_t;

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
    drawSurf_t drawSurfs[MAX_DRAWSURFS];
    dlight_t dlights[MAX_DLIGHTS];
    trRefEntity_t entities[MAX_ENTITIES];
    srfPoly_t polys[MAX_POLYS];
    polyVert_t polyVerts[MAX_POLYVERTS];
} backEndData_t;

typedef struct {
    qboolean registered;
    char pad4[8];
    int sceneCount;
    char pad16[4];
    int frameSceneNum;
    char pad24[4];
    world_t *world;
    char pad32[1280];
    int currentEntityNum;
    int shiftedEntityNum;
    char pad1320[632];
    trRefdef_t refdef;
    char pad2376[88];
    int frontEndMsec;
} trGlobals_t;

extern trGlobals_t g_8c4a83ec;
#define tr g_8c4a83ec

extern backEndData_t g_8c3ef54c;
#define backEndData g_8c3ef54c

extern cvar_t *r_norefresh;
extern cvar_t *r_dynamiclight;
extern cvar_t *r_vertexLight;

int r_firstSceneDrawSurf;

int r_numdlights;
int r_firstSceneDlight;

int r_numentities;
int r_firstSceneEntity;

int r_numpolys;
int r_firstScenePoly;

int r_numpolyverts;

void fn_8c055d78(void *dest, const void *src, int count);
void *memset(void *dest, int c, unsigned long count);
int fn_8c057fb0(void);
void Com_Error(int code, const char *fmt, ...);
void Com_DPrintf(const char *fmt, ...);
shader_t *R_GetShaderByHandle(qhandle_t hShader);
void R_AddDrawSurf(surfaceType_t *surface, shader_t *shader, int fogIndex, int dlightMap);
void R_RenderView(viewParms_t *parms);
void AddPointToBounds(const vec3_t v, vec3_t mins, vec3_t maxs);

#define VectorCopy(a, b) ((b)[0] = (a)[0], (b)[1] = (a)[1], (b)[2] = (a)[2])

void R_ToggleSmpFrame(void)
{
    r_numdlights = 0;
    r_numentities = 0;
    r_numpolys = 0;
    r_numpolyverts = 0;
    r_firstSceneDrawSurf = 0;
    r_firstSceneDlight = 0;
    r_firstSceneEntity = 0;
    r_firstScenePoly = 0;
}

void RE_ClearScene(void)
{
    r_firstSceneDlight = r_numdlights;
    r_firstSceneEntity = r_numentities;
    r_firstScenePoly = r_numpolys;
}

void R_AddPolygonSurfaces(void)
{
    int i;
    shader_t *sh;
    srfPoly_t *poly;

    tr.currentEntityNum = ENTITYNUM_WORLD;
    tr.shiftedEntityNum = tr.currentEntityNum << QSORT_ENTITYNUM_SHIFT;

    for (i = 0, poly = tr.refdef.polys; i < tr.refdef.numPolys; i++, poly++) {
        sh = R_GetShaderByHandle(poly->hShader);
        R_AddDrawSurf((void *)poly, sh, poly->fogIndex, 0);
    }
}

void RE_AddPolyToScene(qhandle_t hShader, int numVerts, const polyVert_t *verts)
{
    srfPoly_t *poly;
    int i;
    int fogIndex;
    fog_t *fog;
    vec3_t bounds[2];

    if (!tr.registered) {
        return;
    }

    if (!hShader) {
        Com_DPrintf("WARNING: RE_AddPolyToScene: NULL poly shader\n");
        return;
    }

    if (r_numpolyverts + numVerts > MAX_POLYVERTS || r_numpolys >= MAX_POLYS) {
        return;
    }

    poly = &backEndData.polys[r_numpolys];
    poly->surfaceType = SF_POLY;
    poly->hShader = hShader;
    poly->numVerts = numVerts;
    poly->verts = &backEndData.polyVerts[r_numpolyverts];

    fn_8c055d78(poly->verts, verts, numVerts * sizeof(*verts));
    r_numpolys++;
    r_numpolyverts += numVerts;

    if (tr.world != NULL) {
        if (tr.world->numfogs == 1) {
            fogIndex = 0;
        } else {
        VectorCopy(poly->verts[0].xyz, bounds[0]);
        VectorCopy(poly->verts[0].xyz, bounds[1]);
        for (i = 1; i < poly->numVerts; i++) {
            AddPointToBounds(poly->verts[i].xyz, bounds[0], bounds[1]);
        }
        for (fogIndex = 1; fogIndex < tr.world->numfogs; fogIndex++) {
            fog = &tr.world->fogs[fogIndex];
            if (bounds[1][0] >= fog->bounds[0][0]
                && bounds[1][1] >= fog->bounds[0][1]
                && bounds[1][2] >= fog->bounds[0][2]
                && bounds[0][0] <= fog->bounds[1][0]
                && bounds[0][1] <= fog->bounds[1][1]
                && bounds[0][2] <= fog->bounds[1][2]) {
                break;
            }
        }
        if (fogIndex == tr.world->numfogs) {
            fogIndex = 0;
        }
        }
    } else {
        fogIndex = 0;
    }
    poly->fogIndex = fogIndex;
}

void RE_AddRefEntityToScene(const refEntity_t *ent)
{
    if (!tr.registered) {
        return;
    }
    if (r_numentities >= MAX_ENTITIES) {
        return;
    }
    if (((refEntityType_t *)ent)->reType < 0 || ((refEntityType_t *)ent)->reType >= RT_MAX_REF_ENTITY_TYPE) {
        Com_Error(ERR_DROP, "RE_AddRefEntityToScene: bad reType %i", ((refEntityType_t *)ent)->reType);
    }

    backEndData.entities[r_numentities].e = *ent;
    backEndData.entities[r_numentities].lightingCalculated = 0;

    r_numentities++;
}

void RE_AddDynamicLightToScene(const vec3_t org, float intensity, float r, float g, float b)
{
    dlight_t *dl;

    if (!tr.registered) {
        return;
    }
    if (r_numdlights >= MAX_DLIGHTS) {
        return;
    }
    if (intensity <= 0) {
        return;
    }
    dl = &backEndData.dlights[r_numdlights++];
    VectorCopy(org, dl->origin);
    dl->radius = intensity;
    dl->color[0] = r;
    dl->color[1] = g;
    dl->color[2] = b;
}

void RE_RenderScene(const refdef_t *fd)
{
    viewParms_t parms;
    int startTime;
    float xscale, yscale;

    if (!tr.registered) {
        return;
    }

    if (r_norefresh->integer) {
        return;
    }

    startTime = fn_8c057fb0();

    if (!tr.world && !(fd->rdflags & RDF_NOWORLDMODEL)) {
        Com_Error(ERR_DROP, "R_RenderScene: NULL worldmodel");
    }

    fn_8c055d78(tr.refdef.text, fd->text, sizeof(tr.refdef.text));

    tr.refdef.x = fd->x;
    tr.refdef.y = fd->y;
    tr.refdef.width = fd->width;
    tr.refdef.height = fd->height;
    tr.refdef.fov_x = fd->fov_x;
    tr.refdef.fov_y = fd->fov_y;

    VectorCopy(fd->vieworg, tr.refdef.vieworg);
    VectorCopy(fd->viewaxis[0], tr.refdef.viewaxis[0]);
    VectorCopy(fd->viewaxis[1], tr.refdef.viewaxis[1]);
    VectorCopy(fd->viewaxis[2], tr.refdef.viewaxis[2]);

    tr.refdef.time = fd->time;
    tr.refdef.rdflags = fd->rdflags;

    tr.refdef.areamaskModified = 0;
    if (!(tr.refdef.rdflags & RDF_NOWORLDMODEL)) {
        int areaDiff;
        int i;

        areaDiff = 0;
        for (i = 0; i < MAX_MAP_AREA_BYTES / 4; i++) {
            areaDiff |= ((int *)tr.refdef.areamask)[i] ^ ((int *)fd->areamask)[i];
            ((int *)tr.refdef.areamask)[i] = ((int *)fd->areamask)[i];
        }

        if (areaDiff) {
            tr.refdef.areamaskModified = 1;
        }
    }

    tr.refdef.floatTime = tr.refdef.time * 0.001f;

    tr.refdef.numDrawSurfs = r_firstSceneDrawSurf;
    tr.refdef.drawSurfs = backEndData.drawSurfs;

    tr.refdef.num_entities = r_numentities - r_firstSceneEntity;
    tr.refdef.entities = &backEndData.entities[r_firstSceneEntity];

    tr.refdef.num_dlights = r_numdlights - r_firstSceneDlight;
    tr.refdef.dlights = &backEndData.dlights[r_firstSceneDlight];

    tr.refdef.numPolys = r_numpolys - r_firstScenePoly;
    tr.refdef.polys = &backEndData.polys[r_firstScenePoly];

    if (r_dynamiclight->integer == 0 || r_vertexLight->integer == 1) {
        tr.refdef.num_dlights = 0;
    }

    tr.frameSceneNum++;
    tr.sceneCount++;

    memset(&parms, 0, sizeof(parms));
    xscale = tr.refdef.screenWidth * 1.0f / 640;
    yscale = tr.refdef.screenHeight * 1.0f / 480;
    parms.viewportX = tr.refdef.offsetX + tr.refdef.x * xscale;
    parms.viewportY = tr.refdef.offsetY + tr.refdef.y * yscale;
    parms.viewportWidth = tr.refdef.width * xscale;
    parms.viewportHeight = tr.refdef.height * yscale;

    parms.fovX = tr.refdef.fov_x;
    parms.fovY = tr.refdef.fov_y;

    VectorCopy(fd->vieworg, parms.or.origin);
    VectorCopy(fd->viewaxis[0], parms.or.axis[0]);
    VectorCopy(fd->viewaxis[1], parms.or.axis[1]);
    VectorCopy(fd->viewaxis[2], parms.or.axis[2]);

    VectorCopy(fd->vieworg, parms.pvsOrigin);

    R_RenderView(&parms);

    r_firstSceneDrawSurf = tr.refdef.numDrawSurfs;
    r_firstSceneEntity = r_numentities;
    r_firstSceneDlight = r_numdlights;
    r_firstScenePoly = r_numpolys;

    tr.frontEndMsec += fn_8c057fb0() - startTime;
}
