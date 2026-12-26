/* ADX: reads the header of an ADX file and makes the coefficients of its filter. */
#define ADX_MARK 0x8000
#define ADX_MARK_SWAPPED 0x80
#define END_MARK 0x8001
#define INFO_SIZE 16
#define CUTOFF_SIZE 18
#define LOOP_SIZE 48
/* The offset in the header counts from the byte after it. */
#define OFFSET_BASE 4
#define NOT_FOUND 0x7fffffff
#define TWO_PI 6.283185307
#define SWAP_16(x) ((((x) >> 8) & 0xff) | (((x) << 8) & 0xff00))
#define SWAP_32(x) ((Uint8)((x) >> 24) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) | ((x) << 24))
#define HEADER(p) ((const Header *)(p))

typedef signed char Sint8;
typedef unsigned char Uint8;
typedef short Sint16;
typedef unsigned short Uint16;
typedef long Sint32;
typedef unsigned long Uint32;
typedef float Float;
typedef Sint32 Bool;

/* All the fields are big-endian. */
typedef struct {
    Uint16 mark;
    Sint16 offset;
    Sint8 encoding;
    Sint8 block_size;
    Sint8 bits;
    Sint8 channels;
    Sint32 rate;
    Sint32 total;
    Uint16 cutoff;
    Sint8 version;
    Sint8 revision;
    Sint16 lead_in;
    Sint16 loops;
    Sint16 loop_number;
    Sint16 loop_type;
    Sint32 loop_start;
    Sint32 loop_start_offset;
    Sint32 loop_end;
    Sint32 loop_end_offset;
} Header;

float _builtin_sqrtf(float x);
double cos(double x);

void ADX_GetCoefficient(Sint32 cutoff, Sint32 rate, Sint16 *coef0, Sint16 *coef1)
{
    Float a;
    Float b;
    Float c;

    a = _builtin_sqrtf(2.0F) - cos(TWO_PI * cutoff / rate);
    b = _builtin_sqrtf(2.0F) - 1.0;
    c = (a - _builtin_sqrtf((a + b) * (a - b))) / b;
    *coef0 = (Sint16)(c * 8192.0);
    *coef1 = (Sint16)(-(c * c * 4096.0));
}

Sint32 ADX_FindHeader(const Sint8 *data, Sint32 size, Sint16 *offset)
{
    register Sint32 pos;
    Sint32 found = NOT_FOUND;
    Sint32 mark;

    for (pos = 0; pos < size - 1; pos += 2) {
        mark = *(const Sint16 *)(data + pos);
        if (mark == ADX_MARK_SWAPPED) {
            if (pos < found) {
                found = pos;
            }
            break;
        }
    }
    if (found != NOT_FOUND) {
        *offset = found;
        return 0;
    } else {
        *offset = 0;
        return -1;
    }
}

Sint32 ADX_DecodeInfo(const Sint8 *header, Sint32 size, Sint16 *offset, Sint8 *encoding, Sint8 *bits,
                      Sint8 *block_size, Sint8 *channels, Sint32 *rate, Sint32 *total, Sint32 *block_samples)
{
    const Sint8 *data = header;
    Uint16 mark;
    Sint32 pos;

    if (size < INFO_SIZE) {
        return -1;
    }
    mark = SWAP_16(HEADER(header)->mark);
    if (mark != ADX_MARK) {
        return -2;
    }
    *offset = SWAP_16(HEADER(data)->offset) + OFFSET_BASE;
    pos = 4;
    *encoding = data[pos++];
    *block_size = data[pos++];
    *bits = data[pos++];
    *channels = data[pos++];
    *rate = SWAP_32(*(const Sint32 *)(data + pos));
    pos += 4;
    *total = SWAP_32(*(const Sint32 *)(data + pos));
    *block_samples = (*block_size - 2) * 8 / *bits;
    return 0;
}

Sint32 ADX_DecodeInfoExADPCM2(const Sint8 *header, Sint32 size, Sint16 *cutoff)
{
    Sint32 offset;
    Uint16 mark;

    if (size < CUTOFF_SIZE) {
        return -1;
    }
    mark = SWAP_16(HEADER(header)->mark);
    if (mark != ADX_MARK) {
        return -2;
    }
    offset = SWAP_16(HEADER(header)->offset);
    if (offset < CUTOFF_SIZE - OFFSET_BASE) {
        return -1;
    }
    *cutoff = SWAP_16(HEADER(header)->cutoff);
    return 0;
}

Sint32 ADX_DecodeInfoExLoop(const Sint8 *header, Sint32 size, Sint32 *lead_in, Sint16 *loops, Sint16 *type,
                            Sint32 *start, Sint32 *start_offset, Sint32 *end, Sint32 *end_offset)
{
    Sint32 offset;
    Uint16 mark;

    *loops = 0;
    offset = LOOP_SIZE;
    if (size < offset) {
        return -1;
    }
    mark = SWAP_16(HEADER(header)->mark);
    if (mark != ADX_MARK) {
        return -2;
    }
    offset = SWAP_16(HEADER(header)->offset);
    if (offset < LOOP_SIZE - OFFSET_BASE) {
        return -1;
    }
    *lead_in = SWAP_16(HEADER(header)->lead_in);
    *loops = SWAP_16(HEADER(header)->loops);
    if (*loops != 1) {
        return -2;
    }
    *type = SWAP_16(HEADER(header)->loop_type);
    *start = SWAP_32(HEADER(header)->loop_start);
    *start_offset = SWAP_32(HEADER(header)->loop_start_offset);
    *end = SWAP_32(HEADER(header)->loop_end);
    *end_offset = SWAP_32(HEADER(header)->loop_end_offset);
    return 0;
}

Sint32 ADX_DecodeEnd(const Sint8 *data, Sint32 size, Sint16 *offset)
{
    Uint16 mark;
    const Sint8 *header = data;

    if (size < INFO_SIZE) {
        return -1;
    }
    mark = SWAP_16(HEADER(data)->mark);
    if (mark != END_MARK) {
        return -2;
    }
    *offset = SWAP_16(HEADER(header)->offset) + OFFSET_BASE;
    return 0;
}
