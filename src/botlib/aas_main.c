/* Error print, string indexes, init state, frame start and map loading from be_aas_main.c. */
typedef struct {
    int loaded;
    int initialized;
    int savefile;
    int bspchecksum;
    float time;
    int numframes;
    char filename[64];
    char mapname[64];
    char unknown0[0x130 - 0x98];
    char *configstrings[1024];
    int indexessetup;
    char unknown1[0x11bc - 0x1134];
    int frameroutingupdates;
} aas_world_t;

extern aas_world_t aasworld;

/* SHC's stdarg.h is unavailable; this reproduces its va_start for a last named argument of 4 bytes. */
#define VA_START(ap, last) ((ap) = ((unsigned long)((char *)&(last) + 4) & 3) ? \
    (char *)&(last) + 8 : (char *)&(last) + 4)

void BotImport_Print(int type, char *fmt, ...);
int Q_vsnprintf(char *dest, const char *fmt, char *args, int size);
int Q_stricmp(const char *s1, const char *s2);
unsigned long strlen(const char *s);
#define strcpy _builtin_strcpy
void *GetMemory(unsigned long size);
void AAS_InitRouting(void);
void AAS_InvalidateEntities(void);
void AAS_ResetEntityLinks(void);
int AAS_LoadBSPFile(void);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
int AAS_LoadAASFile(char *filename);
char *strncpy(char *dest, const char *src, unsigned long count);
void AAS_FreeRoutingCaches(void);
void AAS_InitSettings(void);
void AAS_InitAASLinkHeap(void);
void AAS_InitAASLinkedEntities(void);
void AAS_InitAlternativeRouting(void);

void AAS_Error(char *fmt, ...)
{
    char str[128];
    char *arglist;

    VA_START(arglist, fmt);
    Q_vsnprintf(str, fmt, arglist, sizeof(str));
    BotImport_Print(4, str);
}

char *AAS_StringFromIndex(char *indexname, char *stringindex[], int numindexes, int index)
{
    if (!aasworld.indexessetup) {
        BotImport_Print(3, "%s: index %d not setup\n", indexname, index);
        return "";
    }
    if (index < 0 || index >= numindexes) {
        BotImport_Print(3, "%s: index %d out of range\n", indexname, index);
        return "";
    }
    if (!stringindex[index]) {
        if (index) {
            BotImport_Print(3, "%s: reference to unused index %d\n", indexname, index);
        }
        return "";
    }
    return stringindex[index];
}

int AAS_IndexFromString(char *indexname, char *stringindex[], int numindexes, char *string)
{
    int i;

    if (!aasworld.indexessetup) {
        BotImport_Print(3, "%s: index not setup \"%s\"\n", indexname, string);
        return 0;
    }
    for (i = 0; i < numindexes; i++) {
        if (!stringindex[i])
            continue;
        if (!Q_stricmp(stringindex[i], string))
            return i;
    }
    return 0;
}

char *AAS_ModelFromIndex(int index)
{
    return AAS_StringFromIndex("ModelFromIndex", &aasworld.configstrings[48], 256, index);
}

int AAS_IndexFromModel(char *modelname)
{
    return AAS_IndexFromString("IndexFromModel", &aasworld.configstrings[48], 256, modelname);
}

void AAS_UpdateStringIndexes(int numconfigstrings, char *configstrings[])
{
    int i;

    for (i = 0; i < numconfigstrings; i++) {
        if (configstrings[i]) {
            aasworld.configstrings[i] = (char *)GetMemory(strlen(configstrings[i]) + 1);
            strcpy(aasworld.configstrings[i], configstrings[i]);
        }
    }
    aasworld.indexessetup = 1;
}

int AAS_Loaded(void)
{
    return aasworld.loaded;
}

int AAS_Initialized(void)
{
    return aasworld.initialized;
}

void AAS_SetInitialized(void)
{
    aasworld.initialized = 1;
    BotImport_Print(1, "AAS initialized.\n");
}

void AAS_ContinueInit(float time)
{
    (void)time;
    if (!aasworld.loaded)
        return;
    if (aasworld.initialized)
        return;
    AAS_InitRouting();
    AAS_SetInitialized();
}

int AAS_StartFrame(float time)
{
    aasworld.time = time;
    AAS_InvalidateEntities();
    AAS_ContinueInit(time);
    aasworld.frameroutingupdates = 0;
    aasworld.numframes++;
    return 0;
}

float AAS_Time(void)
{
    return aasworld.time;
}

int AAS_LoadFiles(const char *mapname)
{
    int errnum;
    char aasfile[64];

    strcpy(aasworld.mapname, mapname);
    AAS_ResetEntityLinks();
    AAS_LoadBSPFile();

    Com_sprintf(aasfile, 64, "maps/%s.aas", mapname);
    errnum = AAS_LoadAASFile(aasfile);
    if (errnum != 0)
        return errnum;

    BotImport_Print(1, "loaded %s\n", aasfile);
    strncpy(aasworld.filename, aasfile, 64);
    return 0;
}

int AAS_LoadMap(const char *mapname)
{
    int errnum;

    if (!mapname) {
        return 0;
    }
    aasworld.initialized = 0;
    AAS_FreeRoutingCaches();
    errnum = AAS_LoadFiles(mapname);
    if (errnum != 0) {
        aasworld.loaded = 0;
        return errnum;
    }
    AAS_InitSettings();
    AAS_InitAASLinkHeap();
    AAS_InitAASLinkedEntities();
    AAS_InitAlternativeRouting();
    return 0;
}
