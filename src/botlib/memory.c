/* l_memory.c; the DC build allocates from two zones: botzone and a route zone. */
#define BOTZONE_SIZE 0x133333
#define MAX_ROUTEZONE_SIZE 0x100000

extern void *g_8c159044;
extern void *g_8c159048;

void *BotImport_HunkAlloc(int size);
void *fn_8c06cac2(void *base, int size, char *name);
void *fn_8c06c816(void *zone, unsigned long size);
void fn_8c06c86c(void *zone, void *ptr);
void fn_8c06c78a(void *zone);
int Hunk_MemoryRemaining(void);
void Com_Error(int level, const char *fmt, ...);
void *memset(void *d, int c, unsigned long n);

void fn_8c03396c(void)
{
    void *ptr;

    ptr = BotImport_HunkAlloc(BOTZONE_SIZE);
    g_8c159044 = fn_8c06cac2(ptr, BOTZONE_SIZE, "botzone");
}

void fn_8c033988(void)
{
    g_8c159044 = (void *)0;
    g_8c159048 = (void *)0;
}

void *fn_8c033994(unsigned long size)
{
    void *ptr;
    int zonesize;

    if (!g_8c159048) {
        zonesize = Hunk_MemoryRemaining() - 1024;
        if (zonesize > MAX_ROUTEZONE_SIZE) zonesize = MAX_ROUTEZONE_SIZE;
        g_8c159048 = fn_8c06cac2(BotImport_HunkAlloc(zonesize), zonesize, "botroute");
    }
    ptr = fn_8c06c816(g_8c159048, size);
    return ptr;
}

void fn_8c0339dc(void *ptr)
{
    fn_8c06c86c(g_8c159048, ptr);
}

void *GetMemory(unsigned long size)
{
    void *ptr;

    ptr = fn_8c06c816(g_8c159044, size);
    if (!ptr) {
        fn_8c06c78a(g_8c159044);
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
    fn_8c06c86c(g_8c159044, ptr);
}

void PrintUsedMemorySize(void)
{
}

void PrintMemoryLabels(void)
{
}
