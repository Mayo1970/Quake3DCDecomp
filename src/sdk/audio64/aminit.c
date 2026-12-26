/* Audio64 amInit: driver state setup and teardown; names of the two helpers after amInit are unknown. */
typedef long Sint32;
typedef unsigned long Uint32;
typedef Sint32 Bool;
typedef unsigned long size_t;
#define NULL 0
#define TRUE 1
#define FALSE 0
extern void *memset(void *d, int c, size_t n);

typedef struct {
    Sint32 installed;
    char other[0x1ccc];
} AM_GLOBALS;
extern AM_GLOBALS g_8c52b400;
extern Sint32 g_8c10f398;
extern char g_8c526c8c[];

extern void amErrorSet(Sint32 code, const char *msg);
extern void amErrorClear(void);
extern void fn_8c0e0c7e(void);
extern Bool amHeapGetInfo(Uint32 *base, Uint32 *size);
extern Bool amHeapInit(Uint32 base, Uint32 size);
extern Bool fn_8c0e06b2(void);
extern void fn_8c0bb340(void);
extern void fn_8c0df27c(void);

Bool amInit(void)
{
    Uint32 base;
    Uint32 size;

    if (g_8c52b400.installed) {
        amErrorSet(304, "amInit - Driver already installed");
        return FALSE;
    }
    memset(&g_8c52b400, 0, sizeof(AM_GLOBALS));
    g_8c10f398 = 0;
    amErrorClear();
    fn_8c0e0c7e();
    if (!amHeapGetInfo(&base, &size)) {
        amErrorSet(503, "amInit - amHeapGetInfo() failed");
        return FALSE;
    }
    if (!amHeapInit(base, size)) {
        amErrorSet(503, "amInit - amHeapInit() failed");
        return FALSE;
    }
    g_8c52b400.installed = TRUE;
    return TRUE;
}

void fn_8c0dc306(void)
{
    if (g_8c52b400.installed) {
        fn_8c0e06b2();
        fn_8c0bb340();
        fn_8c0df27c();
        g_8c52b400.installed = FALSE;
    }
}

char *fn_8c0dc32e(void)
{
    return g_8c526c8c;
}
