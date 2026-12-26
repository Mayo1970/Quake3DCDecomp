/* ADX: decodes a sound from an input joint into one output joint for each channel. */
#define NULL 0
#define FALSE 0
#define TRUE 1
#define PLAYERS 8
#define CHANNELS 2
#define MAX_HEADER 0x1000
#define MIN_HEADER 16
#define SPSD_HEADER_SIZE 64
#define MAX_OUTPUT 0x4000
#define NO_LIMIT 0x7fffffff
#define NO_TRAP (-1)
#define NO_TRAP_LEFT 0x1fffffff
#define END_MARK 0x8001
#define SAMPLE_SIZE sizeof(Sint16)
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#define SWAP_16(x) ((((x) >> 8) & 0xff) | (((x) << 8) & 0xff00))

typedef signed char Sint8;
typedef unsigned char Uint8;
typedef short Sint16;
typedef unsigned short Uint16;
typedef long Sint32;
typedef unsigned long Uint32;
typedef float Float;
typedef Sint32 Bool;

enum { SJ_FREE, SJ_DATA };
enum { STOPPED, READING_HEADER, DECODING, FINISHED };
enum { DECODER_STOPPED, DECODER_DONE = 3 };
enum { FORMAT_ADX, FORMAT_WAV, FORMAT_SPSD, FORMAT_AIFF, FORMAT_AU };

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
    Sint8 max_channels;
    Sint8 end_when_empty;
    void *decoder;
    Joint *input;
    Joint *outputs[CHANNELS];
    Chunk in_chunk;
    Chunk out_chunks[CHANNELS];
    Sint32 samples;
    Sint32 bytes;
    Sint32 pos;
    Sint32 max_samples;
    Sint32 trap_at;
    Sint32 trap_samples;
    Sint32 trap_bytes;
    void (*trap_func)(void *obj);
    void *trap_obj;
    void (*pcm_func)(void *obj, Sint32 channel, char *data, Sint32 size);
    void *pcm_obj;
    char spsd_header[SPSD_HEADER_SIZE];
    Sint32 header_size;
} Player;

typedef Sint16 *(*GetRoomFunc)(void *obj, Sint32 *pos, Sint32 *room, Sint32 *left);

void *memset(void *dst, int value, unsigned long size);
void *memcpy(void *dst, const void *src, unsigned long size);
void ADXCRS_Lock(void);
void ADXCRS_Unlock(void);
void SJ_SplitChunk(const Chunk *chunk, Sint32 size, Chunk *head, Chunk *rest);
char *SJRBF_GetBufPtr(Joint *sj);
Sint32 SJRBF_GetBufSize(Joint *sj);
Sint32 SJRBF_GetXtrSize(Joint *sj);
void ADXB_Init(void);
void *ADXB_Create(Sint32 max_channels, Sint16 *ring, Sint32 size, Sint32 distance);
void ADXB_Destroy(void *decoder);
Sint32 ADXB_DecodeHeader(void *decoder, Sint8 *header, Sint32 size);
void ADXB_EntryGetWrFunc(void *decoder, GetRoomFunc func, void *obj);
Sint16 *ADXB_GetPcmBuf(void *decoder);
Sint32 ADXB_GetFormat(void *decoder);
Sint32 ADXB_GetSfreq(void *decoder);
Sint32 ADXB_GetNumChan(void *decoder);
Sint32 ADXB_GetOutBps(void *decoder);
Sint32 ADXB_GetBlkSmpl(void *decoder);
Sint32 ADXB_GetBlkLen(void *decoder);
Sint32 ADXB_GetTotalNumSmpl(void *decoder);
Sint32 ADXB_GetCof(void *decoder);
Sint32 ADXB_GetNumLoop(void *decoder);
Sint32 ADXB_GetLpInsNsmpl(void *decoder);
Sint32 ADXB_GetLpStartPos(void *decoder);
Sint32 ADXB_GetLpStartOfst(void *decoder);
Sint32 ADXB_GetLpEndPos(void *decoder);
Sint32 ADXB_GetLpEndOfst(void *decoder);
Sint32 ADXB_GetFmtBps(void *decoder);
Sint32 ADXB_GetStat(void *decoder);
void ADXB_EntryData(void *decoder, Sint8 *data, Sint32 size);
void ADXB_Start(void *decoder);
void ADXB_Stop(void *decoder);
void ADXB_Reset(void *decoder);
Sint32 ADXB_GetDecDtLen(void *decoder);
Sint32 ADXB_GetDecNumSmpl(void *decoder);
void ADXB_ExecHndl(void *decoder);
Sint16 *adxsjd_get_wr(void *obj, Sint32 *pos, Sint32 *room, Sint32 *left);
Sint32 ADXSJD_GetBlkSmpl(Player *player);
Sint32 ADXSJD_GetTotalNumSmpl(Player *player);

Player adxsjd_obj[PLAYERS];

void ADXSJD_Init(void)
{
    ADXB_Init();
    memset(adxsjd_obj, 0, sizeof(adxsjd_obj));
}

void ADXSJD_Finish(void)
{
    memset(adxsjd_obj, 0, sizeof(adxsjd_obj));
}

void adxsjd_clear(Player *player)
{
    player->header_size = 0;
    player->samples = 0;
    player->bytes = 0;
    player->pos = 0;
    player->max_samples = NO_LIMIT;
    player->trap_at = NO_TRAP;
    player->trap_samples = 0;
    player->trap_bytes = 0;
    player->end_when_empty = FALSE;
}

/* The outputs must be ring joints whose buffers are one after the other. */
Player *ADXSJD_Create(Joint *input, Sint32 max_channels, Joint **outputs)
{
    Player *player;
    Joint *first;
    Sint32 i;
    Sint16 *ring;
    Sint32 size;
    Sint32 distance;

    first = outputs[0];
    for (i = 0; i < PLAYERS; i++) {
        if (adxsjd_obj[i].used == FALSE) {
            break;
        }
    }
    if (i == PLAYERS) {
        return NULL;
    }
    player = &adxsjd_obj[i];
    ring = (Sint16 *)SJRBF_GetBufPtr(first);
    size = SJRBF_GetBufSize(first) / SAMPLE_SIZE;
    distance = size + (SJRBF_GetXtrSize(first) / SAMPLE_SIZE);
    player->decoder = ADXB_Create(max_channels, ring, size, distance);
    ADXB_EntryGetWrFunc(player->decoder, adxsjd_get_wr, player);
    if (player->decoder == NULL) {
        return NULL;
    }
    player->input = input;
    player->max_channels = max_channels;
    for (i = 0; i < max_channels; i++) {
        player->outputs[i] = outputs[i];
    }
    player->status = STOPPED;
    adxsjd_clear(player);
    player->trap_func = NULL;
    player->trap_obj = NULL;
    player->pcm_func = NULL;
    player->pcm_obj = NULL;
    player->used = TRUE;
    return player;
}

void ADXSJD_Destroy(Player *player)
{
    if (player != NULL) {
        if (player->decoder != NULL) {
            ADXB_Destroy(player->decoder);
        }
        ADXCRS_Lock();
        memset(player, 0, sizeof(*player));
        ADXCRS_Unlock();
    }
}

Sint32 ADXSJD_GetStat(Player *player)
{
    return player->status;
}

void ADXSJD_SetInSj(Player *player, Joint *input)
{
    player->input = input;
}

void ADXSJD_SetOutSj(Player *player, Sint32 channel, Joint *output)
{
    player->outputs[channel] = output;
}

void ADXSJD_SetMaxDecSmpl(Player *player, Sint32 samples)
{
    player->max_samples = samples;
}

void ADXSJD_Start(Player *player)
{
    adxsjd_clear(player);
    player->status = READING_HEADER;
}

void ADXSJD_Stop(Player *player)
{
    ADXB_Stop(player->decoder);
    player->status = STOPPED;
}

void adxsjd_decode_prep(Player *player)
{
    void *decoder;
    Joint *sj;
    Chunk chunk;
    Chunk rest;
    Sint32 size;

    decoder = player->decoder;
    sj = player->input;
    sj->funcs->get_chunk(sj, SJ_DATA, MAX_HEADER, &chunk);
    if (chunk.len < MIN_HEADER) {
        sj->funcs->unget_chunk(sj, SJ_DATA, &chunk);
        return;
    }
    size = ADXB_DecodeHeader(decoder, (Sint8 *)chunk.data, chunk.len);
    if (size == 0 || size > chunk.len) {
        sj->funcs->unget_chunk(sj, SJ_DATA, &chunk);
        return;
    }
    player->header_size = size;
    if (ADXB_GetFormat(decoder) == FORMAT_AU) {
        player->end_when_empty = TRUE;
    }
    if (ADXB_GetFormat(decoder) == FORMAT_SPSD) {
        memcpy(player->spsd_header, chunk.data, MIN(chunk.len, SPSD_HEADER_SIZE));
    }
    SJ_SplitChunk(&chunk, size, &chunk, &rest);
    sj->funcs->put_chunk(sj, SJ_FREE, &chunk);
    sj->funcs->unget_chunk(sj, SJ_DATA, &rest);
    player->status = DECODING;
}

/* The decoder calls this before each step. It takes the free space of all the outputs. */
Sint16 *adxsjd_get_wr(void *obj, Sint32 *pos, Sint32 *room, Sint32 *left)
{
    Player *player = obj;
    Joint *first;
    char *ring;
    Sint32 i;
    Sint32 samples;

    first = player->outputs[0];
    for (i = 0; i < ADXB_GetNumChan(player->decoder); i++) {
        player->outputs[i]->funcs->get_chunk(player->outputs[i], SJ_FREE, MAX_OUTPUT, &player->out_chunks[i]);
    }
    ring = SJRBF_GetBufPtr(first);
    *pos = (Uint32)(player->out_chunks[0].data - ring) / SAMPLE_SIZE;
    samples = player->out_chunks[0].len / SAMPLE_SIZE;
    *room = MIN(samples, player->max_samples);
    if (player->trap_at >= 0) {
        *left = player->trap_at - player->trap_samples;
    } else {
        *left = NO_TRAP_LEFT;
    }
    return ADXB_GetPcmBuf(player->decoder);
}

void adxsjd_decexec_start(Player *player)
{
    void *decoder;
    Joint *sj;
    Sint32 block_samples;
    Sint32 room;
    Uint16 mark;

    decoder = player->decoder;
    sj = player->input;
    if (player->end_when_empty == TRUE && sj->funcs->count(sj, SJ_DATA) == 0) {
        player->status = FINISHED;
        return;
    }
    sj->funcs->get_chunk(sj, SJ_DATA, NO_LIMIT, &player->in_chunk);
    if (ADXB_GetFormat(decoder) == FORMAT_ADX) {
        if (player->in_chunk.len >= 2) {
            mark = SWAP_16(*(Sint16 *)player->in_chunk.data);
            if (mark == END_MARK) {
                player->status = FINISHED;
                sj->funcs->unget_chunk(sj, SJ_DATA, &player->in_chunk);
                return;
            }
        }
    }
    if (player->pos >= ADXSJD_GetTotalNumSmpl(player)) {
        player->status = FINISHED;
        sj->funcs->unget_chunk(sj, SJ_DATA, &player->in_chunk);
        return;
    }
    block_samples = ADXSJD_GetBlkSmpl(player);
    room = player->outputs[0]->funcs->count(player->outputs[0], SJ_FREE) / SAMPLE_SIZE;
    if (room < block_samples) {
        sj->funcs->unget_chunk(sj, SJ_DATA, &player->in_chunk);
        return;
    }
    ADXB_EntryData(decoder, (Sint8 *)player->in_chunk.data, player->in_chunk.len);
    ADXB_Start(decoder);
}

void adxsjd_decexec_end(Player *player)
{
    void *decoder;
    Joint *sj;
    Chunk chunk;
    Chunk rest;
    Sint32 total;
    Sint32 bytes;
    Sint32 decoded;
    Sint32 samples;
    Sint32 i;

    decoder = player->decoder;
    sj = player->input;
    total = ADXB_GetTotalNumSmpl(decoder);
    bytes = ADXB_GetDecDtLen(decoder);
    decoded = ADXB_GetDecNumSmpl(decoder);
    samples = MIN(decoded, total - player->pos);
    SJ_SplitChunk(&player->in_chunk, bytes, &chunk, &rest);
    sj->funcs->put_chunk(sj, SJ_FREE, &chunk);
    sj->funcs->unget_chunk(sj, SJ_DATA, &rest);
    for (i = 0; i < ADXB_GetNumChan(player->decoder); i++) {
        SJ_SplitChunk(&player->out_chunks[i], samples * SAMPLE_SIZE, &chunk, &rest);
        if (player->pcm_func != NULL) {
            player->pcm_func(player->pcm_obj, i, chunk.data, chunk.len);
        }
        player->outputs[i]->funcs->put_chunk(player->outputs[i], SJ_DATA, &chunk);
        player->outputs[i]->funcs->unget_chunk(player->outputs[i], SJ_FREE, &rest);
    }
    player->samples += samples;
    player->bytes += bytes;
    player->pos += samples;
    player->trap_samples += samples;
    player->trap_bytes += bytes;
    if (player->trap_at >= 0) {
        if (player->trap_samples >= player->trap_at && player->trap_func != NULL) {
            player->trap_func(player->trap_obj);
        }
    }
    ADXB_Reset(decoder);
}

void adxsjd_decode_exec(Player *player)
{
    void *decoder;

    decoder = player->decoder;
    if (ADXB_GetStat(decoder) == DECODER_STOPPED) {
        adxsjd_decexec_start(player);
    }
    ADXB_ExecHndl(decoder);
    if (ADXB_GetStat(decoder) == DECODER_DONE) {
        adxsjd_decexec_end(player);
    }
}

void ADXSJD_ExecHndl(Player *player)
{
    if (player->status == DECODING) {
        adxsjd_decode_exec(player);
    } else if (player->status == READING_HEADER) {
        adxsjd_decode_prep(player);
    }
}

void ADXSJD_ExecServer(void)
{
    Player *player;
    Sint32 i;

    for (i = 0; i < PLAYERS; i++) {
        player = &adxsjd_obj[i];
        if (player->used == TRUE) {
            ADXSJD_ExecHndl(player);
        }
    }
}

Sint32 ADXSJD_GetDecDtLen(Player *player)
{
    return player->bytes;
}

Sint32 ADXSJD_GetDecNumSmpl(Player *player)
{
    return player->samples;
}

void ADXSJD_SetDecPos(Player *player, Sint32 pos)
{
    player->pos = pos;
}

Sint32 ADXSJD_GetDecPos(Player *player)
{
    return player->pos;
}

void ADXSJD_EntryPcmFunc(Player *player, void (*func)(void *obj, Sint32 channel, char *data, Sint32 size), void *obj)
{
    player->pcm_func = func;
    player->pcm_obj = obj;
}

void ADXSJD_EntryTrapFunc(Player *player, void (*func)(void *obj), void *obj)
{
    player->trap_func = func;
    player->trap_obj = obj;
}

void ADXSJD_SetTrapNumSmpl(Player *player, Sint32 samples)
{
    player->trap_at = samples;
}

Sint32 ADXSJD_GetTrapNumSmpl(Player *player)
{
    return player->trap_at;
}

void ADXSJD_SetTrapCnt(Player *player, Sint32 samples)
{
    player->trap_samples = samples;
}

Sint32 ADXSJD_GetTrapCnt(Player *player)
{
    return player->trap_samples;
}

void ADXSJD_SetTrapDtLen(Player *player, Sint32 bytes)
{
    player->trap_bytes = bytes;
}

Sint32 ADXSJD_GetTrapDtLen(Player *player)
{
    return player->trap_bytes;
}

Sint32 ADXSJD_GetFormat(Player *player)
{
    return ADXB_GetFormat(player->decoder);
}

Sint32 ADXSJD_GetSfreq(Player *player)
{
    return ADXB_GetSfreq(player->decoder);
}

Sint32 ADXSJD_GetNumChan(Player *player)
{
    return ADXB_GetNumChan(player->decoder);
}

Sint32 ADXSJD_GetOutBps(Player *player)
{
    return ADXB_GetOutBps(player->decoder);
}

Sint32 ADXSJD_GetBlkSmpl(Player *player)
{
    return ADXB_GetBlkSmpl(player->decoder);
}

Sint32 ADXSJD_GetBlkLen(Player *player)
{
    return ADXB_GetBlkLen(player->decoder);
}

Sint32 ADXSJD_GetTotalNumSmpl(Player *player)
{
    return ADXB_GetTotalNumSmpl(player->decoder);
}

Sint32 ADXSJD_GetCof(Player *player)
{
    return ADXB_GetCof(player->decoder);
}

Sint32 ADXSJD_GetNumLoop(Player *player)
{
    return ADXB_GetNumLoop(player->decoder);
}

Sint32 ADXSJD_GetLpInsNsmpl(Player *player)
{
    return ADXB_GetLpInsNsmpl(player->decoder);
}

Sint32 ADXSJD_GetLpStartPos(Player *player)
{
    return ADXB_GetLpStartPos(player->decoder);
}

Sint32 ADXSJD_GetLpStartOfst(Player *player)
{
    return ADXB_GetLpStartOfst(player->decoder);
}

Sint32 ADXSJD_GetLpEndPos(Player *player)
{
    return ADXB_GetLpEndPos(player->decoder);
}

Sint32 ADXSJD_GetLpEndOfst(Player *player)
{
    return ADXB_GetLpEndOfst(player->decoder);
}

Sint32 ADXSJD_GetHeaderLen(Player *player)
{
    return player->header_size;
}

Sint32 ADXSJD_GetBps(Player *player)
{
    return ADXB_GetFmtBps(player->decoder);
}

char *ADXSJD_GetSpsdInfo(Player *player)
{
    return player->spsd_header;
}
