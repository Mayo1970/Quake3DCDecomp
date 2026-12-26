/* be_aas_sample.c. VectorMA needs its scale in a block local to match, as in be_aas_move.c. */
typedef float vec3_t[3];
typedef struct aas_link_s {
    int entnum;
    int areanum;
    struct aas_link_s *next_ent, *prev_ent;
    struct aas_link_s *next_area, *prev_area;
} aas_link_t;
typedef struct { vec3_t normal; float dist; int type; } aas_plane_t;
typedef struct { int planenum; int children[2]; } aas_node_t;
typedef struct { int v[2]; } aas_edge_t;
typedef struct { int planenum; int faceflags; int numedges; int firstedge; int frontarea; int backarea; } aas_face_t;
typedef struct { int areanum; int numfaces; int firstface; vec3_t mins, maxs, center; } aas_area_t;
typedef struct { int contents; int areaflags; int presencetype; int cluster; int clusterareanum; int numreachableareas; int firstreachablearea; } aas_areasettings_t;
typedef struct {
    int loaded;
    int initialized;
    char unknown0[0xa8 - 8];
    vec3_t *vertexes;
    int numplanes;
    aas_plane_t *planes;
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
    char unknown2[0xf0 - 0xe4];
    aas_node_t *nodes;
    char unknown3[0x114 - 0xf4];
    aas_link_t *linkheap;
    int linkheapsize;
    aas_link_t *freelinks;
    aas_link_t **arealinkedentities;
} aas_world_t;

typedef struct {
    int startsolid;
    float fraction;
    vec3_t endpos;
    int ent;
    int lastarea;
    int area;
    int planenum;
} aas_trace_t;
typedef struct {
    vec3_t normal;
    float dist;
    unsigned char type;
    unsigned char signbits;
    unsigned char pad[2];
} cplane_t;
typedef struct {
    char name[16];
    int flags;
    int value;
} bsp_surface_t;
typedef struct {
    int allsolid;
    int startsolid;
    float fraction;
    vec3_t endpos;
    cplane_t plane;
    float exp_dist;
    int sidenum;
    bsp_surface_t surface;
    int contents;
    int ent;
} bsp_trace_t;

extern aas_world_t aasworld;
void *memset(void *s, int c, unsigned long n);
int AAS_EntityCollision(int entnum, vec3_t start, vec3_t boxmins, vec3_t boxmaxs, vec3_t end, int contentmask, bsp_trace_t *trace);
void BotImport_Print(int type, char *fmt, ...);
void FreeMemory(void *ptr);
void *GetHunkMemory(unsigned long size);
void *GetClearedHunkMemory(unsigned long size);
int AAS_PointAreaNum(vec3_t point);

extern int abs(int n);
void CrossProduct(const vec3_t v1, const vec3_t v2, vec3_t cross);
float VectorLength(const vec3_t v);
float VectorNormalize(vec3_t v);
#define VectorSubtract(a,b,c) ((c)[0]=(a)[0]-(b)[0],(c)[1]=(a)[1]-(b)[1],(c)[2]=(a)[2]-(b)[2])
#define VectorMA(v,s,b,o) { float scale = (s); (o)[0]=(v)[0]+(b)[0]*scale;(o)[1]=(v)[1]+(b)[1]*scale;(o)[2]=(v)[2]+(b)[2]*scale; }
typedef struct { vec3_t start; vec3_t end; int planenum; int nodenum; } aas_tracestack_t;
#define BBOX_NORMAL_EPSILON 0.001
#define CONTENTS_SOLID 1
#define CONTENTS_PLAYERCLIP 0x10000
#define VectorInverse(v) ((v)[0] = -(v)[0], (v)[1] = -(v)[1], (v)[2] = -(v)[2])
#define VectorCopy(a,b) ((b)[0]=(a)[0],(b)[1]=(a)[1],(b)[2]=(a)[2])
#define DotProduct(x,y) ((x)[0]*(y)[0]+(x)[1]*(y)[1]+(x)[2]*(y)[2])

void AAS_PresenceTypeBoundingBox(int presencetype, vec3_t mins, vec3_t maxs)
{
    int index;
    vec3_t boxmins[3] = {{0, 0, 0}, {-15, -15, -24}, {-15, -15, -24}};
    vec3_t boxmaxs[3] = {{0, 0, 0}, {15, 15, 32}, {15, 15, 8}};

    if (presencetype == 2)
        index = 1;
    else if (presencetype == 4)
        index = 2;
    else {
        BotImport_Print(4, "AAS_PresenceTypeBoundingBox: unknown presence type\n");
        index = 2;
    }
    VectorCopy(boxmins[index], mins);
    VectorCopy(boxmaxs[index], maxs);
}

void AAS_InitAASLinkHeap(void)
{
    int i, max_aaslinks;

    max_aaslinks = aasworld.linkheapsize;
    if (!aasworld.linkheap) {
        max_aaslinks = 4096;
        if (max_aaslinks < 0)
            max_aaslinks = 0;
        aasworld.linkheapsize = max_aaslinks;
        aasworld.linkheap = (aas_link_t *)GetHunkMemory(max_aaslinks * sizeof(aas_link_t));
    }
    aasworld.linkheap[0].prev_ent = 0;
    aasworld.linkheap[0].next_ent = &aasworld.linkheap[1];
    for (i = 1; i < max_aaslinks - 1; i++) {
        aasworld.linkheap[i].prev_ent = &aasworld.linkheap[i - 1];
        aasworld.linkheap[i].next_ent = &aasworld.linkheap[i + 1];
    }
    aasworld.linkheap[max_aaslinks - 1].prev_ent = &aasworld.linkheap[max_aaslinks - 2];
    aasworld.linkheap[max_aaslinks - 1].next_ent = 0;
    aasworld.freelinks = &aasworld.linkheap[0];
}

void AAS_FreeAASLinkHeap(void)
{
    if (aasworld.linkheap)
        FreeMemory(aasworld.linkheap);
    aasworld.linkheap = 0;
    aasworld.linkheapsize = 0;
}

aas_link_t *AAS_AllocAASLink(void)
{
    aas_link_t *link;

    link = aasworld.freelinks;
    if (!link) {
        BotImport_Print(4, "empty aas link heap\n");
        return 0;
    }
    if (aasworld.freelinks)
        aasworld.freelinks = aasworld.freelinks->next_ent;
    if (aasworld.freelinks)
        aasworld.freelinks->prev_ent = 0;
    return link;
}

void AAS_DeAllocAASLink(aas_link_t *link)
{
    if (aasworld.freelinks)
        aasworld.freelinks->prev_ent = link;
    link->prev_ent = 0;
    link->next_ent = aasworld.freelinks;
    link->prev_area = 0;
    link->next_area = 0;
    aasworld.freelinks = link;
}

void AAS_InitAASLinkedEntities(void)
{
    if (!aasworld.loaded)
        return;
    if (aasworld.arealinkedentities)
        FreeMemory(aasworld.arealinkedentities);
    aasworld.arealinkedentities = (aas_link_t **)GetClearedHunkMemory(aasworld.numareas * sizeof(aas_link_t *));
}

void AAS_FreeAASLinkedEntities(void)
{
    if (aasworld.arealinkedentities)
        FreeMemory(aasworld.arealinkedentities);
    aasworld.arealinkedentities = 0;
}

int AAS_PointAreaNum(vec3_t point)
{
    int nodenum;
    float dist;
    aas_node_t *node;
    aas_plane_t *plane;

    if (!aasworld.loaded) {
        BotImport_Print(3, "AAS_PointAreaNum: aas not loaded\n");
        return 0;
    }
    nodenum = 1;
    while (nodenum > 0) {
        node = &aasworld.nodes[nodenum];
        plane = &aasworld.planes[node->planenum];
        dist = DotProduct(point, plane->normal) - plane->dist;
        if (dist > 0)
            nodenum = node->children[0];
        else
            nodenum = node->children[1];
    }
    if (!nodenum)
        return 0;
    return -nodenum;
}

int AAS_AreaCluster(int areanum)
{
    if (areanum <= 0 || areanum >= aasworld.numareas) {
        BotImport_Print(3, "AAS_AreaCluster: invalid area number\n");
        return 0;
    }
    return aasworld.areasettings[areanum].cluster;
}

int AAS_AreaPresenceType(int areanum)
{
    if (!aasworld.loaded)
        return 0;
    if (areanum <= 0 || areanum >= aasworld.numareas) {
        BotImport_Print(3, "AAS_AreaPresenceType: invalid area number\n");
        return 0;
    }
    return aasworld.areasettings[areanum].presencetype;
}

int AAS_PointPresenceType(vec3_t point)
{
    int areanum;

    if (!aasworld.loaded)
        return 0;
    areanum = AAS_PointAreaNum(point);
    if (!areanum)
        return 1;
    return aasworld.areasettings[areanum].presencetype;
}

float AAS_BoxOriginDistanceFromPlane(vec3_t normal, vec3_t mins, vec3_t maxs, int side)
{
    vec3_t v1, v2;
    int i;

    if (side) {
        for (i = 0; i < 3; i++) {
            if (normal[i] > BBOX_NORMAL_EPSILON) v1[i] = maxs[i];
            else if (normal[i] < -BBOX_NORMAL_EPSILON) v1[i] = mins[i];
            else v1[i] = 0;
        }
    } else {
        for (i = 0; i < 3; i++) {
            if (normal[i] > BBOX_NORMAL_EPSILON) v1[i] = mins[i];
            else if (normal[i] < -BBOX_NORMAL_EPSILON) v1[i] = maxs[i];
            else v1[i] = 0;
        }
    }
    VectorCopy(normal, v2);
    VectorInverse(v2);
    return DotProduct(v1, v2);
}

int AAS_AreaEntityCollision(int areanum, vec3_t start, vec3_t end,
                            int presencetype, int passent, aas_trace_t *trace)
{
    int collision;
    vec3_t boxmins, boxmaxs;
    aas_link_t *link;
    bsp_trace_t bsptrace;

    AAS_PresenceTypeBoundingBox(presencetype, boxmins, boxmaxs);

    memset(&bsptrace, 0, sizeof(bsp_trace_t));
    bsptrace.fraction = 1;
    collision = 0;
    for (link = aasworld.arealinkedentities[areanum]; link; link = link->next_ent) {
        if (link->entnum == passent) continue;
        if (AAS_EntityCollision(link->entnum, start, boxmins, boxmaxs, end,
                                CONTENTS_SOLID | CONTENTS_PLAYERCLIP, &bsptrace)) {
            collision = 1;
        }
    }
    if (collision) {
        trace->startsolid = bsptrace.startsolid;
        trace->ent = bsptrace.ent;
        VectorCopy(bsptrace.endpos, trace->endpos);
        trace->area = 0;
        trace->planenum = 0;
        return 1;
    }
    return 0;
}

aas_trace_t AAS_TraceClientBBox(vec3_t start, vec3_t end, int presencetype, int passent)
{
    int side, nodenum, tmpplanenum;
    float front, back, frac;
    vec3_t cur_start, cur_end, cur_mid, v1, v2;
    aas_tracestack_t tracestack[64];
    aas_tracestack_t *tstack_p;
    aas_node_t *aasnode;
    aas_plane_t *plane;
    aas_trace_t trace;

    memset(&trace, 0, sizeof(aas_trace_t));
    if (!aasworld.loaded)
        return trace;
    tstack_p = tracestack;
    VectorCopy(start, tstack_p->start);
    VectorCopy(end, tstack_p->end);
    tstack_p->planenum = 0;
    tstack_p->nodenum = 1;
    tstack_p++;
    while (1) {
        tstack_p--;
        if (tstack_p < tracestack) {
            tstack_p++;
            trace.startsolid = 0;
            trace.fraction = 1.0;
            VectorCopy(end, trace.endpos);
            trace.ent = 0;
            trace.area = 0;
            trace.planenum = 0;
            return trace;
        }
        nodenum = tstack_p->nodenum;
        if (nodenum < 0) {
            if (!(aasworld.areasettings[-nodenum].presencetype & presencetype)) {
                if (tstack_p->start[0] == start[0] && tstack_p->start[1] == start[1] &&
                    tstack_p->start[2] == start[2]) {
                    trace.startsolid = 1;
                    trace.fraction = 0.0;

                } else {
                    trace.startsolid = 0;
                    VectorSubtract(end, start, v1);
                    VectorSubtract(tstack_p->start, start, v2);
                    trace.fraction = VectorLength(v2) / VectorNormalize(v1);
                    VectorMA(tstack_p->start, -0.125f, v1, tstack_p->start);
                }
                VectorCopy(tstack_p->start, trace.endpos);
                trace.ent = 0;
                trace.area = -nodenum;
                trace.planenum = tstack_p->planenum;
                plane = &aasworld.planes[trace.planenum];
                if (DotProduct(v1, plane->normal) > 0)
                    trace.planenum ^= 1;
                return trace;
            } else {
                if (passent >= 0) {
                    if (AAS_AreaEntityCollision(-nodenum, tstack_p->start, tstack_p->end, presencetype, passent,
                                                &trace)) {
                        if (!trace.startsolid) {
                            VectorSubtract(end, start, v1);
                            VectorSubtract(trace.endpos, start, v2);
                            trace.fraction = VectorLength(v2) / VectorLength(v1);
                        }
                        return trace;
                    }
                }
            }
            trace.lastarea = -nodenum;
            continue;
        }
        if (!nodenum) {
            if (tstack_p->start[0] == start[0] && tstack_p->start[1] == start[1] &&
                tstack_p->start[2] == start[2]) {
                trace.startsolid = 1;
                trace.fraction = 0.0;
            } else {
                trace.startsolid = 0;
                VectorSubtract(end, start, v1);
                VectorSubtract(tstack_p->start, start, v2);
                trace.fraction = VectorLength(v2) / VectorNormalize(v1);
                VectorMA(tstack_p->start, -0.125f, v1, tstack_p->start);
            }
            VectorCopy(tstack_p->start, trace.endpos);
            trace.ent = 0;
            trace.area = 0;
            trace.planenum = tstack_p->planenum;
            plane = &aasworld.planes[trace.planenum];
            if (DotProduct(v1, plane->normal) > 0)
                trace.planenum ^= 1;
            return trace;
        }
        aasnode = &aasworld.nodes[nodenum];
        VectorCopy(tstack_p->start, cur_start);
        VectorCopy(tstack_p->end, cur_end);
        plane = &aasworld.planes[aasnode->planenum];
        switch (plane->type) {
        default:
            front = DotProduct(cur_start, plane->normal) - plane->dist;
            back = DotProduct(cur_end, plane->normal) - plane->dist;
            break;
        }
        if (front < 0)
            frac = (front + 0.125f) / (front - back);
        else
            frac = (front - 0.125f) / (front - back);
        if (front >= 0 && back >= 0) {
            tstack_p->nodenum = aasnode->children[0];
            tstack_p++;
        } else if (front < 0 && back < 0) {
            tstack_p->nodenum = aasnode->children[1];
            tstack_p++;
        } else {
            tmpplanenum = tstack_p->planenum;
            if (frac < 0)
                frac = 0.001f;
            else if (frac > 1)
                frac = 0.999f;
            cur_mid[0] = cur_start[0] + (cur_end[0] - cur_start[0]) * frac;
            cur_mid[1] = cur_start[1] + (cur_end[1] - cur_start[1]) * frac;
            cur_mid[2] = cur_start[2] + (cur_end[2] - cur_start[2]) * frac;
            side = front < 0;
            VectorCopy(cur_mid, tstack_p->start);
            tstack_p->planenum = aasnode->planenum;
            tstack_p->nodenum = aasnode->children[!side];
            tstack_p++;
            VectorCopy(cur_start, tstack_p->start);
            VectorCopy(cur_mid, tstack_p->end);
            tstack_p->planenum = tmpplanenum;
            tstack_p->nodenum = aasnode->children[side];
            tstack_p++;
        }
    }
}

int AAS_TraceAreas(vec3_t start, vec3_t end, int *areas, vec3_t *points, int maxareas)
{
    int side, nodenum, tmpplanenum;
    int numareas;
    float front, back, frac;
    vec3_t cur_start, cur_end, cur_mid;
    aas_tracestack_t tracestack[64];
    aas_tracestack_t *tstack_p;
    aas_node_t *aasnode;
    aas_plane_t *plane;

    numareas = 0;
    areas[0] = 0;
    if (!aasworld.loaded)
        return numareas;
    tstack_p = tracestack;
    VectorCopy(start, tstack_p->start);
    VectorCopy(end, tstack_p->end);
    tstack_p->planenum = 0;
    tstack_p->nodenum = 1;
    tstack_p++;
    while (1) {
        tstack_p--;
        if (tstack_p < tracestack)
            return numareas;
        nodenum = tstack_p->nodenum;
        if (nodenum < 0) {
            areas[numareas] = -nodenum;
            if (points)
                VectorCopy(tstack_p->start, points[numareas]);
            numareas++;
            if (numareas >= maxareas)
                return numareas;
            continue;
        }
        if (!nodenum)
            continue;
        aasnode = &aasworld.nodes[nodenum];
        VectorCopy(tstack_p->start, cur_start);
        VectorCopy(tstack_p->end, cur_end);
        plane = &aasworld.planes[aasnode->planenum];
        switch (plane->type) {
        default:
            front = DotProduct(cur_start, plane->normal) - plane->dist;
            back = DotProduct(cur_end, plane->normal) - plane->dist;
            break;
        }
        if (front > 0 && back > 0) {
            tstack_p->nodenum = aasnode->children[0];
            tstack_p++;
        } else if (front <= 0 && back <= 0) {
            tstack_p->nodenum = aasnode->children[1];
            tstack_p++;
        } else {
            tmpplanenum = tstack_p->planenum;
            if (front < 0)
                frac = (front) / (front - back);
            else
                frac = (front) / (front - back);
            if (frac < 0)
                frac = 0;
            else if (frac > 1)
                frac = 1;
            cur_mid[0] = cur_start[0] + (cur_end[0] - cur_start[0]) * frac;
            cur_mid[1] = cur_start[1] + (cur_end[1] - cur_start[1]) * frac;
            cur_mid[2] = cur_start[2] + (cur_end[2] - cur_start[2]) * frac;
            side = front < 0;
            VectorCopy(cur_mid, tstack_p->start);
            tstack_p->planenum = aasnode->planenum;
            tstack_p->nodenum = aasnode->children[!side];
            tstack_p++;
            VectorCopy(cur_start, tstack_p->start);
            VectorCopy(cur_mid, tstack_p->end);
            tstack_p->planenum = tmpplanenum;
            tstack_p->nodenum = aasnode->children[side];
            tstack_p++;
        }
    }
}

#define VectorNegate(a,b) ((b)[0]=-(a)[0],(b)[1]=-(a)[1],(b)[2]=-(a)[2])
#define AAS_OrthogonalToVectors(v1, v2, res) \
    (res)[0] = ((v1)[1] * (v2)[2]) - ((v1)[2] * (v2)[1]); \
    (res)[1] = ((v1)[2] * (v2)[0]) - ((v1)[0] * (v2)[2]); \
    (res)[2] = ((v1)[0] * (v2)[1]) - ((v1)[1] * (v2)[0])

int AAS_InsideFace(aas_face_t *face, vec3_t pnormal, vec3_t point, float epsilon)
{
    int i, firstvertex, edgenum;
    vec3_t v0;
    vec3_t edgevec, pointvec, sepnormal;
    aas_edge_t *edge;

    if (!aasworld.loaded)
        return 0;
    for (i = 0; i < face->numedges; i++) {
        edgenum = aasworld.edgeindex[face->firstedge + i];
        edge = &aasworld.edges[abs(edgenum)];
        firstvertex = edgenum < 0;
        VectorCopy(aasworld.vertexes[edge->v[firstvertex]], v0);
        VectorSubtract(aasworld.vertexes[edge->v[!firstvertex]], v0, edgevec);
        VectorSubtract(point, v0, pointvec);
        AAS_OrthogonalToVectors(edgevec, pnormal, sepnormal);
        if (DotProduct(pointvec, sepnormal) < -epsilon)
            return 0;
    }
    return 1;
}

int AAS_PointInsideFace(int facenum, vec3_t point, float epsilon)
{
    int i, firstvertex, edgenum;
    float *v1, *v2;
    vec3_t edgevec, pointvec, sepnormal;
    aas_edge_t *edge;
    aas_plane_t *plane;
    aas_face_t *face;

    if (!aasworld.loaded)
        return 0;
    face = &aasworld.faces[facenum];
    plane = &aasworld.planes[face->planenum];
    for (i = 0; i < face->numedges; i++) {
        edgenum = aasworld.edgeindex[face->firstedge + i];
        edge = &aasworld.edges[abs(edgenum)];
        firstvertex = edgenum < 0;
        v1 = aasworld.vertexes[edge->v[firstvertex]];
        v2 = aasworld.vertexes[edge->v[!firstvertex]];
        VectorSubtract(v2, v1, edgevec);
        VectorSubtract(point, v1, pointvec);
        CrossProduct(edgevec, plane->normal, sepnormal);
        if (DotProduct(pointvec, sepnormal) < -epsilon)
            return 0;
    }
    return 1;
}

aas_face_t *AAS_AreaGroundFace(int areanum, vec3_t point)
{
    int i, facenum;
    vec3_t up = {0, 0, 1};
    vec3_t normal;
    aas_area_t *area;
    aas_face_t *face;

    if (!aasworld.loaded)
        return 0;
    area = &aasworld.areas[areanum];
    for (i = 0; i < area->numfaces; i++) {
        facenum = aasworld.faceindex[area->firstface + i];
        face = &aasworld.faces[abs(facenum)];
        if (face->faceflags & 4) {
            if (aasworld.planes[face->planenum].normal[2] < 0)
                VectorNegate(up, normal);
            else
                VectorCopy(up, normal);
            if (AAS_InsideFace(face, normal, point, 0.01f))
                return face;
        }
    }
    return 0;
}

void AAS_FacePlane(int facenum, vec3_t normal, float *dist)
{
    aas_plane_t *plane;

    plane = &aasworld.planes[aasworld.faces[facenum].planenum];
    VectorCopy(plane->normal, normal);
    *dist = plane->dist;
}

aas_face_t *AAS_TraceEndFace(aas_trace_t *trace)
{
    int i, facenum;
    aas_area_t *area;
    aas_face_t *face;

    if (!aasworld.loaded)
        return 0;
    if (trace->startsolid)
        return 0;
    area = &aasworld.areas[trace->lastarea];
    for (i = 0; i < area->numfaces; i++) {
        facenum = aasworld.faceindex[area->firstface + i];
        face = &aasworld.faces[abs(facenum)];
        if ((face->planenum & ~1) == (trace->planenum & ~1)) {
            if (AAS_InsideFace(face, aasworld.planes[face->planenum].normal, trace->endpos, 0.01f))
                return face;
        }
    }
    return 0;
}

int AAS_BoxOnPlaneSide2(vec3_t absmins, vec3_t absmaxs, aas_plane_t *p)
{
    int i, sides;
    float dist1, dist2;
    vec3_t corners[2];

    for (i = 0; i < 3; i++) {
        if (p->normal[i] < 0) {
            corners[0][i] = absmins[i];
            corners[1][i] = absmaxs[i];
        } else {
            corners[1][i] = absmins[i];
            corners[0][i] = absmaxs[i];
        }
    }
    dist1 = DotProduct(p->normal, corners[0]) - p->dist;
    dist2 = DotProduct(p->normal, corners[1]) - p->dist;
    sides = 0;
    if (dist1 >= 0)
        sides = 1;
    if (dist2 < 0)
        sides |= 2;
    return sides;
}

void AAS_UnlinkFromAreas(aas_link_t *areas)
{
    aas_link_t *link, *nextlink;

    for (link = areas; link; link = nextlink) {
        nextlink = link->next_area;
        if (link->prev_ent)
            link->prev_ent->next_ent = link->next_ent;
        else
            aasworld.arealinkedentities[link->areanum] = link->next_ent;
        if (link->next_ent)
            link->next_ent->prev_ent = link->prev_ent;
        AAS_DeAllocAASLink(link);
    }
}

typedef struct { int nodenum; } aas_linkstack_t;

aas_link_t *AAS_AASLinkEntity(vec3_t absmins, vec3_t absmaxs, int entnum)
{
    int side, nodenum;
    aas_linkstack_t linkstack[64];
    aas_linkstack_t *lstack_p;
    aas_node_t *aasnode;
    aas_plane_t *plane;
    aas_link_t *link, *areas;

    if (!aasworld.loaded) {
        BotImport_Print(3, "AAS_LinkEntity: aas not loaded\n");
        return 0;
    }
    areas = 0;
    lstack_p = linkstack;
    lstack_p->nodenum = 1;
    lstack_p++;
    while (1) {
        lstack_p--;
        if (lstack_p < linkstack)
            break;
        nodenum = lstack_p->nodenum;
        if (nodenum < 0) {
            for (link = aasworld.arealinkedentities[-nodenum]; link; link = link->next_ent) {
                if (link->entnum == entnum)
                    break;
            }
            if (link)
                continue;
            link = AAS_AllocAASLink();
            if (!link)
                return areas;
            link->entnum = entnum;
            link->areanum = -nodenum;
            link->prev_area = 0;
            link->next_area = areas;
            if (areas)
                areas->prev_area = link;
            areas = link;
            link->prev_ent = 0;
            link->next_ent = aasworld.arealinkedentities[-nodenum];
            if (aasworld.arealinkedentities[-nodenum])
                aasworld.arealinkedentities[-nodenum]->prev_ent = link;
            aasworld.arealinkedentities[-nodenum] = link;
            continue;
        }
        if (!nodenum)
            continue;
        aasnode = &aasworld.nodes[nodenum];
        plane = &aasworld.planes[aasnode->planenum];
        side = AAS_BoxOnPlaneSide2(absmins, absmaxs, plane);
        if (side & 1) {
            lstack_p->nodenum = aasnode->children[0];
            lstack_p++;
        }
        if (side & 2) {
            lstack_p->nodenum = aasnode->children[1];
            lstack_p++;
        }
    }
    return areas;
}

aas_link_t *AAS_LinkEntityClientBBox(vec3_t absmins, vec3_t absmaxs, int entnum, int presencetype)
{
    vec3_t mins, maxs;
    vec3_t newabsmins, newabsmaxs;

    AAS_PresenceTypeBoundingBox(presencetype, mins, maxs);
    VectorSubtract(absmins, maxs, newabsmins);
    VectorSubtract(absmaxs, mins, newabsmaxs);
    return AAS_AASLinkEntity(newabsmins, newabsmaxs, entnum);
}

aas_plane_t *AAS_PlaneFromNum(int planenum)
{
    if (!aasworld.loaded)
        return 0;
    return &aasworld.planes[planenum];
}
