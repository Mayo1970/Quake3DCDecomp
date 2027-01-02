/* be_ai_goal.c; the DC build has 16 clients and the older level item code. */
#ifdef __GNUC__
/* Host build only: the field tables cast an address to int, and SHC takes no wider cast there. */
#pragma GCC diagnostic ignored "-Wpointer-to-int-cast"
#endif
#define strcmp _builtin_strcmp
#define MAX_CLIENTS 16
#define MAX_PATH 64
#define MAX_EPAIRKEY 128
#define PRT_MESSAGE 1
#define PRT_WARNING 2
#define PRT_ERROR 3
#define PRT_FATAL 4
#define TT_STRING 1
#define FT_INT 2
#define FT_FLOAT 3
#define FT_STRING 4
#define FT_ARRAY 0x0100
#define MAX_GOALSTACK 8
#define MAX_AVOIDGOALS 64
#define GFL_ITEM 1
#define GT_SINGLE_PLAYER 2
#define GT_TEAM 3
#define ET_ITEM 2
#define ENTITYNUM_WORLD 1022
#define PRESENCE_NORMAL 2
#define CONTENTS_SOLID 1
#define TRAVELTIME_SCALE 0.01
#define AVOID_MINIMUM_TIME 10
#define AVOID_DEFAULT_TIME 30
#define AVOID_DROPPED_TIME 5
#define BLERR_NOERROR 0
#define BLERR_CANNOTLOADITEMWEIGHTS 28
#define BLERR_CANNOTLOADITEMCONFIG 29
#define strcpy _builtin_strcpy
#define VectorAdd(a,b,c) ((c)[0]=(a)[0]+(b)[0],(c)[1]=(a)[1]+(b)[1],(c)[2]=(a)[2]+(b)[2])
#define VectorSubtract(a,b,c) ((c)[0]=(a)[0]-(b)[0],(c)[1]=(a)[1]-(b)[1],(c)[2]=(a)[2]-(b)[2])
#define VectorScale(v,s,o) ((o)[0]=(v)[0]*(s),(o)[1]=(v)[1]*(s),(o)[2]=(v)[2]*(s))
#define VectorCopy(a,b) ((b)[0]=(a)[0],(b)[1]=(a)[1],(b)[2]=(a)[2])

typedef float vec3_t[3];

typedef struct token_s {
    char string[64];
    int type;
    int subtype;
    unsigned long intvalue;
    float floatvalue;
    char *whitespace_p;
    char *endwhitespace_p;
    int line;
    int linescrossed;
    struct token_s *next;
} token_t;
typedef struct source_s source_t;
typedef struct weightconfig_s weightconfig_t;
typedef struct fielddef_s {
    char *name;
    int offset;
    int type;
    int maxarray;
    float floatmin, floatmax;
    struct structdef_s *substruct;
} fielddef_t;

typedef struct structdef_s { int size; fielddef_t *fields; } structdef_t;

typedef struct iteminfo_s {
    char classname[32];
    char name[80];
    char model[80];
    int modelindex;
    int type;
    int index;
    float respawntime;
    vec3_t mins;
    vec3_t maxs;
    int number;
} iteminfo_t;

#define ITEMINFO_OFS(x) (int)&(((iteminfo_t *)0)->x)

fielddef_t iteminfo_fields[] = {
    {"name", ITEMINFO_OFS(name), FT_STRING, 0, 0, 0, 0},
    {"model", ITEMINFO_OFS(model), FT_STRING, 0, 0, 0, 0},
    {"modelindex", ITEMINFO_OFS(modelindex), FT_INT, 0, 0, 0, 0},
    {"type", ITEMINFO_OFS(type), FT_INT, 0, 0, 0, 0},
    {"index", ITEMINFO_OFS(index), FT_INT, 0, 0, 0, 0},
    {"respawntime", ITEMINFO_OFS(respawntime), FT_FLOAT, 0, 0, 0, 0},
    {"mins", ITEMINFO_OFS(mins), FT_FLOAT | FT_ARRAY, 3, 0, 0, 0},
    {"maxs", ITEMINFO_OFS(maxs), FT_FLOAT | FT_ARRAY, 3, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0}
};

structdef_t iteminfo_struct = {
    sizeof(iteminfo_t), iteminfo_fields
};

typedef struct itemconfig_s {
    int numiteminfo;
    iteminfo_t *iteminfo;
} itemconfig_t;

typedef struct levelitem_s {
    int number;
    int iteminfo;
    int notteam;
    int notfree;
    int notsingle;
    vec3_t origin;
    int goalareanum;
    vec3_t goalorigin;
    int entitynum;
    float timeout;
    struct levelitem_s *prev, *next;
} levelitem_t;

typedef struct maplocation_s {
    vec3_t origin;
    int areanum;
    char name[128];
    struct maplocation_s *next;
} maplocation_t;

typedef struct campspot_s {
    vec3_t origin;
    int areanum;
    char name[128];
    float range;
    float weight;
    float wait;
    float random;
    struct campspot_s *next;
} campspot_t;

typedef struct bot_goal_s {
    vec3_t origin;
    int areanum;
    vec3_t mins, maxs;
    int entitynum;
    int number;
    int flags;
    int iteminfo;
} bot_goal_t;

typedef struct bot_goalstate_s {
    weightconfig_t *itemweightconfig;
    int *itemweightindex;
    int client;
    int lastreachabilityarea;
    bot_goal_t goalstack[MAX_GOALSTACK];
    int goalstacktop;
    int avoidgoals[MAX_AVOIDGOALS];
    float avoidgoaltimes[MAX_AVOIDGOALS];
} bot_goalstate_t;

typedef struct aas_entityinfo_s {
    int valid;
    int type;
    int flags;
    float ltime;
    float update_time;
    int number;
    vec3_t origin;
    vec3_t angles;
    vec3_t old_origin;
    vec3_t lastvisorigin;
    vec3_t mins;
    vec3_t maxs;
    int groundent;
    int solid;
    int modelindex;
    int modelindex2;
    int frame;
    int event;
    int eventParm;
    int powerups;
    int weapon;
    int legsAnim;
    int torsoAnim;
} aas_entityinfo_t;

typedef struct cplane_s {
    vec3_t normal;
    float dist;
    unsigned char type;
    unsigned char signbits;
    unsigned char pad[2];
} cplane_t;

typedef struct bsp_surface_s {
    char name[16];
    int flags;
    int value;
} bsp_surface_t;

typedef struct bsp_trace_s {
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

extern bot_goalstate_t *botgoalstates[MAX_CLIENTS + 1];
extern itemconfig_t *itemconfig;
extern levelitem_t *levelitemheap;
extern levelitem_t *freelevelitems;
extern levelitem_t *levelitems;
extern int numlevelitems;
extern maplocation_t *maplocations;
extern campspot_t *campspots;
extern int bot_developer;
extern int botlibGametype;

void BotImport_Print(int type, char *fmt, ...);
float LibVarValue(char *var_name, char *value);
void LibVarSet(char *var_name, char *value);
char *strncpy(char *d, const char *s, unsigned long n);
void *memset(void *d, int c, unsigned long n);
int strcmp(const char *a, const char *b);
source_t *LoadSourceFile(const char *filename);
void FreeSource(source_t *source);
int PC_ReadToken(source_t *source, token_t *token);
int PC_ExpectTokenType(source_t *source, int type, int subtype, token_t *token);
void SourceError(source_t *source, char *str, ...);
void StripDoubleQuotes(char *string);
int ReadStructure(source_t *source, structdef_t *def, char *structure);
void *GetClearedHunkMemory(unsigned long size);
void *GetClearedMemory(unsigned long size);
void *GetMemory(unsigned long size);
void FreeMemory(void *ptr);
void InterbreedWeightConfigs(weightconfig_t *config1, weightconfig_t *config2, weightconfig_t *configout);
void EvolveWeightConfig(weightconfig_t *config);
int FindFuzzyWeight(weightconfig_t *wc, char *name);
int AAS_NextBSPEntity(int ent);
int AAS_ValueForBSPEpairKey(int ent, char *key, char *value, int size);
int AAS_VectorForBSPEpairKey(int ent, char *key, vec3_t v);
int AAS_FloatForBSPEpairKey(int ent, char *key, float *value);
int AAS_IntForBSPEpairKey(int ent, char *key, int *value);
int AAS_PointAreaNum(vec3_t point);
int AAS_Loaded(void);
int AAS_DropToFloor(vec3_t origin, vec3_t mins, vec3_t maxs);
int AAS_BestReachableArea(vec3_t origin, vec3_t mins, vec3_t maxs, vec3_t goalorigin);
char *strcpy(char *d, const char *s);
void *Com_Memcpy(void *d, const void *s, unsigned long n);
float AAS_Time(void);
float VectorLength(const vec3_t v);
int Q_stricmp(const char *s1, const char *s2);
int AAS_NextEntity(int entnum);
int AAS_EntityType(int entnum);
int AAS_EntityModelindex(int entnum);
void AAS_EntityInfo(int entnum, aas_entityinfo_t *info);
int AAS_AreaJumpPad(int areanum);
int AAS_AreaReachability(int areanum);
int BotReachabilityArea(vec3_t origin, int client);
float FuzzyWeightUndecided(int *inventory, weightconfig_t *wc, int weightnum);
int AAS_AreaTravelTimeToGoalArea(int areanum, vec3_t origin, int goalareanum, int travelflags);
void AAS_PresenceTypeBoundingBox(int presencetype, vec3_t mins, vec3_t maxs);
bsp_trace_t AAS_Trace(vec3_t start, vec3_t mins, vec3_t maxs, vec3_t end, int passent, int contentmask);
weightconfig_t *ReadWeightConfig(char *filename);
void FreeWeightConfig(weightconfig_t *config);
char *LibVarString(char *var_name, char *value);
void FreeLevelItem(levelitem_t *li);
#pragma inline(FreeLevelItem)

bot_goalstate_t *BotGoalStateFromHandle(int handle)
{
    if (handle <= 0 || handle > MAX_CLIENTS) {
        BotImport_Print(PRT_FATAL, "goal state handle %d out of range\n", handle);
        return (void *)0;
    }
    if (!botgoalstates[handle]) {
        BotImport_Print(PRT_FATAL, "invalid goal state %d\n", handle);
        return (void *)0;
    }
    return botgoalstates[handle];
}

void BotInterbreedGoalFuzzyLogic(int parent1, int parent2, int child)
{
    bot_goalstate_t *p1, *p2, *c;

    p1 = BotGoalStateFromHandle(parent1);
    p2 = BotGoalStateFromHandle(parent2);
    c = BotGoalStateFromHandle(child);
    InterbreedWeightConfigs(p1->itemweightconfig, p2->itemweightconfig, c->itemweightconfig);
}

void BotSaveGoalFuzzyLogic(int goalstate, char *filename)
{
    bot_goalstate_t *gs;

    gs = BotGoalStateFromHandle(goalstate);
    (void)gs;
    (void)filename;
}

void BotMutateGoalFuzzyLogic(int goalstate, float range)
{
    bot_goalstate_t *gs;

    (void)range;
    gs = BotGoalStateFromHandle(goalstate);
    EvolveWeightConfig(gs->itemweightconfig);
}

itemconfig_t *LoadItemConfig(char *filename)
{
    int max_iteminfo;
    token_t token;
    char path[MAX_PATH];
    source_t *source;
    itemconfig_t *ic;
    iteminfo_t *ii;

    max_iteminfo = (int)LibVarValue("max_iteminfo", "35");
    if (max_iteminfo < 0) {
        BotImport_Print(PRT_ERROR, "max_iteminfo = %d\n", max_iteminfo);
        max_iteminfo = 35;
        LibVarSet("max_iteminfo", "35");
    }
    strncpy(path, filename, MAX_PATH);
    source = LoadSourceFile(path);
    if (!source) {
        BotImport_Print(PRT_ERROR, "counldn't load %s\n", path);
        return (void *)0;
    }
    ic = (itemconfig_t *)GetClearedHunkMemory(sizeof(itemconfig_t) + max_iteminfo * sizeof(iteminfo_t));
    ic->iteminfo = (iteminfo_t *)((char *)ic + sizeof(itemconfig_t));
    ic->numiteminfo = 0;
    while (PC_ReadToken(source, &token)) {
        if (!strcmp(token.string, "iteminfo")) {
            if (ic->numiteminfo >= max_iteminfo) {
                SourceError(source, "more than %d item info defined\n", max_iteminfo);
                FreeMemory(ic);
                FreeSource(source);
                return (void *)0;
            }
            ii = &ic->iteminfo[ic->numiteminfo];
            memset(ii, 0, sizeof(iteminfo_t));
            if (!PC_ExpectTokenType(source, TT_STRING, 0, &token)) {
                FreeMemory(ic);
                FreeMemory(source);
                return (void *)0;
            }
            StripDoubleQuotes(token.string);
            strncpy(ii->classname, token.string, sizeof(ii->classname) - 1);
            if (!ReadStructure(source, &iteminfo_struct, (char *)ii)) {
                FreeMemory(ic);
                FreeSource(source);
                return (void *)0;
            }
            ii->number = ic->numiteminfo;
            ic->numiteminfo++;
        } else {
            SourceError(source, "unknown definition %s\n", token.string);
            FreeMemory(ic);
            FreeSource(source);
            return (void *)0;
        }
    }
    FreeSource(source);
    if (!ic->numiteminfo) BotImport_Print(PRT_WARNING, "no item info loaded\n");
    BotImport_Print(PRT_MESSAGE, "loaded %s\n", path);
    return ic;
}

int *ItemWeightIndex(weightconfig_t *wc, itemconfig_t *ic)
{
    int *index, i;

    index = (int *)GetClearedMemory(sizeof(int) * ic->numiteminfo);
    for (i = 0; i < ic->numiteminfo; i++) {
        index[i] = FindFuzzyWeight(wc, ic->iteminfo[i].classname);
    }
    return index;
}

void InitLevelItemHeap(void)
{
    int i, max_levelitems;

    if (levelitemheap) FreeMemory(levelitemheap);
    max_levelitems = (int)LibVarValue("max_levelitems", "256");
    levelitemheap = (levelitem_t *)GetMemory(max_levelitems * sizeof(levelitem_t));
    for (i = 0; i < max_levelitems - 2; i++) {
        levelitemheap[i].next = &levelitemheap[i + 1];
    }
    levelitemheap[max_levelitems - 1].next = (void *)0;
    freelevelitems = levelitemheap;
}

levelitem_t *AllocLevelItem(void)
{
    levelitem_t *li;

    li = freelevelitems;
    if (!li) {
        BotImport_Print(PRT_FATAL, "out of level items\n");
        return (void *)0;
    }
    freelevelitems = freelevelitems->next;
    memset(li, 0, sizeof(levelitem_t));
    return li;
}

void FreeLevelItem(levelitem_t *li)
{
    li->next = freelevelitems;
    freelevelitems = li;
}

void AddLevelItemToList(levelitem_t *li)
{
    if (levelitems) levelitems->prev = li;
    li->prev = (void *)0;
    li->next = levelitems;
    levelitems = li;
}

void RemoveLevelItemFromList(levelitem_t *li)
{
    if (li->prev) li->prev->next = li->next;
    else levelitems = li->next;
    if (li->next) li->next->prev = li->prev;
}

void BotFreeInfoEntities(void)
{
    maplocation_t *ml, *nextml;
    campspot_t *cs, *nextcs;

    for (ml = maplocations; ml; ml = nextml) {
        nextml = ml->next;
        FreeMemory(ml);
    }
    maplocations = (void *)0;
    for (cs = campspots; cs; cs = nextcs) {
        nextcs = cs->next;
        FreeMemory(cs);
    }
    campspots = (void *)0;
}

void BotInitInfoEntities(void)
{
    char classname[MAX_EPAIRKEY];
    maplocation_t *ml;
    campspot_t *cs;
    int ent, numlocations, numcampspots;

    BotFreeInfoEntities();
    numlocations = 0;
    numcampspots = 0;
    for (ent = AAS_NextBSPEntity(0); ent; ent = AAS_NextBSPEntity(ent)) {
        if (!AAS_ValueForBSPEpairKey(ent, "classname", classname, MAX_EPAIRKEY)) continue;
        if (!strcmp(classname, "target_location")) {
            ml = (maplocation_t *)GetClearedMemory(sizeof(maplocation_t));
            AAS_VectorForBSPEpairKey(ent, "origin", ml->origin);
            AAS_ValueForBSPEpairKey(ent, "message", ml->name, sizeof(ml->name));
            ml->areanum = AAS_PointAreaNum(ml->origin);
            ml->next = maplocations;
            maplocations = ml;
            numlocations++;
        } else if (!strcmp(classname, "info_camp")) {
            cs = (campspot_t *)GetClearedMemory(sizeof(campspot_t));
            AAS_VectorForBSPEpairKey(ent, "origin", cs->origin);
            AAS_ValueForBSPEpairKey(ent, "message", cs->name, sizeof(cs->name));
            AAS_FloatForBSPEpairKey(ent, "range", &cs->range);
            AAS_FloatForBSPEpairKey(ent, "weight", &cs->weight);
            AAS_FloatForBSPEpairKey(ent, "wait", &cs->wait);
            AAS_FloatForBSPEpairKey(ent, "random", &cs->random);
            cs->areanum = AAS_PointAreaNum(cs->origin);
            if (!cs->areanum) {
                BotImport_Print(PRT_MESSAGE, "camp spot at %1.1f %1.1f %1.1f in solid\n", cs->origin[0], cs->origin[1], cs->origin[2]);
                FreeMemory(cs);
                continue;
            }
            cs->next = campspots;
            campspots = cs;
            numcampspots++;
        }
    }
    if (bot_developer) {
        BotImport_Print(PRT_MESSAGE, "%d map locations\n", numlocations);
        BotImport_Print(PRT_MESSAGE, "%d camp spots\n", numcampspots);
    }
}

void BotInitLevelItems(void)
{
    int i, spawnflags;
    char classname[MAX_EPAIRKEY];
    vec3_t origin;
    int ent;
    itemconfig_t *ic;
    levelitem_t *li;

    BotInitInfoEntities();
    InitLevelItemHeap();
    levelitems = (void *)0;
    numlevelitems = 0;
    ic = itemconfig;
    if (!ic) return;
    if (!AAS_Loaded()) return;
    for (ent = AAS_NextBSPEntity(0); ent; ent = AAS_NextBSPEntity(ent)) {
        if (!AAS_ValueForBSPEpairKey(ent, "classname", classname, MAX_EPAIRKEY)) continue;
        spawnflags = 0;
        AAS_IntForBSPEpairKey(ent, "spawnflags", &spawnflags);
        if (spawnflags & 1) continue;
        for (i = 0; i < ic->numiteminfo; i++) {
            if (!strcmp(classname, ic->iteminfo[i].classname)) {
                if (AAS_VectorForBSPEpairKey(ent, "origin", origin)) {
                    li = AllocLevelItem();
                    if (!li) return;
                    li->number = ++numlevelitems;
                    li->timeout = 0;
                    li->entitynum = 0;
                    AAS_IntForBSPEpairKey(ent, "notfree", &li->notfree);
                    AAS_IntForBSPEpairKey(ent, "notteam", &li->notteam);
                    AAS_IntForBSPEpairKey(ent, "notsingle", &li->notsingle);
                    if (!(spawnflags & 1)) {
                        if (!AAS_DropToFloor(origin, ic->iteminfo[i].mins, ic->iteminfo[i].maxs)) {
                            BotImport_Print(PRT_MESSAGE, "%s in solid at (%1.1f %1.1f %1.1f)\n", classname, origin[0], origin[1], origin[2]);
                        }
                    }
                    li->iteminfo = i;
                    VectorCopy(origin, li->origin);
                    li->goalareanum = AAS_BestReachableArea(origin, ic->iteminfo[i].mins, ic->iteminfo[i].maxs, li->goalorigin);
                    AddLevelItemToList(li);
                } else {
                    BotImport_Print(PRT_ERROR, "item %s without origin\n", classname);
                }
                break;
            }
        }
    }
    BotImport_Print(PRT_MESSAGE, "found %d level items\n", numlevelitems);
}

void BotGoalName(int number, char *name, int size)
{
    levelitem_t *li;

    if (!itemconfig) return;
    for (li = levelitems; li; li = li->next) {
        if (li->number == number) {
            strncpy(name, itemconfig->iteminfo[li->iteminfo].name, size - 1);
            name[size - 1] = '\0';
            return;
        }
    }
    strcpy(name, "");
}

void BotResetAvoidGoals(int goalstate)
{
    bot_goalstate_t *gs;

    gs = BotGoalStateFromHandle(goalstate);
    if (!gs) return;
    memset(gs->avoidgoals, 0, MAX_AVOIDGOALS * sizeof(int));
    memset(gs->avoidgoaltimes, 0, MAX_AVOIDGOALS * sizeof(float));
}

void BotDumpAvoidGoals(int goalstate)
{
    int i;
    bot_goalstate_t *gs;
    char name[32];

    gs = BotGoalStateFromHandle(goalstate);
    if (!gs) return;
    for (i = 0; i < MAX_AVOIDGOALS; i++) {
        if (gs->avoidgoaltimes[i] >= AAS_Time()) {
            BotGoalName(gs->avoidgoals[i], name, 32);
        }
    }
}

void BotAddToAvoidGoals(bot_goalstate_t *gs, int number, float avoidtime)
{
    int i;

    for (i = 0; i < MAX_AVOIDGOALS; i++) {
        if (gs->avoidgoaltimes[i] < AAS_Time()) {
            gs->avoidgoals[i] = number;
            gs->avoidgoaltimes[i] = AAS_Time() + avoidtime;
            return;
        }
    }
}

void BotRemoveFromAvoidGoals(int goalstate, int number)
{
    int i;
    bot_goalstate_t *gs;

    gs = BotGoalStateFromHandle(goalstate);
    if (!gs) return;
    for (i = 0; i < MAX_AVOIDGOALS; i++) {
        if (gs->avoidgoals[i] == number && gs->avoidgoaltimes[i] >= AAS_Time()) {
            gs->avoidgoaltimes[i] = 0;
            return;
        }
    }
}

float BotAvoidGoalTime(int goalstate, int number)
{
    int i;
    bot_goalstate_t *gs;

    gs = BotGoalStateFromHandle(goalstate);
    if (!gs) return 0;
    for (i = 0; i < MAX_AVOIDGOALS; i++) {
        if (gs->avoidgoals[i] == number && gs->avoidgoaltimes[i] >= AAS_Time()) {
            return gs->avoidgoaltimes[i] - AAS_Time();
        }
    }
    return 0;
}

int BotGetLevelItemGoal(int index, char *name, bot_goal_t *goal)
{
    levelitem_t *li;

    if (!itemconfig) return -1;
    for (li = levelitems; li; li = li->next) {
        if (li->number <= index) continue;
        if (botlibGametype == GT_SINGLE_PLAYER) {
            if (li->notsingle) continue;
        } else if (botlibGametype >= GT_TEAM) {
            if (li->notteam) continue;
        } else {
            if (li->notfree) continue;
        }
        if (!Q_stricmp(name, itemconfig->iteminfo[li->iteminfo].name)) {
            goal->areanum = li->goalareanum;
            VectorCopy(li->goalorigin, goal->origin);
            goal->entitynum = li->entitynum;
            VectorCopy(itemconfig->iteminfo[li->iteminfo].mins, goal->mins);
            VectorCopy(itemconfig->iteminfo[li->iteminfo].maxs, goal->maxs);
            goal->number = li->number;
            return li->number;
        }
    }
    return -1;
}

int BotGetMapLocationGoal(char *name, bot_goal_t *goal)
{
    maplocation_t *ml;
    vec3_t mins = {-8, -8, -8}, maxs = {8, 8, 8};

    for (ml = maplocations; ml; ml = ml->next) {
        if (!Q_stricmp(ml->name, name)) {
            goal->areanum = ml->areanum;
            VectorCopy(ml->origin, goal->origin);
            goal->entitynum = 0;
            VectorCopy(mins, goal->mins);
            VectorCopy(maxs, goal->maxs);
            return 1;
        }
    }
    return 0;
}

int BotGetNextCampSpotGoal(int num, bot_goal_t *goal)
{
    int i;
    campspot_t *cs;
    vec3_t mins = {-8, -8, -8}, maxs = {8, 8, 8};

    if (num < 0) num = 0;
    i = num;
    for (cs = campspots; cs; cs = cs->next) {
        if (--i < 0) {
            goal->areanum = cs->areanum;
            VectorCopy(cs->origin, goal->origin);
            goal->entitynum = 0;
            VectorCopy(mins, goal->mins);
            VectorCopy(maxs, goal->maxs);
            return num + 1;
        }
    }
    return 0;
}

void BotUpdateEntityItems(void)
{
    int ent, i, modelindex;
    vec3_t dir;
    levelitem_t *li, *nextli;
    aas_entityinfo_t entinfo;
    itemconfig_t *ic;

    for (li = levelitems; li; li = nextli) {
        nextli = li->next;
        if (li->timeout) {
            if (li->timeout < AAS_Time()) {
                RemoveLevelItemFromList(li);
                FreeLevelItem(li);
            }
        }
    }
    ic = itemconfig;
    if (!itemconfig) return;
    for (ent = AAS_NextEntity(0); ent; ent = AAS_NextEntity(ent)) {
        if (AAS_EntityType(ent) != ET_ITEM) continue;
        modelindex = AAS_EntityModelindex(ent);
        if (!modelindex) continue;
        AAS_EntityInfo(ent, &entinfo);
        if (entinfo.groundent != ENTITYNUM_WORLD) continue;
        if (entinfo.origin[0] != entinfo.lastvisorigin[0] ||
            entinfo.origin[1] != entinfo.lastvisorigin[1] ||
            entinfo.origin[2] != entinfo.lastvisorigin[2]) continue;
        for (li = levelitems; li; li = li->next) {
            if (ic->iteminfo[li->iteminfo].modelindex != modelindex) continue;
            if (li->entitynum) {
                if (li->entitynum == ent) {
                    VectorCopy(entinfo.origin, li->origin);
                    break;
                }
            } else {
                VectorSubtract(li->origin, entinfo.origin, dir);
                if (VectorLength(dir) < 30) {
                    li->entitynum = ent;
                    VectorCopy(entinfo.origin, li->origin);
                    li->goalareanum = AAS_BestReachableArea(li->origin, ic->iteminfo[li->iteminfo].mins, ic->iteminfo[li->iteminfo].maxs, li->goalorigin);
                    break;
                }
            }
        }
        if (li) continue;
        for (i = 0; i < ic->numiteminfo; i++) {
            if (ic->iteminfo[i].modelindex == modelindex) break;
        }
        if (i >= ic->numiteminfo) continue;
        li = AllocLevelItem();
        if (!li) continue;
        li->entitynum = ent;
        li->number = numlevelitems + ent;
        li->iteminfo = i;
        VectorCopy(entinfo.origin, li->origin);
        li->goalareanum = AAS_BestReachableArea(li->origin, ic->iteminfo[i].mins, ic->iteminfo[i].maxs, li->goalorigin);
        if (AAS_AreaJumpPad(li->goalareanum)) {
            FreeLevelItem(li);
            continue;
        }
        li->timeout = AAS_Time() + 30;
        AddLevelItemToList(li);
    }
}

void BotDumpGoalStack(int goalstate)
{
    int i;
    bot_goalstate_t *gs;
    char name[32];

    gs = BotGoalStateFromHandle(goalstate);
    if (!gs) return;
    for (i = 1; i <= gs->goalstacktop; i++) {
        BotGoalName(gs->goalstack[i].number, name, 32);
    }
}

void BotPushGoal(int goalstate, bot_goal_t *goal)
{
    bot_goalstate_t *gs;

    gs = BotGoalStateFromHandle(goalstate);
    if (!gs) return;
    if (gs->goalstacktop >= MAX_GOALSTACK - 1) {
        BotImport_Print(PRT_ERROR, "goal heap overflow\n");
        BotDumpGoalStack(goalstate);
        return;
    }
    gs->goalstacktop++;
    Com_Memcpy(&gs->goalstack[gs->goalstacktop], goal, sizeof(bot_goal_t));
}

void BotPopGoal(int goalstate)
{
    bot_goalstate_t *gs;

    gs = BotGoalStateFromHandle(goalstate);
    if (!gs) return;
    if (gs->goalstacktop > 0) gs->goalstacktop--;
}

void BotEmptyGoalStack(int goalstate)
{
    bot_goalstate_t *gs;

    gs = BotGoalStateFromHandle(goalstate);
    if (!gs) return;
    gs->goalstacktop = 0;
}

int BotGetTopGoal(int goalstate, bot_goal_t *goal)
{
    bot_goalstate_t *gs;

    gs = BotGoalStateFromHandle(goalstate);
    if (!gs) return 0;
    if (!gs->goalstacktop) return 0;
    Com_Memcpy(goal, &gs->goalstack[gs->goalstacktop], sizeof(bot_goal_t));
    return 1;
}

int BotGetSecondGoal(int goalstate, bot_goal_t *goal)
{
    bot_goalstate_t *gs;

    gs = BotGoalStateFromHandle(goalstate);
    if (!gs) return 0;
    if (gs->goalstacktop <= 1) return 0;
    Com_Memcpy(goal, &gs->goalstack[gs->goalstacktop - 1], sizeof(bot_goal_t));
    return 1;
}

int BotChooseLTGItem(int goalstate, vec3_t origin, int *inventory, int travelflags)
{
    int areanum, t, weightnum;
    float weight, bestweight, avoidtime;
    iteminfo_t *iteminfo;
    itemconfig_t *ic;
    levelitem_t *li, *bestitem;
    bot_goal_t goal;
    bot_goalstate_t *gs;

    gs = BotGoalStateFromHandle(goalstate);
    if (!gs) return 0;
    if (!gs->itemweightconfig) return 0;
    areanum = BotReachabilityArea(origin, gs->client);
    if (!areanum || !AAS_AreaReachability(areanum)) {
        areanum = gs->lastreachabilityarea;
    }
    gs->lastreachabilityarea = areanum;
    if (!areanum) return 0;
    ic = itemconfig;
    if (!itemconfig) return 0;
    bestweight = 0;
    bestitem = (void *)0;
    memset(&goal, 0, sizeof(bot_goal_t));
    for (li = levelitems; li; li = li->next) {
        if (botlibGametype == GT_SINGLE_PLAYER) {
            if (li->notsingle) continue;
        } else if (botlibGametype >= GT_TEAM) {
            if (li->notteam) continue;
        } else {
            if (li->notfree) continue;
        }
        if (!li->goalareanum) continue;
        iteminfo = &ic->iteminfo[li->iteminfo];
        weightnum = gs->itemweightindex[iteminfo->number];
        if (weightnum < 0) continue;
        if (BotAvoidGoalTime(goalstate, li->number) > 0) continue;
        weight = FuzzyWeightUndecided(inventory, gs->itemweightconfig, weightnum);
        if (li->timeout) weight += 1000;
        if (weight > 0) {
            t = AAS_AreaTravelTimeToGoalArea(areanum, origin, li->goalareanum, travelflags);
            if (t > 0) {
                weight /= (float)t * TRAVELTIME_SCALE;
                if (weight > bestweight) {
                    bestweight = weight;
                    bestitem = li;
                }
            }
        }
    }
    if (!bestitem) return 0;
    iteminfo = &ic->iteminfo[bestitem->iteminfo];
    VectorCopy(bestitem->goalorigin, goal.origin);
    VectorCopy(iteminfo->mins, goal.mins);
    VectorCopy(iteminfo->maxs, goal.maxs);
    goal.areanum = bestitem->goalareanum;
    goal.entitynum = bestitem->entitynum;
    goal.number = bestitem->number;
    goal.flags = GFL_ITEM;
    goal.iteminfo = bestitem->iteminfo;
    avoidtime = iteminfo->respawntime * 0.5;
    if (avoidtime < AVOID_MINIMUM_TIME) avoidtime = AVOID_DEFAULT_TIME;
    if (bestitem->timeout) avoidtime = AVOID_DROPPED_TIME;
    BotAddToAvoidGoals(gs, bestitem->number, avoidtime);
    BotPushGoal(goalstate, &goal);
    return 1;
}

int BotChooseNBGItem(int goalstate, vec3_t origin, int *inventory, int travelflags, bot_goal_t *ltg, float maxtime)
{
    int areanum, t, weightnum, ltg_time;
    float weight, bestweight, avoidtime;
    iteminfo_t *iteminfo;
    itemconfig_t *ic;
    levelitem_t *li, *bestitem;
    bot_goal_t goal;
    bot_goalstate_t *gs;

    gs = BotGoalStateFromHandle(goalstate);
    if (!gs) return 0;
    if (!gs->itemweightconfig) return 0;
    areanum = BotReachabilityArea(origin, gs->client);
    if (!areanum || !AAS_AreaReachability(areanum)) {
        areanum = gs->lastreachabilityarea;
    }
    gs->lastreachabilityarea = areanum;
    if (!areanum) return 0;
    if (ltg) ltg_time = AAS_AreaTravelTimeToGoalArea(areanum, origin, ltg->areanum, travelflags);
    else ltg_time = 99999;
    ic = itemconfig;
    if (!itemconfig) return 0;
    bestweight = 0;
    bestitem = (void *)0;
    memset(&goal, 0, sizeof(bot_goal_t));
    for (li = levelitems; li; li = li->next) {
        if (botlibGametype == GT_SINGLE_PLAYER) {
            if (li->notsingle) continue;
        } else if (botlibGametype >= GT_TEAM) {
            if (li->notteam) continue;
        } else {
            if (li->notfree) continue;
        }
        if (!li->goalareanum) continue;
        iteminfo = &ic->iteminfo[li->iteminfo];
        weightnum = gs->itemweightindex[iteminfo->number];
        if (weightnum < 0) continue;
        if (BotAvoidGoalTime(goalstate, li->number) > 0) continue;
        weight = FuzzyWeightUndecided(inventory, gs->itemweightconfig, weightnum);
        if (li->timeout) weight += 1000;
        if (weight > 0) {
            t = AAS_AreaTravelTimeToGoalArea(areanum, origin, li->goalareanum, travelflags);
            if (t > 0 && t < maxtime) {
                weight /= (float)t * TRAVELTIME_SCALE;
                if (weight > bestweight) {
                    t = 0;
                    if (ltg && !li->timeout) {
                        t = AAS_AreaTravelTimeToGoalArea(li->goalareanum, li->goalorigin, ltg->areanum, travelflags);
                    }
                    if (t <= ltg_time) {
                        bestweight = weight;
                        bestitem = li;
                    }
                }
            }
        }
    }
    if (!bestitem) return 0;
    iteminfo = &ic->iteminfo[bestitem->iteminfo];
    VectorCopy(bestitem->goalorigin, goal.origin);
    VectorCopy(iteminfo->mins, goal.mins);
    VectorCopy(iteminfo->maxs, goal.maxs);
    goal.areanum = bestitem->goalareanum;
    goal.entitynum = bestitem->entitynum;
    goal.number = bestitem->number;
    goal.flags = GFL_ITEM;
    goal.iteminfo = bestitem->iteminfo;
    avoidtime = iteminfo->respawntime * 0.5;
    if (avoidtime < AVOID_MINIMUM_TIME) avoidtime = AVOID_DEFAULT_TIME;
    if (bestitem->timeout) avoidtime = AVOID_DROPPED_TIME;
    BotAddToAvoidGoals(gs, bestitem->number, avoidtime);
    BotPushGoal(goalstate, &goal);
    return 1;
}

int BotTouchingGoal(vec3_t origin, bot_goal_t *goal)
{
    int i;
    vec3_t boxmins, boxmaxs;
    vec3_t absmins, absmaxs;
    vec3_t safety_maxs = {0, 0, 0};
    vec3_t safety_mins = {0, 0, 0};

    AAS_PresenceTypeBoundingBox(PRESENCE_NORMAL, boxmins, boxmaxs);
    VectorSubtract(goal->mins, boxmaxs, absmins);
    VectorSubtract(goal->maxs, boxmins, absmaxs);
    VectorAdd(absmins, goal->origin, absmins);
    VectorAdd(absmaxs, goal->origin, absmaxs);
    VectorSubtract(absmaxs, safety_maxs, absmaxs);
    VectorSubtract(absmins, safety_mins, absmins);
    for (i = 0; i < 3; i++) {
        if (origin[i] < absmins[i] || origin[i] > absmaxs[i]) return 0;
    }
    return 1;
}

int BotItemGoalInVisButNotVisible(int viewer, vec3_t eye, vec3_t viewangles, bot_goal_t *goal)
{
    aas_entityinfo_t entinfo;
    bsp_trace_t trace;
    vec3_t middle;

    (void)viewangles;
    if (!(goal->flags & GFL_ITEM)) return 0;
    VectorAdd(goal->mins, goal->mins, middle);
    VectorScale(middle, 0.5, middle);
    VectorAdd(goal->origin, middle, middle);
    trace = AAS_Trace(eye, (void *)0, (void *)0, middle, viewer, CONTENTS_SOLID);
    if (trace.fraction >= 1) {
        if (goal->entitynum <= 0) return 0;
        AAS_EntityInfo(goal->entitynum, &entinfo);
        if (entinfo.ltime < AAS_Time() - 0.5) return 1;
    }
    return 0;
}

void BotResetGoalState(int goalstate)
{
    bot_goalstate_t *gs;

    gs = BotGoalStateFromHandle(goalstate);
    if (!gs) return;
    memset(gs->goalstack, 0, MAX_GOALSTACK * sizeof(bot_goal_t));
    gs->goalstacktop = 0;
    BotResetAvoidGoals(goalstate);
}

int BotLoadItemWeights(int goalstate, char *filename)
{
    bot_goalstate_t *gs;

    gs = BotGoalStateFromHandle(goalstate);
    if (!gs) return BLERR_CANNOTLOADITEMWEIGHTS;
    gs->itemweightconfig = ReadWeightConfig(filename);
    if (!gs->itemweightconfig) {
        BotImport_Print(PRT_FATAL, "couldn't load weights\n");
        return BLERR_CANNOTLOADITEMWEIGHTS;
    }
    if (!itemconfig) return BLERR_CANNOTLOADITEMWEIGHTS;
    gs->itemweightindex = ItemWeightIndex(gs->itemweightconfig, itemconfig);
    return BLERR_NOERROR;
}

void BotFreeItemWeights(int goalstate)
{
    bot_goalstate_t *gs;

    gs = BotGoalStateFromHandle(goalstate);
    if (!gs) return;
    if (gs->itemweightconfig) FreeWeightConfig(gs->itemweightconfig);
    if (gs->itemweightindex) FreeMemory(gs->itemweightindex);
}

int BotAllocGoalState(int client)
{
    int i;

    for (i = 1; i <= MAX_CLIENTS; i++) {
        if (!botgoalstates[i]) {
            botgoalstates[i] = GetClearedMemory(sizeof(bot_goalstate_t));
            botgoalstates[i]->client = client;
            return i;
        }
    }
    return 0;
}

void BotFreeGoalState(int handle)
{
    if (handle <= 0 || handle > MAX_CLIENTS) {
        BotImport_Print(PRT_FATAL, "goal state handle %d out of range\n", handle);
        return;
    }
    if (!botgoalstates[handle]) {
        BotImport_Print(PRT_FATAL, "invalid goal state handle %d\n", handle);
        return;
    }
    BotFreeItemWeights(handle);
    FreeMemory(botgoalstates[handle]);
    botgoalstates[handle] = (void *)0;
}

int BotSetupGoalAI(void)
{
    char *filename;

    botlibGametype = LibVarValue("g_gametype", "0");
    filename = LibVarString("itemconfig", "items.c");
    itemconfig = LoadItemConfig(filename);
    if (!itemconfig) {
        BotImport_Print(PRT_FATAL, "couldn't load item config\n");
        return BLERR_CANNOTLOADITEMCONFIG;
    }
    return BLERR_NOERROR;
}

void BotShutdownGoalAI(void)
{
    int i;

    if (itemconfig) FreeMemory(itemconfig);
    itemconfig = (void *)0;
    if (levelitemheap) FreeMemory(levelitemheap);
    levelitemheap = (void *)0;
    freelevelitems = (void *)0;
    levelitems = (void *)0;
    numlevelitems = 0;
    BotFreeInfoEntities();
    for (i = 1; i <= MAX_CLIENTS; i++) {
        if (botgoalstates[i]) {
            BotFreeGoalState(i);
        }
    }
}
