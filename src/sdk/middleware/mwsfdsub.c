/* mwSfd: builds an SFD handle for the player, divides its work area, and feeds it from a stream joint. */
#define NULL 0
#define FALSE 0
#define TRUE 1
#define HANDLES 4
#define CACHE_LINE 32
#define SECTOR 2048
#define NTSC 59940
#define ERRORS 16
#define SYSTEM_SIZE 0x10000
#define AUDIO_SIZE 0x12000
#define ADX_WORK_SIZE 0x80a0
#define VIDEO_SIZE 0x32000
#define WIDTH 352
#define HEIGHT 480
#define FRAMES 4
#define CHROMA_WIDTH(width) ((((width) / 2) + CACHE_LINE - 1) / CACHE_LINE * CACHE_LINE)

#define COND_AUDIO 6
#define COND_REFEED 8
#define COND_DISPLAY_SYNC 14
#define COND_READY_FRAMES 23
#define COND_DECODE_TIME 42
#define COND_SHOW_DELAY 44
#define COND_DRAW_DELAY 45
#define MPV_COND_Y16 5

#define ERR_INIT (-301)
#define ERR_FILE_TYPE (-302)
#define ERR_SET_FUNC (-303)
#define ERR_CREATE (-305)
#define ERR_DESTROY (-306)
#define ERR_START (-307)
#define ERR_STOP (-308)
#define ERR_STANDBY (-311)

typedef signed char Sint8;
typedef unsigned char Uint8;
typedef long Sint32;
typedef unsigned long Uint32;
typedef float Float;
typedef Sint32 Bool;

enum { FILE_SFD = 1, FILE_VIDEO };
enum { BLEND_LUMA = 4, BLEND_ALPHA_256 = 7 };
enum { SERVER_BUSY = 1 };
enum { SJ_FREE, SJ_DATA };

typedef struct {
    char *data;
    Sint32 len;
} Chunk;

typedef struct Joint {
    struct JointFuncs *funcs;
} Joint;

typedef struct JointFuncs {
    void *base[3];
    void (*destroy)(Joint *sj);
    void *uuid;
    void (*reset)(Joint *sj);
    void (*get_chunk)(Joint *sj, Sint32 line, Sint32 bytes, Chunk *chunk);
    void (*unget_chunk)(Joint *sj, Sint32 line, Chunk *chunk);
    void (*put_chunk)(Joint *sj, Sint32 line, Chunk *chunk);
} JointFuncs;

typedef struct {
    Sint32 (*funcs[14])(void *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3);
} StageFuncs;

typedef struct {
    const StageFuncs *list[15];
} StageList;

typedef struct {
    const StageFuncs *stages[9];
} Setup;

typedef struct {
    Uint8 bytes[0x56c4];
} Sfd;

typedef struct {
    const StageList *stages;
    Sfd *handles;
    Sint32 count;
    Sint32 vsync_rate;
} InitParams;

typedef struct {
    const Setup *setup;
    char *work;
    Sint32 sizes[8];
    Sint32 read_unit;
    Sint32 frames;
    Sint32 width;
    Sint32 height;
    Sint32 serial;
} SfdParams;

typedef struct {
    Sint32 chroma_width;
    Sint32 chroma_height;
    Sint32 luma_width;
    Sint32 luma_height;
    Uint8 *references;
    Sint32 output_width;
    Sint32 output_height;
    Sint32 frames;
    Uint8 *output;
} VideoParams;

typedef struct {
    Sint32 ring_size;
    Sint32 margin;
    char *ring;
    Sint32 channels;
    Sint32 rate;
    Sint32 work_size;
    char *work;
} AudioParams;

typedef struct {
    Sint32 file_type;
    Sint32 bit_rate;
    Sint32 width;
    Sint32 height;
    Sint32 frames;
    Sint8 *work;
    Sint32 work_size;
    Sint32 window;
    Sint32 blend;
} CreateParams;

typedef struct {
    void *funcs;
    Bool used;
    Sint32 status;
    CreateParams params;
    Bool created;
    Sfd *sfd;
    void *file;
    Joint *stream;
} Player;

typedef struct {
    char *data;
    Sint32 size;
} Span;

typedef struct {
    Span head;
    Span wrap;
    Bool closed;
    Sint32 written;
    Sint32 taken;
} RingInfo;

extern const StageFuncs SFD_tr_in_mem;
extern const StageFuncs SFD_tr_sd_mps;
extern const StageFuncs SFD_tr_vd_mpv;
extern const StageFuncs SFD_tr_vo_manu;
extern const StageFuncs SFD_tr_ad_adxt;
extern const StageFuncs SFD_tr_ao_auto_p;

Joint *SJRBF_Create(char *data, Sint32 size, Sint32 margin);
Sint32 SFD_Init(InitParams *params);
Sint32 SFD_Finish(void);
Sint32 SFD_SetErrFn(Sfd *sfd, void (*func)(void *obj, Sint32 code), void *obj);
void SFD_SetMpvPara(const VideoParams *params);
void SFD_SetAdxtPara(const AudioParams *params);
Sfd *SFD_Create(SfdParams *params, void *work);
Sint32 SFD_Destroy(Sfd *sfd);
Sint32 SFD_SetCond(Sfd *sfd, Sint32 cond, Sint32 value);
Sint32 SFD_SetMpvCond(Sfd *sfd, Sint32 cond, Sint32 value);
Sint32 SFD_Standby(Sfd *sfd);
Sint32 SFD_Start(Sfd *sfd);
Sint32 SFD_Stop(Sfd *sfd);
Sint32 SFD_GetWritePtr(Sfd *sfd, RingInfo *out);
Sint32 SFD_AddWritePtr(Sfd *sfd, Sint32 size, Sint32 written);
Sint32 SFD_GetSvrStat(void);
Sint32 mwSfdSetErrCode(Sint32 code);
void mwMngError(const char *format, Sint32 value);
void mwPlySh4CpyMem(void *dst, const void *src, Sint32 size);
static void on_error(void *obj, Sint32 code);

static Sfd handles[HANDLES];
static char *stream_data;
static Sint32 errors[ERRORS];
static Sint32 error_count;
static Sint32 stream_size;
static Sint32 system_size;
static Sint32 video_size;
static Sint32 audio_size;
static Sint32 references_size;
static Sint32 output_size;
static Sint32 adx_work_size;
static Sint32 adx_ring_size;
static Sint32 align_size;
static Sint32 buffers_size;

static const StageList sfd_stages = { {
    &SFD_tr_in_mem, &SFD_tr_sd_mps, &SFD_tr_vd_mpv, &SFD_tr_vo_manu, &SFD_tr_ad_adxt, &SFD_tr_ao_auto_p,
} };
static const StageList video_stages = { { &SFD_tr_in_mem, &SFD_tr_vd_mpv, &SFD_tr_vo_manu } };
static const InitParams sfd_init = { &sfd_stages, handles, HANDLES, NTSC };
static const InitParams video_init = { &video_stages, handles, HANDLES, NTSC };
static const Setup sfd_setup = { {
    &SFD_tr_in_mem, &SFD_tr_sd_mps, &SFD_tr_vd_mpv, &SFD_tr_ad_adxt, NULL, NULL, &SFD_tr_vo_manu, &SFD_tr_ao_auto_p,
} };
static const Setup video_setup = { { &SFD_tr_in_mem, NULL, &SFD_tr_vd_mpv, NULL, NULL, NULL, &SFD_tr_vo_manu } };
static SfdParams sfd_params = {
    &sfd_setup, NULL, { SYSTEM_SIZE, VIDEO_SIZE, AUDIO_SIZE }, SECTOR, FRAMES, WIDTH, HEIGHT, 1,
};
static SfdParams video_only_params = {
    &video_setup, NULL, { SYSTEM_SIZE, VIDEO_SIZE, AUDIO_SIZE }, SECTOR, FRAMES, WIDTH, HEIGHT, 1,
};
static VideoParams video_params = {
    CHROMA_WIDTH(WIDTH), HEIGHT / 2, WIDTH, HEIGHT, NULL, WIDTH, HEIGHT, FRAMES, NULL,
};
static AudioParams audio_params = { AUDIO_SIZE, 0, NULL, 2, 44100, ADX_WORK_SIZE, NULL };
static Sint32 used_size = 0;

/* The buffers hold one second of the stream. */
void mwPlySfdCalcWorkStmBuf(Sint32 file_type, Sint32 bit_rate, Sint32 *stream, Sint32 *system, Sint32 *video,
                            Sint32 *audio, Sint32 *adx_ring, Sint32 *adx_work)
{
    if (file_type == FILE_VIDEO) {
        *stream = bit_rate / 8;
        *system = 0;
        *video = bit_rate / 8;
        *audio = 0;
        *adx_ring = 0;
    } else {
        *stream = ((bit_rate / 8) + SECTOR) / SECTOR * SECTOR;
        *system = SYSTEM_SIZE;
        *video = *stream - SYSTEM_SIZE;
        *audio = AUDIO_SIZE;
        *adx_ring = AUDIO_SIZE;
    }
    *adx_work = ADX_WORK_SIZE + CACHE_LINE;
}

static void get_plane_sizes(Sint32 width, Sint32 height, Sint32 *luma_width, Sint32 *luma_height,
                            Sint32 *chroma_width, Sint32 *chroma_height)
{
    *chroma_width = CHROMA_WIDTH(width);
    *chroma_height = height / 2;
    *luma_width = width;
    *luma_height = height;
}

static void get_frame_sizes(Sint32 width, Sint32 height, Sint32 frames, Sint32 *references, Sint32 *output)
{
    Sint32 luma_width;
    Sint32 luma_height;
    Sint32 chroma_width;
    Sint32 chroma_height;

    get_plane_sizes(width, height, &luma_width, &luma_height, &chroma_width, &chroma_height);
    *references = (((luma_width * luma_height) + (chroma_width * chroma_height * 2)) * 2) + CACHE_LINE;
    *output = (frames * (luma_width * luma_height * 3 / 2)) + CACHE_LINE;
}

Sint32 mwPlyCalcWorkSofdec(Sint32 file_type, Sint32 bit_rate, Sint32 width, Sint32 height, Sint32 frames)
{
    Sint32 stream;
    Sint32 system;
    Sint32 video;
    Sint32 audio;
    Sint32 references;
    Sint32 output;
    Sint32 adx_ring;
    Sint32 adx_work;

    mwPlySfdCalcWorkStmBuf(file_type, bit_rate, &stream, &system, &video, &audio, &adx_ring, &adx_work);
    get_frame_sizes(width, height, frames, &references, &output);
    return stream + system + video + audio + references + output + adx_ring + adx_work + CACHE_LINE;
}

/* The mask is a square texture whose side is a power of two. */
Sint32 mwPlyCalcWorkCompo(CreateParams *params)
{
    Sint32 side;
    Sint32 shift;

    if (params->blend >= BLEND_LUMA) {
        side = params->width > params->height ? params->width : params->height;
        if (side > 0) {
            side--;
            for (shift = 0; side != 0; shift++) {
                side >>= 1;
            }
            side = 1 << shift;
        } else {
            side = 0;
        }
        return (side * side) + CACHE_LINE;
    }
    return 0;
}

Sint32 mwPlyCalcWorkSfd(CreateParams *params)
{
    Sint32 height;

    if (params->blend >= BLEND_ALPHA_256) {
        height = params->height * 2;
    } else {
        height = params->height;
    }
    return mwPlyCalcWorkSofdec(params->file_type, params->bit_rate, params->width, height, params->frames);
}

Sint32 mwPlyCalcWorkCprmSfd(CreateParams *params)
{
    Sint32 size = mwPlyCalcWorkSfd(params);

    size += mwPlyCalcWorkCompo(params);
    return size;
}

Sint32 mwPlySfdInit(Player *player, Sint32 file_type, Sint32 vsync_rate)
{
    InitParams params;
    Sint32 err;

    (void)player;
    switch (file_type) {
    case FILE_SFD:
        params = sfd_init;
        break;
    case FILE_VIDEO:
        params = video_init;
        break;
    default:
        return mwSfdSetErrCode(ERR_FILE_TYPE);
    }
    params.vsync_rate = vsync_rate;
    err = SFD_Init(&params);
    if (err != 0) {
        return mwSfdSetErrCode(ERR_INIT);
    }
    err = SFD_SetErrFn(NULL, on_error, NULL);
    if (err != 0) {
        return mwSfdSetErrCode(ERR_SET_FUNC);
    }
    return 0;
}

Sint32 mwPlySfdFinish(Player *player)
{
    (void)player;
    SFD_Finish();
    return 0;
}

Sfd *mwPlySfdCreate(Player *player, Sint32 file_type, Sint32 bit_rate, Sint32 width, Sint32 height, Sint32 frames,
                    Sint8 *work, Sint32 size)
{
    Sint32 luma_width;
    Sint32 luma_height;
    Sint32 chroma_width;
    Sint32 chroma_height;
    Sint8 *output;
    Sint8 *references;
    Sint8 *stream;
    Sint8 *adx_work;
    Sint8 *adx_ring;
    SfdParams params;
    Sint8 *base;
    Sint8 *next;
    Sint8 *start;
    Sfd *sfd;
    Sint32 err;

    (void)player;
    mwPlySfdCalcWorkStmBuf(file_type, bit_rate, &stream_size, &system_size, &video_size, &audio_size, &adx_ring_size,
                           &adx_work_size);
    get_frame_sizes(width, height, frames, &references_size, &output_size);
    buffers_size = system_size + video_size + audio_size;
    next = (Sint8 *)(((Uint32)(start = work) + CACHE_LINE - 1) / CACHE_LINE * CACHE_LINE);
    align_size = next - start;
    base = next;
    next += buffers_size;
    stream = next;
    next += stream_size;
    references = next;
    next += references_size;
    output = next;
    next += output_size;
    adx_ring = next;
    next += adx_ring_size;
    adx_work = next;
    next += adx_work_size;
    used_size = next - base + align_size;
    if (used_size > size) {
        mwMngError("E2011: not enough work (%d byte)", used_size - size);
        return NULL;
    }
    get_plane_sizes(width, height, &luma_width, &luma_height, &chroma_width, &chroma_height);
    video_params.chroma_width = chroma_width;
    video_params.chroma_height = chroma_height;
    video_params.luma_width = luma_width;
    video_params.luma_height = luma_height;
    video_params.references = (Uint8 *)references;
    video_params.output_width = luma_width;
    video_params.output_height = luma_height;
    video_params.frames = frames;
    video_params.output = (Uint8 *)output;
    audio_params.ring = (char *)adx_ring;
    audio_params.work = (char *)adx_work;
    stream_data = (char *)stream;
    switch (file_type) {
    case FILE_SFD:
        params = sfd_params;
        break;
    case FILE_VIDEO:
        params = video_only_params;
        break;
    }
    params.work = (char *)base;
    params.sizes[0] = system_size;
    params.sizes[1] = video_size;
    params.sizes[2] = audio_size;
    params.frames = frames;
    params.width = width;
    params.height = height;
    SFD_SetMpvPara(&video_params);
    SFD_SetAdxtPara(&audio_params);
    sfd = SFD_Create(&params, NULL);
    if (sfd == NULL) {
        mwSfdSetErrCode(ERR_CREATE);
        return NULL;
    }
    err = SFD_SetErrFn(sfd, on_error, NULL);
    if (err != 0) {
        mwSfdSetErrCode(ERR_SET_FUNC);
        return NULL;
    }
    return sfd;
}

void mwPlySfdDestroy(Sfd *sfd)
{
    Sint32 err = SFD_Destroy(sfd);

    if (err != 0) {
        mwSfdSetErrCode(ERR_DESTROY);
    }
}

/* The delays cover the time from the draw call to the screen, in thousandths of a vertical blank. */
void mwPlySfdSetCond(Player *player, CreateParams *params, Sint32 vsyncs, Sint32 latency)
{
    Sint32 frame_vsyncs;
    Sint32 frames;
    Sfd *sfd;
    Float time;
    Sint32 whole;
    Sint32 delay;

    (void)params;
    frame_vsyncs = vsyncs;
    frames = latency;
    sfd = player->sfd;
    SFD_SetCond(sfd, COND_REFEED, 0);
    SFD_SetCond(sfd, 1, 1);
    SFD_SetCond(sfd, 0, 0);
    SFD_SetCond(sfd, COND_READY_FRAMES, 4);
    time = (Float)(frame_vsyncs * frames * 1000) + 0.5F;
    whole = (Sint32)time;
    delay = (Float)whole > time ? whole - 1 : whole;
    SFD_SetCond(sfd, COND_DRAW_DELAY, delay);
    SFD_SetCond(sfd, COND_SHOW_DELAY, delay);
    SFD_SetCond(sfd, COND_DECODE_TIME, delay);
    SFD_SetCond(sfd, COND_DISPLAY_SYNC, 1);
    SFD_SetMpvCond(sfd, MPV_COND_Y16, 0);
}

Sint32 mwPlySfdStandby(Player *player)
{
    Sfd *sfd = player->sfd;
    Sint32 err = SFD_Standby(sfd);

    if (err != 0) {
        return mwSfdSetErrCode(ERR_STANDBY);
    }
    return 0;
}

Sint32 mwPlySfdStart(Player *player)
{
    Sfd *sfd = player->sfd;
    Sint32 err = SFD_Start(sfd);

    if (err != 0) {
        return mwSfdSetErrCode(ERR_START);
    }
    return 0;
}

Sint32 mwPlySfdStop(Player *player)
{
    Sfd *sfd = player->sfd;
    Sint32 err = SFD_Stop(sfd);

    if (err != 0) {
        return mwSfdSetErrCode(ERR_STOP);
    }
    return 0;
}

void mwPlySfdGetWritePtr(Player *player, char **data, Sint32 *size, Sint32 *written)
{
    Sfd *sfd = player->sfd;
    RingInfo ring;

    SFD_GetWritePtr(sfd, &ring);
    *data = ring.head.data;
    *size = ring.head.size;
    *written = ring.written;
}

void mwPlySfdAddWritePtr(Player *player, Sint32 size, Sint32 written)
{
    Sfd *sfd = player->sfd;

    if (size >= 0) {
        SFD_AddWritePtr(sfd, size, written);
    }
}

Bool mwPlySfdIsEndDec(Player *player)
{
    Sint32 status = SFD_GetSvrStat();

    (void)player;
    if (status != SERVER_BUSY) {
        return TRUE;
    }
    return FALSE;
}

/* Keeps the first errors. When the list is full, the last entry holds the latest one. */
static void on_error(void *obj, Sint32 code)
{
    (void)obj;
    if (code != 0) {
        errors[error_count] = code;
        if (error_count < ERRORS - 1) {
            error_count++;
        }
    }
}

Joint *mwPlySfdCreateSj(void)
{
    return SJRBF_Create(stream_data, stream_size, 0);
}

void mwPlySfdSjCopyToSfd(Player *player)
{
    Sfd *sfd = player->sfd;
    Joint *sj = player->stream;
    Sint32 size;
    char *data;
    Sint32 written;
    Chunk chunk;

    if (sfd == NULL) {
        return;
    }
    mwPlySfdGetWritePtr(player, &data, &size, &written);
    size = size / CACHE_LINE * CACHE_LINE;
    if (size <= 0) {
        return;
    }
    sj->funcs->get_chunk(sj, SJ_DATA, size, &chunk);
    mwPlySh4CpyMem(data, chunk.data, chunk.len);
    sj->funcs->put_chunk(sj, SJ_FREE, &chunk);
    mwPlySfdAddWritePtr(player, chunk.len, written);
}

void mwPlySetAudioSw(Player *player, Sint32 on)
{
    Sfd *sfd = player->sfd;

    SFD_SetCond(sfd, COND_AUDIO, on);
    return;
}
