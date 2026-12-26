/* CRI SFD: head analysis of a file, and seeks by its byte rate. */
#define NULL 0
#define FALSE 0
#define TRUE 1
#define NO_TIME 0x7fffffff
#define NO_SEEK (-8)
#define UNIT_NONE 1
#define MILLISECONDS 1000
#define OP_SEEK 13
#define STAGE_SYSTEM 1
#define STAGE_VIDEO 2
#define STAGE_AUDIO 3
#define COND_VIDEO 5
#define COND_AUDIO 6
#define COND_PLAY_MODE 47
#define MODE_PLAY 0
#define MODE_HEAD_ONLY 1
/* A pack of 2048 bytes has 2018 bytes of data. From version 1.08 on, the rate counts whole packs. */
#define PACK_BYTES 2048
#define PACK_DATA_BYTES 2018
#define VERSION_1_08 108
#define ERR_ENTRY ((Sint32)0xff000151)
#define ERR_TABLE ((Sint32)0xff000152)
#define ERR_START ((Sint32)0xff000153)
#define ERR_IS_END ((Sint32)0xff000154)
#define ERR_IS_ABLE ((Sint32)0xff000155)
#define ERR_TO_POS ((Sint32)0xff000156)
#define ERR_TO_TIME ((Sint32)0xff000157)
#define ERR_SEEK ((Sint32)0xff000158)

typedef unsigned char Uint8;
typedef long Sint32;
typedef unsigned long Uint32;
typedef Sint32 Bool;

typedef struct {
    Bool valid;
    Sint32 major;
    Sint32 minor;
    Sint32 byte_rate;
    Uint8 rest[0x884];
} FileHeader;

typedef struct {
    Bool valid;
    Sint32 code[7];
    Sint32 time;
    Sint32 unit;
} StampTime;

typedef struct {
    Bool saved;
    Sint32 byte_rate;
    Sint32 fixed;
    Sint32 video_count;
    Sint32 audio_count;
    Sint32 video_pts;
    Sint32 audio_pts;
    Uint8 packets[0x200];
} SystemSeek;

typedef struct {
    Bool valid;
    Sint32 byte_rate;
    Bool constant;
    StampTime first;
    Uint8 sequence[0x204];
} VideoSeek;

typedef struct {
    Bool valid;
    Sint32 byte_rate;
    Bool constant;
    Sint32 channels;
    Sint32 sample_rate;
    Sint32 samples;
    Uint8 reserved[128];
} AudioSeek;

typedef struct {
    Bool analyzed;
    Sint32 byte_rate;
    Bool fixed;
    FileHeader header;
    SystemSeek system;
    VideoSeek video;
    AudioSeek audio;
} Analysis;

typedef struct {
    Analysis head;
    void *table;
} SeekInfo;

typedef struct {
    Sint32 reserved;
    Sint32 time;
    Sint32 unit;
} SeekTime;

typedef struct {
    SeekInfo *info;
    SeekTime target;
} SeekState;

typedef struct {
    Uint8 head[0x56b4];
    SeekState seek;
} Sfd;

void UTY_MemsetDword(Uint32 *dst, Uint32 value, Uint32 count);
Sint32 UTY_MulAbDivC(Sint32 a, Sint32 b, Sint32 c);
Sint32 SFLIB_CheckHn(Sfd *sfd);
Sint32 SFLIB_SetErr(Sfd *sfd, Sint32 code);
void SFSET_SetCond(Sfd *sfd, Sint32 cond, Sint32 value);
Sint32 SFSET_GetCond(Sfd *sfd, Sint32 cond);
Bool SFTRN_IsSetup(Sfd *sfd, Sint32 stage);
Sint32 SFTRN_CallTrSetup(Sfd *sfd, Sint32 op);
void SFTIM_InitTtu(StampTime *stamp, Sint32 time);
void SFHDS_InitFhd(FileHeader *header);
Sint32 SFHDS_GetMuxVerNum(Sfd *sfd);
Sint32 SFPL2_Standby(Sfd *sfd);
Sint32 SFPLY_Stop(Sfd *sfd);
static void init_info(SeekInfo *info);
static void init_analysis(Analysis *head);
static void is_analyzed(const SeekInfo *info, Bool *yes);
static void analyze(Sfd *sfd);
static Bool audio_pending(Sfd *sfd, AudioSeek *stream, Bool *present);
static Bool video_pending(Sfd *sfd, VideoSeek *stream, Bool *present);
static Bool has_system(Sfd *sfd);
static void is_seekable(const SeekInfo *info, Bool *yes);
static void time_to_pos(const SeekInfo *info, Sint32 time, Sint32 unit, Sint32 *pos);
static void find_pos(void *table, Sint32 time, Sint32 unit, Sint32 *pos);
static void pos_to_time(const SeekInfo *info, Sint32 pos, Sint32 *time, Sint32 *unit);
static void find_time(void *table, Sint32 pos, Sint32 *time, Sint32 *unit);

void SFSEE_InitHn(SeekState *seek)
{
    SeekTime *target;

    seek->info = NULL;
    target = &seek->target;
    target->reserved = 0;
    target->time = NO_SEEK;
    target->unit = UNIT_NONE;
}

void SFD_InitSeek(SeekInfo *info, Sint32 count)
{
    Sint32 i;

    for (i = 0; i < count; i++) {
        init_info(&info[i]);
    }
}

static void init_info(SeekInfo *info)
{
    UTY_MemsetDword((Uint32 *)info, 0, sizeof(*info) / 4);
    init_analysis(&info->head);
    info->table = NULL;
}

static void init_analysis(Analysis *head)
{
    FileHeader *header;
    SystemSeek *system;
    VideoSeek *video;
    AudioSeek *audio;

    header = &head->header;
    system = &head->system;
    video = &head->video;
    audio = &head->audio;
    head->analyzed = FALSE;
    head->byte_rate = 0;
    head->fixed = FALSE;
    SFHDS_InitFhd(header);
    system->saved = FALSE;
    system->byte_rate = 0;
    system->fixed = FALSE;
    system->video_count = 0;
    system->audio_count = 0;
    system->video_pts = 0;
    system->audio_pts = 0;
    video->valid = FALSE;
    video->byte_rate = 0;
    video->constant = FALSE;
    SFTIM_InitTtu(&video->first, NO_TIME);
    audio->valid = FALSE;
    audio->byte_rate = 0;
    audio->channels = 0;
    audio->sample_rate = 0;
    audio->samples = 0;
    audio->constant = TRUE;
}

Sint32 SFD_EntrySeek(Sfd *sfd, SeekInfo *info)
{
    SeekState *seek;

    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_ENTRY);
    }
    seek = &sfd->seek;
    seek->info = info;
    return 0;
}

Sint32 SFD_SetSeekPosTbl(Sfd *sfd, void *table)
{
    SeekState *seek;

    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_TABLE);
    }
    seek = &sfd->seek;
    seek->info->table = table;
    return 0;
}

Sint32 SFD_StartHeadAnaly(Sfd *sfd)
{
    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_START);
    }
    SFSET_SetCond(sfd, COND_PLAY_MODE, MODE_HEAD_ONLY);
    return SFPL2_Standby(sfd);
}

Sint32 SFD_IsHeadAnalyEnd(Sfd *sfd, Bool *yes)
{
    SeekState *seek;

    *yes = FALSE;
    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_IS_END);
    }
    seek = &sfd->seek;
    is_analyzed(seek->info, yes);
    return 0;
}

static void is_analyzed(const SeekInfo *info, Bool *yes)
{
    if (info->head.analyzed == TRUE) {
        *yes = TRUE;
        return;
    } else {
        *yes = FALSE;
        return;
    }
}

void SFSEE_ExecServer(Sfd *sfd)
{
    SeekState *seek;
    SeekInfo *info;

    seek = &sfd->seek;
    info = seek->info;
    if (info == NULL) {
        return;
    }
    analyze(sfd);
}

/* Takes the byte rate from the system stream if there is one, else from the video, else from the audio. */
static void analyze(Sfd *sfd)
{
    SeekState *seek;
    SeekInfo *info;
    Analysis *head;
    FileHeader *header;
    SystemSeek *system;
    VideoSeek *video;
    AudioSeek *audio;
    Bool has_video;
    Bool has_audio;
    Sint32 rate;

    seek = &sfd->seek;
    info = seek->info;
    head = &info->head;
    header = &head->header;
    system = &head->system;
    video = &head->video;
    audio = &head->audio;
    if (head->analyzed) {
        return;
    }
    if (audio_pending(sfd, audio, &has_audio)) {
        return;
    }
    if (video_pending(sfd, video, &has_video)) {
        return;
    }
    if (has_system(sfd)) {
        system->saved = TRUE;
        if (header->valid && header->byte_rate > 0) {
            rate = header->byte_rate;
        } else if (SFHDS_GetMuxVerNum(sfd) >= VERSION_1_08) {
            rate = system->byte_rate;
        } else {
            rate = system->byte_rate * PACK_BYTES / PACK_DATA_BYTES;
        }
        head->byte_rate = rate;
        head->fixed = system->fixed;
    } else if (has_video) {
        head->byte_rate = video->byte_rate;
        head->fixed = video->constant;
    } else if (has_audio) {
        head->byte_rate = audio->byte_rate;
        head->fixed = audio->constant;
    } else {
        return;
    }
    head->analyzed = TRUE;
}

static Bool audio_pending(Sfd *sfd, AudioSeek *stream, Bool *present)
{
    Bool pending;

    if (SFTRN_IsSetup(sfd, STAGE_AUDIO) != 0 && SFSET_GetCond(sfd, COND_AUDIO) == TRUE) {
        *present = TRUE;
        if (!stream->valid) {
            pending = TRUE;
        } else {
            pending = FALSE;
        }
    } else {
        *present = FALSE;
        pending = FALSE;
    }
    return pending;
}

static Bool video_pending(Sfd *sfd, VideoSeek *stream, Bool *present)
{
    Bool pending;

    if (SFTRN_IsSetup(sfd, STAGE_VIDEO) != 0 && SFSET_GetCond(sfd, COND_VIDEO) == TRUE) {
        *present = TRUE;
        if (!stream->valid) {
            pending = TRUE;
        } else {
            pending = FALSE;
        }
    } else {
        *present = FALSE;
        pending = FALSE;
    }
    return pending;
}

static Bool has_system(Sfd *sfd)
{
    if (SFTRN_IsSetup(sfd, STAGE_SYSTEM) == 0) {
        return FALSE;
    }
    return TRUE;
}

Sint32 SFD_IsSeekAble(Sfd *sfd, Bool *yes)
{
    SeekState *seek;

    *yes = FALSE;
    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_IS_ABLE);
    }
    seek = &sfd->seek;
    is_seekable(seek->info, yes);
    return 0;
}

static void is_seekable(const SeekInfo *info, Bool *yes)
{
    const Analysis *head;
    Bool analyzed;

    *yes = FALSE;
    if (info == NULL) {
        return;
    }
    head = &info->head;
    is_analyzed(info, &analyzed);
    if (!analyzed) {
        return;
    }
    if (info->table != NULL || head->byte_rate > 0) {
        *yes = TRUE;
    }
}

Sint32 SFD_CnvTimeToPos(Sfd *sfd, Sint32 time, Sint32 unit, Sint32 *pos)
{
    SeekState *seek;
    Bool yes;

    *pos = 0;
    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_TO_POS);
    }
    seek = &sfd->seek;
    is_seekable(seek->info, &yes);
    if (yes) {
        time_to_pos(seek->info, time, unit, pos);
    }
    return 0;
}

static void time_to_pos(const SeekInfo *info, Sint32 time, Sint32 unit, Sint32 *pos)
{
    const Analysis *head;
    void *table;

    head = &info->head;
    table = info->table;
    if (table != NULL) {
        find_pos(table, time, unit, pos);
    } else {
        *pos = UTY_MulAbDivC(head->byte_rate, time, unit);
    }
}

/* Position tables are not implemented. */
static void find_pos(void *table, Sint32 time, Sint32 unit, Sint32 *pos)
{
    (void)table;
    (void)time;
    (void)unit;
    *pos = 0;
}

Sint32 SFD_CnvPosToTime(Sfd *sfd, Sint32 pos, Sint32 *time, Sint32 *unit)
{
    SeekState *seek;
    Bool yes;

    *time = 0;
    *unit = UNIT_NONE;
    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_TO_TIME);
    }
    seek = &sfd->seek;
    is_seekable(seek->info, &yes);
    if (yes) {
        pos_to_time(seek->info, pos, time, unit);
    }
    return 0;
}

static void pos_to_time(const SeekInfo *info, Sint32 pos, Sint32 *time, Sint32 *unit)
{
    const Analysis *head;
    void *table;
    Sint32 rate;

    head = &info->head;
    table = info->table;
    if (table != NULL) {
        find_time(table, pos, time, unit);
    } else {
        rate = head->byte_rate;
        if (rate == 0) {
            *time = 0;
        } else {
            *time = UTY_MulAbDivC(pos, MILLISECONDS, rate);
        }
        *unit = MILLISECONDS;
    }
}

static void find_time(void *table, Sint32 pos, Sint32 *time, Sint32 *unit)
{
    (void)table;
    (void)pos;
    *time = 0;
    *unit = MILLISECONDS;
}

/* Stops the playback and tells the stages the new start time. The caller supplies the data from there. */
Sint32 SFD_Seek(Sfd *sfd, SeekTime *target)
{
    SeekState *seek;
    Sint32 result;

    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_SEEK);
    }
    result = SFPLY_Stop(sfd);
    if (result != 0) {
        return result;
    }
    SFSET_SetCond(sfd, COND_PLAY_MODE, MODE_PLAY);
    seek = &sfd->seek;
    seek->target = *target;
    result = SFTRN_CallTrSetup(sfd, OP_SEEK);
    return result;
}
