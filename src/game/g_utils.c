/* g_utils.c; the DC build has 4 clients and no G_EntitiesFree or target shader remap. */
#define strcmp _builtin_strcmp
#define NULL ((void *)0)
#define MAX_STRING_CHARS 1024
#define MAX_CLIENTS 4
#define MAX_GENTITIES 1024
#define ENTITYNUM_NONE (MAX_GENTITIES - 1)
#define ENTITYNUM_MAX_NORMAL (MAX_GENTITIES - 2)
#define CS_MODELS 32
#define MAX_MODELS 256
#define MAX_SOUNDS 256
#define CS_SOUNDS (CS_MODELS + MAX_MODELS)
#define CON_CONNECTED 2
#define MAXCHOICES 32
#define ET_EVENTS 12
#define TR_STATIONARY 0
#define EV_EVENT_BIT1 0x00000100
#define EV_EVENT_BITS (0x00000100 | 0x00000200)
#define EV_GENERAL_SOUND 45
#define DAMAGE_NO_PROTECTION 0x00000020
#define MOD_TELEFRAG 18
#define YAW 1
#define PITCH 0
#define M_PI 3.14159265358979323846
#define FOFS(x) ((int)(long)&(((gentity_t *)0)->x))
#define VectorCopy(a, b) ((b)[0] = (a)[0], (b)[1] = (a)[1], (b)[2] = (a)[2])
#define VectorClear(a) ((a)[0] = (a)[1] = (a)[2] = 0)
#define VectorAdd(a, b, c) ((c)[0] = (a)[0] + (b)[0], (c)[1] = (a)[1] + (b)[1], (c)[2] = (a)[2] + (b)[2])
#define SnapVector(v) {v[0] = ((int)(v[0])); v[1] = ((int)(v[1])); v[2] = ((int)(v[2]));}

typedef float vec_t;
typedef vec_t vec3_t[3];
typedef enum {qfalse, qtrue} qboolean;
typedef unsigned char byte;

typedef struct {
    int commandTime;
    int pm_type;
    int bobCycle;
    int pm_flags;
    int pm_time;
    vec3_t origin;
    char pad1[0x80 - 0x20];
    int externalEvent;
    int externalEventParm;
    int externalEventTime;
} playerState_t;

typedef struct {
    playerState_t ps;
    char pad1[0x1bc - sizeof(playerState_t)];
    int connected;
    char pad2[0x244 - 0x1c0];
    int sessionTeam;
    char pad3[0x2c0 - 0x248];
} gclient_t;

typedef struct {
    int trType;
    int trTime;
    int trDuration;
    vec3_t trBase;
    vec3_t trDelta;
} trajectory_t;

typedef struct {
    int number;
    int eType;
    int eFlags;
    trajectory_t pos;
    char pad1[0xb4 - 0x30];
    int event;
    int eventParm;
    char pad2[0x194 - 0xbc];
} entityState_t;

typedef struct {
    int linked;
    int linkcount;
    int svFlags;
    int singleClient;
    qboolean bmodel;
    vec3_t mins, maxs;
    int contents;
    vec3_t absmin, absmax;
    vec3_t currentOrigin;
    vec3_t currentAngles;
    int ownerNum;
} entityShared_t;

typedef struct gentity_s gentity_t;

struct gentity_s {
    entityState_t s;
    entityShared_t r;
    gclient_t *client;
    qboolean inuse;
    char *classname;
    int spawnflags;
    qboolean neverFree;
    int flags;
    char *model;
    char *model2;
    int freetime;
    int eventTime;
    qboolean freeAfterEvent;
    char pad1[0x27c - 0x224];
    char *target;
    char *targetname;
    char pad2[0x2b0 - 0x284];
    void (*use)(gentity_t *self, gentity_t *other, gentity_t *activator);
    char pad3[0x318 - 0x2b4];
};

typedef struct {
    gclient_t *clients;
    gentity_t *gentities;
    int gentitySize;
    int num_entities;
    int warmupTime;
    int logFile;
    int maxclients;
    int framenum;
    int time;
    int previousTime;
    int startTime;
} level_locals_t;

extern level_locals_t level;
extern gentity_t g_entities[];

int strcmp(const char *, const char *);
void *memset(void *, int, unsigned long);
int rand(void);
int Q_stricmp(const char *s1, const char *s2);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
char *va(char *format, ...);
int VectorCompare(const vec3_t v1, const vec3_t v2);
void AngleVectors(const vec3_t angles, vec3_t forward, vec3_t right, vec3_t up);
float fn_8c0b7198(float y, float x);
void G_Error(const char *fmt, ...);
void Com_DPrintf(const char *fmt, ...);
void SV_GetConfigstring(int num, char *buffer, int bufferSize);
void SV_SetConfigstring(int num, const char *string);
void SV_GameSendServerCommand(int clientNum, const char *text);
void SV_LocateGameData(gentity_t *gEnts, int numGEntities, int sizeofGEntity_t, playerState_t *clients, int sizeofGClient);
void SV_UnlinkEntity(gentity_t *ent);
void SV_LinkEntity(gentity_t *ent);
int SV_AreaEntities(const vec3_t mins, const vec3_t maxs, int *list, int maxcount);
void G_Damage(gentity_t *targ, gentity_t *inflictor, gentity_t *attacker, vec3_t dir, vec3_t point, int damage, int dflags, int mod);
void BG_AddPredictableEventToPlayerstate(int newEvent, int eventParm, playerState_t *ps);
void G_InitGentity(gentity_t *e);
gentity_t *G_Spawn(void);
void G_SetOrigin(gentity_t *ent, vec3_t origin);
gentity_t *G_TempEntity(vec3_t origin, int event);
gentity_t *G_Find(gentity_t *from, int fieldofs, const char *match);

int G_FindConfigstringIndex(char *name, int start, int max, qboolean create)
{
    int i;
    char s[MAX_STRING_CHARS];

    if (!name || !name[0]) {
        return 0;
    }

    for (i = 1; i < max; i++) {
        SV_GetConfigstring(start + i, s, sizeof(s));
        if (!s[0]) {
            break;
        }
        if (!strcmp(s, name)) {
            return i;
        }
    }

    if (!create) {
        return 0;
    }

    if (i == max) {
        G_Error("G_FindConfigstringIndex: overflow");
    }

    SV_SetConfigstring(start + i, name);

    return i;
}

int G_ModelIndex(char *name)
{
    return G_FindConfigstringIndex(name, CS_MODELS, MAX_MODELS, qtrue);
}

int G_SoundIndex(char *name)
{
    return G_FindConfigstringIndex(name, CS_SOUNDS, MAX_SOUNDS, qtrue);
}

void G_TeamCommand(int team, char *cmd)
{
    int i;

    for (i = 0; i < level.maxclients; i++) {
        if (level.clients[i].connected == CON_CONNECTED) {
            if (level.clients[i].sessionTeam == team) {
                SV_GameSendServerCommand(i, va("%s", cmd));
            }
        }
    }
}

gentity_t *G_Find(gentity_t *from, int fieldofs, const char *match)
{
    char *s;

    if (!from)
        from = g_entities;
    else
        from++;

    for (; from < &g_entities[level.num_entities]; from++) {
        if (!from->inuse)
            continue;
        s = *(char **)((byte *)from + fieldofs);
        if (!s)
            continue;
        if (!Q_stricmp(s, match))
            return from;
    }

    return NULL;
}

gentity_t *G_PickTarget(char *targetname)
{
    gentity_t *ent = NULL;
    int num_choices = 0;
    gentity_t *choice[MAXCHOICES];

    if (!targetname) {
        Com_DPrintf("G_PickTarget called with NULL targetname\n");
        return NULL;
    }

    while (1) {
        ent = G_Find(ent, FOFS(targetname), targetname);
        if (!ent)
            break;
        choice[num_choices++] = ent;
        if (num_choices == MAXCHOICES)
            break;
    }

    if (!num_choices) {
        Com_DPrintf("G_PickTarget: target %s not found\n", targetname);
        return NULL;
    }

    return choice[rand() % num_choices];
}

void G_UseTargets(gentity_t *ent, gentity_t *activator)
{
    gentity_t *t;

    if (!ent) {
        return;
    }

    if (!ent->target) {
        return;
    }

    t = NULL;
    while ((t = G_Find(t, FOFS(targetname), ent->target)) != NULL) {
        if (t == ent) {
            Com_DPrintf("WARNING: Entity used itself.\n");
        } else {
            if (t->use) {
                t->use(t, ent, activator);
            }
        }
        if (!ent->inuse) {
            Com_DPrintf("entity was removed while using targets\n");
            return;
        }
    }
}

float *tv(float x, float y, float z)
{
    static int index;
    static vec3_t vecs[8];
    float *v;

    v = vecs[index];
    index = (index + 1) & 7;

    v[0] = x;
    v[1] = y;
    v[2] = z;

    return v;
}

char *vtos(const vec3_t v)
{
    static int index;
    static char str[8][32];
    char *s;

    s = str[index];
    index = (index + 1) & 7;

    Com_sprintf(s, 32, "(%i %i %i)", (int)v[0], (int)v[1], (int)v[2]);

    return s;
}

static vec3_t VEC_UP = {0, -1, 0};
static vec3_t MOVEDIR_UP = {0, 0, 1};
static vec3_t VEC_DOWN = {0, -2, 0};
static vec3_t MOVEDIR_DOWN = {0, 0, -1};

void G_SetMovedir(vec3_t angles, vec3_t movedir)
{
    if (VectorCompare(angles, VEC_UP)) {
        VectorCopy(MOVEDIR_UP, movedir);
    } else if (VectorCompare(angles, VEC_DOWN)) {
        VectorCopy(MOVEDIR_DOWN, movedir);
    } else {
        AngleVectors(angles, movedir, NULL, NULL);
    }
    VectorClear(angles);
}

float vectoyaw(const vec3_t vec)
{
    float yaw;

    if (vec[YAW] == 0 && vec[PITCH] == 0) {
        yaw = 0;
    } else {
        if (vec[PITCH]) {
            yaw = (fn_8c0b7198(vec[YAW], vec[PITCH]) * 180 / M_PI);
        } else if (vec[YAW] > 0) {
            yaw = 90;
        } else {
            yaw = 270;
        }
        if (yaw < 0) {
            yaw += 360;
        }
    }

    return yaw;
}

void G_InitGentity(gentity_t *e)
{
    e->inuse = qtrue;
    e->classname = "noclass";
    e->s.number = e - g_entities;
    e->r.ownerNum = ENTITYNUM_NONE;
}

gentity_t *G_Spawn(void)
{
    int i, force;
    gentity_t *e;

    e = NULL;
    i = 0;
    for (force = 0; force < 2; force++) {
        e = &g_entities[MAX_CLIENTS];
        for (i = MAX_CLIENTS; i < level.num_entities; i++, e++) {
            if (e->inuse) {
                continue;
            }
            if (!force && e->freetime > level.startTime + 2000 && level.time - e->freetime < 1000) {
                continue;
            }
            G_InitGentity(e);
            return e;
        }
        if (i != MAX_GENTITIES) {
            break;
        }
    }
    if (i == ENTITYNUM_MAX_NORMAL) {
        G_Error("G_Spawn: no free entities");
    }

    level.num_entities++;

    SV_LocateGameData(level.gentities, level.num_entities, sizeof(gentity_t),
                &level.clients[0].ps, sizeof(level.clients[0]));

    G_InitGentity(e);
    return e;
}

void G_FreeEntity(gentity_t *ed)
{
    SV_UnlinkEntity(ed);

    if (ed->neverFree) {
        return;
    }

    memset(ed, 0, sizeof(*ed));
    ed->classname = "freed";
    ed->freetime = level.time;
    ed->inuse = qfalse;
}

gentity_t *G_TempEntity(vec3_t origin, int event)
{
    gentity_t *e;
    vec3_t snapped;

    e = G_Spawn();
    e->s.eType = ET_EVENTS + event;

    e->classname = "tempEntity";
    e->eventTime = level.time;
    e->freeAfterEvent = qtrue;

    VectorCopy(origin, snapped);
    SnapVector(snapped);

    G_SetOrigin(e, snapped);

    SV_LinkEntity(e);

    return e;
}

void G_KillBox(gentity_t *ent)
{
    int i, num;
    int touch[MAX_GENTITIES];
    gentity_t *hit;
    vec3_t mins, maxs;

    VectorAdd(ent->client->ps.origin, ent->r.mins, mins);
    VectorAdd(ent->client->ps.origin, ent->r.maxs, maxs);
    num = SV_AreaEntities(mins, maxs, touch, MAX_GENTITIES);

    for (i = 0; i < num; i++) {
        hit = &g_entities[touch[i]];
        if (!hit->client) {
            continue;
        }

        G_Damage(hit, ent, ent, NULL, NULL,
                    100000, DAMAGE_NO_PROTECTION, MOD_TELEFRAG);
    }
}

void G_AddPredictableEvent(gentity_t *ent, int event, int eventParm)
{
    if (!ent->client) {
        return;
    }
    BG_AddPredictableEventToPlayerstate(event, eventParm, &ent->client->ps);
}

void G_AddEvent(gentity_t *ent, int event, int eventParm)
{
    int bits;

    if (!event) {
        Com_DPrintf("G_AddEvent: zero event added for entity %i\n", ent->s.number);
        return;
    }

    if (ent->client) {
        bits = ent->client->ps.externalEvent & EV_EVENT_BITS;
        bits = (bits + EV_EVENT_BIT1) & EV_EVENT_BITS;
        ent->client->ps.externalEvent = event | bits;
        ent->client->ps.externalEventParm = eventParm;
        ent->client->ps.externalEventTime = level.time;
    } else {
        bits = ent->s.event & EV_EVENT_BITS;
        bits = (bits + EV_EVENT_BIT1) & EV_EVENT_BITS;
        ent->s.event = event | bits;
        ent->s.eventParm = eventParm;
    }
    ent->eventTime = level.time;
}

void G_Sound(gentity_t *ent, int channel, int soundIndex)
{
    gentity_t *te;

    (void)channel;
    te = G_TempEntity(ent->r.currentOrigin, EV_GENERAL_SOUND);
    te->s.eventParm = soundIndex;
}

void G_SetOrigin(gentity_t *ent, vec3_t origin)
{
    VectorCopy(origin, ent->s.pos.trBase);
    ent->s.pos.trType = TR_STATIONARY;
    ent->s.pos.trTime = 0;
    ent->s.pos.trDuration = 0;
    VectorClear(ent->s.pos.trDelta);

    VectorCopy(origin, ent->r.currentOrigin);
}
