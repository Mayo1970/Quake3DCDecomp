/* be_ai_weap.c; the DC build has 16 clients and default limits of 10 weapons and 10 projectiles. */
#ifdef __GNUC__
/* Host build only: the field tables cast an address to int, and SHC takes no wider cast there. */
#pragma GCC diagnostic ignored "-Wpointer-to-int-cast"
#endif
#define strcmp _builtin_strcmp
#define MAX_CLIENTS 16
#define MAX_PATH 64
#define MAX_STRINGFIELD 80
#define PRT_MESSAGE 1
#define PRT_WARNING 2
#define PRT_ERROR 3
#define PRT_FATAL 4
#define FT_INT 2
#define FT_FLOAT 3
#define FT_STRING 4
#define FT_ARRAY 0x0100
#define BLERR_NOERROR 0
#define BLERR_CANNOTLOADWEAPONWEIGHTS 30
#define BLERR_CANNOTLOADWEAPONCONFIG 31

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

typedef struct projectileinfo_s {
    char name[MAX_STRINGFIELD];
    char model[MAX_STRINGFIELD];
    int flags;
    float gravity;
    int damage;
    float radius;
    int visdamage;
    int damagetype;
    int healthinc;
    float push;
    float detonation;
    float bounce;
    float bouncefric;
    float bouncestop;
} projectileinfo_t;

typedef struct weaponinfo_s {
    int valid;
    int number;
    char name[MAX_STRINGFIELD];
    char model[MAX_STRINGFIELD];
    int level;
    int weaponindex;
    int flags;
    char projectile[MAX_STRINGFIELD];
    int numprojectiles;
    float hspread;
    float vspread;
    float speed;
    float acceleration;
    vec3_t recoil;
    vec3_t offset;
    vec3_t angleoffset;
    float extrazvelocity;
    int ammoamount;
    int ammoindex;
    float activate;
    float reload;
    float spinup;
    float spindown;
    projectileinfo_t proj;
} weaponinfo_t;

#define WEAPON_OFS(x) (int)&(((weaponinfo_t *)0)->x)
#define PROJECTILE_OFS(x) (int)&(((projectileinfo_t *)0)->x)

static fielddef_t weaponinfo_fields[] = {
    {"number", WEAPON_OFS(number), FT_INT, 0, 0, 0, 0},
    {"name", WEAPON_OFS(name), FT_STRING, 0, 0, 0, 0},
    {"level", WEAPON_OFS(level), FT_INT, 0, 0, 0, 0},
    {"model", WEAPON_OFS(model), FT_STRING, 0, 0, 0, 0},
    {"weaponindex", WEAPON_OFS(weaponindex), FT_INT, 0, 0, 0, 0},
    {"flags", WEAPON_OFS(flags), FT_INT, 0, 0, 0, 0},
    {"projectile", WEAPON_OFS(projectile), FT_STRING, 0, 0, 0, 0},
    {"numprojectiles", WEAPON_OFS(numprojectiles), FT_INT, 0, 0, 0, 0},
    {"hspread", WEAPON_OFS(hspread), FT_FLOAT, 0, 0, 0, 0},
    {"vspread", WEAPON_OFS(vspread), FT_FLOAT, 0, 0, 0, 0},
    {"speed", WEAPON_OFS(speed), FT_FLOAT, 0, 0, 0, 0},
    {"acceleration", WEAPON_OFS(acceleration), FT_FLOAT, 0, 0, 0, 0},
    {"recoil", WEAPON_OFS(recoil), FT_FLOAT | FT_ARRAY, 3, 0, 0, 0},
    {"offset", WEAPON_OFS(offset), FT_FLOAT | FT_ARRAY, 3, 0, 0, 0},
    {"angleoffset", WEAPON_OFS(angleoffset), FT_FLOAT | FT_ARRAY, 3, 0, 0, 0},
    {"extrazvelocity", WEAPON_OFS(extrazvelocity), FT_FLOAT, 0, 0, 0, 0},
    {"ammoamount", WEAPON_OFS(ammoamount), FT_INT, 0, 0, 0, 0},
    {"ammoindex", WEAPON_OFS(ammoindex), FT_INT, 0, 0, 0, 0},
    {"activate", WEAPON_OFS(activate), FT_FLOAT, 0, 0, 0, 0},
    {"reload", WEAPON_OFS(reload), FT_FLOAT, 0, 0, 0, 0},
    {"spinup", WEAPON_OFS(spinup), FT_FLOAT, 0, 0, 0, 0},
    {"spindown", WEAPON_OFS(spindown), FT_FLOAT, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0}
};

/* As upstream, model uses the weapon's offset (88), not the projectile's (80). */
static fielddef_t projectileinfo_fields[] = {
    {"name", PROJECTILE_OFS(name), FT_STRING, 0, 0, 0, 0},
    {"model", WEAPON_OFS(model), FT_STRING, 0, 0, 0, 0},
    {"flags", PROJECTILE_OFS(flags), FT_INT, 0, 0, 0, 0},
    {"gravity", PROJECTILE_OFS(gravity), FT_FLOAT, 0, 0, 0, 0},
    {"damage", PROJECTILE_OFS(damage), FT_INT, 0, 0, 0, 0},
    {"radius", PROJECTILE_OFS(radius), FT_FLOAT, 0, 0, 0, 0},
    {"visdamage", PROJECTILE_OFS(visdamage), FT_INT, 0, 0, 0, 0},
    {"damagetype", PROJECTILE_OFS(damagetype), FT_INT, 0, 0, 0, 0},
    {"healthinc", PROJECTILE_OFS(healthinc), FT_INT, 0, 0, 0, 0},
    {"push", PROJECTILE_OFS(push), FT_FLOAT, 0, 0, 0, 0},
    {"detonation", PROJECTILE_OFS(detonation), FT_FLOAT, 0, 0, 0, 0},
    {"bounce", PROJECTILE_OFS(bounce), FT_FLOAT, 0, 0, 0, 0},
    {"bouncefric", PROJECTILE_OFS(bouncefric), FT_FLOAT, 0, 0, 0, 0},
    {"bouncestop", PROJECTILE_OFS(bouncestop), FT_FLOAT, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0}
};

static structdef_t weaponinfo_struct = {
    sizeof(weaponinfo_t), weaponinfo_fields
};
static structdef_t projectileinfo_struct = {
    sizeof(projectileinfo_t), projectileinfo_fields
};

typedef struct weaponconfig_s {
    int numweapons;
    int numprojectiles;
    projectileinfo_t *projectileinfo;
    weaponinfo_t *weaponinfo;
} weaponconfig_t;

typedef struct bot_weaponstate_s {
    weightconfig_t *weaponweightconfig;
    int *weaponweightindex;
} bot_weaponstate_t;

extern bot_weaponstate_t *botweaponstates[MAX_CLIENTS + 1];
extern weaponconfig_t *weaponconfig;

void BotImport_Print(int type, char *fmt, ...);
float LibVarValue(char *var_name, char *value);
void LibVarSet(char *var_name, char *value);
char *LibVarString(char *var_name, char *value);
char *strncpy(char *d, const char *s, unsigned long n);
void *memset(void *d, int c, unsigned long n);
int strcmp(const char *a, const char *b);
void *fn_8c055d78(void *d, const void *s, unsigned long n);
source_t *LoadSourceFile(const char *filename);
void FreeSource(source_t *source);
int PC_ReadToken(source_t *source, token_t *token);
int ReadStructure(source_t *source, structdef_t *def, char *structure);
void *GetClearedHunkMemory(unsigned long size);
void *GetClearedMemory(unsigned long size);
void FreeMemory(void *ptr);
int FindFuzzyWeight(weightconfig_t *wc, char *name);
float FuzzyWeight(int *inventory, weightconfig_t *wc, int weightnum);
weightconfig_t *ReadWeightConfig(char *filename);
void FreeWeightConfig(weightconfig_t *config);

int BotValidWeaponNumber(int weaponnum)
{
    if (weaponnum <= 0 || weaponnum > weaponconfig->numweapons) {
        BotImport_Print(PRT_ERROR, "weapon number out of range\n");
        return 0;
    }
    return 1;
}

bot_weaponstate_t *BotWeaponStateFromHandle(int handle)
{
    if (handle <= 0 || handle > MAX_CLIENTS) {
        BotImport_Print(PRT_FATAL, "move state handle %d out of range\n", handle);
        return (void *)0;
    }
    if (!botweaponstates[handle]) {
        BotImport_Print(PRT_FATAL, "invalid move state %d\n", handle);
        return (void *)0;
    }
    return botweaponstates[handle];
}

weaponconfig_t *LoadWeaponConfig(char *filename)
{
    int max_weaponinfo, max_projectileinfo;
    token_t token;
    char path[MAX_PATH];
    int i, j;
    source_t *source;
    weaponconfig_t *wc;
    weaponinfo_t weaponinfo;

    max_weaponinfo = (int)LibVarValue("max_weaponinfo", "10");
    if (max_weaponinfo < 0) {
        BotImport_Print(PRT_ERROR, "max_weaponinfo = %d\n", max_weaponinfo);
        max_weaponinfo = 10;
        LibVarSet("max_weaponinfo", "10");
    }
    max_projectileinfo = (int)LibVarValue("max_projectileinfo", "10");
    if (max_projectileinfo < 0) {
        BotImport_Print(PRT_ERROR, "max_projectileinfo = %d\n", max_projectileinfo);
        max_projectileinfo = 10;
        LibVarSet("max_projectileinfo", "10");
    }
    strncpy(path, filename, MAX_PATH);
    source = LoadSourceFile(path);
    if (!source) {
        BotImport_Print(PRT_ERROR, "counldn't load %s\n", path);
        return (void *)0;
    }
    wc = (weaponconfig_t *)GetClearedHunkMemory(sizeof(weaponconfig_t) +
        max_weaponinfo * sizeof(weaponinfo_t) + max_projectileinfo * sizeof(projectileinfo_t));
    wc->weaponinfo = (weaponinfo_t *)((char *)wc + sizeof(weaponconfig_t));
    wc->projectileinfo = (projectileinfo_t *)((char *)wc->weaponinfo + max_weaponinfo * sizeof(weaponinfo_t));
    wc->numweapons = max_weaponinfo;
    wc->numprojectiles = 0;
    while (PC_ReadToken(source, &token)) {
        if (!strcmp(token.string, "weaponinfo")) {
            memset(&weaponinfo, 0, sizeof(weaponinfo_t));
            if (!ReadStructure(source, &weaponinfo_struct, (char *)&weaponinfo)) {
                FreeMemory(wc);
                FreeSource(source);
                return (void *)0;
            }
            if (weaponinfo.number < 0 || weaponinfo.number >= max_weaponinfo) {
                BotImport_Print(PRT_ERROR, "weapon info number %d out of range in %s\n", weaponinfo.number, path);
                FreeMemory(wc);
                FreeSource(source);
                return (void *)0;
            }
            fn_8c055d78(&wc->weaponinfo[weaponinfo.number], &weaponinfo, sizeof(weaponinfo_t));
            wc->weaponinfo[weaponinfo.number].valid = 1;
        } else if (!strcmp(token.string, "projectileinfo")) {
            if (wc->numprojectiles >= max_projectileinfo) {
                BotImport_Print(PRT_ERROR, "more than %d projectiles defined in %s\n", max_projectileinfo, path);
                FreeMemory(wc);
                FreeSource(source);
                return (void *)0;
            }
            memset(&wc->projectileinfo[wc->numprojectiles], 0, sizeof(projectileinfo_t));
            if (!ReadStructure(source, &projectileinfo_struct, (char *)&wc->projectileinfo[wc->numprojectiles])) {
                FreeMemory(wc);
                FreeSource(source);
                return (void *)0;
            }
            wc->numprojectiles++;
        } else {
            BotImport_Print(PRT_ERROR, "unknown definition %s in %s\n", token.string, path);
            FreeMemory(wc);
            FreeSource(source);
            return (void *)0;
        }
    }
    FreeSource(source);
    for (i = 0; i < wc->numweapons; i++) {
        if (!wc->weaponinfo[i].valid) continue;
        if (!wc->weaponinfo[i].name[0]) {
            BotImport_Print(PRT_ERROR, "weapon %d has no name in %s\n", i, path);
            FreeMemory(wc);
            return (void *)0;
        }
        if (!wc->weaponinfo[i].projectile[0]) {
            BotImport_Print(PRT_ERROR, "weapon %s has no projectile in %s\n", wc->weaponinfo[i].name, path);
            FreeMemory(wc);
            return (void *)0;
        }
        for (j = 0; j < wc->numprojectiles; j++) {
            if (!strcmp(wc->projectileinfo[j].name, wc->weaponinfo[i].projectile)) {
                fn_8c055d78(&wc->weaponinfo[i].proj, &wc->projectileinfo[j], sizeof(projectileinfo_t));
                break;
            }
        }
        if (j == wc->numprojectiles) {
            BotImport_Print(PRT_ERROR, "weapon %s uses undefined projectile in %s\n", wc->weaponinfo[i].name, path);
            FreeMemory(wc);
            return (void *)0;
        }
    }
    if (!wc->numweapons) BotImport_Print(PRT_WARNING, "no weapon info loaded\n");
    BotImport_Print(PRT_MESSAGE, "loaded %s\n", path);
    return wc;
}

int *WeaponWeightIndex(weightconfig_t *wwc, weaponconfig_t *wc)
{
    int *index, i;

    index = (int *)GetClearedMemory(sizeof(int) * wc->numweapons);
    for (i = 0; i < wc->numweapons; i++) {
        index[i] = FindFuzzyWeight(wwc, wc->weaponinfo[i].name);
    }
    return index;
}

void BotFreeWeaponWeights(int weaponstate)
{
    bot_weaponstate_t *ws;

    ws = BotWeaponStateFromHandle(weaponstate);
    if (!ws) return;
    if (ws->weaponweightconfig) FreeWeightConfig(ws->weaponweightconfig);
    if (ws->weaponweightindex) FreeMemory(ws->weaponweightindex);
}

int BotLoadWeaponWeights(int weaponstate, char *filename)
{
    bot_weaponstate_t *ws;

    ws = BotWeaponStateFromHandle(weaponstate);
    if (!ws) return BLERR_CANNOTLOADWEAPONWEIGHTS;
    BotFreeWeaponWeights(weaponstate);
    ws->weaponweightconfig = ReadWeightConfig(filename);
    if (!ws->weaponweightconfig) {
        BotImport_Print(PRT_FATAL, "couldn't load weapon config %s\n", filename);
        return BLERR_CANNOTLOADWEAPONWEIGHTS;
    }
    if (!weaponconfig) return BLERR_CANNOTLOADWEAPONCONFIG;
    ws->weaponweightindex = WeaponWeightIndex(ws->weaponweightconfig, weaponconfig);
    return BLERR_NOERROR;
}

void BotGetWeaponInfo(int weaponstate, int weapon, weaponinfo_t *weaponinfo)
{
    bot_weaponstate_t *ws;

    if (!BotValidWeaponNumber(weapon)) return;
    ws = BotWeaponStateFromHandle(weaponstate);
    if (!ws) return;
    if (!weaponconfig) return;
    fn_8c055d78(weaponinfo, &weaponconfig->weaponinfo[weapon], sizeof(weaponinfo_t));
}

int BotChooseBestFightWeapon(int weaponstate, int *inventory)
{
    int i, index, bestweapon;
    float weight, bestweight;
    weaponconfig_t *wc;
    bot_weaponstate_t *ws;

    ws = BotWeaponStateFromHandle(weaponstate);
    if (!ws) return 0;
    wc = weaponconfig;
    if (!weaponconfig) return 0;
    if (!ws->weaponweightconfig) return 0;
    bestweight = 0;
    bestweapon = 0;
    for (i = 0; i < wc->numweapons; i++) {
        if (!wc->weaponinfo[i].valid) continue;
        index = ws->weaponweightindex[i];
        if (index < 0) continue;
        weight = FuzzyWeight(inventory, ws->weaponweightconfig, index);
        if (weight > bestweight) {
            bestweight = weight;
            bestweapon = i;
        }
    }
    return bestweapon;
}

void BotResetWeaponState(int weaponstate)
{
    weightconfig_t *weaponweightconfig;
    int *weaponweightindex;
    bot_weaponstate_t *ws;

    ws = BotWeaponStateFromHandle(weaponstate);
    if (!ws) return;
    weaponweightconfig = ws->weaponweightconfig;
    weaponweightindex = ws->weaponweightindex;
    ws->weaponweightconfig = weaponweightconfig;
    ws->weaponweightindex = weaponweightindex;
}

int BotAllocWeaponState(void)
{
    int i;

    for (i = 1; i <= MAX_CLIENTS; i++) {
        if (!botweaponstates[i]) {
            botweaponstates[i] = GetClearedMemory(sizeof(bot_weaponstate_t));
            return i;
        }
    }
    return 0;
}

void BotFreeWeaponState(int handle)
{
    if (handle <= 0 || handle > MAX_CLIENTS) {
        BotImport_Print(PRT_FATAL, "move state handle %d out of range\n", handle);
        return;
    }
    if (!botweaponstates[handle]) {
        BotImport_Print(PRT_FATAL, "invalid move state %d\n", handle);
        return;
    }
    BotFreeWeaponWeights(handle);
    FreeMemory(botweaponstates[handle]);
    botweaponstates[handle] = (void *)0;
}

int BotSetupWeaponAI(void)
{
    char *file;

    file = LibVarString("weaponconfig", "weapons.c");
    weaponconfig = LoadWeaponConfig(file);
    if (!weaponconfig) {
        BotImport_Print(PRT_FATAL, "couldn't load the weapon config\n");
        return BLERR_CANNOTLOADWEAPONCONFIG;
    }
    return BLERR_NOERROR;
}

void BotShutdownWeaponAI(void)
{
    int i;

    if (weaponconfig) FreeMemory(weaponconfig);
    weaponconfig = (void *)0;
    for (i = 1; i <= MAX_CLIENTS; i++) {
        if (botweaponstates[i]) {
            BotFreeWeaponState(i);
        }
    }
}
