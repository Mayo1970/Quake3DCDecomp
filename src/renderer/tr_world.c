/* tr_world.c; the DC renderer world BSP walk: surface culling, dlight culling, PVS marking. */
#define NULL ((void *)0)

#define ERR_DROP 1

#define CULL_IN 0
#define CULL_CLIP 1
#define CULL_OUT 2

#define CT_FRONT_SIDED 0
#define CT_TWO_SIDED 2

#define ENTITYNUM_WORLD 1022
#define QSORT_ENTITYNUM_SHIFT 12
#define RDF_NOWORLDMODEL 1
#define CONTENTS_SOLID 1

#define SF_FACE 2
#define SF_GRID 3
#define SF_TRIANGLES 4

typedef float vec_t;
typedef vec_t vec3_t[3];
typedef unsigned char byte;
typedef int qboolean;
typedef int surfaceType_t;

typedef struct cvar_s {
    char pad0[20];
    int modified;
    char pad24[4];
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
    vec3_t origin;
    vec3_t color;
    float radius;
    vec3_t transformed;
} dlight_t;

typedef struct {
    char pad0[8];
    int hModel;
    char pad12[128];
} refEntity_t;

typedef struct {
    refEntity_t e;
    float axisLength;
    qboolean needDlights;
} trRefEntity_t;

typedef struct {
    char pad0[92];
    int rdflags;
    byte areamask[32];
    qboolean areamaskModified;
    char pad132[268];
    int num_dlights;
    dlight_t *dlights;
    char pad408[16];
} trRefdef_t;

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
    char pad0[156];
    int cullType;
} shader_t;

typedef struct {
    surfaceType_t surfaceType;
    cplane_t plane;
    int dlightBits;
} srfSurfaceFace_t;

typedef struct {
    surfaceType_t surfaceType;
    int dlightBits;
    vec3_t meshBounds[2];
    vec3_t localOrigin;
    float meshRadius;
} srfGridMesh_t;

typedef struct {
    surfaceType_t surfaceType;
    int dlightBits;
    vec3_t bounds[2];
} srfTriangles_t;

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
    char pad0[152];
    int numnodes;
    int numDecisionNodes;
    mnode_t *nodes;
    char pad164[76];
    int numClusters;
    int clusterBytes;
    const byte *vis;
    byte *novis;
} world_t;

typedef struct {
    char pad0[76];
    bmodel_t *bmodel;
} model_t;

typedef struct {
    qboolean registered;
    int visCount;
    int frameCount;
    int sceneCount;
    int viewCount;
    int frameSceneNum;
    qboolean worldMapLoaded;
    world_t *world;
    char pad32[1084];
    trRefEntity_t *currentEntity;
    char pad1120[192];
    int currentEntityNum;
    int shiftedEntityNum;
    model_t *currentModel;
    viewParms_t viewParms;
    char pad1816[12];
    orientationr_t or;
    trRefdef_t refdef;
    int viewCluster;
    vec3_t sunLight;
    vec3_t sunDirection;
    frontEndCounters_t pc;
} trGlobals_t;

extern trGlobals_t g_8c4a83ec;
#define tr g_8c4a83ec

extern cvar_t *r_drawworld;
extern cvar_t *r_novis;
extern cvar_t *r_nocull;
extern cvar_t *r_facePlaneCull;
extern cvar_t *r_nocurves;
extern cvar_t *r_showcluster;
extern cvar_t *r_lockpvs;

void Com_DPrintf(const char *fmt, ...);
void Com_Error(int code, const char *fmt, ...);
void ClearBounds(vec3_t mins, vec3_t maxs);
int BoxOnPlaneSide(vec3_t emins, vec3_t emaxs, cplane_t *p);
int R_CullLocalBox(vec3_t bounds[2]);
int R_CullLocalPointAndRadius(vec3_t pt, float radius);
int R_CullPointAndRadius(vec3_t pt, float radius);
void R_DlightBmodel(bmodel_t *bmodel);
void R_AddDrawSurf(surfaceType_t *surface, shader_t *shader, int fogIndex, int dlightMap);
model_t *R_GetModelByHandle(int index);

#define DotProduct(x, y) ((x)[0] * (y)[0] + (x)[1] * (y)[1] + (x)[2] * (y)[2])

static qboolean R_CullTriSurf(srfTriangles_t *cv)
{
    int boxCull;

    boxCull = R_CullLocalBox(cv->bounds);

    if (boxCull == CULL_OUT) {
        return 1;
    }
    return 0;
}

static qboolean R_CullGrid(srfGridMesh_t *cv)
{
    int boxCull;
    int sphereCull;

    if (r_nocurves->integer) {
        return 1;
    }

    if (tr.currentEntityNum != ENTITYNUM_WORLD) {
        sphereCull = R_CullLocalPointAndRadius(cv->localOrigin, cv->meshRadius);
    } else {
        sphereCull = R_CullPointAndRadius(cv->localOrigin, cv->meshRadius);
    }
    boxCull = CULL_OUT;

    if (sphereCull == CULL_OUT) {
        tr.pc.c_sphere_cull_patch_out++;
        return 1;
    } else if (sphereCull == CULL_CLIP) {
        tr.pc.c_sphere_cull_patch_clip++;

        boxCull = R_CullLocalBox(cv->meshBounds);

        if (boxCull == CULL_OUT) {
            tr.pc.c_box_cull_patch_out++;
            return 1;
        } else if (boxCull == CULL_IN) {
            tr.pc.c_box_cull_patch_in++;
        } else {
            tr.pc.c_box_cull_patch_clip++;
        }
    } else {
        tr.pc.c_sphere_cull_patch_in++;
    }

    return 0;
}

static qboolean R_CullSurface(surfaceType_t *surface, shader_t *shader)
{
    srfSurfaceFace_t *sface;
    float d;

    if (r_nocull->integer) {
        return 0;
    }

    if (*surface == SF_GRID) {
        return R_CullGrid((srfGridMesh_t *)surface);
    }

    if (*surface == SF_TRIANGLES) {
        return R_CullTriSurf((srfTriangles_t *)surface);
    }

    if (*surface != SF_FACE) {
        return 0;
    }

    if (shader->cullType == CT_TWO_SIDED) {
        return 0;
    }

    if (!r_facePlaneCull->integer) {
        return 0;
    }

    sface = (srfSurfaceFace_t *)surface;
    d = DotProduct(tr.or.viewOrigin, sface->plane.normal);

    if (shader->cullType == CT_FRONT_SIDED) {
        if (d < sface->plane.dist - 8) {
            return 1;
        }
    } else {
        if (d > sface->plane.dist + 8) {
            return 1;
        }
    }

    return 0;
}

static int R_DlightFace(srfSurfaceFace_t *face, int dlightBits)
{
    float d;
    int i;
    dlight_t *dl;

    for (i = 0; i < tr.refdef.num_dlights; i++) {
        if (!(dlightBits & (1 << i))) {
            continue;
        }
        dl = &tr.refdef.dlights[i];
        d = DotProduct(dl->origin, face->plane.normal) - face->plane.dist;
        if (d < -dl->radius || d > dl->radius) {
            dlightBits &= ~(1 << i);
        }
    }

    if (!dlightBits) {
        tr.pc.c_dlightSurfacesCulled++;
    }

    face->dlightBits = dlightBits;
    return dlightBits;
}

static int R_DlightGrid(srfGridMesh_t *grid, int dlightBits)
{
    int i;
    dlight_t *dl;

    for (i = 0; i < tr.refdef.num_dlights; i++) {
        if (!(dlightBits & (1 << i))) {
            continue;
        }
        dl = &tr.refdef.dlights[i];
        if (dl->origin[0] - dl->radius > grid->meshBounds[1][0]
            || dl->origin[0] + dl->radius < grid->meshBounds[0][0]
            || dl->origin[1] - dl->radius > grid->meshBounds[1][1]
            || dl->origin[1] + dl->radius < grid->meshBounds[0][1]
            || dl->origin[2] - dl->radius > grid->meshBounds[1][2]
            || dl->origin[2] + dl->radius < grid->meshBounds[0][2]) {
            dlightBits &= ~(1 << i);
        }
    }

    if (!dlightBits) {
        tr.pc.c_dlightSurfacesCulled++;
    }

    grid->dlightBits = dlightBits;
    return dlightBits;
}

static int R_DlightTrisurf(srfTriangles_t *surf, int dlightBits)
{
    surf->dlightBits = dlightBits;
    return dlightBits;
}

static int R_DlightSurface(msurface_t *surf, int dlightBits)
{
    if (*surf->data == SF_FACE) {
        dlightBits = R_DlightFace((srfSurfaceFace_t *)surf->data, dlightBits);
    } else if (*surf->data == SF_GRID) {
        dlightBits = R_DlightGrid((srfGridMesh_t *)surf->data, dlightBits);
    } else if (*surf->data == SF_TRIANGLES) {
        dlightBits = R_DlightTrisurf((srfTriangles_t *)surf->data, dlightBits);
    } else {
        dlightBits = 0;
    }

    if (dlightBits) {
        tr.pc.c_dlightSurfaces++;
    }

    return dlightBits;
}

static void R_AddWorldSurface(msurface_t *surf, int dlightBits)
{
    if (surf->viewCount == tr.viewCount) {
        return;
    }

    surf->viewCount = tr.viewCount;

    if (R_CullSurface(surf->data, surf->shader)) {
        return;
    }

    if (dlightBits) {
        dlightBits = R_DlightSurface(surf, dlightBits);
        dlightBits = (dlightBits != 0);
    }

    R_AddDrawSurf(surf->data, surf->shader, surf->fogIndex, dlightBits);
}

void R_AddBrushModelSurfaces(trRefEntity_t *ent)
{
    bmodel_t *bmodel;
    int clip;
    model_t *pModel;
    int i;

    pModel = R_GetModelByHandle(ent->e.hModel);

    bmodel = pModel->bmodel;

    clip = R_CullLocalBox(bmodel->bounds);
    if (clip == CULL_OUT) {
        return;
    }

    R_DlightBmodel(bmodel);

    for (i = 0; i < bmodel->numSurfaces; i++) {
        R_AddWorldSurface(bmodel->firstSurface + i, tr.currentEntity->needDlights);
    }
}

static void R_RecursiveWorldNode(mnode_t *node, int planeBits, int dlightBits)
{
    do {
        int newDlights[2];

        if (node->visframe != tr.visCount) {
            return;
        }

        if (!r_nocull->integer) {
            int r;

            if (planeBits & 1) {
                r = BoxOnPlaneSide(node->mins, node->maxs, &tr.viewParms.frustum[0]);
                if (r == 2) {
                    return;
                }
                if (r == 1) {
                    planeBits &= ~1;
                }
            }

            if (planeBits & 2) {
                r = BoxOnPlaneSide(node->mins, node->maxs, &tr.viewParms.frustum[1]);
                if (r == 2) {
                    return;
                }
                if (r == 1) {
                    planeBits &= ~2;
                }
            }

            if (planeBits & 4) {
                r = BoxOnPlaneSide(node->mins, node->maxs, &tr.viewParms.frustum[2]);
                if (r == 2) {
                    return;
                }
                if (r == 1) {
                    planeBits &= ~4;
                }
            }

            if (planeBits & 8) {
                r = BoxOnPlaneSide(node->mins, node->maxs, &tr.viewParms.frustum[3]);
                if (r == 2) {
                    return;
                }
                if (r == 1) {
                    planeBits &= ~8;
                }
            }
        }

        if (node->contents != -1) {
            break;
        }

        newDlights[0] = 0;
        newDlights[1] = 0;
        if (dlightBits) {
            int i;

            for (i = 0; i < tr.refdef.num_dlights; i++) {
                dlight_t *dl;
                float dist;

                if (dlightBits & (1 << i)) {
                    dl = &tr.refdef.dlights[i];
                    dist = DotProduct(dl->origin, node->plane->normal) - node->plane->dist;

                    if (dist > -dl->radius) {
                        newDlights[0] |= (1 << i);
                    }
                    if (dist < dl->radius) {
                        newDlights[1] |= (1 << i);
                    }
                }
            }
        }

        R_RecursiveWorldNode(node->children[0], planeBits, newDlights[0]);

        node = node->children[1];
        dlightBits = newDlights[1];
    } while (1);

    {
        int c;
        msurface_t *surf, **mark;

        tr.pc.c_leafs++;

        if (node->mins[0] < tr.viewParms.visBounds[0][0]) {
            tr.viewParms.visBounds[0][0] = node->mins[0];
        }
        if (node->mins[1] < tr.viewParms.visBounds[0][1]) {
            tr.viewParms.visBounds[0][1] = node->mins[1];
        }
        if (node->mins[2] < tr.viewParms.visBounds[0][2]) {
            tr.viewParms.visBounds[0][2] = node->mins[2];
        }

        if (node->maxs[0] > tr.viewParms.visBounds[1][0]) {
            tr.viewParms.visBounds[1][0] = node->maxs[0];
        }
        if (node->maxs[1] > tr.viewParms.visBounds[1][1]) {
            tr.viewParms.visBounds[1][1] = node->maxs[1];
        }
        if (node->maxs[2] > tr.viewParms.visBounds[1][2]) {
            tr.viewParms.visBounds[1][2] = node->maxs[2];
        }

        mark = node->firstmarksurface;
        c = node->nummarksurfaces;
        while (c--) {
            surf = *mark;
            R_AddWorldSurface(surf, dlightBits);
            mark++;
        }
    }
}

static mnode_t *R_PointInLeaf(const vec3_t p)
{
    mnode_t *node;
    float d;
    cplane_t *plane;

    if (!tr.world) {
        Com_Error(ERR_DROP, "R_PointInLeaf: bad model");
    }

    node = tr.world->nodes;
    while (1) {
        if (node->contents != -1) {
            break;
        }
        plane = node->plane;
        d = DotProduct(p, plane->normal) - plane->dist;
        if (d > 0) {
            node = node->children[0];
        } else {
            node = node->children[1];
        }
    }

    return node;
}

static const byte *R_ClusterPVS(int cluster)
{
    if (!tr.world || !tr.world->vis || cluster < 0 || cluster >= tr.world->numClusters) {
        return tr.world->novis;
    }

    return tr.world->vis + cluster * tr.world->clusterBytes;
}

static void R_MarkLeaves(void)
{
    const byte *vis;
    mnode_t *leaf, *parent;
    int i;
    int cluster;

    if (r_lockpvs->integer) {
        return;
    }

    leaf = R_PointInLeaf(tr.viewParms.pvsOrigin);
    cluster = leaf->cluster;

    if (tr.viewCluster == cluster && !tr.refdef.areamaskModified
        && !r_showcluster->modified) {
        return;
    }

    if (r_showcluster->modified || r_showcluster->integer) {
        r_showcluster->modified = 0;
        if (r_showcluster->integer) {
            Com_DPrintf("cluster:%i  area:%i\n", cluster, leaf->area);
        }
    }

    tr.visCount++;
    tr.viewCluster = cluster;

    if (r_novis->integer || tr.viewCluster == -1) {
        for (i = 0; i < tr.world->numnodes; i++) {
            if (tr.world->nodes[i].contents != CONTENTS_SOLID) {
                tr.world->nodes[i].visframe = tr.visCount;
            }
        }
        return;
    }

    vis = R_ClusterPVS(tr.viewCluster);

    for (i = 0, leaf = tr.world->nodes; i < tr.world->numnodes; i++, leaf++) {
        cluster = leaf->cluster;
        if (cluster < 0 || cluster >= tr.world->numClusters) {
            continue;
        }

        if (!(vis[cluster >> 3] & (1 << (cluster & 7)))) {
            continue;
        }

        if ((tr.refdef.areamask[leaf->area >> 3] & (1 << (leaf->area & 7)))) {
            continue;
        }

        parent = leaf;
        do {
            if (parent->visframe == tr.visCount)
                break;
            parent->visframe = tr.visCount;
            parent = parent->parent;
        } while (parent);
    }
}

void R_AddWorldSurfaces(void)
{
    if (!r_drawworld->integer) {
        return;
    }

    if (tr.refdef.rdflags & RDF_NOWORLDMODEL) {
        return;
    }

    tr.currentEntityNum = ENTITYNUM_WORLD;
    tr.shiftedEntityNum = tr.currentEntityNum << QSORT_ENTITYNUM_SHIFT;

    R_MarkLeaves();

    ClearBounds(tr.viewParms.visBounds[0], tr.viewParms.visBounds[1]);

    if (tr.refdef.num_dlights > 32) {
        tr.refdef.num_dlights = 32;
    }

    R_RecursiveWorldNode(tr.world->nodes, 15, (1 << tr.refdef.num_dlights) - 1);
}
