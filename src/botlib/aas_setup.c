/* AAS setup and shutdown from be_aas_main.c; aas_world_t is 0x11d0 bytes on the Dreamcast. */
typedef struct {
    int loaded;
    int initialized;
    int savefile;
    int bspchecksum;
    float time;
    int numframes;
    char unknown0[0x124 - 24];
    int maxentities;
    int maxclients;
    struct aas_entity_s *entities;
    char unknown1[0x11d0 - 0x130];
} aas_world_t;

extern aas_world_t aasworld;

float LibVarValue(char *var_name, char *value);
void FreeMemory(void *ptr);
void *GetClearedHunkMemory(unsigned long size);
void AAS_InvalidateEntities(void);
void AAS_ShutdownAlternativeRouting(void);
void AAS_DumpBSPData(void);
void AAS_FreeRoutingCaches(void);
void AAS_FreeAASLinkHeap(void);
void AAS_FreeAASLinkedEntities(void);
void AAS_DumpAASData(void);
void *memset(void *dest, int c, unsigned long count);
void BotImport_Print(int type, char *fmt, ...);

int AAS_Setup(void)
{
    aasworld.maxclients = (int)LibVarValue("maxclients", "4");
    aasworld.maxentities = (int)LibVarValue("maxentities", "128");
    if (aasworld.entities)
        FreeMemory(aasworld.entities);
    aasworld.entities = GetClearedHunkMemory(aasworld.maxentities * 148);
    AAS_InvalidateEntities();
    aasworld.numframes = 0;
    return 0;
}

void AAS_Shutdown(void)
{
    AAS_ShutdownAlternativeRouting();
    AAS_DumpBSPData();
    AAS_FreeRoutingCaches();
    AAS_FreeAASLinkHeap();
    AAS_FreeAASLinkedEntities();
    AAS_DumpAASData();
    if (aasworld.entities)
        FreeMemory(aasworld.entities);
    memset(&aasworld, 0, sizeof(aas_world_t));
    aasworld.initialized = 0;
    BotImport_Print(1, "AAS shutdown.\n");
}
