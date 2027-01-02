/* AAS area flood fill at 0x8c0244f4, a stub that returns 0 and two empty stubs. Only the AAS world and abs
   names are known; the area layout is the Dreamcast one. */
typedef struct {
    int areanum;
    int numfaces;
    int firstface;
    float mins[3], maxs[3], center[3];
} aas_area_t;

typedef struct {
    int planenum;
    int faceflags;
    int numedges;
    int firstedge;
    int frontarea;
    int backarea;
} aas_face_t;

typedef struct {
    int loaded;
    char unknown0[0xc8 - 4];
    aas_face_t *faces;
    int unknown1;
    int *faceindex;
    int unknown2;
    aas_area_t *areas;
} aas_world_t;

typedef struct {
    int value;
    int unknown;
} areaflag_t;

extern aas_world_t aasworld;
extern areaflag_t *g_areaflags;
extern int *g_floodareas;
extern int g_numfloodareas;
extern int abs(int n);

void AAS_FloodAreas_r(int areanum)
{
    int i, nextareanum;
    aas_area_t *area;
    aas_face_t *face;

    g_floodareas[g_numfloodareas] = areanum;
    g_numfloodareas++;
    g_areaflags[areanum].value = 0;
    area = &aasworld.areas[areanum];
    for (i = 0; i < area->numfaces; i++) {
        face = &aasworld.faces[abs(aasworld.faceindex[area->firstface + i])];
        if (face->frontarea == areanum)
            nextareanum = face->backarea;
        else
            nextareanum = face->frontarea;
        if (!nextareanum)
            continue;
        if (!g_areaflags[nextareanum].value)
            continue;
        AAS_FloodAreas_r(nextareanum);
    }
}

int AAS_AlternativeRouteGoals(void)
{
    return 0;
}

void AAS_InitAlternativeRouting(void)
{
}

void AAS_ShutdownAlternativeRouting(void)
{
}
