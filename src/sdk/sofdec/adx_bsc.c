/* ADX: the basic decoder. It decodes ADX, WAV, SPSD, AIFF and AU data into a ring of samples. */
#define NULL 0
#define FALSE 0
#define TRUE 1
#define DECODERS 8
#define ADX_MARK 0x8000

typedef signed char Sint8;
typedef unsigned char Uint8;
typedef short Sint16;
typedef unsigned short Uint16;
typedef long Sint32;
typedef unsigned long Uint32;
typedef float Float;
typedef Sint32 Bool;

enum { STOPPED, READY, RUNNING, DONE };
enum { FORMAT_ADX, FORMAT_WAV, FORMAT_SPSD, FORMAT_AIFF, FORMAT_AU };
enum { SAMPLE_16_BIT, SAMPLE_8_BIT, SAMPLE_4_BIT, SAMPLE_ULAW = 2 };

typedef Sint16 *(*GetRoomFunc)(void *obj, Sint32 *pos, Sint32 *room, Sint32 *left);
typedef void (*AddDataFunc)(void *obj, Sint32 bytes, Sint32 samples);

/* The input and output of one decoding step. The rings of the two channels are ring_distance samples apart. */
typedef struct {
    Sint8 *data;
    Sint32 blocks;
    Sint32 channels;
    Sint32 block_size;
    Sint32 block_samples;
    Sint16 *ring;
    Sint32 ring_size;
    Sint32 ring_distance;
    Sint32 pos;
    Sint32 room;
    Sint32 left;
    Sint16 coefs[2];
    Sint16 *history;
    Sint32 reserved;
} Step;

typedef struct {
    Sint16 used;
    Sint16 started;
    Sint32 status;
    void *expander;
    Sint8 encoding;
    Sint8 bits;
    Sint8 channels;
    Sint8 block_size;
    Sint32 block_samples;
    Sint32 rate;
    Sint32 total;
    Sint16 cutoff;
    Sint16 reserved;
    Sint32 lead_in;
    Sint16 loops;
    Sint16 loop_type;
    Sint32 loop_start;
    Sint32 loop_start_offset;
    Sint32 loop_end;
    Sint32 loop_end_offset;
    Sint32 max_channels;
    Sint16 *ring;
    Sint32 ring_size;
    Sint32 ring_distance;
    Sint16 coef0;
    Sint16 coef1;
    Sint16 history[2];
    Step step;
    GetRoomFunc get_room;
    void *get_room_obj;
    AddDataFunc add_data;
    void *add_data_obj;
    Sint32 decoded;
    Sint32 pos;
    Sint32 step_samples;
    Sint32 step_bytes;
    Sint16 format;
    Sint16 sample_type;
} Decoder;

static Decoder decoders[DECODERS];

void *memset(void *dst, int value, unsigned long size);
void ADXPD_Init(void);
void *ADXPD_Create(void);
void ADXPD_SetCoef(void *expander, Sint32 rate, Sint32 cutoff);
void ADXPD_Destroy(void *expander);
Sint32 ADXPD_GetStat(void *expander);
Sint32 ADXPD_EntryMono(void *expander, Sint8 *data, Sint32 blocks, Sint16 *out);
Sint32 ADXPD_EntrySte(void *expander, Sint8 *data, Sint32 blocks, Sint16 *left, Sint16 *right);
void ADXPD_Start(void *expander);
void ADXPD_Stop(void *expander);
void ADXPD_Reset(void *expander);
Sint32 ADXPD_GetNumBlk(void *expander);
void ADXPD_ExecHndl(void *expander);
Sint32 ADX_DecodeInfo(const Sint8 *header, Sint32 size, Sint16 *offset, Sint8 *encoding, Sint8 *bits,
                      Sint8 *block_size, Sint8 *channels, Sint32 *rate, Sint32 *total, Sint32 *block_samples);
Sint32 ADX_DecodeInfoExADPCM2(const Sint8 *header, Sint32 size, Sint16 *cutoff);
Sint32 ADX_DecodeInfoExLoop(const Sint8 *header, Sint32 size, Sint32 *lead_in, Sint16 *loops, Sint16 *type,
                            Sint32 *start, Sint32 *start_offset, Sint32 *end, Sint32 *end_offset);
Bool ADXB_CheckWav(const Uint8 *header);
Bool ADXB_CheckSpsd(const Uint8 *header);
Bool ADXB_CheckAiff(const Sint8 *header);
Bool ADXB_CheckAu(const Sint8 *header);
Sint32 ADXB_DecodeHeaderWav(Decoder *decoder, Uint8 *header, Sint32 size);
Sint32 ADXB_DecodeHeaderSpsd(Decoder *decoder, Uint8 *header, Sint32 size);
Sint32 ADXB_DecodeHeaderAiff(Decoder *decoder, Sint8 *header, Sint32 size);
Sint32 ADXB_DecodeHeaderAu(Decoder *decoder, Sint8 *header, Sint32 size);
void ADXB_ExecOneWav(Decoder *decoder);
void ADXB_ExecOneSpsd(Decoder *decoder);
void ADXB_ExecOneAiff(Decoder *decoder);
void ADXB_ExecOneAu(Decoder *decoder);
void ADXB_Destroy(Decoder *decoder);

void ADXB_Init(void)
{
    ADXPD_Init();
    memset(decoders, 0, sizeof(decoders));
}

static Sint16 *get_room(void *obj, Sint32 *pos, Sint32 *room, Sint32 *left)
{
    Decoder *decoder = obj;

    *pos = decoder->pos;
    *room = decoder->ring_size - decoder->pos;
    *left = decoder->total - decoder->decoded;
    return decoder->ring;
}

static void add_data(void *obj, Sint32 bytes, Sint32 samples)
{
    Decoder *decoder = obj;

    (void)bytes;
    decoder->pos += samples;
    decoder->decoded += samples;
}

Decoder *ADXB_Create(Sint32 max_channels, Sint16 *ring, Sint32 size, Sint32 distance)
{
    Decoder *decoder;
    Sint32 i;

    for (i = 0; i < DECODERS; i++) {
        if (!decoders[i].used) {
            break;
        }
    }
    if (i == DECODERS) {
        return NULL;
    }
    decoder = &decoders[i];
    memset(decoder, 0, sizeof(*decoder));
    decoder->used = TRUE;
    decoder->expander = ADXPD_Create();
    if (decoder->expander == NULL) {
        ADXB_Destroy(decoder);
        return NULL;
    }
    decoder->max_channels = max_channels;
    decoder->ring = ring;
    decoder->ring_size = size;
    decoder->ring_distance = distance;
    decoder->get_room = get_room;
    decoder->get_room_obj = decoder;
    decoder->add_data = add_data;
    decoder->add_data_obj = decoder;
    return decoder;
}

void ADXB_Destroy(Decoder *decoder)
{
    if (decoder != NULL) {
        ADXPD_Destroy(decoder->expander);
        memset(decoder, 0, sizeof(*decoder));
        decoder->used = FALSE;
    }
}

static Sint32 read_adx_header(Decoder *decoder, Sint8 *header, Sint32 size)
{
    Sint16 offset;
    Sint32 err;

    decoder->started = TRUE;
    err = ADX_DecodeInfo(header, size, &offset, &decoder->encoding, &decoder->bits, &decoder->block_size,
                         &decoder->channels, &decoder->rate, &decoder->total, &decoder->block_samples);
    if (err < 0) {
        return 0;
    }
    err = ADX_DecodeInfoExADPCM2(header, size, &decoder->cutoff);
    if (err < 0) {
        return 0;
    }
    ADXPD_SetCoef(decoder->expander, decoder->rate, decoder->cutoff);
    ADX_DecodeInfoExLoop(header, size, &decoder->lead_in, &decoder->loops, &decoder->loop_type, &decoder->loop_start,
                         &decoder->loop_start_offset, &decoder->loop_end, &decoder->loop_end_offset);
    decoder->step.channels = decoder->channels;
    decoder->step.block_size = decoder->block_size;
    decoder->step.block_samples = decoder->block_samples;
    decoder->step.ring = decoder->ring;
    decoder->step.ring_size = decoder->ring_size;
    decoder->step.ring_distance = decoder->ring_distance;
    decoder->step.coefs[0] = decoder->coef0;
    decoder->step.coefs[1] = decoder->coef1;
    decoder->step.history = decoder->history;
    decoder->pos = 0;
    decoder->format = FORMAT_ADX;
    memset(decoder->history, 0, sizeof(decoder->history));
    return offset;
}

/* Gives the offset of the data, or 0 for an unknown format. */
Sint32 ADXB_DecodeHeader(Decoder *decoder, Sint8 *header, Sint32 size)
{
    Uint16 mark = ((*(const Uint16 *)header >> 8) & 0xff) | ((*(const Uint16 *)header << 8) & 0xff00);

    if (mark == ADX_MARK) {
        return read_adx_header(decoder, header, size);
    } else if (ADXB_CheckSpsd((Uint8 *)header)) {
        return ADXB_DecodeHeaderSpsd(decoder, (Uint8 *)header, size);
    } else if (ADXB_CheckWav((Uint8 *)header)) {
        return ADXB_DecodeHeaderWav(decoder, (Uint8 *)header, size);
    } else if (ADXB_CheckAiff(header)) {
        return ADXB_DecodeHeaderAiff(decoder, header, size);
    } else if (ADXB_CheckAu(header)) {
        return ADXB_DecodeHeaderAu(decoder, header, size);
    }
    return 0;
}

void ADXB_EntryGetWrFunc(Decoder *decoder, GetRoomFunc func, void *obj)
{
    decoder->get_room = func;
    decoder->get_room_obj = obj;
}

void ADXB_EntryAddWrFunc(Decoder *decoder, AddDataFunc func, void *obj)
{
    decoder->add_data = func;
    decoder->add_data_obj = obj;
}

Sint16 *ADXB_GetPcmBuf(Decoder *decoder)
{
    return decoder->ring;
}

Sint32 ADXB_GetFormat(Decoder *decoder)
{
    return decoder->format;
}

Sint32 ADXB_GetSfreq(Decoder *decoder)
{
    return decoder->rate;
}

Sint32 ADXB_GetNumChan(Decoder *decoder)
{
    return decoder->channels;
}

Sint32 ADXB_GetFmtBps(Decoder *decoder)
{
    return decoder->bits;
}

Sint32 ADXB_GetOutBps(Decoder *decoder)
{
    if (decoder->format == FORMAT_ADX) {
        return 16;
    } else if (decoder->format == FORMAT_SPSD) {
        if (decoder->sample_type == SAMPLE_4_BIT) {
            return 4;
        } else if (decoder->sample_type == SAMPLE_8_BIT) {
            return 8;
        }
    } else if (decoder->format == FORMAT_WAV && decoder->sample_type == SAMPLE_4_BIT) {
        return 4;
    }
    return 16;
}

Sint32 ADXB_GetBlkSmpl(Decoder *decoder)
{
    return decoder->block_samples;
}

Sint32 ADXB_GetBlkLen(Decoder *decoder)
{
    return decoder->block_size;
}

Sint32 ADXB_GetTotalNumSmpl(Decoder *decoder)
{
    return decoder->total;
}

Sint32 ADXB_GetCof(Decoder *decoder)
{
    return decoder->cutoff;
}

Sint32 ADXB_GetLpInsNsmpl(Decoder *decoder)
{
    return decoder->lead_in;
}

Sint32 ADXB_GetNumLoop(Decoder *decoder)
{
    return decoder->loops;
}

Sint32 ADXB_GetLpStartPos(Decoder *decoder)
{
    return decoder->loop_start;
}

Sint32 ADXB_GetLpStartOfst(Decoder *decoder)
{
    return decoder->loop_start_offset;
}

Sint32 ADXB_GetLpEndPos(Decoder *decoder)
{
    return decoder->loop_end;
}

Sint32 ADXB_GetLpEndOfst(Decoder *decoder)
{
    return decoder->loop_end_offset;
}

Sint32 ADXB_GetStat(Decoder *decoder)
{
    return decoder->status;
}

void ADXB_EntryData(Decoder *decoder, Sint8 *data, Sint32 size)
{
    if (decoder->format == FORMAT_ADX) {
        decoder->step.data = data;
        decoder->step.blocks = size / decoder->block_size;
    } else {
        decoder->step.data = data;
        decoder->step.blocks = size / ((decoder->bits / 8) * decoder->channels);
    }
    decoder->step.reserved = 0;
    decoder->step_samples = 0;
    decoder->step_bytes = 0;
}

void ADXB_Start(Decoder *decoder)
{
    if (decoder->status == STOPPED) {
        decoder->status = READY;
    }
}

void ADXB_Stop(Decoder *decoder)
{
    ADXPD_Stop(decoder->expander);
    decoder->status = STOPPED;
}

void ADXB_Reset(Decoder *decoder)
{
    if (decoder->status == DONE) {
        ADXPD_Reset(decoder->expander);
        decoder->pos = 0;
        decoder->status = STOPPED;
    }
}

Sint32 ADXB_GetDecDtLen(Decoder *decoder)
{
    return decoder->step_bytes;
}

Sint32 ADXB_GetDecNumSmpl(Decoder *decoder)
{
    return decoder->step_samples;
}

void *ADXB_GetAdxpd(Decoder *decoder)
{
    return decoder->expander;
}

static void expand_mono(Decoder *decoder, Sint32 blocks)
{
    Step *step = &decoder->step;
    void *expander = decoder->expander;
    Sint8 *data = decoder->step.data;
    Sint16 *out = step->ring;

    out += step->pos;
    ADXPD_EntryMono(expander, data, blocks, out);
    ADXPD_Start(expander);
}

static void expand_stereo(Decoder *decoder, Sint32 blocks)
{
    Step *step = &decoder->step;
    void *expander = decoder->expander;
    Sint8 *data = decoder->step.data;
    Sint16 *left = step->ring;
    Sint16 *right;

    left += step->pos;
    right = left + step->ring_distance;
    ADXPD_EntrySte(expander, data, 2 * blocks, left, right);
    ADXPD_Start(expander);
}

/* Finds how many whole blocks fit in the input, the room, the rest of the sound and the end of the ring. */
static void start_step(Decoder *decoder)
{
    Step *step = &decoder->step;
    Sint32 blocks;
    Sint32 ring_blocks;
    Sint32 end;
    Sint32 extra;
    Sint32 pos;
    Sint32 room;
    Sint32 left;
    Sint32 block_samples;
    Sint32 left_blocks;
    Sint32 room_blocks;

    blocks = step->blocks / step->channels;
    ring_blocks = step->ring_size;
    pos = step->pos;
    room = step->room;
    block_samples = step->block_samples;
    left = step->left;
    left_blocks = (left + block_samples - 1) / block_samples;
    extra = block_samples - ((left + block_samples - 1) % block_samples) - 1;
    ring_blocks -= pos;
    ring_blocks = (ring_blocks + block_samples - 1) / block_samples;
    end = ring_blocks * block_samples;
    if (left_blocks < ring_blocks) {
        if (end - extra + pos < step->ring_size) {
            ring_blocks++;
        }
    }
    if (left < room) {
        room += extra;
    }
    room_blocks = room / block_samples;
    if (blocks > room_blocks) {
        blocks = room_blocks;
    }
    if (blocks > left_blocks) {
        blocks = left_blocks;
    }
    if (blocks > ring_blocks) {
        blocks = ring_blocks;
    }
    if (step->channels == 2) {
        expand_stereo(decoder, blocks);
    } else {
        expand_mono(decoder, blocks);
    }
}

static void copy_samples(Sint16 *dst, const Sint16 *src, Sint32 count)
{
    for (; count > 0; count--) {
        *dst++ = *src++;
    }
}

/* The last block can go past the end of the ring. These copy that part to the start. */
static void wrap_stereo(Sint16 *ring, Sint32 size, Sint32 distance, Sint32 samples)
{
    copy_samples(ring, ring + size, samples);
    copy_samples(ring + distance, ring + (size + distance), samples);
}

static void wrap_mono(Sint16 *ring, Sint32 size, Sint32 distance, Sint32 samples)
{
    (void)distance;
    copy_samples(ring, ring + size, samples);
}

static void end_step(Decoder *decoder)
{
    Step *step = &decoder->step;
    Sint32 block_samples = step->block_samples;
    Sint32 block_size = step->block_size;
    Sint32 left = step->left;
    Sint32 pos = step->pos;
    Sint16 *ring = step->ring;
    Sint32 size = decoder->ring_size;
    Sint32 distance = decoder->ring_distance;
    Sint32 left_blocks = (left + block_samples - 1) / block_samples;
    Sint32 extra = block_samples - ((left + block_samples - 1) % block_samples) - 1;
    Sint32 blocks = ADXPD_GetNumBlk(decoder->expander);
    Sint32 samples = block_samples * blocks / step->channels;

    if (left_blocks <= blocks) {
        samples -= extra;
    }
    pos = pos + samples;
    decoder->step_samples = samples;
    decoder->step_bytes = block_size * blocks;
    if (pos >= size) {
        pos -= size;
        if (step->channels == 2) {
            wrap_stereo(ring, size, distance, pos);
        } else {
            wrap_mono(ring, size, distance, pos);
        }
    }
}

static void run_adx(Decoder *decoder)
{
    Step *step = &decoder->step;

    if (decoder->status == READY && ADXPD_GetStat(decoder->expander) == STOPPED) {
        decoder->get_room(decoder->get_room_obj, &step->pos, &step->room, &step->left);
        start_step(decoder);
        decoder->status = RUNNING;
    }
    if (decoder->status == RUNNING) {
        ADXPD_ExecHndl(decoder->expander);
        if (ADXPD_GetStat(decoder->expander) == DONE) {
            end_step(decoder);
            ADXPD_Reset(decoder->expander);
            decoder->add_data(decoder->add_data_obj, decoder->step_bytes, decoder->step_samples);
            decoder->status = DONE;
        }
    }
}

void ADXB_ExecHndl(Decoder *decoder)
{
    if (decoder->format == FORMAT_ADX) {
        run_adx(decoder);
    } else if (decoder->format == FORMAT_SPSD) {
        ADXB_ExecOneSpsd(decoder);
    } else if (decoder->format == FORMAT_AIFF) {
        ADXB_ExecOneAiff(decoder);
    } else if (decoder->format == FORMAT_AU) {
        ADXB_ExecOneAu(decoder);
    } else if (decoder->format == FORMAT_WAV) {
        ADXB_ExecOneWav(decoder);
    }
}

void ADXB_ExecServer(void)
{
    Sint32 i;
    Decoder *decoder;

    for (i = 0; i < DECODERS; i++) {
        decoder = &decoders[i];
        if (decoder->used == TRUE) {
            ADXB_ExecHndl(decoder);
        }
    }
}
