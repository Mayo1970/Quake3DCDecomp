/* Strip building, near-plane strip clipping and texture twiddling for the Kamui GL layer. */
typedef struct {
    unsigned long paramControl;
    float x;
    float y;
    float z;
    float u;
    float v;
    unsigned long baseRGB;
    unsigned long offsetRGB;
} kmVertex3_t;

typedef struct {
    float x, y, z, w;
    int clip;
    int pad20;
    kmVertex3_t vert;
} dcvert_t;

typedef struct {
    int words[16];
} stripHead_t;

extern int g_8c2e52a0;
extern int g_8c2e54a4;
extern float g_8c301478;
extern float g_8c30147c;
extern float g_8c301480;
extern float g_8c301484;
extern int g_8c301488;
extern stripHead_t g_8c301530;
extern int g_8c301578;
extern int g_8c30157c[2560];
extern int g_8c303d84;
extern int g_8c303d88;
extern dcvert_t g_8c304c00[1024];

void fn_8c055dd0(int *idx, int n);
void fn_8c05597c(const char *fmt, ...);
int kmStartStrip(void *desc, stripHead_t *head);
int fn_8c0b8acc(void *desc, void *vertex, int type, int size);

int g_8c10133c[2][4] = {
    { 0, 1, 2, 0 },
    { 0, 2, 1, 0 }
};

void fn_8c057990(void)
{
    g_8c2e52a0 = 0;
}

#pragma inline(fn_8c057998)
void fn_8c057998(int *idx, int n)
{
    g_8c301488 += n - 2;
    g_8c301578++;
    fn_8c055dd0(idx, n);
}

void fn_8c0579b0(int *idx, int n)
{
    int strip[4];
    int *out;
    int odd;
    int *p;
    int i;
    int j;
    int num;
    int next;
    int a, b;
    int clipA, clipB;
    int t;

    odd = 0;
    p = idx;
    for (i = 0; i < n - 2; i++, p++) {
        num = 0;
        out = strip;
        next = g_8c303d84;
        for (j = 0; j < 3; j++) {
            a = p[g_8c10133c[odd][j]];
            b = p[g_8c10133c[odd][j + 1]];
            clipA = g_8c304c00[a].clip;
            clipB = g_8c304c00[b].clip;
            if (!clipA) {
                *out++ = a;
                num++;
            }
            if (clipA & clipB) {
                continue;
            }
            if (clipA == clipB) {
                continue;
            }
            {
                dcvert_t *va, *vb;
                kmVertex3_t *v;
                float frac, oow;

                va = &g_8c304c00[a];
                vb = &g_8c304c00[b];
                v = &g_8c304c00[next].vert;
                *out++ = next;
                frac = (va->w + va->z) / (va->w + va->z - vb->w - vb->z);
                oow = 1.0f / (va->w + frac * (vb->w - va->w));
                v->x = g_8c301478 * (va->x + frac * (vb->x - va->x)) * oow + g_8c301480;
                v->y = g_8c30147c * (va->y + frac * (vb->y - va->y)) * oow + g_8c301484;
                v->z = oow;
                v->u = va->vert.u + frac * (vb->vert.u - va->vert.u);
                v->v = va->vert.v + frac * (vb->vert.v - va->vert.v);
                v->baseRGB = va->vert.baseRGB;
                num++;
                next++;
            }
        }
        if (num == 4) {
            t = strip[3];
            strip[3] = strip[2];
            strip[2] = t;
        }
        if (num) {
            fn_8c057998(strip, num);
            g_8c303d88 += num - 2;
        }
        odd ^= 1;
    }
}

void fn_8c057b66(const int *indexes, int count)
{
    int last[3];
    int *p;
    int *length;
    int num;
    int flip;
    int i;
    int n;

    p = g_8c30157c;
    length = p;
    p += 2;
    *p++ = indexes[0];
    *p++ = indexes[1];
    *p++ = indexes[2];
    num = 3;
    last[0] = indexes[0];
    last[1] = indexes[1];
    last[2] = indexes[2];
    flip = 0;
    for (i = 3; i < count; i += 3) {
        if (!flip) {
            if (indexes[i] == last[2] && indexes[i + 1] == last[1]) {
                *p++ = indexes[i + 2];
                num++;
                flip = 1;
            } else {
                *length = num;
                length = p;
                p += 2;
                num = 3;
                *p++ = indexes[i];
                *p++ = indexes[i + 1];
                *p++ = indexes[i + 2];
                flip = 0;
            }
        } else {
            if (last[2] == indexes[i + 1] && last[0] == indexes[i]) {
                *p++ = indexes[i + 2];
                num++;
                flip = 0;
            } else {
                *length = num;
                length = p;
                p += 2;
                num = 3;
                *p++ = indexes[i];
                *p++ = indexes[i + 1];
                *p++ = indexes[i + 2];
                flip = 0;
            }
        }
        last[0] = indexes[i];
        last[1] = indexes[i + 1];
        last[2] = indexes[i + 2];
    }
    *length = num;
    *p = 0;
    n = p - g_8c30157c;
    if (n >= 2560) {
        fn_8c05597c("DC_BuildStripList: strip list overflow - %d", p - g_8c30157c);
    }
}

void fn_8c057d14(void)
{
    kmVertex3_t verts[4];
    kmVertex3_t *v;
    int i;
    float x, y, w, h;

    x = g_8c301480 - g_8c301478;
    y = g_8c30147c + g_8c301484;
    w = g_8c301478 + g_8c301480;
    h = g_8c301484 - g_8c30147c;
    kmStartStrip(&g_8c2e54a4, &g_8c301530);
    verts[0].paramControl = 0xe0000000;
    verts[0].x = x;
    verts[0].y = y + h;
    verts[0].z = 1.0f / 16384.0f;
    verts[0].baseRGB = 0;
    verts[1].paramControl = 0xe0000000;
    verts[1].x = x;
    verts[1].y = y;
    verts[1].z = 1.0f / 16384.0f;
    verts[1].baseRGB = 0;
    verts[2].paramControl = 0xe0000000;
    verts[2].x = x + w;
    verts[2].y = y + h;
    verts[2].z = 1.0f / 16384.0f;
    verts[2].baseRGB = 0;
    verts[3].paramControl = 0xf0000000;
    verts[3].x = x + w;
    verts[3].y = y;
    verts[3].z = 1.0f / 16384.0f;
    verts[3].baseRGB = 0;
    for (v = verts, i = 0; i < 4; i++, v++) {
        fn_8c0b8acc(&g_8c2e54a4, v, 0, 32);
    }
}

#define SPREAD(n) (((n) & 1) | ((((n) >> 1) & 1) << 2) | ((((n) >> 2) & 1) << 4) | ((((n) >> 3) & 1) << 6) \
    | ((((n) >> 4) & 1) << 8) | ((((n) >> 5) & 1) << 10) | ((((n) >> 6) & 1) << 12) | ((((n) >> 7) & 1) << 14) \
    | ((((n) >> 8) & 1) << 16) | ((((n) >> 9) & 1) << 18))

void fn_8c057e1c(const char *src, char *dst, int width, int bits)
{
    int x, y;
    char *p;
    const char *in;

    in = src;
    bits = bits >> 4;
    for (y = 0; y < width; y++) {
        for (x = 0; x < width; x++) {
            p = dst + (((SPREAD(x) << 1) | SPREAD(y)) << bits);
            p[0] = in[0];
            if (bits) {
                p[1] = in[1];
            }
            in += bits + 1;
        }
    }
}

void fn_8c057fa4(const char *fmt, ...)
{
    char msg[128];

    (void)fmt;
    (void)msg;
}
