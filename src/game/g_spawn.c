/* g_spawn.c; the DC build keeps spawn strings in a 6 KB pool and reads entity tokens itself. */
#define strcmp _builtin_strcmp
#define NULL ((void *)0)
#define MAX_SPAWN_VARS 64
#define MAX_SPAWN_VARS_CHARS 2048
#define MAX_TOKEN_CHARS 1024
#define MAX_GENTITIES 1024
#define ENTITYNUM_WORLD (MAX_GENTITIES - 2)
#define NEW_STRING_POOL 0x1800
#define GT_SINGLE_PLAYER 2
#define GT_TEAM 3
#define GT_CTF 4
#define IT_TEAM 7
#define CS_MUSIC 2
#define CS_MESSAGE 3
#define CS_MOTD 4
#define CS_WARMUP 5
#define CS_GAME_VERSION 12
#define CS_LEVEL_START_TIME 13
#define GAME_VERSION "baseq3-1"
#ifdef __GNUC__
/* Host build only: GCC rejects a pointer cast in a constant initializer. */
#define FOFS(x) ((int)__builtin_offsetof(gentity_t, x))
#else
#define FOFS(x) ((int)&(((gentity_t *)0)->x))
#endif
#define VectorCopy(a, b) ((b)[0] = (a)[0], (b)[1] = (a)[1], (b)[2] = (a)[2])

typedef float vec_t;
typedef vec_t vec3_t[3];
typedef enum {qfalse, qtrue} qboolean;
typedef unsigned char byte;

typedef struct cvar_s {
    char *name;
    char *string;
    char *resetString;
    char *latchedString;
    int flags;
    qboolean modified;
    int modificationCount;
    float value;
    int integer;
} cvar_t;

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
    trajectory_t apos;
    int time;
    int time2;
    vec3_t origin;
    vec3_t origin2;
    vec3_t angles;
    char pad1[0x198 - 0x80];
} entityState_t;

typedef struct {
    int linked;
    int linkcount;
    int svFlags;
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
    void *client;
    qboolean inuse;
    char *classname;
    int spawnflags;
    qboolean neverFree;
    int flags;
    char *model;
    char *model2;
    char pad1[0x270 - 0x218];
    char *message;
    char pad2[0x27c - 0x274];
    char *target;
    char *targetname;
    char *team;
    char pad3[0x28c - 0x288];
    float speed;
    char pad4[0x2c8 - 0x290];
    int health;
    qboolean takedamage;
    int damage;
    char pad5[0x2e4 - 0x2d4];
    int count;
    char pad6[0x308 - 0x2e8];
    float wait;
    float random;
    char pad7[0x318 - 0x310];
};

typedef struct {
    char pad1[0x10];
    int warmupTime;
    char pad2[0x28 - 0x14];
    int startTime;
    char pad3[0x484 - 0x2c];
    qboolean spawning;
    int numSpawnVars;
    char *spawnVars[MAX_SPAWN_VARS][2];
    int numSpawnVarChars;
    char spawnVarChars[MAX_SPAWN_VARS_CHARS];
} level_locals_t;

typedef struct gitem_s {
    char *classname;
    char pad1[36 - 4];
    int giType;
    char pad2[52 - 40];
} gitem_t;

typedef enum {
    F_INT,
    F_FLOAT,
    F_LSTRING,
    F_GSTRING,
    F_VECTOR,
    F_ANGLEHACK,
    F_ENTITY,
    F_ITEM,
    F_CLIENT,
    F_IGNORE
} fieldtype_t;

typedef struct {
    char *name;
    int ofs;
    fieldtype_t type;
    int flags;
} field_t;

typedef struct {
    char *name;
    void (*spawn)(gentity_t *ent);
} spawn_t;

extern level_locals_t level;
extern gentity_t g_entities[];
extern gitem_t bg_itemlist[];
extern cvar_t *g_gametype;
extern cvar_t *g_motd;
extern cvar_t *g_restarted;
extern int g_warmupStarted;
extern char *svEntityParsePoint;

int strcmp(const char *, const char *);
unsigned long strlen(const char *);
int Q_stricmp(const char *s1, const char *s2);
void Q_strncpyz(char *dest, const char *src, int destsize);
float atof(const char *s);
int atoi(const char *s);
int sscanf(const char *s, const char *format, ...);
char *va(char *format, ...);
void Com_Memcpy(void *dest, const void *src, int count);
char *COM_Parse(char **data_p);
void G_Error(const char *fmt, ...);
void Com_DPrintf(const char *fmt, ...);
void SV_SetConfigstring(int num, const char *string);
void Cvar_Set(const char *var_name, const char *value);
void G_SpawnItem(gentity_t *ent, gitem_t *item);
gentity_t *G_Spawn(void);
void G_FreeEntity(gentity_t *ed);

void SP_info_player_start(gentity_t *ent);
void SP_info_player_deathmatch(gentity_t *ent);
void SP_info_player_intermission(gentity_t *ent);
void SP_func_plat(gentity_t *ent);
void SP_func_static(gentity_t *ent);
void SP_func_rotating(gentity_t *ent);
void SP_func_bobbing(gentity_t *ent);
void SP_func_pendulum(gentity_t *ent);
void SP_func_button(gentity_t *ent);
void SP_func_door(gentity_t *ent);
void SP_func_train(gentity_t *ent);
void SP_func_timer(gentity_t *self);
void SP_trigger_always(gentity_t *ent);
void SP_trigger_multiple(gentity_t *ent);
void SP_trigger_push(gentity_t *ent);
void SP_trigger_teleport(gentity_t *ent);
void SP_trigger_hurt(gentity_t *ent);
void SP_target_remove_powerups(gentity_t *ent);
void SP_target_give(gentity_t *ent);
void SP_target_delay(gentity_t *ent);
void SP_target_speaker(gentity_t *ent);
void SP_target_print(gentity_t *ent);
void SP_target_laser(gentity_t *self);
void SP_target_score(gentity_t *ent);
void SP_target_teleporter(gentity_t *ent);
void SP_target_relay(gentity_t *ent);
void SP_target_kill(gentity_t *ent);
void SP_target_position(gentity_t *ent);
void SP_target_location(gentity_t *ent);
void SP_target_push(gentity_t *ent);
void SP_light(gentity_t *self);
void SP_info_null(gentity_t *self);
void SP_info_notnull(gentity_t *self);
void SP_info_camp(gentity_t *self);
void SP_path_corner(gentity_t *self);
void SP_misc_teleporter_dest(gentity_t *self);
void SP_misc_model(gentity_t *ent);
void SP_misc_portal_camera(gentity_t *ent);
void SP_misc_portal_surface(gentity_t *ent);
void SP_shooter_rocket(gentity_t *ent);
void SP_shooter_plasma(gentity_t *ent);
void SP_shooter_grenade(gentity_t *ent);
void SP_team_CTF_redplayer(gentity_t *ent);
void SP_team_CTF_blueplayer(gentity_t *ent);
void SP_team_CTF_redspawn(gentity_t *ent);
void SP_team_CTF_bluespawn(gentity_t *ent);

static char newStringPool[NEW_STRING_POOL];
static char *newStringPoint;
static char *savedStringPoint;

qboolean G_SpawnString(const char *key, const char *defaultString, char **out)
{
    int i;

    if (!level.spawning) {
        *out = (char *)defaultString;
    }

    for (i = 0; i < level.numSpawnVars; i++) {
        if (!strcmp(key, level.spawnVars[i][0])) {
            *out = level.spawnVars[i][1];
            return qtrue;
        }
    }

    *out = (char *)defaultString;
    return qfalse;
}

qboolean G_SpawnFloat(const char *key, const char *defaultString, float *out)
{
    char *s;
    qboolean present;

    present = G_SpawnString(key, defaultString, &s);
    *out = atof(s);
    return present;
}

qboolean G_SpawnInt(const char *key, const char *defaultString, int *out)
{
    char *s;
    qboolean present;

    present = G_SpawnString(key, defaultString, &s);
    *out = atoi(s);
    return present;
}

qboolean G_SpawnVector(const char *key, const char *defaultString, float *out)
{
    char *s;
    qboolean present;

    present = G_SpawnString(key, defaultString, &s);
    sscanf(s, "%f %f %f", &out[0], &out[1], &out[2]);
    return present;
}

field_t fields[] = {
    {"classname", FOFS(classname), F_LSTRING, 0},
    {"origin", FOFS(s.origin), F_VECTOR, 0},
    {"model", FOFS(model), F_LSTRING, 0},
    {"model2", FOFS(model2), F_LSTRING, 0},
    {"spawnflags", FOFS(spawnflags), F_INT, 0},
    {"speed", FOFS(speed), F_FLOAT, 0},
    {"target", FOFS(target), F_LSTRING, 0},
    {"targetname", FOFS(targetname), F_LSTRING, 0},
    {"message", FOFS(message), F_LSTRING, 0},
    {"team", FOFS(team), F_LSTRING, 0},
    {"wait", FOFS(wait), F_FLOAT, 0},
    {"random", FOFS(random), F_FLOAT, 0},
    {"count", FOFS(count), F_INT, 0},
    {"health", FOFS(health), F_INT, 0},
    {"light", 0, F_IGNORE, 0},
    {"dmg", FOFS(damage), F_INT, 0},
    {"angles", FOFS(s.angles), F_VECTOR, 0},
    {"angle", FOFS(s.angles), F_ANGLEHACK, 0},
    {NULL, 0, F_INT, 0}
};

spawn_t spawns[] = {
    {"info_player_start", SP_info_player_start},
    {"info_player_deathmatch", SP_info_player_deathmatch},
    {"info_player_intermission", SP_info_player_intermission},
    {"info_null", SP_info_null},
    {"info_notnull", SP_info_notnull},
    {"info_camp", SP_info_camp},
    {"func_plat", SP_func_plat},
    {"func_button", SP_func_button},
    {"func_door", SP_func_door},
    {"func_static", SP_func_static},
    {"func_rotating", SP_func_rotating},
    {"func_bobbing", SP_func_bobbing},
    {"func_pendulum", SP_func_pendulum},
    {"func_train", SP_func_train},
    {"func_group", SP_info_null},
    {"func_timer", SP_func_timer},
    {"trigger_always", SP_trigger_always},
    {"trigger_multiple", SP_trigger_multiple},
    {"trigger_push", SP_trigger_push},
    {"trigger_teleport", SP_trigger_teleport},
    {"trigger_hurt", SP_trigger_hurt},
    {"target_give", SP_target_give},
    {"target_remove_powerups", SP_target_remove_powerups},
    {"target_delay", SP_target_delay},
    {"target_speaker", SP_target_speaker},
    {"target_print", SP_target_print},
    {"target_laser", SP_target_laser},
    {"target_score", SP_target_score},
    {"target_teleporter", SP_target_teleporter},
    {"target_relay", SP_target_relay},
    {"target_kill", SP_target_kill},
    {"target_position", SP_target_position},
    {"target_location", SP_target_location},
    {"target_push", SP_target_push},
    {"light", SP_light},
    {"path_corner", SP_path_corner},
    {"misc_teleporter_dest", SP_misc_teleporter_dest},
    {"misc_model", SP_misc_model},
    {"misc_portal_surface", SP_misc_portal_surface},
    {"misc_portal_camera", SP_misc_portal_camera},
    {"shooter_rocket", SP_shooter_rocket},
    {"shooter_grenade", SP_shooter_grenade},
    {"shooter_plasma", SP_shooter_plasma},
    {"team_CTF_redplayer", SP_team_CTF_redplayer},
    {"team_CTF_blueplayer", SP_team_CTF_blueplayer},
    {"team_CTF_redspawn", SP_team_CTF_redspawn},
    {"team_CTF_bluespawn", SP_team_CTF_bluespawn},
    {NULL, NULL}
};

qboolean G_CallSpawn(gentity_t *ent)
{
    spawn_t *s;
    gitem_t *item;

    if (!ent->classname) {
        Com_DPrintf("G_CallSpawn: NULL classname\n");
        return qfalse;
    }

    for (item = bg_itemlist + 1; item->classname; item++) {
        if (!strcmp(item->classname, ent->classname)) {
            if (item->giType == IT_TEAM && g_gametype->integer != GT_CTF) {
                return qfalse;
            }
            G_SpawnItem(ent, item);
            return qtrue;
        }
    }

    for (s = spawns; s->name; s++) {
        if (!strcmp(s->name, ent->classname)) {
            s->spawn(ent);
            return qtrue;
        }
    }
    Com_DPrintf("%s doesn't have a spawn function\n", ent->classname);
    return qfalse;
}

char *G_NewString(const char *string)
{
    char *newb, *new_p;
    int i, l;

    l = strlen(string) + 1;

    if (newStringPoint - newStringPool + l > NEW_STRING_POOL) {
        G_Error("G_NewString: failed on %d bytes\n", l);
    }
    newb = newStringPoint;
    newStringPoint += l;

    new_p = newb;

    for (i = 0; i < l; i++) {
        if (string[i] == '\\' && i < l - 1) {
            i++;
            if (string[i] == 'n') {
                *new_p++ = '\n';
            } else {
                *new_p++ = '\\';
            }
        } else {
            *new_p++ = string[i];
        }
    }

    return newb;
}

void G_ParseField(const char *key, const char *value, gentity_t *ent)
{
    field_t *f;
    byte *b;
    float v;
    vec3_t vec;

    for (f = fields; f->name; f++) {
        if (!Q_stricmp(f->name, key)) {
            b = (byte *)ent;

            switch (f->type) {
            case F_LSTRING:
                *(char **)(b + f->ofs) = G_NewString(value);
                break;
            case F_VECTOR:
                sscanf(value, "%f %f %f", &vec[0], &vec[1], &vec[2]);
                ((float *)(b + f->ofs))[0] = vec[0];
                ((float *)(b + f->ofs))[1] = vec[1];
                ((float *)(b + f->ofs))[2] = vec[2];
                break;
            case F_INT:
                *(int *)(b + f->ofs) = atoi(value);
                break;
            case F_FLOAT:
                *(float *)(b + f->ofs) = atof(value);
                break;
            case F_ANGLEHACK:
                v = atof(value);
                ((float *)(b + f->ofs))[0] = 0;
                ((float *)(b + f->ofs))[1] = v;
                ((float *)(b + f->ofs))[2] = 0;
                break;
            default:
            case F_IGNORE:
                break;
            }
            return;
        }
    }
}

void G_SpawnGEntityFromSpawnVars(void)
{
    int i;
    gentity_t *ent;

    savedStringPoint = newStringPoint;
    ent = G_Spawn();

    for (i = 0; i < level.numSpawnVars; i++) {
        G_ParseField(level.spawnVars[i][0], level.spawnVars[i][1], ent);
    }

    if (g_gametype->integer == GT_SINGLE_PLAYER) {
        G_SpawnInt("notsingle", "0", &i);
        if (i) {
            G_FreeEntity(ent);
            goto done;
        }
    }
    if (g_gametype->integer >= GT_TEAM) {
        G_SpawnInt("notteam", "0", &i);
        if (i) {
            G_FreeEntity(ent);
            goto done;
        }
    } else {
        G_SpawnInt("notfree", "0", &i);
        if (i) {
            G_FreeEntity(ent);
            goto done;
        }
    }

    VectorCopy(ent->s.origin, ent->s.pos.trBase);
    VectorCopy(ent->s.origin, ent->r.currentOrigin);

    if (!G_CallSpawn(ent)) {
        G_FreeEntity(ent);
    }
done:
    if (!ent->inuse) {
        newStringPoint = savedStringPoint;
    }
}

char *G_AddSpawnVarToken(const char *string)
{
    int l;
    char *dest;

    l = strlen(string);
    if (level.numSpawnVarChars + l + 1 > MAX_SPAWN_VARS_CHARS) {
        G_Error("G_AddSpawnVarToken: MAX_SPAWN_VARS");
    }

    dest = level.spawnVarChars + level.numSpawnVarChars;
    Com_Memcpy(dest, string, l + 1);

    level.numSpawnVarChars += l + 1;

    return dest;
}

qboolean SV_GetEntityToken(char *buffer, int bufferSize)
{
    const char *s;

    s = COM_Parse(&svEntityParsePoint);
    Q_strncpyz(buffer, s, bufferSize);
    if (!svEntityParsePoint && !s[0]) {
        return qfalse;
    }
    return qtrue;
}

qboolean G_ParseSpawnVars(void)
{
    char keyname[MAX_TOKEN_CHARS];
    char com_token[MAX_TOKEN_CHARS];

    level.numSpawnVars = 0;
    level.numSpawnVarChars = 0;

    if (!SV_GetEntityToken(com_token, sizeof(com_token))) {
        return qfalse;
    }
    if (com_token[0] != '{') {
        G_Error("G_ParseSpawnVars: found %s when expecting {", com_token);
    }

    while (1) {
        if (!SV_GetEntityToken(keyname, sizeof(keyname))) {
            G_Error("G_ParseSpawnVars: EOF without closing brace");
        }

        if (keyname[0] == '}') {
            break;
        }

        if (!SV_GetEntityToken(com_token, sizeof(com_token))) {
            G_Error("G_ParseSpawnVars: EOF without closing brace");
        }

        if (com_token[0] == '}') {
            G_Error("G_ParseSpawnVars: closing brace without data");
        }
        if (level.numSpawnVars == MAX_SPAWN_VARS) {
            G_Error("G_ParseSpawnVars: MAX_SPAWN_VARS");
        }
        level.spawnVars[level.numSpawnVars][0] = G_AddSpawnVarToken(keyname);
        level.spawnVars[level.numSpawnVars][1] = G_AddSpawnVarToken(com_token);
        level.numSpawnVars++;
    }

    return qtrue;
}

void SP_worldspawn(void)
{
    char *s;

    G_SpawnString("classname", "", &s);
    if (Q_stricmp(s, "worldspawn")) {
        G_Error("SP_worldspawn: The first entity isn't 'worldspawn'");
    }

    SV_SetConfigstring(CS_GAME_VERSION, GAME_VERSION);

    SV_SetConfigstring(CS_LEVEL_START_TIME, va("%i", level.startTime));

    G_SpawnString("music", "", &s);
    SV_SetConfigstring(CS_MUSIC, s);

    G_SpawnString("message", "", &s);
    SV_SetConfigstring(CS_MESSAGE, s);

    SV_SetConfigstring(CS_MOTD, g_motd->string);

    g_entities[ENTITYNUM_WORLD].s.number = ENTITYNUM_WORLD;
    g_entities[ENTITYNUM_WORLD].classname = "worldspawn";

    SV_SetConfigstring(CS_WARMUP, "");
    if (g_restarted->integer) {
        Cvar_Set("g_restarted", "0");
        level.warmupTime = 0;
    } else {
        g_warmupStarted = 0;
    }
}

void G_SpawnEntitiesFromString(void)
{
    newStringPoint = newStringPool;
    level.spawning = qtrue;
    level.numSpawnVars = 0;

    if (!G_ParseSpawnVars()) {
        G_Error("SpawnEntities: no entities");
    }
    SP_worldspawn();

    while (G_ParseSpawnVars()) {
        G_SpawnGEntityFromSpawnVars();
    }

    level.spawning = qfalse;
}
