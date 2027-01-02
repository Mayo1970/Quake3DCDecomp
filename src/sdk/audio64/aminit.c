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
extern AM_GLOBALS gAmSystem;
extern Sint32 gAmCallbackHandler;
extern char acg_driverName[];

extern void amErrorSet(Sint32 code, const char *msg);
extern void amErrorClear(void);
extern void amVoiceInit(void);
extern Bool amHeapGetInfo(Uint32 *base, Uint32 *size);
extern Bool amHeapInit(Uint32 base, Uint32 size);
extern Bool amSoundStopAll(void);
extern void acSystemShutdown(void);
extern void amHeapShutdown(void);

Bool amInit(void)
{
    Uint32 base;
    Uint32 size;

    if (gAmSystem.installed) {
        amErrorSet(304, "amInit - Driver already installed");
        return FALSE;
    }
    memset(&gAmSystem, 0, sizeof(AM_GLOBALS));
    gAmCallbackHandler = 0;
    amErrorClear();
    amVoiceInit();
    if (!amHeapGetInfo(&base, &size)) {
        amErrorSet(503, "amInit - amHeapGetInfo() failed");
        return FALSE;
    }
    if (!amHeapInit(base, size)) {
        amErrorSet(503, "amInit - amHeapInit() failed");
        return FALSE;
    }
    gAmSystem.installed = TRUE;
    return TRUE;
}

void amShutdown(void)
{
    if (gAmSystem.installed) {
        amSoundStopAll();
        acSystemShutdown();
        amHeapShutdown();
        gAmSystem.installed = FALSE;
    }
}

char *amGetDriverName(void)
{
    return acg_driverName;
}
