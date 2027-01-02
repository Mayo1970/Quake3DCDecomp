/* be_interface.c; the DC build has no export tables, logging or timing. */
#define PRT_MESSAGE 1
#define PRT_ERROR 3
#define BLERR_NOERROR 0
#define BLERR_LIBRARYNOTSETUP 1
#define BLERR_INVALIDENTITYNUMBER 4

typedef struct botlib_globals_s {
    int botlibsetup;
    int maxentities;
    int maxclients;
    float time;
} botlib_globals_t;
typedef struct bot_entitystate_s bot_entitystate_t;

extern botlib_globals_t botlibglobals;
extern int bot_developer;

void BotImport_Print(int type, char *fmt, ...);
float LibVarGetValue(char *var_name);
float LibVarValue(char *var_name, char *value);
void LibVarSet(char *var_name, char *value);
char *LibVarGetString(char *var_name);
void LibVarDeAllocAll(void);
char *strncpy(char *d, const char *s, unsigned long n);
int PC_AddGlobalDefine(char *string);
void PC_RemoveAllGlobalDefines(void);
int AAS_Setup(void);
void AAS_Shutdown(void);
int AAS_StartFrame(float time);
int AAS_LoadMap(const char *mapname);
int AAS_UpdateEntity(int entnum, bot_entitystate_t *state);
int EA_Setup(void);
void EA_Shutdown(void);
int BotSetupWeaponAI(void);
int BotSetupGoalAI(void);
int BotSetupChatAI(void);
int BotSetupMoveAI(void);
void BotShutdownChatAI(void);
void BotShutdownMoveAI(void);
void BotShutdownGoalAI(void);
void BotShutdownWeaponAI(void);
void BotShutdownWeights(void);
void BotShutdownCharacters(void);
void BotInitLevelItems(void);
void BotSetBrushModelTypes(void);
void BotLib_InitMemory(void);
void BotLib_ClearMemory(void);

int ValidClientNumber(int num, char *str)
{
    if (num < 0 || num > botlibglobals.maxclients) {
        BotImport_Print(PRT_ERROR, "%s: invalid client number %d, [0, %d]\n", str, num, botlibglobals.maxclients);
        return 0;
    }
    return 1;
}

int ValidEntityNumber(int num, char *str)
{
    if (num < 0 || num > botlibglobals.maxentities) {
        BotImport_Print(PRT_ERROR, "%s: invalid entity number %d, [0, %d]\n", str, num, botlibglobals.maxentities);
        return 0;
    }
    return 1;
}

int BotLibSetup(char *str)
{
    if (!botlibglobals.botlibsetup) {
        BotImport_Print(PRT_ERROR, "%s: bot library used before being setup\n", str);
        return 0;
    }
    return 1;
}

int Export_BotLibSetup(void)
{
    int errnum;

    bot_developer = LibVarGetValue("bot_developer");
    BotImport_Print(PRT_MESSAGE, "------- BotLib Initialization -------\n");
    botlibglobals.maxclients = (int)LibVarValue("maxclients", "4");
    botlibglobals.maxentities = (int)LibVarValue("maxentities", "128");
    errnum = AAS_Setup();
    if (errnum != BLERR_NOERROR) return errnum;
    errnum = EA_Setup();
    if (errnum != BLERR_NOERROR) return errnum;
    errnum = BotSetupWeaponAI();
    if (errnum != BLERR_NOERROR) return errnum;
    errnum = BotSetupGoalAI();
    if (errnum != BLERR_NOERROR) return errnum;
    errnum = BotSetupChatAI();
    if (errnum != BLERR_NOERROR) return errnum;
    errnum = BotSetupMoveAI();
    if (errnum != BLERR_NOERROR) return errnum;
    botlibglobals.botlibsetup = 1;
    return BLERR_NOERROR;
}

int Export_BotLibShutdown(void)
{
    if (botlibglobals.botlibsetup) {
        BotShutdownChatAI();
        BotShutdownMoveAI();
        BotShutdownGoalAI();
        BotShutdownWeaponAI();
        BotShutdownWeights();
        BotShutdownCharacters();
        AAS_Shutdown();
        EA_Shutdown();
        LibVarDeAllocAll();
        PC_RemoveAllGlobalDefines();
        botlibglobals.botlibsetup = 0;
        return BLERR_NOERROR;
    }
}

int Export_BotLibVarSet(char *var_name, char *value)
{
    LibVarSet(var_name, value);
    return BLERR_NOERROR;
}

int Export_BotLibVarGet(char *var_name, char *value, int size)
{
    char *varvalue;

    varvalue = LibVarGetString(var_name);
    strncpy(value, varvalue, size - 1);
    value[size - 1] = '\0';
    return BLERR_NOERROR;
}

int Export_BotLibDefine(char *string)
{
    if (!PC_AddGlobalDefine(string)) {
        BotImport_Print(PRT_ERROR, "couldn't add define %s\n", string);
    }
    return BLERR_NOERROR;
}

int Export_BotLibStartFrame(float time)
{
    if (!BotLibSetup("BotStartFrame")) return BLERR_LIBRARYNOTSETUP;
    return AAS_StartFrame(time);
}

int Export_BotLibLoadMap(const char *mapname)
{
    int errnum;

    if (!BotLibSetup("BotLoadMap")) return BLERR_LIBRARYNOTSETUP;
    BotImport_Print(PRT_MESSAGE, "------------ Map Loading ------------\n");
    errnum = AAS_LoadMap(mapname);
    if (errnum != BLERR_NOERROR) return errnum;
    BotInitLevelItems();
    BotSetBrushModelTypes();
    BotImport_Print(PRT_MESSAGE, "-------------------------------------\n");
    return BLERR_NOERROR;
}

int Export_BotLibUpdateEntity(int ent, bot_entitystate_t *state)
{
    if (!BotLibSetup("BotUpdateEntity")) return BLERR_LIBRARYNOTSETUP;
    if (!ValidEntityNumber(ent, "BotUpdateEntity")) return BLERR_INVALIDENTITYNUMBER;
    return AAS_UpdateEntity(ent, state);
}

void Export_BotLibInitMemory(void)
{
    BotLib_InitMemory();
}

void Export_BotLibClearMemory(void)
{
    BotLib_ClearMemory();
}
