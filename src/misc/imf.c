/* DC network IMF glue: ISP settings get/set and a zone allocator for the IMF library. */
typedef struct memzone_s memzone_t;

typedef struct {
    char user[98];
    char isp[196];
    char dial[144];
} imfcfg_t;

typedef struct {
    void *(*alloc)(unsigned int size);
    void (*free)(void *ptr);
} imfmem_t;

void *memset(void *dest, int c, unsigned long count);
unsigned long strlen(const char *s);
char *strcpy(char *d, const char *s);
#define strcpy _builtin_strcpy
void Sys_Error(const char *fmt, ...);
void Zone_Check(memzone_t *zone);
void *Zone_Alloc(memzone_t *zone, int size);
void Zone_Free(memzone_t *zone, void *ptr);
memzone_t *Z_CreateZone(void *buf, int size, const char *name);
void *Hunk_AllocateTempMemory(int size);
void Hunk_FreeTempMemory(void *buf);
int NG_GetAccount(int mode, char *out);
int NG_GetDialConfig(char *out);
int NG_SetAccount(int mode, char *in);
int NG_SetDialConfig(char *in);
int NG_SaveConfig(void);
int NG_SignupInit(imfmem_t *mem);
void NG_ReloadConfig(void);
void NG_SignupShutdown(void);
void NG_SignupStop(void);
void IMF_FlashInit(imfmem_t *mem);
void IMF_FlashShutdown(void);
void IMF_FlashGetDial(char *out);
void IMF_FlashSetDial(char *in);
void IMF_FlashFlush(void);
extern int netUseLan;

static void *imfZoneBuffer;
static memzone_t *imfZone;

int IMF_GetAccountStatus(int mode)
{
    char buf[196];
    int r;

    if (mode == 0 || mode == 1) {
        r = NG_GetAccount(mode, buf);
        if (r == 10001)
            return 1;
        else if (r == 10000)
            return 2;
    }
    return 0;
}

int IMF_ReadConfig(int mode, imfcfg_t *p)
{
    char buf[196];
    int ok;
    int r;

    (void)buf;
    memset(p, 0, sizeof(*p));
    ok = 0;
    if (mode == 0 || mode == 1) {
        r = NG_GetDialConfig(p->user);
        if (r != 0)
            goto done;
        r = NG_GetAccount(mode, p->isp);
        if (r != -10002 && r != 10001 && r != 10000)
            goto done;
        ok = 1;
    } else if (mode == 99) {
        IMF_FlashGetDial(p->dial);
        ok = 1;
    }
done:
    if (!ok)
        memset(p, 0, sizeof(*p));
    return ok;
}

int IMF_WriteConfig(int mode, imfcfg_t *p)
{
    int ok;
    int r;

    ok = 0;
    if (mode == 0 || mode == 1) {
        r = NG_SetAccount(mode, p->isp);
        if (r != 0)
            goto done;
        r = NG_SetDialConfig(p->user);
        if (r != 0)
            goto done;
        NG_SaveConfig();
        ok = 1;
    } else if (mode == 99) {
        IMF_FlashSetDial(p->dial);
        IMF_FlashFlush();
        ok = 1;
    }
done:
    return ok;
}

void *IMF_Malloc(unsigned int size)
{
    void *p;

    Zone_Check(imfZone);
    if (size <= 0)
        size = 8;
    p = Zone_Alloc(imfZone, size);
    if (!p)
        Sys_Error("IMF_Malloc: failed on %d bytes", size);
    memset(p, 0, size);
    return p;
}

void IMF_Free(void *ptr)
{
    Zone_Free(imfZone, ptr);
}

char *IMF_CopyString(const char *s)
{
    char *d;

    d = IMF_Malloc(strlen(s) + 1);
    strcpy(d, s);
    return d;
}

void IMF_Init(void)
{
    imfmem_t mem;

    if (!imfZoneBuffer) {
        imfZoneBuffer = Hunk_AllocateTempMemory(0x20000);
        imfZone = Z_CreateZone(imfZoneBuffer, 0x20000, "imf");
        mem.alloc = IMF_Malloc;
        mem.free = IMF_Free;
        if (!netUseLan)
            NG_SignupInit(&mem);
        else
            IMF_FlashInit(&mem);
    }
}

void IMF_Shutdown(void)
{
    if (imfZoneBuffer) {
        if (!netUseLan) {
            NG_ReloadConfig();
            NG_SignupShutdown();
        } else {
            IMF_FlashShutdown();
        }
        Hunk_FreeTempMemory(imfZoneBuffer);
        imfZoneBuffer = 0;
    }
}

void IMF_Restart(void)
{
    imfmem_t mem;

    NG_SignupStop();
    NG_ReloadConfig();
    NG_SignupShutdown();
    mem.alloc = IMF_Malloc;
    mem.free = IMF_Free;
    NG_SignupInit(&mem);
}
