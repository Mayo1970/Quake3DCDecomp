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

extern cgs_t cgs;
extern clientState_t cls;
extern centity_t cg_entities[1024];
extern weaponInfo_t cg_weapons[16];
extern itemInfo_t cg_items[MAX_ITEMS];
extern scores_t cgScoreboard;
extern int cg_shadows;
extern int cg_addMarks;
extern int cg_brassTime;
extern int cg_simpleItems;
extern int cg_footsteps;
extern int cg_tracerChance;
extern int clsDemoPlayback;
extern int numLocalViews;
extern gitem_t bg_itemlist[];
extern int bg_numItems;

void *memset(void *s, int c, unsigned long n);
void Com_Memcpy(void *dest, const void *src, int count);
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
void UI_UpdateLoadingScreen(void);
void Loading_FadeInLevelshot(void);
void CM_LoadMap(const char *name, int clientload, int *checksum);
int CM_NumInlineModels(void);
void RE_ClearScene(void);
void RE_LoadWorldMap(const char *name);
void RE_FinishWorldShaders(void);
sfxHandle_t S_RegisterSound(const char *sample);
qhandle_t RE_RegisterModel(const char *name, int lod);
qhandle_t RE_RegisterShader(const char *name);
qhandle_t RE_RegisterShaderNoMip(const char *name);
qhandle_t DC_RegisterVmuImage(const char *name, int flags);
void R_ModelBounds(qhandle_t model, vec3_t mins, vec3_t maxs);
void CG_RegisterWeapon(int weaponNum);
void CL_BindCGameClient(int port, int clientNum, cg_t *cg);
void CG_NewClientInfo(int clientNum);
void DC_PlayCDTrack(int track);
void CG_InitConsoleCommands(void);
void CG_ParseServerinfo(void);
void CG_InitLocalEntities(void);
void CG_InitMarkPolys(void);
void UI2_LoadIngameAssets(void);

const char *CG_ConfigString(int index);

typedef struct {
    int **var;
    char *name;
    char *def;
    int flags;
} cvartable_t;

extern int *cg_debug;
extern int *cg_debugEvents;
extern int *cg_errorDecay;
extern int *cg_nopredict;
extern int *cg_showmiss;
extern int *cg_overlay;
extern int *cg_synchronousClients;
extern int *cg_blood;
extern int *cg_predictItems;

cvartable_t cvarTable[] = {
    {&cg_overlay, "cg_overlay", "1", 0},
    {&cg_debug, "cg_debug", "0", 0},
    {&cg_debugEvents, "cg_debugevents", "0", 0},
    {&cg_errorDecay, "cg_errordecay", "100", 0},
    {&cg_nopredict, "cg_nopredict", "0", 0},
    {&cg_showmiss, "cg_showmiss", "0", 0},
    {&cg_predictItems, "cg_predictItems", "1", 0},
    {&cg_blood, "com_blood", "1", 0},
    {&cg_synchronousClients, "g_syncronousClients", "0", 0},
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

int CG_CrosshairPlayer(void)
{
    if (!g_client->valid)
        return -1;
    return g_client->value;
}

int CG_LastAttacker(void)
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


void CG_LoadWorldMap(void)
{
    int checksum;
    char name[MAX_QPATH];

    COM_StripExtension(cgs.mapname, name);
    strcat(name, "/aas.zip");
    FS_UnloadZipFile("botfiles/botfiles.zip");
    FS_UnloadZipFile(name);
    COM_StripExtension(cgs.mapname, name);
    strcat(name, "/bsp.zip");
    FS_LoadZipFile(name);
    UI_UpdateLoadingScreen();
    CM_LoadMap(cgs.mapname, 1, &checksum);
    UI_UpdateLoadingScreen();
    RE_ClearScene();
    RE_LoadWorldMap(cgs.mapname);
    UI_UpdateLoadingScreen();
    FS_UnloadZipFile(name);
    COM_StripExtension(cgs.mapname, name);
    strcat(name, "/textures.zip");
    FS_LoadZipFile(name);
    UI_UpdateLoadingScreen();
    RE_FinishWorldShaders();
    UI_UpdateLoadingScreen();
    FS_UnloadZipFile(name);
    Loading_FadeInLevelshot();
}

void CG_RegisterItemSounds(int itemNum)
{
    gitem_t *item;
    char data[MAX_QPATH];
    char *s, *start;
    int len;

    item = &bg_itemlist[itemNum];

    S_RegisterSound(item->pickup_sound);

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
        Com_Memcpy(data, start, len);
        data[len] = 0;
        if (*s) {
            s++;
        }

        if (!Q_stricmp(data + len - 3, "adp")) {
            S_RegisterSound(data);
        }
    }

    if (item->giType == IT_POWERUP) {
        switch (item->giTag) {
        case PW_FLIGHT:
            cgs.flightSound = S_RegisterSound("sound/items/flight.adp");
            break;
        case PW_QUAD:
            cgs.quadSound = S_RegisterSound("sound/items/damage3.adp");
            break;
        }
    } else if (item->giType == IT_HOLDABLE && item->giTag == HI_MEDKIT) {
        cgs.medkitSound = S_RegisterSound("sound/items/use_medkit.adp");
    }
}

void CG_RegisterItemVisuals(int itemNum)
{
    itemInfo_t *itemInfo;
    gitem_t *item;

    if (!cgs.loading) {
        return;
    }

    itemInfo = &cg_items[itemNum];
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
            cgs.quadShader = RE_RegisterShader("powerups/quad");
            cgs.quadWeaponShader = RE_RegisterShader("powerups/quadWeapon");
            break;
        case PW_BATTLESUIT:
            cgs.battleSuitShader = RE_RegisterShader("powerups/battleSuit");
            cgs.battleWeaponShader = RE_RegisterShader("powerups/battleWeapon");
            break;
        case PW_INVIS:
            cgs.invisShader = RE_RegisterShader("powerups/invisibility");
            break;
        case PW_REGEN:
            cgs.regenShader = RE_RegisterShader("powerups/regen");
            break;
        case PW_HASTE:
            cgs.hastePuffShader = RE_RegisterShader("hasteSmokePuff");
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
    UI_UpdateLoadingScreen();

    if (cgs.timelimit) {
        cgs.oneMinuteSound = S_RegisterSound("sound/feedback/1_minute.adp");
        cgs.fiveMinuteSound = S_RegisterSound("sound/feedback/5_minute.adp");
        cgs.suddenDeathSound = S_RegisterSound("sound/feedback/sudden_death.adp");
    }

    if (cgs.fraglimit) {
        cgs.oneFragSound = S_RegisterSound("sound/feedback/1_frag.adp");
        cgs.twoFragSound = S_RegisterSound("sound/feedback/2_frags.adp");
        cgs.threeFragSound = S_RegisterSound("sound/feedback/3_frags.adp");
    }

    if (cgs.gametype == GT_SINGLE_PLAYER) {
        cgs.youWinSound = S_RegisterSound("sound/player/announce/youwin.adp");
        cgs.accuracySound = S_RegisterSound("sound/feedback/accuracy.adp");
        cgs.impressiveSound2 = S_RegisterSound("sound/feedback/impressive_a.adp");
        cgs.excellentSound2 = S_RegisterSound("sound/feedback/excellent_a.adp");
        cgs.gauntletSound = S_RegisterSound("sound/feedback/gauntlet.adp");
        cgs.fragsSound = S_RegisterSound("sound/feedback/frags.adp");
        cgs.perfectSound = S_RegisterSound("sound/feedback/perfect.adp");
    } else if (cgs.gametype == GT_TOURNAMENT) {
        cgs.count3Sound = S_RegisterSound("sound/feedback/three.adp");
        cgs.count2Sound = S_RegisterSound("sound/feedback/two.adp");
        cgs.count1Sound = S_RegisterSound("sound/feedback/one.adp");
        cgs.countFightSound = S_RegisterSound("sound/feedback/fight.adp");
        cgs.countPrepareSound = S_RegisterSound("sound/feedback/prepare.adp");
    } else if (cgs.gametype >= GT_TEAM) {
        cgs.redLeadsSound = S_RegisterSound("sound/feedback/redleads.adp");
        cgs.blueLeadsSound = S_RegisterSound("sound/feedback/blueleads.adp");
        cgs.teamsTiedSound = S_RegisterSound("sound/feedback/teamstied.adp");
        cgs.hitTeamSound = S_RegisterSound("sound/feedback/hit_teammate.adp");
    }

    cgs.tracerSound = S_RegisterSound("sound/weapons/machinegun/buletby1.adp");
    cgs.selectSound = S_RegisterSound("sound/weapons/change.adp");
    cgs.wearOffSound = S_RegisterSound("sound/items/wearoff.adp");
    cgs.useNothingSound = S_RegisterSound("sound/items/use_nothing.adp");
    cgs.gibSound = S_RegisterSound("sound/player/gibsplt1.adp");
    cgs.gibBounce1Sound = S_RegisterSound("sound/player/gibimp1.adp");
    cgs.gibBounce2Sound = S_RegisterSound("sound/player/gibimp2.adp");
    cgs.gibBounce3Sound = S_RegisterSound("sound/player/gibimp3.adp");

    cgs.teleInSound = S_RegisterSound("sound/world/telein.adp");
    cgs.teleOutSound = S_RegisterSound("sound/world/teleout.adp");
    cgs.respawnSound = S_RegisterSound("sound/items/respawn1.adp");

    cgs.noAmmoSound = S_RegisterSound("sound/weapons/noammo.adp");

    cgs.talkSound = S_RegisterSound("sound/player/talk.adp");
    cgs.landSound = S_RegisterSound("sound/player/land1.adp");

    cgs.hitSound = S_RegisterSound("sound/feedback/hit.adp");

    cgs.impressiveSound = S_RegisterSound("sound/feedback/impressive_a.adp");
    cgs.excellentSound = S_RegisterSound("sound/feedback/excellent_a.adp");
    cgs.deniedSound = S_RegisterSound("sound/feedback/denied.adp");
    cgs.humiliationSound = S_RegisterSound("sound/feedback/humiliation.adp");

    cgs.takenLeadSound = S_RegisterSound("sound/feedback/takenlead.adp");
    cgs.tiedLeadSound = S_RegisterSound("sound/feedback/tiedlead.adp");
    cgs.lostLeadSound = S_RegisterSound("sound/feedback/lostlead.adp");

    cgs.watrInSound = S_RegisterSound("sound/player/watr_in.adp");
    cgs.watrOutSound = S_RegisterSound("sound/player/watr_out.adp");
    cgs.watrUnSound = S_RegisterSound("sound/player/watr_un.adp");

    cgs.jumpPadSound = S_RegisterSound("sound/world/jumppad.adp");

    for (i = 0; i < 2; i++) {
        Com_sprintf(name, sizeof(name), "sound/player/footsteps/step%i.adp", i + 1);
        cgs.footsteps[FOOTSTEP_NORMAL][i] = S_RegisterSound(name);

        Com_sprintf(name, sizeof(name), "sound/player/footsteps/boot%i.adp", i + 1);
        cgs.footsteps[FOOTSTEP_BOOT][i] = S_RegisterSound(name);

        Com_sprintf(name, sizeof(name), "sound/player/footsteps/flesh%i.adp", i + 1);
        cgs.footsteps[FOOTSTEP_FLESH][i] = S_RegisterSound(name);

        Com_sprintf(name, sizeof(name), "sound/player/footsteps/mech%i.adp", i + 1);
        cgs.footsteps[FOOTSTEP_MECH][i] = S_RegisterSound(name);

        Com_sprintf(name, sizeof(name), "sound/player/footsteps/energy%i.adp", i + 1);
        cgs.footsteps[FOOTSTEP_ENERGY][i] = S_RegisterSound(name);

        Com_sprintf(name, sizeof(name), "sound/player/footsteps/splash%i.adp", i + 1);
        cgs.footsteps[FOOTSTEP_SPLASH][i] = S_RegisterSound(name);

        Com_sprintf(name, sizeof(name), "sound/player/footsteps/clank%i.adp", i + 1);
        cgs.footsteps[FOOTSTEP_METAL][i] = S_RegisterSound(name);
    }

    UI_UpdateLoadingScreen();
    FS_UnloadZipFile("cgame/sound_main.zip");
}

void CG_RegisterModels(void)
{
    FS_LoadZipFile("cgame/model_main.zip");
    UI_UpdateLoadingScreen();

    cgs.armorModel = RE_RegisterModel("models/powerups/armor/armor_yel.md3", 2);

    cgs.machinegunBrassModel = RE_RegisterModel("models/weapons2/shells/m_shell.md3", 2);
    cgs.shotgunBrassModel = RE_RegisterModel("models/weapons2/shells/s_shell.md3", 2);

    cgs.gibAbdomen = RE_RegisterModel("models/gibs/abdomen.md3", 2);
    cgs.gibArm = RE_RegisterModel("models/gibs/arm.md3", 2);
    cgs.gibChest = RE_RegisterModel("models/gibs/chest.md3", 2);
    cgs.gibFist = RE_RegisterModel("models/gibs/fist.md3", 2);
    cgs.gibFoot = RE_RegisterModel("models/gibs/foot.md3", 2);
    cgs.gibForearm = RE_RegisterModel("models/gibs/forearm.md3", 2);
    cgs.gibIntestine = RE_RegisterModel("models/gibs/intestine.md3", 2);
    cgs.gibLeg = RE_RegisterModel("models/gibs/leg.md3", 2);
    cgs.gibSkull = RE_RegisterModel("models/gibs/skull.md3", 2);
    cgs.gibBrain = RE_RegisterModel("models/gibs/brain.md3", 2);

    cgs.bulletFlashModel = RE_RegisterModel("models/weaphits/bullet.md3", 2);
    cgs.ringFlashModel = RE_RegisterModel("models/weaphits/ring02.md3", 2);
    cgs.dishFlashModel = RE_RegisterModel("models/weaphits/boom01.md3", 2);
    cgs.teleportEffectModel = RE_RegisterModel("models/misc/telep.md3", 2);

    if (cgs.gametype == GT_SINGLE_PLAYER) {
        cgs.podiumModel = RE_RegisterModel("models/mapobjects/podium/podium4.md3", 2);
    }

    UI_UpdateLoadingScreen();
    FS_UnloadZipFile("cgame/model_main.zip");
}

void CG_RegisterGraphics(void)
{
    int i;

    FS_LoadZipFile("cgame/gfx_main.zip");
    UI_UpdateLoadingScreen();

    cgs.viewBloodShader = RE_RegisterShader("viewBloodBlend");

    cgs.smokePuffShader = RE_RegisterShader("smokePuff");
    cgs.shotgunSmokePuffShader = RE_RegisterShader("shotgunSmokePuff");
    cgs.plasmaBallShader = RE_RegisterShader("sprites/plasma1");
    cgs.bloodTrailShader = RE_RegisterShader("bloodTrail");
    cgs.connectionShader = RE_RegisterShader("disconnected");

    cgs.waterBubbleShader = RE_RegisterShader("waterBubble");

    cgs.tracerShader = RE_RegisterShader("gfx/misc/tracer");
    cgs.selectShader = RE_RegisterShader("gfx/2d/select");

    cgs.noammoShader = RE_RegisterShader("icons/noammo");

    cgs.balloonShader = RE_RegisterShader("sprites/balloon3");

    cgs.bloodExplosionShader = RE_RegisterShader("bloodExplosion");

    cgs.teleportEffectShader = RE_RegisterShader("teleportEffect");

    cgs.medalImpressive = RE_RegisterShaderNoMip("medal_impressive");
    cgs.medalExcellent = RE_RegisterShaderNoMip("medal_excellent");
    cgs.medalGauntlet = RE_RegisterShaderNoMip("medal_gauntlet");

    cgs.bulletMarkShader = RE_RegisterShader("gfx/damage/bullet_mrk");
    cgs.burnMarkShader = RE_RegisterShader("gfx/damage/burn_med_mrk");
    cgs.holeMarkShader = RE_RegisterShader("gfx/damage/hole_lg_mrk");
    cgs.energyMarkShader = RE_RegisterShader("gfx/damage/plasma_mrk");
    cgs.shadowMarkShader = RE_RegisterShader("markShadow");
    cgs.wakeMarkShader = RE_RegisterShader("wake");
    cgs.bloodMarkShader = RE_RegisterShader("bloodMark");

    cgs.armorIcon = RE_RegisterShader("icons/iconr_yellow");

    cgs.lcdImpressive = DC_RegisterVmuImage("ui/lcd/impressive.lcd", 0);
    cgs.lcdExcellent = DC_RegisterVmuImage("ui/lcd/excellent.lcd", 0);
    cgs.lcdGauntlet = DC_RegisterVmuImage("ui/lcd/gauntlet.lcd", 0);

    for (i = 0; i < NUM_CROSSHAIRS; i++) {
        cgs.crosshairShader[i] = RE_RegisterShader(va("gfx/2d/crosshair%c", 'a' + i));
    }

    if (cgs.gametype == GT_SINGLE_PLAYER) {
        cgs.medalAccuracy = RE_RegisterShaderNoMip("menu/medals/medal_accuracy");
        cgs.medalImpressive2 = RE_RegisterShaderNoMip("menu/medals/medal_impressive");
        cgs.medalExcellent2 = RE_RegisterShaderNoMip("menu/medals/medal_excellent");
        cgs.medalGauntlet2 = RE_RegisterShaderNoMip("menu/medals/medal_gauntlet");
        cgs.medalFrags = RE_RegisterShaderNoMip("menu/medals/medal_frags");
        cgs.medalVictory = RE_RegisterShaderNoMip("menu/medals/medal_victory");
    } else if (cgs.gametype >= GT_TEAM) {
        cgs.friendShader = RE_RegisterShader("sprites/foe");
        cgs.redQuadShader = RE_RegisterShader("powerups/blueflag");
        cgs.redFlagShader = RE_RegisterShader("icons/iconf_red");
        cgs.blueFlagShader = RE_RegisterShader("icons/iconf_blu");
    }

    if (numLocalViews == 1) {
        cgs.hudStatShader = RE_RegisterShaderNoMip("gfx/hud/stat3.tga");
    } else if (numLocalViews >= 3) {
        cgs.evilFaceShader = RE_RegisterShaderNoMip("gfx/hud/evilface");
    }

    UI_UpdateLoadingScreen();
    FS_UnloadZipFile("cgame/gfx_main.zip");
}

void CG_RegisterMedia(void)
{
    int i;
    char zipName[MAX_QPATH];
    char items[MAX_ITEMS + 1];

    cgs.numInlineModels = CM_NumInlineModels();
    for (i = 1; i < cgs.numInlineModels; i++) {
        char name[MAX_QPATH];
        vec3_t mins, maxs;
        int j;

        Com_sprintf(name, sizeof(name), "*%i", i);
        cgs.inlineDrawModel[i] = RE_RegisterModel(name, 2);
        R_ModelBounds(cgs.inlineDrawModel[i], mins, maxs);
        for (j = 0; j < 3; j++) {
            cgs.inlineModelMidpoints[i][j] = mins[j] + 0.5f * (maxs[j] - mins[j]);
        }
    }

    COM_StripExtension(cgs.mapname, zipName);
    strcat(zipName, "/game.zip");
    FS_LoadZipFile(zipName);
    UI_UpdateLoadingScreen();

    strcpy(items, CG_ConfigString(CS_ITEMS));

    for (i = 1; i < bg_numItems; i++) {
        if (items[i] == '1') {
            CG_RegisterItemSounds(i);
            CG_RegisterItemVisuals(i);
        }
    }
    UI_UpdateLoadingScreen();

    for (i = 1; i < MAX_SOUNDS; i++) {
        const char *soundName;

        soundName = CG_ConfigString(CS_SOUNDS + i);
        if (!soundName[0]) {
            break;
        }
        if (soundName[0] == '*') {
            continue;
        }
        cgs.gameSounds[i] = S_RegisterSound(soundName);
    }
    UI_UpdateLoadingScreen();

    for (i = 1; i < MAX_MODELS; i++) {
        const char *modelName;

        modelName = CG_ConfigString(CS_MODELS + i);
        if (!modelName[0]) {
            break;
        }
        cgs.gameModels[i] = RE_RegisterModel(modelName, 2);
    }

    if (cgs.gametype == GT_CTF) {
        cgs.redFlagModel = RE_RegisterModel("models/flags/r_flag.md3", 2);
        cgs.blueFlagModel = RE_RegisterModel("models/flags/b_flag.md3", 2);
    }

    UI_UpdateLoadingScreen();
    FS_UnloadZipFile(zipName);
}

void CG_RegisterClients(void)
{
    int i;

    if (!cls.splitScreen) {
        cgs.localCg[0] = Hunk_Alloc(sizeof(cg_t), "cg");
        CL_BindCGameClient(0, 0, cgs.localCg[0]);
    }

    for (i = 0; i < MAX_CLIENTS; i++) {
        const char *clientInfo;
        char *v;

        clientInfo = CG_ConfigString(CS_PLAYERS + i);
        if (!clientInfo[0]) {
            continue;
        }
        if (cls.splitScreen) {
            v = Info_ValueForKey(clientInfo, "client");
            if (v[0]) {
                cgs.localCg[i] = Hunk_Alloc(sizeof(cg_t), "cg");
                CL_BindCGameClient(atoi(v), i, cgs.localCg[i]);
            }
        }
        if (cgs.localCg[i]) {
            cgs.localCg[i]->weaponSelect = WP_MACHINEGUN;
        }
        CG_NewClientInfo(i);
    }

    UI_UpdateLoadingScreen();
}

const char *CG_ConfigString(int index)
{
    if (index < 0 || index >= MAX_CONFIGSTRINGS) {
        ErrorDrop("CG_ConfigString: bad index: %i", index);
    }
    return cls.gameState.stringData + cls.gameState.stringOffsets[index];
}

void CG_StartMusic(void)
{
    const char *s;
    int track;

    s = CG_ConfigString(CS_MUSIC);
    if (clsDemoPlayback) {
        track = 1;
    } else if (cgs.musicTrack > 0) {
        track = cgs.musicTrack - 1;
    } else if (!Q_stricmpn(s, "music/track", 11)) {
        track = atoi(s + 11);
    } else {
        track = 0;
    }
    DC_PlayCDTrack(track);
}

void CG_Init(void)
{
    const char *s;

    memset(&cgs, 0, sizeof(cgs));
    memset(cg_entities, 0, sizeof(cg_entities));
    memset(cg_weapons, 0, sizeof(cg_weapons));
    memset(cg_items, 0, sizeof(cg_items));
    memset(&cgScoreboard, 0, sizeof(cgScoreboard));

    cg_addMarks = cls.numLocalClients == 1;
    cg_shadows = cls.numLocalClients == 1;
    cg_brassTime = cls.numLocalClients == 1;
    cg_simpleItems = cls.numLocalClients >= 2;
    cg_footsteps = cls.numLocalClients == 1;
    cg_tracerChance = cls.numLocalClients == 1;

    cgs.loading = qtrue;
    UI_UpdateLoadingScreen();

    CG_InitConsoleCommands();

    s = CG_ConfigString(CS_GAME_VERSION);
    if (strcmp(s, GAME_VERSION)) {
        ErrorDrop("Client/Server game mismatch: %s/%s", GAME_VERSION, s);
    }

    s = CG_ConfigString(CS_LEVEL_START_TIME);
    cgs.levelStartTime = atoi(s);

    CG_ParseServerinfo();

    CG_LoadWorldMap();

    CG_RegisterModels();
    CG_RegisterGraphics();
    CG_RegisterSounds();
    CG_RegisterMedia();
    CG_RegisterClients();

    CG_InitLocalEntities();

    CG_InitMarkPolys();

    UI2_LoadIngameAssets();

    FS_UnloadZipFile(NULL);

    cgs.loading = qfalse;
}

void CG_PrimeLocalClient(int clientNum, int serverMessageNum, int serverCommandSequence)
{
    cgs.localCg[clientNum]->processedSnapshotNum = serverMessageNum;
    cgs.localCg[clientNum]->serverCommandSequence = serverCommandSequence;
    cgs.localCg[clientNum]->warmup = atoi(CG_ConfigString(CS_WARMUP));
}
