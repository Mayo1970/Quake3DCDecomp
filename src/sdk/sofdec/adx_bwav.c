/* ADX: reads WAV files. */
#define NULL 0
#define FALSE 0
#define TRUE 1
#define PCM 1
#define READ_32(p) ((Uint32)(p)[0] | ((Uint32)(p)[1] << 8) | ((Uint32)(p)[2] << 16) | ((Uint32)(p)[3] << 24))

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

typedef struct {
    Uint16 format;
    Sint16 channels;
    Uint8 rate[4];
    Uint8 byte_rate[4];
    Sint16 block_size;
    Sint16 bits;
} WaveFormat;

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

static const char *format_id = "fmt ";
static const char *wave_id = "WAVE";
static const char *data_id = "data";

/* 4-bit data goes out as 16-bit words with four samples each. */
static Sint32 read_info(Uint8 *header, Sint32 size, Sint16 *offset, Sint8 *encoding, Sint8 *bits, Sint8 *block_size,
                        Sint8 *channels, Sint32 *rate, Sint32 *total, Sint32 *block_samples, Sint16 *type)
{
    Sint32 i;
    const WaveFormat *format;
    const Uint8 *p;
    Sint32 bytes;

    for (i = 0; i < size; i++) {
        if (memcmp(header + i, format_id, 4) == 0) {
            break;
        }
    }
    if (i == size || i % 4 != 0) {
        return -1;
    }
    format = (const WaveFormat *)(header + (i + 8));
    if (format->format > PCM) {
        return -1;
    }
    for (i = 0; i < size; i++) {
        if (memcmp(header + i, data_id, 4) == 0) {
            break;
        }
    }
    if (i == size) {
        return -1;
    }
    p = header + (i + 4);
    bytes = READ_32(p);
    *offset = i + 8;
    *encoding = -1;
    p = format->rate;
    *rate = READ_32(p);
    *channels = format->channels;
    *bits = format->bits;
    *block_size = format->block_size;
    *total = bytes / *block_size;
    *block_samples = 1;
    if (*bits == 16) {
        *type = SAMPLE_16_BIT;
    } else if (*bits == 8) {
        *type = SAMPLE_8_BIT;
    } else if (*bits == 4) {
        *block_size = *channels * 2;
        *block_samples = 4;
        *total = ((Uint32)bytes >> 1) / *channels;
        *bits = 16;
        *type = SAMPLE_4_BIT;
    }
    if (*bits == 0) {
        return -1;
    }
    if (*block_size == 0) {
        return -1;
    }
    if (*channels <= 0 || *channels > 2) {
        return -1;
    }
    if (*rate == 0) {
        return -1;
    }
    return 0;
}

Sint32 ADXB_DecodeHeaderWav(Decoder *decoder, Uint8 *header, Sint32 size)
{
    Sint16 offset;
    Sint32 err;

    decoder->started = TRUE;
    err = read_info(header, size, &offset, &decoder->encoding, &decoder->bits, &decoder->block_size,
                    &decoder->channels, &decoder->rate, &decoder->total, &decoder->block_samples,
                    &decoder->sample_type);
    if (err < 0) {
        return 0;
    }
    SET_UP_PCM(decoder, FORMAT_WAV);
    memset(decoder->history, 0, sizeof(decoder->history));
    return offset;
}

static void run_16_bit(Decoder *decoder)
{
    Step *step = &decoder->step;
    Sint16 *data = (Sint16 *)step->data;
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
                    left[i] = data[i * 2];
                    right[i] = data[i * 2 + 1];
                }
            } else {
                for (i = 0; i < samples; i++) {
                    left[i] = data[i];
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

/* The 8-bit samples have no sign: 128 is silence. */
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
                    left[i] = (data[i * 2] - 128) << 8;
                    right[i] = (data[i * 2 + 1] - 128) << 8;
                }
            } else {
                for (i = 0; i < samples; i++) {
                    left[i] = (data[i] - 128) << 8;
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

static void run_4_bit(Decoder *decoder)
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
                    left[i] = (data[i * 4 + 2] << 8) | data[i * 4];
                    right[i] = (data[i * 4 + 3] << 8) | data[i * 4 + 1];
                }
            } else {
                for (i = 0; i < samples; i++) {
                    left[i] = (data[i * 2 + 1] << 8) | data[i * 2];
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

Bool ADXB_CheckWav(const Uint8 *header)
{
    return memcmp(header, "RIFF", 4) == 0 && memcmp(header + 8, "WAVE", 4) == 0;
}

void ADXB_ExecOneWav(Decoder *decoder)
{
    if (decoder->sample_type == SAMPLE_4_BIT) {
        run_4_bit(decoder);
    } else if (decoder->sample_type == SAMPLE_8_BIT) {
        run_8_bit(decoder);
    } else if (decoder->sample_type == SAMPLE_16_BIT) {
        run_16_bit(decoder);
    }
}
