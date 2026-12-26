/* CRI SFD: the stage that gives the ADX audio stream to an ADXT player, and keeps it in step with the video. */
#define NULL ((void *)0)
#define FALSE 0
#define TRUE 1
#define FRAME_BYTES 18
#define FRAME_SAMPLES 32
#define HEADER_LIMIT 0x120
#define COPY_LIMIT 0x19000
#define ALIGNED_VERSION 108
#define PTS_UNIT 22500
#define ALIGNMENT 32
#define NORMAL_SPEED 1000
#define NO_TIME (-1)
#define UNIT_NONE 1
#define NO_FREQUENCY (-1)
#define ENDLESS 0x7fffffff
#define CLOCK_AUDIO 2
#define NO_RECOVERY 0
#define LONGWORDS(x) (sizeof(x) / 4)
#define ALIGN(address) ((char *)(((Uint32)(address) + (ALIGNMENT - 1)) & ~(Uint32)(ALIGNMENT - 1)))

#define COND_VIDEO 5
#define COND_AUDIO 6
#define COND_CLOCK 15
#define COND_AUDIO_ERRORS 26
#define COND_AUDIO_SERVER 27

#define ERR_NO_RING ((Sint32)0xff000c03)
#define ERR_NO_PLAYER ((Sint32)0xff000c04)
#define ERR_NO_JOINT ((Sint32)0xff000c05)
#define ERR_PARAMS ((Sint32)0xff000c06)
#define ERR_PLAYER ((Sint32)0xff000c07)
#define ERR_SHORT_INPUT ((Sint32)0xff000c08)
#define ERR_STALLED ((Sint32)0xff000c09)
#define ERR_ALIGN ((Sint32)0xff000c0a)

typedef signed char Sint8;
typedef unsigned char Uint8;
typedef long Sint32;
typedef unsigned long Uint32;
typedef Sint32 Bool;

enum { PLAYING = 4 };
enum { RESUME, PAUSE, STEP };
enum { ADXT_STOPPED, ADXT_READING_HEADER, ADXT_PREPARING, ADXT_PLAYING, ADXT_DECODED, ADXT_FINISHED };
enum { ADXT_ERR_STALLED = -2, ADXT_ERR_SHORT_INPUT };
enum { STAGE_AUDIO = 3, STAGE_AUDIO_OUT = 7, STAGES = 9 };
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
    Sint32 (*count)(Joint *sj, Sint32 line);
} JointFuncs;

typedef struct {
    Uint8 head[0xc];
    void *rna;
} Player;

typedef struct {
    Sint32 ring_size;
    Sint32 margin;
    char *ring;
    Sint32 channels;
    Sint32 rate;
    Sint32 work_size;
    char *work;
} AudioParams;

typedef struct Sfd Sfd;
typedef void (*CopyFunc)(Sfd *sfd, char *data, Sint32 size, Sint32 *copied);

typedef struct {
    Player *player;
    Joint *joint;
    AudioParams params;
    Sint32 time;
    Sint32 unit;
    Bool waiting;
    Sint32 step_rest;
    Bool seeked;
    Sint32 adjusted;
    CopyFunc copy;
    Sint32 no_header;
    Sint32 server;
} Audio;

typedef struct {
    Bool prepared;
    Bool ended;
    union {
        Audio audio;
        void *rna;
        Uint8 bytes[0x524];
    } work;
    void *funcs;
    Sint32 input;
    Sint32 outputs[3];
} Stage;

typedef struct {
    Bool saved;
    Sint32 byte_rate;
    Bool fixed;
    Sint32 channels;
    Sint32 rate;
    Sint32 samples;
    Uint8 reserved[0x80];
} AudioSeek;

typedef struct {
    Uint8 head[0xcf4];
    AudioSeek audio;
} SeekInfo;

typedef struct {
    Bool valid;
    Sint32 code[7];
    Sint32 time;
    Sint32 unit;
} StampTime;

typedef struct {
    Uint8 head[0x90];
    StampTime skipped_picture;
    StampTime start;
    Sint32 start_time;
    Sint32 start_unit;
    Sint32 joined_offset;
    Uint8 rest[0xd4];
} Timer;

struct Sfd {
    Uint8 params[0x40];
    Sint32 status;
    Sint32 request;
    Bool pause;
    Uint8 info[0xa28];
    Timer timer;
    Uint8 buffers[0x1b40];
    Stage stages[STAGES];
    SeekInfo *seek;
};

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

typedef Sint32 (*TimeFunc)(Sfd *sfd, Sint32 *time, Sint32 *unit);
typedef Sint32 (*StageFunc)(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3);

int memcmp(const void *a, const void *b, unsigned long size);
void UTY_MemsetDword(Uint32 *dst, Uint32 value, Uint32 count);
void UTY_MemcpyByte(Uint8 *dst, const Uint8 *src, Uint32 count);
Sint32 UTY_MulAbDivC(Sint32 a, Sint32 b, Sint32 c);
Joint *SJRBF_Create(char *data, Sint32 size, Sint32 margin);
void SJ_SplitChunk(Chunk *chunk, Sint32 size, Chunk *first, Chunk *second);
Player *ADXT_Create(Sint32 channels, char *work, Sint32 size);
void ADXT_Destroy(Player *adxt);
void ADXT_StartSj(Player *adxt, Joint *sj);
void ADXT_Stop(Player *adxt);
void ADXT_Pause(Player *adxt, Bool pause);
Sint32 ADXT_GetStat(Player *adxt);
Sint32 ADXT_GetErrCode(Player *adxt);
void ADXT_GetTime(Player *adxt, Sint32 *samples, Sint32 *rate);
Sint32 ADXT_GetSfreq(Player *adxt);
Sint32 ADXT_GetNumSmpl(Player *adxt);
Sint32 ADXT_GetNumChan(Player *adxt);
void ADXT_SetSvrFreq(Player *adxt, Sint32 calls);
void ADXT_SetAutoRcvr(Player *adxt, Sint32 mode);
void ADXT_SetTimeOfst(Player *adxt, Sint32 samples);
void ADXT_InsertHdrSfa(Player *adxt, Sint32 channels, Sint32 rate, Sint32 samples);
Sint32 ADXT_InsertSilence(Player *adxt, Sint32 channels, Sint32 samples);
Sint32 ADXT_DiscardSmpl(Player *adxt, Sint32 samples);
Bool ADXT_IsHeader(char *data, Sint32 size, Sint32 *header_size);
Bool ADXT_IsEndcode(char *data, Sint32 size, Sint32 *end_size);
Sint32 SFLIB_SetErr(Sfd *sfd, Sint32 code);
void SFLIB_LockCs(Sint32 *mask);
void SFLIB_UnlockCs(const Sint32 *mask);
void SFSET_SetCond(Sfd *sfd, Sint32 cond, Sint32 value);
Sint32 SFSET_GetCond(Sfd *sfd, Sint32 cond);
Sint32 SFHDS_GetMuxVerNum(Sfd *sfd);
void SFTIM_SetStartTime(Timer *timer, Sint32 time, Sint32 unit);
void SFTIM_SetTimeFn(Sfd *sfd, TimeFunc func, Sint32 clock);
Sint32 SFTIM_GetSpeed(const Sfd *sfd);
Bool SFTIM_ChkRegularTime(const Sfd *sfd, Sint32 *time, Sint32 *unit);
void SFTIM_GetTimeOneFrmVideo(const Sfd *sfd, Sint32 *time, Sint32 *unit);
Sint32 SFBUF_RingGetRead(Sfd *sfd, Sint32 buffer, RingInfo *out);
Sint32 SFBUF_RingAddRead(Sfd *sfd, Sint32 buffer, Sint32 size);
void SFBUF_RingGetDlm(Sfd *sfd, Sint32 buffer, char **delimiter, char **scan, Sint32 *copied, char **end,
                      Sint32 *margin);
void SFBUF_RingSetDlm(Sfd *sfd, Sint32 buffer, char *delimiter, char *scan, Sint32 copied, char *end);
Bool SFBUF_GetPrepFlg(Sfd *sfd, Sint32 buffer);
void SFBUF_SetPrepFlg(Sfd *sfd, Sint32 buffer, Bool prepared);
Bool SFBUF_GetTermFlg(Sfd *sfd, Sint32 buffer);
void SFBUF_SetTermFlg(Sfd *sfd, Sint32 buffer, Bool ended);
static Sint32 supply(Sfd *sfd);
static void get_free(Joint *sj, Sint32 size, Chunk *chunk);
static void put_data(Joint *sj, Sint32 size, Chunk *chunk);
static void copy_plain(Sfd *sfd, char *data, Sint32 size, Sint32 *copied);
static void copy_in_step(Sfd *sfd, char *data, Sint32 size, Sint32 *copied);
static Sint32 get_audio_start(const Timer *timer, Sint32 rate);
static Sint32 get_video_start(const Timer *timer, Sint32 rate, Bool *fixed);
static Sint32 count_discard(char *data, Sint32 size, Bool *ended);
static Sint32 insert_silence(Sfd *sfd, Sint32 channels, Sint32 samples);
static void skip_header(Sfd *sfd, char *data, Sint32 size, Sint32 *copied);
static char *find_frame(Sfd *sfd, char *data, Sint32 size);
static void skip_silence(Sfd *sfd, char *data, Sint32 size, Sint32 *copied);
static Sint32 get_format(Sfd *sfd, Sint32 *channels, Sint32 *rate);
static void check_prepared(Sfd *sfd);
static Bool is_player_ready(Sfd *sfd);
static void check_ended(Sfd *sfd);
static Sint32 get_input(Sfd *sfd, char **data, Sint32 *size);
static Sint32 copy_wrap(Sfd *sfd, const RingInfo *ring, Sint32 margin, Sint32 *copied, char **end);
static Sint32 take_input(Sfd *sfd, Sint32 size);
static Bool is_input_ended(Sfd *sfd);
static Bool is_output_ended(Sfd *sfd);
static void set_output_ended(Sfd *sfd, Bool ended);
static void save_info(Sfd *sfd);
static Bool has_format(Player *adxt);
static void set_server(Sfd *sfd);
static Sint32 init_audio(Sfd *sfd, Audio *audio);
static Player *create_player(AudioParams *params);
static void set_clock(Sfd *sfd);
static Sint32 get_time(Sfd *sfd, Sint32 *time, Sint32 *unit);
static Sint32 destroy_player(Player *adxt);
static void set_waiting(Sfd *sfd, Bool waiting);
static void set_paused(Sfd *sfd, Bool pause);
static void pause_player(Player *adxt, Bool pause);
static void get_step(Sfd *sfd, Sint32 *samples, Sint32 rate);
static AudioSeek *get_saved(Sfd *sfd);

static AudioParams default_params;

/* Debug values: the last player error, and the start times of the video and the audio. */
static Sint32 last_error;
static Sint32 video_time;
static Sint32 video_sample;
static Sint32 audio_pts;
static Sint32 audio_sample;

static const char silence[FRAME_BYTES];

void SFD_SetAdxtPara(const AudioParams *params)
{
    default_params.ring_size = params->ring_size;
    default_params.margin = params->margin;
    default_params.ring = ALIGN(params->ring);
    default_params.channels = params->channels;
    default_params.rate = params->rate;
    default_params.work_size = params->work_size;
    default_params.work = ALIGN(params->work);
}

static Sint32 sfadxt_init(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    (void)sfd;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    UTY_MemsetDword((Uint32 *)&default_params, 0, LONGWORDS(default_params));
    return 0;
}

static Sint32 sfadxt_finish(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    (void)sfd;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    return 0;
}

static Sint32 sfadxt_exec(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    Sint32 err;

    (void)arg1;
    (void)arg2;
    (void)arg3;
    if (!SFSET_GetCond(sfd, COND_AUDIO) || is_output_ended(sfd) == TRUE) {
        return 0;
    }
    err = supply(sfd);
    check_prepared(sfd);
    check_ended(sfd);
    save_info(sfd);
    set_server(sfd);
    return err;
}

static Sint32 supply(Sfd *sfd)
{
    Stage *stage;
    Audio *audio;
    char *data;
    Sint32 size;
    Sint32 copied;
    Sint32 err;

    stage = &sfd->stages[STAGE_AUDIO];
    audio = &stage->work.audio;
    if ((err = get_input(sfd, &data, &size)) != 0) {
        return err;
    }
    audio->copy(sfd, data, size, &copied);
    if ((err = take_input(sfd, copied)) != 0) {
        return err;
    }
    return err;
}

static void get_free(Joint *sj, Sint32 size, Chunk *chunk)
{
    sj->funcs->get_chunk(sj, SJ_FREE, size, chunk);
}

static void put_data(Joint *sj, Sint32 size, Chunk *chunk)
{
    Chunk rest;

    if (size == 0) {
        sj->funcs->unget_chunk(sj, SJ_FREE, chunk);
    } else {
        SJ_SplitChunk(chunk, size, chunk, &rest);
        sj->funcs->put_chunk(sj, SJ_DATA, chunk);
        sj->funcs->unget_chunk(sj, SJ_FREE, &rest);
    }
}

static void copy_plain(Sfd *sfd, char *data, Sint32 size, Sint32 *copied)
{
    Stage *stage;
    Audio *audio;
    AudioParams *params;
    Joint *sj;
    Chunk chunk;
    Sint32 room;
    char *dst;
    Sint32 bytes;

    stage = &sfd->stages[STAGE_AUDIO];
    audio = &stage->work.audio;
    params = &audio->params;
    sj = audio->joint;
    get_free(sj, params->ring_size, &chunk);
    room = chunk.len;
    dst = chunk.data;
    if (size < room) {
        room = size;
    }
    bytes = room < COPY_LIMIT ? room : COPY_LIMIT;
    UTY_MemcpyByte((Uint8 *)dst, (const Uint8 *)data, bytes);
    put_data(sj, bytes, &chunk);
    *copied = bytes;
}

/* After a seek, drops audio frames or adds silence until the audio starts with the first picture. */
static void copy_in_step(Sfd *sfd, char *data, Sint32 size, Sint32 *copied)
{
    Stage *stage;
    Audio *audio;
    Timer *timer;
    Sint32 channels;
    Sint32 rate;
    Bool ended;
    Bool fixed;
    Sint32 end_size;
    Sint32 audio_start;
    Sint32 video_start;
    Sint32 delta;
    Sint32 length;
    Sint32 whole;
    Sint32 bytes;
    Sint32 samples;
    Sint32 inserted;

    *copied = 0;
    timer = &sfd->timer;
    stage = &sfd->stages[STAGE_AUDIO];
    audio = &stage->work.audio;
    if (get_format(sfd, &channels, &rate) != 0) {
        audio->copy = copy_plain;
        return;
    }
    audio_start = get_audio_start(timer, rate);
    if (!SFSET_GetCond(sfd, COND_VIDEO)) {
        SFTIM_SetStartTime(timer, audio_start, rate);
        audio->copy = copy_plain;
        return;
    }
    video_start = get_video_start(timer, rate, &fixed);
    if (video_start < 0) {
        return;
    }
    SFTIM_SetStartTime(timer, video_start, rate);
    delta = video_start - audio_start - audio->adjusted;
    bytes = 0;
    if (delta >= 0) {
        ended = FALSE;
        length = delta / FRAME_SAMPLES * channels * FRAME_BYTES;
        if (length <= 0) {
            if (fixed) {
                audio->copy = copy_plain;
                ended = ADXT_IsEndcode(data, size, &end_size);
            }
        } else {
            whole = size / (channels * FRAME_BYTES) * channels * FRAME_BYTES;
            if (whole >= length) {
                whole = length;
            }
            bytes = count_discard(data, whole, &ended);
        }
        audio->adjusted += bytes / (channels * FRAME_BYTES) * FRAME_SAMPLES;
        if (ended) {
            SFSET_SetCond(sfd, COND_AUDIO, 0);
        }
    } else if (fixed) {
        delta = -delta;
        samples = delta / FRAME_SAMPLES * FRAME_SAMPLES;
        if (samples <= 0) {
            inserted = 0;
            audio->copy = copy_plain;
        } else {
            inserted = insert_silence(sfd, channels, samples);
        }
        audio->adjusted -= inserted;
    }
    *copied = bytes;
}

static Sint32 get_audio_start(const Timer *timer, Sint32 rate)
{
    Sint32 sample;

    sample = UTY_MulAbDivC(timer->joined_offset, rate, PTS_UNIT);
    audio_pts = timer->joined_offset;
    audio_sample = sample;
    return sample;
}

/* Before the start time is fixed, the last skipped picture gives a lower limit. */
static Sint32 get_video_start(const Timer *timer, Sint32 rate, Bool *fixed)
{
    const StampTime *skipped;
    const StampTime *start;
    Sint32 time;
    Sint32 unit;
    Sint32 sample;

    skipped = &timer->skipped_picture;
    start = &timer->start;
    *fixed = start->valid;
    if (*fixed) {
        time = start->time;
        unit = start->unit;
    } else if (skipped->time >= 0) {
        time = skipped->time;
        unit = skipped->unit;
    } else {
        return -1;
    }
    sample = UTY_MulAbDivC(time, rate, unit);
    video_time = time;
    video_sample = sample;
    return sample;
}

static Sint32 count_discard(char *data, Sint32 size, Bool *ended)
{
    Sint32 bytes;
    Sint32 end_size;

    *ended = FALSE;
    for (bytes = 0; bytes < size; bytes += FRAME_BYTES) {
        if (ADXT_IsEndcode(data, FRAME_BYTES, &end_size)) {
            *ended = TRUE;
            break;
        }
        data += FRAME_BYTES;
    }
    return bytes;
}

static Sint32 insert_silence(Sfd *sfd, Sint32 channels, Sint32 samples)
{
    Stage *stage;
    Audio *audio;
    Player *adxt;

    stage = &sfd->stages[STAGE_AUDIO];
    audio = &stage->work.audio;
    adxt = audio->player;
    return ADXT_InsertSilence(adxt, channels, samples);
}

static void skip_header(Sfd *sfd, char *data, Sint32 size, Sint32 *copied)
{
    Stage *stage;
    Audio *audio;
    Sint32 header_size;
    Sint32 bytes;

    *copied = 0;
    stage = &sfd->stages[STAGE_AUDIO];
    audio = &stage->work.audio;
    if (size < HEADER_LIMIT) {
        return;
    }
    if (ADXT_IsHeader(data, size, &header_size)) {
        bytes = header_size;
    } else if (SFHDS_GetMuxVerNum(sfd) >= ALIGNED_VERSION) {
        bytes = 0;
    } else {
        bytes = find_frame(sfd, data, size) - data;
    }
    audio->copy = copy_in_step;
    *copied = bytes;
}

/* Finds where the ADX frames start: a scale never has its top bit set. Original bug: last is read before it is set. */
static char *find_frame(Sfd *sfd, char *data, Sint32 size)
{
    char *start;
    char *frame;
    char *end;
    char *last;
    char *found;
    Bool hit;
    Sint32 end_size;

    found = NULL;
    end = data + size;
    for (start = data; start < data + (2 * FRAME_BYTES); start += 2) {
        hit = FALSE;
        for (frame = start; frame < end; frame += FRAME_BYTES) {
            if (*(Sint8 *)frame < 0) {
                hit = TRUE;
                if (ADXT_IsEndcode(frame, FRAME_BYTES, &end_size) && last < frame) {
                    last = frame;
                    found = start;
                }
                break;
            }
        }
        if (!hit) {
            break;
        }
    }
    if (hit) {
        if (found == NULL) {
            SFLIB_SetErr(sfd, ERR_ALIGN);
            return data;
        }
        start = found;
    }
    return start;
}

static void skip_silence(Sfd *sfd, char *data, Sint32 size, Sint32 *copied)
{
    Stage *stage;
    Audio *audio;
    char *frame;
    Sint32 channels;
    Sint32 rate;
    Sint32 bytes;

    *copied = 0;
    stage = &sfd->stages[STAGE_AUDIO];
    audio = &stage->work.audio;
    if (SFHDS_GetMuxVerNum(sfd) >= ALIGNED_VERSION) {
        audio->copy = skip_header;
        return;
    }
    frame = data;
    for (bytes = 0; bytes < size - FRAME_BYTES; bytes = bytes + FRAME_BYTES) {
        if (memcmp(frame, silence, FRAME_BYTES) != 0) {
            audio->copy = skip_header;
            break;
        }
        frame += FRAME_BYTES;
    }
    *copied = bytes;
    if (get_format(sfd, &channels, &rate) == 0) {
        audio->adjusted += bytes / (channels * FRAME_BYTES) * FRAME_SAMPLES;
    }
}

static Sint32 get_format(Sfd *sfd, Sint32 *channels, Sint32 *rate)
{
    AudioSeek *saved;

    if ((saved = get_saved(sfd)) == NULL) {
        return -1;
    }
    *channels = saved->channels;
    *rate = saved->rate;
    return 0;
}

static void check_prepared(Sfd *sfd)
{
    Stage *stage;
    Sint32 input;
    Sint32 output;

    stage = &sfd->stages[STAGE_AUDIO];
    input = stage->input;
    output = stage->outputs[0];
    if (SFBUF_GetPrepFlg(sfd, output) == TRUE) {
        return;
    }
    if (SFBUF_GetPrepFlg(sfd, input) != TRUE) {
        return;
    }
    if (!is_player_ready(sfd)) {
        return;
    }
    SFBUF_SetPrepFlg(sfd, output, TRUE);
}

static Bool is_player_ready(Sfd *sfd)
{
    Stage *stage;
    Audio *audio;
    Player *adxt;

    stage = &sfd->stages[STAGE_AUDIO];
    audio = &stage->work.audio;
    adxt = audio->player;
    if (ADXT_GetStat(adxt) == ADXT_PLAYING) {
        return TRUE;
    }
    return FALSE;
}

static void check_ended(Sfd *sfd)
{
    Stage *stage;
    Audio *audio;
    Player *adxt;
    Sint32 status;
    Sint32 err;

    stage = &sfd->stages[STAGE_AUDIO];
    audio = &stage->work.audio;
    adxt = audio->player;
    status = ADXT_GetStat(adxt);
    err = ADXT_GetErrCode(adxt);
    if (err != 0) {
        last_error = err;
    }
    if (!SFSET_GetCond(sfd, COND_AUDIO_ERRORS)) {
        err = 0;
    }
    switch (err) {
    case 0:
        break;
    case ADXT_ERR_SHORT_INPUT:
        SFLIB_SetErr(sfd, ERR_SHORT_INPUT);
        break;
    case ADXT_ERR_STALLED:
        SFLIB_SetErr(sfd, ERR_STALLED);
        break;
    default:
        SFLIB_SetErr(sfd, ERR_PLAYER);
        break;
    }
    if (status == ADXT_FINISHED || err != 0) {
        set_output_ended(sfd, TRUE);
    }
}

static Sint32 get_input(Sfd *sfd, char **data, Sint32 *size)
{
    Stage *stage;
    Sint32 input;
    char *end;
    Sint32 copied;
    char *delimiter;
    char *scan;
    Sint32 margin;
    RingInfo ring;
    char *head;
    Sint32 length;
    Sint32 err;

    stage = &sfd->stages[STAGE_AUDIO];
    input = stage->input;
    err = SFBUF_RingGetRead(sfd, input, &ring);
    if (err != 0) {
        return err;
    }
    SFBUF_RingGetDlm(sfd, input, &delimiter, &scan, &copied, &end, &margin);
    err = copy_wrap(sfd, &ring, margin, &copied, &end);
    if (err != 0) {
        return SFLIB_SetErr(sfd, err);
    }
    head = ring.head.data;
    length = ring.head.size;
    if (end != NULL) {
        *size = end - head;
    } else {
        *size = length;
    }
    *data = head;
    SFBUF_RingSetDlm(sfd, input, delimiter, scan, copied, end);
    return 0;
}

/* Copies the start of the ring behind its end, so that the data there is in one piece. */
static Sint32 copy_wrap(Sfd *sfd, const RingInfo *ring, Sint32 margin, Sint32 *copied, char **end)
{
    char *head;
    Sint32 head_size;
    char *wrap;
    Sint32 wrap_size;
    Sint32 bytes;
    char *src;
    char *dst;

    if (*end != NULL) {
        return 0;
    }
    head = ring->head.data;
    head_size = ring->head.size;
    wrap = ring->wrap.data;
    wrap_size = ring->wrap.size;
    if (wrap_size == 0) {
        return 0;
    }
    bytes = wrap_size - *copied < margin - *copied ? wrap_size - *copied : margin - *copied;
    src = wrap + *copied;
    dst = head + (head_size + *copied);
    UTY_MemcpyByte((Uint8 *)dst, (const Uint8 *)src, bytes);
    *copied += bytes;
    if (*copied == margin || is_input_ended(sfd) == TRUE) {
        *end = dst + bytes;
    }
    return 0;
}

static Sint32 take_input(Sfd *sfd, Sint32 size)
{
    Stage *stage;
    Sint32 input;
    Sint32 err;

    stage = &sfd->stages[STAGE_AUDIO];
    input = stage->input;
    if ((err = SFBUF_RingAddRead(sfd, input, size)) != 0) {
        return err;
    }
    return 0;
}

static Bool is_input_ended(Sfd *sfd)
{
    Stage *stage;
    Sint32 input;

    stage = &sfd->stages[STAGE_AUDIO];
    input = stage->input;
    return SFBUF_GetTermFlg(sfd, input);
}

static Bool is_output_ended(Sfd *sfd)
{
    Stage *stage;
    Sint32 output;

    stage = &sfd->stages[STAGE_AUDIO];
    output = stage->outputs[0];
    return SFBUF_GetTermFlg(sfd, output);
}

static void set_output_ended(Sfd *sfd, Bool ended)
{
    Stage *stage;
    Sint32 output;

    stage = &sfd->stages[STAGE_AUDIO];
    output = stage->outputs[0];
    SFBUF_SetTermFlg(sfd, output, ended);
}

static void save_info(Sfd *sfd)
{
    AudioSeek *saved;
    Stage *stage;
    Audio *audio;
    Player *adxt;

    if ((saved = get_saved(sfd)) == NULL || saved->saved) {
        return;
    }
    stage = &sfd->stages[STAGE_AUDIO];
    audio = &stage->work.audio;
    adxt = audio->player;
    if (!has_format(adxt)) {
        return;
    }
    saved->rate = ADXT_GetSfreq(adxt);
    saved->samples = ADXT_GetNumSmpl(adxt);
    saved->channels = ADXT_GetNumChan(adxt);
    saved->byte_rate = saved->rate * saved->channels * (FRAME_BYTES / 2) / (FRAME_SAMPLES / 2);
    saved->fixed = TRUE;
    saved->saved = TRUE;
}

static Bool has_format(Player *adxt)
{
    Sint32 status;

    status = ADXT_GetStat(adxt);
    if (status == ADXT_STOPPED || status == ADXT_READING_HEADER) {
        return FALSE;
    }
    return TRUE;
}

/* At high speed the server runs less often for each second of audio. */
static void set_server(Sfd *sfd)
{
    Stage *stage;
    Audio *audio;
    Player *adxt;
    Sint32 calls;
    Sint32 speed;

    stage = &sfd->stages[STAGE_AUDIO];
    audio = &stage->work.audio;
    adxt = audio->player;
    calls = SFSET_GetCond(sfd, COND_AUDIO_SERVER);
    speed = SFTIM_GetSpeed(sfd);
    if (speed > NORMAL_SPEED) {
        calls = calls * NORMAL_SPEED / speed;
    }
    if (audio->server != calls) {
        audio->server = calls;
        ADXT_SetSvrFreq(adxt, calls);
    }
}

static Sint32 sfadxt_create(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    Stage *stage;
    Stage *output;
    void **rna;
    Audio *audio;
    AudioParams *params;
    Player *adxt;
    Joint *sj;
    Sint32 err;

    (void)arg1;
    (void)arg2;
    (void)arg3;
    if (!SFSET_GetCond(sfd, COND_AUDIO)) {
        return 0;
    }
    stage = &sfd->stages[STAGE_AUDIO];
    audio = &stage->work.audio;
    params = &audio->params;
    err = init_audio(sfd, audio);
    if (err != 0) {
        return err;
    }
    adxt = create_player(params);
    if (adxt == NULL) {
        return SFLIB_SetErr(sfd, ERR_NO_PLAYER);
    }
    sj = SJRBF_Create(params->ring, params->ring_size, params->margin);
    if (sj == NULL) {
        return SFLIB_SetErr(sfd, ERR_NO_JOINT);
    }
    audio->player = adxt;
    audio->joint = sj;
    output = &sfd->stages[STAGE_AUDIO_OUT];
    rna = &output->work.rna;
    *rna = adxt->rna;
    ADXT_StartSj(adxt, sj);
    set_waiting(sfd, TRUE);
    set_clock(sfd);
    return 0;
}

static Sint32 init_audio(Sfd *sfd, Audio *audio)
{
    if (default_params.ring == NULL || default_params.work == NULL) {
        return SFLIB_SetErr(sfd, ERR_PARAMS);
    }
    audio->params = default_params;
    audio->player = NULL;
    audio->joint = NULL;
    audio->time = NO_TIME;
    audio->unit = UNIT_NONE;
    audio->waiting = FALSE;
    audio->step_rest = 0;
    audio->seeked = FALSE;
    audio->adjusted = 0;
    audio->copy = copy_plain;
    audio->no_header = 0;
    audio->server = NO_FREQUENCY;
    return 0;
}

static Player *create_player(AudioParams *params)
{
    Player *adxt;

    adxt = ADXT_Create(params->channels, params->work, params->work_size);
    if (adxt == NULL) {
        return NULL;
    }
    ADXT_SetAutoRcvr(adxt, NO_RECOVERY);
    return adxt;
}

static void set_clock(Sfd *sfd)
{
    Sint32 mask;

    SFLIB_LockCs(&mask);
    SFSET_SetCond(sfd, COND_CLOCK, CLOCK_AUDIO);
    SFTIM_SetTimeFn(sfd, get_time, CLOCK_AUDIO);
    SFLIB_UnlockCs(&mask);
}

/* The time of the player can go back. The clock keeps the highest one. */
static Sint32 get_time(Sfd *sfd, Sint32 *time, Sint32 *unit)
{
    Stage *stage;
    Audio *audio;
    Player *adxt;
    Sint32 samples;
    Sint32 rate;

    stage = &sfd->stages[STAGE_AUDIO];
    audio = &stage->work.audio;
    adxt = audio->player;
    if (SFTIM_ChkRegularTime(sfd, time, unit)) {
        if (sfd->status == PLAYING) {
            ADXT_GetTime(adxt, &samples, &rate);
            if (audio->time < samples) {
                audio->time = samples;
                audio->unit = rate;
            }
        }
        *time = audio->time;
        *unit = audio->unit;
    }
    return 0;
}

static Sint32 sfadxt_destroy(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    Stage *stage;
    Audio *audio;
    Player *adxt;
    Joint *sj;
    Sint32 err;

    (void)arg1;
    (void)arg2;
    (void)arg3;
    stage = &sfd->stages[STAGE_AUDIO];
    audio = &stage->work.audio;
    adxt = audio->player;
    sj = audio->joint;
    if (adxt == NULL) {
        return 0;
    }
    sj->funcs->destroy(sj);
    err = destroy_player(adxt);
    return err;
}

static Sint32 destroy_player(Player *adxt)
{
    ADXT_Destroy(adxt);
    return 0;
}

static Sint32 sfadxt_standby(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    (void)sfd;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    return 0;
}

static Sint32 sfadxt_start(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    (void)arg1;
    (void)arg2;
    (void)arg3;
    set_waiting(sfd, FALSE);
    return 0;
}

static Sint32 sfadxt_stop(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    Stage *stage;
    Audio *audio;
    Player *adxt;

    (void)arg1;
    (void)arg2;
    (void)arg3;
    stage = &sfd->stages[STAGE_AUDIO];
    audio = &stage->work.audio;
    adxt = audio->player;
    ADXT_Stop(adxt);
    return 0;
}

static Sint32 sfadxt_pause(Sfd *sfd, Sint32 mode, Sint32 arg2, Sint32 arg3)
{
    Stage *stage;
    Audio *audio;
    Player *adxt;
    Sint32 samples;
    Sint32 rate;
    Sint32 total;
    Sint32 discarded;

    (void)arg2;
    (void)arg3;
    stage = &sfd->stages[STAGE_AUDIO];
    audio = &stage->work.audio;
    adxt = audio->player;
    switch (mode) {
    case RESUME:
        audio->step_rest = 0;
        set_paused(sfd, FALSE);
        break;
    case PAUSE:
        set_paused(sfd, TRUE);
        break;
    case STEP:
        rate = audio->unit;
        get_step(sfd, &samples, rate);
        total = samples + audio->step_rest;
        discarded = ADXT_DiscardSmpl(adxt, total);
        audio->step_rest = total - discarded;
        break;
    }
    return 0;
}

/* The player waits in a pause until the start. A pause of the user goes on after the start. */
static void set_waiting(Sfd *sfd, Bool waiting)
{
    Stage *stage;
    Audio *audio;
    Player *adxt;

    stage = &sfd->stages[STAGE_AUDIO];
    audio = &stage->work.audio;
    adxt = audio->player;
    audio->waiting = waiting;
    if (!waiting && sfd->pause == TRUE) {
        return;
    }
    pause_player(adxt, waiting);
}

static void set_paused(Sfd *sfd, Bool pause)
{
    Stage *stage;
    Audio *audio;
    Player *adxt;

    stage = &sfd->stages[STAGE_AUDIO];
    audio = &stage->work.audio;
    adxt = audio->player;
    if (!pause && audio->waiting == TRUE) {
        return;
    }
    pause_player(adxt, pause);
}

static void pause_player(Player *adxt, Bool pause)
{
    ADXT_Pause(adxt, pause);
}

static void get_step(Sfd *sfd, Sint32 *samples, Sint32 rate)
{
    Sint32 time;
    Sint32 unit;

    SFTIM_GetTimeOneFrmVideo(sfd, &time, &unit);
    *samples = UTY_MulAbDivC(rate, time, unit);
}

static Sint32 sfadxt_get_write(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    (void)arg1;
    (void)arg2;
    (void)arg3;
    return SFLIB_SetErr(sfd, ERR_NO_RING);
}

static Sint32 sfadxt_add_write(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    (void)arg1;
    (void)arg2;
    (void)arg3;
    return SFLIB_SetErr(sfd, ERR_NO_RING);
}

static Sint32 sfadxt_get_read(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    (void)arg1;
    (void)arg2;
    (void)arg3;
    return SFLIB_SetErr(sfd, ERR_NO_RING);
}

static Sint32 sfadxt_add_read(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    (void)arg1;
    (void)arg2;
    (void)arg3;
    return SFLIB_SetErr(sfd, ERR_NO_RING);
}

static Sint32 sfadxt_seek(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    AudioSeek *saved;
    Stage *stage;
    Audio *audio;
    Player *adxt;

    (void)arg1;
    (void)arg2;
    (void)arg3;
    if ((saved = get_saved(sfd)) == NULL) {
        return 0;
    }
    stage = &sfd->stages[STAGE_AUDIO];
    audio = &stage->work.audio;
    adxt = audio->player;
    if (audio->seeked) {
        return 0;
    }
    if (!saved->saved) {
        return 0;
    }
    ADXT_InsertHdrSfa(adxt, saved->channels, saved->rate, ENDLESS);
    ADXT_SetTimeOfst(adxt, 0);
    audio->seeked = TRUE;
    audio->copy = skip_silence;
    return 0;
}

static AudioSeek *get_saved(Sfd *sfd)
{
    Stage *stage;
    Audio *audio;

    stage = &sfd->stages[STAGE_AUDIO];
    audio = &stage->work.audio;
    if (sfd->seek == NULL) {
        return NULL;
    }
    if (audio->no_header > 0) {
        return NULL;
    }
    return &sfd->seek->audio;
}

const StageFunc SFD_tr_ad_adxt[] = {
    sfadxt_init, sfadxt_finish, sfadxt_exec, sfadxt_create, sfadxt_destroy, sfadxt_standby, sfadxt_start,
    sfadxt_stop, sfadxt_pause, sfadxt_get_write, sfadxt_add_write, sfadxt_get_read, sfadxt_add_read, sfadxt_seek,
};

static const char silence[FRAME_BYTES] = { 0 };
