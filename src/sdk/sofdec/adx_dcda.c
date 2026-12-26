/* ADX: expands the blocks of a stereo sound. The left and right blocks alternate. */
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

/* The result is the number of whole blocks before the end mark. */
Sint32 ADX_DecodeSteFloat(Sint8 *data, Sint32 blocks, Sint16 *left, Sint16 *left_history, Sint16 *right,
                          Sint16 *right_history, Sint16 k0, Sint16 k1)
{
    int pair;
    int before_right;
    int before_left;
    Float delta;
    Uint8 *in;
    Float x;
    Float left_newer;
    Float coef1;
    Float gain;
    Float right_newer;
    Float left_older;
    int code;
    Float coef0;
    int scale;
    int i;
    Float right_older;
    register int sample;

    in = (Uint8 *)data;
    left_newer = TO_FIXED(left_history[0]);
    left_older = TO_FIXED(left_history[1]);
    right_newer = TO_FIXED(right_history[0]);
    right_older = TO_FIXED(right_history[1]);
    coef0 = TO_COEF(k0);
    coef1 = TO_COEF(k1);
    for (pair = 0, before_right = 1, before_left = 0; pair < blocks / 2;
         pair++, before_right = before_right + 2, before_left += 2) {
        scale = SWAP_16(*(Sint16 *)in);
        if ((Sint16)scale & SCALE_END) {
            return before_left;
        }
        gain = (Float)(((Sint16)scale & SCALE_MASK) + 1);
        in += 2;
        for (i = 0; i < BLOCK_CODES; i += 2) {
            code = *in++;
            delta = AdxQtblFloat0[code];
            x = (coef0 * left_newer) + (coef1 * left_older) + (gain * delta);
            left_older = left_newer;
            left_newer = x;
            sample = (int)x;
            *left++ = TO_SAMPLE(sample);
            delta = AdxQtblFloat1[code];
            x = (coef0 * left_newer) + (coef1 * left_older) + (gain * delta);
            left_older = left_newer;
            left_newer = x;
            sample = (int)x;
            *left++ = TO_SAMPLE(sample);
        }
        scale = SWAP_16(*(Sint16 *)in);
        if ((Sint16)scale & SCALE_END) {
            return before_right;
        }
        gain = (Float)(((Sint16)scale & SCALE_MASK) + 1);
        in += 2;
        for (i = 0; i < BLOCK_CODES; i += 2) {
            code = *in++;
            delta = AdxQtblFloat0[code];
            x = (coef0 * right_newer) + (coef1 * right_older) + (gain * delta);
            right_older = right_newer;
            right_newer = x;
            sample = (int)x;
            *right++ = TO_SAMPLE(sample);
            delta = AdxQtblFloat1[code];
            x = (coef0 * right_newer) + (coef1 * right_older) + (gain * delta);
            right_older = right_newer;
            right_newer = x;
            sample = (int)x;
            *right++ = TO_SAMPLE(sample);
        }
    }
    left_history[0] = TO_SAMPLE((int)left_newer);
    left_history[1] = TO_SAMPLE((int)left_older);
    right_history[0] = TO_SAMPLE((int)right_newer);
    right_history[1] = TO_SAMPLE((int)right_older);
    return blocks;
}
