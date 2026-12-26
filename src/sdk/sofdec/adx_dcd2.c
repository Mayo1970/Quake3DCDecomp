/* ADX: expands the blocks of a mono sound. */
#define BLOCK_CODES 32
#define SCALE_END 0x8000
#define SCALE_MASK 0x1fff
#define SWAP_16(x) ((((x) >> 8) & 0xff) | (((x) << 8) & ~0xff))
/* A sample keeps 16 bits of fraction. A coefficient has 12. */
#define ONE 65536.0F
#define TO_FIXED(x) ((Float)((x) << 16))
#define TO_COEF(x) ((Float)((x) << 4) / ONE)
#define TO_SAMPLE(x) ((x) >> 16)

typedef signed char Sint8;
typedef unsigned char Uint8;
typedef short Sint16;
typedef unsigned short Uint16;
typedef long Sint32;
typedef unsigned long Uint32;
typedef float Float;
typedef Sint32 Bool;

/* The sample values of the high and the low half of a byte. */
extern const float AdxQtblFloat0[256];
extern const float AdxQtblFloat1[256];

/* Each block has a scale and 32 codes of 4 bits. The filter predicts a sample from the two before it. */
Sint32 ADX_DecodeMono2(Sint8 *data, Sint32 blocks, Sint16 *out, Sint16 *history, Sint16 k0, Sint16 k1)
{
    Uint8 *in;
    int block;
    Sint16 scale;
    int i;
    register int code;
    register int sample;
    register Float coef0;
    register Float coef1;
    register Float newer;
    register Float older;
    register Float gain;
    register Float delta;
    register Float x;

    in = (Uint8 *)data;
    newer = TO_FIXED(history[0]);
    older = TO_FIXED(history[1]);
    coef0 = TO_COEF(k0);
    coef1 = TO_COEF(k1);
    for (block = 0; block < blocks; block++) {
        scale = SWAP_16(*(Sint16 *)in);
        if (scale & SCALE_END) {
            return block;
        }
        gain = (Float)((scale & SCALE_MASK) + 1);
        in += 2;
        for (i = 0; i < BLOCK_CODES; i += 2) {
            code = *in++;
            delta = AdxQtblFloat0[code];
            x = (coef0 * newer) + (coef1 * older) + (gain * delta);
            older = newer;
            newer = x;
            sample = (int)x;
            *out++ = TO_SAMPLE(sample);
            delta = AdxQtblFloat1[code];
            x = (coef0 * newer) + (coef1 * older) + (gain * delta);
            older = newer;
            newer = x;
            sample = (int)x;
            *out++ = TO_SAMPLE(sample);
        }
    }
    history[0] = TO_SAMPLE((int)newer);
    history[1] = TO_SAMPLE((int)older);
    return blocks;
}
