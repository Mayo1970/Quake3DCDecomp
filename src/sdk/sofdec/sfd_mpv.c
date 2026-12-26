/* CRI SFD: the stage that decodes the MPEG video stream, and skips pictures when it is late. */
#define NULL ((void *)0)
#define FALSE 0
#define TRUE 1
#define CODE_SIZE 4
#define OVERLAP (CODE_SIZE - 1)
#define FULL_LIMIT 0x28000
#define ALIGNMENT 32
#define DECODERS 8
#define WORK_SIZE (10 * 0x2000)
#define NOT_FIXED (-8)
#define NO_SEEK (-8)
#define NO_TIME 0x7fffffff
#define NO_FRAME (-1)
#define NO_GROUP (-1)
#define NO_COLOR (-1)
#define ENDED (-1)
#define ALL_FRAMES (-1)
#define VARIABLE_RATE 0x3ffff
#define RATE_BYTES 50
#define NORMAL_SPEED 1000
#define MODE_HEAD_ONLY 1
#define ERR_MPV_ORDER ((Sint32)0xff03ff05)
#define LONGWORDS(x) (sizeof(x) / 4)
#define ALIGN(address) ((Uint8 *)(((Uint32)(address) + (ALIGNMENT - 1)) & ~(ALIGNMENT - 1UL)))
#define FRAME_SIZE(width, height) ((width) * (height) * 3 / 2)

#define COND_DECODE_I 2
#define COND_DECODE_P 3
#define COND_DECODE_B 4
#define COND_VIDEO 5
#define COND_AUDIO 6
#define COND_EMPTY_B 7
#define COND_READY_FRAMES 23
#define COND_Y16 28
#define COND_LATE_LIMIT 38
#define COND_DECODE_ALL 39
#define COND_DECODE_TIME 42
#define COND_DECODE_UNIT 43
#define COND_PLAY_MODE 47
#define COND_SEEK_GROUP 48

#define ERR_SET_COND ((Sint32)0xff000181)
#define ERR_GET_COUNT ((Sint32)0xff000182)
#define ERR_INIT ((Sint32)0xff000f01)
#define ERR_NO_CODE ((Sint32)0xff000f02)
#define ERR_HEADER ((Sint32)0xff000f04)
#define ERR_GET_PICTURE ((Sint32)0xff000f05)
#define ERR_DECODE ((Sint32)0xff000f06)
#define ERR_SKIP ((Sint32)0xff000f07)
#define ERR_CREATE ((Sint32)0xff000f0a)
#define ERR_SET_FUNC ((Sint32)0xff000f0b)
#define ERR_DESTROY ((Sint32)0xff000f0c)
#define ERR_NO_WRITE ((Sint32)0xff000f0d)
#define ERR_NOT_HELD ((Sint32)0xff000f0e)
#define ERR_WRONG_FRAME ((Sint32)0xff000f0f)
#define ERR_COND ((Sint32)0xff000f12)
#define ERR_ORDER ((Sint32)0xff000f13)
#define ERR_PARAMS ((Sint32)0xff000f15)
#define ERR_BIT_RATE ((Sint32)0xff000f16)
#define ERR_SMALL_REFERENCES ((Sint32)0xff000f17)
#define ERR_SMALL_FRAMES ((Sint32)0xff000f18)
#define ERR_NO_FRAMES ((Sint32)0xff000f19)
#define ERR_REPARSE ((Sint32)0xff000f1b)

typedef unsigned char Uint8;
typedef short Sint16;
typedef long Sint32;
typedef unsigned long Uint32;
typedef Sint32 Bool;

enum { PLAYING = 4 };
enum { STAGE_VIDEO = 2, STAGES = 9 };
enum { SLOT_FREE, SLOT_HELD };
enum { PICTURE_I = 1, PICTURE_P, PICTURE_B };
enum { MISSING_BOTH = 2, MISSING_ONE = 3, MISSING_NONE = 5 };
enum { MPV_COND_RECOVER = 1, MPV_COND_DECODE, MPV_COND_HALF_PEL, MPV_COND_Y16 = 5 };
enum {
    CODE_SLICE_1 = 2, CODE_PICTURE = 4, CODE_GROUP = 8, CODE_SEQUENCE = 64, CODE_END = 128,
    SEQUENCE_CODES = CODE_SEQUENCE | CODE_END,
    GROUP_CODES = SEQUENCE_CODES | CODE_GROUP,
    PICTURE_CODES = GROUP_CODES | CODE_PICTURE,
    HEADER_CODES = CODE_SEQUENCE | CODE_GROUP | CODE_PICTURE
};

typedef struct Sfd Sfd;
typedef Sint32 (*StageFunc)(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3);

typedef struct {
    Uint8 *data;
    Sint32 size;
} Input;

typedef struct {
    Sint32 width;
    Sint32 height;
    Sint32 mb_width;
    Sint32 mb_height;
    Sint32 rate;
    Sint32 temporal_ref;
    Sint32 coding_type;
    Sint32 drop;
    Sint32 hour;
    Sint32 minute;
    Sint32 second;
    Sint32 frame;
    Sint32 group;
} Picture;

typedef struct {
    Uint8 *cb;
    Uint8 *cr;
    Uint8 *y;
    Sint16 chroma_pitch;
    Sint16 luma_pitch;
} Reference;

typedef struct {
    Reference first;
    Reference second;
    Uint8 *output;
    Picture *picture;
    Sint32 missed_codes;
    Sint32 other_errors;
} Request;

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
    Sint32 state;
    Uint8 *pixels;
    Sint32 time;
    Sint32 unit;
    Sint32 joined;
    Picture picture;
} OutputFrame;

typedef struct {
    void *decoder;
    VideoParams params;
    OutputFrame *held;
    Sint32 missing;
    Sint32 wanted_codes;
    Bool ended;
    Bool at_group;
    Sint32 late;
    Sint32 joined;
    Picture picture;
    Sint32 group;
    Sint32 first_reference;
    Sint32 second_reference;
    Reference references[2];
    OutputFrame frames[16];
} Video;

typedef struct {
    Bool prepared;
    Bool ended;
    union {
        Video video;
        Uint8 bytes[0x524];
    } work;
    void *funcs;
    Sint32 input;
    Sint32 outputs[3];
} Stage;

typedef struct {
    Sint32 rate;
    Sint32 drop;
    Sint32 hour;
    Sint32 minute;
    Sint32 second;
    Sint32 frame;
    Sint32 frame_adjust;
} TimeCode;

typedef struct {
    Bool valid;
    TimeCode code;
    Sint32 time;
    Sint32 unit;
} StampTime;

typedef struct {
    void *clocks[5];
    Bool (*skip)(Sfd *sfd, Sint32 coding_type, Sint32 time, Sint32 unit);
    StampTime first_picture;
    StampTime latest_picture;
    StampTime current_picture;
    StampTime skipped_picture;
    StampTime start;
    Sint32 start_time;
    Sint32 start_unit;
    Sint32 joined_offset;
    Sint32 supplied;
    Sint32 files;
    Sint32 end_times[32];
    Sint32 end_time;
    Sint32 end_unit;
    Uint8 rest[0x44];
} Timer;

typedef struct {
    Sint32 width;
    Sint32 height;
    Sint32 mb_width;
    Sint32 mb_height;
    Sint32 bit_rate;
    Sint32 rate;
    Sint32 rest[10];
} MovieInfo;

typedef struct {
    Sint32 decoded;
    Sint32 skipped;
    Sint32 dct_intra;
    Sint32 dct_inter;
    Sint32 empty_pictures;
    Sint32 rest[11];
} PlayInfo;

typedef struct {
    Uint8 bytes[512];
    Uint32 size;
} RawHeader;

typedef struct {
    Bool saved;
    Sint32 byte_rate;
    Bool fixed;
    StampTime first;
    RawHeader raw;
} VideoSeek;

typedef struct {
    Uint8 head[0xabc];
    VideoSeek video;
} SeekInfo;

typedef struct {
    Sint32 reserved;
    Sint32 time;
    Sint32 unit;
} SeekTime;

typedef struct {
    SeekInfo *info;
    SeekTime position;
} SeekState;

typedef struct {
    Sint32 width;
    Sint32 height;
    Sint32 mb_width;
    Sint32 mb_height;
    Sint32 coding_type;
    Sint32 time;
    Sint32 unit;
    Sint32 serial;
    Uint8 *image;
    Sint32 flags;
    Sint32 reserved;
    Sint32 joined;
} FrameInfo;

typedef struct {
    Sint32 state;
    FrameInfo frame;
} FrameSlot;

typedef struct {
    char *data;
    Sint32 size;
    Sint32 reserved[2];
    FrameSlot slots[16];
} FrameQueue;

typedef struct {
    Sint32 kind;
    Sint32 flags[3];
    union {
        FrameQueue frames;
    } data;
    Sint32 writer;
    Sint32 reader;
} Buffer;

typedef struct {
    Buffer list[8];
} BufferTable;

typedef struct {
    Uint8 head[0x2c];
    Sint32 frames;
    Sint32 width;
    Sint32 height;
    Sint32 serial;
} CreateParams;

struct Sfd {
    CreateParams params;
    void *work;
    Sint32 status;
    Sint32 request;
    Sint32 pause;
    Uint8 header[0x894];
    MovieInfo movie;
    PlayInfo play;
    Sint32 err[5];
    Sint32 conditions[64];
    Timer timer;
    BufferTable buffers;
    Stage stages[STAGES];
    SeekState seek;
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

void UTY_MemsetDword(Uint32 *dst, Uint32 value, Uint32 count);
void UTY_MemcpyByte(Uint8 *dst, const Uint8 *src, Uint32 count);
Bool UTY_CmpTime(Sint32 time1, Sint32 unit1, Sint32 time2, Sint32 unit2);
Sint32 MPV_Init(Sint32 count, void *work);
void MPV_Finish(void);
void *MPV_Create(void);
Sint32 MPV_Destroy(void *mpv);
Sint32 MPV_SetErrFunc(void *mpv, void (*func)(void *obj, Sint32 code), void *obj);
Sint32 MPV_SetCond(void *mpv, Sint32 cond, Sint32 value);
Sint32 MPV_DecodePicAtr(void *mpv, Input *input, Sint32 *used);
Sint32 MPV_GetPicAtr(void *mpv, Picture *out);
Sint32 MPV_GetBitRate(void *mpv, Sint32 *rate);
Sint32 MPV_GetLinkFlg(void *mpv, Sint32 *closed, Sint32 *broken);
Sint32 MPV_GetDctCnt(void *mpv, Sint32 *intra, Sint32 *inter);
Sint32 MPV_DecodeFrm(void *mpv, Input *input, Sint32 *used, Request *request);
Sint32 MPV_SkipFrm(void *mpv, Input *input, Sint32 *used);
Bool MPV_IsEmptyBpic(Uint8 *data, Sint32 size, Sint32 blocks);
Sint32 MPV_CheckDelim(Uint8 *data);
Uint8 *MPV_SearchDelim(Uint8 *data, Sint32 size, Sint32 codes);
Uint8 *MPV_BsearchDelim(Uint8 *end, Sint32 size, Sint32 codes);
Uint8 *MPV_CopyStm(Uint8 *dst, Uint8 *src, Sint32 size, Sint32 codes);
Sint32 SFLIB_CheckHn(Sfd *sfd);
Sint32 SFLIB_SetErr(Sfd *sfd, Sint32 code);
void SFLIB_LockCs(Sint32 *mask);
void SFLIB_UnlockCs(const Sint32 *mask);
void SFSET_SetCond(Sfd *sfd, Sint32 cond, Sint32 value);
Sint32 SFSET_GetCond(Sfd *sfd, Sint32 cond);
Bool SFCON_IsEndcodeSkip(Sfd *sfd);
void SFCON_UpdateConcatTime(Sfd *sfd, Sint32 time);
Sint32 SFHDS_GetColType(Sfd *sfd);
void SFPLY_AddDecPic(Sfd *sfd, Sint32 count, Sint32 coding_type);
void SFPLY_AddSkipPic(Sfd *sfd, Sint32 count, Sint32 coding_type);
void SFTIM_InitTtu(StampTime *stamp, Sint32 time);
void SFTIM_Tc2Time(const TimeCode *code, Sint32 *time, Sint32 *unit);
void SFTIM_UpdateItime(Timer *timer, Sint32 time);
Sint32 SFTIM_GetNextItime(const Timer *timer, Sint32 time);
Sint32 SFTIM_GetSpeed(const Sfd *sfd);
Sint32 SFTIM_GetTime(Sfd *sfd, Sint32 *time, Sint32 *unit);
Sint32 SFBUF_RingGetRead(Sfd *sfd, Sint32 buffer, RingInfo *out);
Sint32 SFBUF_RingAddRead(Sfd *sfd, Sint32 buffer, Sint32 size);
void SFBUF_RingGetDlm(Sfd *sfd, Sint32 buffer, char **delimiter, char **scan, Sint32 *copied, char **end,
                      Sint32 *margin);
void SFBUF_RingSetDlm(Sfd *sfd, Sint32 buffer, char *delimiter, char *scan, Sint32 copied, char *end);
Bool SFBUF_GetPrepFlg(Sfd *sfd, Sint32 buffer);
void SFBUF_SetPrepFlg(Sfd *sfd, Sint32 buffer, Bool prepared);
Bool SFBUF_GetTermFlg(Sfd *sfd, Sint32 buffer);
void SFBUF_SetTermFlg(Sfd *sfd, Sint32 buffer, Bool ended);
Bool SFMPVD_IsShc(Uint8 *data, Sint32 size);
void SFMPVF_InitRfb(Sfd *sfd);
Sint32 SFMPVF_GetNumFrm(Sfd *sfd);
Bool SFMPVF_IsTermDec(Sfd *sfd);
void SFMPVF_TermDec(Sfd *sfd);
void SFMPVF_SetGopStat(Sfd *sfd, Bool at_group);
OutputFrame *SFMPVF_AllocFrm(Sfd *sfd);
void SFMPVF_FreeFrm(OutputFrame *frame);
void SFMPVF_StbyFrm(OutputFrame *frame);
OutputFrame *SFMPVF_HoldFrm(Sfd *sfd, Bool *last);
static Bool is_fatal(void);
static void set_y16(Sfd *sfd);
static Bool is_output_ended(Sfd *sfd);
static void check_prepared(Sfd *sfd);
static Bool has_ready_frames(Sfd *sfd);
static void fix_start(Sfd *sfd);
static void check_ended(Sfd *sfd);
static void set_output_ended(Sfd *sfd, Bool ended);
static Sint32 decode_units(Sfd *sfd);
static Sint32 get_input(Sfd *sfd, char **data, Sint32 *size);
static Sint32 copy_wrap(const RingInfo *ring, Sint32 margin, Sint32 *copied, char **end);
static Sint32 find_last_code(Sfd *sfd, const RingInfo *ring, char **delimiter, char **scan, Sint32 copied);
static Sint32 take_input(Sfd *sfd, Sint32 size);
static Sint32 decode_unit(Sfd *sfd, char *data, Sint32 size, Sint32 *used, Bool *more);
static Sint32 get_code(char *data, Sint32 size, Sint32 codes);
static void join_next(Sfd *sfd, Input *input, Sint32 *used);
static void start_next(Sfd *sfd);
static Sint32 get_end_time(Sfd *sfd);
static void skip_end_codes(Input *input, Sint32 *used);
static Bool is_end(Sfd *sfd, Sint32 size, Sint32 code);
static Bool is_input_ended(Sfd *sfd);
static Sint32 decode_headers(Sfd *sfd, Input *input, Sint32 *used);
static void set_first_time(Sfd *sfd, const Picture *picture);
static void set_current_time(Sfd *sfd, const Picture *picture);
static void get_time_code(const Picture *picture, TimeCode *code);
static Sint32 set_movie(Sfd *sfd, void *decoder, const Picture *picture, const Input *input);
static void save_info(Sfd *sfd, Sint32 rate, const Input *input);
static void fill_movie(MovieInfo *movie, Sint32 rate, const Picture *picture);
static Sint32 check_sizes(Sfd *sfd, const MovieInfo *movie);
static Bool is_supply_fixed(Sfd *sfd);
static Bool must_skip(Sfd *sfd, const Input *input);
static Bool misses_reference(Sfd *sfd, Sint32 coding_type);
static void update_missing(Sfd *sfd, const Picture *picture, Bool skipped);
static Bool is_before_seek(Sfd *sfd);
static Bool is_type_off(Sfd *sfd, Sint32 coding_type);
static Bool is_empty(Sfd *sfd, Sint32 coding_type, const Input *input);
static Bool is_late(Sfd *sfd, Sint32 coding_type);
static void get_decode_time(Sfd *sfd, Sint32 coding_type, Sint32 *time, Sint32 *unit);
static Sint32 skip_picture(Sfd *sfd, Input *input, Sint32 *used);
static void set_skipped_time(Sfd *sfd);
static Sint32 decode_picture(Sfd *sfd, Input *input, Sint32 *used);
static Sint32 set_request(Sfd *sfd, const Picture *picture, Request *request, OutputFrame **out);
static void set_start_time(Sfd *sfd);
static void set_frame_time(Sfd *sfd, OutputFrame *frame);
static void find_code(Input *input, Sint32 *used, Sint32 codes);
static Uint8 *move_to_code(Input *input, Sint32 *used, Sint32 codes);
static Sint32 init_video(Sfd *sfd, Video *video);
static void init_picture(Picture *picture);
static void on_error(void *obj, Sint32 code);
static Sint32 destroy_decoder(void *decoder);
static void fill_frame_info(Sfd *sfd, OutputFrame *frame, FrameInfo **out);
static Sint32 parse_saved(Sfd *sfd, Video *video, Bool *found);
static VideoSeek *get_saved(Sfd *sfd);

static Uint8 decoder_work[WORK_SIZE];
static VideoParams default_params;

void SFD_SetMpvPara(const VideoParams *params)
{
    default_params.chroma_width = params->chroma_width;
    default_params.chroma_height = params->chroma_height;
    default_params.luma_width = params->luma_width;
    default_params.luma_height = params->luma_height;
    default_params.references = ALIGN(params->references);
    default_params.output_width = params->output_width;
    default_params.output_height = params->output_height;
    default_params.frames = params->frames;
    default_params.output = ALIGN(params->output);
}

/* Without a handle, this sets the default of later decoders. */
Sint32 SFD_SetMpvCond(Sfd *sfd, Sint32 cond, Sint32 value)
{
    void *decoder;
    Sint32 err;

    if (sfd == NULL) {
        decoder = NULL;
    } else {
        Stage *stage;
        Video *video;

        if (SFLIB_CheckHn(sfd) != 0) {
            return SFLIB_SetErr(NULL, ERR_SET_COND);
        }
        stage = &sfd->stages[STAGE_VIDEO];
        video = &stage->work.video;
        decoder = video->decoder;
    }
    err = MPV_SetCond(decoder, cond, value);
    if (err != 0) {
        return SFLIB_SetErr(sfd, ERR_COND);
    }
    return 0;
}

Sint32 SFD_GetNumFrm(Sfd *sfd, Sint32 *count)
{
    *count = 0;
    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_GET_COUNT);
    }
    *count = SFMPVF_GetNumFrm(sfd);
    return 0;
}

static Sint32 sfmpv_init(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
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
    err = MPV_Init(DECODERS, decoder_work);
    if (err != 0) {
        Sint32 code;

        if (err == ERR_MPV_ORDER) {
            code = ERR_ORDER;
        } else {
            code = ERR_INIT;
        }
        return SFLIB_SetErr(NULL, code);
    }
    UTY_MemsetDword((Uint32 *)&default_params, 0, LONGWORDS(default_params));
    return 0;
}

static Bool is_fatal(void)
{
    return FALSE;
}

static Sint32 sfmpv_finish(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    (void)sfd;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    MPV_Finish();
    return 0;
}

static Sint32 sfmpv_exec(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    Sint32 err;

    (void)arg1;
    (void)arg2;
    (void)arg3;
    if (!SFSET_GetCond(sfd, COND_VIDEO) || is_output_ended(sfd) == TRUE) {
        return 0;
    }
    set_y16(sfd);
    err = decode_units(sfd);
    check_prepared(sfd);
    check_ended(sfd);
    return err;
}

/* The SFD header tells whether the luma needs the offset of 16. */
static void set_y16(Sfd *sfd)
{
    Sint32 color;
    Sint32 offset;

    if (!SFSET_GetCond(sfd, COND_Y16)) {
        return;
    }
    color = SFHDS_GetColType(sfd);
    switch (color) {
    case NO_COLOR:
        return;
    case 0:
        offset = TRUE;
        break;
    case 1:
        offset = FALSE;
        break;
    }
    SFD_SetMpvCond(sfd, MPV_COND_Y16, offset);
}

static Bool is_output_ended(Sfd *sfd)
{
    Stage *stage;
    Sint32 output;

    stage = &sfd->stages[STAGE_VIDEO];
    output = stage->outputs[0];
    return SFBUF_GetTermFlg(sfd, output);
}

static void check_prepared(Sfd *sfd)
{
    Stage *stage;
    Sint32 input;
    Sint32 output;

    stage = &sfd->stages[STAGE_VIDEO];
    input = stage->input;
    output = stage->outputs[0];
    if (SFBUF_GetPrepFlg(sfd, output) == TRUE || SFBUF_GetPrepFlg(sfd, input) != TRUE || !has_ready_frames(sfd)) {
        return;
    }
    SFBUF_SetPrepFlg(sfd, output, TRUE);
    fix_start(sfd);
}

static Bool has_ready_frames(Sfd *sfd)
{
    Stage *stage;
    Video *video;
    CreateParams *params;
    Sint32 *conditions;
    Sint32 frames;
    Sint32 wanted;
    Sint32 needed;
    Sint32 ready;

    stage = &sfd->stages[STAGE_VIDEO];
    video = &stage->work.video;
    params = &sfd->params;
    conditions = sfd->conditions;
    frames = params->frames;
    wanted = conditions[COND_READY_FRAMES];
    (void)video;
    if (wanted == ALL_FRAMES) {
        wanted = frames;
    }
    needed = frames < wanted ? frames : wanted;
    ready = SFMPVF_GetNumFrm(sfd);
    if (ready >= needed) {
        return TRUE;
    }
    if (SFMPVF_IsTermDec(sfd)) {
        return TRUE;
    }
    return FALSE;
}

static void fix_start(Sfd *sfd)
{
    Timer *timer;
    StampTime *start;

    timer = &sfd->timer;
    start = &timer->start;
    if (start->time != NO_TIME) {
        start->valid = TRUE;
    }
}

static void check_ended(Sfd *sfd)
{
    PlayInfo *play;
    Sint32 count;

    play = &sfd->play;
    count = SFMPVF_GetNumFrm(sfd);
    if (count != ENDED) {
        return;
    }
    set_output_ended(sfd, TRUE);
    if (play->decoded) {
        return;
    }
    SFSET_SetCond(sfd, COND_VIDEO, 0);
}

static void set_output_ended(Sfd *sfd, Bool ended)
{
    Stage *stage;
    Sint32 output;

    stage = &sfd->stages[STAGE_VIDEO];
    output = stage->outputs[0];
    SFBUF_SetTermFlg(sfd, output, ended);
}

static Sint32 decode_units(Sfd *sfd)
{
    char *data;
    Sint32 size;
    Sint32 used;
    Sint32 err;
    Bool more;

    for (;;) {
        if ((err = get_input(sfd, &data, &size)) != 0) {
            break;
        }
        err = decode_unit(sfd, data, size, &used, &more);
        if (err != 0) {
            break;
        }
        if ((err = take_input(sfd, used)) != 0) {
            break;
        }
        if (!more) {
            break;
        }
    }
    return err;
}

/* Gives the data up to a start code, so that the decoder always gets whole pictures. */
static Sint32 get_input(Sfd *sfd, char **data, Sint32 *size)
{
    Stage *stage;
    RingInfo ring;
    char *delimiter;
    char *end;
    char *scan;
    char *head;
    Sint32 copied;
    Sint32 margin;
    Sint32 length;
    Sint32 err;
    Sint32 input;

    stage = &sfd->stages[STAGE_VIDEO];
    input = stage->input;
    err = SFBUF_RingGetRead(sfd, input, &ring);
    if (err != 0) {
        return err;
    }
    SFBUF_RingGetDlm(sfd, input, &delimiter, &scan, &copied, &end, &margin);
    err = copy_wrap(&ring, margin, &copied, &end);
    if (err != 0) {
        return SFLIB_SetErr(sfd, err);
    }
    head = ring.head.data;
    length = ring.head.size;
    if (length >= FULL_LIMIT) {
        *size = length;
    } else if (end != NULL) {
        *size = end - head;
    } else {
        err = find_last_code(sfd, &ring, &delimiter, &scan, copied);
        if (err != 0) {
            return err;
        }
        if (delimiter != NULL) {
            *size = delimiter - head;
        } else {
            *size = 0;
        }
    }
    *data = head;
    SFBUF_RingSetDlm(sfd, input, delimiter, scan, copied, end);
    return 0;
}

/* Copies the start of the ring behind its end, up to a start code. The overlap finds a code that is cut in two. */
static Sint32 copy_wrap(const RingInfo *ring, Sint32 margin, Sint32 *copied, char **end)
{
    Sint32 window;
    Sint32 head_size;
    Sint32 wrap_size;
    Sint32 amount;
    Sint32 moved;
    Sint32 code;
    Sint32 overlap;
    Sint32 missing;
    char *head;
    char *wrap;
    char *dst;
    char *src;
    char *stop;
    char *previous;

    if (*end != NULL) {
        return 0;
    }
    head = ring->head.data;
    head_size = ring->head.size;
    wrap = ring->wrap.data;
    wrap_size = ring->wrap.size;
    if (wrap_size <= *copied) {
        return 0;
    }
    overlap = *copied > OVERLAP ? OVERLAP : *copied;
    missing = OVERLAP - *copied < 0 ? 0 : OVERLAP - *copied;
    amount = wrap_size - *copied < margin - *copied ? wrap_size - *copied : margin - *copied;
    src = wrap + *copied;
    dst = head_size + *copied + head;
    stop = (char *)MPV_CopyStm((Uint8 *)(dst - overlap), (Uint8 *)(src - overlap), amount + overlap, PICTURE_CODES);
    moved = stop - src;
    *copied += moved;
    code = MPV_CheckDelim((Uint8 *)(stop - CODE_SIZE));
    switch (code) {
    case CODE_SEQUENCE:
    case CODE_END:
        *end = moved + dst;
        break;
    case CODE_PICTURE:
    case CODE_GROUP:
        window = dst - head;
        previous = (char *)MPV_BsearchDelim((Uint8 *)(missing + dst), missing + window, PICTURE_CODES);
        if (previous != NULL && MPV_CheckDelim((Uint8 *)previous) == CODE_PICTURE) {
            *end = moved + dst;
        }
        break;
    default:
        if (*copied >= margin) {
            return ERR_NO_CODE;
        }
    }
    return 0;
}

/* Searches back from the end for the last start code that has a whole picture before it. */
static Sint32 find_last_code(Sfd *sfd, const RingInfo *ring, char **delimiter, char **scan, Sint32 copied)
{
    char *head;
    Sint32 size;
    char *stop;
    char *cursor;
    char *found;
    char *last;
    Sint32 left;
    Sint32 code;
    Sint32 step;

    (void)sfd;
    head = ring->head.data;
    size = ring->head.size;
    if (*delimiter != NULL && *delimiter - head > CODE_SIZE) {
        return 0;
    }
    stop = (copied > OVERLAP ? OVERLAP : copied) + size + head;
    if (stop == *scan) {
        return 0;
    }
    *scan = stop;
    last = NULL;
    left = stop - head;
    cursor = stop;
    while (left >= CODE_SIZE) {
        found = (char *)MPV_BsearchDelim((Uint8 *)cursor, left, PICTURE_CODES);
        if (found == NULL) {
            break;
        }
        code = MPV_CheckDelim((Uint8 *)found);
        switch (code) {
        case CODE_SEQUENCE:
        case CODE_END:
            *delimiter = found + CODE_SIZE;
            return 0;
        case CODE_GROUP:
            last = found + CODE_SIZE;
            break;
        case CODE_PICTURE:
            if (last != NULL) {
                goto accept;
            }
            last = found + CODE_SIZE;
            break;
        }
        left -= (step = found - cursor);
        cursor += step;
    }
    if (last == head + CODE_SIZE) {
    accept:
        *delimiter = last;
    }
    return 0;
}

static Sint32 take_input(Sfd *sfd, Sint32 size)
{
    Sint32 err;
    Stage *stage;
    Sint32 input;

    stage = &sfd->stages[STAGE_VIDEO];
    input = stage->input;
    if ((err = SFBUF_RingAddRead(sfd, input, size)) != 0) {
        return err;
    }
    return 0;
}

static Sint32 decode_unit(Sfd *sfd, char *data, Sint32 size, Sint32 *used, Bool *more)
{
    Stage *stage;
    Video *video;
    Input input;
    Sint32 err;
    Sint32 code;

    err = 0;
    *used = 0;
    *more = FALSE;
    stage = &sfd->stages[STAGE_VIDEO];
    video = &stage->work.video;
    input.data = (Uint8 *)data;
    input.size = size;
    code = get_code(data, size, video->wanted_codes);
    if (code & GROUP_CODES) {
        SFMPVF_SetGopStat(sfd, TRUE);
    }
    if (code == CODE_END && SFCON_IsEndcodeSkip(sfd)) {
        join_next(sfd, &input, used);
        *more = TRUE;
    } else if (is_end(sfd, size, code)) {
        SFMPVF_TermDec(sfd);
    } else if (size <= CODE_SIZE) {
    } else if (code & HEADER_CODES) {
        err = decode_headers(sfd, &input, used);
        if (!err) {
            video->wanted_codes = PICTURE_CODES;
            *more = TRUE;
        }
    } else if (code & CODE_SLICE_1) {
        if (SFSET_GetCond(sfd, COND_PLAY_MODE) == MODE_HEAD_ONLY) {
            return 0;
        }
        if (!is_supply_fixed(sfd)) {
            return 0;
        }
        if (must_skip(sfd, &input)) {
            err = skip_picture(sfd, &input, used);
            if (!err) {
                *more = TRUE;
            }
        } else {
            err = decode_picture(sfd, &input, used);
        }
    } else if (!code) {
        find_code(&input, used, video->wanted_codes);
        *more = TRUE;
    }
    return err;
}

static Sint32 get_code(char *data, Sint32 size, Sint32 codes)
{
    Sint32 code;

    if (size < CODE_SIZE) {
        code = 0;
    } else {
        code = MPV_CheckDelim((Uint8 *)data);
        if (codes != PICTURE_CODES) {
            code &= codes;
        }
    }
    return code;
}

static void join_next(Sfd *sfd, Input *input, Sint32 *used)
{
    start_next(sfd);
    skip_end_codes(input, used);
}

/* With audio, the audio stage gives the time where the next file starts. */
static void start_next(Sfd *sfd)
{
    Stage *stage;
    Video *video;
    Timer *timer;
    Sint32 end_time;

    stage = &sfd->stages[STAGE_VIDEO];
    video = &stage->work.video;
    timer = &sfd->timer;
    if (!SFSET_GetCond(sfd, COND_AUDIO)) {
        end_time = get_end_time(sfd);
        if (end_time > 0) {
            SFCON_UpdateConcatTime(sfd, end_time);
            video->joined++;
        }
    } else {
        timer->supplied = NOT_FIXED;
        video->joined++;
    }
    SFTIM_InitTtu(&timer->first_picture, NO_TIME);
    SFTIM_InitTtu(&timer->latest_picture, 0);
    video->wanted_codes = SEQUENCE_CODES;
}

static Sint32 get_end_time(Sfd *sfd)
{
    Timer *timer;
    StampTime *latest;
    TimeCode code;
    Sint32 time;
    Sint32 unit;

    timer = &sfd->timer;
    latest = &timer->latest_picture;
    if (!latest->valid) {
        return 0;
    }
    code = latest->code;
    code.frame_adjust++;
    SFTIM_Tc2Time(&code, &time, &unit);
    return time;
}

static void skip_end_codes(Input *input, Sint32 *used)
{
    Uint8 *data;
    Sint32 left;

    data = input->data;
    left = input->size;
    while (MPV_CheckDelim(data) == CODE_END) {
        left -= CODE_SIZE;
        *used += CODE_SIZE;
        data += CODE_SIZE;
        if (left < CODE_SIZE) {
            break;
        }
    }
    input->data = data;
    input->size = left;
}

static Bool is_end(Sfd *sfd, Sint32 size, Sint32 code)
{
    if (code == CODE_END) {
        return TRUE;
    }
    if (size <= CODE_SIZE) {
        if (is_input_ended(sfd) == TRUE) {
            return TRUE;
        }
    }
    return FALSE;
}

static Bool is_input_ended(Sfd *sfd)
{
    Stage *stage;
    Sint32 input;

    stage = &sfd->stages[STAGE_VIDEO];
    input = stage->input;
    return SFBUF_GetTermFlg(sfd, input);
}

static Sint32 decode_headers(Sfd *sfd, Input *input, Sint32 *used)
{
    Stage *stage;
    Video *video;
    void *decoder;
    Picture *picture;

    stage = &sfd->stages[STAGE_VIDEO];
    video = &stage->work.video;
    decoder = video->decoder;
    picture = &video->picture;
    if (MPV_DecodePicAtr(decoder, input, used) != 0) {
        return SFLIB_SetErr(sfd, ERR_HEADER);
    }
    if (MPV_GetPicAtr(decoder, picture) != 0) {
        return SFLIB_SetErr(sfd, ERR_GET_PICTURE);
    }
    set_first_time(sfd, picture);
    set_current_time(sfd, picture);
    return set_movie(sfd, decoder, picture, input);
}

static void set_first_time(Sfd *sfd, const Picture *picture)
{
    Timer *timer;
    StampTime *first;
    TimeCode code;
    Sint32 time;
    Sint32 unit;

    timer = &sfd->timer;
    first = &timer->first_picture;
    if (first->valid) {
        return;
    }
    get_time_code(picture, &code);
    code.frame_adjust = 0;
    SFTIM_Tc2Time(&code, &time, &unit);
    first->code = code;
    first->time = time;
    first->unit = unit;
    first->valid = TRUE;
}

static void set_current_time(Sfd *sfd, const Picture *picture)
{
    Timer *timer;
    StampTime *first;
    StampTime *latest;
    StampTime *current;
    TimeCode code;
    Sint32 time;
    Sint32 unit;

    timer = &sfd->timer;
    first = &timer->first_picture;
    latest = &timer->latest_picture;
    current = &timer->current_picture;
    get_time_code(picture, &code);
    SFTIM_Tc2Time(&code, &time, &unit);
    current->code = code;
    current->time = time - first->time;
    current->unit = unit;
    current->valid = TRUE;
    if (latest->time <= current->time) {
        *latest = *current;
    }
}

static void get_time_code(const Picture *picture, TimeCode *code)
{
    code->rate = picture->rate;
    code->drop = picture->drop;
    code->hour = picture->hour;
    code->minute = picture->minute;
    code->second = picture->second;
    code->frame = picture->frame;
    code->frame_adjust = picture->temporal_ref;
}

static Sint32 set_movie(Sfd *sfd, void *decoder, const Picture *picture, const Input *input)
{
    MovieInfo *movie;
    Sint32 rate;

    movie = &sfd->movie;
    if (movie->bit_rate != 0) {
        return 0;
    }
    if (MPV_GetBitRate(decoder, &rate) != 0) {
        return SFLIB_SetErr(sfd, ERR_BIT_RATE);
    }
    save_info(sfd, rate, input);
    fill_movie(movie, rate, picture);
    return check_sizes(sfd, movie);
}

/* Keeps the sequence header, so that a later seek can decode it again. */
static void save_info(Sfd *sfd, Sint32 rate, const Input *input)
{
    VideoSeek *saved;
    Timer *timer;
    RawHeader *raw;
    Uint32 size;

    if ((saved = get_saved(sfd)) == NULL) {
        return;
    }
    if (saved->saved) {
        return;
    }
    timer = &sfd->timer;
    raw = &saved->raw;
    raw->size = (size = input->size) < sizeof(raw->bytes) ? size : sizeof(raw->bytes);
    UTY_MemcpyByte(raw->bytes, input->data, raw->size);
    if (rate == VARIABLE_RATE) {
        saved->fixed = FALSE;
    } else {
        saved->fixed = TRUE;
    }
    saved->byte_rate = rate * RATE_BYTES;
    saved->first = timer->first_picture;
    saved->saved = TRUE;
}

static void fill_movie(MovieInfo *movie, Sint32 rate, const Picture *picture)
{
    movie->width = picture->width;
    movie->height = picture->height;
    movie->mb_width = picture->mb_width;
    movie->mb_height = picture->mb_height;
    movie->rate = picture->rate;
    movie->bit_rate = rate;
}

static Sint32 check_sizes(Sfd *sfd, const MovieInfo *movie)
{
    Stage *stage;
    Video *video;
    const VideoParams *params;
    Sint32 width;
    Sint32 height;

    stage = &sfd->stages[STAGE_VIDEO];
    video = &stage->work.video;
    params = &video->params;
    width = movie->width;
    height = movie->height;
    if (width > params->luma_width || width > params->chroma_width * 2 || height > params->luma_height ||
        height > params->chroma_height * 2) {
        return SFLIB_SetErr(sfd, ERR_SMALL_REFERENCES);
    }
    if (FRAME_SIZE(width, height) > FRAME_SIZE(params->output_width, params->output_height)) {
        return SFLIB_SetErr(sfd, ERR_SMALL_FRAMES);
    }
    if (params->frames <= 0) {
        return SFLIB_SetErr(sfd, ERR_NO_FRAMES);
    }
    return 0;
}

static Bool is_supply_fixed(Sfd *sfd)
{
    Timer *timer;

    timer = &sfd->timer;
    return timer->supplied >= 0;
}

static Bool must_skip(Sfd *sfd, const Input *input)
{
    Stage *stage;
    Video *video;
    Picture *picture;
    Sint32 coding_type;
    Bool skip;

    stage = &sfd->stages[STAGE_VIDEO];
    video = &stage->work.video;
    picture = &video->picture;
    if (sfd->conditions[COND_DECODE_ALL]) {
        return FALSE;
    }
    coding_type = picture->coding_type;
    if (is_before_seek(sfd) || is_type_off(sfd, coding_type) || is_empty(sfd, coding_type, input) ||
        misses_reference(sfd, coding_type) || is_late(sfd, coding_type)) {
        skip = TRUE;
    } else {
        skip = FALSE;
    }
    update_missing(sfd, picture, skip);
    return skip;
}

static Bool misses_reference(Sfd *sfd, Sint32 coding_type)
{
    Stage *stage;
    Video *video;
    Sint32 state;
    Bool missing;

    stage = &sfd->stages[STAGE_VIDEO];
    video = &stage->work.video;
    state = video->missing;
    missing = FALSE;
    switch (state) {
    case MISSING_BOTH:
        if (coding_type == PICTURE_P || coding_type == PICTURE_B) {
            missing = TRUE;
        }
        break;
    case MISSING_ONE:
        if (coding_type == PICTURE_B) {
            missing = TRUE;
        }
        break;
    case MISSING_NONE:
        break;
    }
    return missing;
}

/* Follows how many reference pictures the decoder misses after a skip or a cut. */
static void update_missing(Sfd *sfd, const Picture *picture, Bool skipped)
{
    Stage *stage;
    Video *video;
    void *decoder;
    Sint32 state;
    Sint32 closed;
    Sint32 broken;
    Sint32 coding_type;

    stage = &sfd->stages[STAGE_VIDEO];
    video = &stage->work.video;
    decoder = video->decoder;
    state = video->missing;
    if (video->group != picture->group) {
        video->group = picture->group;
        MPV_GetLinkFlg(decoder, &closed, &broken);
        if (!closed && broken == TRUE) {
            state = MISSING_BOTH;
        }
        if (closed == TRUE) {
            state = MISSING_NONE;
        }
    }
    if (skipped == TRUE) {
        coding_type = picture->coding_type;
        if (coding_type == PICTURE_I || coding_type == PICTURE_P) {
            state = MISSING_BOTH;
        }
    } else {
        if (state == MISSING_BOTH) {
            state = MISSING_ONE;
        } else if (state == MISSING_ONE) {
            state = MISSING_NONE;
        }
    }
    video->missing = state;
}

static Bool is_before_seek(Sfd *sfd)
{
    SeekState *seek;
    SeekTime *position;
    Timer *timer;
    StampTime *current;
    StampTime *start;

    seek = &sfd->seek;
    position = &seek->position;
    timer = &sfd->timer;
    current = &timer->current_picture;
    start = &timer->start;
    if (position->time == NO_SEEK) {
        return FALSE;
    }
    if (start->valid) {
        return FALSE;
    }
    if (UTY_CmpTime(position->time, position->unit, current->time, current->unit)) {
        return FALSE;
    }
    return TRUE;
}

static Bool is_type_off(Sfd *sfd, Sint32 coding_type)
{
    Sint32 *conditions;
    Bool on;

    conditions = sfd->conditions;
    switch (coding_type) {
    case PICTURE_I:
        on = conditions[COND_DECODE_I];
        break;
    case PICTURE_P:
        on = conditions[COND_DECODE_P];
        break;
    case PICTURE_B:
        on = conditions[COND_DECODE_B];
        break;
    default:
        return TRUE;
    }
    if (!on) {
        return TRUE;
    }
    return FALSE;
}

static Bool is_empty(Sfd *sfd, Sint32 coding_type, const Input *input)
{
    PlayInfo *play;
    MovieInfo *movie;
    Bool empty;

    if (coding_type != PICTURE_B) {
        return FALSE;
    }
    if (SFSET_GetCond(sfd, COND_EMPTY_B)) {
        return FALSE;
    }
    movie = &sfd->movie;
    play = &sfd->play;
    empty = MPV_IsEmptyBpic(input->data, input->size, movie->mb_width * movie->mb_height);
    if (empty) {
        play->empty_pictures++;
    }
    return empty;
}

/* A reference picture is late only when the next I picture would come in time. */
static Bool is_late(Sfd *sfd, Sint32 coding_type)
{
    Stage *stage;
    Video *video;
    Timer *timer;
    StampTime *start;
    StampTime *current;
    Sint32 time;
    Sint32 unit;
    Sint32 now;
    Sint32 now_unit;
    Sint32 delay;
    Sint32 delay_unit;
    Bool (*skip)(Sfd *, Sint32, Sint32, Sint32);

    stage = &sfd->stages[STAGE_VIDEO];
    video = &stage->work.video;
    timer = &sfd->timer;
    start = &timer->start;
    current = &timer->current_picture;
    if (!start->valid) {
        time = 0;
    } else {
        time = current->time - start->time + timer->supplied;
    }
    skip = timer->skip;
    unit = current->unit;
    if (skip != NULL) {
        return skip(sfd, coding_type, time, unit);
    }
    if (coding_type == PICTURE_I) {
        SFTIM_UpdateItime(timer, time);
    }
    if (coding_type == PICTURE_I || coding_type == PICTURE_P) {
        time = SFTIM_GetNextItime(timer, time);
    }
    if (SFTIM_GetSpeed(sfd) <= NORMAL_SPEED) {
        if (video->late >= sfd->conditions[COND_LATE_LIMIT]) {
            return FALSE;
        }
    }
    SFTIM_GetTime(sfd, &now, &now_unit);
    if (now < 0) {
        return FALSE;
    }
    get_decode_time(sfd, coding_type, &delay, &delay_unit);
    time -= unit * delay / delay_unit;
    if (UTY_CmpTime(now, now_unit, time, unit)) {
        return FALSE;
    }
    video->late++;
    return TRUE;
}

static void get_decode_time(Sfd *sfd, Sint32 coding_type, Sint32 *time, Sint32 *unit)
{
    Sint32 *conditions;
    Sint32 decode_time;

    (void)coding_type;
    conditions = sfd->conditions;
    *unit = conditions[COND_DECODE_UNIT];
    decode_time = conditions[COND_DECODE_TIME];
    *time = decode_time;
}

static Sint32 skip_picture(Sfd *sfd, Input *input, Sint32 *used)
{
    Stage *stage;
    Video *video;
    void *decoder;
    Picture *picture;
    Sint32 err;

    stage = &sfd->stages[STAGE_VIDEO];
    video = &stage->work.video;
    decoder = video->decoder;
    picture = &video->picture;
    set_skipped_time(sfd);
    err = MPV_SkipFrm(decoder, input, used);
    if (err != 0) {
        return SFLIB_SetErr(sfd, ERR_SKIP);
    }
    SFPLY_AddSkipPic(sfd, 1, picture->coding_type);
    return 0;
}

static void set_skipped_time(Sfd *sfd)
{
    Timer *timer;
    StampTime *current;
    StampTime *skipped;
    StampTime *start;

    timer = &sfd->timer;
    current = &timer->current_picture;
    skipped = &timer->skipped_picture;
    start = &timer->start;
    if (current->time < start->time) {
        *skipped = *current;
    }
}

static Sint32 decode_picture(Sfd *sfd, Input *input, Sint32 *used)
{
    PlayInfo *play;
    Stage *stage;
    Video *video;
    void *decoder;
    Picture *picture;
    Request request;
    OutputFrame *frame;
    Sint32 err;

    play = &sfd->play;
    stage = &sfd->stages[STAGE_VIDEO];
    video = &stage->work.video;
    decoder = video->decoder;
    picture = &video->picture;
    if (set_request(sfd, picture, &request, &frame) != 0) {
        return 0;
    }
    set_start_time(sfd);
    err = MPV_DecodeFrm(decoder, input, used, &request);
    if (err != 0) {
        SFMPVF_FreeFrm(frame);
        return SFLIB_SetErr(sfd, ERR_DECODE);
    }
    if (*used > 0) {
        SFMPVF_SetGopStat(sfd, FALSE);
        set_frame_time(sfd, frame);
        frame->joined = video->joined;
        SFMPVF_StbyFrm(frame);
        MPV_GetDctCnt(decoder, &play->dct_intra, &play->dct_inter);
        SFPLY_AddDecPic(sfd, 1, picture->coding_type);
        video->late = 0;
    } else {
        SFMPVF_FreeFrm(frame);
    }
    return 0;
}

/* An I or P picture replaces the older reference, so the two change places. */
static Sint32 set_request(Sfd *sfd, const Picture *picture, Request *request, OutputFrame **out)
{
    Stage *stage;
    Video *video;
    Reference *references;
    Sint32 coding_type;

    stage = &sfd->stages[STAGE_VIDEO];
    video = &stage->work.video;
    *out = SFMPVF_AllocFrm(sfd);
    if (*out == NULL) {
        return NO_FRAME;
    }
    (*out)->picture = *picture;
    coding_type = picture->coding_type;
    if (coding_type == PICTURE_I || coding_type == PICTURE_P) {
        video->first_reference ^= 1;
        video->second_reference ^= 1;
    }
    references = video->references;
    request->first = references[video->first_reference];
    request->second = references[video->second_reference];
    request->output = (*out)->pixels;
    request->picture = &(*out)->picture;
    request->missed_codes = 0;
    request->other_errors = 0;
    return 0;
}

/* The start is the first picture of the group when its B pictures are shown, or else the decoded one. */
static void set_start_time(Sfd *sfd)
{
    Timer *timer;
    StampTime *first;
    StampTime *current;
    StampTime *start;
    TimeCode code;
    Sint32 time;
    Sint32 unit;

    timer = &sfd->timer;
    first = &timer->first_picture;
    current = &timer->current_picture;
    start = &timer->start;
    if (start->valid) {
        return;
    }
    code = current->code;
    if (!misses_reference(sfd, PICTURE_B) && !is_type_off(sfd, PICTURE_B)) {
        code.frame_adjust = 0;
    }
    SFTIM_Tc2Time(&code, &time, &unit);
    start->code = code;
    start->time = time - first->time;
    start->unit = unit;
    start->valid = TRUE;
}

static void set_frame_time(Sfd *sfd, OutputFrame *frame)
{
    Timer *timer;
    StampTime *current;
    StampTime *start;

    timer = &sfd->timer;
    current = &timer->current_picture;
    start = &timer->start;
    frame->time = current->time - start->time + timer->supplied;
    frame->unit = current->unit;
}

static void find_code(Input *input, Sint32 *used, Sint32 codes)
{
    Uint8 *found;

    while (input->size >= CODE_SIZE) {
        found = move_to_code(input, used, codes);
        if (found == NULL) {
            break;
        }
        if (codes != SEQUENCE_CODES) {
            break;
        }
        if (MPV_CheckDelim(found) != CODE_SEQUENCE) {
            break;
        }
        if (!SFMPVD_IsShc(input->data, input->size)) {
            *used += CODE_SIZE;
            input->data += CODE_SIZE;
            input->size -= CODE_SIZE;
        } else {
            break;
        }
    }
}

static Uint8 *move_to_code(Input *input, Sint32 *used, Sint32 codes)
{
    Sint32 left;
    Uint8 *data;
    Uint8 *found;
    Sint32 step;

    left = input->size;
    data = input->data;
    found = MPV_SearchDelim(data, left, codes);
    if (found != NULL) {
        step = found - data;
    } else {
        step = left - OVERLAP;
    }
    data += step;
    left -= step;
    *used += step;
    input->data = data;
    input->size = left;
    return found;
}

static Sint32 sfmpv_create(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    Stage *stage;
    Video *video;
    void *decoder;
    Sint32 err;

    (void)arg1;
    (void)arg2;
    (void)arg3;
    if (!SFSET_GetCond(sfd, COND_VIDEO)) {
        return 0;
    }
    stage = &sfd->stages[STAGE_VIDEO];
    video = &stage->work.video;
    err = init_video(sfd, video);
    if (err != 0) {
        return err;
    }
    decoder = MPV_Create();
    if (decoder == NULL) {
        return SFLIB_SetErr(sfd, ERR_CREATE);
    }
    err = MPV_SetErrFunc(decoder, on_error, sfd);
    if (err != 0) {
        destroy_decoder(decoder);
        return SFLIB_SetErr(sfd, ERR_SET_FUNC);
    }
    MPV_SetCond(decoder, MPV_COND_DECODE, 1);
    MPV_SetCond(decoder, MPV_COND_RECOVER, 0);
    MPV_SetCond(decoder, MPV_COND_HALF_PEL, 0);
    video->decoder = decoder;
    return 0;
}

static Sint32 init_video(Sfd *sfd, Video *video)
{
    const VideoParams *params;

    params = &default_params;
    if (params->references == NULL || params->output == NULL) {
        return SFLIB_SetErr(sfd, ERR_PARAMS);
    }
    video->params = *params;
    video->decoder = NULL;
    video->held = NULL;
    video->missing = MISSING_NONE;
    video->wanted_codes = SEQUENCE_CODES;
    SFMPVF_InitRfb(sfd);
    video->late = 0;
    video->joined = 0;
    init_picture(&video->picture);
    video->group = NO_GROUP;
    return 0;
}

static void init_picture(Picture *picture)
{
    UTY_MemsetDword((Uint32 *)picture, ~0UL, LONGWORDS(*picture));
}

static void on_error(void *obj, Sint32 code)
{
    SFLIB_SetErr(obj, code);
}

static Sint32 sfmpv_destroy(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    Stage *stage;
    Video *video;
    void *decoder;
    Sint32 err;

    (void)arg1;
    (void)arg2;
    (void)arg3;
    stage = &sfd->stages[STAGE_VIDEO];
    video = &stage->work.video;
    decoder = video->decoder;
    if (decoder != NULL) {
        err = destroy_decoder(decoder);
        if (err != 0) {
            return SFLIB_SetErr(sfd, ERR_DESTROY);
        }
        video->decoder = NULL;
    }
    return 0;
}

static Sint32 destroy_decoder(void *decoder)
{
    return MPV_Destroy(decoder);
}

static Sint32 sfmpv_standby(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    (void)sfd;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    return 0;
}

static Sint32 sfmpv_start(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    (void)sfd;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    return 0;
}

static Sint32 sfmpv_stop(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    (void)sfd;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    return 0;
}

static Sint32 sfmpv_pause(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    (void)sfd;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    return 0;
}

static Sint32 sfmpv_get_write(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    (void)arg1;
    (void)arg2;
    (void)arg3;
    return SFLIB_SetErr(sfd, ERR_NO_WRITE);
}

static Sint32 sfmpv_add_write(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    (void)arg1;
    (void)arg2;
    (void)arg3;
    return SFLIB_SetErr(sfd, ERR_NO_WRITE);
}

static Sint32 sfmpv_get_read(Sfd *sfd, Sint32 result, Sint32 arg2, Sint32 arg3)
{
    Stage *stage;
    Video *video;
    VideoParams *params;
    FrameInfo **out;
    Timer *timer;
    OutputFrame *frame;
    Bool last;
    Sint32 count;

    (void)arg2;
    (void)arg3;
    stage = &sfd->stages[STAGE_VIDEO];
    video = &stage->work.video;
    params = &video->params;
    out = (FrameInfo **)result;
    (void)params;
    count = SFMPVF_GetNumFrm(sfd);
    if (count == ENDED) {
        *out = NULL;
    } else if ((frame = SFMPVF_HoldFrm(sfd, &last)) == NULL) {
        *out = NULL;
    } else {
        fill_frame_info(sfd, frame, out);
        if (last) {
            timer = &sfd->timer;
            timer->end_time = (*out)->time;
            timer->end_unit = (*out)->unit;
        }
    }
    return 0;
}

static void fill_frame_info(Sfd *sfd, OutputFrame *frame, FrameInfo **out)
{
    Stage *stage;
    Picture *picture;
    Video *video;
    Sint32 output;
    BufferTable *buffers;
    Buffer *buffer;
    FrameQueue *queue;
    FrameSlot *slot;

    stage = &sfd->stages[STAGE_VIDEO];
    picture = &frame->picture;
    video = &stage->work.video;
    output = stage->outputs[0];
    buffers = &sfd->buffers;
    buffer = &buffers->list[output];
    queue = &buffer->data.frames;
    slot = &queue->slots[0];
    *out = &slot->frame;
    slot->state = SLOT_HELD;
    video->held = frame;
    (*out)->width = picture->width;
    (*out)->height = picture->height;
    (*out)->mb_width = picture->mb_width;
    (*out)->mb_height = picture->mb_height;
    (*out)->coding_type = picture->coding_type;
    (*out)->time = frame->time;
    (*out)->unit = frame->unit;
    (*out)->serial = sfd->params.serial;
    (*out)->image = frame->pixels;
    (*out)->flags = 0;
    (*out)->reserved = 0;
    (*out)->joined = frame->joined;
}

static Sint32 sfmpv_add_read(Sfd *sfd, Sint32 released, Sint32 arg2, Sint32 arg3)
{
    Sint32 mask;
    Video *video;
    VideoParams *params;
    Sint32 output;
    FrameSlot *slot;
    Buffer *buffer;

    (void)arg2;
    (void)arg3;
    SFLIB_LockCs(&mask);
    video = &sfd->stages[STAGE_VIDEO].work.video;
    params = &video->params;
    (void)params;
    output = sfd->stages[STAGE_VIDEO].outputs[0];
    buffer = sfd->buffers.list;
    buffer += output;
    slot = &buffer->data.frames.slots[0];
    if (slot->state != SLOT_HELD) {
        SFLIB_UnlockCs(&mask);
        return SFLIB_SetErr(sfd, ERR_NOT_HELD);
    }
    if (&slot->frame != (FrameInfo *)released) {
        SFLIB_UnlockCs(&mask);
        return SFLIB_SetErr(sfd, ERR_WRONG_FRAME);
    }
    slot->state = SLOT_FREE;
    SFMPVF_FreeFrm(video->held);
    SFLIB_UnlockCs(&mask);
    return 0;
}

/* Without a saved sequence header, decoding must start again at the next sequence. */
static Sint32 sfmpv_seek(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    Stage *stage;
    Video *video;
    Bool found;
    Sint32 err;

    (void)arg1;
    (void)arg2;
    (void)arg3;
    stage = &sfd->stages[STAGE_VIDEO];
    video = &stage->work.video;
    err = parse_saved(sfd, video, &found);
    if (err != 0) {
        return err;
    }
    video->missing = MISSING_BOTH;
    if (!found || !SFSET_GetCond(sfd, COND_SEEK_GROUP)) {
        video->wanted_codes = SEQUENCE_CODES;
    } else {
        video->wanted_codes = GROUP_CODES;
    }
    return 0;
}

static Sint32 parse_saved(Sfd *sfd, Video *video, Bool *found)
{
    VideoSeek *saved;
    Timer *timer;
    RawHeader *raw;
    void *decoder;
    Input input;
    Sint32 used;

    *found = FALSE;
    if ((saved = get_saved(sfd)) == NULL) {
        return 0;
    }
    if (!saved->saved) {
        return 0;
    }
    timer = &sfd->timer;
    raw = &saved->raw;
    decoder = video->decoder;
    timer->first_picture = saved->first;
    input.data = raw->bytes;
    input.size = raw->size;
    if (MPV_DecodePicAtr(decoder, &input, &used) != 0) {
        return SFLIB_SetErr(sfd, ERR_REPARSE);
    }
    *found = TRUE;
    return 0;
}

static VideoSeek *get_saved(Sfd *sfd)
{
    Stage *stage;
    Video *video;

    stage = &sfd->stages[STAGE_VIDEO];
    video = &stage->work.video;
    if (sfd->seek.info == NULL) {
        return NULL;
    }
    if (video->joined > 0) {
        return NULL;
    }
    return &sfd->seek.info->video;
}

const StageFunc SFD_tr_vd_mpv[] = {
    sfmpv_init, sfmpv_finish, sfmpv_exec, sfmpv_create, sfmpv_destroy, sfmpv_standby, sfmpv_start,
    sfmpv_stop, sfmpv_pause, sfmpv_get_write, sfmpv_add_write, sfmpv_get_read, sfmpv_add_read, sfmpv_seek,
};
