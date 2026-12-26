/* be_aas_reach.c. The DC build keeps the runtime queries but not the code that calculates reachability, which
   is precomputed. */
typedef float vec3_t[3];
typedef struct { int contents; int areaflags; int presencetype; int cluster; int clusterareanum; int numreachableareas; int firstreachablearea; } aas_areasettings_t;
typedef struct { int areanum; int numfaces; int firstface; vec3_t mins; vec3_t maxs; vec3_t center; } aas_area_t;
typedef struct { int planenum; int faceflags; int numedges; int firstedge; int frontarea; int backarea; } aas_face_t;
typedef struct { int v[2]; } aas_edge_t;
typedef struct { int startsolid; float fraction; vec3_t endpos; int ent; int lastarea; int area; int planenum; } aas_trace_t;
typedef struct aas_link_s {
    int entnum;
    int areanum;
    struct aas_link_s *next_ent, *prev_ent;
    struct aas_link_s *next_area, *prev_area;
} aas_link_t;
typedef struct {
    int loaded;
    int initialized;
    char unknown0[0xa4 - 8];
    int numvertexes;
    vec3_t *vertexes;
    int numplanes;
    void *planes;
    int numedges;
    aas_edge_t *edges;
    int edgeindexsize;
    int *edgeindex;
    int numfaces;
    aas_face_t *faces;
    int faceindexsize;
    int *faceindex;
    int numareas;
    aas_area_t *areas;
    int numareasettings;
    aas_areasettings_t *areasettings;
    int reachabilitysize;
    void *reachability;
    int numnodes;
    void *nodes;
    int numportals;
    void *portals;
    int portalindexsize;
    int *portalindex;
    int numclusters;
    void *clusters;
    int numreachabilityareas;
} aas_world_t;

#define PRT_ERROR 3
#define PRESENCE_NORMAL 2
#define PRESENCE_CROUCH 4
#define AREA_GROUNDED 1
#define AREA_LIQUID 4
#define FACE_GROUND 4
#define AREACONTENTS_JUMPPAD 128
#define AREACONTENTS_DONOTENTER 256
#define VectorCopy(a,b) ((b)[0]=(a)[0],(b)[1]=(a)[1],(b)[2]=(a)[2])
#define VectorAdd(a,b,c) ((c)[0]=(a)[0]+(b)[0],(c)[1]=(a)[1]+(b)[1],(c)[2]=(a)[2]+(b)[2])
#define VectorSubtract(a,b,c) ((c)[0]=(a)[0]-(b)[0],(c)[1]=(a)[1]-(b)[1],(c)[2]=(a)[2]-(b)[2])

extern aas_world_t aasworld;
void BotImport_Print(int type, char *fmt, ...);
void AAS_Error(char *fmt, ...);
int AAS_PointAreaNum(vec3_t point);
aas_trace_t AAS_TraceClientBBox(vec3_t start, vec3_t end, int presencetype, int passent);
aas_link_t *AAS_AASLinkEntity(vec3_t absmins, vec3_t absmaxs, int entnum);
void AAS_UnlinkFromAreas(aas_link_t *areas);
int abs(int j);
void CrossProduct(const vec3_t v1, const vec3_t v2, vec3_t cross);
float VectorLength(const vec3_t v);
int AAS_AreaSwim(int areanum);
int AAS_AreaGrounded(int areanum);
#pragma inline(AAS_AreaGrounded)

int AAS_BestReachableLinkArea(aas_link_t *areas)
{
    aas_link_t *link;

    for (link = areas; link; link = link->next_area) {
        if (AAS_AreaGrounded(link->areanum) || AAS_AreaSwim(link->areanum)) {
            return link->areanum;
        }
    }
    for (link = areas; link; link = link->next_area) {
        if (link->areanum) return link->areanum;
    }
    return 0;
}

int AAS_BestReachableArea(vec3_t origin, vec3_t mins, vec3_t maxs, vec3_t goalorigin)
{
    int areanum, i, j, k, l;
    aas_link_t *areas;
    vec3_t absmins, absmaxs;
    vec3_t start, end;
    aas_trace_t trace;

    if (!aasworld.loaded) {
        BotImport_Print(PRT_ERROR, "AAS_BestReachableArea: aas not loaded\n");
        return 0;
    }
    VectorCopy(origin, start);
    areanum = AAS_PointAreaNum(start);
    for (i = 0; i < 5 && !areanum; i++) {
        for (j = 0; j < 5 && !areanum; j++) {
            for (k = -1; k <= 1 && !areanum; k++) {
                for (l = -1; l <= 1 && !areanum; l++) {
                    VectorCopy(origin, start);
                    start[0] += (float)j * 4 * k;
                    start[1] += (float)j * 4 * l;
                    start[2] += (float)i * 4;
                    areanum = AAS_PointAreaNum(start);
                }
            }
        }
    }
    if (areanum) {
        VectorCopy(start, end);
        start[2] += 0.25;
        end[2] -= 50;
        trace = AAS_TraceClientBBox(start, end, PRESENCE_CROUCH, -1);
        if (!trace.startsolid) {
            areanum = AAS_PointAreaNum(trace.endpos);
            VectorCopy(trace.endpos, goalorigin);
            if (areanum) return areanum;
        } else {
            VectorCopy(start, goalorigin);
            return areanum;
        }
    }
    VectorCopy(origin, goalorigin);
    VectorAdd(origin, mins, absmins);
    VectorAdd(origin, maxs, absmaxs);
    areas = AAS_AASLinkEntity(absmins, absmaxs, -1);
    areanum = AAS_BestReachableLinkArea(areas);
    AAS_UnlinkFromAreas(areas);
    return areanum;
}

float AAS_FaceArea(aas_face_t *face)
{
    int i, edgenum, side;
    float total;
    float *v;
    vec3_t d1, d2, cross;
    aas_edge_t *edge;

    edgenum = aasworld.edgeindex[face->firstedge];
    side = edgenum < 0;
    edge = &aasworld.edges[abs(edgenum)];
    v = aasworld.vertexes[edge->v[side]];
    total = 0;
    for (i = 1; i < face->numedges - 1; i++) {
        edgenum = aasworld.edgeindex[face->firstedge + i];
        side = edgenum < 0;
        edge = &aasworld.edges[abs(edgenum)];
        VectorSubtract(aasworld.vertexes[edge->v[side]], v, d1);
        VectorSubtract(aasworld.vertexes[edge->v[!side]], v, d2);
        CrossProduct(d1, d2, cross);
        total += 0.5 * VectorLength(cross);
    }
    return total;
}

float AAS_AreaGroundFaceArea(int areanum)
{
    int i;
    float total;
    aas_area_t *area;
    aas_face_t *face;

    total = 0;
    area = &aasworld.areas[areanum];
    for (i = 0; i < area->numfaces; i++) {
        face = &aasworld.faces[abs(aasworld.faceindex[area->firstface + i])];
        if (!(face->faceflags & FACE_GROUND)) continue;
        total += AAS_FaceArea(face);
    }
    return total;
}

int AAS_AreaGrounded(int areanum)
{
    return aasworld.areasettings[areanum].areaflags & AREA_GROUNDED;
}

int AAS_AreaCrouch(int areanum)
{
    if (!(aasworld.areasettings[areanum].presencetype & PRESENCE_NORMAL)) return 1;
    else return 0;
}

int AAS_AreaSwim(int areanum)
{
    if (aasworld.areasettings[areanum].areaflags & AREA_LIQUID) return 1;
    else return 0;
}

int AAS_AreaJumpPad(int areanum)
{
    return aasworld.areasettings[areanum].contents & AREACONTENTS_JUMPPAD;
}

int AAS_AreaDoNotEnter(int areanum)
{
    return aasworld.areasettings[areanum].contents & AREACONTENTS_DONOTENTER;
}

int AAS_AreaReachability(int areanum)
{
    if (areanum < 0 || areanum >= aasworld.numareas) {
        AAS_Error("AAS_AreaReachability: areanum %d out of range", areanum);
        return 0;
    }
    return aasworld.areasettings[areanum].numreachableareas;
}

void AAS_InitReachability(void)
{
    if (!aasworld.loaded) return;
    if (aasworld.reachabilitysize) {
        aasworld.numreachabilityareas = aasworld.numareas + 2;
        return;
    }
}
