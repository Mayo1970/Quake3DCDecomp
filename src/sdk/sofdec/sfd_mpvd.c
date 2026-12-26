/* CRI SFD: checks that a video sequence header has usable fields. */
#define FALSE 0
#define TRUE 1
#define SEQUENCE_HEADER 64

typedef unsigned char Uint8;
typedef long Sint32;
typedef unsigned long Uint32;
typedef Sint32 Bool;

Sint32 MPV_CheckDelim(const Uint8 *data);
static Sint32 sfmpvd_ReadParPr(const Uint8 *data, Sint32 size, Sint32 *aspect, Sint32 *rate);
static Sint32 sfmpvd_ReadBrMb(const Uint8 *data, Sint32 size, Sint32 *bit_rate, Sint32 *marker);

Bool SFMPVD_IsShc(Uint8 *data, Sint32 size)
{
    Sint32 bit_rate;
    Sint32 marker;
    Sint32 aspect;
    Sint32 rate;

    if (MPV_CheckDelim(data) != SEQUENCE_HEADER) {
        return FALSE;
    }
    /* A header that is cut short passes, because the rest of it isn't there to check. */
    if (sfmpvd_ReadParPr(data, size, &aspect, &rate) != 0) {
        return TRUE;
    }
    if (aspect == 0) {
        return FALSE;
    }
    if (rate == 0) {
        return FALSE;
    }
    if (sfmpvd_ReadBrMb(data, size, &bit_rate, &marker) != 0) {
        return TRUE;
    }
    if (bit_rate == 0) {
        return FALSE;
    }
    if (marker == 0) {
        return FALSE;
    }
    return TRUE;
}

static Sint32 sfmpvd_ReadParPr(const Uint8 *data, Sint32 size, Sint32 *aspect, Sint32 *rate)
{
    Uint32 codes;

    if (size < 8) {
        return -1;
    }
    data += 7;
    codes = *data;
    *aspect = (codes >> 4) & 15;
    *rate = codes & 15;
    return 0;
}

static Sint32 sfmpvd_ReadBrMb(const Uint8 *data, Sint32 size, Sint32 *bit_rate, Sint32 *marker)
{
    const Uint8 *p = data;
    Uint32 bits;

    if (size < 11) {
        return -1;
    }
    p += 8;
    bits = *p++;
    bits <<= 8;
    bits |= *p++;
    bits <<= 8;
    bits |= *p;
    /* Original bug: the 18-bit rate loses bit 16 to this mask; 0x3ffff would keep it. */
    *bit_rate = (bits >> 6) & 0x2ffff;
    *marker = (bits >> 5) & 1;
    return 0;
}
