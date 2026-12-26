/* Kamui2 kmProcessVertexRenderState (INTRO.BIN 0xd828): packs the changed render states of a context into its four
   parameter words. The dead if (0) code is inferred: it only steers the compiler's register choices. */
#ifdef __GNUC__
/* The descriptor line reads bits after it sets it. SHC evaluates the left operand first; C89 does not promise it. */
#pragma GCC diagnostic ignored "-Wsequence-point"
#endif
typedef unsigned long KMDWORD;
typedef unsigned long BOOL;

typedef struct {
    KMDWORD type;
    KMDWORD depth;
    KMDWORD pixel_format;
    KMDWORD width;
    KMDWORD height;
    KMDWORD size;
    KMDWORD flags;
    KMDWORD surface;
} KmSurfaceDesc;

typedef struct {
    KMDWORD changed;
    int param_type;
    KMDWORD list;
    KMDWORD color_type;
    KMDWORD uv_format;
    KMDWORD depth_mode;
    KMDWORD culling;
    KMDWORD x1c;
    KMDWORD shading;
    KMDWORD modifier;
    BOOL z_write_disable;
    int src_blend;
    int dst_blend;
    BOOL src_select;
    BOOL dst_select;
    KMDWORD fog;
    BOOL specular;
    BOOL use_alpha;
    BOOL ignore_tex_alpha;
    KMDWORD clamp_uv;
    KMDWORD flip_uv;
    KMDWORD filter;
    BOOL supersample;
    KMDWORD mipmap_adjust;
    KMDWORD texture_shading;
    BOOL color_clamp;
    KMDWORD palette_bank;
    KmSurfaceDesc *surface;
    KMDWORD face_color[4];
    KMDWORD offset_color[4];
    KMDWORD global;
    KMDWORD isp;
    KMDWORD tsp;
    KMDWORD texture;
    KMDWORD instruction;
    KMDWORD xa4[4];
    BOOL d_calc_exact;
    KMDWORD xb8;
    KMDWORD user_clip;
} KmVertexContext;

#define SHADING_TEXTURED 2
#define SURFACE_PALETTE 0x8000

int kmProcessVertexRenderState(KmVertexContext *ctx)
{
    KMDWORD param_types[3] = {4, 4, 5};
    KMDWORD blend_modes[12] = {0xff, 0xff, 6, 2, 7, 3, 5, 3, 4, 2, 1, 0};
    KMDWORD shading_bits[4] = {0, 2, 8, 10};
    /* The vertex type for each combination of sprite, volume, color type, texture and offset color; 255 is not valid. */
    KMDWORD vertex_types[64] = {
        0, 0, 0, 0, 1, 2, 0, 0, 3, 3, 255, 255, 4, 4, 3, 3,
        6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
        5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5,
        255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255
    };
    KMDWORD isp;
    KMDWORD texture;
    KMDWORD global;
    KMDWORD tsp;
    KMDWORD bits2;
    KMDWORD bits;
    KMDWORD state;
    KMDWORD format;

    if (0) { goto global_word; }
start:
    state = ctx->changed;
    isp = ctx->isp;
    tsp = ctx->tsp;
    texture = ctx->texture;
    global = ctx->global;
    if (state & 0x2) {
        bits = (ctx->culling & 3) << 27;
        isp = (isp & 0xe7ffffff) | bits;
    }
    if (ctx->param_type != 1) {
        if (state & 0x1) {
            bits = (ctx->depth_mode & 7) << 29;
            isp = (isp & 0x1fffffff) | bits;
        }
        if (state & 0x20) {
            bits = (ctx->z_write_disable & 1) << 26;
            isp = (isp & 0xfbffffff) | bits;
        }
        if (state & 0x4000000) {
            bits = (ctx->d_calc_exact & 1) << 20;
            isp = (isp & 0xffefffff) | bits;
        }
    } else {
        bits = ctx->instruction & 0xe0000000;
        isp = (isp & 0x1fffffff) | bits;
    }
    if (state & 0x40) {
        if (ctx->src_blend > 1) {
            bits = blend_modes[ctx->src_blend] << 29;
            tsp = (tsp & 0x1fffffff) | bits;
            if (0) { goto global_word; }
        } else {
            if (ctx->src_blend == 0) {
                bits = 0xb0000000;
            } else {
                if (0) { bits = 0; }
                bits = 0x94000000;
            }
            tsp = (tsp & 0x3ffffff) | bits;
        }
    }
    if (state & 0x80) {
        if (ctx->dst_blend > 1) {
            bits = blend_modes[ctx->dst_blend] << 26;
            tsp = (tsp & 0xe3ffffff) | bits;
        } else {
            if (ctx->dst_blend == 0) {
                bits = 0xb0000000;
            } else {
                if (0) { bits = 0; }
                bits = 0x94000000;
            }
            tsp = (tsp & 0x3ffffff) | bits;
            if (0) { texture = 0; }
        }
    }
    if (state & 0x1000000) {
        bits = (ctx->src_select & 1) << 25;
        tsp = (tsp & 0xfdffffff) | bits;
    }
    if (state & 0x2000000) {
        bits = (ctx->dst_select & 1) << 24;
        tsp = (tsp & 0xfeffffff) | bits;
    }
    if (state & 0x100) {
        bits = (ctx->fog & 3) << 22;
        tsp = (tsp & 0xff3fffff) | bits;
    }
    if (state & 0x40000) {
        bits = (ctx->color_clamp & 1) << 21;
        tsp = (tsp & 0xffdfffff) | bits;
    }
    if (state & 0x400) {
        bits = (ctx->use_alpha & 1) << 20;
        tsp = (tsp & 0xffefffff) | bits;
    }
    if (state & 0x800) {
        bits = (ctx->ignore_tex_alpha & 1) << 19;
        tsp = (tsp & 0xfff7ffff) | bits;
    }
    if (state & 0x2000) {
        bits = (ctx->flip_uv & 3) << 17;
        tsp = (tsp & 0xfff9ffff) | bits;
    }
    if (state & 0x1000) {
        bits = (ctx->clamp_uv & 3) << 15;
        tsp = (tsp & 0xfffe7fff) | bits;
    }
    if (state & 0x4000) {
        bits = (ctx->filter & 3) << 13;
        tsp = (tsp & 0xffff9fff) | bits;
    }
    if (state & 0x8000) {
        bits = (ctx->supersample & 1) << 12;
        tsp = (tsp & 0xffffefff) | bits;
    }
    if (state & 0x10000) {
        bits = (ctx->mipmap_adjust & 15) << 8;
        if (bits == 0) {
            bits = 0x400;
        }
        tsp = (tsp & 0xfffff0ff) | bits;
    }
    if (state & 0x20000) {
        bits = (ctx->texture_shading & 3) << 6;
        tsp = (tsp & 0xffffff3f) | bits;
    }
    if ((ctx->shading & SHADING_TEXTURED) && ctx->surface) {
        bits = ctx->surface->flags & 63;
        tsp = (tsp & 0xffffffc0) | bits;
    }
    if ((ctx->shading & SHADING_TEXTURED) && ctx->surface) {
        format = ((bits2 = ((KmSurfaceDesc *)(bits = (KMDWORD)ctx->surface))->flags)
                  | ((KmSurfaceDesc *)bits)->pixel_format) & 0xffe00000;
        texture = (texture & 0x1fffff) | format;
        bits = texture;
        if (bits2 & SURFACE_PALETTE) {
            bits2 = (ctx->palette_bank & 63) << 21;
            bits = (bits & 0xf81fffff) | bits2;
        }
        bits2 = (ctx->surface->surface >> 3) & 0x1fffff;
        texture = bits2 | (bits & 0xffe00000);
    }
global_word:
    if (state & 0x100000) {
        bits = param_types[ctx->param_type & 3] << 29;
        global = (global & 0x1fffffff) | bits;
    }
    if (state & 0x200000) {
        bits = (ctx->list & 7) << 24;
        global = (global & 0xf8ffffff) | bits;
    }
    global |= 0x8c0000;
    if (state & 0x10000000) {
        bits = (ctx->user_clip & 3) << 16;
        global = (global & 0xff7cffff) | bits | 0x800000;
    }
    bits = global & 0xffffff3f;
    if ((ctx->instruction & 0x60000000) && (ctx->list & 1)) {
        global = bits | 0x40;
    } else {
        global = bits;
    }
    if (state & 0x10) {
        bits = global & 0xffffff3f;
        if (ctx->modifier & 1) {
            bits2 = ((ctx->modifier & 1) << 7) | 0x40;
            global = bits | bits2;
        } else {
            global = bits;
        }
    }
    if (state & 0x400000) {
        bits = (ctx->color_type & 3) << 4;
        global = (global & 0xffffffcf) | bits;
    }
    if (state & 0x8) {
        bits = shading_bits[ctx->shading & 3];
        global = (global & 0xfffffff5) | bits;
    }
    if (state & 0x200) {
        bits = (ctx->specular & 1) << 2;
        global = (global & 0xfffffffb) | bits;
    }
    if (state & 0x800000) {
        state = ctx->uv_format & 1;
        global = (global & 0xfffffffe) | state;
    }
vertex_type:
    state = ((global & 0x20000000) >> 24) | ((global & 0x1000000) >> 20) | ((global & 0x70) >> 3) | ((global & 4) >> 2);
    state = vertex_types[state];
    state += 8;
    state = 1 << state;
    state = (global & 0xffff80ff) | state;
    ctx->isp = isp;
    ctx->tsp = tsp;
    ctx->texture = texture;
    ctx->global = state;
    if (0) { goto start; }
    return 0;
    if (0) { goto vertex_type; }
}
