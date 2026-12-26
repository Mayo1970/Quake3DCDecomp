/* CRI SFD: library state, error reports and the interrupt lock. */
#define NULL 0
#define CONDITIONS 64
#define MASK_ALL 15
#define FREE 0
#define SERVER_IDLE 0
#define ERR_SET_FUNC ((Sint32)0xff000101)
#define ERR_GET_INFO ((Sint32)0xff000102)
#define LONGWORDS(x) (sizeof(x) / 4)

typedef unsigned char Uint8;
typedef long Sint32;
typedef unsigned long Uint32;

typedef void (*ErrorFunc)(void *obj, Sint32 code);

typedef struct {
    ErrorFunc func;
    void *obj;
    Sint32 code;
    Sint32 detail;
    Sint32 extra;
} ErrorInfo;

typedef struct {
    Uint8 params[0x40];
    Sint32 status;
    Uint8 info[0x91c];
    ErrorInfo err;
    Uint8 rest[0x4d50];
} Sfd;

typedef struct {
    void *entries[15];
} StageList;

typedef struct {
    StageList *stages;
    Sfd *handles;
    Sint32 count;
    Sint32 time_unit;
} InitParams;

typedef struct {
    Sint32 vsyncs;
    Sint32 reserved;
    Sint32 unit;
} Clock;

typedef struct {
    char version[32];
    char copyright[32];
    Sint32 conditions[CONDITIONS];
    InitParams params;
    Uint32 server_status;
    ErrorInfo err;
    Clock clock;
    Sint32 buffer_work;
    StageList stages;
    Sint32 count;
    Sfd *handles;
} Library;

const char SFLIB_version_str[] = "\nCRI SFD  Ver.1.31 Build:Nov 26 1999 20:51:41\n";
Library SFLIB_libwork;
static const char *version;
Sfd *sfd_hn_last;

extern const Sint32 SFPLY_cond_dfl[];

char *strncpy(char *dst, const char *src, unsigned long n);
void UTY_MemsetDword(Uint32 *dst, Uint32 value, Uint32 count);
void UTY_MemcpyDword(Uint32 *dst, const Uint32 *src, Uint32 count);
void SFTIM_Init(Clock *clock, Sint32 unit);
void SFTIM_Finish(Clock *clock);
void SFBUF_Init(Sint32 *work);
void SFBUF_Finish(Sint32 *work);
Sint32 SFTRN_Init(StageList *list, const StageList *source);
Sint32 SFTRN_Finish(StageList *list);
void SFPLY_Init(void);
void SFHDS_Init(void);
void SFHDS_Finish(void);
Sint32 SFD_Destroy(Sfd *sfd);
void SFLIB_InitErrInf(ErrorInfo *err);
Sint32 SFLIB_CheckHn(Sfd *sfd);
static Sint32 init_library(InitParams *params);
static void init_error(ErrorInfo *err);
static void report(ErrorInfo *err, Sint32 code);
static void set_error_func(ErrorInfo *err, ErrorFunc func, void *obj);
static void init_lock(void);
static void finish_lock(void);
static void init_modules(void);
static void finish_modules(void);

const char *SFD_GetVersionStr(void)
{
    return SFLIB_version_str;
}

Sint32 SFD_Init(InitParams *params)
{
    Sint32 result;

    version = SFD_GetVersionStr();
    if ((result = init_library(params)) != 0) {
        return result;
    }
    init_modules();
    init_lock();
    return 0;
}

static Sint32 init_library(InitParams *params)
{
    Sfd *handles;
    Sint32 count;
    Sint32 i;
    Sint32 result;

    UTY_MemsetDword((Uint32 *)&SFLIB_libwork, 0, LONGWORDS(SFLIB_libwork));
    strncpy(SFLIB_libwork.version, "SFD Version 1.31 1999-11-26", sizeof(SFLIB_libwork.version));
    strncpy(SFLIB_libwork.copyright, "Copyright (c) 1997,1999 CRI", sizeof(SFLIB_libwork.copyright));
    UTY_MemcpyDword((Uint32 *)SFLIB_libwork.conditions, (const Uint32 *)SFPLY_cond_dfl, CONDITIONS);
    SFLIB_libwork.params = *params;
    SFLIB_libwork.server_status = SERVER_IDLE;
    init_error(&SFLIB_libwork.err);
    SFTIM_Init(&SFLIB_libwork.clock, params->time_unit);
    SFBUF_Init(&SFLIB_libwork.buffer_work);
    count = params->count;
    handles = params->handles;
    SFLIB_libwork.count = count;
    SFLIB_libwork.handles = handles;
    UTY_MemsetDword((Uint32 *)handles, 0, count * sizeof(*handles) / 4);
    for (i = 0; i < count; i++) {
        handles[i].status = FREE;
    }
    result = SFTRN_Init(&SFLIB_libwork.stages, params->stages);
    if (result != 0) {
        return result;
    }
    return 0;
}

Sint32 SFD_Finish(void)
{
    Sint32 result;
    Sint32 last_error;
    Sint32 count;
    Sfd *handles;
    Sint32 i;

    last_error = 0;
    count = SFLIB_libwork.count;
    handles = SFLIB_libwork.handles;
    for (i = 0; i < count; i++) {
        if (handles[i].status == FREE) {
            continue;
        }
        last_error = SFD_Destroy(&handles[i]);
    }
    SFTIM_Finish(&SFLIB_libwork.clock);
    SFBUF_Finish(&SFLIB_libwork.buffer_work);
    result = SFTRN_Finish(&SFLIB_libwork.stages);
    finish_modules();
    finish_lock();
    if (result != 0) {
        return result;
    }
    if (last_error != 0) {
        return last_error;
    }
    return 0;
}

static void init_error(ErrorInfo *err)
{
    SFLIB_InitErrInf(err);
    return;  /* Keeps SHC from making the call a jump. */
}

void SFLIB_InitErrInf(ErrorInfo *err)
{
    err->func = NULL;
    err->obj = NULL;
    err->code = 0;
    err->detail = 0;
    err->extra = 0;
}

/* An error makes the status of the handle negative. */
Sint32 SFLIB_SetErr(Sfd *sfd, Sint32 code)
{
    if (sfd == NULL) {
        report(&SFLIB_libwork.err, code);
    } else {
        report(&sfd->err, code);
        if (sfd->status > 0) {
            sfd->status = -sfd->status;
        }
    }
    return code;
}

static void report(ErrorInfo *err, Sint32 code)
{
    ErrorFunc func;

    err->code = code;
    if (code != 0) {
        func = err->func;
        if (func != NULL) {
            func(err->obj, code);
        }
    }
}

Sint32 SFD_SetErrFn(Sfd *sfd, ErrorFunc func, void *obj)
{
    if (sfd == NULL) {
        set_error_func(&SFLIB_libwork.err, func, obj);
    } else {
        if (SFLIB_CheckHn(sfd) != 0) {
            return SFLIB_SetErr(NULL, ERR_SET_FUNC);
        }
        set_error_func(&sfd->err, func, obj);
    }
    return 0;
}

static void set_error_func(ErrorInfo *err, ErrorFunc func, void *obj)
{
    err->func = func;
    err->obj = obj;
}

Sint32 SFD_GetErrInf(Sfd *sfd, ErrorInfo *out)
{
    if (sfd == NULL) {
        *out = SFLIB_libwork.err;
    } else {
        if (SFLIB_CheckHn(sfd) != 0) {
            return SFLIB_SetErr(NULL, ERR_GET_INFO);
        }
        *out = sfd->err;
    }
    return 0;
}

Sint32 SFLIB_CheckHn(Sfd *sfd)
{
    sfd_hn_last = sfd;
    if (sfd == NULL) {
        return -1;
    }
    if (sfd->status == FREE) {
        return -1;
    }
    return 0;
}

static void init_lock(void)
{
}

static void finish_lock(void)
{
}

void SFLIB_LockCs(Sint32 *mask)
{
    *mask = _builtin_get_imask();
    _builtin_set_imask(MASK_ALL);
}

void SFLIB_UnlockCs(const Sint32 *mask)
{
    _builtin_set_imask(*mask);
}

static void init_modules(void)
{
    SFPLY_Init();
    SFHDS_Init();
}

static void finish_modules(void)
{
    SFHDS_Finish();
}
