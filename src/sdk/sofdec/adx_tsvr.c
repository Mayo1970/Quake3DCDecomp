/* CRI ADXT 5.77: moves each player on, one state at a time, and watches for playback that stops. */
#define NULL ((void *)0)
#define FALSE 0
#define TRUE 1
#define SECTOR 2048
#define CHANNELS 2
#define NO_LIMIT 0x7fffffff
#define NO_TRAP (-1)
#define PAN_AUTO (-128)
#define PAN_LEFT (-15)
#define PAN_CENTER 0
#define PAN_RIGHT 15
#define FORMAT_SPSD 2
#define MIN_OUTPUT 32
#define MIN_INPUT 64
#define STALL_SECONDS 5
#define PREPARE_SECONDS 20

typedef signed char Sint8;
typedef short Sint16;
typedef long Sint32;
typedef unsigned long Uint32;
typedef Sint32 Bool;

enum { SJ_FREE, SJ_DATA };
enum { STOPPED, READING_HEADER, PREPARING, PLAYING, DECODED, FINISHED };
enum { DECODER_STOPPED, DECODER_HEADER, DECODER_RUNS, DECODER_DONE };
enum { FROM_MEMORY = 2 };
enum { STREAM_FAILED = 4 };
enum { RECOVER_NOT, RECOVER_STOP, RECOVER_REPLAY };
enum { NO_ERROR, INPUT_SHORT = -1, OUTPUT_BLOCKED = -2 };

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
    void *file;
    Joint *input;
    Joint *outputs[CHANNELS];
    void *buffers[6];
    Sint32 server_freq;
    Sint32 unused;
    Sint16 volume;
    Sint16 pans[CHANNELS];
    Sint32 max_samples;
    Sint32 loops;
    Sint32 loop_skip;
    Sint32 decoder_args[3];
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
    Sint32 amp_args[5];
    Sint32 loop_end_sector;
    Sint32 trap_samples;
    Sint32 link_args;
    Sint8 is_linked;
    Sint32 time_offset;
    Sint32 start_count;
} Player;

extern Sint32 adxt_vsync_cnt;

void *memset(void *dst, int value, unsigned long size);
Uint32 syTmrGetCount(void);
Uint32 syTmrDiffCount(Uint32 from, Uint32 to);
Uint32 syTmrCountToMicro(Uint32 count);
void ADXERR_CallErrFunc1(const char *text);
void ADXERR_CallErrFunc2(const char *text1, const char *text2);
void ADXERR_ItoA2(Sint32 a, Sint32 b, char *text, Sint32 size);
void ADXCRS_Lock(void);
void ADXCRS_Unlock(void);
void SJ_SplitChunk(Chunk *chunk, Sint32 len, Chunk *first, Chunk *second);
Sint32 ADX_DecodeEnd(char *data, Sint32 len, Sint16 *size);
Sint32 ADX_FindHeader(char *data, Sint32 len, Sint16 *size);
void ADXSTM_Start(void *stream);
void ADXSTM_Stop(void *stream);
Sint32 ADXSTM_GetStat(void *stream);
void ADXSTM_Seek(void *stream, Sint32 sector);
void ADXSTM_SetEos(void *stream, Sint32 sector);
void ADXSTM_EntryEosFunc(void *stream, void (*func)(void *obj), void *obj);
void ADXSJD_Start(void *decoder);
void ADXSJD_Stop(void *decoder);
void ADXSJD_ExecHndl(void *decoder);
Sint32 ADXSJD_GetStat(void *decoder);
Sint32 ADXSJD_GetNumChan(void *decoder);
Sint32 ADXSJD_GetSfreq(void *decoder);
Sint32 ADXSJD_GetOutBps(void *decoder);
Sint32 ADXSJD_GetBlkSmpl(void *decoder);
Sint32 ADXSJD_GetFormat(void *decoder);
Sint32 ADXSJD_GetTotalNumSmpl(void *decoder);
Sint32 ADXSJD_GetDecNumSmpl(void *decoder);
Sint32 ADXSJD_GetNumLoop(void *decoder);
Sint32 ADXSJD_GetLpStartPos(void *decoder);
Sint32 ADXSJD_GetLpStartOfst(void *decoder);
Sint32 ADXSJD_GetLpEndPos(void *decoder);
Sint32 ADXSJD_GetLpEndOfst(void *decoder);
void *ADXSJD_GetSpsdInfo(void *decoder);
void ADXSJD_SetDecPos(void *decoder, Sint32 pos);
void ADXSJD_SetMaxDecSmpl(void *decoder, Sint32 samples);
void ADXSJD_SetTrapNumSmpl(void *decoder, Sint32 samples);
void ADXSJD_SetTrapDtLen(void *decoder, Sint32 bytes);
void ADXSJD_SetTrapCnt(void *decoder, Sint32 samples);
void ADXSJD_EntryTrapFunc(void *decoder, void (*func)(void *obj), void *obj);
Sint32 ADXRNA_GetNumData(void *renderer);
Sint32 ADXRNA_GetNumRoom(void *renderer);
void ADXRNA_SetPlaySw(void *renderer, Sint32 on);
void ADXRNA_SetTransSw(void *renderer, Sint32 on);
void ADXRNA_SetBitPerSmpl(void *renderer, Sint32 bits);
void ADXRNA_SetSfreq(void *renderer, Sint32 freq);
void ADXRNA_SetNumChan(void *renderer, Sint32 channels);
void ADXRNA_SetTotalNumSmpl(void *renderer, Sint32 samples);
void ADXRNA_SetOutVol(void *renderer, Sint32 volume);
void ADXRNA_SetOutPan(void *renderer, Sint32 channel, Sint32 pan);
void ADXRNA_SetStmHdInfo(void *renderer, void *header);
void ADXAMP_SetSfreq(void *amp, Sint32 freq);
void ADXT_Stop(Player *player);
Sint32 ADXT_GetNumChan(Player *player);
void adxt_start_sj(Player *player, Joint *sj);

void adxt_trap_entry(void *obj)
{
    Player *player = obj;
    void *decoder = player->decoder;
    Joint *input = player->input;
    Sint32 start;
    Sint32 offset;
    Sint32 end;
    Chunk chunk;

    start = ADXSJD_GetLpStartPos(decoder);
    offset = ADXSJD_GetLpStartOfst(decoder);
    end = ADXSJD_GetLpEndPos(decoder);
    ADXSJD_GetLpEndOfst(decoder);
    if (player->stream == NULL && !player->is_looped) {
        ADXSJD_SetTrapNumSmpl(player->decoder, NO_TRAP);
        return;
    }
    input->funcs->get_chunk(input, SJ_DATA, player->loop_skip, &chunk);
    if (chunk.len < player->loop_skip) {
        ADXERR_CallErrFunc1("E8101201 adxt_trap_entry: not enough data");
    }
    input->funcs->put_chunk(input, SJ_FREE, &chunk);
    ADXSJD_SetTrapCnt(decoder, 0);
    ADXSJD_SetTrapNumSmpl(decoder, player->trap_samples = end - start);
    ADXSJD_SetTrapDtLen(decoder, offset);
    ADXSJD_SetDecPos(decoder, start);
    if (player->source == FROM_MEMORY) {
        input->funcs->reset(input);
        input->funcs->get_chunk(input, SJ_DATA, offset, &chunk);
        input->funcs->put_chunk(input, SJ_FREE, &chunk);
    }
    player->loops++;
}

void adxt_eos_entry(void *obj)
{
    Player *player = obj;
    void *stream = player->stream;
    void *decoder = player->decoder;
    Sint32 offset;

    offset = ADXSJD_GetLpStartOfst(decoder);
    if (!player->is_looped) {
        ADXSJD_SetTrapNumSmpl(player->decoder, NO_TRAP);
        ADXSTM_SetEos(player->stream, NO_LIMIT);
        return;
    }
    ADXSTM_Seek(stream, offset / SECTOR);
}

#define SET_PAN(player, channel, automatic)                                                   \
    if ((player)->pans[channel] == PAN_AUTO) {                                                \
        ADXRNA_SetOutPan((player)->renderer, channel, automatic);                             \
    } else {                                                                                  \
        ADXRNA_SetOutPan((player)->renderer, channel, (player)->pans[channel]);               \
    }

void adxt_set_outpan(Player *player)
{
    Sint32 channels = ADXSJD_GetNumChan(player->decoder);

    if (channels == 1) {
        SET_PAN(player, 0, PAN_CENTER);
    } else {
        SET_PAN(player, 0, PAN_LEFT);
        SET_PAN(player, 1, PAN_RIGHT);
    }
}

/* At the end of one sound, looks for the header of the next one in the same input. */
void adxt_nlp_trap_entry(void *obj)
{
    Player *player = obj;
    void *decoder = player->decoder;
    Joint *input = player->input;
    Sint16 pos1;
    Sint16 pos2;
    Sint16 size1;
    Sint16 size2;
    Sint32 result1;
    Sint32 result2;
    Chunk chunk1;
    Chunk rest1;
    Chunk chunk2;
    Chunk rest2;

    if (!player->is_linked) {
        return;
    }
    input->funcs->get_chunk(input, SJ_DATA, NO_LIMIT, &chunk1);
    input->funcs->get_chunk(input, SJ_DATA, NO_LIMIT, &chunk2);
    pos1 = pos2 = 0;
    if (ADX_DecodeEnd(chunk1.data + pos1, chunk1.len - pos1, &size1) != 0) {
        player->is_linked = FALSE;
        input->funcs->unget_chunk(input, SJ_DATA, &chunk2);
        input->funcs->unget_chunk(input, SJ_DATA, &chunk1);
        return;
    }
    pos1 += size1;
    result1 = ADX_FindHeader(chunk1.data + pos1, chunk1.len - pos1, &size1);
    if (result1 == 0) {
        result2 = -1;
    } else {
        result2 = ADX_FindHeader(chunk2.data, chunk2.len, &size2);
    }
    pos1 += size1;
    pos2 += size2;
    if (result1 != 0 && result2 != 0) {
        input->funcs->unget_chunk(input, SJ_DATA, &chunk2);
        input->funcs->unget_chunk(input, SJ_DATA, &chunk1);
        player->is_linked = FALSE;
        return;
    } else if (result1 == 0) {
        input->funcs->unget_chunk(input, SJ_DATA, &chunk2);
        SJ_SplitChunk(&chunk1, pos1, &chunk1, &rest1);
        input->funcs->put_chunk(input, SJ_FREE, &chunk1);
        input->funcs->unget_chunk(input, SJ_DATA, &rest1);
    } else {
        input->funcs->put_chunk(input, SJ_FREE, &chunk1);
        SJ_SplitChunk(&chunk2, pos2, &chunk2, &rest2);
        input->funcs->put_chunk(input, SJ_FREE, &chunk2);
        input->funcs->unget_chunk(input, SJ_DATA, &rest2);
    }
    ADXSJD_Stop(decoder);
    ADXSJD_Start(decoder);
    ADXSJD_ExecHndl(decoder);
    if (ADXSJD_GetStat(decoder) != DECODER_RUNS) {
        player->is_linked = FALSE;
        return;
    }
    ADXSJD_SetMaxDecSmpl(decoder, player->max_samples);
    ADXSJD_SetTrapNumSmpl(decoder, ADXSJD_GetTotalNumSmpl(decoder));
    ADXSJD_SetTrapDtLen(decoder, 0);
    ADXSJD_SetTrapCnt(decoder, 0);
}

/* When the decoder has the header, sets the limits, the loop trap and the renderer. */
void adxt_stat_decinfo(Player *player)
{
    void *decoder = player->decoder;
    Sint32 sector = SECTOR;
    Sint32 status;
    Sint32 freq;
    Sint32 loops;
    Sint32 block;
    Sint32 end_offset;
    Sint32 channels;
    Sint32 total;
    Sint32 bits;
    Sint32 end;
    Sint32 end_sector;
    char text[32];

    status = ADXSJD_GetStat(decoder);
    if (status != DECODER_RUNS) {
        return;
    }
    channels = ADXSJD_GetNumChan(decoder);
    if (channels > player->max_channels) {
        ADXERR_ItoA2(channels, player->max_channels, text, 16);
        ADXERR_CallErrFunc2("E9081001 adxt_stat_decinfo: can't play this number of channels", text);
        ADXT_Stop(player);
        return;
    }
    freq = ADXSJD_GetSfreq(decoder);
    loops = ADXSJD_GetNumLoop(decoder);
    if (loops > 0) {
        player->max_samples = freq / player->server_freq * 3;
    } else {
        player->max_samples = freq / player->server_freq * 3 / 2;
    }
    block = ADXSJD_GetBlkSmpl(decoder) * 2;
    player->max_samples = (player->max_samples + block) / block * block;
    ADXSJD_SetMaxDecSmpl(decoder, player->max_samples);
    if (loops > 0) {
        if (player->source == FROM_MEMORY) {
            player->loop_skip = 0;
        } else {
            end_offset = ADXSJD_GetLpEndOfst(decoder);
            player->loop_skip = sector - end_offset % sector;
            player->loop_skip %= sector;
            player->loop_end_sector = end_sector = (end_offset + sector - 1) / sector;
            ADXSTM_SetEos(player->stream, end_sector);
            ADXSTM_EntryEosFunc(player->stream, adxt_eos_entry, player);
        }
        end = ADXSJD_GetLpEndPos(decoder);
        player->trap_samples = end;
        ADXSJD_SetTrapNumSmpl(decoder, end);
        ADXSJD_SetTrapDtLen(decoder, 0);
        ADXSJD_SetTrapCnt(decoder, 0);
        ADXSJD_EntryTrapFunc(decoder, adxt_trap_entry, player);
    } else {
        if (player->stream != NULL) {
            ADXSTM_SetEos(player->stream, NO_LIMIT);
        }
        ADXSJD_SetTrapNumSmpl(decoder, ADXSJD_GetTotalNumSmpl(decoder));
        ADXSJD_SetTrapDtLen(decoder, 0);
        ADXSJD_SetTrapCnt(decoder, 0);
        ADXSJD_EntryTrapFunc(decoder, adxt_nlp_trap_entry, player);
    }
    freq = ADXSJD_GetSfreq(decoder);
    channels = ADXSJD_GetNumChan(decoder);
    total = ADXSJD_GetTotalNumSmpl(decoder);
    bits = ADXSJD_GetOutBps(decoder);
    ADXRNA_SetBitPerSmpl(player->renderer, bits);
    ADXRNA_SetSfreq(player->renderer, freq);
    ADXRNA_SetNumChan(player->renderer, channels);
    ADXRNA_SetTotalNumSmpl(player->renderer, total);
    ADXRNA_SetOutVol(player->renderer, player->volume);
    adxt_set_outpan(player);
    if (player->amp != NULL) {
        ADXAMP_SetSfreq(player->amp, freq);
    }
    if (ADXSJD_GetFormat(decoder) == FORMAT_SPSD) {
        ADXRNA_SetStmHdInfo(player->renderer, ADXSJD_GetSpsdInfo(decoder));
    }
    ADXRNA_SetTransSw(player->renderer, TRUE);
    player->status = PREPARING;
}

/* Starts the output when enough samples are ready. A sound shorter than that gets silence after it. */
void adxt_stat_prep(Player *player)
{
    void *decoder = player->decoder;
    void *renderer = player->renderer;
    Sint32 samples;
    Sint32 room;
    Sint32 channels;
    Sint32 bytes;
    Sint32 i;
    Joint *output;
    Chunk chunk;

    samples = ADXRNA_GetNumData(renderer);
    room = ADXRNA_GetNumRoom(renderer);
    if (samples >= player->max_samples || room <= ADXSJD_GetBlkSmpl(decoder) ||
        ADXSJD_GetStat(player->decoder) == DECODER_DONE) {
        if (player->waits_to_play == 0) {
            if (player->is_paused == 0) {
                ADXRNA_SetPlaySw(renderer, TRUE);
                player->time_offset = 0;
                player->start_count = adxt_vsync_cnt;
            }
            player->status = PLAYING;
        }
        player->is_ready = TRUE;
    }
    if (ADXSJD_GetStat(player->decoder) == DECODER_DONE) {
        channels = ADXT_GetNumChan(player);
        bytes = player->max_samples * channels * sizeof(Sint16);
        for (i = 0; i < channels; i++) {
            output = player->outputs[i];
            output->funcs->get_chunk(output, SJ_FREE, bytes, &chunk);
            memset(chunk.data, 0, chunk.len);
            output->funcs->put_chunk(output, SJ_DATA, &chunk);
        }
    }
}

void adxt_stat_playing(Player *player)
{
    Sint32 i;
    Sint32 channels;

    if (ADXSJD_GetStat(player->decoder) == DECODER_DONE) {
        channels = ADXSJD_GetNumChan(player->decoder);
        for (i = 0; i < channels; i++) {
            if (player->outputs[i]->funcs->count(player->outputs[i], SJ_DATA) >= MIN_OUTPUT) {
                break;
            }
        }
        if (i == channels) {
            ADXRNA_SetTransSw(player->renderer, FALSE);
            player->status = DECODED;
        }
    }
}

void adxt_stat_decend(Player *player)
{
    if (ADXRNA_GetNumData(player->renderer) <= 0) {
        ADXRNA_SetPlaySw(player->renderer, FALSE);
        player->status = FINISHED;
    }
}

void adxt_stat_playend(Player *player)
{
    (void)player;
}

void adxt_RcvrReplay(Player *player)
{
    Sint32 i;

    ADXCRS_Lock();
    ADXRNA_SetTransSw(player->renderer, FALSE);
    ADXRNA_SetPlaySw(player->renderer, FALSE);
    ADXSJD_Stop(player->decoder);
    if (player->stream != NULL) {
        ADXSTM_Stop(player->stream);
        player->input->funcs->reset(player->input);
    }
    for (i = 0; i < player->max_channels; i++) {
        player->outputs[i]->funcs->reset(player->outputs[i]);
    }
    if (player->stream != NULL) {
        ADXSTM_Seek(player->stream, 0);
        ADXSTM_Start(player->stream);
    }
    adxt_start_sj(player, player->input);
    ADXCRS_Unlock();
}

/* Counts the server calls without new samples or without input, and recovers after some seconds. */
void ADXT_ExecErrChk(Player *player)
{
    static Uint32 last_count = 0;
    Sint32 status = player->status;
    register Uint32 count;
    Sint32 elapsed;
    Sint32 samples;
    Sint32 bytes;
    Sint32 recovery;

    count = syTmrGetCount();
    elapsed = syTmrCountToMicro(syTmrDiffCount(last_count, count));
    if (elapsed < 1000000 / player->server_freq * 8 / 10) {
        return;
    }
    last_count = count;
    if (status == PLAYING && player->is_paused == 0 && ADXSJD_GetStat(player->decoder) != DECODER_DONE) {
        samples = ADXSJD_GetDecNumSmpl(player->decoder);
        if (player->last_samples == samples) {
            player->stall_count++;
            if (player->stall_count > player->server_freq * STALL_SECONDS) {
                player->error = OUTPUT_BLOCKED;
            }
        } else {
            player->stall_count = 0;
        }
        player->last_samples = samples;
        if (player->error != NO_ERROR) {
            recovery = player->recovery;
            if (recovery == RECOVER_STOP) {
                ADXT_Stop(player);
            } else if (recovery == RECOVER_REPLAY) {
                ADXT_Stop(player);
            }
            if (player->recovery) {
                player->error = NO_ERROR;
                player->stall_count = 0;
            }
        }
    } else {
        player->stall_count = 0;
    }
    if (status >= READING_HEADER && status <= PLAYING && player->is_paused == 0 &&
        ADXSJD_GetStat(player->decoder) != DECODER_DONE) {
        if (player->input != NULL) {
            bytes = player->input->funcs->count(player->input, SJ_DATA);
        } else {
            bytes = 0;
        }
        if (bytes < MIN_INPUT) {
            player->short_count++;
            if (status == PLAYING) {
                if (player->short_count > player->server_freq * STALL_SECONDS) {
                    player->error = INPUT_SHORT;
                }
            } else if (player->short_count > player->server_freq * PREPARE_SECONDS) {
                player->error = INPUT_SHORT;
            }
            if (player->error != NO_ERROR) {
                if (player->recovery == RECOVER_STOP) {
                    ADXT_Stop(player);
                } else if (player->recovery == RECOVER_REPLAY) {
                    adxt_RcvrReplay(player);
                }
                if (player->recovery) {
                    player->error = NO_ERROR;
                    player->short_count = 0;
                }
            }
        } else {
            player->short_count = 0;
        }
    } else {
        player->short_count = 0;
    }
    if (player->stream != NULL) {
        if (ADXSTM_GetStat(player->stream) == STREAM_FAILED) {
            if (player->recovery == RECOVER_STOP) {
                ADXT_Stop(player);
            } else if (player->recovery == RECOVER_REPLAY) {
                adxt_RcvrReplay(player);
            }
            if (player->recovery) {
                player->error = NO_ERROR;
                player->short_count = 0;
            }
        }
    }
}

void ADXT_ExecHndl(Player *player)
{
    if (player->status == PLAYING) {
        adxt_stat_playing(player);
    } else if (player->status == READING_HEADER) {
        adxt_stat_decinfo(player);
    } else if (player->status == PREPARING) {
        adxt_stat_prep(player);
    } else if (player->status == DECODED) {
        adxt_stat_decend(player);
    } else if (player->status == FINISHED) {
        adxt_stat_playend(player);
    }
    ADXT_ExecErrChk(player);
}
