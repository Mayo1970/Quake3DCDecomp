/* NexGen MD5 (0xcdd6c), the RFC 1321 algorithm. */
typedef unsigned long UINT32;

typedef struct {
    UINT32 state[4];
    UINT32 count[2]; /* message length in bits, low word first */
    unsigned char buffer[64];
} MD5_CTX;

void *memcpy(void *s1, const void *s2, unsigned long n);
void *memset(void *s, int c, unsigned long n);

#define F1(x, y, z) ((z) ^ ((x) & ((y) ^ (z))))
#define F2(x, y, z) F1(z, x, y)
#define F3(x, y, z) ((x) ^ (y) ^ (z))
#define F4(x, y, z) ((y) ^ ((x) | ~(z)))
#define ROT(w, s) (w = w << s | w >> (32 - s))
#define S1(w, x, y, z, data, s) (w += F1(x, y, z) + data, ROT(w, s), w += x)
#define S2(w, x, y, z, data, s) (w += F2(x, y, z) + data, ROT(w, s), w += x)
#define S3(w, x, y, z, data, s) (w += F3(x, y, z) + data, ROT(w, s), w += x)
#define S4(w, x, y, z, data, s) (w += F4(x, y, z) + data, ROT(w, s), w += x)

static UINT32 NG_MD5GetLE32(unsigned char *p)
{
    return (((((UINT32)p[3] << 8) | p[2]) << 8 | p[1]) << 8) | p[0];
}

static void NG_MD5PutLE32(UINT32 v, unsigned char *p)
{
    p[0] = (unsigned char)v;
    p[1] = (unsigned char)(v >> 8);
    p[2] = (unsigned char)(v >> 16);
    p[3] = (unsigned char)(v >> 24);
}

static void NG_MD5Transform(UINT32 *state, unsigned char *block);

void ngMD5Init(MD5_CTX *ctx)
{
    ctx->state[0] = 0x67452301UL;
    ctx->state[1] = 0xefcdab89UL;
    ctx->state[2] = 0x98badcfeUL;
    ctx->state[3] = 0x10325476UL;
    ctx->count[0] = 0;
    ctx->count[1] = 0;
}

void ngMD5Update(MD5_CTX *ctx, unsigned char *buf, unsigned long len)
{
    UINT32 t;

    t = ctx->count[0];
    if ((ctx->count[0] = t + (len << 3)) < t) {
        ctx->count[1]++;
    }
    ctx->count[1] += len >> 29;
    t = (t >> 3) & 0x3f;
    if (t) {
        unsigned char *p = ctx->buffer + t;

        t = 64 - t;
        if (len < t) {
            memcpy(p, buf, len);
            return;
        }
        memcpy(p, buf, t);
        NG_MD5Transform(ctx->state, ctx->buffer);
        buf += t;
        len -= t;
    }
    while (len >= 64) {
        memcpy(ctx->buffer, buf, 64);
        NG_MD5Transform(ctx->state, ctx->buffer);
        buf += 64;
        len -= 64;
    }
    memcpy(ctx->buffer, buf, len);
}

void ngMD5Final(unsigned char *digest, MD5_CTX *ctx)
{
    unsigned int count;
    unsigned char *p;

    count = (ctx->count[0] >> 3) & 0x3f;
    p = ctx->buffer + count;
    *p++ = 0x80;
    count = 64 - 1 - count;
    if (count < 8) {
        memset(p, 0, count);
        NG_MD5Transform(ctx->state, ctx->buffer);
        memset(ctx->buffer, 0, 56);
    } else {
        memset(p, 0, count - 8);
    }
    NG_MD5PutLE32(ctx->count[0], ctx->buffer + 56);
    NG_MD5PutLE32(ctx->count[1], ctx->buffer + 60);
    NG_MD5Transform(ctx->state, ctx->buffer);
    NG_MD5PutLE32(ctx->state[0], digest);
    NG_MD5PutLE32(ctx->state[1], digest + 4);
    NG_MD5PutLE32(ctx->state[2], digest + 8);
    NG_MD5PutLE32(ctx->state[3], digest + 12);
    /* Clears only a pointer's worth of the context, as on the disc. */
    memset(ctx, 0, sizeof(void *));
}

static void NG_MD5Transform(UINT32 *state, unsigned char *block)
{
    UINT32 a, b, c, d, x[16];
    int i;

    for (i = 0; i < 16; i++) {
        x[i] = NG_MD5GetLE32(block + 4 * i);
    }
    a = state[0];
    b = state[1];
    c = state[2];
    d = state[3];

    S1(a, b, c, d, x[0] + 0xd76aa478UL, 7);
    S1(d, a, b, c, x[1] + 0xe8c7b756UL, 12);
    S1(c, d, a, b, x[2] + 0x242070dbUL, 17);
    S1(b, c, d, a, x[3] + 0xc1bdceeeUL, 22);
    S1(a, b, c, d, x[4] + 0xf57c0fafUL, 7);
    S1(d, a, b, c, x[5] + 0x4787c62aUL, 12);
    S1(c, d, a, b, x[6] + 0xa8304613UL, 17);
    S1(b, c, d, a, x[7] + 0xfd469501UL, 22);
    S1(a, b, c, d, x[8] + 0x698098d8UL, 7);
    S1(d, a, b, c, x[9] + 0x8b44f7afUL, 12);
    S1(c, d, a, b, x[10] + 0xffff5bb1UL, 17);
    S1(b, c, d, a, x[11] + 0x895cd7beUL, 22);
    S1(a, b, c, d, x[12] + 0x6b901122UL, 7);
    S1(d, a, b, c, x[13] + 0xfd987193UL, 12);
    S1(c, d, a, b, x[14] + 0xa679438eUL, 17);
    S1(b, c, d, a, x[15] + 0x49b40821UL, 22);
    S2(a, b, c, d, x[1] + 0xf61e2562UL, 5);
    S2(d, a, b, c, x[6] + 0xc040b340UL, 9);
    S2(c, d, a, b, x[11] + 0x265e5a51UL, 14);
    S2(b, c, d, a, x[0] + 0xe9b6c7aaUL, 20);
    S2(a, b, c, d, x[5] + 0xd62f105dUL, 5);
    S2(d, a, b, c, x[10] + 0x02441453UL, 9);
    S2(c, d, a, b, x[15] + 0xd8a1e681UL, 14);
    S2(b, c, d, a, x[4] + 0xe7d3fbc8UL, 20);
    S2(a, b, c, d, x[9] + 0x21e1cde6UL, 5);
    S2(d, a, b, c, x[14] + 0xc33707d6UL, 9);
    S2(c, d, a, b, x[3] + 0xf4d50d87UL, 14);
    S2(b, c, d, a, x[8] + 0x455a14edUL, 20);
    S2(a, b, c, d, x[13] + 0xa9e3e905UL, 5);
    S2(d, a, b, c, x[2] + 0xfcefa3f8UL, 9);
    S2(c, d, a, b, x[7] + 0x676f02d9UL, 14);
    S2(b, c, d, a, x[12] + 0x8d2a4c8aUL, 20);
    S3(a, b, c, d, x[5] + 0xfffa3942UL, 4);
    S3(d, a, b, c, x[8] + 0x8771f681UL, 11);
    S3(c, d, a, b, x[11] + 0x6d9d6122UL, 16);
    S3(b, c, d, a, x[14] + 0xfde5380cUL, 23);
    S3(a, b, c, d, x[1] + 0xa4beea44UL, 4);
    S3(d, a, b, c, x[4] + 0x4bdecfa9UL, 11);
    S3(c, d, a, b, x[7] + 0xf6bb4b60UL, 16);
    S3(b, c, d, a, x[10] + 0xbebfbc70UL, 23);
    S3(a, b, c, d, x[13] + 0x289b7ec6UL, 4);
    S3(d, a, b, c, x[0] + 0xeaa127faUL, 11);
    S3(c, d, a, b, x[3] + 0xd4ef3085UL, 16);
    S3(b, c, d, a, x[6] + 0x04881d05UL, 23);
    S3(a, b, c, d, x[9] + 0xd9d4d039UL, 4);
    S3(d, a, b, c, x[12] + 0xe6db99e5UL, 11);
    S3(c, d, a, b, x[15] + 0x1fa27cf8UL, 16);
    S3(b, c, d, a, x[2] + 0xc4ac5665UL, 23);
    S4(a, b, c, d, x[0] + 0xf4292244UL, 6);
    S4(d, a, b, c, x[7] + 0x432aff97UL, 10);
    S4(c, d, a, b, x[14] + 0xab9423a7UL, 15);
    S4(b, c, d, a, x[5] + 0xfc93a039UL, 21);
    S4(a, b, c, d, x[12] + 0x655b59c3UL, 6);
    S4(d, a, b, c, x[3] + 0x8f0ccc92UL, 10);
    S4(c, d, a, b, x[10] + 0xffeff47dUL, 15);
    S4(b, c, d, a, x[1] + 0x85845dd1UL, 21);
    S4(a, b, c, d, x[8] + 0x6fa87e4fUL, 6);
    S4(d, a, b, c, x[15] + 0xfe2ce6e0UL, 10);
    S4(c, d, a, b, x[6] + 0xa3014314UL, 15);
    S4(b, c, d, a, x[13] + 0x4e0811a1UL, 21);
    S4(a, b, c, d, x[4] + 0xf7537e82UL, 6);
    S4(d, a, b, c, x[11] + 0xbd3af235UL, 10);
    S4(c, d, a, b, x[2] + 0x2ad7d2bbUL, 15);
    S4(b, c, d, a, x[9] + 0xeb86d391UL, 21);

    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
}
