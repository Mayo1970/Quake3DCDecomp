/* DC OpenGL emulation over Kamui: texture upload, render state and immediate mode. */
#define NULL ((void *)0)

/* OpenGL names, with the values of gl.h. */
#define GL_ZERO 0
#define GL_ONE 1
#define GL_TRIANGLE_STRIP 5
#define GL_DEPTH_BUFFER_BIT 0x0100
#define GL_NEVER 0x0200
#define GL_LESS 0x0201
#define GL_EQUAL 0x0202
#define GL_LEQUAL 0x0203
#define GL_GREATER 0x0204
#define GL_NOTEQUAL 0x0205
#define GL_GEQUAL 0x0206
#define GL_ALWAYS 0x0207
#define GL_SRC_COLOR 0x0300
#define GL_ONE_MINUS_SRC_COLOR 0x0301
#define GL_SRC_ALPHA 0x0302
#define GL_ONE_MINUS_SRC_ALPHA 0x0303
#define GL_DST_ALPHA 0x0304
#define GL_ONE_MINUS_DST_ALPHA 0x0305
#define GL_DST_COLOR 0x0306
#define GL_ONE_MINUS_DST_COLOR 0x0307
#define GL_SRC_ALPHA_SATURATE 0x0308
#define GL_BACK 0x0405
#define GL_CULL_FACE 0x0B44
#define GL_DEPTH_TEST 0x0B71
#define GL_STENCIL_TEST 0x0B90
#define GL_ALPHA_TEST 0x0BC0
#define GL_BLEND 0x0BE2
#define GL_MAX_TEXTURE_SIZE 0x0D33
#define GL_TEXTURE_2D 0x0DE1
#define GL_MODELVIEW 0x1700
#define GL_TEXTURE_WRAP_S 0x2802
#define GL_TEXTURE_WRAP_T 0x2803
#define GL_CLAMP 0x2900
#define GL_CLIP_PLANE0 0x3000
#define GL_POLYGON_OFFSET_FILL 0x8037
#define GL_VERTEX_ARRAY 0x8074
#define GL_COLOR_ARRAY 0x8076
#define GL_TEXTURE_COORD_ARRAY 0x8078

/* Kamui2 names. Depth is 1/w here, so each depth compare mode is the reverse of the GL one. */
#define KM_NOCULLING 0
#define KM_CULLCCW 2
#define KM_CULLCW 3
#define KM_IGNORE 0
#define KM_LESS 1
#define KM_EQUAL 2
#define KM_LESSEQUAL 3
#define KM_GREATER 4
#define KM_NOTEQUAL 5
#define KM_GREATEREQUAL 6
#define KM_ALWAYS 7
#define KM_DESTALPHA 2
#define KM_DESTCOLOR 3
#define KM_INVDESTALPHA 4
#define KM_INVDESTCOLOR 5
#define KM_INVSRCALPHA 6
#define KM_INVSRCCOLOR 7
#define KM_SRCALPHA 8
#define KM_SRCCOLOR 9
#define KM_ONE 10
#define KM_ZERO 11
#define KM_NOCLAMP 0
#define KM_CLAMP_V 1
#define KM_CLAMP_U 2
#define KM_CLAMP_UV 3
#define KM_TRANS_POLYGON 2
#define KM_TEXTURE_RGB565 0x01
#define KM_TEXTURE_ARGB4444 0x02
#define KM_TEXTURE_TWIDDLED 0x0100
#define KM_TEXTURE_RECTANGLE 0x0900

#define TEX_FORMAT_PVR 6969 /* qglTexImage2D format for the data of a PVR file */
#define MAX_IMM_VERTEXES 128
#define MAX_LOCKED_VERTEXES 1024

/* dcgl_dirtyState: changes that DC_FlushState must write to the strip head. */
#define DIRTY_CLEAR 1
#define DIRTY_CULL 2
#define DIRTY_DEPTH_FUNC 4
#define DIRTY_DEPTH_WRITE 8
#define DIRTY_BLEND 48
#define DIRTY_CLAMP 64
#define DIRTY_TEXTURE 256

/* dcgl_arrayState: work done since qglLockArraysEXT, plus the client state at the lock. */
#define DONE_STRIPS 1
#define DONE_TEXCOORDS 2
#define DONE_COLORS 4
#define CLIENT_VERTEXES 16
#define CLIENT_TEXCOORDS 32
#define CLIENT_COLORS 64

/* Second word of each strip in dcgl_stripList. */
#define STRIP_HIDDEN 0
#define STRIP_VISIBLE 1
#define STRIP_CLIPPED 2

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

extern trGlobals_t tr;
extern int qglMultiTexCoord2fARB;
extern int qglActiveTextureARB;
extern int qglClientActiveTextureARB;

extern int dc_renderBusy;
extern int dc_frameBuffers;
extern int dc_kmConfig;
extern int dc_vertexBuffDesc;
extern int dc_stripContext;

extern float dcgl_viewScaleX;
extern float dcgl_viewScaleY;
extern float dcgl_viewCenterX;
extern float dcgl_viewCenterY;
extern int dcgl_numTriangles;
extern int dcgl_dirtyState;
extern int dcgl_xmtrxValid;
extern int dcgl_matrixDepth[2];
extern int dcgl_kmCullMode;
extern int dcgl_kmDepthMode;
extern int dcgl_kmZWriteDisable;
extern int dcgl_kmBlendSrc;
extern int dcgl_kmBlendDst;
extern stripHead_t dcgl_stripHead;
extern stripHead_t dcgl_defaultStripHead;
extern stripHead_t dcgl_clearStripHead;
extern int dcgl_clampUV;
extern int g_8c301574;
extern int dcgl_numStrips;
extern int dcgl_stripList[2560];
extern int dcgl_texMemFree;
extern int dcgl_texMemReady;
extern int dcgl_numVertexes;
extern int dcgl_numClippedTriangles;
extern int dcgl_cullFace;
extern int dcgl_cullEnabled;
extern int dcgl_textureEnabled;
extern float dcgl_wrapS;
extern float dcgl_wrapT;
extern int dcgl_depthFunc;
extern int dcgl_depthMask;
extern int dcgl_depthTestEnabled;
extern int dcgl_blendEnabled;
extern int dcgl_blendSrc;
extern int dcgl_blendDst;
extern int dcgl_alphaTestEnabled;
extern int dcgl_stencilTestEnabled;
extern int dcgl_colorSize;
extern int dcgl_colorType;
extern int dcgl_colorStride;
extern const char *dcgl_colorPointer;
extern int dcgl_texCoordSize;
extern int dcgl_texCoordType;
extern int dcgl_texCoordStride;
extern const char *dcgl_texCoordPointer;
extern int dcgl_vertexSize;
extern int dcgl_vertexType;
extern int dcgl_vertexStride;
extern const char *dcgl_vertexPointer;
extern int dcgl_elements[MAX_IMM_VERTEXES];
extern int dcgl_numElements;
extern int dcgl_beginMode;
extern int dcgl_numImmTexCoords;
extern int dcgl_numImmVertexes;
extern int dcgl_arrayState;
extern int dcgl_clientState;
extern int dcgl_matrixMode;
extern int dcgl_clipPlaneEnabled;
extern image_t *dcgl_currentTexture;
extern image_t *dcgl_stripTexture;
extern float dcgl_immTexCoords[MAX_IMM_VERTEXES][2];
extern float dcgl_immVertexes[MAX_IMM_VERTEXES][3];
extern int dcgl_fullScreen;
extern int dcgl_displayX;
extern int dcgl_displayY;
extern dcvert_t dcgl_vertexes[MAX_LOCKED_VERTEXES];
typedef struct {
    float m[16];
} matrix_t;

extern matrix_t dcgl_matrixStack[2][2];
extern float dcgl_tempMatrix[16];

void Com_DPrintf(const char *fmt, ...);
void Com_Error(int code, const char *fmt, ...);
void *Hunk_AllocateTempMemory(int size);
void Hunk_FreeTempMemory(void *buf);
void *memset(void *d, int c, unsigned long n);
void Com_Memcpy(void *dest, const void *src, int count);
void Sys_Error(const char *fmt, ...);
void DC_AssertFailed(const char *file, int line);
void DC_LoadXMTRX(float *m);
void DC_MultXMTRX(float *m);
void DC_MultMatrixAligned(float *a, float *b, float *c);
int Sys_Milliseconds(void);
void R_ImageList_f(void);
void DC_BuildStripList(const int *indexes, int count);
void DC_DrawStrip(int *idx, int n);
void DC_DrawClippedStrip(int *idx, int n);
void DC_ClearDepth(void);
void DC_TwiddleTexture(const void *src, void *dst, int width, int bits);
void _builtin_ftrv(float *a, float *b);
void _builtin_fsca(long angle, float *sinv, float *cosv);
int kmCreateTextureSurface(void *surface, int width, int height, int type);
int kmFreeTexture(void *surface);
int kmLoadTexture(void *surface, const void *data);
int kmGetFreeTextureMem(int *freeMem, int *ready);
int kmChangeStripCullingMode(stripHead_t *head, int mode);
int kmChangeStripDepthCompareMode(stripHead_t *head, int mode);
int kmChangeStripZWriteDisable(stripHead_t *head, int flag);
int kmChangeStripBlendingMode(stripHead_t *head, int param, int src, int dst);
int kmChangeStripClampUV(stripHead_t *head, int param, int mode);
int kmChangeStripTextureSurface(stripHead_t *head, int param, void *surface);
int kmChangeStripListType(stripHead_t *head, int mode);
int kmStartStrip(void *buffer, stripHead_t *head);
int kmAdjustDisplayCenter(int x, int y);
int kmGetTexture(void *a, int b);
int kmGenerateStripHead03(stripHead_t *head, void *context);
int kmGenerateStripHead00(stripHead_t *head, void *context);
int kmGarbageCollectTexture(void);
int kmSetRegionClipping(int x0, int y0, int x1, int y1);
long kmSetVirticalFilterMode(int mode);
int kmBeginScene(void *a);
int kmBeginPass(void *a);
int kmEndPass(void *a);
long kmRenderRect(int a);
long kmRender(int a);
int kmEndScene(void *a);
void pdExecPeripheralServer(void);
void pdMouseExecServer(void);

#define CURMAT (dcgl_matrixStack[dcgl_matrixMode] + dcgl_matrixDepth[dcgl_matrixMode])
#define CURMATRIX ((float *)CURMAT)

void DC_WaitForRender(void)
{
    int start, now;

    if (dc_renderBusy) {
        start = Sys_Milliseconds();
        do {
            now = Sys_Milliseconds();
            if (now - start > 500) {
                dc_renderBusy = 0;
                break;
            }
        } while (dc_renderBusy);
    }
}

int DC_CreateTexture(void *surface, int width, int height, int type)
{
    int tries;
    int ret;
    int i;
    int oldest;
    image_t *image;
    image_t *best;

    tries = 0;
    for (;;) {
        ret = kmCreateTextureSurface(surface, width, height, type);
        if (ret != 3) {
            break;
        }
        if (!tries) {
            Com_DPrintf("Loading Failure: %s\n", dcgl_currentTexture);
            DC_WaitForRender();
        }
        best = NULL;
        oldest = 0x7fffffff;
        for (i = 0; i < tr.numImages; i++) {
            image = tr.images[i];
            if (image->tag && image->tag <= tr.tag && image->data
                && image->frameUsed != tr.frameCount && oldest > image->frameUsed) {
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

void DC_UpdateCullMode(void)
{
    int mode;

    if (dcgl_cullEnabled) {
        if (dcgl_cullFace == GL_BACK) {
            mode = KM_CULLCW;
        } else {
            mode = KM_CULLCCW;
        }
    } else {
        mode = KM_NOCULLING;
    }
    if (dcgl_kmCullMode != mode) {
        dcgl_dirtyState |= DIRTY_CULL;
        dcgl_kmCullMode = mode;
    }
}

void DC_UpdateDepthMode(void)
{
    int func;
    int nowrite;

    if (dcgl_depthTestEnabled) {
        switch (dcgl_depthFunc) {
        case GL_NEVER:
            func = KM_IGNORE;
            break;
        case GL_LESS:
            func = KM_GREATER;
            break;
        case GL_EQUAL:
            func = KM_EQUAL;
            break;
        case GL_LEQUAL:
            func = KM_GREATEREQUAL;
            break;
        case GL_GREATER:
            func = KM_LESS;
            break;
        case GL_NOTEQUAL:
            func = KM_NOTEQUAL;
            break;
        case GL_GEQUAL:
            func = KM_LESSEQUAL;
            break;
        case GL_ALWAYS:
            func = KM_ALWAYS;
            break;
        }
        nowrite = !dcgl_depthMask;
    } else {
        func = KM_ALWAYS;
        nowrite = 1;
    }
    if (dcgl_kmDepthMode != func) {
        dcgl_kmDepthMode = func;
        dcgl_dirtyState |= DIRTY_DEPTH_FUNC;
    }
    if (dcgl_kmZWriteDisable != nowrite) {
        dcgl_kmZWriteDisable = nowrite;
        dcgl_dirtyState |= DIRTY_DEPTH_WRITE;
    }
}

int TranslateBlendFactor(int factor)
{
    switch (factor) {
    case GL_ZERO:
        return KM_ZERO;
    case GL_ONE:
        return KM_ONE;
    case GL_SRC_COLOR:
        return KM_SRCCOLOR;
    case GL_ONE_MINUS_SRC_COLOR:
        return KM_INVSRCCOLOR;
    case GL_DST_COLOR:
        return KM_DESTCOLOR;
    case GL_ONE_MINUS_DST_COLOR:
        return KM_INVDESTCOLOR;
    case GL_SRC_ALPHA:
    case GL_SRC_ALPHA_SATURATE:
        return KM_SRCALPHA;
    case GL_ONE_MINUS_SRC_ALPHA:
        return KM_INVSRCALPHA;
    case GL_DST_ALPHA:
        return KM_DESTALPHA;
    case GL_ONE_MINUS_DST_ALPHA:
        return KM_INVDESTALPHA;
    }
    Sys_Error("TranslateBlendFactor: unsupported factor %d", factor);
    return 0;
}

void DC_UpdateBlendMode(void)
{
    int src, dst;

    if (dcgl_blendEnabled) {
        src = TranslateBlendFactor(dcgl_blendSrc);
        dst = TranslateBlendFactor(dcgl_blendDst);
    } else {
        src = KM_ONE;
        dst = KM_ZERO;
    }
    if (dcgl_kmBlendSrc != src || dcgl_kmBlendDst != dst) {
        dcgl_kmBlendSrc = src;
        dcgl_kmBlendDst = dst;
        dcgl_dirtyState |= DIRTY_BLEND;
    }
}

void DC_FlushState(void)
{
    if (dcgl_dirtyState & DIRTY_CLEAR) {
        DC_ClearDepth();
    }
    if (dcgl_dirtyState & DIRTY_CULL) {
        kmChangeStripCullingMode(&dcgl_stripHead, dcgl_kmCullMode);
    }
    if (dcgl_dirtyState & DIRTY_DEPTH_FUNC) {
        kmChangeStripDepthCompareMode(&dcgl_stripHead, dcgl_kmDepthMode);
    }
    if (dcgl_dirtyState & DIRTY_DEPTH_WRITE) {
        kmChangeStripZWriteDisable(&dcgl_stripHead, dcgl_kmZWriteDisable);
    }
    if (dcgl_dirtyState & DIRTY_BLEND) {
        kmChangeStripBlendingMode(&dcgl_stripHead, 0, dcgl_kmBlendSrc, dcgl_kmBlendDst);
    }
    if (dcgl_dirtyState & DIRTY_CLAMP) {
        kmChangeStripClampUV(&dcgl_stripHead, 0, dcgl_clampUV);
    }
    if (dcgl_dirtyState & DIRTY_TEXTURE) {
        kmChangeStripTextureSurface(&dcgl_stripHead, 0, &dcgl_currentTexture->data);
    }
    kmStartStrip(&dc_vertexBuffDesc, &dcgl_stripHead);
    dcgl_dirtyState = 0;
}

void DC_SetDisplayCenter(int x, int y)
{
    dcgl_displayX = x;
    dcgl_displayY = y;
    kmAdjustDisplayCenter(x, y);
}

void fn_8c056274(void)
{
}

void qglArrayElement(int i)
{
    dcgl_elements[dcgl_numElements++] = i;
    if (dcgl_numElements >= MAX_IMM_VERTEXES) {
        Sys_Error("qglArrayElement: overflow %d elements", MAX_IMM_VERTEXES);
    }
}

void qglBegin(int mode)
{
    dcgl_numElements = 0;
    dcgl_numImmTexCoords = 0;
    dcgl_numImmVertexes = 0;
    switch (mode) {
    case GL_TRIANGLE_STRIP:
        dcgl_beginMode = GL_TRIANGLE_STRIP;
        break;
    default:
        dcgl_beginMode = 0;
        break;
    }
}

void qglBindTexture(image_t *image)
{
    if (image) {
        image->frameUsed = tr.frameCount;
        dcgl_currentTexture = image;
        if (dcgl_clampUV != image->clampUV) {
            dcgl_clampUV = image->clampUV;
            dcgl_dirtyState |= DIRTY_CLAMP;
        }
        if (dcgl_stripTexture != dcgl_currentTexture) {
            dcgl_stripTexture = dcgl_currentTexture;
            dcgl_dirtyState |= DIRTY_TEXTURE;
        }
    }
}

void qglBlendFunc(int src, int dst)
{
    dcgl_blendSrc = src;
    dcgl_blendDst = dst;
    DC_UpdateBlendMode();
}

void qglClear(int bits)
{
    if ((bits & GL_DEPTH_BUFFER_BIT) && dcgl_numTriangles) {
        dcgl_dirtyState |= DIRTY_CLEAR;
    }
}

void qglClipPlane(int plane, float *equation)
{
    (void)plane;
    (void)equation;
}

void qglColor3f(float r, float g, float b)
{
    (void)r;
    (void)g;
    (void)b;
}

void qglColorPointer(int size, int type, int stride, const void *ptr)
{
    int len;

    len = size;
    if (stride > len) {
        dcgl_colorStride = stride;
    } else {
        dcgl_colorStride = len;
    }
    dcgl_colorSize = size;
    dcgl_colorType = type;
    dcgl_colorPointer = ptr;
}

void qglCullFace(int mode)
{
    dcgl_cullFace = mode;
    DC_UpdateCullMode();
}

void qglDeleteTextures(image_t *image)
{
    DC_WaitForRender();
    kmFreeTexture(&image->data);
    image->data = 0;
}

void qglDepthFunc(int func)
{
    dcgl_depthFunc = func;
    DC_UpdateDepthMode();
}

void qglDepthMask(unsigned char flag)
{
    dcgl_depthMask = flag;
    DC_UpdateDepthMode();
}

void qglDisable(int cap)
{
    switch (cap) {
    case GL_CLIP_PLANE0:
        dcgl_clipPlaneEnabled = 0;
        break;
    case GL_TEXTURE_2D:
        dcgl_textureEnabled = 1;
        break;
    case GL_CULL_FACE:
        dcgl_cullEnabled = 0;
        DC_UpdateCullMode();
        break;
    case GL_BLEND:
        dcgl_blendEnabled = 0;
        DC_UpdateBlendMode();
        break;
    case GL_DEPTH_TEST:
        dcgl_depthTestEnabled = 0;
        DC_UpdateDepthMode();
        break;
    case GL_ALPHA_TEST:
        dcgl_alphaTestEnabled = 0;
        break;
    case GL_STENCIL_TEST:
        dcgl_stencilTestEnabled = 0;
        break;
    case GL_POLYGON_OFFSET_FILL:
        break;
    default:
        Sys_Error("qglDisable: Unknwown capability");
        break;
    }
}

void qglDisableClientState(int array)
{
    switch (array) {
    case GL_VERTEX_ARRAY:
        dcgl_clientState &= ~CLIENT_VERTEXES;
        break;
    case GL_TEXTURE_COORD_ARRAY:
        dcgl_clientState &= ~CLIENT_TEXCOORDS;
        break;
    case GL_COLOR_ARRAY:
        dcgl_clientState &= ~CLIENT_COLORS;
        break;
    }
}

void qglDrawElements(int mode, int count, int type, const void *indices)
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
    if (!(dcgl_arrayState & DONE_STRIPS)) {
        DC_BuildStripList(indices, count);
        p = dcgl_stripList;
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
                v = &dcgl_vertexes[*p];
                visible &= !v->clip;
                clipped &= v->clip;
            }
            if (visible) {
                *typep = STRIP_VISIBLE;
            } else if (clipped) {
                if (0) { dcgl_numTriangles = *typep; }
                *typep = STRIP_HIDDEN;
            } else {
                *typep = STRIP_CLIPPED;
            }
        }
        if (0) { dcgl_numTriangles += *typep; }
        dcgl_arrayState |= DONE_STRIPS;
    }
    if (!(dcgl_arrayState & DONE_TEXCOORDS)) {
        v = dcgl_vertexes;
        src = dcgl_texCoordPointer;
        for (i = 0; i < dcgl_numVertexes; i++) {
            v->s = ((const float *)src)[0];
            v->t = ((const float *)src)[1];
            src += dcgl_texCoordStride;
            v++;
        }
        if (dcgl_arrayState & CLIENT_TEXCOORDS) {
            dcgl_arrayState |= DONE_TEXCOORDS;
        }
    }
    if (!(dcgl_arrayState & DONE_COLORS)) {
        src = dcgl_colorPointer;
        for (v = dcgl_vertexes, i = 0; i < dcgl_numVertexes; i++) {
            c.i = *(const unsigned int *)src;
            t = c.c.r;
            c.c.r = c.c.b;
            c.c.b = t;
            v->color = c.i;
            src = src + dcgl_colorStride;
            v++;
        }
        if (dcgl_arrayState & CLIENT_COLORS) {
            dcgl_arrayState |= DONE_COLORS;
        }
    }
    if (dcgl_dirtyState) {
        DC_FlushState();
    }
    p = dcgl_stripList;
    for (;;) {
        n = *p++;
        if (!n) {
            break;
        }
        mode = *p++;
        if (mode == STRIP_VISIBLE) {
            DC_DrawStrip(p, n);
        } else if (mode == STRIP_CLIPPED) {
            DC_DrawClippedStrip(p, n);
        }
        p += n;
    }
}

void qglEnable(int cap)
{
    switch (cap) {
    case GL_TEXTURE_2D:
        dcgl_textureEnabled = 1;
        break;
    case GL_CULL_FACE:
        dcgl_cullEnabled = 1;
        DC_UpdateCullMode();
        break;
    case GL_BLEND:
        dcgl_blendEnabled = 1;
        DC_UpdateBlendMode();
        break;
    case GL_DEPTH_TEST:
        dcgl_depthTestEnabled = 1;
        DC_UpdateDepthMode();
        break;
    case GL_ALPHA_TEST:
        dcgl_alphaTestEnabled = 1;
        break;
    case GL_STENCIL_TEST:
        dcgl_stencilTestEnabled = 1;
        break;
    case GL_POLYGON_OFFSET_FILL:
        break;
    default:
        Sys_Error("qglEnable: Unknwown capability");
        break;
    }
}

void qglEnableClientState(int array)
{
    switch (array) {
    case GL_VERTEX_ARRAY:
        dcgl_clientState |= CLIENT_VERTEXES;
        break;
    case GL_TEXTURE_COORD_ARRAY:
        dcgl_clientState |= CLIENT_TEXCOORDS;
        break;
    case GL_COLOR_ARRAY:
        dcgl_clientState |= CLIENT_COLORS;
        break;
    }
}

void qglEnd(void)
{
    color_t c;
    int idx[MAX_IMM_VERTEXES];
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

    if (dcgl_beginMode != GL_TRIANGLE_STRIP) {
        return;
    }
    {
        if (!dcgl_xmtrxValid) {
            DC_LoadXMTRX(dcgl_matrixStack[0][dcgl_matrixDepth[0]].m);
            DC_MultXMTRX(dcgl_matrixStack[1][dcgl_matrixDepth[1]].m);
            dcgl_xmtrxValid = 1;
        }
        clipped = 1;
        visible = 1;
        ip = idx;
        v = dcgl_vertexes;
        if (dcgl_numElements) {
            ep = dcgl_elements;
            for (i = 0; i < dcgl_numElements; i++) {
                n = *ep++;
                xyz = (const float *)(dcgl_vertexPointer + n * dcgl_vertexStride);
                st = (const float *)(dcgl_texCoordPointer + n * dcgl_texCoordStride);
                c.i = *(const unsigned int *)(dcgl_colorPointer + n * dcgl_colorStride);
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
                    v->sx = dcgl_viewScaleX * v->x * oow + dcgl_viewCenterX;
                    v->sy = dcgl_viewScaleY * v->y * oow + dcgl_viewCenterY;
                    v->oow = oow;
                }
                v->s = st[0];
                v->t = st[1];
                v->color = c.i;
                *ip++ = i;
                v++;
            }
        } else if (dcgl_numImmVertexes) {
            xyz = dcgl_immVertexes[0];
            st = dcgl_immTexCoords[0];
            for (i = 0; i < dcgl_numImmVertexes; i++) {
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
                    v->sx = dcgl_viewScaleX * v->x * oow + dcgl_viewCenterX;
                    v->sy = dcgl_viewScaleY * v->y * oow + dcgl_viewCenterY;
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
            if (dcgl_dirtyState) {
                DC_FlushState();
            }
            if (visible) {
                DC_DrawStrip(idx, i);
            } else {
                dcgl_numVertexes = i;
                DC_DrawClippedStrip(idx, i);
            }
        }
    }
}

void qglGetIntegerv(int pname, int *params)
{
    switch (pname) {
    case GL_MAX_TEXTURE_SIZE:
        *params = 128;
        break;
    default:
        *params = 0;
        break;
    }
}

void qglLineWidth(float width)
{
    (void)width;
}

void qglLoadIdentity(void)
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
    dcgl_xmtrxValid = 0;
}

void qglLoadMatrixf(const float *src)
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
    dcgl_xmtrxValid = 0;
}

void qglMatrixMode(int mode)
{
    if (mode == GL_MODELVIEW) {
        dcgl_matrixMode = 0;
    } else {
        dcgl_matrixMode = 1;
    }
}

void qglOrtho(float left, float right, float bottom, float top, float zNear, float zFar)
{
    matrix_t *cur;
    float *m;

    m = dcgl_tempMatrix;
    memset(m, 0, 64);
    m[0] = 2.0f / (right - left);
    m[5] = 2.0f / (top - bottom);
    m[10] = -2.0f / (zFar - zNear);
    m[12] = (-left - right) / (right - left);
    m[13] = (-bottom - top) / (top - bottom);
    m[14] = (-zNear - zFar) / (zFar - zNear);
    m[15] = 1.0f;
    cur = CURMAT;
    DC_MultMatrixAligned(m, cur->m, cur->m);
}

void qglPopMatrix(void)
{
    dcgl_matrixDepth[dcgl_matrixMode]--;
    if (dcgl_matrixDepth[dcgl_matrixMode] < 0) {
        Sys_Error("qglPopMatrix: matrix underflow");
    }
    dcgl_xmtrxValid = 0;
}

void qglPushMatrix(void)
{
    int i;

    dcgl_matrixDepth[dcgl_matrixMode]++;
    if (dcgl_matrixDepth[dcgl_matrixMode] >= 2) {
        Sys_Error("qglPushMatrix: matrix overflow");
    }
    i = dcgl_matrixDepth[dcgl_matrixMode];
    Com_Memcpy((float *)(dcgl_matrixStack[dcgl_matrixMode] + i),
        (float *)(dcgl_matrixStack[dcgl_matrixMode] + (i - 1)), 64);
    dcgl_xmtrxValid = 0;
}

typedef struct { int x; } dma_t;
void qglReadPixels(void *dest)
{
    while (dc_renderBusy) {
    }
    kmGetTexture(dest, ((dma_t *)&dc_frameBuffers)->x);
}

void qglRotatef(float x, float y, float z)
{
    matrix_t *m;
    matrix_t *cur;
    float s, c;

    m = (matrix_t *)dcgl_tempMatrix;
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
        DC_MultMatrixAligned(m->m, cur->m, cur->m);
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
        DC_MultMatrixAligned(m->m, cur->m, cur->m);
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
        DC_MultMatrixAligned(m->m, cur->m, cur->m);
    }
}

void qglTexCoord2f(float s, float t)
{
    if (dcgl_numImmTexCoords >= MAX_IMM_VERTEXES) {
        Sys_Error("qglTexCoord2f: exceeded maximum coordinates %d", MAX_IMM_VERTEXES);
    }
    dcgl_immTexCoords[dcgl_numImmTexCoords][0] = s;
    dcgl_immTexCoords[dcgl_numImmTexCoords][1] = t;
    dcgl_numImmTexCoords++;
}

void qglTexCoord2fv(const float *v)
{
    if (dcgl_numImmTexCoords >= MAX_IMM_VERTEXES) {
        Sys_Error("qglTexCoord2fv: exceeded maximum coordinates %d", MAX_IMM_VERTEXES);
    }
    dcgl_immTexCoords[dcgl_numImmTexCoords][0] = v[0];
    dcgl_immTexCoords[dcgl_numImmTexCoords][1] = v[1];
    dcgl_numImmTexCoords++;
}

void qglTexCoordPointer(int size, int type, int stride, const void *ptr)
{
    if (stride > size * 4) {
        dcgl_texCoordStride = stride;
    } else {
        dcgl_texCoordStride = size * 4;
    }
    dcgl_texCoordSize = size;
    dcgl_texCoordType = type;
    dcgl_texCoordPointer = ptr;
}

typedef struct {
    int unknown0[2];
    int format;
    int unknown1;
} texhead_t;

void qglTexImage2D(int format, int width, int height, const void *data)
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

    dcgl_currentTexture->tag = tr.tag;
    switch (format) {
    case 3:
        fmt = KM_TEXTURE_RGB565;
        break;
    case 4:
        fmt = KM_TEXTURE_ARGB4444;
        break;
    case TEX_FORMAT_PVR:
        err = DC_CreateTexture(&dcgl_currentTexture->data, width, height, ((const texhead_t *)data)->format);
        if (err) {
            DC_AssertFailed("dc/dc_gl.c", 1150);
        }
        err = kmLoadTexture(&dcgl_currentTexture->data, (const texhead_t *)data + 1);
        if (err) {
            DC_AssertFailed("dc/dc_gl.c", 1153);
        }
        kmGetFreeTextureMem(&dcgl_texMemFree, &dcgl_texMemReady);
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
            case KM_TEXTURE_RGB565:
                *dst = ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3);
                break;
            case KM_TEXTURE_ARGB4444:
                *dst = ((a >> 4) << 12) | ((r >> 4) << 8) | ((g >> 4) << 4) | (b >> 4);
                break;
            }
            dst++;
        }
    }
    if (width == height) {
        buf = Hunk_AllocateTempMemory(width * height * 2);
        DC_TwiddleTexture(data, buf, width, 16);
        err = DC_CreateTexture(&dcgl_currentTexture->data, width, height, fmt | KM_TEXTURE_TWIDDLED);
        if (err) {
            DC_AssertFailed("dc/dc_gl.c", 1193);
        }
        err = kmLoadTexture(&dcgl_currentTexture->data, buf);
        if (err) {
            DC_AssertFailed("dc/dc_gl.c", 1196);
        }
        Hunk_FreeTempMemory(buf);
    } else {
        err = DC_CreateTexture(&dcgl_currentTexture->data, width, height, fmt | KM_TEXTURE_RECTANGLE);
        if (err) {
            DC_AssertFailed("dc/dc_gl.c", 1204);
        }
        err = kmLoadTexture(&dcgl_currentTexture->data, data);
        if (err) {
            DC_AssertFailed("dc/dc_gl.c", 1207);
        }
    }
    kmGetFreeTextureMem(&dcgl_texMemFree, &dcgl_texMemReady);
}

void qglTexParameterf(int target, int pname, float param)
{
    int mode;

    (void)target;
    switch (pname) {
    case GL_TEXTURE_WRAP_S:
        dcgl_wrapS = param;
        break;
    case GL_TEXTURE_WRAP_T:
        dcgl_wrapT = param;
        break;
    default:
        return;
    }
    if (dcgl_wrapS == (float)GL_CLAMP && dcgl_wrapT == (float)GL_CLAMP) {
        mode = KM_CLAMP_UV;
    } else if (dcgl_wrapS == (float)GL_CLAMP && dcgl_wrapT != (float)GL_CLAMP) {
        mode = KM_CLAMP_U;
    } else if (dcgl_wrapS != (float)GL_CLAMP && dcgl_wrapT == (float)GL_CLAMP) {
        mode = KM_CLAMP_V;
    } else {
        mode = KM_NOCLAMP;
    }
    dcgl_currentTexture->clampUV = mode;
    if (dcgl_clampUV != mode) {
        dcgl_clampUV = mode;
        dcgl_dirtyState |= DIRTY_CLAMP;
    }
}

void qglTranslatef(float x, float y, float z)
{
    matrix_t *cur;

    memset(dcgl_tempMatrix, 0, 64);
    dcgl_tempMatrix[0] = 1.0f;
    dcgl_tempMatrix[5] = 1.0f;
    dcgl_tempMatrix[10] = 1.0f;
    dcgl_tempMatrix[12] = x;
    dcgl_tempMatrix[13] = y;
    dcgl_tempMatrix[14] = z;
    dcgl_tempMatrix[15] = 1.0f;
    cur = CURMAT;
    DC_MultMatrixAligned(dcgl_tempMatrix, cur->m, cur->m);
}

void qglVertex2f(float x, float y)
{
    if (dcgl_numImmVertexes >= MAX_IMM_VERTEXES) {
        Sys_Error("qglVertex2f: exceeded maximum coordinates %d", MAX_IMM_VERTEXES);
    }
    dcgl_immVertexes[dcgl_numImmVertexes][0] = x;
    dcgl_immVertexes[dcgl_numImmVertexes][1] = y;
    dcgl_immVertexes[dcgl_numImmVertexes][2] = 0.0f;
    dcgl_numImmVertexes++;
}

void qglVertex3f(float x, float y, float z)
{
    if (dcgl_numImmVertexes >= MAX_IMM_VERTEXES) {
        Sys_Error("qglVertex3f: exceeded maximum coordinates %d", MAX_IMM_VERTEXES);
    }
    dcgl_immVertexes[dcgl_numImmVertexes][0] = x;
    dcgl_immVertexes[dcgl_numImmVertexes][1] = y;
    dcgl_immVertexes[dcgl_numImmVertexes][2] = z;
    dcgl_numImmVertexes++;
}

void qglVertex3fv(const float *v)
{
    if (dcgl_numImmVertexes >= MAX_IMM_VERTEXES) {
        Sys_Error("qglVertex3fv: exceeded maximum coordinates %d", MAX_IMM_VERTEXES);
    }
    dcgl_immVertexes[dcgl_numImmVertexes][0] = v[0];
    dcgl_immVertexes[dcgl_numImmVertexes][1] = v[1];
    dcgl_immVertexes[dcgl_numImmVertexes][2] = v[2];
    dcgl_numImmVertexes++;
}

void qglVertexPointer(int size, int type, int stride, const void *ptr)
{
    if (stride > size * 4) {
        dcgl_vertexStride = stride;
    } else {
        dcgl_vertexStride = size * 4;
    }
    dcgl_vertexSize = size;
    dcgl_vertexType = type;
    dcgl_vertexPointer = ptr;
}

void DC_BeginFrame(void);
void DC_EndFrame(int show);

void DC_SetRenderArea(int x, int y, int w, int h)
{
    if (w == 640 && h == 480) {
        if (!dcgl_fullScreen) {
            kmSetRegionClipping(0, 0, 19, 14);
            DC_BeginFrame();
            DC_EndFrame(1);
            DC_BeginFrame();
            DC_EndFrame(1);
            dcgl_fullScreen = 1;
            kmSetVirticalFilterMode(1);
            kmAdjustDisplayCenter(dcgl_displayX, dcgl_displayY);
        }
    } else {
        if (dcgl_fullScreen) {
            DC_BeginFrame();
            DC_EndFrame(1);
            DC_BeginFrame();
            DC_EndFrame(1);
            dcgl_fullScreen = 0;
            kmSetVirticalFilterMode(0);
            kmAdjustDisplayCenter(dcgl_displayX, dcgl_displayY + 8);
        }
        kmSetRegionClipping(x >> 5, y >> 5, (x + w - 1) >> 5, (y + h - 1) >> 5);
    }
}

void qglViewport(int x, int y, int w, int h)
{
    dcgl_viewScaleX = w / 2;
    dcgl_viewCenterX = x + w / 2;
    dcgl_viewScaleY = -h / 2;
    dcgl_viewCenterY = y + h / 2;
}

void qglLockArraysEXT(int first, int count)
{
    dcvert_t *v;
    int i;
    const char *src;
    float oow;

    (void)first;
    if (count >= MAX_LOCKED_VERTEXES) {
        Sys_Error("qglDrawElements: vertex cache overflow - %d", count);
    }
    dcgl_arrayState = dcgl_clientState;
    if (!dcgl_xmtrxValid) {
        DC_LoadXMTRX(dcgl_matrixStack[0][dcgl_matrixDepth[0]].m);
        DC_MultXMTRX(dcgl_matrixStack[1][dcgl_matrixDepth[1]].m);
        dcgl_xmtrxValid = 1;
    }
    dcgl_numVertexes = count;
    v = dcgl_vertexes;
    src = dcgl_vertexPointer;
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
            v->sx = dcgl_viewScaleX * v->x * oow + dcgl_viewCenterX;
            v->sy = dcgl_viewScaleY * v->y * oow + dcgl_viewCenterY;
            v->oow = oow;
        }
        v++;
        src += dcgl_vertexStride;
    }
}

void qglUnlockArraysEXT(void)
{
    dcgl_arrayState = 0;
}

void DC_InitGL(void)
{
    int err;

    memset(&dcgl_defaultStripHead, 0, 64);
    err = kmGenerateStripHead03(&dcgl_defaultStripHead, &dc_stripContext);
    if (err) {
        DC_AssertFailed("dc/dc_gl.c", 1463);
    }
    memset(&dcgl_clearStripHead, 0, 64);
    err = kmGenerateStripHead00(&dcgl_clearStripHead, &dc_stripContext);
    if (err) {
        DC_AssertFailed("dc/dc_gl.c", 1467);
    }
    kmChangeStripListType(&dcgl_clearStripHead, KM_TRANS_POLYGON);
    kmChangeStripBlendingMode(&dcgl_clearStripHead, 0, KM_ZERO, KM_ONE);
    kmChangeStripZWriteDisable(&dcgl_clearStripHead, 0);
    qglActiveTextureARB = 0;
    qglClientActiveTextureARB = 0;
    qglMultiTexCoord2fARB = 0;
    kmGarbageCollectTexture();
}

void DC_BeginFrame(void)
{
    dcgl_xmtrxValid = 0;
    dcgl_matrixDepth[0] = 0;
    dcgl_matrixDepth[1] = 0;
    dcgl_matrixMode = 1;
    qglLoadIdentity();
    dcgl_matrixMode = 0;
    qglLoadIdentity();
    dcgl_cullFace = GL_BACK;
    dcgl_cullEnabled = 0;
    dcgl_kmCullMode = KM_NOCULLING;
    dcgl_depthMask = 1;
    dcgl_depthFunc = GL_LEQUAL;
    dcgl_depthTestEnabled = 0;
    dcgl_kmDepthMode = KM_ALWAYS;
    dcgl_kmZWriteDisable = 1;
    dcgl_blendEnabled = 0;
    dcgl_blendSrc = GL_ONE;
    dcgl_blendDst = GL_ZERO;
    dcgl_kmBlendSrc = KM_ONE;
    dcgl_kmBlendDst = KM_ZERO;
    dcgl_dirtyState = 0;
    dcgl_numTriangles = 0;
    dcgl_numStrips = 0;
    dcgl_numClippedTriangles = 0;
    dcgl_clampUV = 0;
    g_8c301574 = 0;
    dcgl_stripTexture = 0;
    dcgl_currentTexture = 0;
    Com_Memcpy(&dcgl_stripHead, &dcgl_defaultStripHead, 64);
    kmBeginScene(&dc_kmConfig);
    kmBeginPass(&dc_vertexBuffDesc);
    kmStartStrip(&dc_vertexBuffDesc, &dcgl_stripHead);
}

void DC_EndFrame(int show)
{
    kmEndPass(&dc_vertexBuffDesc);
    dc_renderBusy = 1;
    if (!show) {
        kmRenderRect(1);
        kmEndScene(&dc_kmConfig);
    } else {
    if (dcgl_fullScreen) {
        kmRender(0);
    } else {
        kmRenderRect(0);
    }
    kmEndScene(&dc_kmConfig);
    pdExecPeripheralServer();
    pdMouseExecServer();
    }
}
