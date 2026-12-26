/* ADX: reads AU files. Their fields and 16-bit samples have the big-endian byte order. */
#define NULL 0
#define FALSE 0
#define TRUE 1

/* ".snd" and ".sd", as the little-endian read gives them. */
#define ID_SND 0x646e732e
#define ID_SD 0x0064732e

#define MIN_HEADER 8
#define NO_LIMIT 0x7fff0000
#define READ_16(p) ((p)[0] | ((p)[1] << 8))
#define READ_32(p) ((Uint32)(p)[0] | ((Uint32)(p)[1] << 8) | ((Uint32)(p)[2] << 16) | ((Uint32)(p)[3] << 24))
#define SWAP_16(x) ((((x) >> 8) & 0xff) | (((x) << 8) & 0xff00))
#define SWAP_32(x) \
    ((((x) >> 24) & 0xff) | (((x) >> 8) & 0xff00) | (((Uint32)(x) << 8) & 0xff0000) | ((Uint32)(x) << 24))

/* The G.711 mu-law expansion. The code holds a sign, a shift and four bits, all inverted. */
#define ULAW_LEVEL(code) (((((~(code) & 15) * 8) + 132) << ((~(code) >> 4) & 7)) - 132)
#define ULAW(code) ((code) & 128 ? ULAW_LEVEL(code) : -ULAW_LEVEL(code))
#define ULAW_4(code) ULAW(code), ULAW((code) + 1), ULAW((code) + 2), ULAW((code) + 3)
#define ULAW_16(code) ULAW_4(code), ULAW_4((code) + 4), ULAW_4((code) + 8), ULAW_4((code) + 12)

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
enum { AU_ULAW = 1, AU_8_BIT, AU_16_BIT };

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

/* The PCM formats have no prediction and no loop. */
#define SET_UP_PCM(decoder, format_code) \
    decoder->cutoff = 0; \
    decoder->coef1 = 0; \
    decoder->coef0 = 0; \
    decoder->loop_type = 0; \
    decoder->loops = 0; \
    decoder->loop_end_offset = 0; \
    decoder->loop_end = 0; \
    decoder->loop_start_offset = 0; \
    decoder->loop_start = 0; \
    decoder->lead_in = 0; \
    decoder->step.channels = decoder->channels; \
    decoder->step.block_size = decoder->block_size; \
    decoder->step.block_samples = decoder->block_samples; \
    decoder->step.ring = decoder->ring; \
    decoder->step.ring_size = decoder->ring_size; \
    decoder->step.ring_distance = decoder->ring_distance; \
    decoder->step.coefs[0] = decoder->coef0; \
    decoder->step.coefs[1] = decoder->coef1; \
    decoder->step.history = decoder->history; \
    decoder->pos = 0; \
    decoder->decoded = 0; \
    decoder->format = format_code

void *memset(void *dst, int value, unsigned long size);
int memcmp(const void *a, const void *b, unsigned long size);
Sint32 ADXPD_GetStat(void *expander);

static Sint16 ulaw_table[256] = {
    ULAW_16(0), ULAW_16(16), ULAW_16(32), ULAW_16(48), ULAW_16(64), ULAW_16(80), ULAW_16(96), ULAW_16(112),
    ULAW_16(128), ULAW_16(144), ULAW_16(160), ULAW_16(176), ULAW_16(192), ULAW_16(208), ULAW_16(224), ULAW_16(240),
};

static Uint8 *read_header(Uint8 *header, Sint32 size, Sint32 *rate, Sint32 *channels, Sint32 *bits, Sint32 *total,
                          Sint32 *type)
{
    Uint8 *p = header;
    Uint32 id;
    Uint32 word;
    Sint32 offset;
    Uint32 bytes;
    Uint32 encoding;

    id = READ_32(p);
    p += 4;
    if (id != ID_SD && id != ID_SND) {
        return NULL;
    }
    word = READ_32(p);
    p += 4;
    offset = SWAP_32(word);
    if (offset > size) {
        return NULL;
    }
    word = READ_32(p);
    bytes = SWAP_32(word);
    p += 4;
    word = READ_32(p);
    encoding = SWAP_32(word);
    p += 4;
    switch (encoding) {
    case AU_ULAW:
        *type = SAMPLE_ULAW;
        *bits = 8;
        break;
    case AU_8_BIT:
        *type = SAMPLE_8_BIT;
        *bits = 8;
        break;
    case AU_16_BIT:
        *type = SAMPLE_16_BIT;
        *bits = 16;
        break;
    default:
        return NULL;
    }
    *rate = READ_32(p);
    *rate = SWAP_32(*rate);
    p += 4;
    *channels = READ_32(p);
    *channels = SWAP_32(*channels);
    if (*type == SAMPLE_ULAW) {
        *total = bytes / *channels;
    } else if (*type == SAMPLE_8_BIT) {
        *total = bytes / *channels;
    } else if (*type == SAMPLE_16_BIT) {
        *total = (bytes >> 1) / *channels;
    } else {
        *total = NO_LIMIT;
    }
    return (Uint8 *)((Uint32)header + offset);
}

Bool ADXB_CheckAu(const Sint8 *header)
{
    if (memcmp(header, ".snd", 4) == 0 || memcmp(header, ".sd", 4) == 0) {
        return TRUE;
    }
    return FALSE;
}

static Sint32 read_info(Sint8 *header, Sint32 size, Sint16 *offset, Sint8 *encoding, Sint8 *bits, Sint8 *block_size,
                        Sint8 *channels, Sint32 *rate, Sint32 *total, Sint32 *block_samples, Sint32 *type)
{
    Sint32 file_rate;
    Sint32 file_channels;
    Sint32 file_bits;
    Sint32 samples;
    Sint8 *data;
    Sint16 start;

    if (size < MIN_HEADER) {
        *offset = 0;
        return -1;
    }
    data = (Sint8 *)read_header((Uint8 *)header, size, &file_rate, &file_channels, &file_bits, &samples, type);
    if (data == NULL) {
        return -1;
    } else {
        start = data - header;
        *offset = start;
        if (start <= 0) {
            return -1;
        }
    }
    *rate = file_rate;
    *channels = file_channels;
    *bits = file_bits;
    *total = samples;
    *encoding = -1;
    *block_size = *channels * *bits / 8;
    *block_samples = 1;
    return 0;
}

Sint32 ADXB_DecodeHeaderAu(Decoder *decoder, Sint8 *header, Sint32 size)
{
    Sint16 offset;
    Sint32 type;
    Sint32 err;

    decoder->started = TRUE;
    err = read_info(header, size, &offset, &decoder->encoding, &decoder->bits, &decoder->block_size,
                    &decoder->channels, &decoder->rate, &decoder->total, &decoder->block_samples, &type);
    if (err < 0) {
        return 0;
    }
    SET_UP_PCM(decoder, FORMAT_AU);
    decoder->sample_type = type;
    memset(decoder->history, 0, sizeof(decoder->history));
    return offset;
}

static void run_16_bit(Decoder *decoder)
{
    Step *step = &decoder->step;
    Uint16 *data = (Uint16 *)step->data;
    Sint16 *ring;
    Sint16 *left;
    Sint16 *right;
    Sint32 samples;
    Sint32 i;
    Uint16 sample;

    if (decoder->status == READY) {
        if (ADXPD_GetStat(decoder->expander) == STOPPED) {
            decoder->get_room(decoder->get_room_obj, &step->pos, &step->room, &step->left);
            samples = step->ring_size - step->pos;
            if (samples > step->room) {
                samples = step->room;
            }
            if (samples > step->blocks) {
                samples = step->blocks;
            }
            ring = step->ring;
            left = ring + step->pos;
            if (decoder->channels == 2) {
                right = ring + (step->ring_distance + step->pos);
                for (i = 0; i < samples; i++) {
                    sample = data[i * 2];
                    left[i] = (sample << 8) | (sample >> 8);
                    sample = data[i * 2 + 1];
                    right[i] = (sample << 8) | (sample >> 8);
                }
            } else {
                for (i = 0; i < samples; i++) {
                    sample = data[i];
                    left[i] = (sample << 8) | (sample >> 8);
                }
            }
            decoder->step_samples = samples;
            decoder->step_bytes = samples * decoder->channels * 2;
            decoder->status = RUNNING;
        }
    }
    if (decoder->status == RUNNING) {
        decoder->add_data(decoder->add_data_obj, decoder->step_bytes, decoder->step_samples);
        decoder->status = DONE;
    }
}

static void run_8_bit(Decoder *decoder)
{
    Step *step = &decoder->step;
    Uint8 *data = (Uint8 *)step->data;
    Sint16 *ring;
    Sint16 *left;
    Sint16 *right;
    Sint32 samples;
    Sint32 i;

    if (decoder->status == READY) {
        if (ADXPD_GetStat(decoder->expander) == STOPPED) {
            decoder->get_room(decoder->get_room_obj, &step->pos, &step->room, &step->left);
            samples = step->ring_size - step->pos;
            if (samples > step->room) {
                samples = step->room;
            }
            if (samples > step->blocks) {
                samples = step->blocks;
            }
            ring = step->ring;
            left = ring + step->pos;
            if (decoder->channels == 2) {
                right = ring + (step->ring_distance + step->pos);
                for (i = 0; i < samples; i++) {
                    left[i] = data[i * 2] << 8;
                    right[i] = data[i * 2 + 1] << 8;
                }
            } else {
                for (i = 0; i < samples; i++) {
                    left[i] = data[i] << 8;
                }
            }
            decoder->step_samples = samples;
            decoder->step_bytes = samples * decoder->channels;
            decoder->status = RUNNING;
        }
    }
    if (decoder->status == RUNNING) {
        decoder->add_data(decoder->add_data_obj, decoder->step_bytes, decoder->step_samples);
        decoder->status = DONE;
    }
}

static void run_ulaw(Decoder *decoder)
{
    Step *step = &decoder->step;
    Uint8 *data = (Uint8 *)step->data;
    Sint16 *ring;
    Sint16 *left;
    Sint16 *right;
    Sint32 samples;
    Sint32 i;

    if (decoder->status == READY) {
        if (ADXPD_GetStat(decoder->expander) == STOPPED) {
            decoder->get_room(decoder->get_room_obj, &step->pos, &step->room, &step->left);
            samples = step->ring_size - step->pos;
            if (samples > step->room) {
                samples = step->room;
            }
            if (samples > step->blocks) {
                samples = step->blocks;
            }
            ring = step->ring;
            left = ring + step->pos;
            if (decoder->channels == 2) {
                right = ring + (step->ring_distance + step->pos);
                for (i = 0; i < samples; i++) {
                    left[i] = ulaw_table[data[i * 2]];
                    right[i] = ulaw_table[data[i * 2 + 1]];
                }
            } else {
                for (i = 0; i < samples; i++) {
                    left[i] = ulaw_table[data[i]];
                }
            }
            decoder->step_samples = samples;
            decoder->step_bytes = samples * decoder->channels;
            decoder->status = RUNNING;
        }
    }
    if (decoder->status == RUNNING) {
        decoder->add_data(decoder->add_data_obj, decoder->step_bytes, decoder->step_samples);
        decoder->status = DONE;
    }
}

void ADXB_ExecOneAu(Decoder *decoder)
{
    if (decoder->sample_type == SAMPLE_ULAW) {
        run_ulaw(decoder);
    } else if (decoder->sample_type == SAMPLE_8_BIT) {
        run_8_bit(decoder);
    } else {
        run_16_bit(decoder);
    }
}
