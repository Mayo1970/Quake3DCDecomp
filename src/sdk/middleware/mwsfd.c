/* mwSfd: the Sofdec movie player behind the mwPly interface. It joins file reading, decoding and drawing. */
#define NULL ((void *)0)
#define FALSE 0
#define TRUE 1
#define PLAYERS 32
#define COLORS 256
#define ALPHA_COLOR 768
#define NO_INTERRUPTS 15
#define CACHE_LINE 32
#define SECTOR 2048
#define DURATIONS 16
#define BLOCK 16
#define NTSC 59940
#define PAL 50000
#define DEFAULT_DEPTH 65536.0F
#define MASK_DEPTH 0.0001F
#define SLOW_DECODE 1000
#define SLOW_PLAYERS 50
#define STREAM_SIZE 0x32000
#define NO_LIMIT 0x7fffffff
#define PLAYER(ply) ((Player *)(ply))

#define COND_AUDIO 6
#define COND_CLOCK 15
#define COND_DECODE_FUNC 36
#define COND_SKIP_FUNC 37
#define COND_DECODE_ALL 39

#define ERR_PARAMETER (-4)
#define ERR_NO_HANDLE (-11)
#define ERR_NULL_HANDLE (-12)
#define ERR_FILE_OPEN (-102)
#define ERR_FILE_START (-103)
#define ERR_STOP (-308)
#define ERR_TIME (-309)
#define ERR_PAUSE (-310)

typedef signed char Sint8;
typedef unsigned char Uint8;
typedef long Sint32;
typedef unsigned long Uint32;
typedef float Float;
typedef Sint32 Bool;

enum { STOPPED, PREPARING, PLAYING, FINISHED, FAILED };
enum { SFD_PLAYING = 4, SFD_FINISHED = 6 };
enum { CLOCK_NONE, CLOCK_VSYNC, CLOCK_AUDIO };
enum { STAGE_AUDIO = 3, STAGE_AUDIO_OUT = 7 };
enum { FILE_SFD = 1, FILE_VIDEO };
enum { WINDOW_AUTO, WINDOW_FULL, WINDOW_FIXED };
enum { BLEND_OPAQUE, BLEND_ALPHA, BLEND_ADD, BLEND_LUMA = 4, BLEND_ALPHA_3, BLEND_ALPHA_5, BLEND_ALPHA_256, BLEND_MASK = 9 };
enum { FORMAT_YUV420, FORMAT_YUV422, FORMAT_PALETTE };
enum { RNV_OPAQUE, RNV_ADD, RNV_ALPHA, RNV_DST_ALPHA = 4 };
enum { DRAW_NOW, DRAW_LATER, DRAW_NEVER };
enum { MASK_LUMA, MASK_ALPHA_3, MASK_ALPHA_5, MASK_ALPHA_256 };
enum { MPV_COND_HALF_PEL = 3, MPV_COND_TEXTURE_ONLY, MPV_COND_Y16 };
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

typedef struct Ply {
    struct PlyFuncs *funcs;
} Ply;

typedef struct PlyFuncs {
    void *base[3];
    void (*vsync)(Ply *ply);
    void (*server)(Ply *ply);
    void (*destroy)(Ply *ply);
    void (*start_name)(Ply *ply, Sint8 *name);
    void (*stop)(Ply *ply);
    Sint32 (*get_status)(Ply *ply);
    void (*get_time)(Ply *ply, Sint32 *time, Sint32 *unit);
    void (*pause)(Ply *ply, Sint32 pause);
    void (*set_volume)(Ply *ply, Sint32 volume);
    Sint32 (*get_volume)(Ply *ply);
    void (*set_pan)(Ply *ply, Sint32 channel, Sint32 pan);
    Sint32 (*get_pan)(Ply *ply, Sint32 channel);
    void (*start_joint)(Ply *ply, Joint *sj);
    void (*start_memory)(Ply *ply, void *data, Sint32 size);
} PlyFuncs;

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
    Sint32 format;
    Sint32 width;
    Sint32 height;
    Uint32 frames;
    Uint32 pictures;
    Sint32 work_size;
    char *work;
} RenderParams;

typedef struct {
    Ply base;
    Bool used;
    Sint32 status;
    CreateParams params;
    Bool created;
    void *sfd;
    void *file;
    Joint *stream;
    Joint *memory;
    Joint *input;
    void *audio_out;
    void *image;
    void *mask;
    Bool loaded;
    Bool decoding;
    Sint32 window;
    Sint32 reserved[2];
    void *audio;
    Sint32 bright;
    Sint32 bright_offset;
    Float x;
    Float y;
    Float z;
    Float width;
    Float height;
    Sint32 stream_size;
    Bool visible;
    Sint32 blend;
    Uint8 *mask_data;
    Sint32 mask_size;
    Sint32 drawn_frame;
    void (*effect)(void *obj, Sint32 frame, Sint32 time, Sint32 unit);
    void *effect_obj;
    Sint32 loaded_frame;
    Sint8 linked;
    Sint8 link_ended;
    Sint8 paused;
    Sint8 reserved_flag;
    char image_work[128];
    char mask_work[128];
    void *lsc;
    Sint32 link_time;
    Sint32 link_count;
} Player;

typedef struct {
    void (*func)(void *obj, Sint32 code);
    void *obj;
    Sint32 code;
} ErrorInfo;

typedef struct {
    Sint32 reserved;
    Player players[PLAYERS];
    ErrorInfo err;
} Library;

typedef struct {
    void *surface;
    Sint32 width;
    Sint32 height;
} MovieFrame;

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
    Sint32 rest[3];
} FrameInfo;

typedef struct {
    Sint32 width;
    Sint32 height;
    Sint32 mb_width;
    Sint32 mb_height;
    Sint32 rest[12];
} MovieInfo;

typedef struct {
    Sint32 decoded;
    Sint32 skipped;
    Sint32 rest[14];
} PlayInfo;

typedef struct {
    char *data;
    Sint32 size;
} Span;

typedef struct {
    Span head;
    Span wrap;
    Sint32 rest[3];
} RingInfo;

typedef struct {
    void *reserved[2];
} FiberInfo;

typedef Sint32 (*DrawFunc)(void *obj, Sint32 time, Sint32 unit, Sint32 frame);
typedef void (*ShowFunc)(void *obj, Sint32 time, Sint32 unit, Sint32 frame);
typedef void (*PictureFunc)(void *sfd, Sint32 coding_type, void *play);

extern Sint32 mwg_rnv_ndrop;

void *memset(void *dst, int value, unsigned long size);
void *memcpy(void *dst, const void *src, unsigned long size);
Uint32 syTmrGetCount(void);
Uint32 syTmrDiffCount(Uint32 start, Uint32 end);
Uint32 syTmrCountToMicro(Uint32 count);
void syFbrSwitchToFiber(void *fiber);
void syCacheOCBP(void *data, Sint32 size);
Joint *SJMEM_Create(void *data, Sint32 size);
void *LSC_Create(Joint *sj);
void LSC_Destroy(void *lsc);
void LSC_Stop(void *lsc);
void ADXSTM_SetBufSize(void *stm, Sint32 low, Sint32 high);
void mwMngError(const char *format, ...);
void mwMngSleepIdle(void);
void mwMngIdle(void);
void *mwGscOpenFname(char *name, Joint *sj);
void mwGscClose(void *gsc);
Sint32 mwGscStart(void *gsc);
Sint32 mwGscSetRdSct(void *gsc, Sint32 sectors);
Sint32 mwGscSetTrSct(void *gsc, Sint32 sectors);
Bool mwGscIsFsStatErr(void *gsc);
void mwGscExecServer(void);
void mwRnaSetOutVol(void *rna, Sint32 volume);
Sint32 mwRnaGetOutVol(void *rna);
void mwRnaSetOutPan(void *rna, Sint32 channel, Sint32 pan);
Sint32 mwRnaGetOutPan(void *rna, Sint32 channel);
void mwYuvSetPltTbl(const Sint8 *table, Sint32 mode);
void mwYuvGetPltTbl(Sint8 *table, Sint32 mode);
void mwYuvConvMblkToTwdlRctngl(Sint8 *dst, Sint8 *src, Sint32 pitch, Sint32 x, Sint32 y, Sint32 width, Sint32 height,
                               Sint32 mode);
void *mwRnv2Create(Joint *sj, RenderParams *params);
void mwRnv2Destroy(void *rnv);
void mwRnv2Start(void *rnv);
void mwRnv2Stop(void *rnv);
Sint32 mwRnv2GetStat(void *rnv);
void mwRnv2SetVertexBuffer(void *buffer);
void mwRnv2SetLatency(Sint32 latency);
void mwRnv2LoadPltARGB8888(void *rnv, Uint8 *colors, Sint32 first, Sint32 count);
void mwRnv2SetVertexContextPlt8(void *rnv, Sint32 bank);
void mwRnv2EntryDrawCallbackFn(void *rnv, DrawFunc func, void *obj);
void mwRnv2EntryDispCallbackFn(void *rnv, ShowFunc func, void *obj);
void mwRnv2GetNumTxfrm(void *rnv, Sint32 *waiting, Sint32 *drawn);
Sint32 mwRnv2GetNumRoomTex(void *rnv);
void mwRnv2SetCompoMode(void *rnv, Sint32 mode);
void mwRnv2SetDispSw(void *rnv, Sint32 on);
void mwRnv2SetWndPos(void *rnv, Float x, Float y);
void mwRnv2SetWndSize(void *rnv, Float width, Float height);
void mwRnv2SetWndZ(void *rnv, Float z);
void mwRnv2SetWndBright(void *rnv, Uint32 level);
void mwRnv2SetWndBrightOfst(void *rnv, Uint32 level);
void mwRnv2SetWndImgSize(void *rnv, Float width, Float height);
void mwRnv2SetWndDefConf(void *rnv, Sint32 mode);
void *mwRnv2GetCurSrf(void *rnv);
void mwRnv2SetImgSize(void *rnv, Sint32 width, Sint32 height);
void mwRnv2GetImgSize(void *rnv, Sint32 *width, Sint32 *height);
void mwRnv2Load(void *rnv, Uint8 *image, Sint32 time, Sint32 unit);
void mwRnv2ExecServer(void);
Sint32 SFD_ExecServer(void);
void SFD_VbIn(void);
Sint32 SFD_Stop(void *sfd);
Sint32 SFD_Pause(void *sfd, Sint32 pause);
Sint32 SFD_TermSupply(void *sfd);
Sint32 SFD_SetConcatPlay(void *sfd);
Sint32 SFD_SetCond(void *sfd, Sint32 cond, Sint32 value);
Sint32 SFD_GetCond(void *sfd, Sint32 cond, Sint32 *value);
Sint32 SFD_SetMpvCond(void *sfd, Sint32 cond, Sint32 value);
Sint32 SFD_GetHnStat(void *sfd);
Sint32 SFD_GetTrHn(void *sfd, Sint32 stage, void **out);
Sint32 SFD_GetPlyInf(void *sfd, PlayInfo *out);
Sint32 SFD_GetMvInf(void *sfd, MovieInfo *out);
Sint32 SFD_GetTime(void *sfd, Sint32 *time, Sint32 *unit);
Sint32 SFD_GetPlayFps(void *sfd, Sint32 *fps);
Sint32 SFD_IsDrawTime(void *sfd, Sint32 time, Sint32 unit, Bool *due);
Sint32 SFD_OutDispSync(void *sfd, Sint32 time, Sint32 unit);
Sint32 SFD_GetWritePtr(void *sfd, RingInfo *out);
Sint32 SFD_GetFrm(void *sfd, FrameInfo **out);
Sint32 SFD_RelFrm(void *sfd, FrameInfo *frame);
Sint32 SFMPVF_GetNumFrm(void *sfd);
void mwPlySfdCalcWorkStmBuf(Sint32 file_type, Sint32 bit_rate, Sint32 *stream, Sint32 *system, Sint32 *video,
                            Sint32 *audio, Sint32 *adx_ring, Sint32 *adx_work);
Sint32 mwPlyCalcWorkCompo(CreateParams *params);
Sint32 mwPlyCalcWorkSfd(CreateParams *params);
void *mwPlySfdCreate(Player *player, Sint32 file_type, Sint32 bit_rate, Sint32 width, Sint32 height, Sint32 frames,
                     Sint8 *work, Sint32 size);
void mwPlySfdDestroy(void *sfd);
void mwPlySfdSetCond(Player *player, CreateParams *params, Sint32 vsyncs, Sint32 latency);
Sint32 mwPlySfdStandby(Player *player);
Sint32 mwPlySfdStart(Player *player);
Joint *mwPlySfdCreateSj(void);
void mwPlySfdSjCopyToSfd(Player *player);
Sint32 mwSfdSetErrCode(Sint32 code);
void mwSfdDestroy(Ply *ply);
void mwSfdVsync(void *obj);
void mwSfdExecServer(void *obj);
void mwPlyLinkStm(Ply *ply, Bool on);
void mwPlySetVideoSw(Ply *ply, Sint32 on);
static void stop_decoder(Player *player);
static void stop(Ply *ply);
static void start_name(Ply *ply, Sint8 *name);
static void start_memory(Ply *ply, void *data, Sint32 size);
static void start_joint(Ply *ply, Joint *sj);
static Sint32 get_status(Ply *ply);
static void get_time(Ply *ply, Sint32 *time, Sint32 *unit);
static void pause(Ply *ply, Sint32 pause);
static void set_volume(Ply *ply, Sint32 volume);
static Sint32 get_volume(Ply *ply);
static void set_pan(Ply *ply, Sint32 channel, Sint32 pan);
static Sint32 get_pan(Ply *ply, Sint32 channel);
static Sint32 is_mask_due(void *obj, Sint32 time, Sint32 unit, Sint32 frame);
static Sint32 is_image_due(void *obj, Sint32 time, Sint32 unit, Sint32 frame);
static void on_shown(void *obj, Sint32 time, Sint32 unit, Sint32 frame);
static void wait_decoder(void);

const char mwg_sfd_build[] = "\nmwSfd Ver.2.28 Build:Feb 25 2000 10:52:13\n";

Bool mwg_sfd_mthrd = TRUE;
static PlyFuncs player_funcs = {
    { NULL, NULL, NULL }, (void (*)(Ply *))mwSfdVsync, (void (*)(Ply *))mwSfdExecServer, mwSfdDestroy, start_name,
    stop, get_status, get_time, pause, set_volume, get_volume, set_pan, get_pan, start_joint, start_memory,
};

/* The display mode: 640x480 NTSC interlaced, with 32-bit colors. A frame stays for two fields. */
Sint32 mwg_sys_mode = 0x34;
Sint32 mwg_sys_frame = 5;
Sint32 mwg_sys_count = 1;
Sint32 mwg_sys_latency = 0;
Sint32 mwg_vsync_mhz = NTSC;
Sint32 mwg_nvsync_flip = 2;
Sint32 mwg_flip_rate = NTSC / 2;
Bool mwg_sfd_init_flag = FALSE;
Bool mwg_sleep_enable_flag = TRUE;
Bool mwg_thread_exec_flag = FALSE;
Bool mwg_thread_sleep_flag = FALSE;
Sint32 mwg_field_no = 0;
void *mwg_sfd_hn = NULL;
Sint32 mwg_sfd_exec_svr_cnt = 0;

/* Debug timers of the servers. */
Uint32 mw_t1a = 0;
Uint32 mw_t1b = 0;
Sint32 mw_dectime = 0;
Uint32 mw_t2a = 0;
Uint32 mw_t2b = 0;
Sint32 mw_splttime = 0;
Uint32 mw_t3a = 0;
Uint32 mw_t3b = 0;
Sint32 mw_gdfstime = 0;
Uint32 mw_t4a = 0;
Uint32 mw_t4b = 0;
Sint32 mw_gsctime = 0;
Uint32 mw_t5a = 0;
Uint32 mw_t5b = 0;
Sint32 mw_gdctime = 0;
Uint32 mw_t6a = 0;
Uint32 mw_t6b = 0;
Uint32 mw_t6c = 0;
Uint32 mw_t7a = 0;
Uint32 mw_t7b = 0;
Uint32 mw_t7c = 0;
Uint32 mw_t8a = 0;
Uint32 mw_t8b = 0;
Uint32 mw_t8c = 0;
Bool vsync_flag = FALSE;
Sint32 mw_start_time = 0;
Sint32 mw_dif_av_time2 = 0;
Sint32 mw_dif_rv_time2 = 0;
Sint32 mw_dif_ra_time2 = 0;
Sint32 mwg_last_draw_dfno = 0;
Sint32 mwg_last_disp_dfno = 0;
Bool mwg_sfd_dstalph = FALSE;
static Sint32 last_shown = 0;
static Sint32 lost_frames = 0;

Library mwg_ply_work;
volatile Sint32 mwg_vcnt;
volatile Bool *mwg_eor_flag_ptr;
FiberInfo g_fbrWork[5];
void *g_fbrSub;
void *g_fbrMain;
Uint32 g_subStack[4096];
Sint32 mw_atime_ms2;
Sint32 mw_vtime_ms2;
Sint32 mw_rtime_ms2;
Sint32 mwg_disp_vcnt;
Sint32 mwg_disp_vtime;
Sint32 mwg_disp_dura;
Sint32 mwg_disp_dura_sum[DURATIONS];
static Uint32 mask_colors[COLORS];
static Sint8 alpha_table[COLORS];

Sint32 mwPlyLock(void)
{
    Sint32 mask = _builtin_get_imask();

    _builtin_set_imask(NO_INTERRUPTS);
    return mask;
}

void mwPlyUnlock(Sint32 mask)
{
    _builtin_set_imask(mask);
}

void mwPlySetVertexBuffer(void *buffer)
{
    if (buffer != NULL) {
        mwRnv2SetVertexBuffer(buffer);
    }
}

/* The mask is a square texture whose side is a power of two. */
Sint32 mwPlyCalcCompoBufSize(Sint32 width, Sint32 height)
{
    Sint32 side = width > height ? width : height;

    height = side;
    if (height == 0) {
        return 0;
    }
    width = 1;
    while (height > 1) {
        height >>= 1;
        width <<= 1;
    }
    if (width - side > 0) {
        width <<= 1;
    }
    return (width * width) + CACHE_LINE;
}

void mwPlySetDispMode(Sint32 mode, Sint32 frame, Sint32 count, Sint32 latency)
{
    mwg_sys_mode = mode;
    mwg_sys_frame = frame;
    mwg_sys_count = count;
    mwg_sys_latency = latency;
    if (mode & 4) {
        mwg_nvsync_flip = count << 1;
    } else {
        mwg_nvsync_flip = count;
    }
    if (mode & 2) {
        mwg_vsync_mhz = PAL;
    } else {
        mwg_vsync_mhz = NTSC;
    }
    mwg_flip_rate = mwg_vsync_mhz / mwg_nvsync_flip;
    if (latency == 2) {
        mwRnv2SetLatency(2);
    } else if (latency == 3) {
        mwRnv2SetLatency(3);
    }
    if (latency == 1) {
        mwRnv2SetLatency(3);
    }
}

#define CREATE_RENDERER(name, color_format) \
static void *name(Sint32 width, Sint32 height, char *work, Sint32 size) \
{ \
    RenderParams params; \
 \
    params.format = color_format; \
    params.width = width; \
    params.height = height; \
    if (mwg_sys_latency == 1) { \
        params.frames = 3; \
    } else { \
        params.frames = 2; \
    } \
    params.pictures = 0; \
    params.work_size = size; \
    params.work = work; \
    return mwRnv2Create(NULL, &params); \
}

CREATE_RENDERER(create_image, FORMAT_YUV420)
CREATE_RENDERER(create_mask, FORMAT_PALETTE)

/* Each color of the mask palette has its index as alpha. */
static void load_colors(void)
{
    Sint32 i;
    Uint32 alpha;

    for (i = 0; i < COLORS; ++i) {
        alpha = i;
        mask_colors[i] = alpha << 24;
    }
    syCacheOCBP(mask_colors, sizeof(mask_colors));
    mwRnv2LoadPltARGB8888(NULL, (Uint8 *)mask_colors, ALPHA_COLOR, COLORS);
}

static void clear_mask(Player *player)
{
    Sint32 i;

    for (i = 0; i < player->mask_size; ++i) {
        player->mask_data[i] = 0;
    }
    load_colors();
}

/* Sets the alpha for each luma. With BLEND_ALPHA_3, the luma has three parts, and bank selects one of them. */
void mwPlySetAlphTbl(Ply *ply, Sint32 bank, const Float alpha[COLORS])
{
    Player *player = PLAYER(ply);
    Sint32 i;
    Sint32 level;

    if (player->blend == BLEND_LUMA) {
        for (i = 0; i < COLORS; ++i) {
            level = (Sint32)(alpha[i] * 255.0F);
            alpha_table[i] = level;
        }
        mwYuvSetPltTbl(alpha_table, MASK_LUMA);
    } else if (player->blend == BLEND_ALPHA_3) {
        mwYuvGetPltTbl(alpha_table, MASK_ALPHA_3);
        if (bank == 2) {
            level = (Sint32)(alpha[255] * 255.0F);
            for (i = 136; i < 144; ++i) {
                alpha_table[i] = level;
            }
            for (i = 144; i < 256; ++i) {
                level = (Sint32)(alpha[253 - ((i - 144) * 256 / 112)] * 255.0F);
                alpha_table[i] = level;
            }
        } else if (bank == 1) {
            level = (Sint32)(alpha[0] * 255.0F);
            for (i = 8; i < 16; ++i) {
                alpha_table[i] = level;
            }
            for (i = 16; i < 128; ++i) {
                level = (Sint32)(alpha[(i - 16) * 256 / 112] * 255.0F);
                alpha_table[i] = level;
            }
            for (i = 128; i < 136; ++i) {
                level = (Sint32)(alpha[255] * 255.0F);
                alpha_table[i] = level;
            }
        } else if (bank == 0) {
            for (i = 0; i < 8; ++i) {
                level = (Sint32)(alpha[i * 256 / 8] * 255.0F);
                alpha_table[i] = level;
            }
        }
        mwYuvSetPltTbl(alpha_table, MASK_ALPHA_3);
    }
}

/* Original bug: the memset of the new player has its last two arguments swapped, so it clears nothing. */
Ply *mwPlyCreateSofdec(CreateParams *params)
{
    Sint32 i;
    Player *player;
    Sint32 width;
    Sint32 sfd_size;
    Sint32 stream_size;
    Sint32 height;
    Sint8 *work;
    Sint32 system_size;
    Sint32 video_size;
    Sint32 audio_size;
    Sint32 adx_ring_size;
    Sint32 adx_work_size;
    Sint32 mask_size;
    Uint8 *mask_data;
    Sint32 sfd_height;
    void *sfd;
    Sint32 err;

    for (i = 0; i < PLAYERS; ++i) {
        player = &mwg_ply_work.players[i];
        if (!player->used) {
            break;
        }
    }
    if (i == PLAYERS) {
        mwSfdSetErrCode(ERR_NO_HANDLE);
        mwMngError("W2000 mwPlyCreateSofdec:can't create handle");
        return NULL;
    }
    sfd_size = mwPlyCalcWorkSfd(params);
    work = params->work;
    mask_size = mwPlyCalcWorkCompo(params);
    if (mask_size > 0) {
        mask_data = (Uint8 *)(((Sint32)work + sfd_size + CACHE_LINE - 1) & ~(CACHE_LINE - 1));
    } else {
        mask_data = NULL;
    }
    if (sfd_size + mask_size > params->work_size) {
        mwMngError("E9082601 mwPlyCreateSofdec:illegal work size");
        return NULL;
    }
    params->blend &= 255;
    memset(player, (int)sizeof(*player), 0);
    width = params->width;
    height = params->height;
    player->image = create_image(width, height, player->image_work, sizeof(player->image_work));
    if (player->image == NULL) {
        mwMngError("E2010 mwPlyCreate:can't create RNV for movie");
        mwSfdDestroy((Ply *)player);
        return NULL;
    }
    mwRnv2EntryDrawCallbackFn(player->image, is_image_due, player);
    mwRnv2EntryDispCallbackFn(player->image, on_shown, player);
    if (params->blend >= BLEND_LUMA) {
        player->mask = create_mask(width, height, player->mask_work, sizeof(player->mask_work));
        if (player->mask == NULL) {
            mwMngError("E2011 mwPlyCreate:can't create RNV for alpha");
            mwSfdDestroy((Ply *)player);
            return NULL;
        }
        mwRnv2SetVertexContextPlt8(player->mask, ALPHA_COLOR / 16);
        mwRnv2EntryDrawCallbackFn(player->mask, is_mask_due, player);
    } else {
        player->mask = NULL;
    }
    if ((Uint8)params->blend >= BLEND_ALPHA_256) {
        sfd_height = params->height * 2;
    } else {
        sfd_height = params->height;
    }
    player->sfd = sfd = mwPlySfdCreate(player, params->file_type, params->bit_rate, params->width, sfd_height,
                                       params->frames, work, sfd_size);
    if (player->sfd == NULL) {
        mwMngError("E2012 mwPlyCreate:can't create SFD");
        mwSfdDestroy((Ply *)player);
        return NULL;
    }
    mwPlySfdCalcWorkStmBuf(params->file_type, params->bit_rate, &stream_size, &system_size, &video_size, &audio_size,
                           &adx_ring_size, &adx_work_size);
    mwPlySfdSetCond(player, params, mwg_nvsync_flip, mwg_sys_latency);
    player->input = mwPlySfdCreateSj();
    if (player->input == NULL) {
        mwMngError("E2013 mwPlyCreate:can't create SJ");
        mwSfdDestroy((Ply *)player);
        return NULL;
    }
    player->memory = SJMEM_Create(NULL, 0);
    if (player->memory == NULL) {
        mwMngError("E2020 mwPlyCreate:can't create SJ");
        mwSfdDestroy((Ply *)player);
        return NULL;
    }
    player->base.funcs = &player_funcs;
    player->stream_size = stream_size;
    player->params = *params;
    player->created = TRUE;
    player->window = params->window;
    player->decoding = FALSE;
    player->loaded = FALSE;
    player->bright = 224;
    player->bright_offset = 6;
    player->z = DEFAULT_DEPTH;
    player->status = STOPPED;
    player->blend = params->blend;
    player->drawn_frame = player->loaded_frame = -1;
    player->x = player->y = 0.0F;
    player->width = player->height = -1.0F;
    err = SFD_GetTrHn(sfd, STAGE_AUDIO_OUT, &player->audio_out);
    if (err != 0) {
        player->audio_out = NULL;
    }
    err = SFD_GetTrHn(sfd, STAGE_AUDIO, &player->audio);
    if (err != 0) {
        player->audio = NULL;
    }
    player->visible = TRUE;
    if (player->blend == BLEND_LUMA) {
        load_colors();
    } else if (player->blend == BLEND_ALPHA_3) {
        load_colors();
    } else if (player->blend == BLEND_ALPHA_5) {
        load_colors();
    } else if (player->blend == BLEND_ALPHA_256) {
        load_colors();
    }
    player->effect = NULL;
    player->effect_obj = NULL;
    player->linked = FALSE;
    player->link_ended = FALSE;
    player->paused = FALSE;
    player->reserved_flag = 0;
    player->mask_data = mask_data;
    player->mask_size = mask_size - CACHE_LINE;
    player->lsc = LSC_Create(player->input);
    player->link_count = 0;
    player->link_time = -1;
    player->used = TRUE;
    mwg_disp_vcnt = 0;
    mwg_disp_vtime = 0;
    mwg_disp_dura = 0;
    for (i = 0; i < DURATIONS; ++i) {
        mwg_disp_dura_sum[i] = 0;
    }
    return (Ply *)player;
}

void mwSfdDestroy(Ply *ply)
{
    Player *player = PLAYER(ply);

    if (player == NULL) {
        return;
    }
    stop_decoder(player);
    player->used = FALSE;
    if (player->lsc != NULL) {
        LSC_Destroy(player->lsc);
    }
    if (player->file != NULL) {
        mwGscClose(player->file);
    }
    if (player->input != NULL) {
        player->input->funcs->destroy(player->input);
    }
    if (player->memory != NULL) {
        player->memory->funcs->destroy(player->memory);
    }
    if (player->sfd != NULL) {
        mwPlySfdDestroy(player->sfd);
    }
    if (player->image != NULL) {
        mwRnv2Destroy(player->image);
        player->image = NULL;
    }
    if (player->mask != NULL) {
        mwRnv2Destroy(player->mask);
        player->mask = NULL;
    }
    memset(player, 0, sizeof(*player));
}

/* Each start builds the decoder again. */
static void start_decoder(Player *player)
{
    CreateParams *params = &player->params;
    Sint32 height;
    Sint32 err;

    if (player->sfd != NULL) {
        if ((Uint8)params->blend >= BLEND_ALPHA_256) {
            height = params->height * 2;
        } else {
            height = params->height;
        }
        mwPlySfdDestroy(player->sfd);
        player->sfd = mwPlySfdCreate(player, params->file_type, params->bit_rate, params->width, height,
                                     params->frames, params->work, params->work_size);
        mwPlySfdSetCond(player, params, mwg_nvsync_flip, mwg_sys_latency);
    }
    mwPlySfdStandby(player);
    mwPlySfdStart(player);
    pause((Ply *)player, player->paused);
    player->loaded = FALSE;
    player->drawn_frame = player->loaded_frame = -1;
    if (player->linked == TRUE) {
        err = SFD_SetConcatPlay(player->sfd);
        if (err != 0) {
            mwMngError("E99072103 mwPlyStartXX: can't link stream");
        }
    }
    player->link_ended = FALSE;
    player->link_time = -1;
    player->status = PREPARING;
}

/* Original bug: when the open or the start fails, the interrupts stay off. */
static void start_name(Ply *ply, Sint8 *name)
{
    Sint32 mask;
    Joint *sj;
    Sint32 err;

    mask = mwPlyLock();
    sj = PLAYER(ply)->stream = PLAYER(ply)->input;
    stop_decoder(PLAYER(ply));
    start_decoder(PLAYER(ply));
    PLAYER(ply)->file = mwGscOpenFname((char *)name, sj);
    if (PLAYER(ply)->file == NULL) {
        mwSfdSetErrCode(ERR_FILE_OPEN);
        mwMngError("W2001 mwPlyStartFname:can't open '%s'", name);
        return;
    }
    if (mwGscSetRdSct(PLAYER(ply)->file, PLAYER(ply)->stream_size / SECTOR) != 0) {
        mwSfdSetErrCode(ERR_PARAMETER);
        mwMngError("W2005 mwPlyStartFname: gsc parameter miss");
    }
    if (mwGscSetTrSct(PLAYER(ply)->file, PLAYER(ply)->stream_size / SECTOR) != 0) {
        mwSfdSetErrCode(ERR_PARAMETER);
        mwMngError("W2006 mwPlyStartFname: gsc prameter miss");
    }
    ADXSTM_SetBufSize(PLAYER(ply)->file, STREAM_SIZE, NO_LIMIT);
    err = mwGscStart(PLAYER(ply)->file);
    if (err != 0) {
        mwSfdSetErrCode(ERR_FILE_START);
        return;
    }
    mwPlyUnlock(mask);
}

static void start_memory(Ply *ply, void *data, Sint32 size)
{
    Player *player = PLAYER(ply);
    Chunk unused;

    (void)sizeof(unused);
    stop_decoder(player);
    player->memory->funcs->destroy(player->memory);
    player->memory = SJMEM_Create(data, size);
    player->stream = player->memory;
    start_decoder(player);
}

static void start_joint(Ply *ply, Joint *sj)
{
    Player *player = PLAYER(ply);
    Chunk unused;

    (void)sizeof(unused);
    stop_decoder(player);
    player->stream = sj;
    start_decoder(player);
}

static void stop_decoder(Player *player)
{
    void *sfd = player->sfd;
    Sint32 mask;
    Sint32 err;

    if (sfd == NULL) {
        return;
    }
    mask = mwPlyLock();
    wait_decoder();
    player->status = STOPPED;
    mwPlyUnlock(mask);
    err = SFD_Stop(sfd);
    if (err != 0) {
        mwSfdSetErrCode(ERR_STOP);
        mwMngError("E2003 mwSfdStop:can't stop SFD");
    }
    if (player->file != NULL) {
        mwGscClose(player->file);
        player->file = NULL;
    }
    if (player->stream != NULL) {
        player->stream->funcs->reset(player->stream);
    }
}

static void stop(Ply *ply)
{
    Player *player = PLAYER(ply);

    stop_decoder(player);
    mwPlyLinkStm((Ply *)player, FALSE);
    player->link_count = 0;
    LSC_Stop(player->lsc);
    if (player->image != NULL) {
        mwRnv2Stop(player->image);
    }
    if (player->mask != NULL) {
        mwRnv2Stop(player->mask);
    }
}

static Sint32 get_status(Ply *ply)
{
    Player *player = PLAYER(ply);
    Sint32 status;

    if (player == NULL) {
        mwSfdSetErrCode(ERR_NULL_HANDLE);
        mwMngError("W2004 mwSfdGetStat: handle is NULL");
        return STOPPED;
    }
    if (player->status == PLAYING) {
        status = SFD_GetHnStat(player->sfd);
        if (status == SFD_PLAYING || status == SFD_FINISHED) {
            return PLAYING;
        }
        return PREPARING;
    }
    return player->status;
}

Sint32 mwSfdSetErrCode(Sint32 code)
{
    ErrorInfo *err = &mwg_ply_work.err;
    void (*func)(void *, Sint32);

    err->code = code;
    if (code == 0) {
        return 0;
    }
    func = err->func;
    if (func != NULL) {
        func(err->obj, code);
    }
    return code;
}

Sint32 mwPlyGetMvFrm(Ply *ply, MovieFrame *out)
{
    Player *player = PLAYER(ply);

    memset(out, 0, sizeof(*out));
    if (player->status < PLAYING) {
        return FALSE;
    }
    if ((out->surface = mwRnv2GetCurSrf(player->image)) == NULL) {
        return FALSE;
    }
    mwRnv2GetImgSize(player->image, &out->width, &out->height);
    return TRUE;
}

Sint32 mwPlyGetMskFrm(Ply *ply, MovieFrame *out)
{
    Player *player = PLAYER(ply);

    memset(out, 0, sizeof(*out));
    if (player->status < PLAYING) {
        return FALSE;
    }
    if (player->mask == NULL) {
        return FALSE;
    }
    if ((out->surface = mwRnv2GetCurSrf(player->mask)) == NULL) {
        return FALSE;
    }
    mwRnv2GetImgSize(player->mask, &out->width, &out->height);
    return TRUE;
}

void mwPlySetAsync(Ply *ply, Bool on)
{
    Player *player = PLAYER(ply);
    void *sfd = player->sfd;

    if (!on) {
        SFD_SetCond(sfd, COND_CLOCK, CLOCK_NONE);
    } else if (player->params.file_type == FILE_SFD) {
        SFD_SetCond(sfd, COND_CLOCK, CLOCK_AUDIO);
    } else {
        SFD_SetCond(sfd, COND_CLOCK, CLOCK_VSYNC);
    }
}

Joint *mwPlyGetInputSj(Ply *ply)
{
    return PLAYER(ply)->input;
}

void mwPlyEntryFxCb(Ply *ply, void (*func)(void *obj, Sint32 frame, Sint32 time, Sint32 unit), void *obj)
{
    Player *player = PLAYER(ply);

    player->effect = func;
    player->effect_obj = obj;
}

/* While the link is on, the player waits for the next file at the end of the stream. */
void mwPlyLinkStm(Ply *ply, Bool on)
{
    Player *player = PLAYER(ply);
    void *sfd = player->sfd;
    Sint32 err;

    if (player->linked == TRUE && on == FALSE) {
        player->link_ended = TRUE;
    }
    if (player->linked == FALSE && on == TRUE) {
        err = SFD_SetConcatPlay(sfd);
        if (err != 0) {
            mwMngError("E99072101 mwPlyLinkStm: can't link stream");
        }
    }
    player->linked = on;
}

Sint32 mwPlyGetNumDecPool(Ply *ply)
{
    void *sfd = PLAYER(ply)->sfd;

    return SFMPVF_GetNumFrm(sfd);
}

Sint32 mwPlyGetNumTotalDec(Ply *ply)
{
    void *sfd = PLAYER(ply)->sfd;
    PlayInfo play;

    SFD_GetPlyInf(sfd, &play);
    return play.decoded;
}

Sint32 mwPlyGetNumTotalSkip(Ply *ply)
{
    void *sfd = PLAYER(ply)->sfd;
    PlayInfo play;

    SFD_GetPlyInf(sfd, &play);
    return play.skipped;
}

Sint32 mwPlyGetNumIbufRoom(Ply *ply)
{
    void *sfd = PLAYER(ply)->sfd;
    RingInfo ring;

    SFD_GetWritePtr(sfd, &ring);
    return ring.head.size + ring.wrap.size;
}

Sint32 mwPlyGetNumDispWait(Ply *ply)
{
    Player *player = PLAYER(ply);
    Sint32 waiting;
    Sint32 drawn;

    mwRnv2GetNumTxfrm(player->image, &waiting, &drawn);
    return waiting;
}

Sint32 mwPlyGetNumRend(Ply *ply)
{
    Player *player = PLAYER(ply);
    Sint32 waiting;
    Sint32 drawn;

    mwRnv2GetNumTxfrm(player->image, &waiting, &drawn);
    return drawn;
}

void *mwPlyGetRnvImg(Ply *ply)
{
    return PLAYER(ply)->image;
}

void *mwPlyGetRnvMsk(Ply *ply)
{
    return PLAYER(ply)->mask;
}

Sint32 mwPlyGetNumLoadFrm(Ply *ply)
{
    return PLAYER(ply)->loaded_frame + 1;
}

/* The first frame is always drawn, because the clock starts with it. */
static Sint32 adjust_first(Sint32 draw, Sint32 frame)
{
    if (frame == 0 && draw == DRAW_LATER) {
        draw = DRAW_NOW;
    }
    return draw;
}

/* A movie that is as fast as the display never holds the queue: a due frame gives way to the next one. */
#define IS_DUE(name, remember) \
static Sint32 name(void *obj, Sint32 time, Sint32 unit, Sint32 frame) \
{ \
    Player *player = obj; \
    void *sfd = player->sfd; \
    Bool due; \
    Sint32 draw; \
    Sint32 rate; \
 \
    remember; \
    SFD_IsDrawTime(sfd, time, unit, &due); \
    if (due) { \
        player->drawn_frame = frame; \
        draw = DRAW_NOW; \
    } else { \
        draw = DRAW_LATER; \
    } \
    draw = adjust_first(draw, frame); \
    SFD_GetPlayFps(sfd, &rate); \
    if (mwg_flip_rate <= rate && draw == DRAW_NOW) { \
        draw = DRAW_NEVER; \
    } \
    return draw; \
}

IS_DUE(is_mask_due, (void)0)
IS_DUE(is_image_due, mwg_last_draw_dfno = frame)

static void count_lost(Sint32 frame)
{
    Sint32 *last = &last_shown;

    if (frame != 0 && frame - *last != 1) {
        lost_frames++;
    }
    *last = frame;
}

/* Compares the audio, video and real times, in tenths of a millisecond. */
static void compare_times(Player *player, Sint32 time, Sint32 unit, Sint32 frame)
{
    Sint32 audio_time;
    Sint32 audio_unit;

    get_time((Ply *)player, &audio_time, &audio_unit);
    mw_atime_ms2 = (Sint32)((Float)audio_time * 10000.0F / (Float)audio_unit);
    mw_vtime_ms2 = (Sint32)((Float)time * 10000.0F / (Float)unit);
    mw_rtime_ms2 = (syTmrCountToMicro(syTmrGetCount()) / 100) - mw_start_time;
    mw_dif_av_time2 = mw_atime_ms2 - mw_vtime_ms2;
    mw_dif_rv_time2 = mw_rtime_ms2 - mw_vtime_ms2;
    mw_dif_ra_time2 = mw_rtime_ms2 - mw_atime_ms2;
    if (frame == 0) {
        mw_start_time = syTmrCountToMicro(syTmrGetCount()) / 100;
    }
}

static void debug_shown(Player *player, Sint32 time, Sint32 unit, Sint32 frame)
{
    Sint32 vsyncs;

    mwg_last_disp_dfno = frame;
    count_lost(frame);
    compare_times(player, time, unit, frame);
    vsyncs = mwg_vcnt;
    if (mwg_disp_vtime != time) {
        mwg_disp_vtime = time;
        mwg_disp_dura = vsyncs - mwg_disp_vcnt;
        mwg_disp_dura_sum[mwg_disp_dura < DURATIONS - 1 ? mwg_disp_dura : DURATIONS - 1]++;
    }
    mwg_disp_vcnt = vsyncs;
}

static void on_shown(void *obj, Sint32 time, Sint32 unit, Sint32 frame)
{
    Player *player = obj;
    void *sfd = player->sfd;

    debug_shown(player, time, unit, frame);
    SFD_OutDispSync(sfd, time, unit);
}

/* When the headers give the size of the movie, sets up the drawing. */
static void run_preparing(register Player *player)
{
    MovieInfo movie;
    void *sfd = player->sfd;
    Sint32 width;
    Sint32 height;
    Sint32 status;
    Sint32 mask_width;
    register Sint32 mask_height;

    SFD_GetMvInf(sfd, &movie);
    if (movie.width > 0) {
        width = movie.mb_width * BLOCK;
        height = movie.mb_height * BLOCK;
        if (player->blend == BLEND_ALPHA_256) {
            height /= 2;
        }
        mwRnv2SetImgSize(player->image, width, height);
        if (player->window == WINDOW_AUTO) {
            mwRnv2SetWndDefConf(player->image, 0);
            mwRnv2SetWndBright(player->image, player->bright);
            mwRnv2SetWndBrightOfst(player->image, player->bright_offset);
            mwRnv2SetWndZ(player->image, player->z);
            if (player->x != 0.0F || player->y != 0.0F) {
                mwRnv2SetWndPos(player->image, player->x, player->y);
            }
        } else if (player->window == WINDOW_FULL || player->window == WINDOW_FIXED) {
            mwRnv2SetWndImgSize(player->image, (Float)width, (Float)height);
        }
        mask_width = width;
        mask_height = height;
        mwPlySetVideoSw((Ply *)player, player->visible);
        if (player->blend != BLEND_OPAQUE) {
            if (player->blend == BLEND_ALPHA) {
                mwRnv2SetCompoMode(player->image, RNV_ALPHA);
            } else if (player->blend != BLEND_ADD && mwg_sfd_dstalph == TRUE) {
                mwRnv2SetCompoMode(player->image, RNV_DST_ALPHA);
            } else {
                mwRnv2SetCompoMode(player->image, RNV_ADD);
            }
        }
        if (mwRnv2GetStat(player->image) == 0) {
            mwRnv2Start(player->image);
        }
        if (player->blend >= BLEND_LUMA) {
            mwRnv2SetImgSize(player->mask, width, mask_height);
            if (player->window == WINDOW_AUTO) {
                mwRnv2SetWndDefConf(player->mask, 0);
                mwRnv2SetWndBright(player->mask, player->bright);
                mwRnv2SetWndBrightOfst(player->mask, player->bright_offset);
                mwRnv2SetWndZ(player->mask, player->z + MASK_DEPTH);
                if (player->x != 0.0F || player->y != 0.0F) {
                    mwRnv2SetWndPos(player->mask, player->x, player->y);
                }
            } else if (player->window == WINDOW_FULL || player->window == WINDOW_FIXED) {
                mwRnv2SetWndImgSize(player->mask, (Float)mask_width, (Float)mask_height);
            }
            if (mwRnv2GetStat(player->mask) == 0) {
                mwRnv2Start(player->mask);
            }
        } else if (player->mask != NULL) {
            mwRnv2Stop(player->mask);
        }
        player->status = PLAYING;
    }
    status = SFD_GetHnStat(sfd);
    if (status == SFD_PLAYING || status == SFD_FINISHED) {
        player->status = PLAYING;
    }
    mwPlySfdSjCopyToSfd(player);
}

void mwl_sfd_dmy(void *sfd)
{
    mwg_sfd_hn = sfd;
}

static void run_playing(Player *player)
{
    void *sfd = player->sfd;
    Joint *sj;
    Sint32 err;

    mwPlySfdSjCopyToSfd(player);
    if (player->link_ended == TRUE) {
        sj = player->stream;
        if (sj->funcs->count(sj, SJ_DATA) == 0) {
            err = SFD_TermSupply(sfd);
            if (err != 0) {
                mwMngError("E99072102 mwlSfdExecDecSvrPlaying: can't term");
            }
            player->link_ended = FALSE;
        }
    }
    err = SFD_GetHnStat(sfd);
    if (err == SFD_FINISHED) {
        player->status = FINISHED;
    }
}

static Sint32 run_player(Player *player)
{
    Sint32 mask;
    void *file;

    switch (player->status) {
    case STOPPED:
        break;
    case PREPARING:
        run_preparing(player);
        break;
    case PLAYING:
        run_playing(player);
    case FINISHED:
        break;
    case FAILED:
        break;
    default:
        break;
    }
    if (player->file != NULL) {
        if (mwGscIsFsStatErr(player->file)) {
            file = player->file;
            mask = mwPlyLock();
            player->status = FAILED;
            player->file = NULL;
            mwPlyUnlock(mask);
            if (file != NULL) {
                mwGscClose(file);
            }
        }
    }
    return 0;
}

void mwSfdExecDecServer(void)
{
    Uint32 decode_start;
    Uint32 start;
    Uint32 decode_end;
    Uint32 players_start;
    Uint32 players_end;
    Sint32 elapsed;
    Sint32 i;
    Player *player;

    mw_t8c = syTmrGetCount();
    decode_start = syTmrGetCount();
    if (mwg_sfd_init_flag == TRUE) {
        SFD_ExecServer();
    }
    decode_end = syTmrGetCount();
    start = decode_start;
    elapsed = syTmrCountToMicro(syTmrDiffCount(start, decode_end));
    if (elapsed >= SLOW_DECODE) {
        mw_t1a = decode_start;
        mw_t1b = decode_end;
        mw_dectime += elapsed;
    }
    players_start = syTmrGetCount();
    for (i = 0; i < PLAYERS; i++) {
        player = &mwg_ply_work.players[i];
        if (player->used != FALSE) {
            if (player->status == STOPPED) {
                player->decoding = FALSE;
            } else {
                player->decoding = TRUE;
                run_player(player);
            }
        }
    }
    players_end = syTmrGetCount();
    elapsed = syTmrCountToMicro(syTmrDiffCount(players_start, players_end));
    if (elapsed >= SLOW_PLAYERS) {
        mw_t2a = players_start;
        mw_t2b = players_end;
        mw_splttime += elapsed;
    }
    mw_t8a = mw_t8c;
    mw_t8b = syTmrGetCount();
}

void mwl_sfd_wait_vsync(void)
{
    mw_t6a = mw_t6b;
    mw_t6b = syTmrGetCount();
    if (vsync_flag == TRUE) {
        mw_t7a = mw_t7c;
        mw_t7b = syTmrGetCount();
        vsync_flag = FALSE;
    }
    syFbrSwitchToFiber(g_fbrSub);
    mw_t6c = syTmrGetCount();
}

static void wait_decoder(void)
{
    if (mwg_sleep_enable_flag) {
        mwMngSleepIdle();
    }
}

/* A frame time that goes back means that the next linked file started. */
static void on_loaded(Player *player, FrameInfo *frame)
{
    if (player->effect != NULL) {
        player->effect(player->effect_obj, player->loaded_frame, frame->time, frame->unit);
    }
    if (player->link_count > 0 && frame->time < player->link_time) {
        player->link_count--;
        if (player->link_count == 0 && player->linked == FALSE) {
            player->link_ended = TRUE;
        }
    }
    player->link_time = frame->time;
}

static void load_frame(Player *player)
{
    FrameInfo *frame;
    Sint32 width;
    Sint32 height;
    Sint32 i;
    void *sfd;
    Sint32 room;
    Sint32 size;
    Uint32 *p;
    Uint32 *end;

    sfd = player->sfd;
    if (player->image == NULL) {
        return;
    }
    player->loaded = FALSE;
    room = mwRnv2GetNumRoomTex(player->image);
    room = room > 1 ? 1 : room;
    for (i = 0; i < room; ++i) {
        SFD_GetFrm(sfd, &frame);
        if (frame == NULL) {
            break;
        }
        player->loaded_frame++;
        on_loaded(player, frame);
        mwRnv2GetImgSize(player->image, &width, &height);
        if (frame->width <= 128 && frame->height <= 128) {
            size = 128 * 128;
        } else if (frame->width <= 256 && frame->height <= 256) {
            size = 256 * 256;
        } else {
            size = 512 * 512;
        }
        if ((player->blend == BLEND_OPAQUE || player->blend == BLEND_ALPHA) && player->mask != NULL) {
            if (player->mask_data == NULL) {
                mwMngError("E99072601 mwSfdExecTexSvrHndl: not exist composition work area");
            } else {
                p = (Uint32 *)player->mask_data;
                end = (Uint32 *)(player->mask_data + size);
                for (; p < end; ++p) {
                    *p = 0;
                }
            }
        }
        if (player->blend == BLEND_LUMA) {
            mwYuvConvMblkToTwdlRctngl((Sint8 *)player->mask_data, (Sint8 *)frame->image, width, 0, 0, width, height,
                                      MASK_LUMA);
        } else if (player->blend == BLEND_ALPHA_256) {
            /* The lower half of the movie is the mask. */
            mwYuvConvMblkToTwdlRctngl((Sint8 *)player->mask_data,
                                      (Sint8 *)(frame->image + width * height / 2 * 3), width, 0, 0, width, height,
                                      MASK_ALPHA_256);
        } else if (player->blend == BLEND_ALPHA_3) {
            mwYuvConvMblkToTwdlRctngl((Sint8 *)player->mask_data, (Sint8 *)frame->image, width, 0, 0, width, height,
                                      MASK_ALPHA_3);
            syCacheOCBP(frame->image, size / 2 * 3);
        } else if (player->blend == BLEND_ALPHA_5) {
            mwYuvConvMblkToTwdlRctngl((Sint8 *)player->mask_data, (Sint8 *)frame->image, width, 0, 0, width, height,
                                      MASK_ALPHA_5);
            syCacheOCBP(frame->image, size / 2 * 3);
        } else if (player->blend == BLEND_MASK) {
        }
        if (player->mask != NULL) {
            if (player->mask_data == NULL) {
                mwMngError("E99072603 mwSfdExecTexSvrHndl: not exist composition work area");
            } else {
                syCacheOCBP(player->mask_data, size);
                mwRnv2Load(player->mask, player->mask_data, frame->time, frame->unit);
            }
        }
        mwRnv2Load(player->image, frame->image, frame->time, frame->unit);
        SFD_RelFrm(sfd, frame);
        player->loaded = TRUE;
    }
}

void mwPlyExecTexSvr(void)
{
    Sint32 i;
    Player *player;

    if (!mwg_sfd_init_flag) {
        return;
    }
    mwGscExecServer();
    if (!mwg_sfd_mthrd) {
        mwg_thread_exec_flag = TRUE;
        mwMngIdle();
        mwg_thread_exec_flag = FALSE;
    }
    for (i = 0; i < PLAYERS; ++i) {
        player = &mwg_ply_work.players[i];
        if (player->used != FALSE) {
            load_frame(player);
        }
    }
}

void mwPlyExecDrawSvr(void)
{
    if (!mwg_sfd_init_flag) {
        return;
    }
    mwRnv2ExecServer();
    if (!mwg_sfd_mthrd) {
        mwg_thread_exec_flag = TRUE;
        mwMngIdle();
        mwg_thread_exec_flag = FALSE;
    }
}

void mwSfdExecServer(void *obj)
{
    (void)obj;
    if (mwg_eor_flag_ptr != NULL) {
        *mwg_eor_flag_ptr = FALSE;
    }
    mwg_sfd_exec_svr_cnt++;
    mwPlyExecTexSvr();
    mwPlyExecDrawSvr();
}

void mwSfdVsync(void *obj)
{
    Sint32 mask = _builtin_get_imask();

    (void)obj;
    _builtin_set_imask(NO_INTERRUPTS);
    mw_t7c = syTmrGetCount();
    vsync_flag = TRUE;
    mwg_field_no++;
    mwg_vcnt++;
    if (mwg_sfd_init_flag == TRUE) {
        SFD_VbIn();
    }
    _builtin_set_imask(mask);
}

void mwSfdStartFrame(void *obj)
{
    (void)obj;
    mwg_field_no = 0;
}

static void get_time(Ply *ply, Sint32 *time, Sint32 *unit)
{
    Player *player = PLAYER(ply);
    void *sfd = player->sfd;
    Sint32 err = SFD_GetTime(sfd, time, unit);

    if (err != 0) {
        mwSfdSetErrCode(ERR_TIME);
        mwMngError("E2006 mwSfdGetTime; can't get time");
        *time = 0;
        *unit = 1;
    }
    if (*time < 0) {
        *time = 0;
        *unit = 1;
    }
}

static void pause(Ply *ply, Sint32 pause)
{
    Player *player = PLAYER(ply);
    void *sfd = player->sfd;
    Sint32 audio;
    Sint32 err;

    if (player->params.file_type == FILE_SFD) {
        if (SFD_GetCond(sfd, COND_AUDIO, &audio) != 0 || audio == TRUE) {
            wait_decoder();
        }
    }
    err = SFD_Pause(sfd, pause);
    if (err != 0) {
        mwSfdSetErrCode(ERR_PAUSE);
        mwMngError("E2007 mwSfdPause; can't pause (%s)", pause == TRUE ? "ON" : "OFF");
    }
    player->paused = pause;
}

void mwPlySetFastHalfpel(Ply *ply, Bool on)
{
    void *sfd = PLAYER(ply)->sfd;

    SFD_SetMpvCond(sfd, MPV_COND_HALF_PEL, on);
    return;
}

void mwPlySetAdjustY16(Ply *ply, Bool on)
{
    void *sfd = PLAYER(ply)->sfd;

    SFD_SetMpvCond(sfd, MPV_COND_Y16, on);
}

/* Original bug: player is never set. */
void mwPlySetMat(Ply *ply, const Uint8 *mask)
{
    Player *player;

    (void)ply;
    if (player->mask_data == NULL) {
        mwMngError("E99072604 mwPlySetMat: not exist composition buffer");
    } else {
        memcpy(player->mask_data, mask, player->mask_size);
    }
}

void mwPlySetDispPos(Ply *ply, Float x, Float y)
{
    Player *player = PLAYER(ply);

    player->x = x;
    player->y = y;
    if (player->image != NULL) {
        mwRnv2SetWndPos(player->image, x, y);
    }
    if (player->mask != NULL) {
        mwRnv2SetWndPos(player->mask, x, y);
    }
}

void mwPlySetDispSize(Ply *ply, Float width, Float height)
{
    Player *player = PLAYER(ply);

    player->width = width;
    player->height = height;
    if (player->image != NULL) {
        mwRnv2SetWndSize(player->image, width, height);
    }
    if (player->mask != NULL) {
        mwRnv2SetWndSize(player->mask, width, height);
    }
}

void mwPlySetBright(Ply *ply, Sint32 level)
{
    Player *player = PLAYER(ply);

    player->bright = level;
    if (player->image != NULL) {
        mwRnv2SetWndBright(player->image, level);
    }
    if (player->mask != NULL) {
        mwRnv2SetWndBright(player->mask, level);
    }
}

void mwPlySetBrightOfst(Ply *ply, Sint32 level)
{
    Player *player = PLAYER(ply);

    player->bright_offset = level;
    if (player->image != NULL) {
        mwRnv2SetWndBrightOfst(player->image, level);
    }
    if (player->mask != NULL) {
        mwRnv2SetWndBrightOfst(player->mask, level);
    }
}

Sint32 mwPlyGetBright(Ply *ply)
{
    return PLAYER(ply)->bright;
}

Sint32 mwPlyGetBrightOfst(Ply *ply)
{
    return PLAYER(ply)->bright_offset;
}

Float mwPlyGetDispZ(Ply *ply)
{
    return PLAYER(ply)->z;
}

void mwPlySetDispZ(Ply *ply, Float z)
{
    PLAYER(ply)->z = z;
    if (PLAYER(ply)->image != NULL) {
        mwRnv2SetWndZ(PLAYER(ply)->image, PLAYER(ply)->z);
    }
    if (PLAYER(ply)->mask != NULL) {
        mwRnv2SetWndZ(PLAYER(ply)->mask, PLAYER(ply)->z + MASK_DEPTH);
    }
}

static void set_volume(Ply *ply, Sint32 volume)
{
    if (PLAYER(ply)->audio_out != NULL) {
        mwRnaSetOutVol(PLAYER(ply)->audio_out, volume);
    }
}

static Sint32 get_volume(Ply *ply)
{
    Sint32 volume = 0;

    if (PLAYER(ply)->audio_out != NULL) {
        volume = mwRnaGetOutVol(PLAYER(ply)->audio_out);
    }
    return volume;
}

static void set_pan(Ply *ply, Sint32 channel, Sint32 pan)
{
    if (PLAYER(ply)->audio_out != NULL) {
        mwRnaSetOutPan(PLAYER(ply)->audio_out, channel, pan);
    }
}

static Sint32 get_pan(Ply *ply, Sint32 channel)
{
    Sint32 pan = 0;

    if (PLAYER(ply)->audio_out != NULL) {
        pan = mwRnaGetOutPan(PLAYER(ply)->audio_out, channel);
    }
    return pan;
}

void mwPlySetIpicOnly(Ply *ply, Bool on)
{
    void *sfd = PLAYER(ply)->sfd;

    if (on == TRUE) {
        SFD_SetMpvCond(sfd, MPV_COND_TEXTURE_ONLY, 1);
    } else {
        SFD_SetMpvCond(sfd, MPV_COND_TEXTURE_ONLY, 0);
    }
}

void mwPlySetNeverSkip(Ply *ply, Bool on)
{
    void *sfd = PLAYER(ply)->sfd;

    if (on == TRUE) {
        SFD_SetCond(sfd, COND_DECODE_ALL, 1);
    } else {
        SFD_SetCond(sfd, COND_DECODE_ALL, 0);
    }
}

/* Original bug: these two read the player before the check for NULL. */
void mwPlyEntryDecExecCb(Ply *ply, PictureFunc func)
{
    Player *player = PLAYER(ply);
    void *sfd = PLAYER(player)->sfd;

    if (player != NULL) {
        SFD_SetCond(sfd, COND_DECODE_FUNC, (Sint32)func);
    }
}

void mwPlyEntryDecSkipCb(Ply *ply, PictureFunc func)
{
    Player *player = PLAYER(ply);
    void *sfd = PLAYER(player)->sfd;

    if (player != NULL) {
        SFD_SetCond(sfd, COND_SKIP_FUNC, (Sint32)func);
    }
}

Sint32 mwPlyGetNumDropFrm(Ply *ply)
{
    (void)ply;
    return mwg_rnv_ndrop;
}

void mwPlySetVideoSw(Ply *ply, Sint32 on)
{
    Player *player = PLAYER(ply);

    player->visible = on;
    if (player->image != NULL) {
        mwRnv2SetDispSw(player->image, on);
    }
    if (player->mask != NULL) {
        mwRnv2SetDispSw(player->mask, on);
    }
}

Bool mwPlyGetVideoSw(Ply *ply)
{
    return PLAYER(ply)->visible;
}

void mwPlySetCompoMode(Ply *ply, Sint32 blend)
{
    Player *player = PLAYER(ply);

    if (blend >= BLEND_LUMA && player->mask == NULL) {
        mwMngError("E99071201: mwPlySetCompoMode; can't set compo mode (%d)", blend);
        return;
    }
    if (blend == BLEND_OPAQUE) {
        mwRnv2SetCompoMode(player->image, RNV_OPAQUE);
    } else if (blend == BLEND_ALPHA) {
        mwRnv2SetCompoMode(player->image, RNV_ALPHA);
    } else {
        mwRnv2SetCompoMode(player->image, RNV_ADD);
    }
    if (player->mask != NULL) {
        if (blend == BLEND_OPAQUE) {
            clear_mask(player);
        } else if (blend == BLEND_ALPHA) {
            clear_mask(player);
        } else if (blend == BLEND_ADD) {
            clear_mask(player);
        } else if (blend == BLEND_LUMA) {
            load_colors();
        } else if (blend == BLEND_ALPHA_3) {
            load_colors();
        } else if (blend == BLEND_ALPHA_5) {
            load_colors();
        } else if (blend == BLEND_ALPHA_256) {
            load_colors();
        }
    }
    player->blend = blend;
}
