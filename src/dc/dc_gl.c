/* DC OpenGL emulation over Kamui: texture upload, render state and immediate mode. */
#define NULL ((void *)0)

typedef struct image_s {
    char imgName[64];
    int width;
    int height;
    int texnum;
    int frameUsed;
    int internalFormat;
    int TMU;
    int wrapClampMode;
    struct image_s *next;
    int tag;
    int clampUV;
    void *data;
    char pad108[28];
} image_t;

typedef struct {
    int pad0[2];
    int frameCount;
    char pad12[2456];
    int tag;
    char pad2472[4104];
    int numImages;
    image_t *images[1];
} trGlobals_t;

typedef struct {
    float x, y, z, w;
    int clip;
    int pad20;
    unsigned int pcw;
    float sx, sy, oow;
    float s, t;
    unsigned int color;
    unsigned int offset;
} dcvert_t;

typedef struct {
    int words[16];
} stripHead_t;

typedef union {
    unsigned int i;
    struct {
        unsigned char r, g, b, a;
    } c;
} color_t;

extern trGlobals_t g_8c4a83ec;
extern int g_8c4a83c8;
extern int g_8c4a83cc;
extern int g_8c4a83d0;

extern int g_8c2e52a0;
extern int g_8c2e52a4;
extern int g_8c2e52ac;
extern int g_8c2e54a4;
extern int g_8c101030;

extern float g_8c301478;
extern float g_8c30147c;
extern float g_8c301480;
extern float g_8c301484;
extern int g_8c301488;
extern int g_8c30148c;
extern int g_8c301490;
extern int g_8c301494[2];
extern int g_8c30149c;
extern int g_8c3014a0;
extern int g_8c3014a4;
extern int g_8c3014a8;
extern int g_8c3014ac;
extern stripHead_t g_8c3014b0;
extern stripHead_t g_8c3014f0;
extern stripHead_t g_8c301530;
extern int g_8c301570;
extern int g_8c301574;
extern int g_8c301578;
extern int g_8c30157c[2560];
extern int g_8c303d7c;
extern int g_8c303d80;
extern int g_8c303d84;
extern int g_8c303d88;
extern int g_8c303d8c;
extern int g_8c303d90;
extern int g_8c303d98;
extern float g_8c303d9c;
extern float g_8c303da0;
extern int g_8c303da4;
extern int g_8c303da8;
extern int g_8c303db0;
extern int g_8c303db4;
extern int g_8c303db8;
extern int g_8c303dbc;
extern int g_8c303dc4;
extern int g_8c303dcc;
extern int g_8c303dd0;
extern int g_8c303dd4;
extern int g_8c303dd8;
extern const char *g_8c303ddc;
extern int g_8c303de0;
extern int g_8c303de4;
extern int g_8c303de8;
extern const char *g_8c303dec;
extern int g_8c303df0;
extern int g_8c303df4;
extern int g_8c303df8;
extern const char *g_8c303dfc;
extern int g_8c303e00[128];
extern int g_8c304000;
extern int g_8c304004;
extern int g_8c304008;
extern int g_8c30400c;
extern int g_8c304010;
extern int g_8c304014;
extern int g_8c304018;
extern int g_8c304020;
extern image_t *g_8c304024;
extern image_t *g_8c304028;
extern float g_8c30402c[128][2];
extern float g_8c30442c[128][3];
extern int g_8c304a2c;
extern int g_8c304a30;
extern int g_8c304a34;
extern dcvert_t g_8c304c00[1024];
typedef struct {
    float m[16];
} matrix_t;

extern matrix_t g_8c312c00[2][2];
extern float g_8c312d00[16];

void Com_DPrintf(const char *fmt, ...);
void Com_Error(int code, const char *fmt, ...);
void *Hunk_AllocateTempMemory(int size);
void Hunk_FreeTempMemory(void *buf);
void *memset(void *d, int c, unsigned long n);
void fn_8c055d78(void *dest, const void *src, int count);
void fn_8c05597c(const char *fmt, ...);
void fn_8c054f68(const char *file, int line);
void fn_8c055a2c(float *m);
void fn_8c055a6e(float *m);
void fn_8c055aac(float *a, float *b, float *c);
int fn_8c057fb0(void);
void R_ImageList_f(void);
void fn_8c057b66(const int *indexes, int count);
void fn_8c057998(int *idx, int n);
void fn_8c0579b0(int *idx, int n);
void fn_8c057d14(void);
void fn_8c057e1c(const void *src, void *dst, int width, int bits);
void _builtin_ftrv(float *a, float *b);
void _builtin_fsca(long angle, float *sinv, float *cosv);
int fn_8c0b8764(void *surface, int width, int height, int type);
int kmFreeTexture(void *surface);
int fn_8c0b899c(void *surface, const void *data);
int fn_8c0b884c(int *freeMem, int *ready);
int fn_8c0b7acc(stripHead_t *head, int mode);
int kmChangeStripDepthCompareMode(stripHead_t *head, int mode);
int fn_8c0b7bcc(stripHead_t *head, int flag);
int kmChangeStripBlendingMode(stripHead_t *head, int param, int src, int dst);
int kmChangeStripClampUV(stripHead_t *head, int param, int mode);
int kmChangeStripTextureSurface(stripHead_t *head, int param, void *surface);
int fn_8c0b7b1c(stripHead_t *head, int mode);
int kmStartStrip(void *buffer, stripHead_t *head);
int fn_8c0b7c00(int a, int b);
int fn_8c0b8860(void *a, int b);
int kmGenerateStripHead03(stripHead_t *head, void *context);
int kmGenerateStripHead00(stripHead_t *head, void *context);
int fn_8c0b8838(void);
int fn_8c0b845c(int x0, int y0, int x1, int y1);
long kmSetVirticalFilterMode(int mode);
int fn_8c0b8094(void *a);
int fn_8c0b7f3c(void *a);
int fn_8c0b8260(void *a);
long fn_8c0b84f0(int a);
long fn_8c0b8478(int a);
int kmEndScene(void *a);
void pdExecPeripheralServer(void);
void fn_8c11e1d2(void);

#define CURMAT (g_8c312c00[g_8c304018] + g_8c301494[g_8c304018])
#define CURMATRIX ((float *)CURMAT)

void fn_8c055e60(void)
{
    int start, now;

    if (g_8c2e52a0) {
        start = fn_8c057fb0();
        do {
            now = fn_8c057fb0();
            if (now - start > 500) {
                g_8c2e52a0 = 0;
                break;
            }
        } while (g_8c2e52a0);
    }
}

int fn_8c055eb0(void *surface, int width, int height, int type)
{
    int tries;
    int ret;
    int i;
    int oldest;
    image_t *image;
    image_t *best;

    tries = 0;
    for (;;) {
        ret = fn_8c0b8764(surface, width, height, type);
        if (ret != 3) {
            break;
        }
        if (!tries) {
            Com_DPrintf("Loading Failure: %s\n", g_8c304024);
            fn_8c055e60();
        }
        best = NULL;
        oldest = 0x7fffffff;
        for (i = 0; i < g_8c4a83ec.numImages; i++) {
            image = g_8c4a83ec.images[i];
            if (image->tag && image->tag <= g_8c4a83ec.tag && image->data
                && image->frameUsed != g_8c4a83ec.frameCount && oldest > image->frameUsed) {
                oldest = image->frameUsed;
                best = image;
            }
        }
        if (!best) {
            R_ImageList_f();
            Com_Error(0, "Texture Overflow");
        }
        Com_DPrintf("Discarding: %s\n", best);
        kmFreeTexture(&best->data);
        best->data = 0;
        tries++;
    }
    return ret;
}

void fn_8c055f8a(void)
{
    int mode;

    if (g_8c303d90) {
        if (g_8c303d8c == 1029) {
            mode = 3;
        } else {
            mode = 2;
        }
    } else {
        mode = 0;
    }
    if (g_8c30149c != mode) {
        g_8c30148c |= 2;
        g_8c30149c = mode;
    }
}

void fn_8c055ffc(void)
{
    int func;
    int nowrite;

    if (g_8c303db0) {
        switch (g_8c303da4) {
        case 512:
            func = 0;
            break;
        case 513:
            func = 4;
            break;
        case 514:
            func = 2;
            break;
        case 515:
            func = 6;
            break;
        case 516:
            func = 1;
            break;
        case 517:
            func = 5;
            break;
        case 518:
            func = 3;
            break;
        case 519:
            func = 7;
            break;
        }
        nowrite = !g_8c303da8;
    } else {
        func = 7;
        nowrite = 1;
    }
    if (g_8c3014a0 != func) {
        g_8c3014a0 = func;
        g_8c30148c |= 4;
    }
    if (g_8c3014a4 != nowrite) {
        g_8c3014a4 = nowrite;
        g_8c30148c |= 8;
    }
}

int fn_8c0560c4(int factor)
{
    switch (factor) {
    case 0:
        return 11;
    case 1:
        return 10;
    case 768:
        return 9;
    case 769:
        return 7;
    case 774:
        return 3;
    case 775:
        return 5;
    case 770:
    case 776:
        return 8;
    case 771:
        return 6;
    case 772:
        return 2;
    case 773:
        return 4;
    }
    fn_8c05597c("TranslateBlendFactor: unsupported factor %d", factor);
    return 0;
}

void fn_8c05615a(void)
{
    int src, dst;

    if (g_8c303db4) {
        src = fn_8c0560c4(g_8c303db8);
        dst = fn_8c0560c4(g_8c303dbc);
    } else {
        src = 10;
        dst = 11;
    }
    if (g_8c3014a8 != src || g_8c3014ac != dst) {
        g_8c3014a8 = src;
        g_8c3014ac = dst;
        g_8c30148c |= 48;
    }
}

void fn_8c0561d4(void)
{
    if (g_8c30148c & 1) {
        fn_8c057d14();
    }
    if (g_8c30148c & 2) {
        fn_8c0b7acc(&g_8c3014b0, g_8c30149c);
    }
    if (g_8c30148c & 4) {
        kmChangeStripDepthCompareMode(&g_8c3014b0, g_8c3014a0);
    }
    if (g_8c30148c & 8) {
        fn_8c0b7bcc(&g_8c3014b0, g_8c3014a4);
    }
    if (g_8c30148c & 48) {
        kmChangeStripBlendingMode(&g_8c3014b0, 0, g_8c3014a8, g_8c3014ac);
    }
    if (g_8c30148c & 64) {
        kmChangeStripClampUV(&g_8c3014b0, 0, g_8c301570);
    }
    if (g_8c30148c & 256) {
        kmChangeStripTextureSurface(&g_8c3014b0, 0, &g_8c304024->data);
    }
    kmStartStrip(&g_8c2e54a4, &g_8c3014b0);
    g_8c30148c = 0;
}

void fn_8c056268(int a, int b)
{
    g_8c304a30 = a;
    g_8c304a34 = b;
    fn_8c0b7c00(a, b);
}

void fn_8c056274(void)
{
}

void fn_8c056278(int i)
{
    g_8c303e00[g_8c304000++] = i;
    if (g_8c304000 >= 128) {
        fn_8c05597c("qglArrayElement: overflow %d elements", 128);
    }
}

void fn_8c05630c(int mode)
{
    g_8c304000 = 0;
    g_8c304008 = 0;
    g_8c30400c = 0;
    switch (mode) {
    case 5:
        g_8c304004 = 5;
        break;
    default:
        g_8c304004 = 0;
        break;
    }
}

void fn_8c05632e(image_t *image)
{
    if (image) {
        image->frameUsed = g_8c4a83ec.frameCount;
        g_8c304024 = image;
        if (g_8c301570 != image->clampUV) {
            g_8c301570 = image->clampUV;
            g_8c30148c |= 64;
        }
        if (g_8c304028 != g_8c304024) {
            g_8c304028 = g_8c304024;
            g_8c30148c |= 256;
        }
    }
}

void fn_8c05636e(int src, int dst)
{
    g_8c303db8 = src;
    g_8c303dbc = dst;
    fn_8c05615a();
}

void fn_8c056378(int bits)
{
    if ((bits & 256) && g_8c301488) {
        g_8c30148c |= 1;
    }
}

void fn_8c056392(int plane, float *equation)
{
    (void)plane;
    (void)equation;
}

void fn_8c056396(float r, float g, float b)
{
    (void)r;
    (void)g;
    (void)b;
}

void fn_8c05639a(int size, int type, int stride, const void *ptr)
{
    int len;

    len = size;
    if (stride > len) {
        g_8c303dd8 = stride;
    } else {
        g_8c303dd8 = len;
    }
    g_8c303dd0 = size;
    g_8c303dd4 = type;
    g_8c303ddc = ptr;
}

void fn_8c0563b8(int mode)
{
    g_8c303d8c = mode;
    fn_8c055f8a();
}

void fn_8c0563be(image_t *image)
{
    fn_8c055e60();
    kmFreeTexture(&image->data);
    image->data = 0;
}

void fn_8c0563de(int func)
{
    g_8c303da4 = func;
    fn_8c055ffc();
}

void fn_8c0563e4(unsigned char flag)
{
    g_8c303da8 = flag;
    fn_8c055ffc();
}

void fn_8c056440(int cap)
{
    switch (cap) {
    case 12288:
        g_8c304020 = 0;
        break;
    case 3553:
        g_8c303d98 = 1;
        break;
    case 2884:
        g_8c303d90 = 0;
        fn_8c055f8a();
        break;
    case 3042:
        g_8c303db4 = 0;
        fn_8c05615a();
        break;
    case 2929:
        g_8c303db0 = 0;
        fn_8c055ffc();
        break;
    case 3008:
        g_8c303dc4 = 0;
        break;
    case 2960:
        g_8c303dcc = 0;
        break;
    case 0x8037:
        break;
    default:
        fn_8c05597c("qglDisable: Unknwown capability");
        break;
    }
}

void fn_8c0564bc(int array)
{
    switch (array) {
    case 0x8074:
        g_8c304014 &= ~16;
        break;
    case 0x8078:
        g_8c304014 &= ~32;
        break;
    case 0x8076:
        g_8c304014 &= ~64;
        break;
    }
}

void fn_8c056538(int mode, int count, int type, const void *indices)
{
    int *p;
    int *typep;
    int n, j;
    int visible, clipped;
    dcvert_t *v;
    const char *src;
    int i;
    color_t c;
    int t;

    (void)type;
    if (!(g_8c304010 & 1)) {
        fn_8c057b66(indices, count);
        p = g_8c30157c;
        for (;;) {
            if (!(n = *p++)) {
                break;
            }
            typep = p;
            p += 1;
            visible = 1;
            clipped = 1;
            for (j = 0; j < n; j++, p++) {
                /* This function's if (0) blocks only steer the compiler's register choices. */
                if (0) { n += j; }
                if (0) { if (n) { j = n; } }
                v = &g_8c304c00[*p];
                visible &= !v->clip;
                clipped &= v->clip;
            }
            if (visible) {
                *typep = 1;
            } else if (clipped) {
                if (0) { g_8c301488 = *typep; }
                *typep = 0;
            } else {
                *typep = 2;
            }
        }
        if (0) { g_8c301488 += *typep; }
        g_8c304010 |= 1;
    }
    if (!(g_8c304010 & 2)) {
        v = g_8c304c00;
        src = g_8c303dec;
        for (i = 0; i < g_8c303d84; i++) {
            v->s = ((const float *)src)[0];
            v->t = ((const float *)src)[1];
            src += g_8c303de8;
            v++;
        }
        if (g_8c304010 & 32) {
            g_8c304010 |= 2;
        }
    }
    if (!(g_8c304010 & 4)) {
        src = g_8c303ddc;
        for (v = g_8c304c00, i = 0; i < g_8c303d84; i++) {
            c.i = *(const unsigned int *)src;
            t = c.c.r;
            c.c.r = c.c.b;
            c.c.b = t;
            v->color = c.i;
            src = src + g_8c303dd8;
            v++;
        }
        if (g_8c304010 & 64) {
            g_8c304010 |= 4;
        }
    }
    if (g_8c30148c) {
        fn_8c0561d4();
    }
    p = g_8c30157c;
    for (;;) {
        n = *p++;
        if (!n) {
            break;
        }
        mode = *p++;
        if (mode == 1) {
            fn_8c057998(p, n);
        } else if (mode == 2) {
            fn_8c0579b0(p, n);
        }
        p += n;
    }
}

void fn_8c0566b4(int cap)
{
    switch (cap) {
    case 3553:
        g_8c303d98 = 1;
        break;
    case 2884:
        g_8c303d90 = 1;
        fn_8c055f8a();
        break;
    case 3042:
        g_8c303db4 = 1;
        fn_8c05615a();
        break;
    case 2929:
        g_8c303db0 = 1;
        fn_8c055ffc();
        break;
    case 3008:
        g_8c303dc4 = 1;
        break;
    case 2960:
        g_8c303dcc = 1;
        break;
    case 0x8037:
        break;
    default:
        fn_8c05597c("qglEnable: Unknwown capability");
        break;
    }
}

void fn_8c056722(int array)
{
    switch (array) {
    case 0x8074:
        g_8c304014 |= 16;
        break;
    case 0x8078:
        g_8c304014 |= 32;
        break;
    case 0x8076:
        g_8c304014 |= 64;
        break;
    }
}

void fn_8c056794(void)
{
    color_t c;
    int idx[128];
    int *ip;
    int *ep;
    int visible;
    int clipped;
    int i;
    int n;
    dcvert_t *v;
    const float *xyz;
    const float *st;
    int t;
    float oow;

    if (g_8c304004 != 5) {
        return;
    }
    {
        if (!g_8c301490) {
            fn_8c055a2c(g_8c312c00[0][g_8c301494[0]].m);
            fn_8c055a6e(g_8c312c00[1][g_8c301494[1]].m);
            g_8c301490 = 1;
        }
        clipped = 1;
        visible = 1;
        ip = idx;
        v = g_8c304c00;
        if (g_8c304000) {
            ep = g_8c303e00;
            for (i = 0; i < g_8c304000; i++) {
                n = *ep++;
                xyz = (const float *)(g_8c303dfc + n * g_8c303df8);
                st = (const float *)(g_8c303dec + n * g_8c303de8);
                c.i = *(const unsigned int *)(g_8c303ddc + n * g_8c303dd8);
                t = c.c.r;
                c.c.r = c.c.b;
                c.c.b = t;
                v->x = xyz[0];
                v->y = xyz[1];
                v->z = xyz[2];
                v->w = 1.0f;
                _builtin_ftrv(&v->x, &v->x);
                if (-v->w > v->z) {
                    v->clip = 1;
                    visible = 0;
                } else {
                    clipped = 0;
                    v->clip = 0;
                    oow = 1.0f / v->w;
                    v->sx = g_8c301478 * v->x * oow + g_8c301480;
                    v->sy = g_8c30147c * v->y * oow + g_8c301484;
                    v->oow = oow;
                }
                v->s = st[0];
                v->t = st[1];
                v->color = c.i;
                *ip++ = i;
                v++;
            }
        } else if (g_8c30400c) {
            xyz = g_8c30442c[0];
            st = g_8c30402c[0];
            for (i = 0; i < g_8c30400c; i++) {
                v->x = xyz[0];
                v->y = xyz[1];
                v->z = xyz[2];
                v->w = 1.0f;
                _builtin_ftrv(&v->x, &v->x);
                if (-v->w > v->z) {
                    v->clip = 1;
                    visible = 0;
                } else {
                    clipped = 0;
                    v->clip = 0;
                    oow = 1.0f / v->w;
                    v->sx = g_8c301478 * v->x * oow + g_8c301480;
                    v->sy = g_8c30147c * v->y * oow + g_8c301484;
                    v->oow = oow;
                }
                v->s = st[0];
                v->t = st[1];
                v->color = 0xffffffff;
                xyz += 3;
                v++;
                *ip++ = i;
                st += 2;
            }
        }
        if (!clipped) {
            if (g_8c30148c) {
                fn_8c0561d4();
            }
            if (visible) {
                fn_8c057998(idx, i);
            } else {
                g_8c303d84 = i;
                fn_8c0579b0(idx, i);
            }
        }
    }
}

void fn_8c056a78(int pname, int *params)
{
    switch (pname) {
    case 3379:
        *params = 128;
        break;
    default:
        *params = 0;
        break;
    }
}

void fn_8c056a8e(float width)
{
    (void)width;
}

void fn_8c056a92(void)
{
    float *m;

    m = CURMATRIX;
    m[0] = 1.0f;
    m[1] = 0.0f;
    m[2] = 0.0f;
    m[3] = 0.0f;
    m[4] = 0.0f;
    m[5] = 1.0f;
    m[6] = 0.0f;
    m[7] = 0.0f;
    m[8] = 0.0f;
    m[9] = 0.0f;
    m[10] = 1.0f;
    m[11] = 0.0f;
    m[12] = 0.0f;
    m[13] = 0.0f;
    m[14] = 0.0f;
    m[15] = 1.0f;
    g_8c301490 = 0;
}

void fn_8c056afc(const float *src)
{
    float *m;

    m = CURMATRIX;
    m[0] = src[0];
    m[1] = src[1];
    m[2] = src[2];
    m[3] = src[3];
    m[4] = src[4];
    m[5] = src[5];
    m[6] = src[6];
    m[7] = src[7];
    m[8] = src[8];
    m[9] = src[9];
    m[10] = src[10];
    m[11] = src[11];
    m[12] = src[12];
    m[13] = src[13];
    m[14] = src[14];
    m[15] = src[15];
    g_8c301490 = 0;
}

void fn_8c056b82(int mode)
{
    if (mode == 5888) {
        g_8c304018 = 0;
    } else {
        g_8c304018 = 1;
    }
}

void fn_8c056bb8(float left, float right, float bottom, float top, float zNear, float zFar)
{
    matrix_t *cur;
    float *m;

    m = g_8c312d00;
    memset(m, 0, 64);
    m[0] = 2.0f / (right - left);
    m[5] = 2.0f / (top - bottom);
    m[10] = -2.0f / (zFar - zNear);
    m[12] = (-left - right) / (right - left);
    m[13] = (-bottom - top) / (top - bottom);
    m[14] = (-zNear - zFar) / (zFar - zNear);
    m[15] = 1.0f;
    cur = CURMAT;
    fn_8c055aac(m, cur->m, cur->m);
}

void fn_8c056c70(void)
{
    g_8c301494[g_8c304018]--;
    if (g_8c301494[g_8c304018] < 0) {
        fn_8c05597c("qglPopMatrix: matrix underflow");
    }
    g_8c301490 = 0;
}

void fn_8c056c9e(void)
{
    int i;

    g_8c301494[g_8c304018]++;
    if (g_8c301494[g_8c304018] >= 2) {
        fn_8c05597c("qglPushMatrix: matrix overflow");
    }
    i = g_8c301494[g_8c304018];
    fn_8c055d78((float *)(g_8c312c00[g_8c304018] + i), (float *)(g_8c312c00[g_8c304018] + (i - 1)), 64);
    g_8c301490 = 0;
}

typedef struct { int x; } dma_t;
void fn_8c056d0e(void *dest)
{
    while (g_8c2e52a0) {
    }
    fn_8c0b8860(dest, ((dma_t *)&g_8c2e52a4)->x);
}

void fn_8c056d1e(float x, float y, float z)
{
    matrix_t *m;
    matrix_t *cur;
    float s, c;

    m = (matrix_t *)g_8c312d00;
    cur = CURMAT;
    if (z) {
        memset(m, 0, 64);
        _builtin_fsca((long)(z * (65536.0f / 360.0f)), &s, &c);
        m->m[0] = c;
        m->m[2] = -s;
        m->m[5] = 1.0f;
        m->m[8] = s;
        m->m[10] = c;
        m->m[15] = 1.0f;
        fn_8c055aac(m->m, cur->m, cur->m);
    }
    if (y) {
        _builtin_fsca((long)(y * (65536.0f / 360.0f)), &s, &c);
        memset(m, 0, 64);
        m->m[0] = 1.0f;
        m->m[5] = c;
        m->m[6] = s;
        m->m[9] = -s;
        m->m[10] = c;
        m->m[15] = 1.0f;
        fn_8c055aac(m->m, cur->m, cur->m);
    }
    if (x) {
        _builtin_fsca((long)(x * (65536.0f / 360.0f)), &s, &c);
        memset(m, 0, 64);
        m->m[0] = c;
        m->m[1] = s;
        m->m[4] = -s;
        m->m[5] = c;
        m->m[10] = 1.0f;
        m->m[15] = 1.0f;
        fn_8c055aac(m->m, cur->m, cur->m);
    }
}

void fn_8c056eb4(float s, float t)
{
    if (g_8c304008 >= 128) {
        fn_8c05597c("qglTexCoord2f: exceeded maximum coordinates %d", 128);
    }
    g_8c30402c[g_8c304008][0] = s;
    g_8c30402c[g_8c304008][1] = t;
    g_8c304008++;
}

void fn_8c056f02(const float *v)
{
    if (g_8c304008 >= 128) {
        fn_8c05597c("qglTexCoord2fv: exceeded maximum coordinates %d", 128);
    }
    g_8c30402c[g_8c304008][0] = v[0];
    g_8c30402c[g_8c304008][1] = v[1];
    g_8c304008++;
}

void fn_8c056f4e(int size, int type, int stride, const void *ptr)
{
    if (stride > size * 4) {
        g_8c303de8 = stride;
    } else {
        g_8c303de8 = size * 4;
    }
    g_8c303de0 = size;
    g_8c303de4 = type;
    g_8c303dec = ptr;
}

#define DC_CHECK(x, n) if (x) fn_8c054f68("dc/dc_gl.c", n)

typedef struct {
    int unknown0[2];
    int format;
    int unknown1;
} texhead_t;

void fn_8c056f6e(int format, int width, int height, const void *data)
{
    unsigned int r;
    unsigned int g;
    unsigned int b;
    unsigned int a;
    int fmt;
    int x;
    int y;
    const unsigned char *src;
    unsigned short *dst;
    void *buf;
    int err;

    g_8c304024->tag = g_8c4a83ec.tag;
    switch (format) {
    case 3:
        fmt = 1;
        break;
    case 4:
        fmt = 2;
        break;
    case 6969:
        err = fn_8c055eb0(&g_8c304024->data, width, height, ((const texhead_t *)data)->format);
        if (err) {
            fn_8c054f68("dc/dc_gl.c", 1150);
        }
        err = fn_8c0b899c(&g_8c304024->data, (const texhead_t *)data + 1);
        if (err) {
            fn_8c054f68("dc/dc_gl.c", 1153);
        }
        fn_8c0b884c(&g_8c303d7c, &g_8c303d80);
        return;
    }
    src = (const unsigned char *)(dst = (unsigned short *)data);
    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            r = *src++;
            g = *src++;
            b = *src++;
            a = *src++;
            switch (fmt) {
            case 1:
                *dst = ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3);
                break;
            case 2:
                *dst = ((a >> 4) << 12) | ((r >> 4) << 8) | ((g >> 4) << 4) | (b >> 4);
                break;
            }
            dst++;
        }
    }
    if (width == height) {
        buf = Hunk_AllocateTempMemory(width * height * 2);
        fn_8c057e1c(data, buf, width, 16);
        err = fn_8c055eb0(&g_8c304024->data, width, height, fmt | 256);
        if (err) {
            fn_8c054f68("dc/dc_gl.c", 1193);
        }
        err = fn_8c0b899c(&g_8c304024->data, buf);
        if (err) {
            fn_8c054f68("dc/dc_gl.c", 1196);
        }
        Hunk_FreeTempMemory(buf);
    } else {
        err = fn_8c055eb0(&g_8c304024->data, width, height, fmt | 2304);
        if (err) {
            fn_8c054f68("dc/dc_gl.c", 1204);
        }
        err = fn_8c0b899c(&g_8c304024->data, data);
        if (err) {
            fn_8c054f68("dc/dc_gl.c", 1207);
        }
    }
    fn_8c0b884c(&g_8c303d7c, &g_8c303d80);
}

void fn_8c05717a(int target, int pname, float param)
{
    int mode;

    (void)target;
    switch (pname) {
    case 10242:
        g_8c303d9c = param;
        break;
    case 10243:
        g_8c303da0 = param;
        break;
    default:
        return;
    }
    if (g_8c303d9c == 10496.0f && g_8c303da0 == 10496.0f) {
        mode = 3;
    } else if (g_8c303d9c == 10496.0f && g_8c303da0 != 10496.0f) {
        mode = 2;
    } else if (g_8c303d9c != 10496.0f && g_8c303da0 == 10496.0f) {
        mode = 1;
    } else {
        mode = 0;
    }
    g_8c304024->clampUV = mode;
    if (g_8c301570 != mode) {
        g_8c301570 = mode;
        g_8c30148c |= 64;
    }
}

void fn_8c057224(float x, float y, float z)
{
    matrix_t *cur;

    memset(g_8c312d00, 0, 64);
    g_8c312d00[0] = 1.0f;
    g_8c312d00[5] = 1.0f;
    g_8c312d00[10] = 1.0f;
    g_8c312d00[12] = x;
    g_8c312d00[13] = y;
    g_8c312d00[14] = z;
    g_8c312d00[15] = 1.0f;
    cur = CURMAT;
    fn_8c055aac(g_8c312d00, cur->m, cur->m);
}

void fn_8c05729e(float x, float y)
{
    if (g_8c30400c >= 128) {
        fn_8c05597c("qglVertex2f: exceeded maximum coordinates %d", 128);
    }
    g_8c30442c[g_8c30400c][0] = x;
    g_8c30442c[g_8c30400c][1] = y;
    g_8c30442c[g_8c30400c][2] = 0.0f;
    g_8c30400c++;
}

void fn_8c057306(float x, float y, float z)
{
    if (g_8c30400c >= 128) {
        fn_8c05597c("qglVertex3f: exceeded maximum coordinates %d", 128);
    }
    g_8c30442c[g_8c30400c][0] = x;
    g_8c30442c[g_8c30400c][1] = y;
    g_8c30442c[g_8c30400c][2] = z;
    g_8c30400c++;
}

void fn_8c0573a4(const float *v)
{
    if (g_8c30400c >= 128) {
        fn_8c05597c("qglVertex3fv: exceeded maximum coordinates %d", 128);
    }
    g_8c30442c[g_8c30400c][0] = v[0];
    g_8c30442c[g_8c30400c][1] = v[1];
    g_8c30442c[g_8c30400c][2] = v[2];
    g_8c30400c++;
}

void fn_8c057406(int size, int type, int stride, const void *ptr)
{
    if (stride > size * 4) {
        g_8c303df8 = stride;
    } else {
        g_8c303df8 = size * 4;
    }
    g_8c303df0 = size;
    g_8c303df4 = type;
    g_8c303dfc = ptr;
}

void fn_8c0577b4(void);
void fn_8c05785a(int arg);

void fn_8c057426(int x, int y, int w, int h)
{
    if (w == 640 && h == 480) {
        if (!g_8c304a2c) {
            fn_8c0b845c(0, 0, 19, 14);
            fn_8c0577b4();
            fn_8c05785a(1);
            fn_8c0577b4();
            fn_8c05785a(1);
            g_8c304a2c = 1;
            kmSetVirticalFilterMode(1);
            fn_8c0b7c00(g_8c304a30, g_8c304a34);
        }
    } else {
        if (g_8c304a2c) {
            fn_8c0577b4();
            fn_8c05785a(1);
            fn_8c0577b4();
            fn_8c05785a(1);
            g_8c304a2c = 0;
            kmSetVirticalFilterMode(0);
            fn_8c0b7c00(g_8c304a30, g_8c304a34 + 8);
        }
        fn_8c0b845c(x >> 5, y >> 5, (x + w - 1) >> 5, (y + h - 1) >> 5);
    }
}

void fn_8c057522(int x, int y, int w, int h)
{
    g_8c301478 = w / 2;
    g_8c301480 = x + w / 2;
    g_8c30147c = -h / 2;
    g_8c301484 = y + h / 2;
}

void fn_8c057590(int first, int count)
{
    dcvert_t *v;
    int i;
    const char *src;
    float oow;

    (void)first;
    if (count >= 1024) {
        fn_8c05597c("qglDrawElements: vertex cache overflow - %d", count);
    }
    g_8c304010 = g_8c304014;
    if (!g_8c301490) {
        fn_8c055a2c(g_8c312c00[0][g_8c301494[0]].m);
        fn_8c055a6e(g_8c312c00[1][g_8c301494[1]].m);
        g_8c301490 = 1;
    }
    g_8c303d84 = count;
    v = g_8c304c00;
    src = g_8c303dfc;
    for (i = 0; i < count; i++) {
        v->x = ((const float *)src)[0];
        v->y = ((const float *)src)[1];
        v->z = ((const float *)src)[2];
        v->w = 1.0f;
        _builtin_ftrv(&v->x, &v->x);
        if (-v->w > v->z) {
            v->clip = 1;
        } else {
            v->clip = 0;
            oow = 1.0f / v->w;
            v->sx = g_8c301478 * v->x * oow + g_8c301480;
            v->sy = g_8c30147c * v->y * oow + g_8c301484;
            v->oow = oow;
        }
        v++;
        src += g_8c303df8;
    }
}

void fn_8c0576a2(void)
{
    g_8c304010 = 0;
}

void fn_8c0576f8(void)
{
    int err;

    memset(&g_8c3014f0, 0, 64);
    err = kmGenerateStripHead03(&g_8c3014f0, &g_8c101030);
    if (err) {
        fn_8c054f68("dc/dc_gl.c", 1463);
    }
    memset(&g_8c301530, 0, 64);
    err = kmGenerateStripHead00(&g_8c301530, &g_8c101030);
    if (err) {
        fn_8c054f68("dc/dc_gl.c", 1467);
    }
    fn_8c0b7b1c(&g_8c301530, 2);
    kmChangeStripBlendingMode(&g_8c301530, 0, 11, 10);
    fn_8c0b7bcc(&g_8c301530, 0);
    g_8c4a83cc = 0;
    g_8c4a83d0 = 0;
    g_8c4a83c8 = 0;
    fn_8c0b8838();
}

void fn_8c0577b4(void)
{
    g_8c301490 = 0;
    g_8c301494[0] = 0;
    g_8c301494[1] = 0;
    g_8c304018 = 1;
    fn_8c056a92();
    g_8c304018 = 0;
    fn_8c056a92();
    g_8c303d8c = 1029;
    g_8c303d90 = 0;
    g_8c30149c = 0;
    g_8c303da8 = 1;
    g_8c303da4 = 515;
    g_8c303db0 = 0;
    g_8c3014a0 = 7;
    g_8c3014a4 = 1;
    g_8c303db4 = 0;
    g_8c303db8 = 1;
    g_8c303dbc = 0;
    g_8c3014a8 = 10;
    g_8c3014ac = 11;
    g_8c30148c = 0;
    g_8c301488 = 0;
    g_8c301578 = 0;
    g_8c303d88 = 0;
    g_8c301570 = 0;
    g_8c301574 = 0;
    g_8c304028 = 0;
    g_8c304024 = 0;
    fn_8c055d78(&g_8c3014b0, &g_8c3014f0, 64);
    fn_8c0b8094(&g_8c2e52ac);
    fn_8c0b7f3c(&g_8c2e54a4);
    kmStartStrip(&g_8c2e54a4, &g_8c3014b0);
}

void fn_8c05785a(int arg)
{
    fn_8c0b8260(&g_8c2e54a4);
    g_8c2e52a0 = 1;
    if (!arg) {
        fn_8c0b84f0(1);
        kmEndScene(&g_8c2e52ac);
    } else {
    if (g_8c304a2c) {
        fn_8c0b8478(0);
    } else {
        fn_8c0b84f0(0);
    }
    kmEndScene(&g_8c2e52ac);
    pdExecPeripheralServer();
    fn_8c11e1d2();
    }
}
