/* Kamui2 kmSetVertexRenderState (INTRO.BIN 0xddb4): copies the parameter words of a context into the global parameter of
   a vertex buffer. The color format in the first word selects how the face colors go in. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD list;
    KMDWORD size;
} KmListState;

typedef struct {
    KMDWORD **top;
    KMDWORD *global;
    KmListState *state;
} KmVertexBuffer;

typedef struct {
    KMDWORD x00[28];
    float face_alpha;
    float face_red;
    float face_green;
    float face_blue;
    float offset_alpha;
    float offset_red;
    float offset_green;
    float offset_blue;
    KMDWORD global;
    KMDWORD isp;
    KMDWORD tsp;
    KMDWORD texture;
} KmVertexContext;

typedef struct {
    KMDWORD x00[31];
    KMDWORD volume_order;
} KmMisc;

#define GLOBAL_VOLUME 0x40
#define GLOBAL_SHADOW 0x80
#define COLOR_INTENSITY 0x200
#define COLOR_INTENSITY_OFFSET 0x400
#define COLOR_INTENSITY_TWO 0x1000
#define COLOR_PACKED_SPRITE 0x2000

extern KmMisc kmiMiscParam;

int kmSetVertexRenderState(KmVertexBuffer *vb, KmVertexContext *ctx)
{
    KMDWORD *color;

    vb->global[0] = ctx->global;
    if (vb->global[0] & GLOBAL_SHADOW) {
        vb->global[0] = (vb->global[0] & ~GLOBAL_VOLUME) | ((1 - kmiMiscParam.volume_order) << 6);
    }
    vb->global[1] = ctx->isp;
    vb->global[2] = ctx->tsp;
    vb->global[3] = ctx->texture;
    vb->state->size = 32;
    vb->state->list = (vb->global[0] & 0x7000000) >> 24;
    if (!(ctx->global & 0x4900)) {
        if (ctx->global & COLOR_INTENSITY) {
            color = (KMDWORD *)&ctx->face_alpha;
            vb->global[4] = *color++;
            vb->global[5] = *color++;
            vb->global[6] = *color++;
            vb->global[7] = *color;
        } else if (ctx->global & COLOR_INTENSITY_OFFSET) {
            vb->state->size = 64;
            color = (KMDWORD *)&ctx->face_alpha;
            vb->global[8] = *color++;
            vb->global[9] = *color++;
            vb->global[10] = *color++;
            vb->global[11] = *color;
            color = (KMDWORD *)&ctx->offset_alpha;
            vb->global[12] = *color++;
            vb->global[13] = *color++;
            vb->global[14] = *color++;
            vb->global[15] = *color;
        } else if (ctx->global & COLOR_INTENSITY_TWO) {
            vb->state->size = 64;
            color = (KMDWORD *)&ctx->face_alpha;
            vb->global[8] = *color++;
            vb->global[9] = *color++;
            vb->global[10] = *color++;
            vb->global[11] = *color;
        } else if (ctx->global & COLOR_PACKED_SPRITE) {
            vb->global[4] = ((KMDWORD)(int)(ctx->face_alpha * 255.0f) << 24)
                            | ((KMDWORD)(int)(ctx->face_red * 255.0f) << 16)
                            | ((KMDWORD)(int)(ctx->face_green * 255.0f) << 8)
                            | (KMDWORD)(int)(ctx->face_blue * 255.0f);
            vb->global[5] = ((KMDWORD)(int)(ctx->offset_alpha * 255.0f) << 24)
                            | ((KMDWORD)(int)(ctx->offset_red * 255.0f) << 16)
                            | ((KMDWORD)(int)(ctx->offset_green * 255.0f) << 8)
                            | (KMDWORD)(int)(ctx->offset_blue * 255.0f);
        }
    }
    return 0;
}
