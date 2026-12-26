/* CRI ADXT 5.77: creates the players and gives the game its controls for them. */
#define NULL ((void *)0)
#define FALSE 0
#define TRUE 1
#define PLAYERS 8
#define CHANNELS 2
#define SECTOR 2048
#define ALIGNMENT 32
#define INPUT_EXTRA 36
#define OUTPUT_SAMPLES 0x2000
#define OUTPUT_STEP 0x2020
#define DEFAULT_FREQ 60
#define RELOAD_SHARE 0.85F
#define PAN_AUTO (-128)
#define END_SECTORS 25
#define NO_LIMIT 0x7fffffff
#define NO_TRAP (-1)
#define BLOCK_BYTES 18
#define BLOCK_SAMPLES 32
#define NTSC_UNIT 5994
#define PAL_UNIT 5000
#define FIELD_UNITS 100
#define MAX_DRIFT 60.0F
#define PAUSE_WAIT 500000
#define PAUSE_BUFFER 0x4000
#define MARK_BYTES 2
#define HEADER_MARK 0x8000
#define END_MARK 0x8001
#define SWAP16(x) ((((x) >> 8) & 0xff) | (((x) << 8) & 0xff00))

#define SJ_DESTROY(sj) (*(sj)->funcs->destroy)(sj)
#define SJ_RESET(sj) (*(sj)->funcs->reset)(sj)
#define SJ_COUNT(sj, side) (*(sj)->funcs->count)(sj, side)
#define SJ_GET(sj, side, bytes, chunk) (*(sj)->funcs->get_chunk)(sj, side, bytes, chunk)
#define SJ_UNGET(sj, side, chunk) (*(sj)->funcs->unget_chunk)(sj, side, chunk)
#define SJ_PUT(sj, side, chunk) (*(sj)->funcs->put_chunk)(sj, side, chunk)

typedef signed char Sint8;
typedef short Sint16;
typedef unsigned short Uint16;
typedef long Sint32;
typedef unsigned long Uint32;
typedef float Float32;

enum { SJ_FREE, SJ_DATA };
enum { STOPPED, READING_HEADER, PREPARING, PLAYING, DECODED, FINISHED };
enum { FROM_FILE, FROM_MEMORY = 2, FROM_JOINT, FROM_LIST };
enum { TIME_SAMPLES, TIME_NTSC, TIME_PAL };
enum { RECOVER_NOT, RECOVER_STOP };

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
    Sint8 used;
    Sint8 status;
    Sint8 source;
    Sint8 max_channels;
    void *decoder;
    void *stream;
    void *renderer;
    Joint *file;
    Joint *input;
    Joint *outputs[CHANNELS];
    char *in_data;
    Sint32 in_bytes;
    Sint32 in_extra;
    Sint16 *out_data;
    Sint32 out_samples;
    Sint32 out_step;
    Sint32 server_freq;
    Sint16 max_sectors;
    Sint16 min_sectors;
    Sint16 volume;
    Sint16 pans[CHANNELS];
    Sint32 max_samples;
    Sint32 loops;
    Sint32 loop_skip;
    Sint32 transpose;
    Sint32 write_pos;
    Sint32 mix_offset;
    Sint16 error;
    Sint32 last_samples;
    Sint16 stall_count;
    Sint16 short_count;
    Sint8 is_looped;
    Sint8 recovery;
    Sint8 is_long;
    Sint8 is_pinned;
    Sint8 waits_to_play;
    Sint8 is_ready;
    Sint8 is_paused;
    void *amp;
    Joint *amp_inputs[CHANNELS];
    Joint *amp_outputs[CHANNELS];
    Sint32 time_shift;
    Sint32 loop_end_sector;
    Sint32 trap_samples;
    void *list;
    Sint8 is_linked;
    Sint32 time_offset;
    Sint32 start_count;
} Player;

extern Player adxt_obj[PLAYERS];
extern Sint32 adxt_vsync_cnt;

void *memset(void *dst, int value, unsigned long size);
Uint32 syTmrGetCount(void);
Uint32 syTmrDiffCount(Uint32 from, Uint32 to);
Joint *SJRBF_Create(char *data, Sint32 bytes, Sint32 extra);
void SJ_SplitChunk(Chunk *chunk, Sint32 len, Chunk *first, Chunk *second);
void ADXCRS_Lock(void);
void ADXCRS_Unlock(void);
void ADXERR_CallErrFunc1(const char *text);
void ADXERR_EntryErrFunc(void (*func)(void *obj, char *text), void *obj);
void *LSC_Create(Joint *sj);
void LSC_Destroy(void *list);
void LSC_Stop(void *list);
void LSC_ExecServer(void);
void ADXAMP_Destroy(void *amp);
void ADXF_ExecServer(void);
Sint32 ADX_DecodeInfo(Sint8 *data, Sint32 len, Sint16 *offset, Sint8 *code, Sint8 *bits, Sint8 *block,
                      Sint8 *channels, Sint32 *freq, Sint32 *total, Sint32 *samples);
void ADXSTM_Close(void *stream);
void ADXSTM_SetBufSize(void *stream, Sint32 min, Sint32 max);
void ADXSTM_SetEos(void *stream, Sint32 sector);
void ADXSTM_Start(void *stream);
void ADXSTM_Stop(void *stream);
void ADXSTM_ExecServer(void);
void *ADXSJD_Create(Joint *in, Sint32 channels, Joint **out);
void ADXSJD_Destroy(void *decoder);
void ADXSJD_SetInSj(void *decoder, Joint *in);
void ADXSJD_Start(void *decoder);
void ADXSJD_Stop(void *decoder);
void ADXSJD_ExecServer(void);
Sint32 ADXSJD_GetTotalNumSmpl(void *decoder);
Sint32 ADXSJD_GetSfreq(void *decoder);
Sint32 ADXSJD_GetNumChan(void *decoder);
Sint32 ADXSJD_GetHeaderLen(void *decoder);
Sint32 ADXSJD_GetBps(void *decoder);
Sint32 ADXSJD_GetOutBps(void *decoder);
void ADXSJD_EntryPcmFunc(void *decoder, void (*func)(void *obj, Sint32 ch, void *data, Sint32 len), void *obj);
void *ADXRNA_Create(Joint **in, Sint32 channels);
void ADXRNA_Destroy(void *renderer);
void ADXRNA_SetTransSw(void *renderer, Sint32 on);
void ADXRNA_SetPlaySw(void *renderer, Sint32 on);
void ADXRNA_GetTime(void *renderer, Sint32 *count, Sint32 *unit);
void ADXRNA_SetOutPan(void *renderer, Sint32 ch, Sint32 pan);
void ADXRNA_SetOutVol(void *renderer, Sint32 volume);
Sint32 ADXRNA_DiscardData(void *renderer, Sint32 samples);
void ADXRNA_ExecServer(void);
void mwRnaAdjustBuf(void *renderer);
void mwRnaSetDrctLvl(void *renderer, Sint32 level);
Sint32 mwRnaGetDrctLvl(void *renderer);
void mwRnaSetFx(void *renderer, Sint32 ch, Sint32 level);
void mwRnaGetFx(void *renderer, Sint32 *ch, Sint32 *level);
void mwRnaSetFilter(void *renderer, Sint32 cutoff, Sint32 q);
void mwRnaGetFilter(void *renderer, Sint32 *cutoff, Sint32 *q);
void mwRnaSetPitch(void *renderer, Sint32 transpose, Sint32 detune);
void mwRnaGetPitch(void *renderer, Sint32 *transpose, Sint32 *detune);
void ADXT_ExecHndl(Player *player);

void ADXT_Destroy(Player *player);
void ADXT_Stop(Player *player);

Sint32 adxt_time_mode = TIME_SAMPLES;
Sint32 adxt_svrcnt = 0;
Sint32 adxt_svrcnt_sjd = 0;
Sint32 adxt_svrcnt_rna = 0;
Sint32 adxt_svrcnt_adxf = 0;
Sint32 adxt_svrcnt_adxstm = 0;
Sint32 adxt_svrcnt_hndl = 0;
Sint32 adxt_time_unit;
Float32 adxt_diff_av;

Player *ADXT_Create(Sint32 channels, void *work, Sint32 bytes)
{
    Player *player;
    char *data;
    Sint32 size;
    Sint32 i;

    data = (char *)(((Uint32)work + (ALIGNMENT - 1)) & ~(ALIGNMENT - 1));
    size = bytes - (data - (char *)work);
    for (i = 0; i < PLAYERS; i++) {
        if (adxt_obj[i].used == FALSE)
            break;
    }
    if (i == PLAYERS)
        return NULL;
    player = &adxt_obj[i];
    memset(player, 0, sizeof(Player));
    player->max_channels = channels;
    player->in_data = data + OUTPUT_STEP * channels * sizeof(Sint16);
    player->in_bytes = (size - OUTPUT_STEP * channels * sizeof(Sint16) - INPUT_EXTRA) / SECTOR * SECTOR;
    player->in_extra = INPUT_EXTRA;
    player->out_data = (Sint16 *)data;
    player->out_samples = OUTPUT_SAMPLES;
    player->out_step = OUTPUT_STEP;
    player->input = NULL;
    player->file = SJRBF_Create(player->in_data, player->in_bytes, player->in_extra);
    if (player->file == NULL) {
        ADXT_Destroy(player);
        return NULL;
    }
    for (i = 0; i < channels; i++) {
        player->outputs[i] = SJRBF_Create((char *)(player->out_data + player->out_step * i),
                                          player->out_samples * sizeof(Sint16),
                                          (player->out_step - player->out_samples) * sizeof(Sint16));
        if (player->outputs[i] == NULL) {
            ADXT_Destroy(player);
            return NULL;
        }
    }
    if ((player->decoder = ADXSJD_Create(player->file, channels, player->outputs)) == NULL) {
        ADXT_Destroy(player);
        return NULL;
    }
    if ((player->renderer = ADXRNA_Create(player->outputs, channels)) == NULL) {
        ADXT_Destroy(player);
        return NULL;
    }
    if ((player->list = LSC_Create(player->file)) == NULL) {
        ADXT_Destroy(player);
        return NULL;
    }
    player->server_freq = DEFAULT_FREQ;
    player->max_sectors = player->in_bytes / SECTOR;
    player->min_sectors = player->max_sectors * RELOAD_SHARE;
    player->volume = 0;
    for (i = 0; i < channels; i++)
        player->pans[i] = PAN_AUTO;
    player->is_looped = TRUE;
    player->transpose = 0;
    player->write_pos = 0;
    player->mix_offset = 0;
    player->error = 0;
    player->last_samples = 0;
    player->stall_count = 0;
    player->short_count = 0;
    player->recovery = RECOVER_STOP;
    player->is_paused = FALSE;
    player->time_shift = 0;
    player->is_linked = TRUE;
    player->used = TRUE;
    return player;
}

void ADXT_Destroy(Player *player)
{
    Sint32 i;

    if (player == NULL)
        return;
    if (player->used == TRUE)
        ADXT_Stop(player);
    if (player->renderer != NULL)
        ADXRNA_Destroy(player->renderer);
    if (player->decoder != NULL)
        ADXSJD_Destroy(player->decoder);
    if (player->stream != NULL)
        ADXSTM_Close(player->stream);
    ADXCRS_Lock();
    if (player->list != NULL)
        LSC_Destroy(player->list);
    if (player->file != NULL)
        SJ_DESTROY(player->file);
    for (i = 0; i < player->max_channels; i++) {
        if (player->outputs[i] != NULL)
            SJ_DESTROY(player->outputs[i]);
        if (player->amp_inputs[i] != NULL)
            SJ_DESTROY(player->amp_inputs[i]);
        if (player->amp_outputs[i] != NULL)
            SJ_DESTROY(player->amp_outputs[i]);
    }
    if (player->amp != NULL)
        ADXAMP_Destroy(player->amp);
    memset(player, 0, sizeof(Player));
    player->used = FALSE;
    ADXCRS_Unlock();
}

void ADXT_DestroyAll(void)
{
    Player *player;
    Sint32 i;

    for (i = 0; i < PLAYERS; i++) {
        player = &adxt_obj[i];
        if (player->used == TRUE)
            ADXT_Destroy(player);
    }
}

void ADXT_CloseAllHandles(void)
{
    ADXT_DestroyAll();
}

void adxt_start_sj(Player *player, Joint *sj)
{
    Sint32 i;

    for (i = 0; i < player->max_channels; i++)
        SJ_RESET(player->outputs[i]);
    ADXSJD_SetInSj(player->decoder, sj);
    player->input = sj;
    ADXSJD_Start(player->decoder);
    player->status = READING_HEADER;
    player->loops = 0;
    player->is_ready = FALSE;
    player->loop_end_sector = NO_LIMIT;
    player->trap_samples = NO_TRAP;
    player->time_offset = 0;
    player->start_count = adxt_vsync_cnt;
}

void adxt_start_stm(Player *player)
{
    ADXSTM_SetBufSize(player->stream, player->min_sectors * SECTOR, player->max_sectors * SECTOR);
    ADXSTM_SetEos(player->stream, END_SECTORS);
    ADXSTM_Start(player->stream);
    adxt_start_sj(player, player->file);
    player->source = FROM_FILE;
}

void ADXT_StartSj(Player *player, Joint *sj)
{
    Sint32 i;

    ADXT_Stop(player);
    ADXCRS_Lock();
    for (i = 0; i < player->max_channels; i++)
        SJ_RESET(player->outputs[i]);
    ADXSJD_SetInSj(player->decoder, sj);
    player->input = sj;
    ADXSJD_Start(player->decoder);
    player->status = READING_HEADER;
    player->source = FROM_JOINT;
    player->loops = 0;
    player->is_linked = TRUE;
    player->time_offset = 0;
    player->start_count = adxt_vsync_cnt;
    ADXCRS_Unlock();
}

void ADXT_StopWithoutLsc(Player *player)
{
    ADXCRS_Lock();
    ADXRNA_SetTransSw(player->renderer, FALSE);
    ADXRNA_SetPlaySw(player->renderer, FALSE);
    ADXSJD_Stop(player->decoder);
    if (player->stream != NULL) {
        ADXSTM_Stop(player->stream);
        ADXSTM_Close(player->stream);
        if (player->input != NULL)
            SJ_RESET(player->input);
        player->stream = NULL;
    }
    if (player->source == FROM_MEMORY && player->input != NULL)
        SJ_DESTROY(player->input);
    player->input = NULL;
    player->status = STOPPED;
    ADXCRS_Unlock();
}

void ADXT_Stop(Player *player)
{
    if (player->source == FROM_LIST) {
        LSC_Stop(player->list);
        if (player->input != NULL)
            SJ_RESET(player->input);
    }
    ADXT_StopWithoutLsc(player);
}

Sint32 ADXT_GetStat(Player *player)
{
    return player->status;
}

void ADXT_SetTimeMode(Sint32 mode)
{
    if (mode == TIME_NTSC)
        adxt_time_unit = NTSC_UNIT;
    else if (mode == TIME_PAL)
        adxt_time_unit = PAL_UNIT;
    adxt_time_mode = mode;
}

void ADXT_GetTimeSfreq(Player *player, Sint32 *count, Sint32 *unit)
{
    if (player->status == PLAYING || player->status == DECODED) {
        ADXRNA_GetTime(player->renderer, count, unit);
    } else if (player->status == FINISHED) {
        *count = ADXSJD_GetTotalNumSmpl(player->decoder);
        *unit = ADXSJD_GetSfreq(player->decoder);
        *count *= 16 / ADXSJD_GetOutBps(player->decoder);
    } else {
        *count = 0;
        *unit = 1;
    }
    *count += player->time_shift;
}

void ADXT_GetTime(Player *player, Sint32 *count, Sint32 *unit)
{
    Sint32 samples;
    Sint32 freq;

    if (adxt_time_mode == TIME_SAMPLES) {
        ADXT_GetTimeSfreq(player, count, unit);
        return;
    }
    adxt_diff_av = 0.0F;
    if (player->status == PLAYING || player->status == DECODED) {
        if (player->is_paused == FALSE)
            *count = (adxt_vsync_cnt - player->start_count) * FIELD_UNITS + player->time_offset;
        else
            *count = player->time_offset;
        ADXT_GetTimeSfreq(player, &samples, &freq);
        /* The field clock is smooth; the sound clock corrects it when they are too far apart. */
        adxt_diff_av =
            ((Float32)samples / (Float32)freq - (Float32)*count / (Float32)adxt_time_unit) * 1000.0F;
        if (adxt_diff_av > MAX_DRIFT || adxt_diff_av < -MAX_DRIFT) {
            ADXRNA_GetTime(player->renderer, &samples, &freq);
            player->time_offset = (Float32)samples / (Float32)freq * (Float32)adxt_time_unit;
            player->start_count = adxt_vsync_cnt;
        }
    } else if (player->status == FINISHED) {
        samples = ADXSJD_GetTotalNumSmpl(player->decoder);
        freq = ADXSJD_GetSfreq(player->decoder);
        samples *= 16 / ADXSJD_GetOutBps(player->decoder);
        *count = (Float32)samples / (Float32)freq * (Float32)adxt_time_unit;
        *count += player->time_offset + 1;
    } else {
        *count = 0;
    }
    *count += player->time_shift;
    *unit = adxt_time_unit;
}

Sint32 ADXT_GetTimeReal(Player *player)
{
    Sint32 count;
    Sint32 unit;

    ADXT_GetTime(player, &count, &unit);
    return (Float32)count / (Float32)unit * 100.0F;
}

Sint32 ADXT_GetNumSmpl(Player *player)
{
    if (player->status >= PREPARING)
        return ADXSJD_GetTotalNumSmpl(player->decoder);
    return 0;
}

Sint32 ADXT_GetSfreq(Player *player)
{
    if (player->status >= PREPARING)
        return ADXSJD_GetSfreq(player->decoder);
    return 0;
}

Sint32 ADXT_GetNumChan(Player *player)
{
    if (player->status >= PREPARING)
        return ADXSJD_GetNumChan(player->decoder);
    return 0;
}

Sint32 ADXT_GetHdrLen(Player *player)
{
    if (player->status >= PREPARING)
        return ADXSJD_GetHeaderLen(player->decoder);
    return 0;
}

Sint32 ADXT_GetFmtBps(Player *player)
{
    if (player->status >= PREPARING)
        return ADXSJD_GetBps(player->decoder);
    return 0;
}

void ADXT_SetOutPan(Player *player, Sint32 ch, Sint32 pan)
{
    /* Original bug: the store comes before the check, so a bad channel writes past the array. */
    player->pans[ch] = pan;
    if (ch < player->max_channels)
        ADXRNA_SetOutPan(player->renderer, ch, pan);
    else
        ADXERR_CallErrFunc1("E8101208 ADXT_SetOutPan: parameter error");
}

Sint32 ADXT_GetOutPan(Player *player, Sint32 ch)
{
    return player->pans[ch];
}

void ADXT_SetOutVol(Player *player, Sint32 volume)
{
    player->volume = volume;
    ADXRNA_SetOutVol(player->renderer, volume);
}

Sint32 ADXT_GetOutVol(Player *player)
{
    return player->volume;
}

void ADXT_SetSvrFreq(Player *player, Sint32 freq)
{
    player->server_freq = freq;
}

void ADXT_SetReloadTime(Player *player, Float32 seconds, Sint32 channels, Sint32 freq)
{
    Sint32 bytes;
    Sint32 sectors;
    Sint32 max;

    bytes = (Sint32)(freq * seconds) / BLOCK_SAMPLES * channels * BLOCK_BYTES;
    sectors = bytes / SECTOR;
    max = player->max_sectors;
    if (sectors >= max)
        sectors = max;
    player->min_sectors = sectors;
}

void ADXT_SetReloadSct(Player *player, Sint32 sectors)
{
    player->min_sectors = sectors;
}

Sint32 ADXT_GetNumSctIbuf(Player *player)
{
    if (player->input != NULL)
        return SJ_COUNT(player->input, SJ_DATA) / SECTOR;
    return 0;
}

Float32 ADXT_GetIbufRemainTime(Player *player)
{
    Float32 seconds;
    Sint32 bytes;
    Sint32 channels;
    Float32 freq;

    seconds = 0.0F;
    if (ADXT_GetStat(player) >= PREPARING && player->input != NULL) {
        bytes = SJ_COUNT(player->input, SJ_DATA);
        channels = ADXT_GetNumChan(player);
        freq = ADXT_GetSfreq(player);
        seconds = (Float32)(bytes / (channels * BLOCK_BYTES) * BLOCK_SAMPLES) / freq;
    }
    return seconds;
}

Sint32 ADXT_IsIbufSafety(Player *player)
{
    Sint32 bytes;

    if (player->input != NULL) {
        bytes = SJ_COUNT(player->input, SJ_DATA);
        if (bytes >= player->min_sectors * SECTOR)
            return TRUE;
    }
    return FALSE;
}

void ADXT_SetAutoRcvr(Player *player, Sint32 mode)
{
    player->recovery = mode;
}

Sint32 ADXT_IsCompleted(Player *player)
{
    if (player->status == FINISHED)
        return TRUE;
    return FALSE;
}

void ADXT_ExecServer(void)
{
    register Uint32 start;
    register Uint32 decoded;
    Uint32 rendered;
    Uint32 loaded;
    register Uint32 streamed;
    Uint32 end;
    Uint32 now;
    Player *player;
    Sint32 i;

    now = syTmrGetCount();
    start = now;
    ADXSJD_ExecServer();
    decoded = syTmrGetCount();
    adxt_svrcnt_sjd = syTmrDiffCount(start, decoded);
    ADXRNA_ExecServer();
    rendered = syTmrGetCount();
    adxt_svrcnt_rna = syTmrDiffCount(decoded, rendered);
    ADXF_ExecServer();
    loaded = syTmrGetCount();
    adxt_svrcnt_adxf = syTmrDiffCount(rendered, loaded);
    ADXSTM_ExecServer();
    streamed = syTmrGetCount();
    adxt_svrcnt_adxstm = syTmrDiffCount(loaded, streamed);
    for (i = 0; i < PLAYERS; i++) {
        player = &adxt_obj[i];
        if (player->used == TRUE)
            ADXT_ExecHndl(player);
    }
    LSC_ExecServer();
    end = syTmrGetCount();
    adxt_svrcnt_hndl = syTmrDiffCount(streamed, end);
    adxt_svrcnt = syTmrDiffCount(start, end);
}

Sint32 ADXT_GetErrCode(Player *player)
{
    return player->error;
}

void ADXT_ClearErrCode(Player *player)
{
    player->error = 0;
    player->last_samples = 0;
    player->stall_count = 0;
    player->short_count = 0;
}

Sint32 ADXT_GetLpCnt(Player *player)
{
    return player->loops;
}

void ADXT_SetLpFlg(Player *player, Sint32 on)
{
    player->is_looped = on;
}

Joint *ADXT_GetInputSj(Player *player)
{
    return player->input;
}

void ADXT_SetWaitPlayStart(Player *player, Sint32 on)
{
    player->waits_to_play = on;
}

Sint32 ADXT_IsReadyPlayStart(Player *player)
{
    return player->is_ready;
}

void ADXT_Pause(Player *player, Sint32 on)
{
    Sint32 status;
    Sint32 count;
    Sint32 unit;
    Sint32 i;

    status = ADXT_GetStat(player);
    player->is_paused = on;
    if (status == PLAYING || status == DECODED) {
        if (on == TRUE) {
            ADXRNA_SetPlaySw(player->renderer, FALSE);
            /* The sound chip needs time to stop before the buffer is adjusted. */
            for (i = 0; i < PAUSE_WAIT; i++) {
            }
            mwRnaAdjustBuf(player->renderer);
            ADXRNA_GetTime(player->renderer, &count, &unit);
            player->time_offset = (Float32)count / (Float32)unit * (Float32)adxt_time_unit;
        } else {
            ADXRNA_SetPlaySw(player->renderer, TRUE);
            ADXRNA_GetTime(player->renderer, &count, &unit);
            player->time_offset = (Float32)count / (Float32)unit * (Float32)adxt_time_unit;
            player->start_count = adxt_vsync_cnt;
        }
    }
}

void ADXT_SetDrctLvl(Player *player, Sint32 level)
{
    mwRnaSetDrctLvl(player->renderer, level);
}

Sint32 ADXT_GetDrctLvl(Player *player)
{
    return mwRnaGetDrctLvl(player->renderer);
}

void ADXT_SetFx(Player *player, Sint32 ch, Sint32 level)
{
    mwRnaSetFx(player->renderer, ch, level);
}

void ADXT_GetFx(Player *player, Sint32 *ch, Sint32 *level)
{
    mwRnaGetFx(player->renderer, ch, level);
}

void ADXT_SetFilter(Player *player, Sint32 cutoff, Sint32 q)
{
    mwRnaSetFilter(player->renderer, cutoff, q);
}

void ADXT_GetFilter(Player *player, Sint32 *cutoff, Sint32 *q)
{
    mwRnaGetFilter(player->renderer, cutoff, q);
}

void ADXT_SetTranspose(Player *player, Sint32 transpose, Sint32 detune)
{
    mwRnaSetPitch(player->renderer, transpose, detune);
}

void ADXT_GetTranspose(Player *player, Sint32 *transpose, Sint32 *detune)
{
    mwRnaGetPitch(player->renderer, transpose, detune);
}

void ADXT_EntryErrFunc(void (*func)(void *obj, char *text), void *obj)
{
    ADXERR_EntryErrFunc(func, obj);
}

Sint32 ADXT_SetPauseBuf(void)
{
    return PAUSE_BUFFER;
}

Sint32 ADXT_DiscardSmpl(Player *player, Sint32 samples)
{
    Sint32 count;
    Sint32 unit;
    Sint32 discarded;

    if (player->is_paused == FALSE)
        return 0;
    discarded = ADXRNA_DiscardData(player->renderer, samples);
    ADXT_ExecServer();
    ADXRNA_GetTime(player->renderer, &count, &unit);
    player->time_offset = (Float32)count / (Float32)unit * (Float32)adxt_time_unit;
    player->start_count = adxt_vsync_cnt;
    return discarded;
}

void ADXT_SetTimeOfst(Player *player, Sint32 shift)
{
    player->time_shift = shift;
}

void ADXT_SetLnkSw(Player *player, Sint32 on)
{
    player->is_linked = on;
}

Sint32 ADXT_GetLnkSw(Player *player)
{
    return player->is_linked;
}

void ADXT_EntryFltFunc(Player *player, void (*func)(void *obj, Sint32 ch, void *data, Sint32 len), void *obj)
{
    ADXSJD_EntryPcmFunc(player->decoder, func, obj);
}

Sint32 ADXT_IsHeader(char *data, Sint32 len, Sint32 *header_bytes)
{
    Sint16 offset;
    Sint8 code;
    Sint8 bits;
    Sint8 block;
    Sint8 channels;
    Sint32 freq;
    Sint32 total;
    Sint32 samples;
    Uint16 mark;
    Sint32 result;

    if (len < MARK_BYTES)
        return FALSE;
    mark = SWAP16(*(Uint16 *)data);
    if (mark != HEADER_MARK)
        return FALSE;
    result = ADX_DecodeInfo((Sint8 *)data, len, &offset, &code, &bits, &block, &channels, &freq, &total,
                            &samples);
    if (result < 0)
        return FALSE;
    *header_bytes = offset;
    return TRUE;
}

Sint32 ADXT_IsEndcode(char *data, Sint32 len, Sint32 *end_bytes)
{
    Uint16 mark;

    if (len < MARK_BYTES)
        return FALSE;
    mark = SWAP16(*(Uint16 *)data);
    if (mark != END_MARK)
        return FALSE;
    *end_bytes = len;
    return TRUE;
}

/* The free part of the ring buffer can wrap at its end, so the blocks go in as two chunks. */
Sint32 ADXT_InsertSilence(Player *player, Sint32 channels, Sint32 samples)
{
    Joint *sj;
    Chunk chunk;
    Chunk rest;
    Sint32 bytes;
    Sint32 len;
    Sint32 total;
    Sint32 blocks;
    Sint32 block_bytes;

    sj = player->input;
    if (sj == NULL)
        return 0;
    blocks = samples / BLOCK_SAMPLES;
    block_bytes = channels * BLOCK_BYTES;
    bytes = blocks * block_bytes;
    total = 0;
    SJ_GET(sj, SJ_FREE, bytes, &chunk);
    /* The loop runs once. Without it, SHC takes the zeros below from the register of total. */
    do {
        len = chunk.len / block_bytes * block_bytes;
        if (TRUE) {
            break;
        }
    } while (TRUE);
    memset(chunk.data, 0, len);
    SJ_SplitChunk(&chunk, len, &chunk, &rest);
    SJ_PUT(sj, SJ_DATA, &chunk);
    SJ_UNGET(sj, SJ_FREE, &rest);
    bytes = bytes - len;
    total += len;
    SJ_GET(sj, SJ_FREE, bytes, &chunk);
    len = chunk.len / block_bytes * block_bytes;
    memset(chunk.data, 0, len);
    SJ_SplitChunk(&chunk, len, &chunk, &rest);
    SJ_PUT(sj, SJ_DATA, &chunk);
    SJ_UNGET(sj, SJ_FREE, &rest);
    total += len;
    return total / block_bytes * BLOCK_SAMPLES;
}
