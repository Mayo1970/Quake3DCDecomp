/* CRI SFD: playback clock and time codes. A time is a count with its unit, in counts for 1000 seconds or frames. */
#define NULL 0
#define FALSE 0
#define TRUE 1
#define CONDITIONS 64
#define FILES 32
#define UNIT_NONE 1
#define NO_TIME 0x7fffffff
#define NOT_PLAYING (-1)
#define NO_CLOCK (-2)
#define NOT_SET (-5)
#define NONE (-1)
#define NOT_JUDGED (-1.0F)
#define NORMAL_SPEED 1000
#define FRAME 1000
#define FIELD_RATE 59940
#define FILM_RATE 2
#define COND_CLOCK 15
#define COND_DISPLAY_SYNC 14
#define COND_DRAW_DELAY 45
#define COND_DRAW_MARGIN 46

#define ERR_GET_FPS ((Sint32)0xff000118)
#define ERR_GET_TIME ((Sint32)0xff000121)
#define ERR_USER_FRAME ((Sint32)0xff000122)
#define ERR_USER_TIME ((Sint32)0xff000123)
#define ERR_USER_SKIP ((Sint32)0xff000124)
#define ERR_DISPLAY_SYNC ((Sint32)0xff000125)
#define ERR_DRAW_TIME ((Sint32)0xff000126)
#define ERR_SEEK_TIME ((Sint32)0xff000127)
#define ERR_NOW_TIME ((Sint32)0xff000128)
#define ERR_TIME_CODE ((Sint32)0xff000221)

typedef unsigned char Uint8;
typedef long Sint32;
typedef unsigned long Uint32;
typedef float Float;
typedef Sint32 Bool;

enum { FREE, STOPPED, PREPARING, STANDBY, PLAYING, PAUSED, FINISHED };
enum { CLOCK_NONE, CLOCK_VSYNC, CLOCK_AUDIO, CLOCK_USER_FRAME, CLOCK_USER, CLOCKS };
enum { RESUME, PAUSE, STEP };

typedef struct Sfd Sfd;
typedef Sint32 (*TimeFunc)(Sfd *sfd, Sint32 *time, Sint32 *unit);
typedef Sint32 (*SkipFunc)(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3);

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
    TimeFunc clocks[CLOCKS];
    SkipFunc skip;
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
    Sint32 end_times[FILES];
    Sint32 end_time;
    Sint32 end_unit;
    Sint32 now_time;
    Sint32 now_unit;
    Sint32 last_input;
    Sint32 interval;
    Sint32 max_delta;
    Sint32 min_delta;
    Sint32 user_frames;
    volatile Sint32 vsyncs;
    Sint32 speed;
    Sint32 display_count;
    Sint32 display_time;
    Sint32 display_unit;
    Sint32 hold_count;
    Float last_early;
    Bool last_result;
    Float last_judged;
    volatile Sint32 vblank_time;
} Timer;

typedef struct {
    Sint32 size[4];
    Sint32 bit_rate;
    Sint32 picture_rate;
    Sint32 rest[10];
} MovieInfo;

typedef struct {
    Sint32 decoded;
    Sint32 rest[15];
} PlayInfo;

struct Sfd {
    Sint32 params[16];
    Sint32 status;
    Sint32 request;
    Sint32 pause;
    Uint8 header[0x894];
    MovieInfo movie;
    PlayInfo play;
    Sint32 err[5];
    Sint32 conditions[CONDITIONS];
    Timer timer;
    Uint8 rest[0x4a90];
};

typedef struct {
    volatile Sint32 vsyncs;
    Sint32 reserved;
    Sint32 unit;
} Clock;

typedef struct {
    Uint8 head[0x168];
    Clock clock;
    Uint8 middle[0x40];
    Sint32 count;
    Sfd *handles;
} Library;

typedef void (*CodeFunc)(Sint32 rate, const TimeCode *code, Sint32 *time, Sint32 *unit);

extern Library SFLIB_libwork;

Bool UTY_CmpTime(Sint32 time1, Sint32 unit1, Sint32 time2, Sint32 unit2);
Sint32 UTY_MulAbDivC(Sint32 a, Sint32 b, Sint32 c);
Sint32 SFLIB_CheckHn(Sfd *sfd);
Sint32 SFLIB_SetErr(Sfd *sfd, Sint32 code);
void SFLIB_LockCs(Sint32 *mask);
void SFLIB_UnlockCs(const Sint32 *mask);
void SFSET_SetCond(Sfd *sfd, Sint32 cond, Sint32 value);
Sint32 SFSET_GetCond(Sfd *sfd, Sint32 cond);
void SFTIM_InitTtu(StampTime *stamp, Sint32 time);
void SFTIM_InitTcode(TimeCode *code);
void SFTIM_SetTimeFn(Sfd *sfd, TimeFunc func, Sint32 clock);
Sint32 SFTIM_GetTimeSub(Sfd *sfd, Sint32 *time, Sint32 *unit);
Sint32 SFTIM_GetTime(Sfd *sfd, Sint32 *time, Sint32 *unit);
Sint32 SFTIM_GetNowTime(Sfd *sfd, Sint32 *time, Sint32 *unit);
Bool SFTIM_ChkRegularTime(const Sfd *sfd, Sint32 *time, Sint32 *unit);
void SFTIM_GetTimeOneFrmVideo(const Sfd *sfd, Sint32 *time, Sint32 *unit);
void SFTIM_IsExecTime(Sfd *sfd, Sint32 time, Sint32 unit, Bool *due, Sint32 delay);
static Sint32 time_none(Sfd *sfd, Sint32 *time, Sint32 *unit);
static Sint32 time_vsync(Sfd *sfd, Sint32 *time, Sint32 *unit);
static Sint32 time_user_frame(Sfd *sfd, Sint32 *time, Sint32 *unit);
static void tick_handle(Sfd *sfd);
static void count_vsync(Sfd *sfd);
static Bool is_running(Sfd *sfd);
static Bool is_starved(Sfd *sfd);
static Bool is_vblank_running(Sfd *sfd, Timer *timer);
static Sint32 time_after_seek(Sfd *sfd, Sint32 *time, Sint32 *unit);
static void add_time(Sfd *sfd, Sint32 time, Sint32 unit);
static void is_due_before_start(Sfd *sfd, Sint32 time, Sint32 unit, Bool *due);
static void is_due_by_audio(Sfd *sfd, Bool *due, Float shown_at, Float now);
static void code_to_time(Sint32 rate, const TimeCode *code, Sint32 *time, Sint32 *unit);
static void code_23(Sint32 rate, const TimeCode *code, Sint32 *time, Sint32 *unit);
static void code_29(Sint32 rate, const TimeCode *code, Sint32 *time, Sint32 *unit);
static void code_59(Sint32 rate, const TimeCode *code, Sint32 *time, Sint32 *unit);
static void code_23_drop(Sint32 rate, const TimeCode *code, Sint32 *time, Sint32 *unit);
static void code_29_drop(Sint32 rate, const TimeCode *code, Sint32 *time, Sint32 *unit);
static void code_59_drop(Sint32 rate, const TimeCode *code, Sint32 *time, Sint32 *unit);

/* By the picture rate code of MPEG-1, in frames for 1000 seconds. */
static const Sint32 rates[] = { 1, 23976, 24000, 25000, 29970, 30000, 50000, 59940, 60000 };
static const CodeFunc code_funcs[][2] = {
    { NULL, NULL },
    { code_23, code_23_drop },
    { code_to_time, code_to_time },
    { code_to_time, code_to_time },
    { code_29, code_29_drop },
    { code_to_time, code_to_time },
    { code_to_time, code_to_time },
    { code_59, code_59_drop },
    { code_to_time, code_to_time },
};

void SFTIM_Init(Clock *clock, Sint32 unit)
{
    clock->vsyncs = 0;
    clock->reserved = 0;
    clock->unit = unit;
}

void SFTIM_Finish(Clock *clock)
{
    (void)clock;
}

void SFTIM_InitHn(Sfd *sfd, Timer *timer)
{
    Sint32 i;

    SFTIM_SetTimeFn(sfd, time_none, CLOCK_NONE);
    SFTIM_SetTimeFn(sfd, time_vsync, CLOCK_VSYNC);
    SFTIM_SetTimeFn(sfd, NULL, CLOCK_AUDIO);
    SFTIM_SetTimeFn(sfd, time_user_frame, CLOCK_USER_FRAME);
    SFTIM_SetTimeFn(sfd, NULL, CLOCK_USER);
    timer->skip = NULL;
    SFTIM_InitTtu(&timer->current_picture, 0);
    SFTIM_InitTtu(&timer->first_picture, NO_TIME);
    SFTIM_InitTtu(&timer->latest_picture, 0);
    SFTIM_InitTtu(&timer->skipped_picture, NONE);
    SFTIM_InitTtu(&timer->start, NO_TIME);
    timer->start_time = 0;
    timer->start_unit = 0;
    timer->joined_offset = 0;
    timer->supplied = 0;
    timer->files = 0;
    for (i = 0; i < FILES; i++) {
        timer->end_times[i] = 0;
    }
    timer->end_time = NOT_SET;
    timer->end_unit = UNIT_NONE;
    timer->now_time = NOT_SET;
    timer->now_unit = UNIT_NONE;
    timer->last_input = NOT_SET;
    timer->interval = NO_TIME;
    timer->max_delta = 0;
    timer->min_delta = NO_TIME;
    timer->user_frames = 0;
    timer->vsyncs = 0;
    timer->speed = NORMAL_SPEED;
    timer->display_count = 0;
    timer->display_time = 0;
    timer->display_unit = UNIT_NONE;
    timer->hold_count = 100;
    timer->last_early = NOT_JUDGED;
    timer->last_result = FALSE;
    timer->last_judged = NOT_JUDGED;
    timer->vblank_time = NONE;
}

void SFTIM_InitTtu(StampTime *stamp, Sint32 time)
{
    stamp->valid = FALSE;
    SFTIM_InitTcode(&stamp->code);
    stamp->time = time;
    stamp->unit = UNIT_NONE;
}

void SFTIM_InitTcode(TimeCode *code)
{
    code->rate = 0;
    code->drop = 0;
    code->hour = 0;
    code->minute = 0;
    code->second = 0;
    code->frame = 0;
    code->frame_adjust = 0;
}

/* Tracks the interval between input times. It grows at once, but falls by an eighth of the difference. */
void SFTIM_UpdateItime(Timer *timer, Sint32 time)
{
    Sint32 delta;
    Uint32 step;

    if (timer->last_input == NOT_SET) {
        timer->last_input = time;
        return;
    }
    delta = time - timer->last_input;
    if (delta == 0) {
        return;
    }
    timer->last_input = time;
    timer->max_delta = timer->max_delta > delta ? timer->max_delta : delta;
    timer->min_delta = timer->min_delta < delta ? timer->min_delta : delta;
    if (timer->interval != NO_TIME) {
        if (timer->interval > delta) {
            step = (Uint32)(timer->interval - delta) >> 3;
            if (step != 0) {
                timer->interval -= step;
                return;
            }
        }
    }
    timer->interval = delta;
}

Sint32 SFTIM_GetNextItime(const Timer *timer, Sint32 time)
{
    Sint32 next;
    Sint32 expected;
    Sint32 latest;

    expected = timer->last_input + timer->interval;
    latest = timer->last_input + timer->max_delta;
    if (time < expected) {
        next = expected;
    } else if (time < latest) {
        next = latest;
    } else {
        next = NO_TIME;
    }
    return next;
}

void SFTIM_VbIn(void)
{
    Clock *clock;
    Sfd *sfd;
    Sfd *handles;
    Sint32 count;
    Sint32 i;

    clock = &SFLIB_libwork.clock;
    clock->vsyncs++;
    count = SFLIB_libwork.count;
    handles = SFLIB_libwork.handles;
    for (i = 0; i < count; i++) {
        sfd = &handles[i];
        if (sfd->status == FREE) {
            continue;
        }
        tick_handle(sfd);
    }
}

static void tick_handle(Sfd *sfd)
{
    Timer *timer;

    count_vsync(sfd);
    timer = &sfd->timer;
    SFTIM_GetNowTime(sfd, &timer->now_time, &timer->now_unit);
}

static void count_vsync(Sfd *sfd)
{
    Timer *timer;
    Sint32 mask;

    timer = &sfd->timer;
    SFLIB_LockCs(&mask);
    if (is_running(sfd)) {
        timer->vsyncs += timer->speed;
    }
    if (is_vblank_running(sfd, timer)) {
        timer->vblank_time += timer->speed;
    }
    SFLIB_UnlockCs(&mask);
}

static Bool is_running(Sfd *sfd)
{
    if (sfd->status != PLAYING) {
        return FALSE;
    }
    if (sfd->pause) {
        return FALSE;
    }
    if (is_starved(sfd)) {
        return FALSE;
    }
    return TRUE;
}

/* The clock waits when it reaches the end of the supplied data. */
static Bool is_starved(Sfd *sfd)
{
    Timer *timer;
    StampTime *start;
    StampTime *latest;
    Sint32 time;
    Sint32 unit;
    Sint32 supplied_unit;
    Sint32 supplied;

    timer = &sfd->timer;
    start = &timer->start;
    latest = &timer->latest_picture;
    supplied_unit = start->unit;
    supplied = timer->supplied;
    if (!latest->valid) {
        time_vsync(sfd, &time, &unit);
        if (UTY_CmpTime(supplied, supplied_unit, time, unit)) {
            return TRUE;
        }
    }
    return FALSE;
}

static Bool is_vblank_running(Sfd *sfd, Timer *timer)
{
    if (timer->vblank_time == NONE) {
        return FALSE;
    }
    if (sfd->request != PLAYING) {
        return FALSE;
    }
    return TRUE;
}

void SFTIM_SetStartTime(Timer *timer, Sint32 time, Sint32 unit)
{
    timer->start_time = time;
    timer->start_unit = unit;
}

Sint32 SFD_GetTime(Sfd *sfd, Sint32 *time, Sint32 *unit)
{
    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_GET_TIME);
    }
    return SFTIM_GetTimeSub(sfd, time, unit);
}

/* Adds the time of the first picture, so that the result is a time in the file. */
Sint32 SFTIM_GetTimeSub(Sfd *sfd, Sint32 *time, Sint32 *unit)
{
    Timer *timer;
    StampTime *start;
    Sint32 result;

    timer = &sfd->timer;
    start = &timer->start;
    result = time_after_seek(sfd, time, unit);
    if (*unit == UNIT_NONE) {
        return result;
    }
    if (*unit == timer->start_unit) {
        *time += timer->start_time;
    } else if (start->valid) {
        *time += UTY_MulAbDivC(start->time, *unit, start->unit);
    }
    return result;
}

Sint32 SFD_GetTimeAfterSeek(Sfd *sfd, Sint32 *time, Sint32 *unit)
{
    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_SEEK_TIME);
    }
    return time_after_seek(sfd, time, unit);
}

static Sint32 time_after_seek(Sfd *sfd, Sint32 *time, Sint32 *unit)
{
    return SFTIM_GetTime(sfd, time, unit);
}

Sint32 SFTIM_GetTime(Sfd *sfd, Sint32 *time, Sint32 *unit)
{
    Timer *timer;

    timer = &sfd->timer;
    if (timer->now_time == NOT_SET) {
        return SFTIM_GetNowTime(sfd, time, unit);
    }
    *time = timer->now_time;
    *unit = timer->now_unit;
    return 0;
}

Sint32 SFD_GetNowTime(Sfd *sfd, Sint32 *time, Sint32 *unit)
{
    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_NOW_TIME);
    }
    return SFTIM_GetNowTime(sfd, time, unit);
}

Sint32 SFTIM_GetNowTime(Sfd *sfd, Sint32 *time, Sint32 *unit)
{
    Timer *timer;
    TimeFunc func;
    Sint32 clock;
    Sint32 result;
    Sint32 mask;

    SFLIB_LockCs(&mask);
    timer = &sfd->timer;
    clock = SFSET_GetCond(sfd, COND_CLOCK);
    func = timer->clocks[clock];
    if (func == NULL) {
        func = time_none;
    }
    result = func(sfd, time, unit);
    SFLIB_UnlockCs(&mask);
    return result;
}

static Sint32 time_none(Sfd *sfd, Sint32 *time, Sint32 *unit)
{
    if (!SFTIM_ChkRegularTime(sfd, time, unit)) {
        return 0;
    }
    *time = NO_CLOCK;
    *unit = UNIT_NONE;
    return 0;
}

static Sint32 time_vsync(Sfd *sfd, Sint32 *time, Sint32 *unit)
{
    Timer *timer;
    Clock *clock;

    if (SFTIM_ChkRegularTime(sfd, time, unit)) {
        timer = &sfd->timer;
        *time = timer->vsyncs;
        clock = &SFLIB_libwork.clock;
        *unit = clock->unit;
    }
    return 0;
}

/* Original bug: this clock never sets the time while the video plays. */
static Sint32 time_user_frame(Sfd *sfd, Sint32 *time, Sint32 *unit)
{
    if (SFTIM_ChkRegularTime(sfd, time, unit)) {
        (void)&sfd->timer;
    }
    return 0;
}

Bool SFTIM_ChkRegularTime(const Sfd *sfd, Sint32 *time, Sint32 *unit)
{
    Sint32 status;

    status = sfd->status;
    if (status != PLAYING && status != -PLAYING && status != FINISHED && status != -FINISHED) {
        *time = NOT_PLAYING;
        *unit = UNIT_NONE;
        return FALSE;
    }
    return TRUE;
}

Sint32 SFD_OutUsrFrmSync(Sfd *sfd)
{
    Timer *timer;

    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_USER_FRAME);
    }
    timer = &sfd->timer;
    timer->user_frames++;
    return 0;
}

Sint32 SFD_SetUsrIsSkipFn(Sfd *sfd, SkipFunc func)
{
    Timer *timer;

    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_USER_SKIP);
    }
    timer = &sfd->timer;
    timer->skip = func;
    return 0;
}

Bool SFD_CmpTime(Sint32 time1, Sint32 unit1, Sint32 time2, Sint32 unit2)
{
    return UTY_CmpTime(time1, unit1, time2, unit2);
}

Bool SFD_IsDispTime(Sint32 time1, Sint32 unit1, Sint32 time2, Sint32 unit2)
{
    return UTY_CmpTime(time1, unit1, time2, unit2);
}

Sint32 SFD_SetUsrTimeFn(Sfd *sfd, TimeFunc func)
{
    Sint32 mask;

    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_USER_TIME);
    }
    SFLIB_LockCs(&mask);
    SFSET_SetCond(sfd, COND_CLOCK, CLOCK_USER);
    SFTIM_SetTimeFn(sfd, func, CLOCK_USER);
    SFLIB_UnlockCs(&mask);
    return 0;
}

void SFTIM_SetTimeFn(Sfd *sfd, TimeFunc func, Sint32 clock)
{
    Timer *timer;

    timer = &sfd->timer;
    timer->clocks[clock] = func;
}

void SFTIM_Tc2Time(const TimeCode *code, Sint32 *time, Sint32 *unit)
{
    CodeFunc func;
    Sint32 index;
    Sint32 rate;

    index = code->rate;
    rate = rates[index];
    func = code_funcs[index][code->drop];
    if (func == NULL) {
        SFLIB_SetErr(NULL, ERR_TIME_CODE);
        *time = 0;
        *unit = UNIT_NONE;
        return;
    }
    func(rate, code, time, unit);
}

#define READ_CODE(from, hours, minutes, seconds, frames) do { \
    *(hours) = (from)->hour; \
    *(minutes) = (from)->minute; \
    *(seconds) = (from)->second; \
    *(frames) = (from)->frame + (from)->frame_adjust; \
} while (0)

static void code_to_time(Sint32 rate, const TimeCode *code, Sint32 *time, Sint32 *unit)
{
    Sint32 hour;
    Sint32 minute;
    Sint32 second;
    Sint32 frame;
    Sint32 total;

    READ_CODE(code, &hour, &minute, &second, &frame);
    total = (hour * rate * 3600) + (minute * rate * 60) + (second * rate) + (frame * FRAME);
    *time = total;
    *unit = rate;
}

/* Without drop frames, the code counts whole frames for each second of its own clock. */
static void code_23(Sint32 rate, const TimeCode *code, Sint32 *time, Sint32 *unit)
{
    code_to_time(24000, code, time, unit);
    *unit = rate;
}

static void code_29(Sint32 rate, const TimeCode *code, Sint32 *time, Sint32 *unit)
{
    code_to_time(30000, code, time, unit);
    *unit = rate;
}

static void code_59(Sint32 rate, const TimeCode *code, Sint32 *time, Sint32 *unit)
{
    code_to_time(60000, code, time, unit);
    *unit = rate;
}

/* Drop frame codes leave out two numbers each minute, except each tenth minute. */
#define DROP_CODE(name, hour_frames, minute_frames, second_frames) \
static void name(Sint32 rate, const TimeCode *code, Sint32 *time, Sint32 *unit) \
{ \
    Sint32 hour; \
    Sint32 minute; \
    Sint32 second; \
    Sint32 frame; \
    Sint32 total; \
 \
    READ_CODE(code, &hour, &minute, &second, &frame); \
    total = ((hour * (hour_frames)) + (minute * (minute_frames)) + (minute / 10 * 2) + \
             (second * (second_frames)) + frame) * FRAME; \
    *time = total; \
    *unit = rate; \
}

DROP_CODE(code_23_drop, 86292, 1438, 24)
DROP_CODE(code_29_drop, 107892, 1798, 30)
DROP_CODE(code_59_drop, 215892, 3598, 60)

void SFTIM_Pause(Sfd *sfd, Sint32 mode)
{
    Sint32 time;
    Sint32 unit;
    Sint32 mask;

    SFLIB_LockCs(&mask);
    switch (mode) {
    case RESUME:
        break;
    case PAUSE:
        break;
    case STEP:
        SFTIM_GetTimeOneFrmVideo(sfd, &time, &unit);
        add_time(sfd, time, unit);
        break;
    }
    SFLIB_UnlockCs(&mask);
}

static void add_time(Sfd *sfd, Sint32 time, Sint32 unit)
{
    Timer *timer;
    Clock *clock;
    Sint32 ticks;

    timer = &sfd->timer;
    clock = &SFLIB_libwork.clock;
    ticks = UTY_MulAbDivC(clock->unit, time, unit);
    timer->vsyncs += ticks;
    timer->vblank_time += ticks;
}

void SFTIM_GetTimeOneFrmVideo(const Sfd *sfd, Sint32 *time, Sint32 *unit)
{
    const MovieInfo *movie;
    Sint32 rate;

    movie = &sfd->movie;
    rate = movie->picture_rate;
    if (rate == 0) {
        *time = 0;
        *unit = 29970;
    } else {
        *time = FRAME;
        *unit = rates[rate];
    }
}

Sint32 SFD_GetPlayFps(Sfd *sfd, Sint32 *fps)
{
    MovieInfo *movie;
    Timer *timer;
    Sint32 rate;

    *fps = NONE;
    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_GET_FPS);
    }
    timer = &sfd->timer;
    movie = &sfd->movie;
    rate = movie->picture_rate;
    if (rate != 0) {
        *fps = UTY_MulAbDivC(rates[rate], timer->speed, NORMAL_SPEED);
    }
    return 0;
}

Sint32 SFD_OutDispSync(Sfd *sfd, Sint32 time, Sint32 unit)
{
    Timer *timer;

    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_DISPLAY_SYNC);
    }
    timer = &sfd->timer;
    timer->display_count++;
    timer->display_time = time;
    timer->display_unit = unit;
    return 0;
}

Sint32 SFD_IsDrawTime(Sfd *sfd, Sint32 time, Sint32 unit, Bool *due)
{
    Sint32 *conditions;

    *due = FALSE;
    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_DRAW_TIME);
    }
    conditions = sfd->conditions;
    if (!conditions[COND_DISPLAY_SYNC]) {
        *due = TRUE;
        return 0;
    }
    if (sfd->request != PLAYING) {
        *due = FALSE;
        return 0;
    }
    SFTIM_IsExecTime(sfd, time, unit, due, conditions[COND_DRAW_DELAY]);
    return 0;
}

/* Is a picture due, when it takes delay ticks of the clock to reach the screen? */
void SFTIM_IsExecTime(Sfd *sfd, Sint32 time, Sint32 unit, Bool *due, Sint32 delay)
{
    Clock *clock;
    Sint32 now_time;
    Sint32 now_unit;
    Sint32 clock_unit;
    Float shown_at;
    Float now;

    clock = &SFLIB_libwork.clock;
    SFTIM_GetTime(sfd, &now_time, &now_unit);
    if (now_unit == UNIT_NONE) {
        if (now_time == NO_CLOCK) {
            *due = TRUE;
        } else {
            is_due_before_start(sfd, time, unit, due);
        }
        return;
    }
    clock_unit = clock->unit;
    now_time += now_unit * delay / clock_unit;
    shown_at = (Float)time * 10000.0F / (Float)unit;
    now = (Float)now_time * 10000.0F / (Float)now_unit;
    if (sfd->conditions[COND_CLOCK] == CLOCK_AUDIO) {
        is_due_by_audio(sfd, due, shown_at, now);
    } else if (shown_at <= now) {
        *due = TRUE;
    } else {
        *due = FALSE;
    }
}

static void is_due_before_start(Sfd *sfd, Sint32 time, Sint32 unit, Bool *due)
{
    Clock *clock;
    Timer *timer;
    Sint32 passed;
    Sint32 passed_unit;

    clock = &SFLIB_libwork.clock;
    timer = &sfd->timer;
    if (timer->vblank_time < 0) {
        timer->vblank_time = 0;
        *due = TRUE;
    } else {
        passed = timer->vblank_time;
        passed_unit = clock->unit;
        if (UTY_CmpTime(time, unit, passed, passed_unit)) {
            *due = TRUE;
            return;
        } else {
            *due = FALSE;
        }
    }
}

/* The audio time moves in steps. Near the due time, the last answer is held so that the pictures come evenly. */
static void is_due_by_audio(Sfd *sfd, Bool *due, Float shown_at, Float now)
{
    Sint32 *conditions;
    Timer *timer;
    Float margin;

    conditions = sfd->conditions;
    timer = &sfd->timer;
    margin = (Float)conditions[COND_DRAW_MARGIN];
    if (shown_at > now + margin) {
        *due = FALSE;
        return;
    } else if (shown_at <= now - margin) {
        *due = TRUE;
        if (timer->last_judged != shown_at && timer->last_early != shown_at) {
            timer->last_early = shown_at;
            timer->hold_count = timer->hold_count + 1;
            return;
        } else {
            return;
        }
    } else if (timer->hold_count <= ((SFLIB_libwork.clock.unit == FIELD_RATE && sfd->movie.picture_rate <= FILM_RATE &&
                                      timer->speed == NORMAL_SPEED) ? 1 : 0)) {
        *due = timer->last_result;
    } else if (shown_at > now) {
        *due = FALSE;
    } else {
        *due = TRUE;
    }
    timer->hold_count = 0;
    timer->last_result = *due;
    timer->last_judged = shown_at;
}

/* The last picture stays for two more fields. */
Bool SFTIM_IsVideoTerm(Sfd *sfd)
{
    Timer *timer;
    PlayInfo *play;
    Sint32 end_time;
    Sint32 end_unit;
    Sint32 time;
    Sint32 unit;

    timer = &sfd->timer;
    end_time = timer->end_time;
    end_unit = timer->end_unit;
    play = &sfd->play;
    if (play->decoded == 0) {
        return TRUE;
    }
    if (end_time == NOT_SET) {
        return FALSE;
    }
    if (play->decoded <= 3) {
        return TRUE;
    }
    SFTIM_GetTime(sfd, &time, &unit);
    end_time += end_unit * (2 * NORMAL_SPEED) / FIELD_RATE;
    if (UTY_CmpTime(end_time, end_unit, time, unit)) {
        return TRUE;
    }
    return FALSE;
}

void SFTIM_SetSpeed(Sfd *sfd, Sint32 speed)
{
    Timer *timer;

    timer = &sfd->timer;
    timer->speed = speed;
}

Sint32 SFTIM_GetSpeed(const Sfd *sfd)
{
    const Timer *timer;

    timer = &sfd->timer;
    return timer->speed;
}
