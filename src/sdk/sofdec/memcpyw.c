/* CRI utility: word copy, 16 words per block after the odd ones. */
typedef short Sint16;
typedef unsigned long Uint32;

#define COPY4(at) \
    a = *src++; \
    b = *src++; \
    c = *src++; \
    d = *src++; \
    dst[(at)] = a; \
    dst[(at) + 1] = b; \
    dst[(at) + 2] = c; \
    dst[(at) + 3] = d

void UTY_MemcpyWord(Sint16 *dst, const Sint16 *src, Uint32 count)
{
    Uint32 left;
    Uint32 blocks;
    register Sint16 a, b, c, d;

    left = (count & 15) + 1;
    while (--left) {
        *dst++ = *src++;
    }
    blocks = (count >> 4) + 1;
    while (--blocks) {
        COPY4(0);
        COPY4(4);
        COPY4(8);
        COPY4(12);
        dst += 16;
    }
}
