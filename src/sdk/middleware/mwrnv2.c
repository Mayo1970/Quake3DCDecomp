/* CRI mwRnv2 2.41km2: loads decoded movie frames into Kamui 2 textures and draws them on a strip of vertices. */
#define NULL 0
#define FALSE 0
#define TRUE 1
#define HANDLES 8
#define CORNERS 4
#define SURFACES 16
#define FRAME_BYTES ((Sint32)sizeof(Frame))
#define PICTURE_BYTES ((Sint32)sizeof(Picture))
#define OPAQUE 0xff000000UL
#define UNCACHED(image) ((Uint32 *)((Uint32)(image) | 0xa0000000UL))
#define DEFAULT_DEPTH 65536.0f
#define HALF_TEXEL 0.25f
#define NO_TEXTURE_MSG "mwRnv2AllocTex: can't alloc KMSURFACEDESC"
#define YUV420_MSG "mwRnv2LoadTexYuv420: can't load Yuv420"

#define SJ_DESTROY(sj) (*(sj)->funcs->destroy)(sj)
#define SJ_COUNT(sj, side) (*(sj)->funcs->count)(sj, side)
#define SJ_GET(sj, side, bytes, chunk) (*(sj)->funcs->get_chunk)(sj, side, bytes, chunk)
#define SJ_UNGET(sj, side, chunk) (*(sj)->funcs->unget_chunk)(sj, side, chunk)
#define SJ_PUT(sj, side, chunk) (*(sj)->funcs->put_chunk)(sj, side, chunk)

#define UPDATE_CORNER(rnv, i) mwRnv2SrfToVtex(&(rnv)->points[i], &(rnv)->vertices[i])
#define UPDATE_CORNERS(rnv) \
    mwRnv2SrfToVtexAll((rnv)->points, (rnv)->point_count, (rnv)->vertices, (rnv)->vertex_count)

typedef unsigned char Uint8;
typedef signed char Sint8;
typedef long Sint32;
typedef unsigned long Uint32;
typedef Sint32 Bool;
typedef float Float;

enum { SJ_FREE, SJ_DATA };
enum { YUV420, YUV422, PALETTE8 };
enum { STOPPED = 0, WAITING = 5, RUNNING = 7 };
enum { SHOW, HOLD, SKIP };
enum { OPAQUE_PICTURE, ADD, ALPHA, INVERSE_ALPHA, SCREEN_ALPHA, INVERSE_SCREEN_ALPHA };

/* Kamui 2 blend factors and vertex parameters. */
enum {
    KM_DSTALPHA = 2,
    KM_INVDSTALPHA = 4,
    KM_INVSRCALPHA = 6,
    KM_SRCALPHA = 8,
    KM_ONE = 10,
    KM_ZERO = 11
};
#define KM_VERTEX 0xe0000000UL
#define KM_LAST_VERTEX 0xf0000000UL
/* The render states that a changed context field needs. */
#define KM_SHADINGMODE 0x8
#define KM_SRCBLENDINGMODE 0x40
#define KM_DSTBLENDINGMODE 0x80
#define KM_USEALPHA 0x400
#define KM_CLAMPUV 0x1000
#define KM_FILTERMODE 0x4000
#define KM_TEXTURESHADINGMODE 0x20000
#define KM_PALETTEBANK 0x80000
#define KM_LISTTYPE 0x200000
#define KM_ALL_STATES 0x3f3ffff

typedef struct {
    char *data;
    Sint32 len;
} Chunk;

typedef struct Joint Joint;

typedef struct {
    void (*query)(void);
    void (*add_ref)(void);
    void (*release)(void);
    void (*destroy)(Joint *sj);
    void *(*uuid)(Joint *sj);
    void (*reset)(Joint *sj);
    void (*get_chunk)(Joint *sj, Sint32 side, Sint32 bytes, Chunk *chunk);
    void (*unget_chunk)(Joint *sj, Sint32 side, Chunk *chunk);
    void (*put_chunk)(Joint *sj, Sint32 side, Chunk *chunk);
    Sint32 (*count)(Joint *sj, Sint32 side);
} JointFuncs;

struct Joint {
    JointFuncs *funcs;
};

typedef struct {
    Sint32 format;
    Sint32 width;
    Sint32 height;
    Uint32 textures;
    Uint32 pictures;
    Sint32 work_bytes;
    char *work;
} RenderParams;

typedef struct {
    Uint32 control;
    Float x;
    Float y;
    Float z;
    Float u;
    Float v;
    Uint32 base;
    Uint32 offset;
} Vertex;

typedef struct {
    Sint32 number;
    Sint32 time;
    Sint32 unit;
    Sint32 texture;
} Frame;

typedef struct Picture Picture;

typedef struct {
    void *(*lock)(Picture *picture);
    void (*unlock)(Picture *picture);
} PictureFuncs;

struct Picture {
    PictureFuncs *funcs;
    Uint8 unknown;
    Sint8 format;
    Sint32 width;
    Sint32 height;
    Sint32 time;
    Sint32 unit;
    void *image;
    Sint32 reserved;
};

typedef struct {
    Uint32 head[3];
    Uint32 width;
    Uint32 height;
    Uint32 tail[3];
} Surface;

typedef struct {
    Uint32 states;
    Sint32 param_type;
    Sint32 list_type;
    Sint32 color_type;
    Sint32 uv_format;
    Sint32 depth_mode;
    Sint32 culling_mode;
    Sint32 screen_coordination;
    Sint32 shading_mode;
    Sint32 select_modifier;
    Bool z_write_disable;
    Sint32 src_blend;
    Sint32 dst_blend;
    Bool src_select;
    Bool dst_select;
    Sint32 fog_mode;
    Bool use_specular;
    Bool use_alpha;
    Bool ignore_texture_alpha;
    Sint32 clamp_uv;
    Sint32 flip_uv;
    Sint32 filter_mode;
    Bool super_sample;
    Sint32 mipmap_adjust;
    Sint32 texture_shading;
    Bool color_clamp;
    Uint32 palette_bank;
    Surface *surface;
    Float face_alpha;
    Float face_red;
    Float face_green;
    Float face_blue;
    Float offset_alpha;
    Float offset_red;
    Float offset_green;
    Float offset_blue;
    Uint32 parameters[12];
} Context;

typedef Sint32 (*DrawFunc)(void *obj, Sint32 time, Sint32 unit, Sint32 number);
typedef void (*ShowFunc)(void *obj, Sint32 time, Sint32 unit, Sint32 number);

typedef struct {
    Uint8 used;
    Sint32 status;
    Uint8 on;
    Context *active_context;
    Surface *active_surfaces;
    void *vertex_buffer;
    Sint32 blend;
    Sint32 format;
    Uint32 textures;
    char *frame_work;
    Uint32 picture_count;
    Sint32 width;
    Sint32 height;
    Sint32 texture_width;
    Sint32 texture_height;
    Float screen_width;
    Float screen_height;
    Float x;
    Float y;
    Float z;
    Float window_width;
    Float window_height;
    Float u;
    Float v;
    Float u_size;
    Float v_size;
    Uint32 base;
    Uint32 offset;
    DrawFunc draw;
    void *draw_obj;
    ShowFunc show;
    void *show_obj;
    Sint32 loaded;
    Frame *shown;
    Joint *pictures;
    Joint *frames;
    Joint *drawn;
    Sint32 point_count;
    Vertex *points;
    Sint32 vertex_count;
    Vertex *vertices;
    Vertex own_points[CORNERS];
    Vertex own_vertices[CORNERS];
    char frames_work[256];
    char drawn_work[64];
    Context context;
    Surface surfaces[SURFACES];
} Render;

typedef struct {
    Uint32 colors[1024];
} Palette;

void *memset(void *dst, int value, unsigned long size);
Joint *SJUNI_Create(Sint32 mode, char *work, Sint32 bytes);
void mwMngError(const char *format, ...);
Uint32 syTmrGetCount(void);
Uint32 syTmrDiffCount(Uint32 first, Uint32 second);
Sint32 kmSetPaletteMode(Sint32 mode);
Sint32 kmSetPaletteBankData(Sint32 first, Sint32 count, Palette *palette);
Sint32 kmSetStrideWidth(Sint32 width);
Sint32 kmCreateTextureSurface(Surface *surface, Sint32 width, Sint32 height, Sint32 type);
Sint32 kmLoadTexture(Surface *surface, Uint32 *image);
Sint32 kmFreeTexture(Surface *surface);
Sint32 kmLoadYUVTexture(Surface *surface, Uint32 *image, Sint32 width, Sint32 height, Sint32 format, Bool wait);
Sint32 kmProcessVertexRenderState(Context *context);
Sint32 kmSetVertexRenderState(void *buffer, Context *context);
Sint32 kmStartVertexStrip(void *buffer);
Sint32 kmSetVertex(void *buffer, Vertex *vertex, Sint32 type, Sint32 bytes);

void mwRnv2Destroy(Render *rnv);
void mwRnv2Stop(Render *rnv);
void mwRnv2InitDisp(Render *rnv, Context *context);
void mwRnv2SetVctxBlendingMode(Render *rnv, Context *context);
Surface *mwRnv2AllocTex(Sint32 format, Sint32 width, Sint32 height, Sint32 count, Surface *surfaces);
void mwRnv2ChangeTex(Render *rnv, Sint32 format, Sint32 width, Sint32 height);
void mwRnv2FreeTex(Surface *surfaces, Sint32 count);
void mwRnv2LoadTexYuv420(Render *rnv, Sint32 texture, Uint8 *image);
void mwRnv2LoadTexYuv422(Render *rnv, Sint32 texture, Uint8 *image);
void mwRnv2LoadTex(Render *rnv, Sint32 texture, Uint8 *image);
void mwRnv2SetWndDefConf(Render *rnv, Sint32 full);
void mwRnv2WndToSrf(Render *rnv);
void mwRnv2SrfToVtex(Vertex *point, Vertex *vertex);
void mwRnv2SrfToVtexAll(Vertex *points, Sint32 point_count, Vertex *vertices, Sint32 vertex_count);
void mwRnv2DispTex(Render *rnv, Sint32 texture);
Sint32 mwMvfCalcImgSize(Sint32 format, Sint32 width, Sint32 height);
Picture *mwMvfGetDispFrm(Joint *sj);
void mwMvfRelDispFrm(Joint *sj, Picture *picture);

const char mwrnv2_build[] = "\nmwRnv2 Ver.2.41km2 Build:May 30 2000 21:02:36\n";
Sint32 mwrnv2_frames_to_start = 2;
Sint32 mwrnv2_frames_in_flight = 1;
Sint32 mwg_rnv_ndrop = 0;
Sint32 mwrnv2_last_number = 0;
void *mwrnv2_vertex_buffer = NULL;
Sint32 mwrnv2_init_cnt = 0;
Render mwrnv2_renders[HANDLES];
Palette mwrnv2_palette;
Uint32 mwrnv2_yuv420_time;
Uint32 mwrnv2_yuv420_timer_time;
Uint32 mwrnv2_yuv422_time;
Uint32 mwrnv2_yuv422_timer_time;
Uint32 mwrnv2_palette_time;
Uint32 mwrnv2_palette_timer_time;

void mwRnv2LockCs(Uint32 *mask)
{
    *mask = _builtin_get_imask();
    _builtin_set_imask(15);
}

void mwRnv2UnlockCs(Uint32 *mask)
{
    _builtin_set_imask(*mask);
}

void mwRnv2SetVertexBuffer(void *buffer)
{
    mwrnv2_vertex_buffer = buffer;
}

void mwRnv2SetLatency(Sint32 latency)
{
    if (latency == 2) {
        mwrnv2_frames_in_flight = 1;
        mwrnv2_frames_to_start = 2;
    } else if (latency == 3) {
        mwrnv2_frames_in_flight = 2;
        mwrnv2_frames_to_start = 3;
    }
}

void mwRnv2Init(void)
{
    if (mwrnv2_init_cnt == 0)
        memset(mwrnv2_renders, 0, sizeof(mwrnv2_renders));
    mwrnv2_init_cnt++;
}

void mwRnv2Finish(void)
{
    Render *rnv;
    Sint32 i;

    mwrnv2_init_cnt--;
    if (mwrnv2_init_cnt == 0) {
        for (i = 0; i < HANDLES; i++) {
            rnv = &mwrnv2_renders[i];
            if (rnv->used == TRUE)
                mwRnv2Destroy(rnv);
        }
        memset(mwrnv2_renders, 0, sizeof(mwrnv2_renders));
    }
}

Sint32 mwRnv2CalcMvfWork(Sint32 format, Sint32 width, Sint32 height, Sint32 count)
{
    return (mwMvfCalcImgSize(format, width, height) + PICTURE_BYTES) * count;
}

Sint32 mwRnv2CalcWork(RenderParams *params)
{
    Sint32 pictures;
    Sint32 frames;

    pictures = mwRnv2CalcMvfWork(params->format, params->width, params->height, params->pictures);
    frames = params->textures * FRAME_BYTES;
    return pictures + frames;
}

Render *mwRnv2Create(Joint *pictures, RenderParams *params)
{
    Uint32 i;
    Sint32 image_bytes;
    Render *rnv;
    Uint32 mask;
    Chunk chunk;
    Picture *picture;
    char *next;
    char *work;
    Frame *frame;

    work = params->work;
    mwRnv2LockCs(&mask);
    for (i = 0; i < HANDLES; i++) {
        rnv = &mwrnv2_renders[i];
        if (rnv->used == FALSE)
            break;
    }
    /* Original bug: this return leaves the interrupts off. */
    if (i == HANDLES)
        return NULL;
    next = work;
    rnv->used = TRUE;
    rnv->pictures = pictures;
    rnv->on = TRUE;
    rnv->status = STOPPED;
    rnv->frames = SJUNI_Create(0, rnv->frames_work, sizeof(rnv->frames_work));
    rnv->drawn = SJUNI_Create(0, rnv->drawn_work, sizeof(rnv->drawn_work));
    if (rnv->frames == NULL || rnv->drawn == NULL) {
        for (;;) {
        }
    }
    rnv->blend = OPAQUE_PICTURE;
    rnv->screen_width = 640.0f;
    rnv->screen_height = 480.0f;
    rnv->width = params->width;
    rnv->height = params->height;
    rnv->loaded = 0;
    rnv->shown = NULL;
    rnv->draw = NULL;
    rnv->draw_obj = NULL;
    rnv->show = NULL;
    rnv->show_obj = NULL;
    rnv->base = 0xffeaeaeaUL;
    rnv->offset = OPAQUE;
    mwRnv2InitDisp(rnv, &rnv->context);
    rnv->active_context = &rnv->context;
    rnv->format = params->format;
    rnv->textures = params->textures;
    mwRnv2AllocTex(rnv->format, rnv->width, rnv->height, rnv->textures, rnv->surfaces);
    rnv->texture_width = rnv->surfaces[0].width;
    rnv->texture_height = rnv->surfaces[0].height;
    rnv->active_surfaces = rnv->surfaces;
    rnv->frame_work = next;
    for (i = 0; i < rnv->textures; i++) {
        frame = (Frame *)next;
        next += FRAME_BYTES;
        memset(frame, 0, sizeof(*frame));
        frame->texture = i;
        chunk.data = (char *)frame;
        chunk.len = FRAME_BYTES;
        SJ_PUT(rnv->frames, SJ_FREE, &chunk);
    }
    rnv->picture_count = params->pictures;
    image_bytes = mwMvfCalcImgSize(rnv->format, rnv->width, rnv->height);
    for (i = 0; i < rnv->picture_count; i++) {
        picture = (Picture *)next;
        memset(picture, 0, sizeof(*picture));
        picture->format = rnv->format;
        picture->width = rnv->width;
        picture->height = rnv->height;
        picture->image = (Uint8 *)picture + PICTURE_BYTES;
        chunk.data = (char *)picture;
        /* Original bug: this is the size of the pointer, and the next picture overlaps this one by its header. */
        chunk.len = sizeof(picture);
        SJ_PUT(rnv->pictures, SJ_FREE, &chunk);
        next += image_bytes;
    }
    rnv->point_count = rnv->vertex_count = CORNERS;
    rnv->points = rnv->own_points;
    rnv->vertices = rnv->own_vertices;
    mwRnv2SetWndDefConf(rnv, TRUE);
    rnv->vertex_buffer = mwrnv2_vertex_buffer;
    if (next - work > params->work_bytes) {
        mwRnv2Destroy(rnv);
        return NULL;
    }
    mwRnv2UnlockCs(&mask);
    return rnv;
}

void mwRnv2Destroy(Render *rnv)
{
    Uint32 mask;

    mwRnv2LockCs(&mask);
    if (rnv != NULL) {
        rnv->used = FALSE;
        SJ_DESTROY(rnv->frames);
        SJ_DESTROY(rnv->drawn);
        mwRnv2FreeTex(rnv->surfaces, rnv->textures);
    }
    mwRnv2UnlockCs(&mask);
    return;
}

void mwRnv2Start(Render *rnv)
{
    mwRnv2Stop(rnv);
    rnv->shown = NULL;
    rnv->status = WAITING;
}

void mwRnv2Stop(Render *rnv)
{
    Chunk chunk;

    for (;;) {
        SJ_GET(rnv->drawn, SJ_DATA, FRAME_BYTES, &chunk);
        if (chunk.len == 0)
            break;
        SJ_PUT(rnv->frames, SJ_FREE, &chunk);
    }
    for (;;) {
        SJ_GET(rnv->frames, SJ_DATA, FRAME_BYTES, &chunk);
        if (chunk.len == 0)
            break;
        SJ_PUT(rnv->frames, SJ_FREE, &chunk);
    }
    rnv->status = STOPPED;
}

Sint32 mwRnv2GetStat(Render *rnv)
{
    return rnv->status;
}

void mwRnv2EntryDrawCallbackFn(Render *rnv, DrawFunc func, void *obj)
{
    rnv->draw = func;
    rnv->draw_obj = obj;
}

void mwRnv2EntryDispCallbackFn(Render *rnv, ShowFunc func, void *obj)
{
    rnv->show = func;
    rnv->show_obj = obj;
}

void mwRnv2GetNumTxfrm(Render *rnv, Sint32 *waiting, Sint32 *drawn)
{
    if (waiting != NULL)
        *waiting = (Uint32)SJ_COUNT(rnv->frames, SJ_DATA) / FRAME_BYTES;
    if (drawn != NULL)
        *drawn = (Uint32)SJ_COUNT(rnv->drawn, SJ_DATA) / FRAME_BYTES;
}

Sint32 mwRnv2GetNumRoomTex(Render *rnv)
{
    Uint32 bytes;

    bytes = SJ_COUNT(rnv->frames, SJ_FREE);
    return bytes / FRAME_BYTES;
}

void mwRnv2SetCompoMode(Render *rnv, Sint32 mode)
{
    rnv->blend = mode;
    mwRnv2SetVctxBlendingMode(rnv, &rnv->context);
}

void mwRnv2SetDispSw(Render *rnv, Sint32 on)
{
    rnv->on = on;
}

Sint32 mwRnv2GetDispSw(Render *rnv)
{
    return rnv->on;
}

void mwRnv2SetWndPos(Render *rnv, Float x, Float y)
{
    rnv->x = x;
    rnv->y = y;
    mwRnv2WndToSrf(rnv);
    UPDATE_CORNERS(rnv);
}

void mwRnv2SetWndSize(Render *rnv, Float width, Float height)
{
    rnv->window_width = width;
    rnv->window_height = height;
    mwRnv2WndToSrf(rnv);
    UPDATE_CORNERS(rnv);
}

void mwRnv2SetWndZ(Render *rnv, Float z)
{
    rnv->z = z;
    mwRnv2WndToSrf(rnv);
    UPDATE_CORNERS(rnv);
}

void mwRnv2SetWndBright(Render *rnv, Uint32 level)
{
    rnv->base = (level << 16) | (level << 8) | level | OPAQUE;
    mwRnv2WndToSrf(rnv);
    UPDATE_CORNERS(rnv);
}

Uint32 mwRnv2GetWndBright(Render *rnv)
{
    return rnv->base & 0xff;
}

void mwRnv2SetWndBrightOfst(Render *rnv, Uint32 level)
{
    rnv->offset = (level << 16) | (level << 8) | level | OPAQUE;
    mwRnv2WndToSrf(rnv);
    UPDATE_CORNERS(rnv);
}

Uint32 mwRnv2GetWndBrightOfst(Render *rnv)
{
    return rnv->offset & 0xff;
}

void mwRnv2SetWndImgPos(Render *rnv, Float u, Float v)
{
    rnv->u = u;
    rnv->v = v;
    mwRnv2WndToSrf(rnv);
    UPDATE_CORNERS(rnv);
}

void mwRnv2SetWndImgSize(Render *rnv, Float width, Float height)
{
    rnv->u_size = width / (Float)rnv->texture_width;
    rnv->v_size = height / (Float)rnv->texture_height;
    mwRnv2WndToSrf(rnv);
    UPDATE_CORNERS(rnv);
}

Surface *mwRnv2GetSrf(Render *rnv, Sint32 texture)
{
    return &rnv->surfaces[texture];
}

Surface *mwRnv2GetCurSrf(Render *rnv)
{
    if (rnv->shown == NULL)
        return NULL;
    return mwRnv2GetSrf(rnv, rnv->shown->texture);
}

void mwRnv2SetSrfCtrl(Render *rnv, Uint32 i, Uint32 control)
{
    rnv->points[i].control = control;
    UPDATE_CORNER(rnv, i);
}

Uint32 mwRnv2GetSrfCtrl(Render *rnv, Uint32 i)
{
    return rnv->points[i].control;
}

void mwRnv2SetSrfPos(Render *rnv, Uint32 i, Float x, Float y, Float z)
{
    rnv->points[i].x = x;
    rnv->points[i].y = y;
    rnv->points[i].z = z;
    UPDATE_CORNER(rnv, i);
}

void mwRnv2GetSrfPos(Render *rnv, Uint32 i, Float *x, Float *y, Float *z)
{
    *x = rnv->points[i].x;
    *y = rnv->points[i].y;
    *z = rnv->points[i].z;
}

#define BYTE(level) ((Uint32)(Sint32)((level) * 255.0f))
#define PACK(a, r, g, b) ((BYTE(a) << 24) | (BYTE(r) << 16) | (BYTE(g) << 8) | BYTE(b))
#define UNPACK(color, a, r, g, b) \
    *(a) = (Float)(((color) >> 24) & 0xff) / 255.0f; \
    *(r) = (Float)(((color) >> 16) & 0xff) / 255.0f; \
    *(g) = (Float)(((color) >> 8) & 0xff) / 255.0f; \
    *(b) = (Float)((color) & 0xff) / 255.0f

void mwRnv2SetSrfBright(Render *rnv, Uint32 i, Float a, Float r, Float g, Float b)
{
    rnv->points[i].base = PACK(a, r, g, b);
    UPDATE_CORNER(rnv, i);
}

void mwRnv2GetSrfBright(Render *rnv, Uint32 i, Float *a, Float *r, Float *g, Float *b)
{
    Uint32 color;

    color = rnv->points[i].base;
    UNPACK(color, a, r, g, b);
    UPDATE_CORNER(rnv, i);
}

void mwRnv2SetSrfBrightOfst(Render *rnv, Uint32 i, Float a, Float r, Float g, Float b)
{
    rnv->points[i].offset = PACK(a, r, g, b);
    UPDATE_CORNER(rnv, i);
}

void mwRnv2GetSrfBrightOfst(Render *rnv, Uint32 i, Float *a, Float *r, Float *g, Float *b)
{
    Uint32 color;

    color = rnv->points[i].offset;
    UNPACK(color, a, r, g, b);
}

void mwRnv2SetImgPos(Render *rnv, Uint32 i, Float u, Float v)
{
    rnv->points[i].u = u / (Float)rnv->texture_width;
    rnv->points[i].v = v / (Float)rnv->texture_height;
    UPDATE_CORNER(rnv, i);
}

void mwRnv2GetImgPos(Render *rnv, Uint32 i, Float *u, Float *v)
{
    *u = rnv->points[i].u * (Float)rnv->texture_width;
    *v = rnv->points[i].v * (Float)rnv->texture_height;
}

void mwRnv2SetImgSize(Render *rnv, Sint32 width, Sint32 height)
{
    Sint32 i;
    Float u;
    Float v;
    Float max_u;
    Float max_v;

    rnv->width = width;
    rnv->height = height;
    max_u = (Float)width;
    max_v = (Float)height;
    mwRnv2ChangeTex(rnv, rnv->format, rnv->width, rnv->height);
    for (i = 0; i < rnv->point_count; i++) {
        mwRnv2GetImgPos(rnv, i, &u, &v);
        u = u > max_u ? max_u : u;
        v = v > max_v ? max_v : v;
        mwRnv2SetImgPos(rnv, i, u, v);
    }
    UPDATE_CORNERS(rnv);
}

void mwRnv2GetImgSize(Render *rnv, Sint32 *width, Sint32 *height)
{
    *width = rnv->width;
    *height = rnv->height;
}

Sint32 mwRnv2CalcSrfBufSize(Render *rnv, Sint32 count)
{
    (void)rnv;
    return count * (Sint32)(2 * sizeof(Vertex));
}

void mwRnv2SetSrfPntBuf(Render *rnv, Sint32 count, void *buffer, Sint32 bytes)
{
    Vertex *points;
    Sint32 i;
    Sint32 j;
    Sint32 quads;

    (void)bytes;
    points = buffer;
    rnv->point_count = rnv->vertex_count = count;
    rnv->points = points;
    rnv->vertices = &points[count];
    quads = count / CORNERS;
    for (i = 0; i < quads; i++) {
        for (j = 0; j < CORNERS; j++) {
            rnv->points[i * CORNERS + j] = rnv->own_points[j];
            rnv->vertices[i * CORNERS + j] = rnv->own_vertices[j];
        }
    }
    for (i = count - 1, j = CORNERS - 1; i >= quads * CORNERS; i--, j--) {
        rnv->points[i] = rnv->own_points[j];
        rnv->vertices[i] = rnv->own_vertices[j];
    }
}

void mwRnv2Draw(Render *rnv)
{
    Sint32 waiting;
    Sint32 drawn;
    Sint32 result;
    Chunk chunk;
    Frame *previous;
    Frame *frame;

    previous = rnv->shown;
    for (;;) {
        SJ_GET(rnv->frames, SJ_DATA, FRAME_BYTES, &chunk);
        if (chunk.len == 0) {
            if (previous == NULL)
                return;
            frame = previous;
            break;
        } else {
            frame = (Frame *)chunk.data;
        }
        if (rnv->draw != NULL)
            result = (*rnv->draw)(rnv->draw_obj, frame->time, frame->unit, frame->number);
        else
            result = SHOW;
        if (result == SHOW)
            break;
        if (result == HOLD) {
            SJ_UNGET(rnv->frames, SJ_DATA, &chunk);
            if (previous == NULL)
                return;
            frame = previous;
            break;
        } else if (result == SKIP) {
            if (rnv->shown != previous) {
                chunk.data = (char *)previous;
                chunk.len = FRAME_BYTES;
                SJ_PUT(rnv->frames, SJ_FREE, &chunk);
            }
            previous = frame;
            continue;
        }
    }
    if (frame->number == 0) {
        mwrnv2_last_number = 0;
        mwg_rnv_ndrop = 0;
    } else if (frame->number == mwrnv2_last_number) {
        mwg_rnv_ndrop++;
    }
    mwrnv2_last_number = frame->number;
    mwRnv2DispTex(rnv, frame->texture);
    if (rnv->shown != frame) {
        rnv->shown = frame;
        chunk.data = (char *)rnv->shown;
        chunk.len = FRAME_BYTES;
        SJ_PUT(rnv->drawn, SJ_DATA, &chunk);
        mwRnv2GetNumTxfrm(rnv, &waiting, &drawn);
        if (drawn > mwrnv2_frames_in_flight) {
            SJ_GET(rnv->drawn, SJ_DATA, FRAME_BYTES, &chunk);
            frame = (Frame *)chunk.data;
            /* Original bug: the show callback gets the object of the draw callback. */
            if (rnv->show != NULL)
                (*rnv->show)(rnv->draw_obj, frame->time, frame->unit, frame->number);
            SJ_PUT(rnv->frames, SJ_FREE, &chunk);
        }
    }
}

#define LOAD(rnv, form, frame, image) \
    if ((form) == YUV420) \
        mwRnv2LoadTexYuv420(rnv, (frame)->texture, image); \
    if ((form) == YUV422) \
        mwRnv2LoadTexYuv422(rnv, (frame)->texture, image); \
    else if ((form) == PALETTE8) \
        mwRnv2LoadTex(rnv, (frame)->texture, image)

void mwRnv2Transfer(Render *rnv)
{
    Chunk chunk;
    Frame *frame;
    Picture *picture;
    Joint *pictures;

    pictures = rnv->pictures;
    SJ_GET(rnv->frames, SJ_FREE, FRAME_BYTES, &chunk);
    if (chunk.len == 0)
        return;
    if ((picture = mwMvfGetDispFrm(pictures)) == NULL) {
        SJ_UNGET(rnv->frames, SJ_FREE, &chunk);
        return;
    }
    frame = (Frame *)chunk.data;
    LOAD(rnv, picture->format, frame, picture->image);
    mwMvfRelDispFrm(pictures, picture);
    SJ_PUT(rnv->frames, SJ_DATA, &chunk);
}

void mwRnv2Load(Render *rnv, Uint8 *image, Sint32 time, Sint32 unit)
{
    Chunk chunk;
    Frame *frame;

    SJ_GET(rnv->frames, SJ_FREE, FRAME_BYTES, &chunk);
    if (chunk.len == 0)
        return;
    frame = (Frame *)chunk.data;
    LOAD(rnv, rnv->format, frame, image);
    frame->number = rnv->loaded++;
    frame->time = time;
    frame->unit = unit;
    SJ_PUT(rnv->frames, SJ_DATA, &chunk);
}

void mwlRnv2ExecOne(Render *rnv)
{
    Sint32 waiting;
    Sint32 drawn;
    Uint32 mask;

    mwRnv2LockCs(&mask);
    if (rnv->status == RUNNING) {
        mwRnv2Draw(rnv);
    } else if (rnv->status == WAITING) {
        mwRnv2GetNumTxfrm(rnv, &waiting, &drawn);
        /* The test has no effect: the original starts with any number of frames. */
        if (waiting >= mwrnv2_frames_to_start) {
        }
        rnv->status = RUNNING;
    }
    mwRnv2UnlockCs(&mask);
}

void mwRnv2ExecServer(void)
{
    Sint32 i;

    for (i = HANDLES - 1; i >= 0; i--) {
        if (mwrnv2_renders[i].used == TRUE)
            mwlRnv2ExecOne(&mwrnv2_renders[i]);
    }
}

void mwRnv2InitVertexContextOpaq(Context *context)
{
    context->states = KM_ALL_STATES;
    context->param_type = 0;
    context->list_type = 0;
    context->color_type = 0;
    context->use_specular = TRUE;
    context->uv_format = 0;
    context->depth_mode = 4;
    context->culling_mode = 0;
    context->shading_mode = 3;
    context->select_modifier = 0;
    context->z_write_disable = FALSE;
    context->src_blend = KM_ONE;
    context->dst_blend = KM_ZERO;
    context->src_select = FALSE;
    context->dst_select = FALSE;
    context->fog_mode = 2;
    context->use_specular = TRUE;
    context->use_alpha = TRUE;
    context->flip_uv = 0;
    context->clamp_uv = 0;
    context->filter_mode = 1;
    context->super_sample = FALSE;
    context->mipmap_adjust = 4;
    context->texture_shading = 3;
    context->color_clamp = FALSE;
    context->palette_bank = 0;
    context->face_alpha = 1.0f;
    context->face_red = 1.0f;
    context->face_green = 1.0f;
    context->face_blue = 1.0f;
    context->offset_alpha = 0.0f;
    context->offset_red = 0.0f;
    context->offset_green = 0.0f;
    context->offset_blue = 0.0f;
    kmProcessVertexRenderState(context);
}

void mwRnv2InitDisp(Render *rnv, Context *context)
{
    (void)rnv;
    mwRnv2InitVertexContextOpaq(context);
    context->states = 0;
    context->states |= KM_SHADINGMODE;
    context->shading_mode = 3;
    context->states |= KM_CLAMPUV;
    context->clamp_uv = 3;
    kmProcessVertexRenderState(context);
}

void mwRnv2SetVctxBlendingMode(Render *rnv, Context *context)
{
    Sint32 status;
    Sint32 mode;

    mode = rnv->blend;
    context->states = KM_LISTTYPE | KM_TEXTURESHADINGMODE | KM_SRCBLENDINGMODE | KM_DSTBLENDINGMODE;
    if (mode == OPAQUE_PICTURE) {
        context->list_type = 0;
        context->texture_shading = 1;
        context->src_blend = KM_ONE;
        context->dst_blend = KM_ZERO;
    } else {
        context->list_type = 2;
        context->texture_shading = 3;
        if (mode == ADD) {
            context->src_blend = KM_SRCALPHA;
            context->dst_blend = KM_ONE;
        } else if (mode == ALPHA) {
            context->src_blend = KM_SRCALPHA;
            context->dst_blend = KM_INVSRCALPHA;
        } else if (mode == INVERSE_ALPHA) {
            context->src_blend = KM_INVSRCALPHA;
            context->dst_blend = KM_SRCALPHA;
        } else if (mode == SCREEN_ALPHA) {
            context->src_blend = KM_DSTALPHA;
            context->dst_blend = KM_ONE;
        } else if (mode == INVERSE_SCREEN_ALPHA) {
            context->src_blend = KM_INVDSTALPHA;
            context->dst_blend = KM_ONE;
        }
    }
    status = kmProcessVertexRenderState(context);
    if (status != 0)
        mwMngError("mwRnv2SetVertexContextBlendingMode: can't process render state");
}

void mwRnv2SetVctxFilterMode(Render *rnv, Sint32 smooth)
{
    Context *context;
    Sint32 status;

    context = &rnv->context;
    context->states = KM_FILTERMODE;
    if (smooth == TRUE)
        context->filter_mode = 1;
    else
        context->filter_mode = 0;
    status = kmProcessVertexRenderState(context);
    if (status != 0)
        mwMngError("mwRnv2SetVctxFilterMode: can't process render state");
}

/* Original bug: the palette bank argument is ignored, and bank 0 is always used. */
void mwRnv2SetVertexContextPlt8(Render *rnv, Sint32 bank)
{
    Context *context;
    Sint32 status;

    (void)bank;
    context = &rnv->context;
    context->states = 0;
    context->states |= KM_SHADINGMODE;
    context->shading_mode = 3;
    context->states |= KM_PALETTEBANK;
    context->palette_bank = 0;
    context->states |= KM_CLAMPUV;
    context->clamp_uv = 3;
    context->states |= KM_SRCBLENDINGMODE;
    context->src_blend = KM_SRCALPHA;
    context->states |= KM_DSTBLENDINGMODE;
    context->dst_blend = KM_INVSRCALPHA;
    context->states |= KM_LISTTYPE;
    context->list_type = 2;
    context->states |= KM_USEALPHA;
    context->use_alpha = TRUE;
    status = kmProcessVertexRenderState(context);
    if (status != 0)
        mwMngError("mwRnv2SetVertexContextPlt8: can't process render state");
}

void mwlrnv2_calc_texsize(Sint32 width, Sint32 height, Sint32 *padded_width, Sint32 *padded_height)
{
    Sint32 bits;

    if (width > 0) {
        width--;
        for (bits = 0; width != 0; bits++)
            width = width >> 1;
        *padded_width = 1 << bits;
    } else {
        *padded_width = 0;
    }
    if (height > 0) {
        height--;
        for (bits = 0; height != 0; bits++)
            height = height >> 1;
        *padded_height = 1 << bits;
    } else {
        *padded_height = 0;
    }
}

#define TEXTURE_PALETTE8 0x700
#define TEXTURE_YUV422 0x103
#define TEXTURE_RECTANGLE 0x800
#define TEXTURE_STRIDE 0xa00

Surface *mwRnv2AllocTex(Sint32 format, Sint32 width, Sint32 height, Sint32 count, Surface *surfaces)
{
    Sint32 status;
    Sint32 type;
    Sint32 i;
    Sint32 padded_width;
    Sint32 padded_height;
    Sint32 side;

    if (format == PALETTE8) {
        side = width > height ? width : height;
        mwlrnv2_calc_texsize(side, side, &padded_width, &padded_height);
        type = TEXTURE_PALETTE8;
    } else {
        mwlrnv2_calc_texsize(width, height, &padded_width, &padded_height);
        type = TEXTURE_YUV422;
        if (width != padded_width) {
            type |= TEXTURE_STRIDE;
            kmSetStrideWidth(width);
        } else {
            type |= TEXTURE_RECTANGLE;
        }
    }
    for (i = 0; i < count; i++) {
        status = kmCreateTextureSurface(&surfaces[i], padded_width, padded_height, type);
        if (status != 0) {
            mwMngError(NO_TEXTURE_MSG);
            return NULL;
        }
    }
    return surfaces;
}

void mwRnv2ChangeTex(Render *rnv, Sint32 format, Sint32 width, Sint32 height)
{
    Sint32 status;
    Sint32 type;
    Sint32 i;
    Sint32 padded_width;
    Sint32 padded_height;
    Sint32 count;
    Surface *surfaces;

    (void)height;
    mwRnv2FreeTex(rnv->surfaces, rnv->textures);
    count = rnv->textures;
    surfaces = rnv->surfaces;
    padded_width = rnv->texture_width;
    padded_height = rnv->texture_height;
    if (format == PALETTE8) {
        type = TEXTURE_PALETTE8;
    } else {
        type = TEXTURE_YUV422;
        if (width != padded_width) {
            type |= TEXTURE_STRIDE;
            kmSetStrideWidth(width);
        } else {
            type |= TEXTURE_RECTANGLE;
        }
    }
    for (i = 0; i < count; i++) {
        status = kmCreateTextureSurface(&surfaces[i], padded_width, padded_height, type);
        if (status != 0) {
            mwMngError(NO_TEXTURE_MSG);
            return;
        }
    }
}

void mwRnv2FreeTex(Surface *surfaces, Sint32 count)
{
    Sint32 status;
    Sint32 i;
    Sint32 limit;

    limit = count;
    for (i = 0; i < limit; i++) {
        status = kmFreeTexture(&surfaces[i]);
        if (status != 0) {
            mwMngError("mwRnv2FreeTex: can't free KMSURFACEDESC");
            return;
        }
    }
}

void mwRnv2LoadTexYuv420(Render *rnv, Sint32 texture, Uint8 *image)
{
    Uint8 *source;
    Surface *surface;
    Sint32 status;
    Uint32 start;
    Uint32 end;

    source = image;
    surface = &rnv->surfaces[texture];
    start = syTmrGetCount();
    status = kmLoadYUVTexture(surface, UNCACHED(source), rnv->width, rnv->height, 0x206, TRUE);
    end = syTmrGetCount();
    mwrnv2_yuv420_time = syTmrDiffCount(start, end);
    mwrnv2_yuv420_timer_time = syTmrDiffCount(end, syTmrGetCount());
    if (status != 0)
        mwMngError(YUV420_MSG);
}

void mwRnv2LoadTexYuv422(Render *rnv, Sint32 texture, Uint8 *image)
{
    Uint8 *source;
    Surface *surface;
    Sint32 status;
    Uint32 width;
    Uint32 height;
    Uint32 start;
    Uint32 end;

    source = image;
    surface = &rnv->surfaces[texture];
    width = surface->width;
    height = surface->height;
    surface->width = rnv->width;
    surface->height = rnv->height;
    start = syTmrGetCount();
    status = kmLoadTexture(surface, UNCACHED(source));
    end = syTmrGetCount();
    mwrnv2_yuv422_time = syTmrDiffCount(start, end);
    start = syTmrGetCount();
    mwrnv2_yuv422_timer_time = syTmrDiffCount(end, start);
    if (status != 0)
        mwMngError("mwRnv2LoadTexYuv422: can't load Yuv422");
    surface->width = width;
    surface->height = height;
}

void mwRnv2LoadTex(Render *rnv, Sint32 texture, Uint8 *image)
{
    Uint8 *source;
    Surface *surface;
    Sint32 status;
    Uint32 start;
    Uint32 end;

    source = image;
    surface = &rnv->surfaces[texture];
    start = syTmrGetCount();
    status = kmLoadTexture(surface, UNCACHED(source));
    end = syTmrGetCount();
    mwrnv2_palette_time = syTmrDiffCount(start, end);
    mwrnv2_palette_timer_time = syTmrDiffCount(end, syTmrGetCount());
    if (status != 0)
        mwMngError(YUV420_MSG);
}

/* Original bug: the argument for the first color is overwritten, and the colors always go to bank 0. */
void mwRnv2LoadPltARGB8888(Render *rnv, Uint8 *colors, Sint32 first, Sint32 count)
{
    Sint32 at;
    Sint32 color;
    Uint8 *source;
    Sint32 status;

    (void)rnv;
    source = colors;
    first = 0;
    color = first;
    for (at = 0; at < count * 4; at += 4) {
        mwrnv2_palette.colors[color++] = ((Uint32)source[at + 3] << 24) + ((Uint32)source[at + 2] << 16)
            + ((Uint32)source[at + 1] << 8) + (Uint32)source[at];
    }
    status = kmSetPaletteMode(3);
    if (status != 0)
        mwMngError("mwRnv2LoadPltARGB888: can't load pallete ARGB8888");
    kmSetPaletteBankData(first, count, &mwrnv2_palette);
}

#define STRETCH_WIDTH(rnv) \
    (rnv)->x = 0.0f; \
    (rnv)->window_width = (rnv)->screen_width; \
    (rnv)->u = 0.0f; \
    (rnv)->u_size = (Float)(rnv)->width / (Float)(rnv)->texture_width
#define DOUBLE_WIDTH(rnv, size) \
    (size) = (Float)((rnv)->width - 1); \
    (rnv)->x = ((rnv)->screen_width - (Float)((rnv)->width * 2)) / 2.0f; \
    (rnv)->window_width = (size) * 2.0f; \
    (rnv)->u = HALF_TEXEL / (Float)(rnv)->texture_width; \
    (rnv)->u_size = (size) / (Float)(rnv)->texture_width

void mwRnv2SetWndDefConf(Render *rnv, Sint32 full)
{
    Float width;
    Float height;

    rnv->z = DEFAULT_DEPTH;
    if (full == TRUE) {
        rnv->x = 0.0f;
        rnv->y = 0.0f;
        rnv->window_width = rnv->screen_width;
        rnv->window_height = rnv->screen_height;
        rnv->u = 0.0f;
        rnv->v = 0.0f;
        rnv->u_size = (Float)rnv->width / (Float)rnv->texture_width;
        rnv->v_size = (Float)rnv->height / (Float)rnv->texture_height;
    } else {
        if (rnv->width == 320) {
            DOUBLE_WIDTH(rnv, width);
        } else if (rnv->width == 352) {
            width = 320.0f;
            rnv->x = 0.0f;
            rnv->window_width = rnv->screen_width;
            rnv->u = ((352.0f - 320.0f) / 2.0f + HALF_TEXEL) / (Float)rnv->texture_width;
            rnv->u_size = width / (Float)rnv->texture_width;
        } else if (rnv->width == 480) {
            STRETCH_WIDTH(rnv);
        } else {
            STRETCH_WIDTH(rnv);
        }
        if (rnv->height == 224 || rnv->height == 240) {
            height = (Float)(rnv->height - 1);
            rnv->y = (rnv->screen_height - height * 2.0f) / 2.0f;
            rnv->window_height = height * 2.0f;
            rnv->v = HALF_TEXEL / (Float)rnv->texture_height;
            rnv->v_size = height / (Float)rnv->texture_height;
        } else if (rnv->height == 320) {
            rnv->y = (rnv->screen_height - (Float)rnv->height) / 2.0f;
            rnv->window_height = (Float)rnv->height;
            rnv->v = 0.0f;
            rnv->v_size = (Float)rnv->height / (Float)rnv->texture_height;
        } else if (rnv->height == 336) {
            height = (Float)rnv->height / 3.0f * 4.0f;
            rnv->y = (rnv->screen_height - height) / 2.0f;
            rnv->window_height = height;
            rnv->v = 0.0f;
            rnv->v_size = (Float)rnv->height / (Float)rnv->texture_height;
        } else if (rnv->height == 448) {
            rnv->y = 16.0f;
            rnv->window_height = 448.0f;
            rnv->v = 0.0f;
            rnv->v_size = 448.0f / (Float)rnv->texture_height;
        } else {
            rnv->y = 0.0f;
            rnv->window_height = rnv->screen_height;
            rnv->v = 0.0f;
            rnv->v_size = (Float)rnv->height / (Float)rnv->texture_height;
        }
    }
    mwRnv2WndToSrf(rnv);
    UPDATE_CORNERS(rnv);
}

void mwRnv2SetWndExpand(Render *rnv, Sint32 horizontal, Sint32 vertical)
{
    Float width;
    Float height;

    rnv->z = DEFAULT_DEPTH;
    if (horizontal == 2) {
        DOUBLE_WIDTH(rnv, width);
    } else {
        width = (Float)(rnv->width * horizontal);
        rnv->x = (rnv->screen_width - width) / 2.0f;
        /* Original bug: the window is moved for the larger picture, but it keeps the size of the picture. */
        rnv->window_width = (Float)rnv->width;
        rnv->u = 0.0f;
        rnv->u_size = (Float)rnv->width / (Float)rnv->texture_width;
    }
    if (vertical == 2) {
        height = (Float)(rnv->height - 1);
        rnv->y = (rnv->screen_height - (Float)(rnv->height * 2)) / 2.0f;
        rnv->window_height = height * 2.0f;
        rnv->v = HALF_TEXEL / (Float)rnv->texture_height;
        rnv->v_size = height / (Float)rnv->texture_height;
    } else {
        height = (Float)(rnv->height * vertical);
        rnv->y = (rnv->screen_height - height) / 2.0f;
        rnv->window_height = height;
        rnv->v = 0.0f;
        rnv->v_size = (Float)rnv->height / (Float)rnv->texture_height;
    }
    mwRnv2WndToSrf(rnv);
    UPDATE_CORNERS(rnv);
}

#define CORNER(corner, sx, sy, tu, tv, color, add) \
    (corner).x = (sx); \
    (corner).y = (sy); \
    (corner).u = (tu); \
    (corner).v = (tv); \
    (corner).base = (color); \
    (corner).offset = (add)
#define RIGHT (rnv->x + rnv->window_width)
#define BOTTOM (rnv->y + rnv->window_height)
#define U_RIGHT (rnv->u + rnv->u_size)
#define V_BOTTOM (rnv->v + rnv->v_size)

void mwRnv2SetVtex(Render *rnv, Vertex *vertices)
{
    Sint32 i;
    Uint32 base;
    Uint32 offset;

    base = rnv->base;
    offset = rnv->offset;
    for (i = 0; i < CORNERS; i++) {
        if (i == CORNERS - 1)
            vertices[i].control = KM_LAST_VERTEX;
        else
            vertices[i].control = KM_VERTEX;
        if (i == 0) {
            CORNER(vertices[i], rnv->x, BOTTOM, rnv->u, V_BOTTOM, base, offset);
        } else if (i == 1) {
            CORNER(vertices[i], rnv->x, rnv->y, rnv->u, rnv->v, base, offset);
        } else if (i == 2) {
            CORNER(vertices[i], RIGHT, BOTTOM, U_RIGHT, V_BOTTOM, base, offset);
        } else if (i == 3) {
            CORNER(vertices[i], RIGHT, rnv->y, U_RIGHT, rnv->v, base, offset);
        }
        vertices[i].z = 1.0f / rnv->z;
    }
}

void mwRnv2WndToSrf(Render *rnv)
{
    Sint32 i;
    Uint32 base;
    Uint32 offset;
    Vertex *points;

    base = rnv->base;
    offset = rnv->offset;
    points = rnv->points;
    for (i = 0; i < CORNERS; i++) {
        if (i == 0) {
            points[i].control = FALSE;
            CORNER(points[i], rnv->x, rnv->y, rnv->u, rnv->v, base, offset);
        } else if (i == 1) {
            points[i].control = FALSE;
            CORNER(points[i], RIGHT, rnv->y, U_RIGHT, rnv->v, base, offset);
        } else if (i == 2) {
            points[i].control = FALSE;
            CORNER(points[i], rnv->x, BOTTOM, rnv->u, V_BOTTOM, base, offset);
        } else if (i == 3) {
            points[i].control = TRUE;
            CORNER(points[i], RIGHT, BOTTOM, U_RIGHT, V_BOTTOM, base, offset);
        }
        points[i].z = rnv->z;
    }
}

void mwRnv2SrfToVtex(Vertex *point, Vertex *vertex)
{
    if (point->control == TRUE)
        vertex->control = KM_LAST_VERTEX;
    else
        vertex->control = KM_VERTEX;
    vertex->x = point->x;
    vertex->y = point->y;
    vertex->z = 1.0f / point->z;
    vertex->u = point->u;
    vertex->v = point->v;
    vertex->base = point->base;
    vertex->offset = point->offset;
}

void mwRnv2SrfToVtexAll(Vertex *points, Sint32 point_count, Vertex *vertices, Sint32 vertex_count)
{
    Sint32 i;

    (void)vertex_count;
    for (i = 0; i < point_count; i++) {
        mwRnv2SrfToVtex(points, vertices);
        vertices++;
        points++;
    }
}

void mwRnv2DispTex(Render *rnv, Sint32 texture)
{
    Surface *surface;
    Sint32 i;

    if (rnv->on == FALSE)
        return;
    if (rnv->vertex_buffer == NULL)
        return;
    if (texture < 0 || texture >= (Sint32)rnv->textures)
        return;
    surface = &rnv->surfaces[texture];
    rnv->context.surface = surface;
    kmProcessVertexRenderState(&rnv->context);
    kmSetVertexRenderState(rnv->vertex_buffer, &rnv->context);
    kmStartVertexStrip(rnv->vertex_buffer);
    for (i = 0; i < rnv->vertex_count; i++)
        kmSetVertex(rnv->vertex_buffer, &rnv->vertices[i], 3, sizeof(Vertex));
}

Sint32 mwMvfCalcImgSize(Sint32 format, Sint32 width, Sint32 height)
{
    if (format == YUV420)
        return width * height * 3 / 2;
    if (format == YUV422)
        return width * height * 2;
    if (format == PALETTE8)
        return width * height;
    for (;;) {
    }
}

Picture *mwMvfGetDispFrm(Joint *sj)
{
    Chunk chunk;

    SJ_GET(sj, SJ_DATA, PICTURE_BYTES, &chunk);
    if (chunk.data == NULL || chunk.len == 0)
        return NULL;
    return (Picture *)chunk.data;
}

void mwMvfUngetDispFrm(Joint *sj, Picture *picture)
{
    Chunk chunk;

    chunk.data = (char *)picture;
    chunk.len = PICTURE_BYTES;
    SJ_UNGET(sj, SJ_DATA, &chunk);
}

void mwMvfRelDispFrm(Joint *sj, Picture *picture)
{
    Chunk chunk;

    chunk.data = (char *)picture;
    chunk.len = PICTURE_BYTES;
    SJ_PUT(sj, SJ_FREE, &chunk);
}

Picture *mwMvfGetFreeFrm(Joint *sj)
{
    Chunk chunk;

    SJ_GET(sj, SJ_FREE, PICTURE_BYTES, &chunk);
    if (chunk.data == NULL || chunk.len == 0)
        return NULL;
    return (Picture *)chunk.data;
}

void mwMvfUngetFreeFrm(Joint *sj, Picture *picture)
{
    Chunk chunk;

    chunk.data = (char *)picture;
    chunk.len = PICTURE_BYTES;
    SJ_PUT(sj, SJ_FREE, &chunk);
}

void mwMvfRelFreeFrm(Joint *sj, Picture *picture)
{
    Chunk chunk;

    chunk.data = (char *)picture;
    chunk.len = PICTURE_BYTES;
    SJ_PUT(sj, SJ_DATA, &chunk);
}

void *mwMvfLock(Picture *picture)
{
    if (picture->funcs != NULL && picture->funcs->lock != NULL)
        picture->image = (*picture->funcs->lock)(picture);
    return picture->image;
}

void mwMvfUnlock(Picture *picture)
{
    if (picture->funcs != NULL && picture->funcs->unlock != NULL)
        (*picture->funcs->unlock)(picture);
}

void mwMvfSetSize(Picture *picture, Sint32 width, Sint32 height)
{
    picture->width = width;
    picture->height = height;
}

void mwMvfSetFmt(Picture *picture, Sint32 format)
{
    picture->format = (Sint8)format;
}

void mwMvfSetTime(Picture *picture, Sint32 time, Sint32 unit)
{
    picture->time = time;
    picture->unit = unit;
}

void mwMvfGetFmt(Picture *picture, Sint32 *format)
{
    *format = picture->format;
}

void mwMvfGetTime(Picture *picture, Sint32 *time, Sint32 *unit)
{
    *time = picture->time;
    *unit = picture->unit;
}
