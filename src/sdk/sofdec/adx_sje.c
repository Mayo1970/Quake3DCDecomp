/* ADX: the encoder. It codes 16-bit samples from one input joint for each channel into an output joint. */
#define NULL 0
#define FALSE 0
#define TRUE 1
#define ENCODERS 8
#define CHANNELS 2
#define FILTERS 16
#define BLOCK_SAMPLES 32
#define SCALE_SIZE 2
#define CODES_SIZE 16
#define BLOCK_SIZE (SCALE_SIZE + CODES_SIZE)
#define COEF_BITS 12
#define SECTOR 2048
#define NO_LIMIT 0x7fff0000

#define MIN_SAMPLE (-32768)
#define MAX_SAMPLE 32767
#define MIN_CODE (-8)
#define MAX_CODE 7
#define CODE_STEP (MAX_SAMPLE / MAX_CODE)
#define HALF_STEP (CODE_STEP / 2)

#define ADX_MARK 0x8000
#define END_MARK 0x8001
#define VERSION 3
#define REVISION 0
#define LOOP_TYPE 1
#define ADX_ENCODING 3
#define INFO_SIZE 16
#define CUTOFF_SIZE 18
#define LOOP_ENTRY_SIZE 20
#define HEADER_ALIGN 4
#define SFA_HEADER_SIZE 0x11c
/* The size in the header does not include the first four bytes. */
#define OFFSET_BASE 4

#define DEFAULT_RATE 44100
#define DEFAULT_BITS 4
#define DEFAULT_CUTOFF 500

#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#define FLOOR(x, low) (((x) < (low)) ? (low) : (x))
#define CLIP_SAMPLE(x) ((FLOOR(x, MIN_SAMPLE) > MAX_SAMPLE) ? MAX_SAMPLE : FLOOR(x, MIN_SAMPLE))
#define CLIP_CODE(x) ((FLOOR(x, MIN_CODE) < MAX_CODE) ? FLOOR(x, MIN_CODE) : MAX_CODE)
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

enum { SJ_FREE, SJ_DATA };
enum { STOPPED, READY, RUNNING, DONE };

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

/* The filter that the decoder uses. The encoder runs it too, so that both predict from the same samples. */
typedef struct {
    Sint8 used;
    Sint8 reserved[3];
    Sint16 coef0;
    Sint16 coef1;
    Sint16 newer;
    Sint16 older;
} DecodeFilter;

/* The filter that finds the error of the prediction, and the scale that fits the error in 4 bits. */
typedef struct {
    Sint8 used;
    Sint8 reserved0[3];
    Sint16 coef0;
    Sint16 coef1;
    Sint16 newer;
    Sint16 older;
    Sint32 reserved1[2];
    Sint32 samples;
    Sint16 errors[BLOCK_SAMPLES];
    Sint8 codes[BLOCK_SAMPLES];
    Sint32 peak;
    Sint16 scale;
    Sint16 reserved2;
    Float gain;
    DecodeFilter *decode;
} ErrorFilter;

typedef struct {
    Sint8 used;
    Sint8 status;
    Sint8 max_channels;
    Sint8 ending;
    Joint *inputs[CHANNELS];
    Joint *output;
    Sint32 reserved0[6];
    Sint32 count;
    Sint32 bytes;
    Sint32 pos;
    Sint32 limit;
    Sint32 reserved1;
    Sint32 samples;
    Sint32 whole_samples;
    Sint32 block_samples;
    Sint32 header_size;
    Sint32 encoding;
    Sint32 block_size;
    Sint32 bits;
    Sint32 channels;
    Sint32 rate;
    Sint32 total;
    Sint32 cutoff;
    Sint32 lead_in;
    Sint32 loops;
    Sint32 loop_start;
    Sint32 loop_start_offset;
    Sint32 loop_end;
    Sint32 loop_end_offset;
    ErrorFilter *filters[CHANNELS];
    Sint16 newer[CHANNELS];
    Sint16 older[CHANNELS];
    Sint16 pcm[CHANNELS][BLOCK_SAMPLES];
    Sint16 errors[CHANNELS][BLOCK_SAMPLES];
    Sint16 scaled[CHANNELS][BLOCK_SAMPLES];
    Sint16 decoded[CHANNELS][BLOCK_SAMPLES];
    Sint16 scale[CHANNELS];
    Float gain[CHANNELS];
    Uint8 block[CHANNELS][CODES_SIZE];
} Encoder;

int abs(int x);
unsigned long strlen(const char *text);
void *memset(void *dst, int value, unsigned long size);
void *memcpy(void *dst, const void *src, unsigned long size);
void ADXCRS_Lock(void);
void ADXCRS_Unlock(void);
void ADX_GetCoefficient(Sint32 cutoff, Sint32 rate, Sint16 *coef0, Sint16 *coef1);
Sint32 ADX_DecodeInfo(const Sint8 *header, Sint32 size, Sint16 *offset, Sint8 *encoding, Sint8 *bits,
                      Sint8 *block_size, Sint8 *channels, Sint32 *rate, Sint32 *total, Sint32 *block_samples);

Encoder adxsje_obj[ENCODERS];
DecodeFilter adxsje_iirflt_obj[FILTERS];
ErrorFilter adxsje_prdflt_obj[FILTERS];
static const char version_text[] = "ADXENC.DLL Ver.1.00 Jun 23 2000";
char *adxenc_build = "\nADXENC Ver.1.00 Build:Jun 23 2000 11:59:33\n";
static Sint32 max_scale = 0x1000;
static char *copyright = "(c)CRI";

Sint32 ADXSJE_GetVersion(void)
{
    return 0x100;
}

const char *ADXSJE_GetVerStr(void)
{
    return version_text;
}

Sint32 ADXSJE_GetInfo(Sint8 *header, Sint32 size, Sint32 *bits, Sint32 *channels, Sint32 *rate, Sint32 *total)
{
    Sint8 file_bits;
    Sint8 file_channels;
    Sint16 offset;
    Sint8 encoding;
    Sint8 block_size;
    Sint32 block_samples;
    Sint32 err;

    err = ADX_DecodeInfo(header, size, &offset, &encoding, &file_bits, &block_size, &file_channels, rate, total,
                         &block_samples);
    *channels = file_channels;
    *bits = file_bits;
    return err;
}

/* Writes big-endian values, as the 68000 has them. */
Sint32 adxsje_write68(void *data, Sint32 size, Sint32 count, Joint *sj)
{
    Chunk chunk;
    Sint32 i;
    Sint8 *dst;
    Sint32 *words;
    Sint32 *out_words;
    Sint16 *halves;
    Sint16 *out_halves;

    sj->funcs->get_chunk(sj, SJ_FREE, size * count, &chunk);
    if (chunk.len < size * count) {
        sj->funcs->unget_chunk(sj, SJ_FREE, &chunk);
        return 0;
    }
    dst = (Sint8 *)chunk.data;
    if (size == 4) {
        words = data;
        out_words = (Sint32 *)dst;
        for (i = 0; i < count; i++) {
            *out_words = SWAP_32(*words);
            words++;
            out_words++;
        }
    } else if (size == 2) {
        halves = data;
        out_halves = (Sint16 *)dst;
        for (i = 0; i < count; i++) {
            *out_halves = SWAP_16(*halves);
            halves++;
            out_halves++;
        }
    } else if (size == 1) {
        memcpy(dst, data, count);
    } else {
        for (;;) {
        }
    }
    sj->funcs->put_chunk(sj, SJ_DATA, &chunk);
    return count;
}

void iirflt_init(void)
{
    memset(adxsje_iirflt_obj, 0, sizeof(adxsje_iirflt_obj));
}

/* Original bug: nothing sets the used flag of the filter, so each call gives the first one. */
DecodeFilter *iirflt_create(void)
{
    DecodeFilter *filter;
    Sint32 i;

    for (i = 0; i < FILTERS; i++) {
        filter = &adxsje_iirflt_obj[i];
        if (filter->used == FALSE) {
            break;
        }
    }
    if (i < FILTERS) {
        return filter;
    }
    return NULL;
}

void iirflt_destroy(DecodeFilter *filter)
{
    if (filter != NULL) {
        filter->used = FALSE;
        memset(filter, 0, sizeof(*filter));
    }
}

void iirflt_set_coef(DecodeFilter *filter, Sint16 coef0, Sint16 coef1)
{
    filter->coef0 = coef0;
    filter->coef1 = coef1;
}

void iirflt_set_delay(DecodeFilter *filter, Sint16 newer, Sint16 older)
{
    filter->newer = newer;
    filter->older = older;
}

void iirflt_get_delay(DecodeFilter *filter, Sint16 *newer, Sint16 *older)
{
    *newer = filter->newer;
    *older = filter->older;
}

Sint32 iirflt_put_sig(DecodeFilter *filter, Sint32 error)
{
    Sint32 sample;

    if (filter != NULL) {
        sample = ((filter->coef0 * filter->newer >> COEF_BITS) + (filter->coef1 * filter->older >> COEF_BITS)) +
                 (Sint16)error;
        sample = MIN(MAX(sample, MIN_SAMPLE), MAX_SAMPLE);
        filter->older = filter->newer;
        filter->newer = sample;
        return sample;
    }
    return error;
}

ErrorFilter *pflt_create(Sint32 samples)
{
    DecodeFilter *decode;
    ErrorFilter *filter;
    Sint32 i;

    decode = iirflt_create();
    if (decode != NULL) {
        for (i = 0; i < FILTERS; i++) {
            filter = &adxsje_prdflt_obj[i];
            if (filter->used == FALSE) {
                break;
            }
        }
        filter->samples = samples;
        filter->decode = decode;
        if (i < FILTERS) {
            filter->used = TRUE;
            return filter;
        }
    }
    return NULL;
}

void pflt_destroy(ErrorFilter *filter)
{
    if (filter != NULL) {
        filter->used = FALSE;
        memset(filter, 0, sizeof(*filter));
    }
}

void pflt_set_coef(ErrorFilter *filter, Sint16 coef0, Sint16 coef1)
{
    filter->coef0 = coef0;
    filter->coef1 = coef1;
}

void pflt_calc_coef(ErrorFilter *filter, Sint32 cutoff, Sint32 rate)
{
    Sint16 coef0;
    Sint16 coef1;

    ADX_GetCoefficient((Sint16)cutoff, rate, &coef0, &coef1);
    pflt_set_coef(filter, coef0, coef1);
    iirflt_set_coef(filter->decode, coef0, coef1);
}

void pflt_set_delay(ErrorFilter *filter, Sint16 newer, Sint16 older)
{
    filter->newer = newer;
    filter->older = older;
}

/* Original bug: the first sample uses the filter before the check for NULL. */
void pflt_put_sig(ErrorFilter *filter, Sint32 i, Sint16 sample)
{
    Sint32 j;
    Sint32 value;
    Sint16 error;

    if (i == 0) {
        for (j = 0; j < filter->samples; j++) {
            filter->errors[j] = 0;
        }
        filter->peak = 0;
    }
    if (filter == NULL) {
        return;
    }
    value = sample - (filter->coef0 * filter->newer >> COEF_BITS) - (filter->coef1 * filter->older >> COEF_BITS);
    filter->errors[i] = error = CLIP_SAMPLE(value);
    if (abs(error) > filter->peak) {
        filter->peak = abs(error);
    }
    filter->older = filter->newer;
    filter->newer = sample;
}

void pflt_calc_gain(ErrorFilter *filter)
{
    Sint32 scale;

    scale = ((filter->peak - 1) / MAX_CODE) + 1;
    filter->scale = MAX(MIN(scale, max_scale), 1);
    filter->gain = (Float)MAX_SAMPLE / filter->peak;
}

Sint32 pflt_get_rsig(ErrorFilter *filter, Sint32 i)
{
    if (filter == NULL) {
        return 0;
    }
    return filter->errors[i];
}

Sint32 pflt_get_rsig_q(ErrorFilter *filter, Sint32 i)
{
    if (filter == NULL) {
        return 0;
    }
    return filter->codes[i];
}

void pflt_set_rsig_q(ErrorFilter *filter, Sint32 i, Sint8 code)
{
    filter->codes[i] = code;
}

Sint32 adxsje_get_pcm_data(Encoder *encoder, Sint32 pos, Sint32 count, Sint16 **out)
{
    Sint32 channel;
    Sint32 samples;
    Joint **inputs;
    Chunk chunk;

    (void)pos;
    inputs = encoder->inputs;
    for (channel = 0; channel < encoder->channels; channel++) {
        samples = inputs[channel]->funcs->count(inputs[channel], SJ_DATA) / sizeof(Sint16);
        if (samples < count) {
            return 0;
        }
    }
    for (channel = 0; channel < encoder->channels; channel++) {
        for (samples = 0; samples < count;) {
            inputs[channel]->funcs->get_chunk(inputs[channel], SJ_DATA, count * sizeof(Sint16), &chunk);
            memcpy(&out[channel][samples], chunk.data, chunk.len);
            samples += chunk.len / sizeof(Sint16);
            inputs[channel]->funcs->put_chunk(inputs[channel], SJ_FREE, &chunk);
        }
    }
    return samples;
}

/* The first pass finds the peak error of the block. The second pass predicts from the decoded samples. */
Sint32 adxsje_calc_rsig(Encoder *encoder, Sint32 channel)
{
    ErrorFilter *filter;
    DecodeFilter *decode;
    Sint32 i;
    Sint16 pcm;
    Sint16 newer;
    Sint16 older;
    Sint16 error;
    Sint32 value;
    Sint32 code;

    filter = encoder->filters[channel];
    decode = filter->decode;
    pflt_set_delay(filter, encoder->newer[channel], encoder->older[channel]);
    for (i = 0; i < encoder->block_samples; i++) {
        pflt_put_sig(filter, i, encoder->pcm[channel][i]);
    }
    pflt_calc_gain(filter);
    iirflt_set_delay(filter->decode, encoder->newer[channel], encoder->older[channel]);
    for (i = 0; i < encoder->block_samples; i++) {
        pcm = encoder->pcm[channel][i];
        iirflt_get_delay(decode, &newer, &older);
        pflt_set_delay(filter, newer, older);
        pflt_put_sig(filter, i, pcm);
        value = pflt_get_rsig(filter, i);
        error = value;
        value = error * filter->gain;
        code = ((((error = CLIP_SAMPLE(value)) < 0) ? 1 : 0) ? error - HALF_STEP : error + HALF_STEP) / CODE_STEP;
        code = CLIP_CODE(code);
        pflt_set_rsig_q(filter, i, code);
        /* This form gives the original registers. */
        do {
            code = code * filter->scale;
            continue;
        } while (0);
        iirflt_put_sig(filter->decode, CLIP_SAMPLE(code));
    }
    return 0;
}

void adxsje_set_rsig(Encoder *encoder, Sint32 channel)
{
    Sint16 *errors;
    Sint16 *scaled;
    Sint16 *decoded;
    Uint8 *block;
    Sint32 byte_codes;
    ErrorFilter *filter;
    Sint32 pos;
    Sint32 number;
    Sint32 i;
    Sint32 error;
    Sint32 level;
    Sint32 value;
    Sint8 code;
    Sint32 clipped;

    errors = encoder->errors[channel];
    scaled = encoder->scaled[channel];
    decoded = encoder->decoded[channel];
    block = encoder->block[channel];
    byte_codes = 8 / encoder->bits;
    filter = encoder->filters[channel];
    for (pos = -1, i = 0; i < encoder->block_samples; i++) {
        errors[i] = pflt_get_rsig(filter, i);
        error = errors[i];
        error = error * filter->gain, clipped = CLIP_SAMPLE(error);
        scaled[i] = clipped;
        level = (scaled[i] < 0) ? (clipped - HALF_STEP) / CODE_STEP : (clipped + HALF_STEP) / CODE_STEP;
        code = CLIP_CODE(level);
        value = code * filter->scale * filter->gain;
        value = CLIP_SAMPLE(value);
        decoded[i] = value;
        if (i % byte_codes == 0) {
            block[++pos] = 0;
            number = 1;
        }
        code = (Uint8)(code << (8 - encoder->bits)) >> (8 - encoder->bits);
        (void)encoder->bits;
        block[pos] |= code << ((byte_codes - number) * encoder->bits);
        number++;
    }
}

Sint32 adxsje_encode_blk(Encoder *encoder)
{
    Sint16 newer;
    Sint16 older;
    Sint32 pos;
    Sint16 *pcm[CHANNELS];
    Sint32 count;
    Sint32 channel;
    ErrorFilter *filter;
    DecodeFilter *decode;

    pcm[0] = encoder->pcm[0];
    pcm[1] = encoder->pcm[1];
    pos = encoder->pos;
    count = MIN(encoder->block_samples, encoder->samples - encoder->pos);
    if (adxsje_get_pcm_data(encoder, pos, count, pcm) == 0) {
        return 0;
    }
    if (count < encoder->block_samples) {
        for (channel = 0; channel < encoder->channels; channel++) {
            if (pcm[channel] != NULL) {
                memset(&pcm[channel][count], 0, (encoder->block_samples - count) * sizeof(Sint16));
            }
        }
    }
    encoder->pos += encoder->block_samples;
    for (channel = 0; channel < encoder->channels; channel++) {
        adxsje_calc_rsig(encoder, channel);
        filter = encoder->filters[channel];
        decode = filter->decode;
        encoder->scale[channel] = filter->scale;
        encoder->gain[channel] = filter->gain;
        iirflt_get_delay(decode, &newer, &older);
        encoder->newer[channel] = newer;
        encoder->older[channel] = older;
        adxsje_set_rsig(encoder, channel);
    }
    return encoder->block_samples;
}

Sint32 adxsje_output_sdata(Encoder *encoder)
{
    Joint *output;
    Sint32 channel;
    Sint32 size;
    Sint16 scale;
    Sint8 byte;

    output = encoder->output;
    for (channel = 0, size = 0; channel < encoder->channels; channel++) {
        scale = 0;
        scale |= encoder->scale[channel] - 1;
        byte = scale >> 8;
        adxsje_write68(&byte, 1, 1, output);
        byte = scale;
        adxsje_write68(&byte, 1, 1, output);
        adxsje_write68(encoder->block[channel], 1, CODES_SIZE, output);
        size += BLOCK_SIZE;
    }
    return size;
}

Sint32 adxsje_encode_data(Encoder *encoder)
{
    Joint *output;
    Sint32 size;
    Sint32 blocks;

    size = 0;
    output = encoder->output;
    do {
        blocks = output->funcs->count(output, SJ_FREE) / BLOCK_SIZE / encoder->channels;
        if (blocks <= 0) {
            break;
        }
        if (adxsje_encode_blk(encoder) == 0) {
            break;
        }
        blocks = adxsje_output_sdata(encoder);
        size += blocks;
    } while (encoder->pos < encoder->samples);
    return size;
}

/* A sound with a loop gets an end mark that fills its last sector. */
Sint32 adxsje_write_end_code(Encoder *encoder)
{
    Joint *output;
    Sint32 size;
    Sint32 rest;
    Sint32 pos;
    Sint32 room;
    Sint32 i;
    Sint16 half;
    Sint8 zero;

    output = encoder->output;
    pos = encoder->pos;
    if (encoder->loops <= 0) {
        size = encoder->block_size;
    } else {
        size = ((encoder->block_size + pos + SECTOR - 1) / SECTOR * SECTOR) - pos;
    }
    rest = size - OFFSET_BASE;
    room = output->funcs->count(output, SJ_FREE);
    if (room < size) {
        return 0;
    }
    half = (Sint16)END_MARK;
    adxsje_write68(&half, 2, 1, output);
    half = rest;
    adxsje_write68(&half, 2, 1, output);
    zero = 0;
    for (i = 0; i < rest; i++) {
        adxsje_write68(&zero, 1, 1, output);
    }
    return size;
}

Sint32 adxsje_output_header(Encoder *encoder, Joint *sj)
{
    Sint32 word;
    Sint16 half;
    Sint8 byte;
    Sint32 text_size;
    Sint32 size;
    Sint32 i;
    Sint32 header_size;
    Joint *output;

    text_size = strlen(copyright);
    output = sj;
    half = (Sint16)ADX_MARK;
    if (adxsje_write68(&half, 2, 1, output) != 1) {
        goto failed;
    }
    half = encoder->header_size;
    if (adxsje_write68(&half, 2, 1, output) != 1) {
        goto failed;
    }
    byte = encoder->encoding;
    if (adxsje_write68(&byte, 1, 1, output) != 1) {
        goto failed;
    }
    byte = encoder->block_size;
    if (adxsje_write68(&byte, 1, 1, output) != 1) {
        goto failed;
    }
    byte = encoder->bits;
    if (adxsje_write68(&byte, 1, 1, output) != 1) {
        goto failed;
    }
    byte = encoder->channels;
    if (adxsje_write68(&byte, 1, 1, output) != 1) {
        goto failed;
    }
    word = encoder->rate;
    if (adxsje_write68(&word, 4, 1, output) != 1) {
        goto failed;
    }
    word = encoder->total;
    if (adxsje_write68(&word, 4, 1, output) != 1) {
        goto failed;
    }
    half = encoder->cutoff;
    if (adxsje_write68(&half, 2, 1, output) != 1) {
        goto failed;
    }
    byte = VERSION;
    if (adxsje_write68(&byte, 1, 1, output) != 1) {
        goto failed;
    }
    byte = REVISION;
    if (adxsje_write68(&byte, 1, 1, output) != 1) {
        goto failed;
    }
    size = INFO_SIZE;
    if (encoder->loops > 0) {
        half = encoder->lead_in;
        if (adxsje_write68(&half, 2, 1, output) != 1) {
            goto failed;
        }
        size += 2;
        half = encoder->loops;
        if (adxsje_write68(&half, 2, 1, output) != 1) {
            goto failed;
        }
        size += 2;
        for (i = 0; i < encoder->loops; i++) {
            half = i;
            if (adxsje_write68(&half, 2, 1, output) != 1) {
                goto failed;
            }
            size += 2;
            half = LOOP_TYPE;
            if (adxsje_write68(&half, 2, 1, output) != 1) {
                goto failed;
            }
            size += 2;
            word = encoder->loop_start;
            if (adxsje_write68(&word, 4, 1, output) != 1) {
                goto failed;
            }
            size += 4;
            word = encoder->loop_start_offset;
            if (adxsje_write68(&word, 4, 1, output) != 1) {
                goto failed;
            }
            size += 4;
            word = encoder->loop_end;
            if (adxsje_write68(&word, 4, 1, output) != 1) {
                goto failed;
            }
            size += 4;
            word = encoder->loop_end_offset;
            if (adxsje_write68(&word, 4, 1, output) != 1) {
                goto failed;
            }
            size += 4;
        }
    }
    byte = 0;
    header_size = encoder->header_size;
    for (; size < header_size - text_size; size++) {
        if (adxsje_write68(&byte, 1, 1, output) != 1) {
            goto failed;
        }
    }
    if (adxsje_write68(copyright, 1, text_size, output) != text_size) {
        goto failed;
    }
    size += text_size;
    return size;
failed:
    return 0;
}

/* Moves the loop so that it starts on a block and on a sector. The silence before the sound gets longer for that. */
void adxsje_adjust_hdinfo_size(Encoder *encoder)
{
    Sint32 size;
    Sint32 value;
    Sint32 offset;

    size = strlen(copyright) + INFO_SIZE;
    if (encoder->encoding == ADX_ENCODING || encoder->encoding == ADX_ENCODING + 1) {
        size += 4;
    }
    if (encoder->loops > 0) {
        value = encoder->loop_start % encoder->block_samples;
        size += 6;
        if (value != 0) {
            value = encoder->block_samples - value;
            encoder->samples += value - encoder->lead_in;
            encoder->loop_start += value - encoder->lead_in;
            encoder->loop_end += value - encoder->lead_in;
            encoder->lead_in = value;
        }
        size += encoder->loops * LOOP_ENTRY_SIZE;
        for (;;) {
            if (encoder->loop_start % encoder->block_samples != 0) {
                for (;;) {
                }
            }
            value = encoder->loop_start / encoder->block_samples * encoder->channels;
            offset = ((((value * encoder->block_size) + size) / SECTOR) + 1) * SECTOR;
            encoder->loop_start_offset = offset;
            size = encoder->loop_start_offset - (value * encoder->block_size);
            value = size % HEADER_ALIGN;
            if (value == 0) {
                break;
            }
            if (value % 2 != 0) {
                for (;;) {
                }
            }
            encoder->lead_in += encoder->block_samples;
            encoder->samples += encoder->block_samples;
            encoder->loop_start += encoder->block_samples;
            encoder->loop_end += encoder->block_samples;
        }
        value = ((((encoder->loop_end - 1) / encoder->block_samples) + 1) * encoder->channels * encoder->block_size) +
                size;
        encoder->loop_end_offset = value;
        if (size - OFFSET_BASE < CUTOFF_SIZE - OFFSET_BASE) {
            for (;;) {
            }
        }
    } else {
        size = (size + HEADER_ALIGN - 1) / HEADER_ALIGN * HEADER_ALIGN;
        value = MAX(size - OFFSET_BASE, CUTOFF_SIZE - OFFSET_BASE);
    }
    encoder->whole_samples = (((encoder->total - 1) / encoder->block_samples) + 1) * encoder->block_samples;
}

void ADXSJE_Init(void)
{
    memset(adxsje_obj, 0, sizeof(adxsje_obj));
}

void ADXSJE_Finish(void)
{
    memset(adxsje_obj, 0, sizeof(adxsje_obj));
}

Encoder *ADXSJE_Create(Sint32 max_channels, Joint **inputs, Joint *output)
{
    Encoder *encoder;
    Sint32 text_size;
    Sint32 i;
    Sint32 channel;

    text_size = strlen(copyright);
    for (i = 0; i < ENCODERS; i++) {
        if (adxsje_obj[i].used == FALSE) {
            break;
        }
    }
    if (i == ENCODERS) {
        return NULL;
    }
    encoder = &adxsje_obj[i];
    encoder->max_channels = max_channels;
    for (channel = 0; channel < max_channels; channel++) {
        encoder->inputs[channel] = inputs[channel];
    }
    encoder->output = output;
    encoder->status = STOPPED;
    encoder->count = 0;
    encoder->bytes = 0;
    encoder->pos = 0;
    encoder->limit = NO_LIMIT;
    encoder->header_size = text_size + (INFO_SIZE + OFFSET_BASE);
    encoder->header_size = (encoder->header_size + HEADER_ALIGN - 1) / HEADER_ALIGN * HEADER_ALIGN;
    encoder->header_size = MAX(encoder->header_size - OFFSET_BASE, CUTOFF_SIZE - OFFSET_BASE);
    encoder->encoding = ADX_ENCODING;
    encoder->channels = max_channels;
    encoder->rate = DEFAULT_RATE;
    encoder->bits = DEFAULT_BITS;
    encoder->block_size = BLOCK_SIZE;
    encoder->block_samples = (encoder->block_size - SCALE_SIZE) * 8 / encoder->bits;
    encoder->total = NO_LIMIT;
    encoder->cutoff = DEFAULT_CUTOFF;
    encoder->lead_in = 0;
    encoder->loops = 0;
    encoder->loop_start = 0;
    encoder->loop_start_offset = 0;
    encoder->loop_end = 0;
    encoder->loop_end_offset = 0;
    encoder->reserved1 = 0;
    encoder->samples = 0;
    encoder->whole_samples = (((encoder->total - 1) / encoder->block_samples) + 1) * encoder->block_samples;
    encoder->filters[0] = pflt_create(encoder->block_samples);
    encoder->filters[1] = pflt_create(encoder->block_samples);
    encoder->used = TRUE;
    return encoder;
}

/* Original bug: this clears only the four flags at the start of the encoder. */
void ADXSJE_Destroy(Encoder *encoder)
{
    if (encoder == NULL) {
        return;
    }
    ADXCRS_Lock();
    if (encoder->filters[0] != NULL) {
        pflt_destroy(encoder->filters[0]);
    }
    if (encoder->filters[1] != NULL) {
        pflt_destroy(encoder->filters[1]);
    }
    memset(encoder, 0, (Uint32)&((Encoder *)0)->inputs);
    ADXCRS_Unlock();
}

Sint32 ADXSJE_GetStat(Encoder *encoder)
{
    return encoder->status;
}

void ADXSJE_Start(Encoder *encoder)
{
    encoder->count = 0;
    encoder->bytes = 0;
    encoder->pos = 0;
    encoder->ending = FALSE;
    encoder->status = READY;
}

void ADXSJE_Stop(Encoder *encoder)
{
    encoder->ending = TRUE;
}

void ADXSJE_SetSfreq(Encoder *encoder, Sint32 rate)
{
    encoder->rate = rate;
}

void ADXSJE_SetHdInfoSize(Encoder *encoder, Sint32 size)
{
    encoder->header_size = size;
}

void ADXSJE_SetNumChan(Encoder *encoder, Sint32 channels)
{
    encoder->channels = channels;
}

void ADXSJE_SetOutBps(Encoder *encoder, Sint32 bits)
{
    encoder->bits = bits;
}

void ADXSJE_SetBlkSmpl(Encoder *encoder, Sint32 samples)
{
    encoder->block_samples = samples;
    if (encoder->filters[0] != NULL) {
        pflt_destroy(encoder->filters[0]);
    }
    encoder->filters[0] = pflt_create(encoder->block_samples);
    if (encoder->filters[1] != NULL) {
        pflt_destroy(encoder->filters[1]);
    }
    encoder->filters[1] = pflt_create(encoder->block_samples);
}

void ADXSJE_SetBlkLen(Encoder *encoder, Sint32 size)
{
    encoder->block_size = size;
}

void ADXSJE_SetTotalNumSmpl(Encoder *encoder, Sint32 samples)
{
    encoder->samples = samples;
    encoder->total = samples;
}

void ADXSJE_SetCof(Encoder *encoder, Sint32 cutoff)
{
    encoder->cutoff = cutoff;
}

void ADXSJE_SetNumLoop(Encoder *encoder, Sint32 loops)
{
    encoder->loops = loops;
}

void ADXSJE_SetLpInsNsmpl(Encoder *encoder, Sint32 samples)
{
    encoder->lead_in = samples;
}

void ADXSJE_SetLpStartPos(Encoder *encoder, Sint32 pos)
{
    encoder->loop_start = pos;
}

void ADXSJE_SetLpStartOfst(Encoder *encoder, Sint32 offset)
{
    encoder->loop_start_offset = offset;
}

void ADXSJE_SetLpEndPos(Encoder *encoder, Sint32 pos)
{
    encoder->loop_end = pos;
}

void ADXSJE_SetLpEndOfst(Encoder *encoder, Sint32 offset)
{
    encoder->loop_end_offset = offset;
}

void ADXSJE_SetConfigSfa(Encoder *encoder, Sint32 channels, Sint32 rate, Sint32 samples)
{
    ADXSJE_SetNumChan(encoder, channels);
    ADXSJE_SetSfreq(encoder, rate);
    ADXSJE_SetTotalNumSmpl(encoder, samples);
    ADXSJE_SetHdInfoSize(encoder, SFA_HEADER_SIZE);
}

Sint32 ADXSJE_GetEncDtLen(Encoder *encoder)
{
    return encoder->bytes;
}

Sint32 ADXSJE_GetEncNumSmpl(Encoder *encoder)
{
    return encoder->pos;
}

void ADXSJE_SetEncPos(Encoder *encoder, Sint32 pos)
{
    encoder->pos = pos;
}

Sint32 ADXSJE_GetEncPos(Encoder *encoder)
{
    return encoder->pos;
}

void ADXSJE_SetInSj(Encoder *encoder, Sint32 channel, Joint *sj)
{
    if (channel >= 0 && channel < CHANNELS) {
        encoder->inputs[channel] = sj;
    }
}

void ADXSJE_SetOutSj(Encoder *encoder, Joint *sj)
{
    encoder->output = sj;
}

void adxsje_encode_prep(Encoder *encoder)
{
    Sint32 size;
    Sint32 channel;

    if ((size = adxsje_output_header(encoder, encoder->output)) == 0) {
        return;
    }
    encoder->bytes += size;
    for (channel = 0; channel < encoder->channels; channel++) {
        pflt_calc_coef(encoder->filters[channel], encoder->cutoff, encoder->rate);
    }
    encoder->status = RUNNING;
}

void adxsje_encode_exec(Encoder *encoder)
{
    Sint32 size;

top:
    if (encoder->ending == FALSE) {
        /* This form gives the original registers. */
        do {
            if ((size = adxsje_encode_data(encoder)) == 0) {
                return;
            }
            encoder->bytes += size;
            if (encoder->pos >= encoder->samples) {
                encoder->ending = TRUE;
                goto top;
            }
        } while (1);
    }
    if (adxsje_write_end_code(encoder) > 0) {
        encoder->status = DONE;
    }
}

void ADXSJE_ExecHndl(Encoder *encoder)
{
    if (encoder->status == READY) {
        adxsje_encode_prep(encoder);
    } else if (encoder->status == RUNNING) {
        adxsje_encode_exec(encoder);
    }
}

void ADXSJE_ExecServer(void)
{
    Encoder *encoder;
    Sint32 i;

    for (i = 0; i < ENCODERS; i++) {
        encoder = &adxsje_obj[i];
        if (encoder->used == TRUE) {
            ADXSJE_ExecHndl(encoder);
        }
    }
}
