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

extern int dc_renderBusy;
extern int dc_vertexBuffDesc;
extern float dcgl_viewScaleX;
extern float dcgl_viewScaleY;
extern float dcgl_viewCenterX;
extern float dcgl_viewCenterY;
extern int dcgl_numTriangles;
extern stripHead_t dcgl_clearStripHead;
extern int dcgl_numStrips;
extern int dcgl_stripList[2560];
extern int dcgl_numVertexes;
extern int dcgl_numClippedTriangles;
extern dcvert_t dcgl_vertexes[1024];

void DC_CopyStripToSQ(int *idx, int n);
void Sys_Error(const char *fmt, ...);
int kmStartStrip(void *desc, stripHead_t *head);
int kmSetVertex(void *desc, void *vertex, int type, int size);

int dc_triangleEdges[2][4] = {
    { 0, 1, 2, 0 },
    { 0, 2, 1, 0 }
};

void DC_RenderDoneCallback(void)
{
    dc_renderBusy = 0;
}

#pragma inline(DC_DrawStrip)
void DC_DrawStrip(int *idx, int n)
{
    dcgl_numTriangles += n - 2;
    dcgl_numStrips++;
    DC_CopyStripToSQ(idx, n);
}

void DC_DrawClippedStrip(int *idx, int n)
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
        next = dcgl_numVertexes;
        for (j = 0; j < 3; j++) {
            a = p[dc_triangleEdges[odd][j]];
            b = p[dc_triangleEdges[odd][j + 1]];
            clipA = dcgl_vertexes[a].clip;
            clipB = dcgl_vertexes[b].clip;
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

                va = &dcgl_vertexes[a];
                vb = &dcgl_vertexes[b];
                v = &dcgl_vertexes[next].vert;
                *out++ = next;
                frac = (va->w + va->z) / (va->w + va->z - vb->w - vb->z);
                oow = 1.0f / (va->w + frac * (vb->w - va->w));
                v->x = dcgl_viewScaleX * (va->x + frac * (vb->x - va->x)) * oow + dcgl_viewCenterX;
                v->y = dcgl_viewScaleY * (va->y + frac * (vb->y - va->y)) * oow + dcgl_viewCenterY;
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
            DC_DrawStrip(strip, num);
            dcgl_numClippedTriangles += num - 2;
        }
        odd ^= 1;
    }
}

void DC_BuildStripList(const int *indexes, int count)
{
    int last[3];
    int *p;
    int *length;
    int num;
    int flip;
    int i;
    int n;

    p = dcgl_stripList;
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
    n = p - dcgl_stripList;
    if (n >= 2560) {
        Sys_Error("DC_BuildStripList: strip list overflow - %d", p - dcgl_stripList);
    }
}

void DC_ClearDepth(void)
{
    kmVertex3_t verts[4];
    kmVertex3_t *v;
    int i;
    float x, y, w, h;

    x = dcgl_viewCenterX - dcgl_viewScaleX;
    y = dcgl_viewScaleY + dcgl_viewCenterY;
    w = dcgl_viewScaleX + dcgl_viewCenterX;
    h = dcgl_viewCenterY - dcgl_viewScaleY;
    kmStartStrip(&dc_vertexBuffDesc, &dcgl_clearStripHead);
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
        kmSetVertex(&dc_vertexBuffDesc, v, 0, 32);
    }
}

#define SPREAD(n) (((n) & 1) | ((((n) >> 1) & 1) << 2) | ((((n) >> 2) & 1) << 4) | ((((n) >> 3) & 1) << 6) \
    | ((((n) >> 4) & 1) << 8) | ((((n) >> 5) & 1) << 10) | ((((n) >> 6) & 1) << 12) | ((((n) >> 7) & 1) << 14) \
    | ((((n) >> 8) & 1) << 16) | ((((n) >> 9) & 1) << 18))

void DC_TwiddleTexture(const char *src, char *dst, int width, int bits)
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

void DC_Printf(const char *fmt, ...)
{
    char msg[128];

    (void)fmt;
    (void)msg;
}
