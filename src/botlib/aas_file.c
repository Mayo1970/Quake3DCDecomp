/* be_aas_file.c: the DC build reads the whole AAS file into one buffer and points aasworld's arrays into it. */
typedef float vec3_t[3];
typedef struct { int presencetype; int flags; vec3_t mins, maxs; } aas_bbox_t;
typedef vec3_t aas_vertex_t;
typedef struct { vec3_t normal; float dist; int type; } aas_plane_t;
typedef struct { int v[2]; } aas_edge_t;
typedef int aas_edgeindex_t;
typedef struct { int planenum; int faceflags; int numedges; int firstedge; int frontarea; int backarea; } aas_face_t;
typedef int aas_faceindex_t;
typedef struct { int areanum; int numfaces; int firstface; vec3_t mins, maxs, center; } aas_area_t;
typedef struct { int contents; int areaflags; int presencetype; int cluster; int clusterareanum; int numreachableareas; int firstreachablearea; } aas_areasettings_t;
typedef struct { int areanum; int facenum; int edgenum; vec3_t start; vec3_t end; int traveltype; unsigned short traveltime; } aas_reachability_t;
typedef struct { int planenum; int children[2]; } aas_node_t;
typedef struct { int areanum; int frontcluster; int backcluster; int clusterareanum[2]; } aas_portal_t;
typedef int aas_portalindex_t;
typedef struct { int numareas; int numreachabilityareas; int numportals; int firstportal; } aas_cluster_t;
typedef struct { int fileofs; int filelen; } aas_lump_t;
typedef struct {
    int ident;
    int version;
    int bspchecksum;
    aas_lump_t lumps[14];
} aas_header_t;

typedef struct {
    int loaded;
    int initialized;
    int savefile;
    char unknown0[0x98 - 12];
    char *buffer;
    int numbboxes;
    void *bboxes;
    int numvertexes;
    void *vertexes;
    int numplanes;
    void *planes;
    int numedges;
    void *edges;
    int edgeindexsize;
    void *edgeindex;
    int numfaces;
    void *faces;
    int faceindexsize;
    void *faceindex;
    int numareas;
    void *areas;
    int numareasettings;
    void *areasettings;
    int reachabilitysize;
    void *reachability;
    int numnodes;
    void *nodes;
    int numportals;
    void *portals;
    int portalindexsize;
    void *portalindex;
    int numclusters;
    void *clusters;
    int numreachabilityareas;
} aas_world_t;

extern aas_world_t aasworld;

void FreeMemory(void *ptr);
void *GetClearedHunkMemory(unsigned long size);
void BotImport_Print(int type, char *fmt, ...);
void AAS_Error(char *fmt, ...);
int FS_FOpenFileRead(char *filename, int *fp, int mode);
int FS_Read(void *buffer, int len, int fp);
void FS_FCloseFile(int fp);

void AAS_DumpAASData(void)
{
    if (aasworld.buffer) {
        FreeMemory(aasworld.buffer);
        aasworld.buffer = 0;
    }
    aasworld.numbboxes = 0;
    aasworld.bboxes = 0;
    aasworld.numvertexes = 0;
    aasworld.vertexes = 0;
    aasworld.numplanes = 0;
    aasworld.planes = 0;
    aasworld.numedges = 0;
    aasworld.edges = 0;
    aasworld.edgeindexsize = 0;
    aasworld.edgeindex = 0;
    aasworld.numfaces = 0;
    aasworld.faces = 0;
    aasworld.faceindexsize = 0;
    aasworld.faceindex = 0;
    aasworld.numareas = 0;
    aasworld.areas = 0;
    aasworld.numareasettings = 0;
    aasworld.areasettings = 0;
    aasworld.reachabilitysize = 0;
    aasworld.reachability = 0;
    aasworld.numnodes = 0;
    aasworld.nodes = 0;
    aasworld.numportals = 0;
    aasworld.portals = 0;
    aasworld.numportals = 0;
    aasworld.portalindex = 0;
    aasworld.portalindexsize = 0;
    aasworld.clusters = 0;
    aasworld.numclusters = 0;
    aasworld.loaded = 0;
    aasworld.initialized = 0;
    aasworld.savefile = 0;
}

void AAS_DData(unsigned char *data, int size)
{
    int i;

    for (i = 0; i < size; i++)
        data[i] ^= (unsigned char)i * 119;
}

#define LOADLUMP(n, field, num, size) \
    length = header->lumps[n].filelen; \
    if (length) { \
        offset = header->lumps[n].fileofs; \
        aasworld.field = aasworld.buffer + offset; \
        aasworld.num = length / sizeof(size); \
        if ((unsigned long)aasworld.field & 3) return 11; \
    }

int AAS_LoadAASFile(char *filename)
{
    int fp;
    aas_header_t *header;
    int offset, length;

    BotImport_Print(1, "trying to load %s\n", filename);
    AAS_DumpAASData();
    length = FS_FOpenFileRead(filename, &fp, 1);
    if (length < 0) {
        AAS_Error("can't open %s\n", filename);
        return 6;
    }
    aasworld.buffer = GetClearedHunkMemory(length);
    FS_Read(aasworld.buffer, length, fp);
    FS_FCloseFile(fp);
    header = (aas_header_t *)aasworld.buffer;
    if (header->ident != (('S' << 24) + ('A' << 16) + ('A' << 8) + 'E')) {
        AAS_Error("%s is not an AAS file\n", filename);
        return 9;
    }
    if (header->version != 4 && header->version != 5) {
        AAS_Error("aas file %s is version %i, not %i\n", filename, header->version, 5);
        return 10;
    }
    if (header->version == 5)
        AAS_DData((unsigned char *)header + 8, sizeof(aas_header_t) - 8);
    LOADLUMP(0, bboxes, numbboxes, aas_bbox_t)
    LOADLUMP(1, vertexes, numvertexes, aas_vertex_t)
    LOADLUMP(2, planes, numplanes, aas_plane_t)
    LOADLUMP(3, edges, numedges, aas_edge_t)
    LOADLUMP(4, edgeindex, edgeindexsize, aas_edgeindex_t)
    LOADLUMP(5, faces, numfaces, aas_face_t)
    LOADLUMP(6, faceindex, faceindexsize, aas_faceindex_t)
    LOADLUMP(7, areas, numareas, aas_area_t)
    LOADLUMP(8, areasettings, numareasettings, aas_areasettings_t)
    length = header->lumps[9].filelen;
    if (length) {
        offset = header->lumps[9].fileofs;
        aasworld.reachability = aasworld.buffer + offset;
        aasworld.reachabilitysize = length / sizeof(aas_reachability_t);
        if ((unsigned long)aasworld.reachability & 3) return 11;
        aasworld.numreachabilityareas = aasworld.numareas + 2;
    }
    LOADLUMP(10, nodes, numnodes, aas_node_t)
    LOADLUMP(11, portals, numportals, aas_portal_t)
    LOADLUMP(12, portalindex, portalindexsize, aas_portalindex_t)
    LOADLUMP(13, clusters, numclusters, aas_cluster_t)
    aasworld.loaded = 1;
    return 0;
}
