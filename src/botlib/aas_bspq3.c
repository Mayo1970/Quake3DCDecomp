/* be_aas_bspq3.c: botimport calls are direct calls on the DC; fn_8c055d78 is a placeholder name. */
#define strcmp _builtin_strcmp
#define strcpy _builtin_strcpy
#define VectorClear(a) ((a)[0]=(a)[1]=(a)[2]=0)
typedef float vec3_t[3];
typedef struct { vec3_t normal; float dist; unsigned char type; unsigned char signbits; unsigned char pad[2]; } cplane_t;
typedef struct { char name[16]; int flags; int value; } bsp_surface_t;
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

typedef struct bsp_epair_s {
    char *key;
    char *value;
    struct bsp_epair_s *next;
} bsp_epair_t;

typedef struct {
    bsp_epair_t *epairs;
} bsp_entity_t;

typedef struct {
    int loaded;
    int numentities;
    bsp_entity_t entities[512];
} bsp_t;

typedef struct token_s {
    char string[64];
    int type;
    int unknown0[3];
    int subtype;
    int unknown1;
    int unknown2[2];
    struct token_s *next;
} token_t;

typedef struct script_s script_t;

extern bsp_t bspworld;

int strcmp(const char *s1, const char *s2);
char *strcpy(char *dest, const char *src);
unsigned long strlen(const char *s);
void *memset(void *dest, int c, unsigned long count);
void FreeMemory(void *ptr);
void *GetHunkMemory(unsigned long size);
void *GetClearedHunkMemory(unsigned long size);
char *BotImport_BSPEntityData(void);
script_t *LoadScriptMemory(char *ptr, int length, char *name);
void SetScriptFlags(script_t *script, int flags);
int PS_ReadToken(script_t *script, token_t *token);
int PS_ExpectTokenType(script_t *script, int type, int subtype, token_t *token);
void ScriptError(script_t *script, char *str, ...);
void StripDoubleQuotes(char *string);
void FreeScript(script_t *script);
char *strncpy(char *dest, const char *src, unsigned long n);
int sscanf(const char *s, const char *fmt, ...);
double atof(const char *s);
int atoi(const char *s);
void BotImport_Print(int type, char *fmt, ...);
void fn_8c055d78(void *dest, const void *src, unsigned long count);
void BotImport_Trace(bsp_trace_t *results, vec3_t start, vec3_t mins, vec3_t maxs, vec3_t end, int passent, int contentmask);
int BotImport_PointContents(vec3_t point);
void BotImport_EntityTrace(bsp_trace_t *trace, vec3_t start, vec3_t mins, vec3_t maxs, vec3_t end, int entnum, int contentmask);
int BotImport_inPVS(vec3_t p1, vec3_t p2);
void BotImport_BSPModelMinsMaxsOrigin(int modelnum, vec3_t angles, vec3_t mins, vec3_t maxs, vec3_t origin);

bsp_trace_t AAS_Trace(vec3_t start, vec3_t mins, vec3_t maxs, vec3_t end, int passent, int contentmask)
{
    bsp_trace_t bsptrace;

    BotImport_Trace(&bsptrace, start, mins, maxs, end, passent, contentmask);
    return bsptrace;
}

int AAS_PointContents(vec3_t point)
{
    return BotImport_PointContents(point);
}

int AAS_EntityCollision(int entnum, vec3_t start, vec3_t boxmins, vec3_t boxmaxs, vec3_t end, int contentmask, bsp_trace_t *trace)
{
    bsp_trace_t enttrace;

    BotImport_EntityTrace(&enttrace, start, boxmins, boxmaxs, end, entnum, contentmask);
    if (enttrace.fraction < trace->fraction) {
        fn_8c055d78(trace, &enttrace, sizeof(bsp_trace_t));
        return 1;
    }
    return 0;
}

int AAS_inPVS(vec3_t p1, vec3_t p2)
{
    return BotImport_inPVS(p1, p2);
}

int AAS_inPHS(vec3_t p1, vec3_t p2)
{
    (void)p1;
    (void)p2;
    return 1;
}

void AAS_BSPModelMinsMaxsOrigin(int modelnum, vec3_t angles, vec3_t mins, vec3_t maxs, vec3_t origin)
{
    BotImport_BSPModelMinsMaxsOrigin(modelnum, angles, mins, maxs, origin);
}

void AAS_UnlinkFromBSPLeaves(void *leaves)
{
    (void)leaves;
}

void *AAS_BSPLinkEntity(vec3_t absmins, vec3_t absmaxs, int entnum, int modelnum)
{
    (void)absmins;
    (void)absmaxs;
    (void)entnum;
    (void)modelnum;
    return 0;
}

int AAS_BoxEntities(vec3_t absmins, vec3_t absmaxs, int *list, int maxcount)
{
    (void)absmins;
    (void)absmaxs;
    (void)list;
    (void)maxcount;
    return 0;
}

int AAS_NextBSPEntity(int ent)
{
    ent++;
    if (ent >= 1 && ent < bspworld.numentities)
        return ent;
    return 0;
}

int AAS_BSPEntityInRange(int ent)
{
    if (ent <= 0 || ent >= bspworld.numentities) {
        BotImport_Print(1, "bsp entity out of range\n");
        return 0;
    }
    return 1;
}

int AAS_ValueForBSPEpairKey(int ent, char *key, char *value, int size)
{
    bsp_epair_t *epair;

    value[0] = '\0';
    if (!AAS_BSPEntityInRange(ent))
        return 0;
    for (epair = bspworld.entities[ent].epairs; epair; epair = epair->next) {
        if (!strcmp(epair->key, key)) {
            strncpy(value, epair->value, size - 1);
            value[size - 1] = '\0';
            return 1;
        }
    }
    return 0;
}

int AAS_VectorForBSPEpairKey(int ent, char *key, vec3_t v)
{
    char buf[128];
    double v1, v2, v3;

    VectorClear(v);
    if (!AAS_ValueForBSPEpairKey(ent, key, buf, 128))
        return 0;
    v1 = v2 = v3 = 0;
    sscanf(buf, "%lf %lf %lf", &v1, &v2, &v3);
    v[0] = v1;
    v[1] = v2;
    v[2] = v3;
    return 1;
}

int AAS_FloatForBSPEpairKey(int ent, char *key, float *value)
{
    char buf[128];

    *value = 0;
    if (!AAS_ValueForBSPEpairKey(ent, key, buf, 128))
        return 0;
    *value = atof(buf);
    return 1;
}

int AAS_IntForBSPEpairKey(int ent, char *key, int *value)
{
    char buf[128];

    *value = 0;
    if (!AAS_ValueForBSPEpairKey(ent, key, buf, 128))
        return 0;
    *value = atoi(buf);
    return 1;
}

void AAS_FreeBSPEntities(void)
{
    int i;
    bsp_entity_t *ent;
    bsp_epair_t *epair, *nextepair;

    for (i = 1; i < bspworld.numentities; i++) {
        ent = &bspworld.entities[i];
        for (epair = ent->epairs; epair; epair = nextepair) {
            nextepair = epair->next;
            if (epair->key)
                FreeMemory(epair->key);
            if (epair->value)
                FreeMemory(epair->value);
            FreeMemory(epair);
        }
    }
    bspworld.numentities = 0;
}

void AAS_ParseBSPEntities(void)
{
    script_t *script;
    token_t token;
    bsp_entity_t *ent;
    bsp_epair_t *epair;
    int entdatasize;
    char *entdata;

    entdatasize = strlen(BotImport_BSPEntityData()) + 1;
    entdata = BotImport_BSPEntityData();
    script = LoadScriptMemory(entdata, entdatasize, "entdata");
    SetScriptFlags(script, 4 | 8);
    bspworld.numentities = 1;
    while (PS_ReadToken(script, &token)) {
        if (strcmp(token.string, "{")) {
            ScriptError(script, "invalid %s\n", token.string);
            AAS_FreeBSPEntities();
            FreeScript(script);
            return;
        }
        if (bspworld.numentities >= 512) {
            BotImport_Print(1, "too many entities in BSP file\n");
            break;
        }
        ent = &bspworld.entities[bspworld.numentities];
        bspworld.numentities++;
        ent->epairs = 0;
        while (PS_ReadToken(script, &token)) {
            if (!strcmp(token.string, "}"))
                break;
            epair = (bsp_epair_t *)GetClearedHunkMemory(sizeof(bsp_epair_t));
            epair->next = ent->epairs;
            ent->epairs = epair;
            if (token.type != 1) {
                ScriptError(script, "invalid %s\n", token.string);
                AAS_FreeBSPEntities();
                FreeScript(script);
                return;
            }
            StripDoubleQuotes(token.string);
            epair->key = (char *)GetHunkMemory(strlen(token.string) + 1);
            strcpy(epair->key, token.string);
            if (!PS_ExpectTokenType(script, 1, 0, &token)) {
                AAS_FreeBSPEntities();
                FreeScript(script);
                return;
            }
            StripDoubleQuotes(token.string);
            epair->value = (char *)GetHunkMemory(strlen(token.string) + 1);
            strcpy(epair->value, token.string);
        }
        if (strcmp(token.string, "}")) {
            ScriptError(script, "missing }\n");
            AAS_FreeBSPEntities();
            FreeScript(script);
            return;
        }
    }
    FreeScript(script);
}

int AAS_BSPTraceLight(vec3_t start, vec3_t end, vec3_t endpos, int *red, int *green, int *blue)
{
    (void)start;
    (void)end;
    (void)endpos;
    (void)red;
    (void)green;
    (void)blue;
    return 0;
}

void AAS_DumpBSPData(void)
{
    AAS_FreeBSPEntities();
    bspworld.loaded = 0;
    memset(&bspworld, 0, sizeof(bspworld));
}

int AAS_LoadBSPFile(void)
{
    AAS_DumpBSPData();
    AAS_ParseBSPEntities();
    bspworld.loaded = 1;
    return 0;
}
