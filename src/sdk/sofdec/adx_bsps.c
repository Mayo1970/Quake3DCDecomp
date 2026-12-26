/* ADX: reads SPSD files, the sound format of the Dreamcast tools. */
#define NULL 0
#define FALSE 0
#define TRUE 1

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
enum { SPSD_16_BIT, SPSD_8_BIT, SPSD_4_BIT, SPSD_4_BIT_LOOP };

typedef struct {
    char id[4];
    Uint8 reserved04[3];
    Uint8 data_paragraph;
    Uint8 format;
    Uint8 channels;
    Uint8 reserved0a[2];
    Sint32 size;
    Uint8 reserved10[26];
    Uint16 rate;
} SpsdHeader;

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

/* Original bug: the values after the switch replace those for 8-bit and 4-bit samples. */
static Sint32 read_info(SpsdHeader *header, Sint32 size, Sint16 *offset, Sint8 *encoding, Sint8 *bits,
                        Sint8 *block_size, Sint8 *channels, Sint32 *rate, Sint32 *total, Sint32 *block_samples,
                        Sint16 *type)
{
    SpsdHeader *p = header;
    Sint32 *bytes;
    Uint8 format;

    (void)size;
    *offset = p->data_paragraph << 4;
    *channels = (p->channels & 3) + 1;
    *rate = header->rate;
    format = header->format;
    switch (bytes = &header->size, format) {
    case SPSD_16_BIT:
        *bits = 16;
        *block_size = *channels * 2;
        *block_samples = 1;
        *total = *bytes / 2;
        *type = SAMPLE_16_BIT;
        break;
    case SPSD_8_BIT:
        *bits = 8;
        *block_size = *channels;
        *block_samples = 1;
        *total = *bytes;
        *type = SAMPLE_8_BIT;
        break;
    case SPSD_4_BIT:
    case SPSD_4_BIT_LOOP:
        *bits = 4;
        *block_size = *channels;
        *block_samples = 2;
        *total = *bytes * 2;
        *type = SAMPLE_4_BIT;
        break;
    }
    *block_size = 2;
    *block_samples = 1;
    *total = *bytes / 2;
    *bits = 16;
    *encoding = -1;
    return 0;
}

Sint32 ADXB_DecodeHeaderSpsd(Decoder *decoder, Uint8 *header, Sint32 size)
{
    Sint16 offset;
    Sint32 err;

    decoder->started = TRUE;
    err = read_info((SpsdHeader *)header, size, &offset, &decoder->encoding, &decoder->bits, &decoder->block_size,
                    &decoder->channels, &decoder->rate, &decoder->total, &decoder->block_samples,
                    &decoder->sample_type);
    if (err < 0) {
        return 0;
    }
    SET_UP_PCM(decoder, FORMAT_SPSD);
    memset(decoder->history, 0, sizeof(decoder->history));
    return offset;
}

void ADXB_ExecOneSpsd(Decoder *decoder)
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

Bool ADXB_CheckSpsd(const Uint8 *header)
{
    if (memcmp(header, "SPSD", 4) == 0) {
        return TRUE;
    }
    return FALSE;
}
