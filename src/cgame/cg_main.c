/* cg_main.c; the 1.17 media registration and CG_Init, split by DC zip packs, plus a per-client init. */
#define NULL ((void *)0)
#define qfalse 0
#define qtrue 1
#define MAX_QPATH 64
#define MAX_CLIENTS 4
#define MAX_ITEMS 256
#define MAX_MODELS 256
#define MAX_SOUNDS 256
#define MAX_CONFIGSTRINGS 1024
#define NUM_CROSSHAIRS 10
#define CS_MUSIC 2
#define CS_WARMUP 5
#define CS_GAME_VERSION 12
#define CS_LEVEL_START_TIME 13
#define CS_ITEMS 27
#define CS_MODELS 32
#define CS_SOUNDS (CS_MODELS + MAX_MODELS)
#define CS_PLAYERS (CS_SOUNDS + MAX_SOUNDS)
#define GT_TOURNAMENT 1
#define GT_SINGLE_PLAYER 2
#define GT_TEAM 3
#define GT_CTF 4
#define IT_WEAPON 1
#define IT_ARMOR 3
#define IT_HEALTH 4
#define IT_POWERUP 5
#define IT_HOLDABLE 6
#define PW_QUAD 1
#define PW_BATTLESUIT 2
#define PW_HASTE 3
#define PW_INVIS 4
#define PW_REGEN 5
#define PW_FLIGHT 6
#define HI_MEDKIT 2
#define WP_MACHINEGUN 2
#define FOOTSTEP_NORMAL 0
#define FOOTSTEP_BOOT 1
#define FOOTSTEP_FLESH 2
#define FOOTSTEP_MECH 3
#define FOOTSTEP_ENERGY 4
#define FOOTSTEP_METAL 5
#define FOOTSTEP_SPLASH 6
#define GAME_VERSION "baseq3-1"
#define strcpy _builtin_strcpy
#define strcmp _builtin_strcmp

typedef int qboolean;
typedef int qhandle_t;
typedef int sfxHandle_t;
typedef float vec_t;
typedef vec_t vec3_t[3];

typedef struct {
    int serverCommandSequence;
    int processedSnapshotNum;
    char pad0[48 - 8];
    struct { char unknown[0x140]; int value; } *info;
    char pad1[0x1a0cc - 52];
    int weaponSelect;
    char pad2[0x1a730 - 0x1a0d0];
    int value;
    int valid;
    char pad3[8];
    int infovalid;
    char pad4[0x1a754 - 0x1a744];
    int warmup;
    char pad5[0x1a7d4 - 0x1a758];
} cg_t;

typedef struct {
    int loading;
    int gametype;
    char pad0[8];
    int fraglimit;
    char pad1[4];
    int timelimit;
    char pad2[4];
    char mapname[64];
    char pad3[272];
    int levelStartTime;
    char pad4[8];
    int musicTrack;
    qhandle_t gameModels[256];
    sfxHandle_t gameSounds[256];
    int numInlineModels;
    qhandle_t inlineDrawModel[256];
    vec3_t inlineModelMidpoints[256];
    char pad5[6448];
    cg_t *localCg[4];
    qhandle_t redFlagModel;
    qhandle_t blueFlagModel;
    qhandle_t armorModel;
    qhandle_t armorIcon;
    qhandle_t gibAbdomen;
    qhandle_t gibArm;
    qhandle_t gibChest;
    qhandle_t gibFist;
    qhandle_t gibFoot;
    qhandle_t gibForearm;
    qhandle_t gibIntestine;
    qhandle_t gibLeg;
    qhandle_t gibSkull;
    qhandle_t gibBrain;
    qhandle_t machinegunBrassModel;
    qhandle_t shotgunBrassModel;
    char pad6[12];
    qhandle_t friendShader;
    qhandle_t balloonShader;
    qhandle_t connectionShader;
    qhandle_t selectShader;
    qhandle_t viewBloodShader;
    qhandle_t tracerShader;
    qhandle_t crosshairShader[10];
    qhandle_t noammoShader;
    qhandle_t smokePuffShader;
    qhandle_t shotgunSmokePuffShader;
    qhandle_t plasmaBallShader;
    qhandle_t waterBubbleShader;
    qhandle_t bloodTrailShader;
    qhandle_t shadowMarkShader;
    qhandle_t wakeMarkShader;
    qhandle_t bloodMarkShader;
    qhandle_t bulletMarkShader;
    qhandle_t burnMarkShader;
    qhandle_t holeMarkShader;
    qhandle_t energyMarkShader;
    qhandle_t quadShader;
    qhandle_t redQuadShader;
    qhandle_t quadWeaponShader;
    qhandle_t invisShader;
    qhandle_t regenShader;
    qhandle_t battleSuitShader;
    qhandle_t battleWeaponShader;
    qhandle_t hastePuffShader;
    qhandle_t bulletFlashModel;
    qhandle_t ringFlashModel;
    qhandle_t dishFlashModel;
    char pad7[28];
    qhandle_t bloodExplosionShader;
    qhandle_t teleportEffectModel;
    qhandle_t teleportEffectShader;
    qhandle_t medalImpressive;
    qhandle_t medalExcellent;
    qhandle_t medalGauntlet;
    qhandle_t hudStatShader;
    qhandle_t evilFaceShader;
    qhandle_t redFlagShader;
    qhandle_t blueFlagShader;
    qhandle_t lcdImpressive;
    qhandle_t lcdExcellent;
    qhandle_t lcdGauntlet;
    qhandle_t podiumModel;
    qhandle_t medalAccuracy;
    qhandle_t medalImpressive2;
    qhandle_t medalExcellent2;
    qhandle_t medalGauntlet2;
    qhandle_t medalFrags;
    qhandle_t medalVictory;
    sfxHandle_t quadSound;
    sfxHandle_t tracerSound;
    sfxHandle_t selectSound;
    sfxHandle_t useNothingSound;
    sfxHandle_t wearOffSound;
    sfxHandle_t footsteps[7][2];
    char pad8[32];
    sfxHandle_t gibSound;
    sfxHandle_t gibBounce1Sound;
    sfxHandle_t gibBounce2Sound;
    sfxHandle_t gibBounce3Sound;
    sfxHandle_t teleInSound;
    sfxHandle_t teleOutSound;
    sfxHandle_t noAmmoSound;
    sfxHandle_t respawnSound;
    sfxHandle_t talkSound;
    sfxHandle_t landSound;
    char pad9[4];
    sfxHandle_t jumpPadSound;
    sfxHandle_t oneMinuteSound;
    sfxHandle_t fiveMinuteSound;
    sfxHandle_t suddenDeathSound;
    sfxHandle_t threeFragSound;
    sfxHandle_t twoFragSound;
    sfxHandle_t oneFragSound;
    sfxHandle_t hitSound;
    sfxHandle_t hitTeamSound;
    sfxHandle_t impressiveSound;
    sfxHandle_t excellentSound;
    sfxHandle_t deniedSound;
    sfxHandle_t humiliationSound;
    sfxHandle_t takenLeadSound;
    sfxHandle_t tiedLeadSound;
    sfxHandle_t lostLeadSound;
    sfxHandle_t watrInSound;
    sfxHandle_t watrOutSound;
    sfxHandle_t watrUnSound;
    sfxHandle_t flightSound;
    sfxHandle_t medkitSound;
    sfxHandle_t redLeadsSound;
    sfxHandle_t blueLeadsSound;
    sfxHandle_t teamsTiedSound;
    sfxHandle_t count3Sound;
    sfxHandle_t count2Sound;
    sfxHandle_t count1Sound;
    sfxHandle_t countFightSound;
    sfxHandle_t countPrepareSound;
    sfxHandle_t youWinSound;
    sfxHandle_t accuracySound;
    sfxHandle_t impressiveSound2;
    sfxHandle_t excellentSound2;
    sfxHandle_t gauntletSound;
    sfxHandle_t fragsSound;
    sfxHandle_t perfectSound;
} cgs_t;

typedef struct {
    int stringOffsets[MAX_CONFIGSTRINGS];
    char stringData[16000];
    int dataCount;
} gameState_t;

typedef struct {
    char pad0[2248];
    int splitScreen;
    char pad1[2296 - 2252];
    gameState_t gameState;
    char pad2[0x9e78c - 2296 - sizeof(gameState_t)];
    int numLocalClients;
} clientState_t;

typedef struct {
    char *classname;
    char *pickup_sound;
    char *world_model[4];
    char *icon;
    char *pickup_name;
    int quantity;
    int giType;
    int giTag;
    char *precaches;
    char *sounds;
} gitem_t;

typedef struct {
    qboolean registered;
    qhandle_t models[4];
    qhandle_t icon;
} itemInfo_t;

typedef struct {
    char data[664];
} centity_t;

typedef struct {
    char data[132];
} weaponInfo_t;

typedef struct {
    char data[112];
} scores_t;

extern cgs_t g_8c17d7a0;
extern clientState_t g_8c232be0;
extern centity_t cg_entities[1024];
extern weaponInfo_t g_8c226ce8[16];
extern itemInfo_t g_8c227528[MAX_ITEMS];
extern scores_t g_8c228d64;
extern int g_8c228d4c;
extern int g_8c228d50;
extern int g_8c228d54;
extern int g_8c228d58;
extern int g_8c228d5c;
extern int g_8c228d60;
extern int g_8c2334ac;
extern int g_8c2d136c;
extern gitem_t bg_itemlist[];
extern int bg_numItems;

void *memset(void *s, int c, unsigned long n);
void fn_8c055d78(void *dest, const void *src, int count);
char *strcat(char *dest, const char *src);
int atoi(const char *s);
int Q_stricmp(const char *a, const char *b);
int Q_stricmpn(const char *a, const char *b, int n);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
char *va(char *format, ...);
char *Info_ValueForKey(const char *s, const char *key);
void ErrorDrop(const char *fmt, ...);
void *Hunk_Alloc(int size, const char *name);
void COM_StripExtension(const char *in, char *out);
int FS_LoadZipFile(const char *name);
void FS_UnloadZipFile(const char *name);
void fn_8c0ad838(void);
void fn_8c0ad8a4(void);
void CM_LoadMap(const char *name, int clientload, int *checksum);
int CM_NumInlineModels(void);
void RE_ClearScene(void);
void RE_LoadWorldMap(const char *name);
void fn_8c07ebc0(void);
sfxHandle_t fn_8c0507cc(const char *sample);
qhandle_t RE_RegisterModel(const char *name, int lod);
qhandle_t RE_RegisterShader(const char *name);
qhandle_t RE_RegisterShaderNoMip(const char *name);
qhandle_t fn_8c053a68(const char *name, int flags);
void R_ModelBounds(qhandle_t model, vec3_t mins, vec3_t maxs);
void CG_RegisterWeapon(int weaponNum);
void fn_8c04b910(int port, int clientNum, cg_t *cg);
void CG_NewClientInfo(int clientNum);
void fn_8c053e7c(int track);
void CG_InitConsoleCommands(void);
void CG_ParseServerinfo(void);
void CG_InitLocalEntities(void);
void CG_InitMarkPolys(void);
void fn_8c0ae972(void);

const char *fn_8c040c34(int index);

typedef struct {
    int **var;
    char *name;
    char *def;
    int flags;
} cvartable_t;

extern int *g_8c228d28;
extern int *g_8c228d2c;
extern int *g_8c228d30;
extern int *g_8c228d34;
extern int *g_8c228d38;
extern int *g_8c228d3c;
extern int *g_8c228d40;
extern int *g_8c228d44;
extern int *g_8c228d48;

cvartable_t cvarTable[] = {
    {&g_8c228d3c, "cg_overlay", "1", 0},
    {&g_8c228d28, "cg_debug", "0", 0},
    {&g_8c228d2c, "cg_debugevents", "0", 0},
    {&g_8c228d30, "cg_errordecay", "100", 0},
    {&g_8c228d34, "cg_nopredict", "0", 0},
    {&g_8c228d38, "cg_showmiss", "0", 0},
    {&g_8c228d48, "cg_predictItems", "1", 0},
    {&g_8c228d44, "com_blood", "1", 0},
    {&g_8c228d40, "g_syncronousClients", "0", 0},
};
int cvarTableSize = sizeof(cvarTable) / sizeof(cvarTable[0]);

extern int *Cvar_Get(char *name, char *def, int flags);
extern cg_t *g_client;
extern int Q_vsnprintf(char *dest, const char *fmt, char *args, int size);
extern void Com_Error(int code, const char *fmt, ...);
extern void Cmd_ArgvBuffer(int n, char *buf, int size);

/* SHC's stdarg.h is unavailable; this reproduces its va_start for one 4-byte named argument. */
#define VA_START(ap, last) ((ap) = ((unsigned long)((char *)&(last) + 4) & 3) ? \
    (char *)&(last) + 8 : (char *)&(last) + 4)

void RegisterCvars(void)
{
    int i;
    cvartable_t *cv;

    for (i = 0, cv = cvarTable; i < cvarTableSize; i++, cv++)
        *cv->var = Cvar_Get(cv->name, cv->def, cv->flags);
}

int fn_8c03fb5a(void)
{
    if (!g_client->valid)
        return -1;
    return g_client->value;
}

int fn_8c03fb72(void)
{
    if (!g_client->infovalid)
        return -1;
    return g_client->info->value;
}

void ErrorDrop(const char *fmt, ...)
{
    char *args;
    char text[128];

    VA_START(args, fmt);
    Q_vsnprintf(text, fmt, args, sizeof(text));
    Com_Error(1, text);
}

char *GetArg(int n)
{
    static char buffer[1024];

    Cmd_ArgvBuffer(n, buffer, sizeof(buffer));
    return buffer;
}


void fn_8c03fc14(void)
{
    int checksum;
    char name[MAX_QPATH];

    COM_StripExtension(g_8c17d7a0.mapname, name);
    strcat(name, "/aas.zip");
    FS_UnloadZipFile("botfiles/botfiles.zip");
    FS_UnloadZipFile(name);
    COM_StripExtension(g_8c17d7a0.mapname, name);
    strcat(name, "/bsp.zip");
    FS_LoadZipFile(name);
    fn_8c0ad838();
    CM_LoadMap(g_8c17d7a0.mapname, 1, &checksum);
    fn_8c0ad838();
    RE_ClearScene();
    RE_LoadWorldMap(g_8c17d7a0.mapname);
    fn_8c0ad838();
    FS_UnloadZipFile(name);
    COM_StripExtension(g_8c17d7a0.mapname, name);
    strcat(name, "/textures.zip");
    FS_LoadZipFile(name);
    fn_8c0ad838();
    fn_8c07ebc0();
    fn_8c0ad838();
    FS_UnloadZipFile(name);
    fn_8c0ad8a4();
}

void CG_RegisterItemSounds(int itemNum)
{
    gitem_t *item;
    char data[MAX_QPATH];
    char *s, *start;
    int len;

    item = &bg_itemlist[itemNum];

    fn_8c0507cc(item->pickup_sound);

    s = item->sounds;
    if (!s || !s[0])
        return;

    while (*s) {
        start = s;
        while (*s && *s != ' ') {
            s++;
        }

        len = s - start;
        if (len >= MAX_QPATH || len < 5) {
            ErrorDrop("PrecacheItem: %s has bad precache string", item->classname);
            return;
        }
        fn_8c055d78(data, start, len);
        data[len] = 0;
        if (*s) {
            s++;
        }

        if (!Q_stricmp(data + len - 3, "adp")) {
            fn_8c0507cc(data);
        }
    }

    if (item->giType == IT_POWERUP) {
        switch (item->giTag) {
        case PW_FLIGHT:
            g_8c17d7a0.flightSound = fn_8c0507cc("sound/items/flight.adp");
            break;
        case PW_QUAD:
            g_8c17d7a0.quadSound = fn_8c0507cc("sound/items/damage3.adp");
            break;
        }
    } else if (item->giType == IT_HOLDABLE && item->giTag == HI_MEDKIT) {
        g_8c17d7a0.medkitSound = fn_8c0507cc("sound/items/use_medkit.adp");
    }
}

void CG_RegisterItemVisuals(int itemNum)
{
    itemInfo_t *itemInfo;
    gitem_t *item;

    if (!g_8c17d7a0.loading) {
        return;
    }

    itemInfo = &g_8c227528[itemNum];
    if (itemInfo->registered) {
        return;
    }

    item = &bg_itemlist[itemNum];

    itemInfo->models[0] = RE_RegisterModel(item->world_model[0], 2);

    itemInfo->icon = RE_RegisterShader(item->icon);

    if (item->giType == IT_WEAPON) {
        CG_RegisterWeapon(item->giTag);
    }

    if (item->giType == IT_POWERUP || item->giType == IT_HEALTH ||
        item->giType == IT_ARMOR || item->giType == IT_HOLDABLE) {
        if (item->world_model[1]) {
            itemInfo->models[1] = RE_RegisterModel(item->world_model[1], 1);
        }
    }

    if (item->giType == IT_POWERUP) {
        switch (item->giTag) {
        case PW_QUAD:
            g_8c17d7a0.quadShader = RE_RegisterShader("powerups/quad");
            g_8c17d7a0.quadWeaponShader = RE_RegisterShader("powerups/quadWeapon");
            break;
        case PW_BATTLESUIT:
            g_8c17d7a0.battleSuitShader = RE_RegisterShader("powerups/battleSuit");
            g_8c17d7a0.battleWeaponShader = RE_RegisterShader("powerups/battleWeapon");
            break;
        case PW_INVIS:
            g_8c17d7a0.invisShader = RE_RegisterShader("powerups/invisibility");
            break;
        case PW_REGEN:
            g_8c17d7a0.regenShader = RE_RegisterShader("powerups/regen");
            break;
        case PW_HASTE:
            g_8c17d7a0.hastePuffShader = RE_RegisterShader("hasteSmokePuff");
            break;
        }
    }

    itemInfo->registered = qtrue;
}

void CG_RegisterSounds(void)
{
    int i;
    char name[MAX_QPATH];

    FS_LoadZipFile("cgame/sound_main.zip");
    fn_8c0ad838();

    if (g_8c17d7a0.timelimit) {
        g_8c17d7a0.oneMinuteSound = fn_8c0507cc("sound/feedback/1_minute.adp");
        g_8c17d7a0.fiveMinuteSound = fn_8c0507cc("sound/feedback/5_minute.adp");
        g_8c17d7a0.suddenDeathSound = fn_8c0507cc("sound/feedback/sudden_death.adp");
    }

    if (g_8c17d7a0.fraglimit) {
        g_8c17d7a0.oneFragSound = fn_8c0507cc("sound/feedback/1_frag.adp");
        g_8c17d7a0.twoFragSound = fn_8c0507cc("sound/feedback/2_frags.adp");
        g_8c17d7a0.threeFragSound = fn_8c0507cc("sound/feedback/3_frags.adp");
    }

    if (g_8c17d7a0.gametype == GT_SINGLE_PLAYER) {
        g_8c17d7a0.youWinSound = fn_8c0507cc("sound/player/announce/youwin.adp");
        g_8c17d7a0.accuracySound = fn_8c0507cc("sound/feedback/accuracy.adp");
        g_8c17d7a0.impressiveSound2 = fn_8c0507cc("sound/feedback/impressive_a.adp");
        g_8c17d7a0.excellentSound2 = fn_8c0507cc("sound/feedback/excellent_a.adp");
        g_8c17d7a0.gauntletSound = fn_8c0507cc("sound/feedback/gauntlet.adp");
        g_8c17d7a0.fragsSound = fn_8c0507cc("sound/feedback/frags.adp");
        g_8c17d7a0.perfectSound = fn_8c0507cc("sound/feedback/perfect.adp");
    } else if (g_8c17d7a0.gametype == GT_TOURNAMENT) {
        g_8c17d7a0.count3Sound = fn_8c0507cc("sound/feedback/three.adp");
        g_8c17d7a0.count2Sound = fn_8c0507cc("sound/feedback/two.adp");
        g_8c17d7a0.count1Sound = fn_8c0507cc("sound/feedback/one.adp");
        g_8c17d7a0.countFightSound = fn_8c0507cc("sound/feedback/fight.adp");
        g_8c17d7a0.countPrepareSound = fn_8c0507cc("sound/feedback/prepare.adp");
    } else if (g_8c17d7a0.gametype >= GT_TEAM) {
        g_8c17d7a0.redLeadsSound = fn_8c0507cc("sound/feedback/redleads.adp");
        g_8c17d7a0.blueLeadsSound = fn_8c0507cc("sound/feedback/blueleads.adp");
        g_8c17d7a0.teamsTiedSound = fn_8c0507cc("sound/feedback/teamstied.adp");
        g_8c17d7a0.hitTeamSound = fn_8c0507cc("sound/feedback/hit_teammate.adp");
    }

    g_8c17d7a0.tracerSound = fn_8c0507cc("sound/weapons/machinegun/buletby1.adp");
    g_8c17d7a0.selectSound = fn_8c0507cc("sound/weapons/change.adp");
    g_8c17d7a0.wearOffSound = fn_8c0507cc("sound/items/wearoff.adp");
    g_8c17d7a0.useNothingSound = fn_8c0507cc("sound/items/use_nothing.adp");
    g_8c17d7a0.gibSound = fn_8c0507cc("sound/player/gibsplt1.adp");
    g_8c17d7a0.gibBounce1Sound = fn_8c0507cc("sound/player/gibimp1.adp");
    g_8c17d7a0.gibBounce2Sound = fn_8c0507cc("sound/player/gibimp2.adp");
    g_8c17d7a0.gibBounce3Sound = fn_8c0507cc("sound/player/gibimp3.adp");

    g_8c17d7a0.teleInSound = fn_8c0507cc("sound/world/telein.adp");
    g_8c17d7a0.teleOutSound = fn_8c0507cc("sound/world/teleout.adp");
    g_8c17d7a0.respawnSound = fn_8c0507cc("sound/items/respawn1.adp");

    g_8c17d7a0.noAmmoSound = fn_8c0507cc("sound/weapons/noammo.adp");

    g_8c17d7a0.talkSound = fn_8c0507cc("sound/player/talk.adp");
    g_8c17d7a0.landSound = fn_8c0507cc("sound/player/land1.adp");

    g_8c17d7a0.hitSound = fn_8c0507cc("sound/feedback/hit.adp");

    g_8c17d7a0.impressiveSound = fn_8c0507cc("sound/feedback/impressive_a.adp");
    g_8c17d7a0.excellentSound = fn_8c0507cc("sound/feedback/excellent_a.adp");
    g_8c17d7a0.deniedSound = fn_8c0507cc("sound/feedback/denied.adp");
    g_8c17d7a0.humiliationSound = fn_8c0507cc("sound/feedback/humiliation.adp");

    g_8c17d7a0.takenLeadSound = fn_8c0507cc("sound/feedback/takenlead.adp");
    g_8c17d7a0.tiedLeadSound = fn_8c0507cc("sound/feedback/tiedlead.adp");
    g_8c17d7a0.lostLeadSound = fn_8c0507cc("sound/feedback/lostlead.adp");

    g_8c17d7a0.watrInSound = fn_8c0507cc("sound/player/watr_in.adp");
    g_8c17d7a0.watrOutSound = fn_8c0507cc("sound/player/watr_out.adp");
    g_8c17d7a0.watrUnSound = fn_8c0507cc("sound/player/watr_un.adp");

    g_8c17d7a0.jumpPadSound = fn_8c0507cc("sound/world/jumppad.adp");

    for (i = 0; i < 2; i++) {
        Com_sprintf(name, sizeof(name), "sound/player/footsteps/step%i.adp", i + 1);
        g_8c17d7a0.footsteps[FOOTSTEP_NORMAL][i] = fn_8c0507cc(name);

        Com_sprintf(name, sizeof(name), "sound/player/footsteps/boot%i.adp", i + 1);
        g_8c17d7a0.footsteps[FOOTSTEP_BOOT][i] = fn_8c0507cc(name);

        Com_sprintf(name, sizeof(name), "sound/player/footsteps/flesh%i.adp", i + 1);
        g_8c17d7a0.footsteps[FOOTSTEP_FLESH][i] = fn_8c0507cc(name);

        Com_sprintf(name, sizeof(name), "sound/player/footsteps/mech%i.adp", i + 1);
        g_8c17d7a0.footsteps[FOOTSTEP_MECH][i] = fn_8c0507cc(name);

        Com_sprintf(name, sizeof(name), "sound/player/footsteps/energy%i.adp", i + 1);
        g_8c17d7a0.footsteps[FOOTSTEP_ENERGY][i] = fn_8c0507cc(name);

        Com_sprintf(name, sizeof(name), "sound/player/footsteps/splash%i.adp", i + 1);
        g_8c17d7a0.footsteps[FOOTSTEP_SPLASH][i] = fn_8c0507cc(name);

        Com_sprintf(name, sizeof(name), "sound/player/footsteps/clank%i.adp", i + 1);
        g_8c17d7a0.footsteps[FOOTSTEP_METAL][i] = fn_8c0507cc(name);
    }

    fn_8c0ad838();
    FS_UnloadZipFile("cgame/sound_main.zip");
}

void CG_RegisterModels(void)
{
    FS_LoadZipFile("cgame/model_main.zip");
    fn_8c0ad838();

    g_8c17d7a0.armorModel = RE_RegisterModel("models/powerups/armor/armor_yel.md3", 2);

    g_8c17d7a0.machinegunBrassModel = RE_RegisterModel("models/weapons2/shells/m_shell.md3", 2);
    g_8c17d7a0.shotgunBrassModel = RE_RegisterModel("models/weapons2/shells/s_shell.md3", 2);

    g_8c17d7a0.gibAbdomen = RE_RegisterModel("models/gibs/abdomen.md3", 2);
    g_8c17d7a0.gibArm = RE_RegisterModel("models/gibs/arm.md3", 2);
    g_8c17d7a0.gibChest = RE_RegisterModel("models/gibs/chest.md3", 2);
    g_8c17d7a0.gibFist = RE_RegisterModel("models/gibs/fist.md3", 2);
    g_8c17d7a0.gibFoot = RE_RegisterModel("models/gibs/foot.md3", 2);
    g_8c17d7a0.gibForearm = RE_RegisterModel("models/gibs/forearm.md3", 2);
    g_8c17d7a0.gibIntestine = RE_RegisterModel("models/gibs/intestine.md3", 2);
    g_8c17d7a0.gibLeg = RE_RegisterModel("models/gibs/leg.md3", 2);
    g_8c17d7a0.gibSkull = RE_RegisterModel("models/gibs/skull.md3", 2);
    g_8c17d7a0.gibBrain = RE_RegisterModel("models/gibs/brain.md3", 2);

    g_8c17d7a0.bulletFlashModel = RE_RegisterModel("models/weaphits/bullet.md3", 2);
    g_8c17d7a0.ringFlashModel = RE_RegisterModel("models/weaphits/ring02.md3", 2);
    g_8c17d7a0.dishFlashModel = RE_RegisterModel("models/weaphits/boom01.md3", 2);
    g_8c17d7a0.teleportEffectModel = RE_RegisterModel("models/misc/telep.md3", 2);

    if (g_8c17d7a0.gametype == GT_SINGLE_PLAYER) {
        g_8c17d7a0.podiumModel = RE_RegisterModel("models/mapobjects/podium/podium4.md3", 2);
    }

    fn_8c0ad838();
    FS_UnloadZipFile("cgame/model_main.zip");
}

void CG_RegisterGraphics(void)
{
    int i;

    FS_LoadZipFile("cgame/gfx_main.zip");
    fn_8c0ad838();

    g_8c17d7a0.viewBloodShader = RE_RegisterShader("viewBloodBlend");

    g_8c17d7a0.smokePuffShader = RE_RegisterShader("smokePuff");
    g_8c17d7a0.shotgunSmokePuffShader = RE_RegisterShader("shotgunSmokePuff");
    g_8c17d7a0.plasmaBallShader = RE_RegisterShader("sprites/plasma1");
    g_8c17d7a0.bloodTrailShader = RE_RegisterShader("bloodTrail");
    g_8c17d7a0.connectionShader = RE_RegisterShader("disconnected");

    g_8c17d7a0.waterBubbleShader = RE_RegisterShader("waterBubble");

    g_8c17d7a0.tracerShader = RE_RegisterShader("gfx/misc/tracer");
    g_8c17d7a0.selectShader = RE_RegisterShader("gfx/2d/select");

    g_8c17d7a0.noammoShader = RE_RegisterShader("icons/noammo");

    g_8c17d7a0.balloonShader = RE_RegisterShader("sprites/balloon3");

    g_8c17d7a0.bloodExplosionShader = RE_RegisterShader("bloodExplosion");

    g_8c17d7a0.teleportEffectShader = RE_RegisterShader("teleportEffect");

    g_8c17d7a0.medalImpressive = RE_RegisterShaderNoMip("medal_impressive");
    g_8c17d7a0.medalExcellent = RE_RegisterShaderNoMip("medal_excellent");
    g_8c17d7a0.medalGauntlet = RE_RegisterShaderNoMip("medal_gauntlet");

    g_8c17d7a0.bulletMarkShader = RE_RegisterShader("gfx/damage/bullet_mrk");
    g_8c17d7a0.burnMarkShader = RE_RegisterShader("gfx/damage/burn_med_mrk");
    g_8c17d7a0.holeMarkShader = RE_RegisterShader("gfx/damage/hole_lg_mrk");
    g_8c17d7a0.energyMarkShader = RE_RegisterShader("gfx/damage/plasma_mrk");
    g_8c17d7a0.shadowMarkShader = RE_RegisterShader("markShadow");
    g_8c17d7a0.wakeMarkShader = RE_RegisterShader("wake");
    g_8c17d7a0.bloodMarkShader = RE_RegisterShader("bloodMark");

    g_8c17d7a0.armorIcon = RE_RegisterShader("icons/iconr_yellow");

    g_8c17d7a0.lcdImpressive = fn_8c053a68("ui/lcd/impressive.lcd", 0);
    g_8c17d7a0.lcdExcellent = fn_8c053a68("ui/lcd/excellent.lcd", 0);
    g_8c17d7a0.lcdGauntlet = fn_8c053a68("ui/lcd/gauntlet.lcd", 0);

    for (i = 0; i < NUM_CROSSHAIRS; i++) {
        g_8c17d7a0.crosshairShader[i] = RE_RegisterShader(va("gfx/2d/crosshair%c", 'a' + i));
    }

    if (g_8c17d7a0.gametype == GT_SINGLE_PLAYER) {
        g_8c17d7a0.medalAccuracy = RE_RegisterShaderNoMip("menu/medals/medal_accuracy");
        g_8c17d7a0.medalImpressive2 = RE_RegisterShaderNoMip("menu/medals/medal_impressive");
        g_8c17d7a0.medalExcellent2 = RE_RegisterShaderNoMip("menu/medals/medal_excellent");
        g_8c17d7a0.medalGauntlet2 = RE_RegisterShaderNoMip("menu/medals/medal_gauntlet");
        g_8c17d7a0.medalFrags = RE_RegisterShaderNoMip("menu/medals/medal_frags");
        g_8c17d7a0.medalVictory = RE_RegisterShaderNoMip("menu/medals/medal_victory");
    } else if (g_8c17d7a0.gametype >= GT_TEAM) {
        g_8c17d7a0.friendShader = RE_RegisterShader("sprites/foe");
        g_8c17d7a0.redQuadShader = RE_RegisterShader("powerups/blueflag");
        g_8c17d7a0.redFlagShader = RE_RegisterShader("icons/iconf_red");
        g_8c17d7a0.blueFlagShader = RE_RegisterShader("icons/iconf_blu");
    }

    if (g_8c2d136c == 1) {
        g_8c17d7a0.hudStatShader = RE_RegisterShaderNoMip("gfx/hud/stat3.tga");
    } else if (g_8c2d136c >= 3) {
        g_8c17d7a0.evilFaceShader = RE_RegisterShaderNoMip("gfx/hud/evilface");
    }

    fn_8c0ad838();
    FS_UnloadZipFile("cgame/gfx_main.zip");
}

void CG_RegisterMedia(void)
{
    int i;
    char zipName[MAX_QPATH];
    char items[MAX_ITEMS + 1];

    g_8c17d7a0.numInlineModels = CM_NumInlineModels();
    for (i = 1; i < g_8c17d7a0.numInlineModels; i++) {
        char name[MAX_QPATH];
        vec3_t mins, maxs;
        int j;

        Com_sprintf(name, sizeof(name), "*%i", i);
        g_8c17d7a0.inlineDrawModel[i] = RE_RegisterModel(name, 2);
        R_ModelBounds(g_8c17d7a0.inlineDrawModel[i], mins, maxs);
        for (j = 0; j < 3; j++) {
            g_8c17d7a0.inlineModelMidpoints[i][j] = mins[j] + 0.5f * (maxs[j] - mins[j]);
        }
    }

    COM_StripExtension(g_8c17d7a0.mapname, zipName);
    strcat(zipName, "/game.zip");
    FS_LoadZipFile(zipName);
    fn_8c0ad838();

    strcpy(items, fn_8c040c34(CS_ITEMS));

    for (i = 1; i < bg_numItems; i++) {
        if (items[i] == '1') {
            CG_RegisterItemSounds(i);
            CG_RegisterItemVisuals(i);
        }
    }
    fn_8c0ad838();

    for (i = 1; i < MAX_SOUNDS; i++) {
        const char *soundName;

        soundName = fn_8c040c34(CS_SOUNDS + i);
        if (!soundName[0]) {
            break;
        }
        if (soundName[0] == '*') {
            continue;
        }
        g_8c17d7a0.gameSounds[i] = fn_8c0507cc(soundName);
    }
    fn_8c0ad838();

    for (i = 1; i < MAX_MODELS; i++) {
        const char *modelName;

        modelName = fn_8c040c34(CS_MODELS + i);
        if (!modelName[0]) {
            break;
        }
        g_8c17d7a0.gameModels[i] = RE_RegisterModel(modelName, 2);
    }

    if (g_8c17d7a0.gametype == GT_CTF) {
        g_8c17d7a0.redFlagModel = RE_RegisterModel("models/flags/r_flag.md3", 2);
        g_8c17d7a0.blueFlagModel = RE_RegisterModel("models/flags/b_flag.md3", 2);
    }

    fn_8c0ad838();
    FS_UnloadZipFile(zipName);
}

void CG_RegisterClients(void)
{
    int i;

    if (!g_8c232be0.splitScreen) {
        g_8c17d7a0.localCg[0] = Hunk_Alloc(sizeof(cg_t), "cg");
        fn_8c04b910(0, 0, g_8c17d7a0.localCg[0]);
    }

    for (i = 0; i < MAX_CLIENTS; i++) {
        const char *clientInfo;
        char *v;

        clientInfo = fn_8c040c34(CS_PLAYERS + i);
        if (!clientInfo[0]) {
            continue;
        }
        if (g_8c232be0.splitScreen) {
            v = Info_ValueForKey(clientInfo, "client");
            if (v[0]) {
                g_8c17d7a0.localCg[i] = Hunk_Alloc(sizeof(cg_t), "cg");
                fn_8c04b910(atoi(v), i, g_8c17d7a0.localCg[i]);
            }
        }
        if (g_8c17d7a0.localCg[i]) {
            g_8c17d7a0.localCg[i]->weaponSelect = WP_MACHINEGUN;
        }
        CG_NewClientInfo(i);
    }

    fn_8c0ad838();
}

const char *fn_8c040c34(int index)
{
    if (index < 0 || index >= MAX_CONFIGSTRINGS) {
        ErrorDrop("CG_ConfigString: bad index: %i", index);
    }
    return g_8c232be0.gameState.stringData + g_8c232be0.gameState.stringOffsets[index];
}

void fn_8c040c68(void)
{
    const char *s;
    int track;

    s = fn_8c040c34(CS_MUSIC);
    if (g_8c2334ac) {
        track = 1;
    } else if (g_8c17d7a0.musicTrack > 0) {
        track = g_8c17d7a0.musicTrack - 1;
    } else if (!Q_stricmpn(s, "music/track", 11)) {
        track = atoi(s + 11);
    } else {
        track = 0;
    }
    fn_8c053e7c(track);
}

void CG_Init(void)
{
    const char *s;

    memset(&g_8c17d7a0, 0, sizeof(g_8c17d7a0));
    memset(cg_entities, 0, sizeof(cg_entities));
    memset(g_8c226ce8, 0, sizeof(g_8c226ce8));
    memset(g_8c227528, 0, sizeof(g_8c227528));
    memset(&g_8c228d64, 0, sizeof(g_8c228d64));

    g_8c228d50 = g_8c232be0.numLocalClients == 1;
    g_8c228d4c = g_8c232be0.numLocalClients == 1;
    g_8c228d54 = g_8c232be0.numLocalClients == 1;
    g_8c228d58 = g_8c232be0.numLocalClients >= 2;
    g_8c228d5c = g_8c232be0.numLocalClients == 1;
    g_8c228d60 = g_8c232be0.numLocalClients == 1;

    g_8c17d7a0.loading = qtrue;
    fn_8c0ad838();

    CG_InitConsoleCommands();

    s = fn_8c040c34(CS_GAME_VERSION);
    if (strcmp(s, GAME_VERSION)) {
        ErrorDrop("Client/Server game mismatch: %s/%s", GAME_VERSION, s);
    }

    s = fn_8c040c34(CS_LEVEL_START_TIME);
    g_8c17d7a0.levelStartTime = atoi(s);

    CG_ParseServerinfo();

    fn_8c03fc14();

    CG_RegisterModels();
    CG_RegisterGraphics();
    CG_RegisterSounds();
    CG_RegisterMedia();
    CG_RegisterClients();

    CG_InitLocalEntities();

    CG_InitMarkPolys();

    fn_8c0ae972();

    FS_UnloadZipFile(NULL);

    g_8c17d7a0.loading = qfalse;
}

void fn_8c040e78(int clientNum, int serverMessageNum, int serverCommandSequence)
{
    g_8c17d7a0.localCg[clientNum]->processedSnapshotNum = serverMessageNum;
    g_8c17d7a0.localCg[clientNum]->serverCommandSequence = serverCommandSequence;
    g_8c17d7a0.localCg[clientNum]->warmup = atoi(fn_8c040c34(CS_WARMUP));
}
