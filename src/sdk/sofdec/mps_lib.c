/* CRI MPS: handles of the MPEG system parser. */
#define NULL 0
#define UNKNOWN (-1)
#define ERR_SET_FUNC ((Sint32)0xff020101UL)
#define ERR_GET_INFO ((Sint32)0xff020102UL)
#define ERR_DESTROY ((Sint32)0xff020103UL)
#define LONGWORDS(x) (sizeof(x) / 4)

typedef long Sint32;
typedef unsigned long Uint32;

enum { FREE = 1, IN_USE };
enum { AUDIO, VIDEO, OTHER, KINDS };

typedef void (*ErrorFunc)(void *obj, Sint32 code);

typedef struct {
    ErrorFunc func;
    void *obj;
    Sint32 code;
} ErrorInfo;

typedef struct {
    Sint32 mpeg1;
    Sint32 clock;
    Sint32 mux_rate;
} PackHeader;

typedef struct {
    Sint32 length;
    Sint32 rate_bound;
    Sint32 audio_bound;
    Sint32 video_bound;
    Sint32 fixed_rate;
    Sint32 constrained;
    Sint32 audio_lock;
    Sint32 video_lock;
} SystemHeader;

typedef struct {
    Sint32 stream_id;
    Sint32 kind;
    Sint32 channel;
    Sint32 length;
    Sint32 buffer_size;
    Sint32 pts;
    Sint32 dts;
    Sint32 payload_length;
} PacketHeader;

typedef struct {
    Sint32 state;
    ErrorInfo err;
    Sint32 length_bytes;  /* Size of the length field of a packet. */
    PackHeader pack;
    SystemHeader last_system;
    SystemHeader systems[KINDS];
    PacketHeader packet;
} Mps;

typedef struct {
    char version[32];
    char copyright[32];
    ErrorInfo err;
    Sint32 count;
    Mps handles[1];
} Library;

Library *MPSLIB_libwork;
static Mps *volatile last_checked;

char *strncpy(char *dst, const char *src, unsigned long n);
void UTY_MemsetDword(Uint32 *dst, Uint32 value, Uint32 count);
void MPSDEC_Init(void);
void MPSDEC_Finish(void);
void MPSGET_Init(void);
void MPSGET_Finish(void);
void MPSLIB_InitErrInf(ErrorInfo *err);
Sint32 MPSLIB_CheckHn(Mps *mps);
Sint32 MPS_Destroy(Mps *mps);
static Sint32 init_library(Sint32 count, void *work);
static void init_error(ErrorInfo *err);
static void report(ErrorInfo *err, Sint32 code);
static void set_error_func(ErrorInfo *err, ErrorFunc func, void *obj);
static Mps *find_free(void);
static Mps *init_handle(Mps *mps);
static void clear_pack(PackHeader *pack);
static void clear_system(SystemHeader *system);
static void clear_packet(PacketHeader *packet);

Sint32 MPS_Init(Sint32 count, void *work)
{
    Sint32 result;

    if ((result = init_library(count, work)) != 0) {
        return result;
    }
    MPSDEC_Init();
    MPSGET_Init();
    return 0;
}

static Sint32 init_library(Sint32 count, void *work)
{
    Mps *handles;
    Sint32 i;

    MPSLIB_libwork = work;
    UTY_MemsetDword((Uint32 *)MPSLIB_libwork, 0, (sizeof(Library) + (sizeof(Mps) * (count - 1))) / 4);
    strncpy(MPSLIB_libwork->version, "MPS Version 1.31 1999-11-26", sizeof(MPSLIB_libwork->version));
    strncpy(MPSLIB_libwork->copyright, "Copyright (c) 1997,1999 CRI", sizeof(MPSLIB_libwork->copyright));
    init_error(&MPSLIB_libwork->err);
    MPSLIB_libwork->count = count;
    handles = MPSLIB_libwork->handles;
    for (i = 0; i < count; i++) {
        handles[i].state = FREE;
    }
    return 0;
}

void MPS_Finish(void)
{
    Mps *handles;
    Sint32 count;
    Sint32 i;

    count = MPSLIB_libwork->count;
    handles = MPSLIB_libwork->handles;
    for (i = 0; i < count; i++) {
        if (handles[i].state == FREE) {
            continue;
        }
        MPS_Destroy(&handles[i]);
    }
    MPSDEC_Finish();
    MPSGET_Finish();
}

static void init_error(ErrorInfo *err)
{
    MPSLIB_InitErrInf(err);
    return;  /* Keeps SHC from making the call a jump. */
}

void MPSLIB_InitErrInf(ErrorInfo *err)
{
    err->func = NULL;
    err->obj = NULL;
    err->code = 0;
}

Sint32 MPSLIB_SetErr(Mps *mps, Sint32 code)
{
    if (mps == NULL) {
        report(&MPSLIB_libwork->err, code);
    } else {
        report(&mps->err, code);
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

Sint32 MPS_SetErrFn(Mps *mps, ErrorFunc func, void *obj)
{
    if (mps == NULL) {
        set_error_func(&MPSLIB_libwork->err, func, obj);
    } else {
        if (MPSLIB_CheckHn(mps) != 0) {
            return MPSLIB_SetErr(NULL, ERR_SET_FUNC);
        }
        set_error_func(&mps->err, func, obj);
    }
    return 0;
}

static void set_error_func(ErrorInfo *err, ErrorFunc func, void *obj)
{
    err->func = func;
    err->obj = obj;
}

Sint32 MPS_GetErrInf(Mps *mps, ErrorInfo *out)
{
    if (mps == NULL) {
        *out = MPSLIB_libwork->err;
    } else {
        if (MPSLIB_CheckHn(mps) != 0) {
            return MPSLIB_SetErr(NULL, ERR_GET_INFO);
        }
        *out = mps->err;
    }
    return 0;
}

Sint32 MPSLIB_CheckHn(Mps *mps)
{
    last_checked = mps;
    if (mps == NULL || mps->state == FREE) {
        return -1;
    }
    return 0;
}

Mps *MPS_Create(void)
{
    Mps *mps;

    if ((mps = find_free()) == NULL) {
        return NULL;
    }
    mps = init_handle(mps);
    return mps;
}

static Mps *find_free(void)
{
    Mps *handles;
    Mps *mps;
    Sint32 count;
    Sint32 i;

    count = MPSLIB_libwork->count;
    handles = MPSLIB_libwork->handles;
    for (i = 0; i < count; i++) {
        mps = &handles[i];
        if (mps->state == FREE) {
            return mps;
        }
    }
    return NULL;
}

static Mps *init_handle(Mps *mps)
{
    UTY_MemsetDword((Uint32 *)mps, 0, LONGWORDS(*mps));
    mps->state = IN_USE;
    MPSLIB_InitErrInf(&mps->err);
    mps->length_bytes = 2;
    clear_pack(&mps->pack);
    clear_system(&mps->last_system);
    clear_system(&mps->systems[AUDIO]);
    clear_system(&mps->systems[VIDEO]);
    clear_system(&mps->systems[OTHER]);
    clear_packet(&mps->packet);
    return mps;
}

static void clear_pack(PackHeader *pack)
{
    pack->mpeg1 = UNKNOWN;
    pack->clock = UNKNOWN;
    pack->mux_rate = UNKNOWN;
}

static void clear_system(SystemHeader *system)
{
    system->length = UNKNOWN;
    system->rate_bound = UNKNOWN;
    system->audio_bound = UNKNOWN;
    system->video_bound = UNKNOWN;
    system->fixed_rate = UNKNOWN;
    system->constrained = UNKNOWN;
    system->audio_lock = UNKNOWN;
    system->video_lock = UNKNOWN;
}

static void clear_packet(PacketHeader *packet)
{
    packet->stream_id = UNKNOWN;
    packet->kind = UNKNOWN;
    packet->channel = UNKNOWN;
    packet->length = UNKNOWN;
    packet->buffer_size = UNKNOWN;
    packet->pts = UNKNOWN;
    packet->dts = UNKNOWN;
    packet->payload_length = UNKNOWN;
}

Sint32 MPS_Destroy(Mps *mps)
{
    if (MPSLIB_CheckHn(mps) != 0) {
        return MPSLIB_SetErr(NULL, ERR_DESTROY);
    }
    mps->state = FREE;
    return 0;
}
