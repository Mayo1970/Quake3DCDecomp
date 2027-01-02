/* Kamui2 (0xca9dc): packs the caller's background plane into kmyBGPlaneExtension, keeping only the
   vertex words that the texture, 16-bit UV and offset bits of its ISP word select. */
typedef unsigned long KMDWORD;

typedef struct {
    float x;
    float y;
    float z;
    KMDWORD u;
    KMDWORD v;
    KMDWORD base;
    KMDWORD offset;
} KmyBGVertex;

typedef struct {
    KMDWORD isp;
    KMDWORD isp2;
    KMDWORD tsp;
    KMDWORD tcw;
    KmyBGVertex v[3];
} KmyBGPlaneIn;

typedef struct {
    KMDWORD pad;
    KMDWORD size;
    KMDWORD buf[32];
} KmyBGBuffer;

typedef struct {
    float x;
    float y;
    float z;
    float u;
} KmyBGVertexF;

extern KmyBGBuffer kmyBGPlaneExtension;

int kmyRegisterBGPlane(KmyBGPlaneIn *p)
{
    KmyBGBuffer *g;
    KMDWORD isp;
    KMDWORD tex;
    KMDWORD uv16;
    KMDWORD offs;
    KMDWORD n;

    g = &kmyBGPlaneExtension;
    n = 0;
    {
        KmyBGPlaneIn *q = p;
        isp = (q->isp2 & 0xfc300000) | ((q->isp & 15) << 22);
    }
    g->buf[n++] = isp;
    g->buf[n++] = p->tsp;
    g->buf[n++] = p->tcw;
    tex = (isp >> 25) & 1;
    uv16 = (isp >> 22) & 1;
    offs = (isp >> 24) & 1;
    g->buf[n++] = *(KMDWORD *)&p->v[0].x;
    g->buf[n++] = *(KMDWORD *)&p->v[0].y;
    g->buf[n++] = *(KMDWORD *)&p->v[0].z;
    if (tex) {
        g->buf[n++] = p->v[0].u;
        if (!uv16) {
            g->buf[n++] = p->v[0].v;
        }
        g->buf[n++] = p->v[0].base;
        if (offs) {
            g->buf[n++] = p->v[0].offset;
        }
    } else {
        g->buf[n++] = p->v[0].base;
    }
    g->buf[n++] = *(KMDWORD *)&p->v[1].x;
    g->buf[n++] = *(KMDWORD *)&p->v[1].y;
    g->buf[n++] = *(KMDWORD *)&p->v[1].z;
    if (tex) {
        g->buf[n++] = p->v[1].u;
        if (!uv16) {
            g->buf[n++] = p->v[1].v;
        }
        g->buf[n++] = p->v[1].base;
        if (offs) {
            g->buf[n++] = p->v[1].offset;
        }
    } else {
        g->buf[n++] = p->v[1].base;
    }
    g->buf[n++] = *(KMDWORD *)&p->v[2].x;
    g->buf[n++] = *(KMDWORD *)&p->v[2].y;
    g->buf[n++] = *(KMDWORD *)&p->v[2].z;
    if (tex) {
        /* A float member makes SHC form this address first, as on the disc. */
        g->buf[n++] = *(KMDWORD *)&((KmyBGVertexF *)&p->v[2])->u;
        if (!uv16) {
            g->buf[n++] = p->v[2].v;
        }
        g->buf[n++] = p->v[2].base;
        if (offs) {
            g->buf[n++] = p->v[2].offset;
        }
    } else {
        g->buf[n++] = p->v[2].base;
    }
    g->size = n * 4;
    return 0;
}
