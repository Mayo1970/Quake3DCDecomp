/* CRI SFD: life of a playback handle, and the server that moves its state forward. */
#define NULL 0
#define FALSE 0
#define TRUE 1
#define CONDITIONS 64
#define ALIGNMENT 32
#define GUARD_INDEX 51
#define GUARD 0x5a5a5a5a
#define NO_END (-4)
#define MODE_HEAD_ONLY 1
#define LONGWORDS(x) (sizeof(x) / 4)
#define CLEAR(field) (*(Uint32 *)&(field) = 0)

#define ERR_DESTROY ((Sint32)0xff000131)
#define ERR_START ((Sint32)0xff000132)
#define ERR_STOP ((Sint32)0xff000133)
#define ERR_GET_WRITE ((Sint32)0xff000134)
#define ERR_ADD_WRITE ((Sint32)0xff000135)
#define ERR_GET_FRAME ((Sint32)0xff000136)
#define ERR_FREE_FRAME ((Sint32)0xff000137)
#define ERR_DEFAULTS ((Sint32)0xff000201)
#define ERR_RESET ((Sint32)0xff000202)
#define ERR_PARAMS ((Sint32)0xff000203)

typedef unsigned char Uint8;
typedef long Sint32;
typedef unsigned long Uint32;
typedef Sint32 Bool;

enum { FREE, STOPPED, PREPARING, STANDBY, PLAYING, PAUSED, FINISHED };
enum { SERVER_IDLE, SERVER_BUSY, SERVER_FINISHED };
enum { CLOCK_NONE, CLOCK_VSYNC, CLOCK_AUDIO };
enum { END_BOTH, END_AUDIO, END_VIDEO, END_ANY };
enum { STAGE_INPUT, STAGE_VIDEO_OUT = 6, STAGE_AUDIO_OUT, STAGES = 9 };
enum { OP_EXEC = 2, OP_CREATE, OP_DESTROY, OP_START = 6, OP_STOP, OP_GET_WRITE = 9, OP_ADD_WRITE, OP_GET_READ, OP_ADD_READ };
enum {
    COND_VIDEO = 5, COND_AUDIO = 6, COND_REFEED = 8, COND_DISPLAY_SYNC = 14, COND_CLOCK = 15, COND_END_TIME = 20,
    COND_END_UNIT = 21, COND_END_TRIGGER = 25, COND_DECODE_FUNC = 36, COND_SKIP_FUNC = 37, COND_DRAW_DELAY = 45,
    COND_PLAY_MODE = 47
};

typedef struct Sfd Sfd;

typedef struct {
    void *setup;
    char *work;
    Sint32 sizes[8];
    Sint32 read_unit;
    Sint32 frames;
    Sint32 width;
    Sint32 height;
    Sint32 serial;
} CreateParams;

typedef struct {
    Uint8 bytes[0x894];
} FileHeader;

typedef struct {
    Sint32 width;
    Sint32 height;
    Sint32 mb_width;
    Sint32 mb_height;
    Sint32 bit_rate;
    Sint32 picture_rate;
    Sint32 mux_rate;
    Bool fixed;
    Sint32 reserved[8];
} MovieInfo;

typedef struct {
    Sint32 decoded;
    Sint32 skipped;
    Sint32 dct_intra;
    Sint32 dct_inter;
    Sint32 empty_pictures;
    Sint32 reserved[11];
} PlayInfo;

typedef struct {
    Sint32 words[5];
} ErrorInfo;

typedef struct {
    Uint8 head[0x1a0];
    Sint32 display_count;
    Sint32 display_state[6];
    Sint32 vblank_time;
} Timer;

typedef struct {
    Uint8 bytes[0x1b40];
} BufferTable;

typedef struct {
    Uint8 work[0x534];
    Sint32 outputs[3];
} Stage;

typedef struct {
    Sint32 words[4];
} SeekState;

struct Sfd {
    CreateParams params;
    void *work;
    Sint32 status;
    Sint32 request;
    Sint32 pause;
    FileHeader header;
    MovieInfo movie;
    PlayInfo play;
    ErrorInfo err;
    Sint32 conditions[CONDITIONS];
    Timer timer;
    BufferTable buffers;
    Stage stages[STAGES];
    SeekState seek;
};

typedef struct {
    char text[64];
    Sint32 conditions[CONDITIONS];
    Sint32 params[4];
    Uint32 server_status;
    Uint8 middle[0x60];
    Sint32 count;
    Sfd *handles;
} Library;

typedef struct {
    Sint32 spans[5];
    Sint32 written;
    Sint32 taken;
} RingInfo;

typedef void (*PictureFunc)(Sfd *sfd, Sint32 coding_type, PlayInfo *play);

extern Library SFLIB_libwork;

void UTY_MemsetDword(Uint32 *dst, Uint32 value, Uint32 count);
void UTY_MemcpyDword(Uint32 *dst, const Uint32 *src, Uint32 count);
Bool UTY_CmpTime(Sint32 time1, Sint32 unit1, Sint32 time2, Sint32 unit2);
Sint32 SFLIB_CheckHn(Sfd *sfd);
Sint32 SFLIB_SetErr(Sfd *sfd, Sint32 code);
void SFLIB_InitErrInf(ErrorInfo *err);
void SFLIB_LockCs(Sint32 *mask);
void SFLIB_UnlockCs(const Sint32 *mask);
void SFSET_SetCond(Sfd *sfd, Sint32 cond, Sint32 value);
Sint32 SFSET_GetCond(Sfd *sfd, Sint32 cond);
Sint32 SFTRN_InitHn(Sfd *sfd, Stage *stages, CreateParams *params, void *work);
Sint32 SFTRN_CallTrSetup(Sfd *sfd, Sint32 op);
Sint32 SFTRN_CallTrtTrif(Sfd *sfd, Sint32 stage, Sint32 op, Sint32 arg1, Sint32 arg2);
Bool SFTRN_GetPrepFlg(Sfd *sfd, Sint32 stage);
Bool SFTRN_GetTermFlg(Sfd *sfd, Sint32 stage);
void SFTIM_VbIn(void);
void SFTIM_InitHn(Sfd *sfd, Timer *timer);
Sint32 SFTIM_GetTime(Sfd *sfd, Sint32 *time, Sint32 *unit);
void SFBUF_InitHn(Sfd *sfd, BufferTable *buffers, CreateParams *params);
void SFBUF_SetTermFlg(Sfd *sfd, Sint32 buffer, Bool ended);
void SFHDS_InitFhd(FileHeader *header);
void SFHDS_FinishFhd(FileHeader *header);
void SFSEE_InitHn(SeekState *seek);
void SFSEE_ExecServer(Sfd *sfd);
Sint32 SFPL2_Standby(Sfd *sfd);
Sint32 SFPLY_DecideSvrStat(void);
Sint32 SFPLY_Stop(Sfd *sfd);
Sint32 SFD_GetWritePtr(Sfd *sfd, RingInfo *out);
Sint32 SFD_AddWritePtr(Sfd *sfd, Sint32 bytes, Sint32 written);
Sint32 SFD_TermSupply(Sfd *sfd);
static void check_defaults(void);
static void run_handle(Sfd *sfd);
static void run_stages(Sfd *sfd);
static Sint32 exec_stages(Sfd *sfd);
static Sint32 next_stopped(Sfd *sfd);
static Sint32 next_preparing(Sfd *sfd);
static Bool is_prepared(Sfd *sfd);
static void adjust_conditions(Sfd *sfd);
static void adjust_clock(Sfd *sfd);
static void adjust_trigger(Sfd *sfd);
static Sint32 next_standby(Sfd *sfd);
static Sint32 next_playing(Sfd *sfd);
static Sint32 next_finished(Sfd *sfd);
static Bool can_start(Sfd *sfd);
static Sint32 check_end(Sfd *sfd);
static Bool is_end_time(Sfd *sfd);
static Bool is_end_trigger(Sfd *sfd);
static Sint32 finish(Sfd *sfd);
static Sint32 check_params(const CreateParams *params);
static Sfd *find_free(void);
static Sfd *init_handle(Sfd *sfd, CreateParams *params, void *work);
static void init_movie(MovieInfo *movie);
static void init_play(PlayInfo *play);
static Sint32 create_stages(Sfd *sfd);
static Sint32 destroy_stages(Sfd *sfd);
static Sint32 request_play(Sfd *sfd);
static Sint32 start_output(Sfd *sfd);
static Sint32 stop_output(Sfd *sfd);

const Sint32 SFPLY_cond_dfl[CONDITIONS + 1] = {
    1, 1, 1, 1, 1, 1, 1, 0, 0, 0,
    0, 0, 1, 1, 0, CLOCK_VSYNC, 0, 1, -3, 1,
    NO_END, 1, 0, 3, 4096, END_ANY, 1, 60, 1, -1,
    -1, 0, 0, 0, 0, 0, 0, 0, 1, 0,
    -30000, -14000, 8000, 59940, 4000, 4000, 41, 0, 0, 0,
    0, GUARD,
};

void SFPLY_Init(void)
{
    check_defaults();
    return;  /* Keeps SHC from making the call a jump. */
}

static void check_defaults(void)
{
    if (SFPLY_cond_dfl[GUARD_INDEX] != GUARD) {
        SFLIB_SetErr(NULL, ERR_DEFAULTS);
    }
}

void SFD_VbIn(void)
{
    SFTIM_VbIn();
}

void SFD_VbOut(void)
{
}

Sint32 SFD_ExecServer(void)
{
    Sint32 i;
    Sint32 status;
    Sint32 count;
    Sfd *handles;

    count = SFLIB_libwork.count;
    handles = SFLIB_libwork.handles;
    for (i = 0; i < count; i++) {
        run_handle(&handles[i]);
    }
    status = SFPLY_DecideSvrStat();
    return status;
}

static void run_handle(Sfd *sfd)
{
    Sint32 status;

    status = sfd->status;
    if (status == STOPPED || status == PREPARING || status == STANDBY || status == PLAYING) {
        if (status == PREPARING || status == STANDBY || status == PLAYING) {
            run_stages(sfd);
        }
        status = sfd->status;
        switch (status) {
        case STOPPED:
            status = next_stopped(sfd);
            break;
        case PREPARING:
            status = next_preparing(sfd);
            break;
        case STANDBY:
            status = next_standby(sfd);
            break;
        case PLAYING:
            status = next_playing(sfd);
            break;
        case FINISHED:
            status = next_finished(sfd);
            break;
        case FREE:
            break;
        }
        sfd->status = status;
    }
}

static void run_stages(Sfd *sfd)
{
    exec_stages(sfd);
    SFSEE_ExecServer(sfd);
    return;  /* Keeps SHC from making the call a jump. */
}

static Sint32 exec_stages(Sfd *sfd)
{
    return SFTRN_CallTrSetup(sfd, OP_EXEC);
}

static Sint32 next_stopped(Sfd *sfd)
{
    Sint32 status;
    Sint32 request;

    status = sfd->status;
    request = sfd->request;
    switch (request) {
    case PREPARING:
    case STANDBY:
    case PLAYING:
    case FINISHED:
        status = PREPARING;
        break;
    }
    return status;
}

static Sint32 next_preparing(Sfd *sfd)
{
    Sint32 status;
    Sint32 request;

    status = sfd->status;
    request = sfd->request;
    if (is_prepared(sfd)) {
        adjust_conditions(sfd);
        switch (request) {
        case PREPARING:
            status = PREPARING;
            break;
        case STANDBY:
            status = STANDBY;
            break;
        case PLAYING:
        case FINISHED:
            if (can_start(sfd)) {
                start_output(sfd);
                status = PLAYING;
            } else {
                status = STANDBY;
            }
            break;
        }
    }
    return status;
}

static Bool is_prepared(Sfd *sfd)
{
    Bool video;
    Bool audio;

    if (!SFSET_GetCond(sfd, COND_VIDEO)) {
        video = TRUE;
    } else {
        video = SFTRN_GetPrepFlg(sfd, STAGE_VIDEO_OUT);
    }
    if (!SFSET_GetCond(sfd, COND_AUDIO)) {
        audio = TRUE;
    } else {
        audio = SFTRN_GetPrepFlg(sfd, STAGE_AUDIO_OUT);
    }
    if (!video || !audio) {
        return FALSE;
    }
    return TRUE;
}

static void adjust_conditions(Sfd *sfd)
{
    adjust_clock(sfd);
    adjust_trigger(sfd);
    return;  /* Keeps SHC from making the call a jump. */
}

/* The clock must come from a stream that plays. */
static void adjust_clock(Sfd *sfd)
{
    Sint32 *conditions;
    Sint32 *clock;

    conditions = sfd->conditions;
    clock = &conditions[COND_CLOCK];
    if (!conditions[COND_AUDIO] && *clock == CLOCK_AUDIO) {
        SFSET_SetCond(sfd, COND_CLOCK, CLOCK_VSYNC);
    }
    if (!conditions[COND_VIDEO] && *clock == CLOCK_VSYNC) {
        SFSET_SetCond(sfd, COND_CLOCK, CLOCK_AUDIO);
    }
}

static void adjust_trigger(Sfd *sfd)
{
    Sint32 *conditions;
    Sint32 streams;
    Sint32 trigger;

    conditions = sfd->conditions;
    streams = 0;
    if (conditions[COND_AUDIO] == TRUE) {
        streams = END_AUDIO;
    }
    if (conditions[COND_VIDEO] == TRUE) {
        streams |= END_VIDEO;
    }
    switch (streams) {
    case END_AUDIO:
        trigger = END_AUDIO;
        break;
    case END_VIDEO:
        trigger = END_VIDEO;
        break;
    case END_AUDIO | END_VIDEO:
        trigger = SFSET_GetCond(sfd, COND_END_TRIGGER);
        break;
    default:
        trigger = END_ANY;
        break;
    }
    SFSET_SetCond(sfd, COND_END_TRIGGER, trigger);
}

static Sint32 next_standby(Sfd *sfd)
{
    Sint32 status;
    Sint32 request;

    status = sfd->status;
    request = sfd->request;
    switch (request) {
    case PREPARING:
        status = PREPARING;
        break;
    case STANDBY:
        status = STANDBY;
        break;
    case PLAYING:
    case FINISHED:
        if (can_start(sfd)) {
            start_output(sfd);
            status = PLAYING;
        }
        break;
    }
    return status;
}

static Sint32 next_playing(Sfd *sfd)
{
    Sint32 status;
    Sint32 request;

    if (check_end(sfd) != 0) {
        return sfd->status;
    }
    status = sfd->status;
    request = sfd->request;
    switch (request) {
    case PREPARING:
    case STANDBY:
    case PLAYING:
        break;
    case FINISHED:
        status = FINISHED;
        break;
    }
    return status;
}

static Sint32 next_finished(Sfd *sfd)
{
    return sfd->status;
}

/* With display sync on, the start waits until the first picture is on screen. */
static Bool can_start(Sfd *sfd)
{
    Sint32 *conditions;
    Timer *timer;

    conditions = sfd->conditions;
    timer = &sfd->timer;
    if (!conditions[COND_DISPLAY_SYNC]) {
        return TRUE;
    }
    if (!conditions[COND_VIDEO]) {
        return TRUE;
    }
    if (timer->display_count != 0) {
        return TRUE;
    }
    if (timer->vblank_time >= conditions[COND_DRAW_DELAY]) {
        return TRUE;
    }
    if (is_end_trigger(sfd)) {
        return TRUE;
    }
    return FALSE;
}

static Sint32 check_end(Sfd *sfd)
{
    if (is_end_time(sfd) || is_end_trigger(sfd)) {
        return finish(sfd);
    }
    return 0;
}

static Bool is_end_time(Sfd *sfd)
{
    Sint32 end_time;
    Sint32 end_unit;
    Sint32 time;
    Sint32 unit;

    end_time = sfd->conditions[COND_END_TIME];
    end_unit = sfd->conditions[COND_END_UNIT];
    if (end_time == NO_END) {
        return FALSE;
    }
    SFTIM_GetTime(sfd, &time, &unit);
    if (time < 0) {
        return FALSE;
    }
    if (UTY_CmpTime(time, unit, end_time, end_unit)) {
        return FALSE;
    }
    return TRUE;
}

static Bool is_end_trigger(Sfd *sfd)
{
    Sint32 *conditions;
    Bool ended;
    Bool video;
    Bool audio;
    Sint32 trigger;

    conditions = sfd->conditions;
    if (!conditions[COND_AUDIO] && !conditions[COND_VIDEO]) {
        return TRUE;
    }
    ended = FALSE;
    video = SFTRN_GetTermFlg(sfd, STAGE_VIDEO_OUT);
    audio = SFTRN_GetTermFlg(sfd, STAGE_AUDIO_OUT);
    trigger = SFSET_GetCond(sfd, COND_END_TRIGGER);
    switch (trigger) {
    case END_AUDIO:
        ended = audio;
        break;
    case END_VIDEO:
        ended = video;
        break;
    case END_ANY:
        ended = video | audio;
        break;
    case END_BOTH:
        ended = video & audio;
        break;
    }
    return ended;
}

static Sint32 finish(Sfd *sfd)
{
    Sint32 err;

    if ((err = stop_output(sfd)) != 0) {
        return err;
    }
    sfd->request = FINISHED;
    return 0;
}

Sint32 SFPLY_DecideSvrStat(void)
{
    Sint32 mask;
    Sint32 totals[3];
    Sint32 i;
    Sint32 kind;
    Sint32 result;
    Sint32 status;
    Sint32 count;
    Sfd *handles;

    SFLIB_LockCs(&mask);
    totals[SERVER_IDLE] = 0;
    totals[SERVER_BUSY] = 0;
    totals[SERVER_FINISHED] = 0;
    count = SFLIB_libwork.count;
    handles = SFLIB_libwork.handles;
    for (i = 0; i < count; i++) {
        status = handles[i].status;
        kind = status == FREE ? SERVER_IDLE : (status == FINISHED || status < 0) ? SERVER_FINISHED : SERVER_BUSY;
        totals[kind]++;
    }
    if (totals[SERVER_BUSY] != 0) {
        result = SERVER_BUSY;
    } else if (totals[SERVER_FINISHED] != 0) {
        result = SERVER_FINISHED;
    } else {
        result = SERVER_IDLE;
    }
    SFLIB_libwork.server_status = result;
    SFLIB_UnlockCs(&mask);
    return result;
}

Sfd *SFD_Create(CreateParams *params, void *work)
{
    Sfd *sfd;

    if (check_params(params) != 0) {
        SFLIB_SetErr(NULL, ERR_PARAMS);
        return NULL;
    }
    if ((sfd = find_free()) == NULL) {
        return NULL;
    }
    sfd = init_handle(sfd, params, work);
    return sfd;
}

static Sint32 check_params(const CreateParams *params)
{
    if (params->work == NULL) {
        return -1;
    }
    return 0;
}

static Sfd *find_free(void)
{
    Sint32 i;
    Sfd *sfd;
    Sint32 count;
    Sfd *handles;

    count = SFLIB_libwork.count;
    handles = SFLIB_libwork.handles;
    for (i = 0; i < count; i++) {
        sfd = &handles[i];
        if (sfd->status == FREE) {
            return sfd;
        }
    }
    return NULL;
}

static Sfd *init_handle(Sfd *sfd, CreateParams *params, void *work)
{
    UTY_MemsetDword((Uint32 *)sfd, 0, LONGWORDS(*sfd));
    params->work = (char *)(((Sint32)params->work + ALIGNMENT - 1) & ~(ALIGNMENT - 1));
    sfd->params = *params;
    sfd->work = work;
    sfd->pause = 0;
    SFHDS_InitFhd(&sfd->header);
    init_movie(&sfd->movie);
    init_play(&sfd->play);
    SFLIB_InitErrInf(&sfd->err);
    UTY_MemcpyDword((Uint32 *)sfd->conditions, (const Uint32 *)SFLIB_libwork.conditions, CONDITIONS);
    SFTIM_InitHn(sfd, &sfd->timer);
    SFBUF_InitHn(sfd, &sfd->buffers, params);
    SFTRN_InitHn(sfd, sfd->stages, params, work);
    SFSEE_InitHn(&sfd->seek);
    if (create_stages(sfd) != 0) {
        sfd = NULL;
    }
    if (sfd != NULL) {
        sfd->request = STOPPED;
        sfd->status = STOPPED;
    }
    return sfd;
}

static void init_movie(MovieInfo *movie)
{
    UTY_MemsetDword((Uint32 *)movie, 0, LONGWORDS(*movie));
    CLEAR(movie->width);
    CLEAR(movie->height);
    CLEAR(movie->mb_width);
    CLEAR(movie->mb_height);
    CLEAR(movie->bit_rate);
    CLEAR(movie->picture_rate);
    CLEAR(movie->mux_rate);
    movie->fixed = TRUE;
}

static void init_play(PlayInfo *play)
{
    UTY_MemsetDword((Uint32 *)play, 0, LONGWORDS(*play));
    CLEAR(play->decoded);
    CLEAR(play->skipped);
    CLEAR(play->dct_intra);
    CLEAR(play->dct_inter);
    CLEAR(play->empty_pictures);
}

void SFPLY_AddDecPic(Sfd *sfd, Sint32 count, Sint32 coding_type)
{
    PlayInfo *play;
    PictureFunc func;

    play = &sfd->play;
    play->decoded += count;
    func = (PictureFunc)SFSET_GetCond(sfd, COND_DECODE_FUNC);
    if (func != NULL) {
        func(sfd, coding_type, play);
    }
}

void SFPLY_AddSkipPic(Sfd *sfd, Sint32 count, Sint32 coding_type)
{
    PlayInfo *play;
    PictureFunc func;

    play = &sfd->play;
    play->skipped += count;
    func = (PictureFunc)SFSET_GetCond(sfd, COND_SKIP_FUNC);
    if (func != NULL) {
        func(sfd, coding_type, play);
    }
}

static Sint32 create_stages(Sfd *sfd)
{
    return SFTRN_CallTrSetup(sfd, OP_CREATE);
}

Sint32 SFD_Destroy(Sfd *sfd)
{
    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_DESTROY);
    }
    SFHDS_FinishFhd(&sfd->header);
    return destroy_stages(sfd);
}

static Sint32 destroy_stages(Sfd *sfd)
{
    Sint32 err;

    err = SFTRN_CallTrSetup(sfd, OP_DESTROY);
    sfd->status = FREE;
    sfd->request = FREE;
    return err;
}

Sint32 SFD_Start(Sfd *sfd)
{
    Sint32 err;

    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_START);
    }
    if (SFSET_GetCond(sfd, COND_PLAY_MODE) == MODE_HEAD_ONLY) {
        err = SFPL2_Standby(sfd);
    } else {
        err = request_play(sfd);
    }
    return err;
}

static Sint32 request_play(Sfd *sfd)
{
    sfd->request = PLAYING;
    return 0;
}

static Sint32 start_output(Sfd *sfd)
{
    Sint32 err;

    if ((err = SFTRN_CallTrtTrif(sfd, STAGE_AUDIO_OUT, OP_START, 0, 0)) != 0) {
        return err;
    }
    return 0;
}

Sint32 SFD_Stop(Sfd *sfd)
{
    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_STOP);
    }
    return SFPLY_Stop(sfd);
}

Sint32 SFPLY_Stop(Sfd *sfd)
{
    Sint32 err;

    if (sfd->status != STOPPED) {
        if ((err = stop_output(sfd)) != 0) {
            return err;
        }
    }
    return 0;
}

static Sint32 stop_output(Sfd *sfd)
{
    Sint32 err;

    if (sfd->status == PLAYING) {
        if ((err = SFTRN_CallTrtTrif(sfd, STAGE_AUDIO_OUT, OP_STOP, 0, 0)) != 0) {
            return err;
        }
    }
    sfd->status = STOPPED;
    sfd->request = STOPPED;
    return 0;
}

/* Builds the handle again with the same settings. With the refeed condition, the supplied data stays valid. */
Sint32 sfply_ResetHn(Sfd *sfd)
{
    Sint32 supplied;
    CreateParams params;
    RingInfo ring;
    Sint32 conditions[CONDITIONS];
    void *work;
    Bool refeed;
    Sint32 err;

    params = sfd->params;
    work = sfd->work;
    if (work == NULL) {
        refeed = sfd->conditions[COND_REFEED];
        if (refeed) {
            SFD_GetWritePtr(sfd, &ring);
            supplied = ring.written;
        }
    }
    if ((err = destroy_stages(sfd)) != 0) {
        return err;
    }
    UTY_MemcpyDword((Uint32 *)conditions, (const Uint32 *)sfd->conditions, CONDITIONS);
    sfd = init_handle(sfd, &params, work);
    if (sfd == NULL) {
        return SFLIB_SetErr(NULL, ERR_RESET);
    }
    UTY_MemcpyDword((Uint32 *)sfd->conditions, (const Uint32 *)conditions, CONDITIONS);
    if (work == NULL && refeed) {
        err = SFD_GetWritePtr(sfd, &ring);
        if (err != 0) {
            return err;
        }
        err = SFD_AddWritePtr(sfd, supplied, ring.written);
        if (err != 0) {
            return err;
        }
        SFD_TermSupply(sfd);
    }
    return 0;
}

Sint32 SFD_GetWritePtr(Sfd *sfd, RingInfo *out)
{
    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_GET_WRITE);
    }
    return SFTRN_CallTrtTrif(sfd, STAGE_INPUT, OP_GET_WRITE, (Sint32)out, 0);
}

Sint32 SFD_AddWritePtr(Sfd *sfd, Sint32 bytes, Sint32 written)
{
    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_ADD_WRITE);
    }
    return SFTRN_CallTrtTrif(sfd, STAGE_INPUT, OP_ADD_WRITE, bytes, written);
}

Sint32 SFD_TermSupply(Sfd *sfd)
{
    Sint32 buffer;
    Stage *input;

    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_ADD_WRITE);
    }
    input = &sfd->stages[STAGE_INPUT];
    buffer = input->outputs[0];
    SFBUF_SetTermFlg(sfd, buffer, TRUE);
    return 0;
}

Sint32 SFD_GetFrm(Sfd *sfd, void **out)
{
    *out = NULL;
    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_GET_FRAME);
    }
    return SFTRN_CallTrtTrif(sfd, STAGE_VIDEO_OUT, OP_GET_READ, (Sint32)out, 0);
}

Sint32 SFD_RelFrm(Sfd *sfd, void *frame)
{
    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_FREE_FRAME);
    }
    return SFTRN_CallTrtTrif(sfd, STAGE_VIDEO_OUT, OP_ADD_READ, (Sint32)frame, 0);
}
