/* l_memory.c; the DC build allocates from two zones: botzone and a route zone. */
#define BOTZONE_SIZE 0x133333
#define MAX_ROUTEZONE_SIZE 0x100000

extern void *botzone;
extern void *botroute;

void *BotImport_HunkAlloc(int size);
void *Z_CreateZone(void *base, int size, char *name);
void *Zone_Alloc(void *zone, unsigned long size);
void Zone_Free(void *zone, void *ptr);
void Zone_PrintStats(void *zone);
int Hunk_MemoryRemaining(void);
void Com_Error(int level, const char *fmt, ...);
void *memset(void *d, int c, unsigned long n);

void BotLib_InitMemory(void)
{
    void *ptr;

    ptr = BotImport_HunkAlloc(BOTZONE_SIZE);
    botzone = Z_CreateZone(ptr, BOTZONE_SIZE, "botzone");
}

void BotLib_ClearMemory(void)
{
    botzone = (void *)0;
    botroute = (void *)0;
}

void *BotLib_GetRouteMemory(unsigned long size)
{
    void *ptr;
    int zonesize;

    if (!botroute) {
        zonesize = Hunk_MemoryRemaining() - 1024;
        if (zonesize > MAX_ROUTEZONE_SIZE) zonesize = MAX_ROUTEZONE_SIZE;
        botroute = Z_CreateZone(BotImport_HunkAlloc(zonesize), zonesize, "botroute");
    }
    ptr = Zone_Alloc(botroute, size);
    return ptr;
}

void BotLib_FreeRouteMemory(void *ptr)
{
    Zone_Free(botroute, ptr);
}

void *GetMemory(unsigned long size)
{
    void *ptr;

    ptr = Zone_Alloc(botzone, size);
    if (!ptr) {
        Zone_PrintStats(botzone);
        Com_Error(0, "BotLib_GetMemory: failure on %d bytes", size);
    }
    return ptr;
}

void *GetClearedMemory(unsigned long size)
{
    void *ptr;

    ptr = GetMemory(size);
    memset(ptr, 0, size);
    return ptr;
}

void *GetHunkMemory(unsigned long size)
{
    void *ptr;

    ptr = GetMemory(size);
    return ptr;
}

void *GetClearedHunkMemory(unsigned long size)
{
    void *ptr;

    ptr = GetMemory(size);
    memset(ptr, 0, size);
    return ptr;
}

void FreeMemory(void *ptr)
{
    Zone_Free(botzone, ptr);
}

void PrintUsedMemorySize(void)
{
}

void PrintMemoryLabels(void)
{
}
