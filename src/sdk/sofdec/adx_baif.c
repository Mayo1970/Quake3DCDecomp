/* ADX: reads AIFF files. Their fields and 16-bit samples have the big-endian byte order. */
#define NULL 0
#define FALSE 0
#define TRUE 1

/* The names of the chunks, as the little-endian read gives them. */
#define ID_FORM 0x4d524f46
#define ID_AIFF 0x46464941
#define ID_COMMON 0x4d4d4f43
#define ID_SOUND 0x444e5353

#define COMMON_SIZE 18
#define MIN_HEADER 0x1000
/* The rate is an 80-bit float. With this exponent, its top 16 bits are the integer. */
#define RATE_EXPONENT 0x400e
#define READ_16(p) ((p)[0] | ((p)[1] << 8))
#define READ_32(p) ((Uint32)(p)[0] | ((Uint32)(p)[1] << 8) | ((Uint32)(p)[2] << 16) | ((Uint32)(p)[3] << 24))
#define SWAP_16(x) ((((x) >> 8) & 0xff) | (((x) << 8) & 0xff00))
#define SWAP_32(x) \
    ((((x) >> 24) & 0xff) | (((x) >> 8) & 0xff00) | (((Uint32)(x) << 8) & 0xff0000) | ((Uint32)(x) << 24))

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

/* Original bug: when a file has no sound chunk, the result is the unset data pointer. */
static Uint8 *read_chunks(Uint8 *header, Sint32 *rate, Sint32 *channels, Sint32 *bits, Sint32 *samples)
{
    Uint8 *p = header;
    Uint8 *end;
    Sint32 form;
    Uint8 *data;
    Sint32 form_size;
    Sint32 id;
    Sint32 size;
    Uint32 offset;
    Bool have_common = FALSE;
    Bool have_sound = FALSE;
    Uint16 exponent;
    Uint16 mantissa;
    Uint8 *sound;

    form = READ_32(p);
    p = p + 4;
    form_size = READ_32(p);
    form_size = SWAP_32(form_size);
    p += 4;
    id = READ_32(p);
    p += 4;
    if (form != ID_FORM) {
        return NULL;
    }
    if (id != ID_AIFF) {
        return NULL;
    }
    end = p + form_size - 4;
    while (p < end) {
        id = READ_32(p);
        p += 4;
        size = READ_32(p);
        size = SWAP_32(size);
        p += 4;
        switch (id) {
        case ID_COMMON:
            if (!have_common) {
                if (size < COMMON_SIZE) {
                    return NULL;
                }
                *channels = READ_16(p);
                *channels = SWAP_16(*channels);
                p += 2;
                *samples = READ_32(p);
                *samples = SWAP_32(*samples);
                p += 4;
                *bits = READ_16(p);
                *bits = SWAP_16(*bits);
                p += 2;
                exponent = READ_16(p);
                exponent = SWAP_16(exponent);
                p += 2;
                mantissa = READ_16(p);
                mantissa = SWAP_16(mantissa);
                *rate = mantissa >> (RATE_EXPONENT - exponent);
                p += 8;
                have_common = TRUE;
                if (have_common && have_sound) {
                    return data;
                }
            }
            break;
        case ID_SOUND:
            if (!have_sound) {
                sound = p;
                offset = READ_32(sound);
                offset = SWAP_32(offset);
                sound += 4;
                data = sound + offset;
                p = sound;
                have_sound = TRUE;
                if (have_common && have_sound) {
                    return data;
                }
            }
            break;
        default:
            p += (size + 1) & ~1;
            break;
        }
    }
    return data;
}

Bool ADXB_CheckAiff(const Sint8 *header)
{
    return memcmp(header, "FORM", 4) == 0 && memcmp(header + 8, "AIFF", 4) == 0;
}

static Sint32 read_info(Sint8 *header, Sint32 size, Sint16 *offset, Sint8 *encoding, Sint8 *bits, Sint8 *block_size,
                        Sint8 *channels, Sint32 *rate, Sint32 *total, Sint32 *block_samples)
{
    Sint32 file_rate;
    Sint32 file_channels;
    Sint32 file_bits;
    Sint32 samples;
    Sint8 *data;

    if (size < MIN_HEADER) {
        *offset = 0;
        return -1;
    }
    data = (Sint8 *)read_chunks((Uint8 *)header, &file_rate, &file_channels, &file_bits, &samples);
    if (data == NULL) {
        return -1;
    }
    if ((*offset = data - header) <= 0) {
        return -1;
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

Sint32 ADXB_DecodeHeaderAiff(Decoder *decoder, Sint8 *header, Sint32 size)
{
    Sint16 offset;
    Sint32 err;

    decoder->started = TRUE;
    err = read_info(header, size, &offset, &decoder->encoding, &decoder->bits, &decoder->block_size,
                    &decoder->channels, &decoder->rate, &decoder->total, &decoder->block_samples);
    if (err < 0) {
        return 0;
    }
    SET_UP_PCM(decoder, FORMAT_AIFF);
    if (decoder->bits == 8) {
        decoder->sample_type = SAMPLE_8_BIT;
    } else {
        decoder->sample_type = SAMPLE_16_BIT;
    }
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

void ADXB_ExecOneAiff(Decoder *decoder)
{
    if (decoder->sample_type == SAMPLE_8_BIT) {
        run_8_bit(decoder);
    } else {
        run_16_bit(decoder);
    }
}
