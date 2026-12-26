/* common.c; the DC build has no command line, no journal and no memory dump commands. */
#define strcpy _builtin_strcpy
#define NULL 0
#define ERR_FATAL 0
#define MAXPRINTMSG 128
#define HUNK_MAGIC 0x4b4e5548
#define HUNK_FREE_MAGIC 0x45455246
/* SHC's stdarg.h is unavailable; this reproduces its va_start for a 4-byte last named argument. */
#define VA_START(ap, last) ((ap) = ((unsigned long)((char *)&(last) + 4) & 3) ? \
    (char *)&(last) + 8 : (char *)&(last) + 4)

typedef unsigned char byte;
typedef int qboolean;
typedef int jmp_buf[38];

typedef struct cvar_s {
    char *name;
    char *string;
    char *resetString;
    char *latchedString;
    int flags;
    int modified;
    int modificationCount;
    float value;
    int integer;
    struct cvar_s *next;
} cvar_t;

typedef struct {
    int magic;
    int size;
} hunkHeader_t;

typedef struct {
    int mark;
    int permanent;
    int temp;
} hunkUsed_t;

typedef struct memzone_s memzone_t;

typedef struct {
    qboolean allowoverflow;
    qboolean overflowed;
    byte *data;
    int maxsize;
    int cursize;
    int readcount;
    int bit;
} msg_t;

typedef struct {
    int a, b, c;
} sysEvent_t;

int setjmp(jmp_buf env);
void longjmp(jmp_buf env, int val);
void *memset(void *s, int c, unsigned long n);
unsigned long strlen(const char *s);
int Q_vsnprintf(char *dest, const char *fmt, char *argptr, int size);
void *fn_8c06c816(memzone_t *zone, int size);
void fn_8c06c86c(memzone_t *zone, void *ptr);
memzone_t *fn_8c06cac2(void *buf, int size, const char *name);
void fn_8c0aaefa(char *msg);
void fn_8c057fa4(const char *fmt, ...);
void fn_8c05597c(const char *fmt, ...);
int fn_8c057fb0(void);
void fn_8c055780(void);
void Cbuf_Execute(void);
void SV_Frame(int msec);
void fn_8c04ee20(int msec);
void fn_8c07673c(msg_t *buf, byte *data, int length);
int fn_8c052986(sysEvent_t *ev, msg_t *buf);
void fn_8c04e8b0(sysEvent_t *ev, msg_t *buf);
void Cbuf_Init(void);
void Cmd_Init(void);
void Cvar_Init(void);
void fn_8c0aae50(void);
void FS_InitFilesystem(void);
int FS_LoadZipFile(char *name);
cvar_t *Cvar_Get(const char *var_name, const char *var_value, int flags);
void fn_8c0781a6(void);
void SV_Init(void);
void fn_8c04eec0(void);
void fn_8c052772(void);
void fn_8c052638(void);
void fn_8c054fb8(void);
void SV_Shutdown(int a);
void fn_8c04d9e2(void);
void fn_8c0aea14(int a, int b);
void fn_8c04d4a8(void);
void fn_8c04d53a(void);

extern int g_8c5219d8;
extern int g_8c525be4;
extern int g_8c525b6c;
extern byte g_8c232be0[];

void Com_DPrintf(const char *fmt, ...);
void Com_Error(int code, const char *fmt, ...);
void *Z_Malloc(int size);
void *Hunk_Alloc(int size, const char *name);
void Hunk_Clear(void);
void Com_Frame(void);
void fn_8c07444e(void *ptr);

cvar_t *g_8c3e9e18;
cvar_t *com_timescale;
cvar_t *com_sv_running;
cvar_t *com_cl_running;
cvar_t *com_blood;
cvar_t *cl_paused;
int g_8c3e9e30;
int g_8c3e9e34;
int g_8c3e9e38;
int com_frameTime;
int com_errorEntered;
jmp_buf abortframe;
int com_fullyInitialized;
memzone_t *mainzone;
hunkUsed_t hunk_low;
hunkUsed_t hunk_high;
byte *s_hunkData;
int s_hunkTotal;
int hunk_lowBase;
int com_lastTime;

void Com_Printf(const char *fmt, ...)
{
    char *argptr;
    char msg[MAXPRINTMSG];

    VA_START(argptr, fmt);
    Q_vsnprintf(msg, fmt, argptr, sizeof(msg));
    fn_8c0aaefa(msg);
    fn_8c057fa4(msg);
}

void Com_DPrintf(const char *fmt, ...)
{
    char *argptr;
    char msg[MAXPRINTMSG];

    if (!g_8c3e9e18 || !g_8c3e9e18->integer) {
        return;
    }
    msg[0] = '^';
    msg[1] = '5';
    VA_START(argptr, fmt);
    Q_vsnprintf(msg + 2, fmt, argptr, sizeof(msg) - 2);
    fn_8c0aaefa(msg);
    fn_8c057fa4(msg);
}

void Com_Error(int code, const char *fmt, ...)
{
    char *argptr;
    char com_errorMessage[MAXPRINTMSG];

    if (com_errorEntered) {
        fn_8c05597c("recursive error");
    }
    com_errorEntered = 1;

    VA_START(argptr, fmt);
    if (fmt) {
        Q_vsnprintf(com_errorMessage, fmt, argptr, sizeof(com_errorMessage));
    } else {
        com_errorMessage[0] = 0;
    }
    Com_DPrintf("Com_Error: %s\n", com_errorMessage);
    com_errorEntered = 0;
    longjmp(abortframe, code);
}

char *CopyString(const char *in)
{
    char *out;

    if (!in[0]) {
        return "";
    } else if (!in[1] && (in[0] == '0' || in[0] == '1')) {
        if (in[0] == '0') {
            return "0";
        } else {
            return "1";
        }
    }
    out = Z_Malloc(strlen(in) + 1);
    strcpy(out, in);
    return out;
}

void Z_Free(void *ptr)
{
    char c;

    c = *(char *)ptr;
    if (!c) {
        return;
    }
    if (!((char *)ptr)[1] && (c == '0' || c == '1')) {
        return;
    }
    fn_8c07444e(ptr);
}

void fn_8c07444e(void *ptr)
{
    fn_8c06c86c(mainzone, ptr);
}

void *Z_Malloc(int size)
{
    void *buf;

    buf = fn_8c06c816(mainzone, size);
    if (!buf) {
        Com_Error(ERR_FATAL, "Z_Malloc: failure on %d bytes", size);
    }
    memset(buf, 0, size);
    return buf;
}

void *Z_Malloc2(int size)
{
    void *buf;

    buf = fn_8c06c816(mainzone, size);
    if (!buf) {
        Com_Error(ERR_FATAL, "Z_Malloc2: failure on %d bytes", size);
    }
    return buf;
}

/* Written as 48 * 1024, the size keeps Com_InitZoneMemory too large for SHC to expand into Com_Init. */
#define ZONE_SIZE (48 * 1024)

void Com_InitZoneMemory(void)
{
    void *buf;

    buf = Hunk_Alloc(ZONE_SIZE, "zone");
    mainzone = fn_8c06cac2(buf, ZONE_SIZE, "zone");
}

int Hunk_MemoryRemaining(void)
{
    int high;

    high = hunk_high.permanent > hunk_high.temp ? hunk_high.permanent : hunk_high.temp;
    return s_hunkTotal - hunk_low.permanent - high;
}

void Hunk_SetMark(void)
{
    hunk_low.mark = hunk_low.permanent;
    hunk_high.mark = hunk_high.permanent;
}

void Hunk_ClearToMark(void)
{
    hunk_low.permanent = hunk_low.mark;
    hunk_high.permanent = hunk_high.temp = hunk_high.mark;
}

void Hunk_Clear(void)
{
    hunk_low.mark = 0;
    hunk_low.permanent = hunk_lowBase;
    hunk_high.mark = 0;
    hunk_high.permanent = 0;
    hunk_high.temp = 0;
}

void *Hunk_Alloc(int size, const char *name)
{
    byte *buf;
    hunkHeader_t *hdr;

    if (!size) {
        return s_hunkData + hunk_low.permanent;
    }
    size = (size + sizeof(hunkHeader_t) + 3) & ~3;
    if (hunk_low.permanent + hunk_high.temp + size > s_hunkTotal) {
        Com_Error(ERR_FATAL, "Hunk_Alloc failed on %i for %s", size, name);
    }
    buf = s_hunkData + hunk_low.permanent;
    hunk_low.permanent += size;
    memset(buf, 0, size);
    hdr = (hunkHeader_t *)buf;
    hdr->magic = HUNK_MAGIC;
    hdr->size = size;
    return hdr + 1;
}

void *Hunk_AllocateTempMemory(int size)
{
    void *buf;
    hunkHeader_t *hdr;

    size = (size + sizeof(hunkHeader_t) + 3) & ~3;
    if (hunk_high.temp + hunk_low.permanent + size > s_hunkTotal) {
        Com_Error(ERR_FATAL, "Hunk_AllocateTempMemory: failed on %i", size);
    }
    hunk_high.temp += size;
    buf = (void *)(s_hunkData + s_hunkTotal - hunk_high.temp);
    hdr = (hunkHeader_t *)buf;
    buf = (void *)(hdr + 1);
    hdr->magic = HUNK_MAGIC;
    hdr->size = size;
    return buf;
}

void Hunk_FreeTempMemory(void *buf)
{
    hunkHeader_t *hdr;

    hdr = (hunkHeader_t *)buf - 1;
    if (hdr->magic != HUNK_MAGIC) {
        Com_Error(ERR_FATAL, "Hunk_FreeTempMemory: bad magic");
    }
    hdr->magic = HUNK_FREE_MAGIC;
    if ((byte *)hdr != s_hunkData + s_hunkTotal - hunk_high.temp) {
        Com_DPrintf("Hunk_FreeTempMemory: not the final block\n");
    }
    while (hunk_high.temp) {
        hdr = (hunkHeader_t *)(s_hunkData + s_hunkTotal - hunk_high.temp);
        if (hdr->magic == HUNK_FREE_MAGIC) {
            hunk_high.temp -= hdr->size;
        } else {
            break;
        }
    }
}

void Hunk_ClearTempMemory(void)
{
    hunk_high.temp = hunk_high.permanent;
}

void Hunk_SetLowBase(void)
{
    hunk_lowBase = hunk_low.permanent;
}

void Hunk_Init(byte *buf, int size)
{
    s_hunkData = buf;
    s_hunkTotal = size;
    Hunk_Clear();
}

void Com_EventLoop(void)
{
    byte bufData[0x4000];
    msg_t buf;
    sysEvent_t ev;

    fn_8c07673c(&buf, bufData, sizeof(bufData));
    while (1) {
        if (!fn_8c052986(&ev, &buf)) {
            break;
        }
        fn_8c04e8b0(&ev, &buf);
    }
}

int Com_ModifyMsec(int msec)
{
    int clampTime;

    if (!com_sv_running->integer) {
        clampTime = 5000;
    } else {
        clampTime = 200;
    }
    if (msec < 1) {
        msec = 1;
    } else if (msec > clampTime) {
        msec = clampTime;
    }
    return msec;
}

void Com_Frame(void)
{
    int msec;

    while (1) {
        do {
            com_frameTime = fn_8c057fb0();
            msec = com_frameTime - com_lastTime;
        } while (msec < 33);
        com_lastTime = com_frameTime;
        msec = Com_ModifyMsec(msec);
        fn_8c055780();
        Com_EventLoop();
        Cbuf_Execute();
        SV_Frame(msec);
        fn_8c04ee20(msec);
    }
}

void Com_Init(void)
{
    int err;

    if (setjmp(abortframe)) {
        fn_8c05597c("Error during initialization");
    }
    Com_InitZoneMemory();
    Cbuf_Init();
    Cmd_Init();
    Cvar_Init();
    fn_8c0aae50();
    FS_InitFilesystem();
    FS_LoadZipFile("system/system.zip");
    com_timescale = Cvar_Get("timescale", "1", 8);
    g_8c3e9e18 = Cvar_Get("raster", "0", 0x100);
    com_blood = Cvar_Get("com_blood", "1", 0);
    cl_paused = Cvar_Get("cl_paused", "0", 0);
    com_sv_running = Cvar_Get("sv_running", "0", 0);
    com_cl_running = Cvar_Get("cl_running", "0", 0);
    fn_8c0781a6();
    SV_Init();
    fn_8c04eec0();
    fn_8c052772();
    hunk_lowBase = hunk_low.permanent;
    com_fullyInitialized = 1;

    err = setjmp(abortframe);
    if (err) {
        if (!err) {
            return;
        }
        if (err != 4 && err != 5 && err != 2 && err != 7) {
            fn_8c052638();
            g_8c5219d8 = 0;
        }
        if (err == 6) {
            if (g_8c525be4 == 1 && g_8c525b6c == 1) {
                fn_8c054fb8();
            }
        } else if (*(int *)(g_8c232be0 + 0x8c8) || *(int *)(g_8c232be0 + 0x8cc)) {
            err = 4;
        }
        SV_Shutdown(0);
        fn_8c04d9e2();
    }
    if (err == 1) {
        fn_8c0aea14(8, -1);
    } else if (err == 5) {
        fn_8c0aea14(7, -1);
    } else if (err == 2) {
        fn_8c0aea14(6, -1);
    } else if (err == 7) {
        fn_8c0aea14(14, -1);
    } else {
        if (err) {
            fn_8c04d4a8();
        }
        fn_8c04d53a();
        fn_8c0aea14(1, -1);
    }
    Com_Frame();
}
