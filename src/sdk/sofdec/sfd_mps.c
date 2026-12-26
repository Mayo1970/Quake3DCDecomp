/* CRI SFD: the stage that splits an MPEG system stream into its audio, video and private streams. */
#define NULL 0
#define FALSE 0
#define TRUE 1
#define PARSERS 32
#define PARSER_WORK 6224
#define SERVER_LIMIT 0x19000
#define HEADERS_SIZE 18
#define NO_PTS 0x7fffffff
#define UNKNOWN (-1)
#define ANY_CHANNEL (-1)
#define NO_BUFFER 8
#define CODE_SIZE 4
#define RATE_BYTES 50
#define RAW_SIZE 176
#define PREFETCH(address) _builtin_prefetch((void *)(address))

#define COND_VIDEO 5
#define COND_AUDIO 6
#define COND_VIDEO_CHANNEL 29
#define COND_AUDIO_CHANNEL 30

#define ERR_INIT ((Sint32)0xff000d01)
#define ERR_DECODE ((Sint32)0xff000d03)
#define ERR_NOT_PACKET ((Sint32)0xff000d05)
#define ERR_PACKET ((Sint32)0xff000d06)
#define ERR_CREATE ((Sint32)0xff000d08)
#define ERR_SET_FUNC ((Sint32)0xff000d09)
#define ERR_DESTROY ((Sint32)0xff000d0a)
#define ERR_NO_RING ((Sint32)0xff000d0b)
#define ERR_REPARSE ((Sint32)0xff000d0d)

typedef signed char Sint8;
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef long Sint32;
typedef unsigned long Uint32;
typedef Sint32 Bool;

enum { PREPARING = 2 };
enum { NO_ROOM, TAKEN };
enum { FOUND_NONE = 0, FOUND_SYSTEM = 0x20000, FOUND_PACKET = 0x40000, FOUND_END = 0x80000 };
enum { SYSTEM_AUDIO, SYSTEM_VIDEO, SYSTEM_OTHER, SYSTEMS };
enum { STAGE_SYSTEM = 1, STAGE_VIDEO_OUT = 6, STAGE_AUDIO_OUT, STAGES = 9 };
enum { OUT_VIDEO, OUT_AUDIO, OUT_PRIVATE, OUTPUTS };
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
    Sint32 mpeg1;
    Sint32 clock;
    Sint32 mux_rate;
} PackHeader;

typedef struct {
    Sint32 length;
    Sint32 rate_bound;
    Sint32 audio_bound;
    Sint32 video_bound;
    Bool fixed_rate;
    Sint32 rest[3];
} SystemHeader;

typedef struct {
    Sint32 stream_id;
    Sint32 kind;
    Sint32 channel;
    Sint32 length;
    Sint32 buffer_size;
    Sint32 pts;
    Sint32 dts;
    Sint32 payload;
} PacketHeader;

typedef struct {
    void *parser;
    Sint32 videos;
    Sint32 audios;
    Sint32 video_pts;
    Sint32 audio_pts;
    Sint32 joined;
} Splitter;

typedef struct {
    Bool prepared;
    Bool ended;
    union {
        Splitter splitter;
        Uint8 bytes[0x524];
    } work;
    void *funcs;
    Sint32 input;
    Sint32 outputs[OUTPUTS];
} Stage;

typedef struct {
    Uint8 video[RAW_SIZE];
    Uint8 audio[RAW_SIZE];
    Sint32 video_size;
    Sint32 audio_size;
} RawHeaders;

typedef struct {
    Bool saved;
    Sint32 byte_rate;
    Bool fixed;
    Sint32 videos;
    Sint32 audios;
    Sint32 video_pts;
    Sint32 audio_pts;
    RawHeaders raw;
    Uint8 reserved[0x98];
} SystemSeek;

typedef struct {
    Uint8 head[0x8a0];
    SystemSeek system;
} SeekInfo;

typedef struct {
    Sint32 size[6];
    Sint32 mux_rate;
    Bool fixed;
} MovieInfo;

typedef struct {
    Uint8 head[0xe8];
    Sint32 joined_offset;
    Uint8 rest[0xd4];
} Timer;

typedef struct {
    Uint8 head[0x28];
    Sint32 read_unit;
    Uint8 rest[0x10];
} CreateParams;

typedef struct {
    CreateParams params;
    void *work;
    Sint32 status;
    Uint8 header[0x89c];
    MovieInfo movie;
    Uint8 play[0x174];
    Timer timer;
    Uint8 buffers[0x1b40];
    Stage stages[STAGES];
    SeekInfo *seek;
} Sfd;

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

typedef struct {
    Joint *joint;
    void (*notify)(Sfd *sfd, Sint32 channel);
} UserOutput;

typedef Sint32 (*StageFunc)(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3);
typedef Sint32 (*CopyFunc)(Sfd *sfd, Sint32 channel, char *data, Sint32 size, Sint32 pts);

void _builtin_prefetch(void *p);
void UTY_MemcpyDword(Uint32 *dst, const Uint32 *src, Uint32 count);
void UTY_MemcpyWord(Uint16 *dst, const Uint16 *src, Uint32 count);
void UTY_MemcpyByte(Uint8 *dst, const Uint8 *src, Uint32 count);
Sint32 MPS_Init(Sint32 count, void *work);
void MPS_Finish(void);
void *MPS_Create(void);
Sint32 MPS_Destroy(void *mps);
Sint32 MPS_SetErrFn(void *mps, void (*func)(void *obj, Sint32 code), void *obj);
Sint32 MPS_DecHd(void *mps, const Uint8 *data, Sint32 size, Sint32 *used, Sint32 *found);
Sint32 MPS_GetPackHd(void *mps, PackHeader *out);
Sint32 MPS_GetSysHd(void *mps, SystemHeader *out, Sint32 kind);
Sint32 MPS_GetLastSysHd(void *mps, SystemHeader *out);
Sint32 MPS_GetPketHd(void *mps, PacketHeader *out);
Sint32 SFLIB_SetErr(Sfd *sfd, Sint32 code);
void SFLIB_LockCs(Sint32 *mask);
void SFLIB_UnlockCs(const Sint32 *mask);
void SFSET_SetCond(Sfd *sfd, Sint32 cond, Sint32 value);
Sint32 SFSET_GetCond(Sfd *sfd, Sint32 cond);
Bool SFTRN_GetPrepFlg(Sfd *sfd, Sint32 stage);
Bool SFCON_IsEndcodeSkip(Sfd *sfd);
Sint32 SFBUF_RingGetRead(Sfd *sfd, Sint32 buffer, RingInfo *out);
Sint32 SFBUF_RingAddRead(Sfd *sfd, Sint32 buffer, Sint32 size);
Sint32 SFBUF_RingGetWrite(Sfd *sfd, Sint32 buffer, RingInfo *out);
Sint32 SFBUF_RingAddWrite(Sfd *sfd, Sint32 buffer, Sint32 size, Sint32 written);
void SFBUF_GetUoch(Sfd *sfd, Sint32 buffer, Sint32 channel, UserOutput *out);
Bool SFBUF_GetPrepFlg(Sfd *sfd, Sint32 buffer);
void SFBUF_SetPrepFlg(Sfd *sfd, Sint32 buffer, Bool prepared);
Bool SFBUF_GetTermFlg(Sfd *sfd, Sint32 buffer);
void SFBUF_SetTermFlg(Sfd *sfd, Sint32 buffer, Bool ended);
Bool SFHDS_SetHdr(Sfd *sfd, Sint32 channel, const Uint8 *data, Sint32 size, Bool *saved);
void SFHDS_ReprocessHdr(Sfd *sfd);
Sint32 SFMPS_GetConcatCnt(Sfd *sfd);
static Bool is_fatal(void);
static Sint32 split_units(Sfd *sfd);
static Sint32 get_input(Sfd *sfd, char **data, Sint32 *size);
static Sint32 take_input(Sfd *sfd, Sint32 size);
static Sint32 split_unit(Sfd *sfd, char *data, Sint32 size, Sint32 *used);
static void skip_unit(const Sfd *sfd, char *data, Sint32 size, Sint32 *used);
static Sint32 copy_packet(Sfd *sfd, char *data, Sint32 size, Sint32 *used);
static Sint32 copy_to_user(Sfd *sfd, Sint32 channel, char *data, Sint32 size);
static Sint32 copy_to_joint(Joint *sj, char *data, Sint32 size);
static Sint32 copy_chunk(Joint *sj, char *data, Sint32 size);
static Sint32 copy_to_buffer(Sfd *sfd, Sint32 buffer, char *data, Sint32 size);
static void copy_bytes(char *dst, char *src, Sint32 size);
static void set_ended(Sfd *sfd, Bool value);
static Bool get_ended(Sfd *sfd);
static void join_next(Sfd *sfd);
static Bool is_end(Sfd *sfd, Sint32 size, Sint32 found);
static void prepare(Sfd *sfd);
static void check_prepared(Sfd *sfd);
static Bool get_prepared(Sfd *sfd);
static void set_prepared(Sfd *sfd, Bool value);
static Bool is_input_ready(Sfd *sfd, Sint32 buffer);
static void drop_missing(Sfd *sfd);
static void count_streams(Sfd *sfd, Sint32 *audios, Sint32 *videos);
static void set_movie(Sfd *sfd);
static void save_info(Sfd *sfd);
static void save_raw(Sfd *sfd, void *parser, char *data, Sint32 size);
static void init_splitter(Splitter *splitter);
static void on_error(void *obj, Sint32 code);
static Sint32 destroy_parser(void *parser);
static void set_length_field(Sfd *sfd);
static Sint32 parse_saved(Sfd *sfd, Splitter *splitter, SystemSeek *saved);
static SystemSeek *get_saved(Sfd *sfd);
static const CopyFunc copy_funcs[4];

static Uint32 parser_work[PARSER_WORK / 4];
static Sint32 short_copies;

static Sint32 sfmps_init(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    Sint32 err;

    (void)sfd;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    if (is_fatal()) {
        for (;;) {
        }
    }
    err = MPS_Init(PARSERS, parser_work);
    if (err != 0) {
        return SFLIB_SetErr(NULL, ERR_INIT);
    }
    short_copies = 0;
    return 0;
}

static Bool is_fatal(void)
{
    return FALSE;
}

static Sint32 sfmps_finish(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    (void)sfd;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    MPS_Finish();
    return 0;
}

static Sint32 sfmps_exec(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    Sint32 err;

    (void)arg1;
    (void)arg2;
    (void)arg3;
    if (get_ended(sfd) == TRUE) {
        return 0;
    }
    err = split_units(sfd);
    if (sfd->status == PREPARING) {
        prepare(sfd);
    }
    return err;
}

static Sint32 split_units(Sfd *sfd)
{
    Sint32 used;
    char *data;
    Sint32 size;
    Sint32 total;
    Sint32 unit;
    Sint32 err;

    total = 0;
    do {
        if ((err = get_input(sfd, &data, &size)) != 0) {
            break;
        }
        err = split_unit(sfd, data, size, &used);
        if (err != 0) {
            break;
        }
        if (used == 0) {
            break;
        }
        unit = sfd->params.read_unit;
        used = unit;
        if ((err = take_input(sfd, used)) != 0) {
            break;
        }
        total += used;
    } while (total < SERVER_LIMIT);
    return err;
}

static Sint32 get_input(Sfd *sfd, char **data, Sint32 *size)
{
    Stage *stage;
    Sint32 buffer;
    RingInfo ring;
    Sint32 err;

    stage = &sfd->stages[STAGE_SYSTEM];
    buffer = stage->input;
    if ((err = SFBUF_RingGetRead(sfd, buffer, &ring)) != 0) {
        return err;
    }
    *data = ring.head.data;
    *size = ring.head.size;
    return 0;
}

static Sint32 take_input(Sfd *sfd, Sint32 size)
{
    Stage *stage;
    Sint32 buffer;
    Sint32 err;

    stage = &sfd->stages[STAGE_SYSTEM];
    buffer = stage->input;
    if ((err = SFBUF_RingAddRead(sfd, buffer, size)) != 0) {
        return err;
    }
    return 0;
}

static Sint32 split_unit(Sfd *sfd, char *data, Sint32 size, Sint32 *used)
{
    Sint32 err;
    Stage *stage;
    Splitter *splitter;
    void *parser;
    Sint32 found;
    Sint32 headers;
    Sint32 copied;
    Sint32 skipped;
    Sint32 result;

    err = 0;
    *used = 0;
    stage = &sfd->stages[STAGE_SYSTEM];
    splitter = &stage->work.splitter;
    parser = splitter->parser;
    result = MPS_DecHd(parser, (const Uint8 *)data, size, &headers, &found);
    if (result != 0) {
        err = SFLIB_SetErr(sfd, ERR_DECODE);
    }
    if (found & FOUND_SYSTEM) {
        save_raw(sfd, parser, data, size);
    }
    if (found == FOUND_END && SFCON_IsEndcodeSkip(sfd)) {
        join_next(sfd);
        *used = CODE_SIZE;
    } else if (is_end(sfd, size, found)) {
        set_ended(sfd, TRUE);
    } else if (found == FOUND_NONE) {
        skip_unit(sfd, data, size, &skipped);
        *used = skipped;
    } else if (!(found & FOUND_PACKET)) {
        err = SFLIB_SetErr(sfd, ERR_NOT_PACKET);
    } else {
        data += headers;
        size -= headers;
        err = copy_packet(sfd, data, size, &copied);
        if (copied != 0) {
            *used = headers + copied;
        }
    }
    return err;
}

static void skip_unit(const Sfd *sfd, char *data, Sint32 size, Sint32 *used)
{
    Sint32 unit;

    (void)data;
    unit = sfd->params.read_unit;
    if (size >= unit) {
        *used = unit;
    } else {
        *used = 0;
    }
    return;
}

static Sint32 copy_packet(Sfd *sfd, char *data, Sint32 size, Sint32 *used)
{
    Stage *stage;
    void *parser;
    PacketHeader packet;
    Sint32 kind;
    Sint32 channel;
    Sint32 payload;
    Sint32 pts;
    Sint32 err;
    Sint32 result;

    err = 0;
    *used = 0;
    stage = &sfd->stages[STAGE_SYSTEM];
    parser = stage->work.splitter.parser;
    if (MPS_GetPketHd(parser, &packet) != 0) {
        err = SFLIB_SetErr(sfd, ERR_PACKET);
    }
    kind = packet.kind;
    channel = packet.channel;
    pts = packet.pts;
    payload = packet.payload;
    if (size < payload) {
        return 0;
    }
    result = copy_funcs[kind](sfd, channel, data, payload, pts);
    switch (result) {
    case TAKEN:
        *used = payload;
        break;
    case NO_ROOM:
        break;
    default:
        err = result;
        break;
    }
    return err;
}

/* Copies the chosen channel, and keeps the lowest time stamp of the stream. */
#define COPY_STREAM(name, cond, cond_channel, output, first_pts) \
static Sint32 name(Sfd *sfd, Sint32 channel, char *data, Sint32 size, Sint32 pts) \
{ \
    Sint32 wanted; \
    Stage *stage; \
    Sint32 buffer; \
    Splitter *splitter; \
 \
    if (!SFSET_GetCond(sfd, cond)) { \
        return TAKEN; \
    } \
    wanted = SFSET_GetCond(sfd, cond_channel); \
    if (wanted != ANY_CHANNEL && wanted != channel) { \
        return TAKEN; \
    } \
    stage = &sfd->stages[STAGE_SYSTEM]; \
    buffer = stage->outputs[output]; \
    splitter = &stage->work.splitter; \
    if (pts >= 0 && pts < splitter->first_pts) { \
        splitter->first_pts = pts; \
    } \
    return copy_to_buffer(sfd, buffer, data, size); \
}

COPY_STREAM(copy_audio, COND_AUDIO, COND_AUDIO_CHANNEL, OUT_AUDIO, audio_pts)
COPY_STREAM(copy_video, COND_VIDEO, COND_VIDEO_CHANNEL, OUT_VIDEO, video_pts)

/* The first private packet can hold the SFD header. The user gets it with its pack and packet headers. */
static Sint32 copy_private(Sfd *sfd, Sint32 channel, char *data, Sint32 size, Sint32 pts)
{
    Bool saved;

    (void)pts;
    if (SFHDS_SetHdr(sfd, channel, (const Uint8 *)data, size, &saved)) {
        set_length_field(sfd);
        if (saved) {
            data -= HEADERS_SIZE;
            size += HEADERS_SIZE;
            copy_to_user(sfd, 0, data, size);
        }
        return TAKEN;
    }
    return copy_to_user(sfd, channel, data, size);
}

static Sint32 copy_to_user(Sfd *sfd, Sint32 channel, char *data, Sint32 size)
{
    Stage *stage;
    Sint32 buffer;
    UserOutput output;
    Joint *sj;
    void (*notify)(Sfd *, Sint32);
    Sint32 mask;
    Sint32 result;

    stage = &sfd->stages[STAGE_SYSTEM];
    buffer = stage->outputs[OUT_PRIVATE];
    if (buffer == NO_BUFFER) {
        return TAKEN;
    }
    SFBUF_GetUoch(sfd, buffer, channel, &output);
    sj = output.joint;
    notify = output.notify;
    if (sj == NULL) {
        return TAKEN;
    }
    SFLIB_LockCs(&mask);
    result = copy_to_joint(sj, data, size);
    if (result == TAKEN && notify != NULL) {
        notify(sfd, channel);
    }
    SFLIB_UnlockCs(&mask);
    return result;
}

static Sint32 copy_to_joint(Joint *sj, char *data, Sint32 size)
{
    Sint32 copied;

    if (sj->funcs->count(sj, SJ_FREE) < size) {
        return NO_ROOM;
    }
    copied = copy_chunk(sj, data, size);
    if (copied == 0) {
        return NO_ROOM;
    }
    size -= copied;
    data += copied;
    if (size > 0) {
        copied = copy_chunk(sj, data, size);
        if (copied != size) {
            short_copies++;
        }
    }
    return TAKEN;
}

static Sint32 copy_chunk(Joint *sj, char *data, Sint32 size)
{
    Chunk chunk;

    sj->funcs->get_chunk(sj, SJ_FREE, size, &chunk);
    copy_bytes(chunk.data, data, chunk.len);
    sj->funcs->put_chunk(sj, SJ_DATA, &chunk);
    return chunk.len;
}

static Sint32 copy_padding(Sfd *sfd, Sint32 channel, char *data, Sint32 size, Sint32 pts)
{
    (void)sfd;
    (void)channel;
    (void)data;
    (void)size;
    (void)pts;
    return TAKEN;
}

static Sint32 copy_to_buffer(Sfd *sfd, Sint32 buffer, char *data, Sint32 size)
{
    RingInfo ring;
    char *head;
    Sint32 head_size;
    char *wrap;
    Sint32 wrap_size;
    Sint32 written;
    Sint32 err;

    err = SFBUF_RingGetWrite(sfd, buffer, &ring);
    if (err != 0) {
        return err;
    }
    head = ring.head.data;
    head_size = ring.head.size;
    wrap = ring.wrap.data;
    wrap_size = ring.wrap.size;
    written = ring.written;
    if (size > head_size + wrap_size) {
        return NO_ROOM;
    }
    if (size <= head_size) {
        copy_bytes(head, data, size);
    } else {
        copy_bytes(head, data, head_size);
        copy_bytes(wrap, data + head_size, size - head_size);
    }
    err = SFBUF_RingAddWrite(sfd, buffer, size, written);
    if (err != 0) {
        return err;
    }
    return TAKEN;
}

static void copy_bytes(char *dst, char *src, Sint32 size)
{
    Sint32 bits;

    if (size != 0) {
        PREFETCH(src);
        bits = (Sint32)dst | (Sint32)src | size;
        if ((bits & 1) == 0) {
            if ((bits & 3) == 0) {
                UTY_MemcpyDword((Uint32 *)dst, (const Uint32 *)src, (Uint32)(size >> 2));
            } else {
                UTY_MemcpyWord((Uint16 *)dst, (const Uint16 *)src, (Uint32)(size >> 1));
            }
        } else {
            UTY_MemcpyByte((Uint8 *)dst, (const Uint8 *)src, size);
        }
    }
}

#define SET_FLAGS(name, func) \
static void name(Sfd *sfd, Bool value) \
{ \
    Stage *stage; \
 \
    stage = &sfd->stages[STAGE_SYSTEM]; \
    func(sfd, stage->outputs[OUT_AUDIO], value); \
    func(sfd, stage->outputs[OUT_VIDEO], value); \
    func(sfd, stage->outputs[OUT_PRIVATE], value); \
}

#define GET_FLAGS(name, func, op) \
static Bool name(Sfd *sfd) \
{ \
    Stage *stage; \
    Bool audio; \
    Bool video; \
    Bool user; \
 \
    stage = &sfd->stages[STAGE_SYSTEM]; \
    audio = func(sfd, stage->outputs[OUT_AUDIO]); \
    video = func(sfd, stage->outputs[OUT_VIDEO]); \
    user = func(sfd, stage->outputs[OUT_PRIVATE]); \
    return audio op video op user; \
}

SET_FLAGS(set_ended, SFBUF_SetTermFlg)
GET_FLAGS(get_ended, SFBUF_GetTermFlg, &)

static void join_next(Sfd *sfd)
{
    Stage *stage;
    Splitter *splitter;

    stage = &sfd->stages[STAGE_SYSTEM];
    splitter = &stage->work.splitter;
    splitter->joined++;
    (void)&sfd->stages[STAGE_SYSTEM];
}

static Bool is_end(Sfd *sfd, Sint32 size, Sint32 found)
{
    CreateParams *params;
    Stage *stage;
    Sint32 buffer;
    Sint32 unit;

    if (found == FOUND_END) {
        return TRUE;
    }
    params = &sfd->params;
    unit = params->read_unit;
    if (size >= unit) {
        return FALSE;
    }
    stage = &sfd->stages[STAGE_SYSTEM];
    buffer = stage->input;
    if (SFBUF_GetTermFlg(sfd, buffer) == TRUE) {
        return TRUE;
    }
    return FALSE;
}

static void prepare(Sfd *sfd)
{
    check_prepared(sfd);
    set_movie(sfd);
    drop_missing(sfd);
    save_info(sfd);
}

static void check_prepared(Sfd *sfd)
{
    Stage *stage;
    Sint32 buffer;

    if (get_prepared(sfd) == TRUE) {
        return;
    }
    stage = &sfd->stages[STAGE_SYSTEM];
    buffer = stage->input;
    if (SFBUF_GetPrepFlg(sfd, buffer) == TRUE && is_input_ready(sfd, buffer)) {
        set_prepared(sfd, TRUE);
    }
}

GET_FLAGS(get_prepared, SFBUF_GetPrepFlg, |)
SET_FLAGS(set_prepared, SFBUF_SetPrepFlg)

static Bool is_input_ready(Sfd *sfd, Sint32 buffer)
{
    (void)sfd;
    (void)buffer;
    return TRUE;
}

/* Turns off a stream that the file does not have, when the other one is ready. */
static void drop_missing(Sfd *sfd)
{
    Sint32 audios;
    Sint32 videos;

    count_streams(sfd, &audios, &videos);
    if (SFSET_GetCond(sfd, COND_AUDIO) == TRUE && audios == 0 && SFTRN_GetPrepFlg(sfd, STAGE_VIDEO_OUT)) {
        SFSET_SetCond(sfd, COND_AUDIO, 0);
    }
    if (SFSET_GetCond(sfd, COND_VIDEO) == TRUE && videos == 0 && SFTRN_GetPrepFlg(sfd, STAGE_AUDIO_OUT)) {
        SFSET_SetCond(sfd, COND_VIDEO, 0);
    }
}

static void count_streams(Sfd *sfd, Sint32 *audios, Sint32 *videos)
{
    Stage *stage;
    Splitter *splitter;
    void *parser;
    SystemHeader header;
    Sint32 i;
    Sint32 audio_max;
    Sint32 video_max;

    stage = &sfd->stages[STAGE_SYSTEM];
    splitter = &stage->work.splitter;
    parser = splitter->parser;
    audio_max = 0;
    video_max = 0;
    for (i = 0; i < SYSTEMS; i++) {
        MPS_GetSysHd(parser, &header, i);
        audio_max = audio_max > header.audio_bound ? audio_max : header.audio_bound;
        video_max = video_max > header.video_bound ? video_max : header.video_bound;
    }
    splitter->audios = audio_max;
    splitter->videos = video_max;
    *audios = splitter->audios;
    *videos = splitter->videos;
}

static void set_movie(Sfd *sfd)
{
    MovieInfo *movie;
    Stage *stage;
    void *parser;
    PackHeader pack;
    SystemHeader header;
    Sint32 rate;
    Bool fixed;

    movie = &sfd->movie;
    stage = &sfd->stages[STAGE_SYSTEM];
    parser = stage->work.splitter.parser;
    MPS_GetPackHd(parser, &pack);
    rate = pack.mux_rate;
    if (rate != UNKNOWN && rate > 0) {
        movie->mux_rate = rate;
    }
    MPS_GetSysHd(parser, &header, SYSTEM_VIDEO);
    fixed = header.fixed_rate;
    if (fixed != UNKNOWN) {
        movie->fixed = fixed;
    }
}

static void save_info(Sfd *sfd)
{
    SystemSeek *saved;
    Stage *stage;
    Splitter *splitter;
    Timer *timer;
    MovieInfo *movie;

    if ((saved = get_saved(sfd)) == NULL) {
        return;
    }
    stage = &sfd->stages[STAGE_SYSTEM];
    splitter = &stage->work.splitter;
    timer = &sfd->timer;
    movie = &sfd->movie;
    timer->joined_offset = splitter->audio_pts - saved->audio_pts;
    if (saved->saved) {
        return;
    }
    saved->byte_rate = movie->mux_rate * RATE_BYTES;
    saved->fixed = movie->fixed;
    saved->videos = splitter->videos;
    saved->audios = splitter->audios;
    saved->video_pts = splitter->video_pts;
    saved->audio_pts = splitter->audio_pts;
}

/* Keeps the raw headers, so that a later seek can parse them again. */
static void save_raw(Sfd *sfd, void *parser, char *data, Sint32 size)
{
    SystemSeek *saved;
    RawHeaders *raw;
    SystemHeader header;
    Uint8 *dst;
    Uint32 count;

    if ((saved = get_saved(sfd)) == NULL || saved->saved) {
        return;
    }
    raw = &saved->raw;
    MPS_GetLastSysHd(parser, &header);
    count = size < RAW_SIZE ? size : RAW_SIZE;
    if (header.video_bound > 0) {
        raw->video_size = count;
        dst = raw->video;
    } else if (header.audio_bound > 0) {
        raw->audio_size = count;
        dst = raw->audio;
    } else {
        return;
    }
    UTY_MemcpyByte(dst, (const Uint8 *)data, count);
}

static Sint32 sfmps_create(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    Stage *stage;
    Splitter *splitter;
    void *parser;
    Sint32 err;

    (void)arg1;
    (void)arg2;
    (void)arg3;
    stage = &sfd->stages[STAGE_SYSTEM];
    splitter = &stage->work.splitter;
    init_splitter(splitter);
    parser = MPS_Create();
    if (parser == NULL) {
        return SFLIB_SetErr(sfd, ERR_CREATE);
    }
    err = MPS_SetErrFn(parser, on_error, sfd);
    if (err != 0) {
        destroy_parser(parser);
        return SFLIB_SetErr(sfd, ERR_SET_FUNC);
    }
    splitter->parser = parser;
    return 0;
}

static void init_splitter(Splitter *splitter)
{
    splitter->parser = NULL;
    splitter->videos = 0;
    splitter->audios = 0;
    splitter->video_pts = NO_PTS;
    splitter->audio_pts = NO_PTS;
    splitter->joined = 0;
}

static void on_error(void *obj, Sint32 code)
{
    SFLIB_SetErr((Sfd *)obj, code);
}

static Sint32 sfmps_destroy(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    Stage *stage;
    void *parser;
    Sint32 err;

    (void)arg1;
    (void)arg2;
    (void)arg3;
    stage = &sfd->stages[STAGE_SYSTEM];
    parser = stage->work.splitter.parser;
    err = destroy_parser(parser);
    if (err != 0) {
        return SFLIB_SetErr(sfd, ERR_DESTROY);
    }
    return 0;
}

static Sint32 destroy_parser(void *parser)
{
    return MPS_Destroy(parser);
}

static Sint32 sfmps_standby(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    (void)sfd;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    return 0;
}

static Sint32 sfmps_start(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    (void)sfd;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    return 0;
}

static Sint32 sfmps_stop(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    (void)sfd;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    return 0;
}

static Sint32 sfmps_pause(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    (void)sfd;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    return 0;
}

static Sint32 sfmps_get_write(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    (void)arg1;
    (void)arg2;
    (void)arg3;
    return SFLIB_SetErr(sfd, ERR_NO_RING);
}

static Sint32 sfmps_add_write(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    (void)arg1;
    (void)arg2;
    (void)arg3;
    return SFLIB_SetErr(sfd, ERR_NO_RING);
}

static Sint32 sfmps_get_read(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    (void)arg1;
    (void)arg2;
    (void)arg3;
    return SFLIB_SetErr(sfd, ERR_NO_RING);
}

static Sint32 sfmps_add_read(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    (void)arg1;
    (void)arg2;
    (void)arg3;
    return SFLIB_SetErr(sfd, ERR_NO_RING);
}

static Sint32 sfmps_seek(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    SystemSeek *saved;
    Stage *stage;
    Splitter *splitter;
    Sint32 err;

    (void)arg1;
    (void)arg2;
    (void)arg3;
    if ((saved = get_saved(sfd)) == NULL || !saved->saved) {
        return 0;
    }
    stage = &sfd->stages[STAGE_SYSTEM];
    splitter = &stage->work.splitter;
    SFHDS_ReprocessHdr(sfd);
    set_length_field(sfd);
    err = parse_saved(sfd, splitter, saved);
    if (err != 0) {
        return err;
    }
    return 0;
}

/* Later library versions set the size of the packet length field here. */
static void set_length_field(Sfd *sfd)
{
    Stage *stage;
    Splitter *splitter;

    stage = &sfd->stages[STAGE_SYSTEM];
    splitter = &stage->work.splitter;
    (void)&splitter->parser;
}

static Sint32 parse_saved(Sfd *sfd, Splitter *splitter, SystemSeek *saved)
{
    RawHeaders *raw;
    void *parser;
    Sint32 used;
    Sint32 found;
    Sint32 video_err;
    Sint32 audio_err;

    raw = &saved->raw;
    parser = splitter->parser;
    video_err = MPS_DecHd(parser, raw->video, raw->video_size, &used, &found);
    audio_err = MPS_DecHd(parser, raw->audio, raw->audio_size, &used, &found);
    if (video_err != 0 || audio_err != 0) {
        return SFLIB_SetErr(sfd, ERR_REPARSE);
    }
    return 0;
}

static SystemSeek *get_saved(Sfd *sfd)
{
    if (sfd->seek == NULL) {
        return NULL;
    }
    if (SFMPS_GetConcatCnt(sfd) > 0) {
        return NULL;
    }
    return &sfd->seek->system;
}

Sint32 SFMPS_GetConcatCnt(Sfd *sfd)
{
    Stage *stage;
    Splitter *splitter;

    stage = &sfd->stages[STAGE_SYSTEM];
    splitter = &stage->work.splitter;
    return splitter->joined;
}

const StageFunc SFD_tr_sd_mps[] = {
    sfmps_init, sfmps_finish, sfmps_exec, sfmps_create, sfmps_destroy, sfmps_standby, sfmps_start,
    sfmps_stop, sfmps_pause, sfmps_get_write, sfmps_add_write, sfmps_get_read, sfmps_add_read, sfmps_seek,
};

static const CopyFunc copy_funcs[4] = { copy_audio, copy_video, copy_private, copy_padding };
